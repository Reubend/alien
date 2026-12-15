# [Alien pure view (python) | 112 fns, 16 structs | 64 effectful]
# effects: spawn=3
from __future__ import annotations
from dataclasses import dataclass
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
class AlienError(RuntimeError): pass
def raise_err(message): raise AlienError(message)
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
def al_div(a, b):  # integers: floored division; floats: IEEE 754 division; mixing int and float is an error
    if type(a) is int and type(b) is int: return a // b
    if type(a) is float and type(b) is float:
        if b == 0.0:
            if a == 0.0 or a != a: return float("nan")
            return float("-inf") if ((a < 0.0) != (str(b) == "-0.0")) else float("inf")
        return a / b
    raise TypeError("Cannot mix integer and float operands")
def al_at(v, i):  # at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
    if v is None: return None
    return v.encode("utf-8", "surrogateescape")[i] if isinstance(v, str) else v[i]
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_sub(s, i, j):  # sub: byte-string slice; bytes that are not valid UTF-8 are kept as surrogate escapes
    if not isinstance(s, str): return s[i:j]
    return s.encode("utf-8", "surrogateescape")[i:j].decode("utf-8", "surrogateescape")
def al_map_get_or(m, k, d):  # preserves nil values when key is present
    if not isinstance(m, dict): raise TypeError("map-get-or: expected map")
    return m[k] if k in m else d
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# module acr_observer

# export: observer, obsopts, obsprocess, obsevent, obssummary, obssupnode, obsinternals, obscmd, obsreply, wssubcmd, obswsattach, obswsdetach, obsshutdown, obstargetdown, obsack, obsidreply, make-obsopts, obsopts-event-cap, obsopts-allow-kill, obsopts-node-name, obsopts-ws-enabled, obsopts-read-timeout-ms, observer-default-opts, observer-port, observer-ws-port, observer-pid, observer-kill-token, obsprocess-id, obsprocess-pid, obsprocess-name, obsprocess-status, obsprocess-role, obsprocess-tags, obsprocess-msg-count, obsprocess-latency-us, obsprocess-registered-ms, obsprocess-exited-ms, obsprocess-exit-reason, obsevent-seq, obsevent-ts-ms, obsevent-kind, obsevent-pid-id, obsevent-name, obsevent-detail, obsevent-latency-us, obssummary-live, obssummary-dead, obssummary-crashes, obssummary-total-registered, obssummary-total-messages, obssummary-total-events, obssummary-event-count, obssummary-event-cap, obssummary-uptime-ms, obssummary-throughput-per-sec, obssummary-supervisors, obssummary-ws-clients, obssupnode-id, obssupnode-pid, obssupnode-name, obssupnode-strategy, obssupnode-parent-id, obssupnode-children, obssupnode-restarts, obssupnode-health, obsinternals-dead-queue-len, obsinternals-sup-dead-count, obsinternals-sup-dead-queue-len, obsinternals-monitored-count, observer-start, observer-start-opts, observer-start-opts-with-token, observer-stop, observer-register, observer-unregister, observer-record-metric, observer-record-event, observer-processes, observer-process-info, observer-summary, observer-internals, observer-register-supervisor, observer-unregister-supervisor, observer-record-restart, observer-tree, observer-events, obs-json-escape, obs-html-escape

import acr_http as http

import acr_ws as ws

import acr_supervisor as sup

from acr_observer_http import queryparamres, qpmissing, qpfound, qpduplicate, parse_nonneg_i64, parse_pos_i64, const_time_eq_p, origin_loopback_syntax_p, allowed_origin_p, host_header_ok_p, parse_unique_query_param, json_str, html_escape_str, json_escape_str, bytes_to_hex

# Configuration options for an ACR observer instance.
# allow-kill defaults to nil (fail-closed) so POST /api/kill is disabled unless explicitly opted in.
@dataclass(frozen=True)
class AcrObserver__ObsOpts:
    event_cap: int
    allow_kill: bool
    node_name: str
    ws_enabled: bool
    read_timeout_ms: int

# Canonical string identity "#<pid:<node>.<local>>" for observed actors and supervisors.
type AcrObserver__ObsPidKey = str

# Control messages sent from the observer engine to a typed per-target watch/kill proxy actor.
@dataclass(frozen=True)
class AcrObserver__ObsProxyArm:
    engine: Pid[AcrObserver__ObsCmd]

@dataclass(frozen=True)
class AcrObserver__ObsProxyKill:
    pass

@dataclass(frozen=True)
class AcrObserver__ObsProxyStop:
    pass

AcrObserver__ObsProxyCmd = AcrObserver__ObsProxyArm | AcrObserver__ObsProxyKill | AcrObserver__ObsProxyStop

# One-shot readiness ack sent by a newly spawned proxy once its monitor on target is installed.
@dataclass(frozen=True)
class AcrObserver__ObsProxyReady:
    proxy: Pid[AcrObserver__ObsProxyCmd]

AcrObserver__ObsProxyAck = AcrObserver__ObsProxyReady

# Snapshot record for a tracked actor in the observer registry.
@dataclass(frozen=True)
class AcrObserver__ObsProcess:
    id: int
    pid: AcrObserver__ObsPidKey
    name: str
    status: str
    role: str
    tags: list[str]
    msg_count: int
    latency_us: int
    registered_ms: int
    exited_ms: int
    exit_reason: str

# Single trace or lifecycle event stored in the bounded ring buffer.
@dataclass(frozen=True)
class AcrObserver__ObsEvent:
    seq: int
    ts_ms: int
    kind: str
    pid_id: int
    name: str
    detail: str
    latency_us: int

# Aggregate runtime telemetry returned by observer-summary and GET /api/summary.
@dataclass(frozen=True)
class AcrObserver__ObsSummary:
    live: int
    dead: int
    crashes: int
    total_registered: int
    total_messages: int
    total_events: int
    event_count: int
    event_cap: int
    uptime_ms: int
    throughput_per_sec: int
    supervisors: int
    ws_clients: int

# Tracked supervisor node in the application topology tree.
@dataclass(frozen=True)
class AcrObserver__ObsSupNode:
    id: int
    pid: AcrObserver__ObsPidKey
    name: str
    strategy: str
    parent_id: int
    children: list[int]
    restarts: int
    health: str

# Internal queue and monitor-table telemetry for verifying bounded memory invariants.
@dataclass(frozen=True)
class AcrObserver__ObsInternals:
    dead_queue_len: int
    sup_dead_count: int
    sup_dead_queue_len: int
    monitored_count: int

# Running observer instance handle returned by observer-start / observer-start-opts. router is the
# stable, crash-free forwarder that owns the engine supervisor and always targets the live engine.
@dataclass(frozen=True)
class AcrObserver__Observer:
    router: Pid[AcrObserver__ObsCmd]
    http_port: int
    ws_port: int
    http_srv: http.Httpserverhandle
    ws_srv: ws.Wsserver | None
    opts: AcrObserver__ObsOpts
    kill_token: str

# Fixed-capacity ring buffer storing at most cap latest events keyed by (seq - 1) mod cap.
@dataclass(frozen=True)
class AcrObserver__EventRing:
    cap: int
    next_seq: int
    slots: dict[int, AcrObserver__ObsEvent]

# Result of evicting or compacting dead process records from the bounded dead-actor FIFO queue.
@dataclass(frozen=True)
class AcrObserver__DeadQueue:
    procs: dict[int, AcrObserver__ObsProcess]
    p2id: dict[AcrObserver__ObsPidKey, int]
    head: list[int]
    tail: list[int]
    count: int
    q_len: int

# Result of evicting or compacting dead supervisor records from the bounded supervisor FIFO queue.
@dataclass(frozen=True)
class AcrObserver__SupDeadQueue:
    sups: dict[int, AcrObserver__ObsSupNode]
    sp2id: dict[AcrObserver__ObsPidKey, int]
    head: list[int]
    tail: list[int]
    count: int
    q_len: int

# Internal mutable-by-recursion state owned exclusively by the observer engine actor.
@dataclass(frozen=True)
class AcrObserver__ObsState:
    start_ns: int
    opts: AcrObserver__ObsOpts
    http_port: int
    my_node: int
    next_id: int
    next_sup_id: int
    procs: dict[int, AcrObserver__ObsProcess]
    pid_to_id: dict[AcrObserver__ObsPidKey, int]
    monitored: dict[AcrObserver__ObsPidKey, Pid[AcrObserver__ObsProxyCmd]]
    dead_head: list[int]
    dead_tail: list[int]
    dead_count: int
    dead_q_len: int
    max_dead: int
    sups: dict[int, AcrObserver__ObsSupNode]
    sup_pid_to_id: dict[AcrObserver__ObsPidKey, int]
    sup_dead_head: list[int]
    sup_dead_tail: list[int]
    sup_dead_count: int
    sup_dead_q_len: int
    max_dead_sups: int
    ring: AcrObserver__EventRing
    total_messages: int
    crashes: int
    ws_subs: dict[AcrObserver__ObsPidKey, tuple[Pid[AcrObserver__WsSubCmd], int]]

# Messages sent from the observer engine to a per-client WebSocket pusher actor.
@dataclass(frozen=True)
class AcrObserver__WsPushJson:
    payload: str

@dataclass(frozen=True)
class AcrObserver__WsSubStop:
    pass

AcrObserver__WsSubCmd = AcrObserver__WsPushJson | AcrObserver__WsSubStop

# Messages accepted by the observer engine actor through its router (each RPC carries a unique
# correlation ref). ObsEngineUp, ObsGetEngine and ObsRouterStop are answered by the router itself.
@dataclass(frozen=True)
class AcrObserver__ObsSetHttpPort:
    reply_to: Pid[AcrObserver__ObsReply]
    ref: int
    port: int

@dataclass(frozen=True)
class AcrObserver__ObsGetHttpPort:
    reply_to: Pid[AcrObserver__ObsReply]
    ref: int

@dataclass(frozen=True)
class AcrObserver__ObsReg:
    reply_to: Pid[AcrObserver__ObsReply]
    ref: int
    target: AcrObserver__ObsPidKey
    proxy: Pid[AcrObserver__ObsProxyCmd]
    name: str
    role: str
    tags: list[str]

@dataclass(frozen=True)
class AcrObserver__ObsUnreg:
    reply_to: Pid[AcrObserver__ObsReply]
    ref: int
    target: AcrObserver__ObsPidKey

@dataclass(frozen=True)
class AcrObserver__ObsMetric:
    reply_to: Pid[AcrObserver__ObsReply]
    ref: int
    target: AcrObserver__ObsPidKey
    msg_delta: int
    latency_us: int

@dataclass(frozen=True)
class AcrObserver__ObsRecordEvent:
    reply_to: Pid[AcrObserver__ObsReply]
    ref: int
    kind: str
    pid_id: int
    name: str
    detail: str
    latency_us: int

@dataclass(frozen=True)
class AcrObserver__ObsGetProcesses:
    reply_to: Pid[AcrObserver__ObsReply]
    ref: int

@dataclass(frozen=True)
class AcrObserver__ObsGetProcessInfo:
    reply_to: Pid[AcrObserver__ObsReply]
    ref: int
    target: AcrObserver__ObsPidKey

@dataclass(frozen=True)
class AcrObserver__ObsGetSummary:
    reply_to: Pid[AcrObserver__ObsReply]
    ref: int

@dataclass(frozen=True)
class AcrObserver__ObsGetInternals:
    reply_to: Pid[AcrObserver__ObsReply]
    ref: int

@dataclass(frozen=True)
class AcrObserver__ObsRegSup:
    reply_to: Pid[AcrObserver__ObsReply]
    ref: int
    sup_pid: AcrObserver__ObsPidKey
    proxy: Pid[AcrObserver__ObsProxyCmd]
    name: str
    strategy: str
    parent_id: int
    children: list[int]
    restarts: int
    health: str

@dataclass(frozen=True)
class AcrObserver__ObsUnregSup:
    reply_to: Pid[AcrObserver__ObsReply]
    ref: int
    sup_pid: AcrObserver__ObsPidKey

@dataclass(frozen=True)
class AcrObserver__ObsRecordRestart:
    reply_to: Pid[AcrObserver__ObsReply]
    ref: int
    sup_id: int
    detail: str

@dataclass(frozen=True)
class AcrObserver__ObsGetTree:
    reply_to: Pid[AcrObserver__ObsReply]
    ref: int

@dataclass(frozen=True)
class AcrObserver__ObsGetEvents:
    reply_to: Pid[AcrObserver__ObsReply]
    ref: int

@dataclass(frozen=True)
class AcrObserver__ObsGetSnapshotJson:
    reply_to: Pid[AcrObserver__ObsReply]
    ref: int

@dataclass(frozen=True)
class AcrObserver__ObsGetSummaryJson:
    reply_to: Pid[AcrObserver__ObsReply]
    ref: int

@dataclass(frozen=True)
class AcrObserver__ObsGetProcessesJson:
    reply_to: Pid[AcrObserver__ObsReply]
    ref: int

@dataclass(frozen=True)
class AcrObserver__ObsGetTreeJson:
    reply_to: Pid[AcrObserver__ObsReply]
    ref: int

@dataclass(frozen=True)
class AcrObserver__ObsGetEventsJson:
    reply_to: Pid[AcrObserver__ObsReply]
    ref: int

@dataclass(frozen=True)
class AcrObserver__ObsKillById:
    reply_to: Pid[AcrObserver__ObsReply]
    ref: int
    id: int
    origin: str

@dataclass(frozen=True)
class AcrObserver__ObsWsAttach:
    reply_to: Pid[AcrObserver__ObsReply]
    ref: int
    sub: Pid[AcrObserver__WsSubCmd]

@dataclass(frozen=True)
class AcrObserver__ObsWsAck:
    sub: Pid[AcrObserver__WsSubCmd]

@dataclass(frozen=True)
class AcrObserver__ObsWsDetach:
    sub: Pid[AcrObserver__WsSubCmd]

@dataclass(frozen=True)
class AcrObserver__ObsShutdown:
    reply_to: Pid[AcrObserver__ObsReply]
    ref: int

@dataclass(frozen=True)
class AcrObserver__ObsEngineUp:
    engine: Pid[AcrObserver__ObsCmd]

@dataclass(frozen=True)
class AcrObserver__ObsPushHttpPort:
    port: int

@dataclass(frozen=True)
class AcrObserver__ObsTargetDown:
    target: AcrObserver__ObsPidKey
    reason: str

@dataclass(frozen=True)
class AcrObserver__ObsGetEngine:
    reply_to: Pid[AcrObserver__ObsReply]
    ref: int

@dataclass(frozen=True)
class AcrObserver__ObsRouterStop:
    reply_to: Pid[AcrObserver__ObsReply]
    ref: int

AcrObserver__ObsCmd = AcrObserver__ObsSetHttpPort | AcrObserver__ObsGetHttpPort | AcrObserver__ObsReg | AcrObserver__ObsUnreg | AcrObserver__ObsMetric | AcrObserver__ObsRecordEvent | AcrObserver__ObsGetProcesses | AcrObserver__ObsGetProcessInfo | AcrObserver__ObsGetSummary | AcrObserver__ObsGetInternals | AcrObserver__ObsRegSup | AcrObserver__ObsUnregSup | AcrObserver__ObsRecordRestart | AcrObserver__ObsGetTree | AcrObserver__ObsGetEvents | AcrObserver__ObsGetSnapshotJson | AcrObserver__ObsGetSummaryJson | AcrObserver__ObsGetProcessesJson | AcrObserver__ObsGetTreeJson | AcrObserver__ObsGetEventsJson | AcrObserver__ObsKillById | AcrObserver__ObsWsAttach | AcrObserver__ObsWsAck | AcrObserver__ObsWsDetach | AcrObserver__ObsShutdown | AcrObserver__ObsEngineUp | AcrObserver__ObsPushHttpPort | AcrObserver__ObsTargetDown | AcrObserver__ObsGetEngine | AcrObserver__ObsRouterStop

# Correlated replies sent back from the observer engine actor to callers.
@dataclass(frozen=True)
class AcrObserver__ObsAck:
    ref: int
    ok: bool

@dataclass(frozen=True)
class AcrObserver__ObsIdReply:
    ref: int
    id: int

@dataclass(frozen=True)
class AcrObserver__ObsProcessesReply:
    ref: int
    procs: list[AcrObserver__ObsProcess]

@dataclass(frozen=True)
class AcrObserver__ObsProcInfoReply:
    ref: int
    proc: AcrObserver__ObsProcess | None

@dataclass(frozen=True)
class AcrObserver__ObsSummaryReply:
    ref: int
    summary: AcrObserver__ObsSummary

@dataclass(frozen=True)
class AcrObserver__ObsInternalsReply:
    ref: int
    internals: AcrObserver__ObsInternals

@dataclass(frozen=True)
class AcrObserver__ObsTreeReply:
    ref: int
    nodes: list[AcrObserver__ObsSupNode]

@dataclass(frozen=True)
class AcrObserver__ObsEventsReply:
    ref: int
    events: list[AcrObserver__ObsEvent]

@dataclass(frozen=True)
class AcrObserver__ObsJsonReply:
    ref: int
    json: str

@dataclass(frozen=True)
class AcrObserver__ObsKillReply:
    ref: int
    status: int
    json: str

@dataclass(frozen=True)
class AcrObserver__ObsEngineReply:
    ref: int
    engine: Pid[AcrObserver__ObsCmd]

AcrObserver__ObsReply = AcrObserver__ObsAck | AcrObserver__ObsIdReply | AcrObserver__ObsProcessesReply | AcrObserver__ObsProcInfoReply | AcrObserver__ObsSummaryReply | AcrObserver__ObsInternalsReply | AcrObserver__ObsTreeReply | AcrObserver__ObsEventsReply | AcrObserver__ObsJsonReply | AcrObserver__ObsKillReply | AcrObserver__ObsEngineReply

# Escape string s for safe embedding inside double-quoted RFC 8259 JSON strings.
def acr_observer__obs_json_escape(s: str) -> str:
    return json_escape_str(s)

# Escape HTML metacharacters (&, <, >, ", ') to prevent XSS injection.
def acr_observer__obs_html_escape(s: str) -> str:
    return html_escape_str(s)

# Join a list of strings with separator sep using O(n) tail recursion.
# local
def acr_observer__join_str_loop(xs: list[str], sep: str, first: bool, acc: list[str]) -> str:
    if (xs is None):
        return bytes_concat(reverse(acc))
    else:
        next_acc = (cons(head(xs), acc) if al_truthy(first) else cons(head(xs), cons(sep, acc)))
        return acr_observer__join_str_loop(tail(xs), sep, None, next_acc)

# Join string list xs with separator sep.
# local
def acr_observer__join_str(xs: list[str], sep: str) -> str:
    return acr_observer__join_str_loop(xs, sep, True, None)

# Format a symbol or fallback exit reason as a lowercase string.
# local
def acr_observer__reason_to_str(r: str) -> str:
    if al_eq(r, sym("normal")):
        return "normal"
    elif al_eq(r, sym("error")):
        return "error"
    elif al_eq(r, sym("noproc")):
        return "noproc"
    elif al_eq(r, sym("kill")):
        return "kill"
    elif al_eq(r, sym("killed")):
        return "killed"
    elif al_eq(r, sym("shutdown")):
        return "shutdown"
    else:
        return str(r)

