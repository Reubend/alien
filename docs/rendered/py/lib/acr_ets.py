# [Alien pure view (python) | 93 fns, 3 structs | 79 effectful]
# effects: spawn=2
from __future__ import annotations
from dataclasses import dataclass
from collections.abc import Sequence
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

# module acr_ets

# export: etstable, etsshardcmd, etsshardreply, ets-new, ets-new-cap, ets-put, ets-put-ttl, ets-get, ets-has, ets-del, ets-ttl, ets-expire-now, ets-update-counter, ets-get-many, ets-put-many, ets-size, ets-keys, ets-delete-table, etsi64table, etsi64cmd, etsi64reply, ets-i64-new, ets-i64-new-cap, ets-i64-put, ets-i64-put-ttl, ets-i64-get, ets-i64-has, ets-i64-del, ets-i64-ttl, ets-i64-incr, ets-i64-put-many, ets-i64-get-many, ets-i64-size, ets-i64-expire-now, ets-i64-delete-table, ets-self-check-stale

import acr_ref as ref

import acr_ets_core as core

import acr_ets_wheel as wh

import acr_ets_i64 as i64m

# Re-exported packed i64->i64 ETS table types.
type AcrEts__EtsI64Table = i64m.Etsi64table

type AcrEts__EtsI64Cmd = i64m.Etsi64cmd

type AcrEts__EtsI64Reply = i64m.Etsi64reply

# Non-inlinable hook stub rewritten by acr-pass to (call.rt (sym rt_acr_pid_alive) p).
# local
# !caps: !actors
def acr_ets____acr_rt_pid_alive[M](p: Pid[M]) -> bool:
    _s = self()
    if al_eq(p, _s):
        return True
    else:
        return pidp(p)

# Allocate a process-wide unique correlation reference (falling back to clock only on stock runtime).
# local
# !caps: (!io !actors)
def acr_ets__ets_fresh_ref() -> int:
    r = ref.acr_make_ref()
    if (r is None):
        return sys_time_ns()
    else:
        return r

# Build a 32-key HAMT map whose traversal order exposes the runtime's getrandom HashDoS seed.
# local
# !unique: m: (!map i64 i64)
def acr_ets__ets_seed_map(i: int, m: dict[int, int]) -> dict[int, int]:
    if (i >= 32):
        return m
    else:
        return acr_ets__ets_seed_map(al_wrap((i + 1)), map_put(m, i, i))

# Derive an unpredictable non-zero 60-bit per-table HashDoS seed using only !io !actors.
# local
# !caps: (!io !actors)
def acr_ets__ets_fresh_seed() -> int:
    perm = al_map_fold((lambda acc, k, _v: (al_wrap((al_wrap((acc * 1105712113983612345)) + al_wrap((k + 31)))) & 1152921504606846975)), 17, acr_ets__ets_seed_map(0, {}))
    d = sha256((bytes_u64(perm) + bytes_u64(sys_time_ns()) + bytes_u64(acr_ets__ets_fresh_ref())))
    s = ((bytes_u56_at(d, 0) | al_wrap(((al_at(d, 7) & 15) << 56))) & 1152921504606846975)
    if al_num_eq(s, 0):
        return 712545724962285505
    else:
        return s

# Reply messages sent from a string ETS shard actor back to the calling actor.
@dataclass(frozen=True)
class AcrEts__EtsReplyOk:
    ref: int

@dataclass(frozen=True)
class AcrEts__EtsReplyVal:
    ref: int
    val: str | None

@dataclass(frozen=True)
class AcrEts__EtsReplyBool:
    ref: int
    flag: bool

@dataclass(frozen=True)
class AcrEts__EtsReplyInt:
    ref: int
    num: int

@dataclass(frozen=True)
class AcrEts__EtsReplyKeys:
    ref: int
    ks: list[str]

@dataclass(frozen=True)
class AcrEts__EtsReplyMany:
    ref: int
    entries: list[tuple[str, str]]

@dataclass(frozen=True)
class AcrEts__EtsReplyErr:
    ref: int
    reason: str

AcrEts__EtsShardReply = AcrEts__EtsReplyOk | AcrEts__EtsReplyVal | AcrEts__EtsReplyBool | AcrEts__EtsReplyInt | AcrEts__EtsReplyKeys | AcrEts__EtsReplyMany | AcrEts__EtsReplyErr

# Command messages accepted by each string ETS shard actor.
@dataclass(frozen=True)
class AcrEts__EtsCmdPut:
    key: str
    val: str
    reply_to: Pid[AcrEts__EtsShardReply]
    ref: int
    deadline: int

@dataclass(frozen=True)
class AcrEts__EtsCmdPutTtl:
    key: str
    val: str
    ttl_ms: int
    reply_to: Pid[AcrEts__EtsShardReply]
    ref: int
    deadline: int

@dataclass(frozen=True)
class AcrEts__EtsCmdGet:
    key: str
    reply_to: Pid[AcrEts__EtsShardReply]
    ref: int
    deadline: int

@dataclass(frozen=True)
class AcrEts__EtsCmdHas:
    key: str
    reply_to: Pid[AcrEts__EtsShardReply]
    ref: int
    deadline: int

@dataclass(frozen=True)
class AcrEts__EtsCmdDel:
    key: str
    reply_to: Pid[AcrEts__EtsShardReply]
    ref: int
    deadline: int

@dataclass(frozen=True)
class AcrEts__EtsCmdTtl:
    key: str
    reply_to: Pid[AcrEts__EtsShardReply]
    ref: int
    deadline: int

@dataclass(frozen=True)
class AcrEts__EtsCmdExpireNow:
    reply_to: Pid[AcrEts__EtsShardReply]
    ref: int
    deadline: int

@dataclass(frozen=True)
class AcrEts__EtsCmdUpdateCounter:
    key: str
    delta: int
    reply_to: Pid[AcrEts__EtsShardReply]
    ref: int
    deadline: int

@dataclass(frozen=True)
class AcrEts__EtsCmdGetMany:
    keys: list[str]
    reply_to: Pid[AcrEts__EtsShardReply]
    ref: int
    deadline: int

@dataclass(frozen=True)
class AcrEts__EtsCmdPutMany:
    entries: list[tuple[str, str]]
    reply_to: Pid[AcrEts__EtsShardReply]
    ref: int
    deadline: int

@dataclass(frozen=True)
class AcrEts__EtsCmdSize:
    reply_to: Pid[AcrEts__EtsShardReply]
    ref: int
    deadline: int

@dataclass(frozen=True)
class AcrEts__EtsCmdKeys:
    reply_to: Pid[AcrEts__EtsShardReply]
    ref: int
    deadline: int

@dataclass(frozen=True)
class AcrEts__EtsCmdStop:
    pass

AcrEts__EtsShardCmd = AcrEts__EtsCmdPut | AcrEts__EtsCmdPutTtl | AcrEts__EtsCmdGet | AcrEts__EtsCmdHas | AcrEts__EtsCmdDel | AcrEts__EtsCmdTtl | AcrEts__EtsCmdExpireNow | AcrEts__EtsCmdUpdateCounter | AcrEts__EtsCmdGetMany | AcrEts__EtsCmdPutMany | AcrEts__EtsCmdSize | AcrEts__EtsCmdKeys | AcrEts__EtsCmdStop

# Sharded string ETS table handle keeping shards/n-shards compatible while adding O(1) vec + HashDoS seed.
@dataclass(frozen=True)
class AcrEts__EtsTable:
    shards: list[Pid[AcrEts__EtsShardCmd]]
    n_shards: int
    shard_vec: list[Pid[AcrEts__EtsShardCmd]]
    seed: int

# Milliseconds a request may wait in a shard queue before it is dropped unapplied.
# local
def acr_ets__ets_timeout_ms() -> int:
    return 10000

# Absolute deadline for a new request in nanoseconds.
# local
# !caps: !io
def acr_ets__ets_deadline() -> int:
    return al_wrap((sys_time_ns() + al_wrap((acr_ets__ets_timeout_ms() * 1000000))))

# Caller wait: request deadline plus a 2 s grace period for replies sent just before expiry.
# local
def acr_ets__ets_wait_ms() -> int:
    return al_wrap((acr_ets__ets_timeout_ms() + 2000))

