# [Alien pure view (python) | 229 fns, 0 structs | 0 effectful]
from __future__ import annotations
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
def al_map_fold(fn, init, m):  # unordered fold calling fn(acc, k, v) for each entry
    if not callable(fn): raise TypeError("map-fold: expected function")
    if not isinstance(m, dict): raise TypeError("map-fold: expected map")
    acc = init
    for k, v in m.items(): acc = fn(acc, k, v)
    return acc
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# List of integer basic-block IDs (e.g., RPO orderings and CFG successor lists).
type XaAirOptIntList = list[int]

# List of SSA variable names used across DCE and fact-propagation passes.
type XaAirOptStrList = list[str]

# SSA variable live use-count map (`vname -> refcount`) for backward DCE.
type XaAirOptUseMap = dict[str, int]

# String/SSA-name membership set used by persistent-LCA join intersections.
type XaAirOptStrSet = dict[str, bool]

# Basic-block ID membership set used by RPO and CFG reachability traversals.
type XaAirOptIntSet = dict[int, bool]

# String-to-string lookup map alias for optimizer metadata passes.
type XaAirOptStrMap = dict[str, str]

# Wraps an integer modulo 2^61 into the signed 61-bit fixnum range [-2^60, 2^60-1].
# Used by AIR-H constant folding to preserve wrapping h.fx.* arithmetic semantics.
def xa_air_opt_fx_wrap(n) -> int:
    if al_truthy(xa_air_l_fixnum_fits(n)):
        return n
    else:
        m = 2305843009213693952
        r = (n % m)
        if (r >= 1152921504606846976):
            return (r - m)
        else:
            return r

# Tail-recursive helper searching for an exact power-of-two exponent in 1..60, or -1.
def xa_air_opt_pow2_exp_loop(n, p, k: int) -> int:
    if (k > 60):
        return -1
    elif al_num_eq(n, p):
        return k
    elif (n < p):
        return -1
    else:
        return xa_air_opt_pow2_exp_loop(n, (p * 2), al_wrap((k + 1)))

# Returns the base-2 exponent for exact powers of two up to 2^60, or -1 otherwise.
# Used by AIR-L strength reduction to lower constant l.mul into l.shl.
def xa_air_opt_pow2_exp(n) -> int:
    if ((not numberp(n)) or (n < 2)):
        return -1
    else:
        return xa_air_opt_pow2_exp_loop(n, 2, 1)

# Computes 2^k via tail-recursive doubling for AIR-L constant left-shift folding.
def xa_air_opt_pow2_val(k: int, acc):
    if (k <= 0):
        return acc
    else:
        return xa_air_opt_pow2_val(al_wrap((k - 1)), (acc * 2))

# Unsigned 64-bit less-than comparison on signed two's-complement integers.
# Used to constant-fold AIR-L unsigned comparisons (l.ult/l.ule/l.ugt/l.uge).
def xa_air_opt_u64_lt(a, b) -> bool:
    if ((a >= 0) and (b < 0)):
        return True
    elif ((a < 0) and (b >= 0)):
        return None
    else:
        return al_bool((a < b))

# Structural (equal) membership check over a list for fact deduplication and CFG queries.
def xa_air_opt_list_has_eq_p(xs: list[Any], item) -> bool:
    if (xs is None):
        return None
    elif al_equal(head(xs), item):
        return True
    else:
        return xa_air_opt_list_has_eq_p(tail(xs), item)

# Inserts a non-nil fact into a deduplicated fact list, leaving duplicates unchanged.
def xa_air_opt_facts_add(facts: list[Any], f) -> list[Any]:
    if (f is None):
        return facts
    elif al_truthy(xa_air_opt_list_has_eq_p(facts, f)):
        return facts
    else:
        return cons(f, facts)

# Unions two fact lists into a single deduplicated fact list.
def xa_air_opt_facts_merge(base: list[Any], extra: list[Any]) -> list[Any]:
    if (extra is None):
        return base
    else:
        return xa_air_opt_facts_merge(xa_air_opt_facts_add(base, head(extra)), tail(extra))

# Tail-recursive filter removing attribute or fact entries matching a key (bare or pair).
def xa_air_opt_attrs_del_loop(attrs: list[Any], key: str, acc: list[Any]) -> list[Any]:
    if (attrs is None):
        return reverse(acc)
    else:
        it = head(attrs)
        if al_truthy((
            (
                True
                if al_equal(str(head(it)), key)
                else (
                    (
                        al_equal(str(it), key)
                        if al_truthy((lambda c: (al_bool(al_num_eq(c, 40)) or al_bool(al_num_eq(c, 39))))(al_at(key, 0)))
                        else None
                    )
                    if (al_len(key) > 0)
                    else None
                )
            )
            if pairp(it)
            else al_equal(str(it), key)
        )):
            return xa_air_opt_attrs_del_loop(tail(attrs), key, acc)
        else:
            return xa_air_opt_attrs_del_loop(tail(attrs), key, cons(it, acc))

# Replaces or prepends a (key val) entry in an attribute list, dropping any prior binding.
def xa_air_opt_attrs_set(attrs: list[Any], key: str, val) -> list[Any]:
    return cons([key, val], xa_air_opt_attrs_del_loop(attrs, key, None))

# Deletes all entries matching a key from an instruction or block attribute list.
def xa_air_opt_attrs_del(attrs: list[Any], key: str) -> list[Any]:
    return xa_air_opt_attrs_del_loop(attrs, key, None)

# Persistent-LCA fact-map: (vec hamt log depth)
# log node: (vec key hamt-at-node prev-log) or nil when depth == 0.
# Strictly monotonic updates allow O(|delta1| + |delta2|) exact join-point intersection.
def xa_air_opt_fmap_empty() -> list[Any]:
    return [{}, None, 0]

# Looks up the proven fact list recorded for an SSA value name in a fact-map.
def xa_air_opt_fmap_get(fm: list[Any], vn: str) -> list[Any]:
    return fm[0].get(vn)

# Stores a non-empty fact list in a fact-map while maintaining deterministic key order.
def xa_air_opt_fmap_put(fm: list[Any], vn: str, flist: list[Any]) -> list[Any]:
    if (flist is None):
        return fm
    else:
        m = fm[0]
        nm = map_put(m, vn, flist)
        nlog = [vn, nm, fm[1]]
        return [nm, nlog, al_wrap((fm[2] + 1))]

# Records a non-empty fact list for an SSA value only if no entry already exists.
def xa_air_opt_fmap_put_once(fm: list[Any], vn: str, flist: list[Any]) -> list[Any]:
    if ((flist is None) or (vn in fm[0])):
        return fm
    else:
        return xa_air_opt_fmap_put(fm, vn, flist)

# Adds a single fact to an SSA value's entry in a fact-map without introducing duplicates.
def xa_air_opt_fmap_add(fm: list[Any], vn, f) -> list[Any]:
    if ((vn is None) or (f is None)):
        return fm
    else:
        cur = xa_air_opt_fmap_get(fm, vn)
        nfl = xa_air_opt_facts_add(cur, f)
        if al_eq(nfl, cur):
            return fm
        else:
            return xa_air_opt_fmap_put(fm, vn, nfl)

# Merges every fact from a list into an SSA value's entry in a fact-map.
def xa_air_opt_fmap_add_list(fm: list[Any], vn, flist: list[Any]) -> list[Any]:
    if (flist is None):
        return fm
    else:
        return xa_air_opt_fmap_add_list(xa_air_opt_fmap_add(fm, vn, head(flist)), vn, tail(flist))

# Computes the set intersection of two fact lists for conservative CFG join-point merging.
def xa_air_opt_facts_inter_loop(fl1: list[Any], fl2: list[Any], acc: list[Any]) -> list[Any]:
    if (fl1 is None):
        return reverse(acc)
    else:
        f = head(fl1)
        if al_truthy(xa_air_opt_list_has_eq_p(fl2, f)):
            return xa_air_opt_facts_inter_loop(tail(fl1), fl2, cons(f, acc))
        else:
            return xa_air_opt_facts_inter_loop(tail(fl1), fl2, acc)

# Walks keys in deterministic order to intersect fact lists common to both predecessor maps.
# Intersects two fact maps via unordered `map-fold` over `m1` (key-disjoint, order-independent).
# local
def xa_air_opt_fmap_inter_fold(m1: dict[Any, Any], m2: dict[Any, Any]) -> list[Any]:
    return al_map_fold((lambda acc, vn, fl1: (
        lambda fl2:
            (
                acc
                if ((fl1 is None) or (fl2 is None))
                else (
                    lambda common:
                        (acc if (common is None) else xa_air_opt_fmap_put(acc, vn, common))
                )(xa_air_opt_facts_inter_loop(fl1, fl2, None))
            )
    )(m2.get(vn))), xa_air_opt_fmap_empty(), m1)

# Walk two persistent update logs down to their lowest common ancestor (bounded step cap), collecting `l2` keys in a
# plain list to avoid HAMT allocations on ancestor or tiny-delta joins.
def xa_air_opt_lca_walk(l1, d1: int, l2, d2: int, k1s: XaAirOptStrList, k2s: XaAirOptStrList, steps: int) -> list[Any]:
    if al_eq(l1, l2):
        return [True, l1, d1, k1s, k2s]
    elif (steps >= 512):
        return [None, None, 0, None, None]
    elif (d1 > d2):
        return xa_air_opt_lca_walk(l1[2], al_wrap((d1 - 1)), l2, d2, cons(l1[0], k1s), k2s, al_wrap((steps + 1)))
    elif (d2 > d1):
        return xa_air_opt_lca_walk(l1, d1, l2[2], al_wrap((d2 - 1)), k1s, cons(l2[0], k2s), al_wrap((steps + 1)))
    else:
        return xa_air_opt_lca_walk(l1[2], al_wrap((d1 - 1)), l2[2], al_wrap((d2 - 1)), cons(l1[0], k1s), cons(l2[0], k2s), al_wrap((steps + 1)))

# Linear membership test for tiny LCA delta lists (<= 4 keys), avoiding map allocation on common if/else joins.
# local
def xa_air_opt_lca_mem_p(k: str, xs) -> bool:
    if (xs is None):
        return None
    elif al_equal(head(xs), k):
        return True
    else:
        return xa_air_opt_lca_mem_p(k, tail(xs))

# Builds a `!map` membership set from `xs` in place when an LCA delta list exceeds the linear scan threshold.
# local
# !unique: acc: !map, -> !map
def xa_air_opt_lca_to_set(xs, acc: dict[Any, Any]) -> dict[Any, Any]:
    if (xs is None):
        return acc
    else:
        return xa_air_opt_lca_to_set(tail(xs), map_put(acc, head(xs), True))

# Returns `k2s` unchanged for <= 4 keys (linear scan), else a `!map` set for O(1) lookup.
# local
def xa_air_opt_lca_k2(k2s):
    t1 = (tail(k2s) if pairp(k2s) else None)
    t2 = (tail(t1) if pairp(t1) else None)
    t3 = (tail(t2) if pairp(t2) else None)
    t4 = (tail(t3) if pairp(t3) else None)
    if (t4 is None):
        return k2s
    else:
        return xa_air_opt_lca_to_set(k2s, {})

# Membership test against either a tiny delta list or a hash set produced by `xa-air-opt-lca-k2`.
# local
def xa_air_opt_lca_has_p(k: str, k2) -> bool:
    if mapp(k2):
        return al_bool((k in k2))
    else:
        return xa_air_opt_lca_mem_p(k, k2)

# Intersects only the delta keys modified since the LCA of two persistent fact-maps.
# !unique: seen: !map
def xa_air_opt_fmap_inter_delta(k1s: XaAirOptStrList, k2, seen: dict[Any, Any], m1: dict[Any, Any], m2: dict[Any, Any], acc: list[Any]) -> list[Any]:
    if (k1s is None):
        return acc
    else:
        vn = head(k1s)
        if ((not al_truthy(xa_air_opt_lca_has_p(vn, k2))) or (vn in seen)):
            return xa_air_opt_fmap_inter_delta(tail(k1s), k2, seen, m1, m2, acc)
        else:
            fl1 = m1.get(vn)
            fl2 = m2.get(vn)
            if ((fl1 is None) or (fl2 is None)):
                return xa_air_opt_fmap_inter_delta(tail(k1s), k2, map_put(seen, vn, True), m1, m2, acc)
            else:
                common = xa_air_opt_facts_inter_loop(fl1, fl2, None)
                cur = xa_air_opt_fmap_get(acc, vn)
                if ((common is None) or al_equal(common, cur)):
                    return xa_air_opt_fmap_inter_delta(tail(k1s), k2, map_put(seen, vn, True), m1, m2, acc)
                else:
                    return xa_air_opt_fmap_inter_delta(tail(k1s), k2, map_put(seen, vn, True), m1, m2, xa_air_opt_fmap_put(acc, vn, common))

# Fallback cap only when two maps share no common ancestor within 512 log steps.
def xa_air_opt_join_limit() -> int:
    return 1536

# Intersects two predecessor fact-maps at a CFG join, dropping all facts above xa-air-opt-join-limit.
def xa_air_opt_fmap_inter(fm1: list[Any], fm2: list[Any]) -> list[Any]:
    if al_eq(fm1, fm2):
        return fm1
    else:
        d1 = fm1[2]
        d2 = fm2[2]
        if (al_num_eq(d1, 0) or al_num_eq(d2, 0)):
            return xa_air_opt_fmap_empty()
        else:
            m1 = fm1[0]
            m2 = fm2[0]
            if al_eq(m1, m2):
                return fm1
            else:
                lca = xa_air_opt_lca_walk(fm1[1], d1, fm2[1], d2, None, None, 0)
                if al_truthy(nth(0, lca)):
                    blog = nth(1, lca)
                    bd = nth(2, lca)
                    k1s = nth(3, lca)
                    k2s = nth(4, lca)
                    if ((k1s is None) and al_eq(blog, fm1[1])):
                        return fm1
                    elif ((k2s is None) and al_eq(blog, fm2[1])):
                        return fm2
                    elif ((k1s is None) or (k2s is None)):
                        if (blog is None):
                            return xa_air_opt_fmap_empty()
                        else:
                            return [blog[1], blog, bd]
                    elif (tail(k1s) is None):
                        k = head(k1s)
                        base = (xa_air_opt_fmap_empty() if (blog is None) else [blog[1], blog, bd])
                        if al_truthy(xa_air_opt_lca_mem_p(k, k2s)):
                            fl1 = m1.get(k)
                            fl2 = m2.get(k)
                            if ((fl1 is None) or (fl2 is None)):
                                return base
                            else:
                                common = xa_air_opt_facts_inter_loop(fl1, fl2, None)
                                if ((common is None) or al_equal(common, xa_air_opt_fmap_get(base, k))):
                                    return base
                                else:
                                    return xa_air_opt_fmap_put(base, k, common)
                        else:
                            return base
                    else:
                        return xa_air_opt_fmap_inter_delta(k1s, xa_air_opt_lca_k2(k2s), {}, m1, m2, (xa_air_opt_fmap_empty() if (blog is None) else [blog[1], blog, bd]))
                else:
                    n1 = al_len(m1)
                    n2 = al_len(m2)
                    if ((n1 > xa_air_opt_join_limit()) or (n2 > xa_air_opt_join_limit())):
                        return xa_air_opt_fmap_empty()
                    elif (n1 <= n2):
                        return xa_air_opt_fmap_inter_fold(m1, m2)
                    else:
                        return xa_air_opt_fmap_inter_fold(m2, m1)

# Persistent-LCA scalar map (for cint-m / shr1-m SSA metadata)
def xa_air_opt_pmap_empty() -> list[Any]:
    return [{}, None, 0]

# Looks up a key in a persistent-LCA scalar map, returning `(t . val)` or `nil`.
def xa_air_opt_pmap_get(pm: list[Any], k: str):
    return xa_sb_get(k, pm[0])

# Tests whether a key is bound in a persistent-LCA scalar map.
def xa_air_opt_pmap_has_p(pm: list[Any], k: str) -> bool:
    return al_bool((k in pm[0]))

# Inserts a key-value entry into a persistent-LCA scalar map if absent, recording a log node.
def xa_air_opt_pmap_put(pm: list[Any], k: str, v) -> list[Any]:
    if (k in pm[0]):
        return pm
    else:
        return xa_air_opt_pmap_add(pm, k, v)

# Extends a persistent scalar map when the caller already proved the key absent.
def xa_air_opt_pmap_add(pm: list[Any], k: str, v) -> list[Any]:
    nm = map_put(pm[0], k, v)
    nlog = [k, nm, pm[1]]
    return [nm, nlog, al_wrap((pm[2] + 1))]

# Intersects delta keys modified since the LCA of two persistent scalar maps.
# !unique: seen: !map
def xa_air_opt_pmap_inter_delta(k1s: XaAirOptStrList, k2, seen: dict[Any, Any], m1: dict[Any, Any], m2: dict[Any, Any], acc: list[Any]) -> list[Any]:
    if (k1s is None):
        return acc
    else:
        k = head(k1s)
        if ((not al_truthy(xa_air_opt_lca_has_p(k, k2))) or (k in seen)):
            return xa_air_opt_pmap_inter_delta(tail(k1s), k2, seen, m1, m2, acc)
        else:
            h1 = xa_sb_get(k, m1)
            h2 = xa_sb_get(k, m2)
            if ((not (h1 is None)) and (not (h2 is None)) and al_equal(tail(h1), tail(h2))):
                return xa_air_opt_pmap_inter_delta(tail(k1s), k2, map_put(seen, k, True), m1, m2, xa_air_opt_pmap_put(acc, k, tail(h1)))
            else:
                return xa_air_opt_pmap_inter_delta(tail(k1s), k2, map_put(seen, k, True), m1, m2, acc)

# Intersects two scalar maps via unordered `map-fold` over `m1` when LCA fallback triggers.
# local
def xa_air_opt_pmap_inter_fold(m1: dict[Any, Any], m2: dict[Any, Any]) -> list[Any]:
    return al_map_fold((lambda acc, k, v1: (
        lambda h2:
            (xa_air_opt_pmap_add(acc, k, v1) if ((not (h2 is None)) and al_equal(v1, tail(h2))) else acc)
    )(xa_sb_get(k, m2))), xa_air_opt_pmap_empty(), m1)

# Intersects two persistent-LCA scalar maps at a CFG join point.
def xa_air_opt_pmap_inter(pm1: list[Any], pm2: list[Any]) -> list[Any]:
    if al_eq(pm1, pm2):
        return pm1
    else:
        d1 = pm1[2]
        d2 = pm2[2]
        if (al_num_eq(d1, 0) or al_num_eq(d2, 0)):
            return xa_air_opt_pmap_empty()
        else:
            m1 = pm1[0]
            m2 = pm2[0]
            if al_eq(m1, m2):
                return pm1
            else:
                lca = xa_air_opt_lca_walk(pm1[1], d1, pm2[1], d2, None, None, 0)
                if al_truthy(nth(0, lca)):
                    blog = nth(1, lca)
                    bd = nth(2, lca)
                    k1s = nth(3, lca)
                    k2s = nth(4, lca)
                    if ((k1s is None) and al_eq(blog, pm1[1])):
                        return pm1
                    elif ((k2s is None) and al_eq(blog, pm2[1])):
                        return pm2
                    elif ((k1s is None) or (k2s is None)):
                        if (blog is None):
                            return xa_air_opt_pmap_empty()
                        else:
                            return [blog[1], blog, bd]
                    elif (tail(k1s) is None):
                        k = head(k1s)
                        base = (xa_air_opt_pmap_empty() if (blog is None) else [blog[1], blog, bd])
                        if al_truthy(xa_air_opt_lca_mem_p(k, k2s)):
                            v1 = m1.get(k)
                            if al_equal(v1, m2.get(k)):
                                return xa_air_opt_pmap_add(base, k, v1)
                            else:
                                return base
                        else:
                            return base
                    else:
                        return xa_air_opt_pmap_inter_delta(k1s, xa_air_opt_lca_k2(k2s), {}, m1, m2, (xa_air_opt_pmap_empty() if (blog is None) else [blog[1], blog, bd]))
                else:
                    n1 = al_len(m1)
                    n2 = al_len(m2)
                    if ((n1 > xa_air_opt_join_limit()) or (n2 > xa_air_opt_join_limit())):
                        return xa_air_opt_pmap_empty()
                    elif (n1 <= n2):
                        return xa_air_opt_pmap_inter_fold(m1, m2)
                    else:
                        return xa_air_opt_pmap_inter_fold(m2, m1)

# Generic operand substitution (subst maps vname -> operand)
# Transitively resolves a 'var operand through a substitution map (capped at 64 hops against cycles).
def xa_air_opt_subst_resolve(opnd, subst, steps):
    if ((steps >= 64) or (not pairp(opnd)) or (not al_eq(head(opnd), sym("var")))):
        return opnd
    else:
        rep = subst.get(nth(1, opnd))
        if (rep is None):
            return opnd
        else:
            return xa_air_opt_subst_resolve(rep, subst, al_wrap((steps + 1)))

# Rewrites a target's edge arguments only when an actual copy substitution is present.
def xa_air_opt_subst_blkref(opnd, subst):
    if (pairp(opnd) and al_eq(head(opnd), sym("blk-ref"))):
        args = nth(2, opnd)
        nargs = xa_air_opt_subst_ops_if_changed(args, args, subst)
        if al_eq(args, nargs):
            return opnd
        else:
            return [sym("blk-ref"), nth(1, opnd), nargs]
    else:
        return opnd

# Rewrites a single operand ('var, 'blk-ref, or 'sw-arm) through a value-substitution map.
def xa_air_opt_subst_op(opnd, subst):
    if (not pairp(opnd)):
        return opnd
    else:
        tag = head(opnd)
        if al_eq(tag, sym("var")):
            return xa_air_opt_subst_resolve(opnd, subst, 0)
        elif al_eq(tag, sym("blk-ref")):
            return xa_air_opt_subst_blkref(opnd, subst)
        elif al_eq(tag, sym("sw-arm")):
            r0 = xa_air_opt_subst_blkref(nth(2, opnd), subst)
            if al_eq(r0, nth(2, opnd)):
                return opnd
            else:
                return [sym("sw-arm"), nth(1, opnd), r0]
        else:
            return opnd

# Copies the known-unchanged prefix onto a reversed operand accumulator without looking up any substitutions.
# local
def xa_air_opt_subst_ops_prefix_rev(ops, until, acc):
    if al_eq(ops, until):
        return acc
    else:
        return xa_air_opt_subst_ops_prefix_rev(tail(ops), until, cons(head(ops), acc))

# Reuses unchanged operands, copying the prefix only at the first replacement.
# local
def xa_air_opt_subst_ops_if_changed(ops, orig, subst):
    if (ops is None):
        return orig
    else:
        op = head(ops)
        next = xa_air_opt_subst_op(op, subst)
        if al_eq(op, next):
            return xa_air_opt_subst_ops_if_changed(tail(ops), orig, subst)
        else:
            return xa_air_opt_subst_ops(tail(ops), subst, cons(next, xa_air_opt_subst_ops_prefix_rev(orig, ops, None)))

# Applies operand substitution across an instruction or terminator operand list in order.
def xa_air_opt_subst_ops(ops, subst, acc):
    if (ops is None):
        return reverse(acc)
    else:
        return xa_air_opt_subst_ops(tail(ops), subst, cons(xa_air_opt_subst_op(head(ops), subst), acc))

# True when any `(C P)` term of a `len-lin` fact references a variable in `subst`.
# local
def xa_air_opt_subst_ll_need_p(terms, subst):
    if (terms is None):
        return None
    elif (pairp(head(terms)) and pairp(tail(head(terms))) and (nth(1, head(terms)) in subst)):
        return True
    else:
        return xa_air_opt_subst_ll_need_p(tail(terms), subst)

# Rewrite `(C P)` terms of a `len-lin` fact through `subst`, returning `'drop` if any peer folds to a non-var.
# local
def xa_air_opt_subst_ll_terms(terms, subst, acc):
    if (terms is None):
        return reverse(acc)
    else:
        tm = head(terms)
        p = nth(1, tm)
        rep = (xa_air_opt_subst_resolve([sym("var"), p], subst, 0) if (p in subst) else [sym("var"), p])
        if (pairp(rep) and al_eq(head(rep), sym("var"))):
            return xa_air_opt_subst_ll_terms(tail(terms), subst, cons([nth(0, tm), head(tail(rep))], acc))
        else:
            return sym("drop")

# Checks whether any fact in a list is a `len-of` or `len-lin` referencing a variable in subst.
def xa_air_opt_subst_facts_need_p(facts, subst):
    if (facts is None):
        return None
    elif (pairp(head(facts)) and
        al_equal(head(head(facts)), "len-of") and
        pairp(tail(head(facts))) and
        (nth(1, head(facts)) in subst)):
        return True
    elif (pairp(head(facts)) and
        al_equal(head(head(facts)), "len-lin") and
        pairp(tail(head(facts))) and
        al_truthy(xa_air_opt_subst_ll_need_p(tail(tail(head(facts))), subst))):
        return True
    else:
        return xa_air_opt_subst_facts_need_p(tail(facts), subst)

# Rewrites `len-of` and `len-lin` peer references inside a fact list through subst (dropping non-var rewrites).
def xa_air_opt_subst_facts(facts, subst, acc):
    if (facts is None):
        return reverse(acc)
    else:
        f = head(facts)
        if (pairp(f) and al_equal(head(f), "len-of") and pairp(tail(f)) and (nth(1, f) in subst)):
            rep = xa_air_opt_subst_resolve([sym("var"), nth(1, f)], subst, 0)
            return xa_air_opt_subst_facts(tail(facts), subst, (
                cons(["len-of", head(tail(rep))], acc)
                if (pairp(rep) and al_eq(head(rep), sym("var")))
                else acc
            ))
        elif (pairp(f) and
            al_equal(head(f), "len-lin") and
            pairp(tail(f)) and
            al_truthy(xa_air_opt_subst_ll_need_p(tail(tail(f)), subst))):
            nts = xa_air_opt_subst_ll_terms(tail(tail(f)), subst, None)
            return xa_air_opt_subst_facts(tail(facts), subst, (acc if al_eq(nts, sym("drop")) else cons(cons("len-lin", cons(nth(1, f), nts)), acc)))
        else:
            return xa_air_opt_subst_facts(tail(facts), subst, cons(f, acc))

# Rewrites an instruction's operands and ("len-of" v) facts via a substitution map, keeping h.refine's first arg a 'var
# so verifier invariants hold when a refined value folds to a constant.
def xa_air_opt_subst_inst(ins, subst):
    if al_num_eq(al_len(subst), 0):
        return ins
    else:
        args = xa_air_inst_args(ins)
        facts = xa_air_inst_facts(ins)
        nargs = xa_air_opt_subst_ops_if_changed(args, args, subst)
        nfacts = (
            xa_air_opt_subst_facts(facts, subst, None)
            if (pairp(facts) and al_truthy(xa_air_opt_subst_facts_need_p(facts, subst)))
            else facts
        )
        if (al_eq(nargs, args) and al_eq(nfacts, facts)):
            return ins
        else:
            op = xa_air_inst_op(ins)
            kept_args = (
                cons(head(args), tail(nargs))
                if ((not al_eq(args, nargs)) and
                    pairp(nargs) and
                    (al_equal(op, "h.refine") or al_eq(op, sym("h.refine"))) and
                    (not al_eq(xa_air_v_op_tag(head(nargs)), sym("var"))))
                else nargs
            )
            return xa_air_mk_inst(
                xa_air_inst_dsts(ins),
                op,
                kept_args,
                nfacts,
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            )

