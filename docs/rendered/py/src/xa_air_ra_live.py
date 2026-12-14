# [Alien pure view (python) | 234 fns, 0 structs | 0 effectful]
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
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Extracts all vreg IDs from a MIR operand list for per-block use/def scanning.
def xa_air_ra_liv_opnds_vids(opnds, acc):
    if (opnds is None):
        return acc
    else:
        return xa_air_ra_liv_opnds_vids(tail(opnds), cons(head(opnds)[1], acc))

# Records upward-exposed uses directly from MIR use operands without allocating an intermediate vid list.
def xa_air_ra_liv_scan_use_opnds(opnds, def_m, use_m, use_acc):
    if (opnds is None):
        return cons(use_m, use_acc)
    else:
        v = head(opnds)[1]
        if ((not (v in def_m)) and (not (v in use_m))):
            return xa_air_ra_liv_scan_use_opnds(tail(opnds), def_m, map_put(use_m, v, True), cons(v, use_acc))
        else:
            return xa_air_ra_liv_scan_use_opnds(tail(opnds), def_m, use_m, use_acc)

# Records block definitions directly from MIR def operands without allocating an intermediate vid list.
def xa_air_ra_liv_scan_def_opnds(opnds, def_m, def_acc):
    if (opnds is None):
        return cons(def_m, def_acc)
    else:
        v = head(opnds)[1]
        if (not (v in def_m)):
            return xa_air_ra_liv_scan_def_opnds(tail(opnds), map_put(def_m, v, True), cons(v, def_acc))
        else:
            return xa_air_ra_liv_scan_def_opnds(tail(opnds), def_m, def_acc)

# Computes a block's sorted `(use-set . def-set)` summary by scanning its MIR instructions forward.
def xa_air_ra_liv_blk_ud_insts(minsts, i, n, use_m, def_m, use_acc, def_acc):
    if (i >= n):
        return cons(xa_air_ra_iset_from_list(use_acc), xa_air_ra_iset_from_list(def_acc))
    else:
        mi = al_vec_ref(minsts, i)
        r1 = xa_air_ra_liv_scan_use_opnds(mi[1], def_m, use_m, use_acc)
        r2 = xa_air_ra_liv_scan_def_opnds(mi[2], def_m, def_acc)
        return xa_air_ra_liv_blk_ud_insts(minsts, al_wrap((i + 1)), n, head(r1), head(r2), tail(r1), tail(r2))

# Prepends the use operands of `opnds` not defined earlier in the block (`defs`, a plain list) to `acc`.
def xa_air_ra_liv_small_uses(opnds, defs, acc):
    if (opnds is None):
        return acc
    else:
        v = head(opnds)[1]
        return xa_air_ra_liv_small_uses(tail(opnds), defs, (acc if al_truthy(xa_air_l_dual_has_ix_p(v, defs)) else cons(v, acc)))

# Small-block form of xa-air-ra-liv-blk-ud-insts with plain lists for the def set (a short block's linear membership
# test beats map updates); the final sorted sets are identical.
def xa_air_ra_liv_small_ud_insts(minsts, i, n, use_acc, def_acc):
    if (i >= n):
        return cons(xa_air_ra_iset_from_list(use_acc), xa_air_ra_iset_from_list(def_acc))
    else:
        mi = al_vec_ref(minsts, i)
        return xa_air_ra_liv_small_ud_insts(minsts, al_wrap((i + 1)), n, xa_air_ra_liv_small_uses(mi[1], def_acc, use_acc), xa_air_ra_liv_opnds_vids(mi[2], def_acc))

# Bitset form of xa-air-ra-liv-scan-use-opnds over vreg ids `0..lim-1` (`use-s` / `def-s`: block sets, see
# xa-air-ra-bset-has); returns `(use-s . use-acc)`, or nil at an operand id that is not a fixnum in range.
def xa_air_ra_liv_bs_scan_uses(opnds, lim, def_s, use_s, use_acc):
    if (opnds is None):
        return cons(use_s, use_acc)
    else:
        v = head(opnds)[1]
        if ((not numberp(v)) or (v < 0) or (v >= lim)):
            return None
        elif (al_truthy(xa_air_ra_bset_has(def_s, v)) or al_truthy(xa_air_ra_bset_has(use_s, v))):
            return xa_air_ra_liv_bs_scan_uses(tail(opnds), lim, def_s, use_s, use_acc)
        else:
            return xa_air_ra_liv_bs_scan_uses(tail(opnds), lim, def_s, xa_air_ra_bset_add(use_s, v), cons(v, use_acc))

# Bitset form of xa-air-ra-liv-scan-def-opnds; returns `(def-s . def-acc)`, or nil at an out-of-range operand id.
def xa_air_ra_liv_bs_scan_defs(opnds, lim, def_s, def_acc):
    if (opnds is None):
        return cons(def_s, def_acc)
    else:
        v = head(opnds)[1]
        if ((not numberp(v)) or (v < 0) or (v >= lim)):
            return None
        elif al_truthy(xa_air_ra_bset_has(def_s, v)):
            return xa_air_ra_liv_bs_scan_defs(tail(opnds), lim, def_s, def_acc)
        else:
            return xa_air_ra_liv_bs_scan_defs(tail(opnds), lim, xa_air_ra_bset_add(def_s, v), cons(v, def_acc))

# Bitset form of xa-air-ra-liv-blk-ud-insts (a set update copies lim/32 words instead of a map path); nil when an
# operand id falls outside `0..lim-1`.
def xa_air_ra_liv_bs_ud_insts(minsts, i, n, lim, use_s, def_s, use_acc, def_acc):
    if (i >= n):
        return cons(xa_air_ra_iset_from_list(use_acc), xa_air_ra_iset_from_list(def_acc))
    else:
        mi = al_vec_ref(minsts, i)
        r1 = xa_air_ra_liv_bs_scan_uses(mi[1], lim, def_s, use_s, use_acc)
        if (r1 is None):
            return None
        else:
            r2 = xa_air_ra_liv_bs_scan_defs(mi[2], lim, def_s, def_acc)
            if (r2 is None):
                return None
            else:
                return xa_air_ra_liv_bs_ud_insts(minsts, al_wrap((i + 1)), n, lim, head(r1), head(r2), tail(r1), tail(r2))

# A block's sorted `(use-set . def-set)`: lists for blocks of at most 12 instructions, beyond them block sets over the
# vreg ids `0..lim-1` when `lim` is positive and every operand id is in range, else maps.
def xa_air_ra_liv_blk_ud(minsts, lim):
    n = al_len(minsts)
    if (n <= 12):
        return xa_air_ra_liv_small_ud_insts(minsts, 0, n, None, None)
    else:
        r = (
            xa_air_ra_liv_bs_ud_insts(minsts, 0, n, lim, xa_air_ra_bset_new(lim), xa_air_ra_bset_new(lim), None, None)
            if (lim > 0)
            else None
        )
        if (r is None):
            return xa_air_ra_liv_blk_ud_insts(minsts, 0, n, {}, {}, None, None)
        else:
            return r

# Collects source vreg IDs read by outgoing SSA edge copies on a single CFG edge.
def xa_air_ra_liv_ec_srcs(pairs, acc):
    if (pairs is None):
        return acc
    else:
        return xa_air_ra_liv_ec_srcs(tail(pairs), cons(tail(head(pairs)), acc))

# Value of integer key `k` in association list `al`, or nil.
def xa_air_ra_alist_get_int(k, al):
    if (al is None):
        return None
    elif al_num_eq(head(head(al)), k):
        return tail(head(al))
    else:
        return xa_air_ra_alist_get_int(k, tail(al))

# Association list `al` with integer key `k` bound to `v` (an existing binding is replaced where it stands).
def xa_air_ra_alist_put_int(k, v, al, acc):
    if (al is None):
        return cons(cons(k, v), reverse(acc))
    elif al_num_eq(head(head(al)), k):
        return xa_rev_prepend(acc, cons(cons(k, v), tail(al)))
    else:
        return xa_air_ra_alist_put_int(k, v, tail(al), cons(head(al), acc))

# Builds a per-successor association list of sorted edge-copy source vreg sets for a block (a block has few
# successors, so a list beats a map).
def xa_air_ra_liv_ec_map_loop(ecs, ec_map):
    if (ecs is None):
        return ec_map
    else:
        e = head(ecs)
        sbid = nth(0, e)
        srcs = xa_air_ra_iset_from_list(xa_air_ra_liv_ec_srcs(nth(1, e), None))
        prev = xa_air_ra_alist_get_int(sbid, ec_map)
        merged = (srcs if (prev is None) else xa_air_ra_iset_union(prev, srcs))
        return xa_air_ra_liv_ec_map_loop(tail(ecs), xa_air_ra_alist_put_int(sbid, merged, ec_map, None))

# Total length of the successor lists of blocks `i..n-1`: an upper bound on the predecessor entries.
def xa_air_ra_lp_nsucc(blks, i, n, acc):
    if (i >= n):
        return acc
    else:
        return xa_air_ra_lp_nsucc(blks, al_wrap((i + 1)), n, al_wrap((acc + xa_list_len((al_vec_ref(blks, i))[5]))))

# Counts block `b1 - 1` once in `pv[s]` for each in-range successor `s` of `succs`.
# local
# !unique: pv: !i64-vec, -> !i64-vec
def xa_air_ra_lp_count_succs(succs, b1, n, pv: list[int]) -> list[int]:
    if (succs is None):
        return pv
    else:
        s = head(succs)
        if ((s >= 0) and (s < n) and (not al_num_eq(al_vec_ref(pv, al_wrap((n + s))), b1))):
            return xa_air_ra_lp_count_succs(tail(succs), b1, n, i64_vec_set(i64_vec_set(pv, s, al_wrap((al_vec_ref(pv, s) + 1))), al_wrap((n + s)), b1))
        else:
            return xa_air_ra_lp_count_succs(tail(succs), b1, n, pv)

# Predecessor counts from the successor lists of blocks `i..n-1`.
# local
# !unique: pv: !i64-vec, -> !i64-vec
def xa_air_ra_lp_count(blks, i, n, pv: list[int]) -> list[int]:
    if (i >= n):
        return pv
    else:
        return xa_air_ra_lp_count(blks, al_wrap((i + 1)), n, xa_air_ra_lp_count_succs((al_vec_ref(blks, i))[5], al_wrap((i + 1)), n, pv))

# Replaces the counts of blocks `i..n-1` by their first entry index (`acc`: the running total), clearing the scratch.
# local
# !unique: pv: !i64-vec, -> !i64-vec
def xa_air_ra_lp_starts(pv: list[int], i, n, acc) -> list[int]:
    if (i >= n):
        return pv
    else:
        c = al_vec_ref(pv, i)
        return xa_air_ra_lp_starts(i64_vec_set(i64_vec_set(pv, i, acc), al_wrap((n + i)), 0), al_wrap((i + 1)), n, al_wrap((acc + c)))

# Appends block `b1 - 1` to the entries of each in-range successor `s` of `succs` (`pv[s]`: its next free entry).
# local
# !unique: pv: !i64-vec, -> !i64-vec
def xa_air_ra_lp_fill_succs(succs, b1, n, pv: list[int]) -> list[int]:
    if (succs is None):
        return pv
    else:
        s = head(succs)
        if ((s >= 0) and (s < n) and (not al_num_eq(al_vec_ref(pv, al_wrap((n + s))), b1))):
            k = al_vec_ref(pv, s)
            return xa_air_ra_lp_fill_succs(tail(succs), b1, n, i64_vec_set(
                i64_vec_set(
                    i64_vec_set(pv, al_wrap((al_wrap((2 * n)) + k)), al_wrap((b1 - 1))),
                    s,
                    al_wrap((k + 1))
                ),
                al_wrap((n + s)),
                b1
            ))
        else:
            return xa_air_ra_lp_fill_succs(tail(succs), b1, n, pv)

# Fills the predecessor entries from the successor lists of blocks `i..n-1`.
# local
# !unique: pv: !i64-vec, -> !i64-vec
def xa_air_ra_lp_fill(blks, i, n, pv: list[int]) -> list[int]:
    if (i >= n):
        return pv
    else:
        return xa_air_ra_lp_fill(blks, al_wrap((i + 1)), n, xa_air_ra_lp_fill_succs((al_vec_ref(blks, i))[5], al_wrap((i + 1)), n, pv))

# Prepends `(s . b)` for each in-range successor `s` of `succs` (block `b`) not already listed earlier in `succs`
# (`seen`: the successors emitted for `b` so far).
def xa_air_ra_lp_edges_succs(succs, b, n, seen, acc):
    if (succs is None):
        return acc
    else:
        s = head(succs)
        if ((s >= 0) and (s < n) and (not al_truthy(xa_air_l_dual_has_ix_p(s, seen)))):
            return xa_air_ra_lp_edges_succs(tail(succs), b, n, cons(s, seen), cons(cons(s, b), acc))
        else:
            return xa_air_ra_lp_edges_succs(tail(succs), b, n, seen, acc)

# The `(succ . pred)` CFG edges of blocks `i..n-1` in ascending predecessor order (reversed in `acc` until done).
def xa_air_ra_lp_edges(blks, i, n, acc):
    if (i >= n):
        return reverse(acc)
    else:
        return xa_air_ra_lp_edges(blks, al_wrap((i + 1)), n, xa_air_ra_lp_edges_succs((al_vec_ref(blks, i))[5], i, n, None, acc))

# Predecessors of the edges `es` (sorted by successor), in order, consed onto `tail`.
def xa_air_ra_lp_dat(es, acc, tail_2):
    if (es is None):
        return xa_rev_prepend(acc, tail_2)
    else:
        return xa_air_ra_lp_dat(tail(es), cons(tail(head(es)), acc), tail_2)

# Entry end offsets of blocks `s..n-1` from the edges `es` sorted by successor (`k`: the running end, `acc`: the reversed
# ends so far), consed onto `tail`.
def xa_air_ra_lp_ends(es, s, n, k, acc, tail_2):
    if (s >= n):
        return xa_rev_prepend(acc, tail_2)
    elif (pairp(es) and al_num_eq(head(head(es)), s)):
        return xa_air_ra_lp_ends(tail(es), s, n, al_wrap((k + 1)), acc, tail_2)
    else:
        return xa_air_ra_lp_ends(es, al_wrap((s + 1)), n, k, cons(k, acc), tail_2)

# Predecessor table of the `n` blocks of `blks` (see the section comment).
def xa_air_ra_liv_preds_pv(blks, n):
    nsucc = xa_air_ra_lp_nsucc(blks, 0, n, 0)
    if ((nsucc > 6) and (al_wrap((al_wrap((2 * n)) + nsucc)) <= 4000)):
        return xa_air_ra_lp_fill(blks, 0, n, xa_air_ra_lp_starts(xa_air_ra_lp_count(blks, 0, n, ([0] * (al_wrap((al_wrap((2 * n)) + nsucc))))), 0, n, 0))
    else:
        es = xa_air_ra_sort_car(xa_air_ra_lp_edges(blks, 0, n, None))
        return list(xa_air_ra_lp_ends(es, 0, n, 0, None, xa_air_ra_pa_rep(0, n, xa_air_ra_lp_dat(es, None, None))))

# Index (relative to `2 * nblks`) of the first predecessor entry of block `b` in table `pv`.
def xa_air_ra_lp_start(pv, b):
    if al_num_eq(b, 0):
        return 0
    else:
        return al_vec_ref(pv, al_wrap((b - 1)))

# In-place fill of a fresh block-set word vector with the blocks of `bs` (the word form of xa-air-ra-bset-add).
# local
# !unique: w: !i64-vec, -> !i64-vec
def xa_air_ra_bset_fill(bs, w: list[int]) -> list[int]:
    if (bs is None):
        return w
    else:
        b = head(bs)
        k = (b >> 5)
        return xa_air_ra_bset_fill(tail(bs), i64_vec_set(w, k, (al_vec_ref(w, k) | al_wrap((1 << ((b & 31) & 63))))))

# Persistent block-indexed arrays of the general liveness solver: a vector of 32-slot chunk vectors, so an update
# copies one chunk and the chunk vector instead of a map path. `n` nil entries, all chunks sharing one empty chunk.
def xa_air_ra_pa_new(n):
    return xa_air_list_to_vec(xa_air_ra_pa_rep(xa_air_list_to_vec(xa_air_w13b_n_nils(32, None)), (al_wrap((n + 31)) >> 5), None))

# `k` copies of `x` consed onto `acc`.
def xa_air_ra_pa_rep(x, k, acc):
    if (k <= 0):
        return acc
    else:
        return xa_air_ra_pa_rep(x, al_wrap((k - 1)), cons(x, acc))

# Entry `i` of persistent array `pa`.
def xa_air_ra_pa_ref(pa, i):
    return al_vec_ref(al_vec_ref(pa, (i >> 5)), (i & 31))

# Persistent array `pa` with entry `i` set to `v`.
def xa_air_ra_pa_set(pa, i, v):
    c = (i >> 5)
    return vec_set(pa, c, vec_set(al_vec_ref(pa, c), (i & 31), v))

# Block-indexed vector of the entries `[i, n)` of persistent array `pa`.
def xa_air_ra_pa_to_vec(pa, i, n, acc):
    if (i >= n):
        return xa_air_list_to_vec(reverse(acc))
    else:
        return xa_air_ra_pa_to_vec(pa, al_wrap((i + 1)), n, cons(xa_air_ra_pa_ref(pa, i), acc))

# Precomputes per-block use, def, param and edge-copy tables before the general liveness worklist (`lim`: the vreg id
# bound of the block-set use/def scan, 0 for maps).
def xa_air_ra_liv_precompute_loop(blks, i, nblks, lim, use_acc, def_acc, param_acc, ec_acc):
    if (i >= nblks):
        return [
            xa_air_list_to_vec(reverse(use_acc)),
            xa_air_list_to_vec(reverse(def_acc)),
            xa_air_list_to_vec(reverse(param_acc)),
            xa_air_list_to_vec(reverse(ec_acc))
        ]
    else:
        blk = al_vec_ref(blks, i)
        minsts = blk[4]
        ud = xa_air_ra_liv_blk_ud(minsts, lim)
        p_iset = xa_air_ra_iset_from_list(blk[3])
        ec_map = xa_air_ra_liv_ec_map_loop(blk[6], None)
        return xa_air_ra_liv_precompute_loop(blks, al_wrap((i + 1)), nblks, lim, cons(head(ud), use_acc), cons(tail(ud), def_acc), cons(p_iset, param_acc), cons(ec_map, ec_acc))

# Initial queued-block set of the liveness worklists holding the blocks of `bs`: a fixnum bitmask for at most 60
# blocks, else a block-set word vector (xa-air-ra-bset-has).
def xa_air_ra_liv_wl_init(bs, nblks):
    if (nblks <= 60):
        return xa_air_ra_bm_from_list_loop(bs, 0)
    else:
        return xa_air_ra_bset_fill(bs, ([0] * (al_wrap(((nblks >> 5) + 1)))))

# Enqueues the predecessor entries `pv[base + k]` (`k` in [k, e)) not already in the queued-block set `in-wl`; returns
# `(cons q in-wl)`.
def xa_air_ra_liv_q_push_pv(pv, base, k, e, q, in_wl):
    if (k >= e):
        return cons(q, in_wl)
    else:
        b = al_vec_ref(pv, al_wrap((base + k)))
        if al_truthy(xa_air_ra_bset_has(in_wl, b)):
            return xa_air_ra_liv_q_push_pv(pv, base, al_wrap((k + 1)), e, q, in_wl)
        else:
            return xa_air_ra_liv_q_push_pv(pv, base, al_wrap((k + 1)), e, xa_air_ra_q_push(b, q), xa_air_ra_bset_add(in_wl, b))

# Evaluates `live-out(B) = U_{S in succs(B)} ((live-in(S) \ params(S)) U ec-srcs(B->S))` on sorted integer sets
# (`live-in`: a persistent array, xa-air-ra-pa-ref).
def xa_air_ra_liv_compute_out(succs, nblks, live_in, param_vec, ec_map, acc):
    if (succs is None):
        return acc
    else:
        s = head(succs)
        if ((s >= 0) and (s < nblks)):
            s_in = xa_air_ra_pa_ref(live_in, s)
            ec_srcs = xa_air_ra_alist_get_int(s, ec_map)
            acc1 = (acc if (s_in is None) else xa_air_ra_iset_union_diff(acc, s_in, al_vec_ref(param_vec, s)))
            return xa_air_ra_liv_compute_out(tail(succs), nblks, live_in, param_vec, ec_map, (acc1 if (ec_srcs is None) else xa_air_ra_iset_union(acc1, ec_srcs)))
        else:
            return xa_air_ra_liv_compute_out(tail(succs), nblks, live_in, param_vec, ec_map, acc)

# Backward chaotic worklist computing sorted-set `live-in`/`live-out` fixpoints (persistent arrays) with an iteration
# cap against DoS; predecessors come from the table `pv`, queued blocks are the block set `in-wl`.
def xa_air_ra_liv_wl_loop(q, in_wl, blks, nblks, use_vec, def_vec, param_vec, ec_vec, pv, live_in, live_out, iters, max_iters):
    if al_truthy(xa_air_ra_q_empty_p(q)):
        return [live_in, live_out, iters, None]
    elif ((max_iters > 0) and (iters >= max_iters)):
        return [live_in, live_out, iters, True]
    else:
        pop = xa_air_ra_q_pop(q)
        bid = head(pop)
        q1 = tail(pop)
        in_wl1 = xa_air_ra_bset_del(in_wl, bid)
        blk = al_vec_ref(blks, bid)
        new_out = xa_air_ra_liv_compute_out(blk[5], nblks, live_in, param_vec, al_vec_ref(ec_vec, bid), None)
        old_in = xa_air_ra_pa_ref(live_in, bid)
        old_out = xa_air_ra_pa_ref(live_out, bid)
        out_same = xa_air_ra_iset_eq_p(old_out, new_out)
        keep_in = (al_bool((not (old_in is None))) if al_truthy(out_same) else None)
        new_in = (
            old_in
            if al_truthy(keep_in)
            else xa_air_ra_iset_union_diff(al_vec_ref(use_vec, bid), new_out, al_vec_ref(def_vec, bid))
        )
        live_out1 = (live_out if al_truthy(out_same) else xa_air_ra_pa_set(live_out, bid, new_out))
        if (al_truthy(keep_in) or al_truthy(xa_air_ra_iset_eq_p(old_in, new_in))):
            return xa_air_ra_liv_wl_loop(q1, in_wl1, blks, nblks, use_vec, def_vec, param_vec, ec_vec, pv, live_in, live_out1, al_wrap((iters + 1)), max_iters)
        else:
            pr = xa_air_ra_liv_q_push_pv(pv, al_wrap((2 * nblks)), xa_air_ra_lp_start(pv, bid), al_vec_ref(pv, bid), q1, in_wl1)
            return xa_air_ra_liv_wl_loop(head(pr), tail(pr), blks, nblks, use_vec, def_vec, param_vec, ec_vec, pv, xa_air_ra_pa_set(live_in, bid, new_in), live_out1, al_wrap((iters + 1)), max_iters)

# Accumulates upward-exposed uses into a 60-bit bitmask, returning `-1` on out-of-range vreg IDs.
def xa_air_ra_liv_bm_scan_uses(opnds, def_bm, use_bm):
    if (opnds is None):
        return use_bm
    elif (use_bm < 0):
        return -1
    else:
        v = head(opnds)[1]
        if ((not numberp(v)) or (v < 0) or (v >= 60)):
            return -1
        else:
            bit = al_wrap((1 << (v & 63)))
            if al_num_eq((def_bm & bit), 0):
                return xa_air_ra_liv_bm_scan_uses(tail(opnds), def_bm, (use_bm | bit))
            else:
                return xa_air_ra_liv_bm_scan_uses(tail(opnds), def_bm, use_bm)

# Accumulates block definitions into a 60-bit bitmask, returning `-1` on out-of-range vreg IDs.
def xa_air_ra_liv_bm_scan_defs(opnds, def_bm):
    if (opnds is None):
        return def_bm
    else:
        v = head(opnds)[1]
        if ((not numberp(v)) or (v < 0) or (v >= 60)):
            return -1
        else:
            return xa_air_ra_liv_bm_scan_defs(tail(opnds), (def_bm | al_wrap((1 << (v & 63)))))

# Scans one block's instructions into `(use-bm def-bm has-arena)` bitmasks, returning `nil` if any vreg ID >= 60.
def xa_air_ra_liv_bm_blk_ud_insts(minsts, i, n, use_bm, def_bm, has_a):
    if (i >= n):
        return [use_bm, def_bm, has_a]
    else:
        mi = al_vec_ref(minsts, i)
        ha = (has_a if al_truthy(has_a) else al_bool((not al_num_eq((mi[4] & 16), 0))))
        ubm = xa_air_ra_liv_bm_scan_uses(mi[1], def_bm, use_bm)
        if (ubm < 0):
            return None
        else:
            dbm = xa_air_ra_liv_bm_scan_defs(mi[2], def_bm)
            if (dbm < 0):
                return None
            else:
                return xa_air_ra_liv_bm_blk_ud_insts(minsts, al_wrap((i + 1)), n, ubm, dbm, ha)

# Encodes outgoing edge-copy source vregs into a 60-bit bitmask for the fast liveness path.
def xa_air_ra_liv_bm_ec_srcs(pairs, acc):
    if (pairs is None):
        return acc
    else:
        v = tail(head(pairs))
        if ((not numberp(v)) or (v < 0) or (v >= 60)):
            return -1
        else:
            return xa_air_ra_liv_bm_ec_srcs(tail(pairs), (acc | al_wrap((1 << (v & 63)))))

