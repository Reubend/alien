# [Alien pure view (python) | 108 fns, 14 structs | 50 effectful]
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
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# module acr_redis

# export: resp-max-depth, resp-max-bulk-len, resp-max-elems, resp-max-line-len, resp-max-push-skip, redis-max-timeout-ms, redis-pool-checkout-ms, respval, respsimple, resperror, respint, respbulk, respnull, respbool, respdouble, respbignum, respbloberror, respverbatim, resparray, respmap, respset, resppush, redisconn, make-redisconn, redisconn-p, redisconn-actor, redisconn-timeout-ms, redisconnmsg, rconncmd, rconnpipeline, rconnclose, rconnshutdown, redisconnreply, rconnvalreply, rconnpipereply, rconnclosereply, redispool, make-redispool, redispool-p, redispool-actor, redispoolmsg, rpoolcheckout, rpoolcheckin, rpooldrop, rpoolcancel, rpoolconnected, rpoolstats, rpoolstop, redispoolreply, rpoolconnreply, rpoolcancelack, rpoolstatsreply, rpoolstopreply, redispoolstats, make-redispoolstats, redispoolstats-p, redispoolstats-idle, redispoolstats-leased, redispoolstats-open, redispoolstats-waiters, redispoolstats-pending, redispoolstats-stopping, resp-encode, resp-encode-cmd, resp-decode-at, resp-decode, redis-connect, redis-cmd, redis-get, redis-set, redis-del, redis-incr, redis-pipeline, redis-close, redis-pool-start, redis-pool-checkout, redis-pool-checkin, redis-pool-drop, redis-pool-cmd, redis-pool-cmd-opts, redis-pool-stats, redis-pool-stop

import acr_net as net

import acr_ref as ref

import result

# Maximum aggregate nesting depth allowed during RESP3/RESP2 encoding and decoding.
def acr_redis__resp_max_depth() -> int:
    return 64

# Maximum bulk string, blob error, or verbatim string payload length (16 MiB).
def acr_redis__resp_max_bulk_len() -> int:
    return 16777216

# Maximum element count allowed in a single RESP3 array, map, set, or push.
def acr_redis__resp_max_elems() -> int:
    return 65536

# Maximum single RESP header/simple line length before CRLF (64 KiB).
def acr_redis__resp_max_line_len() -> int:
    return 65536

# Maximum consecutive out-of-band RESP3 Push frames skipped while awaiting one command reply.
def acr_redis__resp_max_push_skip() -> int:
    return 4096

# Largest accepted per-request timeout-ms for Redis connections (1 hour); timeouts must be >= 1.
def acr_redis__redis_max_timeout_ms() -> int:
    return 3600000

# Default time redis-pool-cmd waits for a pool checkout before cancelling its queued request.
def acr_redis__redis_pool_checkout_ms() -> int:
    return 30000

# Unified RESP3 and RESP2 value AST supporting all wire types.
@dataclass(frozen=True)
class AcrRedis__RespSimple:
    val: str

@dataclass(frozen=True)
class AcrRedis__RespError:
    val: str

@dataclass(frozen=True)
class AcrRedis__RespInt:
    val: int

@dataclass(frozen=True)
class AcrRedis__RespBulk:
    val: str

@dataclass(frozen=True)
class AcrRedis__RespNull:
    pass

@dataclass(frozen=True)
class AcrRedis__RespBool:
    val: bool

@dataclass(frozen=True)
class AcrRedis__RespDouble:
    val: float

@dataclass(frozen=True)
class AcrRedis__RespBigNum:
    val: str

@dataclass(frozen=True)
class AcrRedis__RespBlobError:
    val: str

@dataclass(frozen=True)
class AcrRedis__RespVerbatim:
    enc: str
    val: str

@dataclass(frozen=True)
class AcrRedis__RespArray:
    items: list[AcrRedis__RespVal]

@dataclass(frozen=True)
class AcrRedis__RespMap:
    entries: list[tuple[AcrRedis__RespVal, AcrRedis__RespVal]]

@dataclass(frozen=True)
class AcrRedis__RespSet:
    items: list[AcrRedis__RespVal]

@dataclass(frozen=True)
class AcrRedis__RespPush:
    items: list[AcrRedis__RespVal]

AcrRedis__RespVal = AcrRedis__RespSimple | AcrRedis__RespError | AcrRedis__RespInt | AcrRedis__RespBulk | AcrRedis__RespNull | AcrRedis__RespBool | AcrRedis__RespDouble | AcrRedis__RespBigNum | AcrRedis__RespBlobError | AcrRedis__RespVerbatim | AcrRedis__RespArray | AcrRedis__RespMap | AcrRedis__RespSet | AcrRedis__RespPush

# Typed request protocol sent to a Redis connection actor (RConnShutdown closes without a reply).
@dataclass(frozen=True)
class AcrRedis__RConnCmd:
    reply: Pid[AcrRedis__RedisConnReply]
    ref: int
    args: list[str]

@dataclass(frozen=True)
class AcrRedis__RConnPipeline:
    reply: Pid[AcrRedis__RedisConnReply]
    ref: int
    cmds: list[list[str]]

@dataclass(frozen=True)
class AcrRedis__RConnClose:
    reply: Pid[AcrRedis__RedisConnReply]
    ref: int

@dataclass(frozen=True)
class AcrRedis__RConnShutdown:
    pass

AcrRedis__RedisConnMsg = AcrRedis__RConnCmd | AcrRedis__RConnPipeline | AcrRedis__RConnClose | AcrRedis__RConnShutdown

# Typed response protocol returned by a Redis connection actor.
@dataclass(frozen=True)
class AcrRedis__RConnValReply:
    ref: int
    res: Result[AcrRedis__RespVal, str]

@dataclass(frozen=True)
class AcrRedis__RConnPipeReply:
    ref: int
    res: Result[list[AcrRedis__RespVal], str]

@dataclass(frozen=True)
class AcrRedis__RConnCloseReply:
    ref: int
    ok: bool

AcrRedis__RedisConnReply = AcrRedis__RConnValReply | AcrRedis__RConnPipeReply | AcrRedis__RConnCloseReply

# Handle wrapping a live Redis TCP connection actor and its per-request timeout.
@dataclass(frozen=True)
class AcrRedis__RedisConn:
    actor: Pid[AcrRedis__RedisConnMsg]
    timeout_ms: int

# Snapshot of pool accounting: idle and leased connections, open slots (idle + leased + pending
# connects), queued waiters, in-flight background connects, and whether the pool is stopping.
@dataclass(frozen=True)
class AcrRedis__RedisPoolStats:
    idle: int
    leased: int
    open: int
    waiters: int
    pending: int
    stopping: bool

# Typed request protocol sent to a Redis connection pool manager actor. RPoolConnected is sent
# only by the pool's own background connector actors.
@dataclass(frozen=True)
class AcrRedis__RPoolCheckout:
    reply: Pid[AcrRedis__RedisPoolReply]
    ref: int

@dataclass(frozen=True)
class AcrRedis__RPoolCheckin:
    conn: AcrRedis__RedisConn

@dataclass(frozen=True)
class AcrRedis__RPoolDrop:
    conn: AcrRedis__RedisConn

@dataclass(frozen=True)
class AcrRedis__RPoolCancel:
    reply: Pid[AcrRedis__RedisPoolReply]
    ref: int

@dataclass(frozen=True)
class AcrRedis__RPoolConnected:
    res: Result[AcrRedis__RedisConn, str]

@dataclass(frozen=True)
class AcrRedis__RPoolStats:
    reply: Pid[AcrRedis__RedisPoolReply]
    ref: int

@dataclass(frozen=True)
class AcrRedis__RPoolStop:
    reply: Pid[AcrRedis__RedisPoolReply]
    ref: int

AcrRedis__RedisPoolMsg = AcrRedis__RPoolCheckout | AcrRedis__RPoolCheckin | AcrRedis__RPoolDrop | AcrRedis__RPoolCancel | AcrRedis__RPoolConnected | AcrRedis__RPoolStats | AcrRedis__RPoolStop

# Typed response protocol returned by a Redis connection pool manager actor.
@dataclass(frozen=True)
class AcrRedis__RPoolConnReply:
    ref: int
    res: Result[AcrRedis__RedisConn, str]

@dataclass(frozen=True)
class AcrRedis__RPoolCancelAck:
    ref: int

@dataclass(frozen=True)
class AcrRedis__RPoolStatsReply:
    ref: int
    stats: AcrRedis__RedisPoolStats

@dataclass(frozen=True)
class AcrRedis__RPoolStopReply:
    ref: int
    ok: bool

AcrRedis__RedisPoolReply = AcrRedis__RPoolConnReply | AcrRedis__RPoolCancelAck | AcrRedis__RPoolStatsReply | AcrRedis__RPoolStopReply

# Handle wrapping a running Redis connection pool manager actor.
@dataclass(frozen=True)
class AcrRedis__RedisPool:
    actor: Pid[AcrRedis__RedisPoolMsg]

# Non-inlinable hook stub rewritten by acr-pass to (call.rt (sym rt_acr_pid_alive) p).
# local
# !caps: !actors
def acr_redis____acr_rt_pid_alive[M](p: Pid[M]) -> bool:
    _s = self()
    if al_eq(p, _s):
        return True
    else:
        return pidp(p)

# Process-wide unique correlation ref via acr-make-ref (falling back to monotonic clock on stock runtime).
# local
# !caps: (!io !actors)
def acr_redis__fresh_ref() -> int:
    r = ref.acr_make_ref()
    if (r is None):
        return sys_time_ns()
    else:
        return r

# Pre-allocated decimal strings for 0..63 to avoid per-token integer formatting allocations.
# local
def acr_redis__small_int_table() -> list[str]:
    return ["0", "1", "2", "3", "4", "5", "6", "7", "8", "9", "10", "11", "12", "13", "14", "15", "16", "17", "18", "19", "20", "21", "22", "23", "24", "25", "26", "27", "28", "29", "30", "31", "32", "33", "34", "35", "36", "37", "38", "39", "40", "41", "42", "43", "44", "45", "46", "47", "48", "49", "50", "51", "52", "53", "54", "55", "56", "57", "58", "59", "60", "61", "62", "63"]

# Format integer n as decimal string, using the zero-alloc constant table for 0..63.
# local
def acr_redis__int_str(n: int) -> str:
    if ((n >= 0) and (n < 64)):
        return al_vec_ref(acr_redis__small_int_table(), n)
    else:
        return str(n)

# Return t iff s can be framed as a RESP line: no CR or LF bytes and at most RESP-MAX-LINE-LEN bytes.
# local
def acr_redis__line_safe_p(s: str) -> bool:
    return (
        al_bool((al_len(s) <= 65536)) and
        (al_bool((bytes_find_byte(s, 0, 13) < 0)) and al_bool((bytes_find_byte(s, 0, 10) < 0)))
    )

# Push a length-prefixed blob (bulk string or blob error) onto reversed chunk list acc.
# local
def acr_redis__push_blob(prefix: str, s: str, acc: list[str]) -> Result[list[str], str]:
    n = al_len(s)
    if (n > 16777216):
        return err("limit: RESP bulk payload exceeds 16 MiB")
    else:
        return ok(cons("\r\n", cons(s, cons("\r\n", cons(acr_redis__int_str(n), cons(prefix, acc))))))

# Prepend reversed RespVal items tagged with depth onto worklist rest in wire order (O(1) stack).
# local
def acr_redis__push_enc_items_rev(rxs: list[AcrRedis__RespVal], depth: int, rest: list[tuple[AcrRedis__RespVal, int]]) -> list[tuple[AcrRedis__RespVal, int]]:
    if (rxs is None):
        return rest
    else:
        return acr_redis__push_enc_items_rev(tail(rxs), depth, cons(cons(head(rxs), depth), rest))

# Prepend reversed (key . val) RespVal pairs tagged with depth onto worklist rest so keys precede values (O(1) stack).
# local
def acr_redis__push_enc_pairs_rev(rxs: list[tuple[AcrRedis__RespVal, AcrRedis__RespVal]], depth: int, rest: list[tuple[AcrRedis__RespVal, int]]) -> list[tuple[AcrRedis__RespVal, int]]:
    if (rxs is None):
        return rest
    else:
        kv = head(rxs)
        return acr_redis__push_enc_pairs_rev(tail(rxs), depth, cons(cons(head(kv), depth), cons(cons(tail(kv), depth), rest)))

