# [Alien pure view (python) | 29 fns, 7 structs | 16 effectful]
# effects: spawn=2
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
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# module acr_grpc_health

# export: grpc-health-unknown, grpc-health-serving, grpc-health-not-serving, grpc-health-service-unknown, grpc-health-status-name, grpc-health-encode-req, grpc-health-decode-req, grpc-health-encode-resp, grpc-health-decode-resp, grpchealth, grpchealthcheckres, make-grpchealthcheckres, grpchealthcheckres-grpc-status, grpchealthcheckres-serving-status, grpchealthcheckres-message, grpc-health-new, grpc-health-set, grpc-health-del, grpc-health-get, grpc-health-stop, grpc-health-mount, grpc-health-check

import acr_proto as pb

import common_util as _cu

import acr_grpc as grpc

import result

# HealthCheckResponse.ServingStatus UNKNOWN (0).
def acr_grpc_health__grpc_health_unknown() -> int:
    return 0

# HealthCheckResponse.ServingStatus SERVING (1).
def acr_grpc_health__grpc_health_serving() -> int:
    return 1

# HealthCheckResponse.ServingStatus NOT_SERVING (2).
def acr_grpc_health__grpc_health_not_serving() -> int:
    return 2

# HealthCheckResponse.ServingStatus SERVICE_UNKNOWN (3).
def acr_grpc_health__grpc_health_service_unknown() -> int:
    return 3

# Canonical enum name of a ServingStatus code.
def acr_grpc_health__grpc_health_status_name(status: int) -> str:
    if al_num_eq(status, 0):
        return "UNKNOWN"
    elif al_num_eq(status, 1):
        return "SERVING"
    elif al_num_eq(status, 2):
        return "NOT_SERVING"
    elif al_num_eq(status, 3):
        return "SERVICE_UNKNOWN"
    else:
        return ("STATUS_" + str(status))

# Validate RFC 3629 UTF-8 encoding of string s over [i, n), rejecting overlongs and surrogates.
# local
def acr_grpc_health__utf8_valid_loop(s: str, i: int, n: int) -> bool:
    if (i >= n):
        return True
    else:
        b0 = al_at(s, i)
        if (b0 <= 127):
            return acr_grpc_health__utf8_valid_loop(s, al_wrap((i + 1)), n)
        elif ((b0 >= 194) and (b0 <= 223)):
            return (
                (
                    acr_grpc_health__utf8_valid_loop(s, al_wrap((i + 2)), n)
                    if al_truthy(_cu.utf8_cont_p(al_at(s, al_wrap((i + 1)))))
                    else None
                )
                if (al_wrap((i + 2)) <= n)
                else None
            )
        elif ((b0 >= 224) and (b0 <= 239)):
            return (
                (
                    lambda b1, b2:
                        (
                            (
                                acr_grpc_health__utf8_valid_loop(s, al_wrap((i + 3)), n)
                                if al_truthy(((al_bool((b1 >= 160)) and al_bool((b1 <= 191))) if al_num_eq(b0, 224) else ((al_bool((b1 >= 128)) and al_bool((b1 <= 159))) if al_num_eq(b0, 237) else _cu.utf8_cont_p(b1))))
                                else None
                            )
                            if al_truthy(_cu.utf8_cont_p(b2))
                            else None
                        )
                )(al_at(s, al_wrap((i + 1))), al_at(s, al_wrap((i + 2))))
                if (al_wrap((i + 3)) <= n)
                else None
            )
        elif ((b0 >= 240) and (b0 <= 244)):
            return (
                (
                    lambda b1, b2, b3:
                        (
                            (
                                (
                                    acr_grpc_health__utf8_valid_loop(s, al_wrap((i + 4)), n)
                                    if al_truthy(((al_bool((b1 >= 144)) and al_bool((b1 <= 191))) if al_num_eq(b0, 240) else ((al_bool((b1 >= 128)) and al_bool((b1 <= 143))) if al_num_eq(b0, 244) else _cu.utf8_cont_p(b1))))
                                    else None
                                )
                                if al_truthy(_cu.utf8_cont_p(b3))
                                else None
                            )
                            if al_truthy(_cu.utf8_cont_p(b2))
                            else None
                        )
                )(al_at(s, al_wrap((i + 1))), al_at(s, al_wrap((i + 2))), al_at(s, al_wrap((i + 3))))
                if (al_wrap((i + 4)) <= n)
                else None
            )
        else:
            return None

