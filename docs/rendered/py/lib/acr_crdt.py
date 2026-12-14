# [Alien pure view (python) | 107 fns, 8 structs | 0 effectful]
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

# module acr_crdt

# export: gcounter, pncounter, lwwregister, orset, mventry, mvregister, crdtval, crdtgcounter, crdtpncounter, crdtlww, crdtorset, crdtmvreg, gcounter-new, gcounter-inc, gcounter-value, gcounter-merge, gcounter-encode, gcounter-decode, pncounter-new, pncounter-inc, pncounter-dec, pncounter-value, pncounter-merge, pncounter-encode, pncounter-decode, lww-new, lww-set, lww-get, lww-ts, lww-replica, lww-merge, lww-encode, lww-decode, orset-new, orset-add, orset-remove, orset-contains, orset-elements, orset-merge, orset-encode, orset-decode, mvreg-new, mvreg-set, mvreg-get, mvreg-merge, mvreg-encode, mvreg-decode, crdt-tag-rank, crdt-same-variant, crdt-merge, crdt-encode, crdt-decode, crdt-fx-cap, crdt-mv-max-entries

# Grow-only counter mapping replica id to its non-negative local count.
@dataclass(frozen=True)
class AcrCrdt__GCounter:
    counts: dict[str, int]

# Positive-negative counter represented as a pair of grow-only counters.
@dataclass(frozen=True)
class AcrCrdt__PNCounter:
    pos: AcrCrdt__GCounter
    neg: AcrCrdt__GCounter

# Last-write-wins register carrying a string value, timestamp, and replica id.
@dataclass(frozen=True)
class AcrCrdt__LWWRegister:
    val: str
    ts: int
    replica: str

# Observed-remove add-wins set: per-element dot sets, tombstoned dots, and per-replica dot clocks.
@dataclass(frozen=True)
class AcrCrdt__ORSet:
    adds: dict[str, dict[str, bool]]
    tombstones: dict[str, bool]
    clocks: dict[str, int]

# Single causally-tagged value entry inside a multi-value register.
@dataclass(frozen=True)
class AcrCrdt__MVEntry:
    vc: dict[str, int]
    val: str

# Multi-value register holding all mutually concurrent (vector-clock, value) entries.
@dataclass(frozen=True)
class AcrCrdt__MVRegister:
    entries: list[AcrCrdt__MVEntry]

# Tagged CRDT envelope for uniform wire transport and SWIM anti-entropy gossip.
@dataclass(frozen=True)
class AcrCrdt__CrdtGCounter:
    gc: AcrCrdt__GCounter

@dataclass(frozen=True)
class AcrCrdt__CrdtPNCounter:
    pn: AcrCrdt__PNCounter

@dataclass(frozen=True)
class AcrCrdt__CrdtLWW:
    reg: AcrCrdt__LWWRegister

@dataclass(frozen=True)
class AcrCrdt__CrdtORSet:
    os: AcrCrdt__ORSet

@dataclass(frozen=True)
class AcrCrdt__CrdtMVReg:
    mv: AcrCrdt__MVRegister

AcrCrdt__CrdtVal = AcrCrdt__CrdtGCounter | AcrCrdt__CrdtPNCounter | AcrCrdt__CrdtLWW | AcrCrdt__CrdtORSet | AcrCrdt__CrdtMVReg

# Compare two strings bytewise starting at index i; returns t iff a < b.
# local
def acr_crdt__str_lt_at(a: str, b: str, i: int, la: int, lb: int) -> bool:
    if (al_num_eq(i, la) and al_num_eq(i, lb)):
        return None
    elif al_num_eq(i, la):
        return True
    elif al_num_eq(i, lb):
        return None
    else:
        ba = al_at(a, i)
        bb = al_at(b, i)
        if (ba < bb):
            return True
        elif (ba > bb):
            return None
        else:
            return acr_crdt__str_lt_at(a, b, al_wrap((i + 1)), la, lb)

# Strict lexicographic bytewise less-than on strings.
# local
def acr_crdt__str_lt(a: str, b: str) -> bool:
    return acr_crdt__str_lt_at(a, b, 0, al_len(a), al_len(b))

# Return the maximum of two fixnums.
# local
def acr_crdt__fx_max(a: int, b: int) -> int:
    if (a > b):
        return a
    else:
        return b

# Largest non-negative 61-bit fixnum: every counter, clock, seq and wire integer is bounded by it.
def acr_crdt__crdt_fx_cap() -> int:
    return 1152921504606846975

# Maximum number of concurrent MV-Register entries admitted from the wire (bounds quadratic merge work).
def acr_crdt__crdt_mv_max_entries() -> int:
    return 1024

# Maximum total vector-clock components across all entries of one wire MV-Register (bounds O(N^2 * K) DoS).
# local
def acr_crdt__crdt_mv_max_vc_entries() -> int:
    return 65536

# Saturating addition of two non-negative fixnums, clamped at crdt-fx-cap instead of wrapping negative.
# local
def acr_crdt__sat_add(a: int, b: int) -> int:
    if (b > al_wrap((acr_crdt__crdt_fx_cap() - a))):
        return acr_crdt__crdt_fx_cap()
    else:
        return al_wrap((a + b))

# Reverse-append a list of strings onto a tail list.
# local
def acr_crdt__rev_append_str(xs: list[str], tail_2: list[str]) -> list[str]:
    if (xs is None):
        return tail_2
    else:
        return acr_crdt__rev_append_str(tail(xs), cons(head(xs), tail_2))

# Merge two ascending lists of strings in O(n) time and O(1) stack.
# local
def acr_crdt__merge_str_lists(a: list[str], b: list[str], acc: list[str]) -> list[str]:
    if (a is None):
        return acr_crdt__rev_append_str(acc, b)
    elif (b is None):
        return acr_crdt__rev_append_str(acc, a)
    elif al_truthy(acr_crdt__str_lt(head(b), head(a))):
        return acr_crdt__merge_str_lists(a, tail(b), cons(head(b), acc))
    else:
        return acr_crdt__merge_str_lists(tail(a), b, cons(head(a), acc))

# Wrap each string in a singleton run for bottom-up merge sort.
# local
def acr_crdt__msort_str_init(xs: list[str], acc: list[list[str]]) -> list[list[str]]:
    if (xs is None):
        return acc
    else:
        return acr_crdt__msort_str_init(tail(xs), cons([head(xs)], acc))

# Perform one pairwise merge pass over sorted string runs.
# local
def acr_crdt__msort_str_pass(runs: list[list[str]], acc: list[list[str]]) -> list[list[str]]:
    if (runs is None):
        return acc
    elif (tail(runs) is None):
        return cons(head(runs), acc)
    else:
        return acr_crdt__msort_str_pass(tail(tail(runs)), cons(acr_crdt__merge_str_lists(head(runs), head(tail(runs)), None), acc))

# Repeatedly merge string runs until a single sorted list remains.
# local
def acr_crdt__msort_str_all(runs: list[list[str]]) -> list[str]:
    if (runs is None):
        return None
    elif (tail(runs) is None):
        return head(runs)
    else:
        return acr_crdt__msort_str_all(acr_crdt__msort_str_pass(runs, None))