# Applies operand substitution to every instruction in a block's instruction vector.
def xa_air_opt_subst_insts_loop(insts, i, n, subst, acc):
    if (i >= n):
        return xa_air_list_to_vec(reverse(acc))
    else:
        return xa_air_opt_subst_insts_loop(insts, al_wrap((i + 1)), n, subst, cons(xa_air_opt_subst_inst(al_vec_ref(insts, i), subst), acc))

# Applies operand substitution to all operands and block-reference args of a block terminator.
def xa_air_opt_subst_term(term, subst):
    if ((term is None) or al_num_eq(al_len(subst), 0)):
        return term
    else:
        args = xa_air_term_args(term)
        nargs = xa_air_opt_subst_ops_if_changed(args, args, subst)
        if al_eq(nargs, args):
            return term
        else:
            return xa_air_mk_term(xa_air_term_op(term), nargs, xa_air_term_src(term), xa_air_term_attrs(term))

# Reuses unchanged instruction vectors without re-analyzing the unchanged prefix when an edit is found.
def xa_air_opt_subst_insts_if_changed(insts: list[Any], i: int, n: int, subst):
    if (i >= n):
        return insts
    else:
        ins = al_vec_ref(insts, i)
        next = xa_air_opt_subst_inst(ins, subst)
        if al_eq(ins, next):
            return xa_air_opt_subst_insts_if_changed(insts, al_wrap((i + 1)), n, subst)
        else:
            return xa_air_opt_subst_insts_loop(insts, al_wrap((i + 1)), n, subst, cons(next, xa_air_opt_gvn_prefix(insts, 0, i, None)))

# True when some block parameter carries a `len-of` fact naming a substituted value.
def xa_air_opt_subst_params_need_p(ps, subst):
    if (ps is None):
        return None
    elif (pairp(head(ps)) and
        pairp(tail(head(ps))) and
        pairp(tail(tail(head(ps)))) and
        al_truthy(xa_air_opt_subst_facts_need_p(nth(2, head(ps)), subst))):
        return True
    else:
        return xa_air_opt_subst_params_need_p(tail(ps), subst)

# Block parameters with their `len-of` facts rewritten through subst (the same list when none needs it), so an
# eliminated or renamed referent never leaves a dangling parameter fact.
def xa_air_opt_subst_params(ps, subst):
    if (not al_truthy(xa_air_opt_subst_params_need_p(ps, subst))):
        return ps
    else:
        return xa_air_opt_subst_params_loop(ps, subst, None)

# Tail-recursive list loop backing xa-air-opt-subst-params.
def xa_air_opt_subst_params_loop(ps, subst, acc):
    if (ps is None):
        return reverse(acc)
    else:
        p = head(ps)
        return xa_air_opt_subst_params_loop(tail(ps), subst, cons(
            (
                [nth(0, p), nth(1, p), xa_air_opt_subst_facts(nth(2, p), subst, None)]
                if (pairp(p) and pairp(tail(p)) and pairp(tail(tail(p))))
                else p
            ),
            acc
        ))

# Finalizes deferred copy/elision substitutions across every instruction, terminator and block-parameter `len-of`
# fact in a block vector.
def xa_air_opt_apply_subst_blks(blocks, b, nb, subst, acc):
    if (b >= nb):
        return xa_air_list_to_vec(reverse(acc))
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        term = xa_air_blk_term(blk)
        ninsts = xa_air_opt_subst_insts_if_changed(insts, 0, al_len(insts), subst)
        nterm = xa_air_opt_subst_term(term, subst)
        params = xa_air_blk_params(blk)
        nparams = xa_air_opt_subst_params(params, subst)
        nblk = (
            blk
            if (al_eq(ninsts, insts) and al_eq(nterm, term) and al_eq(nparams, params))
            else xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                nparams,
                ninsts,
                nterm,
                xa_air_blk_attrs(blk)
            )
        )
        return xa_air_opt_apply_subst_blks(blocks, al_wrap((b + 1)), nb, subst, cons(nblk, acc))

# Copies all entries of `src` (key list `ks`) into a fresh unique `!map` `dst`.
# !unique: dst: !map, -> !map
def xa_air_copy_to_umap(ks, src, dst: dict[Any, Any]) -> dict[Any, Any]:
    if (ks is None):
        return dst
    else:
        return xa_air_copy_to_umap(tail(ks), src, map_put(dst, head(ks), src.get(head(ks))))

# Unified in-place `!map` builder for `xa-air-opt-rebuild-blks-loop` and `xa-air-opt-rebuild-vt-loop` (`full-p`:
# renumber blocks + build `blkidx`, else check `bid == b` and return `(valtbl valord)` or `nil`).
# local
# !unique: valtbl: !map, blkidx: !map
def xa_air_opt_rebuild_u(blocks: list[Any], b: int, nb: int, full_p, blk_acc, bparams, cur_b: int, insts, i: int, ni: int, dsts, iop, ifacts, valtbl: dict[Any, Any], valord_rev, vid: int, blkidx: dict[Any, Any]):
    if pairp(dsts):
        d = head(dsts)
        return xa_air_opt_rebuild_u(blocks, b, nb, full_p, blk_acc, None, cur_b, insts, i, ni, tail(dsts), iop, ifacts, map_put(valtbl, head(d), [vid, head(tail(d)), ifacts, cur_b, al_wrap((i - 1)), iop]), cons(head(d), valord_rev), al_wrap((vid + 1)), blkidx)
    elif pairp(bparams):
        p = head(bparams)
        return xa_air_opt_rebuild_u(blocks, b, nb, full_p, blk_acc, tail(bparams), cur_b, insts, i, ni, None, None, None, map_put(valtbl, head(p), [vid, head(tail(p)), nth(2, p), cur_b, -1, "param"]), cons(head(p), valord_rev), al_wrap((vid + 1)), blkidx)
    elif (i < ni):
        ins = al_vec_ref(insts, i)
        ds = xa_air_inst_dsts(ins)
        if (ds is None):
            return xa_air_opt_rebuild_u(blocks, b, nb, full_p, blk_acc, None, cur_b, insts, al_wrap((i + 1)), ni, None, None, None, valtbl, valord_rev, vid, blkidx)
        else:
            op = xa_air_inst_op(ins)
            facts = xa_air_inst_facts(ins)
            d0 = head(ds)
            if (tail(ds) is None):
                return xa_air_opt_rebuild_u(blocks, b, nb, full_p, blk_acc, None, cur_b, insts, al_wrap((i + 1)), ni, None, None, None, map_put(valtbl, head(d0), [vid, head(tail(d0)), facts, cur_b, i, op]), cons(head(d0), valord_rev), al_wrap((vid + 1)), blkidx)
            else:
                return xa_air_opt_rebuild_u(blocks, b, nb, full_p, blk_acc, None, cur_b, insts, al_wrap((i + 1)), ni, ds, op, facts, valtbl, valord_rev, vid, blkidx)
    elif (b >= nb):
        if al_truthy(full_p):
            return [xa_air_list_to_vec(reverse(blk_acc)), valtbl, reverse(valord_rev), blkidx]
        else:
            return [valtbl, reverse(valord_rev)]
    else:
        blk0 = al_vec_ref(blocks, b)
        bid = xa_air_blk_id(blk0)
        if ((not al_truthy(full_p)) and (not al_equal(bid, b))):
            return None
        else:
            bname = xa_air_blk_name(blk0)
            bps = xa_air_blk_params(blk0)
            is_ = xa_air_blk_insts(blk0)
            nblk = (
                blk0
                if ((not al_truthy(full_p)) or al_num_eq(bid, b))
                else xa_air_mk_blk(b, bname, bps, is_, xa_air_blk_term(blk0), xa_air_blk_attrs(blk0))
            )
            return xa_air_opt_rebuild_u(blocks, al_wrap((b + 1)), nb, full_p, (cons(nblk, blk_acc) if al_truthy(full_p) else None), bps, b, is_, 0, al_len(is_), None, None, None, valtbl, valord_rev, vid, (map_put(blkidx, bname, b) if al_truthy(full_p) else blkidx))

# Renumbers blocks contiguously from 0 while rebuilding blkidx, valtbl, and valord.
def xa_air_opt_rebuild_blks_loop(blocks, b, nb, blk_acc, valtbl, valord_rev, vid, blkidx):
    return xa_air_opt_rebuild_u(blocks, b, nb, True, blk_acc, None, b, None, 0, 0, None, None, None, ({} if al_num_eq(al_len(valtbl), 0) else xa_air_copy_to_umap(map_keys(valtbl), valtbl, {})), valord_rev, vid, ({} if al_num_eq(al_len(blkidx), 0) else xa_air_copy_to_umap(map_keys(blkidx), blkidx, {})))

# Reconstructs an AIR function record with fresh valtbl, valord, and blkidx after IR rewrites.
def xa_air_opt_rebuild_fn(fn, blocks):
    bi = xa_air_opt_rebuild_u(blocks, 0, al_len(blocks), True, None, None, 0, None, 0, 0, None, None, None, {}, None, 0, {})
    return xa_air_mk_fn(
        xa_air_fn_name(fn),
        xa_air_fn_params(fn),
        xa_air_fn_rets(fn),
        xa_air_fn_effects(fn),
        xa_air_fn_caps(fn),
        nth(0, bi),
        nth(1, bi),
        nth(2, bi),
        nth(3, bi),
        xa_air_fn_attrs(fn)
    )

# The valtbl and valord walk of xa-air-opt-rebuild-blks-loop for blocks already numbered by position; returns
# `(valtbl valord)`, or nil as soon as a block's id differs from its index.
def xa_air_opt_rebuild_vt_loop(blocks, b: int, nb: int, valtbl, valord_rev, vid: int):
    return xa_air_opt_rebuild_u(blocks, b, nb, None, None, None, b, None, 0, 0, None, None, None, ({} if al_num_eq(al_len(valtbl), 0) else xa_air_copy_to_umap(map_keys(valtbl), valtbl, {})), valord_rev, vid, {})

# xa-air-opt-rebuild-fn for blocks whose `blkidx` (name -> index) is already known, as after pruning: rebuilds only
# valtbl and valord, falling back to the full rebuild when a block id does not match its position.
def xa_air_opt_rebuild_fn_bi(fn, blocks, blkidx):
    vr = xa_air_opt_rebuild_u(blocks, 0, al_len(blocks), None, None, None, 0, None, 0, 0, None, None, None, {}, None, 0, {})
    if (vr is None):
        return xa_air_opt_rebuild_fn(fn, blocks)
    else:
        return xa_air_mk_fn(
            xa_air_fn_name(fn),
            xa_air_fn_params(fn),
            xa_air_fn_rets(fn),
            xa_air_fn_effects(fn),
            xa_air_fn_caps(fn),
            blocks,
            nth(0, vr),
            nth(1, vr),
            blkidx,
            xa_air_fn_attrs(fn)
        )

# Fast RPO-only CFG helper (skips preds, in-edges, htargets, and idom)
# Fast fixnum membership check over a short list of block IDs.
def xa_air_opt_int_in_list_p(x, xs):
    if (xs is None):
        return None
    elif al_num_eq(head(xs), x):
        return True
    else:
        return xa_air_opt_int_in_list_p(x, tail(xs))

# Populates a hash set from a list of block IDs when a block exceeds the linear dedup threshold.
def xa_air_opt_ints_to_map(xs, m):
    if (xs is None):
        return m
    else:
        return xa_air_opt_ints_to_map(tail(xs), map_put(m, head(xs), True))

# Scans terminator or h.catch.enter operands for blk-ref and sw-arm targets, deduplicating in first-seen order.
def xa_air_opt_blk_succs_args(args, blkidx, acc, seen, cnt):
    if (args is None):
        return [acc, seen, cnt]
    else:
        a = head(args)
        tag = (head(a) if pairp(a) else None)
        bid = (blkidx.get(nth(1, a)) if al_eq(tag, sym("blk-ref")) else ((
            lambda bref:
                (blkidx.get(nth(1, bref)) if (pairp(bref) and al_eq(head(bref), sym("blk-ref"))) else None)
        )(nth(2, a)) if al_eq(tag, sym("sw-arm")) else None))
        if (bid is None):
            return xa_air_opt_blk_succs_args(tail(args), blkidx, acc, seen, cnt)
        elif (seen is None):
            if al_truthy(xa_air_opt_int_in_list_p(bid, acc)):
                return xa_air_opt_blk_succs_args(tail(args), blkidx, acc, None, cnt)
            else:
                nacc = cons(bid, acc)
                ncnt = al_wrap((cnt + 1))
                nseen = (xa_air_opt_ints_to_map(nacc, {}) if (ncnt >= 8) else None)
                return xa_air_opt_blk_succs_args(tail(args), blkidx, nacc, nseen, ncnt)
        elif (bid in seen):
            return xa_air_opt_blk_succs_args(tail(args), blkidx, acc, seen, cnt)
        else:
            return xa_air_opt_blk_succs_args(tail(args), blkidx, cons(bid, acc), map_put(seen, bid, True), al_wrap((cnt + 1)))

# Scans block instructions for h.catch.enter and h.case targets without allocating per-block maps.
def xa_air_opt_blk_succs_insts(insts, i, n, blkidx, acc, seen, cnt):
    if (i >= n):
        return acc
    else:
        ins = al_vec_ref(insts, i)
        op = xa_air_inst_op(ins)
        if (al_equal(op, "h.catch.enter") or
            al_eq(op, sym("h.catch.enter")) or
            al_equal(op, "h.case") or
            al_eq(op, sym("h.case"))):
            res = xa_air_opt_blk_succs_args(xa_air_inst_args(ins), blkidx, acc, seen, cnt)
            return xa_air_opt_blk_succs_insts(insts, al_wrap((i + 1)), n, blkidx, nth(0, res), nth(1, res), nth(2, res))
        else:
            return xa_air_opt_blk_succs_insts(insts, al_wrap((i + 1)), n, blkidx, acc, seen, cnt)

# Checks whether any instruction in insts[i..n) is an h.case body-level dispatch.
# local
def xa_air_opt_insts_has_hcase_p(insts: list[Any], i: int, n: int) -> bool:
    if (i >= n):
        return None
    else:
        op = xa_air_inst_op(al_vec_ref(insts, i))
        if (al_equal(op, "h.case") or al_eq(op, sym("h.case"))):
            return True
        else:
            return xa_air_opt_insts_has_hcase_p(insts, al_wrap((i + 1)), n)

# Checks whether any block in `rpo` contains an h.case instruction whose arm targets must remain live.
def xa_air_opt_rpo_has_hcase_p(rpo, blocks: list[Any]) -> bool:
    if (rpo is None):
        return None
    else:
        insts = xa_air_blk_insts(al_vec_ref(blocks, head(rpo)))
        if al_truthy(xa_air_opt_insts_has_hcase_p(insts, 0, al_len(insts))):
            return True
        else:
            return xa_air_opt_rpo_has_hcase_p(tail(rpo), blocks)

# True for a packed `f64` / `f32` vector setter routine (in place or copying): it reads only the `f64` payload of its
# lane value (the third argument) and stores it raw.
def xa_air_opt_fset_rt_p(rtn):
    return (
        al_equal(rtn, "rt_fbip_f64_vec_set") or
        (
            al_equal(rtn, "rt_b_f64_vec_set") or
            (
                al_equal(rtn, "rt_fbip_f32_vec_set") or
                (
                    al_equal(rtn, "rt_b_f32_vec_set") or
                    (al_equal(rtn, "rt_ffi_write_f64") or al_equal(rtn, "rt_ffi_write_f32"))
                )
            )
        )
    )

# The set `ok` of value names plus every `val` parameter of a reachable non-entry block that each reachable incoming
# terminator edge feeds a name of the result: the greatest fixpoint over the reachable parameter graph, so a
# loop-carried parameter fed only by itself and `ok` names joins it while unreachable blocks and dead cycles never do.
# `bps` maps block names to parameter lists. A function with an `h.case` or `h.catch.enter` (whose targets take values
# outside terminator edges) or a `handler` block gets `ok` unchanged.
def xa_air_opt_edge_fed_params(blocks, nb, bps, ok):
    if ((nb <= 1) or
        al_truthy(xa_air_opt_efp_bail_p(blocks, 0, nb)) or
        al_truthy(xa_air_opt_has_handler_p(blocks, 0, nb))):
        return ok
    else:
        rpo = xa_air_opt_rpo_dense(blocks, xa_air_opt_efp_bidx(blocks, 0, nb, {}), None, None)
        cs = xa_air_opt_efp_cands(rpo, blocks, ok, {})
        if al_num_eq(al_len(cs), 0):
            return ok
        else:
            inc = xa_air_opt_efp_incoming(rpo, blocks, bps, {})
            return xa_air_opt_efp_merge(map_keys(cs), xa_air_opt_efp_fix(map_keys(cs), cs, inc, ok, None), ok)

# Block-name to index map over `blocks` from `b` to `nb`.
# local
def xa_air_opt_efp_bidx(blocks, b, nb, acc):
    if (b >= nb):
        return acc
    else:
        return xa_air_opt_efp_bidx(blocks, al_wrap((b + 1)), nb, map_put(acc, xa_air_blk_name(al_vec_ref(blocks, b)), b))

# True when a block of `blocks` from `b` holds an `h.case` or `h.catch.enter`.
# local
def xa_air_opt_efp_bail_p(blocks, b, nb):
    if (b >= nb):
        return None
    elif al_truthy((
        lambda ins:
            al_or(xa_air_opt_insts_has_hcase_p(ins, 0, al_len(ins)), lambda: xa_air_opt_efp_catch_p(ins, 0))
    )(xa_air_blk_insts(al_vec_ref(blocks, b)))):
        return True
    else:
        return xa_air_opt_efp_bail_p(blocks, al_wrap((b + 1)), nb)

# True when an instruction of `ins` from `i` is an `h.catch.enter`.
# local
def xa_air_opt_efp_catch_p(ins, i):
    if (i >= al_len(ins)):
        return None
    elif al_equal(str(xa_air_inst_op(al_vec_ref(ins, i))), "h.catch.enter"):
        return True
    else:
        return xa_air_opt_efp_catch_p(ins, al_wrap((i + 1)))

# The `val` parameters of reachable non-entry blocks in `rpo` not in `ok`, as a set.
# local
def xa_air_opt_efp_cands(rpo, blocks, ok, acc):
    if (rpo is None):
        return acc
    elif al_num_eq(head(rpo), 0):
        return xa_air_opt_efp_cands(tail(rpo), blocks, ok, acc)
    else:
        return xa_air_opt_efp_cands(tail(rpo), blocks, ok, xa_air_opt_efp_cand_ps(xa_air_blk_params(al_vec_ref(blocks, head(rpo))), ok, acc))

# xa-air-opt-efp-cands over one parameter list.
# local
def xa_air_opt_efp_cand_ps(ps, ok, acc):
    if (ps is None):
        return acc
    elif (al_equal(str(nth(1, head(ps))), "val") and (not (nth(0, head(ps)) in ok))):
        return xa_air_opt_efp_cand_ps(tail(ps), ok, map_put(acc, nth(0, head(ps)), True))
    else:
        return xa_air_opt_efp_cand_ps(tail(ps), ok, acc)

# Map of each parameter to the operands the terminator edges of reachable blocks `rpo` pass it (`bps`: block parameters).
# local
def xa_air_opt_efp_incoming(rpo, blocks, bps, acc):
    if (rpo is None):
        return acc
    else:
        term = xa_air_blk_term(al_vec_ref(blocks, head(rpo)))
        return xa_air_opt_efp_incoming(tail(rpo), blocks, bps, (acc if (term is None) else xa_air_opt_efp_ops(xa_air_term_args(term), bps, acc)))

# Adds the edges of a terminator operand list `ops` (`blk-ref`, also inside `sw-arm`) to the incoming map `acc`.
# local
def xa_air_opt_efp_ops(ops, bps, acc):
    if (ops is None):
        return acc
    else:
        o = head(ops)
        if (pairp(o) and al_eq(head(o), sym("blk-ref"))):
            return xa_air_opt_efp_ops(tail(ops), bps, xa_air_opt_efp_edge(nth(2, o), bps.get(nth(1, o)), acc))
        elif (pairp(o) and al_eq(head(o), sym("sw-arm"))):
            return xa_air_opt_efp_ops(cons(nth(2, o), tail(ops)), bps, acc)
        else:
            return xa_air_opt_efp_ops(tail(ops), bps, acc)

# Adds each edge argument of `args` to the incoming operands of its parameter in `ps`; a parameter left without an
# argument gets a nil operand, which no name matches.
# local
def xa_air_opt_efp_edge(args, ps, acc):
    if (not pairp(ps)):
        return acc
    else:
        p = nth(0, head(ps))
        return xa_air_opt_efp_edge((tail(args) if pairp(args) else None), tail(ps), map_put(acc, p, cons((head(args) if pairp(args) else None), acc.get(p))))

# True when every operand of `ops` is a variable named in `ok` or in the candidate set `cs`.
# local
def xa_air_opt_efp_all_p(ops, cs, ok):
    if (ops is None):
        return True
    elif (pairp(head(ops)) and
        al_eq(head(head(ops)), sym("var")) and
        ((nth(1, head(ops)) in ok) or (nth(1, head(ops)) in cs))):
        return xa_air_opt_efp_all_p(tail(ops), cs, ok)
    else:
        return None

# Greatest fixpoint: drops from `cs` each candidate of `ks` without incoming edges or with an incoming operand outside
# `ok` and `cs`, rescanning until a pass drops nothing (`chg`). Returns the final candidate set.
# local
def xa_air_opt_efp_fix(ks, cs, inc, ok, chg):
    if (ks is None):
        if al_truthy(chg):
            return xa_air_opt_efp_fix(map_keys(cs), cs, inc, ok, None)
        else:
            return cs
    elif al_truthy((lambda ops: (xa_air_opt_efp_all_p(ops, cs, ok) if pairp(ops) else None))(inc.get(head(ks)))):
        return xa_air_opt_efp_fix(tail(ks), cs, inc, ok, chg)
    else:
        return xa_air_opt_efp_fix(tail(ks), map_del(cs, head(ks)), inc, ok, True)

# `ok` plus the names of `ks` that the final candidate set `cs` holds.
# local
def xa_air_opt_efp_merge(ks, cs, ok):
    if (ks is None):
        return ok
    elif (head(ks) in cs):
        return xa_air_opt_efp_merge(tail(ks), cs, map_put(ok, head(ks), True))
    else:
        return xa_air_opt_efp_merge(tail(ks), cs, ok)

# Checks in O(B) whether any block carries the "handler" attribute (required for h.catch.enter targets).
def xa_air_opt_has_handler_p(blocks, b, nb):
    if (b >= nb):
        return None
    elif al_truthy(xa_air_opt_tags_has_p(xa_air_blk_attrs(al_vec_ref(blocks, b)), "handler")):
        return True
    else:
        return xa_air_opt_has_handler_p(blocks, al_wrap((b + 1)), nb)

# Successor IDs of terminator operands with at most two distinct `blk-ref` targets (the `jump` / `br` shapes),
# exactly as xa-air-opt-blk-succs-args lists them, without its bookkeeping tuple; 'slow for a `sw-arm` or a third
# distinct target.
def xa_air_opt_blk_succs_2(args, blkidx, s1, s2):
    if (args is None):
        if (s1 is None):
            return None
        elif (s2 is None):
            return [s1]
        else:
            return [s1, s2]
    else:
        a = head(args)
        tag = (head(a) if pairp(a) else None)
        if al_eq(tag, sym("blk-ref")):
            bid = blkidx.get(nth(1, a))
            if (bid is None):
                return xa_air_opt_blk_succs_2(tail(args), blkidx, s1, s2)
            elif (s1 is None):
                return xa_air_opt_blk_succs_2(tail(args), blkidx, bid, None)
            elif al_num_eq(bid, s1):
                return xa_air_opt_blk_succs_2(tail(args), blkidx, s1, s2)
            elif (s2 is None):
                return xa_air_opt_blk_succs_2(tail(args), blkidx, s1, bid)
            elif al_num_eq(bid, s2):
                return xa_air_opt_blk_succs_2(tail(args), blkidx, s1, s2)
            else:
                return sym("slow")
        elif al_eq(tag, sym("sw-arm")):
            return sym("slow")
        else:
            return xa_air_opt_blk_succs_2(tail(args), blkidx, s1, s2)

# Collects a block's deduplicated successor IDs from its terminator and (only when scan-insts-p) h.catch.enter ops.
def xa_air_opt_blk_succs_opt(blk, blkidx, scan_insts_p):
    term = (None if al_truthy(scan_insts_p) else xa_air_blk_term(blk))
    fast = (
        sym("slow")
        if (al_truthy(scan_insts_p) or (blkidx is None) or (term is None))
        else xa_air_opt_blk_succs_2(xa_air_term_args(term), blkidx, None, None)
    )
    if (not al_eq(fast, sym("slow"))):
        return fast
    else:
        return xa_air_opt_blk_succs_gen(blk, blkidx, scan_insts_p)

# General case of xa-air-opt-blk-succs-opt.
def xa_air_opt_blk_succs_gen(blk, blkidx, scan_insts_p):
    if (blkidx is None):
        return None
    else:
        term = xa_air_blk_term(blk)
        tres = (
            None
            if (term is None)
            else xa_air_opt_blk_succs_args(xa_air_term_args(term), blkidx, None, None, 0)
        )
        acc0 = (None if (tres is None) else nth(0, tres))
        seen0 = (None if (tres is None) else nth(1, tres))
        cnt0 = (0 if (tres is None) else nth(2, tres))
        acc = (
            (
                lambda insts:
                    xa_air_opt_blk_succs_insts(insts, 0, al_len(insts), blkidx, acc0, seen0, cnt0)
            )(xa_air_blk_insts(blk))
            if al_truthy(scan_insts_p)
            else acc0
        )
        if ((acc is None) or (tail(acc) is None)):
            return acc
        else:
            return reverse(acc)

# Collects a block's deduplicated successor IDs directly from its terminator and any h.catch.enter ops.
def xa_air_opt_blk_succs(blk, blkidx):
    return xa_air_opt_blk_succs_opt(blk, blkidx, True)

# Maps each reachable block ID in an RPO list to its 0-based RPO rank using direct map updates.
# !unique: m: !map, -> !map
def xa_air_opt_build_rpo_num(rpo, idx, m: dict[Any, Any]) -> dict[Any, Any]:
    if (rpo is None):
        return m
    else:
        return xa_air_opt_build_rpo_num(tail(rpo), al_wrap((idx + 1)), map_put(m, head(rpo), idx))

# Fills a dense RPO rank table in place: slot `b` holds block `b`'s rank (-1 when unreachable) and the last slot the
# number of reachable blocks.
# local
# !unique: v: !i64-vec, -> !i64-vec
def xa_air_opt_rn_fill(rpo, idx: int, v: list[int]) -> list[int]:
    if (rpo is None):
        return i64_vec_set(v, al_wrap((al_len(v) - 1)), idx)
    else:
        return xa_air_opt_rn_fill(tail(rpo), al_wrap((idx + 1)), i64_vec_set(v, head(rpo), idx))