# Strictly self-tail-recursive explicit-worklist RESP3 encoder (O(1) stack under Wasm32 --wasm-no-tail-call).
# local
def acr_redis__encode_stack_loop(work: list[tuple[AcrRedis__RespVal, int]], acc: list[str]) -> Result[list[str], str]:
    if (work is None):
        return ok(acc)
    else:
        item = head(work)
        v = head(item)
        depth = tail(item)
        tail_2 = tail(work)
        if (depth > 64):
            return err("limit: RESP nesting depth exceeds 64")
        else:
            match v:
                case AcrRedis__RespSimple(s):
                    if al_truthy(acr_redis__line_safe_p(s)):
                        return acr_redis__encode_stack_loop(tail_2, cons("\r\n", cons(s, cons("+", acc))))
                    else:
                        return err("protocol: CR/LF in RESP simple string")
                case AcrRedis__RespError(s):
                    if al_truthy(acr_redis__line_safe_p(s)):
                        return acr_redis__encode_stack_loop(tail_2, cons("\r\n", cons(s, cons("-", acc))))
                    else:
                        return err("protocol: CR/LF in RESP simple error")
                case AcrRedis__RespInt(n):
                    return acr_redis__encode_stack_loop(tail_2, cons("\r\n", cons(acr_redis__int_str(n), cons(":", acc))))
                case AcrRedis__RespBulk(s):
                    __xar_m = acr_redis__push_blob("$", s, acc)
                    if False:
                        return err(e)
                    elif False:
                        return acr_redis__encode_stack_loop(tail_2, acc1)
                    else:
                        return None
                case AcrRedis__RespNull():
                    return acr_redis__encode_stack_loop(tail_2, cons("_\r\n", acc))
                case AcrRedis__RespBool(b):
                    return acr_redis__encode_stack_loop(tail_2, cons(("#t\r\n" if al_truthy(b) else "#f\r\n"), acc))
                case AcrRedis__RespDouble(d):
                    s = f64_to_str(d)
                    __xar_m = acr_redis__parse_resp_double(s)
                    if False:
                        return err("protocol: RESP3 double has no valid wire form")
                    elif False:
                        return acr_redis__encode_stack_loop(tail_2, cons("\r\n", cons(s, cons(",", acc))))
                    else:
                        return None
                case AcrRedis__RespBigNum(s):
                    if (al_truthy(acr_redis__line_safe_p(s)) and al_truthy(acr_redis__valid_bignum_p(s))):
                        return acr_redis__encode_stack_loop(tail_2, cons("\r\n", cons(s, cons("(", acc))))
                    else:
                        return err("protocol: invalid RESP3 bignum")
                case AcrRedis__RespBlobError(s):
                    __xar_m = acr_redis__push_blob("!", s, acc)
                    if False:
                        return err(e)
                    elif False:
                        return acr_redis__encode_stack_loop(tail_2, acc1)
                    else:
                        return None
                case AcrRedis__RespVerbatim(enc, s):
                    if (not al_num_eq(al_len(enc), 3)):
                        return err("protocol: RESP3 verbatim encoding must be 3 bytes")
                    else:
                        n = al_wrap((4 + al_len(s)))
                        if (n > 16777216):
                            return err("limit: RESP bulk payload exceeds 16 MiB")
                        else:
                            return acr_redis__encode_stack_loop(tail_2, cons(
                                "\r\n",
                                cons(s, cons(":", cons(enc, cons("\r\n", cons(acr_redis__int_str(n), cons("=", acc))))))
                            ))
                case AcrRedis__RespArray(items):
                    cnt = al_len(items)
                    if (cnt > 65536):
                        return err("limit: RESP aggregate exceeds 65536 elements")
                    else:
                        return acr_redis__encode_stack_loop(acr_redis__push_enc_items_rev(reverse(items), al_wrap((depth + 1)), tail_2), cons("\r\n", cons(acr_redis__int_str(cnt), cons("*", acc))))
                case AcrRedis__RespMap(entries):
                    cnt = al_len(entries)
                    if (cnt > 65536):
                        return err("limit: RESP aggregate exceeds 65536 elements")
                    else:
                        return acr_redis__encode_stack_loop(acr_redis__push_enc_pairs_rev(reverse(entries), al_wrap((depth + 1)), tail_2), cons("\r\n", cons(acr_redis__int_str(cnt), cons("%", acc))))
                case AcrRedis__RespSet(items):
                    cnt = al_len(items)
                    if (cnt > 65536):
                        return err("limit: RESP aggregate exceeds 65536 elements")
                    else:
                        return acr_redis__encode_stack_loop(acr_redis__push_enc_items_rev(reverse(items), al_wrap((depth + 1)), tail_2), cons("\r\n", cons(acr_redis__int_str(cnt), cons("~", acc))))
                case AcrRedis__RespPush(items):
                    cnt = al_len(items)
                    if (cnt > 65536):
                        return err("limit: RESP aggregate exceeds 65536 elements")
                    else:
                        return acr_redis__encode_stack_loop(acr_redis__push_enc_items_rev(reverse(items), al_wrap((depth + 1)), tail_2), cons("\r\n", cons(acr_redis__int_str(cnt), cons(">", acc))))

# Encode one RespVal at nesting depth onto reversed chunk list acc using O(1) call stack.
# local
def acr_redis__encode_depth_acc(v: AcrRedis__RespVal, depth: int, acc: list[str]) -> Result[list[str], str]:
    return acr_redis__encode_stack_loop([cons(v, depth)], acc)

# Encode any RespVal into canonical RESP3 wire bytes in a single pass, or (Err msg) on error.
def acr_redis__resp_encode(v: AcrRedis__RespVal) -> Result[str, str]:
    match v:
        case AcrRedis__RespSimple(s):
            if al_truthy(acr_redis__line_safe_p(s)):
                return ok(("+" + s + "\r\n"))
            else:
                return err("protocol: CR/LF in RESP simple string")
        case AcrRedis__RespError(s):
            if al_truthy(acr_redis__line_safe_p(s)):
                return ok(("-" + s + "\r\n"))
            else:
                return err("protocol: CR/LF in RESP simple error")
        case AcrRedis__RespInt(n):
            return ok((":" + acr_redis__int_str(n) + "\r\n"))
        case AcrRedis__RespBulk(s):
            n = al_len(s)
            if (n > 16777216):
                return err("limit: RESP bulk payload exceeds 16 MiB")
            else:
                return ok(("$" + acr_redis__int_str(n) + "\r\n" + s + "\r\n"))
        case AcrRedis__RespNull():
            return ok("_\r\n")
        case AcrRedis__RespBool(b):
            return ok(("#t\r\n" if al_truthy(b) else "#f\r\n"))
        case _:
            __xar_m = acr_redis__encode_depth_acc(v, 0, None)
            if False:
                return err(e)
            elif False:
                return ok(bytes_concat(reverse(chunks)))
            else:
                return None

# Push bulk string argument tokens onto reversed chunk list acc.
# local
def acr_redis__push_cmd_args(args: list[str], acc: list[str]) -> list[str]:
    if (args is None):
        return acc
    else:
        a = head(args)
        return acr_redis__push_cmd_args(tail(args), cons("\r\n", cons(a, cons("\r\n", cons(acr_redis__int_str(al_len(a)), cons("$", acc))))))

# Encode a Redis command (list of argument strings) as a RESP array of length-prefixed bulk strings,
# which is binary-safe and therefore immune to CRLF frame injection. Fast-paths 1..4 arg commands.
def acr_redis__resp_encode_cmd(args: list[str]) -> str:
    if (args is None):
        return "*0\r\n"
    else:
        a0 = head(args)
        r1 = tail(args)
        if (r1 is None):
            return ("*1\r\n$" + acr_redis__int_str(al_len(a0)) + "\r\n" + a0 + "\r\n")
        else:
            a1 = head(r1)
            r2 = tail(r1)
            if (r2 is None):
                return ("*2\r\n$" + acr_redis__int_str(al_len(a0)) + "\r\n" + a0 + "\r\n$" + acr_redis__int_str(al_len(a1)) + "\r\n" + a1 + "\r\n")
            else:
                a2 = head(r2)
                r3 = tail(r2)
                if (r3 is None):
                    return ("*3\r\n$" + acr_redis__int_str(al_len(a0)) + "\r\n" + a0 + "\r\n$" + acr_redis__int_str(al_len(a1)) + "\r\n" + a1 + "\r\n$" + acr_redis__int_str(al_len(a2)) + "\r\n" + a2 + "\r\n")
                else:
                    a3 = head(r3)
                    r4 = tail(r3)
                    if (r4 is None):
                        return ("*4\r\n$" + acr_redis__int_str(al_len(a0)) + "\r\n" + a0 + "\r\n$" + acr_redis__int_str(al_len(a1)) + "\r\n" + a1 + "\r\n$" + acr_redis__int_str(al_len(a2)) + "\r\n" + a2 + "\r\n$" + acr_redis__int_str(al_len(a3)) + "\r\n" + a3 + "\r\n")
                    else:
                        return bytes_concat(reverse(acr_redis__push_cmd_args(args, cons("\r\n", cons(acr_redis__int_str(al_len(args)), ["*"])))))

# Find the next CRLF starting at pos within limit bytes, rejecting bare CR or LF inside the line.
# Returns >= 0 on found, -1 if incomplete, -2 if line exceeds limit, -3 on bare CR or LF.
# local
def acr_redis__find_crlf(buf: str, n: int, pos: int, limit: int) -> int:
    cr = bytes_find_byte(buf, pos, 13)
    lf = bytes_find_byte(buf, pos, 10)
    if ((lf >= 0) and ((cr < 0) or (lf < cr))):
        if (al_wrap((lf - pos)) > limit):
            return -2
        else:
            return -3
    elif (cr < 0):
        if (al_wrap((n - pos)) > limit):
            return -2
        else:
            return -1
    elif (al_wrap((cr - pos)) > limit):
        return -2
    elif (al_wrap((cr + 1)) >= n):
        return -1
    elif al_num_eq(al_at(buf, al_wrap((cr + 1))), 10):
        return cr
    else:
        return -3

# Strictly parse decimal digits in s[pos..end) by accumulating negative values so -2^60 fits exactly.
# local
def acr_redis__parse_strict_int_loop(s: str, pos: int, end: int, neg: bool, acc: int) -> Result[int, str]:
    if al_num_eq(pos, end):
        return ok((acc if al_truthy(neg) else al_wrap((0 - acc))))
    else:
        c = al_at(s, pos)
        if ((c < 48) or (c > 57)):
            return err("protocol: invalid integer digit in RESP frame")
        else:
            d = al_wrap((c - 48))
            max_last = (6 if al_truthy(neg) else 5)
            if ((acc < -115292150460684697) or (al_num_eq(acc, -115292150460684697) and (d > max_last))):
                return err("limit: RESP integer overflows 61-bit i64")
            else:
                return acr_redis__parse_strict_int_loop(s, al_wrap((pos + 1)), end, neg, al_wrap((al_wrap((acc * 10)) - d)))

# Strictly parse an exact signed 61-bit decimal integer from s[start..end) with zero slicing
# (non-empty, optional leading '-' or '+').
# local
def acr_redis__parse_strict_int_range(s: str, start: int, end: int) -> Result[int, str]:
    if (start >= end):
        return err("protocol: empty integer in RESP frame")
    elif al_num_eq(al_at(s, start), 45):
        if al_num_eq(al_wrap((start + 1)), end):
            return err("protocol: lone minus sign in RESP integer")
        else:
            return acr_redis__parse_strict_int_loop(s, al_wrap((start + 1)), end, True, 0)
    elif al_num_eq(al_at(s, start), 43):
        if al_num_eq(al_wrap((start + 1)), end):
            return err("protocol: lone plus sign in RESP integer")
        else:
            return acr_redis__parse_strict_int_loop(s, al_wrap((start + 1)), end, None, 0)
    else:
        return acr_redis__parse_strict_int_loop(s, start, end, None, 0)

# Parse a non-negative RESP length directly from s[start..end) with zero slicing, rejecting '+'
# signs, '-0', and negative lengths other than literal "-1" when allow-neg1 is true.
# local
def acr_redis__parse_resp_len_range(s: str, start: int, end: int, allow_neg1: bool) -> Result[int, str]:
    if (start >= end):
        return err("protocol: empty length in RESP frame")
    elif (al_truthy(allow_neg1) and
        al_num_eq(al_wrap((end - start)), 2) and
        al_num_eq(al_at(s, start), 45) and
        al_num_eq(al_at(s, al_wrap((start + 1))), 49)):
        return ok(-1)
    elif al_num_eq(al_at(s, start), 45):
        return err("protocol: invalid negative RESP length")
    elif al_num_eq(al_at(s, start), 43):
        return err("protocol: invalid signed RESP length")
    else:
        return acr_redis__parse_strict_int_loop(s, start, end, None, 0)

# Verify that s is a syntactically valid decimal big number (optional '-' or '+', 1+ ASCII digits).
# local
def acr_redis__valid_bignum_loop(s: str, pos: int, n: int) -> bool:
    if al_num_eq(pos, n):
        return True
    else:
        c = al_at(s, pos)
        if ((c >= 48) and (c <= 57)):
            return acr_redis__valid_bignum_loop(s, al_wrap((pos + 1)), n)
        else:
            return None

# Validate a RESP3 BigNumber payload string.
# local
def acr_redis__valid_bignum_p(s: str) -> bool:
    n = al_len(s)
    if al_num_eq(n, 0):
        return None
    elif (al_num_eq(al_at(s, 0), 45) or al_num_eq(al_at(s, 0), 43)):
        return (acr_redis__valid_bignum_loop(s, 1, n) if (n > 1) else None)
    else:
        return acr_redis__valid_bignum_loop(s, 0, n)

# Return the index of the first non-digit byte in s at or after pos (n when all digits).
# local
def acr_redis__skip_digits(s: str, pos: int, n: int) -> int:
    if ((pos < n) and (al_at(s, pos) >= 48) and (al_at(s, pos) <= 57)):
        return acr_redis__skip_digits(s, al_wrap((pos + 1)), n)
    else:
        return pos

# Validate the exponent tail `[eE][+-]?digit+` (or nothing) of a RESP3 double starting at pos.
# local
def acr_redis__valid_double_exp(s: str, pos: int, n: int) -> bool:
    if al_num_eq(pos, n):
        return True
    elif (not (al_num_eq(al_at(s, pos), 101) or al_num_eq(al_at(s, pos), 69))):
        return None
    else:
        p1 = al_wrap((pos + 1))
        p2 = (
            al_wrap((p1 + 1))
            if ((p1 < n) and (al_num_eq(al_at(s, p1), 43) or al_num_eq(al_at(s, p1), 45)))
            else p1
        )
        p3 = acr_redis__skip_digits(s, p2, n)
        return (al_bool((p3 > p2)) and al_bool(al_num_eq(p3, n)))