# Find the LAST occurrence of field number num in fields (proto3 scalar last-wins semantics).
# local
def acr_grpc_health__find_last_field(fields: list[pb.Protofield], num: int, best: pb.Protofield | None) -> pb.Protofield | None:
    if (fields is None):
        return best
    else:
        f = head(fields)
        return acr_grpc_health__find_last_field(tail(fields), num, (f if al_num_eq(pb.protofield_num(f), num) else best))

# Step backward from cut while pointing at a UTF-8 continuation byte so truncation stays valid UTF-8.
# local
def acr_grpc_health__utf8_trunc_pos(s: str, cut: int) -> int:
    if ((cut <= 0) or (not al_truthy(_cu.utf8_cont_p(al_at(s, cut))))):
        return cut
    else:
        return acr_grpc_health__utf8_trunc_pos(s, al_wrap((cut - 1)))

# Bound a service name echoed into grpc-message trailers to at most 128 valid UTF-8 bytes.
# local
def acr_grpc_health__safe_echo_service(svc: str) -> str:
    if (al_len(svc) <= 128):
        return svc
    else:
        return (al_sub(svc, 0, acr_grpc_health__utf8_trunc_pos(svc, 125)) + "...")

# Encode HealthCheckRequest { string service = 1; } (proto3 omits default empty string).
def acr_grpc_health__grpc_health_encode_req(service: str) -> str:
    if al_num_eq(al_len(service), 0):
        return ""
    else:
        __xar_m = pb.proto_field_string(1, service)
        if False:
            return w
        elif False:
            raise RuntimeError(("grpc-health-encode-req: " + e))
        else:
            return None

# Decode HealthCheckRequest { string service = 1; } with proto3 last-wins and UTF-8 validation.
def acr_grpc_health__grpc_health_decode_req(wire: str) -> Result[str, str]:
    if al_num_eq(al_len(wire), 0):
        return ok("")
    else:
        __xar_m = pb.proto_decode_message(wire)
        if False:
            return err(("invalid HealthCheckRequest: " + e))
        elif False:
            f = acr_grpc_health__find_last_field(fields, 1, None)
            if (f is None):
                return ok("")
            else:
                __xar_m_2 = pb.protofield_val(f)
                if False:
                    if al_truthy(acr_grpc_health__utf8_valid_loop(s, 0, al_len(s))):
                        return ok(s)
                    else:
                        return err("HealthCheckRequest.service is not valid UTF-8")
                else:
                    return err("HealthCheckRequest.service must be length-delimited string")
        else:
            return None

# Encode HealthCheckResponse { ServingStatus status = 1; } (proto3 omits default 0 = UNKNOWN).
def acr_grpc_health__grpc_health_encode_resp(status: int) -> str:
    if al_num_eq(status, 0):
        return ""
    else:
        __xar_m = pb.proto_field_varint(1, status)
        if False:
            return w
        elif False:
            raise RuntimeError(("grpc-health-encode-resp: " + e))
        else:
            return None

# Decode HealthCheckResponse { ServingStatus status = 1; } with proto3 last-wins semantics.
def acr_grpc_health__grpc_health_decode_resp(wire: str) -> Result[int, str]:
    if al_num_eq(al_len(wire), 0):
        return ok(0)
    else:
        __xar_m = pb.proto_decode_message(wire)
        if False:
            return err(("invalid HealthCheckResponse: " + e))
        elif False:
            f = acr_grpc_health__find_last_field(fields, 1, None)
            if (f is None):
                return ok(0)
            else:
                __xar_m_2 = pb.protofield_val(f)
                if False:
                    return pb.proto_u64_to_i64(u)
                else:
                    return err("HealthCheckResponse.status must be varint")
        else:
            return None