# RPO rank table of the reachable blocks `rpo` of an `nb`-block CFG: the dense table of xa-air-opt-rn-fill up to the
# dense cap, else the block -> rank map. Read it only through xa-air-opt-rn-get, -has and -count.
def xa_air_opt_rpo_rank(rpo, nb: int):
    if (nb <= xa_air_opt_dense_cap()):
        return xa_air_opt_rn_fill(rpo, 0, ([-1] * (al_wrap((nb + 1)))))
    else:
        return xa_air_opt_build_rpo_num(rpo, 0, {})

# RPO rank of block `b` in a rank table, or nil when `b` is unreachable or not a block of the table's CFG.
def xa_air_opt_rn_get(rn, b):
    if isinstance(rn, list):
        if (numberp(b) and (b >= 0) and (b < al_wrap((al_len(rn) - 1)))):
            r = al_vec_ref(rn, b)
            if (r < 0):
                return None
            else:
                return r
        else:
            return None
    else:
        return rn.get(b)

# True when block `b` is reachable in a rank table.
def xa_air_opt_rn_has(rn, b):
    if isinstance(rn, list):
        return al_bool((not (xa_air_opt_rn_get(rn, b) is None)))
    else:
        return al_bool((b in rn))

# Number of reachable blocks recorded in a rank table.
def xa_air_opt_rn_count(rn):
    if isinstance(rn, list):
        return al_vec_ref(rn, al_wrap((al_len(rn) - 1)))
    else:
        return al_len(rn)

# The block -> rank map of a rank table, for consumers outside this module (dominator construction).
def xa_air_opt_rn_map(rpo, rn):
    if isinstance(rn, list):
        return xa_air_opt_build_rpo_num(rpo, 0, {})
    else:
        return rn

# Successor list of block `s`: computed from the block when `succs` is nil, else read from the precomputed table (a
# vector of successor lists indexed by block id, or a block -> successors map).
def xa_air_opt_succs_at(succs, s, blocks, blkidx, scan_insts_p):
    if (succs is None):
        return xa_air_opt_blk_succs_opt(al_vec_ref(blocks, s), blkidx, scan_insts_p)
    elif vecp(succs):
        return al_vec_ref(succs, s)
    else:
        return succs.get(s)

# Iterative postorder DFS with dense visitation marks. The current cursor stays in arguments;
# a saved frame whose last successor is being visited needs only its block ID.
# local
# !unique: seen: !i64-vec
def xa_air_opt_rpo_dfs_dense(b, edges, parents, seen: list[int], post, blocks, blkidx, scan_insts_p, succs):
    if (edges is None):
        next = cons(b, post)
        if (parents is None):
            return next
        else:
            frame = head(parents)
            if pairp(frame):
                return xa_air_opt_rpo_dfs_dense(head(frame), tail(frame), tail(parents), seen, next, blocks, blkidx, scan_insts_p, succs)
            else:
                return xa_air_opt_rpo_dfs_dense(frame, None, tail(parents), seen, next, blocks, blkidx, scan_insts_p, succs)
    else:
        s = head(edges)
        more = tail(edges)
        if al_num_eq(al_vec_ref(seen, s), 0):
            ss = xa_air_opt_succs_at(succs, s, blocks, blkidx, scan_insts_p)
            return xa_air_opt_rpo_dfs_dense(s, ss, cons((b if (more is None) else cons(b, more)), parents), i64_vec_set(seen, s, 1), post, blocks, blkidx, scan_insts_p, succs)
        else:
            return xa_air_opt_rpo_dfs_dense(b, more, parents, seen, post, blocks, blkidx, scan_insts_p, succs)

# For large CFGs, build a sparse successor table instead of copying a large visitation vector in Stage 0.
# local
def xa_air_opt_rpo_succs(blocks, b, nb, blkidx, scan_insts_p, acc):
    if (b >= nb):
        return acc
    else:
        ss = xa_air_opt_blk_succs_opt(al_vec_ref(blocks, b), blkidx, scan_insts_p)
        return xa_air_opt_rpo_succs(blocks, al_wrap((b + 1)), nb, blkidx, scan_insts_p, (acc if (ss is None) else map_put(acc, b, ss)))

# Largest block or value count given a dense in-place `!i64-vec` scratch table: 4000 slots (32000 bytes) stay below the
# 32 KiB young-generation object limit, and bound the whole-vector copy each `i64-vec-set` makes in the Stage-0 VM.
def xa_air_opt_dense_cap() -> int:
    return 4000

# Start RPO at entry, with bounded dense scratch space and a sparse fallback for larger CFGs.
def xa_air_opt_rpo_dense(blocks, blkidx, scan_insts_p, succs):
    nb = al_len(blocks)
    if (nb <= 0):
        return None
    else:
        s0 = xa_air_opt_succs_at(succs, 0, blocks, blkidx, scan_insts_p)
        if (s0 is None):
            return [0]
        elif (nb <= xa_air_opt_dense_cap()):
            return xa_air_opt_rpo_dfs_dense(0, s0, None, i64_vec_set(([0] * nb), 0, 1), None, blocks, blkidx, scan_insts_p, succs)
        else:
            sm = (
                xa_air_opt_rpo_succs(blocks, 1, nb, blkidx, scan_insts_p, map_put({}, 0, s0))
                if (succs is None)
                else succs
            )
            return xa_air_v_dfs_rpo_loop([cons(0, s0)], map_put({}, 0, True), None, sm)

# Computes reachable RPO ordering and block-to-RPO-rank map from entry block 0, skipping instruction scans when no handler exists.
def xa_air_opt_blks_rpo_opt(blocks, blkidx, has_hnd):
    rpo = xa_air_opt_rpo_dense(blocks, blkidx, has_hnd, None)
    return cons(rpo, xa_air_opt_rpo_rank(rpo, al_len(blocks)))

# Computes reachable RPO ordering and block-to-RPO-rank map from entry block 0 without full CFG/idom.
def xa_air_opt_blks_rpo(blocks, blkidx):
    has_hnd = xa_air_opt_has_handler_p(blocks, 0, al_len(blocks))
    return xa_air_opt_blks_rpo_opt(blocks, blkidx, has_hnd)

# Returns the reachable RPO block list and RPO rank map for an AIR function.
def xa_air_opt_fn_rpo(fn):
    return xa_air_opt_blks_rpo(xa_air_fn_blocks(fn), xa_air_fn_blkidx(fn))

# Builds full CFG tables (succs, preds, in-edges), reachable RPO order, and immediate dominators.
def xa_air_opt_blks_cfg_rpo(blocks, blkidx):
    nb = al_len(blocks)
    cfg = xa_air_v_build_cfg_loop(blocks, 0, nb, blkidx, {}, {}, {}, {}, {})
    succs_m = nth(1, cfg)
    preds_m = nth(2, cfg)
    s0 = succs_m.get(0)
    rpo = xa_air_v_dfs_rpo_loop([cons(0, s0)], map_put({}, 0, True), None, succs_m)
    rpo_num = xa_air_opt_build_rpo_num(rpo, 0, {})
    idom = xa_air_v_compute_idom_loop(rpo, preds_m, map_put({}, 0, 0), rpo_num)
    return [cfg, rpo, rpo_num, idom]

# Successor-list vector and predecessor map of blocks `b` down to 0 using `!map`, skipping catch scans without handlers.
# !unique: preds_m: !map
def xa_air_opt_pri_loop(blocks, b: int, blkidx, has_hnd, succ_acc, preds_m: dict[Any, Any]):
    if (b < 0):
        return cons(xa_air_list_to_vec(succ_acc), preds_m)
    else:
        blk = al_vec_ref(blocks, b)
        term = xa_air_blk_term(blk)
        tedges = (None if (term is None) else xa_air_v_term_edges_loop(xa_air_term_args(term), blkidx, None))
        alledges = (
            (
                lambda insts:
                    (
                        lambda cres:
                            (tedges if (cres is None) else xa_append_fast(tedges, head(cres)))
                    )(xa_air_v_catch_edges_insts(insts, 0, xa_air_v_ninsts(insts), blkidx, None, None))
            )(xa_air_blk_insts(blk))
            if al_truthy(has_hnd)
            else tedges
        )
        succs = xa_air_v_edges_to_succs(alledges, None)
        return xa_air_opt_pri_loop(blocks, al_wrap((b - 1)), blkidx, has_hnd, cons(succs, succ_acc), xa_air_opt_add_preds_u(b, succs, preds_m))

# `(preds-m rpo idom)` of xa-air-opt-blks-cfg-rpo (its `(nth 2 (nth 0 r))`, `(nth 1 r)` and `(nth 3 r)`), without the
# edge, incoming-edge and handler-target tables, and with a dense RPO walk up to the dense cap.
def xa_air_opt_blks_pri(blocks, blkidx):
    nb = al_len(blocks)
    if (nb > xa_air_opt_dense_cap()):
        cr = xa_air_opt_blks_cfg_rpo(blocks, blkidx)
        return [nth(2, nth(0, cr)), nth(1, cr), nth(3, cr)]
    else:
        has_hnd = xa_air_opt_has_handler_p(blocks, 0, nb)
        sp = xa_air_opt_pri_loop(blocks, al_wrap((nb - 1)), blkidx, has_hnd, None, {})
        preds_m = tail(sp)
        rpo = xa_air_opt_rpo_dense(blocks, blkidx, has_hnd, head(sp))
        idom = xa_air_opt_idom_dense(rpo, preds_m, nb, xa_air_opt_rpo_rank(rpo, nb))
        return [preds_m, rpo, idom]

# Returns full CFG, RPO, and immediate-dominator tables for an AIR function.
def xa_air_opt_fn_cfg_rpo(fn):
    return xa_air_opt_blks_cfg_rpo(xa_air_fn_blocks(fn), xa_air_fn_blkidx(fn))

# Remaps an RPO list of old block IDs through an old-to-new ID table (a map, or the dense table of
# xa-air-opt-idm-fill), dropping omitted blocks in O(B).
def xa_air_opt_remap_rpo(rpo, id_map, acc):
    if (rpo is None):
        return reverse(acc)
    elif isinstance(id_map, list):
        nid = al_vec_ref(id_map, head(rpo))
        return xa_air_opt_remap_rpo(tail(rpo), id_map, (acc if (nid < 0) else cons(nid, acc)))
    else:
        nid = id_map.get(head(rpo))
        return xa_air_opt_remap_rpo(tail(rpo), id_map, (acc if (nid is None) else cons(nid, acc)))

# Fills the dense old -> new block ID table of a compaction that keeps block 0 and every reachable block not in
# `absorbed` (nil for none), numbering kept blocks contiguously in index order; -1 marks a dropped block.
# local
# !unique: v: !i64-vec, -> !i64-vec
def xa_air_opt_idm_fill(b: int, nb: int, rpo_num, absorbed, next: int, v: list[int]) -> list[int]:
    if (b >= nb):
        return v
    elif ((al_num_eq(b, 0) or al_truthy(xa_air_opt_rn_has(rpo_num, b))) and
        ((absorbed is None) or (not (b in absorbed)))):
        return xa_air_opt_idm_fill(al_wrap((b + 1)), nb, rpo_num, absorbed, al_wrap((next + 1)), i64_vec_set(v, b, next))
    else:
        return xa_air_opt_idm_fill(al_wrap((b + 1)), nb, rpo_num, absorbed, next, v)

# Old -> new block ID table for a compaction (see xa-air-opt-idm-fill): dense up to the dense cap, else the map the
# renumbering loop built.
def xa_air_opt_idm_table(nb: int, rpo_num, absorbed, id_map):
    if (nb <= xa_air_opt_dense_cap()):
        return xa_air_opt_idm_fill(0, nb, rpo_num, absorbed, 0, ([-1] * nb))
    else:
        return id_map

# Initial old -> new ID map of a renumbering loop: none when xa-air-opt-idm-table rebuilds a dense table afterwards.
def xa_air_opt_idm_init(nb: int):
    if (nb <= xa_air_opt_dense_cap()):
        return None
    else:
        return {}

# Retains entry block 0 and reachable blocks while renumbering contiguously and recording old-to-new IDs in one pass
# (only into a non-nil `id-map`).
def xa_air_opt_prune_renum_loop(blocks, b, nb, rpo_num, next_id, blk_acc, blkidx, id_map):
    if (b >= nb):
        return [xa_air_list_to_vec(reverse(blk_acc)), blkidx, id_map]
    elif (al_num_eq(b, 0) or al_truthy(xa_air_opt_rn_has(rpo_num, b))):
        blk0 = al_vec_ref(blocks, b)
        bname = xa_air_blk_name(blk0)
        nblk = (
            blk0
            if al_num_eq(b, next_id)
            else xa_air_mk_blk(
                next_id,
                bname,
                xa_air_blk_params(blk0),
                xa_air_blk_insts(blk0),
                xa_air_blk_term(blk0),
                xa_air_blk_attrs(blk0)
            )
        )
        return xa_air_opt_prune_renum_loop(blocks, al_wrap((b + 1)), nb, rpo_num, al_wrap((next_id + 1)), cons(nblk, blk_acc), map_put(blkidx, bname, next_id), (None if (id_map is None) else map_put(id_map, b, next_id)))
    else:
        return xa_air_opt_prune_renum_loop(blocks, al_wrap((b + 1)), nb, rpo_num, next_id, blk_acc, blkidx, id_map)

# Drops CFG-unreachable blocks via RPO reachability and renumbers surviving blocks in-place, preserving mapped RPO.
def xa_air_opt_prune_unreachable_with_rpo(blocks, blkidx, rr_opt):
    nb = al_len(blocks)
    if (nb <= 1):
        return [blocks, blkidx, None, ([0] if al_num_eq(nb, 1) else None)]
    else:
        rr0 = (xa_air_opt_blks_rpo(blocks, blkidx) if (rr_opt is None) else rr_opt)
        rr = (
            xa_air_opt_blks_rpo_opt(blocks, blkidx, True)
            if ((xa_air_opt_rn_count(tail(rr0)) < nb) and
                al_truthy(xa_air_opt_rpo_has_hcase_p(head(rr0), blocks)))
            else rr0
        )
        rpo = head(rr)
        rpo_num = tail(rr)
        if al_num_eq(xa_air_opt_rn_count(rpo_num), nb):
            return [blocks, blkidx, None, rpo]
        else:
            pr = xa_air_opt_prune_renum_loop(blocks, 0, nb, rpo_num, 0, None, {}, xa_air_opt_idm_init(nb))
            nrpo = xa_air_opt_remap_rpo(rpo, xa_air_opt_idm_table(nb, rpo_num, None, nth(2, pr)), None)
            return [nth(0, pr), nth(1, pr), True, nrpo]

# Prunes unreachable blocks without a precomputed RPO, returning `(blocks blkidx changed-p)`.
def xa_air_opt_prune_unreachable_core(blocks, blkidx):
    pr = xa_air_opt_prune_unreachable_with_rpo(blocks, blkidx, None)
    return [nth(0, pr), nth(1, pr), nth(2, pr)]

# Prunes unreachable blocks from an AIR function and rebuilds metadata when blocks are removed.
def xa_air_opt_prune_unreachable(fn):
    blocks = xa_air_fn_blocks(fn)
    pr = xa_air_opt_prune_unreachable_core(blocks, xa_air_fn_blkidx(fn))
    if (nth(2, pr) is None):
        return fn
    else:
        return xa_air_opt_rebuild_fn(fn, nth(0, pr))

# Effect-safe DCE (shared between H and L)
# Computes an instruction's effects using the descriptor already looked up by the caller.
def xa_air_opt_inst_eff_with_info(inst, info: list[Any]) -> int:
    attrs = xa_air_inst_attrs(inst)
    op_eff = xa_air_v_op_eff(info)
    if (attrs is None):
        return op_eff
    else:
        return (op_eff | tail(xa_air_v_attr_eff_mask(attrs, 0, None)))

# Computes base and explicit effects; unknown opcodes conservatively have every effect.
def xa_air_opt_inst_eff_mask(inst) -> int:
    info = xa_air_op_info(xa_air_inst_op(inst))
    if (info is None):
        return 511
    else:
        return xa_air_opt_inst_eff_with_info(inst, info)

# Identifies scoping/tagging ops (l.tag, catch/arena enter/exit, h.fuel) that DCE must never remove.
def xa_air_opt_protected_op_p(opstr: str) -> bool:
    return (
        al_equal(opstr, "l.tag") or
        (
            al_equal(opstr, "h.catch.enter") or
            (
                al_equal(opstr, "h.catch.exit") or
                (
                    al_equal(opstr, "h.arena.enter") or
                    (al_equal(opstr, "h.arena.exit") or al_equal(opstr, "h.fuel"))
                )
            )
        )
    )

# Fast-path predicate for 0-effect, non-protected AIR-H/AIR-L ops that DCE may drop when unused and unattributed.
def xa_air_opt_dce_pure_fast_p(opstr):
    if (al_len(opstr) < 3):
        return None
    else:
        c0 = al_at(opstr, 0)
        c2 = al_at(opstr, 2)
        if al_num_eq(c0, 104):
            return (
                (al_bool(al_num_eq(c2, 99)) and al_equal(opstr, "h.const")) or
                (
                    (al_bool(al_num_eq(c2, 105)) and al_equal(opstr, "h.is")) or
                    (al_bool(al_num_eq(c2, 110)) and al_equal(opstr, "h.null?"))
                )
            )
        elif (not al_num_eq(c0, 108)):
            return None
        elif al_num_eq(c2, 97):
            return (al_equal(opstr, "l.add") or al_equal(opstr, "l.and"))
        elif al_num_eq(c2, 101):
            return al_equal(opstr, "l.eq")
        elif al_num_eq(c2, 102):
            return al_equal(opstr, "l.fix.word")
        elif al_num_eq(c2, 103):
            return (al_equal(opstr, "l.gt") or al_equal(opstr, "l.ge"))
        elif al_num_eq(c2, 108):
            return (al_equal(opstr, "l.lt") or al_equal(opstr, "l.le"))
        elif al_num_eq(c2, 109):
            return al_equal(opstr, "l.mul")
        elif al_num_eq(c2, 110):
            return (al_equal(opstr, "l.ne") or (al_equal(opstr, "l.neg") or al_equal(opstr, "l.not")))
        elif al_num_eq(c2, 111):
            return al_equal(opstr, "l.or")
        elif al_num_eq(c2, 115):
            return (
                al_equal(opstr, "l.sub") or
                (
                    al_equal(opstr, "l.shl") or
                    (
                        al_equal(opstr, "l.shr") or
                        (al_equal(opstr, "l.sar") or (al_equal(opstr, "l.select") or al_equal(opstr, "l.sext")))
                    )
                )
            )
        elif al_num_eq(c2, 117):
            return (
                al_equal(opstr, "l.ult") or
                (al_equal(opstr, "l.ule") or (al_equal(opstr, "l.ugt") or al_equal(opstr, "l.uge")))
            )
        elif al_num_eq(c2, 118):
            return al_equal(opstr, "l.val.bits")
        elif al_num_eq(c2, 120):
            return al_equal(opstr, "l.xor")
        elif al_num_eq(c2, 122):
            return al_equal(opstr, "l.zext")
        else:
            return None

# Tests effects only after all destinations are known dead; retain every original DCE exclusion.
# local
def xa_air_opt_dce_dead_effects_p(inst, single):
    op = xa_air_inst_op(inst)
    opstr = (op if stringp(op) else str(op))
    return al_or(
        (
            (xa_air_opt_dce_pure_fast_p(opstr) if (xa_air_inst_attrs(inst) is None) else None)
            if al_truthy(single)
            else None
        ),
        lambda: (
            al_bool((not al_truthy(xa_air_opt_protected_op_p(opstr)))) and
            al_bool(al_num_eq((xa_air_opt_inst_eff_mask(inst) & 510), 0))
        )
    )

# Checks whether an instruction is dead and effect-safe to drop: non-protected, no non-read
# effects (mask & 510 == 0), at least one destination, and zero remaining destination uses.
def xa_air_opt_dce_droppable_p(inst, uses_m: XaAirOptUseMap) -> bool:
    dsts = xa_air_inst_dsts(inst)
    if (dsts is None):
        return None
    elif (tail(dsts) is None):
        return (xa_air_opt_dce_dead_effects_p(inst, True) if (not (head(head(dsts)) in uses_m)) else None)
    else:
        return (
            xa_air_opt_dce_dead_effects_p(inst, None)
            if al_truthy(xa_air_opt_all_dsts_unused_p(dsts, uses_m))
            else None
        )

# Verifies that none of an instruction's destination SSA names appear in the live use-count map.
def xa_air_opt_all_dsts_unused_p(dsts: list[Any], uses_m: XaAirOptUseMap) -> bool:
    if (dsts is None):
        return True
    elif (xa_air_v_dst_name(head(dsts)) in uses_m):
        return None
    else:
        return xa_air_opt_all_dsts_unused_p(tail(dsts), uses_m)

# Counts uses directly from a worklist, without projecting a second list of SSA names.
def xa_air_opt_count_uses_ops(wl: list[Any], uses_m: XaAirOptUseMap) -> XaAirOptUseMap:
    if (wl is None):
        return uses_m
    else:
        op = head(wl)
        rem = tail(wl)
        if (not pairp(op)):
            return xa_air_opt_count_uses_ops(rem, uses_m)
        else:
            tag = head(op)
            if al_eq(tag, sym("var")):
                v = head(tail(op))
                c0 = uses_m.get(v)
                return xa_air_opt_count_uses_ops(rem, map_put(uses_m, v, (1 if (c0 is None) else al_wrap((c0 + 1)))))
            elif al_eq(tag, sym("blk-ref")):
                args = nth(2, op)
                return xa_air_opt_count_uses_ops((args if (rem is None) else xa_rev_prepend(args, rem)), uses_m)
            elif al_eq(tag, sym("sw-arm")):
                bref = nth(2, op)
                if (pairp(bref) and al_eq(head(bref), sym("blk-ref"))):
                    args = nth(2, bref)
                    return xa_air_opt_count_uses_ops((args if (rem is None) else xa_rev_prepend(args, rem)), uses_m)
                else:
                    return xa_air_opt_count_uses_ops(rem, uses_m)
            else:
                return xa_air_opt_count_uses_ops(rem, uses_m)

# Increments use counts in the live use-count map for each SSA variable referenced by an op.
def xa_air_opt_inc_vars_uses(vars: XaAirOptStrList, uses_m: XaAirOptUseMap) -> XaAirOptUseMap:
    if (vars is None):
        return uses_m
    else:
        v = head(vars)
        c0 = uses_m.get(v)
        c = (1 if (c0 is None) else al_wrap((c0 + 1)))
        return xa_air_opt_inc_vars_uses(tail(vars), map_put(uses_m, v, c))

# Decrements operand use counts when DCE drops an instruction, deleting entries that hit zero
# so newly dead upstream definitions are exposed within the same backward sweep.
def xa_air_opt_dec_vars_uses(vars: XaAirOptStrList, uses_m: XaAirOptUseMap) -> XaAirOptUseMap:
    if (vars is None):
        return uses_m
    else:
        v = head(vars)
        c = uses_m.get(v)
        if (c is None):
            return xa_air_opt_dec_vars_uses(tail(vars), uses_m)
        else:
            return xa_air_opt_dec_vars_uses(tail(vars), (map_del(uses_m, v) if (c <= 1) else map_put(uses_m, v, al_wrap((c - 1)))))

# Accumulates SSA variable use counts across all instructions in a basic block without intermediate list allocation.
def xa_air_opt_count_uses_insts(insts: list[Any], i: int, n: int, uses_m: XaAirOptUseMap) -> XaAirOptUseMap:
    if (i >= n):
        return uses_m
    else:
        return xa_air_opt_count_uses_insts(insts, al_wrap((i + 1)), n, xa_air_opt_count_uses_ops(xa_air_inst_args(al_vec_ref(insts, i)), uses_m))

# Computes whole-function SSA variable use counts across all instructions and terminators.
def xa_air_opt_count_uses_blks(blocks: list[Any], b: int, nb: int, uses_m: XaAirOptUseMap) -> XaAirOptUseMap:
    if (b >= nb):
        return uses_m
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        term = xa_air_blk_term(blk)
        u1 = xa_air_opt_count_uses_insts(insts, 0, al_len(insts), uses_m)
        u2 = (u1 if (term is None) else xa_air_opt_count_uses_ops(xa_air_term_args(term), u1))
        return xa_air_opt_count_uses_blks(blocks, al_wrap((b + 1)), nb, u2)

# Decrements SSA variable use counts directly from an operand worklist (descending into blk-ref and sw-arm args)
# without allocating an intermediate var list, deleting entries that hit zero to expose upstream dead ops immediately.
def xa_air_opt_dec_uses_ops(wl: list[Any], uses_m: XaAirOptUseMap) -> XaAirOptUseMap:
    if (wl is None):
        return uses_m
    else:
        op = head(wl)
        rem = tail(wl)
        if (not pairp(op)):
            return xa_air_opt_dec_uses_ops(rem, uses_m)
        else:
            tag = head(op)
            if al_eq(tag, sym("var")):
                v = head(tail(op))
                c = uses_m.get(v)
                if (c is None):
                    return xa_air_opt_dec_uses_ops(rem, uses_m)
                else:
                    return xa_air_opt_dec_uses_ops(rem, (map_del(uses_m, v) if (c <= 1) else map_put(uses_m, v, al_wrap((c - 1)))))
            elif al_eq(tag, sym("blk-ref")):
                args = nth(2, op)
                return xa_air_opt_dec_uses_ops((args if (rem is None) else xa_rev_prepend(args, rem)), uses_m)
            elif al_eq(tag, sym("sw-arm")):
                bref = nth(2, op)
                if (pairp(bref) and al_eq(head(bref), sym("blk-ref"))):
                    args = nth(2, bref)
                    return xa_air_opt_dec_uses_ops((args if (rem is None) else xa_rev_prepend(args, rem)), uses_m)
                else:
                    return xa_air_opt_dec_uses_ops(rem, uses_m)
            else:
                return xa_air_opt_dec_uses_ops(rem, uses_m)

# Sweeps a block's instructions backwards, deleting dead effect-safe ops and updating use counts.
# Skips the untouched suffix until the first deletion, then builds only the shortened vector.
def xa_air_opt_dce_filter_rev(insts: list[Any], i: int, uses_m: XaAirOptUseMap, acc: list[Any], changed: bool) -> list[Any]:
    if (i < 0):
        return [(xa_air_list_to_vec(acc) if al_truthy(changed) else insts), uses_m, changed]
    else:
        ins = al_vec_ref(insts, i)
        if al_truthy(xa_air_opt_dce_droppable_p(ins, uses_m)):
            return xa_air_opt_dce_filter_rev(insts, al_wrap((i - 1)), xa_air_opt_dec_uses_ops(xa_air_inst_args(ins), uses_m), (
                acc
                if al_truthy(changed)
                else xa_air_opt_dce_copy_suffix(insts, al_wrap((i + 1)), al_wrap((al_len(insts) - 1)), None)
            ), True)
        else:
            return xa_air_opt_dce_filter_rev(insts, al_wrap((i - 1)), uses_m, (cons(ins, acc) if al_truthy(changed) else None), changed)