# Sort a list of strings in ascending bytewise order.
# local
def acr_crdt__sort_strings(xs: list[str]) -> list[str]:
    return acr_crdt__msort_str_all(acr_crdt__msort_str_init(xs, None))

# Join a reversed list of string chunks into one string in O(N) total time via bytes-concat.
# local
def acr_crdt__join_chunks(chunks: list[str], acc: str) -> str:
    if al_num_eq(al_len(acc), 0):
        return bytes_concat(reverse(chunks))
    else:
        return bytes_concat(reverse(cons(acc, chunks)))

# Pointwise maximum merge of keys from ks in src into dst (keeping only positive entries).
# local
def acr_crdt__merge_i64_map_keys(ks: list[str], src: dict[str, int], dst: dict[str, int]) -> dict[str, int]:
    if (ks is None):
        return dst
    else:
        k = head(ks)
        sv = al_map_get_or(src, k, 0)
        dv = al_map_get_or(dst, k, 0)
        mv = acr_crdt__fx_max(sv, dv)
        return acr_crdt__merge_i64_map_keys(tail(ks), src, (map_put(dst, k, mv) if (mv > 0) else dst))

# Pointwise maximum of two non-negative (map str i64) maps.
# local
def acr_crdt__merge_i64_maps(a: dict[str, int], b: dict[str, int]) -> dict[str, int]:
    return acr_crdt__merge_i64_map_keys(map_keys(b), b, acr_crdt__merge_i64_map_keys(map_keys(a), a, {}))

# Union keys ks into a (map str bool) set.
# local
def acr_crdt__union_bool_keys(ks: list[str], dst: dict[str, bool]) -> dict[str, bool]:
    if (ks is None):
        return dst
    else:
        return acr_crdt__union_bool_keys(tail(ks), map_put(dst, head(ks), True))

# Union two (map str bool) sets.
# local
def acr_crdt__union_bool_maps(a: dict[str, bool], b: dict[str, bool]) -> dict[str, bool]:
    return acr_crdt__union_bool_keys(map_keys(b), acr_crdt__union_bool_keys(map_keys(a), {}))

# Create an empty grow-only counter with zero count for all replicas.
def acr_crdt__gcounter_new() -> AcrCrdt__GCounter:
    return acr_crdt__make_gcounter({})

# Increment replica's counter slot by delta, saturating at crdt-fx-cap (non-positive deltas are ignored).
def acr_crdt__gcounter_inc(gc: AcrCrdt__GCounter, replica: str, delta: int) -> AcrCrdt__GCounter:
    if (delta <= 0):
        return gc
    else:
        m = acr_crdt__gcounter_counts(gc)
        cur = al_map_get_or(m, replica, 0)
        return acr_crdt__make_gcounter(map_put(m, replica, acr_crdt__sat_add(cur, delta)))

# Saturating sum of all values in a counter map over its key list.
# local
def acr_crdt__sum_counts_loop(ks: list[str], m: dict[str, int], acc: int) -> int:
    if (ks is None):
        return acc
    else:
        return acr_crdt__sum_counts_loop(tail(ks), m, acr_crdt__sat_add(acc, al_map_get_or(m, head(ks), 0)))

# Return the total value of a grow-only counter across all replicas (saturating at crdt-fx-cap).
def acr_crdt__gcounter_value(gc: AcrCrdt__GCounter) -> int:
    m = acr_crdt__gcounter_counts(gc)
    return acr_crdt__sum_counts_loop(map_keys(m), m, 0)

# Semilattice join of two grow-only counters via pointwise maximum.
def acr_crdt__gcounter_merge(a: AcrCrdt__GCounter, b: AcrCrdt__GCounter) -> AcrCrdt__GCounter:
    return acr_crdt__make_gcounter(acr_crdt__merge_i64_maps(acr_crdt__gcounter_counts(a), acr_crdt__gcounter_counts(b)))

# Create an empty positive-negative counter with value 0.
def acr_crdt__pncounter_new() -> AcrCrdt__PNCounter:
    return acr_crdt__make_pncounter(acr_crdt__gcounter_new(), acr_crdt__gcounter_new())

# Increment replica's positive counter by delta (non-positive deltas are ignored).
def acr_crdt__pncounter_inc(pn: AcrCrdt__PNCounter, replica: str, delta: int) -> AcrCrdt__PNCounter:
    return acr_crdt__make_pncounter(
        acr_crdt__gcounter_inc(acr_crdt__pncounter_pos(pn), replica, delta),
        acr_crdt__pncounter_neg(pn)
    )

# Increment replica's negative counter by delta (non-positive deltas are ignored).
def acr_crdt__pncounter_dec(pn: AcrCrdt__PNCounter, replica: str, delta: int) -> AcrCrdt__PNCounter:
    return acr_crdt__make_pncounter(
        acr_crdt__pncounter_pos(pn),
        acr_crdt__gcounter_inc(acr_crdt__pncounter_neg(pn), replica, delta)
    )

# Return the signed net value (pos - neg) of a PN-Counter.
def acr_crdt__pncounter_value(pn: AcrCrdt__PNCounter) -> int:
    return al_wrap((acr_crdt__gcounter_value(acr_crdt__pncounter_pos(pn)) - acr_crdt__gcounter_value(acr_crdt__pncounter_neg(pn))))

# Semilattice join of two PN-Counters by merging pos and neg G-Counters independently.
def acr_crdt__pncounter_merge(a: AcrCrdt__PNCounter, b: AcrCrdt__PNCounter) -> AcrCrdt__PNCounter:
    return acr_crdt__make_pncounter(
        acr_crdt__gcounter_merge(acr_crdt__pncounter_pos(a), acr_crdt__pncounter_pos(b)),
        acr_crdt__gcounter_merge(acr_crdt__pncounter_neg(a), acr_crdt__pncounter_neg(b))
    )

# Create a new LWW-Register with initial value, timestamp, and replica id.
def acr_crdt__lww_new(val: str, ts: int, replica: str) -> AcrCrdt__LWWRegister:
    return acr_crdt__make_lwwregister(val, ts, replica)

# Strict total order on LWWRegister: (ts, replica, val) lexicographically.
# local
def acr_crdt__lww_lt(a: AcrCrdt__LWWRegister, b: AcrCrdt__LWWRegister) -> bool:
    ta = acr_crdt__lwwregister_ts(a)
    tb = acr_crdt__lwwregister_ts(b)
    if (ta < tb):
        return True
    elif (ta > tb):
        return None
    else:
        ra = acr_crdt__lwwregister_replica(a)
        rb = acr_crdt__lwwregister_replica(b)
        if al_truthy(acr_crdt__str_lt(ra, rb)):
            return True
        elif al_truthy(acr_crdt__str_lt(rb, ra)):
            return None
        else:
            return acr_crdt__str_lt(acr_crdt__lwwregister_val(a), acr_crdt__lwwregister_val(b))