# Validate a finite RESP3 double `[+-]?digit+(.digit+)?([eE][+-]?digit+)?` before calling f64.
# local
def acr_redis__valid_double_p(s: str) -> bool:
    n = al_len(s)
    p0 = (1 if ((n > 0) and (al_num_eq(al_at(s, 0), 45) or al_num_eq(al_at(s, 0), 43))) else 0)
    p1 = acr_redis__skip_digits(s, p0, n)
    if al_num_eq(p1, p0):
        return None
    elif ((p1 < n) and al_num_eq(al_at(s, p1), 46)):
        p2 = acr_redis__skip_digits(s, al_wrap((p1 + 1)), n)
        return (acr_redis__valid_double_exp(s, p2, n) if (p2 > al_wrap((p1 + 1))) else None)
    else:
        return acr_redis__valid_double_exp(s, p1, n)

# Parse a RESP3 double payload (supporting inf, +inf, -inf, nan, and finite decimal/scientific forms).
# local
def acr_redis__parse_resp_double(s: str) -> Result[float, str]:
    if (al_equal(s, "inf") or al_equal(s, "+inf")):
        return ok(f64("inf"))
    elif al_equal(s, "-inf"):
        return ok(f64("-inf"))
    elif al_equal(s, "nan"):
        return ok(f64("nan"))
    elif al_truthy(acr_redis__valid_double_p(s)):
        return ok(f64(s))
    else:
        return err("protocol: invalid RESP3 double literal")

# Decode a length-prefixed bulk payload starting after the header CRLF.
# local
def acr_redis__decode_bulk_payload(buf: str, n: int, body_start: int, blen: int) -> Result[tuple[str, int], str]:
    if (blen > 16777216):
        return err("limit: RESP bulk length exceeds 16 MiB")
    elif (blen < 0):
        return err("protocol: invalid negative RESP bulk length")
    elif (al_wrap((al_wrap((body_start + blen)) + 2)) > n):
        return err("incomplete: bulk payload truncated")
    else:
        end = al_wrap((body_start + blen))
        if (al_num_eq(al_at(buf, end), 13) and al_num_eq(al_at(buf, al_wrap((end + 1))), 10)):
            return ok(cons(al_sub(buf, body_start, end), al_wrap((end + 2))))
        else:
            return err("protocol: missing CRLF after RESP bulk payload")

# Unwrap Result bindings sequentially, short-circuiting immediately on Err.
# macro
def acr_redis__let_ok(bnds, *body):
    go = (lambda self, bs: (
        (head(body) if (tail(body) is None) else cons(sym("progn"), body))
        if (bs is None)
        else (
            lambda v, expr:
                [
                    sym("match"),
                    expr,
                    [[sym("err"), sym("__e")], [sym("err"), sym("__e")]],
                    [[sym("ok"), v], self(self, tail(bs))]
                ]
        )(head(head(bs)), head(tail(head(bs))))
    ))
    return go(go, bnds)

# Find the header CRLF at lstart, binding cr-var on success or returning the standard RESP header Err.
# macro
def acr_redis__with_crlf(cr_var, buf, n, lstart, body):
    return [
        sym("let"),
        [[cr_var, [sym("find-crlf"), buf, n, lstart, 65536]]],
        [
            sym("cond"),
            [[sym("fx="), cr_var, -1], [sym("err"), "incomplete: header line awaiting CRLF"]],
            [[sym("fx="), cr_var, -2], [sym("err"), "limit: RESP header line exceeds 64 KiB"]],
            [[sym("fx="), cr_var, -3], [sym("err"), "protocol: bare CR or LF in RESP header line"]],
            [True, body]
        ]
    ]

# Emit an inline bounds + CRLF check for a fast-path RESP bulk string slice.
# macro
def acr_redis__decode_bulk_slice(buf, n, bstart, blen):
    return [
        sym("let*"),
        [[sym("__bl"), blen], [sym("__bs"), bstart], [sym("__end"), [sym("fx+"), sym("__bs"), sym("__bl")]]],
        [
            sym("cond"),
            [[sym("fx>"), [sym("fx+"), sym("__end"), 2], n], [sym("err"), "incomplete: bulk payload truncated"]],
            [
                [
                    sym("and"),
                    [sym("fx="), [sym("byte"), buf, sym("__end")], 13],
                    [sym("fx="), [sym("byte"), buf, [sym("fx+"), sym("__end"), 1]], 10]
                ],
                [
                    sym("ok"),
                    [
                        sym("cons"),
                        [sym("respbulk"), [sym("sub"), buf, sym("__bs"), sym("__end")]],
                        [sym("fx+"), sym("__end"), 2]
                    ]
                ]
            ],
            [True, [sym("err"), "protocol: missing CRLF after RESP bulk payload"]]
        ]
    ]

# Explicit continuation frame for O(1)-stack RESP3 aggregate decoding under Wasm32 --wasm-no-tail-call.
# DecSeq kind: 0 = RespArray, 1 = RespSet, 2 = RespPush.
@dataclass(frozen=True)
class AcrRedis__DecSeq:
    kind: int
    rem: int
    items: list[AcrRedis__RespVal]

@dataclass(frozen=True)
class AcrRedis__DecMap:
    rem: int
    key: AcrRedis__RespVal | None
    entries: list[tuple[AcrRedis__RespVal, AcrRedis__RespVal]]

@dataclass(frozen=True)
class AcrRedis__DecAttr:
    rem_vals: int

AcrRedis__RespDecFrame = AcrRedis__DecSeq | AcrRedis__DecMap | AcrRedis__DecAttr

# Wrap a completed sequence of RESP items according to DecSeq kind (0=Array, 1=Set, 2=Push).
# local
def acr_redis__wrap_seq_val(kind: int, items: list[AcrRedis__RespVal]) -> AcrRedis__RespVal:
    if al_num_eq(kind, 0):
        return AcrRedis__RespArray(items)
    elif al_num_eq(kind, 1):
        return AcrRedis__RespSet(items)
    else:
        return AcrRedis__RespPush(items)

# Unwind completed aggregate frames after decoding one RespVal; returns (values done? top-val frames depth).
# local
def acr_redis__deliver_resp_frames(val: AcrRedis__RespVal, frames: list[AcrRedis__RespDecFrame], depth: int) -> tuple[bool, AcrRedis__RespVal, list[AcrRedis__RespDecFrame], int]:
    if (frames is None):
        return (True, val, None, depth)
    else:
        top = head(frames)
        rest = tail(frames)
        match top:
            case AcrRedis__DecSeq(kind, rem, items):
                items1 = cons(val, items)
                rem1 = al_wrap((rem - 1))
                if al_num_eq(rem1, 0):
                    return acr_redis__deliver_resp_frames(acr_redis__wrap_seq_val(kind, reverse(items1)), rest, al_wrap((depth - 1)))
                else:
                    return (None, val, cons(AcrRedis__DecSeq(kind, rem1, items1), rest), depth)
            case AcrRedis__DecMap(rem, key, entries):
                if (key is None):
                    return (None, val, cons(AcrRedis__DecMap(rem, val, entries), rest), depth)
                else:
                    entries1 = cons(cons(key, val), entries)
                    rem1 = al_wrap((rem - 1))
                    if al_num_eq(rem1, 0):
                        return acr_redis__deliver_resp_frames(AcrRedis__RespMap(reverse(entries1)), rest, al_wrap((depth - 1)))
                    else:
                        return (None, val, cons(AcrRedis__DecMap(rem1, None, entries1), rest), depth)
            case AcrRedis__DecAttr(rem_vals):
                if al_num_eq(rem_vals, 0):
                    return acr_redis__deliver_resp_frames(val, rest, al_wrap((depth - 1)))
                else:
                    return (None, val, cons(AcrRedis__DecAttr(al_wrap((rem_vals - 1))), rest), depth)

# General bulk string decoder fallback after prefix '$' when length is not 1-2 ASCII digits.
# local
def acr_redis__decode_bulk_slow(buf: str, n: int, lstart: int) -> Result[tuple[AcrRedis__RespVal, int], str]:
    return acr_redis__with_crlf(cr, buf, n, lstart, acr_redis__let_ok((blen(acr_redis__parse_resp_len_range(buf, lstart, cr, True)))(), (
        ok(cons(AcrRedis__RespNull(), al_wrap((cr + 2))))
        if al_num_eq(blen, -1)
        else acr_redis__let_ok((p(acr_redis__decode_bulk_payload(buf, n, al_wrap((cr + 2)), blen)))(), ok(cons(AcrRedis__RespBulk(head(p)), tail(p))))
    )))

# Fast-path bulk string decode after prefix '$': handles 1-digit and 2-digit lengths without
# calling find-crlf or allocating intermediate Result/pair wrappers.
# local
def acr_redis__decode_bulk_fast(buf: str, n: int, lstart: int) -> Result[tuple[AcrRedis__RespVal, int], str]:
    b0 = (al_at(buf, lstart) if (lstart < n) else -1)
    if ((b0 >= 48) and (b0 <= 57) and (al_wrap((lstart + 2)) < n)):
        b1 = al_at(buf, al_wrap((lstart + 1)))
        if (al_num_eq(b1, 13) and al_num_eq(al_at(buf, al_wrap((lstart + 2))), 10)):
            return acr_redis__decode_bulk_slice(buf, n, al_wrap((lstart + 3)), al_wrap((b0 - 48)))
        elif ((b1 >= 48) and
            (b1 <= 57) and
            (al_wrap((lstart + 3)) < n) and
            al_num_eq(al_at(buf, al_wrap((lstart + 2))), 13) and
            al_num_eq(al_at(buf, al_wrap((lstart + 3))), 10)):
            return acr_redis__decode_bulk_slice(buf, n, al_wrap((lstart + 4)), al_wrap((al_wrap((al_wrap((b0 - 48)) * 10)) + al_wrap((b1 - 48)))))
        else:
            return acr_redis__decode_bulk_slow(buf, n, lstart)
    else:
        return acr_redis__decode_bulk_slow(buf, n, lstart)

# Decode one leaf (non-aggregate) RESP3/RESP2 frame whose header line spans buf[lstart..cr).
# local
def acr_redis__decode_leaf_frame(prefix: int, buf: str, n: int, lstart: int, cr: int, next: int) -> Result[tuple[AcrRedis__RespVal, int], str]:
    if al_num_eq(prefix, 43):
        return ok(cons(AcrRedis__RespSimple(al_sub(buf, lstart, cr)), next))
    elif al_num_eq(prefix, 58):
        return acr_redis__let_ok((v(acr_redis__parse_strict_int_range(buf, lstart, cr)))(), ok(cons(AcrRedis__RespInt(v), next)))
    elif al_num_eq(prefix, 45):
        return ok(cons(AcrRedis__RespError(al_sub(buf, lstart, cr)), next))
    elif al_num_eq(prefix, 95):
        if al_num_eq(cr, lstart):
            return ok(cons(AcrRedis__RespNull(), next))
        else:
            return err("protocol: non-empty RESP3 null frame")
    elif al_num_eq(prefix, 35):
        if al_num_eq(al_wrap((cr - lstart)), 1):
            bc = al_at(buf, lstart)
            if al_num_eq(bc, 116):
                return ok(cons(AcrRedis__RespBool(True), next))
            elif al_num_eq(bc, 102):
                return ok(cons(AcrRedis__RespBool(None), next))
            else:
                return err("protocol: invalid RESP3 boolean (expected t or f)")
        else:
            return err("protocol: invalid RESP3 boolean (expected t or f)")
    elif al_num_eq(prefix, 44):
        return acr_redis__let_ok((d(acr_redis__parse_resp_double(al_sub(buf, lstart, cr))))(), ok(cons(AcrRedis__RespDouble(d), next)))
    elif al_num_eq(prefix, 40):
        line = al_sub(buf, lstart, cr)
        if al_truthy(acr_redis__valid_bignum_p(line)):
            return ok(cons(AcrRedis__RespBigNum(line), next))
        else:
            return err("protocol: invalid RESP3 bignum")
    elif al_num_eq(prefix, 33):
        return acr_redis__let_ok((blen(acr_redis__parse_resp_len_range(buf, lstart, cr, None)))(p(acr_redis__decode_bulk_payload(buf, n, next, blen))), ok(cons(AcrRedis__RespBlobError(head(p)), tail(p))))
    elif al_num_eq(prefix, 61):
        return acr_redis__let_ok((blen(acr_redis__parse_resp_len_range(buf, lstart, cr, None)))(), (
            err("protocol: RESP3 verbatim length < 4")
            if (blen < 4)
            else acr_redis__let_ok((p(acr_redis__decode_bulk_payload(buf, n, next, blen)))(), (
                lambda body:
                    (
                        err("protocol: RESP3 verbatim missing ':' separator")
                        if (not al_num_eq(al_at(body, 3), 58))
                        else ok(cons(AcrRedis__RespVerbatim(al_sub(body, 0, 3), al_sub(body, 4, al_len(body))), tail(p)))
                    )
            )(head(p)))
        ))
    else:
        return err("protocol: unknown RESP prefix byte")