# Remaining wait in milliseconds against deadline plus the 2 s reply grace period.
# local
# !caps: !io
def acr_ets__ets_batch_wait(deadline: int) -> int:
    left = al_wrap((al_wrap((deadline + 2000000000)) - sys_time_ns()))
    if (left <= 0):
        return 0
    else:
        return al_wrap((al_wrap((left // 1000000)) + 1))

# True when a request deadline has passed (no cached clock).
# local
# !caps: !io
def acr_ets__ets_expired_p(deadline: int) -> bool:
    return (al_bool((deadline > 0)) and al_bool((sys_time_ns() > deadline)))

# Check request deadline reusing cached now-ns (> 0) when already fetched for TTL advancement.
# local
# !caps: !io
def acr_ets__ets_expired_with_p(deadline: int, now_ns: int) -> bool:
    if (deadline <= 0):
        return None
    else:
        t_ns = (now_ns if (now_ns > 0) else sys_time_ns())
        return al_bool((t_ns > deadline))

# Overflow-safe absolute expiration tick (now-ms + ttl-ms, clamped to ets-fx-max).
# local
def acr_ets__ets_calc_exp(now_ms: int, ttl_ms: int) -> int:
    mx = core.ets_fx_max()
    if (ttl_ms > al_wrap((mx - now_ms))):
        return mx
    else:
        return al_wrap((now_ms + ttl_ms))

# Compute the shard-seeded 31-bit non-zero hash tag for key.
# local
def acr_ets__str_hash(meta: Sequence[int], key: str) -> int:
    return core.hash_str31(core.hash_str60_seeded(key, core.strt_seed(meta)))

# Validate at runtime that xs is a proper list of strings (guards decoded parse-lisp input).
# local
def acr_ets__ets_valid_keys_p(xs: list[str]) -> bool:
    if (xs is None):
        return True
    elif (not pairp(xs)):
        return None
    elif (not stringp(head(xs))):
        return None
    else:
        tl = tail(xs)
        if (tl is None):
            return True
        elif pairp(tl):
            return acr_ets__ets_valid_keys_p(tl)
        else:
            return None

# Validate at runtime that xs is a proper list of (str . str) pairs (guards decoded parse-lisp input).
# local
def acr_ets__ets_valid_entries_p(xs: list[tuple[str, str]]) -> bool:
    if (xs is None):
        return True
    elif (not pairp(xs)):
        return None
    else:
        e = head(xs)
        if (not (pairp(e) and stringp(head(e)) and stringp(tail(e)))):
            return None
        else:
            tl = tail(xs)
            if (tl is None):
                return True
            elif pairp(tl):
                return acr_ets__ets_valid_entries_p(tl)
            else:
                return None

# Shrink meta and/or slab in fast mode after deletion if occupancy fell below hysteresis thresholds.
# local
# !caps: (!io !actors)
# !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec
def acr_ets__str_fast_shrink_core(meta: list[int], slab: list[int], bigs: list[str], bfree: list[int]) -> str:
    m1: list[int] = (
        core.strt_meta_resize_copy(meta, core.strt_shrink_meta_target(meta))
        if al_truthy(core.strt_should_shrink_meta_p(meta))
        else meta
    )  # !unique
    if al_truthy(core.strt_should_shrink_slab_p(m1, slab)):
        ns: list[int] = core.strt_shrink_slab(m1, slab)  # !unique
        m2: list[int] = core.strt_compact_meta(m1, slab)  # !unique
        return acr_ets__ets_shard_loop_fast(m2, ns, bigs, bfree)
    else:
        return acr_ets__ets_shard_loop_fast(m1, slab, bigs, bfree)

# Reclaim empty side bigs vector if big-live hit 0, then check meta/slab shrink in fast mode.
# local
# !caps: (!io !actors)
# !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec
def acr_ets__str_fast_maybe_shrink(meta: list[int], slab: list[int], bigs: list[str], bfree: list[int]) -> str:
    if al_truthy(core.strt_should_reset_bigs_p(meta, bigs)):
        return acr_ets__str_fast_shrink_core(core.strt_meta_reset_bigs(meta), slab, ([""] * 0), ([0] * 0))
    else:
        return acr_ets__str_fast_shrink_core(meta, slab, bigs, bfree)

# Append inline (<1 KiB) string entry into slab (compact at 1.25x or grow at 1.5x if full), then loop.
# local
# !caps: (!io !actors)
# !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec
def acr_ets__str_fast_write_inline(meta: list[int], slab: list[int], bigs: list[str], bfree: list[int], s: int, key: str, val: str, h31: int, old_bytes: int, is_new: bool) -> str:
    kl = al_len(key)
    vl = al_len(val)
    need = core.strt_entry_need(kl, vl)
    if al_truthy(core.strt_slab_fits_p(meta, slab, need)):
        u = core.strt_used(meta)
        s1: list[int] = core.strt_write_slab_entry(slab, u, key, val)  # !unique
        m1: list[int] = core.strt_meta_write_slot(meta, s, h31, kl, vl, u, need, old_bytes, is_new)  # !unique
        return acr_ets__str_fast_maybe_shrink(m1, s1, bigs, bfree)
    elif al_truthy(core.strt_slab_should_compact_p(meta, slab, need)):
        ns0: list[int] = core.strt_compact_slab(meta, slab, need)  # !unique
        m0: list[int] = core.strt_compact_meta(meta, slab)  # !unique
        u = core.strt_used(m0)
        s1: list[int] = core.strt_write_slab_entry(ns0, u, key, val)  # !unique
        m1: list[int] = core.strt_meta_write_slot(m0, s, h31, kl, vl, u, need, old_bytes, is_new)  # !unique
        return acr_ets__str_fast_maybe_shrink(m1, s1, bigs, bfree)
    else:
        u = core.strt_used(meta)
        ns0: list[int] = core.strt_grow_slab(slab, u, need)  # !unique
        s1: list[int] = core.strt_write_slab_entry(ns0, u, key, val)  # !unique
        m1: list[int] = core.strt_meta_write_slot(meta, s, h31, kl, vl, u, need, old_bytes, is_new)  # !unique
        return acr_ets__str_fast_maybe_shrink(m1, s1, bigs, bfree)

# Append side-arena (>=1 KiB) entry [key][u32 vid] into slab after vid was placed in bigs, then loop.
# local
# !caps: (!io !actors)
# !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec
def acr_ets__str_fast_write_side_slab(meta: list[int], slab: list[int], bigs: list[str], bfree: list[int], s: int, key: str, vid: int, h31: int, old_bytes: int, is_new: bool) -> str:
    kl = al_len(key)
    need = core.strt_entry_need(kl, core.strt_side_thresh())
    if al_truthy(core.strt_slab_fits_p(meta, slab, need)):
        u = core.strt_used(meta)
        s1: list[int] = core.strt_write_slab_side_entry(slab, u, key, vid)  # !unique
        m1: list[int] = core.strt_meta_write_side_slot(meta, s, h31, kl, u, need, old_bytes, is_new)  # !unique
        return acr_ets__ets_shard_loop_fast(m1, s1, bigs, bfree)
    elif al_truthy(core.strt_slab_should_compact_p(meta, slab, need)):
        ns0: list[int] = core.strt_compact_slab(meta, slab, need)  # !unique
        m0: list[int] = core.strt_compact_meta(meta, slab)  # !unique
        u = core.strt_used(m0)
        s1: list[int] = core.strt_write_slab_side_entry(ns0, u, key, vid)  # !unique
        m1: list[int] = core.strt_meta_write_side_slot(m0, s, h31, kl, u, need, old_bytes, is_new)  # !unique
        return acr_ets__ets_shard_loop_fast(m1, s1, bigs, bfree)
    else:
        u = core.strt_used(meta)
        ns0: list[int] = core.strt_grow_slab(slab, u, need)  # !unique
        s1: list[int] = core.strt_write_slab_side_entry(ns0, u, key, vid)  # !unique
        m1: list[int] = core.strt_meta_write_side_slot(meta, s, h31, kl, u, need, old_bytes, is_new)  # !unique
        return acr_ets__ets_shard_loop_fast(m1, s1, bigs, bfree)

# Allocate a side-arena slot in bigs (reusing bfree or growing 1.5x) and write [key][u32 vid] in slab.
# local
# !caps: (!io !actors)
# !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec
def acr_ets__str_fast_write_side(meta: list[int], slab: list[int], bigs: list[str], bfree: list[int], s: int, key: str, val: str, h31: int, old_bytes: int, is_new: bool) -> str:
    bfl = core.strt_bfree_len(meta)
    if (bfl > 0):
        vid = al_vec_ref(bfree, al_wrap((bfl - 1)))
        b1: list[str] = vec_set(bigs, vid, val)  # !unique
        m0: list[int] = core.strt_meta_alloc_big(meta, True)  # !unique
        return acr_ets__str_fast_write_side_slab(m0, slab, b1, bfree, s, key, vid, h31, old_bytes, is_new)
    else:
        vid = core.strt_big_len(meta)
        bcap = al_len(bigs)
        if (vid < bcap):
            b1: list[str] = vec_set(bigs, vid, val)  # !unique
            m0: list[int] = core.strt_meta_alloc_big(meta, None)  # !unique
            return acr_ets__str_fast_write_side_slab(m0, slab, b1, bfree, s, key, vid, h31, old_bytes, is_new)
        else:
            nb: list[str] = core.strt_grow_bigs(bigs)  # !unique
            ncap = al_len(nb)
            nbf: list[int] = core.strt_grow_bfree(bfree, 0, ncap)  # !unique
            b1: list[str] = vec_set(nb, vid, val)  # !unique
            m0: list[int] = core.strt_meta_alloc_big(meta, None)  # !unique
            return acr_ets__str_fast_write_side_slab(m0, slab, b1, nbf, s, key, vid, h31, old_bytes, is_new)

# Execute non-TTL string put: zero-copy side arena for >=1 KiB, compact slab for <1 KiB, atomic cap check.
# local
# !caps: (!io !actors)
# !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec
def acr_ets__str_fast_put(meta: list[int], slab: list[int], bigs: list[str], bfree: list[int], key: str, val: str, from_: Pid[AcrEts__EtsShardReply], ref: int) -> str:
    h31 = acr_ets__str_hash(meta, key)
    r = core.strt_find_slot(meta, slab, key, h31)
    kl = al_len(key)
    vl = al_len(val)
    is_big = al_bool((vl >= core.strt_side_thresh()))
    old_vid = (core.strt_slot_side_vid(meta, slab, r) if (r >= 0) else -1)
    if ((old_vid >= 0) and al_truthy(is_big)):
        send(from_, AcrEts__EtsReplyOk(ref))
        return acr_ets__ets_shard_loop_fast(meta, slab, vec_set(bigs, old_vid, val), bfree)
    elif ((r >= 0) and al_truthy(core.strt_slot_inplace_ok_p(meta, r, vl))):
        send(from_, AcrEts__EtsReplyOk(ref))
        s1: list[int] = core.strt_write_slab_val_inplace(meta, slab, r, val)  # !unique
        m1: list[int] = core.strt_meta_update_inplace(meta, r, h31, vl)  # !unique
        return acr_ets__ets_shard_loop_fast(m1, s1, bigs, bfree)
    elif (((r < 0) and
            al_truthy(core.strt_needs_grow_p(meta)) and
            (not al_truthy(core.strt_can_grow_meta_p(meta)))) or
        (al_truthy(is_big) and (not al_truthy(core.strt_can_alloc_big_p(meta)))) or
        (not al_truthy(core.strt_can_fit_slab_p(meta, slab, core.strt_entry_need(kl, vl))))):
        send(from_, AcrEts__EtsReplyErr(ref, sym("capacity")))
        return acr_ets__ets_shard_loop_fast(meta, slab, bigs, bfree)
    elif (old_vid >= 0):
        send(from_, AcrEts__EtsReplyOk(ref))
        ob = core.strt_slot_entry_bytes(meta, slab, r)
        bfl = core.strt_bfree_len(meta)
        b1: list[str] = vec_set(bigs, old_vid, "")  # !unique
        bf1: list[int] = i32_vec_set(bfree, bfl, old_vid)  # !unique
        m0: list[int] = core.strt_meta_free_big(meta)  # !unique
        return acr_ets__str_fast_write_inline(m0, slab, b1, bf1, r, key, val, h31, ob, None)
    elif (r >= 0):
        send(from_, AcrEts__EtsReplyOk(ref))
        ob = core.strt_slot_entry_bytes(meta, slab, r)
        if al_truthy(is_big):
            return acr_ets__str_fast_write_side(meta, slab, bigs, bfree, r, key, val, h31, ob, None)
        else:
            return acr_ets__str_fast_write_inline(meta, slab, bigs, bfree, r, key, val, h31, ob, None)
    elif al_truthy(core.strt_needs_grow_p(meta)):
        send(from_, AcrEts__EtsReplyOk(ref))
        m1: list[int] = core.strt_meta_grow_copy(meta)  # !unique
        s2 = al_wrap((-1 - core.strt_find_slot(m1, slab, key, h31)))
        if al_truthy(is_big):
            return acr_ets__str_fast_write_side(m1, slab, bigs, bfree, s2, key, val, h31, 0, True)
        else:
            return acr_ets__str_fast_write_inline(m1, slab, bigs, bfree, s2, key, val, h31, 0, True)
    else:
        send(from_, AcrEts__EtsReplyOk(ref))
        s2 = al_wrap((-1 - r))
        if al_truthy(is_big):
            return acr_ets__str_fast_write_side(meta, slab, bigs, bfree, s2, key, val, h31, 0, True)
        else:
            return acr_ets__str_fast_write_inline(meta, slab, bigs, bfree, s2, key, val, h31, 0, True)

# Execute non-TTL string counter update atomically with capacity pre-check and loop.
# local
# !caps: (!io !actors)
# !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec
def acr_ets__str_fast_counter(meta: list[int], slab: list[int], bigs: list[str], bfree: list[int], key: str, delta: int, from_: Pid[AcrEts__EtsShardReply], ref: int) -> str:
    h31 = acr_ets__str_hash(meta, key)
    r = core.strt_find_slot(meta, slab, key, h31)
    cur_text = (core.strt_slot_val_at(meta, slab, bigs, r) if (r >= 0) else None)
    res = core.ets_counter_add(cur_text, delta)
    if symbolp(res):
        send(from_, AcrEts__EtsReplyErr(ref, res))
        return acr_ets__ets_shard_loop_fast(meta, slab, bigs, bfree)
    else:
        nv: int = res
        ns = str(nv)
        kl = al_len(key)
        vl = al_len(ns)
        old_vid = (core.strt_slot_side_vid(meta, slab, r) if (r >= 0) else -1)
        if ((r >= 0) and al_truthy(core.strt_slot_inplace_ok_p(meta, r, vl))):
            send(from_, AcrEts__EtsReplyInt(ref, nv))
            s1: list[int] = core.strt_write_slab_val_inplace(meta, slab, r, ns)  # !unique
            m1: list[int] = core.strt_meta_update_inplace(meta, r, h31, vl)  # !unique
            return acr_ets__ets_shard_loop_fast(m1, s1, bigs, bfree)
        elif (((r < 0) and
                al_truthy(core.strt_needs_grow_p(meta)) and
                (not al_truthy(core.strt_can_grow_meta_p(meta)))) or
            (not al_truthy(core.strt_can_fit_slab_p(meta, slab, core.strt_entry_need(kl, vl))))):
            send(from_, AcrEts__EtsReplyErr(ref, sym("capacity")))
            return acr_ets__ets_shard_loop_fast(meta, slab, bigs, bfree)
        elif (old_vid >= 0):
            send(from_, AcrEts__EtsReplyInt(ref, nv))
            ob = core.strt_slot_entry_bytes(meta, slab, r)
            bfl = core.strt_bfree_len(meta)
            b1: list[str] = vec_set(bigs, old_vid, "")  # !unique
            bf1: list[int] = i32_vec_set(bfree, bfl, old_vid)  # !unique
            m0: list[int] = core.strt_meta_free_big(meta)  # !unique
            return acr_ets__str_fast_write_inline(m0, slab, b1, bf1, r, key, ns, h31, ob, None)
        elif (r >= 0):
            send(from_, AcrEts__EtsReplyInt(ref, nv))
            ob = core.strt_slot_entry_bytes(meta, slab, r)
            return acr_ets__str_fast_write_inline(meta, slab, bigs, bfree, r, key, ns, h31, ob, None)
        elif al_truthy(core.strt_needs_grow_p(meta)):
            send(from_, AcrEts__EtsReplyInt(ref, nv))
            m1: list[int] = core.strt_meta_grow_copy(meta)  # !unique
            s2 = al_wrap((-1 - core.strt_find_slot(m1, slab, key, h31)))
            return acr_ets__str_fast_write_inline(m1, slab, bigs, bfree, s2, key, ns, h31, 0, True)
        else:
            send(from_, AcrEts__EtsReplyInt(ref, nv))
            return acr_ets__str_fast_write_inline(meta, slab, bigs, bfree, al_wrap((-1 - r)), key, ns, h31, 0, True)

# Delete string key in fast mode, releasing any side large value and auto-shrinking sparse arenas.
# local
# !caps: (!io !actors)
# !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec
def acr_ets__str_fast_del(meta: list[int], slab: list[int], bigs: list[str], bfree: list[int], key: str, from_: Pid[AcrEts__EtsShardReply], ref: int) -> str:
    hole = core.strt_find_slot(meta, slab, key, acr_ets__str_hash(meta, key))
    send(from_, AcrEts__EtsReplyOk(ref))
    if (hole < 0):
        return acr_ets__ets_shard_loop_fast(meta, slab, bigs, bfree)
    else:
        vid = core.strt_slot_side_vid(meta, slab, hole)
        if (vid >= 0):
            bfl = core.strt_bfree_len(meta)
            b1: list[str] = vec_set(bigs, vid, "")  # !unique
            bf1: list[int] = i32_vec_set(bfree, bfl, vid)  # !unique
            m0: list[int] = core.strt_meta_free_big(meta)  # !unique
            m1: list[int] = core.strt_del_slot(m0, slab, hole)  # !unique
            return acr_ets__str_fast_maybe_shrink(m1, slab, b1, bf1)
        else:
            return acr_ets__str_fast_maybe_shrink(core.strt_del_slot(meta, slab, hole), slab, bigs, bfree)

# Write one side-val batch item in fast mode into slab and continue batch.
# local
# !caps: (!io !actors)
# !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec
def acr_ets__str_fast_pm_side_slab(meta: list[int], slab: list[int], bigs: list[str], bfree: list[int], slot: int, key: str, vid: int, h31: int, ob: int, is_new: bool, rest: list[tuple[str, str]], from_: Pid[AcrEts__EtsShardReply], ref: int) -> str:
    kl = al_len(key)
    need = core.strt_entry_need(kl, core.strt_side_thresh())
    if al_truthy(core.strt_slab_fits_p(meta, slab, need)):
        u = core.strt_used(meta)
        s1: list[int] = core.strt_write_slab_side_entry(slab, u, key, vid)  # !unique
        m1: list[int] = core.strt_meta_write_side_slot(meta, slot, h31, kl, u, need, ob, is_new)  # !unique
        return acr_ets__str_fast_put_many(m1, s1, bigs, bfree, rest, from_, ref)
    elif al_truthy(core.strt_slab_should_compact_p(meta, slab, need)):
        ns0: list[int] = core.strt_compact_slab(meta, slab, need)  # !unique
        m0: list[int] = core.strt_compact_meta(meta, slab)  # !unique
        u = core.strt_used(m0)
        s1: list[int] = core.strt_write_slab_side_entry(ns0, u, key, vid)  # !unique
        m1: list[int] = core.strt_meta_write_side_slot(m0, slot, h31, kl, u, need, ob, is_new)  # !unique
        return acr_ets__str_fast_put_many(m1, s1, bigs, bfree, rest, from_, ref)
    else:
        u = core.strt_used(meta)
        ns0: list[int] = core.strt_grow_slab(slab, u, need)  # !unique
        s1: list[int] = core.strt_write_slab_side_entry(ns0, u, key, vid)  # !unique
        m1: list[int] = core.strt_meta_write_side_slot(meta, slot, h31, kl, u, need, ob, is_new)  # !unique
        return acr_ets__str_fast_put_many(m1, s1, bigs, bfree, rest, from_, ref)

# Write one inline batch item in fast mode into slab and continue batch.
# local
# !caps: (!io !actors)
# !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec
def acr_ets__str_fast_pm_inline(meta: list[int], slab: list[int], bigs: list[str], bfree: list[int], slot: int, key: str, val: str, h31: int, ob: int, is_new: bool, rest: list[tuple[str, str]], from_: Pid[AcrEts__EtsShardReply], ref: int) -> str:
    kl = al_len(key)
    vl = al_len(val)
    need = core.strt_entry_need(kl, vl)
    if al_truthy(core.strt_slab_fits_p(meta, slab, need)):
        u = core.strt_used(meta)
        s1: list[int] = core.strt_write_slab_entry(slab, u, key, val)  # !unique
        m1: list[int] = core.strt_meta_write_slot(meta, slot, h31, kl, vl, u, need, ob, is_new)  # !unique
        return acr_ets__str_fast_put_many(m1, s1, bigs, bfree, rest, from_, ref)
    elif al_truthy(core.strt_slab_should_compact_p(meta, slab, need)):
        ns0: list[int] = core.strt_compact_slab(meta, slab, need)  # !unique
        m0: list[int] = core.strt_compact_meta(meta, slab)  # !unique
        u = core.strt_used(m0)
        s1: list[int] = core.strt_write_slab_entry(ns0, u, key, val)  # !unique
        m1: list[int] = core.strt_meta_write_slot(m0, slot, h31, kl, vl, u, need, ob, is_new)  # !unique
        return acr_ets__str_fast_put_many(m1, s1, bigs, bfree, rest, from_, ref)
    else:
        u = core.strt_used(meta)
        ns0: list[int] = core.strt_grow_slab(slab, u, need)  # !unique
        s1: list[int] = core.strt_write_slab_entry(ns0, u, key, val)  # !unique
        m1: list[int] = core.strt_meta_write_slot(meta, slot, h31, kl, vl, u, need, ob, is_new)  # !unique
        return acr_ets__str_fast_put_many(m1, s1, bigs, bfree, rest, from_, ref)

# Apply one validated ordered batch of string writes in non-TTL fast mode, then reply Ok.
# local
# !caps: (!io !actors)
# !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec
def acr_ets__str_fast_put_many(meta: list[int], slab: list[int], bigs: list[str], bfree: list[int], entries: list[tuple[str, str]], from_: Pid[AcrEts__EtsShardReply], ref: int) -> str:
    if (entries is None):
        send(from_, AcrEts__EtsReplyOk(ref))
        return acr_ets__str_fast_maybe_shrink(meta, slab, bigs, bfree)
    else:
        entry = head(entries)
        rest = tail(entries)
        key = head(entry)
        val = tail(entry)
        kl = al_len(key)
        vl = al_len(val)
        is_big = al_bool((vl >= core.strt_side_thresh()))
        h31 = acr_ets__str_hash(meta, key)
        r = core.strt_find_slot(meta, slab, key, h31)
        old_vid = (core.strt_slot_side_vid(meta, slab, r) if (r >= 0) else -1)
        if ((old_vid >= 0) and al_truthy(is_big)):
            return acr_ets__str_fast_put_many(meta, slab, vec_set(bigs, old_vid, val), bfree, rest, from_, ref)
        elif ((r >= 0) and al_truthy(core.strt_slot_inplace_ok_p(meta, r, vl))):
            s1: list[int] = core.strt_write_slab_val_inplace(meta, slab, r, val)  # !unique
            m1: list[int] = core.strt_meta_update_inplace(meta, r, h31, vl)  # !unique
            return acr_ets__str_fast_put_many(m1, s1, bigs, bfree, rest, from_, ref)
        elif ((r < 0) and al_truthy(core.strt_needs_grow_p(meta))):
            if (not al_truthy(core.strt_can_grow_meta_p(meta))):
                send(from_, AcrEts__EtsReplyErr(ref, sym("capacity")))
                return acr_ets__ets_shard_loop_fast(meta, slab, bigs, bfree)
            else:
                return acr_ets__str_fast_put_many(core.strt_meta_grow_copy(meta), slab, bigs, bfree, entries, from_, ref)
        elif ((al_truthy(is_big) and (not al_truthy(core.strt_can_alloc_big_p(meta)))) or
            (not al_truthy(core.strt_can_fit_slab_p(meta, slab, core.strt_entry_need(kl, vl))))):
            send(from_, AcrEts__EtsReplyErr(ref, sym("capacity")))
            return acr_ets__ets_shard_loop_fast(meta, slab, bigs, bfree)
        elif (old_vid >= 0):
            ob = core.strt_slot_entry_bytes(meta, slab, r)
            bfl = core.strt_bfree_len(meta)
            b1: list[str] = vec_set(bigs, old_vid, "")  # !unique
            bf1: list[int] = i32_vec_set(bfree, bfl, old_vid)  # !unique
            m0: list[int] = core.strt_meta_free_big(meta)  # !unique
            return acr_ets__str_fast_pm_inline(m0, slab, b1, bf1, r, key, val, h31, ob, None, rest, from_, ref)
        elif al_truthy(is_big):
            is_new = al_bool((r < 0))
            slot = (al_wrap((-1 - r)) if al_truthy(is_new) else r)
            ob = (0 if al_truthy(is_new) else core.strt_slot_entry_bytes(meta, slab, slot))
            bfl = core.strt_bfree_len(meta)
            if (bfl > 0):
                vid = al_vec_ref(bfree, al_wrap((bfl - 1)))
                b1: list[str] = vec_set(bigs, vid, val)  # !unique
                m0: list[int] = core.strt_meta_alloc_big(meta, True)  # !unique
                return acr_ets__str_fast_pm_side_slab(m0, slab, b1, bfree, slot, key, vid, h31, ob, is_new, rest, from_, ref)
            else:
                vid = core.strt_big_len(meta)
                bcap = al_len(bigs)
                if (vid < bcap):
                    b1: list[str] = vec_set(bigs, vid, val)  # !unique
                    m0: list[int] = core.strt_meta_alloc_big(meta, None)  # !unique
                    return acr_ets__str_fast_pm_side_slab(m0, slab, b1, bfree, slot, key, vid, h31, ob, is_new, rest, from_, ref)
                else:
                    nb: list[str] = core.strt_grow_bigs(bigs)  # !unique
                    ncap = al_len(nb)
                    nbf: list[int] = core.strt_grow_bfree(bfree, 0, ncap)  # !unique
                    b1: list[str] = vec_set(nb, vid, val)  # !unique
                    m0: list[int] = core.strt_meta_alloc_big(meta, None)  # !unique
                    return acr_ets__str_fast_pm_side_slab(m0, slab, b1, nbf, slot, key, vid, h31, ob, is_new, rest, from_, ref)
        else:
            is_new = al_bool((r < 0))
            slot = (al_wrap((-1 - r)) if al_truthy(is_new) else r)
            ob = (0 if al_truthy(is_new) else core.strt_slot_entry_bytes(meta, slab, slot))
            return acr_ets__str_fast_pm_inline(meta, slab, bigs, bfree, slot, key, val, h31, ob, is_new, rest, from_, ref)

# Zero-TTL-overhead string shard TCO loop; promotes seamlessly to TTL mode on first EtsCmdPutTtl.
# local
# !caps: (!io !actors)
# !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec
def acr_ets__ets_shard_loop_fast(meta: list[int], slab: list[int], bigs: list[str], bfree: list[int]) -> str:
    __xar_msg = recv()  # recv-match
    match __xar_msg:
        case AcrEts__EtsCmdGet(key, from_, ref_2, dl):
            if al_truthy(acr_ets__ets_expired_p(dl)):
                None
            elif (not stringp(key)):
                send(from_, AcrEts__EtsReplyErr(ref_2, sym("badarg")))
            else:
                send(
                    from_,
                    AcrEts__EtsReplyVal(ref_2, core.strt_get(meta, slab, bigs, key, acr_ets__str_hash(meta, key)))
                )
            return acr_ets__ets_shard_loop_fast(meta, slab, bigs, bfree)
        case AcrEts__EtsCmdPut(key, val, from_, ref_2, dl):
            if al_truthy(acr_ets__ets_expired_p(dl)):
                return acr_ets__ets_shard_loop_fast(meta, slab, bigs, bfree)
            elif (not (stringp(key) and stringp(val))):
                send(from_, AcrEts__EtsReplyErr(ref_2, sym("badarg")))
                return acr_ets__ets_shard_loop_fast(meta, slab, bigs, bfree)
            else:
                return acr_ets__str_fast_put(meta, slab, bigs, bfree, key, val, from_, ref_2)
        case AcrEts__EtsCmdHas(key, from_, ref_2, dl):
            if al_truthy(acr_ets__ets_expired_p(dl)):
                None
            elif (not stringp(key)):
                send(from_, AcrEts__EtsReplyErr(ref_2, sym("badarg")))
            else:
                send(
                    from_,
                    AcrEts__EtsReplyBool(ref_2, core.strt_has(meta, slab, key, acr_ets__str_hash(meta, key)))
                )
            return acr_ets__ets_shard_loop_fast(meta, slab, bigs, bfree)
        case AcrEts__EtsCmdDel(key, from_, ref_2, dl):
            if al_truthy(acr_ets__ets_expired_p(dl)):
                return acr_ets__ets_shard_loop_fast(meta, slab, bigs, bfree)
            elif (not stringp(key)):
                send(from_, AcrEts__EtsReplyErr(ref_2, sym("badarg")))
                return acr_ets__ets_shard_loop_fast(meta, slab, bigs, bfree)
            else:
                return acr_ets__str_fast_del(meta, slab, bigs, bfree, key, from_, ref_2)
        case AcrEts__EtsCmdPutMany(entries, from_, ref_2, dl):
            if al_truthy(acr_ets__ets_expired_p(dl)):
                return acr_ets__ets_shard_loop_fast(meta, slab, bigs, bfree)
            elif (not al_truthy(acr_ets__ets_valid_entries_p(entries))):
                send(from_, AcrEts__EtsReplyErr(ref_2, sym("badarg")))
                return acr_ets__ets_shard_loop_fast(meta, slab, bigs, bfree)
            else:
                return acr_ets__str_fast_put_many(meta, slab, bigs, bfree, entries, from_, ref_2)
        case AcrEts__EtsCmdGetMany(keys, from_, ref_2, dl):
            if al_truthy(acr_ets__ets_expired_p(dl)):
                None
            elif (not al_truthy(acr_ets__ets_valid_keys_p(keys))):
                send(from_, AcrEts__EtsReplyErr(ref_2, sym("badarg")))
            else:
                send(from_, AcrEts__EtsReplyMany(ref_2, core.strt_read_many(meta, slab, bigs, keys, None)))
            return acr_ets__ets_shard_loop_fast(meta, slab, bigs, bfree)
        case AcrEts__EtsCmdUpdateCounter(key, delta, from_, ref_2, dl):
            if al_truthy(acr_ets__ets_expired_p(dl)):
                return acr_ets__ets_shard_loop_fast(meta, slab, bigs, bfree)
            elif (not stringp(key)):
                send(from_, AcrEts__EtsReplyErr(ref_2, sym("badarg")))
                return acr_ets__ets_shard_loop_fast(meta, slab, bigs, bfree)
            else:
                return acr_ets__str_fast_counter(meta, slab, bigs, bfree, key, delta, from_, ref_2)
        case AcrEts__EtsCmdSize(from_, ref_2, dl):
            if al_truthy(acr_ets__ets_expired_p(dl)):
                None
            else:
                send(from_, AcrEts__EtsReplyInt(ref_2, core.strt_size(meta)))
            return acr_ets__ets_shard_loop_fast(meta, slab, bigs, bfree)
        case AcrEts__EtsCmdKeys(from_, ref_2, dl):
            if al_truthy(acr_ets__ets_expired_p(dl)):
                None
            else:
                send(from_, AcrEts__EtsReplyKeys(ref_2, core.strt_keys(meta, slab)))
            return acr_ets__ets_shard_loop_fast(meta, slab, bigs, bfree)
        case AcrEts__EtsCmdTtl(key, from_, ref_2, dl):
            if al_truthy(acr_ets__ets_expired_p(dl)):
                None
            elif (not stringp(key)):
                send(from_, AcrEts__EtsReplyErr(ref_2, sym("badarg")))
            else:
                hit = core.strt_has(meta, slab, key, acr_ets__str_hash(meta, key))
                send(from_, AcrEts__EtsReplyInt(ref_2, (-1 if al_truthy(hit) else -2)))
            return acr_ets__ets_shard_loop_fast(meta, slab, bigs, bfree)
        case AcrEts__EtsCmdExpireNow(from_, ref_2, dl):
            if al_truthy(acr_ets__ets_expired_p(dl)):
                None
            else:
                send(from_, AcrEts__EtsReplyInt(ref_2, 0))
            return acr_ets__ets_shard_loop_fast(meta, slab, bigs, bfree)
        case AcrEts__EtsCmdPutTtl(key, val, ttl_ms, from_, ref_2, dl):
            if al_truthy(acr_ets__ets_expired_p(dl)):
                return acr_ets__ets_shard_loop_fast(meta, slab, bigs, bfree)
            elif (not (stringp(key) and stringp(val))):
                send(from_, AcrEts__EtsReplyErr(ref_2, sym("badarg")))
                return acr_ets__ets_shard_loop_fast(meta, slab, bigs, bfree)
            elif (ttl_ms <= 0):
                return acr_ets__str_fast_del(meta, slab, bigs, bfree, key, from_, ref_2)
            else:
                nms = al_wrap((sys_time_ns() // 1000000))
                cap = core.strt_cap(meta)
                return acr_ets__str_ttl_put(meta, slab, bigs, bfree, ([-1] * cap), wh.wheel_new(nms, 16), key, val, True, acr_ets__ets_calc_exp(nms, ttl_ms), from_, ref_2)
        case AcrEts__EtsCmdStop():
            return sym("stopped")
        case _:
            return acr_ets__ets_shard_loop_fast(meta, slab, bigs, bfree)

# Shrink meta (remapping tn/w) and/or slab in TTL mode if occupancy fell below hysteresis thresholds.
# local
# !caps: (!io !actors)
# !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec
def acr_ets__str_ttl_shrink_core(meta: list[int], slab: list[int], bigs: list[str], bfree: list[int], tn: list[int], w: list[int]) -> str:
    if al_truthy(core.strt_should_shrink_meta_p(meta)):
        ocap = core.strt_cap(meta)
        ncap = core.strt_shrink_meta_target(meta)
        nm: list[int] = core.strt_meta_resize_copy(meta, ncap)  # !unique
        ntn: list[int] = core.strt_remap_tnodes(meta, nm, tn, ([-1] * ncap), 0, ocap)  # !unique
        nw: list[int] = core.strt_remap_wheel(meta, nm, tn, w, 0, ocap)  # !unique
        if al_truthy(core.strt_should_shrink_slab_p(nm, slab)):
            ns: list[int] = core.strt_shrink_slab(nm, slab)  # !unique
            nm2: list[int] = core.strt_compact_meta(nm, slab)  # !unique
            return acr_ets__ets_shard_loop_ttl(nm2, ns, bigs, bfree, ntn, nw)
        else:
            return acr_ets__ets_shard_loop_ttl(nm, slab, bigs, bfree, ntn, nw)
    elif al_truthy(core.strt_should_shrink_slab_p(meta, slab)):
        ns: list[int] = core.strt_shrink_slab(meta, slab)  # !unique
        m2: list[int] = core.strt_compact_meta(meta, slab)  # !unique
        return acr_ets__ets_shard_loop_ttl(m2, ns, bigs, bfree, tn, w)
    else:
        return acr_ets__ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w)

# Reclaim empty side bigs vector if big-live hit 0, then check meta/slab shrink in TTL mode.
# local
# !caps: (!io !actors)
# !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec
def acr_ets__str_ttl_maybe_shrink(meta: list[int], slab: list[int], bigs: list[str], bfree: list[int], tn: list[int], w: list[int]) -> str:
    if al_truthy(core.strt_should_reset_bigs_p(meta, bigs)):
        return acr_ets__str_ttl_shrink_core(core.strt_meta_reset_bigs(meta), slab, ([""] * 0), ([0] * 0), tn, w)
    else:
        return acr_ets__str_ttl_shrink_core(meta, slab, bigs, bfree, tn, w)

# After draining expired TTL entries, shrink sparse arenas before dispatching cmd.
# local
# !caps: (!io !actors)
# !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec
def acr_ets__str_ttl_drain_done(meta: list[int], slab: list[int], bigs: list[str], bfree: list[int], tn: list[int], w: list[int], cmd: AcrEts__EtsShardCmd, now_ns: int, now_ms: int, evicted: int) -> str:
    rst = core.strt_should_reset_bigs_p(meta, bigs)
    m0: list[int] = (core.strt_meta_reset_bigs(meta) if al_truthy(rst) else meta)  # !unique
    b0: list[str] = (([""] * 0) if al_truthy(rst) else bigs)  # !unique
    bf0: list[int] = (([0] * 0) if al_truthy(rst) else bfree)  # !unique
    if al_truthy(core.strt_should_shrink_meta_p(m0)):
        ocap = core.strt_cap(m0)
        ncap = core.strt_shrink_meta_target(m0)
        nm: list[int] = core.strt_meta_resize_copy(m0, ncap)  # !unique
        ntn: list[int] = core.strt_remap_tnodes(m0, nm, tn, ([-1] * ncap), 0, ocap)  # !unique
        nw: list[int] = core.strt_remap_wheel(m0, nm, tn, w, 0, ocap)  # !unique
        if al_truthy(core.strt_should_shrink_slab_p(nm, slab)):
            ns: list[int] = core.strt_shrink_slab(nm, slab)  # !unique
            nm2: list[int] = core.strt_compact_meta(nm, slab)  # !unique
            return acr_ets__str_ttl_dispatch(nm2, ns, b0, bf0, ntn, nw, cmd, now_ns, now_ms, evicted)
        else:
            return acr_ets__str_ttl_dispatch(nm, slab, b0, bf0, ntn, nw, cmd, now_ns, now_ms, evicted)
    elif al_truthy(core.strt_should_shrink_slab_p(m0, slab)):
        ns: list[int] = core.strt_shrink_slab(m0, slab)  # !unique
        m2: list[int] = core.strt_compact_meta(m0, slab)  # !unique
        return acr_ets__str_ttl_dispatch(m2, ns, b0, bf0, tn, w, cmd, now_ns, now_ms, evicted)
    else:
        return acr_ets__str_ttl_dispatch(m0, slab, b0, bf0, tn, w, cmd, now_ns, now_ms, evicted)

# Drain all due entries from wheel W-EXP-HEAD via 3-pass backward-shift (freeing side bigs), then dispatch.
# local
# !caps: (!io !actors)
# !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec
def acr_ets__str_ttl_drain(meta: list[int], slab: list[int], bigs: list[str], bfree: list[int], tn: list[int], w: list[int], cmd: AcrEts__EtsShardCmd, now_ns: int, now_ms: int, evicted: int) -> str:
    if (wh.wheel_exp_head(w) < 0):
        return acr_ets__str_ttl_drain_done(meta, slab, bigs, bfree, tn, w, cmd, now_ns, now_ms, evicted)
    else:
        w1: list[int] = wh.wheel_pop_expired(w)  # !unique
        hole = wh.wheel_ret0(w1)
        if ((hole < 0) or (hole >= core.strt_cap(meta))):
            return acr_ets__str_ttl_drain(meta, slab, bigs, bfree, tn, w1, cmd, now_ns, now_ms, evicted)
        else:
            vid = core.strt_slot_side_vid(meta, slab, hole)
            tn0: list[int] = i32_vec_set(tn, hole, -1)  # !unique
            w2: list[int] = core.strt_shift_wheel(meta, tn0, w1, hole)  # !unique
            tn1: list[int] = core.strt_shift_tnodes(meta, tn0, hole)  # !unique
            if (vid >= 0):
                bfl = core.strt_bfree_len(meta)
                b1: list[str] = vec_set(bigs, vid, "")  # !unique
                bf1: list[int] = i32_vec_set(bfree, bfl, vid)  # !unique
                m0: list[int] = core.strt_meta_free_big(meta)  # !unique
                m1: list[int] = core.strt_del_slot(m0, slab, hole)  # !unique
                return acr_ets__str_ttl_drain(m1, slab, b1, bf1, tn1, w2, cmd, now_ns, now_ms, al_wrap((evicted + 1)))
            else:
                return acr_ets__str_ttl_drain(core.strt_del_slot(meta, slab, hole), slab, bigs, bfree, tn1, w2, cmd, now_ns, now_ms, al_wrap((evicted + 1)))

# Schedule or cancel wheel node for slot s after a TTL-mode string write, then loop.
# local
# !caps: (!io !actors)
# !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec
def acr_ets__str_ttl_finish_link(meta: list[int], slab: list[int], bigs: list[str], bfree: list[int], tn: list[int], w: list[int], s: int, with_ttl: bool, exp_ms: int) -> str:
    old_nid = al_vec_ref(tn, s)
    if al_truthy(with_ttl):
        w1: list[int] = wh.wheel_schedule(w, old_nid, s, exp_ms)  # !unique
        tn1: list[int] = i32_vec_set(tn, s, wh.wheel_ret0(w1))  # !unique
        return acr_ets__str_ttl_maybe_shrink(meta, slab, bigs, bfree, tn1, w1)
    elif (old_nid >= 0):
        w1: list[int] = wh.wheel_cancel(w, old_nid)  # !unique
        tn1: list[int] = i32_vec_set(tn, s, -1)  # !unique
        return acr_ets__str_ttl_maybe_shrink(meta, slab, bigs, bfree, tn1, w1)
    else:
        return acr_ets__str_ttl_maybe_shrink(meta, slab, bigs, bfree, tn, w)

# Append inline string entry in TTL mode and finish wheel scheduling (or preserve TTL for counters).
# local
# !caps: (!io !actors)
# !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec
def acr_ets__str_ttl_write_inline(meta: list[int], slab: list[int], bigs: list[str], bfree: list[int], tn: list[int], w: list[int], s: int, key: str, val: str, h31: int, old_bytes: int, is_new: bool, with_ttl: bool, exp_ms: int, preserve_ttl: bool) -> str:
    kl = al_len(key)
    vl = al_len(val)
    need = core.strt_entry_need(kl, vl)
    if al_truthy(core.strt_slab_fits_p(meta, slab, need)):
        u = core.strt_used(meta)
        s1: list[int] = core.strt_write_slab_entry(slab, u, key, val)  # !unique
        m1: list[int] = core.strt_meta_write_slot(meta, s, h31, kl, vl, u, need, old_bytes, is_new)  # !unique
        if al_truthy(preserve_ttl):
            return acr_ets__str_ttl_maybe_shrink(m1, s1, bigs, bfree, tn, w)
        else:
            return acr_ets__str_ttl_finish_link(m1, s1, bigs, bfree, tn, w, s, with_ttl, exp_ms)
    elif al_truthy(core.strt_slab_should_compact_p(meta, slab, need)):
        ns0: list[int] = core.strt_compact_slab(meta, slab, need)  # !unique
        m0: list[int] = core.strt_compact_meta(meta, slab)  # !unique
        u = core.strt_used(m0)
        s1: list[int] = core.strt_write_slab_entry(ns0, u, key, val)  # !unique
        m1: list[int] = core.strt_meta_write_slot(m0, s, h31, kl, vl, u, need, old_bytes, is_new)  # !unique
        if al_truthy(preserve_ttl):
            return acr_ets__str_ttl_maybe_shrink(m1, s1, bigs, bfree, tn, w)
        else:
            return acr_ets__str_ttl_finish_link(m1, s1, bigs, bfree, tn, w, s, with_ttl, exp_ms)
    else:
        u = core.strt_used(meta)
        ns0: list[int] = core.strt_grow_slab(slab, u, need)  # !unique
        s1: list[int] = core.strt_write_slab_entry(ns0, u, key, val)  # !unique
        m1: list[int] = core.strt_meta_write_slot(meta, s, h31, kl, vl, u, need, old_bytes, is_new)  # !unique
        if al_truthy(preserve_ttl):
            return acr_ets__str_ttl_maybe_shrink(m1, s1, bigs, bfree, tn, w)
        else:
            return acr_ets__str_ttl_finish_link(m1, s1, bigs, bfree, tn, w, s, with_ttl, exp_ms)

# Append side-arena (>=1 KiB) entry [key][u32 vid] into slab in TTL mode, then finish wheel link.
# local
# !caps: (!io !actors)
# !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec
def acr_ets__str_ttl_write_side_slab(meta: list[int], slab: list[int], bigs: list[str], bfree: list[int], tn: list[int], w: list[int], s: int, key: str, vid: int, h31: int, old_bytes: int, is_new: bool, with_ttl: bool, exp_ms: int) -> str:
    kl = al_len(key)
    need = core.strt_entry_need(kl, core.strt_side_thresh())
    if al_truthy(core.strt_slab_fits_p(meta, slab, need)):
        u = core.strt_used(meta)
        s1: list[int] = core.strt_write_slab_side_entry(slab, u, key, vid)  # !unique
        m1: list[int] = core.strt_meta_write_side_slot(meta, s, h31, kl, u, need, old_bytes, is_new)  # !unique
        return acr_ets__str_ttl_finish_link(m1, s1, bigs, bfree, tn, w, s, with_ttl, exp_ms)
    elif al_truthy(core.strt_slab_should_compact_p(meta, slab, need)):
        ns0: list[int] = core.strt_compact_slab(meta, slab, need)  # !unique
        m0: list[int] = core.strt_compact_meta(meta, slab)  # !unique
        u = core.strt_used(m0)
        s1: list[int] = core.strt_write_slab_side_entry(ns0, u, key, vid)  # !unique
        m1: list[int] = core.strt_meta_write_side_slot(m0, s, h31, kl, u, need, old_bytes, is_new)  # !unique
        return acr_ets__str_ttl_finish_link(m1, s1, bigs, bfree, tn, w, s, with_ttl, exp_ms)
    else:
        u = core.strt_used(meta)
        ns0: list[int] = core.strt_grow_slab(slab, u, need)  # !unique
        s1: list[int] = core.strt_write_slab_side_entry(ns0, u, key, vid)  # !unique
        m1: list[int] = core.strt_meta_write_side_slot(meta, s, h31, kl, u, need, old_bytes, is_new)  # !unique
        return acr_ets__str_ttl_finish_link(m1, s1, bigs, bfree, tn, w, s, with_ttl, exp_ms)

# Allocate a side-arena slot in TTL mode and write [key][u32 vid] into slab.
# local
# !caps: (!io !actors)
# !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec
def acr_ets__str_ttl_write_side(meta: list[int], slab: list[int], bigs: list[str], bfree: list[int], tn: list[int], w: list[int], s: int, key: str, val: str, h31: int, old_bytes: int, is_new: bool, with_ttl: bool, exp_ms: int) -> str:
    bfl = core.strt_bfree_len(meta)
    if (bfl > 0):
        vid = al_vec_ref(bfree, al_wrap((bfl - 1)))
        b1: list[str] = vec_set(bigs, vid, val)  # !unique
        m0: list[int] = core.strt_meta_alloc_big(meta, True)  # !unique
        return acr_ets__str_ttl_write_side_slab(m0, slab, b1, bfree, tn, w, s, key, vid, h31, old_bytes, is_new, with_ttl, exp_ms)
    else:
        vid = core.strt_big_len(meta)
        bcap = al_len(bigs)
        if (vid < bcap):
            b1: list[str] = vec_set(bigs, vid, val)  # !unique
            m0: list[int] = core.strt_meta_alloc_big(meta, None)  # !unique
            return acr_ets__str_ttl_write_side_slab(m0, slab, b1, bfree, tn, w, s, key, vid, h31, old_bytes, is_new, with_ttl, exp_ms)
        else:
            nb: list[str] = core.strt_grow_bigs(bigs)  # !unique
            ncap = al_len(nb)
            nbf: list[int] = core.strt_grow_bfree(bfree, 0, ncap)  # !unique
            b1: list[str] = vec_set(nb, vid, val)  # !unique
            m0: list[int] = core.strt_meta_alloc_big(meta, None)  # !unique
            return acr_ets__str_ttl_write_side_slab(m0, slab, b1, nbf, tn, w, s, key, vid, h31, old_bytes, is_new, with_ttl, exp_ms)

# Put or put-ttl in TTL mode with atomic capacity pre-check, zero-copy side arena, and 2x growth/remap.
# local
# !caps: (!io !actors)
# !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec
def acr_ets__str_ttl_put(meta: list[int], slab: list[int], bigs: list[str], bfree: list[int], tn: list[int], w: list[int], key: str, val: str, with_ttl: bool, exp_ms: int, from_: Pid[AcrEts__EtsShardReply], ref: int) -> str:
    h31 = acr_ets__str_hash(meta, key)
    r = core.strt_find_slot(meta, slab, key, h31)
    kl = al_len(key)
    vl = al_len(val)
    is_big = al_bool((vl >= core.strt_side_thresh()))
    old_vid = (core.strt_slot_side_vid(meta, slab, r) if (r >= 0) else -1)
    needs_wn = ((al_bool((r < 0)) or al_bool((al_vec_ref(tn, r) < 0))) if al_truthy(with_ttl) else None)
    inpl = (core.strt_slot_inplace_ok_p(meta, r, vl) if (r >= 0) else None)
    if (al_truthy(needs_wn) and (not al_truthy(wh.wheel_can_alloc_p(w)))):
        send(from_, AcrEts__EtsReplyErr(ref, sym("capacity")))
        return acr_ets__ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w)
    elif ((old_vid >= 0) and al_truthy(is_big)):
        send(from_, AcrEts__EtsReplyOk(ref))
        return acr_ets__str_ttl_finish_link(meta, slab, vec_set(bigs, old_vid, val), bfree, tn, w, r, with_ttl, exp_ms)
    elif al_truthy(inpl):
        send(from_, AcrEts__EtsReplyOk(ref))
        s1: list[int] = core.strt_write_slab_val_inplace(meta, slab, r, val)  # !unique
        m1: list[int] = core.strt_meta_update_inplace(meta, r, h31, vl)  # !unique
        return acr_ets__str_ttl_finish_link(m1, s1, bigs, bfree, tn, w, r, with_ttl, exp_ms)
    elif (((r < 0) and
            al_truthy(core.strt_needs_grow_p(meta)) and
            (not al_truthy(core.strt_can_grow_meta_p(meta)))) or
        (al_truthy(is_big) and (not al_truthy(core.strt_can_alloc_big_p(meta)))) or
        (not al_truthy(core.strt_can_fit_slab_p(meta, slab, core.strt_entry_need(kl, vl))))):
        send(from_, AcrEts__EtsReplyErr(ref, sym("capacity")))
        return acr_ets__ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w)
    elif (old_vid >= 0):
        send(from_, AcrEts__EtsReplyOk(ref))
        ob = core.strt_slot_entry_bytes(meta, slab, r)
        bfl = core.strt_bfree_len(meta)
        b1: list[str] = vec_set(bigs, old_vid, "")  # !unique
        bf1: list[int] = i32_vec_set(bfree, bfl, old_vid)  # !unique
        m0: list[int] = core.strt_meta_free_big(meta)  # !unique
        return acr_ets__str_ttl_write_inline(m0, slab, b1, bf1, tn, w, r, key, val, h31, ob, None, with_ttl, exp_ms, None)
    elif (r >= 0):
        send(from_, AcrEts__EtsReplyOk(ref))
        ob = core.strt_slot_entry_bytes(meta, slab, r)
        if al_truthy(is_big):
            return acr_ets__str_ttl_write_side(meta, slab, bigs, bfree, tn, w, r, key, val, h31, ob, None, with_ttl, exp_ms)
        else:
            return acr_ets__str_ttl_write_inline(meta, slab, bigs, bfree, tn, w, r, key, val, h31, ob, None, with_ttl, exp_ms, None)
    elif al_truthy(core.strt_needs_grow_p(meta)):
        send(from_, AcrEts__EtsReplyOk(ref))
        ocap = core.strt_cap(meta)
        nm: list[int] = core.strt_meta_grow_copy(meta)  # !unique
        ncap = core.strt_cap(nm)
        ntn: list[int] = core.strt_remap_tnodes(meta, nm, tn, ([-1] * ncap), 0, ocap)  # !unique
        nw: list[int] = core.strt_remap_wheel(meta, nm, tn, w, 0, ocap)  # !unique
        s2 = al_wrap((-1 - core.strt_find_slot(nm, slab, key, h31)))
        if al_truthy(is_big):
            return acr_ets__str_ttl_write_side(nm, slab, bigs, bfree, ntn, nw, s2, key, val, h31, 0, True, with_ttl, exp_ms)
        else:
            return acr_ets__str_ttl_write_inline(nm, slab, bigs, bfree, ntn, nw, s2, key, val, h31, 0, True, with_ttl, exp_ms, None)
    else:
        send(from_, AcrEts__EtsReplyOk(ref))
        s2 = al_wrap((-1 - r))
        if al_truthy(is_big):
            return acr_ets__str_ttl_write_side(meta, slab, bigs, bfree, tn, w, s2, key, val, h31, 0, True, with_ttl, exp_ms)
        else:
            return acr_ets__str_ttl_write_inline(meta, slab, bigs, bfree, tn, w, s2, key, val, h31, 0, True, with_ttl, exp_ms, None)

# Delete string key in TTL mode via 3-pass backward-shift, freeing any side value and shrinking if sparse.
# local
# !caps: (!io !actors)
# !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec
def acr_ets__str_ttl_del(meta: list[int], slab: list[int], bigs: list[str], bfree: list[int], tn: list[int], w: list[int], key: str, from_: Pid[AcrEts__EtsShardReply], ref: int) -> str:
    hole = core.strt_find_slot(meta, slab, key, acr_ets__str_hash(meta, key))
    send(from_, AcrEts__EtsReplyOk(ref))
    if (hole < 0):
        return acr_ets__ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w)
    else:
        old_nid = al_vec_ref(tn, hole)
        vid = core.strt_slot_side_vid(meta, slab, hole)
        w1: list[int] = (wh.wheel_cancel(w, old_nid) if (old_nid >= 0) else w)  # !unique
        tn0: list[int] = i32_vec_set(tn, hole, -1)  # !unique
        w2: list[int] = core.strt_shift_wheel(meta, tn0, w1, hole)  # !unique
        tn1: list[int] = core.strt_shift_tnodes(meta, tn0, hole)  # !unique
        if (vid >= 0):
            bfl = core.strt_bfree_len(meta)
            b1: list[str] = vec_set(bigs, vid, "")  # !unique
            bf1: list[int] = i32_vec_set(bfree, bfl, vid)  # !unique
            m0: list[int] = core.strt_meta_free_big(meta)  # !unique
            m1: list[int] = core.strt_del_slot(m0, slab, hole)  # !unique
            return acr_ets__str_ttl_maybe_shrink(m1, slab, b1, bf1, tn1, w2)
        else:
            return acr_ets__str_ttl_maybe_shrink(core.strt_del_slot(meta, slab, hole), slab, bigs, bfree, tn1, w2)

# Update counter in TTL mode with capacity pre-check, preserving any existing TTL on live keys.
# local
# !caps: (!io !actors)
# !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec
def acr_ets__str_ttl_counter(meta: list[int], slab: list[int], bigs: list[str], bfree: list[int], tn: list[int], w: list[int], key: str, delta: int, from_: Pid[AcrEts__EtsShardReply], ref: int) -> str:
    h31 = acr_ets__str_hash(meta, key)
    r = core.strt_find_slot(meta, slab, key, h31)
    cur_text = (core.strt_slot_val_at(meta, slab, bigs, r) if (r >= 0) else None)
    res = core.ets_counter_add(cur_text, delta)
    if symbolp(res):
        send(from_, AcrEts__EtsReplyErr(ref, res))
        return acr_ets__ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w)
    else:
        nv: int = res
        ns = str(nv)
        kl = al_len(key)
        vl = al_len(ns)
        old_vid = (core.strt_slot_side_vid(meta, slab, r) if (r >= 0) else -1)
        if ((r >= 0) and al_truthy(core.strt_slot_inplace_ok_p(meta, r, vl))):
            send(from_, AcrEts__EtsReplyInt(ref, nv))
            s1: list[int] = core.strt_write_slab_val_inplace(meta, slab, r, ns)  # !unique
            m1: list[int] = core.strt_meta_update_inplace(meta, r, h31, vl)  # !unique
            return acr_ets__ets_shard_loop_ttl(m1, s1, bigs, bfree, tn, w)
        elif (((r < 0) and
                al_truthy(core.strt_needs_grow_p(meta)) and
                (not al_truthy(core.strt_can_grow_meta_p(meta)))) or
            (not al_truthy(core.strt_can_fit_slab_p(meta, slab, core.strt_entry_need(kl, vl))))):
            send(from_, AcrEts__EtsReplyErr(ref, sym("capacity")))
            return acr_ets__ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w)
        elif (old_vid >= 0):
            send(from_, AcrEts__EtsReplyInt(ref, nv))
            ob = core.strt_slot_entry_bytes(meta, slab, r)
            bfl = core.strt_bfree_len(meta)
            b1: list[str] = vec_set(bigs, old_vid, "")  # !unique
            bf1: list[int] = i32_vec_set(bfree, bfl, old_vid)  # !unique
            m0: list[int] = core.strt_meta_free_big(meta)  # !unique
            return acr_ets__str_ttl_write_inline(m0, slab, b1, bf1, tn, w, r, key, ns, h31, ob, None, None, 0, True)
        elif (r >= 0):
            send(from_, AcrEts__EtsReplyInt(ref, nv))
            ob = core.strt_slot_entry_bytes(meta, slab, r)
            return acr_ets__str_ttl_write_inline(meta, slab, bigs, bfree, tn, w, r, key, ns, h31, ob, None, None, 0, True)
        elif al_truthy(core.strt_needs_grow_p(meta)):
            send(from_, AcrEts__EtsReplyInt(ref, nv))
            ocap = core.strt_cap(meta)
            nm: list[int] = core.strt_meta_grow_copy(meta)  # !unique
            ncap = core.strt_cap(nm)
            ntn: list[int] = core.strt_remap_tnodes(meta, nm, tn, ([-1] * ncap), 0, ocap)  # !unique
            nw: list[int] = core.strt_remap_wheel(meta, nm, tn, w, 0, ocap)  # !unique
            s2 = al_wrap((-1 - core.strt_find_slot(nm, slab, key, h31)))
            return acr_ets__str_ttl_write_inline(nm, slab, bigs, bfree, ntn, nw, s2, key, ns, h31, 0, True, None, 0, True)
        else:
            send(from_, AcrEts__EtsReplyInt(ref, nv))
            return acr_ets__str_ttl_write_inline(meta, slab, bigs, bfree, tn, w, al_wrap((-1 - r)), key, ns, h31, 0, True, None, 0, True)