# Return non-negative elapsed milliseconds since start-ns using monotonic clock.
# local
# !caps: !io
def acr_observer__elapsed_ms(start_ns: int) -> int:
    d = al_div((sys_time_ns() - start_ns), 1000000)
    if (d < 0):
        return 0
    else:
        return d

# Generate a 32-character lowercase hexadecimal CSPRNG token (128 bits of entropy).
# local
# !caps: !fs-ro
def acr_observer__generate_kill_token() -> str:
    raw = ws.acr_ws_rand_bytes(16)
    return bytes_to_hex(raw)

# Parse "#<pid:<node>.<local>>" into (node . local), or (-1 . -1) on unexpected format.
# local
def acr_observer__parse_pid_parts(s: AcrObserver__ObsPidKey) -> tuple[int, int]:
    n = al_len(s)
    if ((n < 10) or
        (not al_equal(al_sub(s, 0, 6), "#<pid:")) or
        (not al_num_eq(al_at(s, al_wrap((n - 1))), 62))):
        return cons(-1, -1)
    else:
        dot = string_find(s, ".", 6)
        if ((dot <= 6) or (dot >= al_wrap((n - 1)))):
            return cons(-1, -1)
        else:
            node_id = parse_nonneg_i64(al_sub(s, 6, dot))
            local_id = parse_nonneg_i64(al_sub(s, al_wrap((dot + 1)), al_wrap((n - 1))))
            if ((node_id < 0) or (local_id < 0)):
                return cons(-1, -1)
            else:
                return cons(node_id, local_id)

# Create an empty bounded EventRing with capacity clamped to at least 1.
# local
def acr_observer__make_empty_ring(cap: int) -> AcrObserver__EventRing:
    return acr_observer__make_eventring((1 if (cap < 1) else cap), 1, {})

# Push a new event into ring, overwriting the oldest slot once capacity is reached.
# local
def acr_observer__ring_push(ring: AcrObserver__EventRing, ts_ms: int, kind: str, pid_id: int, name: str, detail: str, latency_us: int) -> tuple[AcrObserver__EventRing, AcrObserver__ObsEvent]:
    cap = acr_observer__eventring_cap(ring)
    seq = acr_observer__eventring_next_seq(ring)
    slot = (al_wrap((seq - 1)) % cap)
    ev = acr_observer__make_obsevent(seq, ts_ms, kind, pid_id, name, detail, latency_us)
    new_slots = map_put(acr_observer__eventring_slots(ring), slot, ev)
    return cons(acr_observer__make_eventring(cap, al_wrap((seq + 1)), new_slots), ev)

# Collect retained ring events from seq cur up to end-seq in chronological order.
# local
def acr_observer__ring_collect_loop(slots: dict[int, AcrObserver__ObsEvent], cap: int, cur: int, end_seq: int, acc: list[AcrObserver__ObsEvent]) -> list[AcrObserver__ObsEvent]:
    if (cur > end_seq):
        return reverse(acc)
    else:
        slot = (al_wrap((cur - 1)) % cap)
        if (slot in slots):
            return acr_observer__ring_collect_loop(slots, cap, al_wrap((cur + 1)), end_seq, cons(slots.get(slot), acc))
        else:
            return acr_observer__ring_collect_loop(slots, cap, al_wrap((cur + 1)), end_seq, acc)

# Return all retained events in chronological order (oldest retained to newest).
# local
def acr_observer__ring_to_list(ring: AcrObserver__EventRing) -> list[AcrObserver__ObsEvent]:
    cap = acr_observer__eventring_cap(ring)
    total = al_wrap((acr_observer__eventring_next_seq(ring) - 1))
    cnt = (total if (total < cap) else cap)
    start_seq = al_wrap((al_wrap((total - cnt)) + 1))
    if (cnt <= 0):
        return None
    else:
        return acr_observer__ring_collect_loop(acr_observer__eventring_slots(ring), cap, start_seq, total, None)

# Return the current number of events stored in ring (<= cap).
# local
def acr_observer__ring_count(ring: AcrObserver__EventRing) -> int:
    total = al_wrap((acr_observer__eventring_next_seq(ring) - 1))
    cap = acr_observer__eventring_cap(ring)
    if (total < cap):
        return total
    else:
        return cap

# Filter dead-queue IDs to only those still retained as non-alive in procs, preserving FIFO order.
# local
def acr_observer__filter_live_dead_ids(procs: dict[int, AcrObserver__ObsProcess], xs: list[int], acc: list[int], cnt: int) -> tuple[list[int], int]:
    if (xs is None):
        return cons(reverse(acc), cnt)
    else:
        id = head(xs)
        if ((id in procs) and (not al_eq(acr_observer__obsprocess_status(procs.get(id)), sym("alive")))):
            return acr_observer__filter_live_dead_ids(procs, tail(xs), cons(id, acc), al_wrap((cnt + 1)))
        else:
            return acr_observer__filter_live_dead_ids(procs, tail(xs), acc, cnt)

# Compact dead-queue FIFO lists when stale unregistered IDs exceed 2 * max-dead or dead-count reaches 0.
# local
def acr_observer__compact_dead_queue(procs: dict[int, AcrObserver__ObsProcess], p2id: dict[AcrObserver__ObsPidKey, int], head_2: list[int], tail_2: list[int], cnt: int, q_len: int, max_dead: int) -> AcrObserver__DeadQueue:
    if (cnt <= 0):
        return acr_observer__make_deadqueue(procs, p2id, None, None, 0, 0)
    elif (q_len <= al_wrap((2 * max_dead))):
        return acr_observer__make_deadqueue(procs, p2id, head_2, tail_2, cnt, q_len)
    else:
        ordered = append(head_2, reverse(tail_2))
        kept = acr_observer__filter_live_dead_ids(procs, ordered, None, 0)
        return acr_observer__make_deadqueue(procs, p2id, head(kept), None, tail(kept), tail(kept))

# Evict oldest dead process records from the FIFO dead queue until dead-count <= max-dead, then compact.
# local
def acr_observer__evict_dead_loop(procs: dict[int, AcrObserver__ObsProcess], p2id: dict[AcrObserver__ObsPidKey, int], head_2: list[int], tail_2: list[int], cnt: int, q_len: int, max_dead: int) -> AcrObserver__DeadQueue:
    if (cnt <= max_dead):
        return acr_observer__compact_dead_queue(procs, p2id, head_2, tail_2, cnt, q_len, max_dead)
    elif (not (head_2 is None)):
        id = head(head_2)
        rest = tail(head_2)
        q1 = (al_wrap((q_len - 1)) if (q_len > 0) else 0)
        if ((id in procs) and (not al_eq(acr_observer__obsprocess_status(procs.get(id)), sym("alive")))):
            p = procs.get(id)
            pid = acr_observer__obsprocess_pid(p)
            procs1 = map_del(procs, id)
            p2id1 = (map_del(p2id, pid) if ((pid in p2id) and al_num_eq(p2id.get(pid), id)) else p2id)
            return acr_observer__evict_dead_loop(procs1, p2id1, rest, tail_2, al_wrap((cnt - 1)), q1, max_dead)
        else:
            return acr_observer__evict_dead_loop(procs, p2id, rest, tail_2, cnt, q1, max_dead)
    elif (not (tail_2 is None)):
        return acr_observer__evict_dead_loop(procs, p2id, reverse(tail_2), None, cnt, q_len, max_dead)
    else:
        return acr_observer__make_deadqueue(procs, p2id, None, None, 0, 0)

# Filter supervisor dead-queue IDs to only those still retained as "dead" in sups, preserving FIFO order.
# local
def acr_observer__filter_live_dead_sup_ids(sups: dict[int, AcrObserver__ObsSupNode], xs: list[int], acc: list[int], cnt: int) -> tuple[list[int], int]:
    if (xs is None):
        return cons(reverse(acc), cnt)
    else:
        sid = head(xs)
        if ((sid in sups) and al_equal(acr_observer__obssupnode_health(sups.get(sid)), "dead")):
            return acr_observer__filter_live_dead_sup_ids(sups, tail(xs), cons(sid, acc), al_wrap((cnt + 1)))
        else:
            return acr_observer__filter_live_dead_sup_ids(sups, tail(xs), acc, cnt)

# Compact dead-supervisor FIFO lists when stale unregistered IDs exceed 2 * max-dead-sups or count reaches 0.
# local
def acr_observer__compact_dead_sup_queue(sups: dict[int, AcrObserver__ObsSupNode], sp2id: dict[AcrObserver__ObsPidKey, int], head_2: list[int], tail_2: list[int], cnt: int, q_len: int, max_dead: int) -> AcrObserver__SupDeadQueue:
    if (cnt <= 0):
        return acr_observer__make_supdeadqueue(sups, sp2id, None, None, 0, 0)
    elif (q_len <= al_wrap((2 * max_dead))):
        return acr_observer__make_supdeadqueue(sups, sp2id, head_2, tail_2, cnt, q_len)
    else:
        ordered = append(head_2, reverse(tail_2))
        kept = acr_observer__filter_live_dead_sup_ids(sups, ordered, None, 0)
        return acr_observer__make_supdeadqueue(sups, sp2id, head(kept), None, tail(kept), tail(kept))

# Evict oldest dead supervisor records from the FIFO dead queue until sup-dead-count <= max-dead-sups.
# local
def acr_observer__evict_dead_sups_loop(sups: dict[int, AcrObserver__ObsSupNode], sp2id: dict[AcrObserver__ObsPidKey, int], head_2: list[int], tail_2: list[int], cnt: int, q_len: int, max_dead: int) -> AcrObserver__SupDeadQueue:
    if (cnt <= max_dead):
        return acr_observer__compact_dead_sup_queue(sups, sp2id, head_2, tail_2, cnt, q_len, max_dead)
    elif (not (head_2 is None)):
        sid = head(head_2)
        rest = tail(head_2)
        q1 = (al_wrap((q_len - 1)) if (q_len > 0) else 0)
        if ((sid in sups) and al_equal(acr_observer__obssupnode_health(sups.get(sid)), "dead")):
            sn = sups.get(sid)
            spid = acr_observer__obssupnode_pid(sn)
            sups1 = map_del(sups, sid)
            sp2id1 = (map_del(sp2id, spid) if ((spid in sp2id) and al_num_eq(sp2id.get(spid), sid)) else sp2id)
            return acr_observer__evict_dead_sups_loop(sups1, sp2id1, rest, tail_2, al_wrap((cnt - 1)), q1, max_dead)
        else:
            return acr_observer__evict_dead_sups_loop(sups, sp2id, rest, tail_2, cnt, q1, max_dead)
    elif (not (tail_2 is None)):
        return acr_observer__evict_dead_sups_loop(sups, sp2id, reverse(tail_2), None, cnt, q_len, max_dead)
    else:
        return acr_observer__make_supdeadqueue(sups, sp2id, None, None, 0, 0)

# Split a list of i64 keys into two halves for tail-recursive merge sort.
# local
def acr_observer__split_i64_list(xs: list[int], a: list[int], b: list[int]) -> tuple[list[int], list[int]]:
    if (xs is None):
        return cons(a, b)
    else:
        return acr_observer__split_i64_list(tail(xs), b, cons(head(xs), a))

# Merge two ascending lists of i64 into ascending order using tail recursion.
# local
def acr_observer__merge_i64_lists(a: list[int], b: list[int], acc: list[int]) -> list[int]:
    if (a is None):
        return append(reverse(acc), b)
    elif (b is None):
        return append(reverse(acc), a)
    elif (head(a) <= head(b)):
        return acr_observer__merge_i64_lists(tail(a), b, cons(head(a), acc))
    else:
        return acr_observer__merge_i64_lists(a, tail(b), cons(head(b), acc))

# Sort a list of i64 IDs in ascending order in O(k log k) time independent of historical ID churn.
# local
def acr_observer__sort_i64_list(xs: list[int]) -> list[int]:
    if ((xs is None) or (tail(xs) is None)):
        return xs
    else:
        halves = acr_observer__split_i64_list(xs, None, None)
        return acr_observer__merge_i64_lists(acr_observer__sort_i64_list(head(halves)), acr_observer__sort_i64_list(tail(halves)), None)

# Collect processes for sorted ascending IDs from procs map.
# local
def acr_observer__collect_procs_by_ids(procs: dict[int, AcrObserver__ObsProcess], ids: list[int], acc: list[AcrObserver__ObsProcess]) -> list[AcrObserver__ObsProcess]:
    if (ids is None):
        return reverse(acc)
    elif (head(ids) in procs):
        return acr_observer__collect_procs_by_ids(procs, tail(ids), cons(procs.get(head(ids)), acc))
    else:
        return acr_observer__collect_procs_by_ids(procs, tail(ids), acc)

# Return all tracked processes ordered by registration ID.
# local
def acr_observer__state_processes(st: AcrObserver__ObsState) -> list[AcrObserver__ObsProcess]:
    procs = acr_observer__obsstate_procs(st)
    return acr_observer__collect_procs_by_ids(procs, acr_observer__sort_i64_list(map_keys(procs)), None)

# Collect supervisor nodes for sorted ascending IDs from sups map.
# local
def acr_observer__collect_sups_by_ids(sups: dict[int, AcrObserver__ObsSupNode], ids: list[int], acc: list[AcrObserver__ObsSupNode]) -> list[AcrObserver__ObsSupNode]:
    if (ids is None):
        return reverse(acc)
    elif (head(ids) in sups):
        return acr_observer__collect_sups_by_ids(sups, tail(ids), cons(sups.get(head(ids)), acc))
    else:
        return acr_observer__collect_sups_by_ids(sups, tail(ids), acc)

# Return all tracked supervisor nodes ordered by registration ID.
# local
def acr_observer__state_supervisors(st: AcrObserver__ObsState) -> list[AcrObserver__ObsSupNode]:
    sups = acr_observer__obsstate_sups(st)
    return acr_observer__collect_sups_by_ids(sups, acr_observer__sort_i64_list(map_keys(sups)), None)

# Count live and dead processes in procs list as (live . dead).
# local
def acr_observer__count_status_loop(ps: list[AcrObserver__ObsProcess], live: int, dead: int) -> tuple[int, int]:
    if (ps is None):
        return cons(live, dead)
    elif al_eq(acr_observer__obsprocess_status(head(ps)), sym("alive")):
        return acr_observer__count_status_loop(tail(ps), al_wrap((live + 1)), dead)
    else:
        return acr_observer__count_status_loop(tail(ps), live, al_wrap((dead + 1)))

# Compute an ObsSummary snapshot from current engine state and monotonic elapsed time.
# local
def acr_observer__compute_summary(st: AcrObserver__ObsState, now_ms: int) -> AcrObserver__ObsSummary:
    ps = acr_observer__state_processes(st)
    ld = acr_observer__count_status_loop(ps, 0, 0)
    live = head(ld)
    dead = tail(ld)
    ring = acr_observer__obsstate_ring(st)
    total_ev = al_wrap((acr_observer__eventring_next_seq(ring) - 1))
    ev_cnt = acr_observer__ring_count(ring)
    ev_cap = acr_observer__eventring_cap(ring)
    total_msgs = acr_observer__obsstate_total_messages(st)
    tput = (al_div((total_msgs * 1000), now_ms) if (now_ms > 0) else 0)
    sup_cnt = al_len(acr_observer__obsstate_sups(st))
    ws_cnt = al_len(acr_observer__obsstate_ws_subs(st))
    return acr_observer__make_obssummary(
        live,
        dead,
        acr_observer__obsstate_crashes(st),
        al_wrap((live + dead)),
        total_msgs,
        total_ev,
        ev_cnt,
        ev_cap,
        now_ms,
        tput,
        sup_cnt,
        ws_cnt
    )

# Serialize a list of strings as a JSON string array.
# local
def acr_observer__json_str_list_loop(xs: list[str], acc: list[str]) -> str:
    if (xs is None):
        return ("[" + acr_observer__join_str(reverse(acc), ",") + "]")
    else:
        return acr_observer__json_str_list_loop(tail(xs), cons(json_str(head(xs)), acc))

# Build static JSON field prefixes; values must already be JSON-encoded expressions.
# macro
def acr_observer__obs_json_object(*fields):
    parts = (lambda loop, remaining, prefix, acc: (
        reverse(cons("}", acc))
        if (remaining is None)
        else (
            lambda field:
                loop(loop, tail(remaining), ",", cons(head(tail(field)), cons((prefix + "\"" + head(field) + "\":"), acc)))
        )(head(remaining))
    ))
    if (fields is None):
        return "{}"
    else:
        return [sym("bytes-concat"), [sym("list"), *(parts(parts, fields, "{", None))]]

# Serialize an ObsSummary record into a JSON object string.
# local
def acr_observer__summary_to_json(s: AcrObserver__ObsSummary, node_name: str, allow_kill: bool) -> str:
    return acr_observer__obs_json_object("node"(json_str(node_name)), "live"(str(acr_observer__obssummary_live(s))), "dead"(str(acr_observer__obssummary_dead(s))), "crashes"(str(acr_observer__obssummary_crashes(s))), "total_registered"(str(acr_observer__obssummary_total_registered(s))), "total_messages"(str(acr_observer__obssummary_total_messages(s))), "total_events"(str(acr_observer__obssummary_total_events(s))), "event_count"(str(acr_observer__obssummary_event_count(s))), "event_cap"(str(acr_observer__obssummary_event_cap(s))), "uptime_ms"(str(acr_observer__obssummary_uptime_ms(s))), "throughput_per_sec"(str(acr_observer__obssummary_throughput_per_sec(s))), "supervisors"(str(acr_observer__obssummary_supervisors(s))), "ws_clients"(str(acr_observer__obssummary_ws_clients(s))), "allow_kill"(("true" if al_truthy(allow_kill) else "false")))

# Serialize one ObsProcess record into a JSON object string with live uptime calculation.
# local
def acr_observer__process_to_json(p: AcrObserver__ObsProcess, now_ms: int) -> str:
    alive_p = al_eq(acr_observer__obsprocess_status(p), sym("alive"))
    end_ms = (now_ms if al_truthy(alive_p) else acr_observer__obsprocess_exited_ms(p))
    up0 = al_wrap((end_ms - acr_observer__obsprocess_registered_ms(p)))
    up_ms = (0 if (up0 < 0) else up0)
    return acr_observer__obs_json_object("id"(str(acr_observer__obsprocess_id(p))), "pid"(json_str(("pid#" + str(acr_observer__obsprocess_id(p))))), "name"(json_str(acr_observer__obsprocess_name(p))), "status"(json_str(("alive" if al_truthy(alive_p) else "dead"))), "role"(json_str(acr_observer__obsprocess_role(p))), "tags"(acr_observer__json_str_list_loop(acr_observer__obsprocess_tags(p), None)), "msg_count"(str(acr_observer__obsprocess_msg_count(p))), "latency_us"(str(acr_observer__obsprocess_latency_us(p))), "uptime_ms"(str(up_ms)), "registered_ms"(str(acr_observer__obsprocess_registered_ms(p))), "exited_ms"(str(acr_observer__obsprocess_exited_ms(p))), "exit_reason"(json_str(acr_observer__obsprocess_exit_reason(p))))