# Semilattice join of two LWW-Registers using deterministic (ts, replica, val) ordering.
def acr_crdt__lww_merge(a: AcrCrdt__LWWRegister, b: AcrCrdt__LWWRegister) -> AcrCrdt__LWWRegister:
    if al_truthy(acr_crdt__lww_lt(a, b)):
        return b
    else:
        return a

# Monotonically update an LWW-Register by merging with a candidate (val, ts, replica) write.
def acr_crdt__lww_set(reg: AcrCrdt__LWWRegister, val: str, ts: int, replica: str) -> AcrCrdt__LWWRegister:
    return acr_crdt__lww_merge(reg, acr_crdt__make_lwwregister(val, ts, replica))

# Read the current string value stored in an LWW-Register.
def acr_crdt__lww_get(reg: AcrCrdt__LWWRegister) -> str:
    return acr_crdt__lwwregister_val(reg)

# Read the winning timestamp stored in an LWW-Register.
def acr_crdt__lww_ts(reg: AcrCrdt__LWWRegister) -> int:
    return acr_crdt__lwwregister_ts(reg)

# Read the winning replica id stored in an LWW-Register.
def acr_crdt__lww_replica(reg: AcrCrdt__LWWRegister) -> str:
    return acr_crdt__lwwregister_replica(reg)

# Create an empty observed-remove set.
def acr_crdt__orset_new() -> AcrCrdt__ORSet:
    return acr_crdt__make_orset({}, {}, {})

# Format a collision-free length-prefixed dot tag "(replica, seq)".
# local
def acr_crdt__make_dot(replica: str, seq: int) -> str:
    return (str(al_len(replica)) + ":" + replica + ":" + str(seq))

# Add elem to the OR-Set from replica, minting a fresh (replica, clocks[replica] + 1) dot.
# The decoder guarantees every dot is <= its replica clock, so the minted dot is fresh; a
# replica whose clock reached crdt-fx-cap cannot mint and the state is returned unchanged.
def acr_crdt__orset_add(s: AcrCrdt__ORSet, replica: str, elem: str) -> AcrCrdt__ORSet:
    clocks = acr_crdt__orset_clocks(s)
    cur_seq = al_map_get_or(clocks, replica, 0)
    if (cur_seq >= acr_crdt__crdt_fx_cap()):
        return s
    else:
        next_seq = al_wrap((1 + cur_seq))
        dot = acr_crdt__make_dot(replica, next_seq)
        adds = acr_crdt__orset_adds(s)
        cur_dots = al_map_get_or(adds, elem, {})
        new_dots = map_put(cur_dots, dot, True)
        return acr_crdt__make_orset(
            map_put(adds, elem, new_dots),
            acr_crdt__orset_tombstones(s),
            map_put(clocks, replica, next_seq)
        )

# Remove elem from the OR-Set by tombstoning all currently observed dots of elem.
def acr_crdt__orset_remove(s: AcrCrdt__ORSet, elem: str) -> AcrCrdt__ORSet:
    adds = acr_crdt__orset_adds(s)
    if (elem in adds):
        edots = adds.get(elem)
        new_tombs = acr_crdt__union_bool_maps(acr_crdt__orset_tombstones(s), edots)
        return acr_crdt__make_orset(adds, new_tombs, acr_crdt__orset_clocks(s))
    else:
        return s

# Return t iff at least one dot in ds is absent from tombstones.
# local
def acr_crdt__any_live_dot(ds: list[str], tombs: dict[str, bool]) -> bool:
    if (ds is None):
        return None
    elif (not (head(ds) in tombs)):
        return True
    else:
        return acr_crdt__any_live_dot(tail(ds), tombs)

# Return t iff elem is currently present (has at least one non-tombstoned dot).
def acr_crdt__orset_contains(s: AcrCrdt__ORSet, elem: str) -> bool:
    adds = acr_crdt__orset_adds(s)
    if (elem in adds):
        return acr_crdt__any_live_dot(map_keys(adds.get(elem)), acr_crdt__orset_tombstones(s))
    else:
        return None

# Collect all elements in ks that have at least one live dot.
# local
def acr_crdt__collect_live_elems(ks: list[str], adds: dict[str, dict[str, bool]], tombs: dict[str, bool], acc: list[str]) -> list[str]:
    if (ks is None):
        return acc
    else:
        e = head(ks)
        edots = adds.get(e)
        return acr_crdt__collect_live_elems(tail(ks), adds, tombs, (cons(e, acc) if al_truthy(acr_crdt__any_live_dot(map_keys(edots), tombs)) else acc))

# Return the sorted list of all elements currently present in the OR-Set.
def acr_crdt__orset_elements(s: AcrCrdt__ORSet) -> list[str]:
    adds = acr_crdt__orset_adds(s)
    return acr_crdt__sort_strings(acr_crdt__collect_live_elems(map_keys(adds), adds, acr_crdt__orset_tombstones(s), None))

# Merge per-element dot sets from src into dst over keys ks.
# local
def acr_crdt__merge_adds_keys(ks: list[str], src: dict[str, dict[str, bool]], dst: dict[str, dict[str, bool]]) -> dict[str, dict[str, bool]]:
    if (ks is None):
        return dst
    else:
        k = head(ks)
        sdots = src.get(k)
        ndots = (
            acr_crdt__union_bool_maps(dst.get(k), sdots)
            if (k in dst)
            else acr_crdt__union_bool_maps(sdots, {})
        )
        return acr_crdt__merge_adds_keys(tail(ks), src, map_put(dst, k, ndots))

# Semilattice join of two OR-Sets: union of adds, union of tombstones, pointwise max of clocks.
def acr_crdt__orset_merge(a: AcrCrdt__ORSet, b: AcrCrdt__ORSet) -> AcrCrdt__ORSet:
    adds1 = acr_crdt__merge_adds_keys(map_keys(acr_crdt__orset_adds(a)), acr_crdt__orset_adds(a), {})
    adds2 = acr_crdt__merge_adds_keys(map_keys(acr_crdt__orset_adds(b)), acr_crdt__orset_adds(b), adds1)
    tombs = acr_crdt__union_bool_maps(acr_crdt__orset_tombstones(a), acr_crdt__orset_tombstones(b))
    clocks = acr_crdt__merge_i64_maps(acr_crdt__orset_clocks(a), acr_crdt__orset_clocks(b))
    return acr_crdt__make_orset(adds2, tombs, clocks)

# Create an empty multi-value register with no concurrent values.
def acr_crdt__mvreg_new() -> AcrCrdt__MVRegister:
    return acr_crdt__make_mvregister(None)

# Compute the pointwise maximum vector clock across all entries in xs.
# local
def acr_crdt__vc_lub_entries(xs: list[AcrCrdt__MVEntry], acc: dict[str, int]) -> dict[str, int]:
    if (xs is None):
        return acc
    else:
        return acr_crdt__vc_lub_entries(tail(xs), acr_crdt__merge_i64_maps(acc, acr_crdt__mventry_vc(head(xs))))