# Write one side-val batch item in TTL mode into slab (TTL already cancelled) and continue batch.
# local
# !caps: (!io !actors)
# !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec
def acr_ets__str_ttl_pm_side_slab(meta: list[int], slab: list[int], bigs: list[str], bfree: list[int], tn: list[int], w: list[int], slot: int, key: str, vid: int, h31: int, ob: int, is_new: bool, rest: list[tuple[str, str]], from_: Pid[AcrEts__EtsShardReply], ref: int) -> str:
    kl = al_len(key)
    need = core.strt_entry_need(kl, core.strt_side_thresh())
    if al_truthy(core.strt_slab_fits_p(meta, slab, need)):
        u = core.strt_used(meta)
        s1: list[int] = core.strt_write_slab_side_entry(slab, u, key, vid)  # !unique
        m1: list[int] = core.strt_meta_write_side_slot(meta, slot, h31, kl, u, need, ob, is_new)  # !unique
        return acr_ets__str_ttl_put_many(m1, s1, bigs, bfree, tn, w, rest, from_, ref)
    elif al_truthy(core.strt_slab_should_compact_p(meta, slab, need)):
        ns0: list[int] = core.strt_compact_slab(meta, slab, need)  # !unique
        m0: list[int] = core.strt_compact_meta(meta, slab)  # !unique
        u = core.strt_used(m0)
        s1: list[int] = core.strt_write_slab_side_entry(ns0, u, key, vid)  # !unique
        m1: list[int] = core.strt_meta_write_side_slot(m0, slot, h31, kl, u, need, ob, is_new)  # !unique
        return acr_ets__str_ttl_put_many(m1, s1, bigs, bfree, tn, w, rest, from_, ref)
    else:
        u = core.strt_used(meta)
        ns0: list[int] = core.strt_grow_slab(slab, u, need)  # !unique
        s1: list[int] = core.strt_write_slab_side_entry(ns0, u, key, vid)  # !unique
        m1: list[int] = core.strt_meta_write_side_slot(meta, slot, h31, kl, u, need, ob, is_new)  # !unique
        return acr_ets__str_ttl_put_many(m1, s1, bigs, bfree, tn, w, rest, from_, ref)

