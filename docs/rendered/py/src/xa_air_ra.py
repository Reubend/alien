# [Alien pure view (python) | 313 fns, 0 structs | 0 effectful]
from __future__ import annotations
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
def al_or(a, b): return a if al_truthy(a) else b()  # Alien `or`: first non-nil operand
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
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# List of physical register names for target register descriptors and ABI pools.
type XaAirRaRegList = list[str]

# Canonical sorted ascending deduplicated integer set used by liveness and CFG passes.
type XaAirRaIset = list[int]

# Sorted integer position vector used for safepoint, call, and clobber binary searches.
type XaAirRaIntVec = list[int]

# Register-name to 0-based index map used by target descriptors.
type XaAirRaRegIdxMap = dict[str, int]

# Integer membership set used by worklists and handler must-spill maps.
type XaAirRaIntSet = dict[int, bool]

# String/register membership set used for physical register tracking.
type XaAirRaStrSet = dict[str, bool]

# Integer-to-integer map alias (e.g. block order positions, raw slot sizes).
type XaAirRaIntMap = dict[int, int]

# Pair of fixnum integers (e.g. `[start . end]` live spans and slot tallies).
type XaAirRaIntPair = tuple[int, int]

# Map from vreg ID to its `[start . end]` linear live-interval span pair.
type XaAirRaSpanMap = dict[int, XaAirRaIntPair]

# Amortized-O(1) two-list FIFO queue `(cons front back)` parameterized by element type.
type XaAirRaQueue[A] = tuple[list[A], list[A]]

# Checked strict-less-than comparator function type for polymorphic sorting.
type XaAirRaCmp[A] = Callable[[A, A], bool]

# Normalizes a list or vector into a vector for O(1) indexed access in RA passes.
def xa_air_ra_to_vec(xs) -> list[Any]:
    if vecp(xs):
        return xs
    else:
        return xa_air_list_to_vec(xs)

# Structural membership predicate over a list using `equal`.
def xa_air_ra_in_list_p[A](x: A, xs: list[A]) -> bool:
    if (xs is None):
        return None
    elif al_equal(x, head(xs)):
        return True
    else:
        return xa_air_ra_in_list_p(x, tail(xs))

# Prepends an element to a list only if an `equal` entry is not already present.
def xa_air_ra_add_unique[A](x: A, xs: list[A]) -> list[A]:
    if al_truthy(xa_air_ra_in_list_p(x, xs)):
        return xs
    else:
        return cons(x, xs)

# Accumulator loop indexing list elements to their 0-based positions for O(1) class lookup.
def xa_air_ra_map_from_list_loop[A](xs: list[A], idx: int, m: dict[A, int]) -> dict[A, int]:
    if (xs is None):
        return m
    else:
        return xa_air_ra_map_from_list_loop(tail(xs), al_wrap((idx + 1)), map_put(m, head(xs), idx))

# Builds an element-to-index map from a register or symbol list for fast membership tests.
def xa_air_ra_map_from_list[A](xs: list[A]) -> dict[A, int]:
    return xa_air_ra_map_from_list_loop(xs, 0, {})

# Inserts every item of a list into a boolean set map used by worklists and checks.
def xa_air_ra_wl_set_loop[A](xs: list[A], m: dict[A, bool]) -> dict[A, bool]:
    if (xs is None):
        return m
    else:
        return xa_air_ra_wl_set_loop(tail(xs), map_put(m, head(xs), True))

# Rounds a byte size up to the next multiple of the required stack alignment boundary.
def xa_air_ra_align_up(n: int, align: int) -> int:
    if ((align <= 1) or (n <= 0)):
        if (n < 0):
            return 0
        else:
            return n
    else:
        rem = (n % align)
        if al_num_eq(rem, 0):
            return n
        else:
            return al_wrap((n + al_wrap((align - rem))))

# Fixnum maximum used for extending live-interval endpoints and frame alignment.
def xa_air_ra_max2(a: int, b: int) -> int:
    if (a >= b):
        return a
    else:
        return b

# Fixnum minimum used for tracking earliest live-interval start positions.
def xa_air_ra_min2(a: int, b: int) -> int:
    if (a <= b):
        return a
    else:
        return b

# Two-list FIFO queue: (cons front back)
# Returns true when both front and back stacks of the amortized-O(1) FIFO queue are empty.
def xa_air_ra_q_empty_p[A](q: XaAirRaQueue[A]) -> bool:
    return (al_bool((head(q) is None)) and al_bool((tail(q) is None)))

# Enqueues an item at the back of the two-list FIFO worklist queue in O(1).
def xa_air_ra_q_push[A](x: A, q: XaAirRaQueue[A]) -> XaAirRaQueue[A]:
    return cons(head(q), cons(x, tail(q)))

# Dequeues the head item and returns `(cons item next-queue)`, reversing the back stack when needed.
def xa_air_ra_q_pop[A](q: XaAirRaQueue[A]) -> tuple[A, XaAirRaQueue[A]]:
    front = head(q)
    back = tail(q)
    if (not (front is None)):
        return cons(head(front), cons(tail(front), back))
    else:
        nf = reverse(back)
        return cons(head(nf), cons(tail(nf), front))

# Sorted ascending integer lists (deduplicated)
# Two-pointer merge loop computing the deduplicated union of two sorted integer sets.
def xa_air_ra_iset_union_loop(a: XaAirRaIset, b: XaAirRaIset, acc: XaAirRaIset) -> XaAirRaIset:
    if (a is None):
        return xa_rev_prepend(acc, b)
    elif (b is None):
        return xa_rev_prepend(acc, a)
    else:
        x = head(a)
        y = head(b)
        if (x < y):
            return xa_air_ra_iset_union_loop(tail(a), b, cons(x, acc))
        elif (x > y):
            return xa_air_ra_iset_union_loop(a, tail(b), cons(y, acc))
        else:
            return xa_air_ra_iset_union_loop(tail(a), tail(b), cons(x, acc))

# Computes the sorted set union of two deduplicated integer lists for dataflow liveness.
def xa_air_ra_iset_union(a: XaAirRaIset, b: XaAirRaIset) -> XaAirRaIset:
    if (a is None):
        return b
    elif (b is None):
        return a
    else:
        return xa_air_ra_iset_union_loop(a, b, None)

# Two-pointer merge loop subtracting sorted integer set `b` from `a`.
def xa_air_ra_iset_diff_loop(a: XaAirRaIset, b: XaAirRaIset, acc: XaAirRaIset) -> XaAirRaIset:
    if (a is None):
        return reverse(acc)
    elif (b is None):
        return xa_rev_prepend(acc, a)
    else:
        x = head(a)
        y = head(b)
        if (x < y):
            return xa_air_ra_iset_diff_loop(tail(a), b, cons(x, acc))
        elif (x > y):
            return xa_air_ra_iset_diff_loop(a, tail(b), acc)
        else:
            return xa_air_ra_iset_diff_loop(tail(a), tail(b), acc)

# Computes the sorted set difference `a \ b` used for live-out minus block defs/params.
def xa_air_ra_iset_diff(a: XaAirRaIset, b: XaAirRaIset) -> XaAirRaIset:
    if (a is None):
        return None
    elif (b is None):
        return a
    else:
        return xa_air_ra_iset_diff_loop(a, b, None)

# Merge loop of xa-air-ra-iset-union-diff: `x` the remaining set to keep, `a` the remaining set to filter by the
# sorted set `b`, `out` the reversed result.
def xa_air_ra_iset_ud_loop(x: XaAirRaIset, a: XaAirRaIset, b: XaAirRaIset, out: XaAirRaIset) -> XaAirRaIset:
    if (a is None):
        return xa_rev_prepend(out, x)
    else:
        v = head(a)
        if (pairp(b) and (head(b) < v)):
            return xa_air_ra_iset_ud_loop(x, a, tail(b), out)
        elif (pairp(b) and al_num_eq(head(b), v)):
            return xa_air_ra_iset_ud_loop(x, tail(a), tail(b), out)
        elif (pairp(x) and (head(x) < v)):
            return xa_air_ra_iset_ud_loop(tail(x), a, b, cons(head(x), out))
        elif (pairp(x) and al_num_eq(head(x), v)):
            return xa_air_ra_iset_ud_loop(tail(x), tail(a), b, cons(v, out))
        else:
            return xa_air_ra_iset_ud_loop(x, tail(a), b, cons(v, out))

# Computes `x U (a \ b)` on sorted deduplicated integer sets in one merge pass (the liveness transfer function
# without the intermediate difference list).
def xa_air_ra_iset_union_diff(x: XaAirRaIset, a: XaAirRaIset, b: XaAirRaIset) -> XaAirRaIset:
    if (a is None):
        return x
    elif (b is None):
        return xa_air_ra_iset_union(x, a)
    elif (x is None):
        return xa_air_ra_iset_diff(a, b)
    else:
        return xa_air_ra_iset_ud_loop(x, a, b, None)

# Linear equality check on canonical sorted integer sets for liveness fixpoint detection.
def xa_air_ra_iset_eq_p(a: XaAirRaIset, b: XaAirRaIset) -> bool:
    if ((a is None) and (b is None)):
        return True
    elif ((a is None) or (b is None)):
        return None
    elif al_num_eq(head(a), head(b)):
        return xa_air_ra_iset_eq_p(tail(a), tail(b))
    else:
        return None

# 60-bit fixnum bitmask helpers (valid for element IDs in 0..59)
# Computes bitwise `a & ~b` on 60-bit fixnum bitmasks for fast small-CFG liveness.
def xa_air_ra_bm_andnot(a: int, b: int) -> int:
    return (a ^ (a & b))

# Encodes integer IDs into a 60-bit bitmask, returning `-1` if any ID falls outside `0..59`.
def xa_air_ra_bm_from_list_loop(xs: list[Any], acc: int) -> int:
    if (xs is None):
        return acc
    else:
        x = head(xs)
        if ((not numberp(x)) or (x < 0) or (x >= 60)):
            return -1
        else:
            return xa_air_ra_bm_from_list_loop(tail(xs), (acc | al_wrap((1 << (x & 63)))))

# Extracts set bit indices from a bitmask into an ascending integer list, skipping 8 zero bits at a time.
def xa_air_ra_bm_to_list_loop(m: int, v: int, acc: XaAirRaIset) -> XaAirRaIset:
    if al_num_eq(m, 0):
        return reverse(acc)
    elif al_num_eq((m & 255), 0):
        return xa_air_ra_bm_to_list_loop((m >> 8), al_wrap((v + 8)), acc)
    elif al_num_eq((m & 15), 0):
        return xa_air_ra_bm_to_list_loop((m >> 4), al_wrap((v + 4)), acc)
    else:
        return xa_air_ra_bm_to_list_loop((m >> 1), al_wrap((v + 1)), (cons(v, acc) if (not al_num_eq((m & 1), 0)) else acc))

# Conses the set bit indices of bitmask `m`, biased by the current bit offset `v`, onto `acc` and returns it
# unreversed (descending order), for callers that already hold a reversed accumulator.
def xa_air_ra_bm_to_list_rev(m: int, v: int, acc: XaAirRaIset) -> XaAirRaIset:
    if al_num_eq(m, 0):
        return acc
    elif al_num_eq((m & 255), 0):
        return xa_air_ra_bm_to_list_rev((m >> 8), al_wrap((v + 8)), acc)
    elif al_num_eq((m & 15), 0):
        return xa_air_ra_bm_to_list_rev((m >> 4), al_wrap((v + 4)), acc)
    else:
        return xa_air_ra_bm_to_list_rev((m >> 1), al_wrap((v + 1)), (cons(v, acc) if (not al_num_eq((m & 1), 0)) else acc))

# Converts a 60-bit liveness bitmask back into the canonical sorted integer-set list.
def xa_air_ra_bm_to_list(m) -> XaAirRaIset:
    if ((m is None) or al_num_eq(m, 0)):
        return None
    else:
        return xa_air_ra_bm_to_list_loop(m, 0, None)

# Tail-recursive bottom-up natural merge sorts (specialized for pair-car and interval-start order)
# Collects an ascending run of pairs by integer `car` from `xs` after car `prev`, reversed in `acc`;
# returns `(reversed-run . rest)`.
def xa_air_ra_csort_asc(xs, prev, acc):
    if ((xs is None) or (head(head(xs)) < prev)):
        return cons(acc, xs)
    else:
        return xa_air_ra_csort_asc(tail(xs), head(head(xs)), cons(head(xs), acc))

# Collects a strictly descending run of pairs by integer `car` (accumulated ascending); returns `(run . rest)`.
def xa_air_ra_csort_desc(xs, prev, acc):
    if (pairp(xs) and (head(head(xs)) < prev)):
        return xa_air_ra_csort_desc(tail(xs), head(head(xs)), cons(head(xs), acc))
    else:
        return cons(acc, xs)

# Natural runs of a pair list by integer `car`, each ascending, in order.
def xa_air_ra_csort_runs(xs, acc):
    if (xs is None):
        return reverse(acc)
    elif (pairp(tail(xs)) and (head(head(tail(xs))) < head(head(xs)))):
        r = xa_air_ra_csort_desc(tail(xs), head(head(xs)), [head(xs)])
        return xa_air_ra_csort_runs(tail(r), cons(head(r), acc))
    else:
        r = xa_air_ra_csort_asc(tail(xs), head(head(xs)), [head(xs)])
        return xa_air_ra_csort_runs(tail(r), cons(reverse(head(r)), acc))

# Stable merge of two pair lists ascending by integer `car` (ties keep `a` first).
def xa_air_ra_csort_merge(a, b, acc):
    if (a is None):
        return xa_rev_prepend(acc, b)
    elif (b is None):
        return xa_rev_prepend(acc, a)
    elif (head(head(b)) < head(head(a))):
        return xa_air_ra_csort_merge(a, tail(b), cons(head(b), acc))
    else:
        return xa_air_ra_csort_merge(tail(a), b, cons(head(a), acc))

# One pairwise merge pass over the runs.
def xa_air_ra_csort_pass(runs, acc):
    if (runs is None):
        return reverse(acc)
    elif (tail(runs) is None):
        return reverse(cons(head(runs), acc))
    else:
        return xa_air_ra_csort_pass(tail(tail(runs)), cons(xa_air_ra_csort_merge(head(runs), head(tail(runs)), None), acc))

# Merges the runs until one remains.
def xa_air_ra_csort_outer(runs):
    if (tail(runs) is None):
        return head(runs)
    else:
        return xa_air_ra_csort_outer(xa_air_ra_csort_pass(runs, None))

# Stable natural merge sort of pairs by integer `car`, specialized (no comparator call) for the interval walk's
# vid-keyed hint events.
def xa_air_ra_sort_car(xs):
    if ((xs is None) or (tail(xs) is None)):
        return xs
    else:
        return xa_air_ra_csort_outer(xa_air_ra_csort_runs(xs, None))

# Drops the leading events of `vid`.
def xa_air_ra_ev_drop_eq(evs, vid):
    if (pairp(evs) and al_num_eq(head(head(evs)), vid)):
        return xa_air_ra_ev_drop_eq(tail(evs), vid)
    else:
        return evs

# Value of the first leading event of `vid`, or nil.
def xa_air_ra_ev_first(evs, vid):
    if (pairp(evs) and al_num_eq(head(head(evs)), vid)):
        return tail(head(evs))
    else:
        return None

# Folds the leading tied-hint events of `vid` in program order: `(vid . src)` (a tied def) sets the hint, `(vid src)`
# (a pure copy) sets it only while unset.
def xa_air_ra_ev_tied(evs, vid, acc):
    if (pairp(evs) and al_num_eq(head(head(evs)), vid)):
        x = tail(head(evs))
        return xa_air_ra_ev_tied(tail(evs), vid, ((head(x) if (acc is None) else acc) if pairp(x) else x))
    else:
        return acc

# Folds the leading partner events of `vid` in program order into a list of distinct partners (newest first).
def xa_air_ra_ev_uniq(evs, vid, acc):
    if (pairp(evs) and al_num_eq(head(head(evs)), vid)):
        return xa_air_ra_ev_uniq(tail(evs), vid, xa_air_ra_add_unique(tail(head(evs)), acc))
    else:
        return acc

# Merge intervals by (start, vreg ID), keeping the left run first on exact ties. This is the hot merge
# path; avoid dispatching a comparator closure for each pair of interval heads.
# local
def xa_air_ra_ivsort_merge(a: list[Any], b: list[Any], acc: list[Any]) -> list[Any]:
    if (a is None):
        return xa_rev_prepend(acc, b)
    elif (b is None):
        return xa_rev_prepend(acc, a)
    else:
        av = head(a)
        bv = head(b)
        ap = av[2]
        bp = bv[2]
        if ((bp < ap) or (al_num_eq(bp, ap) and (bv[0] < av[0]))):
            return xa_air_ra_ivsort_merge(a, tail(b), cons(bv, acc))
        else:
            return xa_air_ra_ivsort_merge(tail(a), b, cons(av, acc))

# Collects an ascending run of intervals (none ordered before its predecessor by (start, vreg ID), the order of
# xa-air-ra-cmp-iv-start-lt) from `xs` after `prev`, reversed in `acc`; returns `(reversed-run . rest)`.
# local
def xa_air_ra_ivsort_asc(xs, prev, sp: int, acc):
    if (xs is None):
        return cons(acc, xs)
    else:
        x = head(xs)
        sx = x[2]
        if ((sx < sp) or (al_num_eq(sx, sp) and (x[0] < prev[0]))):
            return cons(acc, xs)
        else:
            return xa_air_ra_ivsort_asc(tail(xs), x, sx, cons(x, acc))

# Collects a strictly descending run of intervals by (start, vreg ID) (accumulated ascending); returns `(run . rest)`.
# local
def xa_air_ra_ivsort_desc(xs, prev, sp: int, acc):
    if (xs is None):
        return cons(acc, xs)
    else:
        x = head(xs)
        sx = x[2]
        if ((sx < sp) or (al_num_eq(sx, sp) and (x[0] < prev[0]))):
            return xa_air_ra_ivsort_desc(tail(xs), x, sx, cons(x, acc))
        else:
            return cons(acc, xs)

# Natural ascending runs of an interval list by (start, vreg ID), in order: xa-air-ra-nat-runs specialized to the
# interval order so the hot interval sort makes no comparator call per element.
def xa_air_ra_ivsort_runs(xs, acc):
    if (xs is None):
        return reverse(acc)
    else:
        x0 = head(xs)
        rest = tail(xs)
        s0 = x0[2]
        if (pairp(rest) and
            al_truthy((
                lambda x1:
                    (
                        lambda s1:
                            (al_bool((s1 < s0)) or (al_bool(al_num_eq(s1, s0)) and al_bool((x1[0] < x0[0]))))
                    )(x1[2])
            )(head(rest)))):
            r = xa_air_ra_ivsort_desc(rest, x0, s0, [x0])
            return xa_air_ra_ivsort_runs(tail(r), cons(head(r), acc))
        else:
            r = xa_air_ra_ivsort_asc(rest, x0, s0, [x0])
            return xa_air_ra_ivsort_runs(tail(r), cons(reverse(head(r)), acc))

# Merges adjacent pairs of sorted interval runs for one bottom-up merge-sort level.
def xa_air_ra_msort_pass(runs: list[Any], acc: list[Any]) -> list[Any]:
    if (runs is None):
        return reverse(acc)
    elif (tail(runs) is None):
        return reverse(cons(head(runs), acc))
    else:
        a = head(runs)
        tail_2 = tail(runs)
        b = head(tail_2)
        return xa_air_ra_msort_pass(tail(tail_2), cons(xa_air_ra_ivsort_merge(a, b, None), acc))

# Repeatedly merges interval runs until a single fully sorted list remains.
def xa_air_ra_msort_outer(runs: list[Any]) -> list[Any]:
    if (runs is None):
        return None
    elif (tail(runs) is None):
        return head(runs)
    else:
        return xa_air_ra_msort_outer(xa_air_ra_msort_pass(runs, None))

# Stable, tail-recursive bottom-up natural merge sort ordering live intervals by (start, vreg ID).
def xa_air_ra_sort(xs: list[Any], cmp_kind) -> list[Any]:
    if ((xs is None) or (tail(xs) is None)):
        return xs
    else:
        return xa_air_ra_msort_outer(xa_air_ra_ivsort_runs(xs, None))

# Collapses adjacent duplicate integers in an already-sorted list.
def xa_air_ra_dedup_sorted_int_loop(xs: XaAirRaIset, prev: int, has_prev: bool, acc: XaAirRaIset) -> XaAirRaIset:
    if (xs is None):
        return reverse(acc)
    else:
        x = head(xs)
        if (al_truthy(has_prev) and al_num_eq(x, prev)):
            return xa_air_ra_dedup_sorted_int_loop(tail(xs), prev, has_prev, acc)
        else:
            return xa_air_ra_dedup_sorted_int_loop(tail(xs), x, True, cons(x, acc))

# Collects an ascending (non-decreasing) integer run from `xs` after `prev`, reversed in `acc`; returns
# `(reversed-run . rest)`.
def xa_air_ra_isort_asc(xs, prev, acc):
    if ((xs is None) or (head(xs) < prev)):
        return cons(acc, xs)
    else:
        return xa_air_ra_isort_asc(tail(xs), head(xs), cons(head(xs), acc))

# Collects a strictly descending integer run (accumulated ascending); returns `(run . rest)`.
def xa_air_ra_isort_desc(xs, prev, acc):
    if (pairp(xs) and (head(xs) < prev)):
        return xa_air_ra_isort_desc(tail(xs), head(xs), cons(head(xs), acc))
    else:
        return cons(acc, xs)

# Natural ascending runs of an integer list, in order.
def xa_air_ra_isort_runs(xs, acc):
    if (xs is None):
        return reverse(acc)
    elif (pairp(tail(xs)) and (head(tail(xs)) < head(xs))):
        r = xa_air_ra_isort_desc(tail(xs), head(xs), [head(xs)])
        return xa_air_ra_isort_runs(tail(r), cons(head(r), acc))
    else:
        r = xa_air_ra_isort_asc(tail(xs), head(xs), [head(xs)])
        return xa_air_ra_isort_runs(tail(r), cons(reverse(head(r)), acc))

# Merge of two ascending integer lists.
def xa_air_ra_isort_merge(a, b, acc):
    if (a is None):
        return xa_rev_prepend(acc, b)
    elif (b is None):
        return xa_rev_prepend(acc, a)
    elif (head(b) < head(a)):
        return xa_air_ra_isort_merge(a, tail(b), cons(head(b), acc))
    else:
        return xa_air_ra_isort_merge(tail(a), b, cons(head(a), acc))

# One pairwise merge pass over integer runs.
def xa_air_ra_isort_pass(runs, acc):
    if (runs is None):
        return reverse(acc)
    elif (tail(runs) is None):
        return reverse(cons(head(runs), acc))
    else:
        return xa_air_ra_isort_pass(tail(tail(runs)), cons(xa_air_ra_isort_merge(head(runs), head(tail(runs)), None), acc))

# Merges integer runs until one remains.
def xa_air_ra_isort_outer(runs):
    if (tail(runs) is None):
        return head(runs)
    else:
        return xa_air_ra_isort_outer(xa_air_ra_isort_pass(runs, None))

# Ascending natural merge sort of an integer list, specialized (no comparator call) for vreg sets.
def xa_air_ra_isort(xs):
    if ((xs is None) or (tail(xs) is None)):
        return xs
    else:
        return xa_air_ra_isort_outer(xa_air_ra_isort_runs(xs, None))

# Canonicalizes an arbitrary integer list into a sorted, deduplicated integer set.
def xa_air_ra_iset_from_list(xs: XaAirRaIset) -> XaAirRaIset:
    if (xs is None):
        return None
    else:
        return xa_air_ra_dedup_sorted_int_loop(xa_air_ra_isort(xs), 0, None, None)

# Iterative tail-recursive skew min-heap: node = (vec key val left right)
# Min-heap ordering comparator breaking key ties deterministically on numeric values.
def xa_air_ra_heap_lt(k1: int, v1, k2: int, v2) -> bool:
    if al_num_eq(k1, k2):
        if (numberp(v1) and numberp(v2)):
            return al_bool((v1 < v2))
        else:
            return None
    else:
        return al_bool((k1 < k2))

# Rebuilds skew-heap nodes along the merge spine while swapping children to preserve amortized balance.
def xa_air_ra_heap_up(acc, stk: list[Any]):
    if (stk is None):
        return acc
    else:
        fr = head(stk)
        return xa_air_ra_heap_up([fr[0], fr[1], acc, fr[2]], tail(stk))

# Iteratively descends the right spines of two skew heaps onto an explicit continuation stack.
def xa_air_ra_heap_down(h1, h2, stk: list[Any]):
    if (h1 is None):
        return xa_air_ra_heap_up(h2, stk)
    elif (h2 is None):
        return xa_air_ra_heap_up(h1, stk)
    elif al_truthy(xa_air_ra_heap_lt(h1[0], h1[1], h2[0], h2[1])):
        return xa_air_ra_heap_down(h1[3], h2, cons([h1[0], h1[1], h1[2]], stk))
    else:
        return xa_air_ra_heap_down(h1, h2[3], cons([h2[0], h2[1], h2[2]], stk))

# Merges two skew min-heaps in amortized O(log n) for spill-slot expiration and recycling.
def xa_air_ra_heap_merge(h1, h2):
    if (h1 is None):
        return h2
    elif (h2 is None):
        return h1
    else:
        return xa_air_ra_heap_down(h1, h2, None)

# Inserts a `(key, val)` entry into the skew min-heap by merging a singleton node.
def xa_air_ra_heap_push(h, k: int, v) -> list[Any]:
    return xa_air_ra_heap_merge(h, [k, v, None, None])

# Reads the minimum key at the root of a non-empty skew min-heap.
def xa_air_ra_heap_min_key(h: list[Any]) -> int:
    return h[0]

# Reads the payload value associated with the root of a non-empty skew min-heap.
def xa_air_ra_heap_min_val(h: list[Any]):
    return h[1]

# Removes the minimum root node by merging its left and right sub-heaps.
def xa_air_ra_heap_pop(h: list[Any]):
    return xa_air_ra_heap_merge(h[2], h[3])

# Binary search on sorted int vector: returns t iff any x in v satisfies lo < x < hi
def xa_air_ra_vec_any_between_loop(v: XaAirRaIntVec, lo: int, hi: int, l: int, r: int) -> bool:
    if (l > r):
        return None
    else:
        mid = (al_wrap((l + r)) >> 1)
        x = al_vec_ref(v, mid)
        if (x <= lo):
            return xa_air_ra_vec_any_between_loop(v, lo, hi, al_wrap((mid + 1)), r)
        elif (x >= hi):
            return xa_air_ra_vec_any_between_loop(v, lo, hi, l, al_wrap((mid - 1)))
        else:
            return True

# Entry point checking via binary search whether any sorted position lies strictly inside `(lo, hi)`.
# Used to detect safepoint, call, and register-clobber crossings over a live interval.
def xa_air_ra_vec_any_between_p(v, lo: int, hi: int) -> bool:
    if ((v is None) or al_num_eq(al_len(v), 0) or (al_wrap((lo + 1)) >= hi)):
        return None
    else:
        return xa_air_ra_vec_any_between_loop(v, lo, hi, 0, al_wrap((al_len(v) - 1)))

