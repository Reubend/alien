# [Alien pure view (python) | 65 fns, 3 structs | 47 effectful]
# effects: spawn=2
from __future__ import annotations
from dataclasses import dataclass
from collections.abc import Sequence
def al_vec_sub(v, lo, hi):
    if not isinstance(v, list): raise TypeError("vec-sub: expected vector")
    if type(lo) is not int or type(hi) is not int: raise TypeError("vec-sub: expected integer bounds")
    if lo < 0 or hi < lo or hi > len(v): raise IndexError("Index out of bounds")
    return v[lo:hi]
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
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error
def al_map_fold(fn, init, m):  # unordered fold calling fn(acc, k, v) for each entry
    if not callable(fn): raise TypeError("map-fold: expected function")
    if not isinstance(m, dict): raise TypeError("map-fold: expected map")
    acc = init
    for k, v in m.items(): acc = fn(acc, k, v)
    return acc
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# module acr_ets_i64

# export: etsi64table, etsi64cmd, etsi64reply, ets-i64-new, ets-i64-new-cap, ets-i64-put, ets-i64-put-ttl, ets-i64-get, ets-i64-has, ets-i64-del, ets-i64-ttl, ets-i64-incr, ets-i64-put-many, ets-i64-get-many, ets-i64-size, ets-i64-expire-now, ets-i64-delete-table, i64-self-check-stale

import acr_ref as ref

import acr_ets_core as core

import acr_ets_wheel as wh

# Non-inlinable hook stub rewritten by acr-pass to (call.rt (sym rt_acr_pid_alive) p).
# local
# !caps: !actors
def acr_ets_i64____acr_rt_pid_alive[M](p: Pid[M]) -> bool:
    _s = self()
    if al_eq(p, _s):
        return True
    else:
        return pidp(p)

# Allocate a process-wide unique correlation reference (falling back to clock only on stock runtime).
# local
# !caps: (!io !actors)
def acr_ets_i64__i64_fresh_ref() -> int:
    r = ref.acr_make_ref()
    if (r is None):
        return sys_time_ns()
    else:
        return r

# Build a 32-key HAMT map whose traversal order exposes the runtime's getrandom HashDoS seed.
# local
# !unique: m: (!map i64 i64)
def acr_ets_i64__i64_seed_map(i: int, m: dict[int, int]) -> dict[int, int]:
    if (i >= 32):
        return m
    else:
        return acr_ets_i64__i64_seed_map(al_wrap((i + 1)), map_put(m, i, i))

# Derive an unpredictable non-zero 60-bit per-table HashDoS seed using only !io !actors.
# local
# !caps: (!io !actors)
def acr_ets_i64__i64_fresh_seed() -> int:
    perm = al_map_fold((lambda acc, k, _v: (al_wrap((al_wrap((acc * 1105712113983612345)) + al_wrap((k + 31)))) & 1152921504606846975)), 17, acr_ets_i64__i64_seed_map(0, {}))
    d = sha256((bytes_u64(perm) + bytes_u64(sys_time_ns()) + bytes_u64(acr_ets_i64__i64_fresh_ref())))
    s = ((bytes_u56_at(d, 0) | al_wrap(((al_at(d, 7) & 15) << 56))) & 1152921504606846975)
    if al_num_eq(s, 0):
        return 712545724962285505
    else:
        return s

# Reply messages sent from a packed i64 ETS shard actor back to the calling actor.
@dataclass(frozen=True)
class AcrEtsI64__EtsI64ReplyOk:
    ref: int

@dataclass(frozen=True)
class AcrEtsI64__EtsI64ReplyVal:
    ref: int
    val: int | None

@dataclass(frozen=True)
class AcrEtsI64__EtsI64ReplyBool:
    ref: int
    flag: bool

@dataclass(frozen=True)
class AcrEtsI64__EtsI64ReplyInt:
    ref: int
    num: int

@dataclass(frozen=True)
class AcrEtsI64__EtsI64ReplyMany:
    ref: int
    ks: list[int]
    vs: list[int]

@dataclass(frozen=True)
class AcrEtsI64__EtsI64ReplyErr:
    ref: int
    reason: str

AcrEtsI64__EtsI64Reply = AcrEtsI64__EtsI64ReplyOk | AcrEtsI64__EtsI64ReplyVal | AcrEtsI64__EtsI64ReplyBool | AcrEtsI64__EtsI64ReplyInt | AcrEtsI64__EtsI64ReplyMany | AcrEtsI64__EtsI64ReplyErr

# Command messages accepted by each packed i64 ETS shard actor.
@dataclass(frozen=True)
class AcrEtsI64__EtsI64CmdPut:
    key: int
    val: int
    reply_to: Pid[AcrEtsI64__EtsI64Reply]
    ref: int
    deadline: int

@dataclass(frozen=True)
class AcrEtsI64__EtsI64CmdPutTtl:
    key: int
    val: int
    ttl_ms: int
    reply_to: Pid[AcrEtsI64__EtsI64Reply]
    ref: int
    deadline: int

@dataclass(frozen=True)
class AcrEtsI64__EtsI64CmdGet:
    key: int
    reply_to: Pid[AcrEtsI64__EtsI64Reply]
    ref: int
    deadline: int

@dataclass(frozen=True)
class AcrEtsI64__EtsI64CmdHas:
    key: int
    reply_to: Pid[AcrEtsI64__EtsI64Reply]
    ref: int
    deadline: int

@dataclass(frozen=True)
class AcrEtsI64__EtsI64CmdDel:
    key: int
    reply_to: Pid[AcrEtsI64__EtsI64Reply]
    ref: int
    deadline: int

@dataclass(frozen=True)
class AcrEtsI64__EtsI64CmdTtl:
    key: int
    reply_to: Pid[AcrEtsI64__EtsI64Reply]
    ref: int
    deadline: int

@dataclass(frozen=True)
class AcrEtsI64__EtsI64CmdIncr:
    key: int
    delta: int
    reply_to: Pid[AcrEtsI64__EtsI64Reply]
    ref: int
    deadline: int

@dataclass(frozen=True)
class AcrEtsI64__EtsI64CmdSize:
    reply_to: Pid[AcrEtsI64__EtsI64Reply]
    ref: int
    deadline: int

@dataclass(frozen=True)
class AcrEtsI64__EtsI64CmdExpireNow:
    reply_to: Pid[AcrEtsI64__EtsI64Reply]
    ref: int
    deadline: int

@dataclass(frozen=True)
class AcrEtsI64__EtsI64CmdPutMany:
    ks: list[int]
    vs: list[int]
    reply_to: Pid[AcrEtsI64__EtsI64Reply]
    ref: int
    deadline: int

@dataclass(frozen=True)
class AcrEtsI64__EtsI64CmdGetMany:
    ks: list[int]
    reply_to: Pid[AcrEtsI64__EtsI64Reply]
    ref: int
    deadline: int

@dataclass(frozen=True)
class AcrEtsI64__EtsI64CmdStop:
    pass

AcrEtsI64__EtsI64Cmd = AcrEtsI64__EtsI64CmdPut | AcrEtsI64__EtsI64CmdPutTtl | AcrEtsI64__EtsI64CmdGet | AcrEtsI64__EtsI64CmdHas | AcrEtsI64__EtsI64CmdDel | AcrEtsI64__EtsI64CmdTtl | AcrEtsI64__EtsI64CmdIncr | AcrEtsI64__EtsI64CmdSize | AcrEtsI64__EtsI64CmdExpireNow | AcrEtsI64__EtsI64CmdPutMany | AcrEtsI64__EtsI64CmdGetMany | AcrEtsI64__EtsI64CmdStop

# Sharded packed i64->i64 ETS table handle with O(1) flat shard vector and per-table HashDoS seed.
@dataclass(frozen=True)
class AcrEtsI64__EtsI64Table:
    shards: list[Pid[AcrEtsI64__EtsI64Cmd]]
    n_shards: int
    seed: int

# Milliseconds a request may wait in a shard queue before it is dropped unapplied.
# local
def acr_ets_i64__i64_timeout_ms() -> int:
    return 10000

# Absolute deadline for a new request in nanoseconds.
# local
# !caps: !io
def acr_ets_i64__i64_deadline() -> int:
    return al_wrap((sys_time_ns() + al_wrap((acr_ets_i64__i64_timeout_ms() * 1000000))))

# Caller wait: request deadline plus a 2 s grace period for replies sent just before expiry.
# local
def acr_ets_i64__i64_wait_ms() -> int:
    return al_wrap((acr_ets_i64__i64_timeout_ms() + 2000))