# Write one inline batch item in TTL mode into slab (TTL already cancelled) and continue batch.
# local
# !caps: (!io !actors)
# !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec
def acr_ets__str_ttl_pm_inline(meta: list[int], slab: list[int], bigs: list[str], bfree: list[int], tn: list[int], w: list[int], slot: int, key: str, val: str, h31: int, ob: int, is_new: bool, rest: list[tuple[str, str]], from_: Pid[AcrEts__EtsShardReply], ref: int) -> str:
    kl = al_len(key)
    vl = al_len(val)
    need = core.strt_entry_need(kl, vl)
    if al_truthy(core.strt_slab_fits_p(meta, slab, need)):
        u = core.strt_used(meta)
        s1: list[int] = core.strt_write_slab_entry(slab, u, key, val)  # !unique
        m1: list[int] = core.strt_meta_write_slot(meta, slot, h31, kl, vl, u, need, ob, is_new)  # !unique
        return acr_ets__str_ttl_put_many(m1, s1, bigs, bfree, tn, w, rest, from_, ref)
    elif al_truthy(core.strt_slab_should_compact_p(meta, slab, need)):
        ns0: list[int] = core.strt_compact_slab(meta, slab, need)  # !unique
        m0: list[int] = core.strt_compact_meta(meta, slab)  # !unique
        u = core.strt_used(m0)
        s1: list[int] = core.strt_write_slab_entry(ns0, u, key, val)  # !unique
        m1: list[int] = core.strt_meta_write_slot(m0, slot, h31, kl, vl, u, need, ob, is_new)  # !unique
        return acr_ets__str_ttl_put_many(m1, s1, bigs, bfree, tn, w, rest, from_, ref)
    else:
        u = core.strt_used(meta)
        ns0: list[int] = core.strt_grow_slab(slab, u, need)  # !unique
        s1: list[int] = core.strt_write_slab_entry(ns0, u, key, val)  # !unique
        m1: list[int] = core.strt_meta_write_slot(meta, slot, h31, kl, vl, u, need, ob, is_new)  # !unique
        return acr_ets__str_ttl_put_many(m1, s1, bigs, bfree, tn, w, rest, from_, ref)