# Monotonic token generator messages for correlating health registry replies.
@dataclass(frozen=True)
class AcrGrpcHealth__HTokVal:
    tok: int

AcrGrpcHealth__HTokReply = AcrGrpcHealth__HTokVal

@dataclass(frozen=True)
class AcrGrpcHealth__HTokNext:
    reply_to: Pid[AcrGrpcHealth__HTokReply]

@dataclass(frozen=True)
class AcrGrpcHealth__HTokStop:
    pass

AcrGrpcHealth__HTokCmd = AcrGrpcHealth__HTokNext | AcrGrpcHealth__HTokStop

# Replies returned by the health registry actor.
@dataclass(frozen=True)
class AcrGrpcHealth__HealthVal:
    tok: int
    found: bool
    status: int

@dataclass(frozen=True)
class AcrGrpcHealth__HealthAck:
    tok: int
    ok: bool

AcrGrpcHealth__HealthReply = AcrGrpcHealth__HealthVal | AcrGrpcHealth__HealthAck

# Internal tri-state lookup outcome distinguishing not-found from registry timeout/unavailable.
@dataclass(frozen=True)
class AcrGrpcHealth__HealthFound:
    status: int

@dataclass(frozen=True)
class AcrGrpcHealth__HealthNotFound:
    pass

@dataclass(frozen=True)
class AcrGrpcHealth__HealthUnavailable:
    pass

AcrGrpcHealth__HealthLookupRes = AcrGrpcHealth__HealthFound | AcrGrpcHealth__HealthNotFound | AcrGrpcHealth__HealthUnavailable

# Commands accepted by the health registry actor.
@dataclass(frozen=True)
class AcrGrpcHealth__HealthSet:
    tok: int
    service: str
    status: int
    reply_to: Pid[AcrGrpcHealth__HealthReply]

@dataclass(frozen=True)
class AcrGrpcHealth__HealthDel:
    tok: int
    service: str
    reply_to: Pid[AcrGrpcHealth__HealthReply]

@dataclass(frozen=True)
class AcrGrpcHealth__HealthLookup:
    tok: int
    service: str
    reply_to: Pid[AcrGrpcHealth__HealthReply]

@dataclass(frozen=True)
class AcrGrpcHealth__HealthStop:
    tok: int
    reply_to: Pid[AcrGrpcHealth__HealthReply]

AcrGrpcHealth__HealthCmd = AcrGrpcHealth__HealthSet | AcrGrpcHealth__HealthDel | AcrGrpcHealth__HealthLookup | AcrGrpcHealth__HealthStop

# Handle to a running concurrency-safe gRPC health registry actor.
@dataclass(frozen=True)
class AcrGrpcHealth__GrpcHealth:
    pid: Pid[AcrGrpcHealth__HealthCmd]
    tok_gen: Pid[AcrGrpcHealth__HTokCmd]

# Client result of a grpc.health.v1.Health/Check call.
@dataclass(frozen=True)
class AcrGrpcHealth__GrpcHealthCheckRes:
    grpc_status: int
    serving_status: int
    message: str

# Non-inlinable hook stub rewritten by acr-pass to (call.rt (sym rt_acr_pid_alive) p).
# local
# !caps: !actors
def acr_grpc_health____acr_rt_pid_alive[M](p: Pid[M]) -> bool:
    _s = self()
    if al_eq(p, _s):
        return True
    else:
        return pidp(p)

# Monotonic token counter loop; exits when the registry actor stops or HTokStop arrives.
# local
# !caps: !actors
def acr_grpc_health__htok_loop(seq: int, hp: Pid[AcrGrpcHealth__HealthCmd]) -> str:
    __xar_msg = recv()  # recv-match
    match __xar_msg:
        case AcrGrpcHealth__HTokNext(reply_to):
            send(reply_to, AcrGrpcHealth__HTokVal(seq))
            return acr_grpc_health__htok_loop(al_wrap((seq + 1)), hp)
        case AcrGrpcHealth__HTokStop():
            return sym("stopped")
        case [_xa_m0, p, _] if (_xa_m0 == sym("down") and al_equal(p, hp)):
            return sym("stopped")