# Copies the already-checked suffix only when a DCE deletion requires a new vector.
def xa_air_opt_dce_copy_suffix(insts: list[Any], start: int, i: int, acc: list[Any]) -> list[Any]:
    if (i < start):
        return acc
    else:
        return xa_air_opt_dce_copy_suffix(insts, start, al_wrap((i - 1)), cons(al_vec_ref(insts, i), acc))

# Runs one reverse-RPO backward DCE sweep over blocks so cascading dead chains collapse in one pass.
def xa_air_opt_dce_rev_rpo_blks(rev_rpo: XaAirOptIntList, blocks: list[Any], uses_m: XaAirOptUseMap, blks_m: dict[Any, Any], changed: bool) -> list[Any]:
    if (rev_rpo is None):
        return [blks_m, uses_m, changed]
    else:
        b = head(rev_rpo)
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        n = al_len(insts)
        if al_num_eq(n, 0):
            return xa_air_opt_dce_rev_rpo_blks(tail(rev_rpo), blocks, uses_m, blks_m, changed)
        else:
            fr = xa_air_opt_dce_filter_rev(insts, al_wrap((n - 1)), uses_m, None, None)
            ninsts = nth(0, fr)
            uses1 = nth(1, fr)
            bchg = nth(2, fr)
            nblks_m = (
                blks_m
                if (bchg is None)
                else map_put(blks_m, b, xa_air_mk_blk(
                    xa_air_blk_id(blk),
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    ninsts,
                    xa_air_blk_term(blk),
                    xa_air_blk_attrs(blk)
                ))
            )
            return xa_air_opt_dce_rev_rpo_blks(tail(rev_rpo), blocks, uses1, nblks_m, (changed if al_truthy(changed) else bchg))

# Runs one backward DCE sweep in reverse block-index order, rebuilding the block vector directly.
def xa_air_opt_dce_rev_idx_blks(blocks: list[Any], b: int, uses_m: XaAirOptUseMap, acc: list[Any], changed: bool) -> tuple[Any, Any]:
    if (b < 0):
        return cons(xa_air_list_to_vec(acc), changed)
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        n = al_len(insts)
        if al_num_eq(n, 0):
            return xa_air_opt_dce_rev_idx_blks(blocks, al_wrap((b - 1)), uses_m, cons(blk, acc), changed)
        else:
            fr = xa_air_opt_dce_filter_rev(insts, al_wrap((n - 1)), uses_m, None, None)
            ninsts = nth(0, fr)
            uses1 = nth(1, fr)
            bchg = nth(2, fr)
            nblk = (
                blk
                if (bchg is None)
                else xa_air_mk_blk(
                    xa_air_blk_id(blk),
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    ninsts,
                    xa_air_blk_term(blk),
                    xa_air_blk_attrs(blk)
                )
            )
            return xa_air_opt_dce_rev_idx_blks(blocks, al_wrap((b - 1)), uses1, cons(nblk, acc), (changed if al_truthy(changed) else bchg))

# Iterates reverse-index DCE up to a fixed pass limit until reaching a fixed point.
def xa_air_opt_dce_loop_st(blocks: list[Any], rem_iters: int, any_changed: bool) -> tuple[Any, Any]:
    if (rem_iters <= 0):
        return cons(blocks, any_changed)
    else:
        nb = al_len(blocks)
        uses_m = xa_air_opt_count_uses_blks(blocks, 0, nb, {})
        pr = xa_air_opt_dce_rev_idx_blks(blocks, al_wrap((nb - 1)), uses_m, None, None)
        if (tail(pr) is None):
            return cons(blocks, any_changed)
        else:
            return xa_air_opt_dce_loop_st(head(pr), al_wrap((rem_iters - 1)), True)

# Runs bounded reverse-index DCE and returns only the resulting block vector.
def xa_air_opt_dce_loop(blocks: list[Any], rem_iters: int) -> list[Any]:
    return head(xa_air_opt_dce_loop_st(blocks, rem_iters, None))

# Fact matching & disjointness helpers shared by AIR-H, GVN and AIR-L.
# Converts an AIR-H check kind name into its canonical fact form ("fix" or ("kind" k)).
def xa_air_opt_h_kind_to_fact(k):
    if al_equal(k, "fix"):
        return "fix"
    elif (not (xa_air_kind_info(k) is None)):
        return ["kind", k]
    else:
        return None

# Extracts the low-3-bit runtime value tag (0..7) implied by a single fact, or -1 if unknown.
def xa_air_opt_h_fact_tag(f):
    if al_equal(f, "fix"):
        return 0
    elif (pairp(f) and al_equal(head(f), "tag")):
        return nth(1, f)
    elif (pairp(f) and al_equal(head(f), "kind")):
        ki = xa_air_kind_info(nth(1, f))
        if (ki is None):
            return -1
        else:
            return nth(1, ki)
    else:
        return -1

# Returns the first concrete runtime value tag implied by a fact list, or -1 if none.
def xa_air_opt_h_facts_known_tag(flist):
    if (flist is None):
        return -1
    else:
        tg = xa_air_opt_h_fact_tag(head(flist))
        if (tg >= 0):
            return tg
        else:
            return xa_air_opt_h_facts_known_tag(tail(flist))

# Extracts the first explicit ("kind" k) entry from a fact list, or nil if absent.
def xa_air_opt_h_facts_known_kind(flist):
    if (flist is None):
        return None
    else:
        f = head(flist)
        if (pairp(f) and al_equal(head(f), "kind")):
            return nth(1, f)
        else:
            return xa_air_opt_h_facts_known_kind(tail(flist))

# Normalizes shorthand AIR-H kind aliases (str/sym/clo/struct) to canonical kind names.
def xa_air_opt_h_kind_norm(k):
    if al_equal(k, "str"):
        return "string"
    elif al_equal(k, "sym"):
        return "symbol"
    elif al_equal(k, "clo"):
        return "closure"
    elif al_equal(k, "struct"):
        return "vec"
    else:
        return k

# Checks whether a kind belongs to the vec family (vec, raw-f64-struct, or raw-i64-struct).
def xa_air_opt_h_vec_subkind_p(k):
    kn = xa_air_opt_h_kind_norm(k)
    return (al_equal(kn, "vec") or (al_equal(kn, "raw-f64-struct") or al_equal(kn, "raw-i64-struct")))

# Maps a normalized AIR-H kind name to its runtime 3-bit value tag, or -1 if union/unknown.
def xa_air_opt_h_kind_tag(k):
    kn = xa_air_opt_h_kind_norm(k)
    if al_equal(kn, "fix"):
        return 0
    elif al_equal(kn, "nil"):
        return 7
    else:
        ki = xa_air_kind_info(kn)
        if (ki is None):
            return -1
        else:
            return nth(1, ki)

# Verifies that a kind name is recognized (concrete tag or number/list union) before claiming disjointness.
def xa_air_opt_h_known_kind_p(k):
    kn = xa_air_opt_h_kind_norm(k)
    return (al_equal(kn, "number") or (al_equal(kn, "list") or al_bool((xa_air_opt_h_kind_tag(kn) >= 0))))

# Tests whether a proven kind satisfies a target kind check, respecting vec/list/number subkinds.
def xa_air_opt_h_kind_satisfy_p(kk, kind):
    k1 = xa_air_opt_h_kind_norm(kk)
    k2 = xa_air_opt_h_kind_norm(kind)
    if al_equal(k1, k2):
        return True
    elif al_equal(k2, "vec"):
        return xa_air_opt_h_vec_subkind_p(k1)
    elif al_equal(k2, "list"):
        return (al_equal(k1, "pair") or al_equal(k1, "nil"))
    elif al_equal(k2, "number"):
        return (al_equal(k1, "fix") or (al_equal(k1, "bigint") or al_equal(k1, "f64")))
    else:
        return None

# Tests whether a single proven fact ("fix", tag, or kind) entails a target kind check.
def xa_air_opt_h_fact_satisfy_p(f, kind):
    k2 = xa_air_opt_h_kind_norm(kind)
    if al_equal(f, "fix"):
        return (al_equal(k2, "fix") or al_equal(k2, "number"))
    elif (pairp(f) and al_equal(head(f), "tag")):
        tg = nth(1, f)
        if al_num_eq(tg, 0):
            return (al_equal(k2, "fix") or al_equal(k2, "number"))
        elif al_num_eq(tg, 1):
            return (al_equal(k2, "pair") or al_equal(k2, "list"))
        elif al_num_eq(tg, 2):
            return al_equal(k2, "string")
        elif al_num_eq(tg, 3):
            return al_equal(k2, "symbol")
        elif al_num_eq(tg, 4):
            return al_equal(k2, "closure")
        elif al_num_eq(tg, 6):
            return (al_equal(k2, "bigint") or al_equal(k2, "number"))
        elif al_num_eq(tg, 7):
            return (al_equal(k2, "list") or al_equal(k2, "nil"))
        else:
            return None
    elif (pairp(f) and al_equal(head(f), "kind")):
        return xa_air_opt_h_kind_satisfy_p(nth(1, f), k2)
    else:
        return None

# Checks if any fact on a value proves a target kind, enabling h.check elision and h.is true-folding.
def xa_air_opt_h_facts_satisfy_p(flist, kind):
    if (flist is None):
        return None
    elif al_truthy(xa_air_opt_h_fact_satisfy_p(head(flist), kind)):
        return True
    else:
        return xa_air_opt_h_facts_satisfy_p(tail(flist), kind)

# Tests whether two recognized AIR-H kinds are provably disjoint (handling union kinds and tag-5 subkinds)
# so h.is can safely fold to false.
def xa_air_opt_h_kind_disjoint_p(kk, kind):
    k1 = xa_air_opt_h_kind_norm(kk)
    k2 = xa_air_opt_h_kind_norm(kind)
    if ((not al_truthy(xa_air_opt_h_known_kind_p(k1))) or
        (not al_truthy(xa_air_opt_h_known_kind_p(k2)))):
        return None
    elif al_equal(k1, k2):
        return None
    elif al_equal(k2, "vec"):
        return al_bool((not al_truthy(xa_air_opt_h_vec_subkind_p(k1))))
    elif al_equal(k1, "vec"):
        return al_bool((not al_truthy(xa_air_opt_h_vec_subkind_p(k2))))
    elif al_equal(k2, "number"):
        return al_bool((not (al_equal(k1, "fix") or al_equal(k1, "bigint") or al_equal(k1, "f64"))))
    elif al_equal(k1, "number"):
        return al_bool((not (al_equal(k2, "fix") or al_equal(k2, "bigint") or al_equal(k2, "f64"))))
    elif al_equal(k2, "list"):
        return al_bool((not (al_equal(k1, "pair") or al_equal(k1, "nil"))))
    elif al_equal(k1, "list"):
        return al_bool((not (al_equal(k2, "pair") or al_equal(k2, "nil"))))
    else:
        tg1 = xa_air_opt_h_kind_tag(k1)
        tg2 = xa_air_opt_h_kind_tag(k2)
        if ((tg1 < 0) or (tg2 < 0)):
            return None
        elif (not al_num_eq(tg1, tg2)):
            return True
        elif al_num_eq(tg1, 5):
            return al_bool((not al_equal(k1, k2)))
        else:
            return None

# Tests whether a single fact rules out a queried kind while keeping generic tag-5 heap objects conservative.
def xa_air_opt_h_fact_disjoint_p(f, kind):
    k2 = xa_air_opt_h_kind_norm(kind)
    if al_equal(f, "fix"):
        return xa_air_opt_h_kind_disjoint_p("fix", k2)
    elif (pairp(f) and al_equal(head(f), "kind")):
        return xa_air_opt_h_kind_disjoint_p(nth(1, f), k2)
    elif (pairp(f) and al_equal(head(f), "tag")):
        tg = nth(1, f)
        if al_num_eq(tg, 0):
            return xa_air_opt_h_kind_disjoint_p("fix", k2)
        elif al_num_eq(tg, 1):
            return xa_air_opt_h_kind_disjoint_p("pair", k2)
        elif al_num_eq(tg, 2):
            return xa_air_opt_h_kind_disjoint_p("string", k2)
        elif al_num_eq(tg, 3):
            return xa_air_opt_h_kind_disjoint_p("symbol", k2)
        elif al_num_eq(tg, 4):
            return xa_air_opt_h_kind_disjoint_p("closure", k2)
        elif al_num_eq(tg, 6):
            return xa_air_opt_h_kind_disjoint_p("bigint", k2)
        elif al_num_eq(tg, 7):
            return xa_air_opt_h_kind_disjoint_p("nil", k2)
        elif al_num_eq(tg, 5):
            if al_equal(k2, "list"):
                return True
            elif al_equal(k2, "number"):
                return None
            else:
                ktg = xa_air_opt_h_kind_tag(k2)
                return (al_bool((ktg >= 0)) and al_bool((not al_num_eq(ktg, 5))))
        else:
            return None
    else:
        return None

# True when masked header subtag `k` denotes a fixed-length vector whose element count lives at byte offset +3.
def xa_air_opt_dp_vec_subtag_p(k):
    return (
        al_equal(k, 104) or
        (
            al_equal(k, 248) or
            (al_equal(k, 136) or (al_equal(k, 56) or (al_equal(k, 88) or al_equal(k, 184))))
        )
    )

# Keep only GC-/call-invariant entries (`s104:`, `ref:`, and `shl3:`) from dom-prop `ptr-m` across merges and calls.
def xa_air_opt_dp_keep_ptr_inv(ks, ptr_m, out):
    if (ks is None):
        return out
    else:
        k = head(ks)
        return xa_air_opt_dp_keep_ptr_inv(tail(ks), ptr_m, (
            map_put(out, k, ptr_m.get(k))
            if (stringp(k) and
                (((al_len(k) >= 5) and
                        (al_truthy(string_eq_at(k, 0, "s104:")) or al_truthy(string_eq_at(k, 0, "shl3:")))) or
                    ((al_len(k) >= 4) and al_truthy(string_eq_at(k, 0, "ref:")))))
            else out
        ))

# Retain immutable `"vl:"` (fixed-length vector element count) keys across dominator merges without extending `"vb:"` live ranges across loops.
def xa_air_opt_dp_keep_vl(add_m):
    return al_map_fold((lambda out, k, v: (
        map_put(out, k, v)
        if (stringp(k) and
            (al_len(k) >= 3) and
            (al_truthy(string_eq_at(k, 0, "vl:")) or al_truthy(string_eq_at(k, 0, "vb:"))))
        else out
    )), {}, add_m)

# Propagate non-negative `srng` bounds from `(l.shl base 3)` (`"shl3:<v>" -> base` in `ptr-m`) back to `base`.
# Sound because `"shl3:"` is recorded only for fit61 `base` (`base * 8` cannot wrap signed i64).
def xa_air_opt_l_dp_srng_unshl3_var(opnd, ptr_m, srng):
    if (al_num_eq(al_len(ptr_m), 0) or (not al_eq(xa_air_v_op_tag(opnd), sym("var")))):
        return srng
    else:
        vn = xa_air_v_op_arg1(opnd)
        base = ptr_m.get(("shl3:" + vn))
        rv = (None if (base is None) else srng.get(vn))
        if (rv is None):
            return srng
        else:
            lo = head(rv)
            hi = tail(rv)
            blo = (
                (al_wrap((lo + 7)) >> 3)
                if ((not (lo is None)) and (lo >= 0) and (lo <= 1152921504606846968))
                else None
            )
            bhi = ((hi >> 3) if ((not (hi is None)) and (hi >= 0) and (hi <= 1152921504606846975)) else None)
            if ((blo is None) and (bhi is None)):
                return srng
            else:
                return xa_air_opt_l_dp_srng_tighten(srng, base, blo, bhi)

# Apply `xa-air-opt-l-dp-srng-edge` and project any tightened `shl3:` bounds back to their unshifted base vars.
def xa_air_opt_l_dp_srng_edge_shl(cinfo, pol, valtbl, ptr_m, srng):
    s1 = xa_air_opt_l_dp_srng_edge(cinfo, pol, valtbl, srng)
    if (al_eq(s1, srng) or al_num_eq(al_len(ptr_m), 0)):
        return s1
    else:
        return xa_air_opt_l_dp_srng_unshl3_var(nth(2, cinfo), ptr_m, xa_air_opt_l_dp_srng_unshl3_var(nth(1, cinfo), ptr_m, s1))