# Serialize a list of ObsProcess records into a JSON array string.
# local
def acr_observer__processes_to_json_loop(ps: list[AcrObserver__ObsProcess], now_ms: int, acc: list[str]) -> str:
    if (ps is None):
        return ("[" + acr_observer__join_str(reverse(acc), ",") + "]")
    else:
        return acr_observer__processes_to_json_loop(tail(ps), now_ms, cons(acr_observer__process_to_json(head(ps), now_ms), acc))

# Serialize one ObsEvent record into a JSON object string.
# local
def acr_observer__event_to_json(ev: AcrObserver__ObsEvent) -> str:
    return acr_observer__obs_json_object("seq"(str(acr_observer__obsevent_seq(ev))), "ts_ms"(str(acr_observer__obsevent_ts_ms(ev))), "kind"(json_str(acr_observer__obsevent_kind(ev))), "pid_id"(str(acr_observer__obsevent_pid_id(ev))), "name"(json_str(acr_observer__obsevent_name(ev))), "detail"(json_str(acr_observer__obsevent_detail(ev))), "latency_us"(str(acr_observer__obsevent_latency_us(ev))))

# Serialize a list of ObsEvent records into a JSON array string.
# local
def acr_observer__events_to_json_loop(evs: list[AcrObserver__ObsEvent], acc: list[str]) -> str:
    if (evs is None):
        return ("[" + acr_observer__join_str(reverse(acc), ",") + "]")
    else:
        return acr_observer__events_to_json_loop(tail(evs), cons(acr_observer__event_to_json(head(evs)), acc))

# Serialize child process references for a supervisor node as JSON objects.
# local
def acr_observer__sup_child_procs_json(child_ids: list[int], procs: dict[int, AcrObserver__ObsProcess], acc: list[str]) -> str:
    if (child_ids is None):
        return ("[" + acr_observer__join_str(reverse(acc), ",") + "]")
    else:
        cid = head(child_ids)
        item = (
            (
                lambda p:
                    bytes_concat(
                        [
                            "{\"id\":",
                            str(cid),
                            ",\"name\":",
                            json_str(acr_observer__obsprocess_name(p)),
                            ",\"status\":",
                            json_str(("alive" if al_eq(acr_observer__obsprocess_status(p), sym("alive")) else "dead")),
                            ",\"role\":",
                            json_str(acr_observer__obsprocess_role(p)),
                            "}"
                        ]
                    )
            )(procs.get(cid))
            if (cid in procs)
            else bytes_concat(
                [
                    "{\"id\":",
                    str(cid),
                    ",\"name\":",
                    json_str(("actor#" + str(cid))),
                    ",\"status\":\"unknown\",\"role\":\"actor\"}"
                ]
            )
        )
        return acr_observer__sup_child_procs_json(tail(child_ids), procs, cons(item, acc))

# Filter supervisor nodes whose parent-id equals target-parent.
# local
def acr_observer__filter_child_sups(nodes: list[AcrObserver__ObsSupNode], target_parent: int, acc: list[AcrObserver__ObsSupNode]) -> list[AcrObserver__ObsSupNode]:
    if (nodes is None):
        return reverse(acc)
    else:
        n = head(nodes)
        if al_num_eq(acr_observer__obssupnode_parent_id(n), target_parent):
            return acr_observer__filter_child_sups(tail(nodes), target_parent, cons(n, acc))
        else:
            return acr_observer__filter_child_sups(tail(nodes), target_parent, acc)

# Serialize one supervisor node and its nested sub-supervisors (bounded depth for cycle safety).
# local
def acr_observer__sup_node_to_json(node: AcrObserver__ObsSupNode, all_sups: list[AcrObserver__ObsSupNode], procs: dict[int, AcrObserver__ObsProcess], depth: int) -> str:
    sub_sups = (
        None
        if (depth <= 0)
        else acr_observer__filter_child_sups(all_sups, acr_observer__obssupnode_id(node), None)
    )
    sub_json = acr_observer__sup_list_to_json(sub_sups, all_sups, procs, al_wrap((depth - 1)), None)
    return bytes_concat(
        [
            "{\"id\":",
            str(acr_observer__obssupnode_id(node)),
            ",\"pid\":",
            json_str(("sup#" + str(acr_observer__obssupnode_id(node)))),
            ",\"name\":",
            json_str(acr_observer__obssupnode_name(node)),
            ",\"strategy\":",
            json_str(acr_observer__obssupnode_strategy(node)),
            ",\"parent_id\":",
            str(acr_observer__obssupnode_parent_id(node)),
            ",\"restarts\":",
            str(acr_observer__obssupnode_restarts(node)),
            ",\"health\":",
            json_str(acr_observer__obssupnode_health(node)),
            ",\"children\":",
            acr_observer__sup_child_procs_json(acr_observer__obssupnode_children(node), procs, None),
            ",\"sub_supervisors\":",
            sub_json,
            "}"
        ]
    )

# Serialize a list of supervisor nodes into a JSON array string.
# local
def acr_observer__sup_list_to_json(nodes: list[AcrObserver__ObsSupNode], all_sups: list[AcrObserver__ObsSupNode], procs: dict[int, AcrObserver__ObsProcess], depth: int, acc: list[str]) -> str:
    if (nodes is None):
        return ("[" + acr_observer__join_str(reverse(acc), ",") + "]")
    else:
        return acr_observer__sup_list_to_json(tail(nodes), all_sups, procs, depth, cons(acr_observer__sup_node_to_json(head(nodes), all_sups, procs, depth), acc))

# Serialize the full supervisor topology starting from root supervisors (parent-id == 0).
# local
def acr_observer__tree_to_json(st: AcrObserver__ObsState) -> str:
    all_sups = acr_observer__state_supervisors(st)
    roots = acr_observer__filter_child_sups(all_sups, 0, None)
    return acr_observer__sup_list_to_json(roots, all_sups, acr_observer__obsstate_procs(st), 16, None)

# Serialize a full live snapshot JSON object for WebSocket initial sync and dashboard refresh.
# local
def acr_observer__snapshot_to_json(st: AcrObserver__ObsState, now_ms: int) -> str:
    opts = acr_observer__obsstate_opts(st)
    sum_2 = acr_observer__compute_summary(st, now_ms)
    ps = acr_observer__state_processes(st)
    evs = acr_observer__ring_to_list(acr_observer__obsstate_ring(st))
    return bytes_concat(
        [
            "{\"type\":\"snapshot\",\"summary\":",
            acr_observer__summary_to_json(sum_2, acr_observer__obsopts_node_name(opts), acr_observer__obsopts_allow_kill(opts)),
            ",\"processes\":",
            acr_observer__processes_to_json_loop(ps, now_ms, None),
            ",\"tree\":",
            acr_observer__tree_to_json(st),
            ",\"events\":",
            acr_observer__events_to_json_loop(evs, None),
            "}"
        ]
    )

# Safely send a command to a WS pusher actor, catching mailbox-full errors without crashing engine.
# local
# !caps: (!actors !try)
def acr_observer__try_send_ws(sub: Pid[AcrObserver__WsSubCmd], msg: AcrObserver__WsSubCmd) -> bool:
    r = xa_try((lambda : (send(sub, msg), True)[-1]))
    return (vecp(r) and al_eq(al_at(r, 0), sym("ok")))

# Safely send a reply to an RPC caller without letting a full caller mailbox crash the engine.
# local
# !caps: (!actors !try)
def acr_observer__try_send_reply(reply_to: Pid[AcrObserver__ObsReply], rep: AcrObserver__ObsReply) -> bool:
    r = xa_try((lambda : (send(reply_to, rep), True)[-1]))
    return (vecp(r) and al_eq(al_at(r, 0), sym("ok")))

# Safely send a command to the observer engine actor, returning nil if send raises.
# local
# !caps: (!actors !try)
def acr_observer__try_send_engine(engine: Pid[AcrObserver__ObsCmd], cmd: AcrObserver__ObsCmd) -> bool:
    r = xa_try((lambda : (send(engine, cmd), True)[-1]))
    return (vecp(r) and al_eq(al_at(r, 0), sym("ok")))

# Non-blocking bounded broadcast to WS subscribers: drops past 64 in-flight and auto-detaches failed sends.
# local
# !caps: (!actors !try)
def acr_observer__ws_broadcast_loop(keys: list[AcrObserver__ObsPidKey], subs: dict[AcrObserver__ObsPidKey, tuple[Pid[AcrObserver__WsSubCmd], int]], payload: str) -> dict[AcrObserver__ObsPidKey, tuple[Pid[AcrObserver__WsSubCmd], int]]:
    if (keys is None):
        return subs
    else:
        k = head(keys)
        if (not (k in subs)):
            return acr_observer__ws_broadcast_loop(tail(keys), subs, payload)
        else:
            ent = subs.get(k)
            sub = head(ent)
            inflight = tail(ent)
            if (inflight >= 64):
                return acr_observer__ws_broadcast_loop(tail(keys), subs, payload)
            elif al_truthy(acr_observer__try_send_ws(sub, AcrObserver__WsPushJson(payload))):
                return acr_observer__ws_broadcast_loop(tail(keys), map_put(subs, k, cons(sub, al_wrap((inflight + 1)))), payload)
            else:
                return acr_observer__ws_broadcast_loop(tail(keys), map_del(subs, k), payload)

# Broadcast a newly recorded event to all WS clients, returning the updated subscriber map.
# local
# !caps: (!actors !try)
def acr_observer__broadcast_event(st: AcrObserver__ObsState, ev: AcrObserver__ObsEvent) -> AcrObserver__ObsState:
    subs = acr_observer__obsstate_ws_subs(st)
    if al_num_eq(al_len(subs), 0):
        return st
    else:
        subs1 = acr_observer__ws_broadcast_loop(map_keys(subs), subs, ("{\"type\":\"event\",\"event\":" + acr_observer__event_to_json(ev) + "}"))
        return acr_observer__obsstate_with_ws_subs(st, subs1)

# Send WsSubStop to all attached WebSocket subscriber actors during observer shutdown.
# local
# !caps: (!actors !try)
def acr_observer__ws_stop_all_loop(keys: list[AcrObserver__ObsPidKey], subs: dict[AcrObserver__ObsPidKey, tuple[Pid[AcrObserver__WsSubCmd], int]]) -> bool:
    if (keys is None):
        return True
    else:
        if (head(keys) in subs):
            acr_observer__try_send_ws(head(subs.get(head(keys))), AcrObserver__WsSubStop())
        return acr_observer__ws_stop_all_loop(tail(keys), subs)

# Safely send a control message to a per-target watch/kill proxy actor without crashing the engine.
# local
# !caps: (!actors !try)
def acr_observer__try_send_proxy(px: Pid[AcrObserver__ObsProxyCmd], cmd: AcrObserver__ObsProxyCmd) -> bool:
    r = xa_try((lambda : (send(px, cmd), True)[-1]))
    return (vecp(r) and al_eq(al_at(r, 0), sym("ok")))

# Active typed watcher/kill proxy loop: relays target DOWN/exit notices to engine and 'kill on request.
# local
# !caps: !actors
def acr_observer__obs_proxy_armed[M](target: Pid[M], engine: Pid[AcrObserver__ObsCmd], key: AcrObserver__ObsPidKey, mref: int) -> str:
    __xar_msg = recv()  # recv-match
    match __xar_msg:
        case AcrObserver__ObsProxyKill():
            sup.exit_actor(target, sym("kill"))
            return acr_observer__obs_proxy_armed(target, engine, key, mref)
        case AcrObserver__ObsProxyStop():
            if (mref > 0):
                acr_observer____acr_rt_demonitor(mref)
            return sym("stopped")
        case [_xa_m0, p, reason] if (_xa_m0 == sym("down") and (al_equal(p, target) and symbolp(reason))):
            send(engine, AcrObserver__ObsTargetDown(key, reason))
            return sym("target-down")
        case [_xa_m0, p, reason] if (_xa_m0 == sym("exit") and (al_equal(p, target) and symbolp(reason))):
            send(engine, AcrObserver__ObsTargetDown(key, reason))
            return sym("target-down")
        case [_xa_m0, _ref, p, reason] if (_xa_m0 == sym(":down") and (al_equal(p, target) and symbolp(reason))):
            send(engine, AcrObserver__ObsTargetDown(key, reason))
            return sym("target-down")
        case [_xa_m0, p, _] if (_xa_m0 == sym("down") and al_equal(p, engine)):
            if (mref > 0):
                acr_observer____acr_rt_demonitor(mref)
            return sym("engine-down")

# Spawn a typed watcher/kill proxy for caller actor target: installs (monitor target) synchronously before
# returning (preventing 'noproc races on fast exits), then waits selectively for ObsProxyArm/ObsProxyStop so
# any early 'down notice stays queued in the proxy until the engine commits registration.
# local
# !caps: !actors
def acr_observer__spawn_target_proxy[M](target: Pid[M], router: Pid[AcrObserver__ObsCmd], key: AcrObserver__ObsPidKey) -> Pid[AcrObserver__ObsProxyCmd]:
    caller: Pid[AcrObserver__ObsProxyAck] = self()
    px: Pid[AcrObserver__ObsProxyCmd] = spawn(
        (lambda : (
            lambda mr:
                (monitor(router), send(caller, AcrObserver__ObsProxyReady(self())), (
                    lambda mref:
                        (
                            lambda __xar_m:
                                (
                                    (lambda engine: (monitor(engine), acr_observer__obs_proxy_armed(target, engine, key, mref))[-1])(__xar_m.engine)
                                    if isinstance(__xar_m, AcrObserver__ObsProxyArm)
                                    else (
                                        ((acr_observer____acr_rt_demonitor(mref) if (mref > 0) else None), sym("stopped"))[-1]
                                        if isinstance(__xar_m, AcrObserver__ObsProxyStop)
                                        else (
                                            (lambda p: ((acr_observer____acr_rt_demonitor(mref) if (mref > 0) else None), sym("router-down"))[-1])(head(tail(__xar_m)))
                                            if ((is_pair(__xar_m) and al_equal(head(__xar_m), sym("down")) and (is_pair(tail(__xar_m)) and True and (is_pair(tail(tail(__xar_m))) and True and (tail(tail(tail(__xar_m))) is None)))) and (lambda p: al_equal(p, router))(head(tail(__xar_m))))
                                            else None
                                        )
                                    )
                                )
                        )(recv())
                )((al_wrap((mr + 0)) if numberp(mr) else 0)))[-1]
        )(monitor(target))),
        None
    )
    __xar_msg = recv_timeout(5000)  # recv-match
    if __xar_msg is None:
        return px
    else:
        __xar_m = __xar_msg[1]
        match __xar_m:
            case AcrObserver__ObsProxyReady(p) if al_equal(p, px):
                return px

# Non-inlinable hook stub rewritten by src/xa_acr_pass.aln to (call.rt (sym rt_acr_demonitor) ref).
# Calls (self) so stock -O2 leaf inlining never eliminates the direct call site.
# local
# !caps: !actors
def acr_observer____acr_rt_demonitor(ref: int) -> bool:
    _s = self()
    if al_truthy(pidp(_s)):
        return al_bool((ref >= 0))
    else:
        return None

# Return t iff target is still referenced by processes, supervisors, or active WS subscribers.
# local
def acr_observer__target_still_tracked_p(st: AcrObserver__ObsState, target: AcrObserver__ObsPidKey) -> bool:
    return (
        al_bool((target in acr_observer__obsstate_pid_to_id(st))) or
        (
            al_bool((target in acr_observer__obsstate_sup_pid_to_id(st))) or
            al_bool((target in acr_observer__obsstate_ws_subs(st)))
        )
    )

# Install at most one active watch proxy for target; duplicate proxies are stopped immediately without monitoring.
# local
# !caps: (!actors !try)
def acr_observer__ensure_monitored(mon: dict[AcrObserver__ObsPidKey, Pid[AcrObserver__ObsProxyCmd]], target: AcrObserver__ObsPidKey, proxy: Pid[AcrObserver__ObsProxyCmd], engine: Pid[AcrObserver__ObsCmd]) -> dict[AcrObserver__ObsPidKey, Pid[AcrObserver__ObsProxyCmd]]:
    if (target in mon):
        acr_observer__try_send_proxy(proxy, AcrObserver__ObsProxyStop())
        return mon
    else:
        acr_observer__try_send_proxy(proxy, AcrObserver__ObsProxyArm(engine))
        return map_put(mon, target, proxy)

# Release the watch proxy for target cleanly (stops the proxy and removes its map entry).
# local
# !caps: (!actors !try)
def acr_observer__unwatch_target(mon: dict[AcrObserver__ObsPidKey, Pid[AcrObserver__ObsProxyCmd]], target: AcrObserver__ObsPidKey) -> dict[AcrObserver__ObsPidKey, Pid[AcrObserver__ObsProxyCmd]]:
    if (not (target in mon)):
        return mon
    else:
        acr_observer__try_send_proxy(mon.get(target), AcrObserver__ObsProxyStop())
        return map_del(mon, target)

# Stop all active watch proxies on observer engine shutdown.
# local
# !caps: (!actors !try)
def acr_observer__unwatch_all_loop(ks: list[AcrObserver__ObsPidKey], mon: dict[AcrObserver__ObsPidKey, Pid[AcrObserver__ObsProxyCmd]]) -> bool:
    if (ks is None):
        return True
    else:
        if (head(ks) in mon):
            acr_observer__try_send_proxy(mon.get(head(ks)), AcrObserver__ObsProxyStop())
        return acr_observer__unwatch_all_loop(tail(ks), mon)

