# [Alien pure view (python) | 112 fns, 17 structs | 70 effectful]
# effects: spawn=4
from __future__ import annotations
from dataclasses import dataclass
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
def al_sub(s, i, j):  # sub: byte-string slice; bytes that are not valid UTF-8 are kept as surrogate escapes
    if not isinstance(s, str): return s[i:j]
    return s.encode("utf-8", "surrogateescape")[i:j].decode("utf-8", "surrogateescape")
def al_map_get_or(m, k, d):  # preserves nil values when key is present
    if not isinstance(m, dict): raise TypeError("map-get-or: expected map")
    return m[k] if k in m else d
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# module acr_http_pool

# export: httppoolopts, make-httppoolopts, httppoolopts-max-conns-per-origin, httppoolopts-max-idle-ms, httppoolopts-request-timeout-ms, httppoolopts-max-concurrent-streams, httppoolopts-tls-opts, httppoolresp, make-httppoolresp, httppoolresp-status, httppoolresp-headers, httppoolresp-body, httppoolresp-reused, httppoolresp-resumed, httppoolresp-protocol, httppoolstats, make-httppoolstats, httppoolstats-requests, httppoolstats-connects, httppoolstats-reuses, httppoolstats-stale-retries, httppoolstats-idle-evictions, httppoolstats-psk-resumptions, httppoolstats-psk-tickets-cached, httppoolstats-h2-conns-opened, httppoolstats-h2-streams-muxed, httppoolstats-idle-conns, httppoolstats-active-conns, httppool, httppooldial, make-httppooldial, httppooldial-dial-ip, httppooldial-authority, httppooldial-partition-key, httppooldial-tls-opts, httppooldial-max-response-bytes, http-pool-default-opts, http-pool-new, http-pool-request, http-pool-request-opts, http-pool-dial, http-pool-dial-error, http-pool-request-pinned, http-pool-stats, http-pool-close, httppoolreqopts, make-httppoolreqopts, httppoolreqopts-p, httppoolreqopts-deadline-ns, httppoolreqopts-max-header-bytes, httppoolreqopts-max-response-bytes, httppoolreqopts-no-reuse, http-pool-req-opts-default, httppoolrespex, make-httppoolrespex, httppoolrespex-p, httppoolrespex-status, httppoolrespex-header-list, httppoolrespex-head-bytes, httppoolrespex-body, httppoolerr, poolerrinvalid, poolerrtrust, poolerrconnect, poolerrtlsorconnect, poolerrreset0, poolerrreset, poolerrtimeout, poolerrheadtoolarge, poolerrbodytoolarge, poolerrprotocol, poolerrbusy, poolerrclosed, http-pool-request-pinned-ex

import result as res

import acr_net as net

import acr_tls as tls

import acr_tls_asn1 as asn1

import acr_tls_psk as psk

import acr_http_parse as hp

import acr_http_client as hc

import acr_h2 as h2

import acr_grpc_tls as gt

# Heterogeneous response map value type returned by acr_http_client readers.
type AcrHttpPool__RespVal = int | str | dict[str, str]

# Pool configuration bounds and default TLS client options.
@dataclass(frozen=True)
class AcrHttpPool__HttpPoolOpts:
    max_conns_per_origin: int
    max_idle_ms: int
    request_timeout_ms: int
    max_concurrent_streams: int
    tls_opts: dict[str, str]

# Strongly-typed pooled HTTP/HTTPS/H2 response with reuse, PSK resumption, and protocol telemetry.
@dataclass(frozen=True)
class AcrHttpPool__HttpPoolResp:
    status: int
    headers: dict[str, str]
    body: str
    reused: bool
    resumed: bool
    protocol: str

# Opt-in pinned dial target: dial-ip (IPv4 literal) is dialed verbatim, authority ("host[:port]") is sent as
# Host / :authority with its host as TLS SNI, partition-key isolates per top-level site, tls-opts overlays the
# pool TLS options, and max-response-bytes > 0 caps the returned body (0 keeps the 16 MiB reader bound).
@dataclass(frozen=True)
class AcrHttpPool__HttpPoolDial:
    dial_ip: str
    authority: str
    partition_key: str
    tls_opts: dict[str, str]
    max_response_bytes: int

# Aggregate runtime statistics snapshot returned by http-pool-stats.
@dataclass(frozen=True)
class AcrHttpPool__HttpPoolStats:
    requests: int
    connects: int
    reuses: int
    stale_retries: int
    idle_evictions: int
    psk_resumptions: int
    psk_tickets_cached: int
    h2_conns_opened: int
    h2_streams_muxed: int
    idle_conns: int
    active_conns: int

# Monotonic checkout token allocator messages.
@dataclass(frozen=True)
class AcrHttpPool__TokVal:
    tok: int

AcrHttpPool__TokReply = AcrHttpPool__TokVal

@dataclass(frozen=True)
class AcrHttpPool__TokNext:
    reply_to: Pid[AcrHttpPool__TokReply]

@dataclass(frozen=True)
class AcrHttpPool__TokStop:
    pass

AcrHttpPool__TokCmd = AcrHttpPool__TokNext | AcrHttpPool__TokStop

# Opaque handle to an actor-supervised connection pool.
@dataclass(frozen=True)
class AcrHttpPool__HttpPool:
    coord: Pid[AcrHttpPool__PoolCmd]
    tok_gen: Pid[AcrHttpPool__TokCmd]
    opts: AcrHttpPool__HttpPoolOpts

# Default pool configuration: 8 conns/origin, 30 s idle TTL, 10 s request timeout, 100 H2 streams/conn.
def acr_http_pool__http_pool_default_opts() -> AcrHttpPool__HttpPoolOpts:
    return acr_http_pool__make_httppoolopts(8, 30000, 10000, 100, {})

# Clamp positive option value into [lo, hi], substituting dflt when non-positive.
# local
def acr_http_pool__clamp_pos(v: int, dflt: int, lo: int, hi: int) -> int:
    x = (v if (v > 0) else dflt)
    if (x < lo):
        return lo
    elif (x > hi):
        return hi
    else:
        return x

# Normalize user pool options into safe operational bounds.
# local
def acr_http_pool__norm_opts(o: AcrHttpPool__HttpPoolOpts) -> AcrHttpPool__HttpPoolOpts:
    return acr_http_pool__make_httppoolopts(
        acr_http_pool__clamp_pos(acr_http_pool__httppoolopts_max_conns_per_origin(o), 8, 1, 256),
        acr_http_pool__clamp_pos(acr_http_pool__httppoolopts_max_idle_ms(o), 30000, 10, 86400000),
        acr_http_pool__clamp_pos(acr_http_pool__httppoolopts_request_timeout_ms(o), 10000, 50, 86400000),
        acr_http_pool__clamp_pos(acr_http_pool__httppoolopts_max_concurrent_streams(o), 100, 1, 1024),
        acr_http_pool__httppoolopts_tls_opts(o)
    )

# Actor loop handing out strictly monotonic 64-bit sequence tokens; exits when coord stops or TokStop arrives.
# local
# !caps: !actors
def acr_http_pool__tok_gen_loop(seq: int, coord: Pid[AcrHttpPool__PoolCmd]) -> str:
    __xar_msg = recv()  # recv-match
    match __xar_msg:
        case AcrHttpPool__TokNext(reply_to):
            send(reply_to, AcrHttpPool__TokVal(seq))
            return acr_http_pool__tok_gen_loop(al_wrap((seq + 1)), coord)
        case AcrHttpPool__TokStop():
            return sym("stopped")
        case [_xa_m0, p, _] if (_xa_m0 == sym("down") and al_equal(p, coord)):
            return sym("stopped")

# Allocate the next globally unique monotonic token for pool, or -1 if the pool is already stopped.
# local
# !caps: !actors
def acr_http_pool__next_tok(pool: AcrHttpPool__HttpPool) -> int:
    me: Pid[AcrHttpPool__TokReply] = self()
    send(acr_http_pool__httppool_tok_gen(pool), AcrHttpPool__TokNext(me))
    __xar_msg = recv_timeout(2000)  # recv-match
    if __xar_msg is None:
        return -1
    else:
        __xar_m = __xar_msg[1]
        match __xar_m:
            case AcrHttpPool__TokVal(t0):
                return t0

# Non-inlinable hook stub rewritten by src/xa_acr_pass.aln to the runtime's registration-free liveness probe
# (no monitor): whether a local pid names a live actor.
# local
# !caps: !actors
def acr_http_pool____acr_rt_pid_alive[M](p: Pid[M]) -> bool:
    _s = self()
    if al_eq(p, _s):
        return True
    else:
        return pidp(p)

# Compare two ASCII/UTF-8 strings lexicographically by byte value.
# local
def acr_http_pool__str_lt_loop(a: str, b: str, i: int, na: int, nb: int) -> bool:
    if ((i >= na) and (i >= nb)):
        return None
    elif (i >= na):
        return True
    elif (i >= nb):
        return None
    elif (al_at(a, i) < al_at(b, i)):
        return True
    elif (al_at(a, i) > al_at(b, i)):
        return None
    else:
        return acr_http_pool__str_lt_loop(a, b, al_wrap((i + 1)), na, nb)

# Reverse-prepend a prefix of (key-str . sym) pairs onto tail in O(1) stack.
# local
def acr_http_pool__rev_sym_onto(pre: list[tuple[str, str]], tail_2: list[tuple[str, str]]) -> list[tuple[str, str]]:
    if (pre is None):
        return tail_2
    else:
        return acr_http_pool__rev_sym_onto(tail(pre), cons(head(pre), tail_2))

# Tail-recursive insertion of (cons key-str sym) into a sorted list ascending by key-str (O(1) stack).
# local
def acr_http_pool__insert_sym_key_loop(item: tuple[str, str], xs: list[tuple[str, str]], pre: list[tuple[str, str]]) -> list[tuple[str, str]]:
    if (xs is None):
        return acr_http_pool__rev_sym_onto(pre, [item])
    elif al_truthy(acr_http_pool__str_lt_loop(item[0], head(xs)[0], 0, al_len(item[0]), al_len(head(xs)[0]))):
        return acr_http_pool__rev_sym_onto(pre, cons(item, xs))
    else:
        return acr_http_pool__insert_sym_key_loop(item, tail(xs), cons(head(xs), pre))

# Insert (cons key-str sym) into a sorted list ascending by key-str.
# local
def acr_http_pool__insert_sym_key(item: tuple[str, str], xs: list[tuple[str, str]]) -> list[tuple[str, str]]:
    return acr_http_pool__insert_sym_key_loop(item, xs, None)

# Sort symbol keys deterministically by their string names.
# local
def acr_http_pool__sort_sym_keys(ks: list[str], acc: list[tuple[str, str]]) -> list[tuple[str, str]]:
    if (ks is None):
        return acc
    else:
        k = head(ks)
        return acr_http_pool__sort_sym_keys(tail(ks), acr_http_pool__insert_sym_key(cons(str(k), k), acc))

# Hash every sorted TLS security option key/value pair into acc.
# local
def acr_http_pool__hash_tls_opts_loop(m: dict[str, str], ks: list[tuple[str, str]], acc: list[str]) -> list[str]:
    if (ks is None):
        return reverse(acc)
    else:
        k = tail(head(ks))
        ks0 = head(head(ks))
        v = m.get(k)
        return acr_http_pool__hash_tls_opts_loop(m, tail(ks), cons((sha256(ks0) + sha256(v)), acc))

# Compute a canonical 32-byte SHA-256 digest binding scheme, host, port, SNI, ALPN, and ALL TLS security
# options (excluding transient 'session-ticket and 'timeout-ms) so distinct trust scopes never share conns.
# local
def acr_http_pool__tls_scope_digest(scheme: str, host: str, port: int, topts: dict[str, str], alpn: str) -> str:
    sni = al_map_get_or(topts, sym("sni"), host)
    insec = (
        "true"
        if al_equal(al_map_get_or(topts, sym("insecure-skip-verify"), "false"), "true")
        else "false"
    )
    m0 = map_del(map_del(topts, sym("session-ticket")), sym("timeout-ms"))
    m1 = map_put(map_put(map_put(m0, sym("sni"), sni), sym("alpn"), alpn), sym("insecure-skip-verify"), insec)
    sorted = acr_http_pool__sort_sym_keys(map_keys(m1), None)
    hdr = ("alien-http-pool-tls-scope-v1" + sha256(scheme) + sha256(host) + sha256(str(port)))
    parts = acr_http_pool__hash_tls_opts_loop(m1, sorted, [hdr])
    return sha256(bytes_concat(parts))

# Canonical origin + security scope key; TLS schemes ("https", "h2") include full TLS scope digest.
# local
def acr_http_pool__origin_key_for(scheme: str, host: str, port: int, topts: dict[str, str]) -> str:
    if al_equal(scheme, "https"):
        return ("https://" + host + ":" + str(port) + "#" + acr_http_pool__tls_scope_digest("https", host, port, topts, "http/1.1"))
    elif al_equal(scheme, "h2"):
        return ("h2://" + host + ":" + str(port) + "#" + acr_http_pool__tls_scope_digest("h2", host, port, topts, "h2"))
    else:
        return (scheme + "://" + host + ":" + str(port))

# True when s[i, n) holds no control byte, space or DEL (partition keys are opaque visible strings).
# local
def acr_http_pool__visible_p(s: str, i: int, n: int) -> bool:
    if (i >= n):
        return True
    elif ((al_at(s, i) <= 32) or al_num_eq(al_at(s, i), 127)):
        return None
    else:
        return acr_http_pool__visible_p(s, al_wrap((i + 1)), n)

# Drop every caller header whose OWS-trimmed name is "host" (any case) so only the pinned authority is sent.
# local
def acr_http_pool__strip_host_headers(hdrs: dict[str, str], ks: list[str], acc: dict[str, str]) -> dict[str, str]:
    if (ks is None):
        return acc
    else:
        k = head(ks)
        return acr_http_pool__strip_host_headers(hdrs, tail(ks), (
            acc
            if al_equal(hp.http_ascii_lower(hp.http_trim_ows(k)), "host")
            else map_put(acc, k, hdrs.get(k))
        ))

# Reject caller-controlled HTTP/1.1 framing and connection headers (case-insensitive, OWS-trimmed) so a
# caller cannot smuggle pipelined requests or desynchronize keep-alive state on a pooled connection.
# local
def acr_http_pool__pool_h1_headers_safe_p(headers: dict[str, str], keys: list[str]) -> bool:
    if (keys is None):
        return True
    else:
        name = hp.http_ascii_lower(hp.http_trim_ows(head(keys)))
        return (
            acr_http_pool__pool_h1_headers_safe_p(headers, tail(keys))
            if (not (al_equal(name, "transfer-encoding") or
                al_equal(name, "content-length") or
                al_equal(name, "connection")))
            else None
        )

# Pool key binding partition-key, scheme, dial-ip, port, authority, body cap (an H2 connection's max-body) and,
# for TLS, the full TLS scope digest; the "dial:" prefix keeps it disjoint from every legacy origin key.
# local
def acr_http_pool__dial_origin_key(scheme: str, ip: str, port: int, auth: str, part: str, topts: dict[str, str], cap: int) -> str:
    tls_d = (acr_http_pool__tls_scope_digest("https", ip, port, topts, "http/1.1") if al_equal(scheme, "https") else (acr_http_pool__tls_scope_digest("h2", ip, port, topts, "h2") if al_equal(scheme, "h2") else ""))
    return ("dial:" + scheme + "://" + ip + ":" + str(port) + "#" + sha256(
        bytes_concat(
            [
                "alien-http-pool-dial-v1",
                sha256(scheme),
                sha256(ip),
                sha256(str(port)),
                sha256(auth),
                sha256(part),
                sha256(tls_d),
                sha256(str(cap))
            ]
        )
    ))

# One idle HTTP/1.1 or HTTPS connection awaiting reuse before its expiry deadline.
@dataclass(frozen=True)
class AcrHttpPool__IdleTcp:
    fd: int
    expires_ns: int

@dataclass(frozen=True)
class AcrHttpPool__IdleTls:
    conn: tls.Tlsconnection
    expires_ns: int

AcrHttpPool__IdleConn = AcrHttpPool__IdleTcp | AcrHttpPool__IdleTls

# One active multiplexed HTTP/2 client connection for an h2c/h2 origin (draining stops new checkouts).
@dataclass(frozen=True)
class AcrHttpPool__H2Slot:
    id: int
    client: h2.H2client
    in_flight: int
    last_used_ns: int
    draining: bool

# A lease retains the generation-checked TCP handle, even as the borrower spends TLS epochs.
@dataclass(frozen=True)
class AcrHttpPool__LeaseH1:
    origin: str
    handle: int | None

@dataclass(frozen=True)
class AcrHttpPool__LeaseH2Conn:
    origin: str

@dataclass(frozen=True)
class AcrHttpPool__LeaseH2Stream:
    origin: str
    slot_id: int

AcrHttpPool__PoolLease = AcrHttpPool__LeaseH1 | AcrHttpPool__LeaseH2Conn | AcrHttpPool__LeaseH2Stream

# Replies sent from the pool coordinator to caller actors.
@dataclass(frozen=True)
class AcrHttpPool__CheckoutTcp:
    tok: int
    fd: int

@dataclass(frozen=True)
class AcrHttpPool__CheckoutTls:
    tok: int
    conn: tls.Tlsconnection
    ticket: str

@dataclass(frozen=True)
class AcrHttpPool__CheckoutFresh:
    tok: int
    ticket: str

@dataclass(frozen=True)
class AcrHttpPool__H1Opened:
    tok: int
    conn: hp.Dlsrc | None

@dataclass(frozen=True)
class AcrHttpPool__CheckoutH2Use:
    tok: int
    slot_id: int
    client: h2.H2client
    reused: bool

@dataclass(frozen=True)
class AcrHttpPool__CheckoutH2Connect:
    tok: int
    ticket: str

@dataclass(frozen=True)
class AcrHttpPool__CheckoutDenied:
    tok: int
    reason: str

@dataclass(frozen=True)
class AcrHttpPool__PoolCancelAck:
    tok: int

@dataclass(frozen=True)
class AcrHttpPool__PoolStatsRes:
    tok: int
    stats: AcrHttpPool__HttpPoolStats

@dataclass(frozen=True)
class AcrHttpPool__PoolAck:
    tok: int
    ok: bool

AcrHttpPool__PoolReply = AcrHttpPool__CheckoutTcp | AcrHttpPool__CheckoutTls | AcrHttpPool__CheckoutFresh | AcrHttpPool__H1Opened | AcrHttpPool__CheckoutH2Use | AcrHttpPool__CheckoutH2Connect | AcrHttpPool__CheckoutDenied | AcrHttpPool__PoolCancelAck | AcrHttpPool__PoolStatsRes | AcrHttpPool__PoolAck