# Strictly self-tail-recursive explicit-stack RESP3/RESP2 decoder (O(1) stack on Wasm32 --wasm-no-tail-call).
# local
def acr_redis__decode_resp_loop(buf: str, n: int, pos: int, depth: int, frames: list[AcrRedis__RespDecFrame]) -> Result[tuple[AcrRedis__RespVal, int], str]:
    if (depth > 64):
        return err("limit: RESP nesting depth exceeds 64")
    elif (pos >= n):
        return err("incomplete: empty buffer")
    else:
        prefix = al_at(buf, pos)
        lstart = al_wrap((pos + 1))
        if al_num_eq(prefix, 36):
            return acr_redis__let_ok((p(acr_redis__decode_bulk_fast(buf, n, lstart)))(), (
                lambda done, v, fs, d1:
                    (
                        ok(cons(v, tail(p)))
                        if al_truthy(done)
                        else acr_redis__decode_resp_loop(buf, n, tail(p), d1, fs)
                    )
            )(*(acr_redis__deliver_resp_frames(head(p), frames, depth))))
        else:
            return acr_redis__with_crlf(cr, buf, n, lstart, (
                lambda next:
                    (acr_redis__let_ok((cnt(acr_redis__parse_resp_len_range(buf, lstart, cr, al_bool(al_num_eq(prefix, 42)))))(), ((
                        lambda done, v, fs, d1:
                            (ok(cons(v, next)) if al_truthy(done) else acr_redis__decode_resp_loop(buf, n, next, d1, fs))
                    )(*(acr_redis__deliver_resp_frames(AcrRedis__RespNull(), frames, depth))) if (al_num_eq(prefix, 42) and al_num_eq(cnt, -1)) else (err(("limit: RESP array length out of bounds" if al_num_eq(prefix, 42) else ("limit: RESP3 set length out of bounds" if al_num_eq(prefix, 126) else "limit: RESP3 push length out of bounds"))) if ((cnt < 0) or (cnt > 65536)) else ((
                        lambda empty_v:
                            (
                                lambda done, v, fs, d1:
                                    (ok(cons(v, next)) if al_truthy(done) else acr_redis__decode_resp_loop(buf, n, next, d1, fs))
                            )(*(acr_redis__deliver_resp_frames(empty_v, frames, depth)))
                    )((AcrRedis__RespArray(None) if al_num_eq(prefix, 42) else (AcrRedis__RespSet(None) if al_num_eq(prefix, 126) else AcrRedis__RespPush(None)))) if al_num_eq(cnt, 0) else (
                        lambda kind:
                            acr_redis__decode_resp_loop(buf, n, next, al_wrap((depth + 1)), cons(AcrRedis__DecSeq(kind, cnt, None), frames))
                    )((0 if al_num_eq(prefix, 42) else (1 if al_num_eq(prefix, 126) else 2))))))) if (al_num_eq(prefix, 42) or al_num_eq(prefix, 126) or al_num_eq(prefix, 62)) else (acr_redis__let_ok((cnt(acr_redis__parse_resp_len_range(buf, lstart, cr, None)))(), (err("limit: RESP3 map length out of bounds") if ((cnt < 0) or (cnt > 65536)) else ((
                        lambda done, v, fs, d1:
                            (ok(cons(v, next)) if al_truthy(done) else acr_redis__decode_resp_loop(buf, n, next, d1, fs))
                    )(*(acr_redis__deliver_resp_frames(AcrRedis__RespMap(None), frames, depth))) if al_num_eq(cnt, 0) else acr_redis__decode_resp_loop(buf, n, next, al_wrap((depth + 1)), cons(AcrRedis__DecMap(cnt, None, None), frames))))) if al_num_eq(prefix, 37) else (acr_redis__let_ok((cnt(acr_redis__parse_resp_len_range(buf, lstart, cr, None)))(), (
                        err("limit: RESP3 attribute length out of bounds")
                        if ((cnt < 0) or (cnt > 65536))
                        else acr_redis__decode_resp_loop(buf, n, next, al_wrap((depth + 1)), cons(AcrRedis__DecAttr(al_wrap((cnt << 1))), frames))
                    )) if al_num_eq(prefix, 124) else acr_redis__let_ok((p(acr_redis__decode_leaf_frame(prefix, buf, n, lstart, cr, next)))(), (
                        lambda done, v, fs, d1:
                            (
                                ok(cons(v, tail(p)))
                                if al_truthy(done)
                                else acr_redis__decode_resp_loop(buf, n, tail(p), d1, fs)
                            )
                    )(*(acr_redis__deliver_resp_frames(head(p), frames, depth)))))))
            )(al_wrap((cr + 2))))

# Decode one RESP3/RESP2 frame at pos with explicit nesting depth guard in O(1) call stack.
# local
def acr_redis__decode_resp_depth(buf: str, n: int, pos: int, depth: int) -> Result[tuple[AcrRedis__RespVal, int], str]:
    return acr_redis__decode_resp_loop(buf, n, pos, depth, None)

# Decode one RESP3/RESP2 frame starting at pos, returning (Ok (cons RespVal next-pos)).
def acr_redis__resp_decode_at(buf: str, pos: int) -> Result[tuple[AcrRedis__RespVal, int], str]:
    if (pos < 0):
        return err("protocol: negative decode offset")
    else:
        return acr_redis__decode_resp_depth(buf, al_len(buf), pos, 0)

# Decode a single RESP3/RESP2 frame from buf starting at offset 0.
def acr_redis__resp_decode(buf: str) -> Result[AcrRedis__RespVal, str]:
    return acr_redis__let_ok((p(acr_redis__resp_decode_at(buf, 0)))(), ok(head(p)))

# Return t iff err starts with "incomplete:" (meaning more TCP bytes are required).
# local
def acr_redis__err_incomplete_p(err: str) -> bool:
    return string_eq_at(err, 0, "incomplete:")

# Monotonic deadline in nanoseconds timeout-ms from now.
# local
# !caps: !io
def acr_redis__deadline_after(timeout_ms: int) -> int:
    return al_wrap((sys_time_ns() + al_wrap((timeout_ms * 1000000))))