# Handle a local/proxy/remote DOWN or exit notice for actors, supervisors, or WS subs.
# local
# !caps: (!io !actors !try)
def acr_observer__handle_down_notice(st: AcrObserver__ObsState, dead_pid: AcrObserver__ObsPidKey, reason: str) -> AcrObserver__ObsState:
    now_ms = acr_observer__elapsed_ms(acr_observer__obsstate_start_ns(st))
    rstr = acr_observer__reason_to_str(reason)
    is_crash = (al_bool((not al_eq(reason, sym("normal")))) and al_bool((not al_eq(reason, sym("shutdown")))))
    mon0 = acr_observer__obsstate_monitored(st)
    mon1 = acr_observer__unwatch_target(mon0, dead_pid)
    subs0 = acr_observer__obsstate_ws_subs(st)
    subs1 = (map_del(subs0, dead_pid) if (dead_pid in subs0) else subs0)
    st0 = acr_observer__obsstate_with_monitored(acr_observer__obsstate_with_ws_subs(st, subs1), mon1)
    p2id = acr_observer__obsstate_pid_to_id(st0)
    procs0 = acr_observer__obsstate_procs(st0)
    st1 = (
        (
            lambda id:
                (
                    (
                        lambda p:
                            (
                                lambda was_alive:
                                    (
                                        st0
                                        if (not al_truthy(was_alive))
                                        else (
                                            lambda p2:
                                                (
                                                    lambda dq:
                                                        (
                                                            lambda ev_kind:
                                                                (
                                                                    lambda pr:
                                                                        (
                                                                            lambda new_crashes:
                                                                                (
                                                                                    lambda next_st:
                                                                                        acr_observer__broadcast_event(next_st, tail(pr))
                                                                                )(acr_observer__make_obsstate(
                                                                                        acr_observer__obsstate_start_ns(st0),
                                                                                        acr_observer__obsstate_opts(st0),
                                                                                        acr_observer__obsstate_http_port(st0),
                                                                                        acr_observer__obsstate_my_node(st0),
                                                                                        acr_observer__obsstate_next_id(st0),
                                                                                        acr_observer__obsstate_next_sup_id(st0),
                                                                                        acr_observer__deadqueue_procs(dq),
                                                                                        acr_observer__deadqueue_p2id(dq),
                                                                                        mon1,
                                                                                        acr_observer__deadqueue_head(dq),
                                                                                        acr_observer__deadqueue_tail(dq),
                                                                                        acr_observer__deadqueue_count(dq),
                                                                                        acr_observer__deadqueue_q_len(dq),
                                                                                        acr_observer__obsstate_max_dead(st0),
                                                                                        acr_observer__obsstate_sups(st0),
                                                                                        acr_observer__obsstate_sup_pid_to_id(st0),
                                                                                        acr_observer__obsstate_sup_dead_head(st0),
                                                                                        acr_observer__obsstate_sup_dead_tail(st0),
                                                                                        acr_observer__obsstate_sup_dead_count(st0),
                                                                                        acr_observer__obsstate_sup_dead_q_len(st0),
                                                                                        acr_observer__obsstate_max_dead_sups(st0),
                                                                                        head(pr),
                                                                                        acr_observer__obsstate_total_messages(st0),
                                                                                        new_crashes,
                                                                                        subs1
                                                                                    ))
                                                                        )((
                                                                                al_wrap((acr_observer__obsstate_crashes(st0) + 1))
                                                                                if al_truthy(is_crash)
                                                                                else acr_observer__obsstate_crashes(st0)
                                                                            ))
                                                                )(acr_observer__ring_push(acr_observer__obsstate_ring(st0), now_ms, ev_kind, id, acr_observer__obsprocess_name(p), rstr, 0))
                                                        )(("crash" if al_truthy(is_crash) else "exit"))
                                                )(acr_observer__evict_dead_loop(map_put(procs0, id, p2), p2id, acr_observer__obsstate_dead_head(st0), cons(id, acr_observer__obsstate_dead_tail(st0)), al_wrap((acr_observer__obsstate_dead_count(st0) + 1)), al_wrap((acr_observer__obsstate_dead_q_len(st0) + 1)), acr_observer__obsstate_max_dead(st0)))
                                        )(acr_observer__make_obsprocess(
                                                acr_observer__obsprocess_id(p),
                                                acr_observer__obsprocess_pid(p),
                                                acr_observer__obsprocess_name(p),
                                                sym("dead"),
                                                acr_observer__obsprocess_role(p),
                                                acr_observer__obsprocess_tags(p),
                                                acr_observer__obsprocess_msg_count(p),
                                                acr_observer__obsprocess_latency_us(p),
                                                acr_observer__obsprocess_registered_ms(p),
                                                now_ms,
                                                rstr
                                            ))
                                    )
                            )(al_eq(acr_observer__obsprocess_status(p), sym("alive")))
                    )(procs0.get(id))
                    if (id in procs0)
                    else st0
                )
        )(p2id.get(dead_pid))
        if (dead_pid in p2id)
        else st0
    )
    sp2id = acr_observer__obsstate_sup_pid_to_id(st1)
    sups0 = acr_observer__obsstate_sups(st1)
    if (dead_pid in sp2id):
        sid = sp2id.get(dead_pid)
        if (sid in sups0):
            sn = sups0.get(sid)
            if al_equal(acr_observer__obssupnode_health(sn), "dead"):
                return st1
            else:
                sn2 = acr_observer__obssupnode_with_health(sn, "dead")
                sdq = acr_observer__evict_dead_sups_loop(map_put(sups0, sid, sn2), sp2id, acr_observer__obsstate_sup_dead_head(st1), cons(sid, acr_observer__obsstate_sup_dead_tail(st1)), al_wrap((acr_observer__obsstate_sup_dead_count(st1) + 1)), al_wrap((acr_observer__obsstate_sup_dead_q_len(st1) + 1)), acr_observer__obsstate_max_dead_sups(st1))
                pr = acr_observer__ring_push(acr_observer__obsstate_ring(st1), now_ms, ("crash" if al_truthy(is_crash) else "exit"), sid, acr_observer__obssupnode_name(sn), ("supervisor:" + rstr), 0)
                next_st = acr_observer__make_obsstate(
                    acr_observer__obsstate_start_ns(st1),
                    acr_observer__obsstate_opts(st1),
                    acr_observer__obsstate_http_port(st1),
                    acr_observer__obsstate_my_node(st1),
                    acr_observer__obsstate_next_id(st1),
                    acr_observer__obsstate_next_sup_id(st1),
                    acr_observer__obsstate_procs(st1),
                    acr_observer__obsstate_pid_to_id(st1),
                    acr_observer__obsstate_monitored(st1),
                    acr_observer__obsstate_dead_head(st1),
                    acr_observer__obsstate_dead_tail(st1),
                    acr_observer__obsstate_dead_count(st1),
                    acr_observer__obsstate_dead_q_len(st1),
                    acr_observer__obsstate_max_dead(st1),
                    acr_observer__supdeadqueue_sups(sdq),
                    acr_observer__supdeadqueue_sp2id(sdq),
                    acr_observer__supdeadqueue_head(sdq),
                    acr_observer__supdeadqueue_tail(sdq),
                    acr_observer__supdeadqueue_count(sdq),
                    acr_observer__supdeadqueue_q_len(sdq),
                    acr_observer__obsstate_max_dead_sups(st1),
                    head(pr),
                    acr_observer__obsstate_total_messages(st1),
                    acr_observer__obsstate_crashes(st1),
                    acr_observer__obsstate_ws_subs(st1)
                )
                return acr_observer__broadcast_event(next_st, tail(pr))
        else:
            return st1
    else:
        return st1

# Handle ObsReg: assign/update process entry, deduplicate watches, preserve dead status on re-reg.
# local
# !caps: (!io !actors !try)
def acr_observer__handle_reg(st: AcrObserver__ObsState, reply_to: Pid[AcrObserver__ObsReply], ref: int, target: AcrObserver__ObsPidKey, proxy: Pid[AcrObserver__ObsProxyCmd], name: str, role: str, tags: list[str]) -> AcrObserver__ObsState:
    now_ms = acr_observer__elapsed_ms(acr_observer__obsstate_start_ns(st))
    p2id = acr_observer__obsstate_pid_to_id(st)
    procs0 = acr_observer__obsstate_procs(st)
    existing = al_bool((target in p2id))
    id = (p2id.get(target) if al_truthy(existing) else acr_observer__obsstate_next_id(st))
    next_id = (acr_observer__obsstate_next_id(st) if al_truthy(existing) else al_wrap((id + 1)))
    old_p = (procs0.get(id) if (al_truthy(existing) and (id in procs0)) else None)
    was_dead = (
        al_bool((not (old_p is None))) and
        al_bool((not al_eq(acr_observer__obsprocess_status(old_p), sym("alive"))))
    )
    proc = (
        acr_observer__make_obsprocess(
            id,
            target,
            name,
            sym("dead"),
            role,
            tags,
            acr_observer__obsprocess_msg_count(old_p),
            acr_observer__obsprocess_latency_us(old_p),
            acr_observer__obsprocess_registered_ms(old_p),
            acr_observer__obsprocess_exited_ms(old_p),
            acr_observer__obsprocess_exit_reason(old_p)
        )
        if al_truthy(was_dead)
        else acr_observer__make_obsprocess(id, target, name, sym("alive"), role, tags, 0, 0, now_ms, 0, "")
    )
    mon1 = (
        (acr_observer__try_send_proxy(proxy, AcrObserver__ObsProxyStop()), acr_observer__obsstate_monitored(st))[-1]
        if al_truthy(was_dead)
        else acr_observer__ensure_monitored(acr_observer__obsstate_monitored(st), target, proxy, self())
    )
    pr = acr_observer__ring_push(acr_observer__obsstate_ring(st), now_ms, "register", id, name, role, 0)
    st1 = acr_observer__make_obsstate(
        acr_observer__obsstate_start_ns(st),
        acr_observer__obsstate_opts(st),
        acr_observer__obsstate_http_port(st),
        acr_observer__obsstate_my_node(st),
        next_id,
        acr_observer__obsstate_next_sup_id(st),
        map_put(procs0, id, proc),
        map_put(p2id, target, id),
        mon1,
        acr_observer__obsstate_dead_head(st),
        acr_observer__obsstate_dead_tail(st),
        acr_observer__obsstate_dead_count(st),
        acr_observer__obsstate_dead_q_len(st),
        acr_observer__obsstate_max_dead(st),
        acr_observer__obsstate_sups(st),
        acr_observer__obsstate_sup_pid_to_id(st),
        acr_observer__obsstate_sup_dead_head(st),
        acr_observer__obsstate_sup_dead_tail(st),
        acr_observer__obsstate_sup_dead_count(st),
        acr_observer__obsstate_sup_dead_q_len(st),
        acr_observer__obsstate_max_dead_sups(st),
        head(pr),
        acr_observer__obsstate_total_messages(st),
        acr_observer__obsstate_crashes(st),
        acr_observer__obsstate_ws_subs(st)
    )
    next_st = acr_observer__broadcast_event(st1, tail(pr))
    acr_observer__try_send_reply(reply_to, AcrObserver__ObsIdReply(ref, id))
    return next_st

# Handle ObsUnreg: remove target from registry, compact dead queue, and release runtime watch if unused.
# local
# !caps: (!io !actors !try)
def acr_observer__handle_unreg(st: AcrObserver__ObsState, reply_to: Pid[AcrObserver__ObsReply], ref: int, target: AcrObserver__ObsPidKey) -> AcrObserver__ObsState:
    p2id = acr_observer__obsstate_pid_to_id(st)
    if (not (target in p2id)):
        acr_observer__try_send_reply(reply_to, AcrObserver__ObsAck(ref, None))
        return st
    else:
        now_ms = acr_observer__elapsed_ms(acr_observer__obsstate_start_ns(st))
        id = p2id.get(target)
        procs0 = acr_observer__obsstate_procs(st)
        has_p = al_bool((id in procs0))
        old_p = (procs0.get(id) if al_truthy(has_p) else None)
        pname = ("" if (old_p is None) else acr_observer__obsprocess_name(old_p))
        was_dead = (
            al_bool((not (old_p is None))) and
            al_bool((not al_eq(acr_observer__obsprocess_status(old_p), sym("alive"))))
        )
        dc1 = (
            al_wrap((acr_observer__obsstate_dead_count(st) - 1))
            if (al_truthy(was_dead) and (acr_observer__obsstate_dead_count(st) > 0))
            else acr_observer__obsstate_dead_count(st)
        )
        procs1 = (map_del(procs0, id) if al_truthy(has_p) else procs0)
        p2id1 = map_del(p2id, target)
        dq = acr_observer__compact_dead_queue(procs1, p2id1, acr_observer__obsstate_dead_head(st), acr_observer__obsstate_dead_tail(st), dc1, acr_observer__obsstate_dead_q_len(st), acr_observer__obsstate_max_dead(st))
        still_tracked = (
            al_bool((target in acr_observer__obsstate_sup_pid_to_id(st))) or
            al_bool((target in acr_observer__obsstate_ws_subs(st)))
        )
        mon1 = (
            acr_observer__obsstate_monitored(st)
            if al_truthy(still_tracked)
            else acr_observer__unwatch_target(acr_observer__obsstate_monitored(st), target)
        )
        pr = acr_observer__ring_push(acr_observer__obsstate_ring(st), now_ms, "unregister", id, pname, "unregistered", 0)
        st1 = acr_observer__make_obsstate(
            acr_observer__obsstate_start_ns(st),
            acr_observer__obsstate_opts(st),
            acr_observer__obsstate_http_port(st),
            acr_observer__obsstate_my_node(st),
            acr_observer__obsstate_next_id(st),
            acr_observer__obsstate_next_sup_id(st),
            acr_observer__deadqueue_procs(dq),
            acr_observer__deadqueue_p2id(dq),
            mon1,
            acr_observer__deadqueue_head(dq),
            acr_observer__deadqueue_tail(dq),
            acr_observer__deadqueue_count(dq),
            acr_observer__deadqueue_q_len(dq),
            acr_observer__obsstate_max_dead(st),
            acr_observer__obsstate_sups(st),
            acr_observer__obsstate_sup_pid_to_id(st),
            acr_observer__obsstate_sup_dead_head(st),
            acr_observer__obsstate_sup_dead_tail(st),
            acr_observer__obsstate_sup_dead_count(st),
            acr_observer__obsstate_sup_dead_q_len(st),
            acr_observer__obsstate_max_dead_sups(st),
            head(pr),
            acr_observer__obsstate_total_messages(st),
            acr_observer__obsstate_crashes(st),
            acr_observer__obsstate_ws_subs(st)
        )
        next_st = acr_observer__broadcast_event(st1, tail(pr))
        acr_observer__try_send_reply(reply_to, AcrObserver__ObsAck(ref, True))
        return next_st

# Handle ObsMetric: update message count and latency sample for target actor and global counter.
# local
# !caps: (!io !actors !try)
def acr_observer__handle_metric(st: AcrObserver__ObsState, reply_to: Pid[AcrObserver__ObsReply], ref: int, target: AcrObserver__ObsPidKey, msg_delta: int, latency_us: int) -> AcrObserver__ObsState:
    p2id = acr_observer__obsstate_pid_to_id(st)
    if (not (target in p2id)):
        acr_observer__try_send_reply(reply_to, AcrObserver__ObsAck(ref, None))
        return st
    else:
        id = p2id.get(target)
        procs0 = acr_observer__obsstate_procs(st)
        if (not (id in procs0)):
            acr_observer__try_send_reply(reply_to, AcrObserver__ObsAck(ref, None))
            return st
        else:
            p = procs0.get(id)
            delta = (0 if (msg_delta < 0) else msg_delta)
            lat = (0 if (latency_us < 0) else latency_us)
            p2 = acr_observer__make_obsprocess(
                acr_observer__obsprocess_id(p),
                acr_observer__obsprocess_pid(p),
                acr_observer__obsprocess_name(p),
                acr_observer__obsprocess_status(p),
                acr_observer__obsprocess_role(p),
                acr_observer__obsprocess_tags(p),
                al_wrap((acr_observer__obsprocess_msg_count(p) + delta)),
                (lat if (lat > 0) else acr_observer__obsprocess_latency_us(p)),
                acr_observer__obsprocess_registered_ms(p),
                acr_observer__obsprocess_exited_ms(p),
                acr_observer__obsprocess_exit_reason(p)
            )
            next_st = acr_observer__obsstate_with_total_messages(
                acr_observer__obsstate_with_procs(st, map_put(procs0, id, p2)),
                al_wrap((acr_observer__obsstate_total_messages(st) + delta))
            )
            acr_observer__try_send_reply(reply_to, AcrObserver__ObsAck(ref, True))
            return next_st

# Handle ObsRecordEvent: append a custom trace or latency event to the bounded ring buffer.
# local
# !caps: (!io !actors !try)
def acr_observer__handle_record_event(st: AcrObserver__ObsState, reply_to: Pid[AcrObserver__ObsReply], ref: int, kind: str, pid_id: int, name: str, detail: str, latency_us: int) -> AcrObserver__ObsState:
    now_ms = acr_observer__elapsed_ms(acr_observer__obsstate_start_ns(st))
    pr = acr_observer__ring_push(acr_observer__obsstate_ring(st), now_ms, kind, pid_id, name, detail, latency_us)
    next_st = acr_observer__broadcast_event(acr_observer__obsstate_with_ring(st, head(pr)), tail(pr))
    acr_observer__try_send_reply(reply_to, AcrObserver__ObsIdReply(ref, acr_observer__obsevent_seq(tail(pr))))
    return next_st

# Handle ObsRegSup: register or update a supervisor node, deduplicate watches, preserve dead status on re-reg.
# local
# !caps: (!io !actors !try)
def acr_observer__handle_reg_sup(st: AcrObserver__ObsState, reply_to: Pid[AcrObserver__ObsReply], ref: int, sup_pid: AcrObserver__ObsPidKey, proxy: Pid[AcrObserver__ObsProxyCmd], name: str, strategy: str, parent_id: int, children: list[int], restarts: int, health: str) -> AcrObserver__ObsState:
    now_ms = acr_observer__elapsed_ms(acr_observer__obsstate_start_ns(st))
    sp2id = acr_observer__obsstate_sup_pid_to_id(st)
    sups0 = acr_observer__obsstate_sups(st)
    existing = al_bool((sup_pid in sp2id))
    sid = (sp2id.get(sup_pid) if al_truthy(existing) else acr_observer__obsstate_next_sup_id(st))
    next_sid = (acr_observer__obsstate_next_sup_id(st) if al_truthy(existing) else al_wrap((sid + 1)))
    old_sn = (sups0.get(sid) if (al_truthy(existing) and (sid in sups0)) else None)
    was_dead = (al_bool((not (old_sn is None))) and al_equal(acr_observer__obssupnode_health(old_sn), "dead"))
    node = acr_observer__make_obssupnode(
        sid,
        sup_pid,
        name,
        strategy,
        parent_id,
        children,
        restarts,
        ("dead" if al_truthy(was_dead) else health)
    )
    mon1 = (
        (acr_observer__try_send_proxy(proxy, AcrObserver__ObsProxyStop()), acr_observer__obsstate_monitored(st))[-1]
        if al_truthy(was_dead)
        else acr_observer__ensure_monitored(acr_observer__obsstate_monitored(st), sup_pid, proxy, self())
    )
    pr = acr_observer__ring_push(acr_observer__obsstate_ring(st), now_ms, "supervisor", sid, name, strategy, 0)
    st1 = acr_observer__make_obsstate(
        acr_observer__obsstate_start_ns(st),
        acr_observer__obsstate_opts(st),
        acr_observer__obsstate_http_port(st),
        acr_observer__obsstate_my_node(st),
        acr_observer__obsstate_next_id(st),
        next_sid,
        acr_observer__obsstate_procs(st),
        acr_observer__obsstate_pid_to_id(st),
        mon1,
        acr_observer__obsstate_dead_head(st),
        acr_observer__obsstate_dead_tail(st),
        acr_observer__obsstate_dead_count(st),
        acr_observer__obsstate_dead_q_len(st),
        acr_observer__obsstate_max_dead(st),
        map_put(sups0, sid, node),
        map_put(sp2id, sup_pid, sid),
        acr_observer__obsstate_sup_dead_head(st),
        acr_observer__obsstate_sup_dead_tail(st),
        acr_observer__obsstate_sup_dead_count(st),
        acr_observer__obsstate_sup_dead_q_len(st),
        acr_observer__obsstate_max_dead_sups(st),
        head(pr),
        acr_observer__obsstate_total_messages(st),
        acr_observer__obsstate_crashes(st),
        acr_observer__obsstate_ws_subs(st)
    )
    next_st = acr_observer__broadcast_event(st1, tail(pr))
    acr_observer__try_send_reply(reply_to, AcrObserver__ObsIdReply(ref, sid))
    return next_st