# Apply one validated ordered write batch in TTL mode (cancelling overwritten TTLs), then reply Ok.
# local
# !caps: (!io !actors)
# !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec
def acr_ets__str_ttl_put_many(meta: list[int], slab: list[int], bigs: list[str], bfree: list[int], tn: list[int], w: list[int], entries: list[tuple[str, str]], from_: Pid[AcrEts__EtsShardReply], ref: int) -> str:
    if (entries is None):
        send(from_, AcrEts__EtsReplyOk(ref))
        return acr_ets__str_ttl_maybe_shrink(meta, slab, bigs, bfree, tn, w)
    else:
        entry = head(entries)
        rest = tail(entries)
        key = head(entry)
        val = tail(entry)
        kl = al_len(key)
        vl = al_len(val)
        is_big = al_bool((vl >= core.strt_side_thresh()))
        h31 = acr_ets__str_hash(meta, key)
        r = core.strt_find_slot(meta, slab, key, h31)
        old_vid = (core.strt_slot_side_vid(meta, slab, r) if (r >= 0) else -1)
        if ((r < 0) and al_truthy(core.strt_needs_grow_p(meta))):
            if (not al_truthy(core.strt_can_grow_meta_p(meta))):
                send(from_, AcrEts__EtsReplyErr(ref, sym("capacity")))
                return acr_ets__ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w)
            else:
                ocap = core.strt_cap(meta)
                nm: list[int] = core.strt_meta_grow_copy(meta)  # !unique
                ncap = core.strt_cap(nm)
                ntn: list[int] = core.strt_remap_tnodes(meta, nm, tn, ([-1] * ncap), 0, ocap)  # !unique
                nw: list[int] = core.strt_remap_wheel(meta, nm, tn, w, 0, ocap)  # !unique
                return acr_ets__str_ttl_put_many(nm, slab, bigs, bfree, ntn, nw, entries, from_, ref)
        elif ((old_vid >= 0) and al_truthy(is_big)):
            b1: list[str] = vec_set(bigs, old_vid, val)  # !unique
            old_nid = al_vec_ref(tn, r)
            if (old_nid >= 0):
                return acr_ets__str_ttl_put_many(meta, slab, b1, bfree, i32_vec_set(tn, r, -1), wh.wheel_cancel(w, old_nid), rest, from_, ref)
            else:
                return acr_ets__str_ttl_put_many(meta, slab, b1, bfree, tn, w, rest, from_, ref)
        elif ((r >= 0) and al_truthy(core.strt_slot_inplace_ok_p(meta, r, vl))):
            s1: list[int] = core.strt_write_slab_val_inplace(meta, slab, r, val)  # !unique
            m1: list[int] = core.strt_meta_update_inplace(meta, r, h31, vl)  # !unique
            old_nid = al_vec_ref(tn, r)
            if (old_nid >= 0):
                return acr_ets__str_ttl_put_many(m1, s1, bigs, bfree, i32_vec_set(tn, r, -1), wh.wheel_cancel(w, old_nid), rest, from_, ref)
            else:
                return acr_ets__str_ttl_put_many(m1, s1, bigs, bfree, tn, w, rest, from_, ref)
        elif ((al_truthy(is_big) and (not al_truthy(core.strt_can_alloc_big_p(meta)))) or
            (not al_truthy(core.strt_can_fit_slab_p(meta, slab, core.strt_entry_need(kl, vl))))):
            send(from_, AcrEts__EtsReplyErr(ref, sym("capacity")))
            return acr_ets__ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w)
        else:
            is_new = al_bool((r < 0))
            slot = (al_wrap((-1 - r)) if al_truthy(is_new) else r)
            ob = (0 if al_truthy(is_new) else core.strt_slot_entry_bytes(meta, slab, slot))
            old_nid = (-1 if al_truthy(is_new) else al_vec_ref(tn, slot))
            w1: list[int] = (wh.wheel_cancel(w, old_nid) if (old_nid >= 0) else w)  # !unique
            tn1: list[int] = (i32_vec_set(tn, slot, -1) if (old_nid >= 0) else tn)  # !unique
            if (old_vid >= 0):
                bfl = core.strt_bfree_len(meta)
                b1: list[str] = vec_set(bigs, old_vid, "")  # !unique
                bf1: list[int] = i32_vec_set(bfree, bfl, old_vid)  # !unique
                m0: list[int] = core.strt_meta_free_big(meta)  # !unique
                return acr_ets__str_ttl_pm_inline(m0, slab, b1, bf1, tn1, w1, slot, key, val, h31, ob, None, rest, from_, ref)
            elif al_truthy(is_big):
                bfl = core.strt_bfree_len(meta)
                if (bfl > 0):
                    vid = al_vec_ref(bfree, al_wrap((bfl - 1)))
                    b1: list[str] = vec_set(bigs, vid, val)  # !unique
                    m0: list[int] = core.strt_meta_alloc_big(meta, True)  # !unique
                    return acr_ets__str_ttl_pm_side_slab(m0, slab, b1, bfree, tn1, w1, slot, key, vid, h31, ob, is_new, rest, from_, ref)
                else:
                    vid = core.strt_big_len(meta)
                    bcap = al_len(bigs)
                    if (vid < bcap):
                        b1: list[str] = vec_set(bigs, vid, val)  # !unique
                        m0: list[int] = core.strt_meta_alloc_big(meta, None)  # !unique
                        return acr_ets__str_ttl_pm_side_slab(m0, slab, b1, bfree, tn1, w1, slot, key, vid, h31, ob, is_new, rest, from_, ref)
                    else:
                        nb: list[str] = core.strt_grow_bigs(bigs)  # !unique
                        ncap = al_len(nb)
                        nbf: list[int] = core.strt_grow_bfree(bfree, 0, ncap)  # !unique
                        b1: list[str] = vec_set(nb, vid, val)  # !unique
                        m0: list[int] = core.strt_meta_alloc_big(meta, None)  # !unique
                        return acr_ets__str_ttl_pm_side_slab(m0, slab, b1, nbf, tn1, w1, slot, key, vid, h31, ob, is_new, rest, from_, ref)
            else:
                return acr_ets__str_ttl_pm_inline(meta, slab, bigs, bfree, tn1, w1, slot, key, val, h31, ob, is_new, rest, from_, ref)

# Compute remaining TTL in ms for a string key in TTL mode (>0 expiring, -1 persistent, -2 absent).
# local
def acr_ets__str_ttl_of(meta: Sequence[int], slab: Sequence[int], tn: Sequence[int], w: Sequence[int], key: str, now_ms: int) -> int:
    r = core.strt_find_slot(meta, slab, key, acr_ets__str_hash(meta, key))
    if (r < 0):
        return -2
    else:
        nid = al_vec_ref(tn, r)
        if (nid < 0):
            return -1
        else:
            rem = al_wrap((wh.wheel_node_exp(w, nid) - now_ms))
            if (rem > 0):
                return rem
            else:
                return 1