# Write val from replica, advancing the least upper bound of all observed vector clocks.
# A replica whose clock component reached crdt-fx-cap cannot advance; the register is returned unchanged.
def acr_crdt__mvreg_set(reg: AcrCrdt__MVRegister, replica: str, val: str) -> AcrCrdt__MVRegister:
    lub = acr_crdt__vc_lub_entries(acr_crdt__mvregister_entries(reg), {})
    cur_c = al_map_get_or(lub, replica, 0)
    if (cur_c >= acr_crdt__crdt_fx_cap()):
        return reg
    else:
        return acr_crdt__make_mvregister([acr_crdt__make_mventry(map_put(lub, replica, al_wrap((1 + cur_c))), val)])

# Extract the list of values from MVEntry records.
# local
def acr_crdt__mv_extract_vals(xs: list[AcrCrdt__MVEntry], acc: list[str]) -> list[str]:
    if (xs is None):
        return acc
    else:
        return acr_crdt__mv_extract_vals(tail(xs), cons(acr_crdt__mventry_val(head(xs)), acc))

# Return the sorted list of all currently concurrent values in the MV-Register.
def acr_crdt__mvreg_get(reg: AcrCrdt__MVRegister) -> list[str]:
    return acr_crdt__sort_strings(acr_crdt__mv_extract_vals(acr_crdt__mvregister_entries(reg), None))

# Precomputed canonical key and positive vector-clock summary for one MVEntry during normalization.
@dataclass(frozen=True)
class AcrCrdt__MVPrep:
    key: str
    entry: AcrCrdt__MVEntry
    vc: dict[str, int]
    pairs: list[tuple[str, int]]
    cnt: int
    sum: int
    pk: str
    pv: int

# Single-pass scan over sorted vector-clock keys building the canonical key string, positive (k . v) pairs,
# positive count, saturating sum, and peak component (pk, pv) for O(1) non-domination rejection.
# local
def acr_crdt__prep_vc_loop(ks: list[str], vc: dict[str, int], chunks: list[str], pairs: list[tuple[str, int]], cnt: int, sum_2: int, pk: str, pv: int) -> tuple[str, list[tuple[str, int]], int, int, str, int]:
    if (ks is None):
        return (acr_crdt__join_chunks(chunks, ""), pairs, cnt, sum_2, pk, pv)
    else:
        k = head(ks)
        v = al_map_get_or(vc, k, 0)
        chunk = (str(al_len(k)) + ":" + k + "=" + str(v) + ";")
        if (v > 0):
            better = al_bool((v > pv))
            return acr_crdt__prep_vc_loop(tail(ks), vc, cons(chunk, chunks), cons(cons(k, v), pairs), al_wrap((cnt + 1)), acr_crdt__sat_add(sum_2, v), (k if al_truthy(better) else pk), (v if al_truthy(better) else pv))
        else:
            return acr_crdt__prep_vc_loop(tail(ks), vc, cons(chunk, chunks), pairs, cnt, sum_2, pk, pv)

# Precompute canonical key and vector-clock summary for one MVEntry once before sorting and filtering.
# local
def acr_crdt__prep_mventry(e: AcrCrdt__MVEntry) -> AcrCrdt__MVPrep:
    vc = acr_crdt__mventry_vc(e)
    v = acr_crdt__mventry_val(e)
    cks, pairs, cnt, sum_2, pk, pv = acr_crdt__prep_vc_loop(acr_crdt__sort_strings(map_keys(vc)), vc, None, None, 0, 0, "", 0)
    return acr_crdt__make_mvprep(
        (str(al_len(cks)) + ":" + cks + str(al_len(v)) + ":" + v),
        e,
        vc,
        pairs,
        cnt,
        sum_2,
        pk,
        pv
    )

# Return t iff every positive (k . v) pair in ps has v <= b[k] (zero map-keys allocation).
# local
def acr_crdt__prep_vc_leq(ps: list[tuple[str, int]], b: dict[str, int]) -> bool:
    if (ps is None):
        return True
    elif (tail(head(ps)) > al_map_get_or(b, head(head(ps)), 0)):
        return None
    else:
        return acr_crdt__prep_vc_leq(tail(ps), b)

# Return t iff prepared entry a is strictly causally dominated by prepared entry b.
# local
def acr_crdt__prep_vc_lt(a: AcrCrdt__MVPrep, b: AcrCrdt__MVPrep) -> bool:
    sa = acr_crdt__mvprep_sum(a)
    sb = acr_crdt__mvprep_sum(b)
    pv = acr_crdt__mvprep_pv(a)
    if (acr_crdt__mvprep_cnt(a) > acr_crdt__mvprep_cnt(b)):
        return None
    elif (sa > sb):
        return None
    elif (al_num_eq(sa, sb) and (sb < acr_crdt__crdt_fx_cap())):
        return None
    elif ((pv > 0) and (pv > al_map_get_or(acr_crdt__mvprep_vc(b), acr_crdt__mvprep_pk(a), 0))):
        return None
    elif (not al_truthy(acr_crdt__prep_vc_leq(acr_crdt__mvprep_pairs(a), acr_crdt__mvprep_vc(b)))):
        return None
    elif (sa < sb):
        return True
    else:
        return al_bool((not al_truthy(acr_crdt__prep_vc_leq(acr_crdt__mvprep_pairs(b), acr_crdt__mvprep_vc(a)))))

# Return t iff prepared entry p is strictly dominated by any entry in all.
# local
def acr_crdt__prep_dominated(p: AcrCrdt__MVPrep, all: list[AcrCrdt__MVPrep]) -> bool:
    if (all is None):
        return None
    elif al_truthy(acr_crdt__prep_vc_lt(p, head(all))):
        return True
    else:
        return acr_crdt__prep_dominated(p, tail(all))

# Filter prepared entries xs, keeping only entries not strictly dominated by any entry in all.
# local
def acr_crdt__filter_maximal_prep(xs: list[AcrCrdt__MVPrep], all: list[AcrCrdt__MVPrep], acc: list[AcrCrdt__MVEntry]) -> list[AcrCrdt__MVEntry]:
    if (xs is None):
        return acc
    else:
        p = head(xs)
        return acr_crdt__filter_maximal_prep(tail(xs), all, (acc if al_truthy(acr_crdt__prep_dominated(p, all)) else cons(acr_crdt__mvprep_entry(p), acc)))

# Reverse-append MVEntry list onto tail.
# local
def acr_crdt__rev_append_mv(xs: list[AcrCrdt__MVEntry], tail_2: list[AcrCrdt__MVEntry]) -> list[AcrCrdt__MVEntry]:
    if (xs is None):
        return tail_2
    else:
        return acr_crdt__rev_append_mv(tail(xs), cons(head(xs), tail_2))

# Reverse-append MVPrep list onto tail.
# local
def acr_crdt__rev_append_prep(xs: list[AcrCrdt__MVPrep], tail_2: list[AcrCrdt__MVPrep]) -> list[AcrCrdt__MVPrep]:
    if (xs is None):
        return tail_2
    else:
        return acr_crdt__rev_append_prep(tail(xs), cons(head(xs), tail_2))