# Binary search over sorted int vector index range [l, r): index of the first element strictly greater than `x`
# (`r` when none is).
def xa_air_ra_vec_first_gt(v: XaAirRaIntVec, x: int, l: int, r: int) -> int:
    if (l >= r):
        return l
    else:
        mid = (al_wrap((l + r)) >> 1)
        if (al_vec_ref(v, mid) <= x):
            return xa_air_ra_vec_first_gt(v, x, al_wrap((mid + 1)), r)
        else:
            return xa_air_ra_vec_first_gt(v, x, l, mid)

# Membership test on a sorted int vector (nil or empty vectors contain nothing).
def xa_air_ra_vec_has_p(v, x: int) -> bool:
    if ((v is None) or al_num_eq(al_len(v), 0)):
        return None
    else:
        k = xa_air_ra_vec_first_gt(v, al_wrap((x - 1)), 0, al_len(v))
        return (al_bool((k < al_len(v))) and al_bool(al_num_eq(al_vec_ref(v, k), x)))

# Constructs a target register descriptor with pre-indexed class maps and combined unprotected pools, plus the
# register numbering the linear scan works in (slots 23..27: index -> name vector, name -> index map, caller-saved
# mask, and the ten candidate pools as index lists with their masks, see xa-air-ra-lx-cand-code).
def xa_air_ra_mk_target(name: str, root: XaAirRaRegList, rawsave: XaAirRaRegList, scratch: XaAirRaRegList, fp: XaAirRaRegList, fpsave: XaAirRaRegList, pinned: XaAirRaRegList, reserved: XaAirRaRegList, stack_align: int, args: XaAirRaRegList, rets: XaAirRaRegList) -> list[Any]:
    names = xa_append_fast(root, xa_append_fast(rawsave, xa_append_fast(scratch, xa_append_fast(fp, fpsave))))
    _lim = (
        raise_err(("air-ra: more than 60 allocatable registers on " + name))
        if (xa_list_len(names) > 60)
        else None
    )
    idx_m = xa_air_ra_map_from_list(names)
    pools = [
        root,
        xa_append_fast(scratch, root),
        rawsave,
        xa_append_fast(rawsave, root),
        xa_append_fast(scratch, rawsave),
        xa_append_fast(xa_append_fast(scratch, rawsave), root),
        fpsave,
        xa_append_fast(fp, fpsave),
        fp,
        xa_append_fast(root, scratch)
    ]
    ipools = xa_air_ra_tgt_idx_pools(pools, idx_m, None)
    return [
        sym("ra-target"),
        name,
        root,
        rawsave,
        scratch,
        fp,
        fpsave,
        pinned,
        reserved,
        stack_align,
        args,
        rets,
        xa_air_ra_map_from_list(root),
        xa_air_ra_map_from_list(rawsave),
        xa_air_ra_map_from_list(scratch),
        xa_air_ra_map_from_list(fp),
        xa_air_ra_map_from_list(fpsave),
        xa_air_ra_map_from_list(pinned),
        xa_air_ra_map_from_list(reserved),
        xa_append_fast(scratch, root),
        xa_append_fast(scratch, rawsave),
        xa_append_fast(fp, fpsave),
        xa_append_fast(scratch, fp),
        xa_air_list_to_vec(names),
        idx_m,
        xa_air_ra_tgt_idx_mask(xa_append_fast(scratch, fp), idx_m, 0),
        xa_air_list_to_vec(ipools),
        xa_air_list_to_vec(xa_air_ra_tgt_pool_masks(ipools, None))
    ]

# Register indices of every name list in `pools`, in order (names outside the numbering are dropped).
def xa_air_ra_tgt_idx_pools(pools, idx_m, acc):
    if (pools is None):
        return reverse(acc)
    else:
        return xa_air_ra_tgt_idx_pools(tail(pools), idx_m, cons(xa_air_ra_tgt_idx_list(head(pools), idx_m, None), acc))

# Register indices of a name list, in order.
def xa_air_ra_tgt_idx_list(regs, idx_m, acc):
    if (regs is None):
        return reverse(acc)
    else:
        i = idx_m.get(head(regs))
        return xa_air_ra_tgt_idx_list(tail(regs), idx_m, (acc if (i is None) else cons(i, acc)))

# Fixnum register mask of a name list.
def xa_air_ra_tgt_idx_mask(regs, idx_m, acc):
    if (regs is None):
        return acc
    else:
        i = idx_m.get(head(regs))
        return xa_air_ra_tgt_idx_mask(tail(regs), idx_m, (acc if (i is None) else (acc | al_wrap((1 << (i & 63))))))

# Fixnum masks of index lists.
def xa_air_ra_tgt_pool_masks(ipools, acc):
    if (ipools is None):
        return reverse(acc)
    else:
        return xa_air_ra_tgt_pool_masks(tail(ipools), cons(xa_air_ra_idx_list_mask(head(ipools), 0), acc))

# Fixnum mask of a register index list.
def xa_air_ra_idx_list_mask(xs, acc):
    if (xs is None):
        return acc
    else:
        return xa_air_ra_idx_list_mask(tail(xs), (acc | al_wrap((1 << (head(xs) & 63)))))

# Accessor for the target architecture name (e.g. `"x86-64"` or `"aarch64"`).
def xa_air_ra_tgt_name(tgt: list[Any]) -> str:
    return tgt[1]

# Accessor for callee-saved GPRs scanned as GC roots across safepoints.
def xa_air_ra_tgt_root(tgt: list[Any]) -> XaAirRaRegList:
    return tgt[2]

# Accessor for callee-saved GPRs reserved for raw non-GC integers across calls/safepoints.
def xa_air_ra_tgt_rawsave(tgt: list[Any]) -> XaAirRaRegList:
    return tgt[3]

# Accessor for caller-saved GPRs clobbered across calls and safepoints.
def xa_air_ra_tgt_scratch(tgt: list[Any]) -> XaAirRaRegList:
    return tgt[4]

# Accessor for caller-saved FP/SIMD registers clobbered across calls and safepoints.
def xa_air_ra_tgt_fp(tgt: list[Any]) -> XaAirRaRegList:
    return tgt[5]

# Accessor for callee-saved FP registers preserved across calls and safepoints.
def xa_air_ra_tgt_fpsave(tgt: list[Any]) -> XaAirRaRegList:
    return tgt[6]

# Accessor for dedicated scratch registers reserved for parallel-copy cycle breaking and fixups.
def xa_air_ra_tgt_reserved(tgt: list[Any]) -> XaAirRaRegList:
    return tgt[8]

# Accessor for the target's minimum stack frame alignment in bytes (8 on x86-64, 16 on AArch64).
def xa_air_ra_tgt_stack_align(tgt: list[Any]) -> int:
    return tgt[9]

# Accessor for the ordered integer ABI argument registers used when lowering call uses.
def xa_air_ra_tgt_args(tgt: list[Any]) -> XaAirRaRegList:
    return tgt[10]

# Accessor for the ordered integer ABI return registers used when lowering call/ret defs.
def xa_air_ra_tgt_rets(tgt: list[Any]) -> XaAirRaRegList:
    return tgt[11]

# Accessor for the pre-concatenated `scratch + fp` caller-saved register clobber list.
def xa_air_ra_tgt_all_caller(tgt: list[Any]) -> XaAirRaRegList:
    return tgt[22]

# Accessor for the allocatable register names by linear-scan register index (root, rawsave, scratch, fp, fpsave).
def xa_air_ra_tgt_reg_names(tgt: list[Any]) -> list[Any]:
    return tgt[23]

# Accessor for the register name -> linear-scan index map.
def xa_air_ra_tgt_reg_idx_map(tgt: list[Any]):
    return tgt[24]

# Accessor for the fixnum mask of the caller-saved registers (scratch and fp) a call or default safepoint clobbers.
def xa_air_ra_tgt_caller_mask(tgt: list[Any]) -> int:
    return tgt[25]

# Accessor for the ten candidate pools as register index lists (see xa-air-ra-lx-cand-code for the numbering).
def xa_air_ra_tgt_idx_pools_vec(tgt: list[Any]) -> list[Any]:
    return tgt[26]

# Accessor for the fixnum masks of the ten candidate pools.
def xa_air_ra_tgt_pool_mask_vec(tgt: list[Any]) -> list[Any]:
    return tgt[27]

# O(1) predicate testing whether a physical register belongs to the target's GC root class.
def xa_air_ra_tgt_is_root_p(tgt: list[Any], r) -> bool:
    return al_bool((r in tgt[12]))

# O(1) predicate testing whether a physical register belongs to the callee-saved raw GPR class.
def xa_air_ra_tgt_is_rawsave_p(tgt: list[Any], r) -> bool:
    return al_bool((r in tgt[13]))

# O(1) predicate testing whether a physical register belongs to the caller-saved GPR class.
def xa_air_ra_tgt_is_scratch_p(tgt: list[Any], r) -> bool:
    return al_bool((r in tgt[14]))

# O(1) predicate testing whether a physical register belongs to the caller-saved FP/SIMD class.
def xa_air_ra_tgt_is_fp_p(tgt: list[Any], r) -> bool:
    return al_bool((r in tgt[15]))

# O(1) predicate testing whether a physical register belongs to the callee-saved FP class.
def xa_air_ra_tgt_is_fpsave_p(tgt: list[Any], r) -> bool:
    return al_bool((r in tgt[16]))

# O(1) predicate testing whether a physical register is runtime-pinned and forbidden to RA.
def xa_air_ra_tgt_is_pinned_p(tgt: list[Any], r) -> bool:
    return al_bool((r in tgt[17]))

# O(1) predicate testing whether a physical register is reserved for lowering temporaries.
def xa_air_ra_tgt_is_reserved_p(tgt: list[Any], r) -> bool:
    return al_bool((r in tgt[18]))

# Classifies a physical register name into its target register class symbol for legality checks.
def xa_air_ra_tgt_reg_class(tgt: list[Any], r) -> str:
    if al_truthy(xa_air_ra_tgt_is_root_p(tgt, r)):
        return sym("root")
    elif al_truthy(xa_air_ra_tgt_is_rawsave_p(tgt, r)):
        return sym("rawsave")
    elif al_truthy(xa_air_ra_tgt_is_scratch_p(tgt, r)):
        return sym("scratch")
    elif al_truthy(xa_air_ra_tgt_is_fp_p(tgt, r)):
        return sym("fp")
    elif al_truthy(xa_air_ra_tgt_is_fpsave_p(tgt, r)):
        return sym("fpsave")
    elif al_truthy(xa_air_ra_tgt_is_pinned_p(tgt, r)):
        return sym("pinned")
    elif al_truthy(xa_air_ra_tgt_is_reserved_p(tgt, r)):
        return sym("reserved")
    else:
        return sym("unknown")

# Shared x86-64 target descriptor builder parameterized by root, volatile-FP, pinned and reserved register sets.
# local
def xa_air_ra_mk_target_x64(roots, fps, pinned, reserved):
    return xa_air_ra_mk_target("x86-64", roots, None, ["rax", "rcx", "rdx", "rsi", "rdi", "r8", "r9", "r10"], fps, None, pinned, reserved, 8, ["rdi", "rsi", "rdx", "rcx", "r8", "r9"], ["rax", "rdx", "rcx", "r8"])

# Defines the x86-64 target register descriptor (root `rbx/r14/r15`, pinned `r12/r13/rbp/rsp`, reserved `r11` and
# the scalar FP scratch `xmm15`, which every SysV caller-saved lowering temporary may clobber without a save).
def xa_air_ra_target_x64():
    return xa_air_ra_mk_target_x64(["rbx", "r14", "r15"], [
        "xmm0",
        "xmm1",
        "xmm2",
        "xmm3",
        "xmm4",
        "xmm5",
        "xmm6",
        "xmm7",
        "xmm8",
        "xmm9",
        "xmm10",
        "xmm11",
        "xmm12",
        "xmm13",
        "xmm14"
    ], ["r12", "r13", "rbp", "rsp"], ["r11", "xmm15"])

# Defines the x86-64 r15-pinned-TC descriptor (x86-64 Android: root `rbx/r14`, pinned `r12/r13/r15/rbp/rsp`, reserved
# `r11` and the FP scratch `xmm15`).
def xa_air_ra_target_x64_r15():
    return xa_air_ra_mk_target_x64(["rbx", "r14"], [
        "xmm0",
        "xmm1",
        "xmm2",
        "xmm3",
        "xmm4",
        "xmm5",
        "xmm6",
        "xmm7",
        "xmm8",
        "xmm9",
        "xmm10",
        "xmm11",
        "xmm12",
        "xmm13",
        "xmm14"
    ], ["r12", "r13", "r15", "rbp", "rsp"], ["r11", "xmm15"])

# Defines the Windows x64 descriptor (root `rbx/r14`, pinned `r12/r13/r15/rbp/rsp`, volatile FP `xmm0..xmm5` only;
# `xmm15` is callee-saved there, so lowering temporaries keep saving it).
def xa_air_ra_target_win64():
    return xa_air_ra_mk_target_x64(["rbx", "r14"], ["xmm0", "xmm1", "xmm2", "xmm3", "xmm4", "xmm5"], ["r12", "r13", "r15", "rbp", "rsp"], ["r11"])

# Defines the x86-64 no-heap-regs descriptor unlocking `r12`/`r13` as callee-saved GPRs (`rbx/r14/r15/r12/r13`;
# reserved `r11` and the FP scratch `xmm15`, as in `xa-air-ra-target-x64`).
def xa_air_ra_target_x64_nhr():
    return xa_air_ra_mk_target_x64(["rbx", "r14", "r15", "r12", "r13"], [
        "xmm0",
        "xmm1",
        "xmm2",
        "xmm3",
        "xmm4",
        "xmm5",
        "xmm6",
        "xmm7",
        "xmm8",
        "xmm9",
        "xmm10",
        "xmm11",
        "xmm12",
        "xmm13",
        "xmm14"
    ], ["rbp", "rsp"], ["r11", "xmm15"])

# Defines the x86-64 r15-pinned-TC no-heap-regs descriptor (`rbx/r14/r12/r13`, pinned `r15/rbp/rsp`, reserved `r11`
# and the FP scratch `xmm15`).
def xa_air_ra_target_x64_r15_nhr():
    return xa_air_ra_mk_target_x64(["rbx", "r14", "r12", "r13"], [
        "xmm0",
        "xmm1",
        "xmm2",
        "xmm3",
        "xmm4",
        "xmm5",
        "xmm6",
        "xmm7",
        "xmm8",
        "xmm9",
        "xmm10",
        "xmm11",
        "xmm12",
        "xmm13",
        "xmm14"
    ], ["r15", "rbp", "rsp"], ["r11", "xmm15"])

# Defines the Windows x64 no-heap-regs descriptor (`rbx/r14/r12/r13`, pinned `r15/rbp/rsp`, volatile FP `xmm0..xmm5`;
# `xmm15` stays callee-saved, as in `xa-air-ra-target-win64`).
def xa_air_ra_target_win64_nhr():
    return xa_air_ra_mk_target_x64(["rbx", "r14", "r12", "r13"], ["xmm0", "xmm1", "xmm2", "xmm3", "xmm4", "xmm5"], ["r15", "rbp", "rsp"], ["r11"])

# Map an x86-64 RA target descriptor to its matching no-heap-regs twin (unlocking `r12`/`r13`), or unchanged if already unlocked/non-x64.
def xa_air_ra_target_x64_for_nhr(tgt):
    if ((tgt is None) or (not al_equal(xa_air_ra_tgt_name(tgt), "x86-64"))):
        return tgt
    elif ((not al_truthy(xa_air_ra_tgt_is_pinned_p(tgt, "r12"))) and
        (not al_truthy(xa_air_ra_tgt_is_pinned_p(tgt, "r13")))):
        return tgt
    elif (xa_list_len(xa_air_ra_tgt_fp(tgt)) <= 6):
        return xa_air_ra_target_win64_nhr()
    elif al_truthy(xa_air_ra_tgt_is_pinned_p(tgt, "r15")):
        return xa_air_ra_target_x64_r15_nhr()
    else:
        return xa_air_ra_target_x64_nhr()

# Select the appropriate x86-64 RA target descriptor for a canonical target descriptor (or nil for default Linux).
def xa_air_ra_target_for_x64_td(td):
    if ((not (td is None)) and al_truthy(xa_tgt_win64_abi_p(td))):
        return xa_air_ra_target_win64()
    elif ((not (td is None)) and al_truthy(xa_tgt_tc_r15_p(td))):
        return xa_air_ra_target_x64_r15()
    else:
        return xa_air_ra_target_x64()

# Defines the AArch64 target register descriptor (root `x19..x22`, rawsave `x23..x25`, fpsave `d8..d15`, reserved `x16/x17`).
def xa_air_ra_target_a64():
    return xa_air_ra_mk_target("aarch64", ["x19", "x20", "x21", "x22"], ["x23", "x24", "x25"], [
        "x0",
        "x1",
        "x2",
        "x3",
        "x4",
        "x5",
        "x6",
        "x7",
        "x8",
        "x9",
        "x10",
        "x11",
        "x12",
        "x13",
        "x14",
        "x15"
    ], [
        "d0",
        "d1",
        "d2",
        "d3",
        "d4",
        "d5",
        "d6",
        "d7",
        "d16",
        "d17",
        "d18",
        "d19",
        "d20",
        "d21",
        "d22",
        "d23",
        "d24",
        "d25",
        "d26",
        "d27",
        "d28",
        "d29"
    ], ["d8", "d9", "d10", "d11", "d12", "d13", "d14", "d15"], ["x26", "x27", "x28", "x29", "x30", "sp", "x18"], ["x16", "x17"], 16, ["x0", "x1", "x2", "x3", "x4", "x5", "x6", "x7"], ["x0", "x1", "x2", "x3", "x4", "x5", "x6", "x7"])

# vreg: (vec vid name rep-type)
# Constructs a virtual register record after normalizing its AIR representation type.
def xa_air_ra_mk_vreg(vid, name, rep_type):
    return [vid, name, xa_air_ra_norm_rep(rep_type)]

# Accessor for the dense integer virtual register ID.
def xa_air_ra_vreg_id(v):
    return v[0]

# Accessor for the source AIR variable name associated with a vreg.
def xa_air_ra_vreg_name(v):
    return v[1]

# Accessor for the normalized representation string (`"val"`, `"i64"`, `"f64"`, `"ptr"`, `"b1"`, `"simd"`).
def xa_air_ra_vreg_rep(v):
    return v[2]

# use / def operands
# Constructs an instruction use operand pairing a vreg ID with its register constraint.
def xa_air_ra_mk_use(vid, constraint):
    return [sym("use"), vid, constraint]

# Constructs an instruction def operand pairing a vreg ID with its register/tied/early constraint.
def xa_air_ra_mk_def(vid, constraint):
    return [sym("def"), vid, constraint]

# minst: (vec op uses defs clobbers flags)
# flags bitmask: 1=safepoint, 2=call, 4=flag-def, 8=flag-use,
#                16=arena-enter, 32=arena-exit, 64=catch-enter, 128=catch-exit
def xa_air_ra_mk_minst(op, uses, defs, clobbers, flags):
    return [op, uses, defs, clobbers, flags]

# Accessor for the list of physical registers explicitly clobbered by a MIR instruction.
def xa_air_ra_minst_clobbers(mi):
    return mi[3]

# Accessor for the MIR instruction's effect/control bitmask (safepoint, call, flags, arena, catch).
def xa_air_ra_minst_flags(mi):
    return mi[4]

# mblk: (vec bid name cold-p params minsts succs edge-copies handler-p)
# Constructs a standard (non-handler) MIR basic block with its instructions stored as a vector.
def xa_air_ra_mk_mblk(bid, name, cold_p, params, minsts, succs, edge_copies):
    return [bid, name, cold_p, params, xa_air_ra_to_vec(minsts), succs, edge_copies, None]

# Constructs a MIR basic block with an explicit catch-handler flag for must-spill enforcement.
def xa_air_ra_mk_mblk_h(bid, name, cold_p, handler_p, params, minsts, succs, edge_copies):
    return [
        bid,
        name,
        cold_p,
        params,
        xa_air_ra_to_vec(minsts),
        succs,
        edge_copies,
        al_bool((not (handler_p is None)))
    ]

# Constructs a MIR basic block with an explicit catch-handler flag and optional `h.catch.enter` target list
# `((inst-idx . handler-bid) ...)` so arena-CFG analysis snapshots each handler's entry stack at `h.catch.enter`.
# Every successor of a block built here is a normal successor; one with abnormal catch edges uses
# xa-air-ra-mk-mblk-hca.
def xa_air_ra_mk_mblk_hc(bid, name, cold_p, handler_p, params, minsts, succs, edge_copies, catch_enters):
    if pairp(catch_enters):
        return [
            bid,
            name,
            cold_p,
            params,
            xa_air_ra_to_vec(minsts),
            succs,
            edge_copies,
            al_bool((not (handler_p is None))),
            catch_enters
        ]
    else:
        return [
            bid,
            name,
            cold_p,
            params,
            xa_air_ra_to_vec(minsts),
            succs,
            edge_copies,
            al_bool((not (handler_p is None)))
        ]

# Constructs a MIR basic block whose normal successors `norm-succs` (ascending, a subset of `succs`) are given
# explicitly, for hand-built fixtures: `succs` minus `norm-succs` are abnormal catch edges, and slot 9 keeps the
# normal successors only when some successor is reached solely by such an edge.
def xa_air_ra_mk_mblk_hn(bid, name, cold_p, handler_p, params, minsts, succs, norm_succs, edge_copies, catch_enters):
    if (not (al_eq(norm_succs, succs) or al_truthy(xa_air_ra_iset_eq_p(norm_succs, succs)))):
        return xa_air_ra_mk_mblk_hca(bid, name, cold_p, handler_p, params, minsts, succs, edge_copies, catch_enters, norm_succs)
    else:
        return xa_air_ra_mk_mblk_hc(bid, name, cold_p, handler_p, params, minsts, succs, edge_copies, catch_enters)

# Constructs a MIR basic block carrying both `catch-enters` and the exact normal successor list `norm-succs`
# (excluding abnormal catch-unwind edges) whenever abnormal edges are present on the block.
def xa_air_ra_mk_mblk_hca(bid, name, cold_p, handler_p, params, minsts, succs, edge_copies, catch_enters, norm_succs):
    return [
        bid,
        name,
        cold_p,
        params,
        xa_air_ra_to_vec(minsts),
        succs,
        edge_copies,
        al_bool((not (handler_p is None))),
        catch_enters,
        norm_succs
    ]

# Accessor for the symbolic/string block label name.
def xa_air_ra_mblk_name(b):
    return b[1]

# Accessor for the block's SSA parameter vreg IDs.
def xa_air_ra_mblk_params(b):
    return b[3]

# Accessor for the block's vector of MIR instructions (including its lowered terminator).
def xa_air_ra_mblk_minsts(b):
    return b[4]

# Returns the ascending `((inst-idx . handler-bid) ...)` list of `h.catch.enter` targets in `b`, or nil.
def xa_air_ra_mblk_catch_enters(b):
    if (al_len(b) > 8):
        return b[8]
    else:
        return None

# Returns true when the block carries an explicit normal-successor list (slot 9) separate from abnormal catch edges.
def xa_air_ra_mblk_has_norm_succs_p(b):
    return al_bool((al_len(b) > 9))

# Returns the block's normal CFG successor IDs (excluding abnormal catch-unwind edges when slot 9 is populated).
def xa_air_ra_mblk_norm_succs(b):
    if (al_len(b) > 9):
        return b[9]
    else:
        return b[5]

# mfn: (vec 'ra-mfn name vregs blks has-safepoint has-catch attrs)
# Constructs a MIR function record with vreg and block vectors plus safepoint/catch summary flags.
def xa_air_ra_mk_mfn(name, vregs, blks, has_safepoint, has_catch, attrs):
    return [
        sym("ra-mfn"),
        name,
        xa_air_ra_to_vec(vregs),
        xa_air_ra_to_vec(blks),
        has_safepoint,
        has_catch,
        attrs
    ]

# Accessor for the MIR function's vreg descriptor vector.
def xa_air_ra_mfn_vregs(f):
    return f[2]

# Accessor for the MIR function's MIR basic block vector.
def xa_air_ra_mfn_blks(f):
    return f[3]

# Accessor for whether the function contains any safepoint (forcing a GC-counted frame).
def xa_air_ra_mfn_has_safepoint(f):
    return f[4]

# Canonicalizes AIR value types (including narrow ints, f32/f64, and vector forms) to allocator rep strings.
# Already-canonical lowercase spellings (the common case) return without allocating a downcased copy.
def xa_air_ra_norm_rep(ty):
    if stringp(ty):
        if al_equal(ty, "val"):
            return "val"
        elif al_equal(ty, "i64"):
            return "i64"
        elif al_equal(ty, "ptr"):
            return "ptr"
        elif al_equal(ty, "f64"):
            return "f64"
        elif al_equal(ty, "b1"):
            return "b1"
        else:
            return xa_air_ra_norm_rep_slow(ty)
    elif symbolp(ty):
        return xa_air_ra_norm_rep(string_downcase(symbol_to_string(ty)))
    elif (pairp(ty) and (al_equal(head(ty), sym("vec")) or al_equal(head(ty), sym("v")))):
        return "simd"
    else:
        return "val"

# Case-insensitive fallback of `xa-air-ra-norm-rep` for string types outside the canonical fast path.
def xa_air_ra_norm_rep_slow(ty):
    s = string_downcase(ty)
    if al_equal(s, "val"):
        return "val"
    elif (al_equal(s, "i64") or al_equal(s, "i32") or al_equal(s, "i16") or al_equal(s, "i8")):
        return "i64"
    elif (al_equal(s, "f64") or al_equal(s, "f32")):
        return "f64"
    elif al_equal(s, "ptr"):
        return "ptr"
    elif al_equal(s, "b1"):
        return "b1"
    elif al_equal(s, "simd"):
        return "simd"
    else:
        return "val"

# Maps a normalized rep string into the allocator's four register/spill classes: `val`, `fp`, `simd`, or `raw-int`.
def xa_air_ra_rep_kind(rep):
    nr = xa_air_ra_norm_rep(rep)
    if al_equal(nr, "val"):
        return sym("val")
    elif al_equal(nr, "f64"):
        return sym("fp")
    elif al_equal(nr, "simd"):
        return sym("simd")
    else:
        return sym("raw-int")

# Vreg id of AIR variable `nm` in a name table: a name -> id map, or a function value table whose `(vid ty ...)` entries
# carry the bridge ids (see `xa-air-ra-bridge-vregs-v`); nil when absent.
def xa_air_ra_vmap_get(vmap, nm):
    v = vmap.get(nm)
    if pairp(v):
        return head(v)
    else:
        return v

# Representation of vreg `vid` in a rep table: a vector indexed by vreg id, or a vid -> rep map; nil when absent.
def xa_air_ra_vrep_get(vrep, vid):
    if vecp(vrep):
        if (numberp(vid) and (vid >= 0) and (vid < al_len(vrep))):
            return al_vec_ref(vrep, vid)
        else:
            return None
    else:
        return vrep.get(vid)