# Builds a per-successor association list of edge-copy source bitmasks (`(vec)` when the block has no edge copies),
# returning `nil` if fallback to general sets is needed.
def xa_air_ra_liv_bm_ec_map_loop(ecs, ec_map):
    if (ecs is None):
        if (ec_map is None):
            return []
        else:
            return ec_map
    else:
        e = head(ecs)
        sbid = nth(0, e)
        srcs = xa_air_ra_liv_bm_ec_srcs(nth(1, e), 0)
        if (srcs < 0):
            return None
        else:
            prev = (None if vecp(ec_map) else xa_air_ra_alist_get_int(sbid, ec_map))
            merged = (srcs if (prev is None) else (prev | srcs))
            return xa_air_ra_liv_bm_ec_map_loop(tail(ecs), xa_air_ra_alist_put_int(sbid, merged, (None if vecp(ec_map) else ec_map), None))

# Precomputes bitmask use/def/param/edge-copy tables and arena presence for small-vreg functions; returns
# `(use-vec def-vec param-vec ec-vec has-arena)` or nil when an id needs the general solver.
def xa_air_ra_liv_bm_precompute_loop(blks, i, nblks, use_acc, def_acc, param_acc, ec_acc, has_a):
    if (i >= nblks):
        return [
            xa_air_list_to_vec(reverse(use_acc)),
            xa_air_list_to_vec(reverse(def_acc)),
            xa_air_list_to_vec(reverse(param_acc)),
            xa_air_list_to_vec(reverse(ec_acc)),
            has_a
        ]
    else:
        blk = al_vec_ref(blks, i)
        minsts = blk[4]
        ud = xa_air_ra_liv_bm_blk_ud_insts(minsts, 0, al_len(minsts), 0, 0, has_a)
        if (ud is None):
            return None
        else:
            p_bm = xa_air_ra_bm_from_list_loop(blk[3], 0)
            if (p_bm < 0):
                return None
            else:
                ec_map = xa_air_ra_liv_bm_ec_map_loop(blk[6], None)
                if (ec_map is None):
                    return None
                else:
                    return xa_air_ra_liv_bm_precompute_loop(blks, al_wrap((i + 1)), nblks, cons(nth(0, ud), use_acc), cons(nth(1, ud), def_acc), cons(p_bm, param_acc), cons(ec_map, ec_acc), nth(2, ud))

# Initial bitmask-solver state: `2W*n + n + W` zeros with the queued flags of `bs` set when `wl` is -1.
# local
# !unique: -> !i64-vec
def xa_air_ra_liv_st_new(bs, wl, w, n) -> list[int]:
    st: list[int] = ([0] * (al_wrap((al_wrap((al_wrap((al_wrap((2 * w)) * n)) + n)) + w))))  # !unique
    if (wl < 0):
        return xa_air_ra_liv_st_flags(bs, al_wrap((al_wrap((2 * w)) * n)), st)
    else:
        return st

# Sets the queued flags (base slot `base`) of the blocks of `bs`.
# local
# !unique: st: !i64-vec, -> !i64-vec
def xa_air_ra_liv_st_flags(bs, base, st: list[int]) -> list[int]:
    if (bs is None):
        return st
    else:
        return xa_air_ra_liv_st_flags(tail(bs), base, i64_vec_set(st, al_wrap((base + head(bs))), 1))

# Initial queued set `wl` of a bitmask solver: the fixnum mask of `bs` for at most 60 blocks, else -1 (flags in `st`).
def xa_air_ra_liv_st_wl(bs, nblks):
    if (nblks <= 60):
        b0 = xa_air_ra_bm_from_list_loop(bs, 0)
        if (b0 < 0):
            return -1
        else:
            return b0
    else:
        return -1

# 60-bit live-out of a block: ORs `(live-in(S) & ~params(S)) | ec-srcs(B->S)` over its successors `succs` into the
# scratch slot `st[3n]`.
# local
# !unique: st: !i64-vec, -> !i64-vec
def xa_air_ra_liv_bm_out(succs, n, param_vec, ec_map, acc, st: list[int]) -> list[int]:
    if (succs is None):
        return i64_vec_set(st, al_wrap((3 * n)), acc)
    else:
        s = head(succs)
        if ((s >= 0) and (s < n)):
            ec0 = (None if vecp(ec_map) else xa_air_ra_alist_get_int(s, ec_map))
            edge_live = (xa_air_ra_bm_andnot(al_vec_ref(st, s), al_vec_ref(param_vec, s)) | (0 if (ec0 is None) else ec0))
            return xa_air_ra_liv_bm_out(tail(succs), n, param_vec, ec_map, (acc | edge_live), st)
        else:
            return xa_air_ra_liv_bm_out(tail(succs), n, param_vec, ec_map, acc, st)

# 60-bit worklist (see the section comment): one state read per successor and at most two writes per work item.
# local
# !unique: st: !i64-vec
def xa_air_ra_liv_bm_wl_loop(q, wl, k, e, blks, n, use_vec, def_vec, param_vec, ec_vec, pv, st: list[int], iters, max_iters):
    if (k < e):
        b = al_vec_ref(pv, al_wrap((al_wrap((2 * n)) + k)))
        if (wl >= 0):
            bit = al_wrap((1 << (b & 63)))
            if al_num_eq((wl & bit), 0):
                return xa_air_ra_liv_bm_wl_loop(xa_air_ra_q_push(b, q), (wl | bit), al_wrap((k + 1)), e, blks, n, use_vec, def_vec, param_vec, ec_vec, pv, st, iters, max_iters)
            else:
                return xa_air_ra_liv_bm_wl_loop(q, wl, al_wrap((k + 1)), e, blks, n, use_vec, def_vec, param_vec, ec_vec, pv, st, iters, max_iters)
        elif al_num_eq(al_vec_ref(st, al_wrap((al_wrap((2 * n)) + b))), 0):
            return xa_air_ra_liv_bm_wl_loop(xa_air_ra_q_push(b, q), wl, al_wrap((k + 1)), e, blks, n, use_vec, def_vec, param_vec, ec_vec, pv, i64_vec_set(st, al_wrap((al_wrap((2 * n)) + b)), 1), iters, max_iters)
        else:
            return xa_air_ra_liv_bm_wl_loop(q, wl, al_wrap((k + 1)), e, blks, n, use_vec, def_vec, param_vec, ec_vec, pv, st, iters, max_iters)
    elif al_truthy(xa_air_ra_q_empty_p(q)):
        return [st, iters, None]
    elif ((max_iters > 0) and (iters >= max_iters)):
        return [st, iters, True]
    else:
        pop = xa_air_ra_q_pop(q)
        bid = head(pop)
        q1 = tail(pop)
        st1: list[int] = (i64_vec_set(st, al_wrap((al_wrap((2 * n)) + bid)), 0) if (wl < 0) else st)  # !unique
        st2: list[int] = xa_air_ra_liv_bm_out((al_vec_ref(blks, bid))[5], n, param_vec, al_vec_ref(ec_vec, bid), 0, st1)  # !unique
        new_out = al_vec_ref(st2, al_wrap((3 * n)))
        new_in = (al_vec_ref(use_vec, bid) | xa_air_ra_bm_andnot(new_out, al_vec_ref(def_vec, bid)))
        same_in = al_bool(al_num_eq(new_in, al_vec_ref(st2, bid)))
        st3: list[int] = (
            st2
            if (al_truthy(same_in) and al_num_eq(new_out, al_vec_ref(st2, al_wrap((n + bid)))))
            else i64_vec_set(i64_vec_set(st2, bid, new_in), al_wrap((n + bid)), new_out)
        )  # !unique
        wl1 = (wl if (wl < 0) else xa_air_ra_bm_andnot(wl, al_wrap((1 << (bid & 63)))))
        if al_truthy(same_in):
            return xa_air_ra_liv_bm_wl_loop(q1, wl1, 0, 0, blks, n, use_vec, def_vec, param_vec, ec_vec, pv, st3, al_wrap((iters + 1)), max_iters)
        else:
            return xa_air_ra_liv_bm_wl_loop(q1, wl1, xa_air_ra_lp_start(pv, bid), al_vec_ref(pv, bid), blks, n, use_vec, def_vec, param_vec, ec_vec, pv, st3, al_wrap((iters + 1)), max_iters)

# Decodes the live-in and live-out masks of blocks [i, n) of a 60-bit solver state `st` in one pass.
def xa_air_ra_liv_bm_decode(i, n, st, ins, outs):
    if (i >= n):
        return cons(xa_air_list_to_vec(reverse(ins)), xa_air_list_to_vec(reverse(outs)))
    else:
        return xa_air_ra_liv_bm_decode(al_wrap((i + 1)), n, st, cons(xa_air_ra_bm_to_list(al_vec_ref(st, i)), ins), cons(xa_air_ra_bm_to_list(al_vec_ref(st, al_wrap((n + i)))), outs))

# General unbounded-vreg backward liveness solver using sorted integer sets and a bounded FIFO worklist.
def xa_air_ra_liveness_general(mfn, order, max_iters):
    blks = mfn[3]
    nblks = al_len(blks)
    vregs = mfn[2]
    nv = al_len(vregs)
    lim = (nv if ((nv <= 1024) and al_truthy(xa_air_ra_liv_vregs_lim_ok_p(vregs, 0, nv, nv))) else 0)
    pre = xa_air_ra_liv_precompute_loop(blks, 0, nblks, lim, None, None, None, None)
    init_front = reverse(order)
    eff_max = (max_iters if (numberp(max_iters) and (max_iters > 0)) else al_wrap((nblks * 32)))
    res = xa_air_ra_liv_wl_loop(cons(init_front, None), xa_air_ra_liv_wl_init(init_front, nblks), blks, nblks, nth(0, pre), nth(1, pre), nth(2, pre), nth(3, pre), xa_air_ra_liv_preds_pv(blks, nblks), xa_air_ra_pa_new(nblks), xa_air_ra_pa_new(nblks), 0, eff_max)
    return [
        xa_air_ra_pa_to_vec(nth(0, res), 0, nblks, None),
        xa_air_ra_pa_to_vec(nth(1, res), 0, nblks, None),
        nth(2, res),
        nth(3, res),
        True
    ]

# Checks whether all vregs carry valid IDs in `0..lim-1` so a fixed-width bitmask liveness solver applies.
def xa_air_ra_liv_vregs_lim_ok_p(vregs, i, n, lim):
    if (i >= n):
        return True
    else:
        vid = (al_vec_ref(vregs, i))[0]
        if (numberp(vid) and (vid >= 0) and (vid < lim)):
            return xa_air_ra_liv_vregs_lim_ok_p(vregs, al_wrap((i + 1)), n, lim)
        else:
            return None

# 2-word (120-bit) bitmask liveness helpers for functions with 61..120 vregs.
# Scans instruction use operands into a 2-word `(lo . hi)` use bitmask, skipping vregs already defined in the block.
def xa_air_ra_liv_bm2_scan_uses(opnds, d0, d1, u0, u1):
    if (opnds is None):
        return cons(u0, u1)
    else:
        v = head(opnds)[1]
        if ((not numberp(v)) or (v < 0) or (v >= 120)):
            return None
        elif (v < 60):
            bit = al_wrap((1 << (v & 63)))
            return xa_air_ra_liv_bm2_scan_uses(tail(opnds), d0, d1, ((u0 | bit) if al_num_eq((d0 & bit), 0) else u0), u1)
        else:
            bit = al_wrap((1 << (al_wrap((v - 60)) & 63)))
            return xa_air_ra_liv_bm2_scan_uses(tail(opnds), d0, d1, u0, ((u1 | bit) if al_num_eq((d1 & bit), 0) else u1))

# Scans instruction def operands into a 2-word `(lo . hi)` def bitmask.
def xa_air_ra_liv_bm2_scan_defs(opnds, d0, d1):
    if (opnds is None):
        return cons(d0, d1)
    else:
        v = head(opnds)[1]
        if ((not numberp(v)) or (v < 0) or (v >= 120)):
            return None
        elif (v < 60):
            return xa_air_ra_liv_bm2_scan_defs(tail(opnds), (d0 | al_wrap((1 << (v & 63)))), d1)
        else:
            return xa_air_ra_liv_bm2_scan_defs(tail(opnds), d0, (d1 | al_wrap((1 << (al_wrap((v - 60)) & 63)))))

# Computes 2-word `(use-pair def-pair has-arena)` for one block's instructions.
def xa_air_ra_liv_bm2_blk_ud(minsts, i, n, u0, u1, d0, d1, has_a):
    if (i >= n):
        return [cons(u0, u1), cons(d0, d1), has_a]
    else:
        mi = al_vec_ref(minsts, i)
        ha = (has_a if al_truthy(has_a) else al_bool((not al_num_eq((mi[4] & 16), 0))))
        ur = xa_air_ra_liv_bm2_scan_uses(mi[1], d0, d1, u0, u1)
        if (ur is None):
            return None
        else:
            dr = xa_air_ra_liv_bm2_scan_defs(mi[2], d0, d1)
            if (dr is None):
                return None
            else:
                return xa_air_ra_liv_bm2_blk_ud(minsts, al_wrap((i + 1)), n, head(ur), tail(ur), head(dr), tail(dr), ha)

# Encodes a list of vreg IDs in `0..119` into a 2-word `(lo . hi)` bitmask, or nil on out-of-range.
def xa_air_ra_bm2_from_list(xs, w0, w1):
    if (xs is None):
        return cons(w0, w1)
    else:
        v = head(xs)
        if ((not numberp(v)) or (v < 0) or (v >= 120)):
            return None
        elif (v < 60):
            return xa_air_ra_bm2_from_list(tail(xs), (w0 | al_wrap((1 << (v & 63)))), w1)
        else:
            return xa_air_ra_bm2_from_list(tail(xs), w0, (w1 | al_wrap((1 << (al_wrap((v - 60)) & 63)))))

# Encodes edge-copy source vreg IDs in `0..119` into a 2-word `(lo . hi)` bitmask, or nil on out-of-range.
def xa_air_ra_liv_bm2_ec_srcs(pairs, w0, w1):
    if (pairs is None):
        return cons(w0, w1)
    else:
        v = tail(head(pairs))
        if ((not numberp(v)) or (v < 0) or (v >= 120)):
            return None
        elif (v < 60):
            return xa_air_ra_liv_bm2_ec_srcs(tail(pairs), (w0 | al_wrap((1 << (v & 63)))), w1)
        else:
            return xa_air_ra_liv_bm2_ec_srcs(tail(pairs), w0, (w1 | al_wrap((1 << (al_wrap((v - 60)) & 63)))))

# Builds a per-successor assoc list of 2-word edge-copy source bitmasks, or nil if out-of-range.
def xa_air_ra_liv_bm2_ec_map(ecs, ec_map):
    if (ecs is None):
        if (ec_map is None):
            return []
        else:
            return ec_map
    else:
        e = head(ecs)
        sbid = nth(0, e)
        srcs = xa_air_ra_liv_bm2_ec_srcs(nth(1, e), 0, 0)
        if (srcs is None):
            return None
        else:
            prev = (None if vecp(ec_map) else xa_air_ra_alist_get_int(sbid, ec_map))
            merged = (srcs if (prev is None) else cons((head(prev) | head(srcs)), (tail(prev) | tail(srcs))))
            return xa_air_ra_liv_bm2_ec_map(tail(ecs), xa_air_ra_alist_put_int(sbid, merged, (None if vecp(ec_map) else ec_map), None))

# Precomputes 2-word bitmask tables and arena presence across all blocks; returns
# `(use-vec def-vec param-vec ec-vec has-arena)` or nil.
def xa_air_ra_liv_bm2_precompute(blks, i, nblks, use_acc, def_acc, param_acc, ec_acc, has_a):
    if (i >= nblks):
        return [
            xa_air_list_to_vec(reverse(use_acc)),
            xa_air_list_to_vec(reverse(def_acc)),
            xa_air_list_to_vec(reverse(param_acc)),
            xa_air_list_to_vec(reverse(ec_acc)),
            has_a
        ]
    else:
        blk = al_vec_ref(blks, i)
        minsts = blk[4]
        ud = xa_air_ra_liv_bm2_blk_ud(minsts, 0, al_len(minsts), 0, 0, 0, 0, has_a)
        if (ud is None):
            return None
        else:
            p_bm = xa_air_ra_bm2_from_list(blk[3], 0, 0)
            if (p_bm is None):
                return None
            else:
                ec_map = xa_air_ra_liv_bm2_ec_map(blk[6], None)
                if (ec_map is None):
                    return None
                else:
                    return xa_air_ra_liv_bm2_precompute(blks, al_wrap((i + 1)), nblks, cons(nth(0, ud), use_acc), cons(nth(1, ud), def_acc), cons(p_bm, param_acc), cons(ec_map, ec_acc), nth(2, ud))

# 120-bit live-out of a block over its successors `succs` (live-in words `st[2s]`, `st[2s+1]`) into the scratch
# slots `st[5n]`, `st[5n+1]`.
# local
# !unique: st: !i64-vec, -> !i64-vec
def xa_air_ra_liv_bm2_out(succs, n, param_vec, ec_map, a0, a1, st: list[int]) -> list[int]:
    if (succs is None):
        return i64_vec_set(i64_vec_set(st, al_wrap((5 * n)), a0), al_wrap((al_wrap((5 * n)) + 1)), a1)
    else:
        s = head(succs)
        if ((s >= 0) and (s < n)):
            sp = al_vec_ref(param_vec, s)
            ec = (None if vecp(ec_map) else xa_air_ra_alist_get_int(s, ec_map))
            e0 = (xa_air_ra_bm_andnot(al_vec_ref(st, al_wrap((2 * s))), head(sp)) | (0 if (ec is None) else head(ec)))
            e1 = (xa_air_ra_bm_andnot(al_vec_ref(st, al_wrap((al_wrap((2 * s)) + 1))), tail(sp)) | (0 if (ec is None) else tail(ec)))
            return xa_air_ra_liv_bm2_out(tail(succs), n, param_vec, ec_map, (a0 | e0), (a1 | e1), st)
        else:
            return xa_air_ra_liv_bm2_out(tail(succs), n, param_vec, ec_map, a0, a1, st)

# 120-bit worklist (see the bitmask solver section comment, W = 2).
# local
# !unique: st: !i64-vec
def xa_air_ra_liv_bm2_wl_loop(q, wl, k, e, blks, n, use_vec, def_vec, param_vec, ec_vec, pv, st: list[int], iters, max_iters):
    if (k < e):
        b = al_vec_ref(pv, al_wrap((al_wrap((2 * n)) + k)))
        if (wl >= 0):
            bit = al_wrap((1 << (b & 63)))
            if al_num_eq((wl & bit), 0):
                return xa_air_ra_liv_bm2_wl_loop(xa_air_ra_q_push(b, q), (wl | bit), al_wrap((k + 1)), e, blks, n, use_vec, def_vec, param_vec, ec_vec, pv, st, iters, max_iters)
            else:
                return xa_air_ra_liv_bm2_wl_loop(q, wl, al_wrap((k + 1)), e, blks, n, use_vec, def_vec, param_vec, ec_vec, pv, st, iters, max_iters)
        elif al_num_eq(al_vec_ref(st, al_wrap((al_wrap((4 * n)) + b))), 0):
            return xa_air_ra_liv_bm2_wl_loop(xa_air_ra_q_push(b, q), wl, al_wrap((k + 1)), e, blks, n, use_vec, def_vec, param_vec, ec_vec, pv, i64_vec_set(st, al_wrap((al_wrap((4 * n)) + b)), 1), iters, max_iters)
        else:
            return xa_air_ra_liv_bm2_wl_loop(q, wl, al_wrap((k + 1)), e, blks, n, use_vec, def_vec, param_vec, ec_vec, pv, st, iters, max_iters)
    elif al_truthy(xa_air_ra_q_empty_p(q)):
        return [st, iters, None]
    elif ((max_iters > 0) and (iters >= max_iters)):
        return [st, iters, True]
    else:
        pop = xa_air_ra_q_pop(q)
        bid = head(pop)
        q1 = tail(pop)
        st1: list[int] = (i64_vec_set(st, al_wrap((al_wrap((4 * n)) + bid)), 0) if (wl < 0) else st)  # !unique
        st2: list[int] = xa_air_ra_liv_bm2_out((al_vec_ref(blks, bid))[5], n, param_vec, al_vec_ref(ec_vec, bid), 0, 0, st1)  # !unique
        no0 = al_vec_ref(st2, al_wrap((5 * n)))
        no1 = al_vec_ref(st2, al_wrap((al_wrap((5 * n)) + 1)))
        uv = al_vec_ref(use_vec, bid)
        dv = al_vec_ref(def_vec, bid)
        ni0 = (head(uv) | xa_air_ra_bm_andnot(no0, head(dv)))
        ni1 = (tail(uv) | xa_air_ra_bm_andnot(no1, tail(dv)))
        ib = al_wrap((2 * bid))
        ob = al_wrap((al_wrap((2 * n)) + ib))
        in_same = (
            al_bool(al_num_eq(ni0, al_vec_ref(st2, ib))) and
            al_bool(al_num_eq(ni1, al_vec_ref(st2, al_wrap((ib + 1)))))
        )
        out_same = (
            al_bool(al_num_eq(no0, al_vec_ref(st2, ob))) and
            al_bool(al_num_eq(no1, al_vec_ref(st2, al_wrap((ob + 1)))))
        )
        st3: list[int] = (st2 if al_truthy(out_same) else i64_vec_set(i64_vec_set(st2, ob, no0), al_wrap((ob + 1)), no1))  # !unique
        st4: list[int] = (st3 if al_truthy(in_same) else i64_vec_set(i64_vec_set(st3, ib, ni0), al_wrap((ib + 1)), ni1))  # !unique
        wl1 = (wl if (wl < 0) else xa_air_ra_bm_andnot(wl, al_wrap((1 << (bid & 63)))))
        if al_truthy(in_same):
            return xa_air_ra_liv_bm2_wl_loop(q1, wl1, 0, 0, blks, n, use_vec, def_vec, param_vec, ec_vec, pv, st4, al_wrap((iters + 1)), max_iters)
        else:
            return xa_air_ra_liv_bm2_wl_loop(q1, wl1, xa_air_ra_lp_start(pv, bid), al_vec_ref(pv, bid), blks, n, use_vec, def_vec, param_vec, ec_vec, pv, st4, al_wrap((iters + 1)), max_iters)

# Decodes the 2-word sets of blocks [i, n) at word base `base` of a 120-bit solver state `st` into canonical
# ascending integer-set lists (a block vector).
def xa_air_ra_liv_bm2_decode(st, base, i, n, acc):
    if (i >= n):
        return xa_air_list_to_vec(reverse(acc))
    else:
        k = al_wrap((base + al_wrap((2 * i))))
        return xa_air_ra_liv_bm2_decode(st, base, al_wrap((i + 1)), n, cons(
            reverse(
                xa_air_ra_bm_to_list_rev(
                    al_vec_ref(st, al_wrap((k + 1))),
                    60,
                    xa_air_ra_bm_to_list_rev(al_vec_ref(st, k), 0, None)
                )
            ),
            acc
        ))

# 4-word (240-bit) bitmask liveness helpers for functions with 121..240 vregs (zero inner loops).
# Scans use operands into a 4-word `(vec u0 u1 u2 u3)` bitmask, skipping vregs already defined in the block.
def xa_air_ra_liv_bm4_scan_uses(opnds, d0, d1, d2, d3, u0, u1, u2, u3):
    if (opnds is None):
        return [u0, u1, u2, u3]
    else:
        v = head(opnds)[1]
        if ((not numberp(v)) or (v < 0) or (v >= 240)):
            return None
        elif (v < 120):
            if (v < 60):
                bit = al_wrap((1 << (v & 63)))
                return xa_air_ra_liv_bm4_scan_uses(tail(opnds), d0, d1, d2, d3, ((u0 | bit) if al_num_eq((d0 & bit), 0) else u0), u1, u2, u3)
            else:
                bit = al_wrap((1 << (al_wrap((v - 60)) & 63)))
                return xa_air_ra_liv_bm4_scan_uses(tail(opnds), d0, d1, d2, d3, u0, ((u1 | bit) if al_num_eq((d1 & bit), 0) else u1), u2, u3)
        elif (v < 180):
            bit = al_wrap((1 << (al_wrap((v - 120)) & 63)))
            return xa_air_ra_liv_bm4_scan_uses(tail(opnds), d0, d1, d2, d3, u0, u1, ((u2 | bit) if al_num_eq((d2 & bit), 0) else u2), u3)
        else:
            bit = al_wrap((1 << (al_wrap((v - 180)) & 63)))
            return xa_air_ra_liv_bm4_scan_uses(tail(opnds), d0, d1, d2, d3, u0, u1, u2, ((u3 | bit) if al_num_eq((d3 & bit), 0) else u3))

# Scans def operands into a 4-word `(vec d0 d1 d2 d3)` bitmask.
def xa_air_ra_liv_bm4_scan_defs(opnds, d0, d1, d2, d3):
    if (opnds is None):
        return [d0, d1, d2, d3]
    else:
        v = head(opnds)[1]
        if ((not numberp(v)) or (v < 0) or (v >= 240)):
            return None
        elif (v < 120):
            if (v < 60):
                return xa_air_ra_liv_bm4_scan_defs(tail(opnds), (d0 | al_wrap((1 << (v & 63)))), d1, d2, d3)
            else:
                return xa_air_ra_liv_bm4_scan_defs(tail(opnds), d0, (d1 | al_wrap((1 << (al_wrap((v - 60)) & 63)))), d2, d3)
        elif (v < 180):
            return xa_air_ra_liv_bm4_scan_defs(tail(opnds), d0, d1, (d2 | al_wrap((1 << (al_wrap((v - 120)) & 63)))), d3)
        else:
            return xa_air_ra_liv_bm4_scan_defs(tail(opnds), d0, d1, d2, (d3 | al_wrap((1 << (al_wrap((v - 180)) & 63)))))