# Append two MVEntry lists in O(1) stack via two tail-recursive reverse-appends.
# local
def acr_crdt__append_mventries(a: list[AcrCrdt__MVEntry], b: list[AcrCrdt__MVEntry]) -> list[AcrCrdt__MVEntry]:
    return acr_crdt__rev_append_mv(acr_crdt__rev_append_mv(a, None), b)

# Merge two ascending MVPrep lists using precomputed canonical keys (zero key recomputation).
# local
def acr_crdt__merge_prep_lists(a: list[AcrCrdt__MVPrep], b: list[AcrCrdt__MVPrep], acc: list[AcrCrdt__MVPrep]) -> list[AcrCrdt__MVPrep]:
    if (a is None):
        return acr_crdt__rev_append_prep(acc, b)
    elif (b is None):
        return acr_crdt__rev_append_prep(acc, a)
    elif al_truthy(acr_crdt__str_lt(acr_crdt__mvprep_key(head(b)), acr_crdt__mvprep_key(head(a)))):
        return acr_crdt__merge_prep_lists(a, tail(b), cons(head(b), acc))
    else:
        return acr_crdt__merge_prep_lists(tail(a), b, cons(head(a), acc))

# Wrap each prepared MVEntry in a singleton run for bottom-up merge sort.
# local
def acr_crdt__msort_prep_init(xs: list[AcrCrdt__MVEntry], acc: list[list[AcrCrdt__MVPrep]]) -> list[list[AcrCrdt__MVPrep]]:
    if (xs is None):
        return acc
    else:
        return acr_crdt__msort_prep_init(tail(xs), cons([acr_crdt__prep_mventry(head(xs))], acc))

# Perform one pairwise merge pass over sorted MVPrep runs.
# local
def acr_crdt__msort_prep_pass(runs: list[list[AcrCrdt__MVPrep]], acc: list[list[AcrCrdt__MVPrep]]) -> list[list[AcrCrdt__MVPrep]]:
    if (runs is None):
        return acc
    elif (tail(runs) is None):
        return cons(head(runs), acc)
    else:
        return acr_crdt__msort_prep_pass(tail(tail(runs)), cons(acr_crdt__merge_prep_lists(head(runs), head(tail(runs)), None), acc))

# Repeatedly merge MVPrep runs until one sorted list remains.
# local
def acr_crdt__msort_prep_all(runs: list[list[AcrCrdt__MVPrep]]) -> list[AcrCrdt__MVPrep]:
    if (runs is None):
        return None
    elif (tail(runs) is None):
        return head(runs)
    else:
        return acr_crdt__msort_prep_all(acr_crdt__msort_prep_pass(runs, None))

# Deduplicate adjacent equal precomputed keys in a sorted MVPrep list.
# local
def acr_crdt__dedup_sorted_prep(xs: list[AcrCrdt__MVPrep], prev_key: str | None, acc: list[AcrCrdt__MVPrep]) -> list[AcrCrdt__MVPrep]:
    if (xs is None):
        return acr_crdt__rev_append_prep(acc, None)
    else:
        p = head(xs)
        k = acr_crdt__mvprep_key(p)
        if ((not (prev_key is None)) and al_equal(k, prev_key)):
            return acr_crdt__dedup_sorted_prep(tail(xs), prev_key, acc)
        else:
            return acr_crdt__dedup_sorted_prep(tail(xs), k, cons(p, acc))

# Canonical MV entry set: precompute keys/summaries once, sort, deduplicate, and keep maximal entries.
# local
def acr_crdt__mv_normalize(xs: list[AcrCrdt__MVEntry]) -> list[AcrCrdt__MVEntry]:
    if ((xs is None) or (tail(xs) is None)):
        return xs
    else:
        sorted = acr_crdt__msort_prep_all(acr_crdt__msort_prep_init(xs, None))
        uniq = acr_crdt__dedup_sorted_prep(sorted, None, None)
        maxed = acr_crdt__filter_maximal_prep(uniq, uniq, None)
        return acr_crdt__rev_append_mv(maxed, None)

# Semilattice join of two MV-Registers: maximal undominated (vc, val) entries, sorted and deduplicated.
def acr_crdt__mvreg_merge(a: AcrCrdt__MVRegister, b: AcrCrdt__MVRegister) -> AcrCrdt__MVRegister:
    return acr_crdt__make_mvregister(acr_crdt__mv_normalize(acr_crdt__append_mventries(acr_crdt__mvregister_entries(a), acr_crdt__mvregister_entries(b))))

# Encode a string with length prefix "<len>:<bytes>".
# local
def acr_crdt__enc_str(s: str) -> str:
    return (str(al_len(s)) + ":" + s)

# Encode a signed fixnum terminated by ";".
# local
def acr_crdt__enc_i64(n: int) -> str:
    return (str(n) + ";")

