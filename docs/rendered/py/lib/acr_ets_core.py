# [Alien pure view (python) | 168 fns, 0 structs | 0 effectful]
from __future__ import annotations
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
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# module acr_ets_core

# export: ets-fx-max, ets-fx-min, ets-parse-fixnum, ets-counter-add, ets-i64-checked-add, splitmix61, splitmix61-seeded, fastrange60, hash-str60, hash-str60-seeded, hash-str31, ets-shard-idx-str, ets-shard-idx-str-seeded, ets-shard-idx-i64, ets-shard-idx-i64-seeded, ets-pow2-cap, i64t-new, i64t-new-seeded, i64t-cap, i64t-mask, i64t-size, i64t-has0, i64t-val0, i64t-nid0, i64t-set-nid0, i64t-ret0, i64t-seed, i64t-needs-grow-p, i64t-can-grow-p, i64t-should-shrink-p, i64t-shrink-target, i64t-find-slot, i64t-get, i64t-has, i64t-put-no-grow, i64t-put, i64t-resize-copy, i64t-grow-copy, i64t-remap-tnodes, i64t-remap-wheel, i64t-shift-wheel, i64t-shift-tnodes, i64t-del-slot, i64t-del-zero, i64t-del, i64t-keys, strt-side-thresh, strt-new-meta, strt-new-meta-seeded, strt-new-slab, strt-cap, strt-mask, strt-size, strt-used, strt-live, strt-seed, strt-init-slab, strt-big-len, strt-big-live, strt-bfree-len, strt-needs-grow-p, strt-can-grow-meta-p, strt-can-fit-slab-p, strt-can-alloc-big-p, strt-should-shrink-meta-p, strt-shrink-meta-target, strt-should-shrink-slab-p, strt-should-reset-bigs-p, strt-find-slot, strt-get, strt-has, strt-slot-val-at, strt-slot-side-vid, strt-slot-inplace-ok-p, strt-slot-entry-bytes, strt-entry-need, strt-slab-fits-p, strt-slab-should-compact-p, strt-slab-target-cap, strt-compact-slab, strt-shrink-slab, strt-compact-meta, strt-grow-slab, strt-write-slab-val-inplace, strt-write-slab-entry, strt-write-slab-side-entry, strt-meta-update-inplace, strt-meta-write-slot, strt-meta-write-side-slot, strt-meta-alloc-big, strt-meta-free-big, strt-meta-reset-bigs, strt-grow-bigs, strt-grow-bfree, strt-meta-resize-copy, strt-meta-grow-copy, strt-remap-tnodes, strt-remap-wheel, strt-shift-wheel, strt-shift-tnodes, strt-del-slot, strt-keys, strt-read-many

import acr_ets_wheel as wh

# Largest 61-bit signed fixnum (2^60 - 1).
def acr_ets_core__ets_fx_max() -> int:
    return 1152921504606846975

# Smallest 61-bit signed fixnum (-2^60).
def acr_ets_core__ets_fx_min() -> int:
    return -1152921504606846976