# Handle ObsUnregSup: remove a supervisor node, compact dead-sup queue, and release runtime watch if unused.
# local
# !caps: (!io !actors !try)
def acr_observer__handle_unreg_sup(st: AcrObserver__ObsState, reply_to: Pid[AcrObserver__ObsReply], ref: int, sup_pid: AcrObserver__ObsPidKey) -> AcrObserver__ObsState:
    sp2id = acr_observer__obsstate_sup_pid_to_id(st)
    if (not (sup_pid in sp2id)):
        acr_observer__try_send_reply(reply_to, AcrObserver__ObsAck(ref, None))
        return st
    else:
        now_ms = acr_observer__elapsed_ms(acr_observer__obsstate_start_ns(st))
        sid = sp2id.get(sup_pid)
        sups0 = acr_observer__obsstate_sups(st)
        has_sn = al_bool((sid in sups0))
        old_sn = (sups0.get(sid) if al_truthy(has_sn) else None)
        sname = ("" if (old_sn is None) else acr_observer__obssupnode_name(old_sn))
        was_dead = (al_bool((not (old_sn is None))) and al_equal(acr_observer__obssupnode_health(old_sn), "dead"))
        sdc1 = (
            al_wrap((acr_observer__obsstate_sup_dead_count(st) - 1))
            if (al_truthy(was_dead) and (acr_observer__obsstate_sup_dead_count(st) > 0))
            else acr_observer__obsstate_sup_dead_count(st)
        )
        sups1 = (map_del(sups0, sid) if al_truthy(has_sn) else sups0)
        sp2id1 = map_del(sp2id, sup_pid)
        sdq = acr_observer__compact_dead_sup_queue(sups1, sp2id1, acr_observer__obsstate_sup_dead_head(st), acr_observer__obsstate_sup_dead_tail(st), sdc1, acr_observer__obsstate_sup_dead_q_len(st), acr_observer__obsstate_max_dead_sups(st))
        still_tracked = (
            al_bool((sup_pid in acr_observer__obsstate_pid_to_id(st))) or
            al_bool((sup_pid in acr_observer__obsstate_ws_subs(st)))
        )
        mon1 = (
            acr_observer__obsstate_monitored(st)
            if al_truthy(still_tracked)
            else acr_observer__unwatch_target(acr_observer__obsstate_monitored(st), sup_pid)
        )
        pr = acr_observer__ring_push(acr_observer__obsstate_ring(st), now_ms, "unregister-supervisor", sid, sname, "unregistered", 0)
        st1 = acr_observer__make_obsstate(
            acr_observer__obsstate_start_ns(st),
            acr_observer__obsstate_opts(st),
            acr_observer__obsstate_http_port(st),
            acr_observer__obsstate_my_node(st),
            acr_observer__obsstate_next_id(st),
            acr_observer__obsstate_next_sup_id(st),
            acr_observer__obsstate_procs(st),
            acr_observer__obsstate_pid_to_id(st),
            mon1,
            acr_observer__obsstate_dead_head(st),
            acr_observer__obsstate_dead_tail(st),
            acr_observer__obsstate_dead_count(st),
            acr_observer__obsstate_dead_q_len(st),
            acr_observer__obsstate_max_dead(st),
            acr_observer__supdeadqueue_sups(sdq),
            acr_observer__supdeadqueue_sp2id(sdq),
            acr_observer__supdeadqueue_head(sdq),
            acr_observer__supdeadqueue_tail(sdq),
            acr_observer__supdeadqueue_count(sdq),
            acr_observer__supdeadqueue_q_len(sdq),
            acr_observer__obsstate_max_dead_sups(st),
            head(pr),
            acr_observer__obsstate_total_messages(st),
            acr_observer__obsstate_crashes(st),
            acr_observer__obsstate_ws_subs(st)
        )
        next_st = acr_observer__broadcast_event(st1, tail(pr))
        acr_observer__try_send_reply(reply_to, AcrObserver__ObsAck(ref, True))
        return next_st

# Handle ObsRecordRestart: increment supervisor restart counter and append a restart event.
# local
# !caps: (!io !actors !try)
def acr_observer__handle_record_restart(st: AcrObserver__ObsState, reply_to: Pid[AcrObserver__ObsReply], ref: int, sup_id: int, detail: str) -> AcrObserver__ObsState:
    sups0 = acr_observer__obsstate_sups(st)
    if (not (sup_id in sups0)):
        acr_observer__try_send_reply(reply_to, AcrObserver__ObsAck(ref, None))
        return st
    else:
        now_ms = acr_observer__elapsed_ms(acr_observer__obsstate_start_ns(st))
        sn = sups0.get(sup_id)
        sn2 = acr_observer__obssupnode_with_restarts(sn, al_wrap((acr_observer__obssupnode_restarts(sn) + 1)))
        pr = acr_observer__ring_push(acr_observer__obsstate_ring(st), now_ms, "restart", sup_id, acr_observer__obssupnode_name(sn), detail, 0)
        st1 = acr_observer__obsstate_with_ring(
            acr_observer__obsstate_with_sups(st, map_put(sups0, sup_id, sn2)),
            head(pr)
        )
        next_st = acr_observer__broadcast_event(st1, tail(pr))
        acr_observer__try_send_reply(reply_to, AcrObserver__ObsAck(ref, True))
        return next_st

# Handle ObsKillById: enforce allow-kill, Origin match, and forbid killing main/remote/engine PIDs.
# local
# !caps: (!io !actors !try)
def acr_observer__handle_kill_by_id(st: AcrObserver__ObsState, reply_to: Pid[AcrObserver__ObsReply], ref: int, id: int, origin: str) -> AcrObserver__ObsState:
    if (not al_truthy(acr_observer__obsopts_allow_kill(acr_observer__obsstate_opts(st)))):
        acr_observer__try_send_reply(reply_to, AcrObserver__ObsKillReply(ref, 403, "{\"ok\":false,\"error\":\"kill_disabled\"}"))
        return st
    elif (not al_truthy(allowed_origin_p(origin, acr_observer__obsstate_http_port(st)))):
        acr_observer__try_send_reply(reply_to, AcrObserver__ObsKillReply(ref, 403, "{\"ok\":false,\"error\":\"forbidden_origin\"}"))
        return st
    elif (not (id in acr_observer__obsstate_procs(st))):
        acr_observer__try_send_reply(reply_to, AcrObserver__ObsKillReply(ref, 404, "{\"ok\":false,\"error\":\"not_found\"}"))
        return st
    else:
        p = acr_observer__obsstate_procs(st).get(id)
        target = acr_observer__obsprocess_pid(p)
        parts = acr_observer__parse_pid_parts(target)
        dst_node = head(parts)
        dst_local = tail(parts)
        my_node = acr_observer__obsstate_my_node(st)
        if (not al_eq(acr_observer__obsprocess_status(p), sym("alive"))):
            acr_observer__try_send_reply(reply_to, AcrObserver__ObsKillReply(ref, 409, "{\"ok\":false,\"error\":\"already_dead\"}"))
            return st
        elif ((dst_node > 0) and (not al_num_eq(dst_node, my_node))):
            acr_observer__try_send_reply(reply_to, AcrObserver__ObsKillReply(ref, 400, "{\"ok\":false,\"error\":\"cannot_kill_remote\"}"))
            return st
        elif al_num_eq(dst_local, 1):
            acr_observer__try_send_reply(reply_to, AcrObserver__ObsKillReply(ref, 403, "{\"ok\":false,\"error\":\"cannot_kill_main\"}"))
            return st
        elif al_equal(target, str(self())):
            acr_observer__try_send_reply(reply_to, AcrObserver__ObsKillReply(ref, 403, "{\"ok\":false,\"error\":\"cannot_kill_observer\"}"))
            return st
        else:
            now_ms = acr_observer__elapsed_ms(acr_observer__obsstate_start_ns(st))
            mon = acr_observer__obsstate_monitored(st)
            _k = (
                acr_observer__try_send_proxy(mon.get(target), AcrObserver__ObsProxyKill())
                if (target in mon)
                else None
            )
            pr = acr_observer__ring_push(acr_observer__obsstate_ring(st), now_ms, "kill", id, acr_observer__obsprocess_name(p), "api_kill", 0)
            next_st = acr_observer__broadcast_event(acr_observer__obsstate_with_ring(st, head(pr)), tail(pr))
            acr_observer__try_send_reply(reply_to, AcrObserver__ObsKillReply(
                ref,
                200,
                ("{\"ok\":true,\"killed_id\":" + str(id) + ",\"name\":" + json_str(acr_observer__obsprocess_name(p)) + "}")
            ))
            return next_st

# Main tail-recursive observer engine actor loop using recv-match TCO for O(1) stack.
# local
# !caps: (!io !actors !try)
def acr_observer__obs_engine_loop(st: AcrObserver__ObsState) -> str:
    __xar_msg = recv()  # recv-match
    match __xar_msg:
        case [_xa_m0, p, reason] if _xa_m0 == sym("down"):
            if (al_truthy(pidp(p)) and symbolp(reason)):
                return acr_observer__obs_engine_loop(acr_observer__handle_down_notice(st, str(p), reason))
            else:
                return acr_observer__obs_engine_loop(st)
        case [_xa_m0, p, reason] if _xa_m0 == sym("exit"):
            if (al_truthy(pidp(p)) and symbolp(reason)):
                return acr_observer__obs_engine_loop(acr_observer__handle_down_notice(st, str(p), reason))
            else:
                return acr_observer__obs_engine_loop(st)
        case [_xa_m0, _ref, p, reason] if _xa_m0 == sym(":down"):
            if (al_truthy(pidp(p)) and symbolp(reason)):
                return acr_observer__obs_engine_loop(acr_observer__handle_down_notice(st, str(p), reason))
            else:
                return acr_observer__obs_engine_loop(st)
        case AcrObserver__ObsTargetDown(target, reason):
            return acr_observer__obs_engine_loop(acr_observer__handle_down_notice(st, target, reason))
        case AcrObserver__ObsSetHttpPort(reply_to, ref, port):
            acr_observer__try_send_reply(reply_to, AcrObserver__ObsAck(ref, True))
            return acr_observer__obs_engine_loop(acr_observer__obsstate_with_http_port(st, port))
        case AcrObserver__ObsGetHttpPort(reply_to, ref):
            acr_observer__try_send_reply(reply_to, AcrObserver__ObsIdReply(ref, acr_observer__obsstate_http_port(st)))
            return acr_observer__obs_engine_loop(st)
        case AcrObserver__ObsReg(reply_to, ref, target, proxy, name, role, tags):
            return acr_observer__obs_engine_loop(acr_observer__handle_reg(st, reply_to, ref, target, proxy, name, role, tags))
        case AcrObserver__ObsUnreg(reply_to, ref, target):
            return acr_observer__obs_engine_loop(acr_observer__handle_unreg(st, reply_to, ref, target))
        case AcrObserver__ObsMetric(reply_to, ref, target, msg_delta, latency_us):
            return acr_observer__obs_engine_loop(acr_observer__handle_metric(st, reply_to, ref, target, msg_delta, latency_us))
        case AcrObserver__ObsRecordEvent(reply_to, ref, kind, pid_id, name, detail, latency_us):
            return acr_observer__obs_engine_loop(acr_observer__handle_record_event(st, reply_to, ref, kind, pid_id, name, detail, latency_us))
        case AcrObserver__ObsGetProcesses(reply_to, ref):
            acr_observer__try_send_reply(reply_to, AcrObserver__ObsProcessesReply(ref, acr_observer__state_processes(st)))
            return acr_observer__obs_engine_loop(st)
        case AcrObserver__ObsGetProcessInfo(reply_to, ref, target):
            p2id = acr_observer__obsstate_pid_to_id(st)
            if (target in p2id):
                id = p2id.get(target)
                acr_observer__try_send_reply(reply_to, AcrObserver__ObsProcInfoReply(
                    ref,
                    (acr_observer__obsstate_procs(st).get(id) if (id in acr_observer__obsstate_procs(st)) else None)
                ))
            else:
                acr_observer__try_send_reply(reply_to, AcrObserver__ObsProcInfoReply(ref, None))
            return acr_observer__obs_engine_loop(st)
        case AcrObserver__ObsGetSummary(reply_to, ref):
            now_ms = acr_observer__elapsed_ms(acr_observer__obsstate_start_ns(st))
            acr_observer__try_send_reply(reply_to, AcrObserver__ObsSummaryReply(ref, acr_observer__compute_summary(st, now_ms)))
            return acr_observer__obs_engine_loop(st)
        case AcrObserver__ObsGetInternals(reply_to, ref):
            acr_observer__try_send_reply(reply_to, AcrObserver__ObsInternalsReply(
                ref,
                acr_observer__make_obsinternals(
                    acr_observer__obsstate_dead_q_len(st),
                    acr_observer__obsstate_sup_dead_count(st),
                    acr_observer__obsstate_sup_dead_q_len(st),
                    al_len(acr_observer__obsstate_monitored(st))
                )
            ))
            return acr_observer__obs_engine_loop(st)
        case AcrObserver__ObsRegSup(reply_to, ref, sup_pid, proxy, name, strategy, parent_id, children, restarts, health):
            return acr_observer__obs_engine_loop(acr_observer__handle_reg_sup(st, reply_to, ref, sup_pid, proxy, name, strategy, parent_id, children, restarts, health))
        case AcrObserver__ObsUnregSup(reply_to, ref, sup_pid):
            return acr_observer__obs_engine_loop(acr_observer__handle_unreg_sup(st, reply_to, ref, sup_pid))
        case AcrObserver__ObsRecordRestart(reply_to, ref, sup_id, detail):
            return acr_observer__obs_engine_loop(acr_observer__handle_record_restart(st, reply_to, ref, sup_id, detail))
        case AcrObserver__ObsGetTree(reply_to, ref):
            acr_observer__try_send_reply(reply_to, AcrObserver__ObsTreeReply(ref, acr_observer__state_supervisors(st)))
            return acr_observer__obs_engine_loop(st)
        case AcrObserver__ObsGetEvents(reply_to, ref):
            acr_observer__try_send_reply(reply_to, AcrObserver__ObsEventsReply(ref, acr_observer__ring_to_list(acr_observer__obsstate_ring(st))))
            return acr_observer__obs_engine_loop(st)
        case AcrObserver__ObsGetSnapshotJson(reply_to, ref):
            now_ms = acr_observer__elapsed_ms(acr_observer__obsstate_start_ns(st))
            acr_observer__try_send_reply(reply_to, AcrObserver__ObsJsonReply(ref, acr_observer__snapshot_to_json(st, now_ms)))
            return acr_observer__obs_engine_loop(st)
        case AcrObserver__ObsGetSummaryJson(reply_to, ref):
            now_ms = acr_observer__elapsed_ms(acr_observer__obsstate_start_ns(st))
            opts = acr_observer__obsstate_opts(st)
            acr_observer__try_send_reply(reply_to, AcrObserver__ObsJsonReply(
                ref,
                acr_observer__summary_to_json(acr_observer__compute_summary(st, now_ms), acr_observer__obsopts_node_name(opts), acr_observer__obsopts_allow_kill(opts))
            ))
            return acr_observer__obs_engine_loop(st)
        case AcrObserver__ObsGetProcessesJson(reply_to, ref):
            now_ms = acr_observer__elapsed_ms(acr_observer__obsstate_start_ns(st))
            acr_observer__try_send_reply(reply_to, AcrObserver__ObsJsonReply(
                ref,
                acr_observer__processes_to_json_loop(acr_observer__state_processes(st), now_ms, None)
            ))
            return acr_observer__obs_engine_loop(st)
        case AcrObserver__ObsGetTreeJson(reply_to, ref):
            acr_observer__try_send_reply(reply_to, AcrObserver__ObsJsonReply(ref, acr_observer__tree_to_json(st)))
            return acr_observer__obs_engine_loop(st)
        case AcrObserver__ObsGetEventsJson(reply_to, ref):
            acr_observer__try_send_reply(reply_to, AcrObserver__ObsJsonReply(
                ref,
                acr_observer__events_to_json_loop(acr_observer__ring_to_list(acr_observer__obsstate_ring(st)), None)
            ))
            return acr_observer__obs_engine_loop(st)
        case AcrObserver__ObsKillById(reply_to, ref, id, origin):
            return acr_observer__obs_engine_loop(acr_observer__handle_kill_by_id(st, reply_to, ref, id, origin))
        case AcrObserver__ObsWsAttach(reply_to, ref, sub):
            subs0 = acr_observer__obsstate_ws_subs(st)
            sk = str(sub)
            already = al_bool((sk in subs0))
            mon1 = (
                acr_observer__obsstate_monitored(st)
                if al_truthy(already)
                else acr_observer__ensure_monitored(acr_observer__obsstate_monitored(st), sk, acr_observer__spawn_target_proxy(sub, self(), sk), self())
            )
            subs1 = (subs0 if al_truthy(already) else map_put(subs0, sk, cons(sub, 0)))
            next_st = acr_observer__obsstate_with_monitored(acr_observer__obsstate_with_ws_subs(st, subs1), mon1)
            acr_observer__try_send_reply(reply_to, AcrObserver__ObsAck(ref, True))
            return acr_observer__obs_engine_loop(next_st)
        case AcrObserver__ObsWsAck(sub):
            subs0 = acr_observer__obsstate_ws_subs(st)
            sk = str(sub)
            if (sk in subs0):
                ent = subs0.get(sk)
                n = tail(ent)
                return acr_observer__obs_engine_loop(acr_observer__obsstate_with_ws_subs(
                    st,
                    map_put(subs0, sk, cons(head(ent), (al_wrap((n - 1)) if (n > 0) else 0)))
                ))
            else:
                return acr_observer__obs_engine_loop(st)
        case AcrObserver__ObsWsDetach(sub):
            subs0 = acr_observer__obsstate_ws_subs(st)
            sk = str(sub)
            subs1 = (map_del(subs0, sk) if (sk in subs0) else subs0)
            st1 = acr_observer__obsstate_with_ws_subs(st, subs1)
            mon1 = (
                acr_observer__obsstate_monitored(st1)
                if al_truthy(acr_observer__target_still_tracked_p(st1, sk))
                else acr_observer__unwatch_target(acr_observer__obsstate_monitored(st1), sk)
            )
            return acr_observer__obs_engine_loop(acr_observer__obsstate_with_monitored(st1, mon1))
        case AcrObserver__ObsPushHttpPort(port):
            return acr_observer__obs_engine_loop(acr_observer__obsstate_with_http_port(st, port))
        case AcrObserver__ObsGetEngine(reply_to, ref):
            acr_observer__try_send_reply(reply_to, AcrObserver__ObsEngineReply(ref, self()))
            return acr_observer__obs_engine_loop(st)
        case AcrObserver__ObsRouterStop(reply_to, ref):
            acr_observer__try_send_reply(reply_to, AcrObserver__ObsAck(ref, None))
            return acr_observer__obs_engine_loop(st)
        case AcrObserver__ObsEngineUp(_):
            return acr_observer__obs_engine_loop(st)
        case AcrObserver__ObsShutdown(reply_to, ref):
            acr_observer__ws_stop_all_loop(map_keys(acr_observer__obsstate_ws_subs(st)), acr_observer__obsstate_ws_subs(st))
            acr_observer__unwatch_all_loop(map_keys(acr_observer__obsstate_monitored(st)), acr_observer__obsstate_monitored(st))
            acr_observer__try_send_reply(reply_to, AcrObserver__ObsAck(ref, True))
            return sym("shutdown")