# Wait up to rem-ms for an HTokVal reply, checking tok-gen liveness on short slices so a stopped registry never stalls.
# local
# !caps: !actors
def acr_grpc_health__await_htok(tg: Pid[AcrGrpcHealth__HTokCmd], slice: int, rem: int) -> int:
    w = (rem if (rem < slice) else slice)
    got = (
        lambda __xar_msg:
            (
                -1
                if (__xar_msg is None)
                else (
                    lambda __xar_m:
                        ((lambda t0: t0)(__xar_m.tok) if isinstance(__xar_m, AcrGrpcHealth__HTokVal) else None)
                )(__xar_msg[1])
            )
    )(recv_timeout(w))
    if (got >= 0):
        return got
    elif (al_wrap((rem - w)) <= 0):
        return -1
    elif al_truthy(acr_grpc_health____acr_rt_pid_alive(tg)):
        return acr_grpc_health__await_htok(tg, (al_wrap((slice * 2)) if (slice < 250) else 500), al_wrap((rem - w)))
    else:
        __xar_msg = recv_timeout(0)  # recv-match
        if __xar_msg is None:
            return -1
        else:
            __xar_m = __xar_msg[1]
            match __xar_m:
                case AcrGrpcHealth__HTokVal(t0):
                    return t0

# Allocate the next monotonic correlation token for health registry h, or -1 immediately if stopped.
# local
# !caps: !actors
def acr_grpc_health__next_health_tok(h: AcrGrpcHealth__GrpcHealth) -> int:
    tg = acr_grpc_health__grpchealth_tok_gen(h)
    if (not al_truthy(acr_grpc_health____acr_rt_pid_alive(tg))):
        return -1
    else:
        me: Pid[AcrGrpcHealth__HTokReply] = self()
        send(tg, AcrGrpcHealth__HTokNext(me))
        return acr_grpc_health__await_htok(tg, 25, 2000)

# Wait up to rem-ms for HealthAck(tok), fast-failing if hp dies mid-request (zero leaked monitors).
# local
# !caps: !actors
def acr_grpc_health__await_health_ack(hp: Pid[AcrGrpcHealth__HealthCmd], tok: int, slice: int, rem: int) -> bool:
    w = (rem if (rem < slice) else slice)
    got = (
        lambda __xar_msg:
            (
                cons(None, None)
                if (__xar_msg is None)
                else (
                    lambda __xar_m:
                        (
                            (lambda t0, ok: cons(True, ok))(__xar_m.tok, __xar_m.ok)
                            if (isinstance(__xar_m, AcrGrpcHealth__HealthAck) and (lambda t0, ok: al_num_eq(t0, tok))(__xar_m.tok, __xar_m.ok))
                            else None
                        )
                )(__xar_msg[1])
            )
    )(recv_timeout(w))
    if al_truthy(head(got)):
        return tail(got)
    elif (al_wrap((rem - w)) <= 0):
        return None
    elif al_truthy(acr_grpc_health____acr_rt_pid_alive(hp)):
        return acr_grpc_health__await_health_ack(hp, tok, (al_wrap((slice * 2)) if (slice < 250) else 500), al_wrap((rem - w)))
    else:
        __xar_msg = recv_timeout(0)  # recv-match
        if __xar_msg is None:
            return None
        else:
            __xar_m = __xar_msg[1]
            match __xar_m:
                case AcrGrpcHealth__HealthAck(t0, ok) if al_num_eq(t0, tok):
                    return ok