# Milliseconds left before deadline (rounded up), or 0 once it has passed.
# local
# !caps: !io
def acr_redis__remaining_ms(deadline: int) -> int:
    left = al_wrap((deadline - sys_time_ns()))
    if (left <= 0):
        return 0
    else:
        return al_wrap((al_wrap((left // 1000000)) + 1))

# Write all bytes of data to fd before deadline, returning t on full write.
# local
# !caps: !io
def acr_redis__tcp_write_all(fd: int, data: str, deadline: int) -> bool:
    tmo = acr_redis__remaining_ms(deadline)
    if (tmo <= 0):
        return None
    else:
        w = net.acr_tcp_write_opt(fd, data, tmo)
        return (al_bool((not (w is None))) and al_bool(al_num_eq(w, al_len(data))))

# Join a newest-first chunk list into one buffer with a single copy.
# local
def acr_redis__join_chunks(chunks: list[str]) -> str:
    if (tail(chunks) is None):
        return head(chunks)
    else:
        return bytes_concat(reverse(chunks))

# Incremental O(N) RESP2/RESP3 frame-completion scanner for trickled reads (avoids O(N^2) buffer copy & re-parse).
# status: 0 = need more bytes, 1 = frame complete or malformed (join chunks once and run resp-decode-at).
@dataclass(frozen=True)
class AcrRedis__RespScan:
    status: int
    rem: int
    skip: int
    line_chunks: list[str]
    line_len: int
    prev_cr: bool

# Construct a terminal RespScan signaling resp-fill to join once and run resp-decode-at.
# local
def acr_redis__resp_scan_done() -> AcrRedis__RespScan:
    return acr_redis__make_respscan(1, 0, 0, None, 0, None)

# Advance RespScan over one complete CRLF-terminated header line s[lo..hi).
# local
def acr_redis__resp_scan_line_range(s: str, lo: int, hi: int, rem: int) -> AcrRedis__RespScan:
    if (lo >= hi):
        return acr_redis__resp_scan_done()
    else:
        prefix = al_at(s, lo)
        lstart = al_wrap((lo + 1))
        if (al_num_eq(prefix, 36) or al_num_eq(prefix, 33) or al_num_eq(prefix, 61)):
            __xar_m = acr_redis__parse_resp_len_range(s, lstart, hi, al_bool(al_num_eq(prefix, 36)))
            if False:
                return acr_redis__resp_scan_done()
            elif False:
                if (al_num_eq(prefix, 36) and al_num_eq(blen, -1)):
                    rem1 = al_wrap((rem - 1))
                    if (rem1 <= 0):
                        return acr_redis__resp_scan_done()
                    else:
                        return acr_redis__make_respscan(0, rem1, 0, None, 0, None)
                elif ((blen < 0) or (blen > 16777216)):
                    return acr_redis__resp_scan_done()
                else:
                    return acr_redis__make_respscan(0, rem, al_wrap((blen + 2)), None, 0, None)
            else:
                return None
        elif (al_num_eq(prefix, 42) or al_num_eq(prefix, 126) or al_num_eq(prefix, 62)):
            __xar_m = acr_redis__parse_resp_len_range(s, lstart, hi, al_bool(al_num_eq(prefix, 42)))
            if False:
                return acr_redis__resp_scan_done()
            elif False:
                if (al_num_eq(prefix, 42) and al_num_eq(cnt, -1)):
                    rem1 = al_wrap((rem - 1))
                    if (rem1 <= 0):
                        return acr_redis__resp_scan_done()
                    else:
                        return acr_redis__make_respscan(0, rem1, 0, None, 0, None)
                elif ((cnt < 0) or (cnt > 65536)):
                    return acr_redis__resp_scan_done()
                else:
                    rem1 = al_wrap((al_wrap((rem - 1)) + cnt))
                    if ((rem1 <= 0) or (rem1 > 16842768)):
                        return acr_redis__resp_scan_done()
                    else:
                        return acr_redis__make_respscan(0, rem1, 0, None, 0, None)
            else:
                return None
        elif (al_num_eq(prefix, 37) or al_num_eq(prefix, 124)):
            __xar_m = acr_redis__parse_resp_len_range(s, lstart, hi, None)
            if False:
                return acr_redis__resp_scan_done()
            elif False:
                if ((cnt < 0) or (cnt > 65536)):
                    return acr_redis__resp_scan_done()
                else:
                    rem1 = al_wrap(((al_wrap((rem - 1)) if al_num_eq(prefix, 37) else rem) + al_wrap((cnt << 1))))
                    if ((rem1 <= 0) or (rem1 > 16842768)):
                        return acr_redis__resp_scan_done()
                    else:
                        return acr_redis__make_respscan(0, rem1, 0, None, 0, None)
            else:
                return None
        elif (al_num_eq(prefix, 43) or
            al_num_eq(prefix, 45) or
            al_num_eq(prefix, 58) or
            al_num_eq(prefix, 95) or
            al_num_eq(prefix, 35) or
            al_num_eq(prefix, 44) or
            al_num_eq(prefix, 40)):
            rem1 = al_wrap((rem - 1))
            if (rem1 <= 0):
                return acr_redis__resp_scan_done()
            else:
                return acr_redis__make_respscan(0, rem1, 0, None, 0, None)
        else:
            return acr_redis__resp_scan_done()

# Incrementally scan newly arrived chunk[pos..n) in O(|chunk|), skipping bulk payloads in O(1).
# local
def acr_redis__resp_scan_chunk(sc: AcrRedis__RespScan, chunk: str, pos: int, n: int) -> AcrRedis__RespScan:
    if ((not al_num_eq(acr_redis__respscan_status(sc), 0)) or (pos >= n)):
        return sc
    elif (acr_redis__respscan_skip(sc) > 0):
        avail = al_wrap((n - pos))
        sk = acr_redis__respscan_skip(sc)
        if (avail < sk):
            return acr_redis__respscan_with_skip(sc, al_wrap((sk - avail)))
        else:
            rem1 = al_wrap((acr_redis__respscan_rem(sc) - 1))
            if (rem1 <= 0):
                return acr_redis__resp_scan_done()
            else:
                return acr_redis__resp_scan_chunk(acr_redis__make_respscan(0, rem1, 0, None, 0, None), chunk, al_wrap((pos + sk)), n)
    elif (al_truthy(acr_redis__respscan_prev_cr(sc)) and al_num_eq(al_at(chunk, pos), 10)):
        raw = acr_redis__join_chunks(acr_redis__respscan_line_chunks(sc))
        rlen = al_len(raw)
        sc1 = acr_redis__resp_scan_line_range(raw, 0, (al_wrap((rlen - 1)) if (rlen > 0) else 0), acr_redis__respscan_rem(sc))
        return acr_redis__resp_scan_chunk(sc1, chunk, al_wrap((pos + 1)), n)
    else:
        lf = bytes_find_byte(chunk, pos, 10)
        lcs = acr_redis__respscan_line_chunks(sc)
        llen = acr_redis__respscan_line_len(sc)
        if (lf < 0):
            nl = al_wrap((llen + al_wrap((n - pos))))
            if (nl > 65538):
                return acr_redis__resp_scan_done()
            else:
                seg = (chunk if al_num_eq(pos, 0) else al_sub(chunk, pos, n))
                return acr_redis__make_respscan(
                    0,
                    acr_redis__respscan_rem(sc),
                    0,
                    cons(seg, lcs),
                    nl,
                    al_bool(al_num_eq(al_at(chunk, al_wrap((n - 1))), 13))
                )
        elif ((lf > pos) and al_num_eq(al_at(chunk, al_wrap((lf - 1))), 13)):
            sc1 = (
                acr_redis__resp_scan_line_range(chunk, pos, al_wrap((lf - 1)), acr_redis__respscan_rem(sc))
                if (lcs is None)
                else (
                    lambda line:
                        acr_redis__resp_scan_line_range(line, 0, al_len(line), acr_redis__respscan_rem(sc))
                )(acr_redis__join_chunks(cons(al_sub(chunk, pos, al_wrap((lf - 1))), lcs)))
            )
            return acr_redis__resp_scan_chunk(sc1, chunk, al_wrap((lf + 1)), n)
        else:
            nl = al_wrap((llen + al_wrap((al_wrap((lf + 1)) - pos))))
            if (nl > 65538):
                return acr_redis__resp_scan_done()
            else:
                return acr_redis__resp_scan_chunk(acr_redis__make_respscan(
                    0,
                    acr_redis__respscan_rem(sc),
                    0,
                    cons(al_sub(chunk, pos, al_wrap((lf + 1))), lcs),
                    nl,
                    None
                ), chunk, al_wrap((lf + 1)), n)

# Read one socket chunk into chunks before deadline, advancing RespScan and continuing resp-fill.
# local
# !caps: !io
def acr_redis__resp_fill_read(fd: int, chunks: list[str], total: int, sc: AcrRedis__RespScan, deadline: int, blocking: bool) -> Result[tuple[AcrRedis__RespVal, tuple[str, int]], str]:
    tmo = (acr_redis__remaining_ms(deadline) if al_truthy(blocking) else 0)
    rem_cap = al_wrap((16842768 - total))
    sk = acr_redis__respscan_skip(sc)
    rem_exact = (sk if ((sk > 0) and al_num_eq(acr_redis__respscan_rem(sc), 1)) else rem_cap)
    want0 = (rem_exact if (rem_exact < rem_cap) else rem_cap)
    want = (65536 if (want0 > 65536) else (1 if (want0 < 1) else want0))
    if (al_truthy(blocking) and (tmo <= 0)):
        return err("io: Redis request deadline exceeded")
    else:
        chunk = net.acr_tcp_read_opt(fd, want, tmo)
        if (chunk is None):
            if al_truthy(blocking):
                return err("io: TCP read timeout or error")
            else:
                return acr_redis__resp_fill_read(fd, chunks, total, sc, deadline, True)
        elif al_num_eq(al_len(chunk), 0):
            joined = acr_redis__join_chunks(chunks)
            __xar_m = acr_redis__resp_decode_at(joined, 0)
            if False:
                return ok(cons(head(p), cons(joined, tail(p))))
            elif False:
                if al_truthy(acr_redis__err_incomplete_p(e)):
                    return err("io: unexpected EOF from Redis server")
                else:
                    return err(e)
            else:
                return None
        else:
            cn = al_len(chunk)
            sc1 = acr_redis__resp_scan_chunk(sc, chunk, 0, cn)
            return acr_redis__resp_fill(fd, cons(chunk, chunks), al_wrap((total + cn)), sc1, deadline, None)

# Self-tail-recursive RESP read/decode loop: accumulates trickled chunks without intermediate copies
# or re-parses, joining and invoking resp-decode-at once when RespScan marks the frame complete (O(N)).
# On an incomplete decode after a scanner stop, forces a blocking socket read via resp-fill-read so
# the loop can never spin without I/O progress or bypass deadline.
# local
# !caps: !io
def acr_redis__resp_fill(fd: int, chunks: list[str], total: int, sc: AcrRedis__RespScan, deadline: int, blocking: bool) -> Result[tuple[AcrRedis__RespVal, tuple[str, int]], str]:
    if ((not al_num_eq(acr_redis__respscan_status(sc), 0)) or (total >= 16842768)):
        joined = acr_redis__join_chunks(chunks)
        __xar_m = acr_redis__resp_decode_at(joined, 0)
        if False:
            return ok(cons(head(p), cons(joined, tail(p))))
        elif False:
            if al_truthy(acr_redis__err_incomplete_p(e)):
                if (total >= 16842768):
                    return err("limit: RESP frame buffer exceeded 16 MiB")
                else:
                    sc2 = acr_redis__resp_scan_chunk(acr_redis__make_respscan(0, 1, 0, None, 0, None), joined, 0, total)
                    return acr_redis__resp_fill_read(fd, [joined], total, sc2, deadline, True)
            else:
                return err(e)
        else:
            return None
    else:
        return acr_redis__resp_fill_read(fd, chunks, total, sc, deadline, blocking)

# Read one complete RESP frame at cursor cur (buffer . offset). Frames already buffered decode in
# place without copying; otherwise the unread tail is compacted once and more bytes are read.
# local
# !caps: !io
def acr_redis__read_one_resp(fd: int, cur: tuple[str, int], deadline: int) -> Result[tuple[AcrRedis__RespVal, tuple[str, int]], str]:
    buf = cur[0]
    pos = cur[1]
    __xar_m = acr_redis__resp_decode_at(buf, pos)
    if False:
        return ok(cons(head(p), cons(buf, tail(p))))
    elif False:
        if al_truthy(acr_redis__err_incomplete_p(e)):
            rest = (buf if al_num_eq(pos, 0) else al_sub(buf, pos, al_len(buf)))
            rlen = al_len(rest)
            sc0 = acr_redis__resp_scan_chunk(acr_redis__make_respscan(0, 1, 0, None, 0, None), rest, 0, rlen)
            return acr_redis__resp_fill(fd, (None if al_num_eq(rlen, 0) else [rest]), rlen, sc0, deadline, True)
        else:
            return err(e)
    else:
        return None

# Read the reply to one command, skipping (at most RESP-MAX-PUSH-SKIP) out-of-band RESP3 Push frames
# so unsolicited pushes never shift command/reply correlation.
# local
# !caps: !io
def acr_redis__read_reply(fd: int, cur: tuple[str, int], deadline: int, skipped: int) -> Result[tuple[AcrRedis__RespVal, tuple[str, int]], str]:
    __xar_m = acr_redis__read_one_resp(fd, cur, deadline)
    if False:
        return err(e)
    elif False:
        match head(p):
            case AcrRedis__RespPush(_):
                if (skipped >= 4096):
                    return err("limit: too many out-of-band RESP3 push frames")
                else:
                    return acr_redis__read_reply(fd, tail(p), deadline, al_wrap((skipped + 1)))
            case _:
                return ok(p)
    else:
        return None

# Read rem consecutive command replies for a pipelined batch, returning the replies and the cursor.
# local
# !caps: !io
def acr_redis__read_n_resps(fd: int, cur: tuple[str, int], deadline: int, rem: int, acc: list[AcrRedis__RespVal]) -> Result[tuple[list[AcrRedis__RespVal], tuple[str, int]], str]:
    if al_num_eq(rem, 0):
        return ok(cons(reverse(acc), cur))
    else:
        __xar_m = acr_redis__read_reply(fd, cur, deadline, 0)
        if False:
            return err(e)
        elif False:
            return acr_redis__read_n_resps(fd, tail(p), deadline, al_wrap((rem - 1)), cons(head(p), acc))
        else:
            return None

# Compact a cursor to its unread tail, copying at most once per request.
# local
def acr_redis__cur_rest(cur: tuple[str, int]) -> str:
    buf = cur[0]
    pos = cur[1]
    if al_num_eq(pos, 0):
        return buf
    elif (pos >= al_len(buf)):
        return ""
    else:
        return al_sub(buf, pos, al_len(buf))

# Reject an empty Redis command locally (Redis does not reply to *0, which would otherwise stall
# until timeout), without capping argument count or argument size below what Redis accepts.
# local
def acr_redis__validate_cmd_args(args: list[str]) -> str | None:
    if (args is None):
        return "protocol: empty Redis command"
    else:
        return None

# Reject any empty command inside a pipelined batch so reply framing stays aligned with cmds.
# local
def acr_redis__validate_pipeline_cmds(cmds: list[list[str]]) -> str | None:
    if (cmds is None):
        return None
    elif (head(cmds) is None):
        return "protocol: empty Redis command"
    else:
        return acr_redis__validate_pipeline_cmds(tail(cmds))

# Encode a list of Redis commands into one contiguous pipelined byte buffer in a single pass.
# local
def acr_redis__encode_pipeline(cmds: list[list[str]], acc: list[str]) -> str:
    if (cmds is None):
        return bytes_concat(reverse(acc))
    else:
        args = head(cmds)
        return acr_redis__encode_pipeline(tail(cmds), acr_redis__push_cmd_args(args, cons("\r\n", cons(acr_redis__int_str(al_len(args)), cons("*", acc)))))

# Tail-recursive Wave-T9A connection actor owning the TCP socket fd and leftover read buffer.
# Each request runs against one monotonic deadline of timeout-ms covering its write and all reads.
# local
# !caps: (!io !actors)
def acr_redis__redis_conn_loop(fd: int, buf: str, timeout_ms: int, closed: bool) -> str:
    __xar_msg = recv()  # recv-match
    match __xar_msg:
        case AcrRedis__RConnCmd(reply, ref_2, args):
            verr = acr_redis__validate_cmd_args(args)
            if al_truthy(closed):
                send(reply, AcrRedis__RConnValReply(ref_2, err("io: connection closed")))
                return acr_redis__redis_conn_loop(fd, buf, timeout_ms, True)
            elif (not (verr is None)):
                send(reply, AcrRedis__RConnValReply(ref_2, err(verr)))
                return acr_redis__redis_conn_loop(fd, buf, timeout_ms, None)
            else:
                wire = acr_redis__resp_encode_cmd(args)
                deadline = acr_redis__deadline_after(timeout_ms)
                if (not al_truthy(acr_redis__tcp_write_all(fd, wire, deadline))):
                    net.acr_tcp_close(fd)
                    send(reply, AcrRedis__RConnValReply(ref_2, err("io: TCP write failed")))
                    return acr_redis__redis_conn_loop(fd, "", timeout_ms, True)
                else:
                    __xar_m = acr_redis__read_reply(fd, cons(buf, 0), deadline, 0)
                    if False:
                        send(reply, AcrRedis__RConnValReply(ref_2, ok(head(p))))
                        return acr_redis__redis_conn_loop(fd, acr_redis__cur_rest(tail(p)), timeout_ms, None)
                    elif False:
                        net.acr_tcp_close(fd)
                        send(reply, AcrRedis__RConnValReply(ref_2, err(e)))
                        return acr_redis__redis_conn_loop(fd, "", timeout_ms, True)
                    else:
                        return None
        case AcrRedis__RConnPipeline(reply, ref_2, cmds):
            verr = (None if (cmds is None) else acr_redis__validate_pipeline_cmds(cmds))
            if al_truthy(closed):
                send(reply, AcrRedis__RConnPipeReply(ref_2, err("io: connection closed")))
                return acr_redis__redis_conn_loop(fd, buf, timeout_ms, True)
            elif (cmds is None):
                send(reply, AcrRedis__RConnPipeReply(ref_2, ok(None)))
                return acr_redis__redis_conn_loop(fd, buf, timeout_ms, None)
            elif (not (verr is None)):
                send(reply, AcrRedis__RConnPipeReply(ref_2, err(verr)))
                return acr_redis__redis_conn_loop(fd, buf, timeout_ms, None)
            else:
                wire = acr_redis__encode_pipeline(cmds, None)
                deadline = acr_redis__deadline_after(timeout_ms)
                if (not al_truthy(acr_redis__tcp_write_all(fd, wire, deadline))):
                    net.acr_tcp_close(fd)
                    send(reply, AcrRedis__RConnPipeReply(ref_2, err("io: TCP pipeline write failed")))
                    return acr_redis__redis_conn_loop(fd, "", timeout_ms, True)
                else:
                    __xar_m = acr_redis__read_n_resps(fd, cons(buf, 0), deadline, al_len(cmds), None)
                    if False:
                        send(reply, AcrRedis__RConnPipeReply(ref_2, ok(head(p))))
                        return acr_redis__redis_conn_loop(fd, acr_redis__cur_rest(tail(p)), timeout_ms, None)
                    elif False:
                        net.acr_tcp_close(fd)
                        send(reply, AcrRedis__RConnPipeReply(ref_2, err(e)))
                        return acr_redis__redis_conn_loop(fd, "", timeout_ms, True)
                    else:
                        return None
        case AcrRedis__RConnClose(reply, ref_2):
            if (not al_truthy(closed)):
                net.acr_tcp_close(fd)
            send(reply, AcrRedis__RConnCloseReply(ref_2, True))
            return sym("closed")
        case AcrRedis__RConnShutdown():
            if (not al_truthy(closed)):
                net.acr_tcp_close(fd)
            return sym("closed")

# Open a non-blocking ACR TCP connection to a Redis server at host:port and spawn its actor.
# timeout-ms (1..REDIS-MAX-TIMEOUT-MS) bounds the connect and every later request end to end.
# !caps: (!io !actors)
def acr_redis__redis_connect(host: str, port: int, timeout_ms: int) -> Result[AcrRedis__RedisConn, str]:
    if ((timeout_ms < 1) or (timeout_ms > 3600000)):
        return err("io: Redis timeout-ms must be in 1..3600000")
    else:
        fd = net.acr_tcp_connect_opt(host, port, timeout_ms)
        if (fd is None):
            return err("io: failed to connect to Redis server")
        else:
            actor = spawn((lambda : acr_redis__redis_conn_loop(fd, "", timeout_ms, None)), None)
            return ok(acr_redis__make_redisconn(actor, timeout_ms))

# Caller-side reply wait: the actor's own request deadline plus queueing and scheduling slack.
# local
def acr_redis__reply_wait_ms(conn: AcrRedis__RedisConn) -> int:
    return al_wrap((al_wrap((2 * acr_redis__redisconn_timeout_ms(conn))) + 1000))

# Discard stale connection replies left by earlier timed-out requests of this (synchronous) caller.
# local
# !caps: !actors
def acr_redis__drain_conn_replies() -> bool:
    got = (
        lambda __xar_msg:
            (
                None
                if (__xar_msg is None)
                else (
                    lambda __xar_m:
                        (
                            True
                            if isinstance(__xar_m, AcrRedis__RConnValReply)
                            else (
                                True
                                if isinstance(__xar_m, AcrRedis__RConnPipeReply)
                                else (True if isinstance(__xar_m, AcrRedis__RConnCloseReply) else None)
                            )
                        )
                )(__xar_msg[1])
            )
    )(recv_timeout(0))
    if al_truthy(got):
        return acr_redis__drain_conn_replies()
    else:
        return True

# Await RConnValReply matching ref from actor up to rem ms, probing actor liveness on exponential slices.
# local
# !caps: !actors
def acr_redis__await_rconn_val(actor: Pid[AcrRedis__RedisConnMsg], ref: int, slice: int, rem: int, dead_val: Result[AcrRedis__RespVal, str], timeout_val: Result[AcrRedis__RespVal, str]) -> Result[AcrRedis__RespVal, str]:
    w = (0 if (rem <= 0) else (rem if (rem < slice) else slice))
    got = (
        lambda __xar_msg:
            (
                cons(None, timeout_val)
                if (__xar_msg is None)
                else (
                    lambda __xar_m:
                        (
                            (lambda r, val: cons(True, val))(__xar_m.ref, __xar_m.res)
                            if (isinstance(__xar_m, AcrRedis__RConnValReply) and (lambda r, val: al_num_eq(r, ref))(__xar_m.ref, __xar_m.res))
                            else None
                        )
                )(__xar_msg[1])
            )
    )(recv_timeout(w))
    if al_truthy(head(got)):
        return tail(got)
    elif (al_wrap((rem - w)) <= 0):
        return timeout_val
    elif al_truthy(acr_redis____acr_rt_pid_alive(actor)):
        return acr_redis__await_rconn_val(actor, ref, (al_wrap((slice * 2)) if (slice < 250) else 250), al_wrap((rem - w)), dead_val, timeout_val)
    else:
        __xar_msg = recv_timeout(0)  # recv-match
        if __xar_msg is None:
            return dead_val
        else:
            __xar_m = __xar_msg[1]
            match __xar_m:
                case AcrRedis__RConnValReply(r, val) if al_num_eq(r, ref):
                    return val

# Await RConnPipeReply matching ref from actor up to rem ms, probing actor liveness on exponential slices.
# local
# !caps: !actors
def acr_redis__await_rconn_pipe(actor: Pid[AcrRedis__RedisConnMsg], ref: int, slice: int, rem: int, dead_val: Result[list[AcrRedis__RespVal], str], timeout_val: Result[list[AcrRedis__RespVal], str]) -> Result[list[AcrRedis__RespVal], str]:
    w = (0 if (rem <= 0) else (rem if (rem < slice) else slice))
    got = (
        lambda __xar_msg:
            (
                cons(None, timeout_val)
                if (__xar_msg is None)
                else (
                    lambda __xar_m:
                        (
                            (lambda r, val: cons(True, val))(__xar_m.ref, __xar_m.res)
                            if (isinstance(__xar_m, AcrRedis__RConnPipeReply) and (lambda r, val: al_num_eq(r, ref))(__xar_m.ref, __xar_m.res))
                            else None
                        )
                )(__xar_msg[1])
            )
    )(recv_timeout(w))
    if al_truthy(head(got)):
        return tail(got)
    elif (al_wrap((rem - w)) <= 0):
        return timeout_val
    elif al_truthy(acr_redis____acr_rt_pid_alive(actor)):
        return acr_redis__await_rconn_pipe(actor, ref, (al_wrap((slice * 2)) if (slice < 250) else 250), al_wrap((rem - w)), dead_val, timeout_val)
    else:
        __xar_msg = recv_timeout(0)  # recv-match
        if __xar_msg is None:
            return dead_val
        else:
            __xar_m = __xar_msg[1]
            match __xar_m:
                case AcrRedis__RConnPipeReply(r, val) if al_num_eq(r, ref):
                    return val

# Emit a synchronous Redis connection-actor RPC: fast-fail if dead, drain stale replies, send req,
# and await matching ref via sliced liveness probing (zero leaked monitors).
# macro
def acr_redis__conn_rpc(conn, req_ctor, req_args, await_fn, dead_val, timeout_val):
    return [
        sym("let"),
        [[sym("actor"), [sym("redisconn-actor"), conn]]],
        [
            sym("if"),
            [sym("not"), [sym("__acr_rt_pid_alive"), sym("actor")]],
            dead_val,
            [
                sym("progn"),
                [sym("drain-conn-replies")],
                [
                    sym("let"),
                    [[sym("ref"), [sym("fresh-ref")]], [sym("wait"), [sym("reply-wait-ms"), conn]]],
                    [sym("send"), sym("actor"), cons(req_ctor, cons([sym("self")], cons(sym("ref"), req_args)))],
                    [await_fn, sym("actor"), sym("ref"), 25, sym("wait"), dead_val, timeout_val]
                ]
            ]
        ]
    ]

# Run a Redis command and match its RespVal against clauses, mapping RespError/RespBlobError/unexpected to Err.
# macro
def acr_redis__redis_cmd_match(conn, cmd_expr, cmd_name, *clauses):
    return [
        sym("let-ok"),
        [[sym("__v"), [sym("redis-cmd"), conn, cmd_expr]]],
        cons(
            sym("match"),
            cons(
                sym("__v"),
                append(
                    clauses,
                    [
                        [[sym("resperror"), sym("__msg")], [sym("err"), sym("__msg")]],
                        [[sym("respbloberror"), sym("__msg")], [sym("err"), sym("__msg")]],
                        [sym("_"), [sym("err"), ("protocol: unexpected RESP type for " + cmd_name)]]
                    ]
                )
            )
        )
    ]

# Execute a raw Redis command (list of argument strings) and return the decoded RespVal.
# !caps: (!io !actors)
def acr_redis__redis_cmd(conn: AcrRedis__RedisConn, args: list[str]) -> Result[AcrRedis__RespVal, str]:
    return acr_redis__conn_rpc(conn, acr_redis__rconncmd, args(), acr_redis__await_rconn_val, err("io: connection closed"), err("io: redis-cmd actor reply timeout"))

# Execute GET key, returning (Ok nil) on RESP null, (Ok val) on string, or (Err msg).
# !caps: (!io !actors)
def acr_redis__redis_get(conn: AcrRedis__RedisConn, key: str) -> Result[str | None, str]:
    return acr_redis__redis_cmd_match(conn, ["GET", key], "GET", AcrRedis__RespNull()(ok(None)), AcrRedis__RespBulk(s)(ok(s)), AcrRedis__RespSimple(s)(ok(s)))

# Execute SET key val, returning (Ok t) on success or (Err msg) on error.
# !caps: (!io !actors)
def acr_redis__redis_set(conn: AcrRedis__RedisConn, key: str, val: str) -> Result[bool, str]:
    return acr_redis__redis_cmd_match(conn, ["SET", key, val], "SET", AcrRedis__RespSimple(s)((ok(True) if al_equal(s, "OK") else err(s))), AcrRedis__RespBulk(s)((ok(True) if al_equal(s, "OK") else err(s))))

# Execute DEL key, returning the integer count of removed keys.
# !caps: (!io !actors)
def acr_redis__redis_del(conn: AcrRedis__RedisConn, key: str) -> Result[int, str]:
    return acr_redis__redis_cmd_match(conn, ["DEL", key], "DEL", AcrRedis__RespInt(n)(ok(n)))

# Execute INCR key, returning the incremented integer value.
# !caps: (!io !actors)
def acr_redis__redis_incr(conn: AcrRedis__RedisConn, key: str) -> Result[int, str]:
    return acr_redis__redis_cmd_match(conn, ["INCR", key], "INCR", AcrRedis__RespInt(n)(ok(n)))

# Send a batch of Redis commands in a single TCP write and return all RespVal replies in order.
# !caps: (!io !actors)
def acr_redis__redis_pipeline(conn: AcrRedis__RedisConn, cmds: list[list[str]]) -> Result[list[AcrRedis__RespVal], str]:
    return acr_redis__conn_rpc(conn, acr_redis__rconnpipeline, cmds(), acr_redis__await_rconn_pipe, err("io: connection closed"), err("io: redis-pipeline actor reply timeout"))

# Close the underlying Redis TCP connection, stop its connection actor, and consume its DOWN so
# subsequent operations observe the closed actor immediately with zero stale mail.
# !caps: (!io !actors)
def acr_redis__redis_close(conn: AcrRedis__RedisConn) -> bool:
    actor = acr_redis__redisconn_actor(conn)
    if (not al_truthy(acr_redis____acr_rt_pid_alive(actor))):
        return None
    else:
        acr_redis__drain_conn_replies()
        ref_2 = acr_redis__fresh_ref()
        wait = acr_redis__reply_wait_ms(conn)
        monitor(actor)
        send(actor, AcrRedis__RConnClose(self(), ref_2))
        __xar_msg = recv_timeout(wait)  # recv-match
        if __xar_msg is None:
            return None
        else:
            __xar_m = __xar_msg[1]
            match __xar_m:
                case AcrRedis__RConnCloseReply(r, ok) if al_num_eq(r, ref_2):
                    __xar_msg_2 = recv_timeout(2000)  # recv-match
                    if __xar_msg_2 is None:
                        None
                    else:
                        __xar_m_2 = __xar_msg_2[1]
                        match __xar_m_2:
                            case [_xa_m0, p, _] if (_xa_m0 == sym("down") and al_equal(p, actor)):
                                True
                    return ok
                case [_xa_m0, p, _] if (_xa_m0 == sym("down") and al_equal(p, actor)):
                    return None

# Static pool configuration used by background connector actors.
@dataclass(frozen=True)
class AcrRedis__PoolCfg:
    host: str
    port: int
    timeout_ms: int
    size: int

# Queued pool checkout request: the caller pid and its per-request correlation ref.
@dataclass(frozen=True)
class AcrRedis__PoolWaiter:
    reply: Pid[AcrRedis__RedisPoolReply]
    ref: int

# Active lease: the monitored caller holding conn under checkout ref.
@dataclass(frozen=True)
class AcrRedis__PoolLease:
    holder: Pid[AcrRedis__RedisPoolReply]
    ref: int
    conn: AcrRedis__RedisConn

# Pool manager state. open counts idle + leased + pending connects and never exceeds the pool size;
# waiters are newest-first; mons lists callers already monitored for crash cleanup.
@dataclass(frozen=True)
class AcrRedis__PoolSt:
    idle: list[AcrRedis__RedisConn]
    waiters: list[AcrRedis__PoolWaiter]
    leases: list[AcrRedis__PoolLease]
    open: int
    pending: int
    mons: list[Pid[AcrRedis__RedisPoolReply]]
    stopping: bool

# Ask a connection actor to close its socket and exit without waiting (never blocks the pool loop).
# local
# !caps: !actors
def acr_redis__shutdown_conn(c: AcrRedis__RedisConn) -> bool:
    send(acr_redis__redisconn_actor(c), AcrRedis__RConnShutdown())
    return True

# Shut down every RedisConn in a list without waiting.
# local
# !caps: !actors
def acr_redis__shutdown_conn_list(xs: list[AcrRedis__RedisConn]) -> bool:
    if (xs is None):
        return True
    else:
        acr_redis__shutdown_conn(head(xs))
        return acr_redis__shutdown_conn_list(tail(xs))

# Open count Redis connections upfront for a pool, shutting down partial connections on failure.
# local
# !caps: (!io !actors)
def acr_redis__open_pool_conns(host: str, port: int, timeout_ms: int, rem: int, acc: list[AcrRedis__RedisConn]) -> Result[list[AcrRedis__RedisConn], str]:
    if (rem <= 0):
        return ok(reverse(acc))
    else:
        __xar_m = acr_redis__redis_connect(host, port, timeout_ms)
        if False:
            return acr_redis__open_pool_conns(host, port, timeout_ms, al_wrap((rem - 1)), cons(c, acc))
        elif False:
            acr_redis__shutdown_conn_list(acc)
            return err(e)
        else:
            return None

# Return t iff connections a and b share the same connection actor.
# local
def acr_redis__same_conn_p(a: AcrRedis__RedisConn, b: AcrRedis__RedisConn) -> bool:
    return al_equal(acr_redis__redisconn_actor(a), acr_redis__redisconn_actor(b))

# Return t iff pid p appears in xs.
# local
def acr_redis__pid_member_p(xs: list[Pid[AcrRedis__RedisPoolReply]], p: Pid[AcrRedis__RedisPoolReply]) -> bool:
    if (xs is None):
        return None
    elif al_equal(head(xs), p):
        return True
    else:
        return acr_redis__pid_member_p(tail(xs), p)

# Remove every occurrence of pid p from xs.
# local
def acr_redis__pid_remove(xs: list[Pid[AcrRedis__RedisPoolReply]], p: Pid[AcrRedis__RedisPoolReply], acc: list[Pid[AcrRedis__RedisPoolReply]]) -> list[Pid[AcrRedis__RedisPoolReply]]:
    if (xs is None):
        return reverse(acc)
    elif al_equal(head(xs), p):
        return acr_redis__pid_remove(tail(xs), p, acc)
    else:
        return acr_redis__pid_remove(tail(xs), p, cons(head(xs), acc))

# Find the lease holding conn, or nil when conn is not currently leased (stale or duplicate return).
# local
def acr_redis__find_lease_conn(ls: list[AcrRedis__PoolLease], conn: AcrRedis__RedisConn) -> AcrRedis__PoolLease | None:
    if (ls is None):
        return None
    elif al_truthy(acr_redis__same_conn_p(acr_redis__poollease_conn(head(ls)), conn)):
        return head(ls)
    else:
        return acr_redis__find_lease_conn(tail(ls), conn)

# Remove the lease holding conn.
# local
def acr_redis__remove_lease_conn(ls: list[AcrRedis__PoolLease], conn: AcrRedis__RedisConn, acc: list[AcrRedis__PoolLease]) -> list[AcrRedis__PoolLease]:
    if (ls is None):
        return reverse(acc)
    elif al_truthy(acr_redis__same_conn_p(acr_redis__poollease_conn(head(ls)), conn)):
        return acr_redis__remove_lease_conn(tail(ls), conn, acc)
    else:
        return acr_redis__remove_lease_conn(tail(ls), conn, cons(head(ls), acc))

# Find the lease granted to holder under checkout ref, or nil.
# local
def acr_redis__find_lease_ref(ls: list[AcrRedis__PoolLease], holder: Pid[AcrRedis__RedisPoolReply], ref: int) -> AcrRedis__PoolLease | None:
    if (ls is None):
        return None
    elif (al_num_eq(acr_redis__poollease_ref(head(ls)), ref) and
        al_equal(acr_redis__poollease_holder(head(ls)), holder)):
        return head(ls)
    else:
        return acr_redis__find_lease_ref(tail(ls), holder, ref)

# Return t iff a waiter (reply, ref) is queued.
# local
def acr_redis__waiter_member_p(ws: list[AcrRedis__PoolWaiter], reply: Pid[AcrRedis__RedisPoolReply], ref: int) -> bool:
    if (ws is None):
        return None
    elif (al_num_eq(acr_redis__poolwaiter_ref(head(ws)), ref) and
        al_equal(acr_redis__poolwaiter_reply(head(ws)), reply)):
        return True
    else:
        return acr_redis__waiter_member_p(tail(ws), reply, ref)

# Remove the queued waiter (reply, ref), preserving queue order.
# local
def acr_redis__waiter_remove(ws: list[AcrRedis__PoolWaiter], reply: Pid[AcrRedis__RedisPoolReply], ref: int, acc: list[AcrRedis__PoolWaiter]) -> list[AcrRedis__PoolWaiter]:
    if (ws is None):
        return reverse(acc)
    elif (al_num_eq(acr_redis__poolwaiter_ref(head(ws)), ref) and
        al_equal(acr_redis__poolwaiter_reply(head(ws)), reply)):
        return acr_redis__waiter_remove(tail(ws), reply, ref, acc)
    else:
        return acr_redis__waiter_remove(tail(ws), reply, ref, cons(head(ws), acc))

# Remove every queued waiter belonging to caller p (used when p exits).
# local
def acr_redis__waiters_without(ws: list[AcrRedis__PoolWaiter], p: Pid[AcrRedis__RedisPoolReply], acc: list[AcrRedis__PoolWaiter]) -> list[AcrRedis__PoolWaiter]:
    if (ws is None):
        return reverse(acc)
    elif al_equal(acr_redis__poolwaiter_reply(head(ws)), p):
        return acr_redis__waiters_without(tail(ws), p, acc)
    else:
        return acr_redis__waiters_without(tail(ws), p, cons(head(ws), acc))

# Split leases into those held by p (shut down, returning the count) and the rest.
# local
# !caps: !actors
def acr_redis__reap_holder(ls: list[AcrRedis__PoolLease], p: Pid[AcrRedis__RedisPoolReply], keep: list[AcrRedis__PoolLease], n: int) -> tuple[list[AcrRedis__PoolLease], int]:
    if (ls is None):
        return cons(reverse(keep), n)
    elif al_equal(acr_redis__poollease_holder(head(ls)), p):
        acr_redis__shutdown_conn(acr_redis__poollease_conn(head(ls)))
        return acr_redis__reap_holder(tail(ls), p, keep, al_wrap((n + 1)))
    else:
        return acr_redis__reap_holder(tail(ls), p, cons(head(ls), keep), n)

# Notify all queued checkout waiters (oldest first) of failure why.
# local
# !caps: !actors
def acr_redis__fail_waiters(ws: list[AcrRedis__PoolWaiter], why: str) -> bool:
    if (ws is None):
        return True
    else:
        w = head(ws)
        send(
            acr_redis__poolwaiter_reply(w),
            AcrRedis__RPoolConnReply(acr_redis__poolwaiter_ref(w), err(why))
        )
        return acr_redis__fail_waiters(tail(ws), why)

# Lease conn to waiter w and record the lease.
# local
# !caps: !actors
def acr_redis__pool_grant(st: AcrRedis__PoolSt, w: AcrRedis__PoolWaiter, conn: AcrRedis__RedisConn) -> AcrRedis__PoolSt:
    send(
        acr_redis__poolwaiter_reply(w),
        AcrRedis__RPoolConnReply(acr_redis__poolwaiter_ref(w), ok(conn))
    )
    return acr_redis__poolst_with_leases(
        st,
        cons(
            acr_redis__make_poollease(acr_redis__poolwaiter_reply(w), acr_redis__poolwaiter_ref(w), conn),
            acr_redis__poolst_leases(st)
        )
    )

# Return a healthy unleased conn to service: shut it down while stopping, hand it to the oldest
# waiter, or park it idle.
# local
# !caps: !actors
def acr_redis__pool_release(st: AcrRedis__PoolSt, conn: AcrRedis__RedisConn) -> AcrRedis__PoolSt:
    if al_truthy(acr_redis__poolst_stopping(st)):
        acr_redis__shutdown_conn(conn)
        return acr_redis__poolst_with_open(st, al_wrap((acr_redis__poolst_open(st) - 1)))
    elif (not (acr_redis__poolst_waiters(st) is None)):
        rev = reverse(acr_redis__poolst_waiters(st))
        return acr_redis__pool_grant(acr_redis__poolst_with_waiters(st, reverse(tail(rev))), head(rev), conn)
    else:
        return acr_redis__poolst_with_idle(st, cons(conn, acr_redis__poolst_idle(st)))

# Start background connects (off the pool loop) while waiters outnumber in-flight connects and
# open capacity remains, so a transient failure never permanently shrinks the pool.
# local
# !caps: (!io !actors)
def acr_redis__pool_ensure_connects(cfg: AcrRedis__PoolCfg, st: AcrRedis__PoolSt, pself: Pid[AcrRedis__RedisPoolMsg]) -> AcrRedis__PoolSt:
    if ((not al_truthy(acr_redis__poolst_stopping(st))) and
        (acr_redis__poolst_pending(st) < al_len(acr_redis__poolst_waiters(st))) and
        (acr_redis__poolst_open(st) < acr_redis__poolcfg_size(cfg))):
        host = acr_redis__poolcfg_host(cfg)
        port = acr_redis__poolcfg_port(cfg)
        tmo = acr_redis__poolcfg_timeout_ms(cfg)
        spawn(
            (lambda : send(pself, AcrRedis__RPoolConnected(acr_redis__redis_connect(host, port, tmo)))),
            None
        )
        return acr_redis__pool_ensure_connects(cfg, acr_redis__poolst_with_open(
            acr_redis__poolst_with_pending(st, al_wrap((acr_redis__poolst_pending(st) + 1))),
            al_wrap((acr_redis__poolst_open(st) + 1))
        ), pself)
    else:
        return st

# Monitor caller p once so its leases and queued waiters are reclaimed if it exits.
# local
# !caps: !actors
def acr_redis__pool_monitor(st: AcrRedis__PoolSt, p: Pid[AcrRedis__RedisPoolReply]) -> AcrRedis__PoolSt:
    if al_truthy(acr_redis__pid_member_p(acr_redis__poolst_mons(st), p)):
        return st
    else:
        monitor(p)
        return acr_redis__poolst_with_mons(st, cons(p, acr_redis__poolst_mons(st)))

# Snapshot pool accounting for redis-pool-stats.
# local
def acr_redis__pool_stats_of(st: AcrRedis__PoolSt) -> AcrRedis__RedisPoolStats:
    return acr_redis__make_redispoolstats(
        al_len(acr_redis__poolst_idle(st)),
        al_len(acr_redis__poolst_leases(st)),
        acr_redis__poolst_open(st),
        al_len(acr_redis__poolst_waiters(st)),
        acr_redis__poolst_pending(st),
        acr_redis__poolst_stopping(st)
    )

# Handle a checkout: refuse while stopping, lease an idle conn, or queue and connect lazily.
# local
# !caps: (!io !actors)
def acr_redis__pool_on_checkout(cfg: AcrRedis__PoolCfg, st: AcrRedis__PoolSt, pself: Pid[AcrRedis__RedisPoolMsg], reply: Pid[AcrRedis__RedisPoolReply], ref: int) -> AcrRedis__PoolSt:
    if al_truthy(acr_redis__poolst_stopping(st)):
        send(reply, AcrRedis__RPoolConnReply(ref, err("pool: stopped")))
        return st
    else:
        st1 = acr_redis__pool_monitor(st, reply)
        w = acr_redis__make_poolwaiter(reply, ref)
        if (not (acr_redis__poolst_idle(st1) is None)):
            return acr_redis__pool_grant(acr_redis__poolst_with_idle(st1, tail(acr_redis__poolst_idle(st1))), w, head(acr_redis__poolst_idle(st1)))
        else:
            return acr_redis__pool_ensure_connects(cfg, acr_redis__poolst_with_waiters(st1, cons(w, acr_redis__poolst_waiters(st1))), pself)

# Handle a background connect result; on failure with nothing left to serve waiters, fail them.
# local
# !caps: (!io !actors)
def acr_redis__pool_on_connected(cfg: AcrRedis__PoolCfg, st: AcrRedis__PoolSt, pself: Pid[AcrRedis__RedisPoolMsg], res: Result[AcrRedis__RedisConn, str]) -> AcrRedis__PoolSt:
    st1 = acr_redis__poolst_with_pending(st, al_wrap((acr_redis__poolst_pending(st) - 1)))
    __xar_m = res
    if False:
        return acr_redis__pool_ensure_connects(cfg, acr_redis__pool_release(st1, c), pself)
    elif False:
        st2 = acr_redis__poolst_with_open(st1, al_wrap((acr_redis__poolst_open(st1) - 1)))
        if ((acr_redis__poolst_leases(st2) is None) and al_num_eq(acr_redis__poolst_pending(st2), 0)):
            acr_redis__fail_waiters(reverse(acr_redis__poolst_waiters(st2)), ("pool: reconnect failed: " + e))
            return acr_redis__poolst_with_waiters(st2, None)
        else:
            return st2
    else:
        return None

# Handle a caller exit notice: drop its waiters, shut down its leased conns, and refill capacity.
# local
# !caps: (!io !actors)
def acr_redis__pool_on_down(cfg: AcrRedis__PoolCfg, st: AcrRedis__PoolSt, pself: Pid[AcrRedis__RedisPoolMsg], p: Pid[AcrRedis__RedisPoolReply]) -> AcrRedis__PoolSt:
    reaped = acr_redis__reap_holder(acr_redis__poolst_leases(st), p, None, 0)
    st1 = acr_redis__make_poolst(
        acr_redis__poolst_idle(st),
        acr_redis__waiters_without(acr_redis__poolst_waiters(st), p, None),
        head(reaped),
        al_wrap((acr_redis__poolst_open(st) - tail(reaped))),
        acr_redis__poolst_pending(st),
        acr_redis__pid_remove(acr_redis__poolst_mons(st), p, None),
        acr_redis__poolst_stopping(st)
    )
    return acr_redis__pool_ensure_connects(cfg, st1, pself)

# Handle a checkout cancel: dequeue the waiter, or reclaim a lease granted just before the cancel.
# local
# !caps: !actors
def acr_redis__pool_on_cancel(st: AcrRedis__PoolSt, reply: Pid[AcrRedis__RedisPoolReply], ref: int) -> AcrRedis__PoolSt:
    st1 = (
        acr_redis__poolst_with_waiters(
            st,
            acr_redis__waiter_remove(acr_redis__poolst_waiters(st), reply, ref, None)
        )
        if al_truthy(acr_redis__waiter_member_p(acr_redis__poolst_waiters(st), reply, ref))
        else (
            lambda l:
                (
                    st
                    if (l is None)
                    else acr_redis__pool_release(acr_redis__poolst_with_leases(
                        st,
                        acr_redis__remove_lease_conn(acr_redis__poolst_leases(st), acr_redis__poollease_conn(l), None)
                    ), acr_redis__poollease_conn(l))
                )
        )(acr_redis__find_lease_ref(acr_redis__poolst_leases(st), reply, ref))
    )
    send(reply, AcrRedis__RPoolCancelAck(ref))
    return st1

# Dispatch one pool manager message and return the next state.
# local
# !caps: (!io !actors)
def acr_redis__pool_step(cfg: AcrRedis__PoolCfg, st: AcrRedis__PoolSt, pself: Pid[AcrRedis__RedisPoolMsg]) -> AcrRedis__PoolSt:
    __xar_msg = recv()  # recv-match
    match __xar_msg:
        case AcrRedis__RPoolCheckout(reply, ref_2):
            return acr_redis__pool_on_checkout(cfg, st, pself, reply, ref_2)
        case AcrRedis__RPoolCheckin(conn):
            if (acr_redis__find_lease_conn(acr_redis__poolst_leases(st), conn) is None):
                return st
            else:
                return acr_redis__pool_release(acr_redis__poolst_with_leases(
                    st,
                    acr_redis__remove_lease_conn(acr_redis__poolst_leases(st), conn, None)
                ), conn)
        case AcrRedis__RPoolDrop(conn):
            if (acr_redis__find_lease_conn(acr_redis__poolst_leases(st), conn) is None):
                return st
            else:
                acr_redis__shutdown_conn(conn)
                return acr_redis__pool_ensure_connects(cfg, acr_redis__poolst_with_open(
                    acr_redis__poolst_with_leases(
                        st,
                        acr_redis__remove_lease_conn(acr_redis__poolst_leases(st), conn, None)
                    ),
                    al_wrap((acr_redis__poolst_open(st) - 1))
                ), pself)
        case AcrRedis__RPoolCancel(reply, ref_2):
            return acr_redis__pool_on_cancel(st, reply, ref_2)
        case AcrRedis__RPoolConnected(res):
            return acr_redis__pool_on_connected(cfg, st, pself, res)
        case AcrRedis__RPoolStats(reply, ref_2):
            send(reply, AcrRedis__RPoolStatsReply(ref_2, acr_redis__pool_stats_of(st)))
            return st
        case AcrRedis__RPoolStop(reply, ref_2):
            acr_redis__shutdown_conn_list(acr_redis__poolst_idle(st))
            acr_redis__fail_waiters(reverse(acr_redis__poolst_waiters(st)), "pool: stopped")
            send(reply, AcrRedis__RPoolStopReply(ref_2, True))
            return acr_redis__make_poolst(
                None,
                None,
                acr_redis__poolst_leases(st),
                al_wrap((acr_redis__poolst_open(st) - al_len(acr_redis__poolst_idle(st)))),
                acr_redis__poolst_pending(st),
                acr_redis__poolst_mons(st),
                True
            )
        case [_xa_m0, p, _] if _xa_m0 == sym("down"):
            return acr_redis__pool_on_down(cfg, st, pself, p)
        case _:
            return st

# Tail-recursive Wave-T9A pool manager actor. It never blocks on network I/O: connects run in
# background actors and closes are fire-and-forget. After RPoolStop it keeps running until every
# leased conn is returned (and shut down) or its holder exits, then stops.
# local
# !caps: (!io !actors)
def acr_redis__redis_pool_loop(cfg: AcrRedis__PoolCfg, st: AcrRedis__PoolSt) -> str:
    st2 = acr_redis__pool_step(cfg, st, self())
    if (al_truthy(acr_redis__poolst_stopping(st2)) and (acr_redis__poolst_open(st2) <= 0)):
        return sym("stopped")
    else:
        return acr_redis__redis_pool_loop(cfg, st2)

# Start an ACR Redis connection pool with pool-size pre-connected sockets.
# !caps: (!io !actors)
def acr_redis__redis_pool_start(host: str, port: int, pool_size: int, timeout_ms: int) -> Result[AcrRedis__RedisPool, str]:
    if ((pool_size < 1) or (pool_size > 256)):
        return err("pool: pool-size must be in 1..256")
    else:
        __xar_m = acr_redis__open_pool_conns(host, port, timeout_ms, pool_size, None)
        if False:
            return err(e)
        elif False:
            cfg = acr_redis__make_poolcfg(host, port, timeout_ms, pool_size)
            st = acr_redis__make_poolst(conns, None, None, pool_size, 0, None, None)
            actor = spawn((lambda : acr_redis__redis_pool_loop(cfg, st)), None)
            return ok(acr_redis__make_redispool(actor))
        else:
            return None

# Discard stale pool replies left by this caller's earlier timed-out requests. Any stale lease was
# already reclaimed by the pool when it processed the matching RPoolCancel.
# local
# !caps: !actors
def acr_redis__drain_pool_replies() -> bool:
    got = (
        lambda __xar_msg:
            (
                None
                if (__xar_msg is None)
                else (
                    lambda __xar_m:
                        (
                            True
                            if isinstance(__xar_m, AcrRedis__RPoolConnReply)
                            else (
                                True
                                if isinstance(__xar_m, AcrRedis__RPoolCancelAck)
                                else (
                                    True
                                    if isinstance(__xar_m, AcrRedis__RPoolStatsReply)
                                    else (True if isinstance(__xar_m, AcrRedis__RPoolStopReply) else None)
                                )
                            )
                        )
                )(__xar_msg[1])
            )
    )(recv_timeout(0))
    if al_truthy(got):
        return acr_redis__drain_pool_replies()
    else:
        return True

# Await RPoolConnReply matching ref from pactor up to rem ms, returning nil on timeout or dead pool.
# local
# !caps: !actors
def acr_redis__await_rpool_conn(pactor: Pid[AcrRedis__RedisPoolMsg], ref: int, slice: int, rem: int) -> P:
    w = (0 if (rem <= 0) else (rem if (rem < slice) else slice))
    got = (
        lambda __xar_msg:
            (
                None
                if (__xar_msg is None)
                else (
                    lambda __xar_m:
                        (
                            (lambda r, res: res)(__xar_m.ref, __xar_m.res)
                            if (isinstance(__xar_m, AcrRedis__RPoolConnReply) and (lambda r, res: al_num_eq(r, ref))(__xar_m.ref, __xar_m.res))
                            else None
                        )
                )(__xar_msg[1])
            )
    )(recv_timeout(w))
    if (not (got is None)):
        result = got
    elif (al_wrap((rem - w)) <= 0):
        result = None
    elif al_truthy(acr_redis____acr_rt_pid_alive(pactor)):
        result = acr_redis__await_rpool_conn(pactor, ref, (al_wrap((slice * 2)) if (slice < 250) else 250), al_wrap((rem - w)))
    else:
        __xar_msg = recv_timeout(0)  # recv-match
        if __xar_msg is None:
            result = None
        else:
            __xar_m = __xar_msg[1]
            match __xar_m:
                case AcrRedis__RPoolConnReply(r, res) if al_num_eq(r, ref):
                    result = res
    assert al_truthy(result(acr_redis__redisconn, str)), "ensures"
    return result

# Await RPoolCancelAck matching ref from pactor up to rem ms, fast-failing if pactor exits.
# local
# !caps: !actors
def acr_redis__await_rpool_cancel(pactor: Pid[AcrRedis__RedisPoolMsg], ref: int, slice: int, rem: int) -> bool:
    w = (0 if (rem <= 0) else (rem if (rem < slice) else slice))
    got = (
        lambda __xar_msg:
            (
                None
                if (__xar_msg is None)
                else (
                    lambda __xar_m:
                        (
                            (lambda r: True)(__xar_m.ref)
                            if (isinstance(__xar_m, AcrRedis__RPoolCancelAck) and (lambda r: al_num_eq(r, ref))(__xar_m.ref))
                            else None
                        )
                )(__xar_msg[1])
            )
    )(recv_timeout(w))
    if al_truthy(got):
        return True
    elif (al_wrap((rem - w)) <= 0):
        return None
    elif al_truthy(acr_redis____acr_rt_pid_alive(pactor)):
        return acr_redis__await_rpool_cancel(pactor, ref, (al_wrap((slice * 2)) if (slice < 250) else 250), al_wrap((rem - w)))
    else:
        __xar_msg = recv_timeout(0)  # recv-match
        if __xar_msg is None:
            return None
        else:
            __xar_m = __xar_msg[1]
            match __xar_m:
                case AcrRedis__RPoolCancelAck(r) if al_num_eq(r, ref):
                    return True

# Check out a pooled connection within timeout-ms. Fails immediately if the pool has exited; on
# timeout the request is cancelled with the pool (which dequeues it or reclaims a just-granted lease).
# !caps: (!io !actors)
def acr_redis__redis_pool_checkout(pool: AcrRedis__RedisPool, timeout_ms: int) -> Result[AcrRedis__RedisConn, str]:
    pactor = acr_redis__redispool_actor(pool)
    if (timeout_ms < 0):
        return err("pool: checkout timeout-ms must be >= 0")
    elif (not al_truthy(acr_redis____acr_rt_pid_alive(pactor))):
        return err("pool: stopped")
    else:
        acr_redis__drain_pool_replies()
        ref_2 = acr_redis__fresh_ref()
        me = self()
        send(pactor, AcrRedis__RPoolCheckout(me, ref_2))
        __xar_t18_tmp475 = acr_redis__await_rpool_conn(pactor, ref_2, 25, timeout_ms)
        if (__xar_t18_tmp475 is None):
            if al_truthy(acr_redis____acr_rt_pid_alive(pactor)):
                send(pactor, AcrRedis__RPoolCancel(me, ref_2))
                acr_redis__await_rpool_cancel(pactor, ref_2, 25, 5000)
            acr_redis__drain_pool_replies()
            if al_truthy(acr_redis____acr_rt_pid_alive(pactor)):
                return err("pool: checkout timeout")
            else:
                return err("pool: stopped")
        else:
            res = __xar_t18_tmp475
            return res

# Return a healthy checked-out connection to the pool.
# !caps: !actors
def acr_redis__redis_pool_checkin(pool: AcrRedis__RedisPool, conn: AcrRedis__RedisConn) -> bool:
    send(acr_redis__redispool_actor(pool), AcrRedis__RPoolCheckin(conn))
    return True

# Return a broken checked-out connection; the pool shuts it down and reconnects lazily on demand.
# !caps: !actors
def acr_redis__redis_pool_drop(pool: AcrRedis__RedisPool, conn: AcrRedis__RedisConn) -> bool:
    send(acr_redis__redispool_actor(pool), AcrRedis__RPoolDrop(conn))
    return True

# Execute a Redis command on a connection checked out within checkout-ms, returning it to the pool
# (or dropping it on an I/O or protocol error).
# !caps: (!io !actors)
def acr_redis__redis_pool_cmd_opts(pool: AcrRedis__RedisPool, args: list[str], checkout_ms: int) -> Result[AcrRedis__RespVal, str]:
    __xar_m = acr_redis__redis_pool_checkout(pool, checkout_ms)
    if False:
        return err(e)
    elif False:
        res = acr_redis__redis_cmd(conn, args)
        __xar_m_2 = res
        if False:
            acr_redis__redis_pool_checkin(pool, conn)
            return ok(v)
        elif False:
            acr_redis__redis_pool_drop(pool, conn)
            return err(e)
        else:
            return None
    else:
        return None

# Execute a Redis command on a pooled connection with the default REDIS-POOL-CHECKOUT-MS checkout wait.
# !caps: (!io !actors)
def acr_redis__redis_pool_cmd(pool: AcrRedis__RedisPool, args: list[str]) -> Result[AcrRedis__RespVal, str]:
    return acr_redis__redis_pool_cmd_opts(pool, args, 30000)

# Await RPoolStatsReply matching ref from pactor up to rem ms, fast-failing if pactor exits.
# local
# !caps: !actors
def acr_redis__await_rpool_stats(pactor: Pid[AcrRedis__RedisPoolMsg], ref: int, slice: int, rem: int) -> AcrRedis__RedisPoolStats | None:
    w = (0 if (rem <= 0) else (rem if (rem < slice) else slice))
    got = (
        lambda __xar_msg:
            (
                None
                if (__xar_msg is None)
                else (
                    lambda __xar_m:
                        (
                            (lambda r, val: val)(__xar_m.ref, __xar_m.stats)
                            if (isinstance(__xar_m, AcrRedis__RPoolStatsReply) and (lambda r, val: al_num_eq(r, ref))(__xar_m.ref, __xar_m.stats))
                            else None
                        )
                )(__xar_msg[1])
            )
    )(recv_timeout(w))
    if (not (got is None)):
        return got
    elif (al_wrap((rem - w)) <= 0):
        return None
    elif al_truthy(acr_redis____acr_rt_pid_alive(pactor)):
        return acr_redis__await_rpool_stats(pactor, ref, (al_wrap((slice * 2)) if (slice < 250) else 250), al_wrap((rem - w)))
    else:
        __xar_msg = recv_timeout(0)  # recv-match
        if __xar_msg is None:
            return None
        else:
            __xar_m = __xar_msg[1]
            match __xar_m:
                case AcrRedis__RPoolStatsReply(r, val) if al_num_eq(r, ref):
                    return val

# Await RPoolStopReply matching ref from pactor up to rem ms, fast-failing if pactor exits.
# local
# !caps: !actors
def acr_redis__await_rpool_stop(pactor: Pid[AcrRedis__RedisPoolMsg], ref: int, slice: int, rem: int) -> bool:
    w = (0 if (rem <= 0) else (rem if (rem < slice) else slice))
    got = (
        lambda __xar_msg:
            (
                cons(None, None)
                if (__xar_msg is None)
                else (
                    lambda __xar_m:
                        (
                            (lambda r, val: cons(True, val))(__xar_m.ref, __xar_m.ok)
                            if (isinstance(__xar_m, AcrRedis__RPoolStopReply) and (lambda r, val: al_num_eq(r, ref))(__xar_m.ref, __xar_m.ok))
                            else None
                        )
                )(__xar_msg[1])
            )
    )(recv_timeout(w))
    if al_truthy(head(got)):
        return tail(got)
    elif (al_wrap((rem - w)) <= 0):
        return None
    elif al_truthy(acr_redis____acr_rt_pid_alive(pactor)):
        return acr_redis__await_rpool_stop(pactor, ref, (al_wrap((slice * 2)) if (slice < 250) else 250), al_wrap((rem - w)))
    else:
        __xar_msg = recv_timeout(0)  # recv-match
        if __xar_msg is None:
            return None
        else:
            __xar_m = __xar_msg[1]
            match __xar_m:
                case AcrRedis__RPoolStopReply(r, val) if al_num_eq(r, ref):
                    return val

# Emit a synchronous Redis pool-actor RPC: fast-fail if dead, drain stale replies, send req,
# and await matching ref via sliced liveness probing (zero leaked monitors).
# macro
def acr_redis__pool_rpc(pool, req_ctor, await_fn, timeout_ms):
    return [
        sym("let"),
        [[sym("pactor"), [sym("redispool-actor"), pool]]],
        [
            sym("if"),
            [sym("not"), [sym("__acr_rt_pid_alive"), sym("pactor")]],
            None,
            [
                sym("progn"),
                [sym("drain-pool-replies")],
                [
                    sym("let"),
                    [[sym("ref"), [sym("fresh-ref")]]],
                    [sym("send"), sym("pactor"), [req_ctor, [sym("self")], sym("ref")]],
                    [await_fn, sym("pactor"), sym("ref"), 25, timeout_ms]
                ]
            ]
        ]
    ]

# Query pool accounting, returning nil if the pool does not answer within 5 seconds.
# !caps: (!io !actors)
def acr_redis__redis_pool_stats(pool: AcrRedis__RedisPool) -> AcrRedis__RedisPoolStats | None:
    return acr_redis__pool_rpc(pool, acr_redis__rpoolstats, acr_redis__await_rpool_stats, 5000)

# Stop a Redis connection pool: reject new checkouts, fail queued waiters, shut down idle conns now,
# and shut down leased conns as they are returned or their holders exit.
# !caps: (!io !actors)
def acr_redis__redis_pool_stop(pool: AcrRedis__RedisPool) -> bool:
    return acr_redis__pool_rpc(pool, acr_redis__rpoolstop, acr_redis__await_rpool_stop, 10000)