# Bridge vregs for the ordered variables `vars` with no map insert per variable: `(list vmap vrep vregs)` with the same
# ids as `xa-air-ra-bridge-vregs-loop`, where vrep is the rep vector indexed by vreg id and vmap is `valtbl` itself
# when its entries already carry every variable's position as their id (a freshly rebuilt table holding exactly the
# variables), else a name -> id map. Read both through `xa-air-ra-vmap-get` and `xa-air-ra-vrep-get`.
def xa_air_ra_bridge_vregs_v(vars, valtbl):
    r = xa_air_ra_bridge_vregs_scan(vars, valtbl, 0, True, None, None)
    return [
        (
            valtbl
            if (al_truthy(r[0]) and (not (valtbl is None)) and al_num_eq(al_len(valtbl), r[1]))
            else xa_air_ra_bridge_vmap_loop(vars, 0, {})
        ),
        xa_air_list_to_vec(reverse(r[2])),
        xa_air_list_to_vec(reverse(r[3]))
    ]

# One pass of `xa-air-ra-bridge-vregs-v`: `(vec ok n reps-rev vregs-rev)`, `ok` while each variable's value-table
# entry holds its own position as the id.
def xa_air_ra_bridge_vregs_scan(vars, valtbl, vid, ok, reps, acc):
    if (vars is None):
        return [ok, vid, reps, acc]
    else:
        nm = head(vars)
        ent = (None if (valtbl is None) else valtbl.get(nm))
        ty = nth(1, ent)
        rep = xa_air_ra_norm_rep(("val" if (ty is None) else ty))
        return xa_air_ra_bridge_vregs_scan(tail(vars), valtbl, al_wrap((vid + 1)), ((pairp(ent) and al_eq(head(ent), vid)) if al_truthy(ok) else None), cons(rep, reps), cons([vid, nm, rep], acc))

# Name -> vreg id map of the ordered variables `vars` (a later duplicate name keeps the later id).
# !unique: vmap: !map, -> !map
def xa_air_ra_bridge_vmap_loop(vars, vid, vmap: dict[Any, Any]) -> dict[Any, Any]:
    if (vars is None):
        return vmap
    else:
        return xa_air_ra_bridge_vmap_loop(tail(vars), al_wrap((vid + 1)), map_put(vmap, head(vars), vid))

# AIR -> Mock-MIR Bridge (xa-air-ra-from-air-fn)
# Assigns dense sequential vreg IDs to ordered AIR variables and builds name-to-vid and vid-to-rep maps.
def xa_air_ra_bridge_vregs_loop(vars, valtbl, vid, vmap, vrep_m, acc):
    if (vars is None):
        return [vmap, vrep_m, xa_air_list_to_vec(reverse(acc))]
    else:
        nm = head(vars)
        ty = nth(1, (None if (valtbl is None) else valtbl.get(nm)))
        rep = xa_air_ra_norm_rep(("val" if (ty is None) else ty))
        return xa_air_ra_bridge_vregs_loop(tail(vars), valtbl, al_wrap((vid + 1)), map_put(vmap, nm, vid), map_put(vrep_m, vid, rep), cons([vid, nm, rep], acc))

# Maps every AIR block label name to its dense integer block ID.
# !unique: bmap: !map, -> !map
def xa_air_ra_bridge_blk_map_loop(blocks, i, n, bmap: dict[Any, Any]) -> dict[Any, Any]:
    if (i >= n):
        return bmap
    else:
        blk = xa_air_v_blk_at(blocks, i)
        bname = xa_air_blk_name(blk)
        return xa_air_ra_bridge_blk_map_loop(blocks, al_wrap((i + 1)), n, map_put(bmap, bname, i))

# Resolves an AIR block's formal parameter names to their assigned MIR vreg IDs.
def xa_air_ra_bridge_param_vids(params, vmap, acc):
    if (params is None):
        return reverse(acc)
    else:
        nm = xa_air_v_param_name(head(params))
        vid = xa_air_ra_vmap_get(vmap, nm)
        return xa_air_ra_bridge_param_vids(tail(params), vmap, (acc if (vid is None) else cons(vid, acc)))

# Builds a block-indexed vector of formal parameter vreg ID lists for edge-copy construction.
def xa_air_ra_bridge_blk_param_vids_loop(blocks, i, n, vmap, acc):
    if (i >= n):
        return xa_air_list_to_vec(reverse(acc))
    else:
        blk = xa_air_v_blk_at(blocks, i)
        return xa_air_ra_bridge_blk_param_vids_loop(blocks, al_wrap((i + 1)), n, vmap, cons(xa_air_ra_bridge_param_vids(xa_air_blk_params(blk), vmap, None), acc))