# Supervised entry point for the observer engine actor; traps its supervisor's exit signals and announces
# itself to the router on every (re)start, so only the router ever sees restart handshakes.
# local
# !caps: (!io !actors !try)
def acr_observer__obs_engine_entry(router: Pid[AcrObserver__ObsCmd], start_ns: int, opts: AcrObserver__ObsOpts) -> str:
    _trap = sup.trap_exit(True)
    parts = acr_observer__parse_pid_parts(str(self()))
    my_node = (head(parts) if (head(parts) >= 0) else 0)
    send(router, AcrObserver__ObsEngineUp(self()))
    return acr_observer__obs_engine_loop(acr_observer__make_obsstate(
        start_ns,
        opts,
        0,
        my_node,
        1,
        1,
        {},
        {},
        {},
        None,
        None,
        0,
        0,
        512,
        {},
        {},
        None,
        None,
        0,
        0,
        256,
        acr_observer__make_empty_ring(acr_observer__obsopts_event_cap(opts)),
        0,
        0,
        {}
    ))

# Stop the engine supervisor (killing any live engine), acknowledge the caller, and end the router.
# local
# !caps: (!io !actors !try)
def acr_observer__router_stop(eng_sup: Pid[sup.Supctl], reply_to: Pid[AcrObserver__ObsReply], ref: int) -> str:
    send(eng_sup, cons(sym("stop"), cons(self(), None)))
    ok = (
        lambda __xar_msg:
            (
                None
                if (__xar_msg is None)
                else (
                    lambda __xar_m:
                        (
                            (lambda p: True)(head(tail(__xar_m)))
                            if ((is_pair(__xar_m) and al_equal(head(__xar_m), sym("sup-stopped")) and (is_pair(tail(__xar_m)) and True and (tail(tail(__xar_m)) is None))) and (lambda p: al_equal(p, eng_sup))(head(tail(__xar_m))))
                            else None
                        )
                )(__xar_msg[1])
            )
    )(recv_timeout(5000))
    acr_observer__try_send_reply(reply_to, AcrObserver__ObsAck(ref, ok))
    return sym("stopped")

# Adopt a newly (re)started engine: monitor it, replay the bound HTTP port, and resume forwarding.
# local
# !caps: (!io !actors !try)
def acr_observer__router_adopt(eng_sup: Pid[sup.Supctl], port: int, engine: Pid[AcrObserver__ObsCmd]) -> str:
    monitor(engine)
    if (port > 0):
        acr_observer__try_send_engine(engine, AcrObserver__ObsPushHttpPort(port))
    return acr_observer__router_loop(eng_sup, port, engine)

# No live engine (startup or restart in progress): answer stop, adopt the next engine, and drop notices,
# leaving every client command queued so it reaches the restarted engine instead of a dead pid.
# local
# !caps: (!io !actors !try)
def acr_observer__router_wait(eng_sup: Pid[sup.Supctl], port: int) -> str:
    __xar_msg = recv()  # recv-match
    match __xar_msg:
        case AcrObserver__ObsEngineUp(p):
            return acr_observer__router_adopt(eng_sup, port, p)
        case AcrObserver__ObsRouterStop(reply_to, ref):
            return acr_observer__router_stop(eng_sup, reply_to, ref)
        case [_xa_m0, _, _, _] if _xa_m0 == sym("sup-max-restarts"):
            return sym("engine-gone")
        case [_xa_m0, _, _] if _xa_m0 == sym("down"):
            return acr_observer__router_wait(eng_sup, port)
        case [_xa_m0, _, _] if _xa_m0 == sym("sup-ready"):
            return acr_observer__router_wait(eng_sup, port)
        case [_xa_m0, _, _] if _xa_m0 == sym("child-done"):
            return acr_observer__router_wait(eng_sup, port)
        case [_xa_m0, _, _, _, _] if _xa_m0 == sym("child-restarted"):
            return acr_observer__router_wait(eng_sup, port)

# Live engine: answer router-level requests, track the bound HTTP port, fall back to waiting when the
# engine dies, and forward every client ObsCmd with full static type safety (replies flow straight to caller).
# local
# !caps: (!io !actors !try)
def acr_observer__router_loop(eng_sup: Pid[sup.Supctl], port: int, engine: Pid[AcrObserver__ObsCmd]) -> str:
    __xar_msg = recv()  # recv-match
    match __xar_msg:
        case AcrObserver__ObsEngineUp(p):
            return acr_observer__router_adopt(eng_sup, port, p)
        case AcrObserver__ObsRouterStop(reply_to, ref):
            return acr_observer__router_stop(eng_sup, reply_to, ref)
        case AcrObserver__ObsGetEngine(reply_to, ref):
            acr_observer__try_send_reply(reply_to, AcrObserver__ObsEngineReply(ref, engine))
            return acr_observer__router_loop(eng_sup, port, engine)
        case AcrObserver__ObsSetHttpPort(reply_to, ref, p):
            acr_observer__try_send_engine(engine, AcrObserver__ObsSetHttpPort(reply_to, ref, p))
            return acr_observer__router_loop(eng_sup, p, engine)
        case [_xa_m0, p, _] if (_xa_m0 == sym("down") and al_equal(p, engine)):
            return acr_observer__router_wait(eng_sup, port)
        case [_xa_m0, _, _, _] if _xa_m0 == sym("sup-max-restarts"):
            return sym("engine-gone")
        case [_xa_m0, _, _] if _xa_m0 == sym("down"):
            return acr_observer__router_loop(eng_sup, port, engine)
        case [_xa_m0, _, _] if _xa_m0 == sym("sup-ready"):
            return acr_observer__router_loop(eng_sup, port, engine)
        case [_xa_m0, _, _] if _xa_m0 == sym("child-done"):
            return acr_observer__router_loop(eng_sup, port, engine)
        case [_xa_m0, _, _, _, _] if _xa_m0 == sym("child-restarted"):
            return acr_observer__router_loop(eng_sup, port, engine)
        case AcrObserver__ObsGetHttpPort(rt, r):
            acr_observer__try_send_engine(engine, AcrObserver__ObsGetHttpPort(rt, r))
            return acr_observer__router_loop(eng_sup, port, engine)
        case AcrObserver__ObsReg(rt, r, pk, px, nm, ro, tg):
            acr_observer__try_send_engine(engine, AcrObserver__ObsReg(rt, r, pk, px, nm, ro, tg))
            return acr_observer__router_loop(eng_sup, port, engine)
        case AcrObserver__ObsUnreg(rt, r, pk):
            acr_observer__try_send_engine(engine, AcrObserver__ObsUnreg(rt, r, pk))
            return acr_observer__router_loop(eng_sup, port, engine)
        case AcrObserver__ObsMetric(rt, r, pk, d, l):
            acr_observer__try_send_engine(engine, AcrObserver__ObsMetric(rt, r, pk, d, l))
            return acr_observer__router_loop(eng_sup, port, engine)
        case AcrObserver__ObsRecordEvent(rt, r, k, pid, nm, det, l):
            acr_observer__try_send_engine(engine, AcrObserver__ObsRecordEvent(rt, r, k, pid, nm, det, l))
            return acr_observer__router_loop(eng_sup, port, engine)
        case AcrObserver__ObsGetProcesses(rt, r):
            acr_observer__try_send_engine(engine, AcrObserver__ObsGetProcesses(rt, r))
            return acr_observer__router_loop(eng_sup, port, engine)
        case AcrObserver__ObsGetProcessInfo(rt, r, pk):
            acr_observer__try_send_engine(engine, AcrObserver__ObsGetProcessInfo(rt, r, pk))
            return acr_observer__router_loop(eng_sup, port, engine)
        case AcrObserver__ObsGetSummary(rt, r):
            acr_observer__try_send_engine(engine, AcrObserver__ObsGetSummary(rt, r))
            return acr_observer__router_loop(eng_sup, port, engine)
        case AcrObserver__ObsGetInternals(rt, r):
            acr_observer__try_send_engine(engine, AcrObserver__ObsGetInternals(rt, r))
            return acr_observer__router_loop(eng_sup, port, engine)
        case AcrObserver__ObsRegSup(rt, r, pk, px, nm, st, pid, ch, rs, hl):
            acr_observer__try_send_engine(engine, AcrObserver__ObsRegSup(rt, r, pk, px, nm, st, pid, ch, rs, hl))
            return acr_observer__router_loop(eng_sup, port, engine)
        case AcrObserver__ObsUnregSup(rt, r, pk):
            acr_observer__try_send_engine(engine, AcrObserver__ObsUnregSup(rt, r, pk))
            return acr_observer__router_loop(eng_sup, port, engine)
        case AcrObserver__ObsRecordRestart(rt, r, sid, det):
            acr_observer__try_send_engine(engine, AcrObserver__ObsRecordRestart(rt, r, sid, det))
            return acr_observer__router_loop(eng_sup, port, engine)
        case AcrObserver__ObsGetTree(rt, r):
            acr_observer__try_send_engine(engine, AcrObserver__ObsGetTree(rt, r))
            return acr_observer__router_loop(eng_sup, port, engine)
        case AcrObserver__ObsGetEvents(rt, r):
            acr_observer__try_send_engine(engine, AcrObserver__ObsGetEvents(rt, r))
            return acr_observer__router_loop(eng_sup, port, engine)
        case AcrObserver__ObsGetSnapshotJson(rt, r):
            acr_observer__try_send_engine(engine, AcrObserver__ObsGetSnapshotJson(rt, r))
            return acr_observer__router_loop(eng_sup, port, engine)
        case AcrObserver__ObsGetSummaryJson(rt, r):
            acr_observer__try_send_engine(engine, AcrObserver__ObsGetSummaryJson(rt, r))
            return acr_observer__router_loop(eng_sup, port, engine)
        case AcrObserver__ObsGetProcessesJson(rt, r):
            acr_observer__try_send_engine(engine, AcrObserver__ObsGetProcessesJson(rt, r))
            return acr_observer__router_loop(eng_sup, port, engine)
        case AcrObserver__ObsGetTreeJson(rt, r):
            acr_observer__try_send_engine(engine, AcrObserver__ObsGetTreeJson(rt, r))
            return acr_observer__router_loop(eng_sup, port, engine)
        case AcrObserver__ObsGetEventsJson(rt, r):
            acr_observer__try_send_engine(engine, AcrObserver__ObsGetEventsJson(rt, r))
            return acr_observer__router_loop(eng_sup, port, engine)
        case AcrObserver__ObsKillById(rt, r, id, orig):
            acr_observer__try_send_engine(engine, AcrObserver__ObsKillById(rt, r, id, orig))
            return acr_observer__router_loop(eng_sup, port, engine)
        case AcrObserver__ObsWsAttach(rt, r, sub):
            acr_observer__try_send_engine(engine, AcrObserver__ObsWsAttach(rt, r, sub))
            return acr_observer__router_loop(eng_sup, port, engine)
        case AcrObserver__ObsWsAck(sub):
            acr_observer__try_send_engine(engine, AcrObserver__ObsWsAck(sub))
            return acr_observer__router_loop(eng_sup, port, engine)
        case AcrObserver__ObsWsDetach(sub):
            acr_observer__try_send_engine(engine, AcrObserver__ObsWsDetach(sub))
            return acr_observer__router_loop(eng_sup, port, engine)
        case AcrObserver__ObsShutdown(rt, r):
            acr_observer__try_send_engine(engine, AcrObserver__ObsShutdown(rt, r))
            return acr_observer__router_loop(eng_sup, port, engine)
        case AcrObserver__ObsPushHttpPort(p):
            acr_observer__try_send_engine(engine, AcrObserver__ObsPushHttpPort(p))
            return acr_observer__router_loop(eng_sup, port, engine)
        case AcrObserver__ObsTargetDown(pk, why):
            acr_observer__try_send_engine(engine, AcrObserver__ObsTargetDown(pk, why))
            return acr_observer__router_loop(eng_sup, port, engine)

# Router actor entry: owns the engine supervisor, so its ready/restart notices and every engine restart
# announcement reach only the router and never the mailbox of the actor that started the observer.
# local
# !caps: (!io !actors !try)
def acr_observer__obs_router_entry(start_ns: int, opts: AcrObserver__ObsOpts) -> str:
    me = self()
    specs = [sup.acr_child_spec(sym("obs-engine"), (lambda : acr_observer__obs_engine_entry(me, start_ns, opts)))]
    eng_sup = sup.start_supervisor_typed_opts(sym("one-for-one"), specs, 5, 60)
    return acr_observer__router_wait(eng_sup, 0)

# Generate a fresh positive 61-bit fixnum correlation reference for an engine RPC.
# local
# !caps: !io
def acr_observer__next_rpc_ref() -> int:
    ns = (sys_time_ns() % 1000000000000000)
    return al_wrap((1 + (al_wrap((0 - ns)) if (ns < 0) else ns)))

# Await the ObsReply matching correlation ref within timeout-ms, returning nil on timeout.
# local
# !caps: !actors
def acr_observer__await_obs_reply_opt(ref: int, timeout_ms: int) -> AcrObserver__ObsReply | None:
    __xar_msg = recv_timeout(timeout_ms)  # recv-match
    if __xar_msg is None:
        return None
    else:
        __xar_m = __xar_msg[1]
        match __xar_m:
            case AcrObserver__ObsAck(r, ok) if al_num_eq(r, ref):
                return AcrObserver__ObsAck(r, ok)
            case AcrObserver__ObsIdReply(r, id) if al_num_eq(r, ref):
                return AcrObserver__ObsIdReply(r, id)
            case AcrObserver__ObsProcessesReply(r, ps) if al_num_eq(r, ref):
                return AcrObserver__ObsProcessesReply(r, ps)
            case AcrObserver__ObsProcInfoReply(r, p) if al_num_eq(r, ref):
                return AcrObserver__ObsProcInfoReply(r, p)
            case AcrObserver__ObsSummaryReply(r, s) if al_num_eq(r, ref):
                return AcrObserver__ObsSummaryReply(r, s)
            case AcrObserver__ObsInternalsReply(r, iv) if al_num_eq(r, ref):
                return AcrObserver__ObsInternalsReply(r, iv)
            case AcrObserver__ObsTreeReply(r, ns) if al_num_eq(r, ref):
                return AcrObserver__ObsTreeReply(r, ns)
            case AcrObserver__ObsEventsReply(r, evs) if al_num_eq(r, ref):
                return AcrObserver__ObsEventsReply(r, evs)
            case AcrObserver__ObsJsonReply(r, j) if al_num_eq(r, ref):
                return AcrObserver__ObsJsonReply(r, j)
            case AcrObserver__ObsKillReply(r, st, j) if al_num_eq(r, ref):
                return AcrObserver__ObsKillReply(r, st, j)
            case AcrObserver__ObsEngineReply(r, e) if al_num_eq(r, ref):
                return AcrObserver__ObsEngineReply(r, e)

# Non-inlinable hook stub rewritten by acr-pass to (call.rt (sym rt_acr_pid_alive) p).
# local
# !caps: !actors
def acr_observer____acr_rt_pid_alive[M](p: Pid[M]) -> bool:
    _s = self()
    if al_eq(p, _s):
        return True
    else:
        return pidp(p)

# Await ObsReply matching ref from target up to rem ms, fast-failing if target exits (zero leaked monitors).
# local
# !caps: !actors
def acr_observer__await_obs_reply_on(target: Pid[AcrObserver__ObsCmd], ref: int, slice: int, rem: int) -> AcrObserver__ObsReply | None:
    w = (0 if (rem <= 0) else (rem if (rem < slice) else slice))
    got = acr_observer__await_obs_reply_opt(ref, w)
    if (not (got is None)):
        return got
    elif (al_wrap((rem - w)) <= 0):
        return None
    elif al_truthy(acr_observer____acr_rt_pid_alive(target)):
        return acr_observer__await_obs_reply_on(target, ref, (al_wrap((slice * 2)) if (slice < 250) else 250), al_wrap((rem - w)))
    else:
        return acr_observer__await_obs_reply_opt(ref, 0)

# Await the ObsReply matching correlation ref from target with a 5s safety timeout, raising on timeout/dead target.
# local
# !caps: !actors
def acr_observer__await_obs_reply(target: Pid[AcrObserver__ObsCmd], ref: int) -> AcrObserver__ObsReply:
    __xar_t18_tmp762 = acr_observer__await_obs_reply_on(target, ref, 25, 5000)
    if (__xar_t18_tmp762 is None):
        raise RuntimeError("acr_observer: engine rpc timeout")
    else:
        rep = __xar_t18_tmp762
        return rep

# Fetch a JSON string reply from engine with correlated ref, returning nil if engine is unavailable.
# local
# !caps: (!actors !try)
def acr_observer__rpc_json_opt(engine: Pid[AcrObserver__ObsCmd], ref: int, cmd: AcrObserver__ObsCmd, timeout_ms: int) -> str | None:
    if ((not al_truthy(acr_observer____acr_rt_pid_alive(engine))) or
        (not al_truthy(acr_observer__try_send_engine(engine, cmd)))):
        return None
    else:
        __xar_t18_tmp762 = acr_observer__await_obs_reply_on(engine, ref, 25, timeout_ms)
        if (__xar_t18_tmp762 is None):
            return None
        else:
            rep = __xar_t18_tmp762
            match rep:
                case AcrObserver__ObsJsonReply(_, j):
                    return j
                case _:
                    return None

# Pre-render the fixed table skeleton from trusted literal column labels and a body id.
# macro
def acr_observer__obs_dashboard_table(body_id, *labels):
    cells = (lambda loop, remaining, acc: (
        acc
        if (remaining is None)
        else loop(loop, tail(remaining), (acc + "<th>" + head(remaining) + "</th>"))
    ))
    return (cells(cells, labels, "<table><thead><tr>") + "</tr></thead><tbody id=\"" + body_id + "\"></tbody></table>")