# Dispatch one string shard command in TTL mode after due expirations have been drained.
# local
# !caps: (!io !actors)
# !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec
def acr_ets__str_ttl_dispatch(meta: list[int], slab: list[int], bigs: list[str], bfree: list[int], tn: list[int], w: list[int], cmd: AcrEts__EtsShardCmd, now_ns: int, now_ms: int, evicted: int) -> str:
    match cmd:
        case AcrEts__EtsCmdPut(key, val, from_, ref_2, dl):
            if al_truthy(acr_ets__ets_expired_with_p(dl, now_ns)):
                return acr_ets__ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w)
            elif (not (stringp(key) and stringp(val))):
                send(from_, AcrEts__EtsReplyErr(ref_2, sym("badarg")))
                return acr_ets__ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w)
            else:
                return acr_ets__str_ttl_put(meta, slab, bigs, bfree, tn, w, key, val, None, 0, from_, ref_2)
        case AcrEts__EtsCmdPutTtl(key, val, ttl_ms, from_, ref_2, dl):
            if al_truthy(acr_ets__ets_expired_with_p(dl, now_ns)):
                return acr_ets__ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w)
            elif (not (stringp(key) and stringp(val))):
                send(from_, AcrEts__EtsReplyErr(ref_2, sym("badarg")))
                return acr_ets__ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w)
            elif (ttl_ms <= 0):
                return acr_ets__str_ttl_del(meta, slab, bigs, bfree, tn, w, key, from_, ref_2)
            else:
                nms = (now_ms if (now_ns > 0) else al_wrap((sys_time_ns() // 1000000)))
                w1: list[int] = wh.wheel_advance(w, nms)  # !unique
                wcur = wh.wheel_cur(w1)
                eff_ms = (wcur if (nms < wcur) else nms)
                return acr_ets__str_ttl_put(meta, slab, bigs, bfree, tn, w1, key, val, True, acr_ets__ets_calc_exp(eff_ms, ttl_ms), from_, ref_2)
        case AcrEts__EtsCmdGet(key, from_, ref_2, dl):
            if al_truthy(acr_ets__ets_expired_with_p(dl, now_ns)):
                None
            elif (not stringp(key)):
                send(from_, AcrEts__EtsReplyErr(ref_2, sym("badarg")))
            else:
                send(
                    from_,
                    AcrEts__EtsReplyVal(ref_2, core.strt_get(meta, slab, bigs, key, acr_ets__str_hash(meta, key)))
                )
            return acr_ets__ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w)
        case AcrEts__EtsCmdHas(key, from_, ref_2, dl):
            if al_truthy(acr_ets__ets_expired_with_p(dl, now_ns)):
                None
            elif (not stringp(key)):
                send(from_, AcrEts__EtsReplyErr(ref_2, sym("badarg")))
            else:
                send(
                    from_,
                    AcrEts__EtsReplyBool(ref_2, core.strt_has(meta, slab, key, acr_ets__str_hash(meta, key)))
                )
            return acr_ets__ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w)
        case AcrEts__EtsCmdDel(key, from_, ref_2, dl):
            if al_truthy(acr_ets__ets_expired_with_p(dl, now_ns)):
                return acr_ets__ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w)
            elif (not stringp(key)):
                send(from_, AcrEts__EtsReplyErr(ref_2, sym("badarg")))
                return acr_ets__ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w)
            else:
                return acr_ets__str_ttl_del(meta, slab, bigs, bfree, tn, w, key, from_, ref_2)
        case AcrEts__EtsCmdUpdateCounter(key, delta, from_, ref_2, dl):
            if al_truthy(acr_ets__ets_expired_with_p(dl, now_ns)):
                return acr_ets__ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w)
            elif (not stringp(key)):
                send(from_, AcrEts__EtsReplyErr(ref_2, sym("badarg")))
                return acr_ets__ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w)
            else:
                return acr_ets__str_ttl_counter(meta, slab, bigs, bfree, tn, w, key, delta, from_, ref_2)
        case AcrEts__EtsCmdSize(from_, ref_2, dl):
            if al_truthy(acr_ets__ets_expired_with_p(dl, now_ns)):
                None
            else:
                send(from_, AcrEts__EtsReplyInt(ref_2, core.strt_size(meta)))
            return acr_ets__ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w)
        case AcrEts__EtsCmdKeys(from_, ref_2, dl):
            if al_truthy(acr_ets__ets_expired_with_p(dl, now_ns)):
                None
            else:
                send(from_, AcrEts__EtsReplyKeys(ref_2, core.strt_keys(meta, slab)))
            return acr_ets__ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w)
        case AcrEts__EtsCmdGetMany(keys, from_, ref_2, dl):
            if al_truthy(acr_ets__ets_expired_with_p(dl, now_ns)):
                None
            elif (not al_truthy(acr_ets__ets_valid_keys_p(keys))):
                send(from_, AcrEts__EtsReplyErr(ref_2, sym("badarg")))
            else:
                send(from_, AcrEts__EtsReplyMany(ref_2, core.strt_read_many(meta, slab, bigs, keys, None)))
            return acr_ets__ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w)
        case AcrEts__EtsCmdPutMany(entries, from_, ref_2, dl):
            if al_truthy(acr_ets__ets_expired_with_p(dl, now_ns)):
                return acr_ets__ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w)
            elif (not al_truthy(acr_ets__ets_valid_entries_p(entries))):
                send(from_, AcrEts__EtsReplyErr(ref_2, sym("badarg")))
                return acr_ets__ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w)
            else:
                return acr_ets__str_ttl_put_many(meta, slab, bigs, bfree, tn, w, entries, from_, ref_2)
        case AcrEts__EtsCmdTtl(key, from_, ref_2, dl):
            if al_truthy(acr_ets__ets_expired_with_p(dl, now_ns)):
                None
            elif (not stringp(key)):
                send(from_, AcrEts__EtsReplyErr(ref_2, sym("badarg")))
            else:
                nms = (now_ms if (now_ns > 0) else al_wrap((sys_time_ns() // 1000000)))
                send(from_, AcrEts__EtsReplyInt(ref_2, acr_ets__str_ttl_of(meta, slab, tn, w, key, nms)))
            return acr_ets__ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w)
        case AcrEts__EtsCmdExpireNow(from_, ref_2, dl):
            if al_truthy(acr_ets__ets_expired_with_p(dl, now_ns)):
                None
            else:
                send(from_, AcrEts__EtsReplyInt(ref_2, evicted))
            return acr_ets__ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w)
        case _:
            return acr_ets__ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w)