# Commands accepted by the pool coordinator actor.
@dataclass(frozen=True)
class AcrHttpPool__PoolCheckout:
    origin: str
    h2_p: bool
    reply_to: Pid[AcrHttpPool__PoolReply]
    tok: int

@dataclass(frozen=True)
class AcrHttpPool__PoolWaitCancel:
    origin: str
    h2_p: bool
    reply_to: Pid[AcrHttpPool__PoolReply]
    tok: int

@dataclass(frozen=True)
class AcrHttpPool__PoolH1Opened:
    holder: Pid[AcrHttpPool__PoolReply]
    tok: int
    conn: hp.Dlsrc | None

@dataclass(frozen=True)
class AcrHttpPool__PoolReleaseH1:
    origin: str
    conn: AcrHttpPool__IdleConn | None
    connected: bool
    resumed: bool
    stale_retry: bool
    ticket: str
    holder: Pid[AcrHttpPool__PoolReply]
    tok: int

@dataclass(frozen=True)
class AcrHttpPool__PoolH2Register:
    origin: str
    client: h2.H2client | None
    resumed: bool
    ticket: str
    reply_to: Pid[AcrHttpPool__PoolReply]
    conn_tok: int
    reg_tok: int

@dataclass(frozen=True)
class AcrHttpPool__PoolH2Done:
    origin: str
    slot_id: int
    health: str
    stale_retry: bool
    holder: Pid[AcrHttpPool__PoolReply]
    tok: int

@dataclass(frozen=True)
class AcrHttpPool__PoolStatsReq:
    reply_to: Pid[AcrHttpPool__PoolReply]
    tok: int

@dataclass(frozen=True)
class AcrHttpPool__PoolClose:
    reply_to: Pid[AcrHttpPool__PoolReply]
    tok: int

AcrHttpPool__PoolCmd = AcrHttpPool__PoolCheckout | AcrHttpPool__PoolWaitCancel | AcrHttpPool__PoolH1Opened | AcrHttpPool__PoolReleaseH1 | AcrHttpPool__PoolH2Register | AcrHttpPool__PoolH2Done | AcrHttpPool__PoolStatsReq | AcrHttpPool__PoolClose

# Per-origin state: HTTP/1.1+HTTPS idle queue, active count, H2 slots, PSK ticket, and waiters.
@dataclass(frozen=True)
class AcrHttpPool__OriginSt:
    idle: list[AcrHttpPool__IdleConn]
    active: int
    waiters: list[tuple[Pid[AcrHttpPool__PoolReply], int]]
    h2_slots: list[AcrHttpPool__H2Slot]
    h2_connecting: int
    h2_waiters: list[tuple[Pid[AcrHttpPool__PoolReply], int]]
    ticket: str

# Complete pool coordinator state including active holder leases, monitored PIDs, and graceful-close drain state.
@dataclass(frozen=True)
class AcrHttpPool__PoolSt:
    opts: AcrHttpPool__HttpPoolOpts
    origins: dict[str, AcrHttpPool__OriginSt]
    leases: dict[Pid[AcrHttpPool__PoolReply], dict[int, AcrHttpPool__PoolLease]]
    monitored: dict[Pid[AcrHttpPool__PoolReply], bool]
    closing: bool
    close_waiters: list[tuple[Pid[AcrHttpPool__PoolReply], int]]
    next_h2_id: int
    requests: int
    connects: int
    reuses: int
    stale_retries: int
    idle_evictions: int
    psk_resumptions: int
    h2_conns_opened: int
    h2_streams_muxed: int

# Empty per-origin state record.
# local
def acr_http_pool__empty_origin() -> AcrHttpPool__OriginSt:
    return acr_http_pool__make_originst(None, 0, None, None, 0, None, "")

# True when method is safe for one transparent retry after a 0-byte stale keep-alive EOF/reset.
# local
def acr_http_pool__idempotent_method_p(method: str) -> bool:
    return (
        al_equal(method, "GET") or
        (al_equal(method, "HEAD") or (al_equal(method, "PUT") or al_equal(method, "DELETE")))
    )