# Remaining wait in milliseconds against deadline plus the 2 s reply grace period.
# local
# !caps: !io
def acr_ets_i64__i64_batch_wait(deadline: int) -> int:
    left = al_wrap((al_wrap((deadline + 2000000000)) - sys_time_ns()))
    if (left <= 0):
        return 0
    else:
        return al_wrap((al_wrap((left // 1000000)) + 1))

# True when a request deadline has passed (no cached clock).
# local
# !caps: !io
def acr_ets_i64__i64_expired_p(deadline: int) -> bool:
    return (al_bool((deadline > 0)) and al_bool((sys_time_ns() > deadline)))

# Check request deadline reusing cached now-ns (> 0) when already fetched for TTL advancement.
# local
# !caps: !io
def acr_ets_i64__i64_expired_with_p(deadline: int, now_ns: int) -> bool:
    if (deadline <= 0):
        return None
    else:
        t_ns = (now_ns if (now_ns > 0) else sys_time_ns())
        return al_bool((t_ns > deadline))

# Overflow-safe absolute expiration tick (now-ms + ttl-ms, clamped to ets-fx-max).
# local
def acr_ets_i64__i64_calc_exp(now_ms: int, ttl_ms: int) -> int:
    mx = core.ets_fx_max()
    if (ttl_ms > al_wrap((mx - now_ms))):
        return mx
    else:
        return al_wrap((now_ms + ttl_ms))

# Count how many keys in ks are currently present in tab.
# local
def acr_ets_i64__i64_count_hits(tab: Sequence[int], ks: list[int], i: int, n: int, acc: int) -> int:
    if (i >= n):
        return acc
    else:
        return acr_ets_i64__i64_count_hits(tab, ks, al_wrap((i + 1)), n, (al_wrap((acc + 1)) if al_truthy(core.i64t_has(tab, al_vec_ref(ks, i))) else acc))

# Fill found-keys vector from present keys in ks.
# local
# !unique: dst: !i64-vec
def acr_ets_i64__i64_fill_fkeys(tab: Sequence[int], ks: list[int], i: int, n: int, dst: list[int], j: int) -> list[int]:
    if (i >= n):
        return dst
    else:
        k = al_vec_ref(ks, i)
        if al_truthy(core.i64t_has(tab, k)):
            return acr_ets_i64__i64_fill_fkeys(tab, ks, al_wrap((i + 1)), n, i64_vec_set(dst, j, k), al_wrap((j + 1)))
        else:
            return acr_ets_i64__i64_fill_fkeys(tab, ks, al_wrap((i + 1)), n, dst, j)

# Fill found-vals vector matching found-keys.
# local
# !unique: dst: !i64-vec
def acr_ets_i64__i64_fill_fvals(tab: Sequence[int], fks: list[int], i: int, n: int, dst: list[int]) -> list[int]:
    if (i >= n):
        return dst
    else:
        v = core.i64t_get(tab, al_vec_ref(fks, i))
        return acr_ets_i64__i64_fill_fvals(tab, fks, al_wrap((i + 1)), n, i64_vec_set(dst, i, (0 if (v is None) else v)))

# True iff inserting key into tab can succeed without exceeding the 8,388,608-slot shard cap.
# local
def acr_ets_i64__i64_can_insert_p(tab: Sequence[int], key: int) -> bool:
    return (
        True
        if al_num_eq(key, 0)
        else (
            True
            if (not al_truthy(core.i64t_needs_grow_p(tab)))
            else (True if (core.i64t_find_slot(tab, key) >= 0) else core.i64t_can_grow_p(tab))
        )
    )

# Apply packed i64-vec batch in fast non-TTL mode with capacity check per entry.
# local
# !caps: (!io !actors)
# !unique: tab: !i64-vec
def acr_ets_i64__i64_fast_put_many(tab: list[int], ks: list[int], vs: list[int], i: int, n: int, from_: Pid[AcrEtsI64__EtsI64Reply], ref: int) -> str:
    if (i >= n):
        send(from_, AcrEtsI64__EtsI64ReplyOk(ref))
        return acr_ets_i64__i64_shard_loop_fast(tab)
    else:
        k = al_vec_ref(ks, i)
        if (not al_truthy(acr_ets_i64__i64_can_insert_p(tab, k))):
            send(from_, AcrEtsI64__EtsI64ReplyErr(ref, sym("capacity")))
            return acr_ets_i64__i64_shard_loop_fast(tab)
        else:
            return acr_ets_i64__i64_fast_put_many(core.i64t_put(tab, k, al_vec_ref(vs, i)), ks, vs, al_wrap((i + 1)), n, from_, ref)

# Zero-TTL-overhead packed i64 shard TCO loop (1 register); promotes on first EtsI64CmdPutTtl.
# local
# !caps: (!io !actors)
# !unique: tab: !i64-vec
def acr_ets_i64__i64_shard_loop_fast(tab: list[int]) -> str:
    __xar_msg = recv()  # recv-match
    match __xar_msg:
        case AcrEtsI64__EtsI64CmdGet(key, from_, ref_2, dl):
            if al_truthy(acr_ets_i64__i64_expired_p(dl)):
                None
            else:
                send(from_, AcrEtsI64__EtsI64ReplyVal(ref_2, core.i64t_get(tab, key)))
            return acr_ets_i64__i64_shard_loop_fast(tab)
        case AcrEtsI64__EtsI64CmdPut(key, val, from_, ref_2, dl):
            if al_truthy(acr_ets_i64__i64_expired_p(dl)):
                return acr_ets_i64__i64_shard_loop_fast(tab)
            elif (not al_truthy(acr_ets_i64__i64_can_insert_p(tab, key))):
                send(from_, AcrEtsI64__EtsI64ReplyErr(ref_2, sym("capacity")))
                return acr_ets_i64__i64_shard_loop_fast(tab)
            else:
                send(from_, AcrEtsI64__EtsI64ReplyOk(ref_2))
                return acr_ets_i64__i64_shard_loop_fast(core.i64t_put(tab, key, val))
        case AcrEtsI64__EtsI64CmdHas(key, from_, ref_2, dl):
            if al_truthy(acr_ets_i64__i64_expired_p(dl)):
                None
            else:
                send(from_, AcrEtsI64__EtsI64ReplyBool(ref_2, core.i64t_has(tab, key)))
            return acr_ets_i64__i64_shard_loop_fast(tab)
        case AcrEtsI64__EtsI64CmdDel(key, from_, ref_2, dl):
            if al_truthy(acr_ets_i64__i64_expired_p(dl)):
                return acr_ets_i64__i64_shard_loop_fast(tab)
            else:
                send(from_, AcrEtsI64__EtsI64ReplyOk(ref_2))
                return acr_ets_i64__i64_shard_loop_fast(core.i64t_del(tab, key))
        case AcrEtsI64__EtsI64CmdIncr(key, delta, from_, ref_2, dl):
            if al_truthy(acr_ets_i64__i64_expired_p(dl)):
                return acr_ets_i64__i64_shard_loop_fast(tab)
            else:
                cur_opt = core.i64t_get(tab, key)
                nxt = core.ets_i64_checked_add((0 if (cur_opt is None) else cur_opt), delta)
                if (nxt is None):
                    send(from_, AcrEtsI64__EtsI64ReplyErr(ref_2, sym("overflow")))
                    return acr_ets_i64__i64_shard_loop_fast(tab)
                elif ((cur_opt is None) and (not al_truthy(acr_ets_i64__i64_can_insert_p(tab, key)))):
                    send(from_, AcrEtsI64__EtsI64ReplyErr(ref_2, sym("capacity")))
                    return acr_ets_i64__i64_shard_loop_fast(tab)
                else:
                    send(from_, AcrEtsI64__EtsI64ReplyInt(ref_2, nxt))
                    return acr_ets_i64__i64_shard_loop_fast(core.i64t_put(tab, key, nxt))
        case AcrEtsI64__EtsI64CmdPutMany(ks, vs, from_, ref_2, dl):
            if al_truthy(acr_ets_i64__i64_expired_p(dl)):
                return acr_ets_i64__i64_shard_loop_fast(tab)
            else:
                return acr_ets_i64__i64_fast_put_many(tab, ks, vs, 0, al_len(ks), from_, ref_2)
        case AcrEtsI64__EtsI64CmdGetMany(ks, from_, ref_2, dl):
            if al_truthy(acr_ets_i64__i64_expired_p(dl)):
                None
            else:
                kn = al_len(ks)
                hits = acr_ets_i64__i64_count_hits(tab, ks, 0, kn, 0)
                fks = acr_ets_i64__i64_fill_fkeys(tab, ks, 0, kn, ([0] * hits), 0)
                fvs = acr_ets_i64__i64_fill_fvals(tab, fks, 0, hits, ([0] * hits))
                send(from_, AcrEtsI64__EtsI64ReplyMany(ref_2, fks, fvs))
            return acr_ets_i64__i64_shard_loop_fast(tab)
        case AcrEtsI64__EtsI64CmdSize(from_, ref_2, dl):
            if al_truthy(acr_ets_i64__i64_expired_p(dl)):
                None
            else:
                send(from_, AcrEtsI64__EtsI64ReplyInt(ref_2, core.i64t_size(tab)))
            return acr_ets_i64__i64_shard_loop_fast(tab)
        case AcrEtsI64__EtsI64CmdTtl(key, from_, ref_2, dl):
            if al_truthy(acr_ets_i64__i64_expired_p(dl)):
                None
            else:
                send(from_, AcrEtsI64__EtsI64ReplyInt(ref_2, (-1 if al_truthy(core.i64t_has(tab, key)) else -2)))
            return acr_ets_i64__i64_shard_loop_fast(tab)
        case AcrEtsI64__EtsI64CmdExpireNow(from_, ref_2, dl):
            if al_truthy(acr_ets_i64__i64_expired_p(dl)):
                None
            else:
                send(from_, AcrEtsI64__EtsI64ReplyInt(ref_2, 0))
            return acr_ets_i64__i64_shard_loop_fast(tab)
        case AcrEtsI64__EtsI64CmdPutTtl(key, val, ttl_ms, from_, ref_2, dl):
            if al_truthy(acr_ets_i64__i64_expired_p(dl)):
                return acr_ets_i64__i64_shard_loop_fast(tab)
            elif (ttl_ms <= 0):
                send(from_, AcrEtsI64__EtsI64ReplyOk(ref_2))
                return acr_ets_i64__i64_shard_loop_fast(core.i64t_del(tab, key))
            else:
                nms = al_wrap((sys_time_ns() // 1000000))
                tcap = core.i64t_cap(tab)
                return acr_ets_i64__i64_ttl_put(tab, ([-1] * tcap), wh.wheel_new(nms, 16), key, val, True, acr_ets_i64__i64_calc_exp(nms, ttl_ms), from_, ref_2)
        case AcrEtsI64__EtsI64CmdStop():
            return sym("stopped")
        case _:
            return acr_ets_i64__i64_shard_loop_fast(tab)

# Shrink i64 TTL-mode shard if load fell to <= 12.5%, remapping tnodes and wheel back-pointers.
# local
# !caps: (!io !actors)
# !unique: tab: !i64-vec, tn: !i32-vec, w: !i64-vec
def acr_ets_i64__i64_ttl_maybe_shrink(tab: list[int], tn: list[int], w: list[int]) -> str:
    if al_truthy(core.i64t_should_shrink_p(tab)):
        ocap = core.i64t_cap(tab)
        ncap = core.i64t_shrink_target(tab)
        ntab: list[int] = core.i64t_resize_copy(tab, ncap)  # !unique
        ntn: list[int] = core.i64t_remap_tnodes(tab, ntab, tn, ([-1] * ncap), 0, ocap)  # !unique
        nw: list[int] = core.i64t_remap_wheel(tab, ntab, tn, w, 0, ocap)  # !unique
        return acr_ets_i64__i64_shard_loop_ttl(ntab, ntn, nw)
    else:
        return acr_ets_i64__i64_shard_loop_ttl(tab, tn, w)

# Drain all due entries from wheel W-EXP-HEAD in an i64 TTL shard, shrink if needed, then dispatch cmd.
# local
# !caps: (!io !actors)
# !unique: tab: !i64-vec, tn: !i32-vec, w: !i64-vec
def acr_ets_i64__i64_ttl_drain(tab: list[int], tn: list[int], w: list[int], cmd: AcrEtsI64__EtsI64Cmd, now_ns: int, now_ms: int, evicted: int) -> str:
    if (wh.wheel_exp_head(w) < 0):
        if al_truthy(core.i64t_should_shrink_p(tab)):
            ocap = core.i64t_cap(tab)
            ncap = core.i64t_shrink_target(tab)
            ntab: list[int] = core.i64t_resize_copy(tab, ncap)  # !unique
            ntn: list[int] = core.i64t_remap_tnodes(tab, ntab, tn, ([-1] * ncap), 0, ocap)  # !unique
            nw: list[int] = core.i64t_remap_wheel(tab, ntab, tn, w, 0, ocap)  # !unique
            return acr_ets_i64__i64_ttl_dispatch(ntab, ntn, nw, cmd, now_ns, now_ms, evicted)
        else:
            return acr_ets_i64__i64_ttl_dispatch(tab, tn, w, cmd, now_ns, now_ms, evicted)
    else:
        w1: list[int] = wh.wheel_pop_expired(w)  # !unique
        hole = wh.wheel_ret0(w1)
        if al_num_eq(hole, -2):
            return acr_ets_i64__i64_ttl_drain(core.i64t_del_zero(tab), tn, w1, cmd, now_ns, now_ms, al_wrap((evicted + 1)))
        elif ((hole < 0) or (hole >= core.i64t_cap(tab))):
            return acr_ets_i64__i64_ttl_drain(tab, tn, w1, cmd, now_ns, now_ms, evicted)
        else:
            tn0: list[int] = i32_vec_set(tn, hole, -1)  # !unique
            w2: list[int] = core.i64t_shift_wheel(tab, tn0, w1, hole)  # !unique
            tn1: list[int] = core.i64t_shift_tnodes(tab, tn0, hole)  # !unique
            tab1: list[int] = core.i64t_del_slot(tab, hole)  # !unique
            return acr_ets_i64__i64_ttl_drain(tab1, tn1, w2, cmd, now_ns, now_ms, al_wrap((evicted + 1)))

# Complete an i64 TTL-mode put after any needed growth, reply Ok, and loop.
# local
# !caps: (!io !actors)
# !unique: tab: !i64-vec, tn: !i32-vec, w: !i64-vec
def acr_ets_i64__i64_ttl_put_finish(tab: list[int], tn: list[int], w: list[int], key: int, val: int, with_ttl: bool, exp_ms: int, from_: Pid[AcrEtsI64__EtsI64Reply], ref: int) -> str:
    tab1: list[int] = core.i64t_put_no_grow(tab, key, val)  # !unique
    slot = core.i64t_ret0(tab1)
    send(from_, AcrEtsI64__EtsI64ReplyOk(ref))
    if al_num_eq(slot, -2):
        old_nid = core.i64t_nid0(tab1)
        if al_truthy(with_ttl):
            w1: list[int] = wh.wheel_schedule(w, old_nid, -2, exp_ms)  # !unique
            tab2: list[int] = core.i64t_set_nid0(tab1, wh.wheel_ret0(w1))  # !unique
            return acr_ets_i64__i64_shard_loop_ttl(tab2, tn, w1)
        elif (old_nid >= 0):
            w1: list[int] = wh.wheel_cancel(w, old_nid)  # !unique
            tab2: list[int] = core.i64t_set_nid0(tab1, -1)  # !unique
            return acr_ets_i64__i64_shard_loop_ttl(tab2, tn, w1)
        else:
            return acr_ets_i64__i64_shard_loop_ttl(tab1, tn, w)
    elif al_truthy(with_ttl):
        old_nid = al_vec_ref(tn, slot)
        w1: list[int] = wh.wheel_schedule(w, old_nid, slot, exp_ms)  # !unique
        tn1: list[int] = i32_vec_set(tn, slot, wh.wheel_ret0(w1))  # !unique
        return acr_ets_i64__i64_shard_loop_ttl(tab1, tn1, w1)
    elif (al_vec_ref(tn, slot) >= 0):
        old_nid = al_vec_ref(tn, slot)
        w1: list[int] = wh.wheel_cancel(w, old_nid)  # !unique
        tn1: list[int] = i32_vec_set(tn, slot, -1)  # !unique
        return acr_ets_i64__i64_shard_loop_ttl(tab1, tn1, w1)
    else:
        return acr_ets_i64__i64_shard_loop_ttl(tab1, tn, w)

# Put or put-ttl in i64 TTL mode with atomic capacity pre-check, 2x growth, and wheel/tnodes remap.
# local
# !caps: (!io !actors)
# !unique: tab: !i64-vec, tn: !i32-vec, w: !i64-vec
def acr_ets_i64__i64_ttl_put(tab: list[int], tn: list[int], w: list[int], key: int, val: int, with_ttl: bool, exp_ms: int, from_: Pid[AcrEtsI64__EtsI64Reply], ref: int) -> str:
    hit = core.i64t_find_slot(tab, key)
    has_nid = (al_bool((core.i64t_nid0(tab) >= 0)) if al_num_eq(hit, -2) else (al_bool((al_vec_ref(tn, hit) >= 0)) if (hit >= 0) else None))
    needs_grow = (
        (al_bool(al_num_eq(hit, -1)) if al_truthy(core.i64t_needs_grow_p(tab)) else None)
        if (not al_num_eq(key, 0))
        else None
    )
    if ((al_truthy(with_ttl) and (not al_truthy(has_nid)) and (not al_truthy(wh.wheel_can_alloc_p(w)))) or
        (al_truthy(needs_grow) and (not al_truthy(core.i64t_can_grow_p(tab))))):
        send(from_, AcrEtsI64__EtsI64ReplyErr(ref, sym("capacity")))
        return acr_ets_i64__i64_shard_loop_ttl(tab, tn, w)
    elif al_truthy(needs_grow):
        ocap = core.i64t_cap(tab)
        ntab: list[int] = core.i64t_grow_copy(tab)  # !unique
        ncap = core.i64t_cap(ntab)
        ntn: list[int] = core.i64t_remap_tnodes(tab, ntab, tn, ([-1] * ncap), 0, ocap)  # !unique
        nw: list[int] = core.i64t_remap_wheel(tab, ntab, tn, w, 0, ocap)  # !unique
        return acr_ets_i64__i64_ttl_put_finish(ntab, ntn, nw, key, val, with_ttl, exp_ms, from_, ref)
    else:
        return acr_ets_i64__i64_ttl_put_finish(tab, tn, w, key, val, with_ttl, exp_ms, from_, ref)

# Delete i64 key in TTL mode via backward-shift, cancelling any active TTL and shrinking if sparse.
# local
# !caps: (!io !actors)
# !unique: tab: !i64-vec, tn: !i32-vec, w: !i64-vec
def acr_ets_i64__i64_ttl_del(tab: list[int], tn: list[int], w: list[int], key: int, from_: Pid[AcrEtsI64__EtsI64Reply], ref: int) -> str:
    slot = core.i64t_find_slot(tab, key)
    send(from_, AcrEtsI64__EtsI64ReplyOk(ref))
    if al_num_eq(slot, -1):
        return acr_ets_i64__i64_shard_loop_ttl(tab, tn, w)
    elif al_num_eq(slot, -2):
        old_nid = core.i64t_nid0(tab)
        if (old_nid >= 0):
            return acr_ets_i64__i64_ttl_maybe_shrink(core.i64t_del_zero(tab), tn, wh.wheel_cancel(w, old_nid))
        else:
            return acr_ets_i64__i64_ttl_maybe_shrink(core.i64t_del_zero(tab), tn, w)
    else:
        old_nid = al_vec_ref(tn, slot)
        w1: list[int] = (wh.wheel_cancel(w, old_nid) if (old_nid >= 0) else w)  # !unique
        tn0: list[int] = i32_vec_set(tn, slot, -1)  # !unique
        w2: list[int] = core.i64t_shift_wheel(tab, tn0, w1, slot)  # !unique
        tn1: list[int] = core.i64t_shift_tnodes(tab, tn0, slot)  # !unique
        tab1: list[int] = core.i64t_del_slot(tab, slot)  # !unique
        return acr_ets_i64__i64_ttl_maybe_shrink(tab1, tn1, w2)

# Atomically increment i64 counter in TTL mode with capacity pre-check, preserving any existing TTL.
# local
# !caps: (!io !actors)
# !unique: tab: !i64-vec, tn: !i32-vec, w: !i64-vec
def acr_ets_i64__i64_ttl_incr(tab: list[int], tn: list[int], w: list[int], key: int, delta: int, from_: Pid[AcrEtsI64__EtsI64Reply], ref: int) -> str:
    cur_opt = core.i64t_get(tab, key)
    nxt = core.ets_i64_checked_add((0 if (cur_opt is None) else cur_opt), delta)
    needs_grow = (
        (core.i64t_needs_grow_p(tab) if (not al_num_eq(key, 0)) else None)
        if (cur_opt is None)
        else None
    )
    if (nxt is None):
        send(from_, AcrEtsI64__EtsI64ReplyErr(ref, sym("overflow")))
        return acr_ets_i64__i64_shard_loop_ttl(tab, tn, w)
    elif (al_truthy(needs_grow) and (not al_truthy(core.i64t_can_grow_p(tab)))):
        send(from_, AcrEtsI64__EtsI64ReplyErr(ref, sym("capacity")))
        return acr_ets_i64__i64_shard_loop_ttl(tab, tn, w)
    elif al_truthy(needs_grow):
        send(from_, AcrEtsI64__EtsI64ReplyInt(ref, nxt))
        ocap = core.i64t_cap(tab)
        ntab: list[int] = core.i64t_grow_copy(tab)  # !unique
        ncap = core.i64t_cap(ntab)
        ntn: list[int] = core.i64t_remap_tnodes(tab, ntab, tn, ([-1] * ncap), 0, ocap)  # !unique
        nw: list[int] = core.i64t_remap_wheel(tab, ntab, tn, w, 0, ocap)  # !unique
        return acr_ets_i64__i64_shard_loop_ttl(core.i64t_put_no_grow(ntab, key, nxt), ntn, nw)
    else:
        send(from_, AcrEtsI64__EtsI64ReplyInt(ref, nxt))
        return acr_ets_i64__i64_shard_loop_ttl(core.i64t_put_no_grow(tab, key, nxt), tn, w)

# Apply packed i64-vec batch in TTL mode (cancelling overwritten TTLs), then reply Ok.
# local
# !caps: (!io !actors)
# !unique: tab: !i64-vec, tn: !i32-vec, w: !i64-vec
def acr_ets_i64__i64_ttl_put_many(tab: list[int], tn: list[int], w: list[int], ks: list[int], vs: list[int], i: int, n: int, from_: Pid[AcrEtsI64__EtsI64Reply], ref: int) -> str:
    if (i >= n):
        send(from_, AcrEtsI64__EtsI64ReplyOk(ref))
        return acr_ets_i64__i64_shard_loop_ttl(tab, tn, w)
    else:
        k = al_vec_ref(ks, i)
        v = al_vec_ref(vs, i)
        if ((not al_num_eq(k, 0)) and
            al_truthy(core.i64t_needs_grow_p(tab)) and
            (core.i64t_find_slot(tab, k) < 0)):
            if (not al_truthy(core.i64t_can_grow_p(tab))):
                send(from_, AcrEtsI64__EtsI64ReplyErr(ref, sym("capacity")))
                return acr_ets_i64__i64_shard_loop_ttl(tab, tn, w)
            else:
                ocap = core.i64t_cap(tab)
                ntab: list[int] = core.i64t_grow_copy(tab)  # !unique
                ncap = core.i64t_cap(ntab)
                ntn: list[int] = core.i64t_remap_tnodes(tab, ntab, tn, ([-1] * ncap), 0, ocap)  # !unique
                nw: list[int] = core.i64t_remap_wheel(tab, ntab, tn, w, 0, ocap)  # !unique
                return acr_ets_i64__i64_ttl_put_many(ntab, ntn, nw, ks, vs, i, n, from_, ref)
        else:
            tab1: list[int] = core.i64t_put_no_grow(tab, k, v)  # !unique
            slot = core.i64t_ret0(tab1)
            if (al_num_eq(slot, -2) and (core.i64t_nid0(tab1) >= 0)):
                nid = core.i64t_nid0(tab1)
                w1: list[int] = wh.wheel_cancel(w, nid)  # !unique
                tab2: list[int] = core.i64t_set_nid0(tab1, -1)  # !unique
                return acr_ets_i64__i64_ttl_put_many(tab2, tn, w1, ks, vs, al_wrap((i + 1)), n, from_, ref)
            elif ((slot >= 0) and (al_vec_ref(tn, slot) >= 0)):
                nid = al_vec_ref(tn, slot)
                w1: list[int] = wh.wheel_cancel(w, nid)  # !unique
                tn1: list[int] = i32_vec_set(tn, slot, -1)  # !unique
                return acr_ets_i64__i64_ttl_put_many(tab1, tn1, w1, ks, vs, al_wrap((i + 1)), n, from_, ref)
            else:
                return acr_ets_i64__i64_ttl_put_many(tab1, tn, w, ks, vs, al_wrap((i + 1)), n, from_, ref)

# Compute remaining TTL in ms for an i64 key in TTL mode (>0 expiring, -1 persistent, -2 absent).
# local
def acr_ets_i64__i64_ttl_of(tab: Sequence[int], tn: Sequence[int], w: Sequence[int], key: int, now_ms: int) -> int:
    slot = core.i64t_find_slot(tab, key)
    if al_num_eq(slot, -1):
        return -2
    else:
        nid = (core.i64t_nid0(tab) if al_num_eq(slot, -2) else al_vec_ref(tn, slot))
        if (nid < 0):
            return -1
        else:
            rem = al_wrap((wh.wheel_node_exp(w, nid) - now_ms))
            if (rem > 0):
                return rem
            else:
                return 1

# Dispatch one validated packed i64 shard command in TTL mode after due expirations have drained.
# local
# !caps: (!io !actors)
# !unique: tab: !i64-vec, tn: !i32-vec, w: !i64-vec
def acr_ets_i64__i64_ttl_dispatch(tab: list[int], tn: list[int], w: list[int], cmd: AcrEtsI64__EtsI64Cmd, now_ns: int, now_ms: int, evicted: int) -> str:
    match cmd:
        case AcrEtsI64__EtsI64CmdPut(key, val, from_, ref_2, dl):
            if al_truthy(acr_ets_i64__i64_expired_with_p(dl, now_ns)):
                return acr_ets_i64__i64_shard_loop_ttl(tab, tn, w)
            else:
                return acr_ets_i64__i64_ttl_put(tab, tn, w, key, val, None, 0, from_, ref_2)
        case AcrEtsI64__EtsI64CmdPutTtl(key, val, ttl_ms, from_, ref_2, dl):
            if al_truthy(acr_ets_i64__i64_expired_with_p(dl, now_ns)):
                return acr_ets_i64__i64_shard_loop_ttl(tab, tn, w)
            elif (ttl_ms <= 0):
                return acr_ets_i64__i64_ttl_del(tab, tn, w, key, from_, ref_2)
            else:
                nms = (now_ms if (now_ns > 0) else al_wrap((sys_time_ns() // 1000000)))
                w1: list[int] = wh.wheel_advance(w, nms)  # !unique
                wcur = wh.wheel_cur(w1)
                eff_ms = (wcur if (nms < wcur) else nms)
                return acr_ets_i64__i64_ttl_put(tab, tn, w1, key, val, True, acr_ets_i64__i64_calc_exp(eff_ms, ttl_ms), from_, ref_2)
        case AcrEtsI64__EtsI64CmdGet(key, from_, ref_2, dl):
            if al_truthy(acr_ets_i64__i64_expired_with_p(dl, now_ns)):
                None
            else:
                send(from_, AcrEtsI64__EtsI64ReplyVal(ref_2, core.i64t_get(tab, key)))
            return acr_ets_i64__i64_shard_loop_ttl(tab, tn, w)
        case AcrEtsI64__EtsI64CmdHas(key, from_, ref_2, dl):
            if al_truthy(acr_ets_i64__i64_expired_with_p(dl, now_ns)):
                None
            else:
                send(from_, AcrEtsI64__EtsI64ReplyBool(ref_2, core.i64t_has(tab, key)))
            return acr_ets_i64__i64_shard_loop_ttl(tab, tn, w)
        case AcrEtsI64__EtsI64CmdDel(key, from_, ref_2, dl):
            if al_truthy(acr_ets_i64__i64_expired_with_p(dl, now_ns)):
                return acr_ets_i64__i64_shard_loop_ttl(tab, tn, w)
            else:
                return acr_ets_i64__i64_ttl_del(tab, tn, w, key, from_, ref_2)
        case AcrEtsI64__EtsI64CmdTtl(key, from_, ref_2, dl):
            if al_truthy(acr_ets_i64__i64_expired_with_p(dl, now_ns)):
                None
            else:
                nms = (now_ms if (now_ns > 0) else al_wrap((sys_time_ns() // 1000000)))
                send(from_, AcrEtsI64__EtsI64ReplyInt(ref_2, acr_ets_i64__i64_ttl_of(tab, tn, w, key, nms)))
            return acr_ets_i64__i64_shard_loop_ttl(tab, tn, w)
        case AcrEtsI64__EtsI64CmdIncr(key, delta, from_, ref_2, dl):
            if al_truthy(acr_ets_i64__i64_expired_with_p(dl, now_ns)):
                return acr_ets_i64__i64_shard_loop_ttl(tab, tn, w)
            else:
                return acr_ets_i64__i64_ttl_incr(tab, tn, w, key, delta, from_, ref_2)
        case AcrEtsI64__EtsI64CmdSize(from_, ref_2, dl):
            if al_truthy(acr_ets_i64__i64_expired_with_p(dl, now_ns)):
                None
            else:
                send(from_, AcrEtsI64__EtsI64ReplyInt(ref_2, core.i64t_size(tab)))
            return acr_ets_i64__i64_shard_loop_ttl(tab, tn, w)
        case AcrEtsI64__EtsI64CmdExpireNow(from_, ref_2, dl):
            if al_truthy(acr_ets_i64__i64_expired_with_p(dl, now_ns)):
                None
            else:
                send(from_, AcrEtsI64__EtsI64ReplyInt(ref_2, evicted))
            return acr_ets_i64__i64_shard_loop_ttl(tab, tn, w)
        case AcrEtsI64__EtsI64CmdPutMany(ks, vs, from_, ref_2, dl):
            if al_truthy(acr_ets_i64__i64_expired_with_p(dl, now_ns)):
                return acr_ets_i64__i64_shard_loop_ttl(tab, tn, w)
            else:
                return acr_ets_i64__i64_ttl_put_many(tab, tn, w, ks, vs, 0, al_len(ks), from_, ref_2)
        case AcrEtsI64__EtsI64CmdGetMany(ks, from_, ref_2, dl):
            if al_truthy(acr_ets_i64__i64_expired_with_p(dl, now_ns)):
                None
            else:
                kn = al_len(ks)
                hits = acr_ets_i64__i64_count_hits(tab, ks, 0, kn, 0)
                fks = acr_ets_i64__i64_fill_fkeys(tab, ks, 0, kn, ([0] * hits), 0)
                fvs = acr_ets_i64__i64_fill_fvals(tab, fks, 0, hits, ([0] * hits))
                send(from_, AcrEtsI64__EtsI64ReplyMany(ref_2, fks, fvs))
            return acr_ets_i64__i64_shard_loop_ttl(tab, tn, w)
        case _:
            return acr_ets_i64__i64_shard_loop_ttl(tab, tn, w)

# TTL-mode packed i64 shard TCO loop; advances the O(1) wheel whenever live TTLs exist.
# local
# !caps: (!io !actors)
# !unique: tab: !i64-vec, tn: !i32-vec, w: !i64-vec
def acr_ets_i64__i64_shard_loop_ttl(tab: list[int], tn: list[int], w: list[int]) -> str:
    __xar_msg = recv()  # recv-match
    match __xar_msg:
        case AcrEtsI64__EtsI64CmdStop():
            return sym("stopped")
        case cmd:
            if (wh.wheel_live(w) > 0):
                now_ns = sys_time_ns()
                now_ms = al_wrap((now_ns // 1000000))
                w1: list[int] = wh.wheel_advance(w, now_ms)  # !unique
                if (wh.wheel_exp_cnt(w1) > 0):
                    return acr_ets_i64__i64_ttl_drain(tab, tn, w1, cmd, now_ns, now_ms, 0)
                else:
                    return acr_ets_i64__i64_ttl_dispatch(tab, tn, w1, cmd, now_ns, now_ms, 0)
            else:
                return acr_ets_i64__i64_ttl_dispatch(tab, tn, w, cmd, 0, 0, 0)

# Spawn keyed packed i64 shard actors into a flat vector.
# local
# !caps: (!io !actors)
# !unique: sv: (!vec (pid etsi64cmd))
def acr_ets_i64__i64_spawn_shards(i: int, n: int, cap: int, sseed: int, sv: list[Pid[AcrEtsI64__EtsI64Cmd]]) -> list[Pid[AcrEtsI64__EtsI64Cmd]]:
    if (i >= n):
        return sv
    else:
        p: Pid[AcrEtsI64__EtsI64Cmd] = spawn((lambda : acr_ets_i64__i64_shard_loop_fast(core.i64t_new_seeded(cap, sseed))), None)
        return acr_ets_i64__i64_spawn_shards(al_wrap((i + 1)), n, cap, sseed, vec_set(sv, i, p))

# Create a keyed packed i64->i64 sharded ETS table with explicit initial per-shard slot capacity.
# !caps: (!io !actors)
def acr_ets_i64__ets_i64_new_cap(n_shards: int, init_shard_cap: int) -> AcrEtsI64__EtsI64Table:
    n = (1 if (n_shards < 1) else n_shards)
    cap = core.ets_pow2_cap(init_shard_cap, 8388608)
    seed = acr_ets_i64__i64_fresh_seed()
    sseed = core.splitmix61_seeded(seed, 712545724962285505)
    p0: Pid[AcrEtsI64__EtsI64Cmd] = spawn((lambda : acr_ets_i64__i64_shard_loop_fast(core.i64t_new_seeded(cap, sseed))), None)
    sv = acr_ets_i64__i64_spawn_shards(1, n, cap, sseed, ([p0] * n))
    return acr_ets_i64__make_etsi64table(sv, n, seed)

# Create a packed i64->i64 sharded ETS table with default 16 initial slots per shard.
# !caps: (!io !actors)
def acr_ets_i64__ets_i64_new(n_shards: int) -> AcrEtsI64__EtsI64Table:
    return acr_ets_i64__ets_i64_new_cap(n_shards, 16)

# Route an i64 key to its shard actor pid in O(1) via keyed SplitMix61 + Lemire fastrange.
# local
def acr_ets_i64__i64_shard_for(tbl: AcrEtsI64__EtsI64Table, key: int) -> Pid[AcrEtsI64__EtsI64Cmd]:
    return al_vec_ref(acr_ets_i64__etsi64table_shards(tbl), core.ets_shard_idx_i64_seeded(
        key,
        acr_ets_i64__etsi64table_n_shards(tbl),
        acr_ets_i64__etsi64table_seed(tbl)
    ))

# Clamp one liveness-probe receive slice against remaining deadline ms.
# local
def acr_ets_i64__i64_slice_ms(rem: int, slice: int) -> int:
    if (rem <= 0):
        return 0
    elif (rem < slice):
        return rem
    else:
        return slice

# Await EtsI64ReplyOk matching ref from sh, discarding stale replies and fast-failing if sh exits.
# local
# !caps: (!io !actors)
def acr_ets_i64__i64_await_ok(sh: Pid[AcrEtsI64__EtsI64Cmd], ref: int, dl: int, slice: int, wait_ms: int) -> bool:
    __xar_msg = recv_timeout(wait_ms)  # recv-match
    if __xar_msg is None:
        if (slice <= 0):
            return None
        else:
            rem = acr_ets_i64__i64_batch_wait(dl)
            if (rem <= 0):
                return None
            elif al_truthy(acr_ets_i64____acr_rt_pid_alive(sh)):
                ns = (al_wrap((slice * 2)) if (slice < 250) else 250)
                return acr_ets_i64__i64_await_ok(sh, ref, dl, ns, acr_ets_i64__i64_slice_ms(rem, ns))
            else:
                return acr_ets_i64__i64_await_ok(sh, ref, dl, 0, 0)
    else:
        __xar_m = __xar_msg[1]
        match __xar_m:
            case AcrEtsI64__EtsI64ReplyOk(r2):
                if al_num_eq(r2, ref):
                    return True
                else:
                    return acr_ets_i64__i64_await_ok(sh, ref, dl, slice, acr_ets_i64__i64_slice_ms(acr_ets_i64__i64_batch_wait(dl), slice))
            case AcrEtsI64__EtsI64ReplyVal(r2, _):
                if al_num_eq(r2, ref):
                    return None
                else:
                    return acr_ets_i64__i64_await_ok(sh, ref, dl, slice, acr_ets_i64__i64_slice_ms(acr_ets_i64__i64_batch_wait(dl), slice))
            case AcrEtsI64__EtsI64ReplyBool(r2, _):
                if al_num_eq(r2, ref):
                    return None
                else:
                    return acr_ets_i64__i64_await_ok(sh, ref, dl, slice, acr_ets_i64__i64_slice_ms(acr_ets_i64__i64_batch_wait(dl), slice))
            case AcrEtsI64__EtsI64ReplyInt(r2, _):
                if al_num_eq(r2, ref):
                    return None
                else:
                    return acr_ets_i64__i64_await_ok(sh, ref, dl, slice, acr_ets_i64__i64_slice_ms(acr_ets_i64__i64_batch_wait(dl), slice))
            case AcrEtsI64__EtsI64ReplyMany(r2, _, _):
                if al_num_eq(r2, ref):
                    return None
                else:
                    return acr_ets_i64__i64_await_ok(sh, ref, dl, slice, acr_ets_i64__i64_slice_ms(acr_ets_i64__i64_batch_wait(dl), slice))
            case AcrEtsI64__EtsI64ReplyErr(r2, _):
                if al_num_eq(r2, ref):
                    return None
                else:
                    return acr_ets_i64__i64_await_ok(sh, ref, dl, slice, acr_ets_i64__i64_slice_ms(acr_ets_i64__i64_batch_wait(dl), slice))

# Await EtsI64ReplyVal matching ref from sh, discarding stale replies and fast-failing if sh exits.
# local
# !caps: (!io !actors)
def acr_ets_i64__i64_await_val(sh: Pid[AcrEtsI64__EtsI64Cmd], ref: int, dl: int, slice: int, wait_ms: int) -> int | None:
    __xar_msg = recv_timeout(wait_ms)  # recv-match
    if __xar_msg is None:
        if (slice <= 0):
            return None
        else:
            rem = acr_ets_i64__i64_batch_wait(dl)
            if (rem <= 0):
                return None
            elif al_truthy(acr_ets_i64____acr_rt_pid_alive(sh)):
                ns = (al_wrap((slice * 2)) if (slice < 250) else 250)
                return acr_ets_i64__i64_await_val(sh, ref, dl, ns, acr_ets_i64__i64_slice_ms(rem, ns))
            else:
                return acr_ets_i64__i64_await_val(sh, ref, dl, 0, 0)
    else:
        __xar_m = __xar_msg[1]
        match __xar_m:
            case AcrEtsI64__EtsI64ReplyVal(r2, val):
                if al_num_eq(r2, ref):
                    return val
                else:
                    return acr_ets_i64__i64_await_val(sh, ref, dl, slice, acr_ets_i64__i64_slice_ms(acr_ets_i64__i64_batch_wait(dl), slice))
            case AcrEtsI64__EtsI64ReplyOk(r2):
                if al_num_eq(r2, ref):
                    return None
                else:
                    return acr_ets_i64__i64_await_val(sh, ref, dl, slice, acr_ets_i64__i64_slice_ms(acr_ets_i64__i64_batch_wait(dl), slice))
            case AcrEtsI64__EtsI64ReplyBool(r2, _):
                if al_num_eq(r2, ref):
                    return None
                else:
                    return acr_ets_i64__i64_await_val(sh, ref, dl, slice, acr_ets_i64__i64_slice_ms(acr_ets_i64__i64_batch_wait(dl), slice))
            case AcrEtsI64__EtsI64ReplyInt(r2, _):
                if al_num_eq(r2, ref):
                    return None
                else:
                    return acr_ets_i64__i64_await_val(sh, ref, dl, slice, acr_ets_i64__i64_slice_ms(acr_ets_i64__i64_batch_wait(dl), slice))
            case AcrEtsI64__EtsI64ReplyMany(r2, _, _):
                if al_num_eq(r2, ref):
                    return None
                else:
                    return acr_ets_i64__i64_await_val(sh, ref, dl, slice, acr_ets_i64__i64_slice_ms(acr_ets_i64__i64_batch_wait(dl), slice))
            case AcrEtsI64__EtsI64ReplyErr(r2, _):
                if al_num_eq(r2, ref):
                    return None
                else:
                    return acr_ets_i64__i64_await_val(sh, ref, dl, slice, acr_ets_i64__i64_slice_ms(acr_ets_i64__i64_batch_wait(dl), slice))

# Await EtsI64ReplyBool matching ref from sh, discarding stale replies and fast-failing if sh exits.
# local
# !caps: (!io !actors)
def acr_ets_i64__i64_await_bool(sh: Pid[AcrEtsI64__EtsI64Cmd], ref: int, dl: int, slice: int, wait_ms: int) -> bool:
    __xar_msg = recv_timeout(wait_ms)  # recv-match
    if __xar_msg is None:
        if (slice <= 0):
            return None
        else:
            rem = acr_ets_i64__i64_batch_wait(dl)
            if (rem <= 0):
                return None
            elif al_truthy(acr_ets_i64____acr_rt_pid_alive(sh)):
                ns = (al_wrap((slice * 2)) if (slice < 250) else 250)
                return acr_ets_i64__i64_await_bool(sh, ref, dl, ns, acr_ets_i64__i64_slice_ms(rem, ns))
            else:
                return acr_ets_i64__i64_await_bool(sh, ref, dl, 0, 0)
    else:
        __xar_m = __xar_msg[1]
        match __xar_m:
            case AcrEtsI64__EtsI64ReplyBool(r2, flag):
                if al_num_eq(r2, ref):
                    return flag
                else:
                    return acr_ets_i64__i64_await_bool(sh, ref, dl, slice, acr_ets_i64__i64_slice_ms(acr_ets_i64__i64_batch_wait(dl), slice))
            case AcrEtsI64__EtsI64ReplyOk(r2):
                if al_num_eq(r2, ref):
                    return None
                else:
                    return acr_ets_i64__i64_await_bool(sh, ref, dl, slice, acr_ets_i64__i64_slice_ms(acr_ets_i64__i64_batch_wait(dl), slice))
            case AcrEtsI64__EtsI64ReplyVal(r2, _):
                if al_num_eq(r2, ref):
                    return None
                else:
                    return acr_ets_i64__i64_await_bool(sh, ref, dl, slice, acr_ets_i64__i64_slice_ms(acr_ets_i64__i64_batch_wait(dl), slice))
            case AcrEtsI64__EtsI64ReplyInt(r2, _):
                if al_num_eq(r2, ref):
                    return None
                else:
                    return acr_ets_i64__i64_await_bool(sh, ref, dl, slice, acr_ets_i64__i64_slice_ms(acr_ets_i64__i64_batch_wait(dl), slice))
            case AcrEtsI64__EtsI64ReplyMany(r2, _, _):
                if al_num_eq(r2, ref):
                    return None
                else:
                    return acr_ets_i64__i64_await_bool(sh, ref, dl, slice, acr_ets_i64__i64_slice_ms(acr_ets_i64__i64_batch_wait(dl), slice))
            case AcrEtsI64__EtsI64ReplyErr(r2, _):
                if al_num_eq(r2, ref):
                    return None
                else:
                    return acr_ets_i64__i64_await_bool(sh, ref, dl, slice, acr_ets_i64__i64_slice_ms(acr_ets_i64__i64_batch_wait(dl), slice))

# Await EtsI64ReplyInt (or EtsI64ReplyErr -> nil) matching ref from sh, fast-failing if sh exits.
# local
# !caps: (!io !actors)
def acr_ets_i64__i64_await_int(sh: Pid[AcrEtsI64__EtsI64Cmd], ref: int, dl: int, slice: int, wait_ms: int) -> int | None:
    __xar_msg = recv_timeout(wait_ms)  # recv-match
    if __xar_msg is None:
        if (slice <= 0):
            return None
        else:
            rem = acr_ets_i64__i64_batch_wait(dl)
            if (rem <= 0):
                return None
            elif al_truthy(acr_ets_i64____acr_rt_pid_alive(sh)):
                ns = (al_wrap((slice * 2)) if (slice < 250) else 250)
                return acr_ets_i64__i64_await_int(sh, ref, dl, ns, acr_ets_i64__i64_slice_ms(rem, ns))
            else:
                return acr_ets_i64__i64_await_int(sh, ref, dl, 0, 0)
    else:
        __xar_m = __xar_msg[1]
        match __xar_m:
            case AcrEtsI64__EtsI64ReplyInt(r2, num):
                if al_num_eq(r2, ref):
                    return num
                else:
                    return acr_ets_i64__i64_await_int(sh, ref, dl, slice, acr_ets_i64__i64_slice_ms(acr_ets_i64__i64_batch_wait(dl), slice))
            case AcrEtsI64__EtsI64ReplyErr(r2, _):
                if al_num_eq(r2, ref):
                    return None
                else:
                    return acr_ets_i64__i64_await_int(sh, ref, dl, slice, acr_ets_i64__i64_slice_ms(acr_ets_i64__i64_batch_wait(dl), slice))
            case AcrEtsI64__EtsI64ReplyOk(r2):
                if al_num_eq(r2, ref):
                    return None
                else:
                    return acr_ets_i64__i64_await_int(sh, ref, dl, slice, acr_ets_i64__i64_slice_ms(acr_ets_i64__i64_batch_wait(dl), slice))
            case AcrEtsI64__EtsI64ReplyVal(r2, _):
                if al_num_eq(r2, ref):
                    return None
                else:
                    return acr_ets_i64__i64_await_int(sh, ref, dl, slice, acr_ets_i64__i64_slice_ms(acr_ets_i64__i64_batch_wait(dl), slice))
            case AcrEtsI64__EtsI64ReplyBool(r2, _):
                if al_num_eq(r2, ref):
                    return None
                else:
                    return acr_ets_i64__i64_await_int(sh, ref, dl, slice, acr_ets_i64__i64_slice_ms(acr_ets_i64__i64_batch_wait(dl), slice))
            case AcrEtsI64__EtsI64ReplyMany(r2, _, _):
                if al_num_eq(r2, ref):
                    return None
                else:
                    return acr_ets_i64__i64_await_int(sh, ref, dl, slice, acr_ets_i64__i64_slice_ms(acr_ets_i64__i64_batch_wait(dl), slice))

# Insert or update a persistent i64 key-value pair (cancels any prior TTL).
# !caps: (!io !actors)
def acr_ets_i64__ets_i64_put(tbl: AcrEtsI64__EtsI64Table, key: int, val: int) -> bool:
    sh = acr_ets_i64__i64_shard_for(tbl, key)
    if (not al_truthy(acr_ets_i64____acr_rt_pid_alive(sh))):
        return None
    else:
        me: Pid[AcrEtsI64__EtsI64Reply] = self()
        ref_2 = acr_ets_i64__i64_fresh_ref()
        dl = acr_ets_i64__i64_deadline()
        send(sh, AcrEtsI64__EtsI64CmdPut(key, val, me, ref_2, dl))
        return acr_ets_i64__i64_await_ok(sh, ref_2, dl, 25, 25)

# Insert or update an i64 key-value pair expiring after ttl-ms ms (ttl-ms <= 0 deletes).
# !caps: (!io !actors)
def acr_ets_i64__ets_i64_put_ttl(tbl: AcrEtsI64__EtsI64Table, key: int, val: int, ttl_ms: int) -> bool:
    sh = acr_ets_i64__i64_shard_for(tbl, key)
    if (not al_truthy(acr_ets_i64____acr_rt_pid_alive(sh))):
        return None
    else:
        me: Pid[AcrEtsI64__EtsI64Reply] = self()
        ref_2 = acr_ets_i64__i64_fresh_ref()
        dl = acr_ets_i64__i64_deadline()
        send(sh, AcrEtsI64__EtsI64CmdPutTtl(key, val, ttl_ms, me, ref_2, dl))
        return acr_ets_i64__i64_await_ok(sh, ref_2, dl, 25, 25)

# Retrieve the i64 value for key, or nil if absent, expired, or dead shard.
# !caps: (!io !actors)
def acr_ets_i64__ets_i64_get(tbl: AcrEtsI64__EtsI64Table, key: int) -> int | None:
    sh = acr_ets_i64__i64_shard_for(tbl, key)
    if (not al_truthy(acr_ets_i64____acr_rt_pid_alive(sh))):
        return None
    else:
        me: Pid[AcrEtsI64__EtsI64Reply] = self()
        ref_2 = acr_ets_i64__i64_fresh_ref()
        dl = acr_ets_i64__i64_deadline()
        send(sh, AcrEtsI64__EtsI64CmdGet(key, me, ref_2, dl))
        return acr_ets_i64__i64_await_val(sh, ref_2, dl, 25, 25)

# Check whether a live i64 key exists in the packed table.
# !caps: (!io !actors)
def acr_ets_i64__ets_i64_has(tbl: AcrEtsI64__EtsI64Table, key: int) -> bool:
    sh = acr_ets_i64__i64_shard_for(tbl, key)
    if (not al_truthy(acr_ets_i64____acr_rt_pid_alive(sh))):
        return None
    else:
        me: Pid[AcrEtsI64__EtsI64Reply] = self()
        ref_2 = acr_ets_i64__i64_fresh_ref()
        dl = acr_ets_i64__i64_deadline()
        send(sh, AcrEtsI64__EtsI64CmdHas(key, me, ref_2, dl))
        return acr_ets_i64__i64_await_bool(sh, ref_2, dl, 25, 25)

# Delete an i64 key via backward-shift deletion.
# !caps: (!io !actors)
def acr_ets_i64__ets_i64_del(tbl: AcrEtsI64__EtsI64Table, key: int) -> bool:
    sh = acr_ets_i64__i64_shard_for(tbl, key)
    if (not al_truthy(acr_ets_i64____acr_rt_pid_alive(sh))):
        return None
    else:
        me: Pid[AcrEtsI64__EtsI64Reply] = self()
        ref_2 = acr_ets_i64__i64_fresh_ref()
        dl = acr_ets_i64__i64_deadline()
        send(sh, AcrEtsI64__EtsI64CmdDel(key, me, ref_2, dl))
        return acr_ets_i64__i64_await_ok(sh, ref_2, dl, 25, 25)

# Query remaining TTL in ms for an i64 key (>0 expiring, -1 persistent, -2 absent/dead).
# !caps: (!io !actors)
def acr_ets_i64__ets_i64_ttl(tbl: AcrEtsI64__EtsI64Table, key: int) -> int:
    sh = acr_ets_i64__i64_shard_for(tbl, key)
    if (not al_truthy(acr_ets_i64____acr_rt_pid_alive(sh))):
        return -2
    else:
        me: Pid[AcrEtsI64__EtsI64Reply] = self()
        ref_2 = acr_ets_i64__i64_fresh_ref()
        dl = acr_ets_i64__i64_deadline()
        _s = send(sh, AcrEtsI64__EtsI64CmdTtl(key, me, ref_2, dl))
        res = acr_ets_i64__i64_await_int(sh, ref_2, dl, 25, 25)
        if (res is None):
            return -2
        else:
            return res

# Atomically add delta to an i64 counter key, returning nil on 61-bit overflow or timeout.
# !caps: (!io !actors)
def acr_ets_i64__ets_i64_incr(tbl: AcrEtsI64__EtsI64Table, key: int, delta: int) -> int | None:
    sh = acr_ets_i64__i64_shard_for(tbl, key)
    if (not al_truthy(acr_ets_i64____acr_rt_pid_alive(sh))):
        return None
    else:
        me: Pid[AcrEtsI64__EtsI64Reply] = self()
        ref_2 = acr_ets_i64__i64_fresh_ref()
        dl = acr_ets_i64__i64_deadline()
        send(sh, AcrEtsI64__EtsI64CmdIncr(key, delta, me, ref_2, dl))
        return acr_ets_i64__i64_await_int(sh, ref_2, dl, 25, 25)

# Compute keyed shard index for each key in O(N) into sids[i].
# local
# !unique: sids: !i32-vec
def acr_ets_i64__i64_assign_sids(ks: list[int], i: int, n: int, ns: int, seed: int, sids: list[int]) -> list[int]:
    if (i >= n):
        return sids
    else:
        return acr_ets_i64__i64_assign_sids(ks, al_wrap((i + 1)), n, ns, seed, i32_vec_set(sids, i, core.ets_shard_idx_i64_seeded(al_vec_ref(ks, i), ns, seed)))

# Tally per-shard counts from precomputed sids in O(N).
# local
# !unique: cnts: !i32-vec
def acr_ets_i64__i64_tally_sids(sids: list[int], i: int, n: int, cnts: list[int]) -> list[int]:
    if (i >= n):
        return cnts
    else:
        s = al_vec_ref(sids, i)
        c = al_vec_ref(cnts, s)
        return acr_ets_i64__i64_tally_sids(sids, al_wrap((i + 1)), n, i32_vec_set(cnts, s, al_wrap((c + 1))))

# Compute exclusive prefix sums of cnts[0..ns) into offs[0..ns] in O(ns).
# local
# !unique: offs: !i32-vec
def acr_ets_i64__i64_prefix_sums(cnts: list[int], i: int, ns: int, acc: int, offs: list[int]) -> list[int]:
    if (i >= ns):
        return i32_vec_set(offs, ns, acc)
    else:
        return acr_ets_i64__i64_prefix_sums(cnts, al_wrap((i + 1)), ns, al_wrap((acc + al_vec_ref(cnts, i))), i32_vec_set(offs, i, acc))

# Compute write destination index for each input slot in O(N) into pos[0..n) preserving input order.
# local
# !unique: cur: !i32-vec, pos: !i32-vec
def acr_ets_i64__i64_plan_pos(sids: list[int], i: int, n: int, cur: list[int], pos: list[int]) -> list[int]:
    if (i >= n):
        return pos
    else:
        s = al_vec_ref(sids, i)
        p = al_vec_ref(cur, s)
        return acr_ets_i64__i64_plan_pos(sids, al_wrap((i + 1)), n, i32_vec_set(cur, s, al_wrap((p + 1))), i32_vec_set(pos, i, p))

# Scatter src i64-vec into dst according to precomputed destination positions pos in O(N).
# local
# !unique: dst: !i64-vec
def acr_ets_i64__i64_scatter_vec(src: list[int], pos: list[int], i: int, n: int, dst: list[int]) -> list[int]:
    if (i >= n):
        return dst
    else:
        return acr_ets_i64__i64_scatter_vec(src, pos, al_wrap((i + 1)), n, i64_vec_set(dst, al_vec_ref(pos, i), al_vec_ref(src, i)))

# Send one shard's [lo..hi) range as <= 65536-lane put-many chunks to stay under ACR message caps.
# local
# !caps: !actors
def acr_ets_i64__i64_send_put_range(sh: Pid[AcrEtsI64__EtsI64Cmd], pks: list[int], pvs: list[int], lo: int, hi: int, me: Pid[AcrEtsI64__EtsI64Reply], ref: int, dl: int, sent: int) -> int:
    if (lo >= hi):
        return sent
    else:
        end = (al_wrap((lo + 65536)) if (al_wrap((hi - lo)) > 65536) else hi)
        send(
            sh,
            AcrEtsI64__EtsI64CmdPutMany(al_vec_sub(pks, lo, end), al_vec_sub(pvs, lo, end), me, ref, dl)
        )
        return acr_ets_i64__i64_send_put_range(sh, pks, pvs, end, hi, me, ref, dl, al_wrap((sent + 1)))

# Send packed put-many slices from pre-partitioned flat buffers; returns sent count or -1 if dead.
# local
# !caps: !actors
def acr_ets_i64__i64_send_put_slices(svec: list[Pid[AcrEtsI64__EtsI64Cmd]], pks: list[int], pvs: list[int], offs: list[int], sid: int, ns: int, me: Pid[AcrEtsI64__EtsI64Reply], ref: int, dl: int, sent: int) -> int:
    if (sid >= ns):
        return sent
    else:
        lo = al_vec_ref(offs, sid)
        hi = al_vec_ref(offs, al_wrap((sid + 1)))
        if (lo >= hi):
            return acr_ets_i64__i64_send_put_slices(svec, pks, pvs, offs, al_wrap((sid + 1)), ns, me, ref, dl, sent)
        else:
            sh = al_vec_ref(svec, sid)
            if (not al_truthy(acr_ets_i64____acr_rt_pid_alive(sh))):
                return -1
            else:
                s1 = acr_ets_i64__i64_send_put_range(sh, pks, pvs, lo, hi, me, ref, dl, sent)
                return acr_ets_i64__i64_send_put_slices(svec, pks, pvs, offs, al_wrap((sid + 1)), ns, me, ref, dl, s1)

# Await n EtsI64ReplyOk acknowledgements from a batch put.
# local
# !caps: (!io !actors)
def acr_ets_i64__i64_await_writes(n: int, ref: int, dl: int) -> bool:
    if (n <= 0):
        return True
    else:
        __xar_msg = recv_timeout(acr_ets_i64__i64_batch_wait(dl))  # recv-match
        if __xar_msg is None:
            return None
        else:
            __xar_m = __xar_msg[1]
            match __xar_m:
                case AcrEtsI64__EtsI64ReplyOk(r2):
                    if al_num_eq(r2, ref):
                        return acr_ets_i64__i64_await_writes(al_wrap((n - 1)), ref, dl)
                    else:
                        return acr_ets_i64__i64_await_writes(n, ref, dl)
                case AcrEtsI64__EtsI64ReplyVal(r2, _):
                    if al_num_eq(r2, ref):
                        return None
                    else:
                        return acr_ets_i64__i64_await_writes(n, ref, dl)
                case AcrEtsI64__EtsI64ReplyBool(r2, _):
                    if al_num_eq(r2, ref):
                        return None
                    else:
                        return acr_ets_i64__i64_await_writes(n, ref, dl)
                case AcrEtsI64__EtsI64ReplyInt(r2, _):
                    if al_num_eq(r2, ref):
                        return None
                    else:
                        return acr_ets_i64__i64_await_writes(n, ref, dl)
                case AcrEtsI64__EtsI64ReplyMany(r2, _, _):
                    if al_num_eq(r2, ref):
                        return None
                    else:
                        return acr_ets_i64__i64_await_writes(n, ref, dl)
                case AcrEtsI64__EtsI64ReplyErr(r2, _):
                    if al_num_eq(r2, ref):
                        return None
                    else:
                        return acr_ets_i64__i64_await_writes(n, ref, dl)

# Write packed i64-vec (keys, vals) across shards in parallel via O(N) scatter; failure may leave partial writes.
# !caps: (!io !actors)
def acr_ets_i64__ets_i64_put_many(tbl: AcrEtsI64__EtsI64Table, keys: list[int], vals: list[int]) -> bool:
    n = al_len(keys)
    if (not al_num_eq(n, al_len(vals))):
        return None
    elif al_num_eq(n, 0):
        return True
    else:
        ns = acr_ets_i64__etsi64table_n_shards(tbl)
        svec = acr_ets_i64__etsi64table_shards(tbl)
        me: Pid[AcrEtsI64__EtsI64Reply] = self()
        ref_2 = acr_ets_i64__i64_fresh_ref()
        dl = acr_ets_i64__i64_deadline()
        if al_num_eq(ns, 1):
            sh = svec[0]
            if (not al_truthy(acr_ets_i64____acr_rt_pid_alive(sh))):
                return None
            else:
                sent = (
                    (send(sh, AcrEtsI64__EtsI64CmdPutMany(keys, vals, me, ref_2, dl)), 1)[-1]
                    if (n <= 65536)
                    else acr_ets_i64__i64_send_put_range(sh, keys, vals, 0, n, me, ref_2, dl, 0)
                )
                return acr_ets_i64__i64_await_writes(sent, ref_2, dl)
        else:
            sids = acr_ets_i64__i64_assign_sids(keys, 0, n, ns, acr_ets_i64__etsi64table_seed(tbl), ([0] * n))
            cnts = acr_ets_i64__i64_tally_sids(sids, 0, n, ([0] * ns))
            offs = acr_ets_i64__i64_prefix_sums(cnts, 0, ns, 0, ([0] * (al_wrap((ns + 1)))))
            pos = acr_ets_i64__i64_plan_pos(sids, 0, n, al_vec_sub(offs, 0, ns), ([0] * n))
            pks = acr_ets_i64__i64_scatter_vec(keys, pos, 0, n, ([0] * n))
            pvs = acr_ets_i64__i64_scatter_vec(vals, pos, 0, n, ([0] * n))
            sent = acr_ets_i64__i64_send_put_slices(svec, pks, pvs, offs, 0, ns, me, ref_2, dl, 0)
            if (sent < 0):
                return None
            else:
                return acr_ets_i64__i64_await_writes(sent, ref_2, dl)

# Send one shard's [lo..hi) range as <= 65536-lane get-many chunks to stay under ACR message caps.
# local
# !caps: !actors
def acr_ets_i64__i64_send_get_range(sh: Pid[AcrEtsI64__EtsI64Cmd], pks: list[int], lo: int, hi: int, me: Pid[AcrEtsI64__EtsI64Reply], ref: int, dl: int, sent: int) -> int:
    if (lo >= hi):
        return sent
    else:
        end = (al_wrap((lo + 65536)) if (al_wrap((hi - lo)) > 65536) else hi)
        send(sh, AcrEtsI64__EtsI64CmdGetMany(al_vec_sub(pks, lo, end), me, ref, dl))
        return acr_ets_i64__i64_send_get_range(sh, pks, end, hi, me, ref, dl, al_wrap((sent + 1)))

# Send packed get-many slices from pre-partitioned flat buffer; returns sent count or -1 if dead.
# local
# !caps: !actors
def acr_ets_i64__i64_send_get_slices(svec: list[Pid[AcrEtsI64__EtsI64Cmd]], pks: list[int], offs: list[int], sid: int, ns: int, me: Pid[AcrEtsI64__EtsI64Reply], ref: int, dl: int, sent: int) -> int:
    if (sid >= ns):
        return sent
    else:
        lo = al_vec_ref(offs, sid)
        hi = al_vec_ref(offs, al_wrap((sid + 1)))
        if (lo >= hi):
            return acr_ets_i64__i64_send_get_slices(svec, pks, offs, al_wrap((sid + 1)), ns, me, ref, dl, sent)
        else:
            sh = al_vec_ref(svec, sid)
            if (not al_truthy(acr_ets_i64____acr_rt_pid_alive(sh))):
                return -1
            else:
                s1 = acr_ets_i64__i64_send_get_range(sh, pks, lo, hi, me, ref, dl, sent)
                return acr_ets_i64__i64_send_get_slices(svec, pks, offs, al_wrap((sid + 1)), ns, me, ref, dl, s1)

# Copy all lanes of src into dst starting at off.
# local
# !unique: dst: !i64-vec, -> !i64-vec
def acr_ets_i64__i64_blit(src: list[int], i: int, n: int, dst: list[int], off: int) -> list[int]:
    if (i >= n):
        return dst
    else:
        return acr_ets_i64__i64_blit(src, al_wrap((i + 1)), n, i64_vec_set(dst, al_wrap((off + i)), al_vec_ref(src, i)), off)

# Concatenate a list of packed i64-vec chunks into one flat i64-vec.
# local
# !unique: dst: !i64-vec
def acr_ets_i64__i64_concat_chunks(chunks: list[list[int]], dst: list[int], off: int) -> list[int]:
    if (chunks is None):
        return dst
    else:
        c = head(chunks)
        cn = al_len(c)
        return acr_ets_i64__i64_concat_chunks(tail(chunks), acr_ets_i64__i64_blit(c, 0, cn, dst, off), al_wrap((off + cn)))

# Await n EtsI64ReplyMany chunks and merge into (found-keys . found-vals).
# local
# !caps: (!io !actors)
def acr_ets_i64__i64_await_reads(n: int, ref: int, dl: int, kcs: list[list[int]], vcs: list[list[int]], tot: int) -> tuple[list[int], list[int]] | None:
    if (n <= 0):
        return cons(
            acr_ets_i64__i64_concat_chunks(kcs, ([0] * tot), 0),
            acr_ets_i64__i64_concat_chunks(vcs, ([0] * tot), 0)
        )
    else:
        __xar_msg = recv_timeout(acr_ets_i64__i64_batch_wait(dl))  # recv-match
        if __xar_msg is None:
            return None
        else:
            __xar_m = __xar_msg[1]
            match __xar_m:
                case AcrEtsI64__EtsI64ReplyMany(r2, fks, fvs):
                    if al_num_eq(r2, ref):
                        return acr_ets_i64__i64_await_reads(al_wrap((n - 1)), ref, dl, cons(fks, kcs), cons(fvs, vcs), al_wrap((tot + al_len(fks))))
                    else:
                        return acr_ets_i64__i64_await_reads(n, ref, dl, kcs, vcs, tot)
                case AcrEtsI64__EtsI64ReplyOk(r2):
                    if al_num_eq(r2, ref):
                        return None
                    else:
                        return acr_ets_i64__i64_await_reads(n, ref, dl, kcs, vcs, tot)
                case AcrEtsI64__EtsI64ReplyVal(r2, _):
                    if al_num_eq(r2, ref):
                        return None
                    else:
                        return acr_ets_i64__i64_await_reads(n, ref, dl, kcs, vcs, tot)
                case AcrEtsI64__EtsI64ReplyBool(r2, _):
                    if al_num_eq(r2, ref):
                        return None
                    else:
                        return acr_ets_i64__i64_await_reads(n, ref, dl, kcs, vcs, tot)
                case AcrEtsI64__EtsI64ReplyInt(r2, _):
                    if al_num_eq(r2, ref):
                        return None
                    else:
                        return acr_ets_i64__i64_await_reads(n, ref, dl, kcs, vcs, tot)
                case AcrEtsI64__EtsI64ReplyErr(r2, _):
                    if al_num_eq(r2, ref):
                        return None
                    else:
                        return acr_ets_i64__i64_await_reads(n, ref, dl, kcs, vcs, tot)

# Read packed i64-vec keys across shards in parallel via O(N) scatter, returning (found-keys . found-vals).
# !caps: (!io !actors)
def acr_ets_i64__ets_i64_get_many(tbl: AcrEtsI64__EtsI64Table, keys: list[int]) -> tuple[list[int], list[int]] | None:
    n = al_len(keys)
    if al_num_eq(n, 0):
        return cons(([0] * 0), ([0] * 0))
    else:
        ns = acr_ets_i64__etsi64table_n_shards(tbl)
        svec = acr_ets_i64__etsi64table_shards(tbl)
        me: Pid[AcrEtsI64__EtsI64Reply] = self()
        ref_2 = acr_ets_i64__i64_fresh_ref()
        dl = acr_ets_i64__i64_deadline()
        if al_num_eq(ns, 1):
            sh = svec[0]
            if (not al_truthy(acr_ets_i64____acr_rt_pid_alive(sh))):
                return None
            else:
                sent = (
                    (send(sh, AcrEtsI64__EtsI64CmdGetMany(keys, me, ref_2, dl)), 1)[-1]
                    if (n <= 65536)
                    else acr_ets_i64__i64_send_get_range(sh, keys, 0, n, me, ref_2, dl, 0)
                )
                return acr_ets_i64__i64_await_reads(sent, ref_2, dl, None, None, 0)
        else:
            sids = acr_ets_i64__i64_assign_sids(keys, 0, n, ns, acr_ets_i64__etsi64table_seed(tbl), ([0] * n))
            cnts = acr_ets_i64__i64_tally_sids(sids, 0, n, ([0] * ns))
            offs = acr_ets_i64__i64_prefix_sums(cnts, 0, ns, 0, ([0] * (al_wrap((ns + 1)))))
            pos = acr_ets_i64__i64_plan_pos(sids, 0, n, al_vec_sub(offs, 0, ns), ([0] * n))
            pks = acr_ets_i64__i64_scatter_vec(keys, pos, 0, n, ([0] * n))
            sent = acr_ets_i64__i64_send_get_slices(svec, pks, offs, 0, ns, me, ref_2, dl, 0)
            if (sent < 0):
                return None
            else:
                return acr_ets_i64__i64_await_reads(sent, ref_2, dl, None, None, 0)

# Fan out an integer query (kind 0 = size, 1 = expire-now) across all live i64 shards.
# local
# !caps: !actors
def acr_ets_i64__i64_fanout_int(svec: list[Pid[AcrEtsI64__EtsI64Cmd]], i: int, n: int, kind: int, me: Pid[AcrEtsI64__EtsI64Reply], ref: int, dl: int, sent: int) -> int:
    if (i >= n):
        return sent
    else:
        sh = al_vec_ref(svec, i)
        if (not al_truthy(acr_ets_i64____acr_rt_pid_alive(sh))):
            return acr_ets_i64__i64_fanout_int(svec, al_wrap((i + 1)), n, kind, me, ref, dl, sent)
        else:
            send(
                sh,
                (
                    AcrEtsI64__EtsI64CmdSize(me, ref, dl)
                    if al_num_eq(kind, 0)
                    else AcrEtsI64__EtsI64CmdExpireNow(me, ref, dl)
                )
            )
            return acr_ets_i64__i64_fanout_int(svec, al_wrap((i + 1)), n, kind, me, ref, dl, al_wrap((sent + 1)))

# Collect and sum n EtsI64ReplyInt responses.
# local
# !caps: (!io !actors)
def acr_ets_i64__i64_await_sum(n: int, ref: int, dl: int, acc: int) -> int:
    if (n <= 0):
        return acc
    else:
        __xar_msg = recv_timeout(acr_ets_i64__i64_batch_wait(dl))  # recv-match
        if __xar_msg is None:
            return acc
        else:
            __xar_m = __xar_msg[1]
            match __xar_m:
                case AcrEtsI64__EtsI64ReplyInt(r2, val):
                    if al_num_eq(r2, ref):
                        return acr_ets_i64__i64_await_sum(al_wrap((n - 1)), ref, dl, al_wrap((acc + val)))
                    else:
                        return acr_ets_i64__i64_await_sum(n, ref, dl, acc)
                case AcrEtsI64__EtsI64ReplyOk(r2):
                    if al_num_eq(r2, ref):
                        return acc
                    else:
                        return acr_ets_i64__i64_await_sum(n, ref, dl, acc)
                case AcrEtsI64__EtsI64ReplyVal(r2, _):
                    if al_num_eq(r2, ref):
                        return acc
                    else:
                        return acr_ets_i64__i64_await_sum(n, ref, dl, acc)
                case AcrEtsI64__EtsI64ReplyBool(r2, _):
                    if al_num_eq(r2, ref):
                        return acc
                    else:
                        return acr_ets_i64__i64_await_sum(n, ref, dl, acc)
                case AcrEtsI64__EtsI64ReplyMany(r2, _, _):
                    if al_num_eq(r2, ref):
                        return acc
                    else:
                        return acr_ets_i64__i64_await_sum(n, ref, dl, acc)
                case AcrEtsI64__EtsI64ReplyErr(r2, _):
                    if al_num_eq(r2, ref):
                        return acc
                    else:
                        return acr_ets_i64__i64_await_sum(n, ref, dl, acc)

# Return the total number of live entries across all packed i64 shards via 1-RTT parallel fan-out.
# !caps: (!io !actors)
def acr_ets_i64__ets_i64_size(tbl: AcrEtsI64__EtsI64Table) -> int:
    me: Pid[AcrEtsI64__EtsI64Reply] = self()
    ref_2 = acr_ets_i64__i64_fresh_ref()
    dl = acr_ets_i64__i64_deadline()
    sent = acr_ets_i64__i64_fanout_int(acr_ets_i64__etsi64table_shards(tbl), 0, acr_ets_i64__etsi64table_n_shards(tbl), 0, me, ref_2, dl, 0)
    if (sent <= 0):
        return 0
    else:
        return acr_ets_i64__i64_await_sum(sent, ref_2, dl, 0)

# Advance every live i64 shard's timing wheel to now and return total expired entries evicted.
# !caps: (!io !actors)
def acr_ets_i64__ets_i64_expire_now(tbl: AcrEtsI64__EtsI64Table) -> int:
    me: Pid[AcrEtsI64__EtsI64Reply] = self()
    ref_2 = acr_ets_i64__i64_fresh_ref()
    dl = acr_ets_i64__i64_deadline()
    sent = acr_ets_i64__i64_fanout_int(acr_ets_i64__etsi64table_shards(tbl), 0, acr_ets_i64__etsi64table_n_shards(tbl), 1, me, ref_2, dl, 0)
    if (sent <= 0):
        return 0
    else:
        return acr_ets_i64__i64_await_sum(sent, ref_2, dl, 0)

# Send stop signal to each packed i64 shard actor.
# local
# !caps: !actors
def acr_ets_i64__i64_stop_vec(svec: list[Pid[AcrEtsI64__EtsI64Cmd]], i: int, n: int) -> bool:
    if (i >= n):
        return True
    else:
        send(al_vec_ref(svec, i), AcrEtsI64__EtsI64CmdStop())
        return acr_ets_i64__i64_stop_vec(svec, al_wrap((i + 1)), n)

# Delete the entire packed i64 ETS table by stopping every shard actor asynchronously.
# !caps: !actors
def acr_ets_i64__ets_i64_delete_table(tbl: AcrEtsI64__EtsI64Table) -> bool:
    return acr_ets_i64__i64_stop_vec(acr_ets_i64__etsi64table_shards(tbl), 0, acr_ets_i64__etsi64table_n_shards(tbl))

# Self-check: stale EtsI64Reply* messages are discarded inline while unrelated messages stay queued.
# !caps: (!io !actors)
def acr_ets_i64__i64_self_check_stale() -> bool:
    me_i: Pid[AcrEtsI64__EtsI64Reply] = self()
    me_t: Pid[str] = self()
    it = acr_ets_i64__ets_i64_new(2)
    acr_ets_i64__ets_i64_put(it, 7, 777)
    send(me_t, sym("keep-i64"))
    send(me_i, AcrEtsI64__EtsI64ReplyVal(3, 999))
    g = al_equal(acr_ets_i64__ets_i64_get(it, 7), 777)
    kept = (
        lambda __xar_msg:
            (
                None
                if (__xar_msg is None)
                else (lambda __xar_m: (True if al_equal(__xar_m, sym("keep-i64")) else None))(__xar_msg[1])
            )
    )(recv_timeout(500))
    acr_ets_i64__ets_i64_delete_table(it)
    return (kept if al_truthy(g) else None)