# True when runtime routine `rtn` returns a packed fixed-length vector with identical subtag and element count as arg 0.
# Plain `rt_{fbip,b}_vec_set` are excluded because `rt_vec_set_raw` converts raw structs (subtags 120/152) to subtag 104.
def xa_air_opt_dp_len_pres_rt_p(rtn):
    return (
        stringp(rtn) and
        (
            al_equal(rtn, "rt_fbip_u8_vec_set") or
            (
                al_equal(rtn, "rt_b_u8_vec_set") or
                (
                    al_equal(rtn, "rt_fbip_u8_vec_set_u16") or
                    (
                        al_equal(rtn, "rt_b_u8_vec_set_u16") or
                        (
                            al_equal(rtn, "rt_fbip_u8_vec_set_u32") or
                            (
                                al_equal(rtn, "rt_b_u8_vec_set_u32") or
                                (
                                    al_equal(rtn, "rt_fbip_u8_vec_set_u56") or
                                    (
                                        al_equal(rtn, "rt_b_u8_vec_set_u56") or
                                        (
                                            al_equal(rtn, "rt_fbip_u8_vec_copy") or
                                            (
                                                al_equal(rtn, "rt_b_u8_vec_copy") or
                                                (
                                                    al_equal(rtn, "rt_fbip_u8_vec_fill") or
                                                    (
                                                        al_equal(rtn, "rt_b_u8_vec_fill") or
                                                        (
                                                            al_equal(rtn, "rt_fbip_u8_vec_copy_str") or
                                                            (
                                                                al_equal(rtn, "rt_b_u8_vec_copy_str") or
                                                                (
                                                                    al_equal(rtn, "rt_fbip_i64_vec_set") or
                                                                    (
                                                                        al_equal(rtn, "rt_b_i64_vec_set") or
                                                                        (
                                                                            al_equal(rtn, "rt_fbip_f64_vec_set") or
                                                                            (
                                                                                al_equal(rtn, "rt_b_f64_vec_set") or
                                                                                (
                                                                                    al_equal(rtn, "rt_fbip_i32_vec_set") or
                                                                                    (
                                                                                        al_equal(rtn, "rt_b_i32_vec_set") or
                                                                                        (al_equal(rtn, "rt_fbip_f32_vec_set") or al_equal(rtn, "rt_b_f32_vec_set"))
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

# Resolve `v` through `ref:` in `pm` (returns `v` when absent).
def xa_air_opt_dp_ref_get(v, pm):
    r = (pm.get(("ref:" + v)) if (al_len(pm) > 0) else None)
    if (r is None):
        return v
    else:
        return r

# Sole `blk-ref` edge argument list from block `pid` to block named `tname`, else nil.
def xa_air_opt_dp_pred_eargs(pid, tname, blocks):
    tm = xa_air_blk_term(al_vec_ref(blocks, pid))
    op = ("" if (tm is None) else str(xa_air_term_op(tm)))
    as_ = (None if (tm is None) else xa_air_term_args(tm))
    if (al_equal(op, "jump") and
        pairp(as_) and
        al_eq(xa_air_v_op_tag(head(as_)), sym("blk-ref")) and
        al_equal(xa_air_v_op_arg1(head(as_)), tname)):
        return xa_air_v_op_arg2(head(as_))
    elif (al_equal(op, "br") and pairp(as_) and pairp(tail(as_)) and pairp(tail(tail(as_)))):
        t1 = nth(1, as_)
        f1 = nth(2, as_)
        mt = (al_eq(xa_air_v_op_tag(t1), sym("blk-ref")) and al_equal(xa_air_v_op_arg1(t1), tname))
        mf = (al_eq(xa_air_v_op_tag(f1), sym("blk-ref")) and al_equal(xa_air_v_op_arg1(f1), tname))
        if (al_truthy(mt) and (not al_truthy(mf))):
            return xa_air_v_op_arg2(t1)
        elif (al_truthy(mf) and (not al_truthy(mt))):
            return xa_air_v_op_arg2(f1)
        else:
            return None
    else:
        return None

# Common dominating `ref:` root for parameter index `j` across all predecessors `ps` (using `exit-m`), or nil.
def xa_air_opt_dp_join_param_root(ps, j, tname, blocks, exit_m, root):
    if (ps is None):
        return root
    else:
        pid = head(ps)
        est = exit_m.get(pid)
        ea = (None if (est is None) else xa_air_opt_dp_pred_eargs(pid, tname, blocks))
        arg = (nth(j, ea) if (pairp(ea) and (j < xa_list_len(ea))) else None)
        if (not (pairp(arg) and al_eq(xa_air_v_op_tag(arg), sym("var")))):
            return None
        else:
            r = xa_air_opt_dp_ref_get(xa_air_v_op_arg1(arg), al_at(est, 4))
            if ((root is None) or al_equal(root, r)):
                return xa_air_opt_dp_join_param_root(tail(ps), j, tname, blocks, exit_m, r)
            else:
                return None

# Bind `ref:<param> -> root` in `pm` for `val` parameters of DAG join `blk` whose preds agree on a known `st0` root.
def xa_air_opt_dp_join_refs(params, j, ps, tname, blocks, exit_m, pm, am):
    if (params is None):
        return pm
    else:
        p = head(params)
        ty = str(xa_air_v_param_type(p))
        r = (
            xa_air_opt_dp_join_param_root(ps, j, tname, blocks, exit_m, None)
            if al_equal(ty, "val")
            else None
        )
        ok = (
            al_bool((not (r is None))) and
            (al_bool((("s104:" + r) in pm)) or al_bool((("vl:" + r) in am)))
        )
        return xa_air_opt_dp_join_refs(tail(params), al_wrap((j + 1)), ps, tname, blocks, exit_m, (map_put(pm, ("ref:" + xa_air_v_param_name(p)), r) if al_truthy(ok) else pm), am)

# Bind `ref:<param> -> root(arg)` in `pm` for single-predecessor `val` block parameters.
def xa_air_opt_dp_bind_param_refs(params, ea, pm):
    if ((params is None) or (ea is None)):
        return pm
    else:
        p = head(params)
        a = head(ea)
        return xa_air_opt_dp_bind_param_refs(tail(params), tail(ea), (
            map_put(pm, ("ref:" + xa_air_v_param_name(p)), xa_air_opt_dp_ref_get(xa_air_v_op_arg1(a), pm))
            if (al_equal(str(xa_air_v_param_type(p)), "val") and al_eq(xa_air_v_op_tag(a), sym("var")))
            else pm
        ))

# True when `ins` is a pure, non-trapping, non-pinned, GC-free instruction safe to clone inside a PWF store chain.
# local
def xa_air_pwf_chain_inst_p(ins):
    op = xa_air_pwf_op(ins)
    ds = xa_air_inst_dsts(ins)
    return (
        (
            al_bool((not al_truthy(xa_air_r1_pinned_inst_p(ins)))) and
            (
                al_bool((not (al_equal(op, "l.sdiv") or
                    al_equal(op, "l.srem") or
                    al_equal(op, "l.udiv") or
                    al_equal(op, "l.urem")))) and
                (al_bool((ds is None)) or al_bool((tail(ds) is None)))
            )
        )
        if al_truthy(xa_air_pwf_safe_op_p(op))
        else None
    )

# True when every instruction in `insts[i..n)` satisfies `xa-air-pwf-chain-inst-p`.
# local
def xa_air_pwf_chain_insts_ok_p(insts, i, n):
    if (i >= n):
        return True
    elif al_truthy(xa_air_pwf_chain_inst_p(xa_air_v_inst_at(insts, i))):
        return xa_air_pwf_chain_insts_ok_p(insts, al_wrap((i + 1)), n)
    else:
        return None

# Target `(tid . args)` of unconditional `(jump (blk-ref name args))` with exact arity `nargs`, else nil.
# local
def xa_air_pwf_jump_tgt(blk, blkidx, nargs):
    tm = xa_air_blk_term(blk)
    ta = (None if (tm is None) else xa_air_term_args(tm))
    if ((not (tm is None)) and
        al_equal(str(xa_air_term_op(tm)), "jump") and
        al_num_eq(xa_list_len(ta), 1) and
        al_eq(xa_air_v_op_tag(head(ta)), sym("blk-ref")) and
        al_num_eq(xa_list_len(xa_air_v_op_arg2(head(ta))), nargs)):
        return cons(blkidx.get(xa_air_v_op_arg1(head(ta))), xa_air_v_op_arg2(head(ta)))
    else:
        return None

# Fast-store tail `(j-id . p-extra-or-nil)` of site `s`: accepts 1-block `P -> J(v)` or 2-block `P -> P2 -> J(v)`.
# local
def xa_air_pwf_p_tail(p, v, blocks, blkidx, preds, irr):
    jp1 = xa_air_pwf_jump_tgt(al_vec_ref(blocks, p), blkidx, 1)
    if (pairp(jp1) and numberp(head(jp1)) and al_equal(xa_air_pwf_var(head(tail(jp1))), v)):
        return cons(head(jp1), None)
    else:
        jp0 = xa_air_pwf_jump_tgt(al_vec_ref(blocks, p), blkidx, 0)
        p2 = (head(jp0) if (pairp(jp0) and numberp(head(jp0))) else None)
        ep = (None if ((p2 is None) or (p2 in irr)) else xa_air_pwf_sole_pred(preds, p2))
        b2 = (al_vec_ref(blocks, p2) if (pairp(ep) and al_num_eq(nth(0, ep), p)) else None)
        jp2 = (None if (b2 is None) else xa_air_pwf_jump_tgt(b2, blkidx, 1))
        if (pairp(jp2) and
            numberp(head(jp2)) and
            al_equal(xa_air_pwf_var(head(tail(jp2))), v) and
            (xa_air_blk_params(b2) is None) and
            (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(b2), "handler"))) and
            al_truthy(xa_air_pwf_chain_insts_ok_p(xa_air_blk_insts(b2), 0, xa_air_v_ninsts(xa_air_blk_insts(b2))))):
            return cons(head(jp2), p2)
        else:
            return None

# Join info `(j-id j-param p-extra-or-nil)` of site `s` when `P` (1 or 2 blocks) and `F` join into 2-pred val-param `J`.
# local
def xa_air_pwf_site_join(s, blocks, blkidx, preds, irr):
    p = nth(2, s)
    f = nth(3, s)
    v = nth(4, s)
    pt = xa_air_pwf_p_tail(p, v, blocks, blkidx, preds, irr)
    jf = xa_air_pwf_jump_tgt(al_vec_ref(blocks, f), blkidx, 1)
    if (pairp(pt) and pairp(jf) and numberp(head(jf)) and al_equal(head(pt), head(jf))):
        j = head(pt)
        jb = al_vec_ref(blocks, j)
        ps = xa_air_blk_params(jb)
        es = preds.get(j)
        if (al_num_eq(xa_list_len(ps), 1) and
            al_equal(str(xa_air_v_param_type(head(ps))), "val") and
            al_num_eq(xa_list_len(es), 2) and
            (not (j in irr)) and
            (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(jb), "handler")))):
            return [j, xa_air_v_param_name(head(ps)), tail(pt)]
        else:
            return None
    else:
        return None

# Next site `(s2 j-in j-out p2-extra-or-nil)` linked after `s` through `J` (and optional `J -> H2`), else nil.
# local
def xa_air_pwf_chain_next(s, blocks, blkidx, preds, irr, uses, hsite):
    jn = xa_air_pwf_site_join(s, blocks, blkidx, preds, irr)
    if (jn is None):
        return None
    else:
        j = nth(0, jn)
        vj = nth(1, jn)
        jb = al_vec_ref(blocks, j)
        ji = xa_air_blk_insts(jb)
        jni = xa_air_v_ninsts(ji)
        s2a = hsite.get(j)
        h2 = (j if (not (s2a is None)) else ((
            lambda jt:
                (
                    lambda t0:
                        (
                            lambda ep:
                                (
                                    t0
                                    if (numberp(t0) and
                                        (not (hsite.get(t0) is None)) and
                                        pairp(ep) and
                                        al_num_eq(nth(0, ep), j) and
                                        (xa_air_blk_params(al_vec_ref(blocks, t0)) is None) and
                                        (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, t0)), "handler"))))
                                    else None
                                )
                        )((xa_air_pwf_sole_pred(preds, t0) if (numberp(t0) and (not (t0 in irr))) else None))
                )((head(jt) if pairp(jt) else None))
        )(xa_air_pwf_jump_tgt(jb, blkidx, 0)) if al_truthy(xa_air_pwf_chain_insts_ok_p(ji, 0, jni)) else None))
        s2 = (None if (h2 is None) else hsite.get(h2))
        if ((s2 is None) or
            al_num_eq(h2, nth(0, s)) or
            (not al_equal(nth(4, s2), vj)) or
            (not al_eq(nth(5, s2), nth(5, s))) or
            (nth(2, s2) in irr) or
            al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, nth(2, s2))), "handler"))):
            return None
        else:
            jn2 = xa_air_pwf_site_join(s2, blocks, blkidx, preds, irr)
            hb2 = al_vec_ref(blocks, h2)
            hi2 = xa_air_blk_insts(hb2)
            hn2 = xa_air_v_ninsts(hi2)
            k2 = xa_air_pwf_sb_tail(hi2, xa_air_pwf_var(head(xa_air_term_args(xa_air_blk_term(hb2)))), uses)
            pi2 = xa_air_blk_insts(al_vec_ref(blocks, nth(2, s2)))
            if ((not (jn2 is None)) and
                (not al_num_eq(nth(0, jn2), j)) and
                al_truthy(xa_air_pwf_chain_insts_ok_p(hi2, 0, al_wrap((hn2 - k2)))) and
                al_truthy(xa_air_pwf_chain_insts_ok_p(pi2, 0, xa_air_v_ninsts(pi2)))):
                return [s2, j, nth(0, jn2), nth(2, jn2)]
            else:
                return None

# Map `h -> site` for all sites.
# local
def xa_air_pwf_hsite_map(sites, m):
    if (sites is None):
        return m
    else:
        return xa_air_pwf_hsite_map(tail(sites), map_put(m, nth(0, head(sites)), head(sites)))

# Build edge maps `(next-m . prev-m)` over `sites` keyed by site `h`.
# local
def xa_air_pwf_chain_edges(sites, blocks, blkidx, preds, irr, uses, hsite, nm, pm):
    if (sites is None):
        return cons(nm, pm)
    else:
        s = head(sites)
        nx = xa_air_pwf_chain_next(s, blocks, blkidx, preds, irr, uses, hsite)
        if (nx is None):
            return xa_air_pwf_chain_edges(tail(sites), blocks, blkidx, preds, irr, uses, hsite, nm, pm)
        else:
            return xa_air_pwf_chain_edges(tail(sites), blocks, blkidx, preds, irr, uses, hsite, map_put(nm, nth(0, s), nx), map_put(pm, nth(0, head(nx)), True))

# Follow chain links from `s` into `((s j-in j-out p2-extra) ...)`, returning list in order.
# local
def xa_air_pwf_chain_walk(s, nm, seen, acc):
    nx = nm.get(nth(0, s))
    if ((nx is None) or (nth(0, head(nx)) in seen)):
        return reverse(acc)
    else:
        return xa_air_pwf_chain_walk(head(nx), nm, map_put(seen, nth(0, head(nx)), True), cons(nx, acc))

# Block IDs belonging to tail steps `steps` (`((s_i j_prev j_out p_extra) ...)`), deduplicated for local-use counting.
# local
def xa_air_pwf_chain_blks(steps, acc):
    if (steps is None):
        return acc
    else:
        st = head(steps)
        s = nth(0, st)
        jp = nth(1, st)
        px = nth(3, st)
        h = nth(0, s)
        acc0 = (acc if (px is None) else cons(px, acc))
        acc1 = cons(h, cons(nth(1, s), cons(nth(2, s), cons(nth(3, s), acc0))))
        acc2 = (acc1 if al_num_eq(jp, h) else cons(jp, acc1))
        return xa_air_pwf_chain_blks(tail(steps), xa_rev_prepend(nth(6, s), acc2))

# True when every dst defined in `insts[i..n)` has all function uses inside `lu`.
# local
def xa_air_pwf_chain_noesc_insts(insts, i, n, uses, lu):
    if (i >= n):
        return True
    else:
        d = xa_air_pwf_dst(xa_air_v_inst_at(insts, i))
        if ((not (d is None)) and (not al_equal(uses.get(d), lu.get(d)))):
            return None
        else:
            return xa_air_pwf_chain_noesc_insts(insts, al_wrap((i + 1)), n, uses, lu)

# True when no SSA value defined in cloned `J_prev`/`H_i`/`P_i`/`P_extra` of `steps` escapes outside `lu`.
# local
def xa_air_pwf_chain_noesc_p(steps, blocks, uses, lu):
    if (steps is None):
        return True
    else:
        st = head(steps)
        s = nth(0, st)
        jp = nth(1, st)
        px = nth(3, st)
        h = nth(0, s)
        ji = (None if al_num_eq(jp, h) else xa_air_blk_insts(al_vec_ref(blocks, jp)))
        hb = al_vec_ref(blocks, h)
        hi = xa_air_blk_insts(hb)
        hn = xa_air_v_ninsts(hi)
        k = xa_air_pwf_sb_tail(hi, xa_air_pwf_var(head(xa_air_term_args(xa_air_blk_term(hb)))), uses)
        pi = xa_air_blk_insts(al_vec_ref(blocks, nth(2, s)))
        pxi = (None if (px is None) else xa_air_blk_insts(al_vec_ref(blocks, px)))
        if (al_equal(uses.get(nth(4, s)), lu.get(nth(4, s))) and
            ((ji is None) or al_truthy(xa_air_pwf_chain_noesc_insts(ji, 0, xa_air_v_ninsts(ji), uses, lu))) and
            al_truthy(xa_air_pwf_chain_noesc_insts(hi, 0, al_wrap((hn - k)), uses, lu)) and
            al_truthy(xa_air_pwf_chain_noesc_insts(pi, 0, xa_air_v_ninsts(pi), uses, lu)) and
            ((pxi is None) or
                al_truthy(xa_air_pwf_chain_noesc_insts(pxi, 0, xa_air_v_ninsts(pxi), uses, lu)))):
            return xa_air_pwf_chain_noesc_p(tail(steps), blocks, uses, lu)
        else:
            return None

# Clone `insts[i..n)` with fresh `pfc_*` destinations, operand map `sub`, and rewritten `len-of` facts, returning `(rev-acc sub fl)`.
# local
def xa_air_pwf_clone_insts(insts, i, n, sub, fl, acc):
    if (i >= n):
        return [acc, sub, fl]
    else:
        ins = xa_air_v_inst_at(insts, i)
        ds = xa_air_inst_dsts(ins)
        nargs = xa_air_opt_subst_ops(xa_air_inst_args(ins), sub, None)
        fs = xa_air_inst_facts(ins)
        nfs = (
            xa_air_opt_subst_facts(fs, sub, None)
            if (pairp(fs) and al_truthy(xa_air_opt_subst_facts_need_p(fs, sub)))
            else fs
        )
        if (ds is None):
            return xa_air_pwf_clone_insts(insts, al_wrap((i + 1)), n, sub, fl, cons(
                xa_air_mk_inst(None, xa_air_inst_op(ins), nargs, nfs, xa_air_inst_src(ins), xa_air_inst_attrs(ins)),
                acc
            ))
        else:
            d0 = head(ds)
            old = xa_air_v_dst_name(d0)
            fr = xa_air_pwf_fresh("pfc_", fl)
            nw = head(fr)
            ni = xa_air_mk_inst(
                [[nw, xa_air_v_dst_type(d0)]],
                xa_air_inst_op(ins),
                nargs,
                nfs,
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            )
            return xa_air_pwf_clone_insts(insts, al_wrap((i + 1)), n, map_put(sub, old, [sym("var"), nw]), tail(fr), cons(ni, acc))

# Append cloned `J_prev`/`H_i`/`P_i`/`P_extra` instructions of `steps` onto `acc` (reversed), mapping `v_i -> v0`.
# local
def xa_air_pwf_fuse_steps(steps, blocks, uses, v0, sub, fl, acc, last_j):
    if (steps is None):
        return [acc, fl, last_j]
    else:
        st = head(steps)
        s = nth(0, st)
        jp = nth(1, st)
        px = nth(3, st)
        h = nth(0, s)
        sub0 = map_put(sub, nth(4, s), [sym("var"), v0])
        r0 = (
            [acc, sub0, fl]
            if al_num_eq(jp, h)
            else (
                lambda ji:
                    xa_air_pwf_clone_insts(ji, 0, xa_air_v_ninsts(ji), sub0, fl, acc)
            )(xa_air_blk_insts(al_vec_ref(blocks, jp)))
        )
        hb = al_vec_ref(blocks, h)
        hi = xa_air_blk_insts(hb)
        hn = xa_air_v_ninsts(hi)
        k = xa_air_pwf_sb_tail(hi, xa_air_pwf_var(head(xa_air_term_args(xa_air_blk_term(hb)))), uses)
        r1 = xa_air_pwf_clone_insts(hi, 0, al_wrap((hn - k)), nth(1, r0), nth(2, r0), nth(0, r0))
        pi = xa_air_blk_insts(al_vec_ref(blocks, nth(2, s)))
        r2 = xa_air_pwf_clone_insts(pi, 0, xa_air_v_ninsts(pi), nth(1, r1), nth(2, r1), nth(0, r1))
        r3 = (
            r2
            if (px is None)
            else (
                lambda pxi:
                    xa_air_pwf_clone_insts(pxi, 0, xa_air_v_ninsts(pxi), nth(1, r2), nth(2, r2), nth(0, r2))
            )(xa_air_blk_insts(al_vec_ref(blocks, px)))
        )
        return xa_air_pwf_fuse_steps(tail(steps), blocks, uses, v0, nth(1, r3), nth(2, r3), nth(0, r3), nth(2, st))

# Fuse straight-line chains (`>= 3` sites) in `sites` into single check-free fast-path blocks (`(hmap . fl)`).
# local
def xa_air_pwf_fuse_loop(sites, blocks, blkidx, preds, irr, uses, nm, pm, hmap, fl):
    if (sites is None):
        return cons(hmap, fl)
    else:
        s = head(sites)
        h = nth(0, s)
        if ((h in pm) or (not (h in nm))):
            return xa_air_pwf_fuse_loop(tail(sites), blocks, blkidx, preds, irr, uses, nm, pm, hmap, fl)
        else:
            steps = xa_air_pwf_chain_walk(s, nm, map_put({}, h, True), None)
            if (xa_list_len(steps) < 2):
                return xa_air_pwf_fuse_loop(tail(sites), blocks, blkidx, preds, irr, uses, nm, pm, hmap, fl)
            else:
                cbs = xa_air_pwf_chain_blks(steps, None)
                lu = xa_air_pwf_local_uses(blocks, cbs, {})
                jn1 = xa_air_pwf_site_join(s, blocks, blkidx, preds, irr)
                if ((jn1 is None) or (not al_truthy(xa_air_pwf_chain_noesc_p(steps, blocks, uses, lu)))):
                    return xa_air_pwf_fuse_loop(tail(sites), blocks, blkidx, preds, irr, uses, nm, pm, hmap, fl)
                else:
                    p1 = (nth(2, s) if (nth(2, jn1) is None) else nth(2, jn1))
                    pb1 = al_vec_ref(blocks, p1)
                    pi1 = xa_air_blk_insts(pb1)
                    v0 = nth(4, s)
                    init_acc = xa_air_opt_licm_vec_to_list(pi1, al_wrap((xa_air_v_ninsts(pi1) - 1)), None)
                    fr = xa_air_pwf_fuse_steps(steps, blocks, uses, v0, {}, fl, reverse(init_acc), -1)
                    jk = nth(2, fr)
                    nterm = xa_air_mk_term(
                        "jump",
                        [[sym("blk-ref"), xa_air_blk_name(al_vec_ref(blocks, jk)), [[sym("var"), v0]]]],
                        xa_air_term_src(xa_air_blk_term(pb1)),
                        None
                    )
                    np1 = xa_air_mk_blk(
                        p1,
                        xa_air_blk_name(pb1),
                        xa_air_blk_params(pb1),
                        xa_air_list_to_vec(reverse(nth(0, fr))),
                        nterm,
                        xa_air_blk_attrs(pb1)
                    )
                    hm1 = map_put(xa_air_pwf_cold_ids(cbs, blocks, hmap), p1, np1)
                    return xa_air_pwf_fuse_loop(tail(sites), blocks, blkidx, preds, irr, uses, nm, pm, hm1, nth(1, fr))

# Fuse straight-line chains of `>= 3` inline FBIP updates on one container into a single check-free fast block
# (slow path falls through the untouched original chain, marked `"pwf-cold"`). Returns `fn` unchanged if none match.
def xa_air_pwf_fuse_chains(fn, blocks, nb, blkidx, preds, irr, uses, sites):
    hsite = xa_air_pwf_hsite_map(sites, {})
    ep = xa_air_pwf_chain_edges(sites, blocks, blkidx, preds, irr, uses, hsite, {}, {})
    if al_num_eq(al_len(head(ep)), 0):
        return fn
    else:
        fr = xa_air_pwf_fuse_loop(sites, blocks, blkidx, preds, irr, uses, head(ep), tail(ep), {}, [0, None, xa_air_fn_valtbl(fn), blkidx, {}])
        if al_num_eq(al_len(head(fr)), 0):
            return fn
        else:
            return xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn, xa_air_pwf_assemble(blocks, 0, nb, head(fr), None, None)))

# Loop BCE fixtures: a tagged-IV vector loop (versioned), a loop-varying vector (kept), a long exit continuation
# reading header values (exit repair), and a shared exit path (cloned with the header's dominator subtree).
def xa_air_opt_loop_st_bce_src():
    return ("  (func lp_bce ((v val ((kind i64-vec))) (i val (fix)) (n val (fix)) (acc val (fix))) -> (val)\n" + "    (attrs (effects read trap div noreturn) loop-opt)\n" + "    (block entry ((v val ((kind i64-vec))) (i val (fix)) (n val (fix)) (acc val (fix))) (jump (hdr i acc)))\n" + "    (block hdr ((bi val (fix)) (ba val (fix))) (attrs loop-header) (= (x i64) (l.val.bits bi))\n" + "      (= (lim i64) (l.val.bits n)) (= (c b1) (l.lt x lim)) (br c body done)) (block body ()\n" + "      (= (x8 i64) (l.add x (i 8))) (= (nx val) (l.fix.word x8) (attr tag0 t)) (= (ix i64) (l.sar x (i 3)))\n" + "      (= (ln i64) (l.load (type i64) v (i 3))) (= (ok b1) (l.ult ix ln)) (br ok rd oob)) (block rd ()\n" + "      (= (w i64) (l.loadx (type i64) v ix (i 8) (i 11))) (= (ws i64) (l.shl w (i 3)))\n" + "      (= (ab i64) (l.val.bits ba)) (= (s i64) (l.add ab ws)) (= (na val) (l.fix.word s) (attr tag0 t))\n" + "      (jump (hdr nx na))) (block oob () (attrs cold) (trap (sym bounds))) (block done () (ret ba)))\n" + "  (func lp_var ((v val ((kind i64-vec))) (w val ((kind i64-vec))) (n i64)) -> (i64)\n" + "    (attrs (effects read trap div noreturn) loop-opt)\n" + "    (block entry ((v val ((kind i64-vec))) (w val ((kind i64-vec))) (n i64)) (jump (hdr (i 0) (i 0) v)))\n" + "    (block hdr ((i i64) (acc i64) (cv val ((kind i64-vec)))) (attrs loop-header) (= (c b1) (l.lt i n))\n" + "      (br c body done)) (block body () (= (ln i64) (l.load (type i64) cv (i 3))) (= (ok b1) (l.ult i ln))\n" + "      (br ok rd oob)) (block rd () (= (e i64) (l.loadx (type i64) cv i (i 8) (i 11)))\n" + "      (= (a2 i64) (l.add acc e)) (= (i2 i64) (l.add i (i 1))) (jump (hdr i2 a2 w))) (block oob () (attrs cold)\n" + "      (trap (sym bounds))) (block done () (ret acc)))\n" + "  (func lp_exit ((v val ((kind i64-vec))) (n i64)) -> (i64) (attrs (effects read trap div noreturn) loop-opt)\n" + "    (block entry ((v val ((kind i64-vec))) (n i64)) (jump (hdr (i 0) (i 0))))\n" + "    (block hdr ((i i64) (acc i64)) (attrs loop-header) (= (c b1) (l.lt i n)) (br c body done)) (block body ()\n" + "      (= (ln i64) (l.load (type i64) v (i 3))) (= (ok b1) (l.ult i ln)) (br ok rd oob)) (block rd ()\n" + "      (= (e i64) (l.loadx (type i64) v i (i 8) (i 11))) (= (a2 i64) (l.add acc e))\n" + "      (= (i2 i64) (l.add i (i 1))) (jump (hdr i2 a2))) (block oob () (attrs cold) (trap (sym bounds)))\n" + "    (block done () (= (r i64) (l.add acc i)) (jump (lc0 r)))\n" + xa_air_opt_loop_st_chain(0, 44, "") + "    (block fin ((r2 i64)) (ret r2))) (func lp_pass ((v val ((kind i64-vec))) (n i64)) -> (i64)\n" + "    (attrs (effects read trap div noreturn) loop-opt) (block entry ((v val ((kind i64-vec))) (n i64))\n" + "      (jump (hdr (i 0) (i 0)))) (block hdr ((i i64) (acc i64)) (attrs loop-header) (= (c b1) (l.lt i n))\n" + "      (br c body done)) (block body () (= (ln i64) (l.load (type i64) v (i 3))) (= (ok b1) (l.ult i ln))\n" + "      (br ok rd oob)) (block rd () (= (e i64) (l.loadx (type i64) v i (i 8) (i 11))) (= (z b1) (l.eq e (i 0)))\n" + "      (br z pass cont)) (block pass () (jump done)) (block cont () (= (a2 i64) (l.add acc e))\n" + "      (= (i2 i64) (l.add i (i 1))) (jump (hdr i2 a2))) (block oob () (attrs cold) (trap (sym bounds)))\n" + "    (block done ()\n" + "      (ret acc)))\n")

# A chain of `n` pass-through blocks `lc<k>` forwarding one `i64` to `fin`, so the exit continuation of `lp_exit` is
# too large to clone and the exit-parameter repair runs instead.
def xa_air_opt_loop_st_chain(k: int, n: int, acc):
    if (k >= n):
        return acc
    else:
        nxt = ("fin" if al_num_eq(al_wrap((k + 1)), n) else ("lc" + number_to_string(al_wrap((k + 1)))))
        return xa_air_opt_loop_st_chain(al_wrap((k + 1)), n, (acc + ("    (block lc" + (number_to_string(k) + (" ((x" + (number_to_string(k) + (" i64))\n      (jump (" + (nxt + (" x" + (number_to_string(k) + ")))\n"))))))))))

# Strength-reduction and unrolling fixtures: `i * 24` beside a store (reduced, not unrolled), the variant `i * i`
# beside a store (kept), a tiny pure loop (unrolled 4x), and a zero-step loop (untouched).
def xa_air_opt_loop_st_sr_src():
    return ("  (func lp_lsr ((p ptr) (n i64)) -> (i64) (attrs (effects read write trap div noreturn) loop-opt)\n" + "    (block entry ((p ptr) (n i64)) (jump (hdr (i 0) (i 0))))\n" + "    (block hdr ((i i64) (acc i64)) (attrs loop-header) (= (c b1) (l.lt i n)) (br c body done)) (block body ()\n" + "      (= (tm i64) (l.mul i (i 24))) (= (a2 i64) (l.add acc tm)) (l.store (type i64) p (i 0) a2)\n" + "      (= (i2 i64) (l.add i (i 1))) (jump (hdr i2 a2))) (block done () (ret acc)))\n" + "  (func lp_sqr ((p ptr) (n i64)) -> (i64) (attrs (effects read write trap div noreturn) loop-opt)\n" + "    (block entry ((p ptr) (n i64)) (jump (hdr (i 0) (i 0))))\n" + "    (block hdr ((i i64) (acc i64)) (attrs loop-header) (= (c b1) (l.lt i n)) (br c body done)) (block body ()\n" + "      (= (tm i64) (l.mul i i)) (= (a2 i64) (l.add acc tm)) (l.store (type i64) p (i 0) a2)\n" + "      (= (i2 i64) (l.add i (i 1))) (jump (hdr i2 a2))) (block done () (ret acc)))\n" + "  (func lp_unroll ((n i64)) -> (i64) (attrs (effects div) loop-opt) (block entry ((n i64))\n" + "      (jump (hdr (i 0) (i 0)))) (block hdr ((i i64) (acc i64)) (attrs loop-header) (= (c b1) (l.lt i n))\n" + "      (br c body done)) (block body () (= (sq i64) (l.mul i i)) (= (a2 i64) (l.add acc sq))\n" + "      (= (i2 i64) (l.add i (i 1))) (jump (hdr i2 a2))) (block done () (ret acc)))\n" + "  (func lp_step0 ((n i64)) -> (i64) (attrs (effects div) loop-opt) (block entry ((n i64))\n" + "      (jump (hdr (i 0) (i 0)))) (block hdr ((i i64) (acc i64)) (attrs loop-header) (= (c b1) (l.lt i n))\n" + "      (br c body done)) (block body () (= (sq i64) (l.mul i i)) (= (a2 i64) (l.add acc sq))\n" + "      (= (i2 i64) (l.add i (i 0))) (jump (hdr i2 a2))) (block done ()\n" + "      (ret acc)))\n")

# Writable-versioning fixtures (inverted `l.ge` guards): an f64 fill through an inline setter site on a
# loop-carried vector (versioned, its sandbox, ownership and bounds checks forced in the fast clone), the same fill
# with an allocation in the body (bounds versioned, ownership checks kept), the fill over constant bounds 0..100 with
# a loop-invariant `l.fadd` (the short-trip test folds, so LICM hoists the invariant into the dispatch's second block,
# which ACR revocation must keep), and an i64 IV read loop with `j + 2` and `m - i` indices (both checks versioned).
def xa_air_opt_loop_st_wf_src():
    return (xa_air_opt_loop_st_fill("lp_wf", "(v val ((kind f64-vec))) (i val (fix)) (n val (fix))", "(jump (hdr v i))", "(= (lim i64) (l.val.bits n))", "lim", "(= (fv f64) (l.cvt.f64.i64 ix))", "") + xa_air_opt_loop_st_fill("lp_wfa", "(v val ((kind f64-vec))) (i val (fix)) (n val (fix))", "(jump (hdr v i))", "(= (lim i64) (l.val.bits n))", "lim", "(= (fv f64) (l.cvt.f64.i64 ix))", "(= (junk ptr) (l.alloc (i 16) (i 4312))) (l.store (type f64) junk (i 8) fv) (= (jv val) (l.tag junk (i 5)))") + xa_air_opt_loop_st_fill("lp_const", "(v val ((kind f64-vec))) (scale f64)", "(= (z val) (l.fix.word (i 0)) (attr tag0 t)) (jump (hdr v z))", "", "(i 100)", "(= (fv0 f64) (l.cvt.f64.i64 ix)) (= (fv1 f64) (l.fadd scale (f 1.25))) (= (fv f64) (l.fmul fv0 fv1))", "") + xa_air_opt_loop_st_scaled_src() + xa_air_opt_loop_st_r4_src() + "  (func lp_off ((v val ((kind i64-vec))) (m i64) (n i64)) -> (i64)\n" + "    (attrs (effects read trap div noreturn) loop-opt) (block entry ((v val ((kind i64-vec))) (m i64) (n i64))\n" + "      (jump (hdr (i 0) (i 0)))) (block hdr ((i i64) (acc i64)) (attrs loop-header) (= (c b1) (l.ge i n))\n" + "      (br c done body)) (block body () (= (j i64) (l.add i (i 2))) (= (ln i64) (l.load (type i64) v (i 3)))\n" + "      (= (ok b1) (l.ult j ln)) (br ok rd oob)) (block rd () (= (e i64) (l.loadx (type i64) v j (i 8) (i 11)))\n" + "      (= (k i64) (l.sub m i)) (= (ok2 b1) (l.ult k ln)) (br ok2 rd2 oob)) (block rd2 ()\n" + "      (= (e2 i64) (l.loadx (type i64) v k (i 8) (i 11))) (= (a2 i64) (l.add acc e)) (= (a3 i64) (l.add a2 e2))\n" + "      (= (i2 i64) (l.add i (i 1))) (jump (hdr i2 a3))) (block oob () (attrs cold) (trap (sym bounds)))\n" + "    (block done () (ret acc))) (func lp_big ((p ptr) (n i64)) -> (i64)\n" + "    (attrs (effects read write trap div noreturn) loop-opt) (block entry ((p ptr) (n i64))\n" + "      (jump (hdr (i 0) (i 0)))) (block hdr ((i i64) (acc i64)) (attrs loop-header) (= (c b1) (l.lt i n))\n" + "      (br c body done)) (block body () (= (tm i64) (l.mul i (i -8116567392432202711)))\n" + "      (= (a2 i64) (l.add acc tm)) (l.store (type i64) p (i 0) a2) (= (i2 i64) (l.add i (i 1)))\n" + "      (jump (hdr i2 a2))) (block done ()\n" + "      (ret acc)))\n")

# f64 fill fixture `name` (xa-air-opt-loop-st-wf-src) through an inline setter site: parameters `ps`, entry text
# `ent`, header limit operand `lim` defined by `ld`, value text `fv` defining `fv`, and extra in-place block text `st`.
def xa_air_opt_loop_st_fill(name, ps, ent, ld, lim, fv, st):
    return ("  (func " + name + " (" + ps + ") -> (val)\n" + "    (attrs (effects read write alloc move hp trap div) loop-opt)\n" + "    (block entry (" + ps + ")\n      " + ent + ")\n" + "    (block hdr ((out val ((kind f64-vec))) (bi val (fix))) (attrs loop-header)\n" + "      (= (x i64) (l.val.bits bi)) " + ld + "\n" + "      (= (c b1) (l.ge x " + lim + "))\n" + "      (br c done body))\n" + "    (block body ()\n" + "      (= (ix i64) (l.sar x (i 3))) " + fv + "\n" + "      (= (sb i64) (l.tc.load (type i64) (sym sandbox)))\n" + "      (= (sok b1) (l.ne sb (i 2)))\n" + "      (br sok probe slow))\n" + "    (block probe ()\n" + "      (= (vw i64) (l.val.bits out))\n" + "      (= (ob i64) (l.sub vw (i 5)))\n" + "      (= (own i64) (call.rt (sym rt_w1d_vec_writable) ob))\n" + "      (= (wok b1) (l.ne own (i 0)))\n" + "      (br wok bnd slow))\n" + "    (block bnd ()\n" + "      (= (ln i64) (l.load (type i64) out (i 3)))\n" + "      (= (inb b1) (l.ult ix ln))\n" + "      (br inb st slow))\n" + "    (block st ()\n      " + st + "\n" + "      (l.storex (type f64) out ix (i 8) (i 11) fv)\n" + "      (jump (join out)))\n" + "    (block slow () (attrs cold)\n" + "      (= (bx ptr) (l.alloc (i 16) (i 4312)))\n" + "      (l.store (type f64) bx (i 8) fv)\n" + "      (= (bv val) (l.tag bx (i 5)))\n" + "      (= (r val) (call.rt (sym rt_fbip_f64_vec_set) out bi bv))\n" + "      (jump (join r)))\n" + "    (block join ((o2 val))\n" + "      (= (x8 i64) (l.add x (i 8)))\n" + "      (= (nx val) (l.fix.word x8) (attr tag0 t))\n" + "      (jump (hdr o2 nx)))\n" + "    (block done ()\n" + "      (ret out)))\n")

# A read checked on its raw tagged index against the length shifted left by 3, as packed reads lower: still versioned.
def xa_air_opt_loop_st_scaled_src():
    return ("  (func lp_scaled ((v val ((kind f64-vec))) (n val (fix))) -> (f64)\n" + "    (attrs (effects read trap div noreturn) loop-opt) (block entry ((v val ((kind f64-vec))) (n val (fix)))\n" + "      (= (z val) (l.fix.word (i 0)) (attr tag0 t)) (jump (hdr z (f 0.0))))\n" + "    (block hdr ((bi val (fix)) (acc f64)) (attrs loop-header) (= (x i64) (l.val.bits bi))\n" + "      (= (lim i64) (l.val.bits n)) (= (c b1) (l.ge x lim)) (br c done body)) (block body ()\n" + "      (= (ln i64) (l.load (type i64) v (i 3))) (= (ln8 i64) (l.shl ln (i 3))) (= (ok b1) (l.ult x ln8))\n" + "      (br ok rd oob)) (block rd () (= (e f64) (l.loadx (type f64) v x (i 1) (i 11)))\n" + "      (= (a2 f64) (l.fadd acc e)) (= (x8 i64) (l.add x (i 8))) (= (nx val) (l.fix.word x8) (attr tag0 t))\n" + "      (jump (hdr nx a2))) (block oob () (attrs cold) (trap (sym bounds))) (block done ()\n" + "      (ret acc)))\n")

# Guard-form fixtures: a two-latch radix-4-style loop (separated inner loop, IV guard below an invariant spine exit,
# nested invariant offsets `b + j + q`, invariant stride `3 * j * s`), an `l.eq` guard with an invariant index, and an
# inclusive offset guard `i + 2 <= n` over two coalesced reads: all versioned.
def xa_air_opt_loop_st_r4_src():
    return ("  (func lp_r4 ((v val ((kind i64-vec))) (w val ((kind i64-vec))) (n i64) (q i64) (s i64)) -> (i64)\n" + "    (attrs (effects read trap div noreturn) loop-opt)\n" + "    (block entry ((v val ((kind i64-vec))) (w val ((kind i64-vec))) (n i64) (q i64) (s i64))\n" + "      (jump (hdr (i 0) (i 0) (i 0))))\n" + "    (block hdr ((b i64) (j i64) (acc i64)) (attrs loop-header) (= (c0 b1) (l.ge b n)) (br c0 done sp))\n" + "    (block sp () (= (c1 b1) (l.lt j q)) (br c1 body nxt))\n" + "    (block body () (= (i0 i64) (l.add b j)) (= (i1 i64) (l.add i0 q)) (= (i2 i64) (l.add i1 q))\n" + "      (= (ln i64) (l.load (type i64) v (i 3))) (= (ok0 b1) (l.ult i0 ln)) (br ok0 r0 oob))\n" + "    (block r0 () (= (e0 i64) (l.loadx (type i64) v i0 (i 8) (i 11))) (= (ok1 b1) (l.ult i1 ln)) (br ok1 r1 oob))\n" + "    (block r1 () (= (e1 i64) (l.loadx (type i64) v i1 (i 8) (i 11))) (= (ok2 b1) (l.ult i2 ln)) (br ok2 r2 oob))\n" + "    (block r2 () (= (e2 i64) (l.loadx (type i64) v i2 (i 8) (i 11))) (= (k i64) (l.mul j s))\n" + "      (= (k3 i64) (l.mul k (i 3))) (= (lw i64) (l.load (type i64) w (i 3))) (= (ok3 b1) (l.ult k3 lw)) (br ok3 r3 oob))\n" + "    (block r3 () (= (e3 i64) (l.loadx (type i64) w k3 (i 8) (i 11))) (= (a1 i64) (l.add acc e0))\n" + "      (= (a2 i64) (l.add a1 e1)) (= (a3 i64) (l.add a2 e2)) (= (a4 i64) (l.add a3 e3)) (= (j2 i64) (l.add j (i 1)))\n" + "      (jump (hdr b j2 a4)))\n" + "    (block nxt () (= (b2 i64) (l.add b q)) (jump (hdr b2 (i 0) acc)))\n" + "    (block oob () (attrs cold) (trap (sym bounds)))\n" + "    (block done () (ret acc)))\n" + xa_air_opt_loop_st_g2("lp_eq", "(= (c b1) (l.eq i n)) (br c done body)", "m", "(= (i2 i64) (l.add i (i 1)))", "(i 0)") + xa_air_opt_loop_st_g2("lp_inc", "(= (i2 i64) (l.add i (i 2))) (= (c b1) (l.le i2 n)) (br c body done)", "i", "", "(i 0)") + xa_air_opt_loop_st_g2("lp_lmax", "(= (c b1) (l.le i (i 1152921504606846975))) (br c body done)", "i", "(= (i2 i64) (l.add i (i 1)))", "m") + xa_air_opt_loop_st_g2("lp_lmin", "(= (i2 i64) (l.add i (i 1))) (= (c b1) (l.le i2 (i -1152921504606846976))) (br c body done)", "i", "", "m") + "  (func lp_tagent ((a val) (v val ((kind i64-vec))) (base i64) (n i64)) -> (i64)\n" + "    (attrs (effects read write alloc move hp trap div noreturn) loop-opt)\n" + "    (block entry ((a val) (v val ((kind i64-vec))) (base i64) (n i64)) (attrs loop-header)\n" + "      (= (ab i64) (l.val.bits a)) (= (at i64) (l.and ab (i 7))) (= (isfix b1) (l.eq at (i 0)))\n" + "      (br isfix (entry a v base n) (hdr (i 0) (i 0))))\n" + "    (block hdr ((i i64) (acc i64)) (attrs loop-header) (= (c b1) (l.lt i n)) (br c body done))\n" + "    (block body () (= (bits i64) (l.val.bits a)) (= (off i64) (l.sub bits base)) (= (idx i64) (l.add i off))\n" + "      (= (ln i64) (l.load (type i64) v (i 3))) (= (ok b1) (l.ult idx ln)) (br ok rd oob))\n" + "    (block rd () (= (e i64) (l.loadx (type i64) v idx (i 8) (i 11))) (= (junk ptr) (l.alloc (i 16) (i 4312)))\n" + "      (l.store (type i64) junk (i 8) e) (= (jv val) (l.tag junk (i 5)))\n" + "      (= (a2 i64) (l.add acc e)) (= (i2 i64) (l.add i (i 1))) (jump (hdr i2 a2)))\n" + "    (block oob () (attrs cold) (trap (sym bounds)))\n" + "    (block done () (ret acc)))\n")

# i64 read loop `name` of xa-air-opt-loop-st-r4-src from IV value `i0`: header text `hd`, reads at `ia` and `ia + 1`,
# and the latch passing `i2` (defined by `nx` unless the header defines it).
def xa_air_opt_loop_st_g2(name, hd, ia, nx, i0):
    return ("  (func " + name + " ((v val ((kind i64-vec))) (m i64) (n i64)) -> (i64)\n" + "    (attrs (effects read trap div noreturn) loop-opt)\n" + "    (block entry ((v val ((kind i64-vec))) (m i64) (n i64)) (jump (hdr " + i0 + " (i 0))))\n" + "    (block hdr ((i i64) (acc i64)) (attrs loop-header) " + hd + ")\n" + "    (block body () (= (ln i64) (l.load (type i64) v (i 3))) (= (ok b1) (l.ult " + ia + " ln)) (br ok rd oob))\n" + "    (block rd () (= (e i64) (l.loadx (type i64) v " + ia + " (i 8) (i 11))) (= (j i64) (l.add " + ia + " (i 1)))\n" + "      (= (ok2 b1) (l.ult j ln)) (br ok2 rd2 oob))\n" + "    (block rd2 () (= (e2 i64) (l.loadx (type i64) v j (i 8) (i 11))) (= (a2 i64) (l.add acc e))\n" + "      (= (a3 i64) (l.add a2 e2)) " + nx + " (jump (hdr i2 a3)))\n" + "    (block oob () (attrs cold) (trap (sym bounds)))\n" + "    (block done () (ret acc)))\n")

# Number of instructions with opcode `op` in insts[i..n).
def xa_air_opt_loop_st_nop_insts(insts, i: int, n: int, op, acc: int):
    if (i >= n):
        return acc
    elif al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(al_vec_ref(insts, i))), op):
        return xa_air_opt_loop_st_nop_insts(insts, al_wrap((i + 1)), n, op, al_wrap((acc + 1)))
    else:
        return xa_air_opt_loop_st_nop_insts(insts, al_wrap((i + 1)), n, op, acc)

# Number of instructions with opcode `op` (a string) or blocks with attribute `op` (a symbol) in blocks b..nb-1.
def xa_air_opt_loop_st_count(blocks, b: int, nb: int, op, acc: int):
    if (b >= nb):
        return acc
    else:
        return xa_air_opt_loop_st_count(blocks, al_wrap((b + 1)), nb, op, xa_air_opt_loop_st_blk_count(al_vec_ref(blocks, b), op, acc))

# Adds one block's share of xa-air-opt-loop-st-count to a count.
def xa_air_opt_loop_st_blk_count(blk, op, acc: int):
    if stringp(op):
        return xa_air_opt_loop_st_nop_insts(xa_air_blk_insts(blk), 0, al_len(xa_air_blk_insts(blk)), op, acc)
    elif al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), str(op))):
        return al_wrap((acc + 1))
    else:
        return acc

# Count of `op` (see xa-air-opt-loop-st-count) in function `fname` of module `m`, or -1 when it is missing.
def xa_air_opt_loop_st_n(m, fname, op):
    fn = xa_air_opt_licm_st_find_fn(m, fname)
    if (fn is None):
        return -1
    else:
        return xa_air_opt_loop_st_count(xa_air_fn_blocks(fn), 0, al_len(xa_air_fn_blocks(fn)), op, 0)

# P9 loop-v2 fixtures: nested loop `kind`+`len-of` propagation, affine reverse scan `n-1-i`, and direct `f64-vec` sub map.
def xa_air_opt_loop_st_v2_src():
    return ("  (func lp_nested ((v val ((kind i64-vec))) (rows i64) (cols i64)) -> (i64)\n" + "    (attrs (effects read trap div noreturn) loop-opt)\n" + "    (block entry ((v val ((kind i64-vec))) (rows i64) (cols i64))\n" + "      (= (ln0 i64) (l.load (type i64) v (i 3)) (facts (len-of v))) (jump (ohdr (i 0) (i 0) v ln0)))\n" + "    (block ohdr ((r i64) (acc i64) (ov val) (oln i64)) (attrs loop-header) (= (oc b1) (l.lt r rows))\n" + "      (br oc op_in odone)) (block op_in () (= (base i64) (l.mul r cols)) (jump (ihdr (i 0) acc ov oln)))\n" + "    (block ihdr ((c i64) (iacc i64) (iv val) (iln i64)) (attrs loop-header) (= (ic b1) (l.lt c cols))\n" + "      (br ic ibody idon)) (block ibody () (= (idx i64) (l.add base c)) (= (ok b1) (l.ult idx iln))\n" + "      (br ok ird ioob)) (block ird () (= (e i64) (l.loadx (type i64) iv idx (i 8) (i 11)))\n" + "      (= (ia2 i64) (l.add iacc e)) (= (c2 i64) (l.add c (i 1))) (jump (ihdr c2 ia2 iv iln)))\n" + "    (block ioob () (attrs cold) (trap (sym bounds))) (block idon () (= (r2 i64) (l.add r (i 1)))\n" + "      (jump (ohdr r2 iacc ov oln))) (block odone () (ret acc)))\n" + "  (func lp_rev ((v val ((kind i64-vec))) (n i64)) -> (i64) (attrs (effects read trap div noreturn) loop-opt)\n" + "    (block entry ((v val ((kind i64-vec))) (n i64)) (= (nm1 i64) (l.sub n (i 1))) (jump (hdr (i 0) (i 0))))\n" + "    (block hdr ((i i64) (acc i64)) (attrs loop-header) (= (c b1) (l.lt i n)) (br c body done)) (block body ()\n" + "      (= (ri i64) (l.sub nm1 i)) (= (ln i64) (l.load (type i64) v (i 3))) (= (ok b1) (l.ult ri ln))\n" + "      (br ok rd oob)) (block rd () (= (e i64) (l.loadx (type i64) v ri (i 8) (i 11)))\n" + "      (= (a2 i64) (l.add acc e)) (= (i2 i64) (l.add i (i 1))) (jump (hdr i2 a2))) (block oob () (attrs cold)\n" + "      (trap (sym bounds))) (block done () (ret acc)))\n" + "  (func lp_fsub ((d val ((kind f64-vec))) (a val ((kind f64-vec))) (b val ((kind f64-vec))) (n i64)) -> (val)\n" + "    (attrs (effects read write trap div noreturn) loop-opt)\n" + "    (block entry ((d val ((kind f64-vec))) (a val ((kind f64-vec))) (b val ((kind f64-vec))) (n i64))\n" + "      (jump (hdr (i 0)))) (block hdr ((i i64)) (attrs loop-header) (= (c b1) (l.lt i n)) (br c body done))\n" + "    (block body () (= (xa f64) (l.loadx (type f64) a i (i 8) (i 11)))\n" + "      (= (xb f64) (l.loadx (type f64) b i (i 8) (i 11))) (= (df f64) (l.fsub xa xb))\n" + "      (l.storex (type f64) d i (i 8) (i 11) df) (= (i2 i64) (l.add i (i 1))) (jump (hdr i2))) (block done ()\n" + "      (ret d)))\n")

# Parses the fixtures, runs the loop pass and verifies both modules: returns (m0 m verify-in verify-out), or the
# parse error message.
def xa_air_opt_loop_st_mod():
    src = ("(air-module loop_st (attrs privileged)\n" + (xa_air_opt_loop_st_bce_src() + (xa_air_opt_loop_st_sr_src() + (xa_air_opt_loop_st_v2_src() + (xa_air_opt_loop_st_wf_src() + (xa_air_opt_lv_st_src() + ")\n"))))))
    pr = xa_air_parse_str(src)
    if al_truthy(xa_air_err_p(pr)):
        return tail(pr)
    else:
        m = xa_air_opt_loop_mod(tail(pr))
        v0 = xa_air_verify_mod_opts(tail(pr), True)
        v1 = xa_air_verify_mod_opts(m, True)
        return [tail(pr), m, al_bool((not (head(v0) is None))), al_bool((not (head(v1) is None)))]

# Debugging entry (`alien-compiler --call xa-air-opt-loop-dump --file-arg f.air`): the loop pass applied to an AIR
# module text, printed back, or the parse error.
def xa_air_opt_loop_dump(src):
    pr = xa_air_parse_str(src)
    if al_truthy(xa_air_err_p(pr)):
        return tail(pr)
    else:
        return xa_air_print_mod(xa_air_opt_loop_mod(tail(pr)))

# The `lp_bce` fixture without its `loop-opt` attribute is returned unchanged.
def xa_air_opt_loop_st_noattr(m0):
    fn = xa_air_opt_licm_st_find_fn(m0, "lp_bce")
    bare = (
        None
        if (fn is None)
        else xa_air_mk_fn(
            xa_air_fn_name(fn),
            xa_air_fn_params(fn),
            xa_air_fn_rets(fn),
            xa_air_fn_effects(fn),
            xa_air_fn_caps(fn),
            xa_air_fn_blocks(fn),
            xa_air_fn_valtbl(fn),
            xa_air_fn_valord(fn),
            xa_air_fn_blkidx(fn),
            None
        )
    )
    return (al_bool((not (bare is None))) and al_eq(xa_air_opt_loop_fn(bare), bare))

# True when adding `extra-attr` to fixture `fname` prevents `xa-air-opt-loop-fn` from emitting `op`.
def xa_air_opt_loop_st_attr_novec(m0, fname, extra_attr, op):
    fn = xa_air_opt_licm_st_find_fn(m0, fname)
    fn1 = (
        None
        if (fn is None)
        else xa_air_mk_fn(
            xa_air_fn_name(fn),
            xa_air_fn_params(fn),
            xa_air_fn_rets(fn),
            xa_air_fn_effects(fn),
            xa_air_fn_caps(fn),
            xa_air_fn_blocks(fn),
            xa_air_fn_valtbl(fn),
            xa_air_fn_valord(fn),
            xa_air_fn_blkidx(fn),
            cons(extra_attr, xa_air_fn_attrs(fn))
        )
    )
    out = (None if (fn1 is None) else xa_air_opt_loop_fn(fn1))
    return (
        al_bool((not (out is None))) and
        al_bool(al_num_eq(xa_air_opt_loop_st_count(xa_air_fn_blocks(out), 0, al_len(xa_air_fn_blocks(out)), op, 0), 0))
    )

# Runs the loop-pass self-test: versioned, reduced and unrolled fixtures change as expected, the negative ones stay,
# and the transformed module passes the privileged AIR verifier. Returns nil on success or the failing check names.
def xa_air_opt_loop_selftest():
    r = xa_air_opt_loop_st_mod()
    if (not pairp(r)):
        return [("loop-parse: " + str(r))]
    else:
        m0 = nth(0, r)
        m = nth(1, r)
        return xa_air_opt_licm_st_fails(
            [
                xa_air_opt_licm_st_check(nth(2, r), "loop-fixture-verify"),
                xa_air_opt_licm_st_check(nth(3, r), "loop-out-verify"),
                xa_air_opt_licm_st_check(
                    al_bool(al_num_eq(xa_air_opt_loop_st_n(m, "lp_bce", "l.ult"), 1)),
                    "loop-bce-check-gone"
                ),
                xa_air_opt_licm_st_check(
                    al_bool(al_num_eq(xa_air_opt_loop_st_n(m, "lp_bce", sym("loop-header")), 3)),
                    "loop-bce-versioned-unrolled"
                ),
                xa_air_opt_licm_st_check(
                    al_bool(al_num_eq(xa_air_opt_loop_st_n(m, "lp_bce", "v.add"), 1)),
                    "loop-bce-vec-add"
                ),
                xa_air_opt_licm_st_check(
                    al_bool(al_num_eq(xa_air_opt_loop_st_n(m, "lp_var", sym("loop-header")), 1)),
                    "loop-bce-variant-vec"
                ),
                xa_air_opt_licm_st_check(
                    al_bool(al_num_eq(xa_air_opt_loop_st_n(m, "lp_exit", "l.ult"), 1)),
                    "loop-bce-exit-repair"
                ),
                xa_air_opt_licm_st_check(
                    al_bool(al_num_eq(xa_air_opt_loop_st_n(m, "lp_exit", sym("loop-header")), 3)),
                    "loop-bce-exit-versioned"
                ),
                xa_air_opt_licm_st_check(
                    al_bool(al_num_eq(xa_air_opt_loop_st_n(m, "lp_exit", "v.add"), 1)),
                    "loop-bce-exit-vec-add"
                ),
                xa_air_opt_licm_st_check(xa_air_opt_loop_st_noattr(m0), "loop-no-attr"),
                xa_air_opt_licm_st_check(
                    al_bool(al_num_eq(xa_air_opt_loop_st_n(m, "lp_pass", sym("loop-header")), 2)),
                    "loop-bce-shared-exit-cloned"
                ),
                xa_air_opt_licm_st_check(
                    al_bool(al_num_eq(xa_air_opt_loop_st_n(m, "lp_pass", "l.ult"), 1)),
                    "loop-bce-shared-exit-check-gone"
                ),
                xa_air_opt_licm_st_check(
                    al_bool(al_num_eq(xa_air_opt_loop_st_n(m, "lp_lsr", "l.mul"), 0)),
                    "loop-lsr-mul-reduced"
                ),
                xa_air_opt_licm_st_check(
                    al_bool(al_num_eq(xa_air_opt_loop_st_n(m, "lp_lsr", sym("loop-header")), 1)),
                    "loop-lsr-no-unroll"
                ),
                xa_air_opt_licm_st_check(
                    al_bool(al_num_eq(xa_air_opt_loop_st_n(m, "lp_sqr", "l.mul"), 1)),
                    "loop-lsr-variant-kept"
                ),
                xa_air_opt_licm_st_check(
                    al_bool(al_num_eq(xa_air_opt_loop_st_n(m, "lp_unroll", sym("loop-header")), 5)),
                    "loop-unroll-4x"
                ),
                xa_air_opt_licm_st_check(
                    al_bool(al_num_eq(xa_air_opt_loop_st_n(m, "lp_unroll", "l.mul"), 5)),
                    "loop-unroll-body"
                ),
                xa_air_opt_licm_st_check(
                    al_eq(xa_air_opt_licm_st_find_fn(m, "lp_step0"), xa_air_opt_licm_st_find_fn(m0, "lp_step0")),
                    "loop-step0-untouched"
                ),
                xa_air_opt_licm_st_check(
                    al_bool(al_num_eq(xa_air_opt_loop_st_n(m, "lp_nested", "l.ult"), 1)),
                    "loop-nested-len-prop-bce"
                ),
                xa_air_opt_licm_st_check(
                    al_bool(al_num_eq(xa_air_opt_loop_st_n(m, "lp_rev", "l.ult"), 1)),
                    "loop-affine-rev-bce"
                ),
                xa_air_opt_licm_st_check(
                    (
                        xa_air_opt_lv_st_dual_ok(m, "lp_fsub", 2, 1)
                        if al_num_eq(xa_air_opt_loop_st_n(m, "lp_fsub", "v.sub"), 2)
                        else None
                    ),
                    "loop-vec-fsub"
                ),
                xa_air_opt_licm_st_check(
                    xa_air_opt_loop_st_attr_novec(m0, "lp_bce", "no-loop-vec", "v.add"),
                    "loop-novec-red"
                ),
                xa_air_opt_licm_st_check(
                    xa_air_opt_loop_st_attr_novec(m0, "lp_fsub", "no-loop-vec", "v.sub"),
                    "loop-novec-map"
                ),
                xa_air_opt_licm_st_check(
                    xa_air_opt_loop_st_attr_novec(m0, "lp_fsub", "acr-preempt", "v.sub"),
                    "loop-acr-nomap"
                ),
                xa_air_opt_loop_st_wf_checks(m),
                xa_air_opt_lv_st_checks(m)
            ],
            None
        )

# Writable-versioning, offset-index and BigInt-immediate checks over the transformed fixtures, plus the ACR
# revocation of the versioned fill: nil when all pass, else the failure list.
def xa_air_opt_loop_st_wf_checks(m):
    wf = xa_air_opt_licm_st_find_fn(m, "lp_wf")
    uf = (None if (wf is None) else xa_air_opt_loop_unforce_fn(wf))
    um = (
        None
        if (uf is None)
        else xa_air_mk_mod(xa_air_mod_name(m), xa_air_mod_data(m), [uf], xa_air_mod_attrs(m))
    )
    cf = xa_air_opt_licm_st_find_fn(m, "lp_const")
    ucf = (None if (cf is None) else xa_air_opt_loop_unforce_fn(cf))
    ucm = (
        None
        if (ucf is None)
        else xa_air_mk_mod(xa_air_mod_name(m), xa_air_mod_data(m), [ucf], xa_air_mod_attrs(m))
    )
    return xa_air_opt_licm_st_fails(
        [
            xa_air_opt_licm_st_check(
                al_bool(al_num_eq(xa_air_opt_loop_st_n(m, "lp_wf", sym("lv-wdisp")), 1)),
                "loop-wf-dispatch"
            ),
            xa_air_opt_licm_st_check(
                al_bool(al_num_eq(xa_air_opt_loop_st_n(m, "lp_wf", sym("lv-wfh")), 1)),
                "loop-wf-fast-header"
            ),
            xa_air_opt_licm_st_check(
                al_bool(al_num_eq(xa_air_opt_loop_st_n(m, "lp_wf", "l.ult"), 1)),
                "loop-wf-bounds-forced"
            ),
            xa_air_opt_licm_st_check(
                al_bool(al_num_eq(xa_air_opt_loop_st_n(m, "lp_wf", "call.rt"), 3)),
                "loop-wf-probe-forced"
            ),
            xa_air_opt_licm_st_check(
                al_bool(al_num_eq(xa_air_opt_loop_st_n(m, "lp_wfa", sym("lv-wdisp")), 0)),
                "loop-wf-alloc-kept"
            ),
            xa_air_opt_licm_st_check(
                al_bool(al_num_eq(xa_air_opt_loop_st_n(m, "lp_wfa", "l.ult"), 1)),
                "loop-wf-alloc-bounds-forced"
            ),
            xa_air_opt_licm_st_check(
                al_bool(al_num_eq(xa_air_opt_loop_st_n(m, "lp_wfa", "call.rt"), 4)),
                "loop-wf-alloc-probes-kept"
            ),
            xa_air_opt_licm_st_check(
                al_bool(al_num_eq(xa_air_opt_loop_st_n(m, "lp_off", "l.ult"), 2)),
                "loop-bce-offset-forms"
            ),
            xa_air_opt_licm_st_check(
                al_bool((xa_air_opt_loop_st_n(m, "lp_off", sym("loop-header")) >= 2)),
                "loop-bce-offset-versioned"
            ),
            xa_air_opt_licm_st_check(
                al_bool(al_num_eq(xa_air_opt_loop_st_n(m, "lp_big", "l.mul"), 1)),
                "loop-lsr-bigint-imm-kept"
            ),
            xa_air_opt_licm_st_check(
                (
                    al_bool(al_num_eq(xa_air_opt_loop_st_n(m, "lp_r4", "l.ult"), 4)) and
                    al_bool(al_num_eq(xa_air_opt_loop_st_n(m, "lp_r4", sym("loop-header")), 2))
                ),
                "loop-bce-r4-split-spine"
            ),
            xa_air_opt_licm_st_check(
                (
                    al_bool(al_num_eq(xa_air_opt_loop_st_n(m, "lp_eq", "l.ult"), 2)) and
                    al_bool(al_num_eq(xa_air_opt_loop_st_n(m, "lp_eq", sym("loop-header")), 2))
                ),
                "loop-bce-eq-guard"
            ),
            xa_air_opt_licm_st_check(
                (
                    al_bool(al_num_eq(xa_air_opt_loop_st_n(m, "lp_inc", "l.ult"), 2)) and
                    al_bool(al_num_eq(xa_air_opt_loop_st_n(m, "lp_inc", sym("loop-header")), 2))
                ),
                "loop-bce-incl-offset-guard"
            ),
            xa_air_opt_licm_st_check(
                al_bool(al_num_eq(xa_air_opt_loop_st_n(m, "lp_lmax", sym("loop-header")), 1)),
                "loop-bce-limit-max-no-wrap"
            ),
            xa_air_opt_licm_st_check(
                al_bool(al_num_eq(xa_air_opt_loop_st_n(m, "lp_lmin", sym("loop-header")), 1)),
                "loop-bce-limit-min-no-wrap"
            ),
            xa_air_opt_licm_st_check(
                al_bool(al_num_eq(xa_air_opt_loop_st_n(m, "lp_tagent", sym("loop-header")), 2)),
                "loop-entry-tag-test-not-proof"
            ),
            xa_air_opt_licm_st_check(
                (
                    al_bool((not (um is None))) and
                    (
                        al_bool(al_num_eq(xa_air_opt_loop_st_n(um, "lp_wf", sym("lv-wfh")), 0)) and
                        (
                            al_bool(al_num_eq(xa_air_opt_loop_st_n(um, "lp_wf", "call.rt"), 2)) and
                            al_bool((not (head(xa_air_verify_mod_opts(um, True)) is None)))
                        )
                    )
                ),
                "loop-wf-acr-revoked"
            ),
            xa_air_opt_licm_st_check(
                al_bool(al_num_eq(xa_air_opt_loop_st_n(m, "lp_scaled", "l.ult"), 1)),
                "loop-bce-scaled-form"
            ),
            xa_air_opt_licm_st_check(
                al_bool((xa_air_opt_loop_st_n(m, "lp_scaled", sym("loop-header")) >= 2)),
                "loop-bce-scaled-versioned"
            ),
            xa_air_opt_licm_st_check(
                al_bool(al_num_eq(xa_air_opt_loop_st_n(m, "lp_const", sym("lv-wdisp")), 1)),
                "loop-wf-const-dispatch"
            ),
            xa_air_opt_licm_st_check(
                (
                    al_bool((not (ucm is None))) and
                    (
                        al_bool(al_num_eq(xa_air_opt_loop_st_n(ucm, "lp_const", sym("lv-wfh")), 0)) and
                        (
                            al_bool(al_num_eq(xa_air_opt_loop_st_n(ucm, "lp_const", "l.fadd"), 1)) and
                            al_bool((not (head(xa_air_verify_mod_opts(ucm, True)) is None)))
                        )
                    )
                ),
                "loop-wf-const-acr-revoked"
            )
        ],
        None
    )

# Build local `vname -> ins` map over instructions `insts[i..n)` of one block.
# local
def xa_air_opt_licm_blk_dmap(insts, i: int, n: int, m):
    if (i >= n):
        return m
    else:
        ins = al_vec_ref(insts, i)
        dsts = xa_air_inst_dsts(ins)
        return xa_air_opt_licm_blk_dmap(insts, al_wrap((i + 1)), n, (map_put(m, nth(0, head(dsts)), ins) if (pairp(dsts) and (tail(dsts) is None)) else m))

# Worklist walk over `l.and` / `l.zext` / `l.ne 0` conjunction terms in `dmap`, returning `(ge0 . ltm)`.
# local
def xa_air_opt_licm_conj_facts(wl, dmap, ge0, ltm, steps: int):
    if ((wl is None) or (steps <= 0)):
        return cons(ge0, ltm)
    else:
        vn = head(wl)
        rest = tail(wl)
        if (not (vn in dmap)):
            return xa_air_opt_licm_conj_facts(rest, dmap, ge0, ltm, al_wrap((steps - 1)))
        else:
            ins = dmap.get(vn)
            op = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
            as_ = xa_air_inst_args(ins)
            if (al_equal(op, "l.ne") and
                al_num_eq(xa_list_len(as_), 2) and
                al_truthy(xa_air_opt_licm_var_p(nth(0, as_))) and
                al_equal(xa_air_opt_loop_imm(nth(1, as_)), 0)):
                return xa_air_opt_licm_conj_facts(cons(nth(1, nth(0, as_)), rest), dmap, ge0, ltm, al_wrap((steps - 1)))
            elif (al_equal(op, "l.zext") and
                al_num_eq(xa_list_len(as_), 2) and
                al_truthy(xa_air_opt_licm_var_p(nth(1, as_)))):
                return xa_air_opt_licm_conj_facts(cons(nth(1, nth(1, as_)), rest), dmap, ge0, ltm, al_wrap((steps - 1)))
            elif (al_equal(op, "l.and") and
                al_num_eq(xa_list_len(as_), 2) and
                al_truthy(xa_air_opt_licm_var_p(nth(0, as_))) and
                al_truthy(xa_air_opt_licm_var_p(nth(1, as_)))):
                return xa_air_opt_licm_conj_facts(cons(nth(1, nth(0, as_)), cons(nth(1, nth(1, as_)), rest)), dmap, ge0, ltm, al_wrap((steps - 1)))
            elif (al_equal(op, "l.ge") and
                al_num_eq(xa_list_len(as_), 2) and
                al_truthy(xa_air_opt_licm_var_p(nth(0, as_))) and
                al_truthy((lambda k: (numberp(k) and al_bool((k >= 0))))(xa_air_opt_loop_imm(nth(1, as_))))):
                return xa_air_opt_licm_conj_facts(rest, dmap, map_put(ge0, nth(1, nth(0, as_)), True), ltm, al_wrap((steps - 1)))
            elif (al_equal(op, "l.lt") and
                al_num_eq(xa_list_len(as_), 2) and
                al_truthy(xa_air_opt_licm_var_p(nth(0, as_))) and
                al_truthy((lambda k: (numberp(k) and al_bool((k > 0))))(xa_air_opt_loop_imm(nth(1, as_))))):
                v = nth(1, nth(0, as_))
                k = xa_air_opt_loop_imm(nth(1, as_))
                old = ltm.get(v)
                return xa_air_opt_licm_conj_facts(rest, dmap, ge0, map_put(ltm, v, (old if (numberp(old) and (old < k)) else k)), al_wrap((steps - 1)))
            elif (al_equal(op, "l.ult") and
                al_num_eq(xa_list_len(as_), 2) and
                al_truthy(xa_air_opt_licm_var_p(nth(0, as_))) and
                al_truthy((lambda k: (numberp(k) and al_bool((k > 0))))(xa_air_opt_loop_imm(nth(1, as_))))):
                v = nth(1, nth(0, as_))
                k = xa_air_opt_loop_imm(nth(1, as_))
                old = ltm.get(v)
                return xa_air_opt_licm_conj_facts(rest, dmap, map_put(ge0, v, True), map_put(ltm, v, (old if (numberp(old) and (old < k)) else k)), al_wrap((steps - 1)))
            else:
                return xa_air_opt_licm_conj_facts(rest, dmap, ge0, ltm, al_wrap((steps - 1)))

# Intersect `ge0` and `ltm` into `v -> K` (strictly proven `0 <= v < K`).
# local
def xa_air_opt_licm_ib_join(ks, ge0, ltm, acc):
    if (ks is None):
        return acc
    else:
        v = head(ks)
        return xa_air_opt_licm_ib_join(tail(ks), ge0, ltm, (map_put(acc, v, ltm.get(v)) if (v in ge0) else acc))

# Extract `idx-vname -> K` (`0 <= idx < K`) proven on the sole true-arm predecessor edge entering non-entry `pre`.
# local
def xa_air_opt_licm_cstr_ib_pre(pre, preds_m, blocks, bm):
    if (not (numberp(pre) and (pre > 0))):
        return None
    else:
        ps = preds_m.get(pre)
        if (not (pairp(ps) and (tail(ps) is None))):
            return None
        else:
            dp = head(ps)
            pre_nm = xa_air_blk_name(al_vec_ref(blocks, pre))
            dblk = al_vec_ref(blocks, dp)
            term = xa_air_blk_term(dblk)
            targs = (None if (term is None) else xa_air_term_args(term))
            if (not ((not al_num_eq(dp, pre)) and
                (not (term is None)) and
                al_equal(xa_air_opt_licm_opstr(xa_air_term_op(term)), "br") and
                al_num_eq(xa_list_len(targs), 3) and
                al_truthy(xa_air_opt_licm_var_p(nth(0, targs))) and
                al_equal(nth(1, nth(1, targs)), pre_nm) and
                (not al_equal(nth(1, nth(2, targs)), pre_nm)))):
                return None
            else:
                dins = bm.get(dp)
                dmap = xa_air_opt_licm_blk_dmap(dins, 0, al_len(dins), {})
                gl = xa_air_opt_licm_conj_facts([nth(1, nth(0, targs))], dmap, {}, {}, 64)
                ib = xa_air_opt_licm_ib_join(map_keys(tail(gl)), head(gl), tail(gl), {})
                if al_num_eq(al_len(ib), 0):
                    return None
                else:
                    return ib

# Collect immutable constant string `(attr slen K)` definitions in `insts[i..n)` into `s-vname -> K`.
# local
def xa_air_opt_licm_cstr_slens_insts(insts, i: int, n: int, m):
    if (i >= n):
        return m
    else:
        ins = al_vec_ref(insts, i)
        sl = (
            xa_air_opt_kb_attr_int(xa_air_inst_attrs(ins), "slen")
            if al_truthy(xa_air_opt_licm_dconst_p(ins))
            else None
        )
        return xa_air_opt_licm_cstr_slens_insts(insts, al_wrap((i + 1)), n, (map_put(m, nth(0, head(xa_air_inst_dsts(ins))), sl) if (numberp(sl) and (sl > 0)) else m))

# Collect immutable constant string lengths across loop blocks `bids`.
# local
def xa_air_opt_licm_cstr_slens_blks(bids, bm, m):
    if (bids is None):
        return m
    else:
        insts = bm.get(head(bids))
        return xa_air_opt_licm_cstr_slens_blks(tail(bids), bm, xa_air_opt_licm_cstr_slens_insts(insts, 0, al_len(insts), m))

# Build `(cons ib-m slen-m)` when `pre` has proven constant-bound index guards and loop uses immutable const strings.
def xa_air_opt_licm_cstr_ctx(pre, bids, preds_m, blocks, bm):
    ib = xa_air_opt_licm_cstr_ib_pre(pre, preds_m, blocks, bm)
    if (ib is None):
        return None
    else:
        sl0 = xa_air_opt_licm_cstr_slens_blks(bids, bm, {})
        sl1 = (xa_air_opt_licm_cstr_slens_blks([pre], bm, sl0) if numberp(pre) else sl0)
        if al_num_eq(al_len(sl1), 0):
            return None
        else:
            return cons(ib, sl1)

# True when `(l.loadx (type i8) s idx (i 1) (i 14))` reads an immutable constant string at a preheader-proven in-bounds index.
def xa_air_opt_licm_cstr_loadx_ok_p(args, cx):
    ccx = cx[12]
    if ((ccx is None) or (not al_num_eq(xa_list_len(args), 5))):
        return None
    else:
        ty = nth(0, args)
        s = nth(1, args)
        ix = nth(2, args)
        sc = nth(3, args)
        off = nth(4, args)
        if (not (pairp(ty) and
            al_eq(head(ty), sym("imm-type")) and
            al_equal(nth(1, ty), "i8") and
            al_truthy(xa_air_opt_licm_var_p(s)) and
            al_truthy(xa_air_opt_licm_var_p(ix)) and
            al_equal(xa_air_opt_loop_imm(sc), 1) and
            al_equal(xa_air_opt_loop_imm(off), 14))):
            return None
        else:
            slen = tail(ccx).get(xa_air_opt_licm_resolve(nth(1, s), cx[8], 0))
            k = head(ccx).get(xa_air_opt_licm_resolve(nth(1, ix), cx[8], 0))
            return (numberp(slen) and (numberp(k) and (al_bool((k > 0)) and al_bool((k <= slen)))))

# True when `v` has a `(kind strbuf)` fact in `valtbl`.
# local
def xa_air_sbb_strbuf_p(v, valtbl):
    return xa_air_sbb_has_kind_p(xa_air_v_val_facts(v, valtbl), "strbuf")

# local
def xa_air_sbb_has_kind_p(fs, k):
    if (fs is None):
        return None
    elif (pairp(head(fs)) and
        al_equal(str(head(head(fs))), "kind") and
        pairp(tail(head(fs))) and
        al_equal(str(nth(1, head(fs))), k)):
        return True
    else:
        return xa_air_sbb_has_kind_p(tail(fs), k)

# Parse cap-check block `cblk`: `(l.load i64 sb 3)`, `(l.load i64 sb 11)`, `(l.add ln A)`, `(l.ule nx cp)`, `(br ok F G)`.
# Returns `(vec c-id sb ln cp A f-id g-nm nx ok)` or nil.
# local
def xa_air_sbb_match_cap(cblk, blkidx, valtbl, need_sb_p):
    insts = xa_air_blk_insts(cblk)
    tm = xa_air_blk_term(cblk)
    if ((not al_num_eq(al_len(insts), 4)) or
        (tm is None) or
        (not al_equal(str(xa_air_term_op(tm)), "br"))):
        return None
    else:
        i0 = insts[0]
        i1 = insts[1]
        i2 = insts[2]
        i3 = insts[3]
        a0 = xa_air_inst_args(i0)
        a1 = xa_air_inst_args(i1)
        a2 = xa_air_inst_args(i2)
        a3 = xa_air_inst_args(i3)
        d0 = xa_air_inst_dsts(i0)
        d1 = xa_air_inst_dsts(i1)
        d2 = xa_air_inst_dsts(i2)
        d3 = xa_air_inst_dsts(i3)
        tas = xa_air_term_args(tm)
        if (not (al_equal(str(xa_air_inst_op(i0)), "l.load") and
            al_equal(str(xa_air_inst_op(i1)), "l.load") and
            al_equal(str(xa_air_inst_op(i2)), "l.add") and
            al_equal(str(xa_air_inst_op(i3)), "l.ule") and
            pairp(d0) and
            pairp(d1) and
            pairp(d2) and
            pairp(d3) and
            al_num_eq(xa_list_len(a0), 3) and
            al_num_eq(xa_list_len(a1), 3) and
            al_num_eq(xa_list_len(a2), 2) and
            al_num_eq(xa_list_len(a3), 2) and
            al_eq(xa_air_v_op_tag(nth(0, a0)), sym("imm-type")) and
            al_equal(str(xa_air_v_op_arg1(nth(0, a0))), "i64") and
            al_eq(xa_air_v_op_tag(nth(0, a1)), sym("imm-type")) and
            al_equal(str(xa_air_v_op_arg1(nth(0, a1))), "i64") and
            al_eq(xa_air_v_op_tag(nth(1, a0)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(2, a0)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(2, a0)), 3) and
            al_eq(xa_air_v_op_tag(nth(1, a1)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(2, a1)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(2, a1)), 11) and
            al_equal(xa_air_v_op_arg1(nth(1, a0)), xa_air_v_op_arg1(nth(1, a1))) and
            ((not al_truthy(need_sb_p)) or
                al_truthy(xa_air_sbb_strbuf_p(xa_air_v_op_arg1(nth(1, a0)), valtbl))) and
            al_eq(xa_air_v_op_tag(nth(0, a2)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(0, a2)), xa_air_v_dst_name(head(d0))) and
            al_eq(xa_air_v_op_tag(nth(1, a2)), sym("imm-i")) and
            numberp(xa_air_v_op_arg1(nth(1, a2))) and
            al_eq(xa_air_v_op_tag(nth(0, a3)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(0, a3)), xa_air_v_dst_name(head(d2))) and
            al_eq(xa_air_v_op_tag(nth(1, a3)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(1, a3)), xa_air_v_dst_name(head(d1))) and
            al_num_eq(xa_list_len(tas), 3) and
            al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(0, tas)), xa_air_v_dst_name(head(d3))) and
            al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) and
            (xa_air_v_op_arg2(nth(1, tas)) is None) and
            al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref")) and
            (xa_air_v_op_arg2(nth(2, tas)) is None))):
            return None
        else:
            fid = blkidx.get(xa_air_v_op_arg1(nth(1, tas)))
            a = xa_air_v_op_arg1(nth(1, a2))
            if ((not (fid is None)) and (a >= 1) and (a <= 8)):
                return [
                    xa_air_blk_id(cblk),
                    xa_air_v_op_arg1(nth(1, a0)),
                    xa_air_v_dst_name(head(d0)),
                    xa_air_v_dst_name(head(d1)),
                    a,
                    fid,
                    xa_air_v_op_arg1(nth(2, tas)),
                    xa_air_v_dst_name(head(d2)),
                    xa_air_v_dst_name(head(d3))
                ]
            else:
                return None