# TTL-mode string shard TCO loop; advances the O(1) wheel whenever live TTLs exist.
# local
# !caps: (!io !actors)
# !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec
def acr_ets__ets_shard_loop_ttl(meta: list[int], slab: list[int], bigs: list[str], bfree: list[int], tn: list[int], w: list[int]) -> str:
    __xar_msg = recv()  # recv-match
    match __xar_msg:
        case AcrEts__EtsCmdStop():
            return sym("stopped")
        case cmd:
            if (wh.wheel_live(w) > 0):
                now_ns = sys_time_ns()
                now_ms = al_wrap((now_ns // 1000000))
                w1: list[int] = wh.wheel_advance(w, now_ms)  # !unique
                if (wh.wheel_exp_cnt(w1) > 0):
                    return acr_ets__str_ttl_drain(meta, slab, bigs, bfree, tn, w1, cmd, now_ns, now_ms, 0)
                else:
                    return acr_ets__str_ttl_dispatch(meta, slab, bigs, bfree, tn, w1, cmd, now_ns, now_ms, 0)
            else:
                return acr_ets__str_ttl_dispatch(meta, slab, bigs, bfree, tn, w, cmd, 0, 0, 0)

# Spawn n string shard actors with initial capacity init-cap, capped initial slab, and HashDoS seed.
# local
# !caps: (!io !actors)
# !unique: sv: (!vec (pid etsshardcmd))
def acr_ets__ets_spawn_shards(n: int, i: int, init_cap: int, init_slab: int, seed: int, sseed: int, sv: list[Pid[AcrEts__EtsShardCmd]], acc: list[Pid[AcrEts__EtsShardCmd]]) -> AcrEts__EtsTable:
    if (i < 0):
        return acr_ets__make_etstable(acc, n, sv, seed)
    else:
        p: Pid[AcrEts__EtsShardCmd] = spawn(
            (lambda : acr_ets__ets_shard_loop_fast(core.strt_new_meta_seeded(init_cap, init_slab, sseed), core.strt_new_slab(init_slab), ([""] * 0), ([0] * 0))),
            None
        )
        sv1: list[Pid[AcrEts__EtsShardCmd]] = vec_set(sv, i, p)  # !unique
        return acr_ets__ets_spawn_shards(n, al_wrap((i - 1)), init_cap, init_slab, seed, sseed, sv1, cons(p, acc))

# Create a new sharded string ETS table with explicit initial per-shard slot capacity (slab capped <= 4 MiB).
# !caps: (!io !actors)
def acr_ets__ets_new_cap(n_shards: int, init_shard_cap: int) -> AcrEts__EtsTable:
    n = (1 if (n_shards < 1) else n_shards)
    cap = core.ets_pow2_cap(init_shard_cap, 8388608)
    raw_slab = al_wrap((cap << 4))
    init_slab = (4194304 if (raw_slab > 4194304) else raw_slab)
    seed = acr_ets__ets_fresh_seed()
    sseed = core.splitmix61_seeded(seed, 712545724962285505)
    p0: Pid[AcrEts__EtsShardCmd] = spawn(
        (lambda : acr_ets__ets_shard_loop_fast(core.strt_new_meta_seeded(cap, init_slab, sseed), core.strt_new_slab(init_slab), ([""] * 0), ([0] * 0))),
        None
    )
    sv0: list[Pid[AcrEts__EtsShardCmd]] = ([p0] * n)  # !unique
    return acr_ets__ets_spawn_shards(n, al_wrap((n - 2)), cap, init_slab, seed, sseed, sv0, [p0])

# Create a new sharded string ETS table with at least 1 actor shard (16 initial slots/shard).
# !caps: (!io !actors)
def acr_ets__ets_new(n_shards: int) -> AcrEts__EtsTable:
    return acr_ets__ets_new_cap(n_shards, 16)

# Route a string key to its shard actor pid in O(1) via keyed Lemire fastrange + flat vector lookup.
# local
def acr_ets__ets_shard_for(tbl: AcrEts__EtsTable, key: str) -> Pid[AcrEts__EtsShardCmd]:
    return al_vec_ref(acr_ets__etstable_shard_vec(tbl), core.ets_shard_idx_str_seeded(key, acr_ets__etstable_n_shards(tbl), acr_ets__etstable_seed(tbl)))

# Clamp one liveness-probe receive slice against remaining deadline ms.
# local
def acr_ets__ets_slice_ms(rem: int, slice: int) -> int:
    if (rem <= 0):
        return 0
    elif (rem < slice):
        return rem
    else:
        return slice

# Await EtsReplyOk matching ref from sh, discarding stale replies and fast-failing if sh exits.
# local
# !caps: (!io !actors)
def acr_ets__ets_await_ok(sh: Pid[AcrEts__EtsShardCmd], ref: int, dl: int, slice: int, wait_ms: int) -> bool:
    __xar_msg = recv_timeout(wait_ms)  # recv-match
    if __xar_msg is None:
        if (slice <= 0):
            return None
        else:
            rem = acr_ets__ets_batch_wait(dl)
            if (rem <= 0):
                return None
            elif al_truthy(acr_ets____acr_rt_pid_alive(sh)):
                ns = (al_wrap((slice * 2)) if (slice < 250) else 250)
                return acr_ets__ets_await_ok(sh, ref, dl, ns, acr_ets__ets_slice_ms(rem, ns))
            else:
                return acr_ets__ets_await_ok(sh, ref, dl, 0, 0)
    else:
        __xar_m = __xar_msg[1]
        match __xar_m:
            case AcrEts__EtsReplyOk(r2):
                if al_num_eq(r2, ref):
                    return True
                else:
                    return acr_ets__ets_await_ok(sh, ref, dl, slice, acr_ets__ets_slice_ms(acr_ets__ets_batch_wait(dl), slice))
            case AcrEts__EtsReplyVal(r2, _):
                if al_num_eq(r2, ref):
                    return None
                else:
                    return acr_ets__ets_await_ok(sh, ref, dl, slice, acr_ets__ets_slice_ms(acr_ets__ets_batch_wait(dl), slice))
            case AcrEts__EtsReplyBool(r2, _):
                if al_num_eq(r2, ref):
                    return None
                else:
                    return acr_ets__ets_await_ok(sh, ref, dl, slice, acr_ets__ets_slice_ms(acr_ets__ets_batch_wait(dl), slice))
            case AcrEts__EtsReplyInt(r2, _):
                if al_num_eq(r2, ref):
                    return None
                else:
                    return acr_ets__ets_await_ok(sh, ref, dl, slice, acr_ets__ets_slice_ms(acr_ets__ets_batch_wait(dl), slice))
            case AcrEts__EtsReplyKeys(r2, _):
                if al_num_eq(r2, ref):
                    return None
                else:
                    return acr_ets__ets_await_ok(sh, ref, dl, slice, acr_ets__ets_slice_ms(acr_ets__ets_batch_wait(dl), slice))
            case AcrEts__EtsReplyMany(r2, _):
                if al_num_eq(r2, ref):
                    return None
                else:
                    return acr_ets__ets_await_ok(sh, ref, dl, slice, acr_ets__ets_slice_ms(acr_ets__ets_batch_wait(dl), slice))
            case AcrEts__EtsReplyErr(r2, _):
                if al_num_eq(r2, ref):
                    return None
                else:
                    return acr_ets__ets_await_ok(sh, ref, dl, slice, acr_ets__ets_slice_ms(acr_ets__ets_batch_wait(dl), slice))

# Await EtsReplyVal matching ref from sh, discarding stale replies and fast-failing if sh exits.
# local
# !caps: (!io !actors)
def acr_ets__ets_await_val(sh: Pid[AcrEts__EtsShardCmd], ref: int, dl: int, slice: int, wait_ms: int) -> str | None:
    __xar_msg = recv_timeout(wait_ms)  # recv-match
    if __xar_msg is None:
        if (slice <= 0):
            return None
        else:
            rem = acr_ets__ets_batch_wait(dl)
            if (rem <= 0):
                return None
            elif al_truthy(acr_ets____acr_rt_pid_alive(sh)):
                ns = (al_wrap((slice * 2)) if (slice < 250) else 250)
                return acr_ets__ets_await_val(sh, ref, dl, ns, acr_ets__ets_slice_ms(rem, ns))
            else:
                return acr_ets__ets_await_val(sh, ref, dl, 0, 0)
    else:
        __xar_m = __xar_msg[1]
        match __xar_m:
            case AcrEts__EtsReplyVal(r2, val):
                if al_num_eq(r2, ref):
                    return val
                else:
                    return acr_ets__ets_await_val(sh, ref, dl, slice, acr_ets__ets_slice_ms(acr_ets__ets_batch_wait(dl), slice))
            case AcrEts__EtsReplyOk(r2):
                if al_num_eq(r2, ref):
                    return None
                else:
                    return acr_ets__ets_await_val(sh, ref, dl, slice, acr_ets__ets_slice_ms(acr_ets__ets_batch_wait(dl), slice))
            case AcrEts__EtsReplyBool(r2, _):
                if al_num_eq(r2, ref):
                    return None
                else:
                    return acr_ets__ets_await_val(sh, ref, dl, slice, acr_ets__ets_slice_ms(acr_ets__ets_batch_wait(dl), slice))
            case AcrEts__EtsReplyInt(r2, _):
                if al_num_eq(r2, ref):
                    return None
                else:
                    return acr_ets__ets_await_val(sh, ref, dl, slice, acr_ets__ets_slice_ms(acr_ets__ets_batch_wait(dl), slice))
            case AcrEts__EtsReplyKeys(r2, _):
                if al_num_eq(r2, ref):
                    return None
                else:
                    return acr_ets__ets_await_val(sh, ref, dl, slice, acr_ets__ets_slice_ms(acr_ets__ets_batch_wait(dl), slice))
            case AcrEts__EtsReplyMany(r2, _):
                if al_num_eq(r2, ref):
                    return None
                else:
                    return acr_ets__ets_await_val(sh, ref, dl, slice, acr_ets__ets_slice_ms(acr_ets__ets_batch_wait(dl), slice))
            case AcrEts__EtsReplyErr(r2, _):
                if al_num_eq(r2, ref):
                    return None
                else:
                    return acr_ets__ets_await_val(sh, ref, dl, slice, acr_ets__ets_slice_ms(acr_ets__ets_batch_wait(dl), slice))

# Await EtsReplyBool matching ref from sh, discarding stale replies and fast-failing if sh exits.
# local
# !caps: (!io !actors)
def acr_ets__ets_await_bool(sh: Pid[AcrEts__EtsShardCmd], ref: int, dl: int, slice: int, wait_ms: int) -> bool:
    __xar_msg = recv_timeout(wait_ms)  # recv-match
    if __xar_msg is None:
        if (slice <= 0):
            return None
        else:
            rem = acr_ets__ets_batch_wait(dl)
            if (rem <= 0):
                return None
            elif al_truthy(acr_ets____acr_rt_pid_alive(sh)):
                ns = (al_wrap((slice * 2)) if (slice < 250) else 250)
                return acr_ets__ets_await_bool(sh, ref, dl, ns, acr_ets__ets_slice_ms(rem, ns))
            else:
                return acr_ets__ets_await_bool(sh, ref, dl, 0, 0)
    else:
        __xar_m = __xar_msg[1]
        match __xar_m:
            case AcrEts__EtsReplyBool(r2, flag):
                if al_num_eq(r2, ref):
                    return flag
                else:
                    return acr_ets__ets_await_bool(sh, ref, dl, slice, acr_ets__ets_slice_ms(acr_ets__ets_batch_wait(dl), slice))
            case AcrEts__EtsReplyOk(r2):
                if al_num_eq(r2, ref):
                    return None
                else:
                    return acr_ets__ets_await_bool(sh, ref, dl, slice, acr_ets__ets_slice_ms(acr_ets__ets_batch_wait(dl), slice))
            case AcrEts__EtsReplyVal(r2, _):
                if al_num_eq(r2, ref):
                    return None
                else:
                    return acr_ets__ets_await_bool(sh, ref, dl, slice, acr_ets__ets_slice_ms(acr_ets__ets_batch_wait(dl), slice))
            case AcrEts__EtsReplyInt(r2, _):
                if al_num_eq(r2, ref):
                    return None
                else:
                    return acr_ets__ets_await_bool(sh, ref, dl, slice, acr_ets__ets_slice_ms(acr_ets__ets_batch_wait(dl), slice))
            case AcrEts__EtsReplyKeys(r2, _):
                if al_num_eq(r2, ref):
                    return None
                else:
                    return acr_ets__ets_await_bool(sh, ref, dl, slice, acr_ets__ets_slice_ms(acr_ets__ets_batch_wait(dl), slice))
            case AcrEts__EtsReplyMany(r2, _):
                if al_num_eq(r2, ref):
                    return None
                else:
                    return acr_ets__ets_await_bool(sh, ref, dl, slice, acr_ets__ets_slice_ms(acr_ets__ets_batch_wait(dl), slice))
            case AcrEts__EtsReplyErr(r2, _):
                if al_num_eq(r2, ref):
                    return None
                else:
                    return acr_ets__ets_await_bool(sh, ref, dl, slice, acr_ets__ets_slice_ms(acr_ets__ets_batch_wait(dl), slice))

# Await EtsReplyInt (or EtsReplyErr -> nil) matching ref from sh, fast-failing if sh exits.
# local
# !caps: (!io !actors)
def acr_ets__ets_await_int(sh: Pid[AcrEts__EtsShardCmd], ref: int, dl: int, slice: int, wait_ms: int) -> int | None:
    __xar_msg = recv_timeout(wait_ms)  # recv-match
    if __xar_msg is None:
        if (slice <= 0):
            return None
        else:
            rem = acr_ets__ets_batch_wait(dl)
            if (rem <= 0):
                return None
            elif al_truthy(acr_ets____acr_rt_pid_alive(sh)):
                ns = (al_wrap((slice * 2)) if (slice < 250) else 250)
                return acr_ets__ets_await_int(sh, ref, dl, ns, acr_ets__ets_slice_ms(rem, ns))
            else:
                return acr_ets__ets_await_int(sh, ref, dl, 0, 0)
    else:
        __xar_m = __xar_msg[1]
        match __xar_m:
            case AcrEts__EtsReplyInt(r2, num):
                if al_num_eq(r2, ref):
                    return num
                else:
                    return acr_ets__ets_await_int(sh, ref, dl, slice, acr_ets__ets_slice_ms(acr_ets__ets_batch_wait(dl), slice))
            case AcrEts__EtsReplyErr(r2, _):
                if al_num_eq(r2, ref):
                    return None
                else:
                    return acr_ets__ets_await_int(sh, ref, dl, slice, acr_ets__ets_slice_ms(acr_ets__ets_batch_wait(dl), slice))
            case AcrEts__EtsReplyOk(r2):
                if al_num_eq(r2, ref):
                    return None
                else:
                    return acr_ets__ets_await_int(sh, ref, dl, slice, acr_ets__ets_slice_ms(acr_ets__ets_batch_wait(dl), slice))
            case AcrEts__EtsReplyVal(r2, _):
                if al_num_eq(r2, ref):
                    return None
                else:
                    return acr_ets__ets_await_int(sh, ref, dl, slice, acr_ets__ets_slice_ms(acr_ets__ets_batch_wait(dl), slice))
            case AcrEts__EtsReplyBool(r2, _):
                if al_num_eq(r2, ref):
                    return None
                else:
                    return acr_ets__ets_await_int(sh, ref, dl, slice, acr_ets__ets_slice_ms(acr_ets__ets_batch_wait(dl), slice))
            case AcrEts__EtsReplyKeys(r2, _):
                if al_num_eq(r2, ref):
                    return None
                else:
                    return acr_ets__ets_await_int(sh, ref, dl, slice, acr_ets__ets_slice_ms(acr_ets__ets_batch_wait(dl), slice))
            case AcrEts__EtsReplyMany(r2, _):
                if al_num_eq(r2, ref):
                    return None
                else:
                    return acr_ets__ets_await_int(sh, ref, dl, slice, acr_ets__ets_slice_ms(acr_ets__ets_batch_wait(dl), slice))

# Insert or update a persistent string key-value pair (cancels any prior TTL); returns nil on dead/badarg.
# !caps: (!io !actors)
def acr_ets__ets_put(tbl: AcrEts__EtsTable, key: str, val: str) -> bool:
    if (not (stringp(key) and stringp(val))):
        return None
    else:
        sh = acr_ets__ets_shard_for(tbl, key)
        if (not al_truthy(acr_ets____acr_rt_pid_alive(sh))):
            return None
        else:
            me: Pid[AcrEts__EtsShardReply] = self()
            ref_2 = acr_ets__ets_fresh_ref()
            dl = acr_ets__ets_deadline()
            send(sh, AcrEts__EtsCmdPut(key, val, me, ref_2, dl))
            return acr_ets__ets_await_ok(sh, ref_2, dl, 25, 25)

# Insert or update a string key-value pair expiring after ttl-ms ms (ttl-ms <= 0 deletes).
# !caps: (!io !actors)
def acr_ets__ets_put_ttl(tbl: AcrEts__EtsTable, key: str, val: str, ttl_ms: int) -> bool:
    if (not (stringp(key) and stringp(val))):
        return None
    else:
        sh = acr_ets__ets_shard_for(tbl, key)
        if (not al_truthy(acr_ets____acr_rt_pid_alive(sh))):
            return None
        else:
            me: Pid[AcrEts__EtsShardReply] = self()
            ref_2 = acr_ets__ets_fresh_ref()
            dl = acr_ets__ets_deadline()
            send(sh, AcrEts__EtsCmdPutTtl(key, val, ttl_ms, me, ref_2, dl))
            return acr_ets__ets_await_ok(sh, ref_2, dl, 25, 25)

# Retrieve the value for key, or nil if absent, expired, malformed, or dead shard (zero-copy for >=1 KiB).
# !caps: (!io !actors)
def acr_ets__ets_get(tbl: AcrEts__EtsTable, key: str) -> str | None:
    if (not stringp(key)):
        return None
    else:
        sh = acr_ets__ets_shard_for(tbl, key)
        if (not al_truthy(acr_ets____acr_rt_pid_alive(sh))):
            return None
        else:
            me: Pid[AcrEts__EtsShardReply] = self()
            ref_2 = acr_ets__ets_fresh_ref()
            dl = acr_ets__ets_deadline()
            send(sh, AcrEts__EtsCmdGet(key, me, ref_2, dl))
            return acr_ets__ets_await_val(sh, ref_2, dl, 25, 25)

# Check whether a live string key exists in the table.
# !caps: (!io !actors)
def acr_ets__ets_has(tbl: AcrEts__EtsTable, key: str) -> bool:
    if (not stringp(key)):
        return None
    else:
        sh = acr_ets__ets_shard_for(tbl, key)
        if (not al_truthy(acr_ets____acr_rt_pid_alive(sh))):
            return None
        else:
            me: Pid[AcrEts__EtsShardReply] = self()
            ref_2 = acr_ets__ets_fresh_ref()
            dl = acr_ets__ets_deadline()
            send(sh, AcrEts__EtsCmdHas(key, me, ref_2, dl))
            return acr_ets__ets_await_bool(sh, ref_2, dl, 25, 25)

# Delete a string key from the table via backward-shift deletion.
# !caps: (!io !actors)
def acr_ets__ets_del(tbl: AcrEts__EtsTable, key: str) -> bool:
    if (not stringp(key)):
        return None
    else:
        sh = acr_ets__ets_shard_for(tbl, key)
        if (not al_truthy(acr_ets____acr_rt_pid_alive(sh))):
            return None
        else:
            me: Pid[AcrEts__EtsShardReply] = self()
            ref_2 = acr_ets__ets_fresh_ref()
            dl = acr_ets__ets_deadline()
            send(sh, AcrEts__EtsCmdDel(key, me, ref_2, dl))
            return acr_ets__ets_await_ok(sh, ref_2, dl, 25, 25)

# Query remaining TTL in ms for a string key (>0 expiring, -1 persistent, -2 absent/dead/badarg).
# !caps: (!io !actors)
def acr_ets__ets_ttl(tbl: AcrEts__EtsTable, key: str) -> int:
    if (not stringp(key)):
        return -2
    else:
        sh = acr_ets__ets_shard_for(tbl, key)
        if (not al_truthy(acr_ets____acr_rt_pid_alive(sh))):
            return -2
        else:
            me: Pid[AcrEts__EtsShardReply] = self()
            ref_2 = acr_ets__ets_fresh_ref()
            dl = acr_ets__ets_deadline()
            _s = send(sh, AcrEts__EtsCmdTtl(key, me, ref_2, dl))
            res = acr_ets__ets_await_int(sh, ref_2, dl, 25, 25)
            if (res is None):
                return -2
            else:
                return res

# Atomically add delta to a decimal counter key, returning nil on invalid input, overflow or timeout.
# !caps: (!io !actors)
def acr_ets__ets_update_counter(tbl: AcrEts__EtsTable, key: str, delta: int) -> int | None:
    if (not stringp(key)):
        return None
    else:
        sh = acr_ets__ets_shard_for(tbl, key)
        if (not al_truthy(acr_ets____acr_rt_pid_alive(sh))):
            return None
        else:
            me: Pid[AcrEts__EtsShardReply] = self()
            ref_2 = acr_ets__ets_fresh_ref()
            dl = acr_ets__ets_deadline()
            send(sh, AcrEts__EtsCmdUpdateCounter(key, delta, me, ref_2, dl))
            return acr_ets__ets_await_int(sh, ref_2, dl, 25, 25)

# Group validated read keys into a flat affine vector of per-shard lists using the table's HashDoS seed.
# local
# !unique: groups: (!vec (list str))
def acr_ets__ets_group_keys(keys: list[str], n: int, seed: int, groups: list[list[str]]) -> list[list[str]]:
    if (keys is None):
        return groups
    else:
        key = head(keys)
        idx = core.ets_shard_idx_str_seeded(key, n, seed)
        cur = al_vec_ref(groups, idx)
        return acr_ets__ets_group_keys(tail(keys), n, seed, vec_set(groups, idx, cons(key, cur)))

# Group validated write entries into a flat affine vector of per-shard reversed lists.
# local
# !unique: groups: (!vec (list (pair str str)))
def acr_ets__ets_group_entries(entries: list[tuple[str, str]], n: int, seed: int, groups: list[list[tuple[str, str]]]) -> list[list[tuple[str, str]]]:
    if (entries is None):
        return groups
    else:
        entry = head(entries)
        idx = core.ets_shard_idx_str_seeded(head(entry), n, seed)
        cur = al_vec_ref(groups, idx)
        return acr_ets__ets_group_entries(tail(entries), n, seed, vec_set(groups, idx, cons(entry, cur)))

# Send one read batch per occupied shard; returns sent count or -1 if any target shard is dead.
# local
# !caps: !actors
def acr_ets__ets_send_reads(svec: list[Pid[AcrEts__EtsShardCmd]], groups: list[list[str]], i: int, n: int, me: Pid[AcrEts__EtsShardReply], ref: int, dl: int, sent: int) -> int:
    if (i >= n):
        return sent
    else:
        ks = al_vec_ref(groups, i)
        if (ks is None):
            return acr_ets__ets_send_reads(svec, groups, al_wrap((i + 1)), n, me, ref, dl, sent)
        else:
            sh = al_vec_ref(svec, i)
            if (not al_truthy(acr_ets____acr_rt_pid_alive(sh))):
                return -1
            else:
                send(sh, AcrEts__EtsCmdGetMany(ks, me, ref, dl))
                return acr_ets__ets_send_reads(svec, groups, al_wrap((i + 1)), n, me, ref, dl, al_wrap((sent + 1)))

# Send one ordered write batch per occupied shard; returns sent count or -1 if any target shard is dead.
# local
# !caps: !actors
def acr_ets__ets_send_writes(svec: list[Pid[AcrEts__EtsShardCmd]], groups: list[list[tuple[str, str]]], i: int, n: int, me: Pid[AcrEts__EtsShardReply], ref: int, dl: int, sent: int) -> int:
    if (i >= n):
        return sent
    else:
        es = al_vec_ref(groups, i)
        if (es is None):
            return acr_ets__ets_send_writes(svec, groups, al_wrap((i + 1)), n, me, ref, dl, sent)
        else:
            sh = al_vec_ref(svec, i)
            if (not al_truthy(acr_ets____acr_rt_pid_alive(sh))):
                return -1
            else:
                send(sh, AcrEts__EtsCmdPutMany(reverse(es), me, ref, dl))
                return acr_ets__ets_send_writes(svec, groups, al_wrap((i + 1)), n, me, ref, dl, al_wrap((sent + 1)))

# Merge (key . val) pairs into an affine !map in place via FBIP.
# local
# !unique: acc: (!map str str), -> (!map str str)
def acr_ets__ets_merge_pairs(acc: dict[str, str], entries: list[tuple[str, str]]) -> dict[str, str]:
    if (entries is None):
        return acc
    else:
        e = head(entries)
        return acr_ets__ets_merge_pairs(map_put(acc, head(e), tail(e)), tail(entries))

# Await n EtsReplyMany batch responses, discarding stale EtsReply* messages inline.
# local
# !caps: (!io !actors)
# !unique: acc: (!map str str)
def acr_ets__ets_await_reads(n: int, ref: int, dl: int, acc: dict[str, str]) -> dict[str, str] | None:
    if (n <= 0):
        return acc
    else:
        __xar_msg = recv_timeout(acr_ets__ets_batch_wait(dl))  # recv-match
        if __xar_msg is None:
            return None
        else:
            __xar_m = __xar_msg[1]
            match __xar_m:
                case AcrEts__EtsReplyMany(r2, entries):
                    if al_num_eq(r2, ref):
                        return acr_ets__ets_await_reads(al_wrap((n - 1)), ref, dl, acr_ets__ets_merge_pairs(acc, entries))
                    else:
                        return acr_ets__ets_await_reads(n, ref, dl, acc)
                case AcrEts__EtsReplyOk(r2):
                    if al_num_eq(r2, ref):
                        return None
                    else:
                        return acr_ets__ets_await_reads(n, ref, dl, acc)
                case AcrEts__EtsReplyVal(r2, _):
                    if al_num_eq(r2, ref):
                        return None
                    else:
                        return acr_ets__ets_await_reads(n, ref, dl, acc)
                case AcrEts__EtsReplyBool(r2, _):
                    if al_num_eq(r2, ref):
                        return None
                    else:
                        return acr_ets__ets_await_reads(n, ref, dl, acc)
                case AcrEts__EtsReplyInt(r2, _):
                    if al_num_eq(r2, ref):
                        return None
                    else:
                        return acr_ets__ets_await_reads(n, ref, dl, acc)
                case AcrEts__EtsReplyKeys(r2, _):
                    if al_num_eq(r2, ref):
                        return None
                    else:
                        return acr_ets__ets_await_reads(n, ref, dl, acc)
                case AcrEts__EtsReplyErr(r2, _):
                    if al_num_eq(r2, ref):
                        return None
                    else:
                        return acr_ets__ets_await_reads(n, ref, dl, acc)

# Await n EtsReplyOk batch acknowledgements, discarding stale EtsReply* messages inline.
# local
# !caps: (!io !actors)
def acr_ets__ets_await_writes(n: int, ref: int, dl: int) -> bool:
    if (n <= 0):
        return True
    else:
        __xar_msg = recv_timeout(acr_ets__ets_batch_wait(dl))  # recv-match
        if __xar_msg is None:
            return None
        else:
            __xar_m = __xar_msg[1]
            match __xar_m:
                case AcrEts__EtsReplyOk(r2):
                    if al_num_eq(r2, ref):
                        return acr_ets__ets_await_writes(al_wrap((n - 1)), ref, dl)
                    else:
                        return acr_ets__ets_await_writes(n, ref, dl)
                case AcrEts__EtsReplyVal(r2, _):
                    if al_num_eq(r2, ref):
                        return None
                    else:
                        return acr_ets__ets_await_writes(n, ref, dl)
                case AcrEts__EtsReplyBool(r2, _):
                    if al_num_eq(r2, ref):
                        return None
                    else:
                        return acr_ets__ets_await_writes(n, ref, dl)
                case AcrEts__EtsReplyInt(r2, _):
                    if al_num_eq(r2, ref):
                        return None
                    else:
                        return acr_ets__ets_await_writes(n, ref, dl)
                case AcrEts__EtsReplyKeys(r2, _):
                    if al_num_eq(r2, ref):
                        return None
                    else:
                        return acr_ets__ets_await_writes(n, ref, dl)
                case AcrEts__EtsReplyMany(r2, _):
                    if al_num_eq(r2, ref):
                        return None
                    else:
                        return acr_ets__ets_await_writes(n, ref, dl)
                case AcrEts__EtsReplyErr(r2, _):
                    if al_num_eq(r2, ref):
                        return None
                    else:
                        return acr_ets__ets_await_writes(n, ref, dl)

# Read one snapshot per occupied shard in parallel, omitting missing keys; nil on malformed/dead/timeout.
# !caps: (!io !actors)
def acr_ets__ets_get_many(tbl: AcrEts__EtsTable, keys: list[str]) -> dict[str, str] | None:
    if (keys is None):
        return {}
    elif (not al_truthy(acr_ets__ets_valid_keys_p(keys))):
        return None
    else:
        n = acr_ets__etstable_n_shards(tbl)
        svec = acr_ets__etstable_shard_vec(tbl)
        me: Pid[AcrEts__EtsShardReply] = self()
        ref_2 = acr_ets__ets_fresh_ref()
        dl = acr_ets__ets_deadline()
        if al_num_eq(n, 1):
            sh = svec[0]
            if (not al_truthy(acr_ets____acr_rt_pid_alive(sh))):
                return None
            else:
                send(sh, AcrEts__EtsCmdGetMany(keys, me, ref_2, dl))
                return acr_ets__ets_await_reads(1, ref_2, dl, {})
        else:
            groups = acr_ets__ets_group_keys(keys, n, acr_ets__etstable_seed(tbl), ([None] * n))
            sent = acr_ets__ets_send_reads(svec, groups, 0, n, me, ref_2, dl, 0)
            if (sent < 0):
                return None
            else:
                return acr_ets__ets_await_reads(sent, ref_2, dl, {})

# Write independently across shards in parallel; last duplicate wins. Failure may leave partial writes.
# !caps: (!io !actors)
def acr_ets__ets_put_many(tbl: AcrEts__EtsTable, entries: list[tuple[str, str]]) -> bool:
    if (entries is None):
        return True
    elif (not al_truthy(acr_ets__ets_valid_entries_p(entries))):
        return None
    else:
        n = acr_ets__etstable_n_shards(tbl)
        svec = acr_ets__etstable_shard_vec(tbl)
        me: Pid[AcrEts__EtsShardReply] = self()
        ref_2 = acr_ets__ets_fresh_ref()
        dl = acr_ets__ets_deadline()
        if al_num_eq(n, 1):
            sh = svec[0]
            if (not al_truthy(acr_ets____acr_rt_pid_alive(sh))):
                return None
            else:
                send(sh, AcrEts__EtsCmdPutMany(entries, me, ref_2, dl))
                return acr_ets__ets_await_writes(1, ref_2, dl)
        else:
            groups = acr_ets__ets_group_entries(entries, n, acr_ets__etstable_seed(tbl), ([None] * n))
            sent = acr_ets__ets_send_writes(svec, groups, 0, n, me, ref_2, dl, 0)
            if (sent < 0):
                return None
            else:
                return acr_ets__ets_await_writes(sent, ref_2, dl)

# Fan out an integer query (kind 0 = size, 1 = expire-now) across all live string shards in parallel.
# local
# !caps: !actors
def acr_ets__ets_fanout_int(svec: list[Pid[AcrEts__EtsShardCmd]], i: int, n: int, kind: int, me: Pid[AcrEts__EtsShardReply], ref: int, dl: int, sent: int) -> int:
    if (i >= n):
        return sent
    else:
        sh = al_vec_ref(svec, i)
        if (not al_truthy(acr_ets____acr_rt_pid_alive(sh))):
            return acr_ets__ets_fanout_int(svec, al_wrap((i + 1)), n, kind, me, ref, dl, sent)
        else:
            send(
                sh,
                (
                    AcrEts__EtsCmdSize(me, ref, dl)
                    if al_num_eq(kind, 0)
                    else AcrEts__EtsCmdExpireNow(me, ref, dl)
                )
            )
            return acr_ets__ets_fanout_int(svec, al_wrap((i + 1)), n, kind, me, ref, dl, al_wrap((sent + 1)))

# Collect and sum n EtsReplyInt responses, discarding stale EtsReply* messages inline.
# local
# !caps: (!io !actors)
def acr_ets__ets_await_sum(n: int, ref: int, dl: int, acc: int) -> int:
    if (n <= 0):
        return acc
    else:
        __xar_msg = recv_timeout(acr_ets__ets_batch_wait(dl))  # recv-match
        if __xar_msg is None:
            return acc
        else:
            __xar_m = __xar_msg[1]
            match __xar_m:
                case AcrEts__EtsReplyInt(r2, val):
                    if al_num_eq(r2, ref):
                        return acr_ets__ets_await_sum(al_wrap((n - 1)), ref, dl, al_wrap((acc + val)))
                    else:
                        return acr_ets__ets_await_sum(n, ref, dl, acc)
                case AcrEts__EtsReplyOk(r2):
                    if al_num_eq(r2, ref):
                        return acc
                    else:
                        return acr_ets__ets_await_sum(n, ref, dl, acc)
                case AcrEts__EtsReplyVal(r2, _):
                    if al_num_eq(r2, ref):
                        return acc
                    else:
                        return acr_ets__ets_await_sum(n, ref, dl, acc)
                case AcrEts__EtsReplyBool(r2, _):
                    if al_num_eq(r2, ref):
                        return acc
                    else:
                        return acr_ets__ets_await_sum(n, ref, dl, acc)
                case AcrEts__EtsReplyKeys(r2, _):
                    if al_num_eq(r2, ref):
                        return acc
                    else:
                        return acr_ets__ets_await_sum(n, ref, dl, acc)
                case AcrEts__EtsReplyMany(r2, _):
                    if al_num_eq(r2, ref):
                        return acc
                    else:
                        return acr_ets__ets_await_sum(n, ref, dl, acc)
                case AcrEts__EtsReplyErr(r2, _):
                    if al_num_eq(r2, ref):
                        return acc
                    else:
                        return acr_ets__ets_await_sum(n, ref, dl, acc)

# Return the total number of live entries across all string shards via 1-RTT parallel fan-out.
# !caps: (!io !actors)
def acr_ets__ets_size(tbl: AcrEts__EtsTable) -> int:
    me: Pid[AcrEts__EtsShardReply] = self()
    ref_2 = acr_ets__ets_fresh_ref()
    dl = acr_ets__ets_deadline()
    sent = acr_ets__ets_fanout_int(acr_ets__etstable_shard_vec(tbl), 0, acr_ets__etstable_n_shards(tbl), 0, me, ref_2, dl, 0)
    if (sent <= 0):
        return 0
    else:
        return acr_ets__ets_await_sum(sent, ref_2, dl, 0)

# Advance every live string shard's timing wheel to now and return total expired entries evicted.
# !caps: (!io !actors)
def acr_ets__ets_expire_now(tbl: AcrEts__EtsTable) -> int:
    me: Pid[AcrEts__EtsShardReply] = self()
    ref_2 = acr_ets__ets_fresh_ref()
    dl = acr_ets__ets_deadline()
    sent = acr_ets__ets_fanout_int(acr_ets__etstable_shard_vec(tbl), 0, acr_ets__etstable_n_shards(tbl), 1, me, ref_2, dl, 0)
    if (sent <= 0):
        return 0
    else:
        return acr_ets__ets_await_sum(sent, ref_2, dl, 0)

# Fan out EtsCmdKeys across all live string shards in parallel.
# local
# !caps: !actors
def acr_ets__ets_fanout_keys(svec: list[Pid[AcrEts__EtsShardCmd]], i: int, n: int, me: Pid[AcrEts__EtsShardReply], ref: int, dl: int, sent: int) -> int:
    if (i >= n):
        return sent
    else:
        sh = al_vec_ref(svec, i)
        if (not al_truthy(acr_ets____acr_rt_pid_alive(sh))):
            return acr_ets__ets_fanout_keys(svec, al_wrap((i + 1)), n, me, ref, dl, sent)
        else:
            send(sh, AcrEts__EtsCmdKeys(me, ref, dl))
            return acr_ets__ets_fanout_keys(svec, al_wrap((i + 1)), n, me, ref, dl, al_wrap((sent + 1)))

# Prepend every element of ks onto acc in O(len ks) without intermediate list copies.
# local
def acr_ets__ets_prepend_keys(ks: list[str], acc: list[str]) -> list[str]:
    if (ks is None):
        return acc
    else:
        return acr_ets__ets_prepend_keys(tail(ks), cons(head(ks), acc))

# Collect n EtsReplyKeys responses in parallel, discarding stale EtsReply* messages inline.
# local
# !caps: (!io !actors)
def acr_ets__ets_await_keys(n: int, ref: int, dl: int, acc: list[str]) -> list[str]:
    if (n <= 0):
        return acc
    else:
        __xar_msg = recv_timeout(acr_ets__ets_batch_wait(dl))  # recv-match
        if __xar_msg is None:
            return acc
        else:
            __xar_m = __xar_msg[1]
            match __xar_m:
                case AcrEts__EtsReplyKeys(r2, ks):
                    if al_num_eq(r2, ref):
                        return acr_ets__ets_await_keys(al_wrap((n - 1)), ref, dl, acr_ets__ets_prepend_keys(ks, acc))
                    else:
                        return acr_ets__ets_await_keys(n, ref, dl, acc)
                case AcrEts__EtsReplyOk(r2):
                    if al_num_eq(r2, ref):
                        return acc
                    else:
                        return acr_ets__ets_await_keys(n, ref, dl, acc)
                case AcrEts__EtsReplyVal(r2, _):
                    if al_num_eq(r2, ref):
                        return acc
                    else:
                        return acr_ets__ets_await_keys(n, ref, dl, acc)
                case AcrEts__EtsReplyBool(r2, _):
                    if al_num_eq(r2, ref):
                        return acc
                    else:
                        return acr_ets__ets_await_keys(n, ref, dl, acc)
                case AcrEts__EtsReplyInt(r2, _):
                    if al_num_eq(r2, ref):
                        return acc
                    else:
                        return acr_ets__ets_await_keys(n, ref, dl, acc)
                case AcrEts__EtsReplyMany(r2, _):
                    if al_num_eq(r2, ref):
                        return acc
                    else:
                        return acr_ets__ets_await_keys(n, ref, dl, acc)
                case AcrEts__EtsReplyErr(r2, _):
                    if al_num_eq(r2, ref):
                        return acc
                    else:
                        return acr_ets__ets_await_keys(n, ref, dl, acc)

# Collect all live string keys across all shards via 1-RTT parallel fan-out.
# !caps: (!io !actors)
def acr_ets__ets_keys(tbl: AcrEts__EtsTable) -> list[str]:
    me: Pid[AcrEts__EtsShardReply] = self()
    ref_2 = acr_ets__ets_fresh_ref()
    dl = acr_ets__ets_deadline()
    sent = acr_ets__ets_fanout_keys(acr_ets__etstable_shard_vec(tbl), 0, acr_ets__etstable_n_shards(tbl), me, ref_2, dl, 0)
    if (sent <= 0):
        return None
    else:
        return acr_ets__ets_await_keys(sent, ref_2, dl, None)

# Send stop signal to each string shard actor.
# local
# !caps: !actors
def acr_ets__ets_stop_vec(svec: list[Pid[AcrEts__EtsShardCmd]], i: int, n: int) -> bool:
    if (i >= n):
        return True
    else:
        send(al_vec_ref(svec, i), AcrEts__EtsCmdStop())
        return acr_ets__ets_stop_vec(svec, al_wrap((i + 1)), n)

# Delete the entire string ETS table by stopping every shard actor asynchronously.
# !caps: !actors
def acr_ets__ets_delete_table(tbl: AcrEts__EtsTable) -> bool:
    return acr_ets__ets_stop_vec(acr_ets__etstable_shard_vec(tbl), 0, acr_ets__etstable_n_shards(tbl))

# Create a keyed packed i64->i64 sharded ETS table with explicit initial per-shard slot capacity.
# !caps: (!io !actors)
def acr_ets__ets_i64_new_cap(n_shards: int, init_shard_cap: int) -> AcrEts__EtsI64Table:
    return i64m.ets_i64_new_cap(n_shards, init_shard_cap)

# Create a packed i64->i64 sharded ETS table with default 16 initial slots per shard.
# !caps: (!io !actors)
def acr_ets__ets_i64_new(n_shards: int) -> AcrEts__EtsI64Table:
    return i64m.ets_i64_new(n_shards)

# Insert or update a persistent i64 key-value pair (cancels any prior TTL).
# !caps: (!io !actors)
def acr_ets__ets_i64_put(tbl: AcrEts__EtsI64Table, key: int, val: int) -> bool:
    return i64m.ets_i64_put(tbl, key, val)

# Insert or update an i64 key-value pair expiring after ttl-ms ms (ttl-ms <= 0 deletes).
# !caps: (!io !actors)
def acr_ets__ets_i64_put_ttl(tbl: AcrEts__EtsI64Table, key: int, val: int, ttl_ms: int) -> bool:
    return i64m.ets_i64_put_ttl(tbl, key, val, ttl_ms)

# Retrieve the i64 value for key, or nil if absent, expired, or dead shard.
# !caps: (!io !actors)
def acr_ets__ets_i64_get(tbl: AcrEts__EtsI64Table, key: int) -> int | None:
    return i64m.ets_i64_get(tbl, key)

# Check whether a live i64 key exists in the packed table.
# !caps: (!io !actors)
def acr_ets__ets_i64_has(tbl: AcrEts__EtsI64Table, key: int) -> bool:
    return i64m.ets_i64_has(tbl, key)

# Delete an i64 key via backward-shift deletion with hysteresis auto-shrink.
# !caps: (!io !actors)
def acr_ets__ets_i64_del(tbl: AcrEts__EtsI64Table, key: int) -> bool:
    return i64m.ets_i64_del(tbl, key)

# Query remaining TTL in ms for an i64 key (>0 expiring, -1 persistent, -2 absent/dead).
# !caps: (!io !actors)
def acr_ets__ets_i64_ttl(tbl: AcrEts__EtsI64Table, key: int) -> int:
    return i64m.ets_i64_ttl(tbl, key)

# Atomically add delta to an i64 counter key, returning nil on 61-bit overflow or timeout.
# !caps: (!io !actors)
def acr_ets__ets_i64_incr(tbl: AcrEts__EtsI64Table, key: int, delta: int) -> int | None:
    return i64m.ets_i64_incr(tbl, key, delta)

# Write packed i64-vec (keys, vals) across shards in parallel via O(N) chunked scatter.
# !caps: (!io !actors)
def acr_ets__ets_i64_put_many(tbl: AcrEts__EtsI64Table, keys: list[int], vals: list[int]) -> bool:
    return i64m.ets_i64_put_many(tbl, keys, vals)

# Read packed i64-vec keys across shards in parallel via O(N) chunked scatter.
# !caps: (!io !actors)
def acr_ets__ets_i64_get_many(tbl: AcrEts__EtsI64Table, keys: list[int]) -> tuple[list[int], list[int]] | None:
    return i64m.ets_i64_get_many(tbl, keys)

# Return the total number of live entries across all packed i64 shards via 1-RTT fan-out.
# !caps: (!io !actors)
def acr_ets__ets_i64_size(tbl: AcrEts__EtsI64Table) -> int:
    return i64m.ets_i64_size(tbl)

# Advance every live i64 shard's timing wheel to now and return total expired entries evicted.
# !caps: (!io !actors)
def acr_ets__ets_i64_expire_now(tbl: AcrEts__EtsI64Table) -> int:
    return i64m.ets_i64_expire_now(tbl)

# Delete the entire packed i64 ETS table by stopping every shard actor asynchronously.
# !caps: !actors
def acr_ets__ets_i64_delete_table(tbl: AcrEts__EtsI64Table) -> bool:
    return i64m.ets_i64_delete_table(tbl)

# Self-check: stale EtsReply* / EtsI64Reply* messages are discarded inline while unrelated messages stay queued.
# !caps: (!io !actors)
def acr_ets__ets_self_check_stale() -> bool:
    me_s: Pid[AcrEts__EtsShardReply] = self()
    me_t: Pid[str] = self()
    st = acr_ets__ets_new(2)
    acr_ets__ets_put(st, "k", "real")
    send(me_t, sym("keep-str"))
    send(me_s, AcrEts__EtsReplyVal(1, "stale-1"))
    send(me_s, AcrEts__EtsReplyOk(2))
    g1 = al_equal(acr_ets__ets_get(st, "k"), "real")
    kept = (
        lambda __xar_msg:
            (
                None
                if (__xar_msg is None)
                else (lambda __xar_m: (True if al_equal(__xar_m, sym("keep-str")) else None))(__xar_msg[1])
            )
    )(recv_timeout(500))
    acr_ets__ets_delete_table(st)
    return ((i64m.i64_self_check_stale() if al_truthy(kept) else None) if al_truthy(g1) else None)