# Wait up to rem-ms for HealthVal(tok), fast-failing if hp dies mid-request (zero leaked monitors).
# local
# !caps: !actors
def acr_grpc_health__await_health_val(hp: Pid[AcrGrpcHealth__HealthCmd], tok: int, slice: int, rem: int) -> AcrGrpcHealth__HealthLookupRes:
    w = (rem if (rem < slice) else slice)
    got = (
        lambda __xar_msg:
            (
                cons(None, AcrGrpcHealth__HealthUnavailable())
                if (__xar_msg is None)
                else (
                    lambda __xar_m:
                        (
                            (lambda t0, found, st: cons(
                                True,
                                (AcrGrpcHealth__HealthFound(st) if al_truthy(found) else AcrGrpcHealth__HealthNotFound())
                            ))(__xar_m.tok, __xar_m.found, __xar_m.status)
                            if (isinstance(__xar_m, AcrGrpcHealth__HealthVal) and (lambda t0, found, st: al_num_eq(t0, tok))(__xar_m.tok, __xar_m.found, __xar_m.status))
                            else None
                        )
                )(__xar_msg[1])
            )
    )(recv_timeout(w))
    if al_truthy(head(got)):
        return tail(got)
    elif (al_wrap((rem - w)) <= 0):
        return AcrGrpcHealth__HealthUnavailable()
    elif al_truthy(acr_grpc_health____acr_rt_pid_alive(hp)):
        return acr_grpc_health__await_health_val(hp, tok, (al_wrap((slice * 2)) if (slice < 250) else 500), al_wrap((rem - w)))
    else:
        __xar_msg = recv_timeout(0)  # recv-match
        if __xar_msg is None:
            return AcrGrpcHealth__HealthUnavailable()
        else:
            __xar_m = __xar_msg[1]
            match __xar_m:
                case AcrGrpcHealth__HealthVal(t0, found, st) if al_num_eq(t0, tok):
                    if al_truthy(found):
                        return AcrGrpcHealth__HealthFound(st)
                    else:
                        return AcrGrpcHealth__HealthNotFound()

# Registry actor loop owning the service -> ServingStatus map.
# local
# !caps: !actors
def acr_grpc_health__health_actor_loop(tab: dict[str, int]) -> str:
    __xar_msg = recv()  # recv-match
    match __xar_msg:
        case AcrGrpcHealth__HealthSet(tok, svc, st, reply_to):
            send(reply_to, AcrGrpcHealth__HealthAck(tok, True))
            return acr_grpc_health__health_actor_loop(map_put(tab, svc, st))
        case AcrGrpcHealth__HealthDel(tok, svc, reply_to):
            send(reply_to, AcrGrpcHealth__HealthAck(tok, True))
            return acr_grpc_health__health_actor_loop(map_del(tab, svc))
        case AcrGrpcHealth__HealthLookup(tok, svc, reply_to):
            if (svc in tab):
                send(reply_to, AcrGrpcHealth__HealthVal(tok, True, tab.get(svc)))
            else:
                send(reply_to, AcrGrpcHealth__HealthVal(tok, None, 3))
            return acr_grpc_health__health_actor_loop(tab)
        case AcrGrpcHealth__HealthStop(tok, reply_to):
            send(reply_to, AcrGrpcHealth__HealthAck(tok, True))
            return sym("stopped")

# Create a new actor-backed health registry with overall server health ("") set to SERVING.
# !caps: !actors
def acr_grpc_health__grpc_health_new() -> AcrGrpcHealth__GrpcHealth:
    p = spawn(acr_grpc_health__health_actor_loop, [map_put({}, "", 1)])
    tg = spawn((lambda : (monitor(p), acr_grpc_health__htok_loop(1, p))[-1]), None)
    return acr_grpc_health__make_grpchealth(p, tg)

# Set the serving status for service ("" for overall server health); returns t on acknowledgement.
# !caps: !actors
def acr_grpc_health__grpc_health_set(h: AcrGrpcHealth__GrpcHealth, service: str, status: int) -> bool:
    hp = acr_grpc_health__grpchealth_pid(h)
    if (not al_truthy(acr_grpc_health____acr_rt_pid_alive(hp))):
        return None
    else:
        me: Pid[AcrGrpcHealth__HealthReply] = self()
        tok = acr_grpc_health__next_health_tok(h)
        if (tok < 0):
            return None
        else:
            send(hp, AcrGrpcHealth__HealthSet(tok, service, status, me))
            return acr_grpc_health__await_health_ack(hp, tok, 25, 5000)