# Remaining milliseconds until deadline-ns (0 when expired).
# local
# !caps: !io
def acr_http_pool__ms_left(deadline_ns: int) -> int:
    rem = al_wrap((deadline_ns - net.acr_monotonic_ns()))
    if (rem <= 0):
        return 0
    else:
        return al_wrap((al_wrap((rem + 999999)) // 1000000))

# Safe send ignoring full/dead mailboxes on cleanup or cancel paths.
# local
# !caps: (!actors !try)
def acr_http_pool__safe_send[M](to: Pid[M], msg: M) -> bool:
    r = xa_try((lambda : (send(to, msg), True)[-1]))
    return (vecp(r) and al_eq(al_at(r, 0), sym("ok")))

# Close one IdleConn (plain TCP fd or TLSConnection) cleanly.
# local
# !caps: (!io !try)
def acr_http_pool__close_idle_conn(c: AcrHttpPool__IdleConn) -> bool:
    match c:
        case AcrHttpPool__IdleTcp(fd, _):
            return net.acr_tcp_close(fd)
        case AcrHttpPool__IdleTls(conn, _):
            _ = xa_try((lambda : tls.acr_tls_close(conn)))
            return True

# Close one H2Client asynchronously so the coordinator never blocks on transport teardown.
# local
# !caps: (!io !actors !try)
def acr_http_pool__close_h2_async(cli: h2.H2client) -> bool:
    spawn((lambda : (xa_try((lambda : h2.acr_h2_close(cli))), sym("closed"))[-1]), None)
    return True

# Extract the stable transport handle without relying on an old TLS epoch to close it.
# local
def acr_http_pool__src_handle(s: hp.Dlsrc) -> int:
    __xar_m = s
    if False:
        return fd
    elif False:
        __xar_m_2 = tc
        if False:
            return fd
        else:
            return None
    else:
        return None

# The handle remains safe to close after another path closes the same generation.
# local
def acr_http_pool__idle_handle(c: AcrHttpPool__IdleConn) -> int:
    match c:
        case AcrHttpPool__IdleTcp(fd, _):
            return fd
        case AcrHttpPool__IdleTls(tc, _):
            return acr_http_pool__src_handle(hp.dltls(tc))

# Expiry timestamp in ns of an IdleConn.
# local
def acr_http_pool__idle_expires(c: AcrHttpPool__IdleConn) -> int:
    match c:
        case AcrHttpPool__IdleTcp(_, exp):
            return exp
        case AcrHttpPool__IdleTls(_, exp):
            return exp

# Close every IdleConn in xs and return the count closed.
# local
# !caps: (!io !try)
def acr_http_pool__close_idle_list(xs: list[AcrHttpPool__IdleConn], acc: int) -> int:
    if (xs is None):
        return acc
    else:
        acr_http_pool__close_idle_conn(head(xs))
        return acr_http_pool__close_idle_list(tail(xs), al_wrap((acc + 1)))

# Partition idle entries into unexpired (kept in order) and expired (closed immediately).
# local
# !caps: (!io !try)
def acr_http_pool__prune_idle_list(xs: list[AcrHttpPool__IdleConn], now: int, keep: list[AcrHttpPool__IdleConn], evicted: int) -> tuple[list[AcrHttpPool__IdleConn], int]:
    if (xs is None):
        return cons(reverse(keep), evicted)
    else:
        c = head(xs)
        if (acr_http_pool__idle_expires(c) <= now):
            acr_http_pool__close_idle_conn(c)
            return acr_http_pool__prune_idle_list(tail(xs), now, keep, al_wrap((evicted + 1)))
        else:
            return acr_http_pool__prune_idle_list(tail(xs), now, cons(c, keep), evicted)

# Evict idle H2 slots (in-flight == 0) that are past idle-ns or draining; returns (cons kept evicted).
# local
# !caps: (!io !actors !try)
def acr_http_pool__prune_h2_slots(slots: list[AcrHttpPool__H2Slot], now: int, idle_ns: int, keep: list[AcrHttpPool__H2Slot], evicted: int) -> tuple[list[AcrHttpPool__H2Slot], int]:
    if (slots is None):
        return cons(reverse(keep), evicted)
    else:
        s = head(slots)
        if (al_num_eq(acr_http_pool__h2slot_in_flight(s), 0) and
            (al_truthy(acr_http_pool__h2slot_draining(s)) or
                (al_wrap((acr_http_pool__h2slot_last_used_ns(s) + idle_ns)) <= now))):
            acr_http_pool__close_h2_async(acr_http_pool__h2slot_client(s))
            return acr_http_pool__prune_h2_slots(tail(slots), now, idle_ns, keep, al_wrap((evicted + 1)))
        else:
            return acr_http_pool__prune_h2_slots(tail(slots), now, idle_ns, cons(s, keep), evicted)

# No outstanding work can depend on an origin once its leases and waiters are gone.
# local
def acr_http_pool__origin_quiescent_p(o: AcrHttpPool__OriginSt) -> bool:
    return (
        (
            (
                (
                    acr_http_pool__h2_slots_idle_p(acr_http_pool__originst_h2_slots(o))
                    if (acr_http_pool__originst_h2_waiters(o) is None)
                    else None
                )
                if (acr_http_pool__originst_waiters(o) is None)
                else None
            )
            if al_num_eq(acr_http_pool__originst_h2_connecting(o), 0)
            else None
        )
        if al_num_eq(acr_http_pool__originst_active(o), 0)
        else None
    )

# Do not evict an H2 origin while any multiplexed stream still uses it.
# local
def acr_http_pool__h2_slots_idle_p(xs: list[AcrHttpPool__H2Slot]) -> bool:
    return (
        True
        if (xs is None)
        else (
            acr_http_pool__h2_slots_idle_p(tail(xs))
            if al_num_eq(acr_http_pool__h2slot_in_flight(head(xs)), 0)
            else None
        )
    )

# Evict expired connections and tickets, then drop origins with no remaining state.
# local
# !caps: (!io !actors !try)
def acr_http_pool__prune_all_origins(st: AcrHttpPool__PoolSt, ks: list[str], now: int) -> AcrHttpPool__PoolSt:
    if (ks is None):
        return st
    else:
        k = head(ks)
        o = acr_http_pool__poolst_origins(st).get(k)
        idle_ns = al_wrap((acr_http_pool__httppoolopts_max_idle_ms(acr_http_pool__poolst_opts(st)) * 1000000))
        pr1 = acr_http_pool__prune_idle_list(acr_http_pool__originst_idle(o), now, None, 0)
        pr2 = acr_http_pool__prune_h2_slots(acr_http_pool__originst_h2_slots(o), now, idle_ns, None, 0)
        ticket = acr_http_pool__fresh_ticket_or_empty(acr_http_pool__originst_ticket(o))
        o1 = acr_http_pool__originst_with_ticket(
            acr_http_pool__originst_with_h2_slots(acr_http_pool__originst_with_idle(o, head(pr1)), head(pr2)),
            ticket
        )
        ev = al_wrap((tail(pr1) + tail(pr2)))
        empty = (
            (
                (acr_http_pool__origin_quiescent_p(o1) if al_equal(ticket, "") else None)
                if (head(pr2) is None)
                else None
            )
            if (head(pr1) is None)
            else None
        )
        origins = acr_http_pool__poolst_origins(st)
        st1 = acr_http_pool__poolst_with_idle_evictions(
            acr_http_pool__poolst_with_origins(
                st,
                (map_del(origins, k) if al_truthy(empty) else map_put(origins, k, o1))
            ),
            al_wrap((acr_http_pool__poolst_idle_evictions(st) + ev))
        )
        return acr_http_pool__prune_all_origins(st1, tail(ks), now)

# Bound retained origin keys, including those holding only idle sockets or TLS tickets.
# local
def acr_http_pool__max_origins() -> int:
    return 256

# Evict one quiescent origin under table pressure, even if it still has idle sockets or a fresh ticket.
# local
# !caps: (!io !actors !try)
def acr_http_pool__evict_origin(st: AcrHttpPool__PoolSt, ks: list[str]) -> AcrHttpPool__PoolSt:
    if (ks is None):
        return st
    else:
        os = acr_http_pool__poolst_origins(st)
        k = head(ks)
        o = os.get(k)
        if (not al_truthy(acr_http_pool__origin_quiescent_p(o))):
            return acr_http_pool__evict_origin(st, tail(ks))
        else:
            h1 = acr_http_pool__close_idle_list(acr_http_pool__originst_idle(o), 0)
            h2_2 = acr_http_pool__originst_h2_slots(o)
            acr_http_pool__drain_h2_slots_on_close(h2_2, None)
            return acr_http_pool__poolst_with_idle_evictions(
                acr_http_pool__poolst_with_origins(st, map_del(os, k)),
                al_wrap((acr_http_pool__poolst_idle_evictions(st) + al_wrap((h1 + al_len(h2_2)))))
            )

# Earliest idle expiry timestamp across a single H1 idle list.
# local
def acr_http_pool__min_idle_exp(xs: list[AcrHttpPool__IdleConn], best: int) -> int:
    if (xs is None):
        return best
    else:
        e = acr_http_pool__idle_expires(head(xs))
        return acr_http_pool__min_idle_exp(tail(xs), (e if (al_num_eq(best, 0) or (e < best)) else best))

# Earliest idle expiry timestamp across idle (in-flight == 0) H2 slots.
# local
def acr_http_pool__min_h2_exp(slots: list[AcrHttpPool__H2Slot], idle_ns: int, best: int) -> int:
    if (slots is None):
        return best
    else:
        s = head(slots)
        if al_num_eq(acr_http_pool__h2slot_in_flight(s), 0):
            e = al_wrap((acr_http_pool__h2slot_last_used_ns(s) + idle_ns))
            return acr_http_pool__min_h2_exp(tail(slots), idle_ns, (e if (al_num_eq(best, 0) or (e < best)) else best))
        else:
            return acr_http_pool__min_h2_exp(tail(slots), idle_ns, best)

# Earliest idle expiry timestamp across all origins (0 when no idle connections exist).
# local
def acr_http_pool__next_evict_ns(origins: dict[str, AcrHttpPool__OriginSt], ks: list[str], idle_ns: int, best: int) -> int:
    if (ks is None):
        return best
    else:
        o = origins.get(head(ks))
        b1 = acr_http_pool__min_idle_exp(acr_http_pool__originst_idle(o), best)
        b2 = acr_http_pool__min_h2_exp(acr_http_pool__originst_h2_slots(o), idle_ns, b1)
        return acr_http_pool__next_evict_ns(origins, tail(ks), idle_ns, b2)

# Remove a waiter matching both reply-to pid and tok from a waiter queue.
# local
def acr_http_pool__drop_waiter(ws: list[tuple[Pid[AcrHttpPool__PoolReply], int]], who: Pid[AcrHttpPool__PoolReply], tok: int, acc: list[tuple[Pid[AcrHttpPool__PoolReply], int]]) -> list[tuple[Pid[AcrHttpPool__PoolReply], int]]:
    if (ws is None):
        return reverse(acc)
    elif (al_equal(head(head(ws)), who) and al_num_eq(tail(head(ws)), tok)):
        return acr_http_pool__drop_waiter(tail(ws), who, tok, acc)
    else:
        return acr_http_pool__drop_waiter(tail(ws), who, tok, cons(head(ws), acc))

# Remove every waiter belonging to exited actor who from a waiter queue.
# local
def acr_http_pool__drop_waiters_of(ws: list[tuple[Pid[AcrHttpPool__PoolReply], int]], who: Pid[AcrHttpPool__PoolReply], acc: list[tuple[Pid[AcrHttpPool__PoolReply], int]]) -> list[tuple[Pid[AcrHttpPool__PoolReply], int]]:
    if (ws is None):
        return reverse(acc)
    elif al_equal(head(head(ws)), who):
        return acr_http_pool__drop_waiters_of(tail(ws), who, acc)
    else:
        return acr_http_pool__drop_waiters_of(tail(ws), who, cons(head(ws), acc))

# Reply CheckoutDenied to every waiting actor in ws.
# local
# !caps: (!actors !try)
def acr_http_pool__fail_waiters(ws: list[tuple[Pid[AcrHttpPool__PoolReply], int]], reason: str) -> bool:
    if (ws is None):
        return True
    else:
        acr_http_pool__safe_send(head(head(ws)), AcrHttpPool__CheckoutDenied(tail(head(ws)), reason))
        return acr_http_pool__fail_waiters(tail(ws), reason)

# Reply PoolAck to every pending PoolClose caller.
# local
# !caps: (!actors !try)
def acr_http_pool__ack_close_waiters(ws: list[tuple[Pid[AcrHttpPool__PoolReply], int]], ok: bool) -> bool:
    if (ws is None):
        return True
    else:
        acr_http_pool__safe_send(head(head(ws)), AcrHttpPool__PoolAck(tail(head(ws)), ok))
        return acr_http_pool__ack_close_waiters(tail(ws), ok)

# Close idle H2 slots immediately and mark busy H2 slots as draining during PoolClose.
# local
# !caps: (!io !actors !try)
def acr_http_pool__drain_h2_slots_on_close(slots: list[AcrHttpPool__H2Slot], keep: list[AcrHttpPool__H2Slot]) -> list[AcrHttpPool__H2Slot]:
    if (slots is None):
        return reverse(keep)
    else:
        s = head(slots)
        if al_num_eq(acr_http_pool__h2slot_in_flight(s), 0):
            acr_http_pool__close_h2_async(acr_http_pool__h2slot_client(s))
            return acr_http_pool__drain_h2_slots_on_close(tail(slots), keep)
        else:
            return acr_http_pool__drain_h2_slots_on_close(tail(slots), cons(acr_http_pool__h2slot_with_draining(s, True), keep))

# Begin graceful close across all origins: close idle conns/H2 slots, mark busy H2 draining, fail waiters.
# local
# !caps: (!io !actors !try)
def acr_http_pool__begin_close_origins(origins: dict[str, AcrHttpPool__OriginSt], ks: list[str]) -> dict[str, AcrHttpPool__OriginSt]:
    if (ks is None):
        return origins
    else:
        k = head(ks)
        o = origins.get(k)
        acr_http_pool__close_idle_list(acr_http_pool__originst_idle(o), 0)
        acr_http_pool__fail_waiters(acr_http_pool__originst_waiters(o), "pool closed")
        acr_http_pool__fail_waiters(acr_http_pool__originst_h2_waiters(o), "pool closed")
        rem_h2 = acr_http_pool__drain_h2_slots_on_close(acr_http_pool__originst_h2_slots(o), None)
        o1 = acr_http_pool__originst_with_h2_waiters(
            acr_http_pool__originst_with_h2_slots(
                acr_http_pool__originst_with_waiters(acr_http_pool__originst_with_idle(o, None), None),
                rem_h2
            ),
            None
        )
        return acr_http_pool__begin_close_origins(map_put(origins, k, o1), tail(ks))

# True when zero in-flight H1 requests, zero H2 connects, and zero busy H2 slots remain across all origins.
# local
def acr_http_pool__origins_drained_p(origins: dict[str, AcrHttpPool__OriginSt], ks: list[str]) -> bool:
    if (ks is None):
        return True
    else:
        o = origins.get(head(ks))
        if ((acr_http_pool__originst_active(o) > 0) or
            (acr_http_pool__originst_h2_connecting(o) > 0) or
            (not (acr_http_pool__originst_h2_slots(o) is None))):
            return None
        else:
            return acr_http_pool__origins_drained_p(origins, tail(ks))

# Record a holder's active lease, monitoring each caller PID at most once until its 'down arrives.
# local
# !caps: !actors
def acr_http_pool__track_lease(st: AcrHttpPool__PoolSt, holder: Pid[AcrHttpPool__PoolReply], tok: int, lease: AcrHttpPool__PoolLease) -> AcrHttpPool__PoolSt:
    ls = acr_http_pool__poolst_leases(st)
    hm = al_map_get_or(ls, holder, None)
    mon = acr_http_pool__poolst_monitored(st)
    st0 = (
        st
        if (holder in mon)
        else (monitor(holder), acr_http_pool__poolst_with_monitored(st, map_put(mon, holder, True)))[-1]
    )
    return acr_http_pool__poolst_with_leases(
        st0,
        map_put(ls, holder, map_put(({} if (hm is None) else hm), tok, lease))
    )

# Look up the lease before accepting a socket from a fresh connector or releasing a handle.
# local
def acr_http_pool__holder_lease(st: AcrHttpPool__PoolSt, holder: Pid[AcrHttpPool__PoolReply], tok: int) -> AcrHttpPool__PoolLease | None:
    hm = al_map_get_or(acr_http_pool__poolst_leases(st), holder, None)
    if (hm is None):
        return None
    else:
        return al_map_get_or(hm, tok, None)

# Remove a holder's lease for tok; returns (cons updated-st found-bool).
# local
def acr_http_pool__untrack_lease(st: AcrHttpPool__PoolSt, holder: Pid[AcrHttpPool__PoolReply], tok: int) -> tuple[AcrHttpPool__PoolSt, bool]:
    ls = acr_http_pool__poolst_leases(st)
    hm = al_map_get_or(ls, holder, None)
    if ((hm is None) or (not (tok in hm))):
        return cons(st, None)
    else:
        hm1 = map_del(hm, tok)
        ls1 = (map_del(ls, holder) if al_num_eq(al_len(hm1), 0) else map_put(ls, holder, hm1))
        return cons(acr_http_pool__poolst_with_leases(st, ls1), True)

# Aggregate idle/active/ticket counts across origins for http-pool-stats.
# local
def acr_http_pool__sum_origin_counts(origins: dict[str, AcrHttpPool__OriginSt], ks: list[str], idle_c: int, act_c: int, tkt_c: int) -> tuple[int, int, int]:
    if (ks is None):
        return [idle_c, act_c, tkt_c]
    else:
        o = origins.get(head(ks))
        ic = al_wrap((idle_c + al_len(acr_http_pool__originst_idle(o))))
        ac = al_wrap((act_c + al_wrap((acr_http_pool__originst_active(o) + al_len(acr_http_pool__originst_h2_slots(o))))))
        tc = (al_wrap((tkt_c + 1)) if (al_len(acr_http_pool__originst_ticket(o)) > 0) else tkt_c)
        return acr_http_pool__sum_origin_counts(origins, tail(ks), ic, ac, tc)

# Build an HttpPoolStats snapshot from current coordinator state.
# local
def acr_http_pool__build_stats(st: AcrHttpPool__PoolSt) -> AcrHttpPool__HttpPoolStats:
    c = acr_http_pool__sum_origin_counts(acr_http_pool__poolst_origins(st), map_keys(acr_http_pool__poolst_origins(st)), 0, 0, 0)
    return acr_http_pool__make_httppoolstats(
        acr_http_pool__poolst_requests(st),
        acr_http_pool__poolst_connects(st),
        acr_http_pool__poolst_reuses(st),
        acr_http_pool__poolst_stale_retries(st),
        acr_http_pool__poolst_idle_evictions(st),
        acr_http_pool__poolst_psk_resumptions(st),
        al_at(c, 2),
        acr_http_pool__poolst_h2_conns_opened(st),
        acr_http_pool__poolst_h2_streams_muxed(st),
        al_at(c, 0),
        al_at(c, 1)
    )

# Count non-draining H2 slots for an origin.
# local
def acr_http_pool__h2_live_slot_count(slots: list[AcrHttpPool__H2Slot], acc: int) -> int:
    if (slots is None):
        return acc
    else:
        return acr_http_pool__h2_live_slot_count(tail(slots), (acc if al_truthy(acr_http_pool__h2slot_draining(head(slots))) else al_wrap((acc + 1))))

# Find the first non-draining H2Slot with in-flight < max-streams, returning (cons matched updated-slots).
# local
def acr_http_pool__h2_acquire_slot(slots: list[AcrHttpPool__H2Slot], max_s: int, now: int, acc: list[AcrHttpPool__H2Slot]) -> tuple[AcrHttpPool__H2Slot | None, list[AcrHttpPool__H2Slot]]:
    if (slots is None):
        return cons(None, reverse(acc))
    else:
        s = head(slots)
        if ((not al_truthy(acr_http_pool__h2slot_draining(s))) and
            (acr_http_pool__h2slot_in_flight(s) < max_s)):
            s1 = acr_http_pool__h2slot_with_last_used_ns(
                acr_http_pool__h2slot_with_in_flight(s, al_wrap((acr_http_pool__h2slot_in_flight(s) + 1))),
                now
            )
            return cons(s1, append(reverse(acc), cons(s1, tail(slots))))
        else:
            return acr_http_pool__h2_acquire_slot(tail(slots), max_s, now, cons(s, acc))

# Transfer a checked-out connection without dropping the coordinator's closeable reference.
# local
# !caps: (!actors !try)
def acr_http_pool__grant_h1(st: AcrHttpPool__PoolSt, origin: str, holder: Pid[AcrHttpPool__PoolReply], tok: int, c: AcrHttpPool__IdleConn | None, ticket: str) -> tuple[AcrHttpPool__PoolSt, bool]:
    next = acr_http_pool__track_lease(st, holder, tok, AcrHttpPool__LeaseH1(origin, (None if (c is None) else acr_http_pool__idle_handle(c))))
    ok = (
        (lambda __xar_m: (
            (lambda fd: acr_http_pool__safe_send(holder, AcrHttpPool__CheckoutTcp(tok, fd)))(__xar_m.fd)
            if isinstance(__xar_m, AcrHttpPool__IdleTcp)
            else (
                (lambda tc: acr_http_pool__safe_send(holder, AcrHttpPool__CheckoutTls(tok, tc, ticket)))(__xar_m.conn)
                if isinstance(__xar_m, AcrHttpPool__IdleTls)
                else acr_http_pool__safe_send(holder, AcrHttpPool__CheckoutFresh(tok, ticket))
            )
        ))(c)
        if al_truthy(acr_http_pool____acr_rt_pid_alive(holder))
        else None
    )
    return cons(next, ok)

# Abandon an undelivered grant; close the handle before freeing the slot.
# local
# !caps: (!io !actors !try)
def acr_http_pool__abandon_h1(st: AcrHttpPool__PoolSt, origin: str, holder: Pid[AcrHttpPool__PoolReply], tok: int, handle: int | None) -> AcrHttpPool__PoolSt:
    if (handle is None):
        None
    else:
        net.acr_tcp_close(handle)
    return acr_http_pool__release_h1_core(head(acr_http_pool__untrack_lease(st, holder, tok)), origin, None)

# Handle an HTTP/1.1 or HTTPS checkout request for origin.
# local
# !caps: (!io !actors !try)
def acr_http_pool__coord_checkout_h1(st: AcrHttpPool__PoolSt, origin: str, reply_to: Pid[AcrHttpPool__PoolReply], tok: int, now: int) -> AcrHttpPool__PoolSt:
    if al_truthy(acr_http_pool__poolst_closing(st)):
        acr_http_pool__safe_send(reply_to, AcrHttpPool__CheckoutDenied(tok, "pool closed"))
        return st
    else:
        o0 = al_map_get_or(acr_http_pool__poolst_origins(st), origin, acr_http_pool__empty_origin())
        pr = acr_http_pool__prune_idle_list(acr_http_pool__originst_idle(o0), now, None, 0)
        o = acr_http_pool__originst_with_idle(o0, head(pr))
        st0 = acr_http_pool__poolst_with_idle_evictions(
            acr_http_pool__poolst_with_requests(st, al_wrap((acr_http_pool__poolst_requests(st) + 1))),
            al_wrap((acr_http_pool__poolst_idle_evictions(st) + tail(pr)))
        )
        idle = acr_http_pool__originst_idle(o)
        max_c = acr_http_pool__httppoolopts_max_conns_per_origin(acr_http_pool__poolst_opts(st0))
        if (not (idle is None)):
            c = head(idle)
            o1 = acr_http_pool__originst_with_active(
                acr_http_pool__originst_with_idle(o, tail(idle)),
                al_wrap((acr_http_pool__originst_active(o) + 1))
            )
            st1 = acr_http_pool__poolst_with_reuses(
                acr_http_pool__poolst_with_origins(st0, map_put(acr_http_pool__poolst_origins(st0), origin, o1)),
                al_wrap((acr_http_pool__poolst_reuses(st0) + 1))
            )
            g = acr_http_pool__grant_h1(st1, origin, reply_to, tok, c, acr_http_pool__originst_ticket(o))
            if al_truthy(tail(g)):
                return head(g)
            else:
                return acr_http_pool__abandon_h1(head(g), origin, reply_to, tok, acr_http_pool__idle_handle(c))
        elif (acr_http_pool__originst_active(o) < max_c):
            o1 = acr_http_pool__originst_with_active(o, al_wrap((acr_http_pool__originst_active(o) + 1)))
            st1 = acr_http_pool__poolst_with_origins(st0, map_put(acr_http_pool__poolst_origins(st0), origin, o1))
            g = acr_http_pool__grant_h1(st1, origin, reply_to, tok, None, acr_http_pool__originst_ticket(o))
            if al_truthy(tail(g)):
                return head(g)
            else:
                return acr_http_pool__abandon_h1(head(g), origin, reply_to, tok, None)
        elif al_truthy(acr_http_pool____acr_rt_pid_alive(reply_to)):
            o1 = acr_http_pool__originst_with_waiters(
                o,
                append(acr_http_pool__originst_waiters(o), [cons(reply_to, tok)])
            )
            return acr_http_pool__poolst_with_origins(st0, map_put(acr_http_pool__poolst_origins(st0), origin, o1))
        else:
            return st0

# Handle an H2 (h2c or h2 over TLS) checkout request for origin, sharing non-draining slots up to max-streams.
# local
# !caps: (!actors !try)
def acr_http_pool__coord_checkout_h2(st: AcrHttpPool__PoolSt, origin: str, reply_to: Pid[AcrHttpPool__PoolReply], tok: int, now: int) -> AcrHttpPool__PoolSt:
    if al_truthy(acr_http_pool__poolst_closing(st)):
        acr_http_pool__safe_send(reply_to, AcrHttpPool__CheckoutDenied(tok, "pool closed"))
        return st
    else:
        o = al_map_get_or(acr_http_pool__poolst_origins(st), origin, acr_http_pool__empty_origin())
        st0 = acr_http_pool__poolst_with_requests(st, al_wrap((acr_http_pool__poolst_requests(st) + 1)))
        max_c = acr_http_pool__httppoolopts_max_conns_per_origin(acr_http_pool__poolst_opts(st0))
        max_s = acr_http_pool__httppoolopts_max_concurrent_streams(acr_http_pool__poolst_opts(st0))
        live_cnt = acr_http_pool__h2_live_slot_count(acr_http_pool__originst_h2_slots(o), 0)
        acq = acr_http_pool__h2_acquire_slot(acr_http_pool__originst_h2_slots(o), max_s, now, None)
        slot = head(acq)
        if (not al_truthy(acr_http_pool____acr_rt_pid_alive(reply_to))):
            return st0
        elif (not (slot is None)):
            if al_truthy(acr_http_pool__safe_send(reply_to, AcrHttpPool__CheckoutH2Use(
                tok,
                acr_http_pool__h2slot_id(slot),
                acr_http_pool__h2slot_client(slot),
                True
            ))):
                return acr_http_pool__track_lease(acr_http_pool__poolst_with_h2_streams_muxed(
                    acr_http_pool__poolst_with_reuses(
                        acr_http_pool__poolst_with_origins(
                            st0,
                            map_put(acr_http_pool__poolst_origins(st0), origin, acr_http_pool__originst_with_h2_slots(o, tail(acq)))
                        ),
                        al_wrap((acr_http_pool__poolst_reuses(st0) + 1))
                    ),
                    al_wrap((acr_http_pool__poolst_h2_streams_muxed(st0) + 1))
                ), reply_to, tok, AcrHttpPool__LeaseH2Stream(origin, acr_http_pool__h2slot_id(slot)))
            else:
                return st0
        elif (al_num_eq(live_cnt, 0) and (acr_http_pool__originst_h2_connecting(o) > 0)):
            o1 = acr_http_pool__originst_with_h2_waiters(
                o,
                append(acr_http_pool__originst_h2_waiters(o), [cons(reply_to, tok)])
            )
            return acr_http_pool__poolst_with_origins(st0, map_put(acr_http_pool__poolst_origins(st0), origin, o1))
        elif (al_wrap((live_cnt + acr_http_pool__originst_h2_connecting(o))) < max_c):
            if al_truthy(acr_http_pool__safe_send(reply_to, AcrHttpPool__CheckoutH2Connect(tok, acr_http_pool__originst_ticket(o)))):
                o1 = acr_http_pool__originst_with_h2_connecting(
                    o,
                    al_wrap((acr_http_pool__originst_h2_connecting(o) + 1))
                )
                return acr_http_pool__track_lease(acr_http_pool__poolst_with_origins(st0, map_put(acr_http_pool__poolst_origins(st0), origin, o1)), reply_to, tok, AcrHttpPool__LeaseH2Conn(origin))
            else:
                return st0
        else:
            o1 = acr_http_pool__originst_with_h2_waiters(
                o,
                append(acr_http_pool__originst_h2_waiters(o), [cons(reply_to, tok)])
            )
            return acr_http_pool__poolst_with_origins(st0, map_put(acr_http_pool__poolst_origins(st0), origin, o1))

# Dispatch waiting H2 actors onto available non-draining slots or allow one to open a fresh H2 connection.
# local
# !caps: (!actors !try)
def acr_http_pool__h2_wake_waiters(st: AcrHttpPool__PoolSt, origin: str, o: AcrHttpPool__OriginSt, now: int) -> AcrHttpPool__PoolSt:
    ws = acr_http_pool__originst_h2_waiters(o)
    if ((ws is None) or al_truthy(acr_http_pool__poolst_closing(st))):
        return acr_http_pool__poolst_with_origins(st, map_put(acr_http_pool__poolst_origins(st), origin, o))
    else:
        w = head(ws)
        max_s = acr_http_pool__httppoolopts_max_concurrent_streams(acr_http_pool__poolst_opts(st))
        max_c = acr_http_pool__httppoolopts_max_conns_per_origin(acr_http_pool__poolst_opts(st))
        live_cnt = acr_http_pool__h2_live_slot_count(acr_http_pool__originst_h2_slots(o), 0)
        acq = acr_http_pool__h2_acquire_slot(acr_http_pool__originst_h2_slots(o), max_s, now, None)
        slot = head(acq)
        if (not al_truthy(acr_http_pool____acr_rt_pid_alive(head(w)))):
            return acr_http_pool__h2_wake_waiters(st, origin, acr_http_pool__originst_with_h2_waiters(o, tail(ws)), now)
        elif (not (slot is None)):
            if al_truthy(acr_http_pool__safe_send(head(w), AcrHttpPool__CheckoutH2Use(
                tail(w),
                acr_http_pool__h2slot_id(slot),
                acr_http_pool__h2slot_client(slot),
                True
            ))):
                o1 = acr_http_pool__originst_with_h2_waiters(
                    acr_http_pool__originst_with_h2_slots(o, tail(acq)),
                    tail(ws)
                )
                st1 = acr_http_pool__track_lease(acr_http_pool__poolst_with_h2_streams_muxed(
                    acr_http_pool__poolst_with_reuses(st, al_wrap((acr_http_pool__poolst_reuses(st) + 1))),
                    al_wrap((acr_http_pool__poolst_h2_streams_muxed(st) + 1))
                ), head(w), tail(w), AcrHttpPool__LeaseH2Stream(origin, acr_http_pool__h2slot_id(slot)))
                return acr_http_pool__h2_wake_waiters(st1, origin, o1, now)
            else:
                return acr_http_pool__h2_wake_waiters(st, origin, acr_http_pool__originst_with_h2_waiters(o, tail(ws)), now)
        elif (al_num_eq(acr_http_pool__originst_h2_connecting(o), 0) and (live_cnt < max_c)):
            if al_truthy(acr_http_pool__safe_send(head(w), AcrHttpPool__CheckoutH2Connect(tail(w), acr_http_pool__originst_ticket(o)))):
                o1 = acr_http_pool__originst_with_h2_connecting(acr_http_pool__originst_with_h2_waiters(o, tail(ws)), 1)
                return acr_http_pool__track_lease(acr_http_pool__poolst_with_origins(st, map_put(acr_http_pool__poolst_origins(st), origin, o1)), head(w), tail(w), AcrHttpPool__LeaseH2Conn(origin))
            else:
                return acr_http_pool__h2_wake_waiters(st, origin, acr_http_pool__originst_with_h2_waiters(o, tail(ws)), now)
        else:
            return acr_http_pool__poolst_with_origins(st, map_put(acr_http_pool__poolst_origins(st), origin, o))

# Release one H1 slot on origin (handing conn directly to next waiter, pooling, or closing if pool closing).
# local
# !caps: (!io !actors !try)
def acr_http_pool__release_h1_core(st: AcrHttpPool__PoolSt, origin: str, conn: AcrHttpPool__IdleConn | None) -> AcrHttpPool__PoolSt:
    o1 = al_map_get_or(acr_http_pool__poolst_origins(st), origin, acr_http_pool__empty_origin())
    ws = acr_http_pool__originst_waiters(o1)
    if al_truthy(acr_http_pool__poolst_closing(st)):
        if (not (conn is None)):
            acr_http_pool__close_idle_conn(conn)
        act = (
            al_wrap((acr_http_pool__originst_active(o1) - 1))
            if (acr_http_pool__originst_active(o1) > 0)
            else 0
        )
        o2 = acr_http_pool__originst_with_active(o1, act)
        return acr_http_pool__poolst_with_origins(st, map_put(acr_http_pool__poolst_origins(st), origin, o2))
    elif (not (ws is None)):
        w = head(ws)
        o2 = acr_http_pool__originst_with_waiters(o1, tail(ws))
        st1 = acr_http_pool__poolst_with_origins(st, map_put(acr_http_pool__poolst_origins(st), origin, o2))
        st2 = (
            st1
            if (conn is None)
            else acr_http_pool__poolst_with_reuses(st1, al_wrap((acr_http_pool__poolst_reuses(st1) + 1)))
        )
        g = acr_http_pool__grant_h1(st2, origin, head(w), tail(w), conn, acr_http_pool__originst_ticket(o2))
        if al_truthy(tail(g)):
            return head(g)
        else:
            if (conn is None):
                None
            else:
                net.acr_tcp_close(acr_http_pool__idle_handle(conn))
            return acr_http_pool__release_h1_core(head(acr_http_pool__untrack_lease(head(g), head(w), tail(w))), origin, None)
    else:
        act = (
            al_wrap((acr_http_pool__originst_active(o1) - 1))
            if (acr_http_pool__originst_active(o1) > 0)
            else 0
        )
        idle1 = (
            acr_http_pool__originst_idle(o1)
            if (conn is None)
            else cons(conn, acr_http_pool__originst_idle(o1))
        )
        o2 = acr_http_pool__originst_with_active(acr_http_pool__originst_with_idle(o1, idle1), act)
        return acr_http_pool__poolst_with_origins(st, map_put(acr_http_pool__poolst_origins(st), origin, o2))

# Handle PoolReleaseH1: untrack holder lease, update stats/ticket, and return/close conn.
# local
# !caps: (!io !actors !try)
def acr_http_pool__coord_release_h1(st: AcrHttpPool__PoolSt, origin: str, conn: AcrHttpPool__IdleConn | None, connected: bool, resumed: bool, stale_retry: bool, ticket: str, holder: Pid[AcrHttpPool__PoolReply], tok: int) -> AcrHttpPool__PoolSt:
    lease = acr_http_pool__holder_lease(st, holder, tok)
    st0 = head(acr_http_pool__untrack_lease(st, holder, tok))
    if (lease is None):
        if (not (conn is None)):
            acr_http_pool__close_idle_conn(conn)
        return st0
    else:
        o0 = al_map_get_or(acr_http_pool__poolst_origins(st0), origin, acr_http_pool__empty_origin())
        o1 = (acr_http_pool__originst_with_ticket(o0, ticket) if (al_len(ticket) > 0) else o0)
        st1 = acr_http_pool__poolst_with_psk_resumptions(
            acr_http_pool__poolst_with_stale_retries(
                acr_http_pool__poolst_with_connects(
                    acr_http_pool__poolst_with_origins(st0, map_put(acr_http_pool__poolst_origins(st0), origin, o1)),
                    (
                        al_wrap((acr_http_pool__poolst_connects(st0) + 1))
                        if al_truthy(connected)
                        else acr_http_pool__poolst_connects(st0)
                    )
                ),
                (
                    al_wrap((acr_http_pool__poolst_stale_retries(st0) + 1))
                    if al_truthy(stale_retry)
                    else acr_http_pool__poolst_stale_retries(st0)
                )
            ),
            (
                al_wrap((acr_http_pool__poolst_psk_resumptions(st0) + 1))
                if al_truthy(resumed)
                else acr_http_pool__poolst_psk_resumptions(st0)
            )
        )
        match lease:
            case AcrHttpPool__LeaseH1(_, fd):
                if ((conn is None) and (not (fd is None))):
                    net.acr_tcp_close(fd)
            case _:
                None
        return acr_http_pool__release_h1_core(st1, origin, conn)

# Accept a worker's fresh socket only while the borrower still holds its slot. Register before replying.
# local
# !caps: (!io !actors !try)
def acr_http_pool__coord_h1_opened(st: AcrHttpPool__PoolSt, holder: Pid[AcrHttpPool__PoolReply], tok: int, src: hp.Dlsrc | None) -> AcrHttpPool__PoolSt:
    fd = (None if (src is None) else acr_http_pool__src_handle(src))
    match acr_http_pool__holder_lease(st, holder, tok):
        case AcrHttpPool__LeaseH1(origin, prev):
            if (prev is None):
                None
            else:
                net.acr_tcp_close(prev)
            next = acr_http_pool__track_lease(st, holder, tok, AcrHttpPool__LeaseH1(origin, fd))
            if (al_truthy(acr_http_pool____acr_rt_pid_alive(holder)) and
                al_truthy(acr_http_pool__safe_send(holder, AcrHttpPool__H1Opened(tok, src)))):
                return next
            else:
                return acr_http_pool__abandon_h1(next, origin, holder, tok, fd)
        case _:
            if (fd is None):
                None
            else:
                net.acr_tcp_close(fd)
            return st

# Register a newly connected H2Client (or nil on failure) and wake queued H2 waiters.
# local
# !caps: (!io !actors !try)
def acr_http_pool__coord_h2_register(st: AcrHttpPool__PoolSt, origin: str, client: h2.H2client | None, resumed: bool, ticket: str, reply_to: Pid[AcrHttpPool__PoolReply], conn_tok: int, reg_tok: int, now: int) -> AcrHttpPool__PoolSt:
    ur = acr_http_pool__untrack_lease(st, reply_to, conn_tok)
    st0 = head(ur)
    had_lease = tail(ur)
    if ((not al_truthy(had_lease)) or al_truthy(acr_http_pool__poolst_closing(st0))):
        o0 = al_map_get_or(acr_http_pool__poolst_origins(st0), origin, acr_http_pool__empty_origin())
        o1 = (
            acr_http_pool__originst_with_h2_connecting(
                o0,
                (
                    al_wrap((acr_http_pool__originst_h2_connecting(o0) - 1))
                    if (acr_http_pool__originst_h2_connecting(o0) > 0)
                    else 0
                )
            )
            if al_truthy(had_lease)
            else o0
        )
        if (not (client is None)):
            acr_http_pool__close_h2_async(client)
        acr_http_pool__safe_send(reply_to, AcrHttpPool__CheckoutDenied(reg_tok, "pool closed"))
        if al_truthy(had_lease):
            return acr_http_pool__poolst_with_origins(st0, map_put(acr_http_pool__poolst_origins(st0), origin, o1))
        else:
            return st0
    else:
        o0 = al_map_get_or(acr_http_pool__poolst_origins(st0), origin, acr_http_pool__empty_origin())
        o1 = acr_http_pool__originst_with_h2_connecting(
            (acr_http_pool__originst_with_ticket(o0, ticket) if (al_len(ticket) > 0) else o0),
            (
                al_wrap((acr_http_pool__originst_h2_connecting(o0) - 1))
                if (acr_http_pool__originst_h2_connecting(o0) > 0)
                else 0
            )
        )
        if (client is None):
            acr_http_pool__safe_send(reply_to, AcrHttpPool__CheckoutDenied(reg_tok, "h2 connect failed"))
            return acr_http_pool__h2_wake_waiters(st0, origin, o1, now)
        else:
            sid = acr_http_pool__poolst_next_h2_id(st0)
            delivered = (
                acr_http_pool__safe_send(reply_to, AcrHttpPool__CheckoutH2Use(reg_tok, sid, client, None))
                if al_truthy(acr_http_pool____acr_rt_pid_alive(reply_to))
                else None
            )
            slot = acr_http_pool__make_h2slot(sid, client, (1 if al_truthy(delivered) else 0), now, None)
            o2 = acr_http_pool__originst_with_h2_slots(o1, cons(slot, acr_http_pool__originst_h2_slots(o1)))
            st_base = acr_http_pool__poolst_with_h2_conns_opened(
                acr_http_pool__poolst_with_psk_resumptions(
                    acr_http_pool__poolst_with_connects(
                        acr_http_pool__poolst_with_next_h2_id(st0, al_wrap((sid + 1))),
                        al_wrap((acr_http_pool__poolst_connects(st0) + 1))
                    ),
                    (
                        al_wrap((acr_http_pool__poolst_psk_resumptions(st0) + 1))
                        if al_truthy(resumed)
                        else acr_http_pool__poolst_psk_resumptions(st0)
                    )
                ),
                al_wrap((acr_http_pool__poolst_h2_conns_opened(st0) + 1))
            )
            st1 = (
                acr_http_pool__track_lease(acr_http_pool__poolst_with_h2_streams_muxed(
                    st_base,
                    al_wrap((acr_http_pool__poolst_h2_streams_muxed(st_base) + 1))
                ), reply_to, reg_tok, AcrHttpPool__LeaseH2Stream(origin, sid))
                if al_truthy(delivered)
                else st_base
            )
            return acr_http_pool__h2_wake_waiters(st1, origin, o2, now)

# Update, drain, or evict an H2Slot when one multiplexed stream finishes.
# health is 'ok (healthy), 'drain (GOAWAY: no new checkouts, close once in-flight == 0), or 'dead (close now).
# local
def acr_http_pool__h2_release_slot(slots: list[AcrHttpPool__H2Slot], slot_id: int, health: str, closing: bool, now: int, acc: list[AcrHttpPool__H2Slot]) -> tuple[h2.H2client | None, list[AcrHttpPool__H2Slot]]:
    if (slots is None):
        return cons(None, reverse(acc))
    else:
        s = head(slots)
        if (not al_num_eq(acr_http_pool__h2slot_id(s), slot_id)):
            return acr_http_pool__h2_release_slot(tail(slots), slot_id, health, closing, now, cons(s, acc))
        elif al_eq(health, sym("dead")):
            return cons(acr_http_pool__h2slot_client(s), append(reverse(acc), tail(slots)))
        else:
            inf = (
                al_wrap((acr_http_pool__h2slot_in_flight(s) - 1))
                if (acr_http_pool__h2slot_in_flight(s) > 0)
                else 0
            )
            dr = (
                closing
                if al_truthy(closing)
                else (True if al_eq(health, sym("drain")) else acr_http_pool__h2slot_draining(s))
            )
            if (al_truthy(dr) and al_num_eq(inf, 0)):
                return cons(acr_http_pool__h2slot_client(s), append(reverse(acc), tail(slots)))
            else:
                s1 = acr_http_pool__h2slot_with_draining(
                    acr_http_pool__h2slot_with_last_used_ns(acr_http_pool__h2slot_with_in_flight(s, inf), now),
                    dr
                )
                return cons(None, append(reverse(acc), cons(s1, tail(slots))))

# Release one H2 slot stream lease without untrack (shared by PoolH2Done and holder crash reclamation).
# local
# !caps: (!io !actors !try)
def acr_http_pool__release_h2_core(st: AcrHttpPool__PoolSt, origin: str, slot_id: int, health: str, now: int) -> AcrHttpPool__PoolSt:
    o = al_map_get_or(acr_http_pool__poolst_origins(st), origin, acr_http_pool__empty_origin())
    res_2 = acr_http_pool__h2_release_slot(acr_http_pool__originst_h2_slots(o), slot_id, health, acr_http_pool__poolst_closing(st), now, None)
    dead_cli = head(res_2)
    o1 = acr_http_pool__originst_with_h2_slots(o, tail(res_2))
    if (not (dead_cli is None)):
        acr_http_pool__close_h2_async(dead_cli)
    return acr_http_pool__h2_wake_waiters(st, origin, o1, now)

# Handle completion of one H2 multiplexed stream, supporting graceful GOAWAY drain and fatal eviction.
# local
# !caps: (!io !actors !try)
def acr_http_pool__coord_h2_done(st: AcrHttpPool__PoolSt, origin: str, slot_id: int, health: str, stale_retry: bool, holder: Pid[AcrHttpPool__PoolReply], tok: int, now: int) -> AcrHttpPool__PoolSt:
    ur = acr_http_pool__untrack_lease(st, holder, tok)
    st0 = head(ur)
    if (not al_truthy(tail(ur))):
        return st0
    else:
        st1 = (
            acr_http_pool__poolst_with_stale_retries(
                st0,
                al_wrap((acr_http_pool__poolst_stale_retries(st0) + 1))
            )
            if al_truthy(stale_retry)
            else st0
        )
        return acr_http_pool__release_h2_core(st1, origin, slot_id, health, now)

# Cancel a timed-out checkout waiter from origin's queue and send PoolCancelAck so the caller can drain races.
# local
# !caps: (!actors !try)
def acr_http_pool__coord_cancel_wait(st: AcrHttpPool__PoolSt, origin: str, h2_p: bool, who: Pid[AcrHttpPool__PoolReply], tok: int) -> AcrHttpPool__PoolSt:
    st1 = (
        st
        if (not (origin in acr_http_pool__poolst_origins(st)))
        else (
            lambda o:
                (
                    lambda o1:
                        acr_http_pool__poolst_with_origins(st, map_put(acr_http_pool__poolst_origins(st), origin, o1))
                )((
                        acr_http_pool__originst_with_h2_waiters(
                            o,
                            acr_http_pool__drop_waiter(acr_http_pool__originst_h2_waiters(o), who, tok, None)
                        )
                        if al_truthy(h2_p)
                        else acr_http_pool__originst_with_waiters(
                            o,
                            acr_http_pool__drop_waiter(acr_http_pool__originst_waiters(o), who, tok, None)
                        )
                    ))
        )(acr_http_pool__poolst_origins(st).get(origin))
    )
    acr_http_pool__safe_send(who, AcrHttpPool__PoolCancelAck(tok))
    return st1

# Remove exited actor who from all origin waiter queues.
# local
def acr_http_pool__purge_waiters_all(origins: dict[str, AcrHttpPool__OriginSt], ks: list[str], who: Pid[AcrHttpPool__PoolReply]) -> dict[str, AcrHttpPool__OriginSt]:
    if (ks is None):
        return origins
    else:
        k = head(ks)
        o = origins.get(k)
        o1 = acr_http_pool__originst_with_h2_waiters(
            acr_http_pool__originst_with_waiters(
                o,
                acr_http_pool__drop_waiters_of(acr_http_pool__originst_waiters(o), who, None)
            ),
            acr_http_pool__drop_waiters_of(acr_http_pool__originst_h2_waiters(o), who, None)
        )
        return acr_http_pool__purge_waiters_all(map_put(origins, k, o1), tail(ks), who)

# Reclaim every active lease held by a crashed/killed caller actor.
# local
# !caps: (!io !actors !try)
def acr_http_pool__reclaim_leases_loop(st: AcrHttpPool__PoolSt, hm: dict[int, AcrHttpPool__PoolLease], ks: list[int], now: int) -> AcrHttpPool__PoolSt:
    if (ks is None):
        return st
    else:
        st1 = (lambda __xar_m: (
            (lambda origin, fd: ((None if (fd is None) else net.acr_tcp_close(fd)), acr_http_pool__release_h1_core(st, origin, None))[-1])(__xar_m.origin, __xar_m.handle)
            if isinstance(__xar_m, AcrHttpPool__LeaseH1)
            else (
                (lambda origin: (
                    lambda o0:
                        (
                            lambda o1:
                                acr_http_pool__h2_wake_waiters(st, origin, o1, now)
                        )(acr_http_pool__originst_with_h2_connecting(
                                o0,
                                (
                                    al_wrap((acr_http_pool__originst_h2_connecting(o0) - 1))
                                    if (acr_http_pool__originst_h2_connecting(o0) > 0)
                                    else 0
                                )
                            ))
                )(al_map_get_or(acr_http_pool__poolst_origins(st), origin, acr_http_pool__empty_origin())))(__xar_m.origin)
                if isinstance(__xar_m, AcrHttpPool__LeaseH2Conn)
                else (
                    (lambda origin, sid: acr_http_pool__release_h2_core(st, origin, sid, sym("ok"), now))(__xar_m.origin, __xar_m.slot_id)
                    if isinstance(__xar_m, AcrHttpPool__LeaseH2Stream)
                    else None
                )
            )
        ))(hm.get(head(ks)))
        return acr_http_pool__reclaim_leases_loop(st1, hm, tail(ks), now)

# Handle 'down for a monitored checkout holder, clearing its monitor entry, reclaiming slots, and purging waiters.
# local
# !caps: (!io !actors !try)
def acr_http_pool__coord_holder_down(st: AcrHttpPool__PoolSt, who: Pid[AcrHttpPool__PoolReply], now: int) -> AcrHttpPool__PoolSt:
    ls = acr_http_pool__poolst_leases(st)
    hm = al_map_get_or(ls, who, None)
    mon = acr_http_pool__poolst_monitored(st)
    mon1 = (map_del(mon, who) if (who in mon) else mon)
    origins1 = acr_http_pool__purge_waiters_all(acr_http_pool__poolst_origins(st), map_keys(acr_http_pool__poolst_origins(st)), who)
    st0 = acr_http_pool__poolst_with_monitored(
        acr_http_pool__poolst_with_origins(
            acr_http_pool__poolst_with_leases(st, (ls if (hm is None) else map_del(ls, who))),
            origins1
        ),
        mon1
    )
    if (hm is None):
        return st0
    else:
        return acr_http_pool__reclaim_leases_loop(st0, hm, map_keys(hm), now)

# Handle PoolClose: close idle connections immediately, drain in-flight requests, and record close waiter.
# local
# !caps: (!io !actors !try)
def acr_http_pool__coord_begin_close(st: AcrHttpPool__PoolSt, reply_to: Pid[AcrHttpPool__PoolReply], tok: int) -> AcrHttpPool__PoolSt:
    origins1 = acr_http_pool__begin_close_origins(acr_http_pool__poolst_origins(st), map_keys(acr_http_pool__poolst_origins(st)))
    st1 = acr_http_pool__poolst_with_close_waiters(
        acr_http_pool__poolst_with_closing(acr_http_pool__poolst_with_origins(st, origins1), True),
        cons(cons(reply_to, tok), acr_http_pool__poolst_close_waiters(st))
    )
    return st1

# Admit existing keys, or make room for a new key within the global cap without disturbing in-flight work.
# local
# !caps: (!io !actors !try)
def acr_http_pool__coord_checkout(st: AcrHttpPool__PoolSt, origin: str, h2_p: bool, holder: Pid[AcrHttpPool__PoolReply], tok: int) -> AcrHttpPool__PoolSt:
    os = acr_http_pool__poolst_origins(st)
    full = (al_bool((not (origin in os))) and al_bool((al_len(os) >= acr_http_pool__max_origins())))
    s = (
        acr_http_pool__evict_origin(st, map_keys(os))
        if (al_truthy(full) and (not al_truthy(acr_http_pool__poolst_closing(st))))
        else st
    )
    if al_truthy(acr_http_pool__poolst_closing(s)):
        acr_http_pool__safe_send(holder, AcrHttpPool__CheckoutDenied(tok, "pool closed"))
        return s
    elif (al_truthy(full) and (al_len(acr_http_pool__poolst_origins(s)) >= acr_http_pool__max_origins())):
        acr_http_pool__safe_send(holder, AcrHttpPool__CheckoutDenied(tok, "origin capacity"))
        return s
    elif al_truthy(h2_p):
        return acr_http_pool__coord_checkout_h2(s, origin, holder, tok, net.acr_monotonic_ns())
    else:
        return acr_http_pool__coord_checkout_h1(s, origin, holder, tok, net.acr_monotonic_ns())

# Pool coordinator actor loop with automatic idle TTL eviction, holder crash reclamation, and drain-on-close.
# local
# !caps: (!io !actors !try)
def acr_http_pool__pool_coord_loop(st: AcrHttpPool__PoolSt) -> str:
    if (al_truthy(acr_http_pool__poolst_closing(st)) and
        al_truthy(acr_http_pool__origins_drained_p(acr_http_pool__poolst_origins(st), map_keys(acr_http_pool__poolst_origins(st))))):
        acr_http_pool__ack_close_waiters(acr_http_pool__poolst_close_waiters(st), True)
        return sym("closed")
    else:
        now = net.acr_monotonic_ns()
        idle_ns = al_wrap((acr_http_pool__httppoolopts_max_idle_ms(acr_http_pool__poolst_opts(st)) * 1000000))
        st0 = (
            st
            if al_truthy(acr_http_pool__poolst_closing(st))
            else acr_http_pool__prune_all_origins(st, map_keys(acr_http_pool__poolst_origins(st)), now)
        )
        nxt = (
            0
            if al_truthy(acr_http_pool__poolst_closing(st0))
            else acr_http_pool__next_evict_ns(acr_http_pool__poolst_origins(st0), map_keys(acr_http_pool__poolst_origins(st0)), idle_ns, 0)
        )
        wait_ms = (
            60000
            if al_num_eq(nxt, 0)
            else (
                lambda diff:
                    acr_http_pool__clamp_pos(al_wrap((al_wrap((diff // 1000000)) + 1)), 1, 1, 60000)
            )(al_wrap((nxt - now)))
        )
        __xar_msg = recv_timeout(wait_ms)  # recv-match
        if __xar_msg is None:
            return acr_http_pool__pool_coord_loop(st0)
        else:
            __xar_m = __xar_msg[1]
            match __xar_m:
                case AcrHttpPool__PoolCheckout(origin, h2_p, reply_to, tok):
                    return acr_http_pool__pool_coord_loop(acr_http_pool__coord_checkout(st0, origin, h2_p, reply_to, tok))
                case AcrHttpPool__PoolH1Opened(holder, tok, src):
                    return acr_http_pool__pool_coord_loop(acr_http_pool__coord_h1_opened(st0, holder, tok, src))
                case AcrHttpPool__PoolWaitCancel(origin, h2_p, who, tok):
                    return acr_http_pool__pool_coord_loop(acr_http_pool__coord_cancel_wait(st0, origin, h2_p, who, tok))
                case AcrHttpPool__PoolReleaseH1(origin, conn, connected, resumed, stale_retry, ticket, holder, tok):
                    return acr_http_pool__pool_coord_loop(acr_http_pool__coord_release_h1(st0, origin, conn, connected, resumed, stale_retry, ticket, holder, tok))
                case AcrHttpPool__PoolH2Register(origin, client, resumed, ticket, reply_to, conn_tok, reg_tok):
                    return acr_http_pool__pool_coord_loop(acr_http_pool__coord_h2_register(st0, origin, client, resumed, ticket, reply_to, conn_tok, reg_tok, net.acr_monotonic_ns()))
                case AcrHttpPool__PoolH2Done(origin, slot_id, health, stale_retry, holder, tok):
                    return acr_http_pool__pool_coord_loop(acr_http_pool__coord_h2_done(st0, origin, slot_id, health, stale_retry, holder, tok, net.acr_monotonic_ns()))
                case AcrHttpPool__PoolStatsReq(reply_to, tok):
                    st1 = (
                        st0
                        if al_truthy(acr_http_pool__poolst_closing(st0))
                        else acr_http_pool__prune_all_origins(st0, map_keys(acr_http_pool__poolst_origins(st0)), net.acr_monotonic_ns())
                    )
                    acr_http_pool__safe_send(reply_to, AcrHttpPool__PoolStatsRes(tok, acr_http_pool__build_stats(st1)))
                    return acr_http_pool__pool_coord_loop(st1)
                case AcrHttpPool__PoolClose(reply_to, tok):
                    return acr_http_pool__pool_coord_loop(acr_http_pool__coord_begin_close(st0, reply_to, tok))
                case [_xa_m0, p, _] if _xa_m0 == sym("down"):
                    return acr_http_pool__pool_coord_loop(acr_http_pool__coord_holder_down(st0, p, net.acr_monotonic_ns()))

# Fold raw (name . value) response headers into a lowercase map, joining duplicates with ", ".
# local
def acr_http_pool__ex_headers_to_map(hl: list[tuple[str, str]], acc: dict[str, str]) -> dict[str, str]:
    if (hl is None):
        return acc
    else:
        k = hp.http_ascii_lower(head(head(hl)))
        v = tail(head(hl))
        return acr_http_pool__ex_headers_to_map(tail(hl), map_put(acc, k, ((acc.get(k) + ", " + v) if (k in acc) else v)))

# Extract strongly-typed HttpPoolResp fields from a deadline-bounded HttpRespEx record.
# local
def acr_http_pool__resp_ex_to_struct(rp: hc.Httprespex, reused: bool, resumed: bool) -> AcrHttpPool__HttpPoolResp:
    return acr_http_pool__make_httppoolresp(
        hc.httprespex_status(rp),
        acr_http_pool__ex_headers_to_map(hc.httprespex_header_list(rp), {}),
        hc.httprespex_body(rp),
        reused,
        resumed,
        "http/1.1"
    )

# Return ticket when it holds a valid unexpired ACT1 client ticket (after its 32-byte scope prefix), else "".
# local
# !caps: !io
def acr_http_pool__fresh_ticket_or_empty(ticket: str) -> str:
    if (al_len(ticket) <= 36):
        return ""
    else:
        now0 = asn1.x509_now_seconds()
        body = al_sub(ticket, 32, al_len(ticket))
        d0 = (None if (now0 < 0) else psk.tls_psk_decode_client_ticket(body, now0))
        d1 = (
            psk.tls_psk_decode_client_ticket(body, al_wrap((now0 + 1)))
            if ((d0 is None) and (now0 >= 0))
            else d0
        )
        if ((not (d1 is None)) and
            al_truthy(psk.tls_psk_client_fresh_p(d1, (al_wrap((now0 + 1)) if (d0 is None) else now0)))):
            return ticket
        else:
            return ""

# Overlay keys from src onto dst.
# local
def acr_http_pool__merge_sym_map(dst: dict[str, str], src: dict[str, str], ks: list[str]) -> dict[str, str]:
    if (ks is None):
        return dst
    else:
        return acr_http_pool__merge_sym_map(map_put(dst, head(ks), src.get(head(ks))), src, tail(ks))

# Merge caller TLS options with optional validated PSK ticket and ALPN override.
# Single-use 'ephemeral-seed is stripped so pooled connections and retries always use fresh OS CSPRNG entropy.
# local
# !caps: !io
def acr_http_pool__build_tls_opts(base: dict[str, str], override: dict[str, str] | None, ticket: str, alpn: str) -> dict[str, str]:
    m0 = map_del((
        base
        if (override is None)
        else acr_http_pool__merge_sym_map(base, override, map_keys(override))
    ), sym("ephemeral-seed"))
    m1 = (map_put(m0, sym("alpn"), alpn) if (al_len(alpn) > 0) else m0)
    tkt = acr_http_pool__fresh_ticket_or_empty(ticket)
    if (al_len(tkt) > 0):
        return map_put(m1, sym("session-ticket"), tkt)
    else:
        return m1

# Release an H1 connection back to coord, closing it locally if coord is unreachable.
# local
# !caps: (!io !actors !try)
def acr_http_pool__send_release_h1(coord: Pid[AcrHttpPool__PoolCmd], origin: str, conn: AcrHttpPool__IdleConn | None, connected: bool, resumed: bool, stale_retry: bool, ticket: str, me: Pid[AcrHttpPool__PoolReply], tok: int) -> bool:
    if al_truthy(acr_http_pool__safe_send(coord, AcrHttpPool__PoolReleaseH1(origin, conn, connected, resumed, stale_retry, ticket, me, tok))):
        return True
    else:
        if (not (conn is None)):
            acr_http_pool__close_idle_conn(conn)
        return None

# Connect in an independent worker so borrower exit during a dial or TLS handshake cannot orphan the socket.
# Delivery to the coordinator transfers ownership, not to the borrower until its lease has the handle.
# local
# !caps: (!io !fs-ro !actors !try)
def acr_http_pool__open_h1_worker(coord: Pid[AcrHttpPool__PoolCmd], holder: Pid[AcrHttpPool__PoolReply], tok: int, host: str, port: int, topts: dict[str, str] | None, dl: int) -> bool:
    ms = acr_http_pool__ms_left(dl)
    src: hp.Dlsrc | None = (None if (ms <= 0) else ((lambda fd: (None if (fd is None) else hp.dlfd(fd)))(net.acr_tcp_connect_opt(host, port, ms)) if (topts is None) else (
        lambda c:
            (None if (c is None) else hp.dltls(c))
    )(hc.tls_connect_safe(
            host,
            port,
            al_map_get_or(topts, sym("sni"), host),
            map_put(topts, sym("timeout-ms"), str(ms))
        ))))
    if (al_truthy(acr_http_pool__safe_send(coord, AcrHttpPool__PoolH1Opened(holder, tok, src))) and
        al_truthy(acr_http_pool____acr_rt_pid_alive(coord))):
        return True
    elif (src is None):
        return None
    else:
        return net.acr_tcp_close(acr_http_pool__src_handle(src))

# Fence a raced fresh grant after giving up its lease, so its reply cannot accumulate in the mailbox.
# local
# !caps: !actors
def acr_http_pool__drain_h1_open(tok: int) -> bool:
    __xar_msg = recv_timeout(2000)  # recv-match
    if __xar_msg is None:
        return None
    else:
        __xar_m = __xar_msg[1]
        match __xar_m:
            case AcrHttpPool__H1Opened(t0, _) if al_num_eq(t0, tok):
                return acr_http_pool__drain_h1_open(tok)
            case AcrHttpPool__PoolCancelAck(t0) if al_num_eq(t0, tok):
                return True

# Wait for a registered fresh connection within the exchange deadline.
# local
# !caps: (!io !fs-ro !actors !try)
def acr_http_pool__open_h1(coord: Pid[AcrHttpPool__PoolCmd], origin: str, holder: Pid[AcrHttpPool__PoolReply], tok: int, host: str, port: int, topts: dict[str, str] | None, dl: int) -> hp.Dlsrc | None:
    if (acr_http_pool__ms_left(dl) <= 0):
        return None
    else:
        spawn(acr_http_pool__open_h1_worker, [coord, holder, tok, host, port, topts, dl])
        left = acr_http_pool__ms_left(dl)
        __xar_msg = recv_timeout(left)  # recv-match
        if __xar_msg is None:
            acr_http_pool__send_release_h1(coord, origin, None, None, None, None, "", holder, tok)
            if (al_truthy(acr_http_pool__safe_send(coord, AcrHttpPool__PoolWaitCancel(origin, None, holder, tok))) and
                al_truthy(acr_http_pool____acr_rt_pid_alive(coord))):
                acr_http_pool__drain_h1_open(tok)
            return None
        else:
            __xar_m = __xar_msg[1]
            match __xar_m:
                case AcrHttpPool__H1Opened(t0, src) if al_num_eq(t0, tok):
                    return src

# Execute one HTTP/1.1 exchange under deadline-ns; returns #(resp keep-alive stale-0byte-eof).
# Enforces absolute deadline-ns across write and every read; marks stale only on 0-byte EOF/reset before deadline.
# local
# !caps: !io
def acr_http_pool__exchange_http(fd: int, host: str, port: int, method: str, path: str, headers: dict[str, str], body: str, deadline_ns: int, cap: int, reused: bool) -> tuple[AcrHttpPool__HttpPoolResp | None, bool, bool]:
    if (acr_http_pool__ms_left(deadline_ns) <= 0):
        return [None, None, None]
    else:
        wire = hc.format_http_request_wire(host, port, method, path, headers, body, True)
        r = acr_http_pool__exchange_ex(hp.dlfd(fd), wire, method, deadline_ns, 65536, cap)
        rp = hc.httpreadex_resp(r)
        tg = hc.httpreadex_tag(r)
        if (not (rp is None)):
            return [acr_http_pool__resp_ex_to_struct(rp, reused, None), hc.httprespex_keep_alive(rp), None]
        else:
            return [
                None,
                None,
                (
                    (
                        al_eq(tg, sym("closed")) or
                        (al_eq(tg, sym("reset0")) and al_bool((acr_http_pool__ms_left(deadline_ns) > 5)))
                    )
                    if al_truthy(reused)
                    else None
                )
            ]

# Execute one HTTPS exchange under deadline-ns; returns #(resp keep-alive next-conn ticket stale-0byte-eof).
# Enforces absolute deadline-ns across write and every read; marks stale only on 0-byte EOF/reset before deadline.
# local
# !caps: !io
def acr_http_pool__exchange_https(conn: tls.Tlsconnection, host: str, port: int, method: str, path: str, headers: dict[str, str], body: str, deadline_ns: int, cap: int, reused: bool, resumed: bool) -> tuple[AcrHttpPool__HttpPoolResp | None, bool, tls.Tlsconnection, str, bool]:
    if (acr_http_pool__ms_left(deadline_ns) <= 0):
        return [None, None, conn, "", None]
    else:
        wire = hc.format_http_request_wire(host, port, method, path, headers, body, True)
        r = acr_http_pool__exchange_ex(hp.dltls(conn), wire, method, deadline_ns, 65536, cap)
        rp = hc.httpreadex_resp(r)
        tg = hc.httpreadex_tag(r)
        c3 = (lambda __xar_m: (c if False else conn))(hc.httpreadex_src(r))
        tkt = tls.acr_tls_take_ticket(c3)
        if (not (rp is None)):
            return [acr_http_pool__resp_ex_to_struct(rp, reused, resumed), hc.httprespex_keep_alive(rp), c3, tkt, None]
        else:
            return [
                None,
                None,
                c3,
                tkt,
                (
                    (
                        al_eq(tg, sym("closed")) or
                        (al_eq(tg, sym("reset0")) and al_bool((acr_http_pool__ms_left(deadline_ns) > 5)))
                    )
                    if al_truthy(reused)
                    else None
                )
            ]

# Perform one fresh HTTP/1.1 connect + exchange under deadline-ns and release back to pool.
# local
# !caps: (!io !fs-ro !actors !try)
def acr_http_pool__run_fresh_http(coord: Pid[AcrHttpPool__PoolCmd], origin: str, host: str, port: int, method: str, path: str, headers: dict[str, str], body: str, deadline_ns: int, cap: int, idle_ns: int, stale_retry: bool, me: Pid[AcrHttpPool__PoolReply], tok: int) -> AcrHttpPool__HttpPoolResp | None:
    __xar_m = acr_http_pool__open_h1(coord, origin, me, tok, host, port, None, deadline_ns)
    if False:
        ex = acr_http_pool__exchange_http(fd, host, port, method, path, headers, body, deadline_ns, cap, None)
        resp = al_at(ex, 0)
        ka = al_at(ex, 1)
        ret = (
            AcrHttpPool__IdleTcp(fd, al_wrap((net.acr_monotonic_ns() + idle_ns)))
            if ((not (resp is None)) and al_truthy(ka))
            else None
        )
        if (ret is None):
            net.acr_tcp_close(fd)
        acr_http_pool__send_release_h1(coord, origin, ret, True, None, stale_retry, "", me, tok)
        return resp
    else:
        acr_http_pool__send_release_h1(coord, origin, None, None, None, stale_retry, "", me, tok)
        return None

# Perform one fresh HTTPS (TLS 1.3 + optional PSK ticket) connect + exchange under deadline-ns and release.
# local
# !caps: (!io !fs-ro !actors !try)
def acr_http_pool__run_fresh_https(coord: Pid[AcrHttpPool__PoolCmd], origin: str, host: str, port: int, method: str, path: str, headers: dict[str, str], body: str, deadline_ns: int, cap: int, idle_ns: int, topts: dict[str, str], ticket: str, stale_retry: bool, me: Pid[AcrHttpPool__PoolReply], tok: int) -> AcrHttpPool__HttpPoolResp | None:
    __xar_m = acr_http_pool__open_h1(coord, origin, me, tok, host, port, acr_http_pool__build_tls_opts(topts, None, ticket, "http/1.1"), deadline_ns)
    if False:
        resumed = tls.acr_tls_resumed(conn)
        ex = acr_http_pool__exchange_https(conn, host, port, method, path, headers, body, deadline_ns, cap, None, resumed)
        resp = al_at(ex, 0)
        ka = al_at(ex, 1)
        c3 = al_at(ex, 2)
        tkt = al_at(ex, 3)
        ret = (
            AcrHttpPool__IdleTls(c3, al_wrap((net.acr_monotonic_ns() + idle_ns)))
            if ((not (resp is None)) and al_truthy(ka))
            else None
        )
        if (ret is None):
            xa_try((lambda : tls.acr_tls_close(c3)))
        acr_http_pool__send_release_h1(coord, origin, ret, True, resumed, stale_retry, tkt, me, tok)
        return resp
    else:
        acr_http_pool__send_release_h1(coord, origin, None, None, None, stale_retry, "", me, tok)
        return None

# Drain any racing H1 checkout reply delivered before PoolCancelAck, returning resources cleanly.
# local
# !caps: (!io !actors !try)
def acr_http_pool__drain_cancel_h1(coord: Pid[AcrHttpPool__PoolCmd], origin: str, idle_ns: int, me: Pid[AcrHttpPool__PoolReply], tok: int) -> bool:
    __xar_msg = recv_timeout(2000)  # recv-match
    if __xar_msg is None:
        return None
    else:
        __xar_m = __xar_msg[1]
        match __xar_m:
            case AcrHttpPool__PoolCancelAck(t0) if al_num_eq(t0, tok):
                return True
            case AcrHttpPool__CheckoutTcp(t0, fd) if al_num_eq(t0, tok):
                acr_http_pool__send_release_h1(coord, origin, AcrHttpPool__IdleTcp(fd, al_wrap((net.acr_monotonic_ns() + idle_ns))), None, None, None, "", me, tok)
                return acr_http_pool__drain_cancel_h1(coord, origin, idle_ns, me, tok)
            case AcrHttpPool__CheckoutTls(t0, c, tkt) if al_num_eq(t0, tok):
                acr_http_pool__send_release_h1(coord, origin, AcrHttpPool__IdleTls(c, al_wrap((net.acr_monotonic_ns() + idle_ns))), None, None, None, tkt, me, tok)
                return acr_http_pool__drain_cancel_h1(coord, origin, idle_ns, me, tok)
            case AcrHttpPool__CheckoutFresh(t0, _) if al_num_eq(t0, tok):
                acr_http_pool__send_release_h1(coord, origin, None, None, None, None, "", me, tok)
                return acr_http_pool__drain_cancel_h1(coord, origin, idle_ns, me, tok)
            case AcrHttpPool__CheckoutDenied(t0, _) if al_num_eq(t0, tok):
                return acr_http_pool__drain_cancel_h1(coord, origin, idle_ns, me, tok)

# Execute an HTTP/1.1 or HTTPS request under deadline-ns, retrying strictly on 0-byte stale keep-alive EOF/reset.
# local
# !caps: (!io !fs-ro !actors !try)
def acr_http_pool__exec_h1(pool: AcrHttpPool__HttpPool, origin: str, https_p: bool, host: str, port: int, method: str, path: str, headers: dict[str, str], body: str, deadline_ns: int, cap: int, topts: dict[str, str]) -> AcrHttpPool__HttpPoolResp | None:
    coord = acr_http_pool__httppool_coord(pool)
    idle_ns = al_wrap((acr_http_pool__httppoolopts_max_idle_ms(acr_http_pool__httppool_opts(pool)) * 1000000))
    tok = acr_http_pool__next_tok(pool)
    w_ms = acr_http_pool__ms_left(deadline_ns)
    me: Pid[AcrHttpPool__PoolReply] = self()
    if ((tok < 0) or
        (w_ms <= 0) or
        (not al_truthy(acr_http_pool__safe_send(coord, AcrHttpPool__PoolCheckout(origin, None, me, tok))))):
        return None
    else:
        co = (
            lambda __xar_msg:
                (
                    (acr_http_pool__safe_send(coord, AcrHttpPool__PoolWaitCancel(origin, None, me, tok)), acr_http_pool__drain_cancel_h1(coord, origin, idle_ns, me, tok), AcrHttpPool__CheckoutDenied(tok, "checkout timeout"))[-1]
                    if (__xar_msg is None)
                    else (
                        lambda __xar_m:
                            (
                                (lambda t0, fd: AcrHttpPool__CheckoutTcp(t0, fd))(__xar_m.tok, __xar_m.fd)
                                if (isinstance(__xar_m, AcrHttpPool__CheckoutTcp) and (lambda t0, fd: al_num_eq(t0, tok))(__xar_m.tok, __xar_m.fd))
                                else (
                                    (lambda t0, c, tkt: AcrHttpPool__CheckoutTls(t0, c, tkt))(__xar_m.tok, __xar_m.conn, __xar_m.ticket)
                                    if (isinstance(__xar_m, AcrHttpPool__CheckoutTls) and (lambda t0, c, tkt: al_num_eq(t0, tok))(__xar_m.tok, __xar_m.conn, __xar_m.ticket))
                                    else (
                                        (lambda t0, tkt: AcrHttpPool__CheckoutFresh(t0, tkt))(__xar_m.tok, __xar_m.ticket)
                                        if (isinstance(__xar_m, AcrHttpPool__CheckoutFresh) and (lambda t0, tkt: al_num_eq(t0, tok))(__xar_m.tok, __xar_m.ticket))
                                        else (
                                            (lambda t0, r: AcrHttpPool__CheckoutDenied(t0, r))(__xar_m.tok, __xar_m.reason)
                                            if (isinstance(__xar_m, AcrHttpPool__CheckoutDenied) and (lambda t0, r: al_num_eq(t0, tok))(__xar_m.tok, __xar_m.reason))
                                            else None
                                        )
                                    )
                                )
                            )
                    )(__xar_msg[1])
                )
        )(recv_timeout(w_ms))
        match co:
            case AcrHttpPool__CheckoutFresh(_, tkt):
                if al_truthy(https_p):
                    return acr_http_pool__run_fresh_https(coord, origin, host, port, method, path, headers, body, deadline_ns, cap, idle_ns, topts, tkt, None, me, tok)
                else:
                    return acr_http_pool__run_fresh_http(coord, origin, host, port, method, path, headers, body, deadline_ns, cap, idle_ns, None, me, tok)
            case AcrHttpPool__CheckoutTcp(_, fd):
                ex = acr_http_pool__exchange_http(fd, host, port, method, path, headers, body, deadline_ns, cap, True)
                resp = al_at(ex, 0)
                ka = al_at(ex, 1)
                stale = al_at(ex, 2)
                if (not (resp is None)):
                    ret = (
                        AcrHttpPool__IdleTcp(fd, al_wrap((net.acr_monotonic_ns() + idle_ns)))
                        if al_truthy(ka)
                        else None
                    )
                    if (ret is None):
                        net.acr_tcp_close(fd)
                    acr_http_pool__send_release_h1(coord, origin, ret, None, None, None, "", me, tok)
                    return resp
                elif (al_truthy(stale) and
                    al_truthy(acr_http_pool__idempotent_method_p(method)) and
                    (acr_http_pool__ms_left(deadline_ns) > 0)):
                    net.acr_tcp_close(fd)
                    return acr_http_pool__run_fresh_http(coord, origin, host, port, method, path, headers, body, deadline_ns, cap, idle_ns, True, me, tok)
                else:
                    net.acr_tcp_close(fd)
                    acr_http_pool__send_release_h1(coord, origin, None, None, None, None, "", me, tok)
                    return None
            case AcrHttpPool__CheckoutTls(_, conn, cached_tkt):
                ex = acr_http_pool__exchange_https(conn, host, port, method, path, headers, body, deadline_ns, cap, True, None)
                resp = al_at(ex, 0)
                ka = al_at(ex, 1)
                c3 = al_at(ex, 2)
                tkt = al_at(ex, 3)
                stale = al_at(ex, 4)
                best_tkt = (tkt if (al_len(tkt) > 0) else cached_tkt)
                if (not (resp is None)):
                    ret = (
                        AcrHttpPool__IdleTls(c3, al_wrap((net.acr_monotonic_ns() + idle_ns)))
                        if al_truthy(ka)
                        else None
                    )
                    if (ret is None):
                        xa_try((lambda : tls.acr_tls_close(c3)))
                    acr_http_pool__send_release_h1(coord, origin, ret, None, None, None, best_tkt, me, tok)
                    return resp
                elif (al_truthy(stale) and
                    al_truthy(acr_http_pool__idempotent_method_p(method)) and
                    (acr_http_pool__ms_left(deadline_ns) > 0)):
                    xa_try((lambda : tls.acr_tls_close(c3)))
                    return acr_http_pool__run_fresh_https(coord, origin, host, port, method, path, headers, body, deadline_ns, cap, idle_ns, topts, best_tkt, True, me, tok)
                else:
                    xa_try((lambda : tls.acr_tls_close(c3)))
                    acr_http_pool__send_release_h1(coord, origin, None, None, None, None, best_tkt, me, tok)
                    return None
            case _:
                return None

# Open one fresh HTTP/2 client connection (h2c or TLS 1.3 ALPN h2) under deadline-ns; a non-empty auth is the
# RFC 9113 :authority (else host:port for h2c, sni:port for h2).
# local
# !caps: (!io !fs-ro !actors !try)
def acr_http_pool__connect_h2_one(tls_p: bool, host: str, auth: str, port: int, topts: dict[str, str], ticket: str, deadline_ns: int, cap: int) -> tuple[h2.H2client | None, bool, str]:
    c_ms = acr_http_pool__ms_left(deadline_ns)
    if (c_ms <= 0):
        return [None, None, ""]
    elif (not al_truthy(tls_p)):
        fd = net.acr_tcp_connect_opt(host, port, c_ms)
        if (fd is None):
            return [None, None, ""]
        else:
            return [
                h2.acr_h2_connect_transport_opts(
                    h2.acr_h2_tcp_transport(fd),
                    (auth if (al_len(auth) > 0) else (host + ":" + str(port))),
                    "http",
                    cap
                ),
                None,
                ""
            ]
    else:
        sni = al_map_get_or(topts, sym("sni"), host)
        copts0 = acr_http_pool__build_tls_opts(topts, None, ticket, "h2")
        copts = map_put(copts0, sym("timeout-ms"), str(c_ms))
        conn = hc.tls_connect_safe(host, port, sni, copts)
        if (conn is None):
            return [None, None, ""]
        elif (not al_equal(tls.acr_tls_alpn(conn), "h2")):
            xa_try((lambda : tls.acr_tls_close(conn)))
            return [None, None, ""]
        else:
            resumed = tls.acr_tls_resumed(conn)
            tkt = tls.acr_tls_take_ticket(conn)
            sp = gt.tls_split(conn)
            if (sp is None):
                xa_try((lambda : tls.acr_tls_close(conn)))
                return [None, resumed, tkt]
            else:
                a1 = (auth if (al_len(auth) > 0) else ((sni if (al_len(sni) > 0) else host) + ":" + str(port)))
                cli = h2.acr_h2_connect_transport_opts(head(sp), a1, "https", cap)
                return [cli, resumed, tkt]

# Drain any racing H2 checkout reply delivered before PoolCancelAck, returning slots cleanly.
# local
# !caps: (!io !actors !try)
def acr_http_pool__drain_cancel_h2(coord: Pid[AcrHttpPool__PoolCmd], origin: str, me: Pid[AcrHttpPool__PoolReply], tok: int) -> bool:
    __xar_msg = recv_timeout(2000)  # recv-match
    if __xar_msg is None:
        return None
    else:
        __xar_m = __xar_msg[1]
        match __xar_m:
            case AcrHttpPool__PoolCancelAck(t0) if al_num_eq(t0, tok):
                return True
            case AcrHttpPool__CheckoutH2Use(t0, sid, _, _) if al_num_eq(t0, tok):
                acr_http_pool__safe_send(coord, AcrHttpPool__PoolH2Done(origin, sid, sym("ok"), None, me, tok))
                return acr_http_pool__drain_cancel_h2(coord, origin, me, tok)
            case AcrHttpPool__CheckoutH2Connect(t0, _) if al_num_eq(t0, tok):
                acr_http_pool__safe_send(coord, AcrHttpPool__PoolH2Register(origin, None, None, "", me, tok, tok))
                return acr_http_pool__drain_cancel_h2(coord, origin, me, tok)
            case AcrHttpPool__CheckoutDenied(t0, _) if al_num_eq(t0, tok):
                return acr_http_pool__drain_cancel_h2(coord, origin, me, tok)

# Execute an HTTP/2 request under one overall deadline-ns, with stream-isolated timeouts and GOAWAY drain.
# local
# !caps: (!io !fs-ro !actors !try)
def acr_http_pool__exec_h2(pool: AcrHttpPool__HttpPool, origin: str, tls_p: bool, host: str, auth: str, port: int, method: str, path: str, headers: dict[str, str], body: str, deadline_ns: int, cap: int, topts: dict[str, str], can_retry: bool) -> AcrHttpPool__HttpPoolResp | None:
    coord = acr_http_pool__httppool_coord(pool)
    tok = acr_http_pool__next_tok(pool)
    w_ms = acr_http_pool__ms_left(deadline_ns)
    me: Pid[AcrHttpPool__PoolReply] = self()
    if ((tok < 0) or
        (w_ms <= 0) or
        (not al_truthy(acr_http_pool__safe_send(coord, AcrHttpPool__PoolCheckout(origin, True, me, tok))))):
        return None
    else:
        co = (
            lambda __xar_msg:
                (
                    (acr_http_pool__safe_send(coord, AcrHttpPool__PoolWaitCancel(origin, True, me, tok)), acr_http_pool__drain_cancel_h2(coord, origin, me, tok), AcrHttpPool__CheckoutDenied(tok, "checkout timeout"))[-1]
                    if (__xar_msg is None)
                    else (
                        lambda __xar_m:
                            (
                                (lambda t0, sid, cli, reused: AcrHttpPool__CheckoutH2Use(t0, sid, cli, reused))(__xar_m.tok, __xar_m.slot_id, __xar_m.client, __xar_m.reused)
                                if (isinstance(__xar_m, AcrHttpPool__CheckoutH2Use) and (lambda t0, sid, cli, reused: al_num_eq(t0, tok))(__xar_m.tok, __xar_m.slot_id, __xar_m.client, __xar_m.reused))
                                else (
                                    (lambda t0, tkt: AcrHttpPool__CheckoutH2Connect(t0, tkt))(__xar_m.tok, __xar_m.ticket)
                                    if (isinstance(__xar_m, AcrHttpPool__CheckoutH2Connect) and (lambda t0, tkt: al_num_eq(t0, tok))(__xar_m.tok, __xar_m.ticket))
                                    else (
                                        (lambda t0, r: AcrHttpPool__CheckoutDenied(t0, r))(__xar_m.tok, __xar_m.reason)
                                        if (isinstance(__xar_m, AcrHttpPool__CheckoutDenied) and (lambda t0, r: al_num_eq(t0, tok))(__xar_m.tok, __xar_m.reason))
                                        else None
                                    )
                                )
                            )
                    )(__xar_msg[1])
                )
        )(recv_timeout(w_ms))
        match co:
            case AcrHttpPool__CheckoutH2Connect(_, tkt):
                cr = acr_http_pool__connect_h2_one(tls_p, host, auth, port, topts, tkt, deadline_ns, cap)
                cli = al_at(cr, 0)
                resumed = al_at(cr, 1)
                tkt1 = al_at(cr, 2)
                tok2 = acr_http_pool__next_tok(pool)
                r_ms = acr_http_pool__ms_left(deadline_ns)
                if (tok2 < 0):
                    if (not (cli is None)):
                        acr_http_pool__close_h2_async(cli)
                    acr_http_pool__safe_send(coord, AcrHttpPool__PoolH2Register(origin, None, None, "", me, tok, 0))
                    return None
                elif (not al_truthy(acr_http_pool__safe_send(coord, AcrHttpPool__PoolH2Register(origin, cli, resumed, tkt1, me, tok, tok2)))):
                    if (not (cli is None)):
                        acr_http_pool__close_h2_async(cli)
                    return None
                else:
                    reg = (
                        lambda __xar_msg:
                            (
                                (acr_http_pool__safe_send(coord, AcrHttpPool__PoolWaitCancel(origin, True, me, tok2)), acr_http_pool__drain_cancel_h2(coord, origin, me, tok2), AcrHttpPool__CheckoutDenied(tok2, "register timeout"))[-1]
                                if (__xar_msg is None)
                                else (
                                    lambda __xar_m:
                                        (
                                            (lambda t0, sid, c0, reused: AcrHttpPool__CheckoutH2Use(t0, sid, c0, reused))(__xar_m.tok, __xar_m.slot_id, __xar_m.client, __xar_m.reused)
                                            if (isinstance(__xar_m, AcrHttpPool__CheckoutH2Use) and (lambda t0, sid, c0, reused: al_num_eq(t0, tok2))(__xar_m.tok, __xar_m.slot_id, __xar_m.client, __xar_m.reused))
                                            else (
                                                (lambda t0, r: AcrHttpPool__CheckoutDenied(t0, r))(__xar_m.tok, __xar_m.reason)
                                                if (isinstance(__xar_m, AcrHttpPool__CheckoutDenied) and (lambda t0, r: al_num_eq(t0, tok2))(__xar_m.tok, __xar_m.reason))
                                                else None
                                            )
                                        )
                                )(__xar_msg[1])
                            )
                    )(recv_timeout((r_ms if (r_ms > 0) else 500)))
                    match reg:
                        case AcrHttpPool__CheckoutH2Use(_, sid, c0, reused):
                            return acr_http_pool__run_h2_on_slot(pool, origin, tls_p, host, auth, port, method, path, headers, body, deadline_ns, cap, topts, sid, c0, reused, resumed, can_retry, me, tok2)
                        case _:
                            return None
            case AcrHttpPool__CheckoutH2Use(_, sid, cli, reused):
                return acr_http_pool__run_h2_on_slot(pool, origin, tls_p, host, auth, port, method, path, headers, body, deadline_ns, cap, topts, sid, cli, reused, None, can_retry, me, tok)
            case _:
                return None

# Run one H2 request strictly within deadline-ns, cancelling the stream via RST_STREAM on timeout.
# local
# !caps: (!io !actors)
def acr_http_pool__h2_request_until(cli: h2.H2client, method: str, path: str, headers: dict[str, str], body: str, deadline_ns: int) -> h2.H2result:
    a_ms = acr_http_pool__ms_left(deadline_ns)
    if (a_ms <= 0):
        return h2.h2err("request timeout")
    else:
        h = h2.acr_h2_request_async_within(cli, method, path, headers, body, a_ms)
        sid = h2.h2streamhandle_stream_id(h)
        if (sid < 0):
            return h2.h2err("stream failed to start")
        else:
            r_ms = acr_http_pool__ms_left(deadline_ns)
            r = (h2.h2err("request timeout") if (r_ms <= 0) else h2.acr_h2_await(h, r_ms))
            __xar_m = r
            if False:
                if al_equal(d, "request timeout"):
                    h2.acr_h2_cancel_stream(cli, sid)
                return r
            else:
                return r

# Execute one HTTP/2 stream on a checked-out H2Slot:
#   - per-stream timeout / RST_STREAM keeps the shared H2 connection healthy ('ok), never killing siblings
#   - GOAWAY marks the slot draining ('drain) so sibling streams <= last-stream-id finish cleanly
#   - fatal transport/protocol errors evict & close immediately ('dead)
# local
# !caps: (!io !fs-ro !actors !try)
def acr_http_pool__run_h2_on_slot(pool: AcrHttpPool__HttpPool, origin: str, tls_p: bool, host: str, auth: str, port: int, method: str, path: str, headers: dict[str, str], body: str, deadline_ns: int, cap: int, topts: dict[str, str], slot_id: int, cli: h2.H2client, reused: bool, resumed: bool, can_retry: bool, me: Pid[AcrHttpPool__PoolReply], tok: int) -> AcrHttpPool__HttpPoolResp | None:
    coord = acr_http_pool__httppool_coord(pool)
    res_2 = acr_http_pool__h2_request_until(cli, method, path, headers, body, deadline_ns)
    __xar_m = res_2
    if False:
        acr_http_pool__safe_send(coord, AcrHttpPool__PoolH2Done(origin, slot_id, sym("ok"), None, me, tok))
        return acr_http_pool__make_httppoolresp(status, hdrs, rbody, reused, resumed, "h2")
    elif False:
        acr_http_pool__safe_send(coord, AcrHttpPool__PoolH2Done(origin, slot_id, sym("ok"), None, me, tok))
        return None
    elif False:
        retry = (
            (
                (
                    al_bool((acr_http_pool__ms_left(deadline_ns) > 0))
                    if al_truthy(acr_http_pool__idempotent_method_p(method))
                    else None
                )
                if al_truthy(reused)
                else None
            )
            if al_truthy(can_retry)
            else None
        )
        acr_http_pool__safe_send(coord, AcrHttpPool__PoolH2Done(origin, slot_id, sym("drain"), retry, me, tok))
        if al_truthy(retry):
            return acr_http_pool__exec_h2(pool, origin, tls_p, host, auth, port, method, path, headers, body, deadline_ns, cap, topts, None)
        else:
            return None
    elif False:
        if (al_equal(detail, "request timeout") or al_equal(detail, "response body exceeds max-body")):
            acr_http_pool__safe_send(coord, AcrHttpPool__PoolH2Done(origin, slot_id, sym("ok"), None, me, tok))
            return None
        elif al_equal(detail, "stream failed to start"):
            retry = (al_bool((acr_http_pool__ms_left(deadline_ns) > 0)) if al_truthy(can_retry) else None)
            acr_http_pool__safe_send(coord, AcrHttpPool__PoolH2Done(origin, slot_id, sym("drain"), retry, me, tok))
            if al_truthy(retry):
                return acr_http_pool__exec_h2(pool, origin, tls_p, host, auth, port, method, path, headers, body, deadline_ns, cap, topts, None)
            else:
                return None
        else:
            retry = (
                (
                    (
                        al_bool((acr_http_pool__ms_left(deadline_ns) > 0))
                        if al_truthy(acr_http_pool__idempotent_method_p(method))
                        else None
                    )
                    if al_truthy(reused)
                    else None
                )
                if al_truthy(can_retry)
                else None
            )
            acr_http_pool__safe_send(coord, AcrHttpPool__PoolH2Done(origin, slot_id, sym("dead"), retry, me, tok))
            if al_truthy(retry):
                return acr_http_pool__exec_h2(pool, origin, tls_p, host, auth, port, method, path, headers, body, deadline_ns, cap, topts, None)
            else:
                return None
    else:
        return None

# Create a new actor-supervised persistent HTTP/1.1 + HTTPS/TLS-PSK + HTTP/2 connection pool.
# !caps: (!io !actors !try)
def acr_http_pool__http_pool_new(opts: AcrHttpPool__HttpPoolOpts) -> AcrHttpPool__HttpPool:
    o = acr_http_pool__norm_opts(opts)
    st = acr_http_pool__make_poolst(o, {}, {}, {}, None, None, 1, 0, 0, 0, 0, 0, 0, 0, 0)
    coord = spawn(acr_http_pool__pool_coord_loop, [st])
    tgen = spawn((lambda : (monitor(coord), acr_http_pool__tok_gen_loop(1, coord))[-1]), None)
    return acr_http_pool__make_httppool(coord, tgen, o)

# Validate the request line target and route one pooled request to the HTTP/1.1, HTTPS, h2c or h2 executor;
# host is the socket dial target, a non-empty auth overrides the HTTP/2 :authority, and cap bounds the body read.
# local
# !caps: (!io !fs-ro !actors !try)
def acr_http_pool__pool_dispatch(pool: AcrHttpPool__HttpPool, scheme: str, origin: str, host: str, auth: str, port: int, method: str, path: str, headers: dict[str, str], body: str, timeout_ms: int, topts: dict[str, str], cap: int) -> AcrHttpPool__HttpPoolResp | None:
    req_path = (path if (al_len(path) > 0) else "/")
    tmo = acr_http_pool__clamp_pos(timeout_ms, acr_http_pool__httppoolopts_request_timeout_ms(acr_http_pool__httppool_opts(pool)), 1, 86400000)
    deadline_ns = al_wrap((net.acr_monotonic_ns() + al_wrap((tmo * 1000000))))
    if (not (al_truthy(hp.http_token_range_p(method, 0, al_len(method))) and
        al_truthy(hp.wire_atom_p(req_path)) and
        al_truthy(hp.wire_atom_p(host)) and
        (port > 0))):
        return None
    elif al_equal(scheme, "http"):
        if al_truthy(acr_http_pool__pool_h1_headers_safe_p(headers, map_keys(headers))):
            return acr_http_pool__exec_h1(pool, origin, None, host, port, method, req_path, headers, body, deadline_ns, cap, topts)
        else:
            return None
    elif al_equal(scheme, "https"):
        if al_truthy(acr_http_pool__pool_h1_headers_safe_p(headers, map_keys(headers))):
            return acr_http_pool__exec_h1(pool, origin, True, host, port, method, req_path, headers, body, deadline_ns, cap, topts)
        else:
            return None
    elif al_equal(scheme, "h2c"):
        return acr_http_pool__exec_h2(pool, origin, None, host, auth, port, method, req_path, headers, body, deadline_ns, cap, topts, True)
    elif al_equal(scheme, "h2"):
        return acr_http_pool__exec_h2(pool, origin, True, host, auth, port, method, req_path, headers, body, deadline_ns, cap, topts, True)
    else:
        return None

# Perform a pooled HTTP/HTTPS/H2 request with explicit timeout-ms (<= 0 uses pool default) and optional TLS overrides.
# Supported schemes: "http" (HTTP/1.1), "https" (TLS 1.3 + PSK), "h2c" (cleartext HTTP/2), "h2" (TLS 1.3 ALPN h2).
# !caps: (!io !fs-ro !actors !try)
def acr_http_pool__http_pool_request_opts(pool: AcrHttpPool__HttpPool, scheme: str, host: str, port: int, method: str, path: str, headers: dict[str, str], body: str, timeout_ms: int, tls_override: dict[str, str] | None) -> AcrHttpPool__HttpPoolResp | None:
    base = acr_http_pool__httppoolopts_tls_opts(acr_http_pool__httppool_opts(pool))
    has_seed = (
        al_bool((sym("ephemeral-seed") in base)) or
        (al_bool((not (tls_override is None))) and al_bool((sym("ephemeral-seed") in tls_override)))
    )
    if (al_truthy(has_seed) and (al_equal(scheme, "https") or al_equal(scheme, "h2"))):
        return None
    else:
        topts = acr_http_pool__build_tls_opts(base, tls_override, "", "")
        return acr_http_pool__pool_dispatch(pool, scheme, acr_http_pool__origin_key_for(scheme, host, port, topts), host, "", port, method, path, headers, body, timeout_ms, topts, 16777216)

# Build a pinned dial target with no extra response cap (see HttpPoolDial for field semantics).
def acr_http_pool__http_pool_dial(dial_ip: str, authority: str, partition_key: str, tls_opts: dict[str, str]) -> AcrHttpPool__HttpPoolDial:
    return acr_http_pool__make_httppooldial(dial_ip, authority, partition_key, tls_opts, 0)

# Fail-closed check of a pinned request: "" when valid, else the first defect as a stable ERR_POOL_* code. An
# authority port must equal port. TLS schemes need a DNS-name or IPv4 authority (no bracketed IPv6 SNI), a 32-byte
# 'pin or a 'ca-pem after merging pool defaults (CA contents are verified at connect), never
# 'insecure-skip-verify, and any explicit 'sni must equal the authority host.
# !caps: !io
def acr_http_pool__http_pool_dial_error(pool: AcrHttpPool__HttpPool, scheme: str, d: AcrHttpPool__HttpPoolDial, port: int) -> str:
    ip = acr_http_pool__httppooldial_dial_ip(d)
    asp = hc.http_authority_split(acr_http_pool__httppooldial_authority(d))
    ah = head(asp)
    pk = acr_http_pool__httppooldial_partition_key(d)
    to = acr_http_pool__build_tls_opts(acr_http_pool__httppoolopts_tls_opts(acr_http_pool__httppool_opts(pool)), acr_http_pool__httppooldial_tls_opts(d), "", "")
    pin = al_map_get_or(to, sym("pin"), "")
    if (not (al_equal(scheme, "http") or
        al_equal(scheme, "https") or
        al_equal(scheme, "h2c") or
        al_equal(scheme, "h2"))):
        return "ERR_POOL_SCHEME"
    elif (not ((port > 0) and (port <= 65535))):
        return "ERR_POOL_PORT"
    elif (not al_truthy(hc.http_ipv4_literal_p(ip))):
        return "ERR_POOL_DIAL_IP"
    elif (al_equal(ah, "") or (not (al_num_eq(tail(asp), 0) or al_num_eq(tail(asp), port)))):
        return "ERR_POOL_AUTHORITY"
    elif (not ((al_len(pk) <= 2048) and al_truthy(acr_http_pool__visible_p(pk, 0, al_len(pk))))):
        return "ERR_POOL_PARTITION"
    elif (acr_http_pool__httppooldial_max_response_bytes(d) < 0):
        return "ERR_POOL_LIMIT"
    elif (al_equal(scheme, "http") or al_equal(scheme, "h2c")):
        return ""
    elif ((sym("ephemeral-seed") in acr_http_pool__httppoolopts_tls_opts(acr_http_pool__httppool_opts(pool))) or
        (sym("ephemeral-seed") in acr_http_pool__httppooldial_tls_opts(d))):
        return "ERR_POOL_TLS_SEED"
    elif (al_num_eq(al_at(acr_http_pool__httppooldial_authority(d), 0), 91) or
        (not al_equal(al_map_get_or(to, sym("sni"), ah), ah))):
        return "ERR_POOL_SNI"
    elif (not al_equal(al_map_get_or(to, sym("insecure-skip-verify"), "false"), "false")):
        return "ERR_POOL_TLS_INSECURE"
    elif (not (al_num_eq(al_len(pin), 32) or
        (al_equal(pin, "") and (al_len(al_map_get_or(to, sym("ca-pem"), "")) > 0)))):
        return "ERR_POOL_TLS_TRUST"
    else:
        return ""

# DNS-rebind-safe pooled request: dials the validated dial-ip verbatim while sending the authority as the only
# HTTP/1.1 Host (caller host headers are dropped) or as HTTP/2 :authority, and its host as TLS SNI. Connections,
# H2 streams and PSK tickets are keyed by (partition-key, scheme, dial-ip, port, authority, cap, TLS scope), so
# distinct sites, vhosts or pins never share one (a caller or pool-default 'session-ticket is dropped). Returns nil
# on invalid input (before any I/O), on an unloadable 'ca-pem or client identity, on failure, or once a body exceeds
# max-response-bytes (the read stops there and that HTTP/1.1 connection is not pooled).
# !caps: (!io !fs-ro !actors !try)
def acr_http_pool__http_pool_request_pinned(pool: AcrHttpPool__HttpPool, scheme: str, d: AcrHttpPool__HttpPoolDial, port: int, method: str, path: str, headers: dict[str, str], body: str, timeout_ms: int) -> AcrHttpPool__HttpPoolResp | None:
    if (not al_equal(acr_http_pool__http_pool_dial_error(pool, scheme, d, port), "")):
        return None
    else:
        auth = acr_http_pool__httppooldial_authority(d)
        ip = acr_http_pool__httppooldial_dial_ip(d)
        to = map_del(acr_http_pool__build_tls_opts(acr_http_pool__httppoolopts_tls_opts(acr_http_pool__httppool_opts(pool)), acr_http_pool__httppooldial_tls_opts(d), "", ""), sym("session-ticket"))
        topts = map_put(to, sym("sni"), head(hc.http_authority_split(auth)))
        h1_p = (al_equal(scheme, "http") or al_equal(scheme, "https"))
        hdrs0 = acr_http_pool__strip_host_headers(headers, map_keys(headers), {})
        cap0 = acr_http_pool__httppooldial_max_response_bytes(d)
        cap = (cap0 if ((cap0 > 0) and (cap0 < 16777216)) else 16777216)
        origin = acr_http_pool__dial_origin_key(scheme, ip, port, auth, acr_http_pool__httppooldial_partition_key(d), topts, cap)
        return acr_http_pool__pool_dispatch(pool, scheme, origin, ip, ("" if al_truthy(h1_p) else auth), port, method, path, (map_put(hdrs0, "Host", auth) if al_truthy(h1_p) else hdrs0), body, timeout_ms, topts, cap)

# Perform a pooled HTTP/HTTPS/H2 request using the pool's default timeout and TLS options.
# !caps: (!io !fs-ro !actors !try)
def acr_http_pool__http_pool_request(pool: AcrHttpPool__HttpPool, scheme: str, host: str, port: int, method: str, path: str, headers: dict[str, str], body: str) -> AcrHttpPool__HttpPoolResp | None:
    return acr_http_pool__http_pool_request_opts(pool, scheme, host, port, method, path, headers, body, 0, None)

# Return a point-in-time HttpPoolStats snapshot (evicting expired idle sockets first).
# !caps: (!io !actors)
def acr_http_pool__http_pool_stats(pool: AcrHttpPool__HttpPool) -> AcrHttpPool__HttpPoolStats:
    coord = acr_http_pool__httppool_coord(pool)
    tok = acr_http_pool__next_tok(pool)
    me: Pid[AcrHttpPool__PoolReply] = self()
    if (tok < 0):
        return acr_http_pool__make_httppoolstats(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0)
    else:
        send(coord, AcrHttpPool__PoolStatsReq(me, tok))
        __xar_msg = recv_timeout(5000)  # recv-match
        if __xar_msg is None:
            return acr_http_pool__make_httppoolstats(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0)
        else:
            __xar_m = __xar_msg[1]
            match __xar_m:
                case AcrHttpPool__PoolStatsRes(t0, st) if al_num_eq(t0, tok):
                    return st

# Gracefully close all idle HTTP/1.1, HTTPS, and H2 connections, drain in-flight requests without leaking fds,
# and stop the pool coordinator.
# !caps: (!io !actors)
def acr_http_pool__http_pool_close(pool: AcrHttpPool__HttpPool) -> bool:
    coord = acr_http_pool__httppool_coord(pool)
    tok = acr_http_pool__next_tok(pool)
    me: Pid[AcrHttpPool__PoolReply] = self()
    monitor(coord)
    if (tok < 0):
        return True
    else:
        send(coord, AcrHttpPool__PoolClose(me, tok))
        ok = (
            lambda __xar_msg:
                (
                    None
                    if (__xar_msg is None)
                    else (
                        lambda __xar_m:
                            (
                                (lambda t0, ok0: ((
                                    lambda __xar_msg_2:
                                        (
                                            None
                                            if (__xar_msg_2 is None)
                                            else (
                                                lambda __xar_m_2:
                                                    (
                                                        (lambda p: True)(head(tail(__xar_m_2)))
                                                        if ((is_pair(__xar_m_2) and al_equal(head(__xar_m_2), sym("down")) and (is_pair(tail(__xar_m_2)) and True and (is_pair(tail(tail(__xar_m_2))) and True and (tail(tail(tail(__xar_m_2))) is None)))) and (lambda p: al_equal(p, coord))(head(tail(__xar_m_2))))
                                                        else None
                                                    )
                                            )(__xar_msg_2[1])
                                        )
                                )(recv_timeout(5000)), ok0)[-1])(__xar_m.tok, __xar_m.ok)
                                if (isinstance(__xar_m, AcrHttpPool__PoolAck) and (lambda t0, ok0: al_num_eq(t0, tok))(__xar_m.tok, __xar_m.ok))
                                else (
                                    (lambda p: True)(head(tail(__xar_m)))
                                    if ((is_pair(__xar_m) and al_equal(head(__xar_m), sym("down")) and (is_pair(tail(__xar_m)) and True and (is_pair(tail(tail(__xar_m))) and True and (tail(tail(tail(__xar_m))) is None)))) and (lambda p: al_equal(p, coord))(head(tail(__xar_m))))
                                    else None
                                )
                            )
                    )(__xar_msg[1])
                )
        )(recv_timeout(10000))
        send(acr_http_pool__httppool_tok_gen(pool), AcrHttpPool__TokStop())
        return ok

# Options of http-pool-request-pinned-ex: absolute monotonic deadline (net/acr-monotonic-ns), wire head cap
# (1..1 MiB, cumulative over interim heads), body cap (0 keeps 16 MiB) and no-reuse (fresh, closed after use).
@dataclass(frozen=True)
class AcrHttpPool__HttpPoolReqOpts:
    deadline_ns: int
    max_header_bytes: int
    max_response_bytes: int
    no_reuse: bool

# Typed pinned response: status, raw header lines in wire order, the final head's raw byte count and the body.
@dataclass(frozen=True)
class AcrHttpPool__HttpPoolRespEx:
    status: int
    header_list: list[tuple[str, str]]
    head_bytes: int
    body: str

# Typed pinned failure. PoolErrTrust is a pre-I/O TLS policy refusal; PoolErrTlsOrConnect is every nil of the
# TLS connector (never retried); only plaintext dials report PoolErrConnect. PoolErrReset0 means no response byte
# arrived, unlike PoolErrReset. PoolErrBusy means all retained origin slots are in use.
@dataclass(frozen=True)
class AcrHttpPool__PoolErrInvalid:
    why: str

@dataclass(frozen=True)
class AcrHttpPool__PoolErrTrust:
    pass

@dataclass(frozen=True)
class AcrHttpPool__PoolErrConnect:
    pass

@dataclass(frozen=True)
class AcrHttpPool__PoolErrTlsOrConnect:
    pass

@dataclass(frozen=True)
class AcrHttpPool__PoolErrReset0:
    pass

@dataclass(frozen=True)
class AcrHttpPool__PoolErrReset:
    pass

@dataclass(frozen=True)
class AcrHttpPool__PoolErrTimeout:
    pass

@dataclass(frozen=True)
class AcrHttpPool__PoolErrHeadTooLarge:
    pass

@dataclass(frozen=True)
class AcrHttpPool__PoolErrBodyTooLarge:
    pass

@dataclass(frozen=True)
class AcrHttpPool__PoolErrProtocol:
    why: str

@dataclass(frozen=True)
class AcrHttpPool__PoolErrBusy:
    pass

@dataclass(frozen=True)
class AcrHttpPool__PoolErrClosed:
    pass

AcrHttpPool__HttpPoolErr = AcrHttpPool__PoolErrInvalid | AcrHttpPool__PoolErrTrust | AcrHttpPool__PoolErrConnect | AcrHttpPool__PoolErrTlsOrConnect | AcrHttpPool__PoolErrReset0 | AcrHttpPool__PoolErrReset | AcrHttpPool__PoolErrTimeout | AcrHttpPool__PoolErrHeadTooLarge | AcrHttpPool__PoolErrBodyTooLarge | AcrHttpPool__PoolErrProtocol | AcrHttpPool__PoolErrBusy | AcrHttpPool__PoolErrClosed

# Default pinned-ex options: deadline timeout-ms from now (clamped to 1..86400000 ms), 64 KiB head cap,
# 16 MiB body cap, reuse allowed.
# !caps: !io
def acr_http_pool__http_pool_req_opts_default(timeout_ms: int) -> AcrHttpPool__HttpPoolReqOpts:
    return acr_http_pool__make_httppoolreqopts(
        al_wrap((net.acr_monotonic_ns() + al_wrap((acr_http_pool__clamp_pos(timeout_ms, 10000, 1, 86400000) * 1000000)))),
        65536,
        16777216,
        None
    )

# HttpPoolErr of a failed -ex read outcome.
# local
def acr_http_pool__read_err(r: hc.Httpreadex) -> AcrHttpPool__HttpPoolErr:
    tg = hc.httpreadex_tag(r)
    if al_eq(tg, sym("timeout")):
        return AcrHttpPool__PoolErrTimeout()
    elif al_eq(tg, sym("head-too-large")):
        return AcrHttpPool__PoolErrHeadTooLarge()
    elif al_eq(tg, sym("body-too-large")):
        return AcrHttpPool__PoolErrBodyTooLarge()
    elif al_eq(tg, sym("closed")):
        return AcrHttpPool__PoolErrClosed()
    elif al_eq(tg, sym("reset0")):
        return AcrHttpPool__PoolErrReset0()
    elif al_eq(tg, sym("reset")):
        return AcrHttpPool__PoolErrReset()
    else:
        return AcrHttpPool__PoolErrProtocol(hc.httpreadex_why(r))

# Write wire[i..] to fd in slices of at most 16 KiB, the deadline checked before each slice: t iff all were sent.
# local
# !caps: !io
def acr_http_pool__write_slices_dl(fd: int, wire: str, i: int, dl: int) -> bool:
    if (i >= al_len(wire)):
        return True
    else:
        left = acr_http_pool__ms_left(dl)
        j = (al_wrap((i + 16384)) if (al_wrap((i + 16384)) < al_len(wire)) else al_len(wire))
        nw = (None if (left <= 0) else net.acr_tcp_write_opt(fd, al_sub(wire, i, j), left))
        if ((not (nw is None)) and al_num_eq(nw, al_wrap((j - i)))):
            return acr_http_pool__write_slices_dl(fd, wire, j, dl)
        else:
            return None

# Outcome of a failed request write on src: 'reset0 (no response byte arrived) or 'timeout.
# local
# !caps: !io
def acr_http_pool__write_fail(src: hp.Dlsrc, dl: int) -> hc.Httpreadex:
    return hc.make_httpreadex(
        (sym("timeout") if (acr_http_pool__ms_left(dl) <= 0) else sym("reset0")),
        "write failed",
        None,
        "",
        src
    )

# One request and response on src before dl.
# local
# !caps: !io
def acr_http_pool__exchange_ex(src: hp.Dlsrc, wire: str, method: str, dl: int, mh: int, mb: int) -> hc.Httpreadex:
    __xar_m = src
    if False:
        if al_truthy(acr_http_pool__write_slices_dl(fd, wire, 0, dl)):
            return hc.read_http_response_ex(src, "", method, dl, mh, mb)
        else:
            return acr_http_pool__write_fail(src, dl)
    elif False:
        c2 = tls.acr_tls_write_deadline(c, wire, dl)
        if (c2 is None):
            return acr_http_pool__write_fail(src, dl)
        else:
            return hc.tls_read_http_response_ex(c2, "", method, dl, mh, mb)
    else:
        return None

# Close the connection of src (TLS close_notify best effort).
# local
# !caps: (!io !try)
def acr_http_pool__close_src(src: hp.Dlsrc) -> bool:
    __xar_m = src
    if False:
        return net.acr_tcp_close(fd)
    elif False:
        _ = xa_try((lambda : tls.acr_tls_close(c)))
        return True
    else:
        return None

# Return src to the idle set when keep, else close it, then release the checkout slot (with any TLS ticket).
# local
# !caps: (!io !actors !try)
def acr_http_pool__release_ex(coord: Pid[AcrHttpPool__PoolCmd], origin: str, src: hp.Dlsrc, keep: bool, connected: bool, resumed: bool, tkt: str, idle_ns: int, me: Pid[AcrHttpPool__PoolReply], tok: int) -> bool:
    exp = al_wrap((net.acr_monotonic_ns() + idle_ns))
    ic: AcrHttpPool__IdleConn | None = (
        (lambda __xar_m: (AcrHttpPool__IdleTcp(fd, exp) if False else (AcrHttpPool__IdleTls(c, exp) if False else None)))(src)
        if al_truthy(keep)
        else None
    )
    if (ic is None):
        acr_http_pool__close_src(src)
    return acr_http_pool__send_release_h1(coord, origin, ic, connected, resumed, None, tkt, me, tok)

# Typed result of a finished exchange, releasing its connection (pooled only when ok, keep-alive and reusable); a
# no-reuse exchange stores no TLS session ticket, so no-reuse callers never share resumption state.
# local
# !caps: (!io !actors !try)
def acr_http_pool__finish_ex(coord: Pid[AcrHttpPool__PoolCmd], origin: str, r: hc.Httpreadex, reuse: bool, connected: bool, resumed: bool, tkt0: str, idle_ns: int, me: Pid[AcrHttpPool__PoolReply], tok: int) -> res.Result[AcrHttpPool__HttpPoolRespEx, AcrHttpPool__HttpPoolErr]:
    src = hc.httpreadex_src(r)
    rp = hc.httpreadex_resp(r)
    tkt = (
        ""
        if (not al_truthy(reuse))
        else (lambda __xar_m: ((lambda t1: (t1 if (al_len(t1) > 0) else tkt0))(tls.acr_tls_take_ticket(c)) if False else tkt0))(src)
    )
    acr_http_pool__release_ex(coord, origin, src, ((hc.httprespex_keep_alive(rp) if (not (rp is None)) else None) if al_truthy(reuse) else None), connected, resumed, tkt, idle_ns, me, tok)
    if (rp is None):
        return res.err(acr_http_pool__read_err(r))
    else:
        return res.ok(
            acr_http_pool__make_httppoolrespex(
                hc.httprespex_status(rp),
                hc.httprespex_header_list(rp),
                hc.httprespex_head_bytes(rp),
                hc.httprespex_body(rp)
            )
        )

# Fresh connection and exchange: http dials under the deadline (nil is PoolErrConnect); https gives the TLS
# connector min(remaining, 15 s) as 'timeout-ms, and every nil it returns is PoolErrTlsOrConnect. A no-reuse
# request never offers a cached PSK ticket.
# local
# !caps: (!io !fs-ro !actors !try)
def acr_http_pool__fresh_ex(coord: Pid[AcrHttpPool__PoolCmd], origin: str, https_p: bool, ip: str, port: int, topts: dict[str, str], tkt: str, wire: str, method: str, o: AcrHttpPool__HttpPoolReqOpts, mb: int, idle_ns: int, me: Pid[AcrHttpPool__PoolReply], tok: int) -> res.Result[AcrHttpPool__HttpPoolRespEx, AcrHttpPool__HttpPoolErr]:
    dl = acr_http_pool__httppoolreqopts_deadline_ns(o)
    expired = al_bool((acr_http_pool__ms_left(dl) <= 0))
    mh = acr_http_pool__httppoolreqopts_max_header_bytes(o)
    top = (
        acr_http_pool__build_tls_opts(topts, None, ("" if al_truthy(acr_http_pool__httppoolreqopts_no_reuse(o)) else tkt), "http/1.1")
        if al_truthy(https_p)
        else None
    )
    tls_dl = al_wrap((net.acr_monotonic_ns() + 15000000000))
    dial_dl = (tls_dl if (al_truthy(https_p) and (tls_dl < dl)) else dl)
    src = acr_http_pool__open_h1(coord, origin, me, tok, ip, port, top, dial_dl)
    if (src is None):
        acr_http_pool__send_release_h1(coord, origin, None, None, None, None, "", me, tok)
        return res.err((AcrHttpPool__PoolErrTimeout() if al_truthy(expired) else (AcrHttpPool__PoolErrTlsOrConnect() if al_truthy(https_p) else (AcrHttpPool__PoolErrTimeout() if (acr_http_pool__ms_left(dl) <= 0) else AcrHttpPool__PoolErrConnect()))))
    else:
        return acr_http_pool__finish_ex(coord, origin, acr_http_pool__exchange_ex(src, wire, method, dl, mh, mb), al_bool((not al_truthy(acr_http_pool__httppoolreqopts_no_reuse(o)))), True, (lambda __xar_m: (tls.acr_tls_resumed(c) if False else None))(src), "", idle_ns, me, tok)

# Exchange on a pooled connection; a 0-byte stale keep-alive EOF or reset of an idempotent request is retried once
# on a fresh connection under the same deadline and checkout slot.
# local
# !caps: (!io !fs-ro !actors !try)
def acr_http_pool__reused_ex(coord: Pid[AcrHttpPool__PoolCmd], origin: str, https_p: bool, ip: str, port: int, topts: dict[str, str], tkt: str, src: hp.Dlsrc, wire: str, method: str, o: AcrHttpPool__HttpPoolReqOpts, mb: int, idle_ns: int, me: Pid[AcrHttpPool__PoolReply], tok: int) -> res.Result[AcrHttpPool__HttpPoolRespEx, AcrHttpPool__HttpPoolErr]:
    dl = acr_http_pool__httppoolreqopts_deadline_ns(o)
    r = acr_http_pool__exchange_ex(src, wire, method, dl, acr_http_pool__httppoolreqopts_max_header_bytes(o), mb)
    tg = hc.httpreadex_tag(r)
    if ((al_eq(tg, sym("closed")) or al_eq(tg, sym("reset0"))) and
        al_truthy(acr_http_pool__idempotent_method_p(method)) and
        (acr_http_pool__ms_left(dl) > 0)):
        acr_http_pool__close_src(hc.httpreadex_src(r))
        return acr_http_pool__fresh_ex(coord, origin, https_p, ip, port, topts, tkt, wire, method, o, mb, idle_ns, me, tok)
    else:
        return acr_http_pool__finish_ex(coord, origin, r, True, None, None, tkt, idle_ns, me, tok)

# Checkout under the absolute deadline (a timed-out wait is withdrawn by token and a late grant fenced) and dispatch.
# A closed pool (token allocator or coordinator gone) answers PoolErrClosed at once, before the deadline check.
# local
# !caps: (!io !fs-ro !actors !try)
def acr_http_pool__pinned_ex_run(pool: AcrHttpPool__HttpPool, origin: str, https_p: bool, ip: str, port: int, topts: dict[str, str], wire: str, method: str, o: AcrHttpPool__HttpPoolReqOpts, mb: int) -> res.Result[AcrHttpPool__HttpPoolRespEx, AcrHttpPool__HttpPoolErr]:
    coord = acr_http_pool__httppool_coord(pool)
    idle_ns = al_wrap((acr_http_pool__httppoolopts_max_idle_ms(acr_http_pool__httppool_opts(pool)) * 1000000))
    live = (
        acr_http_pool____acr_rt_pid_alive(coord)
        if al_truthy(acr_http_pool____acr_rt_pid_alive(acr_http_pool__httppool_tok_gen(pool)))
        else None
    )
    tok = (acr_http_pool__next_tok(pool) if al_truthy(live) else -1)
    w_ms = acr_http_pool__ms_left(acr_http_pool__httppoolreqopts_deadline_ns(o))
    me: Pid[AcrHttpPool__PoolReply] = self()
    if ((tok < 0) or
        (w_ms <= 0) or
        (not al_truthy(acr_http_pool__safe_send(coord, AcrHttpPool__PoolCheckout(origin, None, me, tok))))):
        return res.err((AcrHttpPool__PoolErrClosed() if ((tok < 0) or (w_ms > 0)) else AcrHttpPool__PoolErrTimeout()))
    else:
        match (
    lambda __xar_msg:
        (
            (acr_http_pool__safe_send(coord, AcrHttpPool__PoolWaitCancel(origin, None, me, tok)), acr_http_pool__drain_cancel_h1(coord, origin, idle_ns, me, tok), AcrHttpPool__CheckoutDenied(tok, "checkout timeout"))[-1]
            if (__xar_msg is None)
            else (
                lambda __xar_m:
                    (
                        (lambda t0, fd: AcrHttpPool__CheckoutTcp(t0, fd))(__xar_m.tok, __xar_m.fd)
                        if (isinstance(__xar_m, AcrHttpPool__CheckoutTcp) and (lambda t0, fd: al_num_eq(t0, tok))(__xar_m.tok, __xar_m.fd))
                        else (
                            (lambda t0, c, tkt: AcrHttpPool__CheckoutTls(t0, c, tkt))(__xar_m.tok, __xar_m.conn, __xar_m.ticket)
                            if (isinstance(__xar_m, AcrHttpPool__CheckoutTls) and (lambda t0, c, tkt: al_num_eq(t0, tok))(__xar_m.tok, __xar_m.conn, __xar_m.ticket))
                            else (
                                (lambda t0, tkt: AcrHttpPool__CheckoutFresh(t0, tkt))(__xar_m.tok, __xar_m.ticket)
                                if (isinstance(__xar_m, AcrHttpPool__CheckoutFresh) and (lambda t0, tkt: al_num_eq(t0, tok))(__xar_m.tok, __xar_m.ticket))
                                else (
                                    (lambda t0, r: AcrHttpPool__CheckoutDenied(t0, r))(__xar_m.tok, __xar_m.reason)
                                    if (isinstance(__xar_m, AcrHttpPool__CheckoutDenied) and (lambda t0, r: al_num_eq(t0, tok))(__xar_m.tok, __xar_m.reason))
                                    else None
                                )
                            )
                        )
                    )
            )(__xar_msg[1])
        )
)(recv_timeout(w_ms)):
            case AcrHttpPool__CheckoutFresh(_, tkt):
                return acr_http_pool__fresh_ex(coord, origin, https_p, ip, port, topts, tkt, wire, method, o, mb, idle_ns, me, tok)
            case AcrHttpPool__CheckoutTcp(_, fd):
                return acr_http_pool__reused_ex(coord, origin, https_p, ip, port, topts, "", hp.dlfd(fd), wire, method, o, mb, idle_ns, me, tok)
            case AcrHttpPool__CheckoutTls(_, c, tkt):
                return acr_http_pool__reused_ex(coord, origin, https_p, ip, port, topts, tkt, hp.dltls(c), wire, method, o, mb, idle_ns, me, tok)
            case AcrHttpPool__CheckoutDenied(_, r):
                return res.err((AcrHttpPool__PoolErrTimeout() if al_equal(r, "checkout timeout") else (AcrHttpPool__PoolErrBusy() if al_equal(r, "origin capacity") else AcrHttpPool__PoolErrClosed())))
            case _:
                return res.err(AcrHttpPool__PoolErrClosed())

# http-pool-request-pinned with one absolute deadline, a wire head cap and typed errors (HTTP/1.1 schemes "http" and
# "https"): every dial, checkout, read, plaintext write slice and TLS write batch stops at o's deadline-ns (only the
# TLS handshake connector is bounded by min(remaining, 15 s)), 101 is refused, and the raw header list is returned.
# With no-reuse the connection is fresh and closed after the response. Validation happens before any I/O.
# !caps: (!io !fs-ro !actors !try)
def acr_http_pool__http_pool_request_pinned_ex(pool: AcrHttpPool__HttpPool, scheme: str, d: AcrHttpPool__HttpPoolDial, port: int, method: str, path: str, headers: dict[str, str], body: str, o: AcrHttpPool__HttpPoolReqOpts) -> res.Result[AcrHttpPool__HttpPoolRespEx, AcrHttpPool__HttpPoolErr]:
    code = acr_http_pool__http_pool_dial_error(pool, scheme, d, port)
    req_path = (path if (al_len(path) > 0) else "/")
    mh = acr_http_pool__httppoolreqopts_max_header_bytes(o)
    mb0 = acr_http_pool__httppoolreqopts_max_response_bytes(o)
    cap0 = acr_http_pool__httppooldial_max_response_bytes(d)
    mb = (lambda a: (cap0 if ((cap0 > 0) and (cap0 < a)) else a))((mb0 if (mb0 > 0) else 16777216))
    if (al_equal(code, "ERR_POOL_SNI") or
        al_equal(code, "ERR_POOL_TLS_INSECURE") or
        al_equal(code, "ERR_POOL_TLS_TRUST")):
        return res.err(AcrHttpPool__PoolErrTrust())
    elif (not al_equal(code, "")):
        return res.err(AcrHttpPool__PoolErrInvalid(code))
    elif (not (al_equal(scheme, "http") or al_equal(scheme, "https"))):
        return res.err(AcrHttpPool__PoolErrInvalid("ERR_POOL_SCHEME"))
    elif (not (al_truthy(hp.http_token_range_p(method, 0, al_len(method))) and
        (not al_equal(method, "CONNECT")) and
        al_truthy(hp.wire_atom_p(req_path)) and
        al_truthy(acr_http_pool__pool_h1_headers_safe_p(headers, map_keys(headers))))):
        return res.err(AcrHttpPool__PoolErrInvalid("ERR_POOL_REQUEST"))
    elif ((mh < 64) or (mh > 1048576) or (mb0 < 0) or (mb0 > 1073741824) or (mb > 1073741824)):
        return res.err(AcrHttpPool__PoolErrInvalid("ERR_POOL_LIMIT"))
    elif (acr_http_pool__ms_left(acr_http_pool__httppoolreqopts_deadline_ns(o)) <= 0):
        return res.err(AcrHttpPool__PoolErrTimeout())
    else:
        auth = acr_http_pool__httppooldial_authority(d)
        ip = acr_http_pool__httppooldial_dial_ip(d)
        to = map_del(acr_http_pool__build_tls_opts(acr_http_pool__httppoolopts_tls_opts(acr_http_pool__httppool_opts(pool)), acr_http_pool__httppooldial_tls_opts(d), "", ""), sym("session-ticket"))
        topts = map_put(to, sym("sni"), head(hc.http_authority_split(auth)))
        nr = acr_http_pool__httppoolreqopts_no_reuse(o)
        origin = (acr_http_pool__dial_origin_key(scheme, ip, port, auth, acr_http_pool__httppooldial_partition_key(d), topts, mb) + ("#no-reuse" if al_truthy(nr) else "#ex"))
        wire = hc.format_http_request_wire(
            ip,
            port,
            method,
            req_path,
            map_put(acr_http_pool__strip_host_headers(headers, map_keys(headers), {}), "Host", auth),
            body,
            al_bool((not al_truthy(nr)))
        )
        return acr_http_pool__pinned_ex_run(pool, origin, al_equal(scheme, "https"), ip, port, topts, wire, method, o, mb)