# Computes 4-word `(use-vec def-vec has-arena)` for one block's instructions.
def xa_air_ra_liv_bm4_blk_ud(minsts, i, n, u0, u1, u2, u3, d0, d1, d2, d3, has_a):
    if (i >= n):
        return [[u0, u1, u2, u3], [d0, d1, d2, d3], has_a]
    else:
        mi = al_vec_ref(minsts, i)
        ha = (has_a if al_truthy(has_a) else al_bool((not al_num_eq((mi[4] & 16), 0))))
        ur = xa_air_ra_liv_bm4_scan_uses(mi[1], d0, d1, d2, d3, u0, u1, u2, u3)
        if (ur is None):
            return None
        else:
            dr = xa_air_ra_liv_bm4_scan_defs(mi[2], d0, d1, d2, d3)
            if (dr is None):
                return None
            else:
                return xa_air_ra_liv_bm4_blk_ud(minsts, al_wrap((i + 1)), n, ur[0], ur[1], ur[2], ur[3], dr[0], dr[1], dr[2], dr[3], ha)

# Encodes integer IDs in `0..239` into a 4-word vector bitmask, or nil on out-of-range.
def xa_air_ra_bm4_from_list(xs, w0, w1, w2, w3):
    if (xs is None):
        return [w0, w1, w2, w3]
    else:
        v = head(xs)
        if ((not numberp(v)) or (v < 0) or (v >= 240)):
            return None
        elif (v < 120):
            if (v < 60):
                return xa_air_ra_bm4_from_list(tail(xs), (w0 | al_wrap((1 << (v & 63)))), w1, w2, w3)
            else:
                return xa_air_ra_bm4_from_list(tail(xs), w0, (w1 | al_wrap((1 << (al_wrap((v - 60)) & 63)))), w2, w3)
        elif (v < 180):
            return xa_air_ra_bm4_from_list(tail(xs), w0, w1, (w2 | al_wrap((1 << (al_wrap((v - 120)) & 63)))), w3)
        else:
            return xa_air_ra_bm4_from_list(tail(xs), w0, w1, w2, (w3 | al_wrap((1 << (al_wrap((v - 180)) & 63)))))

# Encodes edge-copy source vreg IDs in `0..239` into a 4-word vector bitmask, or nil on out-of-range.
def xa_air_ra_liv_bm4_ec_srcs(pairs, w0, w1, w2, w3):
    if (pairs is None):
        return [w0, w1, w2, w3]
    else:
        v = tail(head(pairs))
        if ((not numberp(v)) or (v < 0) or (v >= 240)):
            return None
        elif (v < 120):
            if (v < 60):
                return xa_air_ra_liv_bm4_ec_srcs(tail(pairs), (w0 | al_wrap((1 << (v & 63)))), w1, w2, w3)
            else:
                return xa_air_ra_liv_bm4_ec_srcs(tail(pairs), w0, (w1 | al_wrap((1 << (al_wrap((v - 60)) & 63)))), w2, w3)
        elif (v < 180):
            return xa_air_ra_liv_bm4_ec_srcs(tail(pairs), w0, w1, (w2 | al_wrap((1 << (al_wrap((v - 120)) & 63)))), w3)
        else:
            return xa_air_ra_liv_bm4_ec_srcs(tail(pairs), w0, w1, w2, (w3 | al_wrap((1 << (al_wrap((v - 180)) & 63)))))

# Builds a per-successor assoc list of 4-word edge-copy source bitmasks, or nil if out-of-range.
def xa_air_ra_liv_bm4_ec_map(ecs, ec_map):
    if (ecs is None):
        if (ec_map is None):
            return []
        else:
            return ec_map
    else:
        e = head(ecs)
        sbid = nth(0, e)
        srcs = xa_air_ra_liv_bm4_ec_srcs(nth(1, e), 0, 0, 0, 0)
        if (srcs is None):
            return None
        else:
            prev = (None if vecp(ec_map) else xa_air_ra_alist_get_int(sbid, ec_map))
            merged = (
                srcs
                if (prev is None)
                else [(prev[0] | srcs[0]), (prev[1] | srcs[1]), (prev[2] | srcs[2]), (prev[3] | srcs[3])]
            )
            return xa_air_ra_liv_bm4_ec_map(tail(ecs), xa_air_ra_alist_put_int(sbid, merged, (None if vecp(ec_map) else ec_map), None))

# Precomputes 4-word bitmask tables and arena presence across all blocks; returns
# `(use-vec def-vec param-vec ec-vec has-arena)` or nil.
def xa_air_ra_liv_bm4_precompute(blks, i, nblks, use_acc, def_acc, param_acc, ec_acc, has_a):
    if (i >= nblks):
        return [
            xa_air_list_to_vec(reverse(use_acc)),
            xa_air_list_to_vec(reverse(def_acc)),
            xa_air_list_to_vec(reverse(param_acc)),
            xa_air_list_to_vec(reverse(ec_acc)),
            has_a
        ]
    else:
        blk = al_vec_ref(blks, i)
        minsts = blk[4]
        ud = xa_air_ra_liv_bm4_blk_ud(minsts, 0, al_len(minsts), 0, 0, 0, 0, 0, 0, 0, 0, has_a)
        if (ud is None):
            return None
        else:
            p_bm = xa_air_ra_bm4_from_list(blk[3], 0, 0, 0, 0)
            if (p_bm is None):
                return None
            else:
                ec_map = xa_air_ra_liv_bm4_ec_map(blk[6], None)
                if (ec_map is None):
                    return None
                else:
                    return xa_air_ra_liv_bm4_precompute(blks, al_wrap((i + 1)), nblks, cons(nth(0, ud), use_acc), cons(nth(1, ud), def_acc), cons(p_bm, param_acc), cons(ec_map, ec_acc), nth(2, ud))

# 240-bit live-out of a block over its successors `succs` (live-in words `st[4s..4s+3]`) into the scratch slots
# `st[9n..9n+3]`.
# local
# !unique: st: !i64-vec, -> !i64-vec
def xa_air_ra_liv_bm4_out(succs, n, param_vec, ec_map, a0, a1, a2, a3, st: list[int]) -> list[int]:
    if (succs is None):
        x = al_wrap((9 * n))
        return i64_vec_set(
            i64_vec_set(i64_vec_set(i64_vec_set(st, x, a0), al_wrap((x + 1)), a1), al_wrap((x + 2)), a2),
            al_wrap((x + 3)),
            a3
        )
    else:
        s = head(succs)
        if ((s >= 0) and (s < n)):
            sp = al_vec_ref(param_vec, s)
            ec = (None if vecp(ec_map) else xa_air_ra_alist_get_int(s, ec_map))
            b = al_wrap((4 * s))
            e0 = (xa_air_ra_bm_andnot(al_vec_ref(st, b), sp[0]) | (0 if (ec is None) else ec[0]))
            e1 = (xa_air_ra_bm_andnot(al_vec_ref(st, al_wrap((b + 1))), sp[1]) | (0 if (ec is None) else ec[1]))
            e2 = (xa_air_ra_bm_andnot(al_vec_ref(st, al_wrap((b + 2))), sp[2]) | (0 if (ec is None) else ec[2]))
            e3 = (xa_air_ra_bm_andnot(al_vec_ref(st, al_wrap((b + 3))), sp[3]) | (0 if (ec is None) else ec[3]))
            return xa_air_ra_liv_bm4_out(tail(succs), n, param_vec, ec_map, (a0 | e0), (a1 | e1), (a2 | e2), (a3 | e3), st)
        else:
            return xa_air_ra_liv_bm4_out(tail(succs), n, param_vec, ec_map, a0, a1, a2, a3, st)

# 240-bit worklist (see the bitmask solver section comment, W = 4).
# local
# !unique: st: !i64-vec
def xa_air_ra_liv_bm4_wl_loop(q, wl, k, e, blks, n, use_vec, def_vec, param_vec, ec_vec, pv, st: list[int], iters, max_iters):
    if (k < e):
        b = al_vec_ref(pv, al_wrap((al_wrap((2 * n)) + k)))
        if (wl >= 0):
            bit = al_wrap((1 << (b & 63)))
            if al_num_eq((wl & bit), 0):
                return xa_air_ra_liv_bm4_wl_loop(xa_air_ra_q_push(b, q), (wl | bit), al_wrap((k + 1)), e, blks, n, use_vec, def_vec, param_vec, ec_vec, pv, st, iters, max_iters)
            else:
                return xa_air_ra_liv_bm4_wl_loop(q, wl, al_wrap((k + 1)), e, blks, n, use_vec, def_vec, param_vec, ec_vec, pv, st, iters, max_iters)
        elif al_num_eq(al_vec_ref(st, al_wrap((al_wrap((8 * n)) + b))), 0):
            return xa_air_ra_liv_bm4_wl_loop(xa_air_ra_q_push(b, q), wl, al_wrap((k + 1)), e, blks, n, use_vec, def_vec, param_vec, ec_vec, pv, i64_vec_set(st, al_wrap((al_wrap((8 * n)) + b)), 1), iters, max_iters)
        else:
            return xa_air_ra_liv_bm4_wl_loop(q, wl, al_wrap((k + 1)), e, blks, n, use_vec, def_vec, param_vec, ec_vec, pv, st, iters, max_iters)
    elif al_truthy(xa_air_ra_q_empty_p(q)):
        return [st, iters, None]
    elif ((max_iters > 0) and (iters >= max_iters)):
        return [st, iters, True]
    else:
        pop = xa_air_ra_q_pop(q)
        bid = head(pop)
        q1 = tail(pop)
        st1: list[int] = (i64_vec_set(st, al_wrap((al_wrap((8 * n)) + bid)), 0) if (wl < 0) else st)  # !unique
        st2: list[int] = xa_air_ra_liv_bm4_out((al_vec_ref(blks, bid))[5], n, param_vec, al_vec_ref(ec_vec, bid), 0, 0, 0, 0, st1)  # !unique
        x = al_wrap((9 * n))
        no0 = al_vec_ref(st2, x)
        no1 = al_vec_ref(st2, al_wrap((x + 1)))
        no2 = al_vec_ref(st2, al_wrap((x + 2)))
        no3 = al_vec_ref(st2, al_wrap((x + 3)))
        uv = al_vec_ref(use_vec, bid)
        dv = al_vec_ref(def_vec, bid)
        ni0 = (uv[0] | xa_air_ra_bm_andnot(no0, dv[0]))
        ni1 = (uv[1] | xa_air_ra_bm_andnot(no1, dv[1]))
        ni2 = (uv[2] | xa_air_ra_bm_andnot(no2, dv[2]))
        ni3 = (uv[3] | xa_air_ra_bm_andnot(no3, dv[3]))
        ib = al_wrap((4 * bid))
        ob = al_wrap((al_wrap((4 * n)) + ib))
        in_same = (
            al_bool(al_num_eq(ni0, al_vec_ref(st2, ib))) and
            (
                al_bool(al_num_eq(ni1, al_vec_ref(st2, al_wrap((ib + 1))))) and
                (
                    al_bool(al_num_eq(ni2, al_vec_ref(st2, al_wrap((ib + 2))))) and
                    al_bool(al_num_eq(ni3, al_vec_ref(st2, al_wrap((ib + 3)))))
                )
            )
        )
        out_same = (
            al_bool(al_num_eq(no0, al_vec_ref(st2, ob))) and
            (
                al_bool(al_num_eq(no1, al_vec_ref(st2, al_wrap((ob + 1))))) and
                (
                    al_bool(al_num_eq(no2, al_vec_ref(st2, al_wrap((ob + 2))))) and
                    al_bool(al_num_eq(no3, al_vec_ref(st2, al_wrap((ob + 3)))))
                )
            )
        )
        st3: list[int] = (
            st2
            if al_truthy(out_same)
            else i64_vec_set(
                i64_vec_set(i64_vec_set(i64_vec_set(st2, ob, no0), al_wrap((ob + 1)), no1), al_wrap((ob + 2)), no2),
                al_wrap((ob + 3)),
                no3
            )
        )  # !unique
        st4: list[int] = (
            st3
            if al_truthy(in_same)
            else i64_vec_set(
                i64_vec_set(i64_vec_set(i64_vec_set(st3, ib, ni0), al_wrap((ib + 1)), ni1), al_wrap((ib + 2)), ni2),
                al_wrap((ib + 3)),
                ni3
            )
        )  # !unique
        wl1 = (wl if (wl < 0) else xa_air_ra_bm_andnot(wl, al_wrap((1 << (bid & 63)))))
        if al_truthy(in_same):
            return xa_air_ra_liv_bm4_wl_loop(q1, wl1, 0, 0, blks, n, use_vec, def_vec, param_vec, ec_vec, pv, st4, al_wrap((iters + 1)), max_iters)
        else:
            return xa_air_ra_liv_bm4_wl_loop(q1, wl1, xa_air_ra_lp_start(pv, bid), al_vec_ref(pv, bid), blks, n, use_vec, def_vec, param_vec, ec_vec, pv, st4, al_wrap((iters + 1)), max_iters)

# Decodes the 4-word sets of blocks [i, n) at word base `base` of a 240-bit solver state `st` into canonical
# ascending integer-set lists (a block vector).
def xa_air_ra_liv_bm4_decode(st, base, i, n, acc):
    if (i >= n):
        return xa_air_list_to_vec(reverse(acc))
    else:
        k = al_wrap((base + al_wrap((4 * i))))
        return xa_air_ra_liv_bm4_decode(st, base, al_wrap((i + 1)), n, cons(
            reverse(
                xa_air_ra_bm_to_list_rev(
                    al_vec_ref(st, al_wrap((k + 3))),
                    180,
                    xa_air_ra_bm_to_list_rev(
                        al_vec_ref(st, al_wrap((k + 2))),
                        120,
                        xa_air_ra_bm_to_list_rev(
                            al_vec_ref(st, al_wrap((k + 1))),
                            60,
                            xa_air_ra_bm_to_list_rev(al_vec_ref(st, k), 0, None)
                        )
                    )
                )
            ),
            acc
        ))

# General-solver liveness of `mfn` reporting the arena presence `has-a` found by a bitmask precompute (the fallback of
# the bitmask solvers for functions whose state vector would exceed the in-place size cap).
def xa_air_ra_liveness_general_ha(mfn, order, max_iters, has_a):
    g = xa_air_ra_liveness_general(mfn, order, max_iters)
    return [nth(0, g), nth(1, g), nth(2, g), nth(3, g), has_a]

# Stage-0 macro expanding one fixed-width (W = 2/4 words) bitmask liveness branch with zero indirection.
# macro
def xa_air_ra_liv_bm_dispatch(w, max_blks, pre_fn, wl_fn, dec_fn):
    pre = sym("pre#")
    front = sym("front#")
    wl = sym("wl#")
    eff = sym("eff#")
    res = sym("res#")
    st = sym("st#")
    return [sym("let"), [[pre, [pre_fn, sym("blks"), 0, sym("nblks"), None, None, None, None, None]]], [sym("cond"), [[sym("null"), pre], [sym("xa-air-ra-liveness-general"), sym("mfn"), sym("order"), sym("max-iters")]], [[sym("fx>"), sym("nblks"), max_blks], [sym("xa-air-ra-liveness-general-ha"), sym("mfn"), sym("order"), sym("max-iters"), [sym("nth"), 4, pre]]], [True, [sym("let*"), [[front, [sym("reverse"), sym("order")]], [wl, [sym("xa-air-ra-liv-st-wl"), front, sym("nblks")]], [eff, [sym("if"), [sym("and"), [sym("numberp"), sym("max-iters")], [sym("fx>"), sym("max-iters"), 0]], sym("max-iters"), [sym("fx*"), sym("nblks"), 32]]], [res, [wl_fn, [sym("cons"), front, None], wl, 0, 0, sym("blks"), sym("nblks"), [sym("nth"), 0, pre], [sym("nth"), 1, pre], [sym("nth"), 2, pre], [sym("nth"), 3, pre], [sym("xa-air-ra-liv-preds-pv"), sym("blks"), sym("nblks")], [sym("xa-air-ra-liv-st-new"), front, wl, w, sym("nblks")], 0, eff]], [st, [sym("nth"), 0, res]]], [sym("list"), [dec_fn, st, 0, 0, sym("nblks"), None], [dec_fn, st, [sym("fx*"), w, sym("nblks")], 0, sym("nblks"), None], [sym("nth"), 1, res], [sym("nth"), 2, res], [sym("nth"), 4, pre]]]]]]