# Classifies high-level AIR heap/runtime ops that may trigger GC and therefore act as safepoints.
def xa_air_ra_bridge_is_h_gc_op_p(opstr):
    return (
        al_equal(opstr, "h.cons") or
        (
            al_equal(opstr, "h.vec.new") or
            (
                al_equal(opstr, "h.vec.set") or
                (
                    al_equal(opstr, "h.vec.set.reuse") or
                    (
                        al_equal(opstr, "h.map.put") or
                        (
                            al_equal(opstr, "h.map.put.reuse") or
                            (
                                al_equal(opstr, "h.rev.reuse") or
                                (
                                    al_equal(opstr, "h.str.cat") or
                                    (
                                        al_equal(opstr, "h.struct.new") or
                                        (
                                            al_equal(opstr, "h.clo.new") or
                                            (
                                                al_equal(opstr, "h.f64.box") or
                                                (
                                                    al_equal(opstr, "h.add") or
                                                    (
                                                        al_equal(opstr, "h.sub") or
                                                        (
                                                            al_equal(opstr, "h.mul") or
                                                            (
                                                                al_equal(opstr, "h.div") or
                                                                (
                                                                    al_equal(opstr, "h.mod") or
                                                                    (
                                                                        al_equal(opstr, "h.equal") or
                                                                        (
                                                                            al_equal(opstr, "l.alloc") or
                                                                            (
                                                                                al_equal(opstr, "l.alloc.fill") or
                                                                                (
                                                                                    al_equal(opstr, "h.car") or
                                                                                    (
                                                                                        al_equal(opstr, "h.cdr") or
                                                                                        (
                                                                                            al_equal(opstr, "h.vec.ref") or
                                                                                            (al_equal(opstr, "h.map.get") or al_equal(opstr, "h.catch.exit"))
                                                                                        )
                                                                                    )
                                                                                )
                                                                            )
                                                                        )
                                                                    )
                                                                )
                                                            )
                                                        )
                                                    )
                                                )
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# Classifies AIR comparison and overflow-arithmetic ops that define hardware condition flags.
def xa_air_ra_bridge_is_flag_def_op_p(opstr):
    return (
        al_equal(opstr, "l.add.ovf") or
        (
            al_equal(opstr, "l.sub.ovf") or
            (
                al_equal(opstr, "l.mul.ovf") or
                (
                    al_equal(opstr, "l.add.c") or
                    (
                        al_equal(opstr, "l.sub.c") or
                        (
                            al_equal(opstr, "l.eq") or
                            (
                                al_equal(opstr, "l.ne") or
                                (
                                    al_equal(opstr, "l.lt") or
                                    (
                                        al_equal(opstr, "l.le") or
                                        (
                                            al_equal(opstr, "l.gt") or
                                            (
                                                al_equal(opstr, "l.ge") or
                                                (
                                                    al_equal(opstr, "l.ult") or
                                                    (
                                                        al_equal(opstr, "l.ule") or
                                                        (
                                                            al_equal(opstr, "l.ugt") or
                                                            (
                                                                al_equal(opstr, "l.uge") or
                                                                (
                                                                    al_equal(opstr, "l.fcmp") or
                                                                    (
                                                                        al_equal(opstr, "h.is") or
                                                                        (
                                                                            al_equal(opstr, "h.null?") or
                                                                            (
                                                                                al_equal(opstr, "h.lt") or
                                                                                (
                                                                                    al_equal(opstr, "h.le") or
                                                                                    (
                                                                                        al_equal(opstr, "h.gt") or
                                                                                        (al_equal(opstr, "h.ge") or (al_equal(opstr, "h.eq") or al_equal(opstr, "h.ne")))
                                                                                    )
                                                                                )
                                                                            )
                                                                        )
                                                                    )
                                                                )
                                                            )
                                                        )
                                                    )
                                                )
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# Classifies AIR binary ops lowered to destructive two-address x86-64 instructions needing a tied def.
def xa_air_ra_bridge_is_x64_2addr_p(opstr):
    return (
        al_equal(opstr, "l.add") or
        (
            al_equal(opstr, "l.sub") or
            (
                al_equal(opstr, "l.and") or
                (
                    al_equal(opstr, "l.or") or
                    (
                        al_equal(opstr, "l.xor") or
                        (
                            al_equal(opstr, "l.shl") or
                            (
                                al_equal(opstr, "l.shr") or
                                (
                                    al_equal(opstr, "l.sar") or
                                    (
                                        al_equal(opstr, "l.add.ovf") or
                                        (
                                            al_equal(opstr, "l.sub.ovf") or
                                            (
                                                al_equal(opstr, "l.add.c") or
                                                (
                                                    al_equal(opstr, "l.sub.c") or
                                                    (
                                                        al_equal(opstr, "h.fx.add") or
                                                        (
                                                            al_equal(opstr, "h.fx.sub") or
                                                            (
                                                                al_equal(opstr, "h.fx.and") or
                                                                (
                                                                    al_equal(opstr, "h.fx.or") or
                                                                    (
                                                                        al_equal(opstr, "h.fx.xor") or
                                                                        (
                                                                            al_equal(opstr, "l.fadd") or
                                                                            (
                                                                                al_equal(opstr, "l.fsub") or
                                                                                (
                                                                                    al_equal(opstr, "l.fmul") or
                                                                                    (al_equal(opstr, "l.fdiv") or (al_equal(opstr, "l.fmin") or al_equal(opstr, "l.fmax")))
                                                                                )
                                                                            )
                                                                        )
                                                                    )
                                                                )
                                                            )
                                                        )
                                                    )
                                                )
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# Resolves an AIR instruction's destination names to their MIR vreg IDs.
def xa_air_ra_bridge_dst_vids(dsts, vmap, acc):
    if (dsts is None):
        return reverse(acc)
    else:
        vid = xa_air_ra_vmap_get(vmap, xa_air_v_dst_name(head(dsts)))
        return xa_air_ra_bridge_dst_vids(tail(dsts), vmap, (acc if (vid is None) else cons(vid, acc)))

# Build uses preserving raw argument positions!
# For calls: handles closure arg0 (`clo-reg`) + separate GPR vs FP arg register indices.
def xa_air_ra_bridge_build_uses_raw(raw_args, raw_idx, vmap, vrep_m, opstr, target, call_p, clo_call_p, x64_p, gidx, fidx, acc):
    if (raw_args is None):
        return reverse(acc)
    else:
        a = head(raw_args)
        if (not al_eq(xa_air_v_op_tag(a), sym("var"))):
            return xa_air_ra_bridge_build_uses_raw(tail(raw_args), al_wrap((raw_idx + 1)), vmap, vrep_m, opstr, target, call_p, clo_call_p, x64_p, gidx, fidx, acc)
        else:
            vid = xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(a))
            if (vid is None):
                return xa_air_ra_bridge_build_uses_raw(tail(raw_args), al_wrap((raw_idx + 1)), vmap, vrep_m, opstr, target, call_p, clo_call_p, x64_p, gidx, fidx, acc)
            else:
                rep0 = xa_air_ra_vrep_get(vrep_m, vid)
                rep = ("val" if (rep0 is None) else rep0)
                rk = xa_air_ra_rep_kind(rep)
                targs = xa_air_ra_tgt_args(target)
                tfp = xa_air_ra_tgt_fp(target)
                clo_reg = ("r10" if al_truthy(x64_p) else "x9")
                sdiv_p = (
                    al_equal(opstr, "l.sdiv") or
                    (al_equal(opstr, "l.udiv") or (al_equal(opstr, "l.srem") or al_equal(opstr, "l.urem")))
                )
                mulh_p = (al_equal(opstr, "l.mulh") or al_equal(opstr, "l.umulh"))
                shift_p = (al_equal(opstr, "l.shl") or (al_equal(opstr, "l.shr") or al_equal(opstr, "l.sar")))
                con = ([sym("fixed"), clo_reg] if (al_truthy(clo_call_p) and al_num_eq(raw_idx, 0)) else ((([sym("fixed"), nth(fidx, tfp)] if ((fidx < 8) and (fidx < xa_list_len(tfp))) else sym("fp")) if al_eq(rk, sym("fp")) else (sym("fp") if al_eq(rk, sym("simd")) else ([sym("fixed"), nth(gidx, targs)] if (gidx < xa_list_len(targs)) else sym("any")))) if al_truthy(call_p) else ([sym("fixed"), "rax"] if (al_truthy(x64_p) and (al_truthy(sdiv_p) or al_truthy(mulh_p)) and al_num_eq(raw_idx, 0)) else (sym("scratch") if (al_truthy(x64_p) and al_truthy(sdiv_p) and al_num_eq(raw_idx, 1)) else ([sym("fixed"), "rcx"] if (al_truthy(x64_p) and al_truthy(shift_p) and al_num_eq(raw_idx, 1)) else (sym("fp") if (al_eq(rk, sym("fp")) or al_eq(rk, sym("simd"))) else sym("any")))))))
                gidx1 = (
                    al_wrap((gidx + 1))
                    if (al_truthy(call_p) and
                        (not (al_truthy(clo_call_p) and al_num_eq(raw_idx, 0))) and
                        (not al_eq(rk, sym("fp"))) and
                        (not al_eq(rk, sym("simd"))))
                    else gidx
                )
                fidx1 = (al_wrap((fidx + 1)) if (al_truthy(call_p) and al_eq(rk, sym("fp"))) else fidx)
                return xa_air_ra_bridge_build_uses_raw(tail(raw_args), al_wrap((raw_idx + 1)), vmap, vrep_m, opstr, target, call_p, clo_call_p, x64_p, gidx1, fidx1, cons(xa_air_ra_mk_use(vid, con), acc))

# Build defs separating GPR vs FP return regs and checking raw arg0 for tied0
def xa_air_ra_bridge_build_defs(dvids, idx, vrep_m, opstr, target, call_p, ret_p, tied0_ok, x64_p, gidx, fidx, acc):
    if (dvids is None):
        return reverse(acc)
    else:
        vid = head(dvids)
        rep0 = xa_air_ra_vrep_get(vrep_m, vid)
        rep = ("val" if (rep0 is None) else rep0)
        rk = xa_air_ra_rep_kind(rep)
        trets = xa_air_ra_tgt_rets(target)
        tfp = xa_air_ra_tgt_fp(target)
        sdiv_p = (al_equal(opstr, "l.sdiv") or al_equal(opstr, "l.udiv"))
        srem_p = (al_equal(opstr, "l.srem") or al_equal(opstr, "l.urem"))
        mulh_p = (al_equal(opstr, "l.mulh") or al_equal(opstr, "l.umulh"))
        con = ([sym("fixed"), "rax"] if (al_num_eq(idx, 0) and al_truthy(x64_p) and al_truthy(sdiv_p)) else ([sym("fixed"), "rdx"] if (al_num_eq(idx, 0) and al_truthy(x64_p) and (al_truthy(srem_p) or al_truthy(mulh_p))) else ([sym("tied"), 0] if (al_num_eq(idx, 0) and al_truthy(tied0_ok)) else ((([sym("fixed"), nth(fidx, tfp)] if ((fidx < 8) and (fidx < xa_list_len(tfp))) else sym("fp")) if al_eq(rk, sym("fp")) else (sym("fp") if al_eq(rk, sym("simd")) else ([sym("fixed"), nth(gidx, trets)] if (gidx < xa_list_len(trets)) else sym("any")))) if (al_truthy(call_p) or al_truthy(ret_p)) else (sym("fp") if (al_eq(rk, sym("fp")) or al_eq(rk, sym("simd"))) else sym("any"))))))
        gidx1 = (
            al_wrap((gidx + 1))
            if ((al_truthy(call_p) or al_truthy(ret_p)) and
                (not al_eq(rk, sym("fp"))) and
                (not al_eq(rk, sym("simd"))))
            else gidx
        )
        fidx1 = (
            al_wrap((fidx + 1))
            if ((al_truthy(call_p) or al_truthy(ret_p)) and al_eq(rk, sym("fp")))
            else fidx
        )
        return xa_air_ra_bridge_build_defs(tail(dvids), al_wrap((idx + 1)), vrep_m, opstr, target, call_p, ret_p, tied0_ok, x64_p, gidx1, fidx1, cons(xa_air_ra_mk_def(vid, con), acc))

# Checks whether raw argument 0 is a variable operand so x86-64 two-address ops can legally tie def0 to use0.
def xa_air_ra_bridge_raw_arg0_var_p(raw_args):
    return (pairp(raw_args) and al_eq(xa_air_v_op_tag(head(raw_args)), sym("var")))

# Lowers one AIR instruction into a MIR instruction with ABI constraints, clobber sets, and effect flags.
def xa_air_ra_bridge_inst(ins, vmap, vrep_m, target):
    op = xa_air_inst_op(ins)
    opstr = str(op)
    x64_p = al_equal(xa_air_ra_tgt_name(target), "x86-64")
    raw_args = xa_air_inst_args(ins)
    def_vids = xa_air_ra_bridge_dst_vids(xa_air_inst_dsts(ins), vmap, None)
    attrs = xa_air_inst_attrs(ins)
    in_nurs_p = (
        (
            (
                (al_bool(al_num_eq(xa_list_len(raw_args), 2)) and al_bool(al_num_eq(xa_list_len(def_vids), 1)))
                if al_truthy((
                    lambda cn:
                        (al_equal(cn, "rt_w1d_in_nursery") or al_equal(cn, "rt_w1d_vec_writable"))
                )(xa_air_v_callee_name(raw_args)))
                else None
            )
            if al_equal(opstr, "call.rt")
            else None
        )
        if al_truthy(x64_p)
        else None
    )
    call_p = (xa_air_v_any_call_op_p(opstr) if (not al_truthy(in_nurs_p)) else None)
    ext_call_p = al_equal(opstr, "call.ext")
    ext_raw_p = al_equal(opstr, "call.ext.raw")
    clo_call_p = (al_equal(opstr, "call.clo") or al_equal(opstr, "h.mv.call"))
    ng_attr = xa_air_v_get_attr(attrs, "nogc")
    aeres = xa_air_v_attr_eff_mask(attrs, 0, None)
    nogc_call_p = (
        ext_raw_p
        if al_truthy(ext_raw_p)
        else (
            al_equal(opstr, "call.rt") and
            (
                al_bool((not (ng_attr is None))) and
                (
                    al_bool((not (tail(ng_attr) is None))) and
                    (
                        al_bool(al_num_eq((tail(aeres) & 28), 0)) and
                        al_bool((xa_air_v_has_attr_p(attrs, "safepoint") is None))
                    )
                )
            )
        )
    )
    arena_enter_p = al_equal(opstr, "h.arena.enter")
    arena_exit_p = al_equal(opstr, "h.arena.exit")
    catch_enter_p = al_equal(opstr, "h.catch.enter")
    catch_exit_p = al_equal(opstr, "h.catch.exit")
    safepoint_p = al_or(
        (al_bool((not al_truthy(nogc_call_p))) if al_truthy(call_p) else None),
        lambda: (
            arena_exit_p
            if al_truthy(arena_exit_p)
            else (
                catch_enter_p
                if al_truthy(catch_enter_p)
                else (catch_exit_p if al_truthy(catch_exit_p) else xa_air_ra_bridge_is_h_gc_op_p(opstr))
            )
        )
    )
    flag_def_p = xa_air_ra_bridge_is_flag_def_op_p(opstr)
    flag_use_p = al_equal(opstr, "l.select")
    f0 = (1 if al_truthy(safepoint_p) else 0)
    f1 = ((f0 | 2) if al_truthy(call_p) else f0)
    f2 = ((f1 | 4) if al_truthy(flag_def_p) else f1)
    f3 = ((f2 | 8) if al_truthy(flag_use_p) else f2)
    f4 = ((f3 | 16) if al_truthy(arena_enter_p) else f3)
    f5 = ((f4 | 32) if al_truthy(arena_exit_p) else f4)
    f6 = ((f5 | 64) if al_truthy(catch_enter_p) else f5)
    flags = ((f6 | 128) if al_truthy(catch_exit_p) else f6)
    sdiv_p = (
        al_equal(opstr, "l.sdiv") or
        (al_equal(opstr, "l.udiv") or (al_equal(opstr, "l.srem") or al_equal(opstr, "l.urem")))
    )
    mul_clob_p = (
        al_equal(opstr, "l.mulh") or
        (
            al_equal(opstr, "l.umulh") or
            (al_equal(opstr, "l.mul.ovf") or (al_equal(opstr, "h.fx.div") or al_equal(opstr, "h.fx.mod")))
        )
    )
    sys_p = al_equal(opstr, "l.sys")
    isa_p = al_equal(opstr, "l.isa")
    isa_kind = (
        (
            lambda ka:
                (tail(ka) if ((not (ka is None)) and stringp(tail(ka))) else "")
        )(xa_air_v_get_attr(xa_air_inst_attrs(ins), "isa"))
        if al_truthy(isa_p)
        else ""
    )
    clobbers = (append(xa_air_ra_tgt_all_caller(target), xa_air_ra_tgt_root(target)) if al_truthy(ext_call_p) else (xa_air_ra_tgt_all_caller(target) if (al_truthy(call_p) or
        al_truthy(arena_exit_p) or
        al_truthy(safepoint_p) or
        al_truthy(arena_enter_p)) else (["r10", "flags"] if al_truthy(in_nurs_p) else (["rax", "rcx", "rdx", "flags"] if (al_truthy(x64_p) and al_truthy(isa_p)) else (cons("flags", xa_air_ra_tgt_all_caller(target)) if (al_truthy(isa_p) and (al_equal(isa_kind, "a64-hvc0") or al_equal(isa_kind, "a64-smc0"))) else (cons("flags", xa_air_ra_tgt_scratch(target)) if (al_truthy(isa_p) and (al_equal(isa_kind, "a64-rndr") or al_equal(isa_kind, "a64-rndrrs"))) else (xa_air_ra_tgt_scratch(target) if al_truthy(isa_p) else (["rax", "rcx", "r11"] if (al_truthy(x64_p) and al_truthy(sys_p)) else (xa_air_ra_tgt_scratch(target) if al_truthy(sys_p) else (["rax", "rdx"] if (al_truthy(x64_p) and (al_truthy(sdiv_p) or al_truthy(mul_clob_p))) else None))))))))))
    uses = xa_air_ra_bridge_build_uses_raw(raw_args, 0, vmap, vrep_m, opstr, target, call_p, clo_call_p, x64_p, 0, 0, None)
    tied0_ok = (
        (
            (
                (pairp(uses) and pairp(def_vids))
                if al_truthy(xa_air_ra_bridge_raw_arg0_var_p(raw_args))
                else None
            )
            if al_truthy(xa_air_ra_bridge_is_x64_2addr_p(opstr))
            else None
        )
        if al_truthy(x64_p)
        else None
    )
    defs = xa_air_ra_bridge_build_defs(def_vids, 0, vrep_m, opstr, target, call_p, None, tied0_ok, x64_p, 0, 0, None)
    mop = (
        "l.fix.word.t0"
        if (al_equal(opstr, "l.fix.word") and
            al_truthy((
                lambda ta:
                    (al_bool((not (ta is None))) and al_bool((not (tail(ta) is None))))
            )(xa_air_v_get_attr(xa_air_inst_attrs(ins), "tag0"))))
        else opstr
    )
    return xa_air_ra_mk_minst(mop, uses, defs, clobbers, flags)

# Lowers all body instructions of an AIR block into an ordered list of MIR instructions.
def xa_air_ra_bridge_insts_loop(insts, i, n, vmap, vrep_m, target, acc):
    if (i >= n):
        return reverse(acc)
    else:
        return xa_air_ra_bridge_insts_loop(insts, al_wrap((i + 1)), n, vmap, vrep_m, target, cons(xa_air_ra_bridge_inst(xa_air_v_inst_at(insts, i), vmap, vrep_m, target), acc))

# Zips successor block parameter vregs with branch variable arguments to form `(dst . src)` edge-copy pairs.
def xa_air_ra_bridge_edge_pairs(params, args, vmap, acc):
    if ((params is None) or (args is None)):
        return reverse(acc)
    else:
        pvid = head(params)
        aop = head(args)
        if al_eq(xa_air_v_op_tag(aop), sym("var")):
            vid = xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(aop))
            if (vid is None):
                return xa_air_ra_bridge_edge_pairs(tail(params), tail(args), vmap, acc)
            else:
                return xa_air_ra_bridge_edge_pairs(tail(params), tail(args), vmap, cons(cons(pvid, vid), acc))
        else:
            return xa_air_ra_bridge_edge_pairs(tail(params), tail(args), vmap, acc)

# Extracts successor block IDs and edge-copy lists from branch/switch target operands.
def xa_air_ra_bridge_blk_refs_loop(xs, bmap, bpvids, vmap, succs_acc, ec_acc):
    if (xs is None):
        return cons(reverse(succs_acc), reverse(ec_acc))
    else:
        it = head(xs)
        bref = (xa_air_v_op_arg2(it) if al_eq(xa_air_v_op_tag(it), sym("sw-arm")) else it)
        if al_eq(xa_air_v_op_tag(bref), sym("blk-ref")):
            bname = xa_air_v_op_arg1(bref)
            bargs = xa_air_v_op_arg2(bref)
            sbid = bmap.get(bname)
            if (sbid is None):
                return xa_air_ra_bridge_blk_refs_loop(tail(xs), bmap, bpvids, vmap, succs_acc, ec_acc)
            else:
                sparams = (al_vec_ref(bpvids, sbid) if (vecp(bpvids) and (sbid < al_len(bpvids))) else None)
                pairs = xa_air_ra_bridge_edge_pairs(sparams, bargs, vmap, None)
                return xa_air_ra_bridge_blk_refs_loop(tail(xs), bmap, bpvids, vmap, cons(sbid, succs_acc), (ec_acc if (pairs is None) else cons([sbid, pairs], ec_acc)))
        else:
            return xa_air_ra_bridge_blk_refs_loop(tail(xs), bmap, bpvids, vmap, succs_acc, ec_acc)

# Scans block body instructions for `h.case` dispatch ops to collect their target successors and edge copies.
def xa_air_ra_bridge_hcase_refs_insts(insts, i, n, bmap, bpvids, vmap, succs_acc, ec_acc):
    if (i >= n):
        return cons(succs_acc, ec_acc)
    else:
        ins = xa_air_v_inst_at(insts, i)
        opstr = str(xa_air_inst_op(ins))
        if al_equal(opstr, "h.case"):
            refs = xa_air_ra_bridge_blk_refs_loop(xa_air_inst_args(ins), bmap, bpvids, vmap, None, None)
            return xa_air_ra_bridge_hcase_refs_insts(insts, al_wrap((i + 1)), n, bmap, bpvids, vmap, xa_append_fast(succs_acc, head(refs)), xa_append_fast(ec_acc, tail(refs)))
        else:
            return xa_air_ra_bridge_hcase_refs_insts(insts, al_wrap((i + 1)), n, bmap, bpvids, vmap, succs_acc, ec_acc)

# Compute catch handler targets & active catch stack per block on air-fn
# Simulates `h.catch.enter`/`h.catch.exit` stack updates across a block and records abnormal edges to active handlers.
def xa_air_ra_bridge_catch_step_insts(insts, i, n, bmap, cstk, abn_acc, htargets_acc, pushed_full):
    if (i >= n):
        return [cstk, abn_acc, htargets_acc]
    else:
        ins = xa_air_v_inst_at(insts, i)
        opstr = str(xa_air_inst_op(ins))
        if al_equal(opstr, "h.catch.enter"):
            refs = xa_air_ra_bridge_blk_refs_loop(xa_air_inst_args(ins), bmap, [], {}, None, None)
            hid = (head(head(refs)) if pairp(head(refs)) else None)
            if (hid is None):
                return xa_air_ra_bridge_catch_step_insts(insts, al_wrap((i + 1)), n, bmap, cstk, abn_acc, htargets_acc, pushed_full)
            else:
                return xa_air_ra_bridge_catch_step_insts(insts, al_wrap((i + 1)), n, bmap, cons(hid, cstk), cons(hid, abn_acc), cons([hid, cstk], htargets_acc), None)
        elif al_equal(opstr, "h.catch.exit"):
            return xa_air_ra_bridge_catch_step_insts(insts, al_wrap((i + 1)), n, bmap, (tail(cstk) if pairp(cstk) else None), abn_acc, htargets_acc, None)
        else:
            throw_p = al_or(
                xa_air_v_any_call_op_p(opstr),
                lambda: al_or(
                    xa_air_ra_bridge_is_h_gc_op_p(opstr),
                    lambda: (al_equal(opstr, "h.arena.enter") or al_equal(opstr, "h.arena.exit"))
                )
            )
            if (al_truthy(throw_p) and pairp(cstk)):
                if al_truthy(pushed_full):
                    return xa_air_ra_bridge_catch_step_insts(insts, al_wrap((i + 1)), n, bmap, cstk, abn_acc, htargets_acc, True)
                else:
                    return xa_air_ra_bridge_catch_step_insts(insts, al_wrap((i + 1)), n, bmap, cstk, xa_append_fast(cstk, abn_acc), htargets_acc, True)
            else:
                return xa_air_ra_bridge_catch_step_insts(insts, al_wrap((i + 1)), n, bmap, cstk, abn_acc, htargets_acc, pushed_full)

# Collects normal CFG successors of an AIR block for forward catch-stack propagation.
def xa_air_ra_bridge_catch_succs(blocks, blk, bmap):
    insts = xa_air_blk_insts(blk)
    term = xa_air_blk_term(blk)
    hr = xa_air_ra_bridge_hcase_refs_insts(insts, 0, xa_air_v_ninsts(insts), bmap, [], {}, None, None)
    tr = (
        cons(None, None)
        if (term is None)
        else xa_air_ra_bridge_blk_refs_loop(xa_air_term_args(term), bmap, [], {}, None, None)
    )
    return xa_air_ra_iset_from_list(xa_append_fast(head(hr), head(tr)))

# Seeds unvisited successor blocks onto the catch-stack BFS worklist with the outgoing catch stack.
def xa_air_ra_bridge_catch_wl_push(targets, cstk, cstk_in, q, vis):
    if (targets is None):
        return [cstk_in, q, vis]
    else:
        tb = head(targets)
        if (not (tb in vis)):
            return xa_air_ra_bridge_catch_wl_push(tail(targets), cstk, map_put(cstk_in, tb, cstk), xa_air_ra_q_push(tb, q), map_put(vis, tb, True))
        else:
            return xa_air_ra_bridge_catch_wl_push(tail(targets), cstk, cstk_in, q, vis)

# Enqueues newly discovered catch handler blocks with the enclosing catch stack active before `h.catch.enter`.
def xa_air_ra_bridge_catch_prop_handlers(htargets, cstk_in, q, vis):
    if (htargets is None):
        return [cstk_in, q, vis]
    else:
        h = head(htargets)
        res = xa_air_ra_bridge_catch_wl_push([nth(0, h)], nth(1, h), cstk_in, q, vis)
        return xa_air_ra_bridge_catch_prop_handlers(tail(htargets), nth(0, res), nth(1, res), nth(2, res))

# Runs forward BFS over the AIR CFG to compute abnormal control-flow edges from throwing blocks to active handlers.
def xa_air_ra_bridge_catch_wl(q, vis, blocks, bmap, cstk_in, abn_edges_m):
    if al_truthy(xa_air_ra_q_empty_p(q)):
        return abn_edges_m
    else:
        pop = xa_air_ra_q_pop(q)
        bid = head(pop)
        q1 = tail(pop)
        blk = xa_air_v_blk_at(blocks, bid)
        insts = xa_air_blk_insts(blk)
        term = xa_air_blk_term(blk)
        tm_op = ("" if (term is None) else str(xa_air_term_op(term)))
        stk0 = cstk_in.get(bid)
        sr = xa_air_ra_bridge_catch_step_insts(insts, 0, xa_air_v_ninsts(insts), bmap, stk0, None, None, None)
        stk1 = nth(0, sr)
        abn0 = nth(1, sr)
        htargets = nth(2, sr)
        abn2 = (
            xa_append_fast(stk1, abn0)
            if (pairp(stk1) and (al_equal(tm_op, "h.catch-ret") or al_equal(tm_op, "trap")))
            else abn0
        )
        abn_m1 = (abn_edges_m if (abn2 is None) else map_put(abn_edges_m, bid, xa_air_ra_iset_from_list(abn2)))
        succs = xa_air_ra_bridge_catch_succs(blocks, blk, bmap)
        pr1 = xa_air_ra_bridge_catch_wl_push(succs, stk1, cstk_in, q1, vis)
        pr2 = xa_air_ra_bridge_catch_prop_handlers(htargets, nth(0, pr1), nth(1, pr1), nth(2, pr1))
        return xa_air_ra_bridge_catch_wl(nth(1, pr2), nth(2, pr2), blocks, bmap, nth(0, pr2), abn_m1)

# Scans AIR block body instructions for `h.catch.enter` sites and returns `(inst-idx . handler-bid)` pairs in order.
def xa_air_ra_bridge_catch_enters_insts(insts, i, n, bmap, acc):
    if (i >= n):
        return reverse(acc)
    else:
        ins = xa_air_v_inst_at(insts, i)
        op = xa_air_inst_op(ins)
        if (al_eq(op, sym("h.catch.enter")) or al_equal(op, "h.catch.enter")):
            refs = xa_air_ra_bridge_blk_refs_loop(xa_air_inst_args(ins), bmap, [], {}, None, None)
            hid = (head(head(refs)) if pairp(head(refs)) else None)
            return xa_air_ra_bridge_catch_enters_insts(insts, al_wrap((i + 1)), n, bmap, (acc if (hid is None) else cons(cons(i, hid), acc)))
        else:
            return xa_air_ra_bridge_catch_enters_insts(insts, al_wrap((i + 1)), n, bmap, acc)

# Returns true if any MIR instruction in a list has at least one bit set from the given flags mask.
def xa_air_ra_bridge_any_flag_p(minsts, mask):
    if (minsts is None):
        return None
    elif (not al_num_eq((head(minsts)[4] & mask), 0)):
        return True
    else:
        return xa_air_ra_bridge_any_flag_p(tail(minsts), mask)

# Lowers every AIR block (body, terminator, normal/abnormal successors, edge copies) and tracks function-wide safepoint/catch flags.
def xa_air_ra_bridge_blocks_loop(blocks, i, n, bmap, bpvids, vmap, vrep_m, abn_edges_m, target, blk_acc, sp_p, catch_p):
    if (i >= n):
        return [xa_air_list_to_vec(reverse(blk_acc)), sp_p, catch_p]
    else:
        blk = xa_air_v_blk_at(blocks, i)
        bname = xa_air_blk_name(blk)
        battrs = xa_air_blk_attrs(blk)
        cold_p = al_or(xa_air_v_has_attr_p(battrs, "cold"), lambda: xa_air_v_has_attr_p(battrs, "pwf-cold"))
        handler_p = xa_air_v_has_attr_p(battrs, "handler")
        params = al_vec_ref(bpvids, i)
        insts = xa_air_blk_insts(blk)
        minsts_body = xa_air_ra_bridge_insts_loop(insts, 0, xa_air_v_ninsts(insts), vmap, vrep_m, target, None)
        tm = xa_air_blk_term(blk)
        tm_op = str(xa_air_term_op(tm))
        tm_args = xa_air_term_args(tm)
        tcall_p = xa_air_v_tailcall_op_p(tm_op)
        clo_tcall_p = al_equal(tm_op, "tailcall.clo")
        ret_p = al_equal(tm_op, "ret")
        br_p = al_equal(tm_op, "br")
        cret_p = al_equal(tm_op, "h.catch-ret")
        user_trap_p = (
            al_equal(tm_op, "trap") and
            (pairp(tm_args) and al_equal(xa_air_v_op_arg1(head(tm_args)), "user"))
        )
        x64_p = al_equal(xa_air_ra_tgt_name(target), "x86-64")
        tm_uses = xa_air_ra_bridge_build_uses_raw(tm_args, 0, vmap, vrep_m, tm_op, target, (ret_p if al_truthy(ret_p) else tcall_p), clo_tcall_p, x64_p, 0, 0, None)
        tm_flags = ((8 if al_truthy(br_p) else 0) | (1 if (al_truthy(cret_p) or al_truthy(user_trap_p)) else 0))
        tm_minst = xa_air_ra_mk_minst(tm_op, tm_uses, None, None, tm_flags)
        minsts = xa_append_fast(minsts_body, [tm_minst])
        hcase_refs = xa_air_ra_bridge_hcase_refs_insts(insts, 0, xa_air_v_ninsts(insts), bmap, bpvids, vmap, None, None)
        trefs = xa_air_ra_bridge_blk_refs_loop(tm_args, bmap, bpvids, vmap, None, None)
        abn_succs = abn_edges_m.get(i)
        norm_succs = xa_air_ra_iset_from_list(xa_append_fast(head(hcase_refs), head(trefs)))
        succs = (norm_succs if (abn_succs is None) else xa_air_ra_iset_union(abn_succs, norm_succs))
        ecs = xa_append_fast(tail(hcase_refs), tail(trefs))
        has_ce = xa_air_ra_bridge_any_flag_p(minsts_body, 64)
        ce_targets = (
            xa_air_ra_bridge_catch_enters_insts(insts, 0, xa_air_v_ninsts(insts), bmap, None)
            if al_truthy(has_ce)
            else None
        )
        blk_catch = (
            handler_p
            if al_truthy(handler_p)
            else (
                has_ce
                if al_truthy(has_ce)
                else al_or(xa_air_ra_bridge_any_flag_p(minsts, 128), lambda: cret_p)
            )
        )
        blk_sp = (blk_catch if al_truthy(blk_catch) else xa_air_ra_bridge_any_flag_p(minsts, 1))
        mblk = (
            xa_air_ra_mk_mblk_hc(i, bname, cold_p, handler_p, params, minsts, succs, ecs, ce_targets)
            if (abn_succs is None)
            else xa_air_ra_mk_mblk_hca(i, bname, cold_p, handler_p, params, minsts, succs, ecs, ce_targets, norm_succs)
        )
        return xa_air_ra_bridge_blocks_loop(blocks, al_wrap((i + 1)), n, bmap, bpvids, vmap, vrep_m, abn_edges_m, target, cons(mblk, blk_acc), (sp_p if al_truthy(sp_p) else blk_sp), (catch_p if al_truthy(catch_p) else blk_catch))

# Fast pre-check detecting whether any AIR block has the `handler` attribute so non-catching functions skip catch BFS.
def xa_air_ra_blocks_have_handler_p(blocks, i, n):
    if (i >= n):
        return None
    elif al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(xa_air_v_blk_at(blocks, i)), "handler")):
        return True
    else:
        return xa_air_ra_blocks_have_handler_p(blocks, al_wrap((i + 1)), n)

# Top-level AIR-to-MIR bridge producing a complete `ra-mfn` ready for RPO, liveness, and register allocation.
def xa_air_ra_from_air_fn(air_fn, target):
    blocks = xa_air_fn_blocks(air_fn)
    nblks = xa_air_v_nblks(blocks)
    valtbl = xa_air_fn_valtbl(air_fn)
    vars = xa_air_v_ordered_vars(air_fn)
    vr = xa_air_ra_bridge_vregs_loop(vars, valtbl, 0, {}, {}, None)
    vmap = nth(0, vr)
    vrep_m = nth(1, vr)
    vregs = nth(2, vr)
    bmap = xa_air_ra_bridge_blk_map_loop(blocks, 0, nblks, {})
    bpvids = xa_air_ra_bridge_blk_param_vids_loop(blocks, 0, nblks, vmap, None)
    abn_edges_m = (
        {}
        if (al_num_eq(nblks, 0) or (not al_truthy(xa_air_ra_blocks_have_handler_p(blocks, 0, nblks))))
        else xa_air_ra_bridge_catch_wl(xa_air_ra_q_push(0, cons(None, None)), map_put({}, 0, True), blocks, bmap, map_put({}, 0, None), {})
    )
    bres = xa_air_ra_bridge_blocks_loop(blocks, 0, nblks, bmap, bpvids, vmap, vrep_m, abn_edges_m, target, None, None, None)
    return xa_air_ra_mk_mfn(xa_air_fn_name(air_fn), vregs, nth(0, bres), nth(1, bres), nth(2, bres), xa_air_fn_attrs(air_fn))

# Returns true if `needle` occurs anywhere inside `hay` (non-allocating native substring search).
def xa_air_ra_str_has_p(hay, needle):
    return al_bool((string_find(hay, needle, 0) >= 0))

# True when all bytes of `s` from index `i` to `n` are ASCII digits `0..9`.
def xa_air_ra_all_digits_p(s, i, n):
    if (i >= n):
        return True
    else:
        c = al_at(s, i)
        if ((c >= 48) and (c <= 57)):
            return xa_air_ra_all_digits_p(s, al_wrap((i + 1)), n)
        else:
            return None

# Fast negative filter for compiler-generated `<2..3 lowercase letters>_<digits>` block names (such as `lb_0`,
# `cth_1`, `cel_2`, `thn_0`, `els_1`, `ifj_3`, `and_2`, `or_3`, `entry`) that cannot contain slow/err/trap/oob/fail.
def xa_air_ra_cold_name_p(nm):
    n = al_len(nm)
    if (n < 3):
        return None
    elif (al_num_eq(n, 5) and al_equal(nm, "entry")):
        return None
    elif ((n >= 4) and al_num_eq(al_at(nm, 2), 95) and al_truthy(xa_air_ra_all_digits_p(nm, 3, n))):
        return None
    elif ((n >= 5) and
        al_num_eq(al_at(nm, 3), 95) and
        al_truthy(xa_air_ra_all_digits_p(nm, 4, n)) and
        al_truthy((
            lambda c0:
                (
                    al_bool((not al_num_eq(c0, 101))) and
                    (
                        al_bool((not al_num_eq(c0, 69))) and
                        (al_bool((not al_num_eq(c0, 111))) and al_bool((not al_num_eq(c0, 79))))
                    )
                )
        )(al_at(nm, 0)))):
        return None
    else:
        low = string_downcase(nm)
        return al_or(
            xa_air_ra_str_has_p(low, "slow"),
            lambda: al_or(
                xa_air_ra_str_has_p(low, "err"),
                lambda: al_or(
                    xa_air_ra_str_has_p(low, "trap"),
                    lambda: al_or(xa_air_ra_str_has_p(low, "oob"), lambda: xa_air_ra_str_has_p(low, "fail"))
                )
            )
        )

# Heuristically identifies cold blocks (cold/handler attr, trap/tailcall terminator, or slow/err/oob label) to defer in layout.
def xa_air_ra_rpo_cold_blk_p(blk):
    return al_or(
        blk[2],
        lambda: al_or(
            blk[7],
            lambda: (
                lambda minsts:
                    (
                        lambda nm:
                            (
                                lambda tm_op:
                                    al_or(
                                        xa_air_v_tailcall_op_p(tm_op),
                                        lambda: (
                                            True
                                            if al_equal(tm_op, "trap")
                                            else (lambda bn: xa_air_ra_cold_name_p((bn if stringp(bn) else str(bn))))(blk[1])
                                        )
                                    )
                            )(((al_vec_ref(minsts, al_wrap((nm - 1))))[0] if (nm > 0) else ""))
                    )(al_len(minsts))
            )(blk[4])
        )
    )

# Evaluates `xa-air-ra-rpo-cold-blk-p` once per block into a vector so successor ordering never re-derives it per edge.
def xa_air_ra_rpo_cold_vec_loop(blks, i, n, acc):
    if (i >= n):
        return xa_air_list_to_vec(reverse(acc))
    else:
        return xa_air_ra_rpo_cold_vec_loop(blks, al_wrap((i + 1)), n, cons(xa_air_ra_rpo_cold_blk_p(al_vec_ref(blks, i)), acc))

# Orders DFS successors with cold blocks pushed first so reverse postorder places hot paths before cold paths
# (`cold-v` holds the precomputed per-block cold predicate).
def xa_air_ra_rpo_split_succs(succs, cold_v, hot_acc, cold_acc):
    if (succs is None):
        return xa_append_fast(reverse(cold_acc), reverse(hot_acc))
    else:
        s = head(succs)
        cold_p = ((al_vec_ref(cold_v, s) if (s < al_len(cold_v)) else None) if (s >= 0) else None)
        if al_truthy(cold_p):
            return xa_air_ra_rpo_split_succs(tail(succs), cold_v, hot_acc, cons(s, cold_acc))
        else:
            return xa_air_ra_rpo_split_succs(tail(succs), cold_v, cons(s, hot_acc), cold_acc)

# Block-id sets for the DFS walks: a fixnum bitmask when the function has at most 60 blocks, else a persistent
# i64-vec of 32-bit words (an update copies only nblks/32 words, no map node).
def xa_air_ra_bset_new(nblks):
    if (nblks <= 60):
        return 0
    else:
        return ([0] * (al_wrap(((nblks >> 5) + 1))))

# True when block `b` is in block set `bs`.
def xa_air_ra_bset_has(bs, b):
    if numberp(bs):
        return al_bool((not al_num_eq((bs & al_wrap((1 << (b & 63)))), 0)))
    else:
        return al_bool((not al_num_eq((al_vec_ref(bs, (b >> 5)) & al_wrap((1 << ((b & 31) & 63)))), 0)))

# Block set `bs` with `b` added.
def xa_air_ra_bset_add(bs, b):
    if numberp(bs):
        return (bs | al_wrap((1 << (b & 63))))
    else:
        w = (b >> 5)
        return i64_vec_set(bs, w, (al_vec_ref(bs, w) | al_wrap((1 << ((b & 31) & 63)))))

# Block set `bs` with `b` removed.
def xa_air_ra_bset_del(bs, b):
    if numberp(bs):
        return xa_air_ra_bm_andnot(bs, al_wrap((1 << (b & 63))))
    else:
        w = (b >> 5)
        return i64_vec_set(bs, w, xa_air_ra_bm_andnot(al_vec_ref(bs, w), al_wrap((1 << ((b & 31) & 63)))))

# Returns the DFS stack depth (frames at/below `hd`, higher = deeper inner loop) of loop header `hd`, or 0 if absent.
# Higher depth identifies an inner loop header so inner-loop bodies stay contiguous in RPO layout.
# local
def xa_air_ra_rpo_hd_depth(frames, hd):
    if (frames is None):
        return 0
    elif al_num_eq(head(head(frames)), hd):
        return xa_list_len(frames)
    else:
        return xa_air_ra_rpo_hd_depth(tail(frames), hd)

# Finds loop headers and in-loop path edges by an explicit-stack DFS from entry, recording each edge's innermost
# enclosing header depth in `heads` (`parent -> ((child . depth) ...)`).
def xa_air_ra_rpo_heads_loop(stk, blks, nblks, vis, onstk, heads):
    if (stk is None):
        return heads
    else:
        top = head(stk)
        rem_stk = tail(stk)
        bid = head(top)
        rem_succs = tail(top)
        if (rem_succs is None):
            return xa_air_ra_rpo_heads_loop(rem_stk, blks, nblks, vis, xa_air_ra_bset_del(onstk, bid), heads)
        else:
            s = head(rem_succs)
            nstk = cons(cons(bid, tail(rem_succs)), rem_stk)
            if ((s < 0) or (s >= nblks)):
                return xa_air_ra_rpo_heads_loop(nstk, blks, nblks, vis, onstk, heads)
            elif al_truthy(xa_air_ra_bset_has(onstk, s)):
                d = xa_air_ra_rpo_hd_depth(nstk, s)
                nh = xa_air_ra_rpo_mark_path(nstk, s, d, heads)
                return xa_air_ra_rpo_heads_loop(nstk, blks, nblks, vis, onstk, nh)
            elif al_truthy(xa_air_ra_bset_has(vis, s)):
                return xa_air_ra_rpo_heads_loop(nstk, blks, nblks, vis, onstk, heads)
            else:
                return xa_air_ra_rpo_heads_loop(cons(cons(s, (al_vec_ref(blks, s))[5]), nstk), blks, nblks, xa_air_ra_bset_add(vis, s), xa_air_ra_bset_add(onstk, s), heads)

# Recorded innermost loop depth for edge `(* -> s)` in alist `al`, or 0 when outside all loops.
# local
def xa_air_ra_rpo_edge_depth(s, al):
    if (al is None):
        return 0
    elif al_num_eq(head(head(al)), s):
        return tail(head(al))
    else:
        return xa_air_ra_rpo_edge_depth(s, tail(al))

# Splits successors into `(cold-list . hot-list)` preserving original order in each partition.
# local
def xa_air_ra_rpo_part_cold(succs, cold_v, cold_acc, hot_acc):
    if (succs is None):
        return cons(reverse(cold_acc), reverse(hot_acc))
    else:
        s = head(succs)
        if ((s >= 0) and (s < al_len(cold_v)) and al_truthy(al_vec_ref(cold_v, s))):
            return xa_air_ra_rpo_part_cold(tail(succs), cold_v, cons(s, cold_acc), hot_acc)
        else:
            return xa_air_ra_rpo_part_cold(tail(succs), cold_v, cold_acc, cons(s, hot_acc))

# DFS successor order of block `bid`: cold successors first, then hot ones ordered by ascending innermost loop depth
# so reverse postorder keeps inner loop bodies contiguous right after their header and before exit/outer-loop paths.
def xa_air_ra_rpo_order_succs(bid, blks, cold_v, heads, nblks):
    part = xa_air_ra_rpo_part_cold((al_vec_ref(blks, bid))[5], cold_v, None, None)
    cold = head(part)
    hot = tail(part)
    hot1 = (
        xa_air_ra_rpo_sort_hot(hot, heads.get(bid), None)
        if (pairp(hot) and pairp(tail(hot)) and (bid in heads))
        else hot
    )
    if (cold is None):
        return hot1
    else:
        return xa_append_fast(cold, hot1)

# Iterative explicit-stack DFS building reverse postorder over reachable CFG blocks.
def xa_air_ra_rpo_dfs_loop(stk, blks, cold_v, heads, nblks, vis, rpo):
    if (stk is None):
        return cons(vis, rpo)
    else:
        top = head(stk)
        rem_stk = tail(stk)
        bid = head(top)
        rem_succs = tail(top)
        if (rem_succs is None):
            return xa_air_ra_rpo_dfs_loop(rem_stk, blks, cold_v, heads, nblks, vis, cons(bid, rpo))
        else:
            s = head(rem_succs)
            nstk = cons(cons(bid, tail(rem_succs)), rem_stk)
            if ((s >= 0) and (s < nblks) and (not al_truthy(xa_air_ra_bset_has(vis, s)))):
                ssuccs = xa_air_ra_rpo_order_succs(s, blks, cold_v, heads, nblks)
                return xa_air_ra_rpo_dfs_loop(cons(cons(s, ssuccs), nstk), blks, cold_v, heads, nblks, xa_air_ra_bset_add(vis, s), rpo)
            else:
                return xa_air_ra_rpo_dfs_loop(nstk, blks, cold_v, heads, nblks, vis, rpo)

# Appends RPO traversals of any unreachable blocks after reachable blocks so every block gets a linear span.
def xa_air_ra_rpo_unreached_loop(i, nblks, blks, cold_v, heads, vis, acc):
    if (i >= nblks):
        return acc
    elif (not al_truthy(xa_air_ra_bset_has(vis, i))):
        ssuccs = xa_air_ra_rpo_order_succs(i, blks, cold_v, heads, nblks)
        res = xa_air_ra_rpo_dfs_loop([cons(i, ssuccs)], blks, cold_v, heads, nblks, xa_air_ra_bset_add(vis, i), None)
        return xa_air_ra_rpo_unreached_loop(al_wrap((i + 1)), nblks, blks, cold_v, heads, head(res), xa_append_fast(acc, tail(res)))
    else:
        return xa_air_ra_rpo_unreached_loop(al_wrap((i + 1)), nblks, blks, cold_v, heads, vis, acc)

# Computes the linear block order for interval numbering with entry block 0 first and cold/unreachable blocks last.
def xa_air_ra_rpo_order(mfn):
    blks = mfn[3]
    return xa_air_ra_rpo_order_cv(mfn, xa_air_ra_rpo_cold_vec_loop(blks, 0, al_len(blks), None))

# In-place block set of `nblks` (more than 60) blocks holding block 0.
# local
# !unique: -> !i64-vec
def xa_air_ra_bset_u0(nblks) -> list[int]:
    return i64_vec_set(([0] * (al_wrap(((nblks >> 5) + 1)))), 0, 1)

# xa-air-ra-rpo-heads-loop over in-place block sets (`vis`, `onstk`: unique bsets of more than 60 blocks).
# local
# !unique: vis: !i64-vec, onstk: !i64-vec
def xa_air_ra_rpo_heads_loop_u(stk, blks, nblks, vis: list[int], onstk: list[int], heads):
    if (stk is None):
        return heads
    else:
        top = head(stk)
        rem_stk = tail(stk)
        bid = head(top)
        rem_succs = tail(top)
        if (rem_succs is None):
            return xa_air_ra_rpo_heads_loop_u(rem_stk, blks, nblks, vis, i64_vec_set(
                onstk,
                (bid >> 5),
                xa_air_ra_bm_andnot(al_vec_ref(onstk, (bid >> 5)), al_wrap((1 << ((bid & 31) & 63))))
            ), heads)
        else:
            s = head(rem_succs)
            nstk = cons(cons(bid, tail(rem_succs)), rem_stk)
            if ((s < 0) or (s >= nblks)):
                return xa_air_ra_rpo_heads_loop_u(nstk, blks, nblks, vis, onstk, heads)
            elif (not al_num_eq((al_vec_ref(onstk, (s >> 5)) & al_wrap((1 << ((s & 31) & 63)))), 0)):
                d = xa_air_ra_rpo_hd_depth(nstk, s)
                nh = xa_air_ra_rpo_mark_path(nstk, s, d, heads)
                return xa_air_ra_rpo_heads_loop_u(nstk, blks, nblks, vis, onstk, nh)
            elif (not al_num_eq((al_vec_ref(vis, (s >> 5)) & al_wrap((1 << ((s & 31) & 63)))), 0)):
                return xa_air_ra_rpo_heads_loop_u(nstk, blks, nblks, vis, onstk, heads)
            else:
                return xa_air_ra_rpo_heads_loop_u(cons(cons(s, (al_vec_ref(blks, s))[5]), nstk), blks, nblks, i64_vec_set(vis, (s >> 5), (al_vec_ref(vis, (s >> 5)) | al_wrap((1 << ((s & 31) & 63))))), i64_vec_set(onstk, (s >> 5), (al_vec_ref(onstk, (s >> 5)) | al_wrap((1 << ((s & 31) & 63))))), heads)

# xa-air-ra-rpo-dfs-loop then xa-air-ra-rpo-unreached-loop over an in-place visited set `vis` (more than 60 blocks):
# a finished traversal `rpo` is appended to `acc`, then the next unvisited block from `i` on starts another; returns
# the whole order.
# local
# !unique: vis: !i64-vec
def xa_air_ra_rpo_dfs_all_u(stk, i, blks, cold_v, heads, nblks, vis: list[int], rpo, acc):
    if (stk is None):
        acc1 = (acc if (rpo is None) else xa_append_fast(acc, rpo))
        if (i >= nblks):
            return acc1
        elif al_num_eq((al_vec_ref(vis, (i >> 5)) & al_wrap((1 << ((i & 31) & 63)))), 0):
            return xa_air_ra_rpo_dfs_all_u([cons(i, xa_air_ra_rpo_order_succs(i, blks, cold_v, heads, nblks))], al_wrap((i + 1)), blks, cold_v, heads, nblks, i64_vec_set(vis, (i >> 5), (al_vec_ref(vis, (i >> 5)) | al_wrap((1 << ((i & 31) & 63))))), None, acc1)
        else:
            return xa_air_ra_rpo_dfs_all_u(None, al_wrap((i + 1)), blks, cold_v, heads, nblks, vis, None, acc1)
    else:
        top = head(stk)
        rem_stk = tail(stk)
        bid = head(top)
        rem_succs = tail(top)
        if (rem_succs is None):
            return xa_air_ra_rpo_dfs_all_u(rem_stk, i, blks, cold_v, heads, nblks, vis, cons(bid, rpo), acc)
        else:
            s = head(rem_succs)
            nstk = cons(cons(bid, tail(rem_succs)), rem_stk)
            if ((s >= 0) and
                (s < nblks) and
                al_num_eq((al_vec_ref(vis, (s >> 5)) & al_wrap((1 << ((s & 31) & 63)))), 0)):
                return xa_air_ra_rpo_dfs_all_u(cons(cons(s, xa_air_ra_rpo_order_succs(s, blks, cold_v, heads, nblks)), nstk), i, blks, cold_v, heads, nblks, i64_vec_set(vis, (s >> 5), (al_vec_ref(vis, (s >> 5)) | al_wrap((1 << ((s & 31) & 63))))), rpo, acc)
            else:
                return xa_air_ra_rpo_dfs_all_u(nstk, i, blks, cold_v, heads, nblks, vis, rpo, acc)

# xa-air-ra-rpo-order with the per-block cold predicates `cold-v` already computed (in-place visited and on-stack
# sets above 60 blocks).
def xa_air_ra_rpo_order_cv(mfn, cold_v):
    blks = mfn[3]
    nblks = al_len(blks)
    if al_num_eq(nblks, 0):
        return None
    elif (nblks > 60):
        heads = xa_air_ra_rpo_heads_loop_u([cons(0, blks[0][5])], blks, nblks, xa_air_ra_bset_u0(nblks), xa_air_ra_bset_u0(nblks), {})
        s0 = xa_air_ra_rpo_order_succs(0, blks, cold_v, heads, nblks)
        return xa_air_ra_rpo_dfs_all_u([cons(0, s0)], 1, blks, cold_v, heads, nblks, xa_air_ra_bset_u0(nblks), None, None)
    else:
        s00 = xa_air_ra_bset_add(xa_air_ra_bset_new(nblks), 0)
        heads = xa_air_ra_rpo_heads_loop([cons(0, blks[0][5])], blks, nblks, s00, s00, {})
        s0 = xa_air_ra_rpo_order_succs(0, blks, cold_v, heads, nblks)
        res0 = xa_air_ra_rpo_dfs_loop([cons(0, s0)], blks, cold_v, heads, nblks, s00, None)
        reach_rpo = tail(res0)
        all_rpo = xa_air_ra_rpo_unreached_loop(1, nblks, blks, cold_v, heads, head(res0), reach_rpo)
        return all_rpo

# Fills `pv[b]` with the position of block `b` in the order `ord` (from position `k`); ids outside `pv` are skipped.
# local
# !unique: pv: !i64-vec, -> !i64-vec
def xa_air_ra_ld_pos_fill(ord, k: int, pv: list[int]) -> list[int]:
    if (ord is None):
        return pv
    else:
        b = head(ord)
        return xa_air_ra_ld_pos_fill(tail(ord), al_wrap((k + 1)), (i64_vec_set(pv, b, k) if ((b >= 0) and (b < al_len(pv))) else pv))

# Conses the retreating edges `(h . b)` of block `b` (position `bp`) to its successors `succs` onto `acc`.
def xa_air_ra_ld_edges_succs(succs, b, bp, posv, n, acc):
    if (succs is None):
        return acc
    else:
        s = head(succs)
        return xa_air_ra_ld_edges_succs(tail(succs), b, bp, posv, n, (
            cons(cons(s, b), acc)
            if ((s >= 0) and (s < n) and (al_vec_ref(posv, s) >= 0) and (al_vec_ref(posv, s) <= bp))
            else acc
        ))

# Retreating edges `(header . latch)` of the blocks of `ord`, consed onto `acc`.
def xa_air_ra_ld_edges(ord, blks, posv, n, acc):
    if (ord is None):
        return acc
    else:
        b = head(ord)
        return xa_air_ra_ld_edges(tail(ord), blks, posv, n, xa_air_ra_ld_edges_succs((al_vec_ref(blks, b))[5], b, al_vec_ref(posv, b), posv, n, acc))

# Conses the predecessor entries `pv[base + k]` for `k` in [k, e) (xa-air-ra-liv-preds-pv) onto `stk`.
def xa_air_ra_ld_preds(pv, base, k, e, stk):
    if (k >= e):
        return stk
    else:
        return xa_air_ra_ld_preds(pv, base, al_wrap((k + 1)), e, cons(al_vec_ref(pv, al_wrap((base + k))), stk))

# Natural-loop walk of header `h` (position `hp`) over the vector `dm` (`dm[b]`: depth, `dm[n + b]`: the last
# header walk that reached b, plus one): pops `stk`, and a block first reached in this walk, not above h in the
# order, gains one depth level and, unless it is h, pushes its predecessors (table `pv`).
# local
# !unique: dm: !i64-vec, -> !i64-vec
def xa_air_ra_ld_walk(stk, h: int, hp: int, posv, pv, n: int, dm: list[int]) -> list[int]:
    if (stk is None):
        return dm
    else:
        b = head(stk)
        if (al_num_eq(al_vec_ref(dm, al_wrap((n + b))), al_wrap((h + 1))) or (al_vec_ref(posv, b) < hp)):
            return xa_air_ra_ld_walk(tail(stk), h, hp, posv, pv, n, dm)
        else:
            d = al_vec_ref(dm, b)
            return xa_air_ra_ld_walk((
                tail(stk)
                if al_num_eq(b, h)
                else xa_air_ra_ld_preds(pv, al_wrap((2 * n)), xa_air_ra_lp_start(pv, b), al_vec_ref(pv, b), tail(stk))
            ), h, hp, posv, pv, n, i64_vec_set(i64_vec_set(dm, al_wrap((n + b)), al_wrap((h + 1))), b, al_wrap((d + 1))))

# The leading latches of header `h` in the header-sorted edges `hl`, consed onto `acc`: `(latches . rest)`.
def xa_air_ra_ld_latches(hl, h, acc):
    if (pairp(hl) and al_num_eq(head(head(hl)), h)):
        return xa_air_ra_ld_latches(tail(hl), h, cons(tail(head(hl)), acc))
    else:
        return cons(acc, hl)

# One natural-loop walk per header of the header-sorted retreating edges `hl`, started from its latches.
# local
# !unique: dm: !i64-vec, -> !i64-vec
def xa_air_ra_ld_groups(hl, posv, pv, n: int, dm: list[int]) -> list[int]:
    if (hl is None):
        return dm
    else:
        h = head(head(hl))
        g = xa_air_ra_ld_latches(hl, h, [h])
        return xa_air_ra_ld_groups(tail(g), posv, pv, n, xa_air_ra_ld_walk(head(g), h, al_vec_ref(posv, h), posv, pv, n, dm))

# Natural-loop nesting depth of every block of `blks` laid out in `ord`: an i64-vec whose slot b is block b's depth
# (the slots past the block count are walk scratch), or nil when the order has no retreating edge (no loop).
def xa_air_ra_loop_depths(ord, blks):
    n = al_len(blks)
    posv = xa_air_ra_ld_pos_fill(ord, 0, ([-1] * n))
    hl = xa_air_ra_ld_edges(ord, blks, posv, n, None)
    if (hl is None):
        return None
    else:
        return xa_air_ra_ld_groups(xa_air_ra_sort_car(hl), posv, xa_air_ra_liv_preds_pv(blks, n), n, ([0] * (al_wrap((2 * n)))))

# Block indices named by the `blk-ref` and `sw-arm` operands of `args` (`bm`: block name -> index), consed onto `acc`.
def xa_air_ra_xc_refs(args, bm, acc):
    if (args is None):
        return acc
    else:
        a = head(args)
        tag = xa_air_v_op_tag(a)
        r = (a if al_eq(tag, sym("blk-ref")) else (xa_air_v_op_arg2(a) if al_eq(tag, sym("sw-arm")) else None))
        id = (
            bm.get(xa_air_v_op_arg1(r))
            if (pairp(r) and al_eq(xa_air_v_op_tag(r), sym("blk-ref")))
            else None
        )
        return xa_air_ra_xc_refs(tail(args), bm, (acc if (id is None) else cons(id, acc)))

# True for the call ops x86-64 MIR turns into cold safepoints in a cold block (xa-be-x64-mir-cold-call).
def xa_air_ra_xc_call_op_p(op):
    return (
        al_equal(op, "call") or
        (al_equal(op, "call.u") or (al_equal(op, "call.rt") or al_equal(op, "call.clo")))
    )

# Scans instructions [i, n) of a block: `(vec refs ncalls region-p)`, the block references of their operands consed
# onto `refs`, the number of calls added to `ncalls`, and whether a catch or arena region opens.
def xa_air_ra_xc_scan(insts, i, n, bm, refs, ncalls, region):
    if (i >= n):
        return [refs, ncalls, region]
    else:
        ins = xa_air_v_inst_at(insts, i)
        op = str(xa_air_inst_op(ins))
        call_p = xa_air_ra_xc_call_op_p(op)
        return xa_air_ra_xc_scan(insts, al_wrap((i + 1)), n, bm, xa_air_ra_xc_refs(xa_air_inst_args(ins), bm, refs), (al_wrap((ncalls + 1)) if al_truthy(call_p) else ncalls), (
            region
            if al_truthy(region)
            else (al_equal(op, "h.catch.enter") or al_equal(op, "h.arena.enter"))
        ))

# `(vec succs calls region-p)` of AIR blocks [i, n): successor index lists (a superset of the CFG edges: every block
# reference of the terminator and the instructions), per-block call counts (0 for a block ending in `trap` or
# `unreachable`, whose calls never resume), and whether a region or handler exists.
def xa_air_ra_xc_blocks(blocks, i, n, bm, succs, calls, region):
    if (i >= n):
        return [xa_air_list_to_vec(reverse(succs)), reverse(calls), region]
    else:
        blk = al_vec_ref(blocks, i)
        insts = xa_air_blk_insts(blk)
        tm = xa_air_blk_term(blk)
        sc = xa_air_ra_xc_scan(insts, 0, xa_air_v_ninsts(insts), bm, xa_air_ra_xc_refs((None if (tm is None) else xa_air_term_args(tm)), bm, None), 0, None)
        top = ("trap" if (tm is None) else str(xa_air_term_op(tm)))
        trap_p = (al_equal(top, "trap") or al_equal(top, "unreachable"))
        ba = xa_air_blk_attrs(blk)
        return xa_air_ra_xc_blocks(blocks, al_wrap((i + 1)), n, bm, cons(sc[0], succs), cons((0 if al_truthy(trap_p) else sc[1]), calls), (
            region
            if al_truthy(region)
            else al_or(sc[2], lambda: (xa_air_v_has_attr_p(ba, "handler") if pairp(ba) else None))
        ))

# Adds block `b` to the predecessor list of each successor in `ss` (`preds`: index -> list, one entry per edge).
def xa_air_ra_xc_add_preds(ss, b, preds):
    if (ss is None):
        return preds
    else:
        return xa_air_ra_xc_add_preds(tail(ss), b, map_put(preds, head(ss), cons(b, preds.get(head(ss)))))

# `(preds . degs)` of the successor vector `sv` from index i: predecessor lists and out-degrees by block index.
def xa_air_ra_xc_preds(sv, i, n, preds, degs):
    if (i >= n):
        return cons(preds, degs)
    else:
        return xa_air_ra_xc_preds(sv, al_wrap((i + 1)), n, xa_air_ra_xc_add_preds(al_vec_ref(sv, i), i, preds), map_put(degs, i, xa_list_len(al_vec_ref(sv, i))))

# Lowers the out-degree of every predecessor in `ps` and queues the ones left with none: `(degs . q)`.
def xa_air_ra_xc_dec(ps, degs, q):
    if (ps is None):
        return cons(degs, q)
    else:
        k = al_wrap((degs.get(head(ps)) - 1))
        return xa_air_ra_xc_dec(tail(ps), map_put(degs, head(ps), k), (cons(head(ps), q) if al_num_eq(k, 0) else q))

# Peels from the successor-free blocks queued in `q` every block whose successors all peel: the result `b -> t` holds
# exactly the blocks that reach no cycle (and so belong to no loop).
def xa_air_ra_xc_peel(q, preds, degs, done):
    if (q is None):
        return done
    elif (head(q) in done):
        return xa_air_ra_xc_peel(tail(q), preds, degs, done)
    else:
        r = xa_air_ra_xc_dec(preds.get(head(q)), degs, tail(q))
        return xa_air_ra_xc_peel(tail(r), preds, head(r), map_put(done, head(q), True))

# Block indices in [i, n) whose out-degree in `degs` is 0 (`want-p`) or with no `done` entry (otherwise).
def xa_air_ra_xc_pick(degs, done, want_p, i, n, acc):
    if (i >= n):
        return acc
    elif al_truthy((al_bool(al_num_eq(degs.get(i), 0)) if al_truthy(want_p) else al_bool((not (i in done))))):
        return xa_air_ra_xc_pick(degs, done, want_p, al_wrap((i + 1)), n, cons(i, acc))
    else:
        return xa_air_ra_xc_pick(degs, done, want_p, al_wrap((i + 1)), n, acc)

# Blocks reached from the worklist `wl` along the successor vector `sv`, added to `seen` (`b -> t`).
def xa_air_ra_xc_reach(wl, sv, seen):
    if (wl is None):
        return seen
    elif (head(wl) in seen):
        return xa_air_ra_xc_reach(tail(wl), sv, seen)
    else:
        return xa_air_ra_xc_reach(xa_rev_prepend(al_vec_ref(sv, head(wl)), tail(wl)), sv, map_put(seen, head(wl), True))

# In-degree map `b -> k` of blocks [i, n) from the predecessor lists `preds`.
def xa_air_ra_xc_indeg(preds, i, n, m):
    if (i >= n):
        return m
    else:
        return xa_air_ra_xc_indeg(preds, al_wrap((i + 1)), n, map_put(m, i, xa_list_len(preds.get(i))))

# Forward peel from the predecessor-free blocks queued in `q`: every block whose predecessors all peel. The result
# `b -> t` holds exactly the blocks that no cycle reaches (the region ahead of every loop).
def xa_air_ra_xc_fpeel(q, sv, indeg, acc):
    if (q is None):
        return acc
    elif (head(q) in acc):
        return xa_air_ra_xc_fpeel(tail(q), sv, indeg, acc)
    else:
        r = xa_air_ra_xc_dec(al_vec_ref(sv, head(q)), indeg, tail(q))
        return xa_air_ra_xc_fpeel(tail(r), sv, head(r), map_put(acc, head(q), True))

# The worklist `ks` followed by the successors (in `sv`) of each of its blocks.
def xa_air_ra_xc_with_succs(ks, sv, acc):
    if (ks is None):
        return acc
    else:
        return xa_air_ra_xc_with_succs(tail(ks), sv, cons(head(ks), xa_rev_prepend(al_vec_ref(sv, head(ks)), acc)))

# Exit-region (`done`) blocks reached from the worklist `wl` along `sv` without leaving the exit region, added to `seen`.
def xa_air_ra_xc_reach_in(wl, sv, done, seen):
    if (wl is None):
        return seen
    elif ((head(wl) in seen) or (not (head(wl) in done))):
        return xa_air_ra_xc_reach_in(tail(wl), sv, done, seen)
    else:
        return xa_air_ra_xc_reach_in(xa_rev_prepend(al_vec_ref(sv, head(wl)), tail(wl)), sv, done, map_put(seen, head(wl), True))

# Exit-region blocks some path from the entry reaches without passing a loop: those reached, inside the exit region,
# from the blocks no cycle reaches (`preds`: predecessor lists, `sv`: successor vector).
def xa_air_ra_xc_bypass(sv, preds, n, done):
    ahead = xa_air_ra_xc_fpeel(xa_air_ra_xc_pick(xa_air_ra_xc_indeg(preds, 0, n, {}), None, True, 0, n, None), sv, xa_air_ra_xc_indeg(preds, 0, n, {}), {})
    return xa_air_ra_xc_reach_in(xa_air_ra_xc_with_succs(map_keys(ahead), sv, None), sv, done, {})

# `(marks . ncalls)`: marks (`acc`: index -> t) each non-entry, not yet cold block of [i, n) with calls (`calls`, the
# per-block counts from index i) that reaches no cycle (`done`) and is reached only through one (`seen` holds it,
# `byp` does not), and their calls.
def xa_air_ra_xc_cands(blocks, i, n, calls, done, seen, byp, acc, k):
    if (i >= n):
        return cons(acc, k)
    else:
        ba = xa_air_blk_attrs(al_vec_ref(blocks, i))
        ok = (
            al_bool((i > 0)) and
            (
                al_bool((head(calls) > 0)) and
                (
                    al_bool((i in done)) and
                    (
                        al_bool((i in seen)) and
                        (
                            al_bool((not (i in byp))) and
                            al_bool((not (pairp(ba) and al_truthy(xa_air_v_has_attr_p(ba, "cold")))))
                        )
                    )
                )
            )
        )
        return xa_air_ra_xc_cands(blocks, al_wrap((i + 1)), n, tail(calls), done, seen, byp, (map_put(acc, i, True) if al_truthy(ok) else acc), (al_wrap((k + head(calls))) if al_truthy(ok) else k))

# Adds the names of the (name type) entries `ps` (block parameters or instruction destinations) to the set `d`.
def xa_air_ra_xc_name_set(ps, d):
    if (ps is None):
        return d
    else:
        return xa_air_ra_xc_name_set(tail(ps), map_put(d, xa_air_v_param_name(head(ps)), True))

# The set `d` plus every name defined in the `done` blocks of [i, n): the values the exit region computes itself.
def xa_air_ra_xc_region_defs(blocks, i, n, done, d):
    if (i >= n):
        return d
    elif (not (i in done)):
        return xa_air_ra_xc_region_defs(blocks, al_wrap((i + 1)), n, done, d)
    else:
        insts = xa_air_blk_insts(al_vec_ref(blocks, i))
        return xa_air_ra_xc_region_defs(blocks, al_wrap((i + 1)), n, done, xa_air_ra_xc_inst_defs(insts, 0, xa_air_v_ninsts(insts), xa_air_ra_xc_name_set(xa_air_blk_params(al_vec_ref(blocks, i)), d)))

# The set `d` plus the destination names of instructions [i, n).
def xa_air_ra_xc_inst_defs(insts, i, n, d):
    if (i >= n):
        return d
    else:
        return xa_air_ra_xc_inst_defs(insts, al_wrap((i + 1)), n, xa_air_ra_xc_name_set(xa_air_inst_dsts(xa_air_v_inst_at(insts, i)), d))

# True when a name of `vs` is a raw (neither `val` nor SIMD) value from outside the exit region; `dv` is `(defs .
# valtbl)`, the names the region defines and the function's value table.
def xa_air_ra_xc_any_out_p(vs, dv):
    if (vs is None):
        return None
    elif ((not (head(vs) in head(dv))) and
        al_truthy((
            lambda ty:
                (
                    lambda r:
                        al_bool((not (al_equal(r, "val") or al_equal(r, "simd"))))
                )(xa_air_ra_norm_rep(("val" if (ty is None) else ty)))
        )(xa_air_v_val_type(head(vs), tail(dv))))):
        return True
    else:
        return xa_air_ra_xc_any_out_p(tail(vs), dv)

# Index just past the first call among instructions [i, n), or n without one.
def xa_air_ra_xc_after_call(insts, i, n):
    if (i >= n):
        return n
    elif al_truthy(xa_air_ra_xc_call_op_p(str(xa_air_inst_op(xa_air_v_inst_at(insts, i))))):
        return al_wrap((i + 1))
    else:
        return xa_air_ra_xc_after_call(insts, al_wrap((i + 1)), n)

# True when block `blk` reads a raw value from outside the exit region (`dv`, xa-air-ra-xc-any-out-p) from
# instruction `i` on, or in its terminator.
def xa_air_ra_xc_blk_out_p(blk, i, dv):
    insts = xa_air_blk_insts(blk)
    tm = xa_air_blk_term(blk)
    return al_or(
        xa_air_ra_xc_insts_out_p(insts, i, xa_air_v_ninsts(insts), dv),
        lambda: (xa_air_ra_xc_any_out_p(xa_air_v_term_vars(tm), dv) if (not (tm is None)) else None)
    )

# True when an instruction of [i, n) reads a raw value from outside the exit region (`dv`).
def xa_air_ra_xc_insts_out_p(insts, i, n, dv):
    if (i >= n):
        return None
    elif al_truthy(xa_air_ra_xc_any_out_p(xa_air_v_inst_vars(xa_air_v_inst_at(insts, i)), dv)):
        return True
    else:
        return xa_air_ra_xc_insts_out_p(insts, al_wrap((i + 1)), n, dv)

# True when an exit-region (`done`) block of the worklist `wl`, or one it reaches, reads a raw value from outside the
# exit region (`dv`).
def xa_air_ra_xc_reach_out_p(wl, blocks, sv, done, dv, seen):
    if (wl is None):
        return None
    elif ((head(wl) in seen) or (not (head(wl) in done))):
        return xa_air_ra_xc_reach_out_p(tail(wl), blocks, sv, done, dv, seen)
    elif al_truthy(xa_air_ra_xc_blk_out_p(al_vec_ref(blocks, head(wl)), 0, dv)):
        return True
    else:
        return xa_air_ra_xc_reach_out_p(xa_rev_prepend(al_vec_ref(sv, head(wl)), tail(wl)), blocks, sv, done, dv, map_put(seen, head(wl), True))

# `(marks . ncalls)` restricted to the candidates `ks` (calls per block in the vector `cv`) after whose first call a
# raw value from outside the exit region (`dv`) is read, in the block or in exit blocks it reaches.
def xa_air_ra_xc_gainers(ks, blocks, sv, done, dv, cv, acc, k):
    if (ks is None):
        return cons(acc, k)
    else:
        b = head(ks)
        insts = xa_air_blk_insts(al_vec_ref(blocks, b))
        g = al_or(
            xa_air_ra_xc_blk_out_p(al_vec_ref(blocks, b), xa_air_ra_xc_after_call(insts, 0, xa_air_v_ninsts(insts)), dv),
            lambda: xa_air_ra_xc_reach_out_p(al_vec_ref(sv, b), blocks, sv, done, dv, {})
        )
        return xa_air_ra_xc_gainers(tail(ks), blocks, sv, done, dv, cv, (map_put(acc, b, True) if al_truthy(g) else acc), (al_wrap((k + al_vec_ref(cv, b))) if al_truthy(g) else k))

# Blocks [i, n) as a vector, with "cold" added to the attributes of the blocks marked in `mk`.
def xa_air_ra_xc_mark(blocks, i, n, mk, acc):
    if (i >= n):
        return xa_air_list_to_vec(reverse(acc))
    else:
        blk = al_vec_ref(blocks, i)
        return xa_air_ra_xc_mark(blocks, al_wrap((i + 1)), n, mk, cons(
            (
                xa_air_mk_blk(
                    xa_air_blk_id(blk),
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    xa_air_blk_insts(blk),
                    xa_air_blk_term(blk),
                    cons("cold", xa_air_blk_attrs(blk))
                )
                if (i in mk)
                else blk
            ),
            acc
        ))

# True for the targets whose cold-block calls become cold safepoints: x86-64 when `r12` is pinned (the no-heap-regs twin
# descriptors unpin it) and AArch64, whose no-heap-regs exclusion is per call (xa-be-a64-mir-cold-call).
def xa_air_ra_tgt_cold_calls_p(target):
    nm = xa_air_ra_tgt_name(target)
    return al_or(
        (xa_air_ra_tgt_is_pinned_p(target, "r12") if al_equal(nm, "x86-64") else None),
        lambda: al_equal(nm, "aarch64")
    )

# `air-fn` with its loop-exit call blocks that gain marked `cold` (section 3c) on targets with cold-safepoint calls
# (xa-air-ra-tgt-cold-calls-p), or `air-fn` itself when there are none, they hold more than 2 calls, or it has a
# handler, catch or arena region.
def xa_air_ra_xc_mark_exit_calls(air_fn, target):
    blocks = xa_air_fn_blocks(air_fn)
    n = (al_len(blocks) if vecp(blocks) else 0)
    if ((n < 2) or (not al_truthy(xa_air_ra_tgt_cold_calls_p(target)))):
        return air_fn
    else:
        bi0 = xa_air_fn_blkidx(air_fn)
        bmap = (
            bi0
            if (mapp(bi0) and al_num_eq(al_len(bi0), n))
            else xa_air_ra_bridge_blk_map_loop(blocks, 0, n, {})
        )
        if (not al_truthy(xa_air_opt_licm_has_retreat_p(blocks, 0, n, bmap))):
            return air_fn
        else:
            bi = xa_air_ra_xc_blocks(blocks, 0, n, bmap, None, None, None)
            pd = (None if al_truthy(bi[2]) else xa_air_ra_xc_preds(bi[0], 0, n, {}, {}))
            done = (
                None
                if (pd is None)
                else xa_air_ra_xc_peel(xa_air_ra_xc_pick(tail(pd), None, True, 0, n, None), head(pd), tail(pd), {})
            )
            cands = (
                cons({}, 0)
                if ((done is None) or al_num_eq(al_len(done), n))
                else xa_air_ra_xc_cands(blocks, 0, n, bi[1], done, xa_air_ra_xc_reach(xa_air_ra_xc_pick(None, done, None, 0, n, None), bi[0], {}), xa_air_ra_xc_bypass(bi[0], head(pd), n, done), {}, 0)
            )
            mk = (
                cands
                if al_num_eq(al_len(head(cands)), 0)
                else xa_air_ra_xc_gainers(map_keys(head(cands)), blocks, bi[0], done, cons(xa_air_ra_xc_region_defs(blocks, 0, n, done, {}), xa_air_fn_valtbl(air_fn)), xa_air_list_to_vec(bi[1]), {}, 0)
            )
            if (al_num_eq(al_len(head(mk)), 0) or (tail(mk) > 2)):
                return air_fn
            else:
                return xa_air_mk_fn(
                    xa_air_fn_name(air_fn),
                    xa_air_fn_params(air_fn),
                    xa_air_fn_rets(air_fn),
                    xa_air_fn_effects(air_fn),
                    xa_air_fn_caps(air_fn),
                    xa_air_ra_xc_mark(blocks, 0, n, head(mk), None),
                    xa_air_fn_valtbl(air_fn),
                    xa_air_fn_valord(air_fn),
                    xa_air_fn_blkidx(air_fn),
                    xa_air_fn_attrs(air_fn)
                )

# Copy-coalescing register hint (index) for `iv`: among the registers of its edge-copy partners (the sources copied
# into this block parameter, then the parameters it is copied into) that `iv` fits in, the one held by the most
# partners (each partner sharing it turns one edge copy into a self-move; a source live only up to its block's end-1
# never meets the parameter's ranges); -1 when none qualifies.
def xa_air_ra_lx_partner(iv, cmask, active, rs, s, cm, loc_map, idx_m):
    ein = xa_air_ra_iv_ein(iv)
    eout = xa_air_ra_iv_eout(iv)
    if ((ein is None) and (eout is None)):
        return -1
    else:
        locs = (
            xa_air_ra_lx_partner_idxs(ein, loc_map, idx_m, None)
            if (eout is None)
            else xa_air_ra_lx_partner_idxs(eout, loc_map, idx_m, (None if (ein is None) else xa_air_ra_lx_partner_idxs(ein, loc_map, idx_m, None)))
        )
        if (locs is None):
            return -1
        else:
            eligible = xa_air_ra_bm_andnot(cmask, cm)
            if al_num_eq(eligible, 0):
                return -1
            elif (tail(locs) is None):
                i = head(locs)
                if ((not al_num_eq((eligible & al_wrap((1 << (i & 63)))), 0)) and
                    al_truthy(xa_air_ra_lx_fits_p(al_vec_ref(active, i), rs, s))):
                    return i
                else:
                    return -1
            else:
                counts = (
                    locs
                    if (nth(8, locs) is None)
                    else (lambda a: xa_air_ra_lx_partner_hist(locs, a))(([0] * al_len(active)))
                )
                return xa_air_ra_lx_partner_best(reverse(locs), counts, eligible, active, rs, s, -1, 0)

# Prepends the register indices of the partners `ps` held in registers to `acc`.
def xa_air_ra_lx_partner_idxs(ps, loc_map, idx_m, acc):
    if (ps is None):
        return acc
    else:
        l = loc_map.get(head(ps))
        i = (idx_m.get(l) if stringp(l) else None)
        return xa_air_ra_lx_partner_idxs(tail(ps), loc_map, idx_m, (acc if (i is None) else cons(i, acc)))

# Number of occurrences of register index `x` in a short partner list.
def xa_air_ra_lx_count_eq(x, xs, k):
    if (xs is None):
        return k
    elif al_num_eq(x, head(xs)):
        return xa_air_ra_lx_count_eq(x, tail(xs), al_wrap((k + 1)))
    else:
        return xa_air_ra_lx_count_eq(x, tail(xs), k)

# Count a large fan-in once in a dense register-indexed histogram. The vector is unique while building it.
# local
# !unique: counts: !i64-vec, -> !i64-vec
def xa_air_ra_lx_partner_hist(ps, counts: list[int]) -> list[int]:
    if (ps is None):
        return counts
    else:
        i = head(ps)
        n = al_vec_ref(counts, i)
        return xa_air_ra_lx_partner_hist(tail(ps), i64_vec_set(counts, i, al_wrap((n + 1))))

# Visit only the first occurrence of each eligible register. A strict count comparison preserves
# the original edge order as the tie breaker, including when some candidate registers do not fit.
def xa_air_ra_lx_partner_best(ps, all, eligible, active, rs, s, best, best_k):
    if ((ps is None) or al_num_eq(eligible, 0)):
        return best
    else:
        i = head(ps)
        bit = al_wrap((1 << (i & 63)))
        if al_num_eq((eligible & bit), 0):
            return xa_air_ra_lx_partner_best(tail(ps), all, eligible, active, rs, s, best, best_k)
        else:
            k = (xa_air_ra_lx_count_eq(i, all, 0) if pairp(all) else al_vec_ref(all, i))
            rest_mask = al_wrap((eligible - bit))
            if ((k > best_k) and al_truthy(xa_air_ra_lx_fits_p(al_vec_ref(active, i), rs, s))):
                return xa_air_ra_lx_partner_best(tail(ps), all, rest_mask, active, rs, s, i, k)
            else:
                return xa_air_ra_lx_partner_best(tail(ps), all, rest_mask, active, rs, s, best, best_k)

# Key of the edge copy `dst <- src` in the edge-copy weight map (both vreg IDs below 2^24).
def xa_air_ra_ecw_key(d, s):
    return (al_wrap((d << 24)) | s)

# Adds weight `w` to every `(dst . src)` pair of `pairs` in the edge-copy weight map `m`.
def xa_air_ra_ecw_pairs(pairs, w, m):
    if (pairs is None):
        return m
    else:
        k = xa_air_ra_ecw_key(head(head(pairs)), tail(head(pairs)))
        c = m.get(k)
        return xa_air_ra_ecw_pairs(tail(pairs), w, map_put(m, k, (w if (c is None) else al_wrap((c + w)))))

# Adds the edge copies `ecs` (`(succ pairs)` entries of one block) at weight `w`.
def xa_air_ra_ecw_ecs(ecs, w, m):
    if (ecs is None):
        return m
    else:
        return xa_air_ra_ecw_ecs(tail(ecs), w, xa_air_ra_ecw_pairs(nth(1, head(ecs)), w, m))

# Edge-copy weight map over the blocks of `ord` (loop depths `dv`): each copy weighs its source block's spill weight.
def xa_air_ra_ecw_blks(ord, blks, dv, m):
    if (ord is None):
        return m
    else:
        blk = al_vec_ref(blks, head(ord))
        return xa_air_ra_ecw_blks(tail(ord), blks, dv, (
            m
            if (blk[6] is None)
            else xa_air_ra_ecw_ecs(blk[6], xa_air_ra_w_blk_bw(blk, head(ord), dv), m)
        ))

# Extends linear-scan context `cx` with slot 14 (edge-copy weights), slot 15 (partner-before-tie flag on non-x86-64),
# slots 16 and 17 (tie-children and edge-copy maps), and slot 18 (hot-end position excluding cold tail blocks for
# active-range spill density).
def xa_air_ra_lx_loop_cx(cx, target, ord, blks, blk_spans, nv, ivs):
    if ((nv >= 16777216) or (not al_truthy(xa_air_ra_has_any_ecs_p(ord, blks)))):
        return cx
    else:
        ch = xa_air_ra_chain_maps(ivs, {}, {})
        return [
            cx[0],
            cx[1],
            cx[2],
            cx[3],
            cx[4],
            cx[5],
            cx[6],
            cx[7],
            cx[8],
            cx[9],
            cx[10],
            cx[11],
            cx[12],
            cx[13],
            xa_air_ra_ecw_blks(ord, blks, xa_air_ra_loop_depths(ord, blks), {}),
            al_bool((not al_equal(xa_air_ra_tgt_name(target), "x86-64"))),
            head(ch),
            tail(ch),
            xa_air_ra_hot_end(ord, blks, blk_spans, -1)
        ]

# `(children . eouts)` of the intervals `ivs`: vreg -> the vregs whose primary or commutative tie hint names it, and
# vreg -> the block parameters it is edge-copied into (only for vregs with some).
def xa_air_ra_chain_maps(ivs, ch, eo):
    if (ivs is None):
        return cons(ch, eo)
    else:
        iv = head(ivs)
        vid = iv[0]
        t0 = iv[7]
        t2 = xa_air_ra_iv_tied2(iv)
        ch1 = (map_put(ch, t0, cons(vid, ch.get(t0))) if numberp(t0) else ch)
        ch2 = (map_put(ch1, t2, cons(vid, ch1.get(t2))) if (numberp(t2) and (not al_equal(t2, t0))) else ch1)
        out = xa_air_ra_iv_eout(iv)
        return xa_air_ra_chain_maps(tail(ivs), ch2, (eo if (out is None) else map_put(eo, vid, out)))

# Lookahead coalescing hint for `iv`: the register of the heaviest already-allocated block parameter reachable from `iv`
# via tie hints and multi-hop edge-copy chains (breadth first, up to 12 visits) that `iv` fits in and is eligible; -1 if none.
def xa_air_ra_lx_chain_partner(iv, cmask, active, rs, s, cm, loc_map, idx_m, cx):
    if (al_len(cx) < 18):
        return -1
    else:
        eligible = xa_air_ra_bm_andnot(cmask, cm)
        if al_num_eq(eligible, 0):
            return -1
        else:
            return xa_air_ra_lx_chain_partner_core(iv, iv[0], eligible, active, rs, s, loc_map, idx_m, cx)

# Breadth-first walk of xa-air-ra-lx-chain-partner over queue `q` (then `nq`), skipping visited vregs in `seen`.
def xa_air_ra_chain_walk(q, nq, seen, k, ch, eo, ecw, eligible, active, rs, s, loc_map, idx_m):
    if (k <= 0):
        return -1
    elif (q is None):
        if (nq is None):
            return -1
        else:
            return xa_air_ra_chain_walk(reverse(nq), None, seen, k, ch, eo, ecw, eligible, active, rs, s, loc_map, idx_m)
    elif al_truthy(xa_air_ra_memq_int(head(q), seen)):
        return xa_air_ra_chain_walk(tail(q), nq, seen, k, ch, eo, ecw, eligible, active, rs, s, loc_map, idx_m)
    else:
        v = head(q)
        outs = eo.get(v)
        r = xa_air_ra_chain_fit(outs, v, ecw, eligible, active, rs, s, loc_map, idx_m, -1, 0)
        if (r >= 0):
            return r
        else:
            return xa_air_ra_chain_walk(tail(q), xa_rev_prepend(ch.get(v), xa_rev_prepend(outs, nq)), cons(v, seen), al_wrap((k - 1)), ch, eo, ecw, eligible, active, rs, s, loc_map, idx_m)

# Heaviest eligible register held by an allocated parameter in `ps` (copied from `src`) that ranges `rs` fit in, or -1.
def xa_air_ra_chain_fit(ps, src, ecw, eligible, active, rs, s, loc_map, idx_m, best, best_w):
    if (ps is None):
        return best
    else:
        q = head(ps)
        l = loc_map.get(q)
        i = (idx_m.get(l) if stringp(l) else None)
        w0 = (1 if (ecw is None) else ecw.get(xa_air_ra_ecw_key(q, src)))
        w = (1 if (w0 is None) else w0)
        if ((not (i is None)) and
            (w > best_w) and
            (not al_num_eq((eligible & al_wrap((1 << (i & 63)))), 0)) and
            al_truthy(xa_air_ra_lx_fits_p(al_vec_ref(active, i), rs, s))):
            return xa_air_ra_chain_fit(tail(ps), src, ecw, eligible, active, rs, s, loc_map, idx_m, i, w)
        else:
            return xa_air_ra_chain_fit(tail(ps), src, ecw, eligible, active, rs, s, loc_map, idx_m, best, best_w)

# True when the context ranks edge-copy partners above soft copy hints (xa-air-ra-lx-loop-cx slot 15).
def xa_air_ra_lx_partner_first_p(cx):
    return (cx[15] if (al_len(cx) > 15) else None)

# Edge-copy partner register (xa-air-ra-lx-partner-w) taken ahead of the tie hints, or -1: on AArch64 any partner
# (xa-air-ra-lx-partner-first-p), elsewhere only a callee-saved one for an interval live across a call or cold
# safepoint, which a caller-saved tie register would make the save plan store and reload around every such call.
def xa_air_ra_lx_partner_pre(iv, cmask, active, rs, s, cm, loc_map, idx_m, cx):
    if al_truthy(xa_air_ra_lx_partner_first_p(cx)):
        return xa_air_ra_lx_partner_w(iv, cmask, active, rs, s, cm, loc_map, idx_m, cx)
    elif ((al_len(cx) < 15) or (not al_truthy(xa_air_ra_iv_crosses_any_p(iv)))):
        return -1
    else:
        p = xa_air_ra_lx_partner_w(iv, cmask, active, rs, s, cm, loc_map, idx_m, cx)
        if ((p >= 0) and al_num_eq((cx[10] & al_wrap((1 << (p & 63)))), 0)):
            return p
        else:
            return -1

# Adds weight `w` to register index `i` in the first-seen ordered `(idx . weight)` list `acc` (`out`: the entries
# already passed, reversed), appending a new entry for an unseen index.
def xa_air_ra_pw_bump(acc, i, w, out):
    if (acc is None):
        return xa_rev_prepend(out, [cons(i, w)])
    elif al_num_eq(head(head(acc)), i):
        return xa_rev_prepend(out, cons(cons(i, al_wrap((tail(head(acc)) + w))), tail(acc)))
    else:
        return xa_air_ra_pw_bump(tail(acc), i, w, cons(head(acc), out))

# Accumulates the eligible registers of the partners `ps` of `vid` with their edge weights (`in-p`: `ps` are the
# sources copied into `vid`, else the parameters `vid` is copied into); a copy missing from `ecw` weighs 1.
def xa_air_ra_pw_add(ps, vid, in_p, loc_map, idx_m, ecw, eligible, acc):
    if (ps is None):
        return acc
    else:
        q = head(ps)
        l = loc_map.get(q)
        i = (idx_m.get(l) if stringp(l) else None)
        return xa_air_ra_pw_add(tail(ps), vid, in_p, loc_map, idx_m, ecw, eligible, (
            acc
            if ((i is None) or al_num_eq((eligible & al_wrap((1 << (i & 63)))), 0))
            else (
                lambda w:
                    xa_air_ra_pw_bump(acc, i, (1 if (w is None) else w), None)
            )(ecw.get((xa_air_ra_ecw_key(vid, q) if al_truthy(in_p) else xa_air_ra_ecw_key(q, vid))))
        ))

# Heaviest register of the first-seen ordered `(idx . weight)` list `ws` that `rs` fits in (the earliest on ties),
# or -1.
def xa_air_ra_pw_best(ws, active, rs, s, best, best_w):
    if (ws is None):
        return best
    elif ((tail(head(ws)) > best_w) and
        al_truthy(xa_air_ra_lx_fits_p(al_vec_ref(active, head(head(ws))), rs, s))):
        return xa_air_ra_pw_best(tail(ws), active, rs, s, head(head(ws)), tail(head(ws)))
    else:
        return xa_air_ra_pw_best(tail(ws), active, rs, s, best, best_w)

# Edge-weighted copy-coalescing hint (register index) for `iv`: among the eligible registers of its allocated edge-copy
# partners that it fits in, the one whose partners' copies carry the largest total edge weight (ties keep the
# xa-air-ra-lx-partner order); xa-air-ra-lx-partner itself without a weight map; -1 when none qualifies.
def xa_air_ra_lx_partner_w(iv, cmask, active, rs, s, cm, loc_map, idx_m, cx):
    ecw = (cx[14] if (al_len(cx) > 14) else None)
    ein = xa_air_ra_iv_ein(iv)
    eout = xa_air_ra_iv_eout(iv)
    if ((ein is None) and (eout is None)):
        return -1
    elif (ecw is None):
        return xa_air_ra_lx_partner(iv, cmask, active, rs, s, cm, loc_map, idx_m)
    else:
        eligible = xa_air_ra_bm_andnot(cmask, cm)
        vid = iv[0]
        if al_num_eq(eligible, 0):
            return -1
        else:
            ws = xa_air_ra_pw_add(eout, vid, None, loc_map, idx_m, ecw, eligible, xa_air_ra_pw_add(ein, vid, True, loc_map, idx_m, ecw, eligible, None))
            return xa_air_ra_pw_best(ws, active, rs, s, -1, 0)

# Free candidate (xa-air-ra-lx-pick-free) that avoids a fresh callee-saved register: when the first free candidate
# is callee-saved (outside the caller mask, context slot 10) and not yet used (state slot 4), a free callee-saved
# register already used by another interval (its prologue save is paid anyway) is taken instead. Interval candidates
# are tried in their pool order, so caller-saved registers still come first and call-free leaf functions gain no
# saves; -1 when no candidate is free.
# Free candidate register index for `iv`, taking `used` mask directly (zero `st` boxing).
def xa_air_ra_lx_pick_free_cs_u(cands, active, rs, s, cm, cx, used: int, vid):
    r = xa_air_ra_lx_pick_free(cands, active, rs, s, cm, cx[11], vid)
    bit = (0 if (r < 0) else al_wrap((1 << (r & 63))))
    if (al_num_eq(bit, 0) or (not al_num_eq((cx[10] & bit), 0)) or (not al_num_eq((used & bit), 0))):
        return r
    else:
        r2 = xa_air_ra_lx_free_pass(
            cands,
            active,
            rs,
            s,
            (cm | al_wrap((-1 - xa_air_ra_bm_andnot(used, cx[10])))),
            None,
            vid
        )
        if (r2 >= 0):
            return r2
        else:
            return r

def xa_air_ra_lx_pick_free_cs(cands, active, rs, s, cm, cx, st, vid):
    return xa_air_ra_lx_pick_free_cs_u(cands, active, rs, s, cm, cx, st[4], vid)

# True when the AIR-L instruction `op dsts args` is an `f64` constant (`(l.bitcast (type f64) (i bits))`) that one
# register instruction rebuilds on `tname`, cheaper than a stack reload: `+0.0` (all bits clear, never `-0.0`) on both
# targets (x86-64 `pxor`, AArch64 `movi`) and on AArch64 every `fmov` 8-bit immediate (0.5, 1.0, -1.25, ...).
def xa_air_ra_remat_f64_p(op, dsts, args, tname):
    return (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            (
                                                (
                                                    lambda b:
                                                        (
                                                            (
                                                                (
                                                                    (
                                                                        lambda bits:
                                                                            (
                                                                                al_equal(bits, 0) or
                                                                                (
                                                                                    al_equal(tname, "aarch64") and
                                                                                    (
                                                                                        numberp(bits) and
                                                                                        (
                                                                                            al_bool((not f64p(bits))) and
                                                                                            (
                                                                                                al_bool((bits >= 0)) and
                                                                                                (al_bool((bits < (4294967296 * 4294967296))) and al_bool((xa_be_a64_fmov_imm8(bits) >= 0)))
                                                                                            )
                                                                                        )
                                                                                    )
                                                                                )
                                                                            )
                                                                    )(nth(1, b))
                                                                    if pairp(tail(b))
                                                                    else None
                                                                )
                                                                if al_eq(head(b), sym("imm-i"))
                                                                else None
                                                            )
                                                            if pairp(b)
                                                            else None
                                                        )
                                                )(nth(1, args))
                                                if al_equal(str(nth(1, head(args))), "f64")
                                                else None
                                            )
                                            if pairp(tail(head(args)))
                                            else None
                                        )
                                        if al_eq(head(head(args)), sym("imm-type"))
                                        else None
                                    )
                                    if pairp(head(args))
                                    else None
                                )
                                if (tail(tail(args)) is None)
                                else None
                            )
                            if pairp(tail(args))
                            else None
                        )
                        if pairp(args)
                        else None
                    )
                    if al_equal(str(nth(1, head(dsts))), "f64")
                    else None
                )
                if (tail(dsts) is None)
                else None
            )
            if pairp(dsts)
            else None
        )
        if al_equal(op, "l.bitcast")
        else None
    )

# The pre-allocation split set `split` (name -> t) without its `f64` constants (`defs`: name -> defining instruction)
# unless `target` is x86-64: there an `f64` live across a call or safepoint always takes a stack slot, while AArch64
# keeps it in a callee-saved FP register whose one save beats a rebuild at every use (a spill still triggers the
# spill-driven retry, xa-air-ra-remat-fn).
def xa_air_ra_remat_presplit_keep(split, defs, target):
    if al_equal(xa_air_ra_tgt_name(target), "x86-64"):
        return split
    else:
        return xa_air_ra_remat_keep_val(map_keys(split), defs, split)

# `split` without the names of `ks` whose definition in `defs` is not an `h.const`.
def xa_air_ra_remat_keep_val(ks, defs, split):
    if (ks is None):
        return split
    elif al_equal(str(xa_air_inst_op(defs.get(head(ks)))), "h.const"):
        return xa_air_ra_remat_keep_val(tail(ks), defs, split)
    else:
        return xa_air_ra_remat_keep_val(tail(ks), defs, map_del(split, head(ks)))

# AArch64 coalescing preference kind of a single-def AIR-L op (first character after `l.` is `c`), in the encoding of
# xa-air-ra-op-hint-kind: 3 (prefer the first operand's register, then the second's) for the three-address integer and
# float ALU ops and 1 for the unary ones, so a value updated in a loop keeps its register when its old value dies at the
# update and the backedge copy becomes a self-move; else 0. Only a preference: the operands need no tie.
def xa_air_ra_a64_hint_kind(op, c):
    if al_num_eq(c, 97):
        if (al_equal(op, "l.add") or al_equal(op, "l.and")):
            return 3
        else:
            return 0
    elif al_num_eq(c, 115):
        if (al_equal(op, "l.sub") or
            al_equal(op, "l.shl") or
            al_equal(op, "l.shr") or
            al_equal(op, "l.sar")):
            return 3
        else:
            return 0
    elif al_num_eq(c, 111):
        if al_equal(op, "l.or"):
            return 3
        else:
            return 0
    elif al_num_eq(c, 120):
        if al_equal(op, "l.xor"):
            return 3
        else:
            return 0
    elif al_num_eq(c, 109):
        if al_equal(op, "l.mul"):
            return 3
        else:
            return 0
    elif al_num_eq(c, 110):
        if (al_equal(op, "l.not") or al_equal(op, "l.neg")):
            return 1
        else:
            return 0
    elif al_num_eq(c, 102):
        if (al_equal(op, "l.fadd") or
            al_equal(op, "l.fsub") or
            al_equal(op, "l.fmul") or
            al_equal(op, "l.fdiv") or
            al_equal(op, "l.fmin") or
            al_equal(op, "l.fmax")):
            return 3
        else:
            return 0
    else:
        return 0

# AIR-L remat fixture: `+0.0` and `fmov`-immediate `f64` constants (k of them past the first two) live across two calls.
def xa_air_ra_bs_remat_f64_src(k):
    return ("(func rm_f64 ((x val) (w f64)) -> (f64) (attrs (effects read write alloc move hp trap div)) " + "(block entry ((x val) (w f64)) (= (z0 f64) (l.bitcast (type f64) (i 0))) " + "(= (z1 f64) (l.bitcast (type f64) (i 4607182418800017408))) " + xa_air_ra_bs_rf64_defs(0, k, "") + "(= (r1 val) (call g x)) (= (a0 f64) (l.fadd w z0)) (= (r2 val) (call g r1)) (= (b0 f64) (l.fmul a0 z1)) " + xa_air_ra_bs_rf64_uses(0, k, "") + "(= (c f64) (l.fadd b" + str(k) + " z0)) (ret c)))")

# Definitions `q<i> = 0.5 * (i + 2)` (exact `fmov` immediates for i < 14) for i in [i, k).
def xa_air_ra_bs_rf64_defs(i, k, acc):
    if (i >= k):
        return acc
    else:
        return xa_air_ra_bs_rf64_defs(al_wrap((i + 1)), k, (acc + "(= (q" + str(i) + " f64) (l.bitcast (type f64) (i " + str(xa_air_ra_bs_rf64_bits(i)) + "))) "))

# IEEE-754 bits of `0.5 * (i + 2)` for 0 <= i < 14 (1.0 through 7.5).
def xa_air_ra_bs_rf64_bits(i):
    return nth(
        i,
        [
            4607182418800017408,
            4609434218613702656,
            4611686018427387904,
            4612811918334230528,
            4613937818241073152,
            4615063718147915776,
            4616189618054758400,
            4617315517961601024,
            4617878467915022336,
            4618441417868443648,
            4619004367821864960,
            4619567317775286272,
            4620130267728707584,
            4620693217682128896
        ]
    )

# Uses `b<i+1> = b<i> + q<i>` after the calls for i in [i, k).
def xa_air_ra_bs_rf64_uses(i, k, acc):
    if (i >= k):
        return acc
    else:
        return xa_air_ra_bs_rf64_uses(al_wrap((i + 1)), k, (acc + "(= (b" + str(al_wrap((i + 1))) + " f64) (l.fadd b" + str(i) + " q" + str(i) + ")) "))

# True when no rematerializable `f64` constant of the final function `fn1` (allocation `ra1` of `mfn1`) lives in a
# stack slot.
def xa_air_ra_bs_rf64_none_left_p(fn1, mfn1, ra1, target):
    sc = xa_air_ra_remat_scan_blks(
        xa_air_fn_blocks(fn1),
        0,
        al_len(xa_air_fn_blocks(fn1)),
        xa_air_ra_tgt_name(target),
        {},
        {}
    )
    return al_bool(al_num_eq(al_len(xa_air_ra_remat_spilled(mfn1[2], 0, al_len(mfn1[2]), xa_air_ra_res_loc_map(ra1), nth(0, sc), {}, {})), 0))

# One target's `f64` remat check through the backend allocation `rm` (xa-be-x64-ra-remat / xa-be-a64-ra-remat):
# the function was split, the frame is strictly smaller than the unsplit allocation's, the post-RA checker accepts it
# and no cheap `f64` constant is left in a stack slot.
def xa_air_ra_bs_rf64_ok_p(air_fn, mir0, rm, target):
    ra0 = xa_air_ra_allocate(nth(0, mir0), target)
    mfn1 = nth(0, nth(1, rm))
    ra1 = nth(2, rm)
    return (
        (
            (
                xa_air_ra_bs_rf64_none_left_p(nth(0, rm), mfn1, ra1, target)
                if (not (head(xa_air_ra_check_result(mfn1, target, ra1)) is None))
                else None
            )
            if (xa_air_ra_res_total_frame_bytes(ra1) < xa_air_ra_res_total_frame_bytes(ra0))
            else None
        )
        if (not al_eq(nth(0, rm), air_fn))
        else None
    )

# Bench-suite group: x86-64 splits `+0.0` across calls before allocation (no callee-saved FP register), AArch64 keeps
# the two-constant fixture in callee-saved FP registers (unsplit) and rematerializes the spilled `fmov` immediates of
# the 12-constant fixture by the spill-driven retry, both with a clean post-RA check and a smaller frame.
def xa_air_ra_bs_remat_f64(tx64, ta64):
    f0 = tail(xa_air_parse_func(head(xa_std_parse_lisp(xa_air_ra_bs_remat_f64_src(0)))))
    f12 = tail(xa_air_parse_func(head(xa_std_parse_lisp(xa_air_ra_bs_remat_f64_src(12)))))
    return (
        (
            xa_air_ra_bs_rf64_ok_p(f12, xa_be_a64_build_mir_with_scan(f12, ta64, None), xa_be_a64_ra_remat(f12, None, True, ta64, None), ta64)
            if al_eq(xa_air_ra_remat_presplit(f0, ta64), f0)
            else None
        )
        if al_truthy(xa_air_ra_bs_rf64_ok_p(f0, xa_be_x64_build_mir(f0, tx64), xa_be_x64_ra_remat(f0, None, True, tx64, None), tx64))
        else None
    )

# AIR-L loop-coalescing fixture 1: four `val` accumulators updated through raw arithmetic and re-tagged with
# `l.fix.word`, so every update can stay in its loop parameter's register.
def xa_air_ra_bs_lc_src1():
    return ("(func lc ((n val) (i val) (a val) (b val) (c val)) -> (val) (attrs (effects div)) " + "(block entry ((n val) (i val) (a val) (b val) (c val)) (jump hd i a b c)) " + "(block hd ((i1 val) (a1 val) (b1 val) (c1 val)) (attrs loop-header) " + "(= (li i64) (l.val.bits i1)) (= (ln i64) (l.val.bits n)) (= (k b1) (l.lt li ln)) (br k body ex)) " + "(block body () (= (la i64) (l.val.bits a1)) (= (lb i64) (l.val.bits b1)) (= (lc i64) (l.val.bits c1)) " + "(= (ni i64) (l.add li (i 8))) (= (na i64) (l.add la li)) (= (nb i64) (l.xor lb (i 16))) " + "(= (nc i64) (l.sub lc (i 24))) (= (vc val) (l.fix.word nc) (attr tag0 t)) " + "(= (vb val) (l.fix.word nb) (attr tag0 t)) (= (va val) (l.fix.word na) (attr tag0 t)) " + "(= (vi val) (l.fix.word ni) (attr tag0 t)) (jump hd vi va vb vc)) " + "(block ex () (= (r1 i64) (l.val.bits a1)) (= (r2 i64) (l.val.bits b1)) (= (r3 i64) (l.add r1 r2)) " + "(= (r val) (l.fix.word r3)) (ret r)))")

# AIR-L loop-coalescing fixture 2: a loop join whose parameter is fed by a hot fast path and two cold runtime calls (both
# results in the return register), so the edge weights, not the partner count, steer the parameter to the hot value.
def xa_air_ra_bs_lc_src2():
    return ("(func lj ((n val) (i val) (a val)) -> (val) (attrs (effects read write alloc move hp trap div)) " + "(block entry ((n val) (i val) (a val)) (jump hd i a)) " + "(block hd ((i1 val) (a1 val)) (attrs loop-header) " + "(= (li i64) (l.val.bits i1)) (= (ln i64) (l.val.bits n)) (= (k b1) (l.lt li ln)) (br k body ex)) " + "(block body () (= (la i64) (l.val.bits a1)) (= (sh i64) (l.shl la (i 1))) (= (ov b1) (l.lt sh la)) " + "(br ov cold1 chk)) " + "(block chk () (= (z b1) (l.eq sh (i 0))) (br z cold2 hot)) " + "(block hot () (= (vf val) (l.fix.word sh) (attr tag0 t)) (jump join vf)) " + "(block cold1 () (attrs cold) (= (vb val) (call.rt (sym rt_i64_to_val) sh)) (jump join vb)) " + "(block cold2 () (attrs cold) (= (vc val) (call.rt (sym rt_i64_to_val) la)) (jump join vc)) " + "(block join ((p val)) (= (lp i64) (l.val.bits p)) (= (na i64) (l.and lp (i 65528))) " + "(= (ni i64) (l.add li (i 8))) (= (va val) (l.fix.word na) (attr tag0 t)) " + "(= (vi val) (l.fix.word ni) (attr tag0 t)) (jump hd vi va)) " + "(block ex () (ret a1)))")

# True when the vregs named `a` and `b` share one register in the backend allocation `rm` (`(air-fn mir-res ra-res)`).
def xa_air_ra_bs_lc_same_p(rm, a, b):
    vmap = nth(1, nth(1, rm))
    lm = xa_air_ra_res_loc_map(nth(2, rm))
    la = lm.get(xa_air_ra_vmap_get(vmap, a))
    return (stringp(la) and al_equal(la, lm.get(xa_air_ra_vmap_get(vmap, b))))

# One target's loop-coalescing check of the backend allocation `rm` of a fixture: the post-RA checker accepts it,
# the allocator sees the loop, the hot loop blocks need at most `max-movs` register moves and (when `a` is a name) vregs `a` and `b` share a register.
def xa_air_ra_bs_lc_ok_p(rm, target, max_movs, a, b):
    mfn = nth(0, nth(1, rm))
    res = nth(2, rm)
    return (
        (
            (
                (True if (a is None) else xa_air_ra_bs_lc_same_p(rm, a, b))
                if (nth(1, xa_air_ra_loop_stats_res(mfn, res, xa_air_ra_ls_fw(rm, target))) <= max_movs)
                else None
            )
            if (not (xa_air_ra_loop_depths(xa_air_ra_res_order(res), mfn[3]) is None))
            else None
        )
        if (not (head(xa_air_ra_check_result(mfn, target, res)) is None))
        else None
    )

# Bench-suite group: the loop accumulators of fixture 1 keep their registers across the backedge (x86-64: only the
# induction update, whose old value is still read, moves; AArch64: one move), and the join parameter of fixture 2
# shares the hot path's register (the moves go to the cold call edges) on both targets.
def xa_air_ra_bs_loop_coalesce(tx64, ta64):
    f1 = tail(xa_air_parse_func(head(xa_std_parse_lisp(xa_air_ra_bs_lc_src1()))))
    f2 = tail(xa_air_parse_func(head(xa_std_parse_lisp(xa_air_ra_bs_lc_src2()))))
    return (
        (
            (
                xa_air_ra_bs_lc_ok_p(xa_be_a64_ra_remat(f2, None, True, ta64, None), ta64, 4, "p", "sh")
                if al_truthy(xa_air_ra_bs_lc_ok_p(xa_be_x64_ra_remat(f2, None, True, tx64, None), tx64, 2, "p", "sh"))
                else None
            )
            if al_truthy(xa_air_ra_bs_lc_ok_p(xa_be_a64_ra_remat(f1, None, True, ta64, None), ta64, 1, None, None))
            else None
        )
        if al_truthy(xa_air_ra_bs_lc_ok_p(xa_be_x64_ra_remat(f1, None, True, tx64, None), tx64, 2, None, None))
        else None
    )

# Loop depth of block `b` under the depth vector `dv` (nil: no loop), 0 for a cold block.
def xa_air_ra_ls_depth(blks, dv, b):
    if ((dv is None) or al_truthy((al_vec_ref(blks, b))[2])):
        return 0
    else:
        return al_vec_ref(dv, b)

# `(total . in-loop)` edge-copy moves of the resolved parallel copies `pcs` (`(bid succ movs)` entries).
def xa_air_ra_ls_edge_movs(pcs, blks, dv, tot, lp):
    if (pcs is None):
        return cons(tot, lp)
    else:
        pc = head(pcs)
        k = xa_list_len(nth(2, pc))
        in_p = (
            al_bool((xa_air_ra_ls_depth(blks, dv, nth(0, pc)) > 0)) and
            al_bool((xa_air_ra_ls_depth(blks, dv, nth(1, pc)) > 0))
        )
        return xa_air_ra_ls_edge_movs(tail(pcs), blks, dv, al_wrap((tot + k)), (al_wrap((lp + k)) if al_truthy(in_p) else lp))

# Operands of `opnds` whose vreg lives in a stack slot of `loc-map`, added to `acc`.
def xa_air_ra_ls_slot_opnds(opnds, loc_map, acc):
    if (opnds is None):
        return acc
    else:
        return xa_air_ra_ls_slot_opnds(tail(opnds), loc_map, (al_wrap((acc + 1)) if al_truthy(xa_air_ra_any_slot_p(loc_map.get(head(opnds)[1]))) else acc))

# Register moves operand constraints of `opnds` (uses, or defs with uses `uses`) need under `loc-map`: a fixed
# register other than the location, or a tied def away from its source.
def xa_air_ra_ls_con_movs(opnds, uses, loc_map, acc):
    if (opnds is None):
        return acc
    else:
        o = head(opnds)
        con = o[2]
        loc = loc_map.get(o[1])
        k = (0 if (not pairp(con)) else ((0 if al_equal(loc, nth(1, con)) else 1) if al_eq(head(con), sym("fixed")) else ((0 if al_equal(loc, loc_map.get((nth(nth(1, con), uses))[1])) else 1) if (al_eq(head(con), sym("tied")) and numberp(nth(1, con)) and (nth(1, con) < xa_list_len(uses))) else 0)))
        return xa_air_ra_ls_con_movs(tail(opnds), uses, loc_map, al_wrap((acc + k)))

# 1 when the single-def re-typing instruction `mi` (lowered to a register move) moves between two different
# locations under `lx` = `#(loc-map fw)`, else 0. An `l.fix.word` counts when `fw` is t (x86-64: two-address, so a
# different destination costs a move) or holds its def (AArch64: a proven tag makes it a plain move, else one `and`).
def xa_air_ra_ls_copy_mov(mi, lx):
    op = mi[0]
    uses = mi[1]
    defs = mi[2]
    lm = lx[0]
    fw = lx[1]
    if (pairp(uses) and
        (tail(uses) is None) and
        pairp(defs) and
        (tail(defs) is None) and
        (al_truthy(xa_air_ra_copy_op_p(op)) or
            (al_equal(op, "l.fix.word") and
                (al_eq(fw, True) or ((not (fw is None)) and (head(defs)[1] in fw))))) and
        (not al_equal(lm.get(head(uses)[1]), lm.get(head(defs)[1])))):
        return 1
    else:
        return 0

# `(moves . slot-refs)` of the instructions `minsts[i..n)` added to `acc`: constraint and copy moves, and stack-slot
# operand references (`lx` as in xa-air-ra-ls-copy-mov).
def xa_air_ra_ls_slot_insts(minsts, i, n, lx, acc):
    if (i >= n):
        return acc
    else:
        mi = al_vec_ref(minsts, i)
        uses = mi[1]
        defs = mi[2]
        lm = lx[0]
        mv = al_wrap((xa_air_ra_ls_copy_mov(mi, lx) + xa_air_ra_ls_con_movs(defs, uses, lm, xa_air_ra_ls_con_movs(uses, uses, lm, 0))))
        return xa_air_ra_ls_slot_insts(minsts, al_wrap((i + 1)), n, lx, cons(
            al_wrap((head(acc) + mv)),
            xa_air_ra_ls_slot_opnds(defs, lm, xa_air_ra_ls_slot_opnds(uses, lm, tail(acc)))
        ))

# `(moves . slot-refs)` (xa-air-ra-ls-slot-insts) inside the hot loop blocks of `ord`.
def xa_air_ra_ls_slot_refs(ord, blks, dv, lx, acc):
    if (ord is None):
        return acc
    else:
        b = head(ord)
        return xa_air_ra_ls_slot_refs(tail(ord), blks, dv, lx, (
            (lambda mis: xa_air_ra_ls_slot_insts(mis, 0, al_len(mis), lx, acc))((al_vec_ref(blks, b))[4])
            if (xa_air_ra_ls_depth(blks, dv, b) > 0)
            else acc
        ))

# Execution-weighted move cost of an allocation: every edge-copy move, constraint or copy move and stack-slot operand
# reference of `ord`'s blocks times its block's spill weight (xa-air-ra-w-blk-bw), with edge copies `pcs`.
def xa_air_ra_ls_wcost(ord, blks, dv, lx, pcs, acc):
    if pairp(pcs):
        pc = head(pcs)
        return xa_air_ra_ls_wcost(ord, blks, dv, lx, tail(pcs), al_wrap((acc + al_wrap((xa_list_len(nth(2, pc)) * xa_air_ra_w_blk_bw(al_vec_ref(blks, nth(0, pc)), nth(0, pc), dv))))))
    elif (ord is None):
        return acc
    else:
        b = head(ord)
        blk = al_vec_ref(blks, b)
        mis = blk[4]
        r = xa_air_ra_ls_slot_insts(mis, 0, al_len(mis), lx, cons(0, 0))
        return xa_air_ra_ls_wcost(tail(ord), blks, dv, lx, None, al_wrap((acc + al_wrap((al_wrap((head(r) + tail(r))) * xa_air_ra_w_blk_bw(blk, b, dv))))))

# Vreg IDs (under the MIR name map `vmap`) of the `l.fix.word` definitions of `insts[i..n)` with a proven tag
# (`tag0`), added to `m`.
def xa_air_ra_ls_tag0_insts(insts, i, n, vmap, m):
    if (i >= n):
        return m
    else:
        ins = al_vec_ref(insts, i)
        dsts = xa_air_inst_dsts(ins)
        vid = (
            xa_air_ra_vmap_get(vmap, nth(0, head(dsts)))
            if (al_equal(str(xa_air_inst_op(ins)), "l.fix.word") and
                pairp(dsts) and
                al_truthy(xa_be_a64_attr_flag_p(xa_air_inst_attrs(ins), "tag0")))
            else None
        )
        return xa_air_ra_ls_tag0_insts(insts, al_wrap((i + 1)), n, vmap, (map_put(m, vid, True) if numberp(vid) else m))

# xa-air-ra-ls-tag0-insts over every block of `blocks` from `b`.
def xa_air_ra_ls_tag0(blocks, b, vmap, m):
    if (b >= al_len(blocks)):
        return m
    else:
        insts = xa_air_blk_insts(al_vec_ref(blocks, b))
        return xa_air_ra_ls_tag0(blocks, al_wrap((b + 1)), vmap, xa_air_ra_ls_tag0_insts(insts, 0, al_len(insts), vmap, m))

# Number of vregs `vregs[i..n)` placed in a stack slot.
def xa_air_ra_ls_n_slots(vregs, i, n, loc_map, acc):
    if (i >= n):
        return acc
    else:
        return xa_air_ra_ls_n_slots(vregs, al_wrap((i + 1)), n, loc_map, (
            al_wrap((acc + 1))
            if al_truthy(xa_air_ra_any_slot_p(loc_map.get((al_vec_ref(vregs, i))[0])))
            else acc
        ))

# Statistics `(edge-movs loop-movs loop-slot-refs slots callee-saves frame-bytes wcost)` of allocation `res` of `mfn`
# (MIR-level estimates: an instruction may count both a copy and a constraint move, and an operand per reference):
# all edge-copy moves; the register moves inside hot loop blocks (their outgoing edge copies, unmet fixed and tied
# constraints and re-typing copies between two registers); the stack-slot operand references there (reloads and spill
# stores); the stack-slot vregs; the callee-saved registers saved; the frame size; the weighted cost xa-air-ra-ls-wcost
# (`fw`: the `l.fix.word` move rule of xa-air-ra-ls-copy-mov).
def xa_air_ra_loop_stats_res(mfn, res, fw):
    blks = mfn[3]
    vregs = mfn[2]
    ord = xa_air_ra_res_order(res)
    dv = xa_air_ra_loop_depths(ord, blks)
    lm = xa_air_ra_res_loc_map(res)
    lx = [lm, fw]
    em = xa_air_ra_ls_edge_movs(xa_air_ra_res_parcopies(res), blks, dv, 0, 0)
    sr = xa_air_ra_ls_slot_refs(ord, blks, dv, lx, cons(0, 0))
    return [
        head(em),
        al_wrap((tail(em) + head(sr))),
        tail(sr),
        xa_air_ra_ls_n_slots(vregs, 0, al_len(vregs), lm, 0),
        al_wrap((xa_list_len(xa_air_ra_res_saved_roots(res)) + al_wrap((xa_list_len(xa_air_ra_res_saved_rawsave(res)) + xa_list_len(xa_air_ra_res_saved_fpsave(res)))))),
        xa_air_ra_res_total_frame_bytes(res),
        xa_air_ra_ls_wcost(ord, blks, dv, lx, xa_air_ra_res_parcopies(res), 0)
    ]

# Per-target statistics of AIR-L function `fn` through the backend rematerializing allocations.
def xa_air_ra_loop_stats_fn(fn, tx, ta):
    rx = xa_be_x64_ra_remat(fn, None, None, tx, None)
    ra = xa_be_a64_ra_remat(fn, None, None, ta, None)
    return [
        xa_air_fn_name(fn),
        cons(sym("x64"), xa_air_ra_loop_stats_res(nth(0, nth(1, rx)), nth(2, rx), xa_air_ra_ls_fw(rx, tx))),
        cons(sym("a64"), xa_air_ra_loop_stats_res(nth(0, nth(1, ra)), nth(2, ra), xa_air_ra_ls_fw(ra, ta)))
    ]

# The `l.fix.word` move rule (xa-air-ra-ls-copy-mov) of the backend allocation `rm` (`(air-fn mir-res ra-res)`) on
# `target`: t on x86-64, else the proven-tag definitions of its final function.
def xa_air_ra_ls_fw(rm, target):
    if al_equal(xa_air_ra_tgt_name(target), "x86-64"):
        return True
    else:
        return xa_air_ra_ls_tag0(xa_air_fn_blocks(nth(0, rm)), 0, nth(1, nth(1, rm)), {})

# Statistics of the `func` forms of `forms` whose names do not start with `xa-` (the embedded standard library).
def xa_air_ra_loop_stats_forms(forms, tx, ta, acc):
    if (forms is None):
        return reverse(acc)
    elif (pairp(head(forms)) and
        al_equal(xa_air_ident_str(head(head(forms))), "func") and
        (not al_truthy(xa_air_ra_parcopy_starts_with_p(xa_air_ident_str(nth(1, head(forms))), "xa-")))):
        pr = xa_air_parse_func(head(forms))
        return xa_air_ra_loop_stats_forms(tail(forms), tx, ta, cons(
            (
                xa_air_ra_loop_stats_fn(tail(pr), tx, ta)
                if al_truthy(head(pr))
                else [xa_air_ident_str(nth(1, head(forms))), sym("error"), tail(pr)]
            ),
            acc
        ))
    else:
        return xa_air_ra_loop_stats_forms(tail(forms), tx, ta, acc)

# `--call xa-air-ra-loop-stats --aln-file-arg <air-l>`: per-function loop allocation statistics of an AIR-L module
# dump (`alien --emit-air-l`, or bare `func` forms), one `(name (x64 ...) (a64 ...))` entry each (fields as
# xa-air-ra-loop-stats-res), or `(name error msg)` for a function that does not parse.
def xa_air_ra_loop_stats(forms):
    fs = (tail(head(forms)) if (pairp(forms) and
        pairp(head(forms)) and
        al_equal(xa_air_ident_str(head(head(forms))), "air-module")) else (forms if pairp(forms) else None))
    return xa_air_ra_loop_stats_forms(fs, xa_air_ra_target_x64(), xa_air_ra_target_a64(), None)

# Updates `(child . depth)` in alist `al` to keep the maximum enclosing loop depth for `child`.
# local
def xa_air_ra_rpo_alist_max(al, child, depth, acc):
    if (al is None):
        return cons(cons(child, depth), acc)
    elif al_num_eq(head(head(al)), child):
        return xa_rev_prepend(
            acc,
            cons(cons(child, (depth if (depth > tail(head(al))) else tail(head(al)))), tail(al))
        )
    else:
        return xa_air_ra_rpo_alist_max(tail(al), child, depth, cons(head(al), acc))

# Marks every `(parent -> child)` DFS-path edge from backedge source down to loop header `hd` with `hd`'s depth.
# local
def xa_air_ra_rpo_mark_path(frames, hd, depth, heads):
    if ((frames is None) or
        (depth <= 0) or
        al_num_eq(head(head(frames)), hd) or
        (tail(frames) is None)):
        return heads
    else:
        child = head(head(frames))
        parent = head(head(tail(frames)))
        cur = heads.get(parent)
        return xa_air_ra_rpo_mark_path(tail(frames), hd, depth, map_put(heads, parent, xa_air_ra_rpo_alist_max(cur, child, depth, None)))

# Inserts successor `s` (of loop depth `ds`) into `acc` sorted stably by ascending loop depth.
# local
def xa_air_ra_rpo_ins_depth(s, ds, al, xs, acc):
    if (xs is None):
        return reverse(cons(s, acc))
    elif (ds < xa_air_ra_rpo_edge_depth(head(xs), al)):
        return xa_rev_prepend(acc, cons(s, xs))
    else:
        return xa_air_ra_rpo_ins_depth(s, ds, al, tail(xs), cons(head(xs), acc))

# Sorts hot successors stably by ascending innermost loop depth (outer/exit first in DFS -> inner body first in RPO).
# local
def xa_air_ra_rpo_sort_hot(ss, al, acc):
    if (ss is None):
        return acc
    else:
        s = head(ss)
        return xa_air_ra_rpo_sort_hot(tail(ss), al, xa_air_ra_rpo_ins_depth(s, xa_air_ra_rpo_edge_depth(s, al), al, acc, None))

# Builds full per-register occupancy lists `(end . (ranges . iv))` from all register-assigned intervals in `ivs`.
def xa_air_ra_lx_refill_occ(ivs, loc_map, idx_m, occ):
    if (ivs is None):
        return occ
    else:
        iv = head(ivs)
        s = iv[2]
        loc = (None if (s < 0) else loc_map.get(iv[0]))
        i = (idx_m.get(loc) if stringp(loc) else None)
        return xa_air_ra_lx_refill_occ(tail(ivs), loc_map, idx_m, (
            occ
            if (i is None)
            else vec_set(occ, i, cons(cons(iv[3], cons(xa_air_ra_iv_ranges(iv), iv)), al_vec_ref(occ, i)))
        ))

# Tags each spilled interval with negated spill weight so `xa-air-ra-sort-car` orders heaviest spills first.
# local
def xa_air_ra_lx_refill_tag(spills, wm, acc):
    if (spills is None):
        return xa_air_ra_sort_car(acc)
    else:
        iv = head(spills)
        return xa_air_ra_lx_refill_tag(tail(spills), wm, cons(cons(al_wrap((0 - xa_air_ra_iv_weight(iv[0], wm))), iv), acc))

# Picks the first register in `cands` present in `elig` whose full occupancy list in `occ` does not meet `rs`, or -1.
# local
def xa_air_ra_lx_refill_pick(cands, elig: int, occ, rs) -> int:
    if (cands is None):
        return -1
    else:
        r = head(cands)
        if ((not al_num_eq((elig & al_wrap((1 << (r & 63)))), 0)) and
            al_truthy(xa_air_ra_lx_fits_all_p(al_vec_ref(occ, r), rs))):
            return r
        else:
            return xa_air_ra_lx_refill_pick(tail(cands), elig, occ, rs)

# Retries spilled intervals against full occupancy after eviction freed earlier holes (preferring zero-new-save regs).
# local
def xa_air_ra_lx_refill_loop(pairs, cx, loc_map, occ, used: int, rem):
    if (pairs is None):
        return [loc_map, rem, used, occ]
    else:
        p = head(pairs)
        w = al_wrap((0 - head(p)))
        iv = tail(p)
        s = iv[2]
        code0 = (None if (s < 0) else xa_air_ra_lx_cand_code(iv, cx[3]))
        if (code0 is None):
            return xa_air_ra_lx_refill_loop(tail(pairs), cx, loc_map, occ, used, cons(iv, rem))
        else:
            rs = xa_air_ra_iv_ranges(iv)
            rp = cx[12]
            val_p = al_bool(al_num_eq(code0, 1))
            hot = ((xa_air_ra_raw_hot_p(rp, rs) if (not (rp is None)) else None) if al_truthy(val_p) else None)
            code = (9 if al_truthy(hot) else code0)
            cands = al_vec_ref(cx[6], code)
            pmask = cx[7]
            cmask = (pmask[1] if al_truthy(hot) else (xa_air_ra_bm_andnot(pmask[1], pmask[0]) if (al_truthy(val_p) and (xa_air_ra_iv_class(iv) in cx[13])) else al_vec_ref(pmask, code)))
            elig = xa_air_ra_bm_andnot(cmask, xa_air_ra_lx_clob_mask(iv, cx))
            elig1 = (elig & (cx[10] | used))
            fi = xa_air_ra_lx_cand_idx(iv[6], cx[5], elig1)
            tl = (None if (iv[7] is None) else loc_map.get(iv[7]))
            ti = (xa_air_ra_lx_cand_idx(tl, cx[5], elig1) if stringp(tl) else -1)
            pi = (
                -1
                if al_num_eq(elig1, 0)
                else xa_air_ra_lx_partner_w(iv, elig1, occ, rs, s, 0, loc_map, cx[5], cx)
            )
            r0 = (fi if ((fi >= 0) and al_truthy(xa_air_ra_lx_fits_all_p(al_vec_ref(occ, fi), rs))) else (ti if ((ti >= 0) and al_truthy(xa_air_ra_lx_fits_all_p(al_vec_ref(occ, ti), rs))) else (pi if (pi >= 0) else (xa_air_ra_lx_refill_pick(cands, elig1, occ, rs) if (not al_num_eq(elig1, 0)) else -1))))
            r = (
                xa_air_ra_lx_refill_pick(cands, elig, occ, rs)
                if ((r0 < 0) and (w >= 40) and (not al_num_eq(elig, elig1)))
                else r0
            )
            if (r < 0):
                return xa_air_ra_lx_refill_loop(tail(pairs), cx, loc_map, occ, used, cons(iv, rem))
            else:
                return xa_air_ra_lx_refill_loop(tail(pairs), cx, map_put(loc_map, iv[0], al_vec_ref(cx[4], r)), vec_set(occ, r, cons(cons(iv[3], cons(rs, iv)), al_vec_ref(occ, r))), (used | al_wrap((1 << (r & 63)))), rem)

# Post-scan spill refill and edge-copy recoalescing: refills spills freed by eviction and recoalesces edge-copy
# intervals into already-used partner registers (running recoalesce-only when eviction did not run and edges exist).
def xa_air_ra_lx_refill_spills(sorted_ivs, cx, st):
    spills = st[2]
    wm = st[3]
    if ((spills is None) or vecp(wm)):
        if (al_len(cx) > 16):
            return xa_air_ra_lx_recoal_only(sorted_ivs, cx, st)
        else:
            return st
    else:
        n = al_len(cx[4])
        occ = xa_air_ra_lx_refill_occ(sorted_ivs, st[0], cx[5], xa_air_list_to_vec(xa_air_ra_lx_nils(n, None)))
        hk = xa_air_ra_lx_refill_split(xa_air_ra_lx_refill_tag(spills, wm, None), 256, None)
        res0 = xa_air_ra_lx_refill_loop(head(hk), cx, st[0], occ, st[4], None)
        res = [nth(0, res0), xa_air_ra_lx_refill_rest(tail(hk), nth(1, res0)), nth(2, res0), nth(3, res0)]
        lm1 = xa_air_ra_lx_recoal_loop(sorted_ivs, cx, nth(0, res), nth(3, res), nth(2, res))
        return [lm1, st[1], nth(1, res), wm, nth(2, res), st[5]]

# True when AIR-L instruction `ins` is an x86-64 RIP-relative global constant (`imm-t`, `imm-sym`, or empty `imm-str`).
# local
def xa_air_ra_remat_rip_p(ins):
    return (
        (
            (
                lambda args:
                    (
                        (
                            (
                                lambda tag:
                                    (al_eq(tag, sym("imm-t")) or (al_eq(tag, sym("imm-sym")) or al_eq(tag, sym("imm-str"))))
                            )(head(head(args)))
                            if pairp(head(args))
                            else None
                        )
                        if pairp(args)
                        else None
                    )
            )(xa_air_inst_args(ins))
            if al_equal(str(xa_air_inst_op(ins)), "h.const")
            else None
        )
        if (not (ins is None))
        else None
    )

# True when any name in `ks` maps in `defs` to a RIP-relative global constant.
# local
def xa_air_ra_remat_any_rip_p(ks, defs):
    if (ks is None):
        return None
    elif al_truthy(xa_air_ra_remat_rip_p(defs.get(head(ks)))):
        return True
    else:
        return xa_air_ra_remat_any_rip_p(tail(ks), defs)

# Drops all RIP-relative global constants from `split` (preserving immediates and f64 zero).
# local
def xa_air_ra_remat_drop_rips(ks, defs, split):
    if (ks is None):
        return split
    elif al_truthy(xa_air_ra_remat_rip_p(defs.get(head(ks)))):
        return xa_air_ra_remat_drop_rips(tail(ks), defs, map_del(split, head(ks)))
    else:
        return xa_air_ra_remat_drop_rips(tail(ks), defs, split)

# Increments use counts in `cnts` for every variable in `vns` present in `rips`.
# local
def xa_air_ra_remat_bump_uses(vns, rips, cnts):
    if (vns is None):
        return cnts
    else:
        vn = head(vns)
        return xa_air_ra_remat_bump_uses(tail(vns), rips, (
            (lambda c: map_put(cnts, vn, (1 if (c is None) else al_wrap((c + 1)))))(cnts.get(vn))
            if (vn in rips)
            else cnts
        ))

# Counts uses of RIP-relative candidates across instructions `i..n` of one block.
# local
def xa_air_ra_remat_cnt_insts(insts, i: int, n: int, rips, cnts):
    if (i >= n):
        return cnts
    else:
        return xa_air_ra_remat_cnt_insts(insts, al_wrap((i + 1)), n, rips, xa_air_ra_remat_bump_uses(xa_air_ra_remat_all_vars(xa_air_inst_args(al_vec_ref(insts, i)), None), rips, cnts))

# Counts uses of RIP-relative candidates across blocks `b..nb`.
# local
def xa_air_ra_remat_cnt_blks(blocks, b: int, nb: int, rips, cnts):
    if (b >= nb):
        return cnts
    else:
        blk = al_vec_ref(blocks, b)
        is_ = xa_air_blk_insts(blk)
        c1 = xa_air_ra_remat_cnt_insts(is_, 0, al_len(is_), rips, cnts)
        tm = xa_air_blk_term(blk)
        return xa_air_ra_remat_cnt_blks(blocks, al_wrap((b + 1)), nb, rips, (
            c1
            if (tm is None)
            else xa_air_ra_remat_bump_uses(xa_air_ra_remat_all_vars(xa_air_term_args(tm), None), rips, c1)
        ))

# Drops RIP-relative candidates from `split` whose use count in `cnts` exceeds `max-uses`.
# local
def xa_air_ra_remat_prune_rip_uses(ks, defs, cnts, max_uses: int, split):
    if (ks is None):
        return split
    elif (al_truthy(xa_air_ra_remat_rip_p(defs.get(head(ks)))) and
        al_truthy((lambda c: (al_bool((not (c is None))) and al_bool((c > max_uses))))(cnts.get(head(ks))))):
        return xa_air_ra_remat_prune_rip_uses(tail(ks), defs, cnts, max_uses, map_del(split, head(ks)))
    else:
        return xa_air_ra_remat_prune_rip_uses(tail(ks), defs, cnts, max_uses, split)

# Filters `split` for x86-64 pre-allocation splitting: keeps RIP-relative symbol/t constants only in loop-free
# functions and with at most 3 uses (preventing loop-sinking and code bloat while freeing callee-saved roots across calls).
def xa_air_ra_remat_presplit_keep_blks(split, defs, target, air_fn):
    if (not al_equal(xa_air_ra_tgt_name(target), "x86-64")):
        return xa_air_ra_remat_keep_val(map_keys(split), defs, split)
    else:
        ks = map_keys(split)
        if (not al_truthy(xa_air_ra_remat_any_rip_p(ks, defs))):
            return split
        else:
            blocks = xa_air_fn_blocks(air_fn)
            nb = al_len(blocks)
            bi0 = xa_air_fn_blkidx(air_fn)
            bmap = (
                bi0
                if (mapp(bi0) and al_num_eq(al_len(bi0), nb))
                else xa_air_ra_bridge_blk_map_loop(blocks, 0, nb, {})
            )
            if al_truthy(xa_air_opt_licm_has_retreat_p(blocks, 0, nb, bmap)):
                return xa_air_ra_remat_drop_rips(ks, defs, split)
            else:
                return xa_air_ra_remat_prune_rip_uses(ks, defs, xa_air_ra_remat_cnt_blks(blocks, 0, nb, split, {}), 3, split)

# True when `op dsts args` is a spilled-only rematerializable `i64` constant `(l.add (i K) (i 0))` (any 64-bit `K` on
# x86-64 via single-insn `mov`/`movabs`; 16-bit single-insn `movz`/`movn` range on AArch64).
def xa_air_ra_remat_i64_p(op, dsts, args, tname):
    return (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            (
                                                (
                                                    (
                                                        (
                                                            (
                                                                lambda k:
                                                                    (
                                                                        numberp(k) and
                                                                        (
                                                                            al_bool((not f64p(k))) and
                                                                            (al_equal(tname, "x86-64") or (al_bool((k >= -65536)) and al_bool((k < 65536))))
                                                                        )
                                                                    )
                                                            )(nth(1, head(args)))
                                                            if al_equal(nth(1, nth(1, args)), 0)
                                                            else None
                                                        )
                                                        if pairp(tail(nth(1, args)))
                                                        else None
                                                    )
                                                    if al_eq(head(nth(1, args)), sym("imm-i"))
                                                    else None
                                                )
                                                if pairp(nth(1, args))
                                                else None
                                            )
                                            if pairp(tail(head(args)))
                                            else None
                                        )
                                        if al_eq(head(head(args)), sym("imm-i"))
                                        else None
                                    )
                                    if pairp(head(args))
                                    else None
                                )
                                if (tail(tail(args)) is None)
                                else None
                            )
                            if pairp(tail(args))
                            else None
                        )
                        if pairp(args)
                        else None
                    )
                    if al_equal(str(nth(1, head(dsts))), "i64")
                    else None
                )
                if (tail(dsts) is None)
                else None
            )
            if pairp(dsts)
            else None
        )
        if al_equal(op, "l.add")
        else None
    )

# True when `ins` is a wide 64-bit `i64` constant (needs 10-byte `movabs` on x86-64).
# local
def xa_air_ra_remat_wide_i64_p(ins):
    return (
        (
            (
                lambda args:
                    (
                        (
                            (
                                (lambda k: (al_bool((k < -2147483648)) or al_bool((k >= 2147483648))))(nth(1, head(args)))
                                if al_eq(head(head(args)), sym("imm-i"))
                                else None
                            )
                            if pairp(head(args))
                            else None
                        )
                        if pairp(args)
                        else None
                    )
            )(xa_air_inst_args(ins))
            if al_equal(str(xa_air_inst_op(ins)), "l.add")
            else None
        )
        if (not (ins is None))
        else None
    )

# Drops wide 64-bit `i64` constants with more than `max-uses` uses from `split` to avoid code bloat.
# local
def xa_air_ra_remat_prune_wide_i64(ks, defs, cnts, max_uses: int, split):
    if (ks is None):
        return split
    elif (al_truthy(xa_air_ra_remat_wide_i64_p(defs.get(head(ks)))) and
        al_truthy((lambda c: (al_bool((not (c is None))) and al_bool((c > max_uses))))(cnts.get(head(ks))))):
        return xa_air_ra_remat_prune_wide_i64(tail(ks), defs, cnts, max_uses, map_del(split, head(ks)))
    else:
        return xa_air_ra_remat_prune_wide_i64(tail(ks), defs, cnts, max_uses, split)

# True when any key of `ks` maps in `defs` to a wide 64-bit `i64` constant.
# local
def xa_air_ra_remat_any_wide_i64_p(ks, defs):
    if (ks is None):
        return None
    elif al_truthy(xa_air_ra_remat_wide_i64_p(defs.get(head(ks)))):
        return True
    else:
        return xa_air_ra_remat_any_wide_i64_p(tail(ks), defs)

# Prunes high-fanout wide 64-bit `i64` constants (> 8 uses) from spill-driven rematerialization set `split`.
def xa_air_ra_remat_filter_i64(blocks, nb: int, defs, split):
    ks = map_keys(split)
    if (not al_truthy(xa_air_ra_remat_any_wide_i64_p(ks, defs))):
        return split
    else:
        return xa_air_ra_remat_prune_wide_i64(ks, defs, xa_air_ra_remat_cnt_blks(blocks, 0, nb, split, {}), 8, split)

# Builds a map `vid -> t` for intervals in `ivs` that cross a call or safepoint.
# local
def xa_air_ra_rvb_cross_map(ivs, m):
    if (ivs is None):
        return m
    else:
        iv = head(ivs)
        return xa_air_ra_rvb_cross_map(tail(ivs), (map_put(m, iv[0], True) if al_truthy(xa_air_ra_iv_crosses_any_p(iv)) else m))

# Collects x86-64 GPR-resident `val` regs (`rm`), `i64` GPR/crossing-`'spill` locs (`vloc`), and whether any `i64` spilled.
# local
def xa_air_ra_rvb_locs(vregs, i: int, n: int, loc_map, cm, rm, vloc, i64sp):
    if (i >= n):
        return [rm, vloc, i64sp]
    else:
        vr = al_vec_ref(vregs, i)
        vid = vr[0]
        rep = vr[2]
        nm = vr[1]
        loc = loc_map.get(vid)
        sp = (xa_air_ra_any_slot_p(loc) if al_equal(rep, "i64") else None)
        return xa_air_ra_rvb_locs(vregs, al_wrap((i + 1)), n, loc_map, cm, (map_put(rm, nm, loc) if (al_equal(rep, "val") and stringp(loc)) else rm), (map_put(vloc, nm, loc) if (al_equal(rep, "i64") and stringp(loc)) else (map_put(vloc, nm, sym("spill")) if (al_truthy(sp) and (vid in cm)) else vloc)), (i64sp if al_truthy(i64sp) else sp))

# Scans block `b`'s instructions for `(l.val.bits fix_var)` copies (root-split GPR or spilled `i64`), nil on arena ops.
# local
def xa_air_ra_rvb_scan_insts(insts, i: int, n: int, b: int, valtbl, rm, vloc, defs, bad, vbd, dup):
    if (i >= n):
        return cons(vbd, dup)
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        if (al_equal(op, "h.arena.enter") or al_equal(op, "h.arena.exit")):
            return None
        else:
            ds = xa_air_inst_dsts(ins)
            as_ = xa_air_inst_args(ins)
            hit = (
                (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            (
                                                lambda y:
                                                    (
                                                        lambda x:
                                                            (
                                                                lambda ly:
                                                                    (
                                                                        lambda rx:
                                                                            (
                                                                                lambda rt:
                                                                                    (
                                                                                        lambda ent:
                                                                                            (
                                                                                                (
                                                                                                    (
                                                                                                        (
                                                                                                            (
                                                                                                                (
                                                                                                                    (xa_air_v_has_fact_p(nth(2, ent), "fix") if (not (ent is None)) else None)
                                                                                                                    if (not (y in bad))
                                                                                                                    else None
                                                                                                                )
                                                                                                                if (not (y in defs))
                                                                                                                else None
                                                                                                            )
                                                                                                            if (not (x in defs))
                                                                                                            else None
                                                                                                        )
                                                                                                        if al_truthy((
                                                                                                            True
                                                                                                            if al_eq(ly, sym("spill"))
                                                                                                            else (al_bool((not al_equal(ly, rx))) if al_truthy(rt) else None)
                                                                                                        ))
                                                                                                        else None
                                                                                                    )
                                                                                                    if (not (ly is None))
                                                                                                    else None
                                                                                                )
                                                                                                if (not (rx is None))
                                                                                                else None
                                                                                            )
                                                                                    )((None if (rx is None) else xa_air_v_val_entry(x, valtbl)))
                                                                            )((al_equal(rx, "rbx") or (al_equal(rx, "r14") or al_equal(rx, "r15"))))
                                                                    )(rm.get(x))
                                                            )(vloc.get(y))
                                                    )(nth(1, head(as_)))
                                            )(nth(0, head(ds)))
                                            if al_eq(head(head(as_)), sym("var"))
                                            else None
                                        )
                                        if pairp(head(as_))
                                        else None
                                    )
                                    if (tail(as_) is None)
                                    else None
                                )
                                if pairp(as_)
                                else None
                            )
                            if al_equal(str(nth(1, head(ds))), "i64")
                            else None
                        )
                        if (tail(ds) is None)
                        else None
                    )
                    if pairp(ds)
                    else None
                )
                if al_equal(op, "l.val.bits")
                else None
            )
            if (not al_truthy(hit)):
                return xa_air_ra_rvb_scan_insts(insts, al_wrap((i + 1)), n, b, valtbl, rm, vloc, defs, bad, vbd, dup)
            else:
                y = nth(0, head(ds))
                return xa_air_ra_rvb_scan_insts(insts, al_wrap((i + 1)), n, b, valtbl, rm, vloc, defs, bad, (vbd if (y in dup) else (map_del(vbd, y) if (y in vbd) else map_put(vbd, y, cons(b, ins)))), (map_put(dup, y, True) if (y in vbd) else dup))

# Scans blocks `b..nb` for GPR-resident `(l.val.bits fix_var)` copies, returning nil if any block uses arenas.
# local
def xa_air_ra_rvb_scan_blks(blocks, b: int, nb: int, valtbl, rm, vloc, defs, bad, vbd, dup):
    if (b >= nb):
        return vbd
    else:
        is_ = xa_air_blk_insts(al_vec_ref(blocks, b))
        r = xa_air_ra_rvb_scan_insts(is_, 0, al_len(is_), b, valtbl, rm, vloc, defs, bad, vbd, dup)
        if (r is None):
            return None
        else:
            return xa_air_ra_rvb_scan_blks(blocks, al_wrap((b + 1)), nb, valtbl, rm, vloc, defs, bad, head(r), tail(r))

# Updates `(count . cross-blk-p)` in `uc` for uses in `vns` inside block `b`.
# local
def xa_air_ra_rvb_bump(vns, b: int, vbd, uc):
    if (vns is None):
        return uc
    else:
        vn = head(vns)
        return xa_air_ra_rvb_bump(tail(vns), b, vbd, (
            uc
            if (not (vn in vbd))
            else (
                lambda cur, xb:
                    map_put(uc, vn, (cons(1, xb) if (cur is None) else cons(al_wrap((head(cur) + 1)), al_or(tail(cur), lambda: xb))))
            )(uc.get(vn), al_bool((not al_num_eq(b, head(vbd.get(vn))))))
        ))

# Counts uses and cross-block flag for `vbd` across `insts[i..n)` of block `b`.
# local
def xa_air_ra_rvb_cnt_insts(insts, i: int, n: int, b: int, vbd, uc):
    if (i >= n):
        return uc
    else:
        return xa_air_ra_rvb_cnt_insts(insts, al_wrap((i + 1)), n, b, vbd, xa_air_ra_rvb_bump(xa_air_ra_remat_all_vars(xa_air_inst_args(al_vec_ref(insts, i)), None), b, vbd, uc))

# Counts uses and cross-block flag for `vbd` across blocks `b..nb`.
# local
def xa_air_ra_rvb_cnt_blks(blocks, b: int, nb: int, vbd, uc):
    if (b >= nb):
        return uc
    else:
        blk = al_vec_ref(blocks, b)
        is_ = xa_air_blk_insts(blk)
        tm = xa_air_blk_term(blk)
        u1 = xa_air_ra_rvb_cnt_insts(is_, 0, al_len(is_), b, vbd, uc)
        return xa_air_ra_rvb_cnt_blks(blocks, al_wrap((b + 1)), nb, vbd, (
            u1
            if (tm is None)
            else xa_air_ra_rvb_bump(xa_air_ra_remat_all_vars(xa_air_term_args(tm), None), b, vbd, u1)
        ))

# Returns the list of cross-block `l.val.bits` candidate names from `ks` with 1..6 uses.
# local
def xa_air_ra_rvb_pick(ks, vbd, uc, acc):
    if (ks is None):
        return acc
    else:
        k = head(ks)
        c = uc.get(k)
        return xa_air_ra_rvb_pick(tail(ks), vbd, uc, (cons(k, acc) if ((not (c is None)) and al_truthy(tail(c)) and (head(c) <= 6)) else acc))

# Installs picked `l.val.bits` candidates into `(defs . split)`.
# local
def xa_air_ra_rvb_install(ks, vbd, defs, split):
    if (ks is None):
        return cons(defs, split)
    else:
        k = head(ks)
        return xa_air_ra_rvb_install(tail(ks), vbd, map_put(defs, k, tail(vbd.get(k))), map_put(split, k, True))

# On x86-64 `i64`-spilling arena-free loops, rematerializes cross-block `(l.val.bits fix_var)` copies that either
# hold a duplicate scratch GPR beside a root-GPR `val` or spill across a call/safepoint while their `val` is in a GPR.
def xa_air_ra_remat_vb_x64(blocks, nb: int, valtbl, vregs, ra_res, defs, bad, split0):
    ivinfo = xa_air_ra_res_ivinfo(ra_res)
    cm = ({} if (ivinfo is None) else xa_air_ra_rvb_cross_map(xa_air_ra_ivinfo_ivs(ivinfo), {}))
    ls = xa_air_ra_rvb_locs(vregs, 0, al_len(vregs), xa_air_ra_res_loc_map(ra_res), cm, {}, {}, None)
    rm = nth(0, ls)
    vloc = nth(1, ls)
    i64sp = nth(2, ls)
    if ((not al_truthy(i64sp)) or al_num_eq(al_len(rm), 0)):
        return cons(defs, split0)
    else:
        vbd = xa_air_ra_rvb_scan_blks(blocks, 0, nb, valtbl, rm, vloc, defs, bad, {}, {})
        if ((vbd is None) or al_num_eq(al_len(vbd), 0)):
            return cons(defs, split0)
        else:
            uc = xa_air_ra_rvb_cnt_blks(blocks, 0, nb, vbd, {})
            picked = xa_air_ra_rvb_pick(map_keys(vbd), vbd, uc, None)
            if (picked is None):
                return cons(defs, split0)
            else:
                return xa_air_ra_rvb_install(picked, vbd, defs, split0)

# End position of the last non-cold block in `ord`, or -1 when `blk-spans` is nil or every block is cold.
def xa_air_ra_hot_end(ord, blks, blk_spans, hi: int) -> int:
    if ((ord is None) or (blk_spans is None)):
        return hi
    elif al_truthy((al_vec_ref(blks, head(ord)))[2]):
        return xa_air_ra_hot_end(tail(ord), blks, blk_spans, hi)
    else:
        sp = blk_spans.get(head(ord))
        return xa_air_ra_hot_end(tail(ord), blks, blk_spans, (hi if (sp is None) else xa_air_ra_max2(hi, tail(sp))))

# Core lookahead walk for `xa-air-ra-lx-chain-partner`, restricting non-crossing multi-hop edge-copy chains to caller-saved.
# local
def xa_air_ra_lx_chain_partner_core(iv, vid, eligible, active, rs, s, loc_map, idx_m, cx):
    ch = cx[16]
    eo = cx[17]
    q_ch = ch.get(vid)
    r0 = (
        -1
        if (q_ch is None)
        else xa_air_ra_chain_walk(q_ch, None, [vid], 12, ch, eo, cx[14], eligible, active, rs, s, loc_map, idx_m)
    )
    if (r0 >= 0):
        return r0
    else:
        q_eo = eo.get(vid)
        e_elig = (eligible if al_truthy(xa_air_ra_iv_crosses_any_p(iv)) else (eligible & cx[10]))
        if (al_num_eq(e_elig, 0) or (q_eo is None)):
            return -1
        else:
            return xa_air_ra_chain_walk(q_eo, None, [vid], 12, ch, eo, cx[14], e_elig, active, rs, s, loc_map, idx_m)

# Stably partitions one contiguous same-start run (`s >= 0`) so intervals with outgoing edge-copy partners come first.
# local
def xa_air_ra_prio_run(xs, s: int, hi, lo):
    if (pairp(xs) and al_num_eq(head(xs)[2], s)):
        iv = head(xs)
        if (not (xa_air_ra_iv_eout(iv) is None)):
            return xa_air_ra_prio_run(tail(xs), s, cons(iv, hi), lo)
        else:
            return xa_air_ra_prio_run(tail(xs), s, hi, cons(iv, lo))
    else:
        return cons(xa_rev_prepend(hi, reverse(lo)), xs)

# Reorders ties at equal start positions (`s >= 0`) so partnered block params allocate before un-partnered siblings.
def xa_air_ra_prio_same_start(xs, acc):
    if (xs is None):
        return reverse(acc)
    elif ((tail(xs) is None) or (head(xs)[2] < 0) or (not al_num_eq(head(xs)[2], head(tail(xs))[2]))):
        return xa_air_ra_prio_same_start(tail(xs), cons(head(xs), acc))
    else:
        pr = xa_air_ra_prio_run(xs, head(xs)[2], None, None)
        return xa_air_ra_prio_same_start(tail(pr), xa_rev_prepend(head(pr), acc))

# Total active positions in ascending closed ranges `rs` at or after `from-s`.
def xa_air_ra_ranges_len_from(rs, from_s: int, acc: int) -> int:
    if (rs is None):
        return acc
    else:
        r = head(rs)
        hi = tail(r)
        if (hi < from_s):
            return xa_air_ra_ranges_len_from(tail(rs), from_s, acc)
        else:
            lo = (from_s if (head(r) < from_s) else head(r))
            return xa_air_ra_ranges_len_from(tail(rs), from_s, al_wrap((acc + al_wrap((al_wrap((hi - lo)) + 1)))))

# Smoothed spill density `w * 1024 / (16 + max(0, rlen))` over active register-time `rlen`.
def xa_air_ra_density_len(w: int, rlen: int) -> int:
    if (w <= 0):
        return 0
    else:
        return al_wrap((al_wrap((w * 1024)) // (al_wrap((16 + rlen)) if (rlen > 0) else 16)))

# Eviction density of lone conflict `ent` over remaining hot active time from `s` (clamped at `hot-end`), or -1 when
# too valuable: cold non-loop raw-int non-ptr victims (`w < 100`) yield to loop-live intervals (`iv-w >= 100`) by
# density `ow`; cheaper victims evict on lower density; heavier ones need >= 32x range & < 0.25x density.
def xa_air_ra_evict_one_w(ent, s: int, hot_end: int, iv_len: int, iv_d: int, iv_w: int, weight_m) -> int:
    other = tail(tail(ent))
    w = xa_air_ra_iv_weight(other[0], weight_m)
    olen = xa_air_ra_ranges_len_hot(head(tail(ent)), s, hot_end)
    ow = xa_air_ra_density_len(w, olen)
    if ((w < 100) and
        (iv_w >= 100) and
        al_eq(xa_air_ra_rep_kind(other[1]), sym("raw-int")) and
        (not al_equal(other[1], "ptr")) and
        (not ((al_len(other) > 4) and al_truthy(other[4])))):
        return ow
    elif ((w < iv_w) and ((ow < iv_d) or ((olen >= iv_len) and (ow <= iv_d)))):
        return ow
    elif ((w <= al_wrap((iv_w * 2))) and (olen >= al_wrap((iv_len * 32))) and (al_wrap((ow * 4)) < iv_d)):
        return ow
    else:
        return -1

# Direct unit checks for fused-b1 zeroing, pwf_ ordering, x86-64 l.add const decay, and 32x/0.25x eviction bounds.
def xa_air_ra_weight_evict_selftest():
    m0 = [
        ["l.add", None, [[sym("def"), 0, sym("any")]], None, 0],
        ["l.ult", [[sym("use"), 0, sym("any")]], [[sym("def"), 1, sym("any")]], None, 0],
        ["br", [[sym("use"), 1, sym("any")]], None, None, 0]
    ]
    m1 = [
        [
            "l.add",
            [[sym("use"), 0, sym("any")], [sym("use"), 2, sym("any")]],
            [[sym("def"), 3, sym("any")]],
            None,
            0
        ]
    ]
    m2 = [
        [
            "l.add",
            [
                [sym("use"), 2, sym("any")],
                [sym("use"), 2, sym("any")],
                [sym("use"), 2, sym("any")],
                [sym("use"), 2, sym("any")]
            ],
            None,
            None,
            0
        ],
        ["l.eq", [[sym("use"), 0, sym("any")]], [[sym("def"), 2, sym("any")]], None, 0],
        ["br", [[sym("use"), 2, sym("any")]], None, None, 0]
    ]
    blks = [
        [0, "e", None, None, m0, [1], None, None],
        [1, "l", None, None, m1, [1, 2], None, None],
        [2, "x", None, None, m2, None, None, None]
    ]
    vrs = [[0, "c0", "i64"], [1, "b0", "b1"], [2, "pwf_0", "b1"], [3, "t", "i64"]]
    wx = xa_air_ra_compute_weights_tgt([0, 1, 2], blks, vrs, [sym("ra-target"), "x86-64"])
    wa = xa_air_ra_compute_weights([0, 1, 2], blks, vrs)
    wm300 = map_put({}, 0, 300)
    wm500 = map_put({}, 0, 500)
    e200 = cons(209, cons([cons(10, 209)], [0, "i64", 10, 209]))
    e400 = cons(409, cons([cons(10, 409)], [0, "i64", 10, 409]))
    return [
        al_bool(al_num_eq(wx[0], 8)),
        al_bool(al_num_eq(wa[0], 130)),
        al_bool(al_num_eq(wx[1], 0)),
        al_bool(al_num_eq(wa[1], 0)),
        al_bool(al_num_eq(wx[2], 20)),
        al_bool(al_num_eq(xa_air_ra_evict_one_w(e200, 10, 500, 10, 7876, 200, wm300), -1)),
        al_bool(al_num_eq(xa_air_ra_evict_one_w(e400, 10, 500, 10, 7876, 200, wm300), 738)),
        al_bool(al_num_eq(xa_air_ra_evict_one_w(e400, 10, 500, 10, 7876, 200, wm500), -1)),
        al_bool(al_num_eq(xa_air_ra_evict_one_w(e400, 10, 500, 10, 2000, 200, wm300), -1))
    ]