# True when `v` has an immutable `(kind string)` fact in `valtbl` (cannot alias any mutable `!strbuf`).
# local
def xa_air_sbb_imm_str_p(v, valtbl):
    return xa_air_opt_licm_str_kind_p(xa_air_v_val_facts(v, valtbl))

# True when instruction `ins` uses no variable in `forbid` (map `name -> t`).
# local
def xa_air_sbb_uses_none_p(as_, forbid):
    if (as_ is None):
        return True
    elif (al_eq(xa_air_v_op_tag(head(as_)), sym("var")) and (xa_air_v_op_arg1(head(as_)) in forbid)):
        return None
    else:
        return xa_air_sbb_uses_none_p(tail(as_), forbid)

# Parse fast-store block `fblk` matching `cap`: pure prep insts (never reading `sb`, `cap`'s defs `{ln, cp, nx, ok}`,
# or `extra-forb`) + `(l.storex T sb ln 1 19 val)` + `ln1 = (l.add ln W)` + `(l.store i64 sb 3 ln1)` + `(jump J sb [(i 1)])`.
# local
def xa_air_sbb_match_fast(fblk, cap, blkidx, valtbl, extra_forb):
    sb = cap[1]
    ln = cap[2]
    f0 = ({} if (extra_forb is None) else extra_forb)
    forb = map_put(map_put(map_put(map_put(map_put(f0, sb, True), ln, True), cap[3], True), cap[7], True), cap[8], True)
    insts = xa_air_blk_insts(fblk)
    n = al_len(insts)
    tm = xa_air_blk_term(fblk)
    if ((n < 3) or (tm is None) or (not al_equal(str(xa_air_term_op(tm)), "jump"))):
        return None
    else:
        sx = al_vec_ref(insts, al_wrap((n - 3)))
        ad = al_vec_ref(insts, al_wrap((n - 2)))
        st = al_vec_ref(insts, al_wrap((n - 1)))
        sxa = xa_air_inst_args(sx)
        ada = xa_air_inst_args(ad)
        sta = xa_air_inst_args(st)
        add = xa_air_inst_dsts(ad)
        tas = xa_air_term_args(tm)
        jref = (
            head(tas)
            if (pairp(tas) and (tail(tas) is None) and al_eq(xa_air_v_op_tag(head(tas)), sym("blk-ref")))
            else None
        )
        jargs = (None if (jref is None) else xa_air_v_op_arg2(jref))
        jn = xa_list_len(jargs)
        if (not (al_equal(str(xa_air_inst_op(sx)), "l.storex") and
            al_num_eq(xa_list_len(sxa), 6) and
            al_eq(xa_air_v_op_tag(nth(1, sxa)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(1, sxa)), sb) and
            al_eq(xa_air_v_op_tag(nth(2, sxa)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(2, sxa)), ln) and
            al_eq(xa_air_v_op_tag(nth(3, sxa)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(3, sxa)), 1) and
            al_eq(xa_air_v_op_tag(nth(4, sxa)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(4, sxa)), 19) and
            al_truthy(xa_air_sbb_uses_none_p([nth(5, sxa)], forb)) and
            al_equal(str(xa_air_inst_op(ad)), "l.add") and
            pairp(add) and
            al_num_eq(xa_list_len(ada), 2) and
            al_eq(xa_air_v_op_tag(nth(0, ada)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(0, ada)), ln) and
            al_eq(xa_air_v_op_tag(nth(1, ada)), sym("imm-i")) and
            numberp(xa_air_v_op_arg1(nth(1, ada))) and
            al_equal(str(xa_air_inst_op(st)), "l.store") and
            al_num_eq(xa_list_len(sta), 4) and
            al_eq(xa_air_v_op_tag(nth(0, sta)), sym("imm-type")) and
            al_equal(str(xa_air_v_op_arg1(nth(0, sta))), "i64") and
            al_eq(xa_air_v_op_tag(nth(1, sta)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(1, sta)), sb) and
            al_eq(xa_air_v_op_tag(nth(2, sta)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(2, sta)), 3) and
            al_eq(xa_air_v_op_tag(nth(3, sta)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(3, sta)), xa_air_v_dst_name(head(add))) and
            (not (jref is None)) and
            (al_num_eq(jn, 1) or al_num_eq(jn, 2)) and
            al_eq(xa_air_v_op_tag(nth(0, jargs)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(0, jargs)), sb) and
            (al_num_eq(jn, 1) or
                (al_eq(xa_air_v_op_tag(nth(1, jargs)), sym("imm-i")) and
                    al_equal(xa_air_v_op_arg1(nth(1, jargs)), 1))) and
            al_truthy(xa_air_sbb_pure_slice_p(insts, 0, al_wrap((n - 3)), forb, valtbl)))):
            return None
        else:
            jid = blkidx.get(xa_air_v_op_arg1(jref))
            w = xa_air_v_op_arg1(nth(1, ada))
            if ((not (jid is None)) and (w >= 1) and (w <= 8)):
                return [
                    reverse(xa_air_opt_gvn_prefix(insts, 0, al_wrap((n - 3)), None)),
                    sx,
                    w,
                    jid,
                    al_bool(al_num_eq(jn, 2)),
                    tm,
                    xa_air_v_dst_name(head(add))
                ]
            else:
                return None