# Sets bit `v` in `(nw+1)`-word `!i64-vec` `bv` (slot `nw` marks out-of-range); returns updated `bv`.
# local
# !unique: bv: !i64-vec, -> !i64-vec
def xa_air_ra_bmn_set(bv: list[int], v, nw: int, lim: int) -> list[int]:
    if ((not numberp(v)) or (v < 0) or (v >= lim)):
        return i64_vec_set(bv, nw, 1)
    else:
        w = al_wrap((v // 60))
        b = al_wrap((v - al_wrap((w * 60))))
        return i64_vec_set(bv, w, (al_vec_ref(bv, w) | al_wrap((1 << (b & 63)))))

# Fused single-function `!i64-vec` block use/def scanner (keeps both `uv` and `dv` uniquely owned without borrows).
# local
# !unique: uv: !i64-vec, dv: !i64-vec
def xa_air_ra_liv_bmn_blk_ud(minsts, i: int, n: int, nw: int, lim: int, uops, dops, uv: list[int], dv: list[int], has_a):
    if pairp(uops):
        v = head(uops)[1]
        if ((not numberp(v)) or (v < 0) or (v >= lim)):
            return xa_air_ra_liv_bmn_blk_ud(minsts, i, n, nw, lim, tail(uops), dops, i64_vec_set(uv, nw, 1), dv, has_a)
        else:
            w = al_wrap((v // 60))
            bit = al_wrap((1 << (al_wrap((v - al_wrap((w * 60)))) & 63)))
            return xa_air_ra_liv_bmn_blk_ud(minsts, i, n, nw, lim, tail(uops), dops, (
                i64_vec_set(uv, w, (al_vec_ref(uv, w) | bit))
                if al_num_eq((al_vec_ref(dv, w) & bit), 0)
                else uv
            ), dv, has_a)
    elif pairp(dops):
        return xa_air_ra_liv_bmn_blk_ud(minsts, i, n, nw, lim, None, tail(dops), uv, xa_air_ra_bmn_set(dv, head(dops)[1], nw, lim), has_a)
    elif (i >= n):
        if (al_num_eq(al_vec_ref(uv, nw), 0) and al_num_eq(al_vec_ref(dv, nw), 0)):
            return [uv, dv, has_a]
        else:
            return None
    else:
        mi = al_vec_ref(minsts, i)
        return xa_air_ra_liv_bmn_blk_ud(minsts, al_wrap((i + 1)), n, nw, lim, mi[1], mi[2], uv, dv, (has_a if al_truthy(has_a) else al_bool((not al_num_eq((mi[4] & 16), 0)))))

# Encodes vreg list `xs` into an `(nw+1)`-word `!i64-vec` (slot `nw` flags OOB).
# local
# !unique: bv: !i64-vec, -> !i64-vec
def xa_air_ra_bmn_from_list(xs, nw: int, lim: int, bv: list[int]) -> list[int]:
    if (xs is None):
        return bv
    else:
        return xa_air_ra_bmn_from_list(tail(xs), nw, lim, xa_air_ra_bmn_set(bv, head(xs), nw, lim))

# Encodes edge-copy source vreg IDs into `(nw+1)`-word `!i64-vec` `bv` (slot `nw` flags OOB).
# local
# !unique: bv: !i64-vec, -> !i64-vec
def xa_air_ra_liv_bmn_ec_srcs(pairs, nw: int, lim: int, bv: list[int]) -> list[int]:
    if (pairs is None):
        return bv
    else:
        return xa_air_ra_liv_bmn_ec_srcs(tail(pairs), nw, lim, xa_air_ra_bmn_set(bv, tail(head(pairs)), nw, lim))

# Bitwise-ORs `nw` words of `b` into `!i64-vec` `a`.
# local
# !unique: a: !i64-vec, -> !i64-vec
def xa_air_ra_bmn_or_into(w: int, nw: int, a: list[int], b) -> list[int]:
    if (w >= nw):
        return a
    else:
        return xa_air_ra_bmn_or_into(al_wrap((w + 1)), nw, i64_vec_set(a, w, (al_vec_ref(a, w) | al_vec_ref(b, w))), b)

# Builds a per-successor assoc list of `nw`-word edge-copy source `i64-vec`s, or nil on out-of-range.
# local
def xa_air_ra_liv_bmn_ec_map(ecs, nw: int, lim: int, ec_map):
    if (ecs is None):
        if (ec_map is None):
            return []
        else:
            return ec_map
    else:
        e = head(ecs)
        sbid = nth(0, e)
        srcs: list[int] = xa_air_ra_liv_bmn_ec_srcs(nth(1, e), nw, lim, ([0] * (al_wrap((nw + 1)))))  # !unique
        if (not al_num_eq(al_vec_ref(srcs, nw), 0)):
            return None
        else:
            prev = (None if vecp(ec_map) else xa_air_ra_alist_get_int(sbid, ec_map))
            merged = (srcs if (prev is None) else xa_air_ra_bmn_or_into(0, nw, srcs, prev))
            return xa_air_ra_liv_bmn_ec_map(tail(ecs), nw, lim, xa_air_ra_alist_put_int(sbid, merged, (None if vecp(ec_map) else ec_map), None))

# Precomputes `nw`-word bitmask tables and arena presence across all blocks.
# local
def xa_air_ra_liv_bmn_pre(blks, i: int, nblks: int, nw: int, lim: int, use_acc, def_acc, param_acc, ec_acc, has_a):
    if (i >= nblks):
        return [
            xa_air_list_to_vec(reverse(use_acc)),
            xa_air_list_to_vec(reverse(def_acc)),
            xa_air_list_to_vec(reverse(param_acc)),
            xa_air_list_to_vec(reverse(ec_acc)),
            has_a
        ]
    else:
        blk = al_vec_ref(blks, i)
        minsts = blk[4]
        ud = xa_air_ra_liv_bmn_blk_ud(minsts, 0, al_len(minsts), nw, lim, None, None, ([0] * (al_wrap((nw + 1)))), ([0] * (al_wrap((nw + 1)))), has_a)
        if (ud is None):
            return None
        else:
            p_bm = xa_air_ra_bmn_from_list(blk[3], nw, lim, ([0] * (al_wrap((nw + 1)))))
            if (not al_num_eq(al_vec_ref(p_bm, nw), 0)):
                return None
            else:
                ec_map = xa_air_ra_liv_bmn_ec_map(blk[6], nw, lim, None)
                if (ec_map is None):
                    return None
                else:
                    return xa_air_ra_liv_bmn_pre(blks, al_wrap((i + 1)), nblks, nw, lim, cons(nth(0, ud), use_acc), cons(nth(1, ud), def_acc), cons(p_bm, param_acc), cons(ec_map, ec_acc), nth(2, ud))

# Zeros `nw` scratch words starting at `scr` in `!i64-vec` `st`.
# local
# !unique: st: !i64-vec, -> !i64-vec
def xa_air_ra_liv_bmn_zero(j: int, nw: int, scr: int, st: list[int]) -> list[int]:
    if (j >= nw):
        return st
    else:
        return xa_air_ra_liv_bmn_zero(al_wrap((j + 1)), nw, scr, i64_vec_set(st, al_wrap((scr + j)), 0))

# ORs one successor's `(live-in(s) & ~param(s)) | ec(b->s)` into scratch `[scr, scr + nw)`.
# local
# !unique: st: !i64-vec, -> !i64-vec
def xa_air_ra_liv_bmn_or_succ(j: int, nw: int, sbase: int, scr: int, sp, ec, st: list[int]) -> list[int]:
    if (j >= nw):
        return st
    else:
        e = (xa_air_ra_bm_andnot(al_vec_ref(st, al_wrap((sbase + j))), al_vec_ref(sp, j)) | (0 if (ec is None) else al_vec_ref(ec, j)))
        cur = al_vec_ref(st, al_wrap((scr + j)))
        nv = (cur | e)
        return xa_air_ra_liv_bmn_or_succ(al_wrap((j + 1)), nw, sbase, scr, sp, ec, (st if al_num_eq(nv, cur) else i64_vec_set(st, al_wrap((scr + j)), nv)))

# Accumulates `nw`-word live-out over successors `succs` into scratch `[scr, scr + nw)`.
# local
# !unique: st: !i64-vec, -> !i64-vec
def xa_air_ra_liv_bmn_out(succs, n: int, nw: int, scr: int, param_vec, ec_map, st: list[int]) -> list[int]:
    if (succs is None):
        return st
    else:
        s = head(succs)
        if ((s >= 0) and (s < n)):
            sp = al_vec_ref(param_vec, s)
            ec = (None if vecp(ec_map) else xa_air_ra_alist_get_int(s, ec_map))
            return xa_air_ra_liv_bmn_out(tail(succs), n, nw, scr, param_vec, ec_map, xa_air_ra_liv_bmn_or_succ(0, nw, al_wrap((nw * s)), scr, sp, ec, st))
        else:
            return xa_air_ra_liv_bmn_out(tail(succs), n, nw, scr, param_vec, ec_map, st)

# Commits scratch live-out and recomputes live-in for block `bid`, setting `st[scr]` to 1 iff live-in changed.
# local
# !unique: st: !i64-vec, -> !i64-vec
def xa_air_ra_liv_bmn_commit(j: int, nw: int, ib: int, ob: int, scr: int, uv, dv, chg: int, st: list[int]) -> list[int]:
    if (j >= nw):
        return i64_vec_set(st, scr, chg)
    else:
        no = al_vec_ref(st, al_wrap((scr + j)))
        ni = (al_vec_ref(uv, j) | xa_air_ra_bm_andnot(no, al_vec_ref(dv, j)))
        oi = al_vec_ref(st, al_wrap((ib + j)))
        oo = al_vec_ref(st, al_wrap((ob + j)))
        st1: list[int] = (st if al_num_eq(no, oo) else i64_vec_set(st, al_wrap((ob + j)), no))  # !unique
        st2: list[int] = (st1 if al_num_eq(ni, oi) else i64_vec_set(st1, al_wrap((ib + j)), ni))  # !unique
        return xa_air_ra_liv_bmn_commit(al_wrap((j + 1)), nw, ib, ob, scr, uv, dv, (chg if al_num_eq(ni, oi) else 1), st2)

# General `nw`-word FIFO worklist liveness solver (same termination/truncation contract as 60/120/240-bit solvers).
# local
# !unique: st: !i64-vec
def xa_air_ra_liv_bmn_wl(q, wl, k: int, e: int, cx, st: list[int], iters: int):
    blks = cx[0]
    n = cx[1]
    nw = cx[2]
    fbase = cx[3]
    scr = cx[4]
    pv = cx[9]
    max_iters = cx[10]
    if (k < e):
        b = al_vec_ref(pv, al_wrap((al_wrap((2 * n)) + k)))
        if (wl >= 0):
            bit = al_wrap((1 << (b & 63)))
            if al_num_eq((wl & bit), 0):
                return xa_air_ra_liv_bmn_wl(xa_air_ra_q_push(b, q), (wl | bit), al_wrap((k + 1)), e, cx, st, iters)
            else:
                return xa_air_ra_liv_bmn_wl(q, wl, al_wrap((k + 1)), e, cx, st, iters)
        elif al_num_eq(al_vec_ref(st, al_wrap((fbase + b))), 0):
            return xa_air_ra_liv_bmn_wl(xa_air_ra_q_push(b, q), wl, al_wrap((k + 1)), e, cx, i64_vec_set(st, al_wrap((fbase + b)), 1), iters)
        else:
            return xa_air_ra_liv_bmn_wl(q, wl, al_wrap((k + 1)), e, cx, st, iters)
    elif al_truthy(xa_air_ra_q_empty_p(q)):
        return [st, iters, None]
    elif ((max_iters > 0) and (iters >= max_iters)):
        return [st, iters, True]
    else:
        pop = xa_air_ra_q_pop(q)
        bid = head(pop)
        q1 = tail(pop)
        st1: list[int] = (i64_vec_set(st, al_wrap((fbase + bid)), 0) if (wl < 0) else st)  # !unique
        st2: list[int] = xa_air_ra_liv_bmn_out((al_vec_ref(blks, bid))[5], n, nw, scr, cx[7], al_vec_ref(cx[8], bid), xa_air_ra_liv_bmn_zero(0, nw, scr, st1))  # !unique
        ib = al_wrap((nw * bid))
        ob = al_wrap((al_wrap((nw * n)) + ib))
        st3: list[int] = xa_air_ra_liv_bmn_commit(0, nw, ib, ob, scr, al_vec_ref(cx[5], bid), al_vec_ref(cx[6], bid), 0, st2)  # !unique
        chg = al_vec_ref(st3, scr)
        wl1 = (wl if (wl < 0) else xa_air_ra_bm_andnot(wl, al_wrap((1 << (bid & 63)))))
        if al_num_eq(chg, 0):
            return xa_air_ra_liv_bmn_wl(q1, wl1, 0, 0, cx, st3, al_wrap((iters + 1)))
        else:
            return xa_air_ra_liv_bmn_wl(q1, wl1, xa_air_ra_lp_start(pv, bid), al_vec_ref(pv, bid), cx, st3, al_wrap((iters + 1)))

# Decodes `nw` words at `[k, k + nw)` into a reversed ascending integer list.
# local
def xa_air_ra_liv_bmn_dec_words(st, k: int, w: int, nw: int, acc):
    if (w >= nw):
        return acc
    else:
        return xa_air_ra_liv_bmn_dec_words(st, k, al_wrap((w + 1)), nw, xa_air_ra_bm_to_list_rev(al_vec_ref(st, al_wrap((k + w))), al_wrap((60 * w)), acc))

# Decodes `nw`-word sets of blocks `[i, n)` at word base `base` into canonical ascending integer-set lists.
# local
def xa_air_ra_liv_bmn_decode(st, base: int, nw: int, i: int, n: int, acc):
    if (i >= n):
        return xa_air_list_to_vec(reverse(acc))
    else:
        return xa_air_ra_liv_bmn_decode(st, base, nw, al_wrap((i + 1)), n, cons(
            reverse(xa_air_ra_liv_bmn_dec_words(st, al_wrap((base + al_wrap((nw * i)))), 0, nw, None)),
            acc
        ))

# General `nw`-word bitmask liveness driver for `240 < nv <= 2400` when state size fits within 4000 slots.
# local
def xa_air_ra_liveness_bmn(mfn, blks, nblks: int, nw: int, order, max_iters):
    lim = al_wrap((60 * nw))
    pre = xa_air_ra_liv_bmn_pre(blks, 0, nblks, nw, lim, None, None, None, None, None)
    if (pre is None):
        return xa_air_ra_liveness_general(mfn, order, max_iters)
    else:
        front = reverse(order)
        wl = xa_air_ra_liv_st_wl(front, nblks)
        eff = (max_iters if (numberp(max_iters) and (max_iters > 0)) else al_wrap((nblks * 32)))
        fbase = al_wrap((al_wrap((2 * nw)) * nblks))
        cx = [
            blks,
            nblks,
            nw,
            fbase,
            al_wrap((fbase + nblks)),
            nth(0, pre),
            nth(1, pre),
            nth(2, pre),
            nth(3, pre),
            xa_air_ra_liv_preds_pv(blks, nblks),
            eff
        ]
        res = xa_air_ra_liv_bmn_wl(cons(front, None), wl, 0, 0, cx, xa_air_ra_liv_st_new(front, wl, nw, nblks), 0)
        st = nth(0, res)
        return [
            xa_air_ra_liv_bmn_decode(st, 0, nw, 0, nblks, None),
            xa_air_ra_liv_bmn_decode(st, al_wrap((nw * nblks)), nw, 0, nblks, None),
            nth(1, res),
            nth(2, res),
            nth(4, pre)
        ]

# Top-level liveness entry point dispatching to 60-bit, 120-bit, 240-bit, or general W-word bitmask solvers before
# falling back to sorted integer sets; returns `(live-in live-out iters truncated-p has-arena-p)`.
def xa_air_ra_liveness(mfn, order, max_iters):
    blks = mfn[3]
    nblks = al_len(blks)
    vregs = mfn[2]
    nv = al_len(vregs)
    if al_num_eq(nblks, 0):
        return [[], [], 0, None, None]
    elif ((nv <= 60) and al_truthy(xa_air_ra_liv_vregs_lim_ok_p(vregs, 0, nv, 60))):
        pre = xa_air_ra_liv_bm_precompute_loop(blks, 0, nblks, None, None, None, None, None)
        if (pre is None):
            return xa_air_ra_liveness_general(mfn, order, max_iters)
        elif (nblks > 1333):
            return xa_air_ra_liveness_general_ha(mfn, order, max_iters, nth(4, pre))
        else:
            init_front = reverse(order)
            wl = xa_air_ra_liv_st_wl(init_front, nblks)
            eff_max = (max_iters if (numberp(max_iters) and (max_iters > 0)) else al_wrap((nblks * 32)))
            res = xa_air_ra_liv_bm_wl_loop(cons(init_front, None), wl, 0, 0, blks, nblks, nth(0, pre), nth(1, pre), nth(2, pre), nth(3, pre), xa_air_ra_liv_preds_pv(blks, nblks), xa_air_ra_liv_st_new(init_front, wl, 1, nblks), 0, eff_max)
            sets = xa_air_ra_liv_bm_decode(0, nblks, nth(0, res), None, None)
            return [head(sets), tail(sets), nth(1, res), nth(2, res), nth(4, pre)]
    elif ((nv <= 120) and al_truthy(xa_air_ra_liv_vregs_lim_ok_p(vregs, 0, nv, 120))):
        return xa_air_ra_liv_bm_dispatch(2, 799, xa_air_ra_liv_bm2_precompute, xa_air_ra_liv_bm2_wl_loop, xa_air_ra_liv_bm2_decode)
    elif ((nv <= 240) and al_truthy(xa_air_ra_liv_vregs_lim_ok_p(vregs, 0, nv, 240))):
        return xa_air_ra_liv_bm_dispatch(4, 443, xa_air_ra_liv_bm4_precompute, xa_air_ra_liv_bm4_wl_loop, xa_air_ra_liv_bm4_decode)
    elif ((nv <= 2400) and
        al_truthy((
            lambda nw:
                (
                    xa_air_ra_liv_vregs_lim_ok_p(vregs, 0, nv, al_wrap((60 * nw)))
                    if (al_wrap((al_wrap((al_wrap((al_wrap((2 * nw)) * nblks)) + nblks)) + nw)) <= 4000)
                    else None
                )
        )(al_wrap((al_wrap((nv + 59)) // 60))))):
        return xa_air_ra_liveness_bmn(mfn, blks, nblks, al_wrap((al_wrap((nv + 59)) // 60)), order, max_iters)
    else:
        return xa_air_ra_liveness_general(mfn, order, max_iters)

# Accessor for the virtual register ID of a live interval.
def xa_air_ra_iv_vid(iv):
    return iv[0]

# Accessor for the first linear program position where the interval is live (`-1` if unreferenced).
def xa_air_ra_iv_start(iv):
    return iv[2]

# Accessor for crossed call, safepoint and clobber positions. Checked intervals carry a list; allocator records
# carry nil, `crossed` or `csp` (includes a cold safepoint); `span` means only the linear span is known.
def xa_air_ra_iv_xp(iv):
    if (al_len(iv) > 11):
        return iv[11]
    else:
        return sym("span")

# Accessor for the vregs edge-copied into this interval's block parameter (its copy sources), or nil.
def xa_air_ra_iv_ein(iv):
    if (al_len(iv) > 12):
        return iv[12]
    else:
        return None

# Accessor for the block parameters this interval's vreg is edge-copied into, or nil.
def xa_air_ra_iv_eout(iv):
    if (al_len(iv) > 13):
        return iv[13]
    else:
        return None

# Accessor for the exact live ranges `((lo . hi) ...)` (ascending, disjoint, closed), or the single span range when the
# record carries none (single-block and fast-allocator intervals).
def xa_air_ra_iv_ranges(iv):
    rs = (iv[14] if (al_len(iv) > 14) else None)
    if (rs is None):
        return [cons(iv[2], iv[3])]
    else:
        return rs

# Accessor for the copy-class root: the single-def vreg whose bits this pure re-typing copy holds, or nil.
def xa_air_ra_iv_croot(iv):
    if (al_len(iv) > 15):
        return iv[15]
    else:
        return None

# Secondary tie of an interval (x86-64 commutative ops): the second operand, whose register the destination takes
# when the first operand's is busy (the backend then operates on it in place), or nil.
def xa_air_ra_iv_tied2(iv):
    if (al_len(iv) > 17):
        return iv[17]
    else:
        return None

# Copy-class identity of an interval: its class root when it is a pure copy, else its own vreg ID.
def xa_air_ra_iv_class(iv):
    r = xa_air_ra_iv_croot(iv)
    if (r is None):
        return iv[0]
    else:
        return r

# Accessor for the list of all built live intervals inside an `ra-ivinfo` bundle.
def xa_air_ra_ivinfo_ivs(info):
    return info[1]

# Accessor for the list of `(start . end)` hardware condition-flag live ranges.
def xa_air_ra_ivinfo_flag_ranges(info):
    return info[2]

# Accessor for the ordered list of linear safepoint instruction positions.
def xa_air_ra_ivinfo_safepoints(info):
    return info[3]

# Accessor for the ordered list of linear non-tail call instruction positions.
def xa_air_ra_ivinfo_calls(info):
    return info[4]

# Accessor for explicit `(pos . reg-list)` clobber records collected during interval numbering.
def xa_air_ra_ivinfo_clobbers(info):
    return info[5]

# Accessor for `(ae-pos res-vids closing-rid)` descriptors driving arena-exit root scrubbing.
def xa_air_ra_ivinfo_arena_exits(info):
    return info[6]

# Accessor for the map from block ID to `(blk-start . blk-end)` linear position bounds.
def xa_air_ra_ivinfo_blk_spans(info):
    return info[7]

# Accessor for linear positions where a MIR op illegally clobbers live hardware flags.
def xa_air_ra_ivinfo_flag_clobs(info):
    return info[9]

# Accessor for the ascending cold-safepoint positions (nil for bundles built before the full interval walk).
def xa_air_ra_ivinfo_csps(info):
    if (al_len(info) > 10):
        return info[10]
    else:
        return None

# Accessor for the soft fixed-operand uses `(reg pos . vid)` of non-call instructions, latest first (nil for bundles
# built without the interval walk).
def xa_air_ra_ivinfo_soft(info):
    if (al_len(info) > 11):
        return info[11]
    else:
        return None

# Accessor for the clobber structure built with the intervals for a target (records in compact crossing form with
# clobber masks), or nil for the checker's bundles.
def xa_air_ra_ivinfo_clob_map(info):
    if (al_len(info) > 12):
        return info[12]
    else:
        return None

# Assign unique deterministic integer region IDs (1, 2, ...) to each arena-enter site (bid . idx)
# Packs a `(bid, inst-idx)` arena-enter coordinate into a unique integer map key.
def xa_air_ra_arena_id_key(bid, idx):
    return al_wrap((al_wrap((bid * 65536)) + idx))

# Scans one block's instructions and assigns sequential positive region IDs to each `h.arena.enter` site.
def xa_air_ra_assign_arena_ids_insts(minsts, i, n, bid, next_rid, id_map):
    if (i >= n):
        return cons(next_rid, id_map)
    else:
        fl = (al_vec_ref(minsts, i))[4]
        if (not al_num_eq((fl & 16), 0)):
            return xa_air_ra_assign_arena_ids_insts(minsts, al_wrap((i + 1)), n, bid, al_wrap((next_rid + 1)), map_put(id_map, xa_air_ra_arena_id_key(bid, i), next_rid))
        else:
            return xa_air_ra_assign_arena_ids_insts(minsts, al_wrap((i + 1)), n, bid, next_rid, id_map)

# Assigns deterministic integer arena region IDs across all blocks of a MIR function.
def xa_air_ra_assign_arena_ids_blks(blks, i, n, next_rid, id_map):
    if (i >= n):
        return id_map
    else:
        blk = al_vec_ref(blks, i)
        minsts = blk[4]
        r = xa_air_ra_assign_arena_ids_insts(minsts, 0, al_len(minsts), i, next_rid, id_map)
        return xa_air_ra_assign_arena_ids_blks(blks, al_wrap((i + 1)), n, head(r), tail(r))

# Forward CFG propagation of explicit arena region stack (list of enclosing rid ints, innermost at car).
# Steps enclosing arena and catch stacks through a block's instructions, snapshotting `(hid astk cstk)` at each
# `h.catch.enter` site (`ce-rem`: ascending `(inst-idx . handler-bid)`); returns `(vec astk cstk snapshots)`.
def xa_air_ra_arena_blk_step(minsts, i, n, bid, id_map, astk, cstk, ce_rem, h_acc):
    if (i >= n):
        return [astk, cstk, reverse(h_acc)]
    else:
        fl = xa_air_ra_minst_flags(al_vec_ref(minsts, i))
        ce_hit = (pairp(ce_rem) and al_bool(al_num_eq(head(head(ce_rem)), i)))
        ce_next = (tail(ce_rem) if al_truthy(ce_hit) else ce_rem)
        h_acc1 = (cons([tail(head(ce_rem)), astk, cstk], h_acc) if al_truthy(ce_hit) else h_acc)
        cstk1 = (cons(tail(head(ce_rem)), cstk) if al_truthy(ce_hit) else ((tail(cstk) if pairp(cstk) else None) if (not al_num_eq((fl & 128), 0)) else cstk))
        astk1 = ((
            lambda rid0:
                (lambda rid: cons(rid, astk))((1 if (rid0 is None) else rid0))
        )(id_map.get(xa_air_ra_arena_id_key(bid, i))) if (not al_num_eq((fl & 16), 0)) else ((tail(astk) if pairp(astk) else None) if (not al_num_eq((fl & 32), 0)) else astk))
        return xa_air_ra_arena_blk_step(minsts, al_wrap((i + 1)), n, bid, id_map, astk1, cstk1, ce_next, h_acc1)

# Propagates handler entry arena and catch stacks captured at `h.catch.enter` sites to unvisited handlers.
def xa_air_ra_arena_prop_handlers(h_edges, nblks, arena_in, cstk_in, q, vis):
    if (h_edges is None):
        return [arena_in, cstk_in, q, vis]
    else:
        he = head(h_edges)
        s = nth(0, he)
        h_astk = nth(1, he)
        h_cstk = nth(2, he)
        if ((s >= 0) and (s < nblks) and (not (s in vis))):
            return xa_air_ra_arena_prop_handlers(tail(h_edges), nblks, map_put(arena_in, s, h_astk), map_put(cstk_in, s, h_cstk), xa_air_ra_q_push(s, q), map_put(vis, s, True))
        else:
            return xa_air_ra_arena_prop_handlers(tail(h_edges), nblks, arena_in, cstk_in, q, vis)

# Propagates a block's exit arena and catch stacks to unvisited normal CFG successors on the BFS queue. Its
# abnormal catch edges are not among them: their handlers enter with the snapshot of their own `h.catch.enter`.
def xa_air_ra_arena_prop_succs(succs, out_astk, out_cstk, nblks, arena_in, cstk_in, q, vis):
    if (succs is None):
        return [arena_in, cstk_in, q, vis]
    else:
        s = head(succs)
        if ((s >= 0) and (s < nblks) and (not (s in vis))):
            return xa_air_ra_arena_prop_succs(tail(succs), out_astk, out_cstk, nblks, map_put(arena_in, s, out_astk), map_put(cstk_in, s, out_cstk), xa_air_ra_q_push(s, q), map_put(vis, s, True))
        else:
            return xa_air_ra_arena_prop_succs(tail(succs), out_astk, out_cstk, nblks, arena_in, cstk_in, q, vis)

# Forward CFG BFS computing each reachable block's entry arena region stack and active catch stack.
def xa_air_ra_arena_wl_loop(q, vis, blks, nblks, id_map, arena_in, cstk_in):
    if al_truthy(xa_air_ra_q_empty_p(q)):
        return cons(arena_in, cstk_in)
    else:
        pop = xa_air_ra_q_pop(q)
        bid = head(pop)
        q1 = tail(pop)
        blk = al_vec_ref(blks, bid)
        in_astk = arena_in.get(bid)
        in_cstk = cstk_in.get(bid)
        minsts = xa_air_ra_mblk_minsts(blk)
        step = xa_air_ra_arena_blk_step(minsts, 0, al_len(minsts), bid, id_map, in_astk, in_cstk, xa_air_ra_mblk_catch_enters(blk), None)
        r1 = xa_air_ra_arena_prop_handlers(step[2], nblks, arena_in, cstk_in, q1, vis)
        res = xa_air_ra_arena_prop_succs(xa_air_ra_mblk_norm_succs(blk), step[0], step[1], nblks, r1[0], r1[1], r1[2], r1[3])
        return xa_air_ra_arena_wl_loop(res[2], res[3], blks, nblks, id_map, res[0], res[1])

# True when two arena region stacks are the same list of region ids.
def xa_air_ra_arena_stk_eq_p(a, b):
    if (a is None):
        return al_bool((b is None))
    elif (b is None):
        return None
    elif (not al_num_eq(head(a), head(b))):
        return None
    else:
        return xa_air_ra_arena_stk_eq_p(tail(a), tail(b))

# True when target block `s` is in range and was either never reached by the forward pass or reached with a
# different region stack than `stk`, leaving its entry region undetermined.
def xa_air_ra_arena_snap_conflict_p(s, stk, nblks, arena_in):
    return (
        al_bool((s >= 0)) and
        (
            al_bool((s < nblks)) and
            (
                al_bool((not (s in arena_in))) or
                al_bool((not al_truthy(xa_air_ra_arena_stk_eq_p(arena_in.get(s), stk))))
            )
        )
    )

# Returns the first handler block id whose `h.catch.enter` snapshot disagrees with its recorded entry stack, or nil.
def xa_air_ra_arena_hsnap_conflict_blk(hsnaps, nblks, arena_in):
    if (hsnaps is None):
        return None
    else:
        he = head(hsnaps)
        s = nth(0, he)
        if al_truthy(xa_air_ra_arena_snap_conflict_p(s, nth(1, he), nblks, arena_in)):
            return s
        else:
            return xa_air_ra_arena_hsnap_conflict_blk(tail(hsnaps), nblks, arena_in)

# Returns the first normal successor block id whose recorded entry stack is missing or disagrees with `stk`, or nil.
# A jump, branch or back edge into a handler is checked like any other edge; an abnormal catch edge is not in the
# list, since its unwind leaves from inside the block and xa-air-ra-arena-hsnap-conflict-blk settles its snapshot.
def xa_air_ra_arena_succ_conflict_blk(succs, stk, nblks, arena_in):
    if (succs is None):
        return None
    else:
        s = head(succs)
        if ((s < 0) or (s >= nblks)):
            return xa_air_ra_arena_succ_conflict_blk(tail(succs), stk, nblks, arena_in)
        elif ((not (s in arena_in)) or (not al_truthy(xa_air_ra_arena_stk_eq_p(arena_in.get(s), stk)))):
            return s
        else:
            return xa_air_ra_arena_succ_conflict_blk(tail(succs), stk, nblks, arena_in)

# Returns the target block id of the first merge reached with two different arena region stacks, else nil.
# Checks `h.catch.enter` snapshots and normal edges (xa-air-ra-mblk-norm-succs) strictly over reached blocks, so an
# unreachable `h.catch.enter` exempts nothing and no normal edge into a handler is skipped.
def xa_air_ra_arena_conflict_blk(blks, i, nblks, id_map, arena_in, cstk_in):
    if (i >= nblks):
        return None
    elif (not (i in arena_in)):
        return xa_air_ra_arena_conflict_blk(blks, al_wrap((i + 1)), nblks, id_map, arena_in, cstk_in)
    else:
        blk = al_vec_ref(blks, i)
        minsts = xa_air_ra_mblk_minsts(blk)
        step = xa_air_ra_arena_blk_step(minsts, 0, al_len(minsts), i, id_map, arena_in.get(i), cstk_in.get(i), xa_air_ra_mblk_catch_enters(blk), None)
        hc = xa_air_ra_arena_hsnap_conflict_blk(step[2], nblks, arena_in)
        if (not (hc is None)):
            return hc
        else:
            sc = xa_air_ra_arena_succ_conflict_blk(xa_air_ra_mblk_norm_succs(blk), step[0], nblks, arena_in)
            if (not (sc is None)):
                return sc
            else:
                return xa_air_ra_arena_conflict_blk(blks, al_wrap((i + 1)), nblks, id_map, arena_in, cstk_in)

# Runs the forward region pass over a MIR block vector and returns `(id-map arena-in conflict-bid cstk-in)` without
# refusing anything, so the allocator can raise the refusal while self-tests and checkers inspect conflicts cleanly.
def xa_air_ra_arena_cfg_probe(blks):
    nblks = al_len(blks)
    if al_num_eq(nblks, 0):
        return [{}, {}, None, {}]
    else:
        id_map = xa_air_ra_assign_arena_ids_blks(blks, 0, nblks, 1, {})
        if al_num_eq(al_len(id_map), 0):
            return [id_map, {}, None, {}]
        else:
            init_q = xa_air_ra_q_push(0, cons(None, None))
            init_vis = map_put({}, 0, True)
            wl = xa_air_ra_arena_wl_loop(init_q, init_vis, blks, nblks, id_map, map_put({}, 0, None), map_put({}, 0, None))
            arena_in = head(wl)
            cstk_in = tail(wl)
            return [id_map, arena_in, xa_air_ra_arena_conflict_blk(blks, 0, nblks, id_map, arena_in, cstk_in), cstk_in]

# Builds the `(id-map . arena-in)` arena region context needed to tag arena-born vregs and exit sites, raising
# when an edge disagrees about its target's stack. Guessing the first stack seen leaves dead roots of the other
# region rooted into rewound memory, and widening every region into one lets the fast allocator zero live values.
def xa_air_ra_compute_arena_cfg(blks, order):
    pr = xa_air_ra_arena_cfg_probe(blks)
    bid = nth(2, pr)
    if (bid is None):
        return cons(nth(0, pr), nth(1, pr))
    else:
        raise RuntimeError(("air-ra: ambiguous arena region stack at block " + (str(bid) + (" (" + (str(xa_air_ra_mblk_name(al_vec_ref(blks, bid))) + "): it is reached with two different enclosing with-arena regions")))))

# Marks non-parameter vregs live-in to any catch handler block as must-spill so unwinding restores them safely.
def xa_air_ra_compute_must_spill_loop(blks, ord, live_in, m):
    if (ord is None):
        return m
    else:
        bid = head(ord)
        blk = al_vec_ref(blks, bid)
        if al_truthy(blk[7]):
            lin = al_vec_ref(live_in, bid)
            ps = xa_air_ra_iset_from_list(blk[3])
            nonp = xa_air_ra_iset_diff(lin, ps)
            return xa_air_ra_compute_must_spill_loop(blks, tail(ord), live_in, xa_air_ra_wl_set_loop(nonp, m))
        else:
            return xa_air_ra_compute_must_spill_loop(blks, tail(ord), live_in, m)

# Widens a vreg's `[start, end]` linear span to include `pos`, initializing it if first seen.
def xa_air_ra_iv_extend_span(vid: int, pos: int, spans: XaAirRaSpanMap) -> XaAirRaSpanMap:
    sp = spans.get(vid)
    if (sp is None):
        return map_put(spans, vid, cons(pos, pos))
    else:
        s0 = head(sp)
        e0 = tail(sp)
        if ((pos >= s0) and (pos <= e0)):
            return spans
        else:
            return map_put(spans, vid, cons(xa_air_ra_min2(s0, pos), xa_air_ra_max2(e0, pos)))

# Records a vreg's span start at its first sighting; the forward interval walk visits positions in non-decreasing
# order, so the first sighting is the minimum (span ends are found by the reverse pass `xa-air-ra-iv-rev-blks`).
def xa_air_ra_iv_note_start(vid: int, pos: int, starts: XaAirRaIntMap) -> XaAirRaIntMap:
    if (vid in starts):
        return starts
    else:
        return map_put(starts, vid, pos)

# Start update for an early-clobber def at `ipos`: the only event that can sit below an already-recorded start,
# namely a normal def (`ipos+1`) of the same vreg listed earlier in the same instruction; keeps the minimum.
def xa_air_ra_iv_note_start_min(vid, pos, starts):
    cur = starts.get(vid)
    if ((cur is None) or (pos < cur)):
        return map_put(starts, vid, pos)
    else:
        return starts

# Records span starts for every vreg ID in a list (such as block live-in or live-out sets) at `pos`.
def xa_air_ra_iv_note_start_vids(vids: XaAirRaIset, pos: int, starts: XaAirRaIntMap) -> XaAirRaIntMap:
    if (vids is None):
        return starts
    else:
        return xa_air_ra_iv_note_start_vids(tail(vids), pos, xa_air_ra_iv_note_start(head(vids), pos, starts))

# Records span starts (when `st-p`) for an instruction's use operands at `ipos` and prepends a `(vid . reg)` event
# to `fixed-ev` per fixed-register use (the first one per vreg in program order becomes its preference).
def xa_air_ra_iv_extend_uses(uses, ipos, st_p, spans, fixed_ev):
    if (uses is None):
        return cons(spans, fixed_ev)
    else:
        u = head(uses)
        vid = u[1]
        con = u[2]
        sp1 = (xa_air_ra_iv_note_start(vid, ipos, spans) if al_truthy(st_p) else spans)
        fe1 = (
            cons(cons(vid, nth(1, con)), fixed_ev)
            if (pairp(con) and al_eq(head(con), sym("fixed")))
            else fixed_ev
        )
        return xa_air_ra_iv_extend_uses(tail(uses), ipos, st_p, sp1, fe1)

# Records span starts (when `st-p`) for def operands (at `ipos` for early-clobber, `ipos+1` otherwise), fixed and
# tied hint events (`(vid . reg)`, `(vid . src)`), and arena metadata.
def xa_air_ra_iv_extend_defs(defs, uses, ipos, cur_rid, st_p, spans, fixed_ev, tied_ev, arena_m):
    if (defs is None):
        return [spans, fixed_ev, tied_ev, arena_m]
    else:
        d = head(defs)
        vid = d[1]
        con = d[2]
        dpos = (ipos if al_eq(con, sym("early")) else al_wrap((ipos + 1)))
        sp1 = (spans if (not al_truthy(st_p)) else (xa_air_ra_iv_note_start_min(vid, dpos, spans) if al_eq(con, sym("early")) else xa_air_ra_iv_note_start(vid, dpos, spans)))
        fm1 = (
            cons(cons(vid, nth(1, con)), fixed_ev)
            if (pairp(con) and al_eq(head(con), sym("fixed")))
            else fixed_ev
        )
        tm1 = (
            (
                lambda uidx:
                    (
                        cons(cons(vid, (nth(uidx, uses))[1]), tied_ev)
                        if (numberp(uidx) and (uidx >= 0) and (uidx < xa_list_len(uses)))
                        else tied_ev
                    )
            )(nth(1, con))
            if (pairp(con) and al_eq(head(con), sym("tied")) and pairp(tail(con)))
            else tied_ev
        )
        am1 = (map_put(arena_m, vid, cur_rid) if (not (cur_rid is None)) else arena_m)
        return xa_air_ra_iv_extend_defs(tail(defs), uses, ipos, cur_rid, st_p, sp1, fm1, tm1, am1)

# Tags a block's formal parameter vregs with the innermost enclosing arena region ID active on block entry.
def xa_air_ra_iv_mark_vids_arena(vids, rid, arena_m):
    if ((vids is None) or (rid is None)):
        return arena_m
    else:
        return xa_air_ra_iv_mark_vids_arena(tail(vids), rid, map_put(arena_m, head(vids), rid))

# True when no operand of `opnds` carries a pair constraint (`(fixed r)` / `(tied k)`), so the interval walk has no
# hint to record for them.
def xa_air_ra_opnds_plain_p(opnds):
    if (opnds is None):
        return True
    elif pairp(head(opnds)[2]):
        return None
    else:
        return xa_air_ra_opnds_plain_p(tail(opnds))

# Prepends `(reg pos . vid)` for every fixed-register use among `uses` at `ipos` (soft fixed-operand clobbers of a
# non-call instruction, see xa-air-ra-clob-map-with-soft).
def xa_air_ra_walk_soft_uses(uses, ipos, acc):
    if (uses is None):
        return acc
    else:
        u = head(uses)
        con = u[2]
        return xa_air_ra_walk_soft_uses(tail(uses), ipos, (
            cons(cons(nth(1, con), cons(ipos, u[1])), acc)
            if (pairp(con) and al_eq(head(con), sym("fixed")))
            else acc
        ))

# Linearly numbers one block's instructions (2 slots per inst) while tracking spans, fixed/tied hint events (newest
# first), flag ranges/clobbers, safepoints, calls, arena exits, and (fused into the same pass) cold-safepoint positions
# `csp-acc`, soft fixed-operand uses `soft-acc`, defined vregs `dlist` and the candidate pure copies `cand-l`.
# local
def xa_air_ra_iv_walk_insts(minsts: list[Any], i: int, n: int, blk_start: int, bid: int, id_map, astk, st_p, spans, fixed_ev, tied_ev, arena_m, cand, flag_open, fr_acc, sp_acc, call_acc, clob_acc, ae_acc, fclob_acc, csp_acc, soft_acc, dlist, cand_l, x64_p, cold_p, tied2_ev):
    if (i >= n):
        blk_end = al_wrap((blk_start + al_wrap((2 * al_wrap((n + 1))))))
        fr_acc1 = (fr_acc if (flag_open is None) else cons(cons(flag_open, blk_end), fr_acc))
        return [
            blk_end,
            spans,
            fixed_ev,
            tied_ev,
            arena_m,
            fr_acc1,
            sp_acc,
            call_acc,
            clob_acc,
            ae_acc,
            fclob_acc,
            cand,
            csp_acc,
            soft_acc,
            dlist,
            cand_l,
            tied2_ev
        ]
    else:
        mi = al_vec_ref(minsts, i)
        clobs = mi[3]
        fl = mi[4]
        if (al_num_eq(fl, 0) and (clobs is None) and (astk is None)):
            ipos = al_wrap((blk_start + al_wrap((2 * al_wrap((i + 1))))))
            uses = mi[1]
            defs = mi[2]
            ur = (
                None
                if ((uses is None) or
                    ((not al_truthy(st_p)) and
                        al_truthy((al_bool((not pairp(head(uses)[2]))) if (tail(uses) is None) else xa_air_ra_opnds_plain_p(uses)))))
                else xa_air_ra_iv_extend_uses(uses, ipos, st_p, spans, fixed_ev)
            )
            sp1 = (spans if (ur is None) else head(ur))
            fm1 = (fixed_ev if ((ur is None) or al_truthy(cold_p)) else tail(ur))
            dr = (
                None
                if ((defs is None) or
                    ((not al_truthy(st_p)) and
                        al_truthy((al_bool((not pairp(head(defs)[2]))) if (tail(defs) is None) else xa_air_ra_opnds_plain_p(defs)))))
                else xa_air_ra_iv_extend_defs(defs, uses, ipos, None, st_p, sp1, fm1, tied_ev, arena_m)
            )
            one_def = (pairp(defs) and al_bool((tail(defs) is None)))
            ohk = (
                xa_air_ra_op_hint_kind(mi[0], x64_p, al_bool((tail(uses) is None)))
                if (al_truthy(one_def) and pairp(uses))
                else 0
            )
            copy_p = al_bool(al_num_eq(ohk, 4))
            hk0 = (0 if al_truthy(copy_p) else ohk)
            hk = (0 if al_num_eq(hk0, 0) else (hk0 if (not pairp(head(defs)[2])) else (2 if (al_num_eq(hk0, 2) and pairp(tail(uses))) else 0)))
            tm1 = (tied_ev if (dr is None) else dr[2])
            tm2 = (
                xa_air_ra_iv_copy_hint(uses, defs, tm1)
                if (al_truthy(copy_p) or al_num_eq(hk, 1) or al_num_eq(hk, 3))
                else tm1
            )
            t2e = (
                cons(cons(head(defs)[1], head(tail(uses))[1]), tied2_ev)
                if ((hk >= 2) and pairp(tail(uses)) and (not al_num_eq(head(uses)[1], head(tail(uses))[1])))
                else tied2_ev
            )
            cand_new_p = (al_bool((not al_num_eq(head(defs)[1], head(uses)[1]))) if al_truthy(copy_p) else None)
            return xa_air_ra_iv_walk_insts(minsts, al_wrap((i + 1)), n, blk_start, bid, id_map, astk, st_p, (sp1 if (dr is None) else dr[0]), (fm1 if (dr is None) else dr[1]), tm2, (arena_m if (dr is None) else dr[3]), (map_put(cand, head(defs)[1], head(uses)[1]) if al_truthy(cand_new_p) else cand), flag_open, fr_acc, sp_acc, call_acc, clob_acc, ae_acc, fclob_acc, csp_acc, (soft_acc if (ur is None) else xa_air_ra_walk_soft_uses(uses, ipos, soft_acc)), (dlist if (defs is None) else (cons(head(defs)[1], dlist) if al_truthy(one_def) else xa_air_ra_liv_opnds_vids(defs, dlist))), (cons(head(defs)[1], cand_l) if al_truthy(cand_new_p) else cand_l), x64_p, cold_p, t2e)
        else:
            return xa_air_ra_iv_walk_inst_full(minsts, i, n, blk_start, bid, id_map, astk, st_p, spans, fixed_ev, tied_ev, arena_m, cand, flag_open, fr_acc, sp_acc, call_acc, clob_acc, ae_acc, fclob_acc, csp_acc, soft_acc, dlist, cand_l, x64_p, cold_p, tied2_ev)

# Slow path of xa-air-ra-iv-walk-insts for an instruction with flags, clobbers or an open arena: also tracks calls,
# safepoints, flag ranges, flag clobbers, arena regions and arena exits, then continues the walk at the next instruction.
# local
def xa_air_ra_iv_walk_inst_full(minsts: list[Any], i: int, n: int, blk_start: int, bid: int, id_map, astk, st_p, spans, fixed_ev, tied_ev, arena_m, cand, flag_open, fr_acc, sp_acc, call_acc, clob_acc, ae_acc, fclob_acc, csp_acc, soft_acc, dlist, cand_l, x64_p, cold_p, tied2_ev):
    mi = al_vec_ref(minsts, i)
    clobs = mi[3]
    fl = mi[4]
    ipos = al_wrap((blk_start + al_wrap((2 * al_wrap((i + 1))))))
    uses = mi[1]
    defs = mi[2]
    tcall_p = (None if al_num_eq((fl & 3), 0) else xa_air_v_tailcall_op_p(mi[0]))
    sp_p = (
        al_bool((not al_truthy(tcall_p))) and
        (al_bool((not al_num_eq((fl & 1), 0))) and al_bool(al_num_eq((fl & 256), 0)))
    )
    rcall_p = (al_bool((not al_truthy(tcall_p))) and al_bool((not al_num_eq((fl & 2), 0))))
    call_p = (al_bool(al_num_eq((fl & 256), 0)) if al_truthy(rcall_p) else None)
    fdef_p = al_bool((not al_num_eq((fl & 4), 0)))
    fuse_p = al_bool((not al_num_eq((fl & 8), 0)))
    aenter_p = al_bool((not al_num_eq((fl & 16), 0)))
    aexit_p = al_bool((not al_num_eq((fl & 32), 0)))
    fclob_acc1 = (
        cons(ipos, fclob_acc)
        if ((not (flag_open is None)) and
            (not al_truthy(fuse_p)) and
            (al_truthy(fdef_p) or
                al_truthy(rcall_p) or
                (pairp(clobs) and al_truthy(xa_air_ra_in_list_p("flags", clobs)))))
        else fclob_acc
    )
    fr_acc1 = (
        cons(cons(flag_open, ipos), fr_acc)
        if (al_truthy(fuse_p) and (not (flag_open is None)))
        else fr_acc
    )
    flag_open1 = (ipos if al_truthy(fdef_p) else (None if al_truthy(fuse_p) else flag_open))
    closing_rid = (head(astk) if (al_truthy(aexit_p) and pairp(astk)) else None)
    astk_after_exit = (tail(astk) if (al_truthy(aexit_p) and pairp(astk)) else astk)
    def_rid = (head(astk_after_exit) if pairp(astk_after_exit) else None)
    ur = (
        None
        if ((uses is None) or
            ((not al_truthy(st_p)) and
                ((al_truthy(cold_p) and (not al_num_eq((fl & 2), 0))) or
                    al_truthy((al_bool((not pairp(head(uses)[2]))) if (tail(uses) is None) else xa_air_ra_opnds_plain_p(uses))))))
        else xa_air_ra_iv_extend_uses(uses, ipos, st_p, spans, fixed_ev)
    )
    sp1 = (spans if (ur is None) else head(ur))
    fm1 = (fixed_ev if ((ur is None) or al_truthy(cold_p)) else tail(ur))
    dr = (
        None
        if ((defs is None) or
            ((not al_truthy(st_p)) and
                (def_rid is None) and
                al_truthy((al_bool((not pairp(head(defs)[2]))) if (tail(defs) is None) else xa_air_ra_opnds_plain_p(defs)))))
        else xa_air_ra_iv_extend_defs(defs, uses, ipos, def_rid, st_p, sp1, fm1, tied_ev, arena_m)
    )
    one_def = (pairp(defs) and al_bool((tail(defs) is None)))
    ohk = (
        xa_air_ra_op_hint_kind(mi[0], x64_p, al_bool((tail(uses) is None)))
        if (al_truthy(one_def) and pairp(uses))
        else 0
    )
    copy_p = al_bool(al_num_eq(ohk, 4))
    hk0 = (0 if al_truthy(copy_p) else ohk)
    hk = (0 if al_num_eq(hk0, 0) else (hk0 if (not pairp(head(defs)[2])) else (2 if (al_num_eq(hk0, 2) and pairp(tail(uses))) else 0)))
    sp2 = (sp1 if (dr is None) else dr[0])
    fm2 = (fm1 if (dr is None) else dr[1])
    tm1 = (tied_ev if (dr is None) else dr[2])
    tm2 = (
        xa_air_ra_iv_copy_hint(uses, defs, tm1)
        if (al_truthy(copy_p) or al_num_eq(hk, 1) or al_num_eq(hk, 3))
        else tm1
    )
    t2e = (
        cons(cons(head(defs)[1], head(tail(uses))[1]), tied2_ev)
        if ((hk >= 2) and pairp(tail(uses)) and (not al_num_eq(head(uses)[1], head(tail(uses))[1])))
        else tied2_ev
    )
    cand_new_p = (al_bool((not al_num_eq(head(defs)[1], head(uses)[1]))) if al_truthy(copy_p) else None)
    cand1 = (map_put(cand, head(defs)[1], head(uses)[1]) if al_truthy(cand_new_p) else cand)
    am2 = (arena_m if (dr is None) else dr[3])
    astk_next = (
        (
            lambda rid0:
                (lambda rid: cons(rid, astk_after_exit))((1 if (rid0 is None) else rid0))
        )(id_map.get(xa_air_ra_arena_id_key(bid, i)))
        if al_truthy(aenter_p)
        else astk_after_exit
    )
    sp_acc1 = (cons(ipos, sp_acc) if al_truthy(sp_p) else sp_acc)
    call_acc1 = (cons(ipos, call_acc) if al_truthy(call_p) else call_acc)
    clob_acc1 = (clob_acc if (clobs is None) else cons(cons(ipos, clobs), clob_acc))
    ae_acc1 = (
        cons([ipos, xa_air_ra_liv_opnds_vids(defs, None), closing_rid], ae_acc)
        if al_truthy(aexit_p)
        else ae_acc
    )
    csp_acc1 = (csp_acc if al_num_eq((fl & 256), 0) else cons(ipos, csp_acc))
    soft_acc1 = (
        soft_acc
        if ((not al_num_eq((fl & 2), 0)) or (ur is None))
        else xa_air_ra_walk_soft_uses(uses, ipos, soft_acc)
    )
    dlist1 = (dlist if (defs is None) else (cons(head(defs)[1], dlist) if al_truthy(one_def) else xa_air_ra_liv_opnds_vids(defs, dlist)))
    return xa_air_ra_iv_walk_insts(minsts, al_wrap((i + 1)), n, blk_start, bid, id_map, astk_next, st_p, sp2, fm2, tm2, am2, cand1, flag_open1, fr_acc1, sp_acc1, call_acc1, clob_acc1, ae_acc1, fclob_acc1, csp_acc1, soft_acc1, dlist1, (cons(head(defs)[1], cand_l) if al_truthy(cand_new_p) else cand_l), x64_p, cold_p, t2e)

# Fused single-dispatch hint classification for a single-def instruction: 4 for pure re-typing copies (when 1 use),
# 1 for `l.fix.word` (a move or an in-place tag mask on both targets) and x86-64 unary in-place ops, the AArch64
# preferences of xa-air-ra-a64-hint-kind, 2 for x86-64 commutative ALU ops, 3 for x86-64 l.mul, else 0.
def xa_air_ra_op_hint_kind(op, x64_p, one_use_p):
    n = al_len(op)
    if ((n < 4) or (not al_num_eq(al_at(op, 0), 108)) or (not al_num_eq(al_at(op, 1), 46))):
        return 0
    else:
        c = al_at(op, 2)
        if (al_truthy(one_use_p) and
            (n >= 10) and
            ((al_num_eq(c, 118) and (al_equal(op, "l.val.bits") or al_equal(op, "l.val.from.i64"))) or
                (al_num_eq(c, 102) and al_equal(op, "l.fix.word.t0")) or
                (al_num_eq(c, 105) and al_equal(op, "l.i64.to.ptr")) or
                (al_num_eq(c, 112) and al_equal(op, "l.ptr.to.i64")))):
            return 4
        elif (al_truthy(one_use_p) and al_num_eq(c, 102) and al_equal(op, "l.fix.word")):
            return 1
        elif (not al_truthy(x64_p)):
            return xa_air_ra_a64_hint_kind(op, c)
        elif al_num_eq(c, 97):
            if (al_equal(op, "l.add") or al_equal(op, "l.and")):
                return 2
            else:
                return 0
        elif al_num_eq(c, 111):
            if al_equal(op, "l.or"):
                return 2
            else:
                return 0
        elif al_num_eq(c, 120):
            if al_equal(op, "l.xor"):
                return 2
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
        elif al_num_eq(c, 98):
            if al_equal(op, "l.bswap"):
                return 1
            else:
                return 0
        else:
            return 0

# Returns true for AIR-L ops that only re-type a register (the backend lowers them to a move or nothing).
def xa_air_ra_copy_op_p(op):
    return (
        al_bool((al_len(op) >= 10)) and
        (
            al_bool(al_num_eq(al_at(op, 0), 108)) and
            (
                al_equal(op, "l.i64.to.ptr") or
                (
                    al_equal(op, "l.ptr.to.i64") or
                    (
                        al_equal(op, "l.val.bits") or
                        (al_equal(op, "l.val.from.i64") or al_equal(op, "l.fix.word.t0"))
                    )
                )
            )
        )
    )

# Records a coalescing preference for a re-typing op with one def and one use: the def prefers the source's
# register, which linear scan can reuse when the source's interval ends at this instruction (no move). Prepends a
# `(dv uv)` event, which applies only while the def has no tied hint yet (see xa-air-ra-ev-tied).
def xa_air_ra_iv_copy_hint(uses, defs, tied_ev):
    dv = head(defs)[1]
    uv = head(uses)[1]
    if (numberp(dv) and numberp(uv) and (uv >= 0)):
        return cons(cons(dv, [uv]), tied_ev)
    else:
        return tied_ev

# Walks blocks in RPO order to assign linear positions and accumulate span starts (when `st-p`), instruction
# metadata, the candidate pure copies `cand` (`d -> u`, see xa-air-ra-cc-roots; `cand-l` lists their defs), cold
# safepoints, soft fixed-operand uses, the defined vregs (parameters included) for copy-class def counting and, for
# x86-64 (`x64-p`), two-address hints (secondary ties in `tied2-ev`).
def xa_air_ra_iv_walk_blks(ord, blks, live_in, live_out, id_map, arena_in, cur_pos, st_p, spans, fixed_ev, tied_ev, arena_m, cand, fr_acc, sp_acc, call_acc, clob_acc, ae_acc, fclob_acc, blk_spans, csp_acc, soft_acc, dlist, cand_l, x64_p, tied2_ev):
    if (ord is None):
        return [
            spans,
            fixed_ev,
            tied_ev,
            arena_m,
            reverse(fr_acc),
            reverse(sp_acc),
            reverse(call_acc),
            reverse(clob_acc),
            reverse(ae_acc),
            reverse(fclob_acc),
            blk_spans,
            cand,
            reverse(csp_acc),
            soft_acc,
            dlist,
            cand_l,
            cur_pos,
            tied2_ev
        ]
    else:
        bid = head(ord)
        blk = al_vec_ref(blks, bid)
        blk_start = cur_pos
        params = blk[3]
        minsts = blk[4]
        astk = (None if al_num_eq(al_len(arena_in), 0) else arena_in.get(bid))
        in_rid = (head(astk) if pairp(astk) else None)
        sp1 = (
            xa_air_ra_iv_note_start_vids(params, blk_start, xa_air_ra_iv_note_start_vids(al_vec_ref(live_in, bid), blk_start, spans))
            if al_truthy(st_p)
            else spans
        )
        am0 = xa_air_ra_iv_mark_vids_arena(params, in_rid, arena_m)
        wres = xa_air_ra_iv_walk_insts(minsts, 0, al_len(minsts), blk_start, bid, id_map, astk, st_p, sp1, fixed_ev, tied_ev, am0, cand, None, fr_acc, sp_acc, call_acc, clob_acc, ae_acc, fclob_acc, csp_acc, soft_acc, xa_rev_prepend(params, dlist), cand_l, x64_p, blk[2], tied2_ev)
        blk_end = wres[0]
        sp2 = (
            xa_air_ra_iv_note_start_vids(al_vec_ref(live_out, bid), blk_end, wres[1])
            if al_truthy(st_p)
            else wres[1]
        )
        bs1 = map_put(blk_spans, bid, cons(blk_start, blk_end))
        return xa_air_ra_iv_walk_blks(tail(ord), blks, live_in, live_out, id_map, arena_in, blk_end, st_p, sp2, wres[2], wres[3], wres[4], wres[11], wres[5], wres[6], wres[7], wres[8], wres[9], wres[10], bs1, wres[12], wres[13], wres[14], wres[15], x64_p, wres[16])

# Records a vreg's final `(start . end)` span at its first sighting in the reverse walk (= its last forward position).
def xa_air_ra_iv_note_end(vid, pos, starts, spans):
    if (vid in spans):
        return spans
    else:
        return map_put(spans, vid, cons(starts.get(vid), pos))

# Reverse-walk span ends for every vreg ID in a list at `pos`.
def xa_air_ra_iv_note_end_vids(vids, pos, starts, spans):
    if (vids is None):
        return spans
    else:
        return xa_air_ra_iv_note_end_vids(tail(vids), pos, starts, xa_air_ra_iv_note_end(head(vids), pos, starts, spans))

# Reverse-walk span ends for MIR operands sitting at `pos` (instruction uses).
def xa_air_ra_iv_note_end_uses(uses, pos, starts, spans):
    if (uses is None):
        return spans
    else:
        return xa_air_ra_iv_note_end_uses(tail(uses), pos, starts, xa_air_ra_iv_note_end(head(uses)[1], pos, starts, spans))

# Reverse-walk end update for a normal def at `ipos+1`: the only event that can sit above an already-recorded end,
# namely an early-clobber def (`ipos`) of the same vreg listed earlier in the same instruction; keeps the maximum.
def xa_air_ra_iv_note_end_max(vid, pos, starts, spans):
    cur = spans.get(vid)
    if (cur is None):
        return map_put(spans, vid, cons(starts.get(vid), pos))
    elif (tail(cur) < pos):
        return map_put(spans, vid, cons(head(cur), pos))
    else:
        return spans

# Reverse-walk span ends for def operands (`ipos` for early-clobber, `ipos+1` otherwise).
def xa_air_ra_iv_note_end_defs(defs, ipos, starts, spans):
    if (defs is None):
        return spans
    else:
        d = head(defs)
        return xa_air_ra_iv_note_end_defs(tail(defs), ipos, starts, (
            xa_air_ra_iv_note_end(d[1], ipos, starts, spans)
            if al_eq(d[2], sym("early"))
            else xa_air_ra_iv_note_end_max(d[1], al_wrap((ipos + 1)), starts, spans)
        ))

# Visits one block's instructions last-to-first (defs before uses) recording span ends.
def xa_air_ra_iv_rev_insts(minsts, i, blk_start, starts, spans):
    if (i < 0):
        return spans
    else:
        ipos = al_wrap((blk_start + al_wrap((2 * al_wrap((i + 1))))))
        mi = al_vec_ref(minsts, i)
        s1 = xa_air_ra_iv_note_end_defs(mi[2], ipos, starts, spans)
        return xa_air_ra_iv_rev_insts(minsts, al_wrap((i - 1)), blk_start, starts, xa_air_ra_iv_note_end_uses(mi[1], ipos, starts, s1))

# Reverse of the forward interval walk over `rord` (reversed block order): live-out, instructions, params
# (`blk-start+1`), live-in; yields each vreg's `(min . max)` position span with one map insert per vreg.
def xa_air_ra_iv_rev_blks(rord, blks, live_in, live_out, blk_spans, starts, spans):
    if (rord is None):
        return spans
    else:
        bid = head(rord)
        blk = al_vec_ref(blks, bid)
        bs = blk_spans.get(bid)
        blk_start = head(bs)
        minsts = blk[4]
        s1 = xa_air_ra_iv_note_end_vids(al_vec_ref(live_out, bid), tail(bs), starts, spans)
        s2 = xa_air_ra_iv_rev_insts(minsts, al_wrap((al_len(minsts) - 1)), blk_start, starts, s1)
        s3 = xa_air_ra_iv_note_end_vids(blk[3], al_wrap((blk_start + 1)), starts, s2)
        return xa_air_ra_iv_rev_blks(tail(rord), blks, live_in, live_out, blk_spans, starts, xa_air_ra_iv_note_end_vids(al_vec_ref(live_in, bid), blk_start, starts, s3))

# Sorted, deduplicated positions of every instruction that is a call, a safepoint or declares register clobbers.
def xa_air_ra_xp_positions(sp_list, call_list, clob_list):
    return xa_air_ra_iset_union(
        xa_air_ra_iset_union(xa_air_ra_ensure_iset(sp_list), xa_air_ra_ensure_iset(call_list)),
        xa_air_ra_ensure_iset(xa_air_wproof_term_idxs(clob_list, None))
    )

# Merges position kinds: bit 0 is a safepoint, bit 1 a call, bit 2 a cold safepoint, and bit 3 any crossing.
# The last bit preserves explicit-clobber-only positions in the compact interval record.
def xa_air_ra_xp_kinds(ips, sps, calls, csps, acc):
    if (ips is None):
        return reverse(acc)
    else:
        p = head(ips)
        s1 = xa_macho_adv_ints(sps, p)
        c1 = xa_macho_adv_ints(calls, p)
        k1 = xa_macho_adv_ints(csps, p)
        return xa_air_ra_xp_kinds(tail(ips), s1, c1, k1, cons(
            (((9 if (pairp(s1) and al_num_eq(head(s1), p)) else 8) | (2 if (pairp(c1) and al_num_eq(head(c1), p)) else 0)) | (4 if (pairp(k1) and al_num_eq(head(k1), p)) else 0)),
            acc
        ))

# Collects the positions ipv[k..] below `hi`, OR-ing their kind bits; returns `(bits . positions-reversed)`.
def xa_air_ra_xp_range_scan(hi, ipv, kv, k, n, bits, acc):
    if ((k >= n) or (al_vec_ref(ipv, k) >= hi)):
        return cons(bits, acc)
    else:
        return xa_air_ra_xp_range_scan(hi, ipv, kv, al_wrap((k + 1)), n, (bits | al_vec_ref(kv, k)), cons(al_vec_ref(ipv, k), acc))

# Crossing scan of one vreg over its ascending live ranges `rs`: the interesting positions strictly inside a range.
# Returns `(kind-bits . positions)`, positions ascending.
def xa_air_ra_xp_ranges(rs, ipv, kv, n, bits, acc):
    if (rs is None):
        return cons(bits, reverse(acc))
    else:
        r = xa_air_ra_xp_range_scan(tail(head(rs)), ipv, kv, xa_air_ra_vec_first_gt(ipv, head(head(rs)), 0, n), n, bits, acc)
        return xa_air_ra_xp_ranges(tail(rs), ipv, kv, n, head(r), tail(r))

# Builds the crossing context `(vec ipv kv)` (interesting positions and their kind bits) from the interval walk
# results, or nil when the function has no call, safepoint or clobbering instruction. Cold-safepoint positions
# (`csp-list`) get kind bit 4.
def xa_air_ra_xp_context(sp_list, call_list, clob_list, csp_list):
    sps = xa_air_ra_ensure_iset(sp_list)
    calls = xa_air_ra_ensure_iset(call_list)
    csps = xa_air_ra_ensure_iset(csp_list)
    ips = xa_air_ra_iset_union(xa_air_ra_xp_positions(sps, calls, clob_list), csps)
    if (ips is None):
        return None
    else:
        return [xa_air_list_to_vec(ips), xa_air_list_to_vec(xa_air_ra_xp_kinds(ips, sps, calls, csps, None))]

# Linear positions of the cold-safepoint instructions (MIR flag 256: GC and caller-saved clobbers only on an
# out-of-line slow path whose live caller-saved registers the backend saves per the RA save plan), ascending.
def xa_air_ra_csp_positions(ord, blks, blk_spans, acc):
    if (ord is None):
        return reverse(acc)
    else:
        bid = head(ord)
        bs = blk_spans.get(bid)
        minsts = (al_vec_ref(blks, bid))[4]
        return xa_air_ra_csp_positions(tail(ord), blks, blk_spans, (acc if (bs is None) else xa_air_ra_csp_insts(minsts, 0, al_len(minsts), head(bs), acc)))

# Prepends the positions of one block's cold-safepoint instructions (reversed accumulation).
def xa_air_ra_csp_insts(minsts, i, n, blk_start, acc):
    if (i >= n):
        return acc
    else:
        return xa_air_ra_csp_insts(minsts, al_wrap((i + 1)), n, blk_start, (
            acc
            if al_num_eq(((al_vec_ref(minsts, i))[4] & 256), 0)
            else cons(al_wrap((blk_start + al_wrap((2 * al_wrap((i + 1)))))), acc)
        ))

# Whether `val` spills may take GC slots: only when the frame is counted anyway, exactly the frame finalizer's test
# minus its own GC-slot term. Cold safepoints are left out: a GC-capable one already sets the MIR has-safepoint flag,
# and a nogc one keeps the frame uncounted, so a GC-slot spill there would force a counted frame on an `r12`/`r13`
# unlocked no-heap-regs function.
def xa_air_ra_allow_gc_spill_p(mfn, catch_p, sps):
    return (
        True
        if (not (mfn[4] is None))
        else al_or(
            (al_bool((not (mfn[5] is None))) if al_truthy(catch_p) else None),
            lambda: al_bool((not (sps is None)))
        )
    )

# Prepends the partner events of one edge-copy list (`(dst . src)` to `ein`, `(src . dst)` to `eout`; self-copies
# skipped).
def xa_air_ra_ec_partner_pairs(pairs, ein, eout):
    if (pairs is None):
        return cons(ein, eout)
    else:
        d = head(head(pairs))
        sv = tail(head(pairs))
        if al_num_eq(d, sv):
            return xa_air_ra_ec_partner_pairs(tail(pairs), ein, eout)
        else:
            return xa_air_ra_ec_partner_pairs(tail(pairs), cons(cons(d, sv), ein), cons(cons(sv, d), eout))

# Prepends the partner events of every pair of one block's outgoing edge-copy lists.
def xa_air_ra_ec_partner_ecs(ecs, ein, eout):
    if (ecs is None):
        return cons(ein, eout)
    else:
        r = xa_air_ra_ec_partner_pairs(nth(1, head(ecs)), ein, eout)
        return xa_air_ra_ec_partner_ecs(tail(ecs), head(r), tail(r))

# Edge-copy partner events over the block order, each list sorted by vid (program order kept per vid): `(ein . eout)`
# with `(param . vreg copied into it)` and `(vreg . param it is copied into)` events (copy-coalescing hints for linear
# scan, folded per vreg by xa-air-ra-ev-uniq).
def xa_air_ra_ec_partner_maps(ord, blks, ein, eout):
    if (ord is None):
        return cons(xa_air_ra_sort_car(reverse(ein)), xa_air_ra_sort_car(reverse(eout)))
    else:
        r = xa_air_ra_ec_partner_ecs((al_vec_ref(blks, head(ord)))[6], ein, eout)
        return xa_air_ra_ec_partner_maps(tail(ord), blks, head(r), tail(r))

# Prepends range [lo, hi] to the ascending ranges `rest` (all after it), merging when the first one starts at hi+1.
def xa_air_ra_rng_add(lo, hi, rest):
    if (pairp(rest) and (al_wrap((hi + 1)) >= head(head(rest)))):
        return cons(cons(lo, xa_air_ra_max2(hi, tail(head(rest)))), tail(rest))
    else:
        return cons(cons(lo, hi), rest)

# Opens a run of `vid` ending at `hi` (its last position in the current block).
def xa_air_ra_rng_open(vid, hi, rng):
    ent = rng.get(vid)
    if (ent is None):
        return map_put(rng, vid, [True, hi, None, hi])
    elif al_truthy(ent[0]):
        return rng
    else:
        return map_put(rng, vid, [True, hi, ent[2], ent[3]])

# Closes `vid`'s open run at `lo`; with no open run, adds [lo, hi0] (a dead def or parameter) unless already covered.
def xa_air_ra_rng_close(vid, lo, hi0, rng):
    ent = rng.get(vid)
    if (ent is None):
        return map_put(rng, vid, [None, 0, [cons(lo, hi0)], hi0])
    elif al_truthy(ent[0]):
        return map_put(rng, vid, [None, 0, xa_air_ra_rng_add(lo, ent[1], ent[2]), ent[3]])
    elif (pairp(ent[2]) and (head(head(ent[2])) <= lo) and (hi0 <= tail(head(ent[2])))):
        return rng
    else:
        return map_put(rng, vid, [None, 0, xa_air_ra_rng_add(lo, hi0, ent[2]), ent[3]])

# Removes key `k` from a small association list `al` (preserving order of remaining entries).
def xa_air_ra_alist_del_int(k, al, acc):
    if (al is None):
        return reverse(acc)
    elif al_num_eq(head(head(al)), k):
        return xa_rev_prepend(acc, tail(al))
    else:
        return xa_air_ra_alist_del_int(k, tail(al), cons(head(al), acc))

# Looks up `vid` in hybrid block-local map `lm` (nil, small assoc list, or map).
def xa_air_ra_lm_get(lm, vid):
    if (lm is None):
        return None
    elif pairp(lm):
        return xa_air_ra_alist_get_int(vid, lm)
    else:
        return lm.get(vid)

# Inserts absent `vid -> pos` into hybrid block-local map `lm` (promoting to map past 16 entries).
def xa_air_ra_lm_put(lm, nlm, vid, pos):
    if ((lm is None) or pairp(lm)):
        if (nlm < 16):
            return cons(cons(vid, pos), lm)
        else:
            return map_put(xa_be_leaf_ut_al_map(lm, {}), vid, pos)
    else:
        return map_put(lm, vid, pos)

# Deletes `vid` from hybrid block-local map `lm`.
def xa_air_ra_lm_del(lm, vid):
    if (lm is None):
        return None
    elif pairp(lm):
        return xa_air_ra_alist_del_int(vid, lm, None)
    else:
        return map_del(lm, vid)

# Returns all keys currently held in hybrid block-local map `lm`.
def xa_air_ra_lm_keys(lm):
    if (lm is None):
        return None
    elif pairp(lm):
        return xa_ffi_cstr_saved_regs(lm, None)
    else:
        return map_keys(lm)

# Backward walk over one block, closing defs before opening uses at each instruction. Keep both
# operand cursors to load each MIR instruction once. `i` counts instructions not yet loaded.
# local
def xa_air_ra_rngl_insts(minsts: list[Any], i: int, defs, uses, ipos: int, rng, lm, nlm, lout):
    if pairp(defs):
        d = head(defs)
        vid = d[1]
        p = (ipos if al_eq(d[2], sym("early")) else al_wrap((ipos + 1)))
        h = (None if al_num_eq(nlm, 0) else xa_air_ra_lm_get(lm, vid))
        if (h is None):
            return xa_air_ra_rngl_insts(minsts, i, tail(defs), uses, ipos, xa_air_ra_rng_close(vid, p, p, rng), lm, nlm, lout)
        else:
            return xa_air_ra_rngl_insts(minsts, i, tail(defs), uses, ipos, rng, xa_air_ra_lm_del(lm, vid), al_wrap((nlm - 1)), cons(cons(vid, cons(p, h)), lout))
    elif pairp(uses):
        vid = head(uses)[1]
        if ((nlm > 0) and (not (xa_air_ra_lm_get(lm, vid) is None))):
            return xa_air_ra_rngl_insts(minsts, i, None, tail(uses), ipos, rng, lm, nlm, lout)
        else:
            ent = rng.get(vid)
            if ((not (ent is None)) and al_truthy(ent[0])):
                return xa_air_ra_rngl_insts(minsts, i, None, tail(uses), ipos, rng, lm, nlm, lout)
            else:
                return xa_air_ra_rngl_insts(minsts, i, None, tail(uses), ipos, rng, xa_air_ra_lm_put(lm, nlm, vid, ipos), al_wrap((nlm + 1)), lout)
    elif (i <= 0):
        return [rng, lm, nlm, lout]
    else:
        j = al_wrap((i - 1))
        mi = al_vec_ref(minsts, j)
        return xa_air_ra_rngl_insts(minsts, j, mi[2], mi[1], al_wrap((ipos - 2)), rng, lm, nlm, lout)

# Closes the runs of the block parameters `ps` at block start `bs` (a never-sighted one covers [bs, bs+1]); returns
# `(vec rng lm nlm lout)`.
def xa_air_ra_rngl_params(ps, bs, rng, lm, nlm, lout):
    if (ps is None):
        return [rng, lm, nlm, lout]
    else:
        v = head(ps)
        h = (None if al_num_eq(nlm, 0) else xa_air_ra_lm_get(lm, v))
        if (h is None):
            return xa_air_ra_rngl_params(tail(ps), bs, xa_air_ra_rng_close(v, bs, al_wrap((bs + 1)), rng), lm, nlm, lout)
        else:
            return xa_air_ra_rngl_params(tail(ps), bs, rng, xa_air_ra_lm_del(lm, v), al_wrap((nlm - 1)), cons(cons(v, cons(bs, h)), lout))

# Moves the local run of `vid` opened at `h` into `rng` (it continues into the previous block).
def xa_air_ra_rngl_transfer(vid, h, rng):
    ent = rng.get(vid)
    if (ent is None):
        return map_put(rng, vid, [True, h, None, h])
    else:
        return map_put(rng, vid, [True, h, ent[2], xa_air_ra_max2(h, ent[3])])

# Closes at `bs` the runs of the live-in vregs `a` that are not live out of the previous block (local runs emit a
# segment; parameters are already closed); returns `(vec rng lout nloc)`, `nloc` counting the local runs closed.
def xa_air_ra_rngl_close_ins(a, bs, params, rng, lm, lout, nloc):
    if (a is None):
        return [rng, lout, nloc]
    else:
        v = head(a)
        h = (None if (lm is None) else xa_air_ra_lm_get(lm, v))
        if (not (h is None)):
            return xa_air_ra_rngl_close_ins(tail(a), bs, params, rng, lm, cons(cons(v, cons(bs, h)), lout), al_wrap((nloc + 1)))
        elif ((not (params is None)) and al_truthy(xa_air_l_dual_has_ix_p(v, params))):
            return xa_air_ra_rngl_close_ins(tail(a), bs, params, rng, lm, lout, nloc)
        else:
            return xa_air_ra_rngl_close_ins(tail(a), bs, params, xa_air_ra_rng_close(v, bs, bs, rng), lm, lout, nloc)

# Opens runs for every vreg of `vids` at `hi`.
def xa_air_ra_rng_open_vids(vids, hi, rng):
    if (vids is None):
        return rng
    else:
        return xa_air_ra_rng_open_vids(tail(vids), hi, xa_air_ra_rng_open(head(vids), hi, rng))

# Fast-path block boundary when `lm` is empty and the block has no parameters (zero `lm` or `params` checks).
def xa_air_ra_rngl_boundary_fast(a, b, bs, hi, rng):
    if (a is None):
        return xa_air_ra_rng_open_vids(b, hi, rng)
    elif (b is None):
        return xa_air_ra_rngl_close_ins_fast(a, bs, rng)
    elif al_num_eq(head(a), head(b)):
        return xa_air_ra_rngl_boundary_fast(tail(a), tail(b), bs, hi, rng)
    elif (head(a) < head(b)):
        return xa_air_ra_rngl_boundary_fast(tail(a), b, bs, hi, xa_air_ra_rng_close(head(a), bs, bs, rng))
    else:
        return xa_air_ra_rngl_boundary_fast(a, tail(b), bs, hi, xa_air_ra_rng_open(head(b), hi, rng))

# Fast-path close of live-in vregs `a` at `bs` when `lm` and `params` are both empty.
def xa_air_ra_rngl_close_ins_fast(a, bs, rng):
    if (a is None):
        return rng
    else:
        return xa_air_ra_rngl_close_ins_fast(tail(a), bs, xa_air_ra_rng_close(head(a), bs, bs, rng))

# Block boundary at `bs`: merges the sorted live-in set `a` of the block starting there (local runs `lm`) with the
# sorted live-out set `b` of the block before it (ending at `hi` + 1). A run in both stays open (a local one moves into
# `rng`), one only live-in closes at `bs`, a vreg only live-out opens a run at `hi`. Returns `(vec rng lout nloc)`.
def xa_air_ra_rngl_boundary(a, b, bs, hi, params, rng, lm, lout, nloc):
    if (a is None):
        return [xa_air_ra_rng_open_vids(b, hi, rng), lout, nloc]
    elif (b is None):
        return xa_air_ra_rngl_close_ins(a, bs, params, rng, lm, lout, nloc)
    elif al_num_eq(head(a), head(b)):
        v = head(a)
        h = (None if (lm is None) else xa_air_ra_lm_get(lm, v))
        if (not (h is None)):
            return xa_air_ra_rngl_boundary(tail(a), tail(b), bs, hi, params, xa_air_ra_rngl_transfer(v, h, rng), lm, lout, al_wrap((nloc + 1)))
        elif ((not (params is None)) and al_truthy(xa_air_l_dual_has_ix_p(v, params))):
            return xa_air_ra_rngl_boundary(tail(a), tail(b), bs, hi, params, xa_air_ra_rng_open(v, hi, rng), lm, lout, nloc)
        else:
            return xa_air_ra_rngl_boundary(tail(a), tail(b), bs, hi, params, rng, lm, lout, nloc)
    elif (head(a) < head(b)):
        v = head(a)
        h = (None if (lm is None) else xa_air_ra_lm_get(lm, v))
        if (not (h is None)):
            return xa_air_ra_rngl_boundary(tail(a), b, bs, hi, params, rng, lm, cons(cons(v, cons(bs, h)), lout), al_wrap((nloc + 1)))
        elif ((not (params is None)) and al_truthy(xa_air_l_dual_has_ix_p(v, params))):
            return xa_air_ra_rngl_boundary(tail(a), b, bs, hi, params, rng, lm, lout, nloc)
        else:
            return xa_air_ra_rngl_boundary(tail(a), b, bs, hi, params, xa_air_ra_rng_close(v, bs, bs, rng), lm, lout, nloc)
    else:
        return xa_air_ra_rngl_boundary(a, tail(b), bs, hi, params, xa_air_ra_rng_open(head(b), hi, rng), lm, lout, nloc)

# Local runs of `ks` (keys of `lm`) not in the sorted live-in set `ins` (only with inconsistent liveness): they stay
# open into the previous block (moved into `rng`), or close at position 0 after the entry block (`entry-p`, segments).
def xa_air_ra_rngl_leftovers(ks, ins, lm, entry_p, rng, lout):
    if (ks is None):
        return cons(rng, lout)
    elif al_truthy(xa_air_l_dual_has_ix_p(head(ks), ins)):
        return xa_air_ra_rngl_leftovers(tail(ks), ins, lm, entry_p, rng, lout)
    elif al_truthy(entry_p):
        return xa_air_ra_rngl_leftovers(tail(ks), ins, lm, entry_p, rng, cons(cons(head(ks), cons(0, xa_air_ra_lm_get(lm, head(ks)))), lout))
    else:
        return xa_air_ra_rngl_leftovers(tail(ks), ins, lm, entry_p, xa_air_ra_rngl_transfer(head(ks), xa_air_ra_lm_get(lm, head(ks)), rng), lout)

# Walks `rord`, the reversed linear block order (instructions, parameters, then the boundary with the block before),
# threading the range map `rng` and the local segments `lout`; returns `(rng . lout)`.
def xa_air_ra_rng_blks(rord, blks, live_in, live_out, blk_spans, rng, lout):
    if (rord is None):
        return cons(rng, lout)
    else:
        bid = head(rord)
        bs = head(blk_spans.get(bid))
        blk = al_vec_ref(blks, bid)
        minsts = blk[4]
        n = al_len(minsts)
        params = blk[3]
        r1 = (
            [rng, None, 0, lout]
            if al_num_eq(n, 0)
            else xa_air_ra_rngl_insts(minsts, n, None, None, al_wrap((bs + al_wrap((2 * al_wrap((n + 1)))))), rng, None, 0, lout)
        )
        r2 = (r1 if (params is None) else xa_air_ra_rngl_params(params, bs, r1[0], r1[1], r1[2], r1[3]))
        rng2 = r2[0]
        lm = r2[1]
        nlm = r2[2]
        lout2 = r2[3]
        ins = al_vec_ref(live_in, bid)
        nxt = tail(rord)
        if (al_num_eq(nlm, 0) and (params is None)):
            rng3 = (
                xa_air_ra_rngl_close_ins_fast(ins, bs, rng2)
                if (nxt is None)
                else xa_air_ra_rngl_boundary_fast(ins, al_vec_ref(live_out, head(nxt)), bs, al_wrap((bs - 1)), rng2)
            )
            return xa_air_ra_rng_blks(nxt, blks, live_in, live_out, blk_spans, rng3, lout2)
        else:
            r3 = (
                xa_air_ra_rngl_close_ins(ins, bs, params, rng2, lm, lout2, 0)
                if (nxt is None)
                else xa_air_ra_rngl_boundary(ins, al_vec_ref(live_out, head(nxt)), bs, al_wrap((bs - 1)), params, rng2, lm, lout2, 0)
            )
            r4 = (
                xa_air_ra_rngl_leftovers(xa_air_ra_lm_keys(lm), ins, lm, al_bool((nxt is None)), r3[0], r3[1])
                if (r3[2] < nlm)
                else cons(r3[0], r3[1])
            )
            return xa_air_ra_rng_blks(nxt, blks, live_in, live_out, blk_spans, head(r4), tail(r4))

# Live ranges of a multi-block function (see the section comment): `(rng . segs)`, the range map of the runs crossing
# a block boundary and the block-local segments `(vid lo . hi)` sorted by vid (ascending positions per vid).
def xa_air_ra_rng_build(rord, blks, live_in, live_out, blk_spans):
    b0 = head(rord)
    r = xa_air_ra_rng_blks(rord, blks, live_in, live_out, blk_spans, xa_air_ra_rng_open_vids(al_vec_ref(live_out, b0), al_wrap((tail(blk_spans.get(b0)) - 1)), {}), None)
    return cons(head(r), xa_air_ra_sort_car(tail(r)))

# Opens runs in `rh` for every vreg of `vids` at `hi`, initializing `emax` (`rh[nv+v]`) if not yet higher.
# local
# !unique: rh: !i64-vec, -> !i64-vec
def xa_air_ra_rngd_open_vids(vids, hi: int, nv: int, rh: list[int]) -> list[int]:
    if (vids is None):
        return rh
    else:
        v = head(vids)
        if (al_vec_ref(rh, v) >= 0):
            return xa_air_ra_rngd_open_vids(tail(vids), hi, nv, rh)
        else:
            rh1: list[int] = i64_vec_set(rh, v, hi)  # !unique
            ek = al_wrap((nv + v))
            return xa_air_ra_rngd_open_vids(tail(vids), hi, nv, (i64_vec_set(rh1, ek, hi) if (al_vec_ref(rh1, ek) < hi) else rh1))

# Closes live-in vregs `a` at `bs` (entry boundary, skipping `params` already closed by `xa-air-ra-rngd-params`).
# local
# !unique: rh: !i64-vec, rr: !vec
def xa_air_ra_rngd_close_ins(a, bs: int, params, nv: int, nxt, ctx, rh: list[int], rr: list[Any]):
    if (a is None):
        return xa_air_ra_rngd_blks(nxt, nv, ctx, rh, rr)
    else:
        v = head(a)
        if ((not (params is None)) and al_truthy(xa_air_l_dual_has_ix_p(v, params))):
            return xa_air_ra_rngd_close_ins(tail(a), bs, params, nv, nxt, ctx, rh, rr)
        else:
            oh = al_vec_ref(rh, v)
            if (oh >= 0):
                return xa_air_ra_rngd_close_ins(tail(a), bs, params, nv, nxt, ctx, i64_vec_set(rh, v, -1), vec_set(rr, v, xa_air_ra_rng_add(bs, oh, al_vec_ref(rr, v))))
            else:
                rs = al_vec_ref(rr, v)
                if (pairp(rs) and (head(head(rs)) <= bs) and (bs <= tail(head(rs)))):
                    return xa_air_ra_rngd_close_ins(tail(a), bs, params, nv, nxt, ctx, rh, rr)
                else:
                    ek = al_wrap((nv + v))
                    return xa_air_ra_rngd_close_ins(tail(a), bs, params, nv, nxt, ctx, (i64_vec_set(rh, ek, bs) if (al_vec_ref(rh, ek) < bs) else rh), vec_set(rr, v, xa_air_ra_rng_add(bs, bs, rs)))

# Merges sorted live-in `a` and predecessor live-out `b` at block boundary `bs` (previous block ends at `hi = bs - 1`).
# local
# !unique: rh: !i64-vec, rr: !vec
def xa_air_ra_rngd_boundary(a, b, bs: int, hi: int, params, nv: int, nxt, ctx, rh: list[int], rr: list[Any]):
    if (a is None):
        return xa_air_ra_rngd_blks(nxt, nv, ctx, xa_air_ra_rngd_open_vids(b, hi, nv, rh), rr)
    elif (b is None):
        return xa_air_ra_rngd_close_ins(a, bs, params, nv, nxt, ctx, rh, rr)
    elif al_num_eq(head(a), head(b)):
        v = head(a)
        if ((not (params is None)) and
            al_truthy(xa_air_l_dual_has_ix_p(v, params)) and
            (al_vec_ref(rh, v) < 0)):
            rh1: list[int] = i64_vec_set(rh, v, hi)  # !unique
            ek = al_wrap((nv + v))
            return xa_air_ra_rngd_boundary(tail(a), tail(b), bs, hi, params, nv, nxt, ctx, (i64_vec_set(rh1, ek, hi) if (al_vec_ref(rh1, ek) < hi) else rh1), rr)
        else:
            return xa_air_ra_rngd_boundary(tail(a), tail(b), bs, hi, params, nv, nxt, ctx, rh, rr)
    elif (head(a) < head(b)):
        v = head(a)
        if ((not (params is None)) and al_truthy(xa_air_l_dual_has_ix_p(v, params))):
            return xa_air_ra_rngd_boundary(tail(a), b, bs, hi, params, nv, nxt, ctx, rh, rr)
        else:
            oh = al_vec_ref(rh, v)
            if (oh >= 0):
                return xa_air_ra_rngd_boundary(tail(a), b, bs, hi, params, nv, nxt, ctx, i64_vec_set(rh, v, -1), vec_set(rr, v, xa_air_ra_rng_add(bs, oh, al_vec_ref(rr, v))))
            else:
                rs = al_vec_ref(rr, v)
                if (pairp(rs) and (head(head(rs)) <= bs) and (bs <= tail(head(rs)))):
                    return xa_air_ra_rngd_boundary(tail(a), b, bs, hi, params, nv, nxt, ctx, rh, rr)
                else:
                    ek = al_wrap((nv + v))
                    return xa_air_ra_rngd_boundary(tail(a), b, bs, hi, params, nv, nxt, ctx, (i64_vec_set(rh, ek, bs) if (al_vec_ref(rh, ek) < bs) else rh), vec_set(rr, v, xa_air_ra_rng_add(bs, bs, rs)))
    else:
        v = head(b)
        if (al_vec_ref(rh, v) >= 0):
            return xa_air_ra_rngd_boundary(a, tail(b), bs, hi, params, nv, nxt, ctx, rh, rr)
        else:
            rh1: list[int] = i64_vec_set(rh, v, hi)  # !unique
            ek = al_wrap((nv + v))
            return xa_air_ra_rngd_boundary(a, tail(b), bs, hi, params, nv, nxt, ctx, (i64_vec_set(rh1, ek, hi) if (al_vec_ref(rh1, ek) < hi) else rh1), rr)

# Dispatches to entry close-ins or inter-block boundary after closing block parameters.
# local
# !unique: rh: !i64-vec, rr: !vec
def xa_air_ra_rngd_after_params(nv: int, bctx, ctx, rh: list[int], rr: list[Any]):
    bs = bctx[0]
    params = bctx[1]
    nxt = bctx[2]
    ins = al_vec_ref(ctx[1], bctx[3])
    if (nxt is None):
        return xa_air_ra_rngd_close_ins(ins, bs, params, nv, nxt, ctx, rh, rr)
    else:
        return xa_air_ra_rngd_boundary(ins, al_vec_ref(ctx[2], head(nxt)), bs, al_wrap((bs - 1)), params, nv, nxt, ctx, rh, rr)

# Closes block parameters `ps` at `[bs, bs+1]` in `rh`/`rr` and continues to the block boundary.
# local
# !unique: rh: !i64-vec, rr: !vec
def xa_air_ra_rngd_params(ps, bs: int, nv: int, bctx, ctx, rh: list[int], rr: list[Any]):
    if (ps is None):
        return xa_air_ra_rngd_after_params(nv, bctx, ctx, rh, rr)
    else:
        v = head(ps)
        oh = al_vec_ref(rh, v)
        if (oh >= 0):
            return xa_air_ra_rngd_params(tail(ps), bs, nv, bctx, ctx, i64_vec_set(rh, v, -1), vec_set(rr, v, xa_air_ra_rng_add(bs, oh, al_vec_ref(rr, v))))
        else:
            rs = al_vec_ref(rr, v)
            hi0 = al_wrap((bs + 1))
            if (pairp(rs) and (head(head(rs)) <= bs) and (hi0 <= tail(head(rs)))):
                return xa_air_ra_rngd_params(tail(ps), bs, nv, bctx, ctx, rh, rr)
            else:
                ek = al_wrap((nv + v))
                return xa_air_ra_rngd_params(tail(ps), bs, nv, bctx, ctx, (i64_vec_set(rh, ek, hi0) if (al_vec_ref(rh, ek) < hi0) else rh), vec_set(rr, v, xa_air_ra_rng_add(bs, hi0, rs)))

# Walks one block's instructions backward, updating `rh` and `rr` directly in place (zero HAMT or local-map churn).
# local
# !unique: rh: !i64-vec, rr: !vec
def xa_air_ra_rngd_insts(minsts: list[Any], i: int, defs, uses, ipos: int, nv: int, bctx, ctx, rh: list[int], rr: list[Any]):
    if pairp(defs):
        d = head(defs)
        vid = d[1]
        p = (ipos if al_eq(d[2], sym("early")) else al_wrap((ipos + 1)))
        oh = al_vec_ref(rh, vid)
        if (oh >= 0):
            return xa_air_ra_rngd_insts(minsts, i, tail(defs), uses, ipos, nv, bctx, ctx, i64_vec_set(rh, vid, -1), vec_set(rr, vid, xa_air_ra_rng_add(p, oh, al_vec_ref(rr, vid))))
        else:
            rs = al_vec_ref(rr, vid)
            if (pairp(rs) and (head(head(rs)) <= p) and (p <= tail(head(rs)))):
                return xa_air_ra_rngd_insts(minsts, i, tail(defs), uses, ipos, nv, bctx, ctx, rh, rr)
            else:
                ek = al_wrap((nv + vid))
                return xa_air_ra_rngd_insts(minsts, i, tail(defs), uses, ipos, nv, bctx, ctx, (i64_vec_set(rh, ek, p) if (al_vec_ref(rh, ek) < p) else rh), vec_set(rr, vid, xa_air_ra_rng_add(p, p, rs)))
    elif pairp(uses):
        vid = head(uses)[1]
        if (al_vec_ref(rh, vid) >= 0):
            return xa_air_ra_rngd_insts(minsts, i, None, tail(uses), ipos, nv, bctx, ctx, rh, rr)
        else:
            rh1: list[int] = i64_vec_set(rh, vid, ipos)  # !unique
            ek = al_wrap((nv + vid))
            return xa_air_ra_rngd_insts(minsts, i, None, tail(uses), ipos, nv, bctx, ctx, (i64_vec_set(rh1, ek, ipos) if (al_vec_ref(rh1, ek) < ipos) else rh1), rr)
    elif (i <= 0):
        params = bctx[1]
        if (params is None):
            return xa_air_ra_rngd_after_params(nv, bctx, ctx, rh, rr)
        else:
            return xa_air_ra_rngd_params(params, bctx[0], nv, bctx, ctx, rh, rr)
    else:
        j = al_wrap((i - 1))
        mi = al_vec_ref(minsts, j)
        return xa_air_ra_rngd_insts(minsts, j, mi[2], mi[1], al_wrap((ipos - 2)), nv, bctx, ctx, rh, rr)

# Walks reversed block order `rord` threading in-place `rh` (`!i64-vec`) and `rr` (`!vec`); returns `(vec 'dense nv rh rr)`.
# local
# !unique: rh: !i64-vec, rr: !vec
def xa_air_ra_rngd_blks(rord, nv: int, ctx, rh: list[int], rr: list[Any]):
    if (rord is None):
        return [sym("dense"), nv, rh, rr]
    else:
        bid = head(rord)
        nxt = tail(rord)
        bs = head(ctx[3].get(bid))
        blk = al_vec_ref(ctx[0], bid)
        minsts = blk[4]
        n = al_len(minsts)
        params = blk[3]
        bctx = [bs, params, nxt, bid]
        if (n > 0):
            return xa_air_ra_rngd_insts(minsts, n, None, None, al_wrap((bs + al_wrap((2 * al_wrap((n + 1)))))), nv, bctx, ctx, rh, rr)
        elif (params is None):
            return xa_air_ra_rngd_after_params(nv, bctx, ctx, rh, rr)
        else:
            return xa_air_ra_rngd_params(params, bs, nv, bctx, ctx, rh, rr)

# Dense live-range builder for functions with `nv <= 4000` dense vreg IDs: returns `((vec 'dense nv rh rr) . nil)`.
def xa_air_ra_rngd_build(rord, blks, live_in, live_out, blk_spans, nv):
    b0 = head(rord)
    ctx = [blks, live_in, live_out, blk_spans]
    rh0: list[int] = xa_air_ra_rngd_open_vids(al_vec_ref(live_out, b0), al_wrap((tail(blk_spans.get(b0)) - 1)), nv, ([-1] * (al_wrap((2 * nv)))))  # !unique
    return cons(xa_air_ra_rngd_blks(rord, nv, ctx, rh0, vec(*(xa_air_w13b_n_nils(nv, None)))), None)

# Dense equivalent of `xa-air-ra-rng-join` reading directly from `(vec 'dense nv rh rr)` in O(1).
def xa_air_ra_rng_join_dense(dr, vid):
    nv = dr[1]
    rh = dr[2]
    em = al_vec_ref(rh, al_wrap((nv + vid)))
    if (em < 0):
        return None
    else:
        oh = al_vec_ref(rh, vid)
        rs = al_vec_ref(dr[3], vid)
        return cons((xa_air_ra_rng_add(0, oh, rs) if (oh >= 0) else rs), em)

# Union of two ascending range lists, merging overlapping or adjacent (hi + 1 >= lo) ranges.
def xa_air_ra_rng_union(a, b, acc):
    if ((a is None) and (b is None)):
        return reverse(acc)
    else:
        take_a = (al_bool((b is None)) or (pairp(a) and al_bool((head(head(a)) <= head(head(b))))))
        r = (head(a) if al_truthy(take_a) else head(b))
        return xa_air_ra_rng_union((tail(a) if al_truthy(take_a) else a), (b if al_truthy(take_a) else tail(b)), (
            cons(cons(head(head(acc)), xa_air_ra_max2(tail(head(acc)), tail(r))), tail(acc))
            if (pairp(acc) and (al_wrap((tail(head(acc)) + 1)) >= head(r)))
            else cons(r, acc)
        ))

# The leading local segments of `vid` in `segs` as an ascending range list (in reverse in `acc` until done).
def xa_air_ra_lseg_take(segs, vid, acc):
    if (pairp(segs) and al_num_eq(head(head(segs)), vid)):
        return xa_air_ra_lseg_take(tail(segs), vid, cons(tail(head(segs)), acc))
    else:
        return reverse(acc)

# Largest end of the ranges `rs`, at least `m`.
def xa_air_ra_ranges_max_hi(rs, m):
    if (rs is None):
        return m
    else:
        return xa_air_ra_ranges_max_hi(tail(rs), xa_air_ra_max2(m, tail(head(rs))))

# Ranges and last position `(rs . emax)` of a vreg from its range map entry `rent` (or nil) and its block-local
# segments `locs` (an ascending range list, or nil).
def xa_air_ra_rng_join(rent, locs):
    if (locs is None):
        if (rent is None):
            return None
        else:
            return cons(xa_air_ra_rng_final(rent), rent[3])
    elif (rent is None):
        if (tail(locs) is None):
            return cons(locs, tail(head(locs)))
        else:
            u = xa_air_ra_rng_union(locs, None, None)
            return cons(u, xa_air_ra_ranges_max_hi(u, -1))
    else:
        return cons(
            xa_air_ra_rng_union(xa_air_ra_rng_final(rent), locs, None),
            xa_air_ra_ranges_max_hi(locs, rent[3])
        )

# Final ascending ranges of a range map entry (a still-open run closes at position 0).
def xa_air_ra_rng_final(ent):
    if al_truthy(ent[0]):
        return xa_air_ra_rng_add(0, ent[1], ent[2])
    else:
        return ent[2]

# True when some range of `rs` holds position `p` strictly inside it (the vreg is live across an instruction at `p`).
def xa_air_ra_ranges_across_p(rs, p):
    if (rs is None):
        return None
    elif (head(head(rs)) >= p):
        return None
    elif (tail(head(rs)) > p):
        return True
    else:
        return xa_air_ra_ranges_across_p(tail(rs), p)

# Initializes zero counts for both ends of every candidate copy in `ds` so `cc-count-list` uses one lookup per def.
def xa_air_ra_cc_want(ds, cand, m):
    if (ds is None):
        return m
    else:
        return xa_air_ra_cc_want(tail(ds), cand, map_put(map_put(m, head(ds), 0), cand.get(head(ds)), 0))

# Definition counts of the tracked vregs (pre-seeded to 0 in `cnt`) among the defined vregs `dlist`.
def xa_air_ra_cc_count_list(dlist, cnt):
    if (dlist is None):
        return cnt
    else:
        v = head(dlist)
        c = cnt.get(v)
        return xa_air_ra_cc_count_list(tail(dlist), (cnt if (c is None) else map_put(cnt, v, al_wrap((c + 1)))))

# Definition count of tracked vreg `v` in `cnt`, a map or a dense i64-vec (-1 for an untracked id); nil if untracked.
def xa_air_ra_cc_cnt(cnt, v):
    if isinstance(cnt, list):
        c = al_vec_ref(cnt, v)
        if (c < 0):
            return None
        else:
            return c
    else:
        return cnt.get(v)

# True when candidate `d` is a qualifying pure copy: it and its source are each defined exactly once.
def xa_air_ra_cc_valid_p(d, cand, cnt):
    u = cand.get(d)
    return (
        al_bool((not (u is None))) and
        (al_equal(xa_air_ra_cc_cnt(cnt, d), 1) and al_equal(xa_air_ra_cc_cnt(cnt, u), 1))
    )

# Class root of qualifying copy `v`: follows copy sources while they qualify, at most `k` hops (the checker's
# xa-air-ra-chk-cc-follow bound); nil when the chain is longer, which leaves the copy a class of its own.
def xa_air_ra_cc_follow(v, cand, cnt, k):
    if (not al_truthy(xa_air_ra_cc_valid_p(v, cand, cnt))):
        return v
    elif (k <= 0):
        return None
    else:
        return xa_air_ra_cc_follow(cand.get(v), cand, cnt, al_wrap((k - 1)))

# Prepends root events `(d . root)` for the qualifying copies among `ds` (copies whose root lies more than 64 hops away
# get none).
def xa_air_ra_cc_roots_loop(ds, cand, cnt, acc):
    if (ds is None):
        return acc
    elif al_truthy(xa_air_ra_cc_valid_p(head(ds), cand, cnt)):
        r = xa_air_ra_cc_follow(head(ds), cand, cnt, 64)
        return xa_air_ra_cc_roots_loop(tail(ds), cand, cnt, (acc if (r is None) else cons(cons(head(ds), r), acc)))
    else:
        return xa_air_ra_cc_roots_loop(tail(ds), cand, cnt, acc)

# True when every candidate copy def of `ds` and its source (`cand`) is a fixnum vreg id in `0..n-1`, so the
# definition counts fit a dense vector.
def xa_air_ra_ccd_ok_p(ds, cand, n):
    if (ds is None):
        return True
    else:
        d = head(ds)
        u = cand.get(head(ds))
        if (numberp(d) and (d >= 0) and (d < n) and numberp(u) and (u >= 0) and (u < n)):
            return xa_air_ra_ccd_ok_p(tail(ds), cand, n)
        else:
            return None

# Dense xa-air-ra-cc-want: seeds the counts of both ends of every candidate copy of `ds` to 0 (untracked ids hold -1).
# local
# !unique: cnt: !i64-vec, -> !i64-vec
def xa_air_ra_ccd_want(ds, cand, cnt: list[int]) -> list[int]:
    if (ds is None):
        return cnt
    else:
        return xa_air_ra_ccd_want(tail(ds), cand, i64_vec_set(i64_vec_set(cnt, head(ds), 0), cand.get(head(ds)), 0))

# Dense xa-air-ra-cc-count-list: counts the definitions in `dlist` of the tracked vreg ids below `n`, in place.
# local
# !unique: cnt: !i64-vec, -> !i64-vec
def xa_air_ra_ccd_count(dlist, n, cnt: list[int]) -> list[int]:
    if (dlist is None):
        return cnt
    else:
        v = head(dlist)
        if (numberp(v) and (v >= 0) and (v < n) and (al_vec_ref(cnt, v) >= 0)):
            return xa_air_ra_ccd_count(tail(dlist), n, i64_vec_set(cnt, v, al_wrap((al_vec_ref(cnt, v) + 1))))
        else:
            return xa_air_ra_ccd_count(tail(dlist), n, cnt)

# Materializes only the single-definition copy links. Subsequent walks need no map lookups or count checks.
# local
# !unique: links: !i64-vec, -> !i64-vec
def xa_air_ra_ccd_links(ds, cand, cnt: list[int], links: list[int]) -> list[int]:
    if (ds is None):
        return links
    else:
        d = head(ds)
        u = cand.get(d)
        return xa_air_ra_ccd_links(tail(ds), cand, cnt, (
            i64_vec_set(links, d, u)
            if (al_num_eq(al_vec_ref(cnt, d), 1) and al_num_eq(al_vec_ref(cnt, u), 1))
            else links
        ))

# Same 64-hop cutoff as the checker, including cycles and exactly-64-hop paths to a terminal root.
# local
def xa_air_ra_ccd_follow(v: int, links: list[int], k: int) -> int:
    u = al_vec_ref(links, v)
    if (u < 0):
        return v
    elif (k <= 0):
        return -1
    else:
        return xa_air_ra_ccd_follow(u, links, al_wrap((k - 1)))

# Looks up qualifying copy roots in the dense link table; emits events in the same order as the sparse walk.
# local
def xa_air_ra_ccd_roots(ds, links: list[int], acc):
    if (ds is None):
        return acc
    else:
        d = head(ds)
        u = al_vec_ref(links, d)
        r = (-1 if (u < 0) else xa_air_ra_ccd_follow(u, links, 63))
        return xa_air_ra_ccd_roots(tail(ds), links, (acc if (r < 0) else cons(cons(d, r), acc)))

# Unsorted dense copy-class root events of the candidate copies `ds` (sources in `cand`, defined vregs `defs`, ids
# below `n`); the entry point the dense-vs-sparse parity self-test uses to reach the private dense walkers.
def xa_air_ra_ccd_dense_roots(cand, ds, defs, n):
    cnt = xa_air_ra_ccd_count(defs, n, xa_air_ra_ccd_want(ds, cand, ([-1] * n)))
    return xa_air_ra_ccd_roots(ds, xa_air_ra_ccd_links(ds, cand, cnt, ([-1] * n)), None)

# Copy-class roots as vid-sorted `(vid . root)` events from the candidate copies `cand` (`d -> u`: a copy op with one
# def and one use, collected by the interval walk with their defs in `cand-l`). Use dense tables only for in-range IDs
# and sufficiently many candidates to amortize initialization; preserve the sparse walk for all other cases.
def xa_air_ra_cc_roots(cand, cand_l, dlist, n):
    if (cand_l is None):
        return None
    else:
        return xa_air_ra_sort_car(
            (
                (
                    lambda cnt:
                        (
                            xa_air_ra_ccd_roots(cand_l, xa_air_ra_ccd_links(cand_l, cand, cnt, ([-1] * n)), None)
                            if pairp(tail(tail(tail(tail(cand_l)))))
                            else xa_air_ra_cc_roots_loop(cand_l, cand, cnt, None)
                        )
                )(xa_air_ra_ccd_count(dlist, n, xa_air_ra_ccd_want(cand_l, cand, ([-1] * n))))
                if ((n <= 4000) and al_truthy(xa_air_ra_ccd_ok_p(cand_l, cand, n)))
                else xa_air_ra_cc_roots_loop(cand_l, cand, xa_air_ra_cc_count_list(dlist, xa_air_ra_cc_want(cand_l, cand, {})), None)
            )
        )

# Next sparse-table level from `v`: `w[i] = v[i] | v[i + half]` for i in [0, n - half).
def xa_air_ra_st_level(v, half, i, n, acc):
    if (al_wrap((i + half)) >= n):
        return xa_air_list_to_vec(reverse(acc))
    else:
        return xa_air_ra_st_level(v, half, al_wrap((i + 1)), n, cons((al_vec_ref(v, i) | al_vec_ref(v, al_wrap((i + half)))), acc))

# Remaining levels from `prev` (level j-1, `half` = 2^(j-1)) while the next one is non-empty.
def xa_air_ra_st_build_loop(prev, half, acc):
    if (half >= al_len(prev)):
        return reverse(acc)
    else:
        w = xa_air_ra_st_level(prev, half, 0, al_len(prev), None)
        return xa_air_ra_st_build_loop(w, al_wrap((half * 2)), cons(w, acc))

# Range-OR sparse table of fixnum vector `v`: a vector of levels, level j holding the OR of each window of 2^j elements.
def xa_air_ra_st_build(v):
    return xa_air_list_to_vec(xa_air_ra_st_build_loop(v, 1, [v]))

# floor(log2 n) for n >= 1.
def xa_air_ra_ilog2(n, acc):
    if (n <= 1):
        return acc
    else:
        return xa_air_ra_ilog2((n >> 1), al_wrap((acc + 1)))

# OR of the table's base elements [lo, hi) (lo < hi) from two overlapping power-of-two windows,
# fast-pathing lengths 1 and 2 without computing ilog2.
def xa_air_ra_st_query(st, lo, hi):
    d = al_wrap((hi - lo))
    if al_num_eq(d, 1):
        return al_vec_ref(st[0], lo)
    elif al_num_eq(d, 2):
        lv0 = st[0]
        return (al_vec_ref(lv0, lo) | al_vec_ref(lv0, al_wrap((lo + 1))))
    else:
        j = xa_air_ra_ilog2(d, 0)
        lv = al_vec_ref(st, j)
        return (al_vec_ref(lv, lo) | al_vec_ref(lv, al_wrap((hi - al_wrap((1 << (j & 63)))))))

# Packs kind bits (low 4 bits) and clobber register mask (bits 4..) per interesting position into one 61-bit fixnum.
def xa_air_ra_xq_packed_vals(ipv, kv, k, n, csp_v, pos_mask, caller, acc):
    if (k >= n):
        return xa_air_list_to_vec(reverse(acc))
    else:
        p = al_vec_ref(ipv, k)
        m0 = (caller if al_truthy(xa_air_ra_vec_has_p(csp_v, p)) else 0)
        pm = (None if (pos_mask is None) else pos_mask.get(p))
        mk = (m0 if (pm is None) else (m0 | pm))
        return xa_air_ra_xq_packed_vals(ipv, kv, al_wrap((k + 1)), n, csp_v, pos_mask, caller, cons((al_wrap((mk << 4)) | al_vec_ref(kv, k)), acc))

# Clobber masks of the interesting positions `ipv[k..n)`: every caller-saved register at a call or default safepoint
# (`csp-v`), plus the registers explicitly clobbered there (`pos-mask`, nil when none).
def xa_air_ra_xq_pos_masks(ipv, k, n, csp_v, pos_mask, caller, acc):
    if (k >= n):
        return xa_air_list_to_vec(reverse(acc))
    else:
        p = al_vec_ref(ipv, k)
        m0 = (caller if al_truthy(xa_air_ra_vec_has_p(csp_v, p)) else 0)
        pm = (None if (pos_mask is None) else pos_mask.get(p))
        return xa_air_ra_xq_pos_masks(ipv, al_wrap((k + 1)), n, csp_v, pos_mask, caller, cons((m0 if (pm is None) else (m0 | pm)), acc))

# Fills the next-position table in place for positions `p..maxp`: `nv[p]` is the index of the first interesting
# position of `ipv` above `p`.
# local
# !unique: nv: !i64-vec, -> !i64-vec
def xa_air_ra_xq_next_fill(nv: list[int], ipv, n, k, p, maxp) -> list[int]:
    if (p > maxp):
        return nv
    elif ((k < n) and (al_vec_ref(ipv, k) <= p)):
        return xa_air_ra_xq_next_fill(nv, ipv, n, al_wrap((k + 1)), p, maxp)
    else:
        return xa_air_ra_xq_next_fill(i64_vec_set(nv, p, k), ipv, n, k, al_wrap((p + 1)), maxp)

# Compact crossing context `(vec ipv n table-a table-b nil next-v)`, `next-v` an i64-vec: when the target has <= 56
# numbered registers (both x86-64 and AArch64), packs `(mask << 4) | kind` into one sparse table (`table-b = nil`) to
# halve build/query work.
def xa_air_ra_xq_context(xpc, clob_map, target, maxp):
    ipv = xpc[0]
    kv = xpc[1]
    n = al_len(ipv)
    exp_m = clob_map[2]
    pos_mask = (
        None
        if al_num_eq(al_len(exp_m), 0)
        else xa_air_ra_lx_pos_masks(map_keys(exp_m), exp_m, xa_air_ra_tgt_reg_idx_map(target), {})
    )
    csp_v = clob_map[1]
    caller = xa_air_ra_tgt_caller_mask(target)
    next_v = xa_air_ra_xq_next_fill(([0] * (0 if (maxp < 0) else al_wrap((maxp + 1)))), ipv, n, 0, 0, maxp)
    if (al_len(xa_air_ra_tgt_reg_names(target)) <= 56):
        return [
            ipv,
            n,
            xa_air_ra_st_build(xa_air_ra_xq_packed_vals(ipv, kv, 0, n, csp_v, pos_mask, caller, None)),
            None,
            None,
            next_v
        ]
    else:
        return [
            ipv,
            n,
            xa_air_ra_st_build(kv),
            xa_air_ra_st_build(xa_air_ra_xq_pos_masks(ipv, 0, n, csp_v, pos_mask, caller, None)),
            None,
            next_v
        ]

# Queries the packed `(mask << 4) | kind` sparse table over ascending live ranges, accumulating OR in `acc`.
def xa_air_ra_xq_ranges_packed(rs, nv, pt, acc):
    if (rs is None):
        if al_num_eq(acc, 0):
            return None
        else:
            return cons((acc & 15), (acc >> 4))
    else:
        r0 = head(rs)
        lo = head(r0)
        hi = tail(r0)
        if (al_wrap((hi - lo)) < 2):
            return xa_air_ra_xq_ranges_packed(tail(rs), nv, pt, acc)
        else:
            k0 = al_vec_ref(nv, lo)
            k1 = al_vec_ref(nv, al_wrap((hi - 1)))
            return xa_air_ra_xq_ranges_packed(tail(rs), nv, pt, ((acc | xa_air_ra_st_query(pt, k0, k1)) if (k0 < k1) else acc))

# Queries the kinds and clobber mask strictly inside the live ranges; returns `(bits . mask)` or nil.
# When `mt` is nil, `kt` is a single packed `(mask << 4) | kind` sparse table.
def xa_air_ra_xq_ranges(rs, nv, kt, mt, bits, mask):
    if (mt is None):
        if (pairp(rs) and (tail(rs) is None)):
            r0 = head(rs)
            lo = head(r0)
            hi = tail(r0)
            if (al_wrap((hi - lo)) < 2):
                return None
            else:
                k0 = al_vec_ref(nv, lo)
                k1 = al_vec_ref(nv, al_wrap((hi - 1)))
                if (k0 < k1):
                    pv = xa_air_ra_st_query(kt, k0, k1)
                    if al_num_eq(pv, 0):
                        return None
                    else:
                        return cons((pv & 15), (pv >> 4))
                else:
                    return None
        else:
            return xa_air_ra_xq_ranges_packed(rs, nv, kt, 0)
    elif (rs is None):
        if al_num_eq(bits, 0):
            return None
        else:
            return cons(bits, mask)
    else:
        lo = head(head(rs))
        hi = tail(head(rs))
        if (al_wrap((hi - lo)) < 2):
            return xa_air_ra_xq_ranges(tail(rs), nv, kt, mt, bits, mask)
        else:
            k0 = al_vec_ref(nv, lo)
            k1 = al_vec_ref(nv, al_wrap((hi - 1)))
            if (k0 < k1):
                return xa_air_ra_xq_ranges(tail(rs), nv, kt, mt, (bits | xa_air_ra_st_query(kt, k0, k1)), (mask | xa_air_ra_st_query(mt, k0, k1)))
            else:
                return xa_air_ra_xq_ranges(tail(rs), nv, kt, mt, bits, mask)

# Cold-safepoint positions of the sorted vector `cv` strictly inside the ascending ranges `rs`, ascending.
def xa_air_ra_xq_csps(rs, cv, acc):
    if (rs is None):
        return reverse(acc)
    else:
        return xa_air_ra_xq_csps(tail(rs), cv, xa_air_ra_xq_csps_scan(cv, xa_air_ra_vec_first_gt(cv, head(head(rs)), 0, al_len(cv)), tail(head(rs)), acc))

# Prepends the positions `cv[k..]` below `hi`.
def xa_air_ra_xq_csps_scan(cv, k, hi, acc):
    if ((k >= al_len(cv)) or (al_vec_ref(cv, k) >= hi)):
        return acc
    else:
        return xa_air_ra_xq_csps_scan(cv, al_wrap((k + 1)), hi, cons(al_vec_ref(cv, k), acc))

# True when the interval is live across some call, safepoint or clobbering instruction (compact, list or span form).
def xa_air_ra_iv_crosses_any_p(iv):
    return al_bool((not (xa_air_ra_iv_xp(iv) is None)))

# Folds vid-sorted hint events into a map `vid -> hint` (`kind`: 'first, 'tied, 'uniq or 'segs; the fallback for vregs
# whose ids are not their indices).
def xa_air_ra_ev_to_map(evs, kind, m):
    if (evs is None):
        return m
    else:
        vid = head(head(evs))
        v = (xa_air_ra_ev_tied(evs, vid, None) if al_eq(kind, sym("tied")) else (xa_air_ra_ev_uniq(evs, vid, None) if al_eq(kind, sym("uniq")) else (xa_air_ra_lseg_take(evs, vid, None) if al_eq(kind, sym("segs")) else xa_air_ra_ev_first(evs, vid))))
        return xa_air_ra_ev_to_map(xa_air_ra_ev_drop_eq(evs, vid), kind, (m if (v is None) else map_put(m, vid, v)))

# Materializes the final list of interval records with hole-aware safepoint/call crossing flags and crossed positions
# (compact form with a clobber mask when `xq-mode` is set: `xq` the compact context, or nil without interesting
# positions; such records also carry the secondary tie in slot 17). The fixed/tied/edge-copy/copy-root/secondary-tie
# hints `fe te ie oe ce t2e` and the local range segments `le` are vid-sorted event lists zipped in vreg order while
# `zip-p` (returning 'restart at the first vreg whose id is not its index), else maps of the folded hints.
# local
def xa_air_ra_iv_build_list_loop(vregs: list[Any], i: int, n: int, spans, arena_m, must_spill_m, xpc, rng, has_arena, has_ms, xq_mode, xq, zip_p, fe, te, ie, oe, ce, le, t2e, acc):
    if (i >= n):
        return reverse(acc)
    else:
        vr = al_vec_ref(vregs, i)
        vid = vr[0]
        rep = vr[2]
        l_p = ((pairp(le) and al_bool(al_num_eq(head(head(le)), vid))) if al_truthy(zip_p) else None)
        locs = (xa_air_ra_lseg_take(le, vid, None) if al_truthy(l_p) else (None if al_truthy(zip_p) else le.get(vid)))
        rj = (None if (rng is None) else (xa_air_ra_rng_join_dense(rng, vid) if vecp(rng) else xa_air_ra_rng_join(rng.get(vid), locs)))
        rr = (None if (rj is None) else head(rj))
        sph = (spans.get(vid) if (rng is None) else None)
        s = (head(head(rr)) if pairp(rr) else (-1 if (sph is None) else head(sph)))
        e = (tail(rj) if pairp(rr) else (-1 if (sph is None) else tail(sph)))
        rs = (rr if pairp(rr) else (None if (s < 0) else [cons(s, e)]))
        xr = ((None if ((xq is None) or (s < 0)) else xa_air_ra_xq_ranges(rs, xq[5], xq[2], xq[3], 0, 0)) if al_truthy(xq_mode) else (cons(0, None) if ((xpc is None) or (s < 0)) else (lambda ipv: xa_air_ra_xp_ranges(rs, ipv, xpc[1], al_len(ipv), 0, None))(xpc[0])))
        kbits = (0 if (xr is None) else head(xr))
        cross_sp = al_bool((not al_num_eq((kbits & 1), 0)))
        cross_call = (
            al_bool((not al_num_eq((kbits & 2), 0))) or
            (al_bool((not al_num_eq((kbits & 4), 0))) and al_eq(xa_air_ra_rep_kind(rep), sym("simd")))
        )
        xp = (
            (None if (xr is None) else (sym("crossed") if al_num_eq((kbits & 4), 0) else sym("csp")))
            if al_truthy(xq_mode)
            else tail(xr)
        )
        f_p = ((pairp(fe) and al_bool(al_num_eq(head(head(fe)), vid))) if al_truthy(zip_p) else None)
        t_p = ((pairp(te) and al_bool(al_num_eq(head(head(te)), vid))) if al_truthy(zip_p) else None)
        i_p = ((pairp(ie) and al_bool(al_num_eq(head(head(ie)), vid))) if al_truthy(zip_p) else None)
        o_p = ((pairp(oe) and al_bool(al_num_eq(head(head(oe)), vid))) if al_truthy(zip_p) else None)
        c_p = ((pairp(ce) and al_bool(al_num_eq(head(head(ce)), vid))) if al_truthy(zip_p) else None)
        fh = (tail(head(fe)) if al_truthy(f_p) else (None if al_truthy(zip_p) else fe.get(vid)))
        th = (xa_air_ra_ev_tied(te, vid, None) if al_truthy(t_p) else (None if al_truthy(zip_p) else te.get(vid)))
        ah = (arena_m.get(vid) if al_truthy(has_arena) else None)
        msh = (al_bool((vid in must_spill_m)) if al_truthy(has_ms) else None)
        ein = (xa_air_ra_ev_uniq(ie, vid, None) if al_truthy(i_p) else (None if al_truthy(zip_p) else ie.get(vid)))
        eout = (xa_air_ra_ev_uniq(oe, vid, None) if al_truthy(o_p) else (None if al_truthy(zip_p) else oe.get(vid)))
        cr = (tail(head(ce)) if al_truthy(c_p) else (None if al_truthy(zip_p) else ce.get(vid)))
        t2_p = ((pairp(t2e) and al_bool(al_num_eq(head(head(t2e)), vid))) if al_truthy(zip_p) else None)
        t2 = (tail(head(t2e)) if al_truthy(t2_p) else (None if al_truthy(zip_p) else t2e.get(vid)))
        if (al_truthy(zip_p) and (not al_num_eq(vid, i))):
            return sym("restart")
        else:
            return xa_air_ra_iv_build_list_loop(vregs, al_wrap((i + 1)), n, spans, arena_m, must_spill_m, xpc, rng, has_arena, has_ms, xq_mode, xq, zip_p, (xa_air_ra_ev_drop_eq(tail(fe), vid) if al_truthy(f_p) else fe), (xa_air_ra_ev_drop_eq(tail(te), vid) if al_truthy(t_p) else te), (xa_air_ra_ev_drop_eq(tail(ie), vid) if al_truthy(i_p) else ie), (xa_air_ra_ev_drop_eq(tail(oe), vid) if al_truthy(o_p) else oe), (xa_air_ra_ev_drop_eq(tail(ce), vid) if al_truthy(c_p) else ce), (xa_air_ra_ev_drop_eq(tail(le), vid) if al_truthy(l_p) else le), (xa_air_ra_ev_drop_eq(tail(t2e), vid) if al_truthy(t2_p) else t2e), cons(
                (
                    [
                        vid,
                        rep,
                        s,
                        e,
                        cross_sp,
                        cross_call,
                        fh,
                        th,
                        ah,
                        msh,
                        None,
                        xp,
                        ein,
                        eout,
                        rs,
                        cr,
                        (0 if (xr is None) else tail(xr)),
                        t2
                    ]
                    if al_truthy(xq_mode)
                    else [vid, rep, s, e, cross_sp, cross_call, fh, th, ah, msh, None, xp, ein, eout, rs, cr]
                ),
                acc
            ))

# Builds full `ra-ivinfo` (intervals, flag ranges, safepoints, calls, clobbers, arena exits), with a fast single-block bypass.
def xa_air_ra_build_intervals_core(mfn, order, live_in, live_out, single_blk_p):
    return xa_air_ra_build_intervals_tgt(mfn, order, live_in, live_out, single_blk_p, None)

# xa-air-ra-build-intervals-core for the allocator of `target` (nil: the checker's explicit records): the records get
# the compact crossing form with clobber masks and the bundle carries the clobber structure (slot 12).
# When `has-arena-p` is nil, skips the whole-function arena-CFG scan.
def xa_air_ra_build_intervals_tgt_opt(mfn, order, live_in, live_out, single_blk_p, target, has_arena_p):
    vregs = mfn[2]
    nv = al_len(vregs)
    blks = mfn[3]
    acfg = (cons({}, {}) if (not al_truthy(has_arena_p)) else ((
        lambda minsts0:
            cons(tail(xa_air_ra_assign_arena_ids_insts(minsts0, 0, al_len(minsts0), 0, 1, {})), {})
    )(blks[0][4]) if al_truthy(single_blk_p) else xa_air_ra_compute_arena_cfg(blks, order)))
    id_map = head(acfg)
    arena_in = tail(acfg)
    must_spill_m = (
        {}
        if (al_truthy(single_blk_p) or (mfn[5] is None))
        else xa_air_ra_compute_must_spill_loop(blks, order, live_in, {})
    )
    x64_p = (al_bool((not (target is None))) and al_equal(xa_air_ra_tgt_name(target), "x86-64"))
    wres = xa_air_ra_iv_walk_blks(order, blks, live_in, live_out, id_map, arena_in, 0, single_blk_p, {}, None, None, {}, {}, None, None, None, None, None, None, {}, None, None, None, None, x64_p, None)
    arena_m = wres[3]
    fr_list = wres[4]
    sp_list = wres[5]
    call_list = wres[6]
    clob_list = wres[7]
    ae_list = wres[8]
    fclob_list = wres[9]
    blk_spans = wres[10]
    rngs = (None if al_truthy(single_blk_p) else (xa_air_ra_rngd_build(reverse(order), blks, live_in, live_out, blk_spans, nv) if ((not (target is None)) and
        (nv > 0) and
        (nv <= 4000) and
        al_truthy(xa_air_ra_liv_vregs_lim_ok_p(vregs, 0, nv, nv))) else xa_air_ra_rng_build(reverse(order), blks, live_in, live_out, blk_spans)))
    rng = (None if al_truthy(single_blk_p) else head(rngs))
    segs = (None if al_truthy(single_blk_p) else tail(rngs))
    spans1 = (
        xa_air_ra_iv_rev_blks(reverse(order), blks, live_in, live_out, blk_spans, wres[0], {})
        if al_truthy(single_blk_p)
        else None
    )
    csp_list = wres[12]
    xpc = xa_air_ra_xp_context(sp_list, call_list, clob_list, csp_list)
    clob_map = (None if (target is None) else xa_air_ra_build_clob_map(target, sp_list, call_list, clob_list))
    xq = (
        None
        if ((target is None) or (xpc is None))
        else xa_air_ra_xq_context(xpc, clob_map, target, wres[16])
    )
    ecp = (
        cons(None, None)
        if al_truthy(single_blk_p)
        else xa_air_ra_ec_partner_maps(order, blks, None, None)
    )
    fixed_ev = xa_air_ra_sort_car(reverse(wres[1]))
    tied_ev = xa_air_ra_sort_car(reverse(wres[2]))
    tied2_ev = xa_air_ra_sort_car(reverse(wres[17]))
    croots = xa_air_ra_cc_roots(wres[11], wres[15], wres[14], nv)
    has_arena = al_bool((al_len(arena_m) > 0))
    has_ms = al_bool((al_len(must_spill_m) > 0))
    ivs0 = xa_air_ra_iv_build_list_loop(vregs, 0, nv, spans1, arena_m, must_spill_m, xpc, rng, has_arena, has_ms, al_bool((not (target is None))), xq, True, fixed_ev, tied_ev, head(ecp), tail(ecp), croots, segs, tied2_ev, None)
    ivs = (
        xa_air_ra_iv_build_list_loop(vregs, 0, nv, spans1, arena_m, must_spill_m, xpc, rng, has_arena, has_ms, al_bool((not (target is None))), xq, None, xa_air_ra_ev_to_map(fixed_ev, sym("first"), {}), xa_air_ra_ev_to_map(tied_ev, sym("tied"), {}), xa_air_ra_ev_to_map(head(ecp), sym("uniq"), {}), xa_air_ra_ev_to_map(tail(ecp), sym("uniq"), {}), xa_air_ra_ev_to_map(croots, sym("first"), {}), xa_air_ra_ev_to_map(segs, sym("segs"), {}), xa_air_ra_ev_to_map(tied2_ev, sym("first"), {}), None)
        if al_eq(ivs0, sym("restart"))
        else ivs0
    )
    return [
        sym("ra-ivinfo"),
        ivs,
        fr_list,
        sp_list,
        call_list,
        clob_list,
        ae_list,
        blk_spans,
        must_spill_m,
        fclob_list,
        csp_list,
        wres[13],
        clob_map
    ]

# Compatibility wrapper for `xa-air-ra-build-intervals-tgt-opt` with arena scanning enabled.
def xa_air_ra_build_intervals_tgt(mfn, order, live_in, live_out, single_blk_p, target):
    return xa_air_ra_build_intervals_tgt_opt(mfn, order, live_in, live_out, single_blk_p, target, True)

# Multi-block interval-construction entry point wrapping `xa-air-ra-build-intervals-core`.
def xa_air_ra_build_intervals(mfn, order, live_in, live_out):
    return xa_air_ra_build_intervals_core(mfn, order, live_in, live_out, None)

# Active positions of ascending ranges `rs` within [from-s, lim], ignoring cold-tail positions past `lim` for hot values.
# local
def xa_air_ra_ranges_len_lim(rs, from_s: int, lim: int, acc: int) -> int:
    if (rs is None):
        return acc
    else:
        r = head(rs)
        lo0 = head(r)
        hi0 = tail(r)
        if (lo0 > lim):
            return acc
        elif (hi0 < from_s):
            return xa_air_ra_ranges_len_lim(tail(rs), from_s, lim, acc)
        else:
            lo = (from_s if (lo0 < from_s) else lo0)
            hi = (lim if (hi0 > lim) else hi0)
            return xa_air_ra_ranges_len_lim(tail(rs), from_s, lim, al_wrap((acc + al_wrap((al_wrap((hi - lo)) + 1)))))

# Hot active register-time of `rs` from `from-s` onward: clamps at `hot-end` for hot intervals, full length for cold ones.
def xa_air_ra_ranges_len_hot(rs, from_s: int, hot_end: int) -> int:
    if ((hot_end >= 0) and (from_s <= hot_end)):
        return xa_air_ra_ranges_len_lim(rs, from_s, hot_end, 0)
    else:
        return xa_air_ra_ranges_len_from(rs, from_s, 0)

# Collects all unexpired occupancy records in `occ` whose live ranges intersect `rs`.
def xa_air_ra_lx_conflicts(occ, rs, s: int, acc):
    if (occ is None):
        return acc
    elif ((head(head(occ)) >= s) and al_truthy(xa_air_ra_ranges_meet_p(head(tail(head(occ))), rs))):
        return xa_air_ra_lx_conflicts(tail(occ), rs, s, cons(head(occ), acc))
    else:
        return xa_air_ra_lx_conflicts(tail(occ), rs, s, acc)

# Sums weight, hot active length from `s`, max span end, and `ptr`/safepoint-crossing flag across conflicts in `occ`.
# local
def xa_air_ra_evict_many_loop(occ, rs, s: int, hot_end: int, weight_m, wsum: int, lsum: int, mend: int, keep):
    if (occ is None):
        return [wsum, lsum, mend, keep]
    elif ((head(head(occ)) >= s) and al_truthy(xa_air_ra_ranges_meet_p(head(tail(head(occ))), rs))):
        ent = head(occ)
        other = tail(tail(ent))
        w = xa_air_ra_iv_weight(other[0], weight_m)
        rl = xa_air_ra_ranges_len_hot(head(tail(ent)), s, hot_end)
        k1 = (
            keep
            if al_truthy(keep)
            else al_or(
                (other[4] if (al_len(other) > 4) else None),
                lambda: (
                    al_equal(other[1], "ptr") or
                    al_bool((not al_eq(xa_air_ra_rep_kind(other[1]), sym("raw-int"))))
                )
            )
        )
        return xa_air_ra_evict_many_loop(tail(occ), rs, s, hot_end, weight_m, al_wrap((wsum + w)), al_wrap((lsum + rl)), xa_air_ra_max2(mend, head(ent)), k1)
    else:
        return xa_air_ra_evict_many_loop(tail(occ), rs, s, hot_end, weight_m, wsum, lsum, mend, keep)

# Multi-occupant eviction score for `occ` (only called on `'many` conflicts); returns `(density . max-end)` or nil.
def xa_air_ra_evict_many(occ, rs, s: int, hot_end: int, iv_d: int, iv_w: int, weight_m):
    sm = xa_air_ra_evict_many_loop(occ, rs, s, hot_end, weight_m, 0, 0, -1, None)
    ws = sm[0]
    ow = xa_air_ra_density_len(ws, sm[1])
    if (((ws < 100) and (iv_w >= 100) and (not al_truthy(sm[3]))) or ((ws < iv_w) and (ow < iv_d))):
        return cons(ow, sm[2])
    else:
        return None

# Fallback step of `xa-air-ra-lx-find-evict` checking `'many` conflicts before advancing to `(cdr cands)`.
# local
def xa_air_ra_lx_find_evict_rest(ent, i, cands, active, rs, s, cm, hot_end, iv_len, iv_d, iv_w, weight_m, best, best_w, best_end):
    sc = (
        xa_air_ra_evict_many(al_vec_ref(active, i), rs, s, hot_end, iv_d, iv_w, weight_m)
        if al_eq(ent, sym("many"))
        else None
    )
    if ((not (sc is None)) and
        ((best < 0) or (head(sc) < best_w) or (al_num_eq(head(sc), best_w) and (tail(sc) > best_end)))):
        return xa_air_ra_lx_find_evict(
            tail(cands),
            active,
            rs,
            s,
            cm,
            hot_end,
            iv_len,
            iv_d,
            iv_w,
            weight_m,
            i,
            head(sc),
            tail(sc)
        )
    else:
        return xa_air_ra_lx_find_evict(
            tail(cands),
            active,
            rs,
            s,
            cm,
            hot_end,
            iv_len,
            iv_d,
            iv_w,
            weight_m,
            best,
            best_w,
            best_end
        )

# Removes all conflicting occupancy records `confs` from `loc-map` and `occ` and prepends their intervals to `spills`.
def xa_air_ra_lx_evict_drop(confs, loc_map, occ, spills):
    if (confs is None):
        return [loc_map, occ, spills]
    else:
        ent = head(confs)
        other = tail(tail(ent))
        return xa_air_ra_lx_evict_drop(tail(confs), map_del(loc_map, other[0]), xa_air_ra_occ_drop(occ, ent, None), cons(other, spills))

# Attempts to relocate an un-coalesced lone occupant of fixed register `fi` into a free caller-saved or already-used
# register (zero new callee saves); returns `(list fi ent r)` or nil.
def xa_air_ra_lx_reloc_fixed(fi: int, rs, s: int, cx, active, pm, used: int):
    ent = xa_air_ra_lx_conflict(al_vec_ref(active, fi), rs, s, None)
    if (not pairp(ent)):
        return None
    else:
        v = tail(tail(ent))
        if ((v[2] <= 0) or
            (not (v[6] is None)) or
            (not (xa_air_ra_iv_ein(v) is None)) or
            (not (xa_air_ra_iv_eout(v) is None)) or
            (not (xa_air_ra_iv_croot(v) is None))):
            return None
        else:
            code = xa_air_ra_lx_cand_code(v, cx[3])
            if (code is None):
                return None
            else:
                vc = al_vec_ref(cx[6], code)
                vrs = head(tail(ent))
                vcm = (
                    (xa_air_ra_lx_clob_mask(v, cx) | cx[7][0])
                    if (al_num_eq(code, 1) and (xa_air_ra_iv_class(v) in cx[13]))
                    else xa_air_ra_lx_clob_mask(v, cx)
                )
                r = xa_air_ra_lx_reloc_pick(vc, fi, v, vrs, vcm, active, pm, (used | cx[10]), True)
                if (r >= 0):
                    return [fi, ent, r]
                else:
                    return None

# Runs post-scan edge-copy recoalescing when eviction did not run, using only already-used registers.
def xa_air_ra_lx_recoal_only(sorted_ivs, cx, st):
    n = al_len(cx[4])
    occ = xa_air_ra_lx_refill_occ(sorted_ivs, st[0], cx[5], xa_air_list_to_vec(xa_air_w13b_n_nils(n, None)))
    lm1 = xa_air_ra_lx_recoal_loop(sorted_ivs, cx, st[0], occ, st[4])
    return [lm1, st[1], st[2], st[3], st[4], st[5]]

# Prepends the intervals of untried refill pairs to the remaining-spill list `rem`.
def xa_air_ra_lx_refill_rest(pairs, rem):
    if (pairs is None):
        return rem
    else:
        return xa_air_ra_lx_refill_rest(tail(pairs), cons(tail(head(pairs)), rem))