# Accumulate decimal digits with fixnum-only overflow check before each step; nil on bad input.
# local
def acr_ets_core__parse_digits(s: str, i: int, n: int, acc: int) -> int | None:
    if (i >= n):
        return acc
    else:
        b = al_at(s, i)
        if ((b < 48) or (b > 57)):
            return None
        else:
            d = al_wrap((b - 48))
            if (acc > al_wrap((al_wrap((acr_ets_core__ets_fx_max() - d)) // 10))):
                return None
            else:
                return acr_ets_core__parse_digits(s, al_wrap((i + 1)), n, al_wrap((al_wrap((acc * 10)) + d)))

# Parse an optionally negative decimal string into a 61-bit fixnum, or nil if invalid/out of range.
def acr_ets_core__ets_parse_fixnum(s: str) -> int | None:
    n = al_len(s)
    neg = (al_bool((n > 0)) and al_bool(al_num_eq(al_at(s, 0), 45)))
    start = (1 if al_truthy(neg) else 0)
    if (start >= n):
        return None
    elif al_equal(s, "-1152921504606846976"):
        return acr_ets_core__ets_fx_min()
    else:
        mag = acr_ets_core__parse_digits(s, start, n, 0)
        if (mag is None):
            return None
        elif al_truthy(neg):
            return al_wrap((0 - mag))
        else:
            return mag

# Add delta to optional decimal counter text without wrap; returns new i64 or 'badarg/'overflow.
def acr_ets_core__ets_counter_add(cur_text: str | None, delta: int) -> int | str:
    cur = (0 if (cur_text is None) else acr_ets_core__ets_parse_fixnum(cur_text))
    if (cur is None):
        return sym("badarg")
    elif ((delta > 0) and (cur > al_wrap((acr_ets_core__ets_fx_max() - delta)))):
        return sym("overflow")
    elif ((delta < 0) and (cur < al_wrap((acr_ets_core__ets_fx_min() - delta)))):
        return sym("overflow")
    else:
        return al_wrap((cur + delta))

# Checked fixnum addition returning nil on 61-bit overflow instead of wrapping.
def acr_ets_core__ets_i64_checked_add(cur: int, delta: int) -> int | None:
    if ((delta > 0) and (cur > al_wrap((acr_ets_core__ets_fx_max() - delta)))):
        return None
    elif ((delta < 0) and (cur < al_wrap((acr_ets_core__ets_fx_min() - delta)))):
        return None
    else:
        return al_wrap((cur + delta))

# Keyed 2-round 61-bit SplitMix permutation (XOR-keyed before both rounds to resist HashDoS).
def acr_ets_core__splitmix61_seeded(x: int, seed: int) -> int:
    m = 1152921504606846975
    s = al_wrap(((x ^ seed) + 712545724962285505))
    a = ((s ^ (s >> 30)) & m)
    b = (al_wrap((a * 1105712113983612345)) & m)
    c = (al_wrap((((b ^ (b >> 27)) ^ seed) * 346858237876965867)) & m)
    return (c ^ (c >> 31))

# Unseeded 2-round 61-bit SplitMix hash in [0, 2^60 - 1] for deterministic standalone callers.
def acr_ets_core__splitmix61(x: int) -> int:
    return acr_ets_core__splitmix61_seeded(x, 0)

# Map non-negative 60-bit hash h60 uniformly into [0, n - 1] via single-multiply Lemire fastrange.
def acr_ets_core__fastrange60(h60: int, n: int) -> int:
    return fxmulhi(h60, n)

# Keyed allocation-free 60-bit string hash: inline word loads for <= 8 B, seeded XXH32 for > 8 B.
def acr_ets_core__hash_str60_seeded(s: str, seed: int) -> int:
    n = al_len(s)
    if al_num_eq(n, 0):
        return acr_ets_core__splitmix61_seeded(0, seed)
    elif (n <= 3):
        w = (al_at(s, 0) | (al_wrap((al_at(s, (n >> 1)) << 8)) | (al_wrap((al_at(s, al_wrap((n - 1))) << 16)) | al_wrap((n << 24)))))
        return acr_ets_core__splitmix61_seeded(w, seed)
    elif (n <= 8):
        m = 1152921504606846975
        lo = (bytes_u32_at(s, 0) ^ seed)
        hi = (bytes_u32_at(s, al_wrap((n - 4))) ^ (seed >> 17))
        a = (al_wrap((al_wrap((lo + al_wrap((n << 32)))) * 1105712113983612345)) & m)
        b = (al_wrap((((a ^ (a >> 27)) ^ hi) * 346858237876965867)) & m)
        return (b ^ (b >> 31))
    else:
        s32 = ((seed ^ 2654435761) & 4294967295)
        return acr_ets_core__splitmix61_seeded((bytes_xxh32(s, 0, n, s32) | al_wrap((n << 32))), seed)

# Unseeded 60-bit string hash for deterministic standalone callers.
def acr_ets_core__hash_str60(s: str) -> int:
    return acr_ets_core__hash_str60_seeded(s, 0)

# Extract a non-zero positive 31-bit hash tag in [1, 2^31 - 1] from a 60-bit hash (0 = empty).
def acr_ets_core__hash_str31(h60: int) -> int:
    h = (h60 & 2147483647)
    if al_num_eq(h, 0):
        return 1
    else:
        return h

# Keyed shard index in [0, n-shards - 1] for a string key using top hash bits via fastrange.
def acr_ets_core__ets_shard_idx_str_seeded(key: str, n_shards: int, seed: int) -> int:
    if (n_shards <= 1):
        return 0
    else:
        return acr_ets_core__fastrange60(acr_ets_core__hash_str60_seeded(key, seed), n_shards)

# Unseeded shard index in [0, n-shards - 1] for a string key.
def acr_ets_core__ets_shard_idx_str(key: str, n_shards: int) -> int:
    return acr_ets_core__ets_shard_idx_str_seeded(key, n_shards, 0)

# Keyed shard index in [0, n-shards - 1] for an i64 key using top hash bits via fastrange.
def acr_ets_core__ets_shard_idx_i64_seeded(key: int, n_shards: int, seed: int) -> int:
    if (n_shards <= 1):
        return 0
    else:
        return acr_ets_core__fastrange60(acr_ets_core__splitmix61_seeded(key, seed), n_shards)

# Unseeded shard index in [0, n-shards - 1] for an i64 key.
def acr_ets_core__ets_shard_idx_i64(key: int, n_shards: int) -> int:
    return acr_ets_core__ets_shard_idx_i64_seeded(key, n_shards, 0)

# Round n up to a power of two within [16, max-cap], capping at 2^59 so left-shift never wraps 61-bit fixnums.
# local
def acr_ets_core__pow2_loop(n: int, p: int, max_cap: int) -> int:
    if ((p >= n) or (p >= max_cap) or (p >= 576460752303423488)):
        return p
    else:
        return acr_ets_core__pow2_loop(n, al_wrap((p << 1)), max_cap)

# Compute a valid power-of-two table capacity in [16, min(max-cap, 2^59)].
def acr_ets_core__ets_pow2_cap(n: int, max_cap: int) -> int:
    hi = (16 if (max_cap < 16) else (576460752303423488 if (max_cap > 576460752303423488) else max_cap))
    return acr_ets_core__pow2_loop((16 if (n < 16) else n), 16, hi)

# Round non-negative byte size n up to a 64-byte cache-line multiple.
# local
def acr_ets_core__align64(n: int) -> int:
    return al_wrap(((al_wrap((n + 63)) >> 6) << 6))

# True iff cyclic backward-shift must move slot cur into hole given home bucket home.
# local
def acr_ets_core__shift_needed_p(hole: int, cur: int, home: int, mask: int) -> bool:
    return al_bool(((al_wrap((hole - home)) & mask) < (al_wrap((cur - home)) & mask)))

# Header offset: slot capacity (power of two).
# local
def acr_ets_core__it_off_cap() -> int:
    return 0

# Header offset: slot bitmask (cap - 1).
# local
def acr_ets_core__it_off_mask() -> int:
    return 1

# Header offset: live entry count (including key 0 when present).
# local
def acr_ets_core__it_off_cnt() -> int:
    return 2

# Header offset: 1 iff key 0 is stored, else 0.
# local
def acr_ets_core__it_off_has0() -> int:
    return 3

# Header offset: stored value for key 0.
# local
def acr_ets_core__it_off_val0() -> int:
    return 4

# Header offset: timing-wheel node id for key 0 (-1 if none).
# local
def acr_ets_core__it_off_nid0() -> int:
    return 5

# Header offset: scratch return slot 0.
# local
def acr_ets_core__it_off_ret0() -> int:
    return 6

# Header offset: per-table 60-bit HashDoS seed.
# local
def acr_ets_core__it_off_seed() -> int:
    return 7

# Header offset: minimum initial capacity floor preserved across shrink.
# local
def acr_ets_core__it_off_icap() -> int:
    return 8

# Arena offset: start of interleaved [key, val] slots.
# local
def acr_ets_core__it_off_slots() -> int:
    return 10

# Hard maximum slot count for packed i64 tables (10 + 2*8388608 <= 33554432).
# local
def acr_ets_core__it_max_cap() -> int:
    return 8388608

# Allocate a fresh keyed packed i64->i64 table with power-of-two capacity >= init-cap and HashDoS seed.
# !unique: -> !i64-vec
def acr_ets_core__i64t_new_seeded(init_cap: int, seed: int) -> list[int]:
    cap = acr_ets_core__ets_pow2_cap(init_cap, acr_ets_core__it_max_cap())
    v: list[int] = ([0] * (al_wrap((acr_ets_core__it_off_slots() + al_wrap((cap << 1))))))  # !unique
    return i64_vec_set(
        i64_vec_set(
            i64_vec_set(
                i64_vec_set(
                    i64_vec_set(v, acr_ets_core__it_off_cap(), cap),
                    acr_ets_core__it_off_mask(),
                    al_wrap((cap - 1))
                ),
                acr_ets_core__it_off_nid0(),
                -1
            ),
            acr_ets_core__it_off_seed(),
            seed
        ),
        acr_ets_core__it_off_icap(),
        cap
    )

# Allocate a fresh unseeded packed i64->i64 table (seed = 0) for deterministic standalone callers.
# !unique: -> !i64-vec
def acr_ets_core__i64t_new(init_cap: int) -> list[int]:
    return acr_ets_core__i64t_new_seeded(init_cap, 0)

# Read table slot capacity (power of two).
def acr_ets_core__i64t_cap(tab: Sequence[int]) -> int:
    return al_vec_ref(tab, acr_ets_core__it_off_cap())

# Read table slot bitmask (cap - 1).
def acr_ets_core__i64t_mask(tab: Sequence[int]) -> int:
    return al_vec_ref(tab, acr_ets_core__it_off_mask())

# Read total live entry count (including key 0 when present).
def acr_ets_core__i64t_size(tab: Sequence[int]) -> int:
    return al_vec_ref(tab, acr_ets_core__it_off_cnt())

# Return 1 if key 0 is currently stored, else 0.
def acr_ets_core__i64t_has0(tab: Sequence[int]) -> int:
    return al_vec_ref(tab, acr_ets_core__it_off_has0())

# Read stored value for key 0 (valid when i64t-has0 is 1).
def acr_ets_core__i64t_val0(tab: Sequence[int]) -> int:
    return al_vec_ref(tab, acr_ets_core__it_off_val0())

# Read timing-wheel node id for key 0 (-1 if persistent or absent).
def acr_ets_core__i64t_nid0(tab: Sequence[int]) -> int:
    return al_vec_ref(tab, acr_ets_core__it_off_nid0())

# Update timing-wheel node id for key 0 in place.
# !unique: tab: !i64-vec, -> !i64-vec
def acr_ets_core__i64t_set_nid0(tab: list[int], nid: int) -> list[int]:
    return i64_vec_set(tab, acr_ets_core__it_off_nid0(), nid)

# Read scratch return slot 0 from the last mutation.
def acr_ets_core__i64t_ret0(tab: Sequence[int]) -> int:
    return al_vec_ref(tab, acr_ets_core__it_off_ret0())

# Read the 60-bit per-table HashDoS seed stored in tab.
def acr_ets_core__i64t_seed(tab: Sequence[int]) -> int:
    return al_vec_ref(tab, acr_ets_core__it_off_seed())

# True when inserting a brand-new nonzero key would reach the 75% load threshold.
def acr_ets_core__i64t_needs_grow_p(tab: Sequence[int]) -> bool:
    nzc = al_wrap((al_vec_ref(tab, acr_ets_core__it_off_cnt()) - al_vec_ref(tab, acr_ets_core__it_off_has0())))
    cap = al_vec_ref(tab, acr_ets_core__it_off_cap())
    return al_bool((al_wrap((al_wrap((nzc + 1)) << 2)) >= al_wrap((cap * 3))))

# True iff tab can double its slot capacity without exceeding the 8,388,608-slot cap.
def acr_ets_core__i64t_can_grow_p(tab: Sequence[int]) -> bool:
    return al_bool((al_vec_ref(tab, acr_ets_core__it_off_cap()) < acr_ets_core__it_max_cap()))

# True when load falls to <= 12.5% (or empty) above the initial floor, warranting a hysteresis-safe shrink.
def acr_ets_core__i64t_should_shrink_p(tab: Sequence[int]) -> bool:
    cap = al_vec_ref(tab, acr_ets_core__it_off_cap())
    icap = al_vec_ref(tab, acr_ets_core__it_off_icap())
    nzc = al_wrap((al_vec_ref(tab, acr_ets_core__it_off_cnt()) - al_vec_ref(tab, acr_ets_core__it_off_has0())))
    return (
        al_bool((cap > icap)) and
        (al_bool(al_num_eq(nzc, 0)) or (al_bool((cap >= 64)) and al_bool((al_wrap((nzc << 3)) <= cap))))
    )

# Compute shrunk power-of-two slot capacity (>= init-cap, targeting <= 25% load post-shrink).
def acr_ets_core__i64t_shrink_target(tab: Sequence[int]) -> int:
    icap = al_vec_ref(tab, acr_ets_core__it_off_icap())
    nzc = al_wrap((al_vec_ref(tab, acr_ets_core__it_off_cnt()) - al_vec_ref(tab, acr_ets_core__it_off_has0())))
    need = al_wrap((nzc << 2))
    p = acr_ets_core__ets_pow2_cap((16 if (need < 16) else need), acr_ets_core__it_max_cap())
    if (p < icap):
        return icap
    else:
        return p

# Linear probe for nonzero key: returns slot >= 0 on hit or -(empty_slot + 1) < 0 on miss.
# local
def acr_ets_core__i64t_probe(tab: Sequence[int], key: int, slot: int, mask: int) -> int:
    k = al_vec_ref(tab, al_wrap((acr_ets_core__it_off_slots() + al_wrap((slot << 1)))))
    if al_num_eq(k, key):
        return slot
    elif al_num_eq(k, 0):
        return al_wrap((-1 - slot))
    else:
        return acr_ets_core__i64t_probe(tab, key, (al_wrap((slot + 1)) & mask), mask)

# Locate key: -2 if key == 0 and present, >= 0 for nonzero hit slot, -1 if absent.
def acr_ets_core__i64t_find_slot(tab: Sequence[int], key: int) -> int:
    if al_num_eq(key, 0):
        if al_num_eq(al_vec_ref(tab, acr_ets_core__it_off_has0()), 1):
            return -2
        else:
            return -1
    else:
        mask = al_vec_ref(tab, acr_ets_core__it_off_mask())
        seed = al_vec_ref(tab, acr_ets_core__it_off_seed())
        r = acr_ets_core__i64t_probe(tab, key, (acr_ets_core__splitmix61_seeded(key, seed) & mask), mask)
        if (r >= 0):
            return r
        else:
            return -1

# Retrieve value for key in O(1), or nil if absent.
def acr_ets_core__i64t_get(tab: Sequence[int], key: int) -> int | None:
    if al_num_eq(key, 0):
        if al_num_eq(al_vec_ref(tab, acr_ets_core__it_off_has0()), 1):
            return al_vec_ref(tab, acr_ets_core__it_off_val0())
        else:
            return None
    else:
        mask = al_vec_ref(tab, acr_ets_core__it_off_mask())
        seed = al_vec_ref(tab, acr_ets_core__it_off_seed())
        r = acr_ets_core__i64t_probe(tab, key, (acr_ets_core__splitmix61_seeded(key, seed) & mask), mask)
        if (r >= 0):
            return al_vec_ref(tab, al_wrap((al_wrap((acr_ets_core__it_off_slots() + al_wrap((r << 1)))) + 1)))
        else:
            return None

# Return t iff key is currently stored in tab.
def acr_ets_core__i64t_has(tab: Sequence[int], key: int) -> bool:
    return al_bool((not al_num_eq(acr_ets_core__i64t_find_slot(tab, key), -1)))

# Insert a distinct nonzero (key, val) pair into an empty slot during table resize.
# local
# !unique: dst: !i64-vec, -> !i64-vec
def acr_ets_core__i64t_rehash_insert(dst: list[int], key: int, val: int, slot: int, mask: int) -> list[int]:
    off = al_wrap((acr_ets_core__it_off_slots() + al_wrap((slot << 1))))
    if al_num_eq(al_vec_ref(dst, off), 0):
        return i64_vec_set(i64_vec_set(dst, off, key), al_wrap((off + 1)), val)
    else:
        return acr_ets_core__i64t_rehash_insert(dst, key, val, (al_wrap((slot + 1)) & mask), mask)

# Scan old slots [i..old-cap) and rehash all nonzero entries into dst under seed.
# local
# !unique: dst: !i64-vec, -> !i64-vec
def acr_ets_core__i64t_resize_loop(old: Sequence[int], dst: list[int], i: int, old_cap: int, nmask: int, seed: int) -> list[int]:
    if (i >= old_cap):
        return dst
    else:
        off = al_wrap((acr_ets_core__it_off_slots() + al_wrap((i << 1))))
        k = al_vec_ref(old, off)
        if al_num_eq(k, 0):
            return acr_ets_core__i64t_resize_loop(old, dst, al_wrap((i + 1)), old_cap, nmask, seed)
        else:
            v = al_vec_ref(old, al_wrap((off + 1)))
            return acr_ets_core__i64t_resize_loop(old, acr_ets_core__i64t_rehash_insert(dst, k, v, (acr_ets_core__splitmix61_seeded(k, seed) & nmask), nmask), al_wrap((i + 1)), old_cap, nmask, seed)

# Allocate a table of capacity ncap and rehash all entries from old (preserving key 0, seed, init-cap).
# !unique: -> !i64-vec
def acr_ets_core__i64t_resize_copy(old: Sequence[int], ncap: int) -> list[int]:
    if (ncap > acr_ets_core__it_max_cap()):
        raise RuntimeError("acr_ets_core: i64 shard capacity exceeded")
    else:
        ocap = al_vec_ref(old, acr_ets_core__it_off_cap())
        nmask = al_wrap((ncap - 1))
        seed = al_vec_ref(old, acr_ets_core__it_off_seed())
        d0: list[int] = ([0] * (al_wrap((acr_ets_core__it_off_slots() + al_wrap((ncap << 1))))))  # !unique
        d1: list[int] = i64_vec_set(
            i64_vec_set(i64_vec_set(d0, acr_ets_core__it_off_cap(), ncap), acr_ets_core__it_off_mask(), nmask),
            acr_ets_core__it_off_cnt(),
            al_vec_ref(old, acr_ets_core__it_off_cnt())
        )  # !unique
        d2: list[int] = i64_vec_set(
            i64_vec_set(
                i64_vec_set(
                    i64_vec_set(d1, acr_ets_core__it_off_has0(), al_vec_ref(old, acr_ets_core__it_off_has0())),
                    acr_ets_core__it_off_val0(),
                    al_vec_ref(old, acr_ets_core__it_off_val0())
                ),
                acr_ets_core__it_off_nid0(),
                al_vec_ref(old, acr_ets_core__it_off_nid0())
            ),
            acr_ets_core__it_off_seed(),
            seed
        )  # !unique
        d3: list[int] = i64_vec_set(d2, acr_ets_core__it_off_icap(), al_vec_ref(old, acr_ets_core__it_off_icap()))  # !unique
        return acr_ets_core__i64t_resize_loop(old, d3, 0, ocap, nmask, seed)

# Allocate a 2x-capacity table and rehash all entries from borrowed old table.
# !unique: -> !i64-vec
def acr_ets_core__i64t_grow_copy(old: Sequence[int]) -> list[int]:
    ocap = al_vec_ref(old, acr_ets_core__it_off_cap())
    if (ocap >= acr_ets_core__it_max_cap()):
        raise RuntimeError("acr_ets_core: i64 shard capacity exceeded")
    else:
        return acr_ets_core__i64t_resize_copy(old, al_wrap((ocap << 1)))

# Remap TTL node back-index array from old table slots to resized ntab slots.
# !unique: ntn: !i32-vec, -> !i32-vec
def acr_ets_core__i64t_remap_tnodes(old: Sequence[int], ntab: Sequence[int], otn: Sequence[int], ntn: list[int], i: int, ocap: int) -> list[int]:
    if (i >= ocap):
        return ntn
    else:
        nid = al_vec_ref(otn, i)
        if (nid < 0):
            return acr_ets_core__i64t_remap_tnodes(old, ntab, otn, ntn, al_wrap((i + 1)), ocap)
        else:
            k = al_vec_ref(old, al_wrap((acr_ets_core__it_off_slots() + al_wrap((i << 1)))))
            ns = acr_ets_core__i64t_find_slot(ntab, k)
            return acr_ets_core__i64t_remap_tnodes(old, ntab, otn, (i32_vec_set(ntn, ns, nid) if (ns >= 0) else ntn), al_wrap((i + 1)), ocap)

# Remap timing-wheel ht-slot back-pointers from old table slots to resized ntab slots.
# !unique: w: !i64-vec, -> !i64-vec
def acr_ets_core__i64t_remap_wheel(old: Sequence[int], ntab: Sequence[int], otn: Sequence[int], w: list[int], i: int, ocap: int) -> list[int]:
    if (i >= ocap):
        return w
    else:
        nid = al_vec_ref(otn, i)
        if (nid < 0):
            return acr_ets_core__i64t_remap_wheel(old, ntab, otn, w, al_wrap((i + 1)), ocap)
        else:
            k = al_vec_ref(old, al_wrap((acr_ets_core__it_off_slots() + al_wrap((i << 1)))))
            ns = acr_ets_core__i64t_find_slot(ntab, k)
            return acr_ets_core__i64t_remap_wheel(old, ntab, otn, (wh.wheel_set_ht(w, nid, ns) if (ns >= 0) else w), al_wrap((i + 1)), ocap)

# Insert or update (key, val) assuming capacity already suffices; sets ret0=slot (-2 for key 0).
# !unique: tab: !i64-vec, -> !i64-vec
def acr_ets_core__i64t_put_no_grow(tab: list[int], key: int, val: int) -> list[int]:
    if al_num_eq(key, 0):
        was0 = al_vec_ref(tab, acr_ets_core__it_off_has0())
        cnt = al_vec_ref(tab, acr_ets_core__it_off_cnt())
        t1: list[int] = i64_vec_set(
            i64_vec_set(i64_vec_set(tab, acr_ets_core__it_off_has0(), 1), acr_ets_core__it_off_val0(), val),
            acr_ets_core__it_off_cnt(),
            (al_wrap((cnt + 1)) if al_num_eq(was0, 0) else cnt)
        )  # !unique
        return i64_vec_set(t1, acr_ets_core__it_off_ret0(), -2)
    else:
        mask = al_vec_ref(tab, acr_ets_core__it_off_mask())
        seed = al_vec_ref(tab, acr_ets_core__it_off_seed())
        r = acr_ets_core__i64t_probe(tab, key, (acr_ets_core__splitmix61_seeded(key, seed) & mask), mask)
        if (r >= 0):
            off = al_wrap((acr_ets_core__it_off_slots() + al_wrap((r << 1))))
            return i64_vec_set(i64_vec_set(tab, al_wrap((off + 1)), val), acr_ets_core__it_off_ret0(), r)
        else:
            slot = al_wrap((-1 - r))
            off = al_wrap((acr_ets_core__it_off_slots() + al_wrap((slot << 1))))
            cnt = al_vec_ref(tab, acr_ets_core__it_off_cnt())
            t1: list[int] = i64_vec_set(
                i64_vec_set(i64_vec_set(tab, off, key), al_wrap((off + 1)), val),
                acr_ets_core__it_off_cnt(),
                al_wrap((cnt + 1))
            )  # !unique
            return i64_vec_set(t1, acr_ets_core__it_off_ret0(), slot)

# Insert or update (key, val) with automatic 2x growth at 75% load (no grow on update of existing key).
# !unique: tab: !i64-vec, -> !i64-vec
def acr_ets_core__i64t_put(tab: list[int], key: int, val: int) -> list[int]:
    if ((not al_num_eq(key, 0)) and al_truthy(acr_ets_core__i64t_needs_grow_p(tab))):
        hit = acr_ets_core__i64t_find_slot(tab, key)
        if (hit >= 0):
            return acr_ets_core__i64t_put_no_grow(tab, key, val)
        else:
            return acr_ets_core__i64t_put_no_grow(acr_ets_core__i64t_grow_copy(tab), key, val)
    else:
        return acr_ets_core__i64t_put_no_grow(tab, key, val)

# Pass 1 (TTL active): update timing-wheel ht-slot back-pointers along the backward-shift chain from hole.
# local
# !unique: w: !i64-vec, -> !i64-vec
def acr_ets_core__i64t_shift_wheel_loop(tab: Sequence[int], tn: Sequence[int], w: list[int], mask: int, seed: int, hole: int, cur: int) -> list[int]:
    k = al_vec_ref(tab, al_wrap((acr_ets_core__it_off_slots() + al_wrap((cur << 1)))))
    if al_num_eq(k, 0):
        return w
    else:
        home = (acr_ets_core__splitmix61_seeded(k, seed) & mask)
        if al_truthy(acr_ets_core__shift_needed_p(hole, cur, home, mask)):
            nid = al_vec_ref(tn, cur)
            w1: list[int] = (wh.wheel_set_ht(w, nid, hole) if (nid >= 0) else w)  # !unique
            return acr_ets_core__i64t_shift_wheel_loop(tab, tn, w1, mask, seed, cur, (al_wrap((cur + 1)) & mask))
        else:
            return acr_ets_core__i64t_shift_wheel_loop(tab, tn, w, mask, seed, hole, (al_wrap((cur + 1)) & mask))

# Update timing-wheel back-pointers prior to deleting slot hole from tab.
# !unique: w: !i64-vec, -> !i64-vec
def acr_ets_core__i64t_shift_wheel(tab: Sequence[int], tn: Sequence[int], w: list[int], hole: int) -> list[int]:
    mask = al_vec_ref(tab, acr_ets_core__it_off_mask())
    seed = al_vec_ref(tab, acr_ets_core__it_off_seed())
    return acr_ets_core__i64t_shift_wheel_loop(tab, tn, w, mask, seed, hole, (al_wrap((hole + 1)) & mask))

# Pass 2 (TTL active): shift tnodes entries along the backward-shift chain and clear vacated tail to -1.
# local
# !unique: tn: !i32-vec, -> !i32-vec
def acr_ets_core__i64t_shift_tn_loop(tab: Sequence[int], tn: list[int], mask: int, seed: int, hole: int, cur: int) -> list[int]:
    k = al_vec_ref(tab, al_wrap((acr_ets_core__it_off_slots() + al_wrap((cur << 1)))))
    if al_num_eq(k, 0):
        return i32_vec_set(tn, hole, -1)
    else:
        home = (acr_ets_core__splitmix61_seeded(k, seed) & mask)
        if al_truthy(acr_ets_core__shift_needed_p(hole, cur, home, mask)):
            nid = al_vec_ref(tn, cur)
            return acr_ets_core__i64t_shift_tn_loop(tab, i32_vec_set(tn, hole, nid), mask, seed, cur, (al_wrap((cur + 1)) & mask))
        else:
            return acr_ets_core__i64t_shift_tn_loop(tab, tn, mask, seed, hole, (al_wrap((cur + 1)) & mask))

# Shift TTL node index side array prior to deleting slot hole from tab.
# !unique: tn: !i32-vec, -> !i32-vec
def acr_ets_core__i64t_shift_tnodes(tab: Sequence[int], tn: list[int], hole: int) -> list[int]:
    mask = al_vec_ref(tab, acr_ets_core__it_off_mask())
    seed = al_vec_ref(tab, acr_ets_core__it_off_seed())
    return acr_ets_core__i64t_shift_tn_loop(tab, tn, mask, seed, hole, (al_wrap((hole + 1)) & mask))

# Pass 3: backward-shift [key, val] slots in tab and zero the vacated tail slot (0 tombstones).
# local
# !unique: tab: !i64-vec, -> !i64-vec
def acr_ets_core__i64t_shift_tab_loop(tab: list[int], mask: int, seed: int, hole: int, cur: int) -> list[int]:
    coff = al_wrap((acr_ets_core__it_off_slots() + al_wrap((cur << 1))))
    k = al_vec_ref(tab, coff)
    if al_num_eq(k, 0):
        hoff = al_wrap((acr_ets_core__it_off_slots() + al_wrap((hole << 1))))
        return i64_vec_set(i64_vec_set(tab, hoff, 0), al_wrap((hoff + 1)), 0)
    else:
        home = (acr_ets_core__splitmix61_seeded(k, seed) & mask)
        if al_truthy(acr_ets_core__shift_needed_p(hole, cur, home, mask)):
            v = al_vec_ref(tab, al_wrap((coff + 1)))
            hoff = al_wrap((acr_ets_core__it_off_slots() + al_wrap((hole << 1))))
            t1: list[int] = i64_vec_set(i64_vec_set(tab, hoff, k), al_wrap((hoff + 1)), v)  # !unique
            return acr_ets_core__i64t_shift_tab_loop(t1, mask, seed, cur, (al_wrap((cur + 1)) & mask))
        else:
            return acr_ets_core__i64t_shift_tab_loop(tab, mask, seed, hole, (al_wrap((cur + 1)) & mask))

# Delete occupied nonzero slot hole via backward-shift deletion and decrement live count.
# !unique: tab: !i64-vec, -> !i64-vec
def acr_ets_core__i64t_del_slot(tab: list[int], hole: int) -> list[int]:
    mask = al_vec_ref(tab, acr_ets_core__it_off_mask())
    seed = al_vec_ref(tab, acr_ets_core__it_off_seed())
    cnt = al_vec_ref(tab, acr_ets_core__it_off_cnt())
    t1: list[int] = acr_ets_core__i64t_shift_tab_loop(tab, mask, seed, hole, (al_wrap((hole + 1)) & mask))  # !unique
    return i64_vec_set(
        i64_vec_set(t1, acr_ets_core__it_off_cnt(), (al_wrap((cnt - 1)) if (cnt > 0) else 0)),
        acr_ets_core__it_off_ret0(),
        1
    )

# Delete key 0 if present, clearing has0/val0/nid0 and decrementing count; sets ret0=1 if deleted.
# !unique: tab: !i64-vec, -> !i64-vec
def acr_ets_core__i64t_del_zero(tab: list[int]) -> list[int]:
    if al_num_eq(al_vec_ref(tab, acr_ets_core__it_off_has0()), 0):
        return i64_vec_set(tab, acr_ets_core__it_off_ret0(), 0)
    else:
        cnt = al_vec_ref(tab, acr_ets_core__it_off_cnt())
        return i64_vec_set(
            i64_vec_set(
                i64_vec_set(
                    i64_vec_set(i64_vec_set(tab, acr_ets_core__it_off_has0(), 0), acr_ets_core__it_off_val0(), 0),
                    acr_ets_core__it_off_nid0(),
                    -1
                ),
                acr_ets_core__it_off_cnt(),
                (al_wrap((cnt - 1)) if (cnt > 0) else 0)
            ),
            acr_ets_core__it_off_ret0(),
            1
        )

# Delete key from tab (non-TTL fast path with automatic hysteresis shrink); sets ret0=1 if deleted.
# !unique: tab: !i64-vec, -> !i64-vec
def acr_ets_core__i64t_del(tab: list[int], key: int) -> list[int]:
    t1: list[int] = (
        acr_ets_core__i64t_del_zero(tab)
        if al_num_eq(key, 0)
        else (
            lambda slot:
                (
                    i64_vec_set(tab, acr_ets_core__it_off_ret0(), 0)
                    if (slot < 0)
                    else acr_ets_core__i64t_del_slot(tab, slot)
                )
        )(acr_ets_core__i64t_find_slot(tab, key))
    )  # !unique
    if (al_num_eq(al_vec_ref(t1, acr_ets_core__it_off_ret0()), 1) and
        al_truthy(acr_ets_core__i64t_should_shrink_p(t1))):
        return i64_vec_set(
            acr_ets_core__i64t_resize_copy(t1, acr_ets_core__i64t_shrink_target(t1)),
            acr_ets_core__it_off_ret0(),
            1
        )
    else:
        return t1

# Collect all live keys in tab into a list (descending scan, O(cap) no reverse).
# local
def acr_ets_core__i64t_keys_loop(tab: Sequence[int], i: int, acc: list[int]) -> list[int]:
    if (i < 0):
        if al_num_eq(al_vec_ref(tab, acr_ets_core__it_off_has0()), 1):
            return cons(0, acc)
        else:
            return acc
    else:
        k = al_vec_ref(tab, al_wrap((acr_ets_core__it_off_slots() + al_wrap((i << 1)))))
        return acr_ets_core__i64t_keys_loop(tab, al_wrap((i - 1)), (acc if al_num_eq(k, 0) else cons(k, acc)))

# Return all live keys stored in tab.
def acr_ets_core__i64t_keys(tab: Sequence[int]) -> list[int]:
    return acr_ets_core__i64t_keys_loop(tab, al_wrap((al_vec_ref(tab, acr_ets_core__it_off_cap()) - 1)), None)

# Header offset: slot capacity (power of two).
# local
def acr_ets_core__sm_off_cap() -> int:
    return 0

# Header offset: slot bitmask (cap - 1).
# local
def acr_ets_core__sm_off_mask() -> int:
    return 1

# Header offset: live entry count.
# local
def acr_ets_core__sm_off_cnt() -> int:
    return 2

# Header offset: slab bump pointer (bytes used).
# local
def acr_ets_core__sm_off_used() -> int:
    return 3

# Header offset: sum of live entry byte footprints in slab.
# local
def acr_ets_core__sm_off_live() -> int:
    return 4

# Header offset: bump high-water mark into side bigs vector.
# local
def acr_ets_core__sm_off_blen() -> int:
    return 5

# Header offset: count of live entries stored in side bigs vector.
# local
def acr_ets_core__sm_off_blive() -> int:
    return 6

# Header offset: per-table 60-bit HashDoS seed.
# local
def acr_ets_core__sm_off_seed() -> int:
    return 7

# Header offset: free-index stack depth in bfree.
# local
def acr_ets_core__sm_off_bfree() -> int:
    return 8

# Header offset: minimum initial slot capacity floor for shrink.
# local
def acr_ets_core__sm_off_icap() -> int:
    return 9

# Header offset: minimum initial slab byte floor for shrink.
# local
def acr_ets_core__sm_off_islab() -> int:
    return 10

# Header offset: scratch return slot 0.
# local
def acr_ets_core__sm_off_ret0() -> int:
    return 11

# Arena offset: start of interleaved [tag, slab_off] slots.
# local
def acr_ets_core__sm_off_slots() -> int:
    return 12

# Hard maximum slot count for string meta tables (12 + 2*8388608 <= 33554432).
# local
def acr_ets_core__sm_max_cap() -> int:
    return 8388608

# Hard maximum byte slab size per shard (256 MiB u8-vec-make limit).
# local
def acr_ets_core__sm_max_slab() -> int:
    return 268435456

# Hard maximum side-arena large-value slots per shard.
# local
def acr_ets_core__sm_max_bigs() -> int:
    return 8388608

# Inline vtag sentinel identifying a zero-copy side-arena value (>= 1024 B) in bigs[vid].
# local
def acr_ets_core__sm_side_val() -> int:
    return 16382

# Inline length sentinel marking an 8-byte slab header for keys >= 16383 B.
# local
def acr_ets_core__sm_large() -> int:
    return 16383

# Byte threshold at or above which string values are stored zero-copy in the side !vec str arena.
def acr_ets_core__strt_side_thresh() -> int:
    return 1024

# Allocate a zero-initialized keyed string metadata vector with capacity >= init-cap, slab floor, and seed.
# !unique: -> !i64-vec
def acr_ets_core__strt_new_meta_seeded(init_cap: int, init_slab: int, seed: int) -> list[int]:
    cap = acr_ets_core__ets_pow2_cap(init_cap, acr_ets_core__sm_max_cap())
    isl = acr_ets_core__align64((256 if (init_slab < 256) else (4194304 if (init_slab > 4194304) else init_slab)))
    m: list[int] = ([0] * (al_wrap((acr_ets_core__sm_off_slots() + al_wrap((cap << 1))))))  # !unique
    return i64_vec_set(
        i64_vec_set(
            i64_vec_set(
                i64_vec_set(
                    i64_vec_set(m, acr_ets_core__sm_off_cap(), cap),
                    acr_ets_core__sm_off_mask(),
                    al_wrap((cap - 1))
                ),
                acr_ets_core__sm_off_seed(),
                seed
            ),
            acr_ets_core__sm_off_icap(),
            cap
        ),
        acr_ets_core__sm_off_islab(),
        isl
    )

# Allocate an unseeded string metadata vector (seed = 0, slab floor 256 B) for standalone callers.
# !unique: -> !i64-vec
def acr_ets_core__strt_new_meta(init_cap: int) -> list[int]:
    return acr_ets_core__strt_new_meta_seeded(init_cap, 256, 0)

# Allocate an initial 64-byte-aligned byte slab (minimum 256 B, capped at 256 MiB).
# !unique: -> !u8-vec
def acr_ets_core__strt_new_slab(init_bytes: int) -> list[int]:
    sz = acr_ets_core__align64((
        256
        if (init_bytes < 256)
        else (acr_ets_core__sm_max_slab() if (init_bytes > acr_ets_core__sm_max_slab()) else init_bytes)
    ))
    return ([0] * sz)

# Read string table slot capacity.
def acr_ets_core__strt_cap(meta: Sequence[int]) -> int:
    return al_vec_ref(meta, acr_ets_core__sm_off_cap())

# Read string table slot mask (cap - 1).
def acr_ets_core__strt_mask(meta: Sequence[int]) -> int:
    return al_vec_ref(meta, acr_ets_core__sm_off_mask())

# Read string table live entry count.
def acr_ets_core__strt_size(meta: Sequence[int]) -> int:
    return al_vec_ref(meta, acr_ets_core__sm_off_cnt())

# Read current slab bump pointer (bytes used).
def acr_ets_core__strt_used(meta: Sequence[int]) -> int:
    return al_vec_ref(meta, acr_ets_core__sm_off_used())

# Read current sum of live entry byte footprints in the slab.
def acr_ets_core__strt_live(meta: Sequence[int]) -> int:
    return al_vec_ref(meta, acr_ets_core__sm_off_live())

# Read the 60-bit per-table HashDoS seed stored in meta.
def acr_ets_core__strt_seed(meta: Sequence[int]) -> int:
    return al_vec_ref(meta, acr_ets_core__sm_off_seed())

# Read minimum initial slab byte floor stored in meta.
def acr_ets_core__strt_init_slab(meta: Sequence[int]) -> int:
    return al_vec_ref(meta, acr_ets_core__sm_off_islab())

# Read bump high-water mark of the side large-value vector.
def acr_ets_core__strt_big_len(meta: Sequence[int]) -> int:
    return al_vec_ref(meta, acr_ets_core__sm_off_blen())

# Read count of live values currently stored in the side large-value vector.
def acr_ets_core__strt_big_live(meta: Sequence[int]) -> int:
    return al_vec_ref(meta, acr_ets_core__sm_off_blive())

# Read free-index stack depth in bfree.
def acr_ets_core__strt_bfree_len(meta: Sequence[int]) -> int:
    return al_vec_ref(meta, acr_ets_core__sm_off_bfree())

# True when inserting one new entry would reach the 75% load threshold.
def acr_ets_core__strt_needs_grow_p(meta: Sequence[int]) -> bool:
    return al_bool((al_wrap((al_wrap((al_vec_ref(meta, acr_ets_core__sm_off_cnt()) + 1)) << 2)) >= al_wrap((al_vec_ref(meta, acr_ets_core__sm_off_cap()) * 3))))

# True iff meta can double its slot capacity without exceeding the 8,388,608-slot cap.
def acr_ets_core__strt_can_grow_meta_p(meta: Sequence[int]) -> bool:
    return al_bool((al_vec_ref(meta, acr_ets_core__sm_off_cap()) < acr_ets_core__sm_max_cap()))

# True iff appending need bytes will fit in slab (directly, via growth, or via compaction) within 256 MiB.
def acr_ets_core__strt_can_fit_slab_p(meta: Sequence[int], slab: Sequence[int], need: int) -> bool:
    return (
        al_bool((al_wrap((al_vec_ref(meta, acr_ets_core__sm_off_used()) + need)) <= al_len(slab))) or
        (
            al_bool((al_wrap((al_vec_ref(meta, acr_ets_core__sm_off_used()) + need)) <= acr_ets_core__sm_max_slab())) or
            al_bool((al_wrap((al_vec_ref(meta, acr_ets_core__sm_off_live()) + need)) <= acr_ets_core__sm_max_slab()))
        )
    )

# True iff allocating one new side large-value slot will succeed within the 8,388,608-entry cap.
def acr_ets_core__strt_can_alloc_big_p(meta: Sequence[int]) -> bool:
    return (
        al_bool((al_vec_ref(meta, acr_ets_core__sm_off_bfree()) > 0)) or
        al_bool((al_vec_ref(meta, acr_ets_core__sm_off_blen()) < acr_ets_core__sm_max_bigs()))
    )

# True when slot load drops to <= 12.5% (or empty) above initial floor, triggering hysteresis-safe meta shrink.
def acr_ets_core__strt_should_shrink_meta_p(meta: Sequence[int]) -> bool:
    cap = al_vec_ref(meta, acr_ets_core__sm_off_cap())
    icap = al_vec_ref(meta, acr_ets_core__sm_off_icap())
    cnt = al_vec_ref(meta, acr_ets_core__sm_off_cnt())
    return (
        al_bool((cap > icap)) and
        (al_bool(al_num_eq(cnt, 0)) or (al_bool((cap >= 64)) and al_bool((al_wrap((cnt << 3)) <= cap))))
    )

# Compute shrunk power-of-two slot capacity (>= init-cap, targeting <= 25% load post-shrink).
def acr_ets_core__strt_shrink_meta_target(meta: Sequence[int]) -> int:
    icap = al_vec_ref(meta, acr_ets_core__sm_off_icap())
    need = al_wrap((al_vec_ref(meta, acr_ets_core__sm_off_cnt()) << 2))
    p = acr_ets_core__ets_pow2_cap((16 if (need < 16) else need), acr_ets_core__sm_max_cap())
    if (p < icap):
        return icap
    else:
        return p

# True when live slab bytes fall to 0 or <= 25% of slab capacity above init-slab.
def acr_ets_core__strt_should_shrink_slab_p(meta: Sequence[int], slab: Sequence[int]) -> bool:
    scap = al_len(slab)
    isl = al_vec_ref(meta, acr_ets_core__sm_off_islab())
    live = al_vec_ref(meta, acr_ets_core__sm_off_live())
    return (
        al_bool((scap > isl)) and
        (
            al_bool(al_num_eq(live, 0)) or
            (al_bool((scap >= 4096)) and al_bool((al_wrap((live << 2)) <= scap)))
        )
    )

# True when all side large values have been deleted and the backing vector holds > 32 empty slots.
def acr_ets_core__strt_should_reset_bigs_p(meta: Sequence[int], bigs: Sequence[str]) -> bool:
    return (
        al_bool(al_num_eq(al_vec_ref(meta, acr_ets_core__sm_off_blive()), 0)) and
        al_bool((al_len(bigs) > 32))
    )

# Pack (h31, klen, vlen) for an inline (< 1024 B) value into a positive 59-bit slot tag.
# local
def acr_ets_core__pack_inline_tag(h31: int, klen: int, vlen: int) -> int:
    if (klen < acr_ets_core__sm_large()):
        return (al_wrap((h31 << 28)) | (al_wrap((klen << 14)) | vlen))
    else:
        return (al_wrap((h31 << 28)) | 268435455)

# Pack (h31, klen) for a side-arena (>= 1024 B) value into a positive 59-bit slot tag.
# local
def acr_ets_core__pack_side_tag(h31: int, klen: int) -> int:
    kt = (klen if (klen < acr_ets_core__sm_large()) else acr_ets_core__sm_large())
    return (al_wrap((h31 << 28)) | (al_wrap((kt << 14)) | acr_ets_core__sm_side_val()))

# True iff tag denotes a large key (>= 16383 B) with a u32 klen header in slab.
# local
def acr_ets_core__tag_large_key_p(tag: int) -> bool:
    return al_bool(al_num_eq(((tag >> 14) & acr_ets_core__sm_large()), acr_ets_core__sm_large()))

# True iff tag denotes a value stored zero-copy in side bigs[vid].
# local
def acr_ets_core__tag_side_val_p(tag: int) -> bool:
    return al_bool(al_num_eq((tag & acr_ets_core__sm_large()), acr_ets_core__sm_side_val()))

# Extract 31-bit hash tag from slot tag.
# local
def acr_ets_core__tag_h31(tag: int) -> int:
    return (tag >> 28)

# Extract inline klen (valid when not tag-large-key-p).
# local
def acr_ets_core__tag_klen(tag: int) -> int:
    return ((tag >> 14) & acr_ets_core__sm_large())

# Extract inline vlen (valid when neither tag-large-key-p nor tag-side-val-p).
# local
def acr_ets_core__tag_vlen(tag: int) -> int:
    return (tag & acr_ets_core__sm_large())

# Total bytes required in slab for a (klen, vlen) entry (side values take only 4 B for u32 vid).
def acr_ets_core__strt_entry_need(klen: int, vlen: int) -> int:
    if (vlen >= acr_ets_core__strt_side_thresh()):
        if (klen < acr_ets_core__sm_large()):
            return al_wrap((klen + 4))
        else:
            return al_wrap((8 + klen))
    elif (klen < acr_ets_core__sm_large()):
        return al_wrap((klen + vlen))
    else:
        return al_wrap((8 + al_wrap((klen + vlen))))

# Total bytes currently occupied in slab by slot s.
def acr_ets_core__strt_slot_entry_bytes(meta: Sequence[int], slab: Sequence[int], s: int) -> int:
    moff = al_wrap((acr_ets_core__sm_off_slots() + al_wrap((s << 1))))
    tag = al_vec_ref(meta, moff)
    soff = al_vec_ref(meta, al_wrap((moff + 1)))
    if al_truthy(acr_ets_core__tag_side_val_p(tag)):
        if al_truthy(acr_ets_core__tag_large_key_p(tag)):
            return al_wrap((8 + u8_vec_u32_at(slab, soff)))
        else:
            return al_wrap((acr_ets_core__tag_klen(tag) + 4))
    elif al_truthy(acr_ets_core__tag_large_key_p(tag)):
        return al_wrap((8 + al_wrap((u8_vec_u32_at(slab, soff) + u8_vec_u32_at(slab, al_wrap((soff + 4)))))))
    else:
        return al_wrap((acr_ets_core__tag_klen(tag) + acr_ets_core__tag_vlen(tag)))

# Return side-arena value index vid >= 0 for slot s, or -1 if slot s stores its value inline in slab.
def acr_ets_core__strt_slot_side_vid(meta: Sequence[int], slab: Sequence[int], s: int) -> int:
    moff = al_wrap((acr_ets_core__sm_off_slots() + al_wrap((s << 1))))
    tag = al_vec_ref(meta, moff)
    if (not al_truthy(acr_ets_core__tag_side_val_p(tag))):
        return -1
    else:
        soff = al_vec_ref(meta, al_wrap((moff + 1)))
        if al_truthy(acr_ets_core__tag_large_key_p(tag)):
            return u8_vec_u32_at(slab, al_wrap((soff + 4)))
        else:
            return u8_vec_u32_at(slab, al_wrap((soff + acr_ets_core__tag_klen(tag))))

# Materialize n bytes at slab[off..off+n) into an immutable str while borrowing slab (used for <1 KiB only).
# local
def acr_ets_core__slab_read_str(slab: Sequence[int], off: int, n: int) -> str:
    if al_num_eq(n, 0):
        return ""
    elif al_num_eq(n, 1):
        return bytes_byte(al_vec_ref(slab, off))
    elif al_num_eq(n, 4):
        return bytes_u32(u8_vec_u32_at(slab, off))
    else:
        return bytes_from_tvec(al_vec_sub(slab, off, al_wrap((off + n))), 0, n)

# Tail-recursive 7-byte u56 chunk comparison for strings longer than 14 bytes.
# local
def acr_ets_core__slab_eq_long(slab: Sequence[int], off: int, s: str, i: int, n: int) -> bool:
    if (al_wrap((i + 7)) > n):
        tail_2 = al_wrap((n - 7))
        return al_bool(al_num_eq(u8_vec_u56_at(slab, al_wrap((off + tail_2))), bytes_u56_at(s, tail_2)))
    elif al_num_eq(u8_vec_u56_at(slab, al_wrap((off + i))), bytes_u56_at(s, i)):
        return acr_ets_core__slab_eq_long(slab, off, s, al_wrap((i + 7)), n)
    else:
        return None

# Zero-allocation inline byte comparison of slab[off..off+n) against str s of length n.
# local
def acr_ets_core__slab_eq_str(slab: Sequence[int], off: int, s: str, n: int) -> bool:
    if al_num_eq(n, 0):
        return True
    elif al_num_eq(n, 1):
        return al_bool(al_num_eq(al_vec_ref(slab, off), al_at(s, 0)))
    elif al_num_eq(n, 2):
        return al_bool(al_num_eq(u8_vec_u16_at(slab, off), bytes_u16_at(s, 0)))
    elif al_num_eq(n, 3):
        return (
            al_bool(al_num_eq(u8_vec_u16_at(slab, off), bytes_u16_at(s, 0))) and
            al_bool(al_num_eq(al_vec_ref(slab, al_wrap((off + 2))), al_at(s, 2)))
        )
    elif (n <= 6):
        d = al_wrap((n - 4))
        return (
            al_bool(al_num_eq(u8_vec_u32_at(slab, off), bytes_u32_at(s, 0))) and
            al_bool(al_num_eq(u8_vec_u32_at(slab, al_wrap((off + d))), bytes_u32_at(s, d)))
        )
    elif al_num_eq(n, 7):
        return al_bool(al_num_eq(u8_vec_u56_at(slab, off), bytes_u56_at(s, 0)))
    elif (n <= 14):
        d = al_wrap((n - 7))
        return (
            al_bool(al_num_eq(u8_vec_u56_at(slab, off), bytes_u56_at(s, 0))) and
            al_bool(al_num_eq(u8_vec_u56_at(slab, al_wrap((off + d))), bytes_u56_at(s, d)))
        )
    else:
        return acr_ets_core__slab_eq_long(slab, off, s, 0, n)

# Check whether occupied slot with (tag, soff) matches (key, klen, h31).
# local
def acr_ets_core__slot_key_match_p(slab: Sequence[int], tag: int, soff: int, key: str, klen: int, h31: int) -> bool:
    if (not al_num_eq(acr_ets_core__tag_h31(tag), h31)):
        return None
    elif al_truthy(acr_ets_core__tag_large_key_p(tag)):
        return (
            acr_ets_core__slab_eq_str(slab, al_wrap((soff + 8)), key, klen)
            if al_num_eq(u8_vec_u32_at(slab, soff), klen)
            else None
        )
    else:
        return (
            acr_ets_core__slab_eq_str(slab, soff, key, klen)
            if al_num_eq(acr_ets_core__tag_klen(tag), klen)
            else None
        )

# Linear probe for small key (klen < 16383): checks both h31 and klen in one integer compare.
# local
def acr_ets_core__strt_probe_small(meta: Sequence[int], slab: Sequence[int], mask: int, key: str, klen: int, want_hk: int, h31: int, slot: int) -> int:
    moff = al_wrap((acr_ets_core__sm_off_slots() + al_wrap((slot << 1))))
    tag = al_vec_ref(meta, moff)
    if al_num_eq(tag, 0):
        return al_wrap((-1 - slot))
    elif (al_num_eq((tag >> 14), want_hk) and
        al_truthy(acr_ets_core__slab_eq_str(slab, al_vec_ref(meta, al_wrap((moff + 1))), key, klen))):
        return slot
    else:
        return acr_ets_core__strt_probe_small(meta, slab, mask, key, klen, want_hk, h31, (al_wrap((slot + 1)) & mask))

# Linear probe for large key (klen >= 16383).
# local
def acr_ets_core__strt_probe_large(meta: Sequence[int], slab: Sequence[int], mask: int, key: str, klen: int, h31: int, slot: int) -> int:
    moff = al_wrap((acr_ets_core__sm_off_slots() + al_wrap((slot << 1))))
    tag = al_vec_ref(meta, moff)
    if al_num_eq(tag, 0):
        return al_wrap((-1 - slot))
    elif al_truthy(acr_ets_core__slot_key_match_p(slab, tag, al_vec_ref(meta, al_wrap((moff + 1))), key, klen, h31)):
        return slot
    else:
        return acr_ets_core__strt_probe_large(meta, slab, mask, key, klen, h31, (al_wrap((slot + 1)) & mask))

# Locate string key: returns slot >= 0 on hit, or -(empty_slot + 1) < 0 on miss.
def acr_ets_core__strt_find_slot(meta: Sequence[int], slab: Sequence[int], key: str, h31: int) -> int:
    mask = al_vec_ref(meta, acr_ets_core__sm_off_mask())
    klen = al_len(key)
    if (klen < acr_ets_core__sm_large()):
        return acr_ets_core__strt_probe_small(meta, slab, mask, key, klen, (al_wrap((h31 << 14)) | klen), h31, (h31 & mask))
    else:
        return acr_ets_core__strt_probe_large(meta, slab, mask, key, klen, h31, (h31 & mask))

# Return the stored value at occupied slot s (zero-copy from bigs for >=1 KiB values).
def acr_ets_core__strt_slot_val_at(meta: Sequence[int], slab: Sequence[int], bigs: Sequence[str], s: int) -> str:
    moff = al_wrap((acr_ets_core__sm_off_slots() + al_wrap((s << 1))))
    tag = al_vec_ref(meta, moff)
    soff = al_vec_ref(meta, al_wrap((moff + 1)))
    if al_truthy(acr_ets_core__tag_side_val_p(tag)):
        vid = (
            u8_vec_u32_at(slab, al_wrap((soff + 4)))
            if al_truthy(acr_ets_core__tag_large_key_p(tag))
            else u8_vec_u32_at(slab, al_wrap((soff + acr_ets_core__tag_klen(tag))))
        )
        return al_vec_ref(bigs, vid)
    elif al_truthy(acr_ets_core__tag_large_key_p(tag)):
        kl = u8_vec_u32_at(slab, soff)
        vl = u8_vec_u32_at(slab, al_wrap((soff + 4)))
        return acr_ets_core__slab_read_str(slab, al_wrap((al_wrap((soff + 8)) + kl)), vl)
    else:
        return acr_ets_core__slab_read_str(slab, al_wrap((soff + acr_ets_core__tag_klen(tag))), acr_ets_core__tag_vlen(tag))

# Lookup string key in O(1), returning stored value (zero-copy for >=1 KiB) or nil if absent.
def acr_ets_core__strt_get(meta: Sequence[int], slab: Sequence[int], bigs: Sequence[str], key: str, h31: int) -> str | None:
    r = acr_ets_core__strt_find_slot(meta, slab, key, h31)
    if (r >= 0):
        return acr_ets_core__strt_slot_val_at(meta, slab, bigs, r)
    else:
        return None

# Return t iff string key is present.
def acr_ets_core__strt_has(meta: Sequence[int], slab: Sequence[int], key: str, h31: int) -> bool:
    return al_bool((acr_ets_core__strt_find_slot(meta, slab, key, h31) >= 0))

# True iff updating occupied inline slot s with a small value (<1024 B) fits in place in slab.
def acr_ets_core__strt_slot_inplace_ok_p(meta: Sequence[int], s: int, new_vlen: int) -> bool:
    tag = al_vec_ref(meta, al_wrap((acr_ets_core__sm_off_slots() + al_wrap((s << 1)))))
    return (
        al_bool((not al_truthy(acr_ets_core__tag_large_key_p(tag)))) and
        (
            al_bool((not al_truthy(acr_ets_core__tag_side_val_p(tag)))) and
            (
                al_bool((new_vlen < acr_ets_core__strt_side_thresh())) and
                al_bool((new_vlen <= acr_ets_core__tag_vlen(tag)))
            )
        )
    )

# Overwrite an existing inline slot's value bytes in place in slab (0 bump advance).
# !unique: slab: !u8-vec, -> !u8-vec
def acr_ets_core__strt_write_slab_val_inplace(meta: Sequence[int], slab: list[int], s: int, val: str) -> list[int]:
    vl = al_len(val)
    if al_num_eq(vl, 0):
        return slab
    else:
        moff = al_wrap((acr_ets_core__sm_off_slots() + al_wrap((s << 1))))
        kl = acr_ets_core__tag_klen(al_vec_ref(meta, moff))
        soff = al_vec_ref(meta, al_wrap((moff + 1)))
        return u8_vec_copy_str(slab, al_wrap((soff + kl)), val)

# Update meta tag and live byte count after an in-place inline value overwrite at slot s.
# !unique: meta: !i64-vec, -> !i64-vec
def acr_ets_core__strt_meta_update_inplace(meta: list[int], s: int, h31: int, new_vlen: int) -> list[int]:
    moff = al_wrap((acr_ets_core__sm_off_slots() + al_wrap((s << 1))))
    tag = al_vec_ref(meta, moff)
    kl = acr_ets_core__tag_klen(tag)
    old_vl = acr_ets_core__tag_vlen(tag)
    live = al_vec_ref(meta, acr_ets_core__sm_off_live())
    nt = acr_ets_core__pack_inline_tag(h31, kl, new_vlen)
    return i64_vec_set(
        i64_vec_set(meta, moff, nt),
        acr_ets_core__sm_off_live(),
        al_wrap((live - al_wrap((old_vl - new_vlen))))
    )

# True iff appending need bytes fits in slab without compaction or growth.
def acr_ets_core__strt_slab_fits_p(meta: Sequence[int], slab: Sequence[int], need: int) -> bool:
    return al_bool((al_wrap((al_vec_ref(meta, acr_ets_core__sm_off_used()) + need)) <= al_len(slab)))

# True iff compacting dead slab bytes (dead >= live or hitting 256 MiB) should run instead of growing.
def acr_ets_core__strt_slab_should_compact_p(meta: Sequence[int], slab: Sequence[int], need: int) -> bool:
    live = al_vec_ref(meta, acr_ets_core__sm_off_live())
    used = al_vec_ref(meta, acr_ets_core__sm_off_used())
    return (
        al_bool((al_wrap((live + need)) <= acr_ets_core__sm_max_slab())) and
        (
            al_bool((al_wrap((used - live)) >= live)) or
            al_bool((al_wrap((used + need)) > acr_ets_core__sm_max_slab()))
        )
    )

# Compute 64-byte-aligned slab capacity >= max(256, min-bytes), capped at 256 MiB.
def acr_ets_core__strt_slab_target_cap(min_bytes: int) -> int:
    if (min_bytes > acr_ets_core__sm_max_slab()):
        raise RuntimeError("acr_ets_core: string shard slab capacity exceeded")
    else:
        a = acr_ets_core__align64((256 if (min_bytes < 256) else min_bytes))
        if (a > acr_ets_core__sm_max_slab()):
            return acr_ets_core__sm_max_slab()
        else:
            return a

# Compaction Pass 1: copy all live entries sequentially into fresh nslab while borrowing meta & old-slab.
# local
# !unique: nslab: !u8-vec, -> !u8-vec
def acr_ets_core__strt_compact_slab_loop(meta: Sequence[int], oslab: Sequence[int], nslab: list[int], s: int, cap: int, cur: int) -> list[int]:
    if (s >= cap):
        return nslab
    else:
        moff = al_wrap((acr_ets_core__sm_off_slots() + al_wrap((s << 1))))
        tag = al_vec_ref(meta, moff)
        if al_num_eq(tag, 0):
            return acr_ets_core__strt_compact_slab_loop(meta, oslab, nslab, al_wrap((s + 1)), cap, cur)
        else:
            soff = al_vec_ref(meta, al_wrap((moff + 1)))
            eb = acr_ets_core__strt_slot_entry_bytes(meta, oslab, s)
            ns1: list[int] = (u8_vec_copy(nslab, cur, oslab, soff, eb) if (eb > 0) else nslab)  # !unique
            return acr_ets_core__strt_compact_slab_loop(meta, oslab, ns1, al_wrap((s + 1)), cap, al_wrap((cur + eb)))

# Allocate and populate a compacted slab targeting ~1.25x (live + need) bytes (tight memory footprint).
# !unique: -> !u8-vec
def acr_ets_core__strt_compact_slab(meta: Sequence[int], oslab: Sequence[int], need: int) -> list[int]:
    live = al_vec_ref(meta, acr_ets_core__sm_off_live())
    isl = al_vec_ref(meta, acr_ets_core__sm_off_islab())
    req = al_wrap((live + need))
    pad = al_wrap((req + (req >> 2)))
    want = (isl if (pad < isl) else pad)
    tcap = acr_ets_core__strt_slab_target_cap((req if (want > acr_ets_core__sm_max_slab()) else want))
    return acr_ets_core__strt_compact_slab_loop(meta, oslab, ([0] * tcap), 0, al_vec_ref(meta, acr_ets_core__sm_off_cap()), 0)

# Allocate and populate a shrunk slab targeting max(init-slab, ~1.5x live bytes) after mass deletes.
# !unique: -> !u8-vec
def acr_ets_core__strt_shrink_slab(meta: Sequence[int], oslab: Sequence[int]) -> list[int]:
    live = al_vec_ref(meta, acr_ets_core__sm_off_live())
    isl = al_vec_ref(meta, acr_ets_core__sm_off_islab())
    want = al_wrap((live + (live >> 1)))
    tcap = acr_ets_core__strt_slab_target_cap((isl if (want < isl) else want))
    return acr_ets_core__strt_compact_slab_loop(meta, oslab, ([0] * tcap), 0, al_vec_ref(meta, acr_ets_core__sm_off_cap()), 0)

# Compaction Pass 2: rewrite each live slot's slab_off to match compacted layout and reset used=live.
# local
# !unique: meta: !i64-vec, -> !i64-vec
def acr_ets_core__strt_compact_meta_loop(meta: list[int], oslab: Sequence[int], s: int, cap: int, cur: int) -> list[int]:
    if (s >= cap):
        return i64_vec_set(i64_vec_set(meta, acr_ets_core__sm_off_used(), cur), acr_ets_core__sm_off_live(), cur)
    else:
        moff = al_wrap((acr_ets_core__sm_off_slots() + al_wrap((s << 1))))
        tag = al_vec_ref(meta, moff)
        if al_num_eq(tag, 0):
            return acr_ets_core__strt_compact_meta_loop(meta, oslab, al_wrap((s + 1)), cap, cur)
        else:
            eb = acr_ets_core__strt_slot_entry_bytes(meta, oslab, s)
            return acr_ets_core__strt_compact_meta_loop(i64_vec_set(meta, al_wrap((moff + 1)), cur), oslab, al_wrap((s + 1)), cap, al_wrap((cur + eb)))

# Rewrite slot offsets in meta after strt-compact-slab or strt-shrink-slab while old slab is borrowed.
# !unique: meta: !i64-vec, -> !i64-vec
def acr_ets_core__strt_compact_meta(meta: list[int], oslab: Sequence[int]) -> list[int]:
    cap = al_vec_ref(meta, acr_ets_core__sm_off_cap())
    return acr_ets_core__strt_compact_meta_loop(meta, oslab, 0, cap, 0)

# Grow slab by ~1.5x (up to 256 MiB) and bulk-copy used bytes via u8-vec-copy.
# !unique: -> !u8-vec
def acr_ets_core__strt_grow_slab(slab: Sequence[int], used: int, need: int) -> list[int]:
    scap = al_len(slab)
    g15 = al_wrap((scap + (scap >> 1)))
    req = al_wrap((used + need))
    reqp = al_wrap((req + (req >> 3)))
    want = (g15 if (g15 > reqp) else reqp)
    ncap = acr_ets_core__strt_slab_target_cap((req if (want > acr_ets_core__sm_max_slab()) else want))
    ns: list[int] = ([0] * ncap)  # !unique
    if (used > 0):
        return u8_vec_copy(ns, 0, slab, 0, used)
    else:
        return ns

# Append inline (<1024 B val) (key, val) entry into slab at offset off.
# !unique: slab: !u8-vec, -> !u8-vec
def acr_ets_core__strt_write_slab_entry(slab: list[int], off: int, key: str, val: str) -> list[int]:
    kl = al_len(key)
    vl = al_len(val)
    if (kl < acr_ets_core__sm_large()):
        s1: list[int] = (u8_vec_copy_str(slab, off, key) if (kl > 0) else slab)  # !unique
        if (vl > 0):
            return u8_vec_copy_str(s1, al_wrap((off + kl)), val)
        else:
            return s1
    else:
        s0: list[int] = u8_vec_set_u32(u8_vec_set_u32(slab, off, kl), al_wrap((off + 4)), vl)  # !unique
        s1: list[int] = (u8_vec_copy_str(s0, al_wrap((off + 8)), key) if (kl > 0) else s0)  # !unique
        if (vl > 0):
            return u8_vec_copy_str(s1, al_wrap((al_wrap((off + 8)) + kl)), val)
        else:
            return s1

# Append side-arena (>=1024 B val) entry ([key][u32 vid] or [u32 klen][u32 vid][key]) into slab at off.
# !unique: slab: !u8-vec, -> !u8-vec
def acr_ets_core__strt_write_slab_side_entry(slab: list[int], off: int, key: str, vid: int) -> list[int]:
    kl = al_len(key)
    if (kl < acr_ets_core__sm_large()):
        s1: list[int] = (u8_vec_copy_str(slab, off, key) if (kl > 0) else slab)  # !unique
        return u8_vec_set_u32(s1, al_wrap((off + kl)), vid)
    else:
        s0: list[int] = u8_vec_set_u32(u8_vec_set_u32(slab, off, kl), al_wrap((off + 4)), vid)  # !unique
        if (kl > 0):
            return u8_vec_copy_str(s0, al_wrap((off + 8)), key)
        else:
            return s0

# Write inline-val slot s and update cnt/used/live (old-bytes=0 on fresh insert).
# !unique: meta: !i64-vec, -> !i64-vec
def acr_ets_core__strt_meta_write_slot(meta: list[int], s: int, h31: int, klen: int, vlen: int, new_off: int, need: int, old_bytes: int, is_new: bool) -> list[int]:
    moff = al_wrap((acr_ets_core__sm_off_slots() + al_wrap((s << 1))))
    tag = acr_ets_core__pack_inline_tag(h31, klen, vlen)
    cnt = al_vec_ref(meta, acr_ets_core__sm_off_cnt())
    live = al_vec_ref(meta, acr_ets_core__sm_off_live())
    m1: list[int] = i64_vec_set(i64_vec_set(meta, moff, tag), al_wrap((moff + 1)), new_off)  # !unique
    m2: list[int] = i64_vec_set(
        i64_vec_set(m1, acr_ets_core__sm_off_used(), al_wrap((new_off + need))),
        acr_ets_core__sm_off_live(),
        al_wrap((al_wrap((live - old_bytes)) + need))
    )  # !unique
    if al_truthy(is_new):
        return i64_vec_set(m2, acr_ets_core__sm_off_cnt(), al_wrap((cnt + 1)))
    else:
        return m2

# Write side-val slot s and update cnt/used/live (old-bytes=0 on fresh insert).
# !unique: meta: !i64-vec, -> !i64-vec
def acr_ets_core__strt_meta_write_side_slot(meta: list[int], s: int, h31: int, klen: int, new_off: int, need: int, old_bytes: int, is_new: bool) -> list[int]:
    moff = al_wrap((acr_ets_core__sm_off_slots() + al_wrap((s << 1))))
    tag = acr_ets_core__pack_side_tag(h31, klen)
    cnt = al_vec_ref(meta, acr_ets_core__sm_off_cnt())
    live = al_vec_ref(meta, acr_ets_core__sm_off_live())
    m1: list[int] = i64_vec_set(i64_vec_set(meta, moff, tag), al_wrap((moff + 1)), new_off)  # !unique
    m2: list[int] = i64_vec_set(
        i64_vec_set(m1, acr_ets_core__sm_off_used(), al_wrap((new_off + need))),
        acr_ets_core__sm_off_live(),
        al_wrap((al_wrap((live - old_bytes)) + need))
    )  # !unique
    if al_truthy(is_new):
        return i64_vec_set(m2, acr_ets_core__sm_off_cnt(), al_wrap((cnt + 1)))
    else:
        return m2

# Update meta counters when allocating one side large-value slot (from bfree if non-empty, else bump).
# !unique: meta: !i64-vec, -> !i64-vec
def acr_ets_core__strt_meta_alloc_big(meta: list[int], from_free: bool) -> list[int]:
    blive = al_vec_ref(meta, acr_ets_core__sm_off_blive())
    if al_truthy(from_free):
        bf = al_vec_ref(meta, acr_ets_core__sm_off_bfree())
        return i64_vec_set(
            i64_vec_set(meta, acr_ets_core__sm_off_bfree(), al_wrap((bf - 1))),
            acr_ets_core__sm_off_blive(),
            al_wrap((blive + 1))
        )
    else:
        blen = al_vec_ref(meta, acr_ets_core__sm_off_blen())
        return i64_vec_set(
            i64_vec_set(meta, acr_ets_core__sm_off_blen(), al_wrap((blen + 1))),
            acr_ets_core__sm_off_blive(),
            al_wrap((blive + 1))
        )

# Update meta counters when freeing one side large-value slot onto bfree.
# !unique: meta: !i64-vec, -> !i64-vec
def acr_ets_core__strt_meta_free_big(meta: list[int]) -> list[int]:
    bf = al_vec_ref(meta, acr_ets_core__sm_off_bfree())
    blive = al_vec_ref(meta, acr_ets_core__sm_off_blive())
    return i64_vec_set(
        i64_vec_set(meta, acr_ets_core__sm_off_bfree(), al_wrap((bf + 1))),
        acr_ets_core__sm_off_blive(),
        (al_wrap((blive - 1)) if (blive > 0) else 0)
    )

# Reset side-arena bump/freelist counters after reclaiming an empty bigs vector.
# !unique: meta: !i64-vec, -> !i64-vec
def acr_ets_core__strt_meta_reset_bigs(meta: list[int]) -> list[int]:
    return i64_vec_set(i64_vec_set(meta, acr_ets_core__sm_off_blen(), 0), acr_ets_core__sm_off_bfree(), 0)

# Copy [i..n) entries from src string vector into fresh dst string vector.
# local
# !unique: dst: (!vec str), -> (!vec str)
def acr_ets_core__copy_str_vec(src: Sequence[str], dst: list[str], i: int, n: int) -> list[str]:
    if (i >= n):
        return dst
    else:
        return acr_ets_core__copy_str_vec(src, vec_set(dst, i, al_vec_ref(src, i)), al_wrap((i + 1)), n)

# Grow side bigs vector by ~1.5x (min 16, max 8,388,608) while preserving indices.
# !unique: -> (!vec str)
def acr_ets_core__strt_grow_bigs(bigs: Sequence[str]) -> list[str]:
    ocap = al_len(bigs)
    g15 = (16 if (ocap < 16) else al_wrap((ocap + (ocap >> 1))))
    ncap = (acr_ets_core__sm_max_bigs() if (g15 > acr_ets_core__sm_max_bigs()) else g15)
    return acr_ets_core__copy_str_vec(bigs, ([""] * ncap), 0, ocap)

# Copy [i..n) entries from src i32-vec into fresh dst i32-vec.
# local
# !unique: dst: !i32-vec, -> !i32-vec
def acr_ets_core__copy_i32_vec(src: Sequence[int], dst: list[int], i: int, n: int) -> list[int]:
    if (i >= n):
        return dst
    else:
        return acr_ets_core__copy_i32_vec(src, i32_vec_set(dst, i, al_vec_ref(src, i)), al_wrap((i + 1)), n)

# Grow bfree i32-vec to match ncap (matching bigs capacity so freeing never overflows bfree).
# !unique: -> !i32-vec
def acr_ets_core__strt_grow_bfree(bfree: Sequence[int], bfree_len: int, ncap: int) -> list[int]:
    return acr_ets_core__copy_i32_vec(bfree, ([0] * ncap), 0, bfree_len)

# Rehash one (tag, soff) slot into an empty bucket of resized meta dst.
# local
# !unique: dst: !i64-vec, -> !i64-vec
def acr_ets_core__strt_rehash_put(dst: list[int], tag: int, soff: int, slot: int, nmask: int) -> list[int]:
    moff = al_wrap((acr_ets_core__sm_off_slots() + al_wrap((slot << 1))))
    if al_num_eq(al_vec_ref(dst, moff), 0):
        return i64_vec_set(i64_vec_set(dst, moff, tag), al_wrap((moff + 1)), soff)
    else:
        return acr_ets_core__strt_rehash_put(dst, tag, soff, (al_wrap((slot + 1)) & nmask), nmask)

# Single-pass meta resize loop: rehashes directly from stored h31 without touching slab.
# local
# !unique: dst: !i64-vec, -> !i64-vec
def acr_ets_core__strt_meta_resize_loop(old: Sequence[int], dst: list[int], i: int, ocap: int, nmask: int) -> list[int]:
    if (i >= ocap):
        return dst
    else:
        moff = al_wrap((acr_ets_core__sm_off_slots() + al_wrap((i << 1))))
        tag = al_vec_ref(old, moff)
        if al_num_eq(tag, 0):
            return acr_ets_core__strt_meta_resize_loop(old, dst, al_wrap((i + 1)), ocap, nmask)
        else:
            soff = al_vec_ref(old, al_wrap((moff + 1)))
            return acr_ets_core__strt_meta_resize_loop(old, acr_ets_core__strt_rehash_put(dst, tag, soff, (acr_ets_core__tag_h31(tag) & nmask), nmask), al_wrap((i + 1)), ocap, nmask)

# Allocate a string metadata table of capacity ncap and rehash all entries in one pass (preserving headers).
# !unique: -> !i64-vec
def acr_ets_core__strt_meta_resize_copy(old: Sequence[int], ncap: int) -> list[int]:
    if (ncap > acr_ets_core__sm_max_cap()):
        raise RuntimeError("acr_ets_core: string shard capacity exceeded")
    else:
        ocap = al_vec_ref(old, acr_ets_core__sm_off_cap())
        nmask = al_wrap((ncap - 1))
        d0: list[int] = ([0] * (al_wrap((acr_ets_core__sm_off_slots() + al_wrap((ncap << 1))))))  # !unique
        d1: list[int] = i64_vec_set(
            i64_vec_set(i64_vec_set(d0, acr_ets_core__sm_off_cap(), ncap), acr_ets_core__sm_off_mask(), nmask),
            acr_ets_core__sm_off_cnt(),
            al_vec_ref(old, acr_ets_core__sm_off_cnt())
        )  # !unique
        d2: list[int] = i64_vec_set(
            i64_vec_set(
                i64_vec_set(d1, acr_ets_core__sm_off_used(), al_vec_ref(old, acr_ets_core__sm_off_used())),
                acr_ets_core__sm_off_live(),
                al_vec_ref(old, acr_ets_core__sm_off_live())
            ),
            acr_ets_core__sm_off_blen(),
            al_vec_ref(old, acr_ets_core__sm_off_blen())
        )  # !unique
        d3: list[int] = i64_vec_set(
            i64_vec_set(
                i64_vec_set(d2, acr_ets_core__sm_off_blive(), al_vec_ref(old, acr_ets_core__sm_off_blive())),
                acr_ets_core__sm_off_seed(),
                al_vec_ref(old, acr_ets_core__sm_off_seed())
            ),
            acr_ets_core__sm_off_bfree(),
            al_vec_ref(old, acr_ets_core__sm_off_bfree())
        )  # !unique
        d4: list[int] = i64_vec_set(
            i64_vec_set(d3, acr_ets_core__sm_off_icap(), al_vec_ref(old, acr_ets_core__sm_off_icap())),
            acr_ets_core__sm_off_islab(),
            al_vec_ref(old, acr_ets_core__sm_off_islab())
        )  # !unique
        return acr_ets_core__strt_meta_resize_loop(old, d4, 0, ocap, nmask)

# Allocate a 2x-capacity string metadata table and rehash all entries in one pass.
# !unique: -> !i64-vec
def acr_ets_core__strt_meta_grow_copy(old: Sequence[int]) -> list[int]:
    ocap = al_vec_ref(old, acr_ets_core__sm_off_cap())
    if (ocap >= acr_ets_core__sm_max_cap()):
        raise RuntimeError("acr_ets_core: string shard capacity exceeded")
    else:
        return acr_ets_core__strt_meta_resize_copy(old, al_wrap((ocap << 1)))

# Find the exact slot in resized nmeta carrying (tag, soff) by probing from (tag-h31 & nmask).
# local
def acr_ets_core__strt_find_by_soff(nmeta: Sequence[int], tag: int, soff: int, slot: int, nmask: int) -> int:
    moff = al_wrap((acr_ets_core__sm_off_slots() + al_wrap((slot << 1))))
    nt = al_vec_ref(nmeta, moff)
    if al_num_eq(nt, 0):
        return -1
    elif (al_num_eq(nt, tag) and al_num_eq(al_vec_ref(nmeta, al_wrap((moff + 1))), soff)):
        return slot
    else:
        return acr_ets_core__strt_find_by_soff(nmeta, tag, soff, (al_wrap((slot + 1)) & nmask), nmask)

# Remap TTL node back-index array from old meta slots to resized nmeta slots.
# !unique: ntn: !i32-vec, -> !i32-vec
def acr_ets_core__strt_remap_tnodes(old: Sequence[int], nmeta: Sequence[int], otn: Sequence[int], ntn: list[int], i: int, ocap: int) -> list[int]:
    if (i >= ocap):
        return ntn
    else:
        nid = al_vec_ref(otn, i)
        if (nid < 0):
            return acr_ets_core__strt_remap_tnodes(old, nmeta, otn, ntn, al_wrap((i + 1)), ocap)
        else:
            moff = al_wrap((acr_ets_core__sm_off_slots() + al_wrap((i << 1))))
            tag = al_vec_ref(old, moff)
            soff = al_vec_ref(old, al_wrap((moff + 1)))
            nmask = al_vec_ref(nmeta, acr_ets_core__sm_off_mask())
            ns = acr_ets_core__strt_find_by_soff(nmeta, tag, soff, (acr_ets_core__tag_h31(tag) & nmask), nmask)
            return acr_ets_core__strt_remap_tnodes(old, nmeta, otn, (i32_vec_set(ntn, ns, nid) if (ns >= 0) else ntn), al_wrap((i + 1)), ocap)

# Remap timing-wheel ht-slot back-pointers from old meta slots to resized nmeta slots.
# !unique: w: !i64-vec, -> !i64-vec
def acr_ets_core__strt_remap_wheel(old: Sequence[int], nmeta: Sequence[int], otn: Sequence[int], w: list[int], i: int, ocap: int) -> list[int]:
    if (i >= ocap):
        return w
    else:
        nid = al_vec_ref(otn, i)
        if (nid < 0):
            return acr_ets_core__strt_remap_wheel(old, nmeta, otn, w, al_wrap((i + 1)), ocap)
        else:
            moff = al_wrap((acr_ets_core__sm_off_slots() + al_wrap((i << 1))))
            tag = al_vec_ref(old, moff)
            soff = al_vec_ref(old, al_wrap((moff + 1)))
            nmask = al_vec_ref(nmeta, acr_ets_core__sm_off_mask())
            ns = acr_ets_core__strt_find_by_soff(nmeta, tag, soff, (acr_ets_core__tag_h31(tag) & nmask), nmask)
            return acr_ets_core__strt_remap_wheel(old, nmeta, otn, (wh.wheel_set_ht(w, nid, ns) if (ns >= 0) else w), al_wrap((i + 1)), ocap)

# Backward-shift Pass 1 (TTL active): update wheel ht-slot back-pointers using unmodified meta.
# local
# !unique: w: !i64-vec, -> !i64-vec
def acr_ets_core__strt_sh_wh_loop(meta: Sequence[int], tn: Sequence[int], w: list[int], mask: int, hole: int, cur: int) -> list[int]:
    tag = al_vec_ref(meta, al_wrap((acr_ets_core__sm_off_slots() + al_wrap((cur << 1)))))
    if al_num_eq(tag, 0):
        return w
    elif al_truthy(acr_ets_core__shift_needed_p(hole, cur, (acr_ets_core__tag_h31(tag) & mask), mask)):
        nid = al_vec_ref(tn, cur)
        w1: list[int] = (wh.wheel_set_ht(w, nid, hole) if (nid >= 0) else w)  # !unique
        return acr_ets_core__strt_sh_wh_loop(meta, tn, w1, mask, cur, (al_wrap((cur + 1)) & mask))
    else:
        return acr_ets_core__strt_sh_wh_loop(meta, tn, w, mask, hole, (al_wrap((cur + 1)) & mask))

# Update timing-wheel ht-slot back-pointers prior to deleting slot hole from string meta.
# !unique: w: !i64-vec, -> !i64-vec
def acr_ets_core__strt_shift_wheel(meta: Sequence[int], tn: Sequence[int], w: list[int], hole: int) -> list[int]:
    mask = al_vec_ref(meta, acr_ets_core__sm_off_mask())
    return acr_ets_core__strt_sh_wh_loop(meta, tn, w, mask, hole, (al_wrap((hole + 1)) & mask))

# Backward-shift Pass 2 (TTL active): shift tnodes entries and clear vacated tail to -1.
# local
# !unique: tn: !i32-vec, -> !i32-vec
def acr_ets_core__strt_sh_tn_loop(meta: Sequence[int], tn: list[int], mask: int, hole: int, cur: int) -> list[int]:
    tag = al_vec_ref(meta, al_wrap((acr_ets_core__sm_off_slots() + al_wrap((cur << 1)))))
    if al_num_eq(tag, 0):
        return i32_vec_set(tn, hole, -1)
    elif al_truthy(acr_ets_core__shift_needed_p(hole, cur, (acr_ets_core__tag_h31(tag) & mask), mask)):
        nid = al_vec_ref(tn, cur)
        return acr_ets_core__strt_sh_tn_loop(meta, i32_vec_set(tn, hole, nid), mask, cur, (al_wrap((cur + 1)) & mask))
    else:
        return acr_ets_core__strt_sh_tn_loop(meta, tn, mask, hole, (al_wrap((cur + 1)) & mask))

# Shift TTL node index side array prior to deleting slot hole from string meta.
# !unique: tn: !i32-vec, -> !i32-vec
def acr_ets_core__strt_shift_tnodes(meta: Sequence[int], tn: list[int], hole: int) -> list[int]:
    mask = al_vec_ref(meta, acr_ets_core__sm_off_mask())
    return acr_ets_core__strt_sh_tn_loop(meta, tn, mask, hole, (al_wrap((hole + 1)) & mask))

# Backward-shift Pass 3: shift [tag, slab_off] slots in meta and zero vacated tail (0 tombstones).
# local
# !unique: meta: !i64-vec, -> !i64-vec
def acr_ets_core__strt_sh_meta_loop(meta: list[int], mask: int, hole: int, cur: int) -> list[int]:
    coff = al_wrap((acr_ets_core__sm_off_slots() + al_wrap((cur << 1))))
    tag = al_vec_ref(meta, coff)
    if al_num_eq(tag, 0):
        hoff = al_wrap((acr_ets_core__sm_off_slots() + al_wrap((hole << 1))))
        return i64_vec_set(i64_vec_set(meta, hoff, 0), al_wrap((hoff + 1)), 0)
    elif al_truthy(acr_ets_core__shift_needed_p(hole, cur, (acr_ets_core__tag_h31(tag) & mask), mask)):
        soff = al_vec_ref(meta, al_wrap((coff + 1)))
        hoff = al_wrap((acr_ets_core__sm_off_slots() + al_wrap((hole << 1))))
        m1: list[int] = i64_vec_set(i64_vec_set(meta, hoff, tag), al_wrap((hoff + 1)), soff)  # !unique
        return acr_ets_core__strt_sh_meta_loop(m1, mask, cur, (al_wrap((cur + 1)) & mask))
    else:
        return acr_ets_core__strt_sh_meta_loop(meta, mask, hole, (al_wrap((cur + 1)) & mask))

# Delete occupied string slot hole via backward-shift and decrement cnt and slab-live.
# !unique: meta: !i64-vec, -> !i64-vec
def acr_ets_core__strt_del_slot(meta: list[int], slab: Sequence[int], hole: int) -> list[int]:
    eb = acr_ets_core__strt_slot_entry_bytes(meta, slab, hole)
    mask = al_vec_ref(meta, acr_ets_core__sm_off_mask())
    cnt = al_vec_ref(meta, acr_ets_core__sm_off_cnt())
    live = al_vec_ref(meta, acr_ets_core__sm_off_live())
    m1: list[int] = acr_ets_core__strt_sh_meta_loop(meta, mask, hole, (al_wrap((hole + 1)) & mask))  # !unique
    return i64_vec_set(
        i64_vec_set(m1, acr_ets_core__sm_off_cnt(), (al_wrap((cnt - 1)) if (cnt > 0) else 0)),
        acr_ets_core__sm_off_live(),
        (al_wrap((live - eb)) if (live > eb) else 0)
    )

# Materialize the stored key string at occupied slot s.
# local
def acr_ets_core__strt_slot_key_at(meta: Sequence[int], slab: Sequence[int], s: int) -> str:
    moff = al_wrap((acr_ets_core__sm_off_slots() + al_wrap((s << 1))))
    tag = al_vec_ref(meta, moff)
    soff = al_vec_ref(meta, al_wrap((moff + 1)))
    if al_truthy(acr_ets_core__tag_large_key_p(tag)):
        return acr_ets_core__slab_read_str(slab, al_wrap((soff + 8)), u8_vec_u32_at(slab, soff))
    else:
        return acr_ets_core__slab_read_str(slab, soff, acr_ets_core__tag_klen(tag))

# Collect all live string keys in descending slot order (O(cap), no sort or reverse).
# local
def acr_ets_core__strt_keys_loop(meta: Sequence[int], slab: Sequence[int], i: int, acc: list[str]) -> list[str]:
    if (i < 0):
        return acc
    elif al_num_eq(al_vec_ref(meta, al_wrap((acr_ets_core__sm_off_slots() + al_wrap((i << 1))))), 0):
        return acr_ets_core__strt_keys_loop(meta, slab, al_wrap((i - 1)), acc)
    else:
        return acr_ets_core__strt_keys_loop(meta, slab, al_wrap((i - 1)), cons(acr_ets_core__strt_slot_key_at(meta, slab, i), acc))

# Return all live string keys currently stored in the hybrid table.
def acr_ets_core__strt_keys(meta: Sequence[int], slab: Sequence[int]) -> list[str]:
    return acr_ets_core__strt_keys_loop(meta, slab, al_wrap((al_vec_ref(meta, acr_ets_core__sm_off_cap()) - 1)), None)

# Read all present keys from a batch list into (key . val) pairs using the table's HashDoS seed.
def acr_ets_core__strt_read_many(meta: Sequence[int], slab: Sequence[int], bigs: Sequence[str], keys: list[str], acc: list[tuple[str, str]]) -> list[tuple[str, str]]:
    if (keys is None):
        return acc
    else:
        k = head(keys)
        v = acr_ets_core__strt_get(meta, slab, bigs, k, acr_ets_core__hash_str31(acr_ets_core__hash_str60_seeded(k, acr_ets_core__strt_seed(meta))))
        return acr_ets_core__strt_read_many(meta, slab, bigs, tail(keys), (acc if (v is None) else cons(cons(k, v), acc)))