# True when every instruction in `insts[i..n)` is pure (or an `l.loadx` on an immutable `(kind string)` container
# that can never alias a mutable `!strbuf`) and never references any variable in `forbid`.
# local
def xa_air_sbb_pure_slice_p(insts: list[Any], i: int, n: int, forbid, valtbl):
    if (i >= n):
        return True
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        ok_op = (True if (al_equal(op, "l.add") or
            al_equal(op, "l.sub") or
            al_equal(op, "l.mul") or
            al_equal(op, "l.and") or
            al_equal(op, "l.or") or
            al_equal(op, "l.xor") or
            al_equal(op, "l.shl") or
            al_equal(op, "l.shr") or
            al_equal(op, "l.sar") or
            al_equal(op, "l.zext") or
            al_equal(op, "l.sext") or
            al_equal(op, "l.trunc") or
            al_equal(op, "l.bswap") or
            al_equal(op, "l.val.bits") or
            al_equal(op, "l.fix.word") or
            al_equal(op, "h.const")) else (True if (al_equal(op, "l.loadx") and
            pairp(as_) and
            pairp(tail(as_)) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
            (not al_truthy(xa_air_opt_licm_tag_p(xa_air_inst_attrs(ins), "volatile"))) and
            al_truthy(xa_air_sbb_imm_str_p(xa_air_v_op_arg1(nth(1, as_)), valtbl))) else None))
        if (al_truthy(ok_op) and al_truthy(xa_air_sbb_uses_none_p(as_, forbid))):
            return xa_air_sbb_pure_slice_p(insts, al_wrap((i + 1)), n, forbid, valtbl)
        else:
            return None

# Check if join block `jblk` (entered with `(sb [1])`) runs only pure / immutable-string work and ends by branching/jumping
# to the next cap-check block `c2-id` on `sb-p`. Returns `(list j-id sb-p body-insts c2-id pwf-eq-or-nil)` or nil.
# local
def xa_air_sbb_match_join(jblk, pwf_p, blkidx, valtbl, extra_forb):
    ps = xa_air_blk_params(jblk)
    insts = xa_air_blk_insts(jblk)
    n = al_len(insts)
    tm = xa_air_blk_term(jblk)
    if ((tm is None) or (not al_num_eq(xa_list_len(ps), (2 if al_truthy(pwf_p) else 1)))):
        return None
    else:
        sb_p = xa_air_v_dst_name(nth(0, ps))
        pwf_nm = (xa_air_v_dst_name(nth(1, ps)) if al_truthy(pwf_p) else None)
        f0 = ({} if (extra_forb is None) else extra_forb)
        forb = (
            map_put(f0, sb_p, True)
            if (pwf_nm is None)
            else map_put(map_put(f0, sb_p, True), pwf_nm, True)
        )
        top = str(xa_air_term_op(tm))
        tas = xa_air_term_args(tm)
        if (al_truthy(pwf_p) and
            al_equal(top, "br") and
            (n >= 1) and
            al_num_eq(xa_list_len(tas), 3) and
            al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref")) and
            (xa_air_v_op_arg2(nth(2, tas)) is None)):
            last = al_vec_ref(insts, al_wrap((n - 1)))
            la = xa_air_inst_args(last)
            ld = xa_air_inst_dsts(last)
            c2id = blkidx.get(xa_air_v_op_arg1(nth(2, tas)))
            if ((not (c2id is None)) and
                al_equal(str(xa_air_inst_op(last)), "l.eq") and
                pairp(ld) and
                al_equal(xa_air_v_dst_name(head(ld)), xa_air_v_op_arg1(nth(0, tas))) and
                al_num_eq(xa_list_len(la), 2) and
                al_eq(xa_air_v_op_tag(nth(0, la)), sym("var")) and
                al_equal(xa_air_v_op_arg1(nth(0, la)), pwf_nm) and
                al_eq(xa_air_v_op_tag(nth(1, la)), sym("imm-i")) and
                al_equal(xa_air_v_op_arg1(nth(1, la)), 0) and
                al_truthy(xa_air_sbb_pure_slice_p(insts, 0, al_wrap((n - 1)), forb, valtbl))):
                return [
                    xa_air_blk_id(jblk),
                    sb_p,
                    reverse(xa_air_opt_gvn_prefix(insts, 0, al_wrap((n - 1)), None)),
                    c2id,
                    xa_air_v_dst_name(head(ld)),
                    pwf_nm
                ]
            else:
                return None
        elif (al_equal(top, "jump") and
            al_num_eq(xa_list_len(tas), 1) and
            al_eq(xa_air_v_op_tag(head(tas)), sym("blk-ref")) and
            (xa_air_v_op_arg2(head(tas)) is None) and
            al_truthy(xa_air_sbb_pure_slice_p(insts, 0, n, forb, valtbl))):
            c2id = blkidx.get(xa_air_v_op_arg1(head(tas)))
            if (c2id is None):
                return None
            else:
                return [xa_air_blk_id(jblk), sb_p, reverse(xa_air_opt_gvn_prefix(insts, 0, n, None)), c2id, None, pwf_nm]
        else:
            return None