# Parse canonical unsigned decimal digits from pos up to byte delim (-1 means end of string),
# rejecting empty input, leading zeros, and any value above crdt-fx-cap before it can overflow.
# local
def acr_crdt__dec_uint_until(s: str, pos: int, n: int, delim: int, acc: int, ndig: int) -> tuple[int, int] | None:
    if (pos >= n):
        if (al_num_eq(delim, -1) and (ndig > 0)):
            return cons(acc, pos)
        else:
            return None
    else:
        b = al_at(s, pos)
        if al_num_eq(b, delim):
            if (ndig > 0):
                return cons(acc, al_wrap((pos + 1)))
            else:
                return None
        elif ((b >= 48) and (b <= 57)):
            d = al_wrap((b - 48))
            if (al_num_eq(ndig, 1) and al_num_eq(acc, 0)):
                return None
            elif (acc > al_wrap((al_wrap((acr_crdt__crdt_fx_cap() - d)) // 10))):
                return None
            else:
                return acr_crdt__dec_uint_until(s, al_wrap((pos + 1)), n, delim, al_wrap((al_wrap((acc * 10)) + d)), al_wrap((ndig + 1)))
        else:
            return None

# Decode a ";"-terminated canonical signed integer in [-cap, cap] starting at pos ("-0" is rejected).
# local
def acr_crdt__dec_i64(s: str, pos: int) -> tuple[int, int] | None:
    n = al_len(s)
    if (pos >= n):
        return None
    elif al_num_eq(al_at(s, pos), 45):
        r = acr_crdt__dec_uint_until(s, al_wrap((pos + 1)), n, 59, 0, 0)
        if ((r is None) or al_num_eq(head(r), 0)):
            return None
        else:
            return cons(al_wrap((0 - head(r))), tail(r))
    else:
        return acr_crdt__dec_uint_until(s, pos, n, 59, 0, 0)

# Decode a ";"-terminated element count, rejecting counts larger than the bytes remaining after it.
# local
def acr_crdt__dec_count(s: str, pos: int) -> tuple[int, int] | None:
    r = acr_crdt__dec_uint_until(s, pos, al_len(s), 59, 0, 0)
    if ((r is None) or (head(r) > al_wrap((al_len(s) - tail(r))))):
        return None
    else:
        return r

# Decode a length-prefixed string "<len>:<bytes>" starting at pos, bounds-checked without overflow.
# local
def acr_crdt__dec_str(s: str, pos: int) -> tuple[str, int] | None:
    n = al_len(s)
    lr = acr_crdt__dec_uint_until(s, pos, n, 58, 0, 0)
    if (lr is None):
        return None
    else:
        slen = head(lr)
        start = tail(lr)
        if (slen > al_wrap((n - start))):
            return None
        else:
            return cons(al_sub(s, start, al_wrap((start + slen))), al_wrap((start + slen)))

# Return t iff key k may follow prev in a canonical strictly ascending (duplicate-free) key sequence.
# local
def acr_crdt__key_follows(prev: str | None, k: str) -> bool:
    return (True if (prev is None) else acr_crdt__str_lt(prev, k))

# Encode sorted keys of a (map str i64) into chunks.
# local
def acr_crdt__enc_i64_map_loop(ks: list[str], m: dict[str, int], acc: list[str]) -> list[str]:
    if (ks is None):
        return acc
    else:
        k = head(ks)
        return acr_crdt__enc_i64_map_loop(tail(ks), m, cons(acr_crdt__enc_i64(al_map_get_or(m, k, 0)), cons(acr_crdt__enc_str(k), acc)))

# Encode a (map str i64) deterministically with count prefix.
# local
def acr_crdt__enc_i64_map(m: dict[str, int]) -> str:
    ks = acr_crdt__sort_strings(map_keys(m))
    chunks = acr_crdt__enc_i64_map_loop(ks, m, [acr_crdt__enc_i64(al_len(ks))])
    return acr_crdt__join_chunks(chunks, "")

# Decode rem entries of a canonical (map str i64): strictly ascending keys, values in [1, cap].
# local
def acr_crdt__dec_i64_map_loop(s: str, pos: int, rem: int, prev: str | None, acc: dict[str, int]) -> tuple[dict[str, int], int] | None:
    if al_num_eq(rem, 0):
        return cons(acc, pos)
    else:
        kr = acr_crdt__dec_str(s, pos)
        if ((kr is None) or (not al_truthy(acr_crdt__key_follows(prev, head(kr))))):
            return None
        else:
            vr = acr_crdt__dec_i64(s, tail(kr))
            if ((vr is None) or (head(vr) <= 0)):
                return None
            else:
                return acr_crdt__dec_i64_map_loop(s, tail(vr), al_wrap((rem - 1)), head(kr), map_put(acc, head(kr), head(vr)))

# Decode a count-prefixed canonical positive (map str i64) starting at pos.
# local
def acr_crdt__dec_i64_map(s: str, pos: int) -> tuple[dict[str, int], int] | None:
    cr = acr_crdt__dec_count(s, pos)
    if (cr is None):
        return None
    else:
        return acr_crdt__dec_i64_map_loop(s, tail(cr), head(cr), None, {})

# Encode sorted keys of a (map str bool) set into chunks.
# local
def acr_crdt__enc_bool_map_loop(ks: list[str], acc: list[str]) -> list[str]:
    if (ks is None):
        return acc
    else:
        return acr_crdt__enc_bool_map_loop(tail(ks), cons(acr_crdt__enc_str(head(ks)), acc))

# Encode a (map str bool) set deterministically with count prefix.
# local
def acr_crdt__enc_bool_map(m: dict[str, bool]) -> str:
    ks = acr_crdt__sort_strings(map_keys(m))
    chunks = acr_crdt__enc_bool_map_loop(ks, [acr_crdt__enc_i64(al_len(ks))])
    return acr_crdt__join_chunks(chunks, "")

# Decode rem strictly ascending keys of a (map str bool) set starting at pos.
# local
def acr_crdt__dec_bool_map_loop(s: str, pos: int, rem: int, prev: str | None, acc: dict[str, bool]) -> tuple[dict[str, bool], int] | None:
    if al_num_eq(rem, 0):
        return cons(acc, pos)
    else:
        kr = acr_crdt__dec_str(s, pos)
        if ((kr is None) or (not al_truthy(acr_crdt__key_follows(prev, head(kr))))):
            return None
        else:
            return acr_crdt__dec_bool_map_loop(s, tail(kr), al_wrap((rem - 1)), head(kr), map_put(acc, head(kr), True))

# Decode a count-prefixed canonical (map str bool) set starting at pos.
# local
def acr_crdt__dec_bool_map(s: str, pos: int) -> tuple[dict[str, bool], int] | None:
    cr = acr_crdt__dec_count(s, pos)
    if (cr is None):
        return None
    else:
        return acr_crdt__dec_bool_map_loop(s, tail(cr), head(cr), None, {})

# Check whether wire string s begins with 4-byte magic prefix tag.
# local
def acr_crdt__has_magic(s: str, tag: str) -> bool:
    return (al_bool((al_len(s) >= 4)) and al_equal(al_sub(s, 0, 4), tag))

# Encode a GCounter to a canonical wire string.
def acr_crdt__gcounter_encode(gc: AcrCrdt__GCounter) -> str:
    return ("GC1;" + acr_crdt__enc_i64_map(acr_crdt__gcounter_counts(gc)))

# Decode a GCounter from a wire string, returning nil on malformed or non-canonical input.
def acr_crdt__gcounter_decode(s: str) -> AcrCrdt__GCounter | None:
    if (not al_truthy(acr_crdt__has_magic(s, "GC1;"))):
        return None
    else:
        r = acr_crdt__dec_i64_map(s, 4)
        if ((not (r is None)) and al_num_eq(tail(r), al_len(s))):
            return acr_crdt__make_gcounter(head(r))
        else:
            return None

# Encode a PNCounter to a canonical wire string.
def acr_crdt__pncounter_encode(pn: AcrCrdt__PNCounter) -> str:
    return ("PN1;" + acr_crdt__enc_i64_map(acr_crdt__gcounter_counts(acr_crdt__pncounter_pos(pn))) + acr_crdt__enc_i64_map(acr_crdt__gcounter_counts(acr_crdt__pncounter_neg(pn))))

# Decode a PNCounter from a wire string, returning nil on malformed or non-canonical input.
def acr_crdt__pncounter_decode(s: str) -> AcrCrdt__PNCounter | None:
    if (not al_truthy(acr_crdt__has_magic(s, "PN1;"))):
        return None
    else:
        r1 = acr_crdt__dec_i64_map(s, 4)
        if (r1 is None):
            return None
        else:
            r2 = acr_crdt__dec_i64_map(s, tail(r1))
            if ((not (r2 is None)) and al_num_eq(tail(r2), al_len(s))):
                return acr_crdt__make_pncounter(acr_crdt__make_gcounter(head(r1)), acr_crdt__make_gcounter(head(r2)))
            else:
                return None

# Encode an LWWRegister to a canonical wire string.
def acr_crdt__lww_encode(reg: AcrCrdt__LWWRegister) -> str:
    return ("LW1;" + acr_crdt__enc_str(acr_crdt__lwwregister_val(reg)) + acr_crdt__enc_i64(acr_crdt__lwwregister_ts(reg)) + acr_crdt__enc_str(acr_crdt__lwwregister_replica(reg)))

# Decode an LWWRegister from a wire string, returning nil on malformed or out-of-range input.
def acr_crdt__lww_decode(s: str) -> AcrCrdt__LWWRegister | None:
    if (not al_truthy(acr_crdt__has_magic(s, "LW1;"))):
        return None
    else:
        vr = acr_crdt__dec_str(s, 4)
        if (vr is None):
            return None
        else:
            tr = acr_crdt__dec_i64(s, tail(vr))
            if (tr is None):
                return None
            else:
                rr = acr_crdt__dec_str(s, tail(tr))
                if ((not (rr is None)) and al_num_eq(tail(rr), al_len(s))):
                    return acr_crdt__make_lwwregister(head(vr), head(tr), head(rr))
                else:
                    return None

# Encode sorted element->dots entries of an ORSet into chunks.
# local
def acr_crdt__enc_orset_adds_loop(ks: list[str], adds: dict[str, dict[str, bool]], acc: list[str]) -> list[str]:
    if (ks is None):
        return acc
    else:
        k = head(ks)
        return acr_crdt__enc_orset_adds_loop(tail(ks), adds, cons(acr_crdt__enc_bool_map(adds.get(k)), cons(acr_crdt__enc_str(k), acc)))

# Encode an ORSet to a canonical wire string.
def acr_crdt__orset_encode(os: AcrCrdt__ORSet) -> str:
    adds = acr_crdt__orset_adds(os)
    ks = acr_crdt__sort_strings(map_keys(adds))
    chunks = acr_crdt__enc_orset_adds_loop(ks, adds, [acr_crdt__enc_i64(al_len(ks)), "OR1;"])
    return (acr_crdt__join_chunks(chunks, "") + acr_crdt__enc_bool_map(acr_crdt__orset_tombstones(os)) + acr_crdt__enc_i64_map(acr_crdt__orset_clocks(os)))

# Decode rem element->dots entries (strictly ascending elements, non-empty dot sets) starting at pos.
# local
def acr_crdt__dec_orset_adds_loop(s: str, pos: int, rem: int, prev: str | None, acc: dict[str, dict[str, bool]]) -> tuple[dict[str, dict[str, bool]], int] | None:
    if al_num_eq(rem, 0):
        return cons(acc, pos)
    else:
        kr = acr_crdt__dec_str(s, pos)
        if ((kr is None) or (not al_truthy(acr_crdt__key_follows(prev, head(kr))))):
            return None
        else:
            dr = acr_crdt__dec_bool_map(s, tail(kr))
            if ((dr is None) or (map_keys(head(dr)) is None)):
                return None
            else:
                return acr_crdt__dec_orset_adds_loop(s, tail(dr), al_wrap((rem - 1)), head(kr), map_put(acc, head(kr), head(dr)))

# Parse a canonical dot "<len>:<replica>:<seq>" into (replica . seq) with seq in [1, cap], or nil.
# local
def acr_crdt__parse_dot(d: str) -> tuple[str, int] | None:
    n = al_len(d)
    rr = acr_crdt__dec_str(d, 0)
    if ((rr is None) or (tail(rr) >= n) or (not al_num_eq(al_at(d, tail(rr)), 58))):
        return None
    else:
        sr = acr_crdt__dec_uint_until(d, al_wrap((tail(rr) + 1)), n, -1, 0, 0)
        if ((sr is None) or (head(sr) <= 0)):
            return None
        else:
            return cons(head(rr), head(sr))

# Validate one element's dots (canonical, seq <= clocks[replica], not owned by another element),
# returning the extended set of owned dots or nil on the first violation.
# local
def acr_crdt__check_dots(ds: list[str], clocks: dict[str, int], seen: dict[str, bool]) -> dict[str, bool] | None:
    if (ds is None):
        return seen
    else:
        d = head(ds)
        pd = acr_crdt__parse_dot(d)
        if (pd is None):
            return None
        elif (tail(pd) > al_map_get_or(clocks, head(pd), 0)):
            return None
        elif (d in seen):
            return None
        else:
            return acr_crdt__check_dots(tail(ds), clocks, map_put(seen, d, True))

# Validate the dot sets of every element in ks, returning all owned dots or nil on violation.
# local
def acr_crdt__check_elem_dots(ks: list[str], adds: dict[str, dict[str, bool]], clocks: dict[str, int], seen: dict[str, bool]) -> dict[str, bool] | None:
    if (ks is None):
        return seen
    else:
        r = acr_crdt__check_dots(map_keys(adds.get(head(ks))), clocks, seen)
        if (r is None):
            return None
        else:
            return acr_crdt__check_elem_dots(tail(ks), adds, clocks, r)

# Return t iff every key in ks is present in the set m.
# local
def acr_crdt__all_keys_in(ks: list[str], m: dict[str, bool]) -> bool:
    if (ks is None):
        return True
    elif (not (head(ks) in m)):
        return None
    else:
        return acr_crdt__all_keys_in(tail(ks), m)

# ORSet clock invariant: dots are canonical, owned by one element, covered by clocks (so orset-add
# always mints a fresh dot), and every tombstone is an observed dot.
# local
def acr_crdt__orset_wire_valid(adds: dict[str, dict[str, bool]], tombs: dict[str, bool], clocks: dict[str, int]) -> bool:
    seen = acr_crdt__check_elem_dots(map_keys(adds), adds, clocks, {})
    return (acr_crdt__all_keys_in(map_keys(tombs), seen) if (not (seen is None)) else None)

# Decode an ORSet from a wire string, returning nil on malformed input or a clock-invariant violation.
def acr_crdt__orset_decode(s: str) -> AcrCrdt__ORSet | None:
    if (not al_truthy(acr_crdt__has_magic(s, "OR1;"))):
        return None
    else:
        cr = acr_crdt__dec_count(s, 4)
        if (cr is None):
            return None
        else:
            ar = acr_crdt__dec_orset_adds_loop(s, tail(cr), head(cr), None, {})
            if (ar is None):
                return None
            else:
                tr = acr_crdt__dec_bool_map(s, tail(ar))
                if (tr is None):
                    return None
                else:
                    clr = acr_crdt__dec_i64_map(s, tail(tr))
                    if ((not (clr is None)) and
                        al_num_eq(tail(clr), al_len(s)) and
                        al_truthy(acr_crdt__orset_wire_valid(head(ar), head(tr), head(clr)))):
                        return acr_crdt__make_orset(head(ar), head(tr), head(clr))
                    else:
                        return None

# Encode MVEntry list into chunks.
# local
def acr_crdt__enc_mv_entries_loop(xs: list[AcrCrdt__MVEntry], acc: list[str]) -> list[str]:
    if (xs is None):
        return acc
    else:
        e = head(xs)
        return acr_crdt__enc_mv_entries_loop(tail(xs), cons(
            acr_crdt__enc_str(acr_crdt__mventry_val(e)),
            cons(acr_crdt__enc_i64_map(acr_crdt__mventry_vc(e)), acc)
        ))

# Encode an MVRegister to a canonical wire string.
def acr_crdt__mvreg_encode(mv: AcrCrdt__MVRegister) -> str:
    xs = acr_crdt__mvregister_entries(mv)
    chunks = acr_crdt__enc_mv_entries_loop(xs, [acr_crdt__enc_i64(al_len(xs)), "MV1;"])
    return acr_crdt__join_chunks(chunks, "")

# Decode rem MVEntry items (each with a non-empty positive vector clock) under total vc-budget starting at pos.
# local
def acr_crdt__dec_mv_entries_loop(s: str, pos: int, rem: int, vc_budget: int, acc: list[AcrCrdt__MVEntry]) -> tuple[list[AcrCrdt__MVEntry], int] | None:
    if al_num_eq(rem, 0):
        return cons(acc, pos)
    else:
        cr = acr_crdt__dec_count(s, pos)
        if ((cr is None) or (head(cr) <= 0) or (head(cr) > vc_budget)):
            return None
        else:
            vcr = acr_crdt__dec_i64_map_loop(s, tail(cr), head(cr), None, {})
            if (vcr is None):
                return None
            else:
                vr = acr_crdt__dec_str(s, tail(vcr))
                if (vr is None):
                    return None
                else:
                    return acr_crdt__dec_mv_entries_loop(s, tail(vr), al_wrap((rem - 1)), al_wrap((vc_budget - head(cr))), cons(acr_crdt__make_mventry(head(vcr), head(vr)), acc))

# Decode an MVRegister (at most crdt-mv-max-entries entries and crdt-mv-max-vc-entries total VC components),
# normalizing to the canonical maximal antichain so decoded states merge associatively and idempotently.
def acr_crdt__mvreg_decode(s: str) -> AcrCrdt__MVRegister | None:
    if (not al_truthy(acr_crdt__has_magic(s, "MV1;"))):
        return None
    else:
        cr = acr_crdt__dec_count(s, 4)
        if ((cr is None) or (head(cr) > acr_crdt__crdt_mv_max_entries())):
            return None
        else:
            er = acr_crdt__dec_mv_entries_loop(s, tail(cr), head(cr), acr_crdt__crdt_mv_max_vc_entries(), None)
            if ((not (er is None)) and al_num_eq(tail(er), al_len(s))):
                return acr_crdt__make_mvregister(acr_crdt__mv_normalize(head(er)))
            else:
                return None

# Deterministic variant rank (GCounter < PNCounter < LWW < ORSet < MVReg) used to totally order
# mismatched CrdtVal variants so crdt-merge stays commutative, associative and idempotent.
def acr_crdt__crdt_tag_rank(v: AcrCrdt__CrdtVal) -> int:
    match v:
        case AcrCrdt__CrdtGCounter(_):
            return 0
        case AcrCrdt__CrdtPNCounter(_):
            return 1
        case AcrCrdt__CrdtLWW(_):
            return 2
        case AcrCrdt__CrdtORSet(_):
            return 3
        case AcrCrdt__CrdtMVReg(_):
            return 4

# Return t iff a and b carry the same CrdtVal variant (so an update is a compatible merge).
def acr_crdt__crdt_same_variant(a: AcrCrdt__CrdtVal, b: AcrCrdt__CrdtVal) -> bool:
    return al_bool(al_num_eq(acr_crdt__crdt_tag_rank(a), acr_crdt__crdt_tag_rank(b)))

# Generate a typed join arm per variant; an unexpected second tag keeps the original state.
# macro
def acr_crdt__crdt_join_variants(a, b, *variants):
    arms = (lambda self, xs: (
        None
        if (xs is None)
        else (
            lambda row:
                (
                    lambda tag:
                        (
                            lambda join:
                                cons(
                                    [[tag, sym("left")], [sym("match"), b, [[tag, sym("right")], [tag, [join, sym("left"), sym("right")]]], [sym("_"), a]]],
                                    self(self, tail(xs))
                                )
                        )(head(tail(row)))
                )(head(row))
        )(head(xs))
    ))
    return [sym("match"), a, *(arms(arms, variants))]

# Merge two states of the same variant with that variant's semilattice join.
# local
def acr_crdt__crdt_merge_same(a: AcrCrdt__CrdtVal, b: AcrCrdt__CrdtVal) -> AcrCrdt__CrdtVal:
    return acr_crdt__crdt_join_variants(a, b, AcrCrdt__CrdtGCounter(acr_crdt__gcounter_merge), AcrCrdt__CrdtPNCounter(acr_crdt__pncounter_merge), AcrCrdt__CrdtLWW(acr_crdt__lww_merge), AcrCrdt__CrdtORSet(acr_crdt__orset_merge), AcrCrdt__CrdtMVReg(acr_crdt__mvreg_merge))

# Join two tagged CrdtVal states as an ordinal sum: same variants merge, otherwise the higher
# crdt-tag-rank variant wins, so merge(a, b) == merge(b, a) and every gossip key converges.
def acr_crdt__crdt_merge(a: AcrCrdt__CrdtVal, b: AcrCrdt__CrdtVal) -> AcrCrdt__CrdtVal:
    ra = acr_crdt__crdt_tag_rank(a)
    rb = acr_crdt__crdt_tag_rank(b)
    if (ra < rb):
        return b
    elif (ra > rb):
        return a
    else:
        return acr_crdt__crdt_merge_same(a, b)

# Encode any tagged CrdtVal to a canonical self-describing wire string.
def acr_crdt__crdt_encode(v: AcrCrdt__CrdtVal) -> str:
    match v:
        case AcrCrdt__CrdtGCounter(g):
            return acr_crdt__gcounter_encode(g)
        case AcrCrdt__CrdtPNCounter(p):
            return acr_crdt__pncounter_encode(p)
        case AcrCrdt__CrdtLWW(r):
            return acr_crdt__lww_encode(r)
        case AcrCrdt__CrdtORSet(o):
            return acr_crdt__orset_encode(o)
        case AcrCrdt__CrdtMVReg(m):
            return acr_crdt__mvreg_encode(m)

# Decode any tagged CrdtVal from a self-describing wire string, returning nil on failure.
def acr_crdt__crdt_decode(s: str) -> AcrCrdt__CrdtVal | None:
    if al_truthy(acr_crdt__has_magic(s, "GC1;")):
        r = acr_crdt__gcounter_decode(s)
        if (r is None):
            return None
        else:
            return AcrCrdt__CrdtGCounter(r)
    elif al_truthy(acr_crdt__has_magic(s, "PN1;")):
        r = acr_crdt__pncounter_decode(s)
        if (r is None):
            return None
        else:
            return AcrCrdt__CrdtPNCounter(r)
    elif al_truthy(acr_crdt__has_magic(s, "LW1;")):
        r = acr_crdt__lww_decode(s)
        if (r is None):
            return None
        else:
            return AcrCrdt__CrdtLWW(r)
    elif al_truthy(acr_crdt__has_magic(s, "OR1;")):
        r = acr_crdt__orset_decode(s)
        if (r is None):
            return None
        else:
            return AcrCrdt__CrdtORSet(r)
    elif al_truthy(acr_crdt__has_magic(s, "MV1;")):
        r = acr_crdt__mvreg_decode(s)
        if (r is None):
            return None
        else:
            return AcrCrdt__CrdtMVReg(r)
    else:
        return None