# Remove service from the health registry (subsequent checks report unknown service).
# !caps: !actors
def acr_grpc_health__grpc_health_del(h: AcrGrpcHealth__GrpcHealth, service: str) -> bool:
    hp = acr_grpc_health__grpchealth_pid(h)
    if (not al_truthy(acr_grpc_health____acr_rt_pid_alive(hp))):
        return None
    else:
        me: Pid[AcrGrpcHealth__HealthReply] = self()
        tok = acr_grpc_health__next_health_tok(h)
        if (tok < 0):
            return None
        else:
            send(hp, AcrGrpcHealth__HealthDel(tok, service, me))
            return acr_grpc_health__await_health_ack(hp, tok, 25, 5000)

# Look up service status with correlation token, distinguishing absent from timeout/unavailable.
# local
# !caps: !actors
def acr_grpc_health__health_lookup(h: AcrGrpcHealth__GrpcHealth, service: str) -> AcrGrpcHealth__HealthLookupRes:
    hp = acr_grpc_health__grpchealth_pid(h)
    if (not al_truthy(acr_grpc_health____acr_rt_pid_alive(hp))):
        return AcrGrpcHealth__HealthUnavailable()
    else:
        me: Pid[AcrGrpcHealth__HealthReply] = self()
        tok = acr_grpc_health__next_health_tok(h)
        if (tok < 0):
            return AcrGrpcHealth__HealthUnavailable()
        else:
            send(hp, AcrGrpcHealth__HealthLookup(tok, service, me))
            return acr_grpc_health__await_health_val(hp, tok, 25, 5000)

# Query the current ServingStatus for service (returns SERVICE_UNKNOWN if absent, UNKNOWN if unavailable).
# !caps: !actors
def acr_grpc_health__grpc_health_get(h: AcrGrpcHealth__GrpcHealth, service: str) -> int:
    match acr_grpc_health__health_lookup(h, service):
        case AcrGrpcHealth__HealthFound(st):
            return st
        case AcrGrpcHealth__HealthNotFound():
            return 3
        case AcrGrpcHealth__HealthUnavailable():
            return 0

# Stop the token generator actor synchronously if still alive, consuming its DOWN notice.
# local
# !caps: !actors
def acr_grpc_health__stop_htok(tg: Pid[AcrGrpcHealth__HTokCmd]) -> bool:
    if (not al_truthy(acr_grpc_health____acr_rt_pid_alive(tg))):
        return True
    else:
        monitor(tg)
        send(tg, AcrGrpcHealth__HTokStop())
        __xar_msg = recv_timeout(2000)  # recv-match
        if __xar_msg is None:
            return None
        else:
            __xar_m = __xar_msg[1]
            match __xar_m:
                case [_xa_m0, p, _] if (_xa_m0 == sym("down") and al_equal(p, tg)):
                    return True