# Collect a chain of `strbuf-push-*!` sites starting at `c0-id`: list of `(list cap-v fast-v join-or-nil)` (max 16).
# local
def xa_air_sbb_chain(cid, exp_sb, blocks, blkidx, pred_cnt, valtbl, cforb, seen, rem: int, acc):
    if ((rem <= 0) or (cid in seen)):
        return reverse(acc)
    else:
        cap = xa_air_sbb_match_cap(al_vec_ref(blocks, cid), blkidx, valtbl, al_bool((exp_sb is None)))
        if ((cap is None) or ((not (exp_sb is None)) and (not al_equal(cap[1], exp_sb)))):
            return reverse(acc)
        else:
            fid = cap[5]
            cf1 = map_put(map_put(({} if (cforb is None) else cforb), cap[7], True), cap[8], True)
            cf2 = (cf1 if (exp_sb is None) else map_put(map_put(cf1, cap[2], True), cap[3], True))
            fst = (
                xa_air_sbb_match_fast(al_vec_ref(blocks, fid), cap, blkidx, valtbl, cf2)
                if al_equal(pred_cnt.get(fid), 1)
                else None
            )
            if (fst is None):
                return reverse(acc)
            else:
                jid = fst[3]
                cf3 = map_put(cf2, fst[6], True)
                jn = (
                    xa_air_sbb_match_join(al_vec_ref(blocks, jid), fst[4], blkidx, valtbl, cf3)
                    if (rem > 1)
                    else None
                )
                if (jn is None):
                    return reverse(cons([cap, fst, None], acc))
                else:
                    c2 = nth(3, jn)
                    if (xa_air_sbb_match_cap(al_vec_ref(blocks, c2), blkidx, valtbl, None) is None):
                        return reverse(cons([cap, fst, None], acc))
                    else:
                        return xa_air_sbb_chain(c2, nth(1, jn), blocks, blkidx, pred_cnt, valtbl, cf3, map_put(seen, cid, True), al_wrap((rem - 1)), cons([cap, fst, jn], acc))

# Add all defs from instruction list `is` into set `m`.
# local
def xa_air_sbb_add_defs(is_, m):
    if (is_ is None):
        return m
    else:
        ds = xa_air_inst_dsts(head(is_))
        return xa_air_sbb_add_defs(tail(is_), (map_put(m, xa_air_v_dst_name(head(ds)), True) if pairp(ds) else m))

# Collect internal block IDs (`F_j`, intermediate `J_j`, and bypassed `C_{j+1}`/`G_{j+1}`/`pwf-cold` blocks strictly
# before `J_k`) and internal defined SSA vars of chain `ch`.
# local
def xa_air_sbb_add_cold(blk, blkidx, bset, depth: int):
    if ((depth <= 0) or (blk is None)):
        return bset
    else:
        id = xa_air_blk_id(blk)
        if (id in bset):
            return bset
        else:
            b1 = map_put(bset, id, True)
            tm = xa_air_blk_term(blk)
            op = ("" if (tm is None) else str(xa_air_term_op(tm)))
            tas = (None if (tm is None) else xa_air_term_args(tm))
            if ((al_equal(op, "jump") or al_equal(op, "br")) and pairp(tas)):
                return xa_air_sbb_add_cold_refs(tas, blkidx, b1, al_wrap((depth - 1)))
            else:
                return b1

# local
def xa_air_sbb_add_cold_refs(tas, blkidx, bset, depth: int):
    if (tas is None):
        return bset
    else:
        a = head(tas)
        tid = (blkidx.get(xa_air_v_op_arg1(a)) if al_eq(xa_air_v_op_tag(a), sym("blk-ref")) else None)
        return xa_air_sbb_add_cold_refs(tail(tas), blkidx, (bset if ((tid is None) or (tid in bset)) else map_put(bset, tid, True)), depth)

# local
def xa_air_sbb_chain_sets(ch, blocks, blkidx, bset, dset, first_p):
    if (ch is None):
        return cons(bset, dset)
    else:
        e = head(ch)
        cap = nth(0, e)
        fst = nth(1, e)
        jn = nth(2, e)
        b1 = map_put(bset, cap[5], True)
        d0 = map_put(map_put(map_put(dset, fst[6], True), cap[7], True), cap[8], True)
        d0b = (d0 if al_truthy(first_p) else map_put(map_put(d0, cap[2], True), cap[3], True))
        d1 = xa_air_sbb_add_defs(fst[0], d0b)
        if ((jn is None) or (tail(ch) is None)):
            return xa_air_sbb_chain_sets(tail(ch), blocks, blkidx, b1, d1, None)
        else:
            jid = nth(0, jn)
            jblk = al_vec_ref(blocks, jid)
            jtm = xa_air_blk_term(jblk)
            jtas = (None if (jtm is None) else xa_air_term_args(jtm))
            pwf_id = (
                blkidx.get(xa_air_v_op_arg1(nth(1, jtas)))
                if (al_equal(str(xa_air_term_op(jtm)), "br") and
                    al_num_eq(xa_list_len(jtas), 3) and
                    al_eq(xa_air_v_op_tag(nth(1, jtas)), sym("blk-ref")))
                else None
            )
            c2 = nth(0, head(tail(ch)))
            c2id = c2[0]
            g2id = blkidx.get(c2[6])
            b2 = map_put(map_put(b1, jid, True), c2id, True)
            b3 = (b2 if (g2id is None) else map_put(b2, g2id, True))
            b4 = (b3 if (pwf_id is None) else xa_air_sbb_add_cold(al_vec_ref(blocks, pwf_id), blkidx, b3, 2))
            peq = nth(4, jn)
            pnm = nth(5, jn)
            d1b = map_put(d1, nth(1, jn), True)
            d1c = (d1b if (pnm is None) else map_put(d1b, pnm, True))
            d2 = xa_air_sbb_add_defs(nth(2, jn), (d1c if (peq is None) else map_put(d1c, peq, True)))
            return xa_air_sbb_chain_sets(tail(ch), blocks, blkidx, b4, d2, None)

# Clone instruction list `is` with fresh `valtbl`-checked destination names and operand map `vm`; returns `(list rev-insts vm1 taken1)`.
# local
def xa_air_sbb_clone_insts(is_, pfx, vm, valtbl, taken, acc):
    if (is_ is None):
        return [acc, vm, taken]
    else:
        ins = head(is_)
        ds = xa_air_inst_dsts(ins)
        nargs = xa_air_opt_subst_ops(xa_air_inst_args(ins), vm, None)
        has_d = (pairp(ds) and al_bool((tail(ds) is None)))
        onm = (xa_air_v_dst_name(head(ds)) if al_truthy(has_d) else None)
        nnm = (xa_air_opt_loop_fresh_blk((pfx + onm), "_", 0, valtbl, taken) if al_truthy(has_d) else None)
        tk1 = (map_put(taken, nnm, True) if al_truthy(has_d) else taken)
        nds = ([[nnm, xa_air_v_dst_type(head(ds))]] if al_truthy(has_d) else ds)
        nins = xa_air_mk_inst(
            nds,
            xa_air_inst_op(ins),
            nargs,
            xa_air_inst_facts(ins),
            xa_air_inst_src(ins),
            xa_air_inst_attrs(ins)
        )
        return xa_air_sbb_clone_insts(tail(is_), pfx, (map_put(vm, onm, [sym("var"), nnm]) if al_truthy(has_d) else vm), valtbl, tk1, cons(nins, acc))

# Build fused block instructions for chain `ch` using base `(sb, ln)` and byte offset `off`; returns `(vec rev-insts off need last-term taken)`.
# local
def xa_air_sbb_build_body(ch, sb, ln, off: int, need: int, pfx, vm, valtbl, taken, acc):
    e = head(ch)
    cap = nth(0, e)
    fst = nth(1, e)
    jn = nth(2, e)
    cl1 = xa_air_sbb_clone_insts(fst[0], pfx, vm, valtbl, taken, acc)
    vm1 = nth(1, cl1)
    tk1 = nth(2, cl1)
    sx = fst[1]
    sxa = xa_air_inst_args(sx)
    vop = head(xa_air_opt_subst_ops([nth(5, sxa)], vm1, None))
    nsx = xa_air_mk_inst(
        None,
        "l.storex",
        [
            nth(0, sxa),
            [sym("var"), sb],
            [sym("var"), ln],
            [sym("imm-i"), 1],
            [sym("imm-i"), al_wrap((19 + off))],
            vop
        ],
        xa_air_inst_facts(sx),
        xa_air_inst_src(sx),
        xa_air_inst_attrs(sx)
    )
    a = cap[4]
    w = fst[2]
    need1 = (lambda c: (c if (c > need) else need))(al_wrap((off + a)))
    off1 = al_wrap((off + w))
    acc1 = cons(nsx, nth(0, cl1))
    if (tail(ch) is None):
        ln_end = xa_air_opt_loop_fresh_blk((pfx + "ln_end"), "_", 0, valtbl, tk1)
        tk2 = map_put(tk1, ln_end, True)
        iad = xa_air_mk_inst(
            [[ln_end, "i64"]],
            "l.add",
            [[sym("var"), ln], [sym("imm-i"), off1]],
            None,
            None,
            None
        )
        ist = xa_air_mk_inst(
            None,
            "l.store",
            [[sym("imm-type"), "i64"], [sym("var"), sb], [sym("imm-i"), 3], [sym("var"), ln_end]],
            None,
            None,
            None
        )
        ltm = fst[5]
        jref = head(xa_air_term_args(ltm))
        njargs = xa_air_opt_subst_ops(xa_air_v_op_arg2(jref), vm1, None)
        ntm = xa_air_mk_term(
            "jump",
            [[sym("blk-ref"), xa_air_v_op_arg1(jref), njargs]],
            xa_air_term_src(ltm),
            xa_air_term_attrs(ltm)
        )
        return [cons(ist, cons(iad, acc1)), off1, need1, ntm, tk2]
    else:
        vm2 = map_put(vm1, nth(1, jn), [sym("var"), sb])
        cl2 = xa_air_sbb_clone_insts(nth(2, jn), pfx, vm2, valtbl, tk1, acc1)
        return xa_air_sbb_build_body(tail(ch), sb, ln, off1, need1, pfx, nth(1, cl2), valtbl, nth(2, cl2), nth(0, cl2))

# Walk blocks `b..nb-1`, fusing every qualifying `strbuf-push-*!` chain of length >= 2.
# local
def xa_air_sbb_scan(blocks: list[Any], b: int, nb: int, blkidx, pred_cnt, valtbl, taken, skip_m, edits, extra, seq: int):
    if (b >= nb):
        return [edits, reverse(extra)]
    elif (b in skip_m):
        return xa_air_sbb_scan(blocks, al_wrap((b + 1)), nb, blkidx, pred_cnt, valtbl, taken, skip_m, edits, extra, seq)
    else:
        ch = xa_air_sbb_chain(b, None, blocks, blkidx, pred_cnt, valtbl, None, {}, 16, None)
        if (xa_list_len(ch) < 2):
            return xa_air_sbb_scan(blocks, al_wrap((b + 1)), nb, blkidx, pred_cnt, valtbl, taken, skip_m, edits, extra, seq)
        else:
            last_jid = (nth(1, head(reverse(ch))))[3]
            sets = xa_air_sbb_chain_sets(ch, blocks, blkidx, map_put({}, b, True), {}, True)
            bset = map_del(head(sets), last_jid)
            if (not al_truthy(xa_air_sbb_no_escape_p(blocks, 0, nb, bset, tail(sets)))):
                return xa_air_sbb_scan(blocks, al_wrap((b + 1)), nb, blkidx, pred_cnt, valtbl, taken, skip_m, edits, extra, seq)
            else:
                c0 = nth(0, head(ch))
                sb = c0[1]
                ln = c0[2]
                cp = c0[3]
                cblk = al_vec_ref(blocks, b)
                cinsts = xa_air_blk_insts(cblk)
                pfx = (xa_air_opt_loop_fresh_blk("sbb", "_", seq, valtbl, taken) + "_")
                bf_nm = xa_air_opt_loop_fresh_blk("sbb_f", "", seq, blkidx, taken)
                bs_nm = xa_air_opt_loop_fresh_blk("sbb_s", "", seq, blkidx, map_put(taken, bf_nm, True))
                tk2 = map_put(map_put(taken, bf_nm, True), bs_nm, True)
                bd = xa_air_sbb_build_body(ch, sb, ln, 0, 0, pfx, {}, valtbl, tk2, None)
                need = bd[2]
                tk3 = bd[4]
                le_nm = xa_air_opt_loop_fresh_blk((pfx + "le"), "_", 0, valtbl, tk3)
                rm_nm = xa_air_opt_loop_fresh_blk((pfx + "rm"), "_", 0, valtbl, map_put(tk3, le_nm, True))
                ok_nm = xa_air_opt_loop_fresh_blk(
                    (pfx + "ok"),
                    "_",
                    0,
                    valtbl,
                    map_put(map_put(tk3, le_nm, True), rm_nm, True)
                )
                c1_nm = xa_air_opt_loop_fresh_blk(
                    "sbb_c",
                    "",
                    seq,
                    blkidx,
                    map_put(map_put(map_put(tk3, le_nm, True), rm_nm, True), ok_nm, True)
                )
                tk4 = map_put(map_put(map_put(map_put(tk3, le_nm, True), rm_nm, True), ok_nm, True), c1_nm, True)
                nc_insts = xa_air_list_to_vec(
                    [
                        cinsts[0],
                        cinsts[1],
                        xa_air_mk_inst([[le_nm, "b1"]], "l.ule", [[sym("var"), ln], [sym("var"), cp]], None, None, None)
                    ]
                )
                nc_blk = xa_air_mk_blk(
                    b,
                    xa_air_blk_name(cblk),
                    xa_air_blk_params(cblk),
                    nc_insts,
                    xa_air_mk_term(
                        "br",
                        [[sym("var"), le_nm], [sym("blk-ref"), c1_nm, None], [sym("blk-ref"), bs_nm, None]],
                        None,
                        None
                    ),
                    xa_air_blk_attrs(cblk)
                )
                c1_blk = xa_air_mk_blk(
                    -1,
                    c1_nm,
                    None,
                    xa_air_list_to_vec(
                        [
                            xa_air_mk_inst([[rm_nm, "i64"]], "l.sub", [[sym("var"), cp], [sym("var"), ln]], None, None, None),
                            xa_air_mk_inst(
                                [[ok_nm, "b1"]],
                                "l.ule",
                                [[sym("imm-i"), need], [sym("var"), rm_nm]],
                                None,
                                None,
                                None
                            )
                        ]
                    ),
                    xa_air_mk_term(
                        "br",
                        [[sym("var"), ok_nm], [sym("blk-ref"), bf_nm, None], [sym("blk-ref"), bs_nm, None]],
                        None,
                        None
                    ),
                    None
                )
                bf_blk = xa_air_mk_blk(-1, bf_nm, None, xa_air_list_to_vec(reverse(bd[0])), bd[3], None)
                bs_blk = xa_air_mk_blk(
                    -1,
                    bs_nm,
                    None,
                    xa_air_list_to_vec([cinsts[2], cinsts[3]]),
                    xa_air_blk_term(cblk),
                    ["cold"]
                )
                skip1 = xa_air_sbb_mark_chain(ch, skip_m)
                return xa_air_sbb_scan(blocks, al_wrap((b + 1)), nb, blkidx, pred_cnt, valtbl, tk4, skip1, map_put(edits, b, nc_blk), cons(bs_blk, cons(bf_blk, cons(c1_blk, extra))), al_wrap((seq + 1)))

# local
def xa_air_sbb_mark_chain(ch, m):
    if (ch is None):
        return m
    else:
        return xa_air_sbb_mark_chain(tail(ch), map_put(m, (nth(0, head(ch)))[0], True))

# Public entry: Coalesce straight-line `strbuf-push-*!` chains on `-O2` functions.
def xa_air_opt_sb_batch_fn(fn):
    attrs = xa_air_fn_attrs(fn)
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    if ((nb < 6) or
        al_truthy(xa_air_v_has_attr_p(attrs, "opt-size")) or
        (not al_truthy(xa_air_opt_loop_enabled_p(fn)))):
        return xa_air_opt_sar3_cancel_fn(fn)
    else:
        blkidx = xa_air_fn_blkidx(fn)
        valtbl = xa_air_fn_valtbl(fn)
        pred_cnt = xa_air_opt_l_dp_pred_counts(blocks, 0, nb, blkidx, {})
        res = xa_air_sbb_scan(blocks, 0, nb, blkidx, pred_cnt, valtbl, {}, {}, {}, None, 0)
        edits = nth(0, res)
        extra = nth(1, res)
        if (extra is None):
            return xa_air_opt_sar3_cancel_fn(fn)
        else:
            merged = xa_air_opt_h_merge_blks(blocks, 0, nb, edits, None)
            return xa_air_opt_sar3_cancel_fn(xa_air_opt_dce_fn(xa_air_opt_rebuild_fn(fn, xa_air_opt_l_append_blks(merged, 0, nb, extra, None))))

# Pure zero-alloc zero-fuel read-only runtime callees safe inside read-only PWF/PTW helpers (`ro-fns`).
def xa_air_pwf_ro_rt_ok_p(rtn):
    return (
        al_or(
            string_eq_at(rtn, 0, "rt_err_"),
            lambda: al_or(
                string_eq_at(rtn, 0, "rt_prim_oob"),
                lambda: al_or(
                    string_eq_at(rtn, 0, "rt_w1d_err_"),
                    lambda: (
                        al_equal(rtn, "rt_sb_stack_err") or
                        (
                            al_equal(rtn, "rt_b_u8_vec_ref") or
                            (
                                al_equal(rtn, "rt_b_i32_vec_ref") or
                                (
                                    al_equal(rtn, "rt_b_u8_vec_u16_at") or
                                    (
                                        al_equal(rtn, "rt_b_u8_vec_u32_at") or
                                        (
                                            al_equal(rtn, "rt_b_u8_vec_u56_at") or
                                            (
                                                al_equal(rtn, "rt_b_u8_vec_len") or
                                                (
                                                    al_equal(rtn, "rt_b_i32_vec_len") or
                                                    (
                                                        al_equal(rtn, "rt_b_i64_vec_len") or
                                                        (al_equal(rtn, "rt_b_f64_vec_len") or al_equal(rtn, "rt_b_f32_vec_len"))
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
        if stringp(rtn)
        else None
    )

# Scan block instructions for strict zero-store zero-alloc read-only purity; returns `(ok . callees)`.
def xa_air_pwf_ro_scan_insts(insts, i, n, cs):
    if (i >= n):
        return cons(True, cs)
    else:
        ins = xa_air_v_inst_at(insts, i)
        op = xa_air_pwf_op(ins)
        args = xa_air_inst_args(ins)
        if al_truthy(xa_air_pwf_ro_op_p(op)):
            return xa_air_pwf_ro_scan_insts(insts, al_wrap((i + 1)), n, cs)
        elif (al_equal(op, "call.rt") and
            pairp(args) and
            al_truthy(xa_air_pwf_ro_rt_ok_p(xa_air_v_callee_name(args)))):
            return xa_air_pwf_ro_scan_insts(insts, al_wrap((i + 1)), n, cs)
        elif (al_equal(op, "call") and pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym"))):
            return xa_air_pwf_ro_scan_insts(insts, al_wrap((i + 1)), n, cons(str(xa_air_v_op_arg1(head(args))), cs))
        else:
            return cons(None, None)

# Scan all blocks of a function for zero-store zero-alloc read-only purity; returns `(ok . callees)`.
def xa_air_pwf_ro_scan_blks(blocks, b, nb, cs):
    if (b >= nb):
        return cons(True, cs)
    else:
        blk = al_vec_ref(blocks, b)
        term = xa_air_blk_term(blk)
        top = ("" if (term is None) else str(xa_air_term_op(term)))
        targs = (None if (term is None) else xa_air_term_args(term))
        if al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")):
            return cons(None, None)
        else:
            ir = xa_air_pwf_ro_scan_insts(xa_air_blk_insts(blk), 0, xa_air_v_ninsts(xa_air_blk_insts(blk)), cs)
            if (not al_truthy(head(ir))):
                return cons(None, None)
            elif (al_equal(top, "jump") or
                al_equal(top, "br") or
                al_equal(top, "switch") or
                al_equal(top, "ret") or
                al_equal(top, "trap") or
                al_equal(top, "unreachable")):
                return xa_air_pwf_ro_scan_blks(blocks, al_wrap((b + 1)), nb, tail(ir))
            elif (al_equal(top, "tailcall") and
                pairp(targs) and
                al_eq(xa_air_v_op_tag(head(targs)), sym("imm-sym"))):
                return xa_air_pwf_ro_scan_blks(blocks, al_wrap((b + 1)), nb, cons(str(xa_air_v_op_arg1(head(targs))), tail(ir)))
            else:
                return cons(None, None)

# Collect candidate read-only functions mapping `name -> callee-list` (excluding `"acr-preempt"`).
def xa_air_pwf_ro_cands(fns, acc):
    if (fns is None):
        return acc
    else:
        fn = head(fns)
        blks = xa_air_fn_blocks(fn)
        nb = (al_len(blks) if vecp(blks) else 0)
        ok0 = (
            al_bool((nb > 0)) and
            al_bool((not al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "acr-preempt"))))
        )
        sr = (xa_air_pwf_ro_scan_blks(blks, 0, nb, None) if al_truthy(ok0) else cons(None, None))
        return xa_air_pwf_ro_cands(tail(fns), (map_put(acc, str(xa_air_fn_name(fn)), tail(sr)) if al_truthy(head(sr)) else acc))

# True when every callee name in `cs` is present in candidate map `m`.
def xa_air_pwf_ro_cs_in_p(cs, m):
    if (cs is None):
        return True
    elif (not (head(cs) in m)):
        return None
    else:
        return xa_air_pwf_ro_cs_in_p(tail(cs), m)

# Single pruning round of the read-only callee greatest fixed point; returns `(m1 . changed)`.
def xa_air_pwf_ro_prune(ks, m, chg):
    if (ks is None):
        return cons(m, chg)
    else:
        nm = head(ks)
        if al_truthy(xa_air_pwf_ro_cs_in_p(m.get(nm), m)):
            return xa_air_pwf_ro_prune(tail(ks), m, chg)
        else:
            return xa_air_pwf_ro_prune(tail(ks), map_del(m, nm), True)

# Compute the transitive greatest fixed point of strictly read-only zero-alloc zero-store functions.
def xa_air_pwf_ro_fns_gfp(fns):
    return xa_air_pwf_ro_gfp_loop(xa_air_pwf_ro_cands(fns, {}), 16)

# Iterate read-only candidate pruning until convergence (bounded to `rounds`, dropping all if unclosed).
def xa_air_pwf_ro_gfp_loop(m, rounds):
    if (rounds <= 0):
        return {}
    else:
        pr = xa_air_pwf_ro_prune(map_keys(m), m, None)
        if al_truthy(tail(pr)):
            return xa_air_pwf_ro_gfp_loop(head(pr), al_wrap((rounds - 1)))
        else:
            return head(pr)

# Record caller `vps` param indices passed into any required `cplist` slot of a single call's `cargs`.
def xa_air_ptw_mark_cargs(cplist, cargs, vps, used):
    if (cplist is None):
        return used
    else:
        ca = nth(head(head(cplist)), cargs)
        cv = (None if (ca is None) else xa_air_pwf_var(ca))
        return xa_air_ptw_mark_cargs(tail(cplist), cargs, vps, xa_air_ptw_mark_vp(vps, cv, used))

# Mark matching `(pidx . pnm)` entry in `vps` when `cv` equals `pnm`.
def xa_air_ptw_mark_vp(vps, cv, used):
    if ((vps is None) or (cv is None)):
        return used
    elif al_equal(tail(head(vps)), cv):
        return map_put(used, head(head(vps)), True)
    else:
        return xa_air_ptw_mark_vp(tail(vps), cv, used)

# Collect caller `vps` param indices forwarded to any candidate callee's required `plist` slots.
def xa_air_ptw_caller_used(cs, cands, vps, used):
    if (cs is None):
        return used
    else:
        c = head(cs)
        cr = cands.get(head(tail(c)))
        return xa_air_ptw_caller_used(tail(cs), cands, vps, (used if (cr is None) else xa_air_ptw_mark_cargs(cr[1], tail(tail(c)), vps, used)))

# Filter `vps` in original parameter order to entries whose index is present in `used`.
def xa_air_ptw_filter_vps(vps, used, acc):
    if (vps is None):
        return reverse(acc)
    else:
        return xa_air_ptw_filter_vps(tail(vps), used, (cons(head(vps), acc) if (head(head(vps)) in used) else acc))

# Infer minimal required writable `plist` for a caller when `sites` is empty, avoiding false checks on read-only params.
def xa_air_ptw_infer_caller_pl(cs, cands, vps, pl0, sites, nnp):
    if (pairp(sites) or (not pairp(tail(vps)))):
        if ((nnp > xa_list_len(pl0)) and (xa_list_len(vps) >= nnp)):
            return vps
        else:
            return pl0
    else:
        sub = xa_air_ptw_filter_vps(vps, xa_air_ptw_caller_used(cs, cands, vps, {}), None)
        if pairp(sub):
            return sub
        elif ((nnp > xa_list_len(pl0)) and (xa_list_len(vps) >= nnp)):
            return vps
        else:
            return pl0

# Propagate `ref:`/`lbv:` on single-pred params (`bps` = nil) or loop-invariant header params (`bps` = back-edge preds).
def xa_air_opt_dp_bind_rel(params, ea, j: int, bps, tname, blocks, pm0, pm):
    if ((params is None) or (ea is None)):
        return pm
    else:
        pn = xa_air_v_param_name(head(params))
        a = head(ea)
        ok = (
            (
                (True if (bps is None) else xa_air_opt_dp_all_be_id_p(bps, j, pn, tname, blocks))
                if al_eq(xa_air_v_op_tag(a), sym("var"))
                else None
            )
            if al_equal(str(xa_air_v_param_type(head(params))), "val")
            else None
        )
        av = (xa_air_v_op_arg1(a) if al_truthy(ok) else None)
        pm1 = (pm if (av is None) else map_put(pm, ("ref:" + pn), xa_air_opt_dp_ref_get(av, pm0)))
        lbv = (None if (av is None) else pm0.get(("lbv:" + av)))
        pm2 = (pm1 if (lbv is None) else map_put(pm1, ("lbv:" + pn), lbv))
        return xa_air_opt_dp_bind_rel(tail(params), tail(ea), al_wrap((j + 1)), bps, tname, blocks, pm0, pm2)

# True when every back-edge pred in `bps` passes `(var pn)` unchanged at param index `j` of `tname`.
# local
def xa_air_opt_dp_all_be_id_p(bps, j: int, pn, tname, blocks):
    if (bps is None):
        return True
    else:
        ea = xa_air_opt_dp_pred_eargs(head(bps), tname, blocks)
        return (
            (
                (
                    xa_air_opt_dp_all_be_id_p(tail(bps), j, pn, tname, blocks)
                    if al_equal(nth(j, ea), [sym("var"), pn])
                    else None
                )
                if (j < xa_list_len(ea))
                else None
            )
            if pairp(ea)
            else None
        )