# Render the self-contained HTML+CSS+JS Erlang :observer-style dashboard with XSS-safe node name.
# local
def acr_observer__render_dashboard_html(opts: AcrObserver__ObsOpts, ws_port: int, kill_token: str) -> str:
    safe_node = acr_observer__obs_html_escape(acr_observer__obsopts_node_name(opts))
    kill_flag = ("true" if al_truthy(acr_observer__obsopts_allow_kill(opts)) else "false")
    js_token = json_str((kill_token if al_truthy(acr_observer__obsopts_allow_kill(opts)) else ""))
    return bytes_concat(
        [
            "<!DOCTYPE html><html lang=\"en\"><head><meta charset=\"utf-8\">",
            "<meta name=\"viewport\" content=\"width=device-width,initial-scale=1\">",
            "<title>Alien ACR Observer - ",
            safe_node,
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
            safe_node,
            "</h1></div>",
            "<div><span id=\"conn\" class=\"badge\">Polling</span> ",
            "<button onclick=\"refreshAll()\">Refresh</button></div></div>",
            "<div class=\"cards\" id=\"cards\"></div>",
            "<h2>Processes / Actors</h2>",
            acr_observer__obs_dashboard_table("procs", "ID", "Name", "Role", "Status", "Tags", "Msgs", "Lat(us)", "Uptime(ms)", "Exit", "Action"),
            "<h2>Supervisor Tree</h2><div class=\"tree\" id=\"tree\"></div>",
            "<h2>Recent Events</h2>",
            acr_observer__obs_dashboard_table("events", "Seq", "Time(ms)", "Kind", "Actor", "Detail", "Lat(us)"),
            "<script>",
            "const WS_PORT=",
            str(ws_port),
            ";const ALLOW_KILL=",
            kill_flag,
            ";const KILL_TOKEN=",
            js_token,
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
    )

# Build an HTTP response record with standard security headers and JSON content-type.
# local
def acr_observer__http_json_resp(status: int, body: str) -> http.Httpresp:
    return http.acr_http_response(
        status,
        {"content-type": "application/json; charset=utf-8", "cache-control": "no-store"},
        body
    )

# Build an HTML HTTP response record with XSS-safe headers.
# local
def acr_observer__http_html_resp(status: int, body: str) -> http.Httpresp:
    return http.acr_http_response(
        status,
        {"content-type": "text/html; charset=utf-8", "cache-control": "no-store"},
        body
    )

# Extract lowercase HTTP header hname from request record req, returning "" if absent.
# local
def acr_observer__req_header(req: http.Httpreq, hname: str) -> str:
    __xar_t18_tmp762 = req
    __xar_t18_tmp763 = (isinstance(__xar_t18_tmp762, dict))
    __xar_t18_tmp764 = ((__xar_t18_tmp762).get(sym(":headers")) if al_truthy(__xar_t18_tmp763) else None)
    __xar_t18_tmp765 = (
        ((sym(":headers") in __xar_t18_tmp762) if (__xar_t18_tmp764 is None) else True)
        if al_truthy(__xar_t18_tmp763)
        else None
    )
    if (al_truthy(__xar_t18_tmp763) and al_truthy(__xar_t18_tmp765)):
        hdrs = __xar_t18_tmp764
        __xar_t18_tmp762_2 = hdrs.get(hname)
        if (__xar_t18_tmp762_2 is None):
            return ""
        else:
            val = __xar_t18_tmp762_2
            if stringp(val):
                return val
            else:
                return ""
    else:
        return raise_err("Match failure")

# Report whether request record req carries header hname at all, so an empty value is told apart from absence.
# local
def acr_observer__req_has_header(req: http.Httpreq, hname: str) -> bool:
    __xar_t18_tmp762 = req
    __xar_t18_tmp763 = (isinstance(__xar_t18_tmp762, dict))
    __xar_t18_tmp764 = ((__xar_t18_tmp762).get(sym(":headers")) if al_truthy(__xar_t18_tmp763) else None)
    __xar_t18_tmp765 = (
        ((sym(":headers") in __xar_t18_tmp762) if (__xar_t18_tmp764 is None) else True)
        if al_truthy(__xar_t18_tmp763)
        else None
    )
    if (al_truthy(__xar_t18_tmp763) and al_truthy(__xar_t18_tmp765)):
        hdrs = __xar_t18_tmp764
        return al_bool((hname in hdrs))
    else:
        return raise_err("Match failure")

# Dispatch a read-only JSON RPC to engine, returning 503 cleanly if the engine is stopped/unavailable.
# local
# !caps: (!actors !try)
def acr_observer__http_json_rpc_resp(engine: Pid[AcrObserver__ObsCmd], ref: int, cmd: AcrObserver__ObsCmd) -> http.Httpresp:
    __xar_t18_tmp762 = acr_observer__rpc_json_opt(engine, ref, cmd, 1500)
    if (__xar_t18_tmp762 is None):
        return acr_observer__http_json_resp(503, "{\"ok\":false,\"error\":\"engine_unavailable\"}")
    else:
        body = __xar_t18_tmp762
        return acr_observer__http_json_resp(200, body)

# Handle POST /api/kill?pid=<id> enforcing allow-kill, Origin check, constant-time token, and safe PID parsing.
# local
# !caps: (!io !actors !try)
def acr_observer__handle_http_kill(engine: Pid[AcrObserver__ObsCmd], opts: AcrObserver__ObsOpts, kill_token: str, query: str, origin: str, req_tok: str) -> http.Httpresp:
    if (not al_truthy(acr_observer__obsopts_allow_kill(opts))):
        return acr_observer__http_json_resp(403, "{\"ok\":false,\"error\":\"kill_disabled\"}")
    elif (not al_truthy(origin_loopback_syntax_p(origin))):
        return acr_observer__http_json_resp(403, "{\"ok\":false,\"error\":\"forbidden_origin\"}")
    elif (not al_truthy(const_time_eq_p(req_tok, kill_token))):
        return acr_observer__http_json_resp(403, "{\"ok\":false,\"error\":\"invalid_token\"}")
    else:
        __xar_m = parse_unique_query_param(query, "pid")
        if False:
            return acr_observer__http_json_resp(400, "{\"ok\":false,\"error\":\"missing_pid\"}")
        elif False:
            return acr_observer__http_json_resp(400, "{\"ok\":false,\"error\":\"duplicate_pid\"}")
        elif False:
            id = parse_pos_i64(raw_id)
            if (id <= 0):
                return acr_observer__http_json_resp(400, "{\"ok\":false,\"error\":\"invalid_pid\"}")
            else:
                ref = acr_observer__next_rpc_ref()
                if ((not al_truthy(acr_observer____acr_rt_pid_alive(engine))) or
                    (not al_truthy(acr_observer__try_send_engine(engine, AcrObserver__ObsKillById(self(), ref, id, origin))))):
                    return acr_observer__http_json_resp(503, "{\"ok\":false,\"error\":\"engine_unavailable\"}")
                else:
                    __xar_t18_tmp762 = acr_observer__await_obs_reply_on(engine, ref, 25, 1500)
                    if (__xar_t18_tmp762 is None):
                        return acr_observer__http_json_resp(503, "{\"ok\":false,\"error\":\"engine_unavailable\"}")
                    else:
                        rep = __xar_t18_tmp762
                        match rep:
                            case AcrObserver__ObsKillReply(_, st, body):
                                return acr_observer__http_json_resp(st, body)
                            case _:
                                return acr_observer__http_json_resp(500, "{\"ok\":false,\"error\":\"internal_error\"}")
        else:
            return None

# Dispatch one observer HTTP request to the dashboard HTML, a JSON API, or the opt-in /api/kill.
# A top-level dispatcher keeps the server's handler a statically effect-checked call, not a dynamic one.
# local
# !caps: (!io !actors !try)
def acr_observer__obs_http_dispatch(engine: Pid[AcrObserver__ObsCmd], opts: AcrObserver__ObsOpts, kill_token: str, html_body: str, req: http.Httpreq) -> http.Httpresp:
    if (not al_truthy(host_header_ok_p(acr_observer__req_has_header(req, "host"), acr_observer__req_header(req, "host")))):
        return acr_observer__http_json_resp(403, "{\"ok\":false,\"error\":\"forbidden_host\"}")
    else:
        __xar_t18_tmp762 = req
        __xar_t18_tmp763 = (isinstance(__xar_t18_tmp762, dict))
        __xar_t18_tmp764 = ((__xar_t18_tmp762).get(sym(":method")) if al_truthy(__xar_t18_tmp763) else None)
        __xar_t18_tmp765 = (
            ((sym(":method") in __xar_t18_tmp762) if (__xar_t18_tmp764 is None) else True)
            if al_truthy(__xar_t18_tmp763)
            else None
        )
        __xar_t18_tmp766 = (
            (al_equal(__xar_t18_tmp764, "GET") is True)
            if al_truthy((__xar_t18_tmp765 if al_truthy(__xar_t18_tmp763) else None))
            else None
        )
        __xar_t18_tmp767 = ((__xar_t18_tmp762).get(sym(":path")) if al_truthy(__xar_t18_tmp766) else None)
        __xar_t18_tmp768 = (
            ((sym(":path") in __xar_t18_tmp762) if (__xar_t18_tmp767 is None) else True)
            if al_truthy(__xar_t18_tmp766)
            else None
        )
        if ((al_truthy(__xar_t18_tmp766) and al_truthy(__xar_t18_tmp768)) and
            (al_equal(__xar_t18_tmp767, "/") is True)):
            return acr_observer__http_html_resp(200, html_body)
        else:
            __xar_t18_tmp763_2 = (isinstance(__xar_t18_tmp762, dict))
            __xar_t18_tmp764_2 = ((__xar_t18_tmp762).get(sym(":method")) if al_truthy(__xar_t18_tmp763_2) else None)
            __xar_t18_tmp765_2 = (
                ((sym(":method") in __xar_t18_tmp762) if (__xar_t18_tmp764_2 is None) else True)
                if al_truthy(__xar_t18_tmp763_2)
                else None
            )
            __xar_t18_tmp766_2 = (
                (al_equal(__xar_t18_tmp764_2, "GET") is True)
                if al_truthy((__xar_t18_tmp765_2 if al_truthy(__xar_t18_tmp763_2) else None))
                else None
            )
            __xar_t18_tmp767_2 = ((__xar_t18_tmp762).get(sym(":path")) if al_truthy(__xar_t18_tmp766_2) else None)
            __xar_t18_tmp768_2 = (
                ((sym(":path") in __xar_t18_tmp762) if (__xar_t18_tmp767_2 is None) else True)
                if al_truthy(__xar_t18_tmp766_2)
                else None
            )
            if ((al_truthy(__xar_t18_tmp766_2) and al_truthy(__xar_t18_tmp768_2)) and
                (al_equal(__xar_t18_tmp767_2, "/api/summary") is True)):
                ref = acr_observer__next_rpc_ref()
                return acr_observer__http_json_rpc_resp(engine, ref, AcrObserver__ObsGetSummaryJson(self(), ref))
            else:
                __xar_t18_tmp763_3 = (isinstance(__xar_t18_tmp762, dict))
                __xar_t18_tmp764_3 = ((__xar_t18_tmp762).get(sym(":method")) if al_truthy(__xar_t18_tmp763_3) else None)
                __xar_t18_tmp765_3 = (
                    ((sym(":method") in __xar_t18_tmp762) if (__xar_t18_tmp764_3 is None) else True)
                    if al_truthy(__xar_t18_tmp763_3)
                    else None
                )
                __xar_t18_tmp766_3 = (
                    (al_equal(__xar_t18_tmp764_3, "GET") is True)
                    if al_truthy((__xar_t18_tmp765_3 if al_truthy(__xar_t18_tmp763_3) else None))
                    else None
                )
                __xar_t18_tmp767_3 = ((__xar_t18_tmp762).get(sym(":path")) if al_truthy(__xar_t18_tmp766_3) else None)
                __xar_t18_tmp768_3 = (
                    ((sym(":path") in __xar_t18_tmp762) if (__xar_t18_tmp767_3 is None) else True)
                    if al_truthy(__xar_t18_tmp766_3)
                    else None
                )
                if ((al_truthy(__xar_t18_tmp766_3) and al_truthy(__xar_t18_tmp768_3)) and
                    (al_equal(__xar_t18_tmp767_3, "/api/processes") is True)):
                    ref = acr_observer__next_rpc_ref()
                    return acr_observer__http_json_rpc_resp(engine, ref, AcrObserver__ObsGetProcessesJson(self(), ref))
                else:
                    __xar_t18_tmp763_4 = (isinstance(__xar_t18_tmp762, dict))
                    __xar_t18_tmp764_4 = ((__xar_t18_tmp762).get(sym(":method")) if al_truthy(__xar_t18_tmp763_4) else None)
                    __xar_t18_tmp765_4 = (
                        ((sym(":method") in __xar_t18_tmp762) if (__xar_t18_tmp764_4 is None) else True)
                        if al_truthy(__xar_t18_tmp763_4)
                        else None
                    )
                    __xar_t18_tmp766_4 = (
                        (al_equal(__xar_t18_tmp764_4, "GET") is True)
                        if al_truthy((__xar_t18_tmp765_4 if al_truthy(__xar_t18_tmp763_4) else None))
                        else None
                    )
                    __xar_t18_tmp767_4 = ((__xar_t18_tmp762).get(sym(":path")) if al_truthy(__xar_t18_tmp766_4) else None)
                    __xar_t18_tmp768_4 = (
                        ((sym(":path") in __xar_t18_tmp762) if (__xar_t18_tmp767_4 is None) else True)
                        if al_truthy(__xar_t18_tmp766_4)
                        else None
                    )
                    if ((al_truthy(__xar_t18_tmp766_4) and al_truthy(__xar_t18_tmp768_4)) and
                        (al_equal(__xar_t18_tmp767_4, "/api/tree") is True)):
                        ref = acr_observer__next_rpc_ref()
                        return acr_observer__http_json_rpc_resp(engine, ref, AcrObserver__ObsGetTreeJson(self(), ref))
                    else:
                        __xar_t18_tmp763_5 = (isinstance(__xar_t18_tmp762, dict))
                        __xar_t18_tmp764_5 = ((__xar_t18_tmp762).get(sym(":method")) if al_truthy(__xar_t18_tmp763_5) else None)
                        __xar_t18_tmp765_5 = (
                            ((sym(":method") in __xar_t18_tmp762) if (__xar_t18_tmp764_5 is None) else True)
                            if al_truthy(__xar_t18_tmp763_5)
                            else None
                        )
                        __xar_t18_tmp766_5 = (
                            (al_equal(__xar_t18_tmp764_5, "GET") is True)
                            if al_truthy((__xar_t18_tmp765_5 if al_truthy(__xar_t18_tmp763_5) else None))
                            else None
                        )
                        __xar_t18_tmp767_5 = ((__xar_t18_tmp762).get(sym(":path")) if al_truthy(__xar_t18_tmp766_5) else None)
                        __xar_t18_tmp768_5 = (
                            ((sym(":path") in __xar_t18_tmp762) if (__xar_t18_tmp767_5 is None) else True)
                            if al_truthy(__xar_t18_tmp766_5)
                            else None
                        )
                        if ((al_truthy(__xar_t18_tmp766_5) and al_truthy(__xar_t18_tmp768_5)) and
                            (al_equal(__xar_t18_tmp767_5, "/api/events") is True)):
                            ref = acr_observer__next_rpc_ref()
                            return acr_observer__http_json_rpc_resp(engine, ref, AcrObserver__ObsGetEventsJson(self(), ref))
                        else:
                            __xar_t18_tmp763_6 = (isinstance(__xar_t18_tmp762, dict))
                            __xar_t18_tmp764_6 = ((__xar_t18_tmp762).get(sym(":method")) if al_truthy(__xar_t18_tmp763_6) else None)
                            __xar_t18_tmp765_6 = (
                                ((sym(":method") in __xar_t18_tmp762) if (__xar_t18_tmp764_6 is None) else True)
                                if al_truthy(__xar_t18_tmp763_6)
                                else None
                            )
                            __xar_t18_tmp766_6 = (
                                (al_equal(__xar_t18_tmp764_6, "POST") is True)
                                if al_truthy((__xar_t18_tmp765_6 if al_truthy(__xar_t18_tmp763_6) else None))
                                else None
                            )
                            __xar_t18_tmp767_6 = ((__xar_t18_tmp762).get(sym(":path")) if al_truthy(__xar_t18_tmp766_6) else None)
                            __xar_t18_tmp768_6 = (
                                ((sym(":path") in __xar_t18_tmp762) if (__xar_t18_tmp767_6 is None) else True)
                                if al_truthy(__xar_t18_tmp766_6)
                                else None
                            )
                            __xar_t18_tmp769 = (
                                (al_equal(__xar_t18_tmp767_6, "/api/kill") is True)
                                if al_truthy((__xar_t18_tmp768_6 if al_truthy(__xar_t18_tmp766_6) else None))
                                else None
                            )
                            __xar_t18_tmp770 = ((__xar_t18_tmp762).get(sym(":query")) if al_truthy(__xar_t18_tmp769) else None)
                            __xar_t18_tmp771 = (
                                ((sym(":query") in __xar_t18_tmp762) if (__xar_t18_tmp770 is None) else True)
                                if al_truthy(__xar_t18_tmp769)
                                else None
                            )
                            if (al_truthy(__xar_t18_tmp769) and al_truthy(__xar_t18_tmp771)):
                                query = __xar_t18_tmp770
                                return acr_observer__handle_http_kill(engine, opts, kill_token, query, acr_observer__req_header(req, "origin"), acr_observer__req_header(req, "x-observer-token"))
                            else:
                                return acr_observer__http_json_resp(404, "{\"error\":\"not_found\"}")

# Dedicated per-client WebSocket pusher actor receiving WsPushJson frames and acking backpressure.
# local
# !caps: (!io !fs-ro !actors !try)
def acr_observer__ws_pusher_loop(conn: ws.Wsconn, engine: Pid[AcrObserver__ObsCmd]) -> str:
    __xar_msg = recv()  # recv-match
    match __xar_msg:
        case AcrObserver__WsPushJson(payload):
            if al_truthy(ws.acr_ws_send_text(conn, payload)):
                acr_observer__try_send_engine(engine, AcrObserver__ObsWsAck(self()))
                return acr_observer__ws_pusher_loop(conn, engine)
            else:
                return sym("closed")
        case AcrObserver__WsSubStop():
            return sym("stopped")

# Handle one decoded incoming WebSocket message from a client, returning t to continue reading.
# local
# !caps: (!io !fs-ro !actors !try)
def acr_observer__ws_handle_incoming(conn: ws.Wsconn, engine: Pid[AcrObserver__ObsCmd], msg: ws.Wsmessage) -> bool:
    k = ws.wsmessage_kind(msg)
    if (al_eq(k, sym("close")) or al_eq(k, sym("error"))):
        return None
    elif al_eq(k, sym("text")):
        if (al_equal(ws.wsmessage_data(msg), "snapshot") or al_equal(ws.wsmessage_data(msg), "refresh")):
            ref = acr_observer__next_rpc_ref()
            __xar_t18_tmp762 = acr_observer__rpc_json_opt(engine, ref, AcrObserver__ObsGetSnapshotJson(self(), ref), 1500)
            if (__xar_t18_tmp762 is None):
                return None
            else:
                snap = __xar_t18_tmp762
                return ws.acr_ws_send_text(conn, snap)
        else:
            return True
    else:
        return True

# Tail-recursive WebSocket client read loop detecting abrupt TCP EOF and pusher exit without spinning.
# local
# !caps: (!io !fs-ro !actors !try)
def acr_observer__ws_recv_loop(conn: ws.Wsconn, engine: Pid[AcrObserver__ObsCmd], pusher: Pid[AcrObserver__WsSubCmd]) -> str:
    pusher_dead = (
        lambda __xar_msg:
            (
                None
                if (__xar_msg is None)
                else (
                    lambda __xar_m:
                        (
                            (lambda p: True)(head(tail(__xar_m)))
                            if ((is_pair(__xar_m) and al_equal(head(__xar_m), sym("down")) and (is_pair(tail(__xar_m)) and True and (is_pair(tail(tail(__xar_m))) and True and (tail(tail(tail(__xar_m))) is None)))) and (lambda p: al_equal(p, pusher))(head(tail(__xar_m))))
                            else None
                        )
                )(__xar_msg[1])
            )
    )(recv_timeout(0))
    if al_truthy(pusher_dead):
        return sym("pusher-dead")
    else:
        __xar_t18_tmp762 = ws.acr_ws_recv_timeout(conn, 2000)
        if (__xar_t18_tmp762 is None):
            t0 = sys_time_ns()
            probe = ws.acr_ws_recv_timeout(conn, 60)
            dt_ms = al_div((sys_time_ns() - t0), 1000000)
            __xar_t18_tmp762_2 = probe
            if (__xar_t18_tmp762_2 is None):
                if (dt_ms < 25):
                    return sym("eof")
                else:
                    return acr_observer__ws_recv_loop(conn, engine, pusher)
            else:
                pmsg = __xar_t18_tmp762_2
                if al_truthy(acr_observer__ws_handle_incoming(conn, engine, pmsg)):
                    return acr_observer__ws_recv_loop(conn, engine, pusher)
                else:
                    return sym("done")
        else:
            msg = __xar_t18_tmp762
            if al_truthy(acr_observer__ws_handle_incoming(conn, engine, msg)):
                return acr_observer__ws_recv_loop(conn, engine, pusher)
            else:
                return sym("done")

# Query the observer engine for its bound HTTP port, returning -1 if the engine is unavailable.
# local
# !caps: (!io !actors !try)
def acr_observer__query_engine_http_port(engine: Pid[AcrObserver__ObsCmd]) -> int:
    ref = acr_observer__next_rpc_ref()
    if ((not al_truthy(acr_observer____acr_rt_pid_alive(engine))) or
        (not al_truthy(acr_observer__try_send_engine(engine, AcrObserver__ObsGetHttpPort(self(), ref))))):
        return -1
    else:
        __xar_t18_tmp762 = acr_observer__await_obs_reply_on(engine, ref, 25, 1500)
        if (__xar_t18_tmp762 is None):
            return -1
        else:
            rep = __xar_t18_tmp762
            match rep:
                case AcrObserver__ObsIdReply(_, p):
                    return p
                case _:
                    return -1

# Serve one WebSocket connection, validating path, loopback Host & Origin before attaching and streaming,
# so a non-browser client omitting Origin still cannot stream through a rebinding (non-loopback) Host.
# A top-level handler keeps the server's callback a statically effect-checked call, not a dynamic one.
# local
# !caps: (!io !fs-ro !actors !try)
def acr_observer__obs_ws_dispatch(engine: Pid[AcrObserver__ObsCmd], conn: ws.Wsconn) -> str:
    path = ws.wsconn_path(conn)
    hdrs = ws.wsconn_headers(conn)
    origin = al_map_get_or(hdrs, "origin", "")
    http_port = acr_observer__query_engine_http_port(engine)
    if (http_port < 0):
        ws.acr_ws_close(conn, 1011, "engine unavailable")
        return sym("unavailable")
    elif ((not al_equal(path, "/ws")) or
        (not al_truthy(host_header_ok_p(al_bool(("host" in hdrs)), al_map_get_or(hdrs, "host", "")))) or
        (not al_truthy(allowed_origin_p(origin, http_port)))):
        ws.acr_ws_close(conn, 1008, "forbidden host, origin or path")
        return sym("forbidden")
    else:
        pusher = spawn((lambda : acr_observer__ws_pusher_loop(conn, engine)), None)
        _mon = monitor(pusher)
        aref = acr_observer__next_rpc_ref()
        if (al_truthy(acr_observer____acr_rt_pid_alive(engine)) and
            al_truthy(acr_observer__try_send_engine(engine, AcrObserver__ObsWsAttach(self(), aref, pusher))) and
            (not (acr_observer__await_obs_reply_on(engine, aref, 25, 1500) is None))):
            sref = acr_observer__next_rpc_ref()
            __xar_t18_tmp762 = acr_observer__rpc_json_opt(engine, sref, AcrObserver__ObsGetSnapshotJson(self(), sref), 1500)
            if (__xar_t18_tmp762 is None):
                None
            else:
                snap = __xar_t18_tmp762
                if al_truthy(ws.acr_ws_send_text(conn, snap)):
                    acr_observer__ws_recv_loop(conn, engine, pusher)
        acr_observer__try_send_engine(engine, AcrObserver__ObsWsDetach(pusher))
        acr_observer__try_send_ws(pusher, AcrObserver__WsSubStop())
        ws.acr_ws_close(conn, 1000, "bye")
        return sym("ok")

# Return default observer options: 256-event ring buffer, kill disabled (fail-closed), WS enabled.
def acr_observer__observer_default_opts() -> AcrObserver__ObsOpts:
    return acr_observer__make_obsopts(256, None, "alien-acr", True, 5000)

# Return the bound HTTP TCP port of a running observer.
def acr_observer__observer_port(o: AcrObserver__Observer) -> int:
    return acr_observer__observer_http_port(o)

# Return the bound WebSocket TCP port of a running observer (0 if WebSocket stream is disabled).
def acr_observer__observer_ws_port(o: AcrObserver__Observer) -> int:
    match o:
        case AcrObserver__Observer(_, _, wp, _, _, _, _):
            return wp

# Return the active X-Observer-Token secret (empty string when allow-kill is disabled).
def acr_observer__observer_kill_token(o: AcrObserver__Observer) -> str:
    match o:
        case AcrObserver__Observer(_, _, _, _, _, _, tok):
            return tok

# Return the typed handle of the live (possibly restarted) engine as reported by the router, or the
# stable router handle itself when no engine answers within 2 s (both reach the current engine).
# !caps: (!io !actors)
def acr_observer__observer_pid(o: AcrObserver__Observer) -> Pid[AcrObserver__ObsCmd]:
    router = acr_observer__observer_router(o)
    if (not al_truthy(acr_observer____acr_rt_pid_alive(router))):
        return router
    else:
        ref = acr_observer__next_rpc_ref()
        send(router, AcrObserver__ObsGetEngine(self(), ref))
        __xar_t18_tmp762 = acr_observer__await_obs_reply_on(router, ref, 25, 2000)
        if (__xar_t18_tmp762 is None):
            return router
        else:
            rep = __xar_t18_tmp762
            match rep:
                case AcrObserver__ObsEngineReply(_, e):
                    return e
                case _:
                    return router

# Stop the router (which stops the engine supervisor and any live engine), returning t once it confirms.
# local
# !caps: (!io !actors !try)
def acr_observer__stop_router(router: Pid[AcrObserver__ObsCmd]) -> bool:
    if (not al_truthy(acr_observer____acr_rt_pid_alive(router))):
        return None
    else:
        ref = acr_observer__next_rpc_ref()
        if (not al_truthy(acr_observer__try_send_engine(router, AcrObserver__ObsRouterStop(self(), ref)))):
            return None
        else:
            __xar_t18_tmp762 = acr_observer__await_obs_reply_on(router, ref, 25, 6000)
            if (__xar_t18_tmp762 is None):
                return None
            else:
                rep = __xar_t18_tmp762
                match rep:
                    case AcrObserver__ObsAck(_, ok):
                        return ok
                    case _:
                        return None

# Start a supervised observer with explicit kill-token; fails closed on invalid port or empty token when allow-kill is t.
# The HTTP/WS handlers and the handle hold the stable router, so they keep working across engine restarts.
# !caps: (!io !fs-ro !actors !try)
def acr_observer__observer_start_opts_with_token(port: int, opts: AcrObserver__ObsOpts, kill_token: str) -> AcrObserver__Observer | None:
    if ((port < 0) or (port > 65535)):
        return None
    elif (al_truthy(acr_observer__obsopts_allow_kill(opts)) and (al_len(kill_token) <= 0)):
        return None
    else:
        active_token = (kill_token if al_truthy(acr_observer__obsopts_allow_kill(opts)) else "")
        start_ns = sys_time_ns()
        me = self()
        router: Pid[AcrObserver__ObsCmd] = spawn((lambda : acr_observer__obs_router_entry(start_ns, opts)), None)
        eref = acr_observer__next_rpc_ref()
        _ask = acr_observer__try_send_engine(router, AcrObserver__ObsGetEngine(me, eref))
        eng = acr_observer__await_obs_reply_opt(eref, 5000)
        if (eng is None):
            acr_observer__stop_router(router)
            return None
        else:
            ws_srv = (
                ws.acr_ws_serve_opts(
                    0,
                    (lambda conn: acr_observer__obs_ws_dispatch(router, conn)),
                    ws.acr_ws_default_opts()
                )
                if al_truthy(acr_observer__obsopts_ws_enabled(opts))
                else None
            )
            wport = (
                lambda __xar_t18_tmp762:
                    (0 if (__xar_t18_tmp762 is None) else (lambda w: ws.acr_ws_port(w))(__xar_t18_tmp762))
            )(ws_srv)
            html_body = acr_observer__render_dashboard_html(opts, wport, active_token)
            http_srv = http.acr_http_start(
                port,
                (lambda req: acr_observer__obs_http_dispatch(router, opts, active_token, html_body, req)),
                (lambda hopts: hopts)({sym(":read-timeout-ms"): acr_observer__obsopts_read_timeout_ms(opts)})
            )
            __xar_t18_tmp762 = http_srv
            if (__xar_t18_tmp762 is None):
                sref = acr_observer__next_rpc_ref()
                __xar_t18_tmp762_2 = ws_srv
                if (__xar_t18_tmp762_2 is None):
                    None
                else:
                    w = __xar_t18_tmp762_2
                    ws.acr_ws_stop(w)
                acr_observer__try_send_engine(router, AcrObserver__ObsShutdown(me, sref))
                acr_observer__await_obs_reply_opt(sref, 1500)
                acr_observer__stop_router(router)
                return None
            else:
                srv = __xar_t18_tmp762
                bound_port = http.acr_http_port(srv)
                pref = acr_observer__next_rpc_ref()
                send(router, AcrObserver__ObsSetHttpPort(me, pref, bound_port))
                acr_observer__await_obs_reply_opt(pref, 2000)
                return acr_observer__make_observer(router, bound_port, wport, srv, ws_srv, opts, active_token)

# Start a supervised observer on port (0 = ephemeral), auto-generating a CSPRNG kill-token when allow-kill is t.
# !caps: (!io !fs-ro !actors !try)
def acr_observer__observer_start_opts(port: int, opts: AcrObserver__ObsOpts) -> AcrObserver__Observer | None:
    if ((port < 0) or (port > 65535)):
        return None
    else:
        tok = (
            acr_observer__generate_kill_token()
            if al_truthy(acr_observer__obsopts_allow_kill(opts))
            else ""
        )
        return acr_observer__observer_start_opts_with_token(port, opts, tok)

# Start a supervised observer on port (0 for ephemeral) with default fail-closed options.
# !caps: (!io !fs-ro !actors !try)
def acr_observer__observer_start(port: int) -> AcrObserver__Observer | None:
    return acr_observer__observer_start_opts(port, acr_observer__observer_default_opts())

# Cleanly stop the observer HTTP server, WebSocket server, engine actor, engine supervisor, and router.
# !caps: (!io !actors !try)
def acr_observer__observer_stop(o: AcrObserver__Observer) -> bool:
    me = self()
    ws_srv = acr_observer__observer_ws_srv(o)
    router = acr_observer__observer_router(o)
    sref = acr_observer__next_rpc_ref()
    http.acr_http_stop(acr_observer__observer_http_srv(o))
    __xar_t18_tmp762 = ws_srv
    if (__xar_t18_tmp762 is None):
        None
    else:
        w = __xar_t18_tmp762
        ws.acr_ws_stop(w)
    if (not al_truthy(acr_observer____acr_rt_pid_alive(router))):
        return None
    else:
        acr_observer__try_send_engine(router, AcrObserver__ObsShutdown(me, sref))
        acr_observer__await_obs_reply_on(router, sref, 25, 1500)
        return acr_observer__stop_router(router)

# Send a typed observer request and extract its reply payload, with a per-call fallback.
# macro
def acr_observer__obs_call(engine, command, args, reply, fallback):
    return [
        sym("let"),
        [[sym("eng#"), engine], [sym("ref#"), [sym("next-rpc-ref")]]],
        [
            sym("if"),
            [sym("not"), [sym("__acr_rt_pid_alive"), sym("eng#")]],
            [sym("error"), "acr_observer: engine rpc timeout"],
            [
                sym("progn"),
                [sym("send"), sym("eng#"), cons(command, cons([sym("self")], cons(sym("ref#"), args)))],
                [
                    sym("match"),
                    [sym("await-obs-reply"), sym("eng#"), sym("ref#")],
                    [[reply, sym("_"), sym("value#")], sym("value#")],
                    [sym("_"), fallback]
                ]
            ]
        ]
    ]

# Register actor target with name, role, and tags; automatically monitors target for DOWN notices.
# Returns the assigned stable integer process ID.
# !caps: (!io !actors)
def acr_observer__observer_register[M](o: AcrObserver__Observer, target: Pid[M], name: str, role: str, tags: list[str]) -> int:
    router = acr_observer__observer_router(o)
    if (not al_truthy(acr_observer____acr_rt_pid_alive(router))):
        raise RuntimeError("acr_observer: engine rpc timeout")
    else:
        key = str(target)
        proxy = acr_observer__spawn_target_proxy(target, router, key)
        return acr_observer__obs_call(router, acr_observer__obsreg, key(proxy, name, role, tags), acr_observer__obsidreply, 0)

# Remove actor target from the observer registry and log an unregister event.
# !caps: (!io !actors)
def acr_observer__observer_unregister[M](o: AcrObserver__Observer, target: Pid[M]) -> bool:
    return acr_observer__obs_call(acr_observer__observer_router(o), acr_observer__obsunreg, str(target)(), acr_observer__obsack, None)

# Record message count delta and optional latency sample (microseconds) for target actor.
# !caps: (!io !actors)
def acr_observer__observer_record_metric[M](o: AcrObserver__Observer, target: Pid[M], msg_delta: int, latency_us: int) -> bool:
    return acr_observer__obs_call(acr_observer__observer_router(o), acr_observer__obsmetric, str(target)(msg_delta, latency_us), acr_observer__obsack, None)

# Append a custom trace or latency event to the bounded ring buffer, returning its sequence number.
# !caps: (!io !actors)
def acr_observer__observer_record_event(o: AcrObserver__Observer, kind: str, pid_id: int, name: str, detail: str, latency_us: int) -> int:
    return acr_observer__obs_call(acr_observer__observer_router(o), acr_observer__obsrecordevent, kind(pid_id, name, detail, latency_us), acr_observer__obsidreply, 0)

# Return all currently tracked process records ordered by registration ID.
# !caps: (!io !actors)
def acr_observer__observer_processes(o: AcrObserver__Observer) -> list[AcrObserver__ObsProcess]:
    return acr_observer__obs_call(acr_observer__observer_router(o), acr_observer__obsgetprocesses, None, acr_observer__obsprocessesreply, None)

# Return the tracked ObsProcess record for target actor, or nil if not registered.
# !caps: (!io !actors)
def acr_observer__observer_process_info[M](o: AcrObserver__Observer, target: Pid[M]) -> AcrObserver__ObsProcess | None:
    return acr_observer__obs_call(acr_observer__observer_router(o), acr_observer__obsgetprocessinfo, str(target)(), acr_observer__obsprocinforeply, None)

# Return aggregate live/dead/crash/throughput/ring-buffer summary metrics.
# !caps: (!io !actors)
def acr_observer__observer_summary(o: AcrObserver__Observer) -> AcrObserver__ObsSummary:
    return acr_observer__obs_call(acr_observer__observer_router(o), acr_observer__obsgetsummary, None, acr_observer__obssummaryreply, acr_observer__make_obssummary(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0))

# Return internal dead-queue and monitor-table telemetry for verifying bounded memory invariants.
# !caps: (!io !actors)
def acr_observer__observer_internals(o: AcrObserver__Observer) -> AcrObserver__ObsInternals:
    return acr_observer__obs_call(acr_observer__observer_router(o), acr_observer__obsgetinternals, None, acr_observer__obsinternalsreply, acr_observer__make_obsinternals(0, 0, 0, 0))

# Register or update a supervisor node in the topology tree and monitor its pid.
# Returns the assigned supervisor ID.
# !caps: (!io !actors)
def acr_observer__observer_register_supervisor[M](o: AcrObserver__Observer, sup_pid: Pid[M], name: str, strategy: str, parent_id: int, children: list[int], restarts: int, health: str) -> int:
    router = acr_observer__observer_router(o)
    if (not al_truthy(acr_observer____acr_rt_pid_alive(router))):
        raise RuntimeError("acr_observer: engine rpc timeout")
    else:
        key = str(sup_pid)
        proxy = acr_observer__spawn_target_proxy(sup_pid, router, key)
        return acr_observer__obs_call(router, acr_observer__obsregsup, key(proxy, name, strategy, parent_id, children, restarts, health), acr_observer__obsidreply, 0)

# Remove supervisor node sup-pid from the observer topology registry.
# !caps: (!io !actors)
def acr_observer__observer_unregister_supervisor[M](o: AcrObserver__Observer, sup_pid: Pid[M]) -> bool:
    return acr_observer__obs_call(acr_observer__observer_router(o), acr_observer__obsunregsup, str(sup_pid)(), acr_observer__obsack, None)

# Increment the restart counter of supervisor sup-id and record a restart event in the ring buffer.
# !caps: (!io !actors)
def acr_observer__observer_record_restart(o: AcrObserver__Observer, sup_id: int, detail: str) -> bool:
    return acr_observer__obs_call(acr_observer__observer_router(o), acr_observer__obsrecordrestart, sup_id(detail), acr_observer__obsack, None)

# Return all registered supervisor nodes ordered by supervisor ID.
# !caps: (!io !actors)
def acr_observer__observer_tree(o: AcrObserver__Observer) -> list[AcrObserver__ObsSupNode]:
    return acr_observer__obs_call(acr_observer__observer_router(o), acr_observer__obsgettree, None, acr_observer__obstreereply, None)

# Return the latest retained events from the bounded ring buffer in chronological order.
# !caps: (!io !actors)
def acr_observer__observer_events(o: AcrObserver__Observer) -> list[AcrObserver__ObsEvent]:
    return acr_observer__obs_call(acr_observer__observer_router(o), acr_observer__obsgetevents, None, acr_observer__obseventsreply, None)