# Stop the health registry actor cleanly and idempotently, consuming all DOWN notices with zero stale mail.
# !caps: !actors
def acr_grpc_health__grpc_health_stop(h: AcrGrpcHealth__GrpcHealth) -> bool:
    me: Pid[AcrGrpcHealth__HealthReply] = self()
    hp = acr_grpc_health__grpchealth_pid(h)
    tg = acr_grpc_health__grpchealth_tok_gen(h)
    if (not al_truthy(acr_grpc_health____acr_rt_pid_alive(hp))):
        acr_grpc_health__stop_htok(tg)
        return True
    else:
        tok0 = acr_grpc_health__next_health_tok(h)
        tok = (0 if (tok0 < 0) else tok0)
        monitor(hp)
        send(hp, AcrGrpcHealth__HealthStop(tok, me))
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
                                                        if ((is_pair(__xar_m_2) and al_equal(head(__xar_m_2), sym("down")) and (is_pair(tail(__xar_m_2)) and True and (is_pair(tail(tail(__xar_m_2))) and True and (tail(tail(tail(__xar_m_2))) is None)))) and (lambda p: al_equal(p, hp))(head(tail(__xar_m_2))))
                                                        else None
                                                    )
                                            )(__xar_msg_2[1])
                                        )
                                )(recv_timeout(5000)), ok0)[-1])(__xar_m.tok, __xar_m.ok)
                                if (isinstance(__xar_m, AcrGrpcHealth__HealthAck) and (lambda t0, ok0: al_num_eq(t0, tok))(__xar_m.tok, __xar_m.ok))
                                else (
                                    (lambda p: True)(head(tail(__xar_m)))
                                    if ((is_pair(__xar_m) and al_equal(head(__xar_m), sym("down")) and (is_pair(tail(__xar_m)) and True and (is_pair(tail(tail(__xar_m))) and True and (tail(tail(tail(__xar_m))) is None)))) and (lambda p: al_equal(p, hp))(head(tail(__xar_m))))
                                    else None
                                )
                            )
                    )(__xar_msg[1])
                )
        )(recv_timeout(5000))
        acr_grpc_health__stop_htok(tg)
        return ok

# Mount /grpc.health.v1.Health/Check onto routes backed by health registry h.
# !caps: (!actors !e)
def acr_grpc_health__grpc_health_mount(routes: grpc.Grpcroutesof, h: AcrGrpcHealth__GrpcHealth) -> grpc.Grpcroutesof:
    result = grpc.grpc_route_unary(
        routes,
        "grpc.health.v1.Health",
        "Check",
        (lambda req, _md: (lambda __xar_m: (
            grpc.grpc_error(grpc.grpc_invalid_argument(), e)
            if False
            else (
                (lambda __xar_m_2: (
                    (lambda st: grpc.grpc_ok(acr_grpc_health__grpc_health_encode_resp(st)))(__xar_m_2.status)
                    if isinstance(__xar_m_2, AcrGrpcHealth__HealthFound)
                    else (
                        grpc.grpc_error(
                            grpc.grpc_not_found(),
                            ("unknown service: " + acr_grpc_health__safe_echo_service(svc))
                        )
                        if isinstance(__xar_m_2, AcrGrpcHealth__HealthNotFound)
                        else (
                            grpc.grpc_error(grpc.grpc_unavailable(), "health registry unavailable")
                            if isinstance(__xar_m_2, AcrGrpcHealth__HealthUnavailable)
                            else None
                        )
                    )
                ))(acr_grpc_health__health_lookup(h, svc))
                if False
                else None
            )
        ))(acr_grpc_health__grpc_health_decode_req(req)))
    )
    assert al_truthy(_bangactors(_bange)), "ensures"
    return result

# Call /grpc.health.v1.Health/Check for service on client c with timeout-ms.
# Maps GRPC-NOT-FOUND cleanly to GRPC-HEALTH-SERVICE-UNKNOWN in serving-status.
# !caps: (!io !actors)
def acr_grpc_health__grpc_health_check(c: grpc.Grpcclient, service: str, timeout_ms: int) -> AcrGrpcHealth__GrpcHealthCheckRes:
    resp = grpc.grpc_call(
        c,
        "grpc.health.v1.Health",
        "Check",
        acr_grpc_health__grpc_health_encode_req(service),
        {},
        timeout_ms
    )
    gst = grpc.grpcresponse_status(resp)
    gmsg = grpc.grpcresponse_message(resp)
    if al_num_eq(gst, grpc.grpc_not_found()):
        return acr_grpc_health__make_grpchealthcheckres(gst, 3, gmsg)
    elif (not al_num_eq(gst, 0)):
        return acr_grpc_health__make_grpchealthcheckres(gst, 0, gmsg)
    else:
        __xar_m = acr_grpc_health__grpc_health_decode_resp(grpc.grpcresponse_payload(resp))
        if False:
            return acr_grpc_health__make_grpchealthcheckres(0, st, "")
        elif False:
            return acr_grpc_health__make_grpchealthcheckres(grpc.grpc_internal(), 0, e)
        else:
            return None

