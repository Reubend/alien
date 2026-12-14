# [Alien pure view (python) | 186 fns, 0 structs | 0 effectful]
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

# Extract a 1..4-instruction straight-line stub body followed by `(7 tgt)`, returning `(cons body tgt)` or nil.
def xa_be_x64_stub_body(xs, k, acc):
    if (xs is None):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        if (al_num_eq(op, 7) and (k > 0)):
            return cons(reverse(acc), nth(1, ins))
        elif ((k >= 4) or
            al_num_eq(op, 0) or
            al_num_eq(op, 5) or
            al_num_eq(op, 6) or
            al_num_eq(op, 7) or
            al_num_eq(op, 8) or
            al_num_eq(op, 9) or
            al_num_eq(op, 21) or
            al_num_eq(op, 51) or
            al_num_eq(op, 191) or
            al_num_eq(op, 267) or
            al_num_eq(op, 59) or
            al_num_eq(op, 60) or
            al_num_eq(op, 75) or
            al_num_eq(op, 186)):
            return None
        else:
            return xa_be_x64_stub_body(tail(xs), al_wrap((k + 1)), cons(ins, acc))

# Find possible hoistable stubs before allocating the full reference and fallthrough tables.
# A stub must follow a terminator, cannot alias the next label, and ends in a local direct jump.
# local
def xa_be_x64_stub_candidates(xs, prev_term, keep_lbl, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        rest = tail(xs)
        op = head(ins)
        __xar_case_k = op
        if al_equal(__xar_case_k, 0):
            l = head(tail(ins))
            sb = (
                xa_be_x64_stub_body(rest, 0, None)
                if (al_truthy(prev_term) and
                    al_truthy(xa_be_x64_peep_local_lbl_p(l)) and
                    (not al_equal(l, keep_lbl)))
                else None
            )
            dst = (tail(sb) if al_truthy(sb) else None)
            return xa_be_x64_stub_candidates(rest, None, keep_lbl, (
                cons(cons(l, sb), acc)
                if (al_truthy(sb) and
                    al_truthy(xa_be_x64_peep_local_lbl_p(dst)) and
                    (not al_equal(l, dst)) and
                    (not al_equal(dst, keep_lbl)))
                else acc
            ))
        elif al_equal(__xar_case_k, 7) or al_equal(__xar_case_k, 8) or al_equal(__xar_case_k, 21) or al_equal(__xar_case_k, 60):
            return xa_be_x64_stub_candidates(rest, True, keep_lbl, acc)
        else:
            return xa_be_x64_stub_candidates(rest, None, keep_lbl, acc)

# Select stubs with one destination predecessor and neither fallthrough nor address-taken aliases.
# Process them in source order so conflicting candidates keep the original winner.
# local
def xa_be_x64_stub_collect(cands, ref_cnt, fall_m, bad_m, drop_m, redir_m, splice_m, used_m):
    if (cands is None):
        return [drop_m, redir_m, splice_m]
    else:
        entry = head(cands)
        ls = head(entry)
        sb = tail(entry)
        lt = tail(sb)
        sc = ref_cnt.get(ls)
        if ((not (sc is None)) and
            (sc >= 1) and
            al_equal(ref_cnt.get(lt), 1) and
            (not (ls in fall_m)) and
            (not (ls in bad_m)) and
            (not (ls in used_m)) and
            (not (lt in fall_m)) and
            (not (lt in bad_m)) and
            (not (lt in used_m))):
            return xa_be_x64_stub_collect(tail(cands), ref_cnt, fall_m, bad_m, map_put(drop_m, ls, True), map_put(redir_m, ls, lt), map_put(splice_m, lt, head(sb)), map_put(map_put(used_m, ls, True), lt, True))
        else:
            return xa_be_x64_stub_collect(tail(cands), ref_cnt, fall_m, bad_m, drop_m, redir_m, splice_m, used_m)

# Skip a dropped stub's instructions up through its terminating `(7 tgt)`.
def xa_be_x64_stub_skip(xs):
    if (xs is None):
        return None
    elif al_num_eq(head(head(xs)), 7):
        return tail(xs)
    else:
        return xa_be_x64_stub_skip(tail(xs))

# Apply single-predecessor stub hoisting: drop hoisted stubs, redirect branches to `L_tgt`, and splice body at `L_tgt`.
def xa_be_x64_stub_rewrite(xs, drop_m, redir_m, splice_m, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        op = head(ins)
        if (al_num_eq(op, 0) and (nth(1, ins) in drop_m)):
            return xa_be_x64_stub_rewrite(xa_be_x64_stub_skip(tail(xs)), drop_m, redir_m, splice_m, acc)
        elif (al_num_eq(op, 0) and (nth(1, ins) in splice_m)):
            return xa_be_x64_stub_rewrite(tail(xs), drop_m, redir_m, splice_m, xa_rev_prepend(splice_m.get(nth(1, ins)), cons(ins, acc)))
        elif ((al_num_eq(op, 5) or al_num_eq(op, 6)) and (nth(2, ins) in redir_m)):
            return xa_be_x64_stub_rewrite(tail(xs), drop_m, redir_m, splice_m, cons([op, nth(1, ins), redir_m.get(nth(2, ins))], acc))
        elif ((al_num_eq(op, 7) or al_num_eq(op, 8)) and (nth(1, ins) in redir_m)):
            return xa_be_x64_stub_rewrite(tail(xs), drop_m, redir_m, splice_m, cons([op, redir_m.get(nth(1, ins))], acc))
        else:
            return xa_be_x64_stub_rewrite(tail(xs), drop_m, redir_m, splice_m, cons(ins, acc))

# Collect branch/address references and the only label shapes that may need CFG cleanup.
# Keep candidate trampolines until all RIP-relative references are known, including forward ones.
# local
def xa_be_x64_ddb_index(xs, after_term, all_m, addr_m, dead, tramps):
    if (xs is None):
        return [all_m, addr_m, dead, tramps]
    else:
        ins = head(xs)
        rest = tail(xs)
        op = head(ins)
        __xar_case_k = op
        if al_equal(__xar_case_k, 0):
            l = nth(1, ins)
            if al_truthy(xa_be_x64_peep_local_lbl_p(l)):
                next = (None if (rest is None) else head(rest))
                dst = (nth(1, next) if (pairp(next) and al_num_eq(head(next), 7)) else None)
                return xa_be_x64_ddb_index(rest, after_term, all_m, addr_m, (cons(l, dead) if (al_truthy(after_term) and (not (l in all_m))) else dead), (
                    map_put(tramps, l, dst)
                    if ((not (dst is None)) and al_truthy(xa_be_x64_peep_local_lbl_p(dst)) and (not al_equal(l, dst)))
                    else tramps
                ))
            else:
                return xa_be_x64_ddb_index(rest, None, all_m, addr_m, dead, tramps)
        elif al_equal(__xar_case_k, 5) or al_equal(__xar_case_k, 6) or al_equal(__xar_case_k, 7) or al_equal(__xar_case_k, 8) or al_equal(__xar_case_k, 15) or al_equal(__xar_case_k, 16) or al_equal(__xar_case_k, 17) or al_equal(__xar_case_k, 47):
            l = (
                nth(2, ins)
                if (al_num_eq(op, 5) or al_num_eq(op, 6) or al_num_eq(op, 15) or al_num_eq(op, 16))
                else nth(1, ins)
            )
            loc_p = xa_be_x64_peep_local_lbl_p(l)
            all1 = (map_put(all_m, l, True) if (al_truthy(loc_p) and (not (l in all_m))) else all_m)
            addr1 = (
                map_put(addr_m, l, True)
                if (al_truthy(loc_p) and
                    (al_num_eq(op, 15) or al_num_eq(op, 16) or al_num_eq(op, 17) or al_num_eq(op, 47)) and
                    (not (l in addr_m)))
                else addr_m
            )
            dead1 = (
                cons(sym("unlabeled-dead"), dead)
                if (al_truthy(after_term) and ((dead is None) or (not al_eq(head(dead), sym("unlabeled-dead")))))
                else dead
            )
            return xa_be_x64_ddb_index(rest, (al_bool(al_num_eq(op, 7)) or al_bool(al_num_eq(op, 8))), all1, addr1, dead1, tramps)
        elif al_equal(__xar_case_k, 21) or al_equal(__xar_case_k, 60) or al_equal(__xar_case_k, 75):
            return xa_be_x64_ddb_index(rest, True, all_m, addr_m, (
                cons(sym("unlabeled-dead"), dead)
                if (al_truthy(after_term) and ((dead is None) or (not al_eq(head(dead), sym("unlabeled-dead")))))
                else dead
            ), tramps)
        elif al_equal(__xar_case_k, 51) or al_equal(__xar_case_k, 191) or al_equal(__xar_case_k, 267):
            return xa_be_x64_ddb_index(rest, after_term, all_m, addr_m, dead, tramps)
        else:
            return xa_be_x64_ddb_index(rest, None, all_m, addr_m, (
                cons(sym("unlabeled-dead"), dead)
                if (al_truthy(after_term) and ((dead is None) or (not al_eq(head(dead), sym("unlabeled-dead")))))
                else dead
            ), tramps)

# xa-be-x64-ddb-index with each referenced fixnum label of `lo..hi` marked in slot `l - lo` of `sb` (filled in place)
# instead of `all-m`, which keeps every other referenced label; returns `(list all-m addr-m dead tramps sb)`.
# local
# !unique: sb: !i64-vec
def xa_be_x64_ddb_index_bs(xs, after_term, all_m, sb: list[int], lo: int, hi: int, addr_m, dead, tramps):
    if (xs is None):
        return [all_m, addr_m, dead, tramps, sb]
    else:
        ins = head(xs)
        rest = tail(xs)
        op = head(ins)
        __xar_case_k = op
        if al_equal(__xar_case_k, 0):
            l = nth(1, ins)
            if al_truthy(xa_be_x64_peep_local_lbl_p(l)):
                next = (None if (rest is None) else head(rest))
                dst = (nth(1, next) if (pairp(next) and al_num_eq(head(next), 7)) else None)
                dead1 = (
                    cons(l, dead)
                    if (al_truthy(after_term) and
                        (not al_truthy((
                            al_bool(al_num_eq(al_vec_ref(sb, al_wrap((l - lo))), 1))
                            if (numberp(l) and (l >= lo) and (l <= hi))
                            else al_bool((l in all_m))
                        ))))
                    else dead
                )
                return xa_be_x64_ddb_index_bs(rest, after_term, all_m, sb, lo, hi, addr_m, dead1, (
                    map_put(tramps, l, dst)
                    if ((not (dst is None)) and al_truthy(xa_be_x64_peep_local_lbl_p(dst)) and (not al_equal(l, dst)))
                    else tramps
                ))
            else:
                return xa_be_x64_ddb_index_bs(rest, None, all_m, sb, lo, hi, addr_m, dead, tramps)
        elif al_equal(__xar_case_k, 5) or al_equal(__xar_case_k, 6) or al_equal(__xar_case_k, 7) or al_equal(__xar_case_k, 8) or al_equal(__xar_case_k, 15) or al_equal(__xar_case_k, 16) or al_equal(__xar_case_k, 17) or al_equal(__xar_case_k, 47):
            l = (
                nth(2, ins)
                if (al_num_eq(op, 5) or al_num_eq(op, 6) or al_num_eq(op, 15) or al_num_eq(op, 16))
                else nth(1, ins)
            )
            term_p = (al_bool(al_num_eq(op, 7)) or al_bool(al_num_eq(op, 8)))
            dead1 = (
                cons(sym("unlabeled-dead"), dead)
                if (al_truthy(after_term) and ((dead is None) or (not al_eq(head(dead), sym("unlabeled-dead")))))
                else dead
            )
            addr_m1 = (
                (
                    map_put(addr_m, l, True)
                    if (al_truthy(xa_be_x64_peep_local_lbl_p(l)) and (not (l in addr_m)))
                    else addr_m
                )
                if (al_num_eq(op, 15) or al_num_eq(op, 16) or al_num_eq(op, 17) or al_num_eq(op, 47))
                else addr_m
            )
            if (numberp(l) and (l >= lo) and (l <= hi)):
                return xa_be_x64_ddb_index_bs(rest, term_p, all_m, i64_vec_set(sb, al_wrap((l - lo)), 1), lo, hi, addr_m1, dead1, tramps)
            else:
                return xa_be_x64_ddb_index_bs(rest, term_p, (
                    map_put(all_m, l, True)
                    if (al_truthy(xa_be_x64_peep_local_lbl_p(l)) and (not (l in all_m)))
                    else all_m
                ), sb, lo, hi, addr_m1, dead1, tramps)
        elif al_equal(__xar_case_k, 21) or al_equal(__xar_case_k, 60) or al_equal(__xar_case_k, 75):
            return xa_be_x64_ddb_index_bs(rest, True, all_m, sb, lo, hi, addr_m, (
                cons(sym("unlabeled-dead"), dead)
                if (al_truthy(after_term) and ((dead is None) or (not al_eq(head(dead), sym("unlabeled-dead")))))
                else dead
            ), tramps)
        elif al_equal(__xar_case_k, 51) or al_equal(__xar_case_k, 191) or al_equal(__xar_case_k, 267):
            return xa_be_x64_ddb_index_bs(rest, after_term, all_m, sb, lo, hi, addr_m, dead, tramps)
        else:
            return xa_be_x64_ddb_index_bs(rest, None, all_m, sb, lo, hi, addr_m, (
                cons(sym("unlabeled-dead"), dead)
                if (al_truthy(after_term) and ((dead is None) or (not al_eq(head(dead), sym("unlabeled-dead")))))
                else dead
            ), tramps)

# Marks the fixnum labels of `ks` within `lo..hi` in `sb` (the jump-table seed labels of xa-be-x64-ddb-index-bs).
# local
# !unique: sb: !i64-vec, -> !i64-vec
def xa_be_x64_ddb_seed_bits(ks, sb: list[int], lo: int, hi: int) -> list[int]:
    if (ks is None):
        return sb
    elif al_truthy((lambda k: (numberp(k) and (al_bool((k >= lo)) and al_bool((k <= hi)))))(head(ks))):
        return xa_be_x64_ddb_seed_bits(tail(ks), i64_vec_set(sb, al_wrap((head(ks) - lo)), 1), lo, hi)
    else:
        return xa_be_x64_ddb_seed_bits(tail(ks), sb, lo, hi)

# Check none of `candidates` occur in the referenced set of xa-be-x64-ddb-index-bs (`sb` for `lo..hi`, else `refs`).
def xa_be_x64_ddb_unreferenced_bs_p(candidates, refs, sb, lo, hi):
    if (candidates is None):
        return None
    elif al_truthy((
        lambda c:
            al_bool((not al_truthy((
                al_bool(al_num_eq(al_vec_ref(sb, al_wrap((c - lo))), 1))
                if (numberp(c) and (c >= lo) and (c <= hi))
                else al_bool((c in refs))
            ))))
    )(head(candidates))):
        return True
    else:
        return xa_be_x64_ddb_unreferenced_bs_p(tail(candidates), refs, sb, lo, hi)

# True if any label in `lbls` is non-local or present in `root-m` (jump-table target or address-taken handler).
def xa_be_x64_ddb_root_lbls_p(lbls, root_m):
    if (lbls is None):
        return None
    elif al_truthy((
        lambda l:
            (al_bool((not al_truthy(xa_be_x64_peep_local_lbl_p(l)))) or al_bool((l in root_m)))
    )(nth(1, head(lbls)))):
        return True
    else:
        return xa_be_x64_ddb_root_lbls_p(tail(lbls), root_m)

# Seed BFS worklist and reachable `!map` with entry block 0 plus all non-local/data-ref/address-taken root blocks,
# then run `xa-be-x64-ddb-bfs` directly to keep `reach` uniquely owned (`!map`).
# !unique: reach: !map
def xa_be_x64_ddb_seed(blks, i, nb, root_m, l2b, work, reach: dict[Any, Any]):
    if (i >= nb):
        return xa_be_x64_ddb_bfs(blks, nb, l2b, work, reach)
    elif (al_num_eq(i, 0) or al_truthy(xa_be_x64_ddb_root_lbls_p(al_at(al_vec_ref(blks, i), 1), root_m))):
        return xa_be_x64_ddb_seed(blks, al_wrap((i + 1)), nb, root_m, l2b, cons(i, work), map_put(reach, i, True))
    else:
        return xa_be_x64_ddb_seed(blks, al_wrap((i + 1)), nb, root_m, l2b, work, reach)

# Iterative BFS over local CFG edges computing the exact `!map` of reachable block ids.
# !unique: reach: !map
def xa_be_x64_ddb_bfs(blks, nb, l2b, work, reach: dict[Any, Any]):
    if (work is None):
        return reach
    else:
        bid = head(work)
        b = al_vec_ref(blks, bid)
        return xa_be_x64_ddb_bfs_ins(al_at(b, 2), al_at(b, 3), al_wrap((bid + 1)), blks, nb, l2b, tail(work), reach)

# Walks one block's reversed instructions pushing unseen local branch/jump targets onto BFS `work` and `!map` `reach`.
# local
# !unique: reach: !map
def xa_be_x64_ddb_bfs_ins(rev_ins, ft_p, ft_id, blks, nb, l2b, work, reach: dict[Any, Any]):
    if (rev_ins is None):
        if (al_truthy(ft_p) and (ft_id < nb) and (not (ft_id in reach))):
            return xa_be_x64_ddb_bfs(blks, nb, l2b, cons(ft_id, work), map_put(reach, ft_id, True))
        else:
            return xa_be_x64_ddb_bfs(blks, nb, l2b, work, reach)
    else:
        ins = head(rev_ins)
        op = head(ins)
        tgt = (nth(2, ins) if (al_num_eq(op, 5) or al_num_eq(op, 6)) else (nth(1, ins) if (al_num_eq(op, 7) or al_num_eq(op, 8)) else None))
        tbid = (None if (tgt is None) else l2b.get(tgt))
        if ((not (tbid is None)) and (not (tbid in reach))):
            return xa_be_x64_ddb_bfs_ins(tail(rev_ins), ft_p, ft_id, blks, nb, l2b, cons(tbid, work), map_put(reach, tbid, True))
        else:
            return xa_be_x64_ddb_bfs_ins(tail(rev_ins), ft_p, ft_id, blks, nb, l2b, work, reach)

# Emit reachable blocks back into a flat x86-64 IR list, keeping any bare `(51)` alignment directive
# that `lv-split` separated immediately before a reachable block header.
def xa_be_x64_ddb_emit(blks, i, nb, reach, acc):
    if (i >= nb):
        return reverse(acc)
    elif (i in reach):
        b = al_vec_ref(blks, i)
        __th_1 = acc
        __th_2 = xa_rev_prepend(al_at(b, 1), __th_1)
        __th_3 = xa_rev_prepend(reverse(al_at(b, 2)), __th_2)
        return xa_be_x64_ddb_emit(blks, al_wrap((i + 1)), nb, reach, __th_3)
    elif ((al_wrap((i + 1)) < nb) and
        (al_wrap((i + 1)) in reach) and
        al_truthy((
            lambda b:
                (
                    al_bool((al_at(b, 1) is None)) and
                    (
                        al_equal(al_at(b, 2), [[51]]) or
                        (al_equal(al_at(b, 2), [[191]]) or al_equal(al_at(b, 2), [[267]]))
                    )
                )
        )(al_vec_ref(blks, i)))):
        return xa_be_x64_ddb_emit(blks, al_wrap((i + 1)), nb, reach, cons(head(al_at(al_vec_ref(blks, i), 2)), acc))
    else:
        return xa_be_x64_ddb_emit(blks, al_wrap((i + 1)), nb, reach, acc)

# Exclude address-taken trampoline labels and caller-supplied roots from threading.
# local
def xa_be_x64_ddb_prune_tramps(labels, root_m, tramps):
    if (labels is None):
        return tramps
    else:
        l = head(labels)
        return xa_be_x64_ddb_prune_tramps(tail(labels), root_m, (map_del(tramps, l) if (l in root_m) else tramps))

# Resolve local trampoline chain `L -> tramp-m[L] -> ...` with bounded fuel (safe on cycles).
def xa_be_x64_ddb_resolve(lbl, tramp_m, fuel):
    if ((fuel <= 0) or (not (lbl in tramp_m))):
        return lbl
    else:
        nxt = tramp_m.get(lbl)
        if al_equal(nxt, lbl):
            return lbl
        else:
            return xa_be_x64_ddb_resolve(nxt, tramp_m, al_wrap((fuel - 1)))

# Rewrite `(5/6 cc L)` and `(7/8 L)` through `tramp-m`, returning `(cons rewritten-ir changed-p)`.
def xa_be_x64_ddb_apply_tramps(xs, tramp_m, chg, acc):
    if (xs is None):
        return cons(reverse(acc), chg)
    else:
        ins = head(xs)
        op = head(ins)
        if ((al_num_eq(op, 5) or al_num_eq(op, 6)) and (nth(2, ins) in tramp_m)):
            nt = xa_be_x64_ddb_resolve(nth(2, ins), tramp_m, 8)
            if al_equal(nt, nth(2, ins)):
                return xa_be_x64_ddb_apply_tramps(tail(xs), tramp_m, chg, cons(ins, acc))
            else:
                return xa_be_x64_ddb_apply_tramps(tail(xs), tramp_m, True, cons([op, nth(1, ins), nt], acc))
        elif ((al_num_eq(op, 7) or al_num_eq(op, 8)) and (nth(1, ins) in tramp_m)):
            nt = xa_be_x64_ddb_resolve(nth(1, ins), tramp_m, 8)
            if al_equal(nt, nth(1, ins)):
                return xa_be_x64_ddb_apply_tramps(tail(xs), tramp_m, chg, cons(ins, acc))
            else:
                return xa_be_x64_ddb_apply_tramps(tail(xs), tramp_m, True, cons([op, nt], acc))
        else:
            return xa_be_x64_ddb_apply_tramps(tail(xs), tramp_m, chg, cons(ins, acc))

# Thread empty local trampolines and remove unreachable local basic blocks (such as 0-indegree trampolines or dead
# exits left after branch folding, jump threading, shrink-wrapping, or external-tailcall rewrites) so ACR CFG
# verification sees no orphan roots and `xa-peephole-o2` leaves no dead trampoline blocks behind.
def xa_be_x64_drop_dead_blks(ir, ref0):
    if (ir is None):
        return ir
    else:
        r0 = ({} if (ref0 is None) else ref0)
        rg = xa_be_x64_peep_def_lbl_span(ir, 0, 0, None)
        bs_p = (al_bool((not (rg is None))) and al_bool((al_wrap((tail(rg) - head(rg))) <= 65535)))
        lo = (head(rg) if al_truthy(bs_p) else 0)
        hi = (tail(rg) if al_truthy(bs_p) else -1)
        idx = (
            xa_be_x64_ddb_index_bs(ir, None, r0, xa_be_x64_ddb_seed_bits((None if al_num_eq(al_len(r0), 0) else map_keys(r0)), ([0] * (al_wrap((al_wrap((hi - lo)) + 1)))), lo, hi), lo, hi, r0, None, {})
            if al_truthy(bs_p)
            else xa_be_x64_ddb_index(ir, None, r0, r0, None, {})
        )
        tm0 = nth(3, idx)
        tm = (
            tm0
            if al_num_eq(al_len(tm0), 0)
            else xa_be_x64_ddb_prune_tramps(map_keys(tm0), nth(1, idx), tm0)
        )
        tr = (cons(ir, None) if al_num_eq(al_len(tm), 0) else xa_be_x64_ddb_apply_tramps(ir, tm, None, None))
        ir1 = head(tr)
        if (not (al_truthy(tail(tr)) or
            al_truthy((
                xa_be_x64_ddb_unreferenced_bs_p(nth(2, idx), nth(0, idx), nth(4, idx), lo, hi)
                if al_truthy(bs_p)
                else xa_air_r2u_has_ext_p(nth(2, idx), nth(0, idx))
            )))):
            return ir1
        else:
            sp = xa_be_x64_lv_split(ir1, None, None, 0, None, None, None, None, None, {})
            blks_raw = nth(0, sp)
            l2b = nth(1, sp)
            if (blks_raw is None):
                return ir1
            else:
                blks = xa_air_list_to_vec(blks_raw)
                nb = al_len(blks)
                reach = xa_be_x64_ddb_seed(blks, 0, nb, nth(1, idx), l2b, None, {})
                if al_num_eq(al_len(reach), nb):
                    return ir1
                else:
                    return xa_be_x64_ddb_emit(blks, 0, nb, reach, None)

# Hoist single-predecessor cold edge stubs into their unique target blocks and collapse exposed fallthrough branches.
def xa_be_x64_post_lv_br_clean(ir, ref0, cold_first, counted_p):
    keep_lbl = (nth(1, cold_first) if (pairp(cold_first) and al_num_eq(head(cold_first), 0)) else None)
    bc1 = xa_be_x64_br_clean(ir)
    ir1 = head(bc1)
    cands = (xa_be_x64_stub_candidates(ir1, None, keep_lbl, None) if al_truthy(tail(bc1)) else None)
    ir2 = (
        ir1
        if (cands is None)
        else (
            lambda sc:
                (
                    lambda col:
                        (
                            ir1
                            if al_num_eq(al_len(nth(0, col)), 0)
                            else head(xa_be_x64_br_clean(xa_be_x64_stub_rewrite(ir1, nth(0, col), nth(1, col), nth(2, col), None)))
                        )
                )(xa_be_x64_stub_collect(cands, nth(0, sc), nth(1, sc), nth(2, sc), {}, {}, {}, {}))
        )(xa_be_x64_stub_scan(ir1, None, {}, {}, ref0))
    )
    return xa_be_x64_drop_dead_blks(ir2, (ref0 if (keep_lbl is None) else map_put(({} if (ref0 is None) else ref0), keep_lbl, True)))

# Mark an 8-byte aligned range `[off .. off + n - 8]` in `used-m` for dead stack-slot store analysis.
def xa_be_x64_dss_mark_span(off, n, used_m):
    if (n <= 0):
        return used_m
    else:
        return xa_be_x64_dss_mark_span(al_wrap((off + 8)), al_wrap((n - 8)), (used_m if (off in used_m) else map_put(used_m, off, True)))

# Mark the `[rbp - 8q]` save slot of one no-heap-regs header field `q` (`2..6`, `0` = none) in `used-m`.
# local
def xa_be_x64_dss_nhr_q(q, used_m):
    if ((q >= 2) and (q <= 6)):
        return map_put(used_m, al_wrap((0 - al_wrap((q << 3)))), True)
    else:
        return used_m

# Mark the `r12`/`r13` save slots a `push-i` no-heap-regs header `0x5A5A5A00 | (q12 << 4) | q13` declares: on an error
# trap rt_restore_heap_regs reloads `r12`/`r13` from them, so their saves stay live after the epilogue reload is folded.
# local
def xa_be_x64_dss_nhr_mark(h, used_m):
    if (numberp(h) and al_num_eq((h & -256), 1515870720)):
        return xa_be_x64_dss_nhr_q((h & 15), xa_be_x64_dss_nhr_q(((h >> 4) & 15), used_m))
    else:
        return used_m

# Scan IR for all read/address-taken `[rbp + off]` slots (including the no-heap-regs header save slots, see
# xa-be-x64-dss-nhr-mark); returns `'bail` if an unaligned negative-rbp access or an `lea` targeting the raw/tmp region
# `[safe-slot-min, gc-floor)` escapes.
def xa_be_x64_dss_scan_ex(xs, gc_floor, safe_slot_min, used_m):
    if (xs is None):
        return used_m
    else:
        ins = head(xs)
        op = head(ins)
        __xar_case_k = op
        if al_equal(__xar_case_k, 20):
            return xa_be_x64_dss_scan_ex(tail(xs), gc_floor, safe_slot_min, xa_be_x64_dss_nhr_mark(nth(1, ins), used_m))
        elif al_equal(__xar_case_k, 2) or al_equal(__xar_case_k, 38) or al_equal(__xar_case_k, 135) or al_equal(__xar_case_k, 143) or al_equal(__xar_case_k, 245) or al_equal(__xar_case_k, 261):
            if al_num_eq(nth(2, ins), 5):
                off = nth(3, ins)
                if (off < 0):
                    if (not al_num_eq((off & 7), 0)):
                        return sym("bail")
                    else:
                        return xa_be_x64_dss_scan_ex(tail(xs), gc_floor, safe_slot_min, (used_m if (off in used_m) else map_put(used_m, off, True)))
                else:
                    return xa_be_x64_dss_scan_ex(tail(xs), gc_floor, safe_slot_min, used_m)
            else:
                return xa_be_x64_dss_scan_ex(tail(xs), gc_floor, safe_slot_min, used_m)
        elif al_equal(__xar_case_k, 95) or al_equal(__xar_case_k, 114):
            if (al_num_eq(nth(2, ins), 5) and (nth(3, ins) < 0)):
                if (not al_num_eq((nth(3, ins) & 7), 0)):
                    return sym("bail")
                else:
                    return xa_be_x64_dss_scan_ex(tail(xs), gc_floor, safe_slot_min, map_put(used_m, nth(3, ins), True))
            else:
                return xa_be_x64_dss_scan_ex(tail(xs), gc_floor, safe_slot_min, used_m)
        elif al_equal(__xar_case_k, 81) or al_equal(__xar_case_k, 97) or al_equal(__xar_case_k, 111) or al_equal(__xar_case_k, 126) or al_equal(__xar_case_k, 134) or al_equal(__xar_case_k, 171):
            if (al_num_eq(nth(2, ins), 5) and (nth(3, ins) < 0)):
                if (not al_num_eq((nth(3, ins) & 7), 0)):
                    return sym("bail")
                else:
                    return xa_be_x64_dss_scan_ex(tail(xs), gc_floor, safe_slot_min, xa_be_x64_dss_mark_span(nth(3, ins), 16, used_m))
            else:
                return xa_be_x64_dss_scan_ex(tail(xs), gc_floor, safe_slot_min, used_m)
        elif al_equal(__xar_case_k, 106) or al_equal(__xar_case_k, 121) or al_equal(__xar_case_k, 127):
            if (al_num_eq(nth(2, ins), 5) and (nth(3, ins) < 0)):
                if (not al_num_eq((nth(3, ins) & 7), 0)):
                    return sym("bail")
                else:
                    return xa_be_x64_dss_scan_ex(tail(xs), gc_floor, safe_slot_min, xa_be_x64_dss_mark_span(nth(3, ins), 32, used_m))
            else:
                return xa_be_x64_dss_scan_ex(tail(xs), gc_floor, safe_slot_min, used_m)
        elif al_equal(__xar_case_k, 98) or al_equal(__xar_case_k, 151):
            if (al_num_eq(nth(1, ins), 5) and (nth(2, ins) < 0)):
                if (not al_num_eq((nth(2, ins) & 7), 0)):
                    return sym("bail")
                else:
                    return xa_be_x64_dss_scan_ex(tail(xs), gc_floor, safe_slot_min, xa_be_x64_dss_mark_span(nth(2, ins), 16, used_m))
            else:
                return xa_be_x64_dss_scan_ex(tail(xs), gc_floor, safe_slot_min, used_m)
        elif al_equal(__xar_case_k, 107) or al_equal(__xar_case_k, 122) or al_equal(__xar_case_k, 128):
            if (al_num_eq(nth(1, ins), 5) and (nth(2, ins) < 0)):
                if (not al_num_eq((nth(2, ins) & 7), 0)):
                    return sym("bail")
                else:
                    return xa_be_x64_dss_scan_ex(tail(xs), gc_floor, safe_slot_min, xa_be_x64_dss_mark_span(nth(2, ins), 32, used_m))
            else:
                return xa_be_x64_dss_scan_ex(tail(xs), gc_floor, safe_slot_min, used_m)
        elif al_equal(__xar_case_k, 39) or al_equal(__xar_case_k, 136) or al_equal(__xar_case_k, 144) or al_equal(__xar_case_k, 96) or al_equal(__xar_case_k, 115):
            if (al_num_eq(nth(1, ins), 5) and (nth(2, ins) < 0)):
                if (not al_num_eq((nth(2, ins) & 7), 0)):
                    return sym("bail")
                else:
                    return xa_be_x64_dss_scan_ex(tail(xs), gc_floor, safe_slot_min, map_put(used_m, nth(2, ins), True))
            else:
                return xa_be_x64_dss_scan_ex(tail(xs), gc_floor, safe_slot_min, used_m)
        elif al_equal(__xar_case_k, 14):
            if (al_num_eq(nth(2, ins), 5) and (nth(3, ins) < gc_floor) and (nth(3, ins) >= safe_slot_min)):
                return sym("bail")
            else:
                return xa_be_x64_dss_scan_ex(tail(xs), gc_floor, safe_slot_min, used_m)
        elif al_equal(__xar_case_k, 148):
            if (al_num_eq(nth(2, ins), 5) or al_num_eq(nth(3, ins), 5)):
                return sym("bail")
            else:
                return xa_be_x64_dss_scan_ex(tail(xs), gc_floor, safe_slot_min, used_m)
        elif al_equal(__xar_case_k, 40) or al_equal(__xar_case_k, 42) or al_equal(__xar_case_k, 44) or al_equal(__xar_case_k, 187) or al_equal(__xar_case_k, 196) or al_equal(__xar_case_k, 197) or al_equal(__xar_case_k, 120) or al_equal(__xar_case_k, 246) or al_equal(__xar_case_k, 247):
            if al_num_eq(nth(2, ins), 5):
                return sym("bail")
            else:
                return xa_be_x64_dss_scan_ex(tail(xs), gc_floor, safe_slot_min, used_m)
        elif al_equal(__xar_case_k, 41) or al_equal(__xar_case_k, 43) or al_equal(__xar_case_k, 45) or al_equal(__xar_case_k, 188) or al_equal(__xar_case_k, 190) or al_equal(__xar_case_k, 248) or al_equal(__xar_case_k, 72) or al_equal(__xar_case_k, 73) or al_equal(__xar_case_k, 74):
            if al_num_eq(nth(1, ins), 5):
                return sym("bail")
            else:
                return xa_be_x64_dss_scan_ex(tail(xs), gc_floor, safe_slot_min, used_m)
        elif al_equal(__xar_case_k, 210):
            if (al_num_eq(nth(2, ins), 5) or al_num_eq(nth(3, ins), 5)):
                return sym("bail")
            else:
                return xa_be_x64_dss_scan_ex(tail(xs), gc_floor, safe_slot_min, used_m)
        elif al_equal(__xar_case_k, 211):
            if (al_num_eq(nth(1, ins), 5) or al_num_eq(nth(2, ins), 5)):
                return sym("bail")
            else:
                return xa_be_x64_dss_scan_ex(tail(xs), gc_floor, safe_slot_min, used_m)
        else:
            return xa_be_x64_dss_scan_ex(tail(xs), gc_floor, safe_slot_min, used_m)

# Drop stores `(3 5 off r)` / `(142 5 off imm)` to raw/tmp slots strictly below `gc-floor` that are never read.
def xa_be_x64_dss_filter(xs, gc_floor, safe_slot_min, used_m, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        op = head(ins)
        if ((al_num_eq(op, 3) or al_num_eq(op, 142)) and
            al_num_eq(nth(1, ins), 5) and
            al_truthy((
                lambda off:
                    (
                        al_bool((off < gc_floor)) and
                        (al_bool((off >= safe_slot_min)) and al_bool((not (off in used_m))))
                    )
            )(nth(2, ins)))):
            return xa_be_x64_dss_filter(tail(xs), gc_floor, safe_slot_min, used_m, acc)
        else:
            return xa_be_x64_dss_filter(tail(xs), gc_floor, safe_slot_min, used_m, cons(ins, acc))

# Collect `nhr` `r12`/`r13` pinned save slots from op `20` (`push-i 0x5A5A5A..`) so intra-block DSE never drops them.
# local
def xa_be_x64_dss_pin_scan(xs, pin_m):
    if (xs is None):
        return pin_m
    else:
        ins = head(xs)
        return xa_be_x64_dss_pin_scan(tail(xs), (xa_be_x64_dss_nhr_mark(nth(1, ins), pin_m) if al_num_eq(head(ins), 20) else pin_m))

# Remove slots in `[off .. off + n - 8]` from `dead-m` (an intervening load of any slot in the span keeps earlier stores live).
# local
def xa_be_x64_dss_del_span(off, n, dead_m):
    if (n <= 0):
        return dead_m
    else:
        return xa_be_x64_dss_del_span(al_wrap((off + 8)), al_wrap((n - 8)), (map_del(dead_m, off) if (off in dead_m) else dead_m))

# Backward straight-line intra-block DSE over safe non-GC spill slots `[safe-slot-min, gc-floor)` (caller already
# verified via `xa-be-x64-dss-scan-ex` != `'bail` that no `rbp` address escapes or unaligned negative-rbp access exists).
# Resets `dead-m` at every control-flow/call/trap/div boundary and excludes `pin-m` (`nhr` trap-reload slots).
# local
def xa_be_x64_dss_intra_rev(rxs, gc_floor, safe_slot_min, pin_m, dead_m, acc, chg):
    if (rxs is None):
        return cons(acc, chg)
    else:
        ins = head(rxs)
        op = head(ins)
        rest = tail(rxs)
        __xar_case_k = op
        if al_equal(__xar_case_k, 3) or al_equal(__xar_case_k, 142):
            if al_num_eq(nth(1, ins), 5):
                off = nth(2, ins)
                if ((off < gc_floor) and (off >= safe_slot_min) and (not (off in pin_m))):
                    if (off in dead_m):
                        return xa_be_x64_dss_intra_rev(rest, gc_floor, safe_slot_min, pin_m, dead_m, acc, True)
                    else:
                        return xa_be_x64_dss_intra_rev(rest, gc_floor, safe_slot_min, pin_m, map_put(dead_m, off, True), cons(ins, acc), chg)
                else:
                    return xa_be_x64_dss_intra_rev(rest, gc_floor, safe_slot_min, pin_m, dead_m, cons(ins, acc), chg)
            else:
                return xa_be_x64_dss_intra_rev(rest, gc_floor, safe_slot_min, pin_m, dead_m, cons(ins, acc), chg)
        elif al_equal(__xar_case_k, 2) or al_equal(__xar_case_k, 38) or al_equal(__xar_case_k, 135) or al_equal(__xar_case_k, 143) or al_equal(__xar_case_k, 245) or al_equal(__xar_case_k, 261) or al_equal(__xar_case_k, 95) or al_equal(__xar_case_k, 114):
            d1 = (
                map_del(dead_m, nth(3, ins))
                if (al_num_eq(nth(2, ins), 5) and (nth(3, ins) in dead_m))
                else dead_m
            )
            return xa_be_x64_dss_intra_rev(rest, gc_floor, safe_slot_min, pin_m, d1, cons(ins, acc), chg)
        elif al_equal(__xar_case_k, 81) or al_equal(__xar_case_k, 97) or al_equal(__xar_case_k, 111) or al_equal(__xar_case_k, 126) or al_equal(__xar_case_k, 134) or al_equal(__xar_case_k, 171):
            d1 = (xa_be_x64_dss_del_span(nth(3, ins), 16, dead_m) if al_num_eq(nth(2, ins), 5) else dead_m)
            return xa_be_x64_dss_intra_rev(rest, gc_floor, safe_slot_min, pin_m, d1, cons(ins, acc), chg)
        elif al_equal(__xar_case_k, 106) or al_equal(__xar_case_k, 121) or al_equal(__xar_case_k, 127):
            d1 = (xa_be_x64_dss_del_span(nth(3, ins), 32, dead_m) if al_num_eq(nth(2, ins), 5) else dead_m)
            return xa_be_x64_dss_intra_rev(rest, gc_floor, safe_slot_min, pin_m, d1, cons(ins, acc), chg)
        elif al_equal(__xar_case_k, 98) or al_equal(__xar_case_k, 151):
            d1 = (xa_be_x64_dss_del_span(nth(2, ins), 16, dead_m) if al_num_eq(nth(1, ins), 5) else dead_m)
            return xa_be_x64_dss_intra_rev(rest, gc_floor, safe_slot_min, pin_m, d1, cons(ins, acc), chg)
        elif al_equal(__xar_case_k, 107) or al_equal(__xar_case_k, 122) or al_equal(__xar_case_k, 128):
            d1 = (xa_be_x64_dss_del_span(nth(2, ins), 32, dead_m) if al_num_eq(nth(1, ins), 5) else dead_m)
            return xa_be_x64_dss_intra_rev(rest, gc_floor, safe_slot_min, pin_m, d1, cons(ins, acc), chg)
        elif al_equal(__xar_case_k, 39) or al_equal(__xar_case_k, 136) or al_equal(__xar_case_k, 144) or al_equal(__xar_case_k, 96) or al_equal(__xar_case_k, 115):
            d1 = (
                map_del(dead_m, nth(2, ins))
                if (al_num_eq(nth(1, ins), 5) and (nth(2, ins) in dead_m))
                else dead_m
            )
            return xa_be_x64_dss_intra_rev(rest, gc_floor, safe_slot_min, pin_m, d1, cons(ins, acc), chg)
        elif al_equal(__xar_case_k, 0) or al_equal(__xar_case_k, 5) or al_equal(__xar_case_k, 6) or al_equal(__xar_case_k, 7) or al_equal(__xar_case_k, 8) or al_equal(__xar_case_k, 9) or al_equal(__xar_case_k, 15) or al_equal(__xar_case_k, 20) or al_equal(__xar_case_k, 21) or al_equal(__xar_case_k, 51) or al_equal(__xar_case_k, 53) or al_equal(__xar_case_k, 54) or al_equal(__xar_case_k, 55) or al_equal(__xar_case_k, 59) or al_equal(__xar_case_k, 60) or al_equal(__xar_case_k, 63) or al_equal(__xar_case_k, 64) or al_equal(__xar_case_k, 65) or al_equal(__xar_case_k, 66) or al_equal(__xar_case_k, 67) or al_equal(__xar_case_k, 68) or al_equal(__xar_case_k, 71) or al_equal(__xar_case_k, 72) or al_equal(__xar_case_k, 73) or al_equal(__xar_case_k, 74) or al_equal(__xar_case_k, 75) or al_equal(__xar_case_k, 186) or al_equal(__xar_case_k, 191) or al_equal(__xar_case_k, 267) or al_equal(__xar_case_k, 238) or al_equal(__xar_case_k, 243) or al_equal(__xar_case_k, 244):
            return xa_be_x64_dss_intra_rev(rest, gc_floor, safe_slot_min, pin_m, (dead_m if al_num_eq(al_len(dead_m), 0) else {}), cons(ins, acc), chg)
        else:
            return xa_be_x64_dss_intra_rev(rest, gc_floor, safe_slot_min, pin_m, dead_m, cons(ins, acc), chg)

# Assigns bit indices `0..k-1` (`k <= 58`, strictly within signed 61-bit fixnum) to all safe, non-pinned, read spill slots.
# local
def xa_be_x64_dss_slot_bits(ks, gc_floor, safe_slot_min, pin_m, idx, m):
    if (ks is None):
        return cons(idx, m)
    elif (idx >= 58):
        return cons(-1, m)
    else:
        off = head(ks)
        if ((off < gc_floor) and (off >= safe_slot_min) and (not (off in pin_m))):
            return xa_be_x64_dss_slot_bits(tail(ks), gc_floor, safe_slot_min, pin_m, al_wrap((idx + 1)), map_put(m, off, idx))
        else:
            return xa_be_x64_dss_slot_bits(tail(ks), gc_floor, safe_slot_min, pin_m, idx, m)

# Bitmask of tracked slots in `sm` overlapping `[off .. off + n - 8]`.
# local
def xa_be_x64_dss_span_mask(off, n, sm, acc: int) -> int:
    if (n <= 0):
        return acc
    else:
        b = sm.get(off)
        return xa_be_x64_dss_span_mask(al_wrap((off + 8)), al_wrap((n - 8)), sm, (acc if (b is None) else (acc | al_wrap((1 << (b & 63))))))

# Bitmask of tracked spill slots READ by instruction `ins` (0 for non-rbp/non-read ops, -1 for `op 60` indirect jmp).
# local
def xa_be_x64_dss_ins_read_mask(ins, sm) -> int:
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, 2) or al_equal(__xar_case_k, 38) or al_equal(__xar_case_k, 135) or al_equal(__xar_case_k, 143) or al_equal(__xar_case_k, 245) or al_equal(__xar_case_k, 261) or al_equal(__xar_case_k, 95) or al_equal(__xar_case_k, 114):
        if al_num_eq(nth(2, ins), 5):
            b = sm.get(nth(3, ins))
            if (b is None):
                return 0
            else:
                return al_wrap((1 << (b & 63)))
        else:
            return 0
    elif al_equal(__xar_case_k, 81) or al_equal(__xar_case_k, 97) or al_equal(__xar_case_k, 111) or al_equal(__xar_case_k, 126) or al_equal(__xar_case_k, 134) or al_equal(__xar_case_k, 171):
        if al_num_eq(nth(2, ins), 5):
            return xa_be_x64_dss_span_mask(nth(3, ins), 16, sm, 0)
        else:
            return 0
    elif al_equal(__xar_case_k, 106) or al_equal(__xar_case_k, 121) or al_equal(__xar_case_k, 127):
        if al_num_eq(nth(2, ins), 5):
            return xa_be_x64_dss_span_mask(nth(3, ins), 32, sm, 0)
        else:
            return 0
    elif al_equal(__xar_case_k, 98) or al_equal(__xar_case_k, 151):
        if al_num_eq(nth(1, ins), 5):
            return xa_be_x64_dss_span_mask(nth(2, ins), 16, sm, 0)
        else:
            return 0
    elif al_equal(__xar_case_k, 107) or al_equal(__xar_case_k, 122) or al_equal(__xar_case_k, 128):
        if al_num_eq(nth(1, ins), 5):
            return xa_be_x64_dss_span_mask(nth(2, ins), 32, sm, 0)
        else:
            return 0
    elif al_equal(__xar_case_k, 39) or al_equal(__xar_case_k, 136) or al_equal(__xar_case_k, 144) or al_equal(__xar_case_k, 96) or al_equal(__xar_case_k, 115):
        if al_num_eq(nth(1, ins), 5):
            b = sm.get(nth(2, ins))
            if (b is None):
                return 0
            else:
                return al_wrap((1 << (b & 63)))
        else:
            return 0
    elif al_equal(__xar_case_k, 60):
        return -1
    else:
        return 0

# Tracked spill-slot bit WRITTEN (killed) by `(3|142 5 off ...)`, or -1.
# local
def xa_be_x64_dss_ins_kill_bit(ins, sm) -> int:
    op = head(ins)
    if ((al_num_eq(op, 3) or al_num_eq(op, 142)) and al_num_eq(nth(1, ins), 5)):
        b = sm.get(nth(2, ins))
        if (b is None):
            return -1
        else:
            return b
    else:
        return -1

# Split flat MIR `xs` into basic blocks `(vec rev-insts succ-lbls fall-p)` and map `lbl -> bid`.
# local
def xa_be_x64_dss_split(xs, bid: int, cur_rev, lbl_m, blks):
    if (xs is None):
        blks1 = (blks if (cur_rev is None) else cons([cur_rev, None, None], blks))
        return cons(xa_air_list_to_vec(reverse(blks1)), lbl_m)
    else:
        ins = head(xs)
        op = head(ins)
        r1 = tail(xs)
        if al_num_eq(op, 0):
            blks1 = (blks if (cur_rev is None) else cons([cur_rev, None, True], blks))
            nbid = (bid if (cur_rev is None) else al_wrap((bid + 1)))
            return xa_be_x64_dss_split(r1, nbid, [ins], map_put(lbl_m, nth(1, ins), nbid), blks1)
        elif (al_num_eq(op, 5) or al_num_eq(op, 6)):
            return xa_be_x64_dss_split(r1, al_wrap((bid + 1)), None, lbl_m, cons([cons(ins, cur_rev), [nth(2, ins)], True], blks))
        elif (al_num_eq(op, 7) or al_num_eq(op, 8)):
            return xa_be_x64_dss_split(r1, al_wrap((bid + 1)), None, lbl_m, cons([cons(ins, cur_rev), [nth(1, ins)], None], blks))
        elif (al_num_eq(op, 21) or al_num_eq(op, 60)):
            return xa_be_x64_dss_split(r1, al_wrap((bid + 1)), None, lbl_m, cons([cons(ins, cur_rev), None, None], blks))
        else:
            return xa_be_x64_dss_split(r1, bid, cons(ins, cur_rev), lbl_m, blks)

# Summarize reversed block instructions into `(cons use-mask kill-mask)` (`all-m` on indirect jmp `op 60`).
# local
def xa_be_x64_dss_blk_uk(rins, sm, all_m: int, u: int, k: int):
    if (rins is None):
        return cons(u, k)
    else:
        ins = head(rins)
        rm = xa_be_x64_dss_ins_read_mask(ins, sm)
        kb = xa_be_x64_dss_ins_kill_bit(ins, sm)
        if (rm < 0):
            return xa_be_x64_dss_blk_uk(tail(rins), sm, all_m, all_m, 0)
        elif (kb >= 0):
            bm = al_wrap((1 << (kb & 63)))
            return xa_be_x64_dss_blk_uk(tail(rins), sm, all_m, (u & (all_m ^ bm)), (k | bm))
        elif (not al_num_eq(rm, 0)):
            return xa_be_x64_dss_blk_uk(tail(rins), sm, all_m, (u | rm), (k & (all_m ^ rm)))
        else:
            return xa_be_x64_dss_blk_uk(tail(rins), sm, all_m, u, k)

# Compute block summary vector `#(use kill succ-bids)` for every block `0..nb-1`.
# local
def xa_be_x64_dss_prep(blks: list[Any], b: int, nb: int, lbl_m, sm, all_m: int, acc):
    if (b >= nb):
        return xa_air_list_to_vec(reverse(acc))
    else:
        bk = al_vec_ref(blks, b)
        uk = xa_be_x64_dss_blk_uk(bk[0], sm, all_m, 0, 0)
        sb0 = ([al_wrap((b + 1))] if (al_truthy(bk[2]) and (al_wrap((b + 1)) < nb)) else None)
        sbs = xa_be_x64_dss_map_succs(bk[1], lbl_m, sb0)
        return xa_be_x64_dss_prep(blks, al_wrap((b + 1)), nb, lbl_m, sm, all_m, cons([head(uk), tail(uk), sbs], acc))

# local
def xa_be_x64_dss_map_succs(lbls, lbl_m, acc):
    if (lbls is None):
        return acc
    else:
        id = lbl_m.get(head(lbls))
        return xa_be_x64_dss_map_succs(tail(lbls), lbl_m, (acc if (id is None) else cons(id, acc)))

# Union live-in masks of successor block ids `sbs`.
# local
def xa_be_x64_dss_succ_live(sbs, lin, acc: int) -> int:
    if (sbs is None):
        return acc
    else:
        return xa_be_x64_dss_succ_live(tail(sbs), lin, (acc | al_vec_ref(lin, head(sbs))))

# One backward liveness sweep over `nb-1..0`; returns `(cons lin chg)`.
# local
def xa_be_x64_dss_fp_sweep(sum_2: list[Any], b: int, all_m: int, lin, chg):
    if (b < 0):
        return cons(lin, chg)
    else:
        sb = al_vec_ref(sum_2, b)
        lo = xa_be_x64_dss_succ_live(sb[2], lin, 0)
        nv = (sb[0] | (lo & (all_m ^ sb[1])))
        ov = al_vec_ref(lin, b)
        if al_num_eq(nv, ov):
            return xa_be_x64_dss_fp_sweep(sum_2, al_wrap((b - 1)), all_m, lin, chg)
        else:
            return xa_be_x64_dss_fp_sweep(sum_2, al_wrap((b - 1)), all_m, i64_vec_set(lin, b, nv), True)

# Fail closed (`nil`) if backward liveness has not converged within `rounds` iterations.
# local
def xa_be_x64_dss_fp(sum_2: list[Any], nb: int, all_m: int, rounds: int, lin):
    if (rounds <= 0):
        return None
    else:
        r = xa_be_x64_dss_fp_sweep(sum_2, al_wrap((nb - 1)), all_m, lin, None)
        if al_truthy(tail(r)):
            return xa_be_x64_dss_fp(sum_2, nb, all_m, al_wrap((rounds - 1)), head(r))
        else:
            return head(r)

# Filter one block backward using exact `live` bitmask; returns `(cons fwd-insts chg)`.
# local
def xa_be_x64_dss_filt_blk(rins, sm, all_m: int, live: int, acc, chg):
    if (rins is None):
        return cons(acc, chg)
    else:
        ins = head(rins)
        rm = xa_be_x64_dss_ins_read_mask(ins, sm)
        kb = xa_be_x64_dss_ins_kill_bit(ins, sm)
        if (rm < 0):
            return xa_be_x64_dss_filt_blk(tail(rins), sm, all_m, all_m, cons(ins, acc), chg)
        elif (kb >= 0):
            bm = al_wrap((1 << (kb & 63)))
            if al_num_eq((live & bm), 0):
                return xa_be_x64_dss_filt_blk(tail(rins), sm, all_m, live, acc, True)
            else:
                return xa_be_x64_dss_filt_blk(tail(rins), sm, all_m, (live & (all_m ^ bm)), cons(ins, acc), chg)
        elif (not al_num_eq(rm, 0)):
            return xa_be_x64_dss_filt_blk(tail(rins), sm, all_m, (live | rm), cons(ins, acc), chg)
        else:
            return xa_be_x64_dss_filt_blk(tail(rins), sm, all_m, live, cons(ins, acc), chg)

# local
def xa_be_x64_dss_rebuild(blks: list[Any], sum_2: list[Any], b: int, sm, all_m: int, lin, acc, chg):
    if (b < 0):
        return cons(acc, chg)
    else:
        lo = xa_be_x64_dss_succ_live((al_vec_ref(sum_2, b))[2], lin, 0)
        r = xa_be_x64_dss_filt_blk((al_vec_ref(blks, b))[0], sm, all_m, lo, acc, chg)
        return xa_be_x64_dss_rebuild(blks, sum_2, al_wrap((b - 1)), sm, all_m, lin, head(r), tail(r))

# True when any string operand of `args` is a local label defined in `lbl-m`.
# local
def xa_be_x64_dss_args_ref_lbl_p(args, lbl_m):
    if (args is None):
        return None
    elif (stringp(head(args)) and (head(args) in lbl_m)):
        return True
    else:
        return xa_be_x64_dss_args_ref_lbl_p(tail(args), lbl_m)

# True when any non-label/non-branch instruction in `xs` references a local label in `lbl-m`
# (e.g. `h.catch.enter` taking a handler label via `op 15` or local continuations; indirect jump tables use `op 60`)
# or updates the catch stack (`op 71` `mov gs:[208], r`).
# local
def xa_be_x64_dss_has_addr_lbl_p(xs, lbl_m):
    if (xs is None):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        if (al_num_eq(op, 0) or
            al_num_eq(op, 5) or
            al_num_eq(op, 6) or
            al_num_eq(op, 7) or
            al_num_eq(op, 8)):
            return xa_be_x64_dss_has_addr_lbl_p(tail(xs), lbl_m)
        elif ((al_num_eq(op, 71) and al_num_eq(nth(1, ins), 208)) or
            ((al_num_eq(op, 15) or al_num_eq(op, 16)) and (nth(2, ins) in lbl_m)) or
            ((al_num_eq(op, 17) or al_num_eq(op, 47)) and
                ((nth(1, ins) in lbl_m) or (nth(2, ins) in lbl_m))) or
            al_truthy(xa_be_x64_dss_args_ref_lbl_p(tail(ins), lbl_m))):
            return True
        else:
            return xa_be_x64_dss_has_addr_lbl_p(tail(xs), lbl_m)

# Run cross-block backward spill-slot DSE when <= 58 tracked slots exist and no local label has its address taken
# (failing closed to intra-block DSE on catch handlers / jump tables / non-convergent CFGs).
# local
def xa_be_x64_dss_cfg(ir, gc_floor, safe_slot_min, used_m, pin_m):
    sb = xa_be_x64_dss_slot_bits(map_keys(used_m), gc_floor, safe_slot_min, pin_m, 0, {})
    k = head(sb)
    sm = tail(sb)
    if (k <= 0):
        r = xa_be_x64_dss_intra_rev(reverse(ir), gc_floor, safe_slot_min, pin_m, {}, None, None)
        if al_truthy(tail(r)):
            return head(r)
        else:
            return ir
    else:
        all_m = al_wrap((al_wrap((1 << (k & 63))) - 1))
        sp = xa_be_x64_dss_split(ir, 0, None, {}, None)
        blks = head(sp)
        lbl_m = tail(sp)
        nb = al_len(blks)
        if al_truthy(xa_be_x64_dss_has_addr_lbl_p(ir, lbl_m)):
            r = xa_be_x64_dss_intra_rev(reverse(ir), gc_floor, safe_slot_min, pin_m, {}, None, None)
            if al_truthy(tail(r)):
                return head(r)
            else:
                return ir
        else:
            sum_2 = xa_be_x64_dss_prep(blks, 0, nb, lbl_m, sm, all_m, None)
            lin = xa_be_x64_dss_fp(sum_2, nb, all_m, 32, ([0] * nb))
            if (lin is None):
                r = xa_be_x64_dss_intra_rev(reverse(ir), gc_floor, safe_slot_min, pin_m, {}, None, None)
                if al_truthy(tail(r)):
                    return head(r)
                else:
                    return ir
            else:
                res = xa_be_x64_dss_rebuild(blks, sum_2, al_wrap((nb - 1)), sm, all_m, lin, None, None)
                if al_truthy(tail(res)):
                    return head(res)
                else:
                    return ir

# Eliminate dead stores to non-GC raw/scratch stack slots (`off < gc-floor`, `off >= safe-slot-min`):
# globally unread slots + cross-block backward liveness DSE (fallback: intra-block when > 58 spill slots or catch/addr label).
def xa_be_x64_dead_slot_stores(ir, fr, safe_slot_min, has_fp_get_p):
    gc_floor = (
        al_wrap((-8 - al_wrap((8 * xa_be_x64_fr_n_tot(fr)))))
        if al_truthy(xa_be_x64_fr_counted_p(fr))
        else al_wrap((-8 - al_wrap((8 * xa_list_len(xa_be_x64_fr_saved_raw_offs(fr))))))
    )
    if (al_truthy(has_fp_get_p) or
        al_truthy(xa_be_x64_fr_frameless_p(fr)) or
        (safe_slot_min >= gc_floor) or
        (al_wrap((0 - xa_be_x64_fr_tot_bytes(fr))) >= gc_floor)):
        return ir
    else:
        used_m = xa_be_x64_dss_scan_ex(ir, gc_floor, safe_slot_min, {})
        if al_eq(used_m, sym("bail")):
            return ir
        else:
            ir1 = (
                xa_be_x64_dss_filter(ir, gc_floor, safe_slot_min, used_m, None)
                if al_truthy(xa_be_x64_dss_any_dead_p(ir, gc_floor, safe_slot_min, used_m))
                else ir
            )
            pin_m = xa_be_x64_dss_pin_scan(ir1, {})
            return xa_be_x64_dss_cfg(ir1, gc_floor, safe_slot_min, used_m, pin_m)

# True when some store of `xs` is one `xa-be-x64-dss-filter` drops (so a function without any keeps its list).
def xa_be_x64_dss_any_dead_p(xs, gc_floor, safe_slot_min, used_m):
    if (xs is None):
        return None
    elif al_truthy((
        lambda ins:
            (
                lambda op:
                    (
                        (
                            (
                                lambda off:
                                    (
                                        al_bool((off < gc_floor)) and
                                        (al_bool((off >= safe_slot_min)) and al_bool((not (off in used_m))))
                                    )
                            )(nth(2, ins))
                            if al_num_eq(nth(1, ins), 5)
                            else None
                        )
                        if (al_num_eq(op, 3) or al_num_eq(op, 142))
                        else None
                    )
            )(head(ins))
    )(head(xs))):
        return True
    else:
        return xa_be_x64_dss_any_dead_p(tail(xs), gc_floor, safe_slot_min, used_m)

# Drop every key `off` of `sm` whose 8-byte slot `[off, off+8)` overlaps `[d, d+w)`.
# local
def xa_be_x64_nts_kill_ov(ks, d, w, sm):
    if (ks is None):
        return sm
    else:
        off = head(ks)
        return xa_be_x64_nts_kill_ov(tail(ks), d, w, (map_del(sm, off) if ((d < al_wrap((off + 8))) and (off < al_wrap((d + w)))) else sm))

# Prove which dedicated scratch slots in `safe-m` are never upward-exposed in any block, never aliased by an `rbp`
# escape `< gc-floor`, and never touched by narrow/FP/vector `rbp` ops. Returns the surviving slot map.
# local
def xa_be_x64_nts_scan(xs, gc_floor, safe_m, wr_m):
    if ((xs is None) or al_num_eq(al_len(safe_m), 0)):
        return safe_m
    else:
        ins = head(xs)
        op = head(ins)
        r1 = tail(xs)
        __xar_case_k = op
        if al_equal(__xar_case_k, 0) or al_equal(__xar_case_k, 7) or al_equal(__xar_case_k, 8) or al_equal(__xar_case_k, 21) or al_equal(__xar_case_k, 60) or al_equal(__xar_case_k, 75):
            return xa_be_x64_nts_scan(r1, gc_floor, safe_m, {})
        elif al_equal(__xar_case_k, 1):
            if ((al_num_eq(nth(2, ins), 5) and (not al_num_eq(nth(1, ins), 4))) or
                (al_num_eq(nth(2, ins), 4) and (not al_num_eq(nth(1, ins), 5)))):
                return {}
            else:
                return xa_be_x64_nts_scan(r1, gc_floor, safe_m, wr_m)
        elif al_equal(__xar_case_k, 3) or al_equal(__xar_case_k, 142):
            if al_num_eq(nth(1, ins), 5):
                d = nth(2, ins)
                if (al_num_eq((d & 7), 0) and (d in safe_m)):
                    return xa_be_x64_nts_scan(r1, gc_floor, safe_m, map_put(wr_m, d, True))
                else:
                    return xa_be_x64_nts_scan(r1, gc_floor, xa_be_x64_nts_kill_ov(map_keys(safe_m), d, 8, safe_m), wr_m)
            else:
                return xa_be_x64_nts_scan(r1, gc_floor, safe_m, wr_m)
        elif al_equal(__xar_case_k, 2):
            if al_num_eq(nth(2, ins), 5):
                d = nth(3, ins)
                if (not al_num_eq((d & 7), 0)):
                    return xa_be_x64_nts_scan(r1, gc_floor, xa_be_x64_nts_kill_ov(map_keys(safe_m), d, 8, safe_m), wr_m)
                elif ((d in safe_m) and (not (d in wr_m))):
                    return xa_be_x64_nts_scan(r1, gc_floor, map_del(safe_m, d), wr_m)
                else:
                    return xa_be_x64_nts_scan(r1, gc_floor, safe_m, wr_m)
            else:
                return xa_be_x64_nts_scan(r1, gc_floor, safe_m, wr_m)
        elif al_equal(__xar_case_k, 38) or al_equal(__xar_case_k, 95) or al_equal(__xar_case_k, 114) or al_equal(__xar_case_k, 135) or al_equal(__xar_case_k, 143) or al_equal(__xar_case_k, 245) or al_equal(__xar_case_k, 261):
            if al_num_eq(nth(2, ins), 5):
                return xa_be_x64_nts_scan(r1, gc_floor, xa_be_x64_nts_kill_ov(map_keys(safe_m), nth(3, ins), 8, safe_m), wr_m)
            else:
                return xa_be_x64_nts_scan(r1, gc_floor, safe_m, wr_m)
        elif al_equal(__xar_case_k, 39) or al_equal(__xar_case_k, 96) or al_equal(__xar_case_k, 115) or al_equal(__xar_case_k, 136) or al_equal(__xar_case_k, 144):
            if al_num_eq(nth(1, ins), 5):
                return xa_be_x64_nts_scan(r1, gc_floor, xa_be_x64_nts_kill_ov(map_keys(safe_m), nth(2, ins), 8, safe_m), wr_m)
            else:
                return xa_be_x64_nts_scan(r1, gc_floor, safe_m, wr_m)
        elif al_equal(__xar_case_k, 81) or al_equal(__xar_case_k, 97) or al_equal(__xar_case_k, 111) or al_equal(__xar_case_k, 126) or al_equal(__xar_case_k, 134) or al_equal(__xar_case_k, 171):
            if al_num_eq(nth(2, ins), 5):
                return xa_be_x64_nts_scan(r1, gc_floor, xa_be_x64_nts_kill_ov(map_keys(safe_m), nth(3, ins), 16, safe_m), wr_m)
            else:
                return xa_be_x64_nts_scan(r1, gc_floor, safe_m, wr_m)
        elif al_equal(__xar_case_k, 98) or al_equal(__xar_case_k, 151):
            if al_num_eq(nth(1, ins), 5):
                return xa_be_x64_nts_scan(r1, gc_floor, xa_be_x64_nts_kill_ov(map_keys(safe_m), nth(2, ins), 16, safe_m), wr_m)
            else:
                return xa_be_x64_nts_scan(r1, gc_floor, safe_m, wr_m)
        elif al_equal(__xar_case_k, 106) or al_equal(__xar_case_k, 121) or al_equal(__xar_case_k, 127):
            if al_num_eq(nth(2, ins), 5):
                return xa_be_x64_nts_scan(r1, gc_floor, xa_be_x64_nts_kill_ov(map_keys(safe_m), nth(3, ins), 32, safe_m), wr_m)
            else:
                return xa_be_x64_nts_scan(r1, gc_floor, safe_m, wr_m)
        elif al_equal(__xar_case_k, 107) or al_equal(__xar_case_k, 122) or al_equal(__xar_case_k, 128):
            if al_num_eq(nth(1, ins), 5):
                return xa_be_x64_nts_scan(r1, gc_floor, xa_be_x64_nts_kill_ov(map_keys(safe_m), nth(2, ins), 32, safe_m), wr_m)
            else:
                return xa_be_x64_nts_scan(r1, gc_floor, safe_m, wr_m)
        elif al_equal(__xar_case_k, 14):
            if (al_num_eq(nth(2, ins), 4) or
                (al_num_eq(nth(2, ins), 5) and ((not numberp(nth(3, ins))) or (nth(3, ins) < gc_floor)))):
                return {}
            else:
                return xa_be_x64_nts_scan(r1, gc_floor, safe_m, wr_m)
        elif al_equal(__xar_case_k, 148):
            if (al_num_eq(nth(2, ins), 5) or al_num_eq(nth(3, ins), 5) or al_num_eq(nth(2, ins), 4)):
                return {}
            else:
                return xa_be_x64_nts_scan(r1, gc_floor, safe_m, wr_m)
        elif al_equal(__xar_case_k, 40) or al_equal(__xar_case_k, 42) or al_equal(__xar_case_k, 44) or al_equal(__xar_case_k, 120) or al_equal(__xar_case_k, 187) or al_equal(__xar_case_k, 196) or al_equal(__xar_case_k, 197) or al_equal(__xar_case_k, 210) or al_equal(__xar_case_k, 246) or al_equal(__xar_case_k, 247):
            if (al_num_eq(nth(2, ins), 5) or al_num_eq(nth(3, ins), 5)):
                return {}
            else:
                return xa_be_x64_nts_scan(r1, gc_floor, safe_m, wr_m)
        elif al_equal(__xar_case_k, 41) or al_equal(__xar_case_k, 43) or al_equal(__xar_case_k, 45) or al_equal(__xar_case_k, 72) or al_equal(__xar_case_k, 73) or al_equal(__xar_case_k, 74) or al_equal(__xar_case_k, 188) or al_equal(__xar_case_k, 190) or al_equal(__xar_case_k, 211) or al_equal(__xar_case_k, 248):
            if (al_num_eq(nth(1, ins), 5) or al_num_eq(nth(2, ins), 5)):
                return {}
            else:
                return xa_be_x64_nts_scan(r1, gc_floor, safe_m, wr_m)
        else:
            return xa_be_x64_nts_scan(r1, gc_floor, safe_m, wr_m)

# True when `ins` is a straight-line op inside a no-op `(3 5 off r) ... (2 r 5 off)` bracket that neither writes `r`
# nor reads/writes `[rbp+off]` nor transfers control.
# local
def xa_be_x64_nts_mid_ok_p(ins, off, r):
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, 10) or al_equal(__xar_case_k, 13) or al_equal(__xar_case_k, 22) or al_equal(__xar_case_k, 28) or al_equal(__xar_case_k, 263) or al_equal(__xar_case_k, 50) or al_equal(__xar_case_k, 51) or al_equal(__xar_case_k, 79) or al_equal(__xar_case_k, 94) or al_equal(__xar_case_k, 95) or al_equal(__xar_case_k, 114) or al_equal(__xar_case_k, 152) or al_equal(__xar_case_k, 168) or al_equal(__xar_case_k, 191) or al_equal(__xar_case_k, 267):
        return True
    elif al_equal(__xar_case_k, 96) or al_equal(__xar_case_k, 115):
        return al_bool((not al_num_eq(nth(1, ins), 5)))
    elif al_equal(__xar_case_k, 1) or al_equal(__xar_case_k, 4) or al_equal(__xar_case_k, 11) or al_equal(__xar_case_k, 12) or al_equal(__xar_case_k, 14) or al_equal(__xar_case_k, 15) or al_equal(__xar_case_k, 16) or al_equal(__xar_case_k, 23) or al_equal(__xar_case_k, 24) or al_equal(__xar_case_k, 25) or al_equal(__xar_case_k, 26) or al_equal(__xar_case_k, 27) or al_equal(__xar_case_k, 31) or al_equal(__xar_case_k, 32) or al_equal(__xar_case_k, 33) or al_equal(__xar_case_k, 34) or al_equal(__xar_case_k, 35) or al_equal(__xar_case_k, 36) or al_equal(__xar_case_k, 37) or al_equal(__xar_case_k, 38) or al_equal(__xar_case_k, 40) or al_equal(__xar_case_k, 42) or al_equal(__xar_case_k, 44) or al_equal(__xar_case_k, 56) or al_equal(__xar_case_k, 61) or al_equal(__xar_case_k, 62) or al_equal(__xar_case_k, 69) or al_equal(__xar_case_k, 70) or al_equal(__xar_case_k, 77) or al_equal(__xar_case_k, 78) or al_equal(__xar_case_k, 120) or al_equal(__xar_case_k, 135) or al_equal(__xar_case_k, 137) or al_equal(__xar_case_k, 138) or al_equal(__xar_case_k, 139) or al_equal(__xar_case_k, 141) or al_equal(__xar_case_k, 143) or al_equal(__xar_case_k, 148) or al_equal(__xar_case_k, 163) or al_equal(__xar_case_k, 183) or al_equal(__xar_case_k, 187) or al_equal(__xar_case_k, 189) or al_equal(__xar_case_k, 207) or al_equal(__xar_case_k, 245) or al_equal(__xar_case_k, 246) or al_equal(__xar_case_k, 247) or al_equal(__xar_case_k, 261) or al_equal(__xar_case_k, 266):
        d = nth(1, ins)
        return (al_bool((not al_num_eq(d, r))) and al_bool((not al_num_eq(d, 5))))
    elif al_equal(__xar_case_k, 2):
        d = nth(1, ins)
        return (
            al_bool((not al_num_eq(d, r))) and
            (
                al_bool((not al_num_eq(d, 5))) and
                (al_bool((not al_num_eq(nth(2, ins), 5))) or al_bool((not al_num_eq(nth(3, ins), off))))
            )
        )
    elif al_equal(__xar_case_k, 76) or al_equal(__xar_case_k, 140) or al_equal(__xar_case_k, 145):
        d = nth(2, ins)
        return (al_bool((not al_num_eq(d, r))) and al_bool((not al_num_eq(d, 5))))
    else:
        return None

# True when `[rbp+off]` (already proven non-live-in to every block) has no read before overwrite/block-end in `xs`.
# local
def xa_be_x64_nts_after_dead_p(off, xs, fuel):
    if (xs is None):
        return True
    elif (fuel <= 0):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        if (al_num_eq(op, 0) or
            al_num_eq(op, 7) or
            al_num_eq(op, 8) or
            al_num_eq(op, 21) or
            al_num_eq(op, 60) or
            al_num_eq(op, 75)):
            return True
        elif ((al_num_eq(op, 3) or al_num_eq(op, 142)) and
            al_num_eq(nth(1, ins), 5) and
            al_num_eq(nth(2, ins), off)):
            return True
        elif (al_num_eq(op, 2) and al_num_eq(nth(2, ins), 5) and al_num_eq(nth(3, ins), off)):
            return None
        else:
            return xa_be_x64_nts_after_dead_p(off, tail(xs), al_wrap((fuel - 1)))

# Match `(3 5 off r); M[0..16]; (2 r 5 off)` where `M` never writes `r` and `off` is dead after the reload.
# local
def xa_be_x64_nts_match(xs, off, r, rem, rev_mid):
    if (xs is None):
        return None
    elif al_truthy((
        lambda ins:
            (
                al_bool(al_num_eq(head(ins), 2)) and
                (
                    al_bool(al_num_eq(nth(1, ins), r)) and
                    (al_bool(al_num_eq(nth(2, ins), 5)) and al_bool(al_num_eq(nth(3, ins), off)))
                )
            )
    )(head(xs))):
        if al_truthy(xa_be_x64_nts_after_dead_p(off, tail(xs), 64)):
            return cons(reverse(rev_mid), tail(xs))
        else:
            return None
    elif ((rem <= 0) or (not al_truthy(xa_be_x64_nts_mid_ok_p(head(xs), off, r)))):
        return None
    else:
        return xa_be_x64_nts_match(tail(xs), off, r, al_wrap((rem - 1)), cons(head(xs), rev_mid))

# Bitmask of GPRs written by `ins` (used to detect whether `r` was already defined earlier in the function).
# local
def xa_be_x64_nts_def_bit(ins):
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, 1) or al_equal(__xar_case_k, 2) or al_equal(__xar_case_k, 4) or al_equal(__xar_case_k, 11) or al_equal(__xar_case_k, 12) or al_equal(__xar_case_k, 14) or al_equal(__xar_case_k, 15) or al_equal(__xar_case_k, 16) or al_equal(__xar_case_k, 19) or al_equal(__xar_case_k, 23) or al_equal(__xar_case_k, 24) or al_equal(__xar_case_k, 25) or al_equal(__xar_case_k, 26) or al_equal(__xar_case_k, 27) or al_equal(__xar_case_k, 29) or al_equal(__xar_case_k, 30) or al_equal(__xar_case_k, 31) or al_equal(__xar_case_k, 32) or al_equal(__xar_case_k, 33) or al_equal(__xar_case_k, 34) or al_equal(__xar_case_k, 35) or al_equal(__xar_case_k, 36) or al_equal(__xar_case_k, 37) or al_equal(__xar_case_k, 38) or al_equal(__xar_case_k, 40) or al_equal(__xar_case_k, 42) or al_equal(__xar_case_k, 44) or al_equal(__xar_case_k, 56) or al_equal(__xar_case_k, 57) or al_equal(__xar_case_k, 58) or al_equal(__xar_case_k, 61) or al_equal(__xar_case_k, 62) or al_equal(__xar_case_k, 67) or al_equal(__xar_case_k, 69) or al_equal(__xar_case_k, 70) or al_equal(__xar_case_k, 77) or al_equal(__xar_case_k, 78) or al_equal(__xar_case_k, 80) or al_equal(__xar_case_k, 84) or al_equal(__xar_case_k, 93) or al_equal(__xar_case_k, 120) or al_equal(__xar_case_k, 132) or al_equal(__xar_case_k, 135) or al_equal(__xar_case_k, 137) or al_equal(__xar_case_k, 138) or al_equal(__xar_case_k, 139) or al_equal(__xar_case_k, 141) or al_equal(__xar_case_k, 143) or al_equal(__xar_case_k, 148) or al_equal(__xar_case_k, 163) or al_equal(__xar_case_k, 183) or al_equal(__xar_case_k, 187) or al_equal(__xar_case_k, 189) or al_equal(__xar_case_k, 207) or al_equal(__xar_case_k, 245) or al_equal(__xar_case_k, 246) or al_equal(__xar_case_k, 247) or al_equal(__xar_case_k, 261) or al_equal(__xar_case_k, 266) or al_equal(__xar_case_k, 271) or al_equal(__xar_case_k, 272):
        d = nth(1, ins)
        if (numberp(d) and (d >= 0) and (d <= 15)):
            return al_wrap((1 << (d & 63)))
        else:
            return 0
    elif al_equal(__xar_case_k, 76) or al_equal(__xar_case_k, 140) or al_equal(__xar_case_k, 145):
        d = nth(2, ins)
        if (numberp(d) and (d >= 0) and (d <= 15)):
            return al_wrap((1 << (d & 63)))
        else:
            return 0
    elif al_equal(__xar_case_k, 9) or al_equal(__xar_case_k, 59):
        return 1
    else:
        return 0

# Rewrite `xs`, dropping every matched no-op temp-save/restore bracket over `safe-m` for a register `r` not yet
# defined earlier in the function (preventing fake live-on-entry reads of uninitialized caller-saved GPRs).
# local
def xa_be_x64_nts_rw(xs, safe_m, def_m, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        if (al_num_eq(head(ins), 3) and
            al_num_eq(nth(1, ins), 5) and
            (nth(2, ins) in safe_m) and
            (not al_num_eq(nth(3, ins), 4)) and
            (not al_num_eq(nth(3, ins), 5)) and
            al_num_eq((def_m & al_wrap((1 << (nth(3, ins) & 63)))), 0)):
            hit = xa_be_x64_nts_match(tail(xs), nth(2, ins), nth(3, ins), 16, None)
            if (hit is None):
                return xa_be_x64_nts_rw(tail(xs), safe_m, def_m, cons(ins, acc))
            else:
                return xa_be_x64_nts_rw(tail(hit), safe_m, def_m, xa_rev_prepend(head(hit), acc))
        else:
            return xa_be_x64_nts_rw(tail(xs), safe_m, (def_m | xa_be_x64_nts_def_bit(ins)), cons(ins, acc))

# Record aligned scratch slot `off` in `m` when it lies strictly below `gc-floor` and at or above `safe-slot-min`.
# local
def xa_be_x64_nts_add_slot(m, off, gc_floor, safe_slot_min):
    if (numberp(off) and (off < gc_floor) and (off >= safe_slot_min) and al_num_eq((off & 7), 0)):
        return map_put(m, off, True)
    else:
        return m

# Eliminate post-liveness no-op scratch-slot save/restore brackets `(3 5 tmp r); M; (2 r 5 tmp)` whose body `M`
# never modifies `r` (e.g. after peephole forwarding + liveness DCE deleted all scratch writes to `r`), so dead
# uninitialized caller-saved GPRs are never falsely kept live-on-entry.
def xa_be_x64_drop_noop_tmpsave(ir, fr, safe_slot_min, has_fp_get_p):
    gc_floor = (
        al_wrap((-8 - al_wrap((8 * xa_be_x64_fr_n_tot(fr)))))
        if al_truthy(xa_be_x64_fr_counted_p(fr))
        else -8
    )
    if ((ir is None) or
        al_truthy(has_fp_get_p) or
        al_truthy(xa_be_x64_fr_frameless_p(fr)) or
        (safe_slot_min >= gc_floor) or
        (al_wrap((0 - xa_be_x64_fr_tot_bytes(fr))) >= gc_floor)):
        return ir
    else:
        m0 = xa_be_x64_nts_add_slot({}, xa_be_x64_fr_tmp0(fr), gc_floor, safe_slot_min)
        m1 = xa_be_x64_nts_add_slot(m0, xa_be_x64_fr_tmp1(fr), gc_floor, safe_slot_min)
        m2 = xa_be_x64_nts_add_slot(m1, xa_be_x64_fr_tmp2(fr), gc_floor, safe_slot_min)
        m3 = xa_be_x64_nts_add_slot(m2, xa_be_x64_fr_tmp3(fr), gc_floor, safe_slot_min)
        if al_num_eq(al_len(m3), 0):
            return ir
        else:
            safe_m = xa_be_x64_nts_scan(ir, gc_floor, m3, {})
            if al_num_eq(al_len(safe_m), 0):
                return ir
            else:
                return xa_be_x64_nts_rw(ir, safe_m, 0, None)

# Drop every lea fact `(d . (s . disp))` of alist `lm` that defines or reads register `r`.
def xa_be_x64_lcse_kill(lm, r, acc):
    if (lm is None):
        return acc
    elif (al_num_eq(head(head(lm)), r) or al_num_eq(head(tail(head(lm))), r)):
        return xa_be_x64_lcse_kill(tail(lm), r, acc)
    else:
        return xa_be_x64_lcse_kill(tail(lm), r, cons(head(lm), acc))

# One pre-scan for the post-forward passes: returns `(list has-align16 lea-cse-worth jmp-targets)`, where
# lea-cse-worth is true once `n` register-based `lea d, [s + disp]` (d != s, the only shape `xa-be-x64-lea-cse`
# drops) have been seen and jmp-targets maps every label an unconditional `(7 L)` targets.
def xa_be_x64_ll_prescan(xs, n, a16, jm):
    if (xs is None):
        return [a16, al_bool((n <= 0)), jm]
    else:
        ins = head(xs)
        op = head(ins)
        if al_num_eq(op, 7):
            return xa_be_x64_ll_prescan(tail(xs), n, a16, map_put(jm, nth(1, ins), True))
        elif (al_num_eq(op, 51) or al_num_eq(op, 191) or al_num_eq(op, 267)):
            return xa_be_x64_ll_prescan(tail(xs), n, True, jm)
        elif (al_num_eq(op, 14) and
            (not al_num_eq(nth(1, ins), nth(2, ins))) and
            (not al_num_eq(nth(2, ins), 4)) and
            (not al_num_eq(nth(2, ins), 5))):
            return xa_be_x64_ll_prescan(tail(xs), al_wrap((n - 1)), a16, jm)
        else:
            return xa_be_x64_ll_prescan(tail(xs), n, a16, jm)

# Forward redundant-`lea` elimination over the peepholed IR: `lea d, [s + disp]` is dropped when d already holds
# exactly s + disp (the same lea executed earlier on every path, with neither d nor s written since). Facts survive
# fallthrough-only labels and the fallthrough of a jcc, and are dropped at referenced labels, unconditional
# transfers, calls and any instruction whose GPR writes are not known exactly.
def xa_be_x64_lea_cse(xs, ref, lm, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        op = head(ins)
        r1 = tail(xs)
        if (al_num_eq(op, 1) or al_num_eq(op, 2) or al_num_eq(op, 4)):
            return xa_be_x64_lea_cse(r1, ref, (lm if (lm is None) else xa_be_x64_lcse_kill(lm, nth(1, ins), None)), cons(ins, acc))
        elif al_num_eq(op, 3):
            return xa_be_x64_lea_cse(r1, ref, lm, cons(ins, acc))
        elif al_num_eq(op, 0):
            return xa_be_x64_lea_cse(r1, ref, (
                None
                if ((nth(1, ins) in ref) or (not al_truthy(xa_be_x64_peep_local_lbl_p(nth(1, ins)))))
                else lm
            ), cons(ins, acc))
        elif al_truthy((lambda __xar_k: (True if al_equal(__xar_k, 5) or al_equal(__xar_k, 6) or al_equal(__xar_k, 10) or al_equal(__xar_k, 13) or al_equal(__xar_k, 22) or al_equal(__xar_k, 28) or al_equal(__xar_k, 263) or al_equal(__xar_k, 51) or al_equal(__xar_k, 191) or al_equal(__xar_k, 267) or al_equal(__xar_k, 91) else None))(op)):
            return xa_be_x64_lea_cse(r1, ref, lm, cons(ins, acc))
        elif al_num_eq(op, 14):
            d = nth(1, ins)
            b = nth(2, ins)
            disp = nth(3, ins)
            if ((not al_num_eq(d, b)) and
                (not al_num_eq(b, 4)) and
                (not al_num_eq(b, 5)) and
                al_truthy((
                    lambda h:
                        (pairp(h) and (al_bool(al_num_eq(head(h), b)) and al_equal(tail(h), disp)))
                )(xa_air_ra_alist_get_int(d, lm)))):
                return xa_be_x64_lea_cse(r1, ref, lm, acc)
            elif (al_num_eq(d, b) or al_num_eq(b, 4) or al_num_eq(b, 5) or al_num_eq(d, 4) or al_num_eq(d, 5)):
                return xa_be_x64_lea_cse(r1, ref, xa_be_x64_lcse_kill(lm, d, None), cons(ins, acc))
            else:
                return xa_be_x64_lea_cse(r1, ref, cons(cons(d, cons(b, disp)), xa_be_x64_lcse_kill(lm, d, None)), cons(ins, acc))
        elif al_truthy((lambda __xar_k: (True if al_equal(__xar_k, 39) or al_equal(__xar_k, 41) or al_equal(__xar_k, 43) or al_equal(__xar_k, 45) or al_equal(__xar_k, 188) or al_equal(__xar_k, 190) or al_equal(__xar_k, 248) or al_equal(__xar_k, 71) or al_equal(__xar_k, 96) or al_equal(__xar_k, 98) or al_equal(__xar_k, 107) or al_equal(__xar_k, 115) or al_equal(__xar_k, 122) or al_equal(__xar_k, 128) or al_equal(__xar_k, 136) or al_equal(__xar_k, 142) or al_equal(__xar_k, 144) or al_equal(__xar_k, 150) or al_equal(__xar_k, 151) else None))(op)):
            return xa_be_x64_lea_cse(r1, ref, lm, cons(ins, acc))
        elif (al_truthy(xa_be_x64_peep_single_gpr_def_p(op)) or al_num_eq(op, 163)):
            return xa_be_x64_lea_cse(r1, ref, (lm if (lm is None) else xa_be_x64_lcse_kill(lm, nth(1, ins), None)), cons(ins, acc))
        elif (al_num_eq(op, 76) or al_num_eq(op, 140) or al_num_eq(op, 145)):
            return xa_be_x64_lea_cse(r1, ref, (lm if (lm is None) else xa_be_x64_lcse_kill(lm, nth(2, ins), None)), cons(ins, acc))
        elif al_truthy((lambda __xar_k: (True if al_equal(__xar_k, 79) or al_equal(__xar_k, 81) or al_equal(__xar_k, 82) or al_equal(__xar_k, 83) or al_equal(__xar_k, 85) or al_equal(__xar_k, 86) or al_equal(__xar_k, 87) or al_equal(__xar_k, 88) or al_equal(__xar_k, 89) or al_equal(__xar_k, 90) or al_equal(__xar_k, 92) or al_equal(__xar_k, 94) or al_equal(__xar_k, 95) or al_equal(__xar_k, 97) or al_equal(__xar_k, 99) or al_equal(__xar_k, 100) or al_equal(__xar_k, 101) or al_equal(__xar_k, 102) or al_equal(__xar_k, 105) or al_equal(__xar_k, 106) or al_equal(__xar_k, 108) or al_equal(__xar_k, 109) or al_equal(__xar_k, 110) or al_equal(__xar_k, 111) or al_equal(__xar_k, 112) or al_equal(__xar_k, 113) or al_equal(__xar_k, 114) or al_equal(__xar_k, 116) or al_equal(__xar_k, 117) or al_equal(__xar_k, 118) or al_equal(__xar_k, 119) or al_equal(__xar_k, 121) or al_equal(__xar_k, 123) or al_equal(__xar_k, 124) or al_equal(__xar_k, 125) or al_equal(__xar_k, 126) or al_equal(__xar_k, 127) or al_equal(__xar_k, 129) or al_equal(__xar_k, 130) or al_equal(__xar_k, 131) or al_equal(__xar_k, 133) or al_equal(__xar_k, 134) or al_equal(__xar_k, 152) or al_equal(__xar_k, 153) or al_equal(__xar_k, 154) or al_equal(__xar_k, 155) or al_equal(__xar_k, 156) or al_equal(__xar_k, 157) or al_equal(__xar_k, 158) or al_equal(__xar_k, 159) or al_equal(__xar_k, 160) or al_equal(__xar_k, 161) or al_equal(__xar_k, 162) or al_equal(__xar_k, 164) or al_equal(__xar_k, 165) or al_equal(__xar_k, 166) or al_equal(__xar_k, 167) or al_equal(__xar_k, 168) or al_equal(__xar_k, 169) or al_equal(__xar_k, 170) or al_equal(__xar_k, 171) or al_equal(__xar_k, 172) or al_equal(__xar_k, 173) or al_equal(__xar_k, 174) or al_equal(__xar_k, 175) or al_equal(__xar_k, 176) or al_equal(__xar_k, 179) or al_equal(__xar_k, 180) or al_equal(__xar_k, 181) or al_equal(__xar_k, 184) or al_equal(__xar_k, 185) or al_equal(__xar_k, 192) or al_equal(__xar_k, 193) or al_equal(__xar_k, 194) or al_equal(__xar_k, 195) or al_equal(__xar_k, 196) or al_equal(__xar_k, 197) or al_equal(__xar_k, 198) or al_equal(__xar_k, 199) or al_equal(__xar_k, 200) or al_equal(__xar_k, 201) or al_equal(__xar_k, 202) or al_equal(__xar_k, 203) or al_equal(__xar_k, 204) or al_equal(__xar_k, 205) or al_equal(__xar_k, 206) or al_equal(__xar_k, 208) or al_equal(__xar_k, 209) or al_equal(__xar_k, 210) or al_equal(__xar_k, 211) or al_equal(__xar_k, 212) or al_equal(__xar_k, 213) or al_equal(__xar_k, 214) or al_equal(__xar_k, 215) or al_equal(__xar_k, 216) or al_equal(__xar_k, 217) or al_equal(__xar_k, 218) or al_equal(__xar_k, 219) or al_equal(__xar_k, 220) or al_equal(__xar_k, 221) or al_equal(__xar_k, 222) or al_equal(__xar_k, 223) or al_equal(__xar_k, 224) or al_equal(__xar_k, 225) or al_equal(__xar_k, 226) or al_equal(__xar_k, 262) or al_equal(__xar_k, 264) or al_equal(__xar_k, 265) or al_equal(__xar_k, 268) or al_equal(__xar_k, 269) or al_equal(__xar_k, 270) else None))(op)):
            return xa_be_x64_lea_cse(r1, ref, lm, cons(ins, acc))
        else:
            return xa_be_x64_lea_cse(r1, ref, None, cons(ins, acc))

# True for the condition codes `xa-be-x64-invert-cc` accepts (integer and overflow/sign flags; never parity).
def xa_be_x64_invertible_cc_p(cc):
    return (
        stringp(cc) and
        (
            al_equal(cc, "e") or
            (
                al_equal(cc, "ne") or
                (
                    al_equal(cc, "l") or
                    (
                        al_equal(cc, "ge") or
                        (
                            al_equal(cc, "le") or
                            (
                                al_equal(cc, "g") or
                                (
                                    al_equal(cc, "b") or
                                    (
                                        al_equal(cc, "ae") or
                                        (
                                            al_equal(cc, "be") or
                                            (
                                                al_equal(cc, "a") or
                                                (al_equal(cc, "o") or (al_equal(cc, "no") or (al_equal(cc, "s") or al_equal(cc, "ns"))))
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

# True for straight-line ops a moved or duplicated loop test or return block may contain: anything but a label,
# branch, call, return, pause, syscall, data or alignment directive.
def xa_be_x64_rot_plain_op_p(op):
    __xar_case_k = op
    if al_equal(__xar_case_k, 0) or al_equal(__xar_case_k, 5) or al_equal(__xar_case_k, 6) or al_equal(__xar_case_k, 7) or al_equal(__xar_case_k, 8) or al_equal(__xar_case_k, 9) or al_equal(__xar_case_k, 21) or al_equal(__xar_case_k, 46) or al_equal(__xar_case_k, 47) or al_equal(__xar_case_k, 48) or al_equal(__xar_case_k, 49) or al_equal(__xar_case_k, 50) or al_equal(__xar_case_k, 51) or al_equal(__xar_case_k, 191) or al_equal(__xar_case_k, 267) or al_equal(__xar_case_k, 53) or al_equal(__xar_case_k, 59) or al_equal(__xar_case_k, 60) or al_equal(__xar_case_k, 75) or al_equal(__xar_case_k, 186):
        return None
    else:
        return True

# Parse a loop-header test right after its label: 1..12 straight-line instructions, one `(5 cc E)` exit with an
# invertible integer cc to a local label, then the body's local label `(0 B1)`. Returns
# `(list rev-code cc E B1 rest)` (rest follows the `(0 B1)`), or nil.
def xa_be_x64_rot_hdr(xs, k, acc):
    if ((xs is None) or (k > 12)):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        if (al_num_eq(op, 5) and
            (k > 0) and
            al_truthy(xa_be_x64_invertible_cc_p(nth(1, ins))) and
            al_truthy(xa_be_x64_peep_local_lbl_p(nth(2, ins))) and
            pairp(tail(xs)) and
            al_num_eq(head(head(tail(xs))), 0) and
            al_truthy(xa_be_x64_peep_local_lbl_p(nth(1, head(tail(xs))))) and
            (not al_equal(nth(1, head(tail(xs))), nth(2, ins)))):
            return [acc, nth(1, ins), nth(2, ins), nth(1, head(tail(xs))), tail(tail(xs))]
        elif al_truthy(xa_be_x64_rot_plain_op_p(op)):
            return xa_be_x64_rot_hdr(tail(xs), al_wrap((k + 1)), cons(ins, acc))
        else:
            return None

# Scan the hot remainder `xs` (stopping at `cold-first`) for the LAST unconditional back edge `(7 h)`, counting
# calls before it. Returns `(list idx calls-before)` for that jump, or nil when there is none.
def xa_be_x64_rot_last_back(xs, h, cold_first, i, calls, best):
    if ((xs is None) or
        (pairp(cold_first) and
            al_eq(head(head(xs)), head(cold_first)) and
            al_equal(head(xs), cold_first))):
        return best
    else:
        ins = head(xs)
        op = head(ins)
        if (al_num_eq(op, 7) and al_equal(nth(1, ins), h)):
            return xa_be_x64_rot_last_back(tail(xs), h, cold_first, al_wrap((i + 1)), calls, [i, calls])
        elif (al_num_eq(op, 9) or al_num_eq(op, 59)):
            return xa_be_x64_rot_last_back(tail(xs), h, cold_first, al_wrap((i + 1)), al_wrap((calls + 1)), best)
        else:
            return xa_be_x64_rot_last_back(tail(xs), h, cold_first, al_wrap((i + 1)), calls, best)

# True when the last emitted instruction `(car acc)` can fall through into what follows it.
def xa_be_x64_rot_falls_p(acc):
    if (acc is None):
        return True
    else:
        op = head(head(acc))
        return al_bool((not (al_num_eq(op, 7) or al_num_eq(op, 8) or al_num_eq(op, 21) or al_num_eq(op, 60))))

# Turn the reversed loop body `rev` into forward order, replacing every other latch `(7 h)` by the inverted test copy
# `test; j!cc B1; jmp E` (`rtest` is the reversed test code), so no iteration pays a jump to the bottom test plus the
# jump back.
def xa_be_x64_rot_latches(rev, h, rtest, inv_cc, b1, e_lbl, acc):
    if (rev is None):
        return acc
    elif (al_num_eq(head(head(rev)), 7) and al_equal(nth(1, head(rev)), h)):
        return xa_be_x64_rot_latches(tail(rev), h, rtest, inv_cc, b1, e_lbl, xa_rev_prepend(rtest, cons([5, inv_cc, b1], cons([7, e_lbl], acc))))
    else:
        return xa_be_x64_rot_latches(tail(rev), h, rtest, inv_cc, b1, e_lbl, cons(head(rev), acc))

# Rotate aligned loops of the forward-peepholed IR (before liveness) so their exit test sits at the bottom:
#   [P] (51) H: test; jcc E; B1: body; jmp H          ->  [P] [jmp H] (51) B1: body; H: test; j!cc B1; jmp E
# Every CFG edge is kept (H's exit and fallthrough edges become the inverted jcc and the explicit jmp E; the old
# fallthrough into H becomes jmp H), so the back-edge jmp disappears from every iteration and the 16-byte padding
# now follows an unconditional jump instead of executing on loop entry. Other latches `jmp H` inside the body get
# their own copy of a test of at most 6 instructions (`test; j!cc B1; jmp E`). Loops whose body (up to the last back
# edge) contains a call are not rotated and lose their alignment padding, which only costs NOPs there. Only the hot
# region (before `cold-first`) is searched for back edges. Returns `(cons ir referenced-label-map)`.
def xa_be_x64_rotate_loops(xs, ref, cold_first, acc):
    if (xs is None):
        return cons(reverse(acc), ref)
    elif (al_num_eq(head(head(xs)), 51) and
        pairp(tail(xs)) and
        al_num_eq(head(head(tail(xs))), 0) and
        al_truthy(xa_be_x64_peep_local_lbl_p(nth(1, head(tail(xs)))))):
        h = nth(1, head(tail(xs)))
        hdr = xa_be_x64_rot_hdr(tail(tail(xs)), 0, None)
        scan_from = (tail(tail(xs)) if (hdr is None) else nth(4, hdr))
        lb = xa_be_x64_rot_last_back(scan_from, h, cold_first, 0, 0, None)
        if ((not (lb is None)) and (nth(1, lb) > 0)):
            return xa_be_x64_rotate_loops(tail(xs), ref, cold_first, acc)
        elif ((hdr is None) or (lb is None)):
            return xa_be_x64_rotate_loops(tail(xs), ref, cold_first, cons(head(xs), acc))
        else:
            cc = nth(1, hdr)
            e_lbl = nth(2, hdr)
            b1 = nth(3, hdr)
            sp = xa_air_l_cw_take(nth(4, hdr), nth(0, lb), None)
            tail_2 = tail(tail(sp))
            acc1 = (cons([7, h], acc) if al_truthy(xa_be_x64_rot_falls_p(acc)) else acc)
            acc2 = cons([0, b1], cons([51], acc1))
            inv = xa_be_x64_invert_cc(cc)
            body = (
                reverse(head(sp))
                if al_truthy(xa_be_x64_list_longer_p(nth(0, hdr), 6))
                else xa_be_x64_rot_latches(head(sp), h, nth(0, hdr), inv, b1, e_lbl, None)
            )
            moved = cons([0, h], xa_rev_prepend(nth(0, hdr), cons([5, inv, b1], cons([7, e_lbl], tail_2))))
            return xa_be_x64_rotate_loops(xa_append_fast(body, moved), map_put(ref, b1, True), cold_first, acc2)
    else:
        return xa_be_x64_rotate_loops(tail(xs), ref, cold_first, cons(head(xs), acc))

# True when list `xs` has more than `n` elements (stops after n + 1).
def xa_be_x64_list_longer_p(xs, n):
    if (xs is None):
        return None
    elif (n <= 0):
        return True
    else:
        return xa_be_x64_list_longer_p(tail(xs), al_wrap((n - 1)))

# True when inverted loop body starting at `xs` reaches back-edge `(7 h)` within `k` ops without calls or indirect jumps.
# local
def xa_be_x64_tight_b1_p(xs, h, k):
    if ((xs is None) or (k <= 0)):
        return None
    elif (al_num_eq(head(head(xs)), 7) and al_equal(nth(1, head(xs)), h)):
        return True
    elif al_truthy((
        lambda op:
            (al_bool(al_num_eq(op, 9)) or (al_bool(al_num_eq(op, 59)) or al_bool(al_num_eq(op, 60))))
    )(head(head(xs)))):
        return None
    else:
        return xa_be_x64_tight_b1_p(tail(xs), h, al_wrap((k - 1)))

# Replace each hot back-edge `jmp H` to a collected unaligned loop header by a copy of H's test that branches back
# into the body: `H-test; j!cc B1; jmp E` (loop inversion by duplication), aligning tight `B1` bodies to 16 bytes.
def xa_be_x64_dup_back_edges(xs, hdrs, seen, cold_first, in_cold, acc, ref):
    if (xs is None):
        return cons(reverse(acc), ref)
    else:
        ins = head(xs)
        op = head(ins)
        cold1 = (
            in_cold
            if al_truthy(in_cold)
            else (pairp(cold_first) and (al_eq(head(ins), head(cold_first)) and al_equal(ins, cold_first)))
        )
        if al_truthy(cold1):
            return cons(xa_rev_prepend(acc, xs), ref)
        elif (al_num_eq(op, 0) and (nth(1, ins) in hdrs)):
            lbl = nth(1, ins)
            b1 = nth(3, hdrs.get(lbl))
            pa = (head(head(acc)) if pairp(acc) else -1)
            ak = (sym("b1-64") if al_num_eq(pa, 267) else (sym("b1-32") if al_num_eq(pa, 191) else sym("b1")))
            s0 = map_put(seen, lbl, True)
            s1 = (s0 if ((sym("no-align") in s0) or al_eq(s0.get(b1), True)) else map_put(s0, b1, cons(ak, lbl)))
            return xa_be_x64_dup_back_edges(tail(xs), hdrs, s1, cold_first, cold1, cons(ins, (tail(acc) if (al_num_eq(pa, 191) or al_num_eq(pa, 267)) else acc)), ref)
        elif (al_num_eq(op, 0) and
            pairp(seen.get(nth(1, ins))) and
            al_truthy((
                lambda k:
                    (al_eq(k, sym("b1")) or (al_eq(k, sym("b1-32")) or al_eq(k, sym("b1-64"))))
            )(head(seen.get(nth(1, ins))))) and
            (not (pairp(acc) and
                (al_num_eq(head(head(acc)), 51) or
                    al_num_eq(head(head(acc)), 191) or
                    al_num_eq(head(head(acc)), 267)))) and
            al_truthy(xa_be_x64_tight_b1_p(tail(xs), tail(seen.get(nth(1, ins))), 64))):
            k = head(seen.get(nth(1, ins)))
            return xa_be_x64_dup_back_edges(tail(xs), hdrs, seen, cold_first, cold1, cons(
                ins,
                cons(([267] if al_eq(k, sym("b1-64")) else ([191] if al_eq(k, sym("b1-32")) else [51])), acc)
            ), ref)
        elif (al_num_eq(op, 7) and (not al_truthy(cold1)) and al_eq(seen.get(nth(1, ins)), True)):
            h = hdrs.get(nth(1, ins))
            b1 = nth(3, h)
            acc1 = cons([7, nth(2, h)], cons([5, xa_be_x64_invert_cc(nth(1, h)), b1], xa_append_fast(nth(0, h), acc)))
            return xa_be_x64_dup_back_edges(tail(xs), hdrs, seen, cold_first, cold1, acc1, map_put(ref, b1, True))
        else:
            return xa_be_x64_dup_back_edges(tail(xs), hdrs, seen, cold_first, cold1, cons(ins, acc), ref)

# One walk collecting both halves of the layout pass's label survey: `label -> (list rev-code cc E B1)` for unaligned
# loop-header candidates (a local label some `jmp` targets, per `jm`, whose block is a 1..6 instruction straight-line
# test, one invertible `jcc E`, then the body label B1) and `label -> code` for every local label whose block is a
# small return block (a local label followed by at most 4 straight-line instructions and `ret`, the `ret`
# included). Headers stop at `cold-first` (rotation never moves cold code); return
# blocks span the whole list and are collected for all local labels, not only the jmp-targeted ones, because header
# duplication grows the jump-target set with the header exits and must not pay a second traversal to see them.
# Back-edge duplication only rewrites `jmp H` edges, which `xa-be-x64-ret-body` already refuses, so no return block
# it collected here changes and none appears. Returns `(hdrs . rets)`.
# local
def xa_be_x64_hdr_ret_scan(xs, cold_first, prev_op: int, in_cold, jm, hdrs, rets):
    if (xs is None):
        return cons(hdrs, rets)
    else:
        ins = head(xs)
        cold1 = (
            in_cold
            if al_truthy(in_cold)
            else (pairp(cold_first) and (al_eq(head(ins), head(cold_first)) and al_equal(ins, cold_first)))
        )
        if (al_num_eq(head(ins), 0) and al_truthy(xa_be_x64_peep_local_lbl_p(nth(1, ins)))):
            lbl = nth(1, ins)
            tgt_p = al_bool((lbl in jm))
            hdr = (
                None
                if (al_truthy(cold1) or al_num_eq(prev_op, 51) or (not al_truthy(tgt_p)))
                else xa_be_x64_rot_hdr(tail(xs), 0, None)
            )
            body = xa_be_x64_ret_body(tail(xs), 0, None)
            return xa_be_x64_hdr_ret_scan(tail(xs), cold_first, 0, cold1, jm, (
                map_put(hdrs, lbl, [nth(0, hdr), nth(1, hdr), nth(2, hdr), nth(3, hdr)])
                if ((not (hdr is None)) and (not al_truthy(xa_be_x64_list_longer_p(nth(0, hdr), 6))))
                else hdrs
            ), (rets if (body is None) else map_put(rets, lbl, body)))
        else:
            return xa_be_x64_hdr_ret_scan(tail(xs), cold_first, head(ins), cold1, jm, hdrs, rets)

# Keep only the surveyed return blocks whose label some `jmp` targets (per `jm`): the set xa-be-x64-dup-ret-jumps
# may copy, so no edge is lost by duplicating a block that only ends a function path.
# local
def xa_be_x64_rets_for_tgts(ks, rets, jm, m):
    if (ks is None):
        return m
    else:
        k = head(ks)
        return xa_be_x64_rets_for_tgts(tail(ks), rets, jm, (map_put(m, k, rets.get(k)) if (k in jm) else m))

# Return the forward code of a return block body (up to and including `ret`, at most 4 plain instructions), or nil.
def xa_be_x64_ret_body(xs, k, acc):
    if ((xs is None) or (k > 4)):
        return None
    elif al_num_eq(head(head(xs)), 21):
        return reverse(cons(head(xs), acc))
    elif al_truthy(xa_be_x64_rot_plain_op_p(head(head(xs)))):
        return xa_be_x64_ret_body(tail(xs), al_wrap((k + 1)), cons(head(xs), acc))
    else:
        return None

# Replace hot `jmp L` to a small return block by a copy of that block (saving the jump on every such exit).
def xa_be_x64_dup_ret_jumps(xs, rets, cold_first, in_cold, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        cold1 = (
            in_cold
            if al_truthy(in_cold)
            else (pairp(cold_first) and (al_eq(head(ins), head(cold_first)) and al_equal(ins, cold_first)))
        )
        if al_truthy(cold1):
            return xa_rev_prepend(acc, xs)
        elif (al_num_eq(head(ins), 7) and (nth(1, ins) in rets)):
            return xa_be_x64_dup_ret_jumps(tail(xs), rets, cold_first, cold1, xa_rev_prepend(rets.get(nth(1, ins)), acc))
        else:
            return xa_be_x64_dup_ret_jumps(tail(xs), rets, cold_first, cold1, cons(ins, acc))

# Collect local jump/address references for liveness label stripping. Global labels are never stripped.
def xa_be_x64_collect_ref_lbls(xs, m):
    if (xs is None):
        return m
    else:
        ins = head(xs)
        op = head(ins)
        __xar_case_k = op
        if al_equal(__xar_case_k, 5) or al_equal(__xar_case_k, 6) or al_equal(__xar_case_k, 15) or al_equal(__xar_case_k, 16) or al_equal(__xar_case_k, 180):
            lbl = nth(2, ins)
            return xa_be_x64_collect_ref_lbls(tail(xs), (map_put(m, lbl, True) if al_truthy(xa_be_x64_peep_local_lbl_p(lbl)) else m))
        elif al_equal(__xar_case_k, 7) or al_equal(__xar_case_k, 8) or al_equal(__xar_case_k, 17) or al_equal(__xar_case_k, 47):
            lbl = head(tail(ins))
            return xa_be_x64_collect_ref_lbls(tail(xs), (map_put(m, lbl, True) if al_truthy(xa_be_x64_peep_local_lbl_p(lbl)) else m))
        else:
            return xa_be_x64_collect_ref_lbls(tail(xs), m)

# Collect the labels targeted by an unconditional `(7 L)` into map `m`.
def xa_be_x64_jmp_tgts(xs, m):
    if (xs is None):
        return m
    elif al_num_eq(head(head(xs)), 7):
        return xa_be_x64_jmp_tgts(tail(xs), map_put(m, nth(1, head(xs)), True))
    else:
        return xa_be_x64_jmp_tgts(tail(xs), m)

# Add the exit label E of every collected header (`label -> (list rev-code cc E B1)`) to map `m`.
def xa_be_x64_hdr_exits(ks, hdrs, m):
    if (ks is None):
        return m
    else:
        return xa_be_x64_hdr_exits(tail(ks), hdrs, map_put(m, nth(2, hdrs.get(head(ks))), True))

# Loop layout and exit cleanup between the forward passes and liveness: rotate aligned loops, invert small unaligned
# loops by duplicating their test at each back edge, then copy small return blocks over the jumps that reach them.
# `jm0` maps the `jmp` targets of `xs`. Returns `(cons ir referenced-label-map)`; the IR is the input list itself
# (`eq`) when nothing applied.
def xa_be_x64_loop_layout(xs, ref, cold_first, has51_p, jm0):
    rot = (xa_be_x64_rotate_loops(xs, ref, cold_first, None) if al_truthy(has51_p) else cons(xs, ref))
    jm = (xa_be_x64_jmp_tgts(head(rot), {}) if al_truthy(has51_p) else jm0)
    hr = (
        cons(jm, jm)
        if al_num_eq(al_len(jm), 0)
        else xa_be_x64_hdr_ret_scan(head(rot), cold_first, 0, None, jm, {}, {})
    )
    hdrs = head(hr)
    rets0 = tail(hr)
    no_hdr = al_bool(al_num_eq(al_len(hdrs), 0))
    dup = (
        rot
        if al_truthy(no_hdr)
        else xa_be_x64_dup_back_edges(head(rot), hdrs, (
            map_put({}, sym("no-align"), True)
            if ((not al_truthy(has51_p)) or
                (pairp(xs) and
                    al_num_eq(head(head(xs)), 0) and
                    stringp(nth(1, head(xs))) and
                    al_truthy(string_eq_at(nth(1, head(xs)), 0, "rt_"))))
            else {}
        ), cold_first, None, None, tail(rot))
    )
    jm2 = (jm if al_truthy(no_hdr) else xa_be_x64_hdr_exits(map_keys(hdrs), hdrs, jm))
    rets = (jm2 if al_num_eq(al_len(jm2), 0) else xa_be_x64_rets_for_tgts(map_keys(rets0), rets0, jm2, {}))
    if al_num_eq(al_len(rets), 0):
        return dup
    else:
        return cons(xa_be_x64_dup_ret_jumps(head(dup), rets, cold_first, None, None), tail(dup))

# Bitmask of callee-saved GPRs (`rbx=3, r12..r15`) written by `ins`, or `61448` (all five) for unlisted ops.
# Returning direct calls (op 9) preserve `saved-cs` in uncounted frames (`r12`/`r13` only enter `saved-cs` in NHR).
# local
def xa_be_x64_fcs_write_cs_mask(ins):
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, 0) or al_equal(__xar_case_k, 3) or al_equal(__xar_case_k, 5) or al_equal(__xar_case_k, 6) or al_equal(__xar_case_k, 7) or al_equal(__xar_case_k, 8) or al_equal(__xar_case_k, 9) or al_equal(__xar_case_k, 10) or al_equal(__xar_case_k, 13) or al_equal(__xar_case_k, 17) or al_equal(__xar_case_k, 18) or al_equal(__xar_case_k, 20) or al_equal(__xar_case_k, 21) or al_equal(__xar_case_k, 22) or al_equal(__xar_case_k, 28) or al_equal(__xar_case_k, 263) or al_equal(__xar_case_k, 39) or al_equal(__xar_case_k, 41) or al_equal(__xar_case_k, 43) or al_equal(__xar_case_k, 45) or al_equal(__xar_case_k, 50) or al_equal(__xar_case_k, 51) or al_equal(__xar_case_k, 52) or al_equal(__xar_case_k, 63) or al_equal(__xar_case_k, 64) or al_equal(__xar_case_k, 65) or al_equal(__xar_case_k, 66) or al_equal(__xar_case_k, 238) or al_equal(__xar_case_k, 71) or al_equal(__xar_case_k, 75) or al_equal(__xar_case_k, 79) or al_equal(__xar_case_k, 81) or al_equal(__xar_case_k, 82) or al_equal(__xar_case_k, 83) or al_equal(__xar_case_k, 85) or al_equal(__xar_case_k, 86) or al_equal(__xar_case_k, 87) or al_equal(__xar_case_k, 88) or al_equal(__xar_case_k, 89) or al_equal(__xar_case_k, 90) or al_equal(__xar_case_k, 91) or al_equal(__xar_case_k, 92) or al_equal(__xar_case_k, 94) or al_equal(__xar_case_k, 95) or al_equal(__xar_case_k, 96) or al_equal(__xar_case_k, 97) or al_equal(__xar_case_k, 98) or al_equal(__xar_case_k, 99) or al_equal(__xar_case_k, 100) or al_equal(__xar_case_k, 101) or al_equal(__xar_case_k, 102) or al_equal(__xar_case_k, 105) or al_equal(__xar_case_k, 106) or al_equal(__xar_case_k, 107) or al_equal(__xar_case_k, 108) or al_equal(__xar_case_k, 109) or al_equal(__xar_case_k, 110) or al_equal(__xar_case_k, 111) or al_equal(__xar_case_k, 112) or al_equal(__xar_case_k, 113) or al_equal(__xar_case_k, 114) or al_equal(__xar_case_k, 115) or al_equal(__xar_case_k, 116) or al_equal(__xar_case_k, 117) or al_equal(__xar_case_k, 118) or al_equal(__xar_case_k, 119) or al_equal(__xar_case_k, 121) or al_equal(__xar_case_k, 122) or al_equal(__xar_case_k, 123) or al_equal(__xar_case_k, 124) or al_equal(__xar_case_k, 125) or al_equal(__xar_case_k, 126) or al_equal(__xar_case_k, 127) or al_equal(__xar_case_k, 128) or al_equal(__xar_case_k, 129) or al_equal(__xar_case_k, 130) or al_equal(__xar_case_k, 131) or al_equal(__xar_case_k, 133) or al_equal(__xar_case_k, 134) or al_equal(__xar_case_k, 136) or al_equal(__xar_case_k, 142) or al_equal(__xar_case_k, 144) or al_equal(__xar_case_k, 150) or al_equal(__xar_case_k, 151) or al_equal(__xar_case_k, 152) or al_equal(__xar_case_k, 153) or al_equal(__xar_case_k, 154) or al_equal(__xar_case_k, 155) or al_equal(__xar_case_k, 156) or al_equal(__xar_case_k, 157) or al_equal(__xar_case_k, 158) or al_equal(__xar_case_k, 159) or al_equal(__xar_case_k, 160) or al_equal(__xar_case_k, 161) or al_equal(__xar_case_k, 162) or al_equal(__xar_case_k, 164) or al_equal(__xar_case_k, 165) or al_equal(__xar_case_k, 166) or al_equal(__xar_case_k, 167) or al_equal(__xar_case_k, 168) or al_equal(__xar_case_k, 169) or al_equal(__xar_case_k, 170) or al_equal(__xar_case_k, 171) or al_equal(__xar_case_k, 172) or al_equal(__xar_case_k, 173) or al_equal(__xar_case_k, 174) or al_equal(__xar_case_k, 175) or al_equal(__xar_case_k, 176) or al_equal(__xar_case_k, 178) or al_equal(__xar_case_k, 179) or al_equal(__xar_case_k, 180) or al_equal(__xar_case_k, 181) or al_equal(__xar_case_k, 184) or al_equal(__xar_case_k, 185) or al_equal(__xar_case_k, 186) or al_equal(__xar_case_k, 188) or al_equal(__xar_case_k, 190) or al_equal(__xar_case_k, 191) or al_equal(__xar_case_k, 267) or al_equal(__xar_case_k, 192) or al_equal(__xar_case_k, 248) or al_equal(__xar_case_k, 193) or al_equal(__xar_case_k, 194) or al_equal(__xar_case_k, 195) or al_equal(__xar_case_k, 196) or al_equal(__xar_case_k, 197) or al_equal(__xar_case_k, 198) or al_equal(__xar_case_k, 199) or al_equal(__xar_case_k, 200) or al_equal(__xar_case_k, 201) or al_equal(__xar_case_k, 202) or al_equal(__xar_case_k, 203) or al_equal(__xar_case_k, 204) or al_equal(__xar_case_k, 205) or al_equal(__xar_case_k, 206) or al_equal(__xar_case_k, 208) or al_equal(__xar_case_k, 209) or al_equal(__xar_case_k, 210) or al_equal(__xar_case_k, 211) or al_equal(__xar_case_k, 212) or al_equal(__xar_case_k, 213) or al_equal(__xar_case_k, 214) or al_equal(__xar_case_k, 215) or al_equal(__xar_case_k, 216) or al_equal(__xar_case_k, 217) or al_equal(__xar_case_k, 218) or al_equal(__xar_case_k, 219) or al_equal(__xar_case_k, 220) or al_equal(__xar_case_k, 221) or al_equal(__xar_case_k, 222) or al_equal(__xar_case_k, 223) or al_equal(__xar_case_k, 224) or al_equal(__xar_case_k, 225) or al_equal(__xar_case_k, 226) or al_equal(__xar_case_k, 262) or al_equal(__xar_case_k, 264) or al_equal(__xar_case_k, 265) or al_equal(__xar_case_k, 268) or al_equal(__xar_case_k, 269) or al_equal(__xar_case_k, 270):
        return 0
    elif al_equal(__xar_case_k, 1) or al_equal(__xar_case_k, 2) or al_equal(__xar_case_k, 4) or al_equal(__xar_case_k, 11) or al_equal(__xar_case_k, 12) or al_equal(__xar_case_k, 14) or al_equal(__xar_case_k, 15) or al_equal(__xar_case_k, 16) or al_equal(__xar_case_k, 19) or al_equal(__xar_case_k, 23) or al_equal(__xar_case_k, 24) or al_equal(__xar_case_k, 25) or al_equal(__xar_case_k, 26) or al_equal(__xar_case_k, 27) or al_equal(__xar_case_k, 29) or al_equal(__xar_case_k, 30) or al_equal(__xar_case_k, 31) or al_equal(__xar_case_k, 32) or al_equal(__xar_case_k, 33) or al_equal(__xar_case_k, 34) or al_equal(__xar_case_k, 35) or al_equal(__xar_case_k, 36) or al_equal(__xar_case_k, 37) or al_equal(__xar_case_k, 38) or al_equal(__xar_case_k, 40) or al_equal(__xar_case_k, 42) or al_equal(__xar_case_k, 44) or al_equal(__xar_case_k, 56) or al_equal(__xar_case_k, 57) or al_equal(__xar_case_k, 58) or al_equal(__xar_case_k, 61) or al_equal(__xar_case_k, 62) or al_equal(__xar_case_k, 67) or al_equal(__xar_case_k, 69) or al_equal(__xar_case_k, 70) or al_equal(__xar_case_k, 77) or al_equal(__xar_case_k, 78) or al_equal(__xar_case_k, 80) or al_equal(__xar_case_k, 84) or al_equal(__xar_case_k, 93) or al_equal(__xar_case_k, 120) or al_equal(__xar_case_k, 132) or al_equal(__xar_case_k, 135) or al_equal(__xar_case_k, 137) or al_equal(__xar_case_k, 138) or al_equal(__xar_case_k, 207) or al_equal(__xar_case_k, 139) or al_equal(__xar_case_k, 141) or al_equal(__xar_case_k, 143) or al_equal(__xar_case_k, 148) or al_equal(__xar_case_k, 163) or al_equal(__xar_case_k, 177) or al_equal(__xar_case_k, 183) or al_equal(__xar_case_k, 187) or al_equal(__xar_case_k, 189) or al_equal(__xar_case_k, 245) or al_equal(__xar_case_k, 246) or al_equal(__xar_case_k, 247) or al_equal(__xar_case_k, 261) or al_equal(__xar_case_k, 266) or al_equal(__xar_case_k, 271) or al_equal(__xar_case_k, 272):
        r = nth(1, ins)
        if (al_num_eq(r, 3) or
            al_num_eq(r, 12) or
            al_num_eq(r, 13) or
            al_num_eq(r, 14) or
            al_num_eq(r, 15)):
            return al_wrap((1 << (r & 63)))
        else:
            return 0
    elif al_equal(__xar_case_k, 76) or al_equal(__xar_case_k, 140) or al_equal(__xar_case_k, 145):
        r = nth(2, ins)
        if (al_num_eq(r, 3) or
            al_num_eq(r, 12) or
            al_num_eq(r, 13) or
            al_num_eq(r, 14) or
            al_num_eq(r, 15)):
            return al_wrap((1 << (r & 63)))
        else:
            return 0
    elif al_equal(__xar_case_k, 72) or al_equal(__xar_case_k, 73) or al_equal(__xar_case_k, 74):
        r = nth(3, ins)
        if (al_num_eq(r, 3) or
            al_num_eq(r, 12) or
            al_num_eq(r, 13) or
            al_num_eq(r, 14) or
            al_num_eq(r, 15)):
            return al_wrap((1 << (r & 63)))
        else:
            return 0
    else:
        return 61448

# Skip leading entry labels and match canonical uncounted prologue; returns `(list rev-prefix saves tail)` or nil.
def xa_be_x64_fcs_split_pro(xs, acc):
    if (xs is None):
        return None
    elif al_num_eq(head(head(xs)), 0):
        return xa_be_x64_fcs_split_pro(tail(xs), cons(head(xs), acc))
    elif (al_equal(head(xs), [18, 5]) and
        pairp(tail(xs)) and
        al_equal(head(tail(xs)), [1, 5, 4]) and
        pairp(tail(tail(xs))) and
        pairp(head(tail(tail(xs)))) and
        al_num_eq(head(head(tail(tail(xs)))), 20)):
        a1 = cons(head(tail(tail(xs))), cons(head(tail(xs)), cons(head(xs), acc)))
        r0 = tail(tail(tail(xs)))
        has_sub = (
            pairp(r0) and
            (
                pairp(head(r0)) and
                (al_bool(al_num_eq(head(head(r0)), 12)) and al_bool(al_num_eq(nth(1, head(r0)), 4)))
            )
        )
        a2 = (cons(head(r0), a1) if al_truthy(has_sub) else a1)
        r1 = (tail(r0) if al_truthy(has_sub) else r0)
        return xa_be_x64_fcs_match_saves(r1, {}, None, a2)
    else:
        return None

# Match consecutive callee-saved prologue stores `(3 5 off cs)` into `(list rev-prefix saves tail)`.
# local
def xa_be_x64_fcs_match_saves(xs, seen, saves, acc):
    if (pairp(xs) and
        pairp(head(xs)) and
        al_num_eq(head(head(xs)), 3) and
        al_num_eq(nth(1, head(xs)), 5) and
        (nth(2, head(xs)) < -8) and
        al_truthy((
            lambda r:
                (
                    (
                        al_bool(al_num_eq(r, 3)) or
                        (
                            al_bool(al_num_eq(r, 12)) or
                            (al_bool(al_num_eq(r, 13)) or (al_bool(al_num_eq(r, 14)) or al_bool(al_num_eq(r, 15))))
                        )
                    ) and
                    al_bool((not (r in seen)))
                )
        )(nth(3, head(xs))))):
        off = nth(2, head(xs))
        r = nth(3, head(xs))
        return xa_be_x64_fcs_match_saves(tail(xs), map_put(seen, r, True), cons(cons(off, r), saves), cons(head(xs), acc))
    elif (saves is None):
        return None
    else:
        return [acc, reverse(saves), xs]

# Walk consecutive entry `(3 5 off src)` spills, `(1 dst src)` moves, and unreferenced entry labels recording origins
# and chronological `cs-ord` (so duplicate coalescing always keeps the earliest-defined callee-saved register).
# local
def xa_be_x64_fcs_scan_entry(xs, ref_lbls, saved_cs, saved_offs, safe_min, val_m, slot_m, cs_m, cs_ord, acc):
    if (xs is None):
        return [acc, slot_m, cs_m, xs, reverse(cs_ord)]
    else:
        ins = head(xs)
        op = head(ins)
        if (al_num_eq(op, 0) and (not (nth(1, ins) in ref_lbls))):
            return xa_be_x64_fcs_scan_entry(tail(xs), ref_lbls, saved_cs, saved_offs, safe_min, val_m, slot_m, cs_m, cs_ord, cons(ins, acc))
        elif (al_num_eq(op, 3) and
            al_num_eq(nth(1, ins), 5) and
            (nth(2, ins) < -8) and
            (nth(2, ins) >= safe_min) and
            (not (nth(2, ins) in saved_offs)) and
            (not al_num_eq(nth(3, ins), 4)) and
            (not al_num_eq(nth(3, ins), 5))):
            off = nth(2, ins)
            src = nth(3, ins)
            orig = (val_m.get(src) if (src in val_m) else src)
            sm1 = map_put(slot_m, off, (-1 if (off in slot_m) else orig))
            return xa_be_x64_fcs_scan_entry(tail(xs), ref_lbls, saved_cs, saved_offs, safe_min, val_m, sm1, cs_m, cs_ord, cons(ins, acc))
        elif (al_num_eq(op, 1) and
            (not al_num_eq(nth(1, ins), 4)) and
            (not al_num_eq(nth(1, ins), 5)) and
            (not al_num_eq(nth(2, ins), 4)) and
            (not al_num_eq(nth(2, ins), 5))):
            dst = nth(1, ins)
            src = nth(2, ins)
            orig = (val_m.get(src) if (src in val_m) else src)
            vm1 = map_put(val_m, dst, orig)
            is_cs = al_bool((dst in saved_cs))
            cm1 = (map_put(cs_m, dst, (-1 if (dst in cs_m) else orig)) if al_truthy(is_cs) else cs_m)
            co1 = (cons(dst, cs_ord) if (al_truthy(is_cs) and (not (dst in cs_m))) else cs_ord)
            return xa_be_x64_fcs_scan_entry(tail(xs), ref_lbls, saved_cs, saved_offs, safe_min, vm1, slot_m, cm1, co1, cons(ins, acc))
        else:
            return [acc, slot_m, cs_m, xs, reverse(cs_ord)]

# Build initial `off -> cs` candidate map from entry spills and callee-saved moves sharing an entry origin.
# local
def xa_be_x64_fcs_build_cands(offs, slot_m, cs_ks, cs_m, acc):
    if (offs is None):
        return acc
    else:
        off = head(offs)
        orig = slot_m.get(off)
        hit = (-1 if (orig < 0) else xa_be_x64_fcs_find_cs(cs_ks, cs_m, orig))
        return xa_be_x64_fcs_build_cands(tail(offs), slot_m, cs_ks, cs_m, (map_put(acc, off, hit) if (hit >= 0) else acc))

# Find a callee-saved register in `cs-ks` whose entry origin equals `orig`, or -1.
# local
def xa_be_x64_fcs_find_cs(ks, cs_m, orig):
    if (ks is None):
        return -1
    elif al_num_eq(cs_m.get(head(ks)), orig):
        return head(ks)
    else:
        return xa_be_x64_fcs_find_cs(tail(ks), cs_m, orig)

# Match an epilogue restore suffix (0..6 restores matching `save-m` followed by `mov rsp,rbp; pop rbp; ret`).
# local
def xa_be_x64_fcs_epi_tail(xs, save_m, n):
    if (n > 6):
        return None
    elif (pairp(xs) and
        al_equal(head(xs), [1, 4, 5]) and
        pairp(tail(xs)) and
        al_equal(head(tail(xs)), [19, 5]) and
        pairp(tail(tail(xs))) and
        al_equal(head(tail(tail(xs))), [21])):
        return tail(tail(tail(xs)))
    elif (pairp(xs) and
        al_num_eq(head(head(xs)), 2) and
        al_num_eq(nth(2, head(xs)), 5) and
        al_truthy((
            lambda r, off:
                (al_bool((r in save_m)) and al_bool(al_num_eq(save_m.get(r), off)))
        )(nth(1, head(xs)), nth(3, head(xs))))):
        return xa_be_x64_fcs_epi_tail(tail(xs), save_m, al_wrap((n + 1)))
    else:
        return None

# Drop every `off -> cs` entry in `cands` whose slot overlaps `[d, d+sz)` or whose register bit is in `wmask`.
# local
def xa_be_x64_fcs_prune(ks, cands, d, sz, wmask, acc):
    if (ks is None):
        return acc
    else:
        off = head(ks)
        cs = cands.get(off)
        slot_hit = (
            al_bool((not (d is None))) and
            (al_bool((al_wrap((d + sz)) > off)) and al_bool((d < al_wrap((off + 8)))))
        )
        reg_hit = al_bool((not al_num_eq((wmask & al_wrap((1 << (cs & 63)))), 0)))
        return xa_be_x64_fcs_prune(tail(ks), cands, d, sz, wmask, (acc if (al_truthy(slot_hit) or al_truthy(reg_hit)) else map_put(acc, off, cs)))

# Validate `cands` over the entire post-entry body, dropping any candidate whose slot or callee-saved reg is written.
# local
def xa_be_x64_fcs_validate(xs, cands, save_m):
    if ((xs is None) or al_num_eq(al_len(cands), 0)):
        return cands
    elif (not (xa_be_x64_fcs_epi_tail(xs, save_m, 0) is None)):
        return xa_be_x64_fcs_validate(xa_be_x64_fcs_epi_tail(xs, save_m, 0), cands, save_m)
    else:
        ins = head(xs)
        op = head(ins)
        if (al_num_eq(op, 14) and al_num_eq(nth(2, ins), 5)):
            return {}
        elif (al_num_eq(op, 148) and (al_num_eq(nth(2, ins), 5) or al_num_eq(nth(3, ins), 5))):
            return {}
        elif ((al_num_eq(op, 41) or
                al_num_eq(op, 43) or
                al_num_eq(op, 45) or
                al_num_eq(op, 188) or
                al_num_eq(op, 190) or
                al_num_eq(op, 211) or
                al_num_eq(op, 248)) and
            (al_num_eq(nth(1, ins), 5) or al_num_eq(nth(2, ins), 5))):
            return {}
        else:
            st_bp = (
                al_bool(al_num_eq(nth(1, ins), 5))
                if al_truthy((lambda __xar_k: (True if al_equal(__xar_k, 3) or al_equal(__xar_k, 39) or al_equal(__xar_k, 136) or al_equal(__xar_k, 144) or al_equal(__xar_k, 142) or al_equal(__xar_k, 72) or al_equal(__xar_k, 73) or al_equal(__xar_k, 74) or al_equal(__xar_k, 96) or al_equal(__xar_k, 98) or al_equal(__xar_k, 115) or al_equal(__xar_k, 151) or al_equal(__xar_k, 107) or al_equal(__xar_k, 122) or al_equal(__xar_k, 128) else None))(op))
                else None
            )
            d = (nth(2, ins) if al_truthy(st_bp) else None)
            sz = (0 if (not al_truthy(st_bp)) else (32 if (al_num_eq(op, 107) or al_num_eq(op, 122) or al_num_eq(op, 128)) else (16 if (al_num_eq(op, 98) or al_num_eq(op, 151)) else 8)))
            wm = xa_be_x64_fcs_write_cs_mask(ins)
            c1 = (
                xa_be_x64_fcs_prune(map_keys(cands), cands, d, sz, wm, {})
                if (al_truthy(st_bp) or (not al_num_eq(wm, 0)))
                else cands
            )
            return xa_be_x64_fcs_validate(tail(xs), c1, save_m)

# Rewrite `(2 dst 5 off)` reloads in `xs` to `(1 dst cs)` for each proven invariant `off -> cs` in `cands`.
# local
def xa_be_x64_fcs_rewrite(xs, cands, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        if (al_num_eq(head(ins), 2) and al_num_eq(nth(2, ins), 5) and (nth(3, ins) in cands)):
            return xa_be_x64_fcs_rewrite(tail(xs), cands, cons([1, nth(1, ins), cands.get(nth(3, ins))], acc))
        else:
            return xa_be_x64_fcs_rewrite(tail(xs), cands, cons(ins, acc))

# Build maps `saved-cs` (`cs -> off`) and `saved-offs` (`off -> t`) from prologue `saves`.
def xa_be_x64_fcs_save_maps(saves, csm, offm):
    if (saves is None):
        return cons(csm, offm)
    else:
        return xa_be_x64_fcs_save_maps(tail(saves), map_put(csm, tail(head(saves)), head(head(saves))), map_put(offm, head(head(saves)), True))

# Build `cs1 -> cs2` duplicate map for pairs of invariant entry callee-saved registers sharing the same origin.
# local
def xa_be_x64_fcs_build_dup_cs(ks, cs_m, seen, acc):
    if (ks is None):
        return acc
    else:
        cs = head(ks)
        orig = cs_m.get(cs)
        if (orig < 0):
            return xa_be_x64_fcs_build_dup_cs(tail(ks), cs_m, seen, acc)
        elif (orig in seen):
            return xa_be_x64_fcs_build_dup_cs(tail(ks), cs_m, seen, map_put(acc, cs, seen.get(orig)))
        else:
            return xa_be_x64_fcs_build_dup_cs(tail(ks), cs_m, map_put(seen, orig, cs), acc)

# Substitute every register occurrence of key `cs1` -> `cs2` in `dup-m` across straight-line/body instruction `ins`.
# local
def xa_be_x64_fcs_subst_reg(r, dup_m):
    if (numberp(r) and (r in dup_m)):
        return dup_m.get(r)
    else:
        return r

# Substitute register operands of `ins` using `dup-m` (returns `(cons ok new-ins)`; `ok=nil` on unmodeled op).
# Passthrough ops (`0 5 6 7 8 9 20 21 50 51 52 75 150 186 191`) have zero callee-saved GPR operands per xa_ir_asm_enc;
# `18` (`push r`) and `19` (`pop r`) intentionally bail out via `else`.
# local
def xa_be_x64_fcs_subst_ins(ins, dup_m):
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, 0) or al_equal(__xar_case_k, 5) or al_equal(__xar_case_k, 6) or al_equal(__xar_case_k, 7) or al_equal(__xar_case_k, 8) or al_equal(__xar_case_k, 9) or al_equal(__xar_case_k, 20) or al_equal(__xar_case_k, 21) or al_equal(__xar_case_k, 50) or al_equal(__xar_case_k, 51) or al_equal(__xar_case_k, 52) or al_equal(__xar_case_k, 75) or al_equal(__xar_case_k, 150) or al_equal(__xar_case_k, 186) or al_equal(__xar_case_k, 191) or al_equal(__xar_case_k, 267):
        return cons(True, ins)
    elif al_equal(__xar_case_k, 1) or al_equal(__xar_case_k, 22) or al_equal(__xar_case_k, 23) or al_equal(__xar_case_k, 24) or al_equal(__xar_case_k, 25) or al_equal(__xar_case_k, 26) or al_equal(__xar_case_k, 27) or al_equal(__xar_case_k, 28) or al_equal(__xar_case_k, 263) or al_equal(__xar_case_k, 29) or al_equal(__xar_case_k, 30) or al_equal(__xar_case_k, 37) or al_equal(__xar_case_k, 56) or al_equal(__xar_case_k, 69) or al_equal(__xar_case_k, 78) or al_equal(__xar_case_k, 139) or al_equal(__xar_case_k, 189) or al_equal(__xar_case_k, 163):
        return cons(
            True,
            [op, xa_be_x64_fcs_subst_reg(nth(1, ins), dup_m), xa_be_x64_fcs_subst_reg(nth(2, ins), dup_m)]
        )
    elif al_equal(__xar_case_k, 2) or al_equal(__xar_case_k, 14) or al_equal(__xar_case_k, 38) or al_equal(__xar_case_k, 135) or al_equal(__xar_case_k, 143) or al_equal(__xar_case_k, 245) or al_equal(__xar_case_k, 261):
        return cons(
            True,
            [
                op,
                xa_be_x64_fcs_subst_reg(nth(1, ins), dup_m),
                xa_be_x64_fcs_subst_reg(nth(2, ins), dup_m),
                nth(3, ins)
            ]
        )
    elif al_equal(__xar_case_k, 3) or al_equal(__xar_case_k, 39) or al_equal(__xar_case_k, 136) or al_equal(__xar_case_k, 144) or al_equal(__xar_case_k, 72) or al_equal(__xar_case_k, 73) or al_equal(__xar_case_k, 74):
        return cons(
            True,
            [
                op,
                xa_be_x64_fcs_subst_reg(nth(1, ins), dup_m),
                nth(2, ins),
                xa_be_x64_fcs_subst_reg(nth(3, ins), dup_m)
            ]
        )
    elif al_equal(__xar_case_k, 4) or al_equal(__xar_case_k, 10) or al_equal(__xar_case_k, 11) or al_equal(__xar_case_k, 12) or al_equal(__xar_case_k, 13) or al_equal(__xar_case_k, 31) or al_equal(__xar_case_k, 32) or al_equal(__xar_case_k, 33) or al_equal(__xar_case_k, 34) or al_equal(__xar_case_k, 35) or al_equal(__xar_case_k, 36) or al_equal(__xar_case_k, 137) or al_equal(__xar_case_k, 183) or al_equal(__xar_case_k, 266):
        return cons(True, [op, xa_be_x64_fcs_subst_reg(nth(1, ins), dup_m), nth(2, ins)])
    elif al_equal(__xar_case_k, 57) or al_equal(__xar_case_k, 58) or al_equal(__xar_case_k, 61) or al_equal(__xar_case_k, 62) or al_equal(__xar_case_k, 63) or al_equal(__xar_case_k, 64) or al_equal(__xar_case_k, 65) or al_equal(__xar_case_k, 66) or al_equal(__xar_case_k, 238) or al_equal(__xar_case_k, 67) or al_equal(__xar_case_k, 138) or al_equal(__xar_case_k, 207) or al_equal(__xar_case_k, 141):
        return cons(True, [op, xa_be_x64_fcs_subst_reg(nth(1, ins), dup_m)])
    elif al_equal(__xar_case_k, 142):
        return cons(True, [op, xa_be_x64_fcs_subst_reg(nth(1, ins), dup_m), nth(2, ins), nth(3, ins)])
    elif al_equal(__xar_case_k, 15) or al_equal(__xar_case_k, 16) or al_equal(__xar_case_k, 70):
        return cons(True, [op, xa_be_x64_fcs_subst_reg(nth(1, ins), dup_m), nth(2, ins)])
    elif al_equal(__xar_case_k, 17) or al_equal(__xar_case_k, 71):
        return cons(True, [op, nth(1, ins), xa_be_x64_fcs_subst_reg(nth(2, ins), dup_m)])
    elif al_equal(__xar_case_k, 40) or al_equal(__xar_case_k, 42) or al_equal(__xar_case_k, 44) or al_equal(__xar_case_k, 120) or al_equal(__xar_case_k, 187) or al_equal(__xar_case_k, 41) or al_equal(__xar_case_k, 43) or al_equal(__xar_case_k, 45) or al_equal(__xar_case_k, 188) or al_equal(__xar_case_k, 246) or al_equal(__xar_case_k, 247) or al_equal(__xar_case_k, 248):
        a1 = xa_be_x64_fcs_subst_reg(nth(1, ins), dup_m)
        a2 = xa_be_x64_fcs_subst_reg(nth(2, ins), dup_m)
        a3 = xa_be_x64_fcs_subst_reg(nth(3, ins), dup_m)
        return cons(
            True,
            ([op, a1, a2, a3, nth(4, ins)] if pairp(tail(tail(tail(tail(ins))))) else [op, a1, a2, a3])
        )
    elif al_equal(__xar_case_k, 148) or al_equal(__xar_case_k, 190):
        return cons(
            True,
            [
                op,
                xa_be_x64_fcs_subst_reg(nth(1, ins), dup_m),
                xa_be_x64_fcs_subst_reg(nth(2, ins), dup_m),
                xa_be_x64_fcs_subst_reg(nth(3, ins), dup_m),
                nth(4, ins),
                nth(5, ins)
            ]
        )
    elif al_equal(__xar_case_k, 76) or al_equal(__xar_case_k, 145):
        return cons(
            True,
            [
                op,
                nth(1, ins),
                xa_be_x64_fcs_subst_reg(nth(2, ins), dup_m),
                xa_be_x64_fcs_subst_reg(nth(3, ins), dup_m)
            ]
        )
    elif al_equal(__xar_case_k, 77):
        return cons(
            True,
            [
                op,
                xa_be_x64_fcs_subst_reg(nth(1, ins), dup_m),
                xa_be_x64_fcs_subst_reg(nth(2, ins), dup_m),
                nth(3, ins)
            ]
        )
    elif al_equal(__xar_case_k, 140):
        return cons(True, [op, nth(1, ins), xa_be_x64_fcs_subst_reg(nth(2, ins), dup_m)])
    else:
        return cons(None, ins)

# Prune any `cs1 -> cs2` pair from `dup-m` where either `cs1` or `cs2` is written in `xs` (outside epilogues).
# local
def xa_be_x64_fcs_val_dup(xs, dup_m, save_m):
    if ((xs is None) or al_num_eq(al_len(dup_m), 0)):
        return dup_m
    elif (not (xa_be_x64_fcs_epi_tail(xs, save_m, 0) is None)):
        return xa_be_x64_fcs_val_dup(xa_be_x64_fcs_epi_tail(xs, save_m, 0), dup_m, save_m)
    else:
        ins = head(xs)
        wm = xa_be_x64_fcs_write_cs_mask(ins)
        d1 = (dup_m if al_num_eq(wm, 0) else xa_be_x64_fcs_prune_dup(map_keys(dup_m), dup_m, wm, {}))
        return xa_be_x64_fcs_val_dup(tail(xs), d1, save_m)

# Filter `dup-m` dropping any `cs1 -> cs2` where either `cs1` or `cs2` appears in `wmask`.
# local
def xa_be_x64_fcs_prune_dup(ks, dup_m, wmask, acc):
    if (ks is None):
        return acc
    else:
        c1 = head(ks)
        c2 = dup_m.get(c1)
        return xa_be_x64_fcs_prune_dup(tail(ks), dup_m, wmask, (
            map_put(acc, c1, c2)
            if (al_num_eq((wmask & al_wrap((1 << (c1 & 63)))), 0) and
                al_num_eq((wmask & al_wrap((1 << (c2 & 63)))), 0))
            else acc
        ))

# Rewrite body `xs` substituting `dup-m` (leaving epilogues intact); returns rewritten list or nil on unmodeled op.
# local
def xa_be_x64_fcs_rewrite_dup(xs, dup_m, save_m, acc):
    if (xs is None):
        return reverse(acc)
    elif (not (xa_be_x64_fcs_epi_tail(xs, save_m, 0) is None)):
        et = xa_be_x64_fcs_epi_tail(xs, save_m, 0)
        return xa_be_x64_fcs_rewrite_dup(et, dup_m, save_m, xa_gcd_new_data(xs, et, acc))
    else:
        sr = xa_be_x64_fcs_subst_ins(head(xs), dup_m)
        if (head(sr) is None):
            return None
        else:
            return xa_be_x64_fcs_rewrite_dup(tail(xs), dup_m, save_m, cons(tail(sr), acc))

# Drop entry `(1 cs1 src)` moves in reversed post-prologue `rev-ent` for eliminated duplicate regs in `dup-m`,
# and substitute `cs1 -> cs2` in any remaining entry move/spill reading `cs1`.
# local
def xa_be_x64_fcs_drop_dup_entry(rev_ent, dup_m, acc):
    if (rev_ent is None):
        return acc
    else:
        ins = head(rev_ent)
        op = head(ins)
        if (al_num_eq(op, 1) and (nth(1, ins) in dup_m)):
            return xa_be_x64_fcs_drop_dup_entry(tail(rev_ent), dup_m, acc)
        elif al_num_eq(op, 1):
            return xa_be_x64_fcs_drop_dup_entry(tail(rev_ent), dup_m, cons([1, nth(1, ins), xa_be_x64_fcs_subst_reg(nth(2, ins), dup_m)], acc))
        elif al_num_eq(op, 3):
            return xa_be_x64_fcs_drop_dup_entry(tail(rev_ent), dup_m, cons([3, nth(1, ins), nth(2, ins), xa_be_x64_fcs_subst_reg(nth(3, ins), dup_m)], acc))
        else:
            return xa_be_x64_fcs_drop_dup_entry(tail(rev_ent), dup_m, cons(ins, acc))

# Forward function-invariant entry spill slots `[rbp+off]` to callee-saved registers holding the same entry value,
# and coalesce duplicate invariant entry callee-saved registers (`cs1 -> cs2`) so `trim-framed-cs` can drop `cs1`.
# Runs only on uncounted framed functions (`counted-p == nil` strictly implies `n-tot == 0`, zero GC-rooted slots per
# `xa-be-x64-build-frame-opts`) without `l.fp.get`, before forward peephole copy propagation.
def xa_be_x64_fwd_const_slots(ir_list, ref_lbls, fr, safe_slot_min, has_fp_get_p):
    if ((ir_list is None) or
        al_truthy(has_fp_get_p) or
        al_truthy(xa_be_x64_fr_counted_p(fr)) or
        (not al_num_eq(xa_be_x64_fr_n_tot(fr), 0)) or
        al_truthy(xa_be_x64_fr_frameless_p(fr))):
        return ir_list
    else:
        sp = xa_be_x64_fcs_split_pro(ir_list, None)
        if (sp is None):
            return ir_list
        else:
            sms = xa_be_x64_fcs_save_maps(nth(1, sp), {}, {})
            er = xa_be_x64_fcs_scan_entry(nth(2, sp), ref_lbls, head(sms), tail(sms), safe_slot_min, {}, {}, {}, None, None)
            cs_ord = nth(4, er)
            c0 = xa_be_x64_fcs_build_cands(map_keys(nth(1, er)), nth(1, er), cs_ord, nth(2, er), {})
            c1 = (c0 if al_num_eq(al_len(c0), 0) else xa_be_x64_fcs_validate(nth(3, er), c0, head(sms)))
            b1 = (nth(3, er) if al_num_eq(al_len(c1), 0) else xa_be_x64_fcs_rewrite(nth(3, er), c1, None))
            d0 = xa_be_x64_fcs_build_dup_cs(cs_ord, nth(2, er), {}, {})
            d1 = (d0 if al_num_eq(al_len(d0), 0) else xa_be_x64_fcs_val_dup(b1, d0, head(sms)))
            b2 = (None if al_num_eq(al_len(d1), 0) else xa_be_x64_fcs_rewrite_dup(b1, d1, head(sms), None))
            if (not (b2 is None)):
                return xa_rev_prepend(nth(0, sp), xa_append_fast(xa_be_x64_fcs_drop_dup_entry(nth(0, er), d1, None), b2))
            elif (al_len(c1) > 0):
                return xa_rev_prepend(nth(0, sp), xa_rev_prepend(nth(0, er), b1))
            else:
                return ir_list

# True when `(0 lbl)` is followed within `fuel` call-free instructions by a backward branch to `lbl` (tight inner loop).
def xa_be_x64_pp_tight_loop_p(lbl, xs, fuel: int):
    if ((xs is None) or (fuel <= 0)):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        if ((al_num_eq(op, 5) or al_num_eq(op, 6)) and al_equal(nth(2, ins), lbl)):
            return True
        elif ((al_num_eq(op, 7) or al_num_eq(op, 8)) and al_equal(nth(1, ins), lbl)):
            return True
        elif (al_num_eq(op, 9) or al_num_eq(op, 21) or al_num_eq(op, 59) or al_num_eq(op, 60)):
            return None
        else:
            return xa_be_x64_pp_tight_loop_p(lbl, tail(xs), al_wrap((fuel - 1)))

# Bit contribution of a GPR read of `r` for CRF `cs -> r11` analysis: bit 0 = reads `cs`, bit 3 = reads `r11`.
# local
def xa_be_x64_crf_rd(r, cs):
    if al_num_eq(r, cs):
        return 1
    elif al_num_eq(r, 11):
        return 8
    else:
        return 0

# Bit contribution of an unconditional 64-bit write of `r` (write + kill): bits 1..2 for `cs`, bits 4..5 for `r11`.
# local
def xa_be_x64_crf_wk(r, cs):
    if al_num_eq(r, cs):
        return 6
    elif al_num_eq(r, 11):
        return 48
    else:
        return 0

# Bit contribution of a partial or conditional write of `r` (write, no kill): bit 1 for `cs`, bit 4 for `r11`.
# local
def xa_be_x64_crf_wr(r, cs):
    if al_num_eq(r, cs):
        return 2
    elif al_num_eq(r, 11):
        return 16
    else:
        return 0

# Classify `ins` with respect to `(cs, r11)` for CRF demotion: bits 0..2 = read/write/kill `cs`,
# bits 3..5 = read/write/kill `r11`, bit 6 = returning call, or `-1` on any unmodeled or disallowed op.
# local
def xa_be_x64_crf_rw11(ins, cs, save_off):
    op = head(ins)
    if (al_num_eq(op, 3) and
        al_num_eq(nth(1, ins), 5) and
        al_num_eq(nth(2, ins), save_off) and
        al_num_eq(nth(3, ins), cs)):
        return 0
    elif (al_num_eq(op, 2) and
        al_num_eq(nth(1, ins), cs) and
        al_num_eq(nth(2, ins), 5) and
        al_num_eq(nth(3, ins), save_off)):
        return 0
    elif (al_equal(ins, [18, 5]) or al_equal(ins, [19, 5]) or al_num_eq(op, 20)):
        return 0
    else:
        __xar_case_k = op
        if al_equal(__xar_case_k, 0) or al_equal(__xar_case_k, 5) or al_equal(__xar_case_k, 6) or al_equal(__xar_case_k, 7) or al_equal(__xar_case_k, 8) or al_equal(__xar_case_k, 21) or al_equal(__xar_case_k, 50) or al_equal(__xar_case_k, 51) or al_equal(__xar_case_k, 52) or al_equal(__xar_case_k, 75) or al_equal(__xar_case_k, 186) or al_equal(__xar_case_k, 191) or al_equal(__xar_case_k, 267):
            return 0
        elif al_equal(__xar_case_k, 9):
            tgt = nth(1, ins)
            if al_truthy(xa_be_x64_noreturn_rt_p(tgt)):
                return 0
            elif (al_equal(tgt, "rt_tail_guard") or al_equal(tgt, "rt_tail_guard_chk")):
                return -1
            else:
                return 112
        elif al_equal(__xar_case_k, 27) or al_equal(__xar_case_k, 163):
            d = nth(1, ins)
            s = nth(2, ins)
            if al_num_eq(d, s):
                return xa_be_x64_crf_wk(d, cs)
            else:
                return (xa_be_x64_crf_wk(d, cs) | (xa_be_x64_crf_rd(d, cs) | xa_be_x64_crf_rd(s, cs)))
        elif al_equal(__xar_case_k, 4) or al_equal(__xar_case_k, 15) or al_equal(__xar_case_k, 16):
            return xa_be_x64_crf_wk(nth(1, ins), cs)
        elif al_equal(__xar_case_k, 1) or al_equal(__xar_case_k, 2) or al_equal(__xar_case_k, 14) or al_equal(__xar_case_k, 38) or al_equal(__xar_case_k, 56) or al_equal(__xar_case_k, 69) or al_equal(__xar_case_k, 77) or al_equal(__xar_case_k, 135) or al_equal(__xar_case_k, 143) or al_equal(__xar_case_k, 245) or al_equal(__xar_case_k, 261) or al_equal(__xar_case_k, 189):
            return (xa_be_x64_crf_wk(nth(1, ins), cs) | xa_be_x64_crf_rd(nth(2, ins), cs))
        elif al_equal(__xar_case_k, 78) or al_equal(__xar_case_k, 139):
            return (xa_be_x64_crf_wr(nth(1, ins), cs) | (xa_be_x64_crf_rd(nth(1, ins), cs) | xa_be_x64_crf_rd(nth(2, ins), cs)))
        elif al_equal(__xar_case_k, 40) or al_equal(__xar_case_k, 42) or al_equal(__xar_case_k, 44) or al_equal(__xar_case_k, 120) or al_equal(__xar_case_k, 148) or al_equal(__xar_case_k, 187) or al_equal(__xar_case_k, 246) or al_equal(__xar_case_k, 247):
            return (xa_be_x64_crf_wk(nth(1, ins), cs) | (xa_be_x64_crf_rd(nth(2, ins), cs) | xa_be_x64_crf_rd(nth(3, ins), cs)))
        elif al_equal(__xar_case_k, 23) or al_equal(__xar_case_k, 24) or al_equal(__xar_case_k, 25) or al_equal(__xar_case_k, 26) or al_equal(__xar_case_k, 29) or al_equal(__xar_case_k, 30) or al_equal(__xar_case_k, 37):
            return (xa_be_x64_crf_wk(nth(1, ins), cs) | (xa_be_x64_crf_rd(nth(1, ins), cs) | xa_be_x64_crf_rd(nth(2, ins), cs)))
        elif al_equal(__xar_case_k, 11) or al_equal(__xar_case_k, 12) or al_equal(__xar_case_k, 31) or al_equal(__xar_case_k, 32) or al_equal(__xar_case_k, 33) or al_equal(__xar_case_k, 34) or al_equal(__xar_case_k, 35) or al_equal(__xar_case_k, 36) or al_equal(__xar_case_k, 57) or al_equal(__xar_case_k, 58) or al_equal(__xar_case_k, 61) or al_equal(__xar_case_k, 62) or al_equal(__xar_case_k, 67) or al_equal(__xar_case_k, 137) or al_equal(__xar_case_k, 138) or al_equal(__xar_case_k, 207) or al_equal(__xar_case_k, 141) or al_equal(__xar_case_k, 183) or al_equal(__xar_case_k, 266):
            return (xa_be_x64_crf_wk(nth(1, ins), cs) | xa_be_x64_crf_rd(nth(1, ins), cs))
        elif al_equal(__xar_case_k, 10) or al_equal(__xar_case_k, 13) or al_equal(__xar_case_k, 63) or al_equal(__xar_case_k, 64) or al_equal(__xar_case_k, 65) or al_equal(__xar_case_k, 66) or al_equal(__xar_case_k, 238) or al_equal(__xar_case_k, 142):
            return xa_be_x64_crf_rd(nth(1, ins), cs)
        elif al_equal(__xar_case_k, 22) or al_equal(__xar_case_k, 28) or al_equal(__xar_case_k, 263):
            return (xa_be_x64_crf_rd(nth(1, ins), cs) | xa_be_x64_crf_rd(nth(2, ins), cs))
        elif al_equal(__xar_case_k, 3) or al_equal(__xar_case_k, 39) or al_equal(__xar_case_k, 136) or al_equal(__xar_case_k, 144) or al_equal(__xar_case_k, 74):
            return (xa_be_x64_crf_rd(nth(1, ins), cs) | xa_be_x64_crf_rd(nth(3, ins), cs))
        elif al_equal(__xar_case_k, 41) or al_equal(__xar_case_k, 43) or al_equal(__xar_case_k, 45) or al_equal(__xar_case_k, 188) or al_equal(__xar_case_k, 190) or al_equal(__xar_case_k, 248):
            return (xa_be_x64_crf_rd(nth(1, ins), cs) | (xa_be_x64_crf_rd(nth(2, ins), cs) | xa_be_x64_crf_rd(nth(3, ins), cs)))
        elif al_equal(__xar_case_k, 17):
            if al_num_eq(nth(2, ins), cs):
                return -1
            else:
                return xa_be_x64_crf_rd(nth(2, ins), cs)
        elif al_equal(__xar_case_k, 72) or al_equal(__xar_case_k, 73):
            return (xa_be_x64_crf_rd(nth(1, ins), cs) | (xa_be_x64_crf_rd(nth(3, ins), cs) | xa_be_x64_crf_wk(nth(3, ins), cs)))
        elif al_equal(__xar_case_k, 76):
            return (xa_be_x64_crf_wr(nth(2, ins), cs) | (xa_be_x64_crf_rd(nth(2, ins), cs) | xa_be_x64_crf_rd(nth(3, ins), cs)))
        elif al_equal(__xar_case_k, 140):
            return (xa_be_x64_crf_wr(nth(2, ins), cs) | xa_be_x64_crf_rd(nth(2, ins), cs))
        elif al_equal(__xar_case_k, 145):
            return (xa_be_x64_crf_wk(nth(2, ins), cs) | xa_be_x64_crf_rd(nth(3, ins), cs))
        else:
            return -1

# Build `lbl -> index` map for instruction vector `v`; returns nil if any label is duplicated.
# local
def xa_be_x64_crf_lbl_idx(v, i, n, lbl_m):
    if (i >= n):
        return lbl_m
    else:
        ins = al_vec_ref(v, i)
        if al_num_eq(head(ins), 0):
            lbl = nth(1, ins)
            if (lbl in lbl_m):
                return None
            else:
                return xa_be_x64_crf_lbl_idx(v, al_wrap((i + 1)), n, map_put(lbl_m, lbl, i))
        else:
            return xa_be_x64_crf_lbl_idx(v, al_wrap((i + 1)), n, lbl_m)

# Populate per-instruction `(cs, r11)` rw masks in `rw`; returns nil on any unmodeled op or same-ins `cs`+`r11` touch.
# local
# !unique: rw: !i64-vec
def xa_be_x64_crf_fill_rw(v, i, n, cs, save_off, rw: list[int]):
    if (i >= n):
        return rw
    else:
        m = xa_be_x64_crf_rw11(al_vec_ref(v, i), cs, save_off)
        if ((m < 0) or ((not al_num_eq((m & 7), 0)) and (not al_num_eq((m & 56), 0)))):
            return None
        else:
            return xa_be_x64_crf_fill_rw(v, al_wrap((i + 1)), n, cs, save_off, i64_vec_set(rw, i, m))

# Compute 2-bit live-out mask `(bit0=cs, bit1=r11)` after instruction `i` in `v`, or `-1` on invalid control flow.
# local
def xa_be_x64_crf_live_out(v, i, n, lbl_m, live_in):
    ins = al_vec_ref(v, i)
    op = head(ins)
    next = al_wrap((i + 1))
    if al_num_eq(op, 21):
        return 0
    elif (al_num_eq(op, 9) and al_truthy(xa_be_x64_noreturn_rt_p(nth(1, ins)))):
        return 0
    elif (al_num_eq(op, 7) or al_num_eq(op, 8)):
        tgt = nth(1, ins)
        if (tgt in lbl_m):
            return al_vec_ref(live_in, lbl_m.get(tgt))
        elif al_truthy(xa_be_x64_noreturn_rt_p(tgt)):
            return 0
        else:
            return -1
    elif (al_num_eq(op, 5) or al_num_eq(op, 6)):
        tgt = nth(2, ins)
        t_in = (al_vec_ref(live_in, lbl_m.get(tgt)) if (tgt in lbl_m) else (0 if al_truthy(xa_be_x64_noreturn_rt_p(tgt)) else -1))
        if ((t_in < 0) or (next >= n)):
            return -1
        else:
            return (al_vec_ref(live_in, next) | t_in)
    elif (next < n):
        return al_vec_ref(live_in, next)
    elif al_num_eq(op, 75):
        return 0
    else:
        return -1

# Backward fixed-point liveness sweep for `(cs, r11)` across `v[n-1..0]`; returns converged `live-in` or nil.
# local
# !unique: live_in: !i64-vec
def xa_be_x64_crf_lv_sweep(v, i, n, lbl_m, rw, live_in: list[int], iter, chg):
    if (i < 0):
        if (not al_truthy(chg)):
            return live_in
        elif (iter >= al_wrap((n + 4))):
            return None
        else:
            return xa_be_x64_crf_lv_sweep(v, al_wrap((n - 1)), n, lbl_m, rw, live_in, al_wrap((iter + 1)), None)
    else:
        ins = al_vec_ref(v, i)
        op = head(ins)
        next = al_wrap((i + 1))
        out = (0 if al_num_eq(op, 21) else (0 if (al_num_eq(op, 9) and al_truthy(xa_be_x64_noreturn_rt_p(nth(1, ins)))) else ((
            lambda tgt:
                (al_vec_ref(live_in, lbl_m.get(tgt)) if (tgt in lbl_m) else (0 if al_truthy(xa_be_x64_noreturn_rt_p(tgt)) else -1))
        )(nth(1, ins)) if (al_num_eq(op, 7) or al_num_eq(op, 8)) else ((
            lambda tgt:
                (
                    lambda t_in:
                        (-1 if ((t_in < 0) or (next >= n)) else (al_vec_ref(live_in, next) | t_in))
                )((al_vec_ref(live_in, lbl_m.get(tgt)) if (tgt in lbl_m) else (0 if al_truthy(xa_be_x64_noreturn_rt_p(tgt)) else -1)))
        )(nth(2, ins)) if (al_num_eq(op, 5) or al_num_eq(op, 6)) else (al_vec_ref(live_in, next) if (next < n) else (0 if al_num_eq(op, 75) else -1))))))
        if (out < 0):
            return None
        else:
            m = al_vec_ref(rw, i)
            rd = ((1 if (not al_num_eq((m & 1), 0)) else 0) | (2 if (not al_num_eq((m & 8), 0)) else 0))
            kl = ((1 if (not al_num_eq((m & 4), 0)) else 0) | (2 if (not al_num_eq((m & 32), 0)) else 0))
            nin = ((out & (kl ^ 3)) | rd)
            old = al_vec_ref(live_in, i)
            if al_num_eq(nin, old):
                return xa_be_x64_crf_lv_sweep(v, al_wrap((i - 1)), n, lbl_m, rw, live_in, iter, chg)
            else:
                return xa_be_x64_crf_lv_sweep(v, al_wrap((i - 1)), n, lbl_m, rw, i64_vec_set(live_in, i, nin), iter, True)

# Verify zero interference between `cs` and `r11` (and zero returning calls with `cs` live-out) across `v[i..n)`.
# local
def xa_be_x64_crf_no_conflict_p(v, i, n, lbl_m, rw, live_in):
    if (i >= n):
        return True
    else:
        in_ = al_vec_ref(live_in, i)
        out = xa_be_x64_crf_live_out(v, i, n, lbl_m, live_in)
        m = al_vec_ref(rw, i)
        if ((out < 0) or
            al_num_eq(in_, 3) or
            al_num_eq(out, 3) or
            ((not al_num_eq((m & 2), 0)) and (not al_num_eq((out & 2), 0))) or
            ((not al_num_eq((m & 16), 0)) and (not al_num_eq((out & 1), 0))) or
            ((not al_num_eq((m & 64), 0)) and (not al_num_eq((out & 1), 0)))):
            return None
        else:
            return xa_be_x64_crf_no_conflict_p(v, al_wrap((i + 1)), n, lbl_m, rw, live_in)

# Rewrite every body occurrence of `cs` to `r11` (11), keeping prologue save `(3 5 save-off cs)`, epilogue restore
# `(2 cs 5 save-off)`, and frame push/pop `(18 5)` / `(19 5)` intact for `xa-be-x64-crf-rewrite`.
# local
def xa_be_x64_crf_subst_all(xs, cs, save_off, dup_m, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        op = head(ins)
        if ((al_num_eq(op, 3) and
                al_num_eq(nth(1, ins), 5) and
                al_num_eq(nth(2, ins), save_off) and
                al_num_eq(nth(3, ins), cs)) or
            (al_num_eq(op, 2) and
                al_num_eq(nth(1, ins), cs) and
                al_num_eq(nth(2, ins), 5) and
                al_num_eq(nth(3, ins), save_off)) or
            al_equal(ins, [18, 5]) or
            al_equal(ins, [19, 5])):
            return xa_be_x64_crf_subst_all(tail(xs), cs, save_off, dup_m, cons(ins, acc))
        else:
            sr = xa_be_x64_fcs_subst_ins(ins, dup_m)
            if al_truthy(head(sr)):
                return xa_be_x64_crf_subst_all(tail(xs), cs, save_off, dup_m, cons(tail(sr), acc))
            else:
                return None

# True when RFLAGS is dead (overwritten before any flag-reading op) in straight-line `xs` (up to `fuel` ops).
def xa_be_x64_pp_flags_dead_p(xs, fuel: int):
    if ((xs is None) or (fuel <= 0)):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        if (al_num_eq(op, 9) or
            al_num_eq(op, 21) or
            al_num_eq(op, 10) or
            al_num_eq(op, 11) or
            al_num_eq(op, 12) or
            al_num_eq(op, 13) or
            al_num_eq(op, 22) or
            al_num_eq(op, 23) or
            al_num_eq(op, 24) or
            al_num_eq(op, 25) or
            al_num_eq(op, 26) or
            al_num_eq(op, 27) or
            al_num_eq(op, 28) or
            al_num_eq(op, 31) or
            al_num_eq(op, 32) or
            al_num_eq(op, 33) or
            al_num_eq(op, 163) or
            al_num_eq(op, 266)):
            return True
        elif (al_num_eq(op, 5) or
            al_num_eq(op, 6) or
            al_num_eq(op, 7) or
            al_num_eq(op, 8) or
            al_num_eq(op, 76) or
            al_num_eq(op, 140) or
            al_num_eq(op, 29) or
            al_num_eq(op, 30) or
            al_num_eq(op, 263)):
            return None
        elif (al_num_eq(op, 0) or
            al_num_eq(op, 1) or
            al_num_eq(op, 2) or
            al_num_eq(op, 3) or
            al_num_eq(op, 4) or
            al_num_eq(op, 14) or
            al_num_eq(op, 38) or
            al_num_eq(op, 39) or
            al_num_eq(op, 40) or
            al_num_eq(op, 41) or
            al_num_eq(op, 42) or
            al_num_eq(op, 43) or
            al_num_eq(op, 44) or
            al_num_eq(op, 45) or
            al_num_eq(op, 51) or
            al_num_eq(op, 186) or
            al_num_eq(op, 191) or
            al_num_eq(op, 267) or
            al_num_eq(op, 135) or
            al_num_eq(op, 136) or
            al_num_eq(op, 137) or
            al_num_eq(op, 142) or
            al_num_eq(op, 143) or
            al_num_eq(op, 144) or
            al_num_eq(op, 148) or
            al_num_eq(op, 183) or
            al_num_eq(op, 187) or
            al_num_eq(op, 188) or
            al_num_eq(op, 245) or
            al_num_eq(op, 246) or
            al_num_eq(op, 247) or
            al_num_eq(op, 248) or
            al_num_eq(op, 261)):
            return xa_be_x64_pp_flags_dead_p(tail(xs), al_wrap((fuel - 1)))
        else:
            return None

# Scan a framed `no-tc`+`noguard` body collecting callee-saved regs referenced outside exact save/restore slots.
# local
def xa_be_x64_framed_used_cs(xs, save_m, used):
    if (xs is None):
        return used
    else:
        ins = head(xs)
        op = head(ins)
        if (al_num_eq(op, 2) and
            al_num_eq(nth(2, ins), 5) and
            (nth(1, ins) in save_m) and
            al_num_eq(save_m.get(nth(1, ins)), nth(3, ins))):
            return xa_be_x64_framed_used_cs(tail(xs), save_m, used)
        elif (al_equal(ins, [1, 4, 5]) or al_equal(ins, [19, 5]) or al_equal(ins, [18, 5])):
            return xa_be_x64_framed_used_cs(tail(xs), save_m, used)
        else:
            return xa_be_x64_framed_used_cs(tail(xs), save_m, (used | xa_be_x64_crf_ins_cs_mask(ins)))

# Rewrite a callee-saved reg `cs` to `r11` (11) across `xs` when exact CFG liveness proves `cs` is never live on
# entry, never live across a returning call, and never interferes with `r11`. Returns rewritten `xs` or nil.
# local
def xa_be_x64_crf_demote_one(xs, cs, save_off, _lt_m, _acc):
    v = xa_air_list_to_vec(xs)
    n = al_len(v)
    lbl_m = (None if (n <= 0) else xa_be_x64_crf_lbl_idx(v, 0, n, {}))
    rw = (None if (lbl_m is None) else xa_be_x64_crf_fill_rw(v, 0, n, cs, save_off, ([0] * n)))
    live_in = (
        None
        if (rw is None)
        else xa_be_x64_crf_lv_sweep(v, al_wrap((n - 1)), n, lbl_m, rw, ([0] * n), 0, None)
    )
    if ((not (live_in is None)) and
        al_num_eq(live_in[0], 0) and
        al_truthy(xa_be_x64_crf_no_conflict_p(v, 0, n, lbl_m, rw, live_in))):
        return xa_be_x64_crf_subst_all(xs, cs, save_off, map_put({}, cs, 11), None)
    else:
        return None

# Try to demote each callee-saved reg in `kept` to `r11` (eliminating `push`/`pop`); returns `(cons new-ir new-kept)`.
def xa_be_x64_crf_demote_loop(ir, kept, lt_m, acc_kept):
    if (kept is None):
        return cons(ir, reverse(acc_kept))
    else:
        sv = head(kept)
        dem = xa_be_x64_crf_demote_one(ir, tail(sv), head(sv), lt_m, None)
        if (dem is None):
            return xa_be_x64_crf_demote_loop(ir, tail(kept), lt_m, cons(sv, acc_kept))
        else:
            return xa_be_x64_crf_demote_loop(dem, tail(kept), lt_m, acc_kept)

# Drop unused callee-saved saves/restores from a framed `no-tc`+`noguard` function and update its `(20 hdr)` tag.
# local
def xa_be_x64_framed_strip_cs(xs, drop_m, new_hdr, done_pro, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        op = head(ins)
        if ((not al_truthy(done_pro)) and al_num_eq(op, 20)):
            return xa_be_x64_framed_strip_cs(tail(xs), drop_m, new_hdr, True, cons([20, new_hdr], acc))
        elif (al_num_eq(op, 3) and
            al_num_eq(nth(1, ins), 5) and
            (nth(3, ins) in drop_m) and
            al_num_eq(drop_m.get(nth(3, ins)), nth(2, ins))):
            return xa_be_x64_framed_strip_cs(tail(xs), drop_m, new_hdr, done_pro, acc)
        elif (al_num_eq(op, 2) and
            al_num_eq(nth(2, ins), 5) and
            (nth(1, ins) in drop_m) and
            al_num_eq(drop_m.get(nth(1, ins)), nth(3, ins))):
            return xa_be_x64_framed_strip_cs(tail(xs), drop_m, new_hdr, done_pro, acc)
        else:
            return xa_be_x64_framed_strip_cs(tail(xs), drop_m, new_hdr, done_pro, cons(ins, acc))

# Build `cs -> off` map for unused saves (absent from `used-cs`) and `kept` `(reg-name . off)` pairs for hdr tag.
# Names all 5 callee-saved GPRs (`rbx`, `r12`..`r15`) and returns nil if any kept register or `r12`/`r13` slot is unsupported.
# local
def xa_be_x64_framed_split_cs(saves, used_cs, drop_m, kept):
    if (saves is None):
        return cons(drop_m, reverse(kept))
    else:
        sv = head(saves)
        off = head(sv)
        r = tail(sv)
        if al_num_eq((used_cs & al_wrap((1 << (r & 63)))), 0):
            return xa_be_x64_framed_split_cs(tail(saves), used_cs, map_put(drop_m, r, off), kept)
        else:
            rn = ("rbx" if al_num_eq(r, 3) else ("r12" if al_num_eq(r, 12) else ("r13" if al_num_eq(r, 13) else ("r14" if al_num_eq(r, 14) else ("r15" if al_num_eq(r, 15) else None)))))
            q = (al_wrap((0 - off)) >> 3)
            if ((rn is None) or
                ((al_num_eq(r, 12) or al_num_eq(r, 13)) and
                    ((not al_num_eq((off & 7), 0)) or (q < 2) or (q > 6)))):
                return None
            else:
                return xa_be_x64_framed_split_cs(tail(saves), used_cs, drop_m, cons(cons(rn, off), kept))

# Trim unused callee-saved saves/restores in a framed `no-tc`+`noguard` function (when `crf` could not fire).
def xa_be_x64_trim_framed_cs(ir):
    sp = xa_be_x64_fcs_split_pro(ir, None)
    if (sp is None):
        return ir
    else:
        saves = nth(1, sp)
        sm = head(xa_be_x64_fcs_save_maps(saves, {}, {}))
        used = xa_be_x64_framed_used_cs(nth(2, sp), sm, 0)
        sd = xa_be_x64_framed_split_cs(saves, used, {}, None)
        if ((sd is None) or al_num_eq(al_len(head(sd)), 0)):
            return ir
        else:
            return xa_be_x64_framed_strip_cs(ir, head(sd), xa_be_x64_nhr_hdr_tag(tail(sd)), None, None)

# True when GPR `r` (non-callee-saved caller reg) is dead at label `lbl`: the target returns a constant
# (`mov r0, imm` / `xor r0, r0`) after optional callee-saved pops (`19`), `add rsp` (`11 4`), or rbp epilogue.
def xa_be_x64_pp_dead_at_lbl_p(r, lbl, lt_m, single_ret_p):
    tail_2 = lt_m.get(lbl)
    if ((tail_2 is None) or
        al_num_eq(r, 3) or
        al_num_eq(r, 4) or
        al_num_eq(r, 5) or
        al_num_eq(r, 12) or
        al_num_eq(r, 13) or
        al_num_eq(r, 14) or
        al_num_eq(r, 15)):
        return None
    else:
        return xa_be_x64_pp_const_ret_p(r, tail_2, 12, single_ret_p)

# True when GPR `r` is a caller-saved scratch register never used as a SysV argument (only rax=0, r10=10, r11=11).
# local
def xa_be_x64_pp_non_arg_p(r):
    return (al_bool(al_num_eq(r, 0)) or (al_bool(al_num_eq(r, 10)) or al_bool(al_num_eq(r, 11))))

# Walk up to `fuel` instructions at a target checking that `r` is never read before `ret` or an overwrite of `r`.
def xa_be_x64_pp_const_ret_p(r, xs, fuel: int, single_ret_p):
    if ((xs is None) or (fuel <= 0)):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        if al_num_eq(op, 21):
            if al_truthy(single_ret_p):
                return al_bool((not al_num_eq(r, 0)))
            else:
                return (al_bool(al_num_eq(r, 10)) or al_bool(al_num_eq(r, 11)))
        elif ((al_num_eq(op, 7) or al_num_eq(op, 9)) and al_truthy(xa_be_x64_noreturn_rt_p(nth(1, ins)))):
            return xa_be_x64_pp_non_arg_p(r)
        elif (al_num_eq(op, 4) and al_num_eq(head(tail(ins)), r)):
            return True
        elif ((al_num_eq(op, 27) or al_num_eq(op, 163)) and
            al_num_eq(head(tail(ins)), r) and
            al_num_eq(nth(2, ins), r)):
            return True
        elif (al_num_eq(op, 4) or
            ((al_num_eq(op, 27) or al_num_eq(op, 163)) and al_num_eq(head(tail(ins)), nth(2, ins)))):
            return xa_be_x64_pp_const_ret_p(r, tail(xs), al_wrap((fuel - 1)), single_ret_p)
        elif (al_num_eq(op, 2) and al_num_eq(nth(2, ins), 5) and (not al_num_eq(head(tail(ins)), r))):
            return xa_be_x64_pp_const_ret_p(r, tail(xs), al_wrap((fuel - 1)), single_ret_p)
        elif (al_num_eq(op, 33) and (not al_num_eq(head(tail(ins)), r))):
            return xa_be_x64_pp_const_ret_p(r, tail(xs), al_wrap((fuel - 1)), single_ret_p)
        elif (al_num_eq(op, 190) and
            (not al_num_eq(nth(1, ins), r)) and
            (not al_num_eq(nth(2, ins), r)) and
            (not al_num_eq(nth(3, ins), r))):
            return xa_be_x64_pp_const_ret_p(r, tail(xs), al_wrap((fuel - 1)), single_ret_p)
        elif (al_equal(ins, [1, 4, 5]) or
            al_num_eq(op, 19) or
            (al_num_eq(op, 11) and al_num_eq(head(tail(ins)), 4))):
            return xa_be_x64_pp_const_ret_p(r, tail(xs), al_wrap((fuel - 1)), single_ret_p)
        else:
            return None

# True when the first non-label instruction at label `lbl` in `lt-m` immediately overwrites GPR `a` without reading it.
def xa_be_x64_pp_lbl_overwrites_p(a, lbl, lt_m):
    return xa_be_x64_pp_first_ow_p(a, lt_m.get(lbl), 4)

# Walk up to `fuel` leading labels/NOPs checking if the first real instruction overwrites `a` without reading `a`.
# Single-base `[base+disp]` ops (`2, 14, 135`) check `base=(nth 2)`; indexed ops (`40, 42, 44, 120, 148, 187`) check both `base` and `idx`.
# local
def xa_be_x64_pp_first_ow_p(a, xs, fuel: int):
    if ((xs is None) or (fuel <= 0)):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        if (al_num_eq(op, 0) or al_num_eq(op, 51) or al_num_eq(op, 191) or al_num_eq(op, 267)):
            return xa_be_x64_pp_first_ow_p(a, tail(xs), al_wrap((fuel - 1)))
        elif (al_num_eq(op, 4) and al_num_eq(head(tail(ins)), a)):
            return True
        elif ((al_num_eq(op, 27) or al_num_eq(op, 163)) and
            al_num_eq(head(tail(ins)), a) and
            al_num_eq(nth(2, ins), a)):
            return True
        elif ((al_num_eq(op, 1) or
                al_num_eq(op, 2) or
                al_num_eq(op, 14) or
                al_num_eq(op, 38) or
                al_num_eq(op, 135) or
                al_num_eq(op, 143) or
                al_num_eq(op, 245) or
                al_num_eq(op, 261)) and
            al_num_eq(head(tail(ins)), a) and
            (not al_num_eq(nth(2, ins), a))):
            return True
        elif ((al_num_eq(op, 40) or
                al_num_eq(op, 42) or
                al_num_eq(op, 44) or
                al_num_eq(op, 120) or
                al_num_eq(op, 148) or
                al_num_eq(op, 187) or
                al_num_eq(op, 246) or
                al_num_eq(op, 247)) and
            al_num_eq(head(tail(ins)), a) and
            (not al_num_eq(nth(2, ins), a)) and
            (not al_num_eq(nth(3, ins), a))):
            return True
        else:
            return None

# Tail-recursive worklist proving GPR `a` is overwritten before any read along every `(xs . fuel)` branch path.
# At `ret` (21) `r10`/`r11` are always dead; volatile non-return GPRs (`rcx,rdx,r8,r9`) are dead only when `single-ret-p` is true.
# local
def xa_be_x64_pp_ow_work(a, work, lt_m, single_ret_p):
    if (work is None):
        return True
    else:
        item = head(work)
        xs = head(item)
        fuel = tail(item)
        rest_w = tail(work)
        if ((xs is None) or (fuel <= 0)):
            return None
        else:
            ins = head(xs)
            op = head(ins)
            if (al_num_eq(op, 0) or
                al_num_eq(op, 51) or
                al_num_eq(op, 191) or
                al_num_eq(op, 267) or
                al_num_eq(op, 186)):
                return xa_be_x64_pp_ow_work(a, cons(cons(tail(xs), al_wrap((fuel - 1))), rest_w), lt_m, single_ret_p)
            elif al_num_eq(op, 21):
                if (al_num_eq(a, 10) or
                    al_num_eq(a, 11) or
                    (al_truthy(single_ret_p) and
                        (al_num_eq(a, 1) or al_num_eq(a, 2) or al_num_eq(a, 8) or al_num_eq(a, 9)))):
                    return xa_be_x64_pp_ow_work(a, rest_w, lt_m, single_ret_p)
                else:
                    return None
            elif ((al_num_eq(op, 7) or al_num_eq(op, 9)) and al_truthy(xa_be_x64_noreturn_rt_p(nth(1, ins)))):
                if al_truthy(xa_be_x64_pp_non_arg_p(a)):
                    return xa_be_x64_pp_ow_work(a, rest_w, lt_m, single_ret_p)
                else:
                    return None
            elif ((al_num_eq(op, 7) or al_num_eq(op, 8)) and (nth(1, ins) in lt_m)):
                return xa_be_x64_pp_ow_work(a, cons(cons(lt_m.get(nth(1, ins)), al_wrap((fuel - 1))), rest_w), lt_m, single_ret_p)
            elif (((al_num_eq(op, 1) or
                        al_num_eq(op, 2) or
                        al_num_eq(op, 14) or
                        al_num_eq(op, 38) or
                        al_num_eq(op, 135) or
                        al_num_eq(op, 143) or
                        al_num_eq(op, 245) or
                        al_num_eq(op, 261)) and
                    al_num_eq(head(tail(ins)), a) and
                    (not al_num_eq(nth(2, ins), a))) or
                ((al_num_eq(op, 40) or
                        al_num_eq(op, 42) or
                        al_num_eq(op, 44) or
                        al_num_eq(op, 120) or
                        al_num_eq(op, 148) or
                        al_num_eq(op, 187) or
                        al_num_eq(op, 246) or
                        al_num_eq(op, 247)) and
                    al_num_eq(head(tail(ins)), a) and
                    (not al_num_eq(nth(2, ins), a)) and
                    (not al_num_eq(nth(3, ins), a))) or
                (al_num_eq(op, 4) and al_num_eq(head(tail(ins)), a)) or
                ((al_num_eq(op, 27) or al_num_eq(op, 163)) and
                    al_num_eq(head(tail(ins)), a) and
                    al_num_eq(nth(2, ins), a))):
                return xa_be_x64_pp_ow_work(a, rest_w, lt_m, single_ret_p)
            elif (((al_num_eq(op, 1) or
                        al_num_eq(op, 2) or
                        al_num_eq(op, 14) or
                        al_num_eq(op, 38) or
                        al_num_eq(op, 135) or
                        al_num_eq(op, 143) or
                        al_num_eq(op, 245) or
                        al_num_eq(op, 261)) and
                    (not al_num_eq(head(tail(ins)), a)) and
                    (not al_num_eq(nth(2, ins), a))) or
                ((al_num_eq(op, 40) or
                        al_num_eq(op, 42) or
                        al_num_eq(op, 44) or
                        al_num_eq(op, 120) or
                        al_num_eq(op, 148) or
                        al_num_eq(op, 187) or
                        al_num_eq(op, 246) or
                        al_num_eq(op, 247)) and
                    (not al_num_eq(head(tail(ins)), a)) and
                    (not al_num_eq(nth(2, ins), a)) and
                    (not al_num_eq(nth(3, ins), a))) or
                ((al_num_eq(op, 4) or
                        al_num_eq(op, 10) or
                        al_num_eq(op, 11) or
                        al_num_eq(op, 12) or
                        al_num_eq(op, 13) or
                        al_num_eq(op, 31) or
                        al_num_eq(op, 32) or
                        al_num_eq(op, 33) or
                        al_num_eq(op, 34) or
                        al_num_eq(op, 35) or
                        al_num_eq(op, 36) or
                        al_num_eq(op, 61) or
                        al_num_eq(op, 62) or
                        al_num_eq(op, 137) or
                        al_num_eq(op, 138) or
                        al_num_eq(op, 207) or
                        al_num_eq(op, 266) or
                        al_num_eq(op, 141) or
                        al_num_eq(op, 142) or
                        al_num_eq(op, 183)) and
                    (not al_num_eq(head(tail(ins)), a))) or
                (al_num_eq(op, 140) and (not al_num_eq(nth(2, ins), a))) or
                ((al_num_eq(op, 22) or
                        al_num_eq(op, 25) or
                        al_num_eq(op, 26) or
                        al_num_eq(op, 27) or
                        al_num_eq(op, 23) or
                        al_num_eq(op, 24) or
                        al_num_eq(op, 28) or
                        al_num_eq(op, 163) or
                        al_num_eq(op, 263)) and
                    (not al_num_eq(head(tail(ins)), a)) and
                    (not al_num_eq(nth(2, ins), a))) or
                ((al_num_eq(op, 3) or al_num_eq(op, 39) or al_num_eq(op, 136) or al_num_eq(op, 144)) and
                    (not al_num_eq(head(tail(ins)), a)) and
                    (not al_num_eq(nth(3, ins), a))) or
                ((al_num_eq(op, 188) or al_num_eq(op, 190) or al_num_eq(op, 248)) and
                    (not al_num_eq(nth(1, ins), a)) and
                    (not al_num_eq(nth(2, ins), a)) and
                    (not al_num_eq(nth(3, ins), a))) or
                (al_num_eq(op, 77) and (not al_num_eq(head(tail(ins)), a)) and (not al_num_eq(nth(2, ins), a)))):
                return xa_be_x64_pp_ow_work(a, cons(cons(tail(xs), al_wrap((fuel - 1))), rest_w), lt_m, single_ret_p)
            elif (al_num_eq(op, 5) or al_num_eq(op, 6)):
                tgt = nth(2, ins)
                if (al_truthy(xa_be_x64_pp_dead_at_lbl_p(a, tgt, lt_m, single_ret_p)) or
                    al_truthy(xa_be_x64_pp_lbl_overwrites_p(a, tgt, lt_m))):
                    return xa_be_x64_pp_ow_work(a, cons(cons(tail(xs), al_wrap((fuel - 1))), rest_w), lt_m, single_ret_p)
                elif ((fuel > 12) and (tgt in lt_m)):
                    return xa_be_x64_pp_ow_work(a, cons(cons(tail(xs), al_wrap((fuel - 1))), cons(cons(lt_m.get(tgt), al_wrap((fuel - 12))), rest_w)), lt_m, single_ret_p)
                else:
                    return None
            else:
                return None

# True when `xs` overwrites GPR `a` without reading it (conservative: only `r10`/`r11` dead at `ret`).
def xa_be_x64_pp_overwrites_soon_p(a, xs, lt_m, fuel: int):
    return xa_be_x64_pp_ow_work(a, [cons(xs, fuel)], lt_m, None)

# Single-return-aware variant: treats volatile non-return GPRs (`rcx,rdx,r8,r9`) as dead at `ret` only when `single-ret-p` is true.
def xa_be_x64_pp_overwrites_soon_sr_p(a, xs, lt_m, fuel: int, single_ret_p):
    return xa_be_x64_pp_ow_work(a, [cons(xs, fuel)], lt_m, single_ret_p)

# True when `r` is dead at branch target `lbl` (either returning a constant or overwritten before any read).
def xa_be_x64_pp_dead_at_tgt_p(r, lbl, lt_m, single_ret_p):
    return al_or(
        xa_be_x64_pp_dead_at_lbl_p(r, lbl, lt_m, single_ret_p),
        lambda: al_or(
            xa_be_x64_pp_lbl_overwrites_p(r, lbl, lt_m),
            lambda: xa_be_x64_pp_overwrites_soon_sr_p(r, lt_m.get(lbl), lt_m, 36, single_ret_p)
        )
    )

# Scan reversed cmod data list `xs` (up to `lim` items) for an immutable 16B constant pool entry matching `(lo, hi)`
# whose label carries prefix `pfx` (`"xbx_dfk_"` or `"xbx_vb16_"`), returning the existing label or nil.
# local
def xa_be_x64_find_fp_pool_lbl(xs, lo, hi, pfx, lim):
    if ((xs is None) or (lim <= 0)):
        return None
    else:
        d0 = head(xs)
        r1 = tail(xs)
        if (pairp(d0) and
            al_eq(head(d0), 46) and
            al_equal(head(tail(d0)), hi) and
            pairp(r1) and
            pairp(head(r1)) and
            al_eq(head(head(r1)), 46) and
            al_equal(head(tail(head(r1))), lo)):
            r2 = tail(r1)
            if (pairp(r2) and
                pairp(head(r2)) and
                al_eq(head(head(r2)), 0) and
                stringp(head(tail(head(r2)))) and
                al_truthy((lambda p: (numberp(p) and al_bool((p >= 0))))(string_find(head(tail(head(r2))), pfx, 0))) and
                pairp(tail(r2)) and
                al_equal(head(tail(r2)), [50])):
                return head(tail(head(r2)))
            else:
                return xa_be_x64_find_fp_pool_lbl(r1, lo, hi, pfx, al_wrap((lim - 1)))
        else:
            return xa_be_x64_find_fp_pool_lbl(r1, lo, hi, pfx, al_wrap((lim - 1)))

# Load a deduplicated 16-byte static data constant `(lo, hi)` into `xreg` via RIP-relative `movdqu` (op 180),
# reusing any matching `pfx` pool slot already emitted in `cmod`.
def xa_be_x64_emit_pool_v16_load(lo, hi, pfx, xreg, st):
    hit = xa_be_x64_find_fp_pool_lbl(xa_cmod_xcmdata(nth(2, st)), lo, hi, pfx, 512)
    if (not (hit is None)):
        return xa_be_x64_emit([180, xreg, hit], st)
    else:
        lp = xa_be_x64_new_data_lbl(pfx, st)
        lbl = head(lp)
        st1 = tail(lp)
        cm1 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (lambda __th_4: xa_cmod_emit_data([46, hi], __th_4))(xa_cmod_emit_data([46, lo], __th_3))
                        )(xa_cmod_emit_data([0, lbl], __th_2))
                )(xa_cmod_emit_data([50], __th_1))
        )(nth(2, st1))
        return xa_be_x64_emit([180, xreg, lbl], [nth(0, st1), nth(1, st1), cm1])

# Materialize 64-bit IEEE-754 bits into `xreg`: `pxor` for +0.0 (never -0.0), else deduplicated RIP-relative `movdqu`.
def xa_be_x64_emit_f64_bits_xmm(bits, xreg, st):
    if al_equal(bits, 0):
        return xa_be_x64_emit([168, xreg, xreg], st)
    else:
        return xa_be_x64_emit_pool_v16_load(bits, 0, "xbx_dfk_", xreg, st)

# Load an AIR operand into `xreg`, pooling `imm-f` constants via `xa-be-x64-emit-f64-bits-xmm` and narrowing to f32
# via `cvtsd2ss` when `ety` is `"f32"` (skipping `cvtsd2ss` for +0.0).
def xa_be_x64_load_op_xmm_pooled(op, ety, xreg, loc_map, vmap, fr, data_map, st):
    if al_eq(xa_air_v_op_tag(op), sym("imm-f")):
        bits = xa_be_a64_imm_f_bits(xa_air_v_op_arg1(op))
        if al_equal(bits, 0):
            return xa_be_x64_emit([168, xreg, xreg], st)
        else:
            st1 = xa_be_x64_emit_pool_v16_load(bits, 0, "xbx_dfk_", xreg, st)
            if al_equal(ety, "f32"):
                return xa_be_x64_emit([117, xreg, xreg], st1)
            else:
                return st1
    else:
        st1 = xa_be_x64_load_op_xmm(op, xreg, loc_map, vmap, fr, data_map, st)
        if (al_equal(ety, "f32") and (not al_eq(xa_air_v_op_tag(op), sym("var")))):
            return xa_be_x64_emit([117, xreg, xreg], st1)
        else:
            return st1

# True when `ins` is a non-rbp SIB indexed load whose base or index register equals `r`.
# local
def xa_be_x64_dcl_sib_load_p(ins, r):
    return (
        (
            (
                lambda b, ix:
                    (
                        al_bool((not al_num_eq(b, 5))) and
                        (al_bool((not al_num_eq(ix, 5))) and (al_bool(al_num_eq(b, r)) or al_bool(al_num_eq(ix, r))))
                    )
            )(nth(2, ins), nth(3, ins))
            if al_truthy((lambda __xar_k: (True if al_equal(__xar_k, 40) or al_equal(__xar_k, 42) or al_equal(__xar_k, 44) or al_equal(__xar_k, 120) or al_equal(__xar_k, 187) or al_equal(__xar_k, 246) or al_equal(__xar_k, 247) else None))(head(ins)))
            else None
        )
        if pairp(ins)
        else None
    )

# True when `tgt` is safe as the inverted `(5 !cc tgt)` target from a cold stub's `(5/6 cc L); (7 tgt)`:
# either a local label or a non-tail-guard `rt_*` runtime trap (never an external `xfn_*` function or `rt_tail_guard*`).
# local
def xa_be_x64_dcl_err_tgt_ok_p(tgt):
    return al_or(
        xa_be_x64_peep_local_lbl_p(tgt),
        lambda: (
            (
                (
                    (
                        al_bool((not al_equal(tgt, "rt_tail_guard"))) and
                        al_bool((not al_equal(tgt, "rt_tail_guard_chk")))
                    )
                    if al_truthy(string_eq_at(tgt, 0, "rt_"))
                    else None
                )
                if (al_len(tgt) >= 4)
                else None
            )
            if stringp(tgt)
            else None
        )
    )

# Scan IR to collect `(1 r s); (0 L); <sib-load(r)>` candidates where every jump to `L` is a backward `(7 L)` or
# invertible `(5/6 cc L); (7 L_err)` (from an out-of-line cold stub placed after `L`, preserving `cold-first`).
# local
def xa_be_x64_dcl_scan(xs, cold_first, seen_m, bad_m, cjmp_m, cand_m):
    if (xs is None):
        return [bad_m, cjmp_m, cand_m]
    else:
        ins = head(xs)
        op = head(ins)
        r1 = tail(xs)
        if (al_num_eq(op, 60) or al_num_eq(op, 46)):
            return None
        elif al_num_eq(op, 0):
            return xa_be_x64_dcl_scan(r1, cold_first, map_put(seen_m, head(tail(ins)), True), bad_m, cjmp_m, cand_m)
        elif al_num_eq(op, 7):
            tgt = head(tail(ins))
            if (al_truthy(xa_be_x64_peep_local_lbl_p(tgt)) and (tgt in seen_m)):
                return xa_be_x64_dcl_scan(r1, cold_first, seen_m, bad_m, map_put(cjmp_m, tgt, al_wrap(((cjmp_m.get(tgt) if (tgt in cjmp_m) else 0) + 1))), cand_m)
            else:
                return xa_be_x64_dcl_scan(r1, cold_first, seen_m, map_put(bad_m, tgt, True), cjmp_m, cand_m)
        elif (al_num_eq(op, 5) or al_num_eq(op, 6)):
            tgt = nth(2, ins)
            if (al_truthy(xa_be_x64_peep_local_lbl_p(tgt)) and
                (tgt in seen_m) and
                al_truthy(xa_be_x64_invertible_cc_p(nth(1, ins))) and
                pairp(r1) and
                al_num_eq(head(head(r1)), 7) and
                al_truthy(xa_be_x64_dcl_err_tgt_ok_p(head(tail(head(r1)))))):
                return xa_be_x64_dcl_scan(tail(r1), cold_first, seen_m, map_put(bad_m, head(tail(head(r1))), True), map_put(cjmp_m, tgt, al_wrap(((cjmp_m.get(tgt) if (tgt in cjmp_m) else 0) + 1))), cand_m)
            else:
                return xa_be_x64_dcl_scan(r1, cold_first, seen_m, map_put(bad_m, tgt, True), cjmp_m, cand_m)
        elif (al_num_eq(op, 15) or al_num_eq(op, 16)):
            return xa_be_x64_dcl_scan(r1, cold_first, seen_m, map_put(bad_m, nth(2, ins), True), cjmp_m, cand_m)
        elif (al_num_eq(op, 8) or al_num_eq(op, 9) or al_num_eq(op, 17) or al_num_eq(op, 47)):
            return xa_be_x64_dcl_scan(r1, cold_first, seen_m, map_put(bad_m, head(tail(ins)), True), cjmp_m, cand_m)
        elif (al_num_eq(op, 1) and pairp(r1) and al_num_eq(head(head(r1)), 0) and pairp(tail(r1))):
            r = nth(1, ins)
            s = nth(2, ins)
            lbl = head(tail(head(r1)))
            ld = head(tail(r1))
            if ((not al_num_eq(r, s)) and
                (not al_num_eq(r, 4)) and
                (not al_num_eq(r, 5)) and
                (not al_num_eq(s, 4)) and
                (not al_num_eq(s, 5)) and
                al_truthy(xa_be_x64_peep_local_lbl_p(lbl)) and
                (not al_equal(head(r1), cold_first)) and
                (not al_equal(lbl, cold_first)) and
                al_truthy(xa_be_x64_dcl_sib_load_p(ld, r))):
                return xa_be_x64_dcl_scan(r1, cold_first, seen_m, (map_put(bad_m, lbl, True) if (lbl in cand_m) else bad_m), cjmp_m, map_put(cand_m, lbl, ld))
            else:
                return xa_be_x64_dcl_scan(r1, cold_first, seen_m, bad_m, cjmp_m, cand_m)
        else:
            return xa_be_x64_dcl_scan(r1, cold_first, seen_m, bad_m, cjmp_m, cand_m)

# Build `lbl -> (ld . fresh-lbl)` map using module-unique `.Ldcl_<lbl>` names for 1..2 backward stub returns.
# local
def xa_be_x64_dcl_keep(ks, bad_m, cjmp_m, cand_m, keep_m):
    if (ks is None):
        return keep_m
    else:
        lbl = head(ks)
        cnt = (cjmp_m.get(lbl) if (lbl in cjmp_m) else 0)
        if ((not (lbl in bad_m)) and (cnt >= 1) and (cnt <= 2)):
            return xa_be_x64_dcl_keep(tail(ks), bad_m, cjmp_m, cand_m, map_put(keep_m, lbl, cons(cand_m.get(lbl), (".Ldcl_" + str(lbl)))))
        else:
            return xa_be_x64_dcl_keep(tail(ks), bad_m, cjmp_m, cand_m, keep_m)

# Rewrite `(0 L); ld` to `ld; (0 L_new)`, `(7 L)` to `ld; (7 L_new)`, and `(5/6 cc L); (7 L_err)` to
# `(5 !cc L_err); ld; (7 L_new)`, widening short branches (6 -> 5, 8 -> 7) so added bytes stay within rel32 range.
# local
def xa_be_x64_dcl_rw(xs, keep_m, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        op = head(ins)
        r1 = tail(xs)
        if (al_num_eq(op, 0) and
            (head(tail(ins)) in keep_m) and
            pairp(r1) and
            al_equal(head(r1), head(keep_m.get(head(tail(ins)))))):
            ent = keep_m.get(head(tail(ins)))
            return xa_be_x64_dcl_rw(tail(r1), keep_m, cons([0, tail(ent)], cons(head(ent), acc)))
        elif (al_num_eq(op, 7) and (head(tail(ins)) in keep_m)):
            ent = keep_m.get(head(tail(ins)))
            return xa_be_x64_dcl_rw(r1, keep_m, cons([7, tail(ent)], cons(head(ent), acc)))
        elif ((al_num_eq(op, 5) or al_num_eq(op, 6)) and
            (nth(2, ins) in keep_m) and
            pairp(r1) and
            al_num_eq(head(head(r1)), 7)):
            ent = keep_m.get(nth(2, ins))
            inv = [5, xa_be_x64_invert_cc(nth(1, ins)), head(tail(head(r1)))]
            return xa_be_x64_dcl_rw(tail(r1), keep_m, cons([7, tail(ent)], cons(head(ent), cons(inv, acc))))
        elif al_num_eq(op, 6):
            return xa_be_x64_dcl_rw(r1, keep_m, cons([5, nth(1, ins), nth(2, ins)], acc))
        elif al_num_eq(op, 8):
            return xa_be_x64_dcl_rw(r1, keep_m, cons([7, head(tail(ins))], acc))
        else:
            return xa_be_x64_dcl_rw(r1, keep_m, cons(ins, acc))

# Update `ref-m` by replacing each duplicated cold-join label with its fresh post-load label.
# local
def xa_be_x64_dcl_refs(ks, keep_m, ref_m):
    if ((ks is None) or (not mapp(ref_m))):
        return ref_m
    else:
        lbl = head(ks)
        return xa_be_x64_dcl_refs(tail(ks), keep_m, map_put(map_del(ref_m, lbl), tail(keep_m.get(lbl)), True))

# Duplicate a single hot-path SIB load into 1..2 cold stub return edges so hot `(1 r s); (0 L); ld(r)` fuses to `ld(s)`.
# Returns `(new-ir . new-ref-m)`.
def xa_be_x64_lv_dup_cold_load(ir_list, ref_m, cold_first):
    if ((ir_list is None) or (ref_m is None)):
        return cons(ir_list, ref_m)
    else:
        sc = xa_be_x64_dcl_scan(ir_list, cold_first, {}, {}, {}, {})
        if ((sc is None) or al_num_eq(al_len(sc[2]), 0)):
            return cons(ir_list, ref_m)
        else:
            km = xa_be_x64_dcl_keep(map_keys(sc[2]), sc[0], sc[1], sc[2], {})
            if al_num_eq(al_len(km), 0):
                return cons(ir_list, ref_m)
            else:
                return cons(xa_be_x64_dcl_rw(ir_list, km, None), xa_be_x64_dcl_refs(map_keys(km), km, ref_m))

# Return `(gc-lo . init-bad-m)` from the function prologue (`push rbp; mov rbp, rsp; push N`), seeding `init-bad-m`
# with NHR `r12`/`r13` save slots for `0x5A5A5A__` headers, or nil (fail-closed) when no canonical prologue is found.
# local
def xa_be_x64_lv_pro_gc_lo(xs, lim):
    if ((xs is None) or (lim <= 0)):
        return None
    elif (al_equal(head(xs), [18, 5]) and
        pairp(tail(xs)) and
        al_equal(head(tail(xs)), [1, 5, 4]) and
        pairp(tail(tail(xs))) and
        al_num_eq(head(nth(2, xs)), 20) and
        numberp(head(tail(nth(2, xs))))):
        n = head(tail(nth(2, xs)))
        if ((n >= 1515870720) and (n <= 1515870975)):
            return cons(-8, xa_be_x64_dss_nhr_mark(n, {}))
        elif ((n >= 0) and (n <= 100000)):
            return cons(al_wrap((-8 - al_wrap((8 * n)))), {})
        else:
            return None
    else:
        return xa_be_x64_lv_pro_gc_lo(tail(xs), al_wrap((lim - 1)))

# Mark every 8-byte aligned offset overlapping `[off, off + w - 1]` in `bad-m`.
# local
def xa_be_x64_lv_mark_bad_span(off, w, bad_m):
    lo = (off & -8)
    hi = (al_wrap((off + al_wrap((w - 1)))) & -8)
    return xa_be_x64_lv_mark_bad_loop(lo, hi, bad_m)

# Tail-recursive range-fill helper for `xa-be-x64-lv-mark-bad-span`.
# local
def xa_be_x64_lv_mark_bad_loop(cur, hi, bad_m):
    if (cur > hi):
        return bad_m
    else:
        return xa_be_x64_lv_mark_bad_loop(al_wrap((cur + 8)), hi, map_put(bad_m, cur, True))

# Prescan `xs` for strictly block-local 1-to-1 store->single-load raw stack slots (`off < gc-lo`, `off >= safe-min`).
# Fails closed (returns nil) if `rbp` escapes into `[safe-min, gc-lo)` via `lea`, the frame header is written, or an
# unknown op touches `rbp`. Same-block aligned 8-byte `movsd` (`96`/`95`) scratch uses on `tmp0..tmp3` stay block-local
# without poisoning GPR emergency-scratch elimination on that slot.
# local
def xa_be_x64_lv_ls_scan(xs, gc_lo, safe_min, defd_m, read_m, bad_m):
    if (xs is None):
        return xa_be_x64_lv_ls_filter(map_keys(read_m), bad_m, {})
    else:
        ins = head(xs)
        op = head(ins)
        r1 = tail(xs)
        if (al_num_eq(op, 0) or
            al_num_eq(op, 5) or
            al_num_eq(op, 6) or
            al_num_eq(op, 7) or
            al_num_eq(op, 8) or
            al_num_eq(op, 9) or
            al_num_eq(op, 21) or
            al_num_eq(op, 59) or
            al_num_eq(op, 60)):
            return xa_be_x64_lv_ls_scan(r1, gc_lo, safe_min, {}, read_m, bad_m)
        elif (al_num_eq(op, 3) and al_num_eq(nth(1, ins), 5)):
            off = nth(2, ins)
            if ((off <= -1) and (off >= -15)):
                return None
            elif ((off < gc_lo) and (off >= safe_min) and al_num_eq((off & 7), 0) and (not (off in bad_m))):
                return xa_be_x64_lv_ls_scan(r1, gc_lo, safe_min, map_put(defd_m, off, sym("gpr")), read_m, bad_m)
            else:
                return xa_be_x64_lv_ls_scan(r1, gc_lo, safe_min, defd_m, read_m, xa_be_x64_lv_mark_bad_span(off, 8, bad_m))
        elif (al_num_eq(op, 2) and al_num_eq(nth(2, ins), 5)):
            off = nth(3, ins)
            if ((off < gc_lo) and
                (off >= safe_min) and
                al_num_eq((off & 7), 0) and
                al_eq(defd_m.get(off), sym("gpr")) and
                (not (off in bad_m))):
                return xa_be_x64_lv_ls_scan(r1, gc_lo, safe_min, map_del(defd_m, off), map_put(read_m, off, True), bad_m)
            else:
                return xa_be_x64_lv_ls_scan(r1, gc_lo, safe_min, map_del(defd_m, off), read_m, xa_be_x64_lv_mark_bad_span(off, 8, bad_m))
        elif (al_num_eq(op, 96) and al_num_eq(nth(1, ins), 5)):
            off = nth(2, ins)
            if ((off <= -1) and (off >= -15)):
                return None
            elif ((off < gc_lo) and (off >= safe_min) and al_num_eq((off & 7), 0) and (not (off in bad_m))):
                return xa_be_x64_lv_ls_scan(r1, gc_lo, safe_min, map_put(defd_m, off, sym("xmm")), read_m, bad_m)
            else:
                return xa_be_x64_lv_ls_scan(r1, gc_lo, safe_min, defd_m, read_m, xa_be_x64_lv_mark_bad_span(off, 8, bad_m))
        elif (al_num_eq(op, 95) and al_num_eq(nth(2, ins), 5)):
            off = nth(3, ins)
            if ((off < gc_lo) and
                (off >= safe_min) and
                al_num_eq((off & 7), 0) and
                al_eq(defd_m.get(off), sym("xmm")) and
                (not (off in bad_m))):
                return xa_be_x64_lv_ls_scan(r1, gc_lo, safe_min, map_del(defd_m, off), read_m, bad_m)
            else:
                return xa_be_x64_lv_ls_scan(r1, gc_lo, safe_min, map_del(defd_m, off), read_m, xa_be_x64_lv_mark_bad_span(off, 8, bad_m))
        elif (al_num_eq(op, 14) and al_num_eq(nth(2, ins), 5)):
            off = nth(3, ins)
            if ((off >= gc_lo) or (off < safe_min)):
                return xa_be_x64_lv_ls_scan(r1, gc_lo, safe_min, defd_m, read_m, bad_m)
            else:
                return None
        elif (al_num_eq(op, 148) and (al_num_eq(nth(2, ins), 5) or al_num_eq(nth(3, ins), 5))):
            return None
        elif (al_equal(ins, [18, 5]) or
            al_equal(ins, [19, 5]) or
            al_equal(ins, [1, 5, 4]) or
            al_equal(ins, [1, 4, 5])):
            return xa_be_x64_lv_ls_scan(r1, gc_lo, safe_min, defd_m, read_m, bad_m)
        elif ((al_num_eq(op, 38) or
                al_num_eq(op, 135) or
                al_num_eq(op, 143) or
                al_num_eq(op, 245) or
                al_num_eq(op, 261)) and
            al_num_eq(nth(2, ins), 5)):
            return xa_be_x64_lv_ls_scan(r1, gc_lo, safe_min, defd_m, read_m, xa_be_x64_lv_mark_bad_span(nth(3, ins), 8, bad_m))
        elif ((al_num_eq(op, 39) or al_num_eq(op, 136) or al_num_eq(op, 142) or al_num_eq(op, 144)) and
            al_num_eq(nth(1, ins), 5)):
            off = nth(2, ins)
            if ((off <= -1) and (off >= -15)):
                return None
            else:
                return xa_be_x64_lv_ls_scan(r1, gc_lo, safe_min, defd_m, read_m, xa_be_x64_lv_mark_bad_span(off, 8, bad_m))
        elif ((al_num_eq(op, 81) or
                al_num_eq(op, 97) or
                al_num_eq(op, 106) or
                al_num_eq(op, 111) or
                al_num_eq(op, 114) or
                al_num_eq(op, 121) or
                al_num_eq(op, 126) or
                al_num_eq(op, 127) or
                al_num_eq(op, 134) or
                al_num_eq(op, 171)) and
            al_num_eq(nth(2, ins), 5)):
            return xa_be_x64_lv_ls_scan(r1, gc_lo, safe_min, defd_m, read_m, xa_be_x64_lv_mark_bad_span(nth(3, ins), 32, bad_m))
        elif ((al_num_eq(op, 98) or
                al_num_eq(op, 107) or
                al_num_eq(op, 115) or
                al_num_eq(op, 122) or
                al_num_eq(op, 128) or
                al_num_eq(op, 151)) and
            al_num_eq(nth(1, ins), 5)):
            off = nth(2, ins)
            if ((off <= -1) and (off >= -39)):
                return None
            else:
                return xa_be_x64_lv_ls_scan(r1, gc_lo, safe_min, defd_m, read_m, xa_be_x64_lv_mark_bad_span(off, 32, bad_m))
        elif ((al_num_eq(op, 40) or
                al_num_eq(op, 42) or
                al_num_eq(op, 44) or
                al_num_eq(op, 120) or
                al_num_eq(op, 187) or
                al_num_eq(op, 246) or
                al_num_eq(op, 247) or
                al_num_eq(op, 196) or
                al_num_eq(op, 197) or
                al_num_eq(op, 210)) and
            (al_num_eq(nth(2, ins), 5) or al_num_eq(nth(3, ins), 5))):
            return None
        elif ((al_num_eq(op, 41) or
                al_num_eq(op, 43) or
                al_num_eq(op, 45) or
                al_num_eq(op, 188) or
                al_num_eq(op, 190) or
                al_num_eq(op, 211) or
                al_num_eq(op, 248)) and
            (al_num_eq(nth(1, ins), 5) or al_num_eq(nth(2, ins), 5))):
            return None
        elif ((not al_num_eq((xa_be_x64_lv_step(ins, 0, None, None, None, 0) & 32), 0)) or
            al_num_eq((xa_be_x64_lv_step(ins, 131071, None, None, None, 65535) & 32), 0)):
            return None
        else:
            return xa_be_x64_lv_ls_scan(r1, gc_lo, safe_min, defd_m, read_m, bad_m)

# True when block-local raw slot `off` is never read in the remaining block suffix `xs` before overwrite or segment end.
def xa_be_x64_lv_local_slot_dead_p(xs, off):
    if (xs is None):
        return True
    else:
        x = head(xs)
        op = head(x)
        if ((al_num_eq(op, 2) or al_num_eq(op, 95)) and
            al_num_eq(nth(2, x), 5) and
            al_num_eq(nth(3, x), off)):
            return None
        elif ((al_num_eq(op, 3) or al_num_eq(op, 96)) and
            al_num_eq(nth(1, x), 5) and
            al_num_eq(nth(2, x), off)):
            return True
        elif (al_num_eq(op, 0) or
            al_num_eq(op, 5) or
            al_num_eq(op, 6) or
            al_num_eq(op, 7) or
            al_num_eq(op, 8) or
            al_num_eq(op, 9) or
            al_num_eq(op, 21) or
            al_num_eq(op, 59) or
            al_num_eq(op, 60)):
            return True
        else:
            return xa_be_x64_lv_local_slot_dead_p(tail(xs), off)

# Keep only offsets in `ks` absent from `bad-m` (returning nil when none qualify).
# local
def xa_be_x64_lv_ls_filter(ks, bad_m, acc):
    if (ks is None):
        if al_num_eq(al_len(acc), 0):
            return None
        else:
            return acc
    else:
        return xa_be_x64_lv_ls_filter(tail(ks), bad_m, (acc if (head(ks) in bad_m) else map_put(acc, head(ks), True)))

# Compute the map of strictly block-local 1-to-1 raw scratch slots for `ir-list`, or nil when none exist.
def xa_be_x64_lv_local_slots(ir_list, safe_slot_min):
    if ((safe_slot_min is None) or (safe_slot_min >= 0) or (ir_list is None)):
        return None
    else:
        pro = xa_be_x64_lv_pro_gc_lo(ir_list, 16)
        if ((pro is None) or (head(pro) >= 0)):
            return None
        else:
            return xa_be_x64_lv_ls_scan(ir_list, head(pro), safe_slot_min, {}, {}, tail(pro))

# True when `r` is one of the 8 SysV caller-saved scratch GPRs (`rax, rcx, rdx, rsi, rdi, r8, r9, r10`).
def xa_be_x64_lv_caller_gpr_p(r):
    return (
        al_bool(al_num_eq(r, 0)) or
        (
            al_bool(al_num_eq(r, 1)) or
            (
                al_bool(al_num_eq(r, 2)) or
                (
                    al_bool(al_num_eq(r, 6)) or
                    (
                        al_bool(al_num_eq(r, 7)) or
                        (al_bool(al_num_eq(r, 8)) or (al_bool(al_num_eq(r, 9)) or al_bool(al_num_eq(r, 10))))
                    )
                )
            )
        )
    )

# True when `ins` unconditionally overwrites `r` without reading `r`'s prior value.
# local
def xa_be_x64_lv_ovw_no_read_p(ins, r):
    __xar_case_k = head(ins)
    if al_equal(__xar_case_k, 4) or al_equal(__xar_case_k, 16):
        return al_bool(al_num_eq(nth(1, ins), r))
    elif al_equal(__xar_case_k, 1) or al_equal(__xar_case_k, 2) or al_equal(__xar_case_k, 14) or al_equal(__xar_case_k, 38) or al_equal(__xar_case_k, 56) or al_equal(__xar_case_k, 135) or al_equal(__xar_case_k, 143) or al_equal(__xar_case_k, 189) or al_equal(__xar_case_k, 245) or al_equal(__xar_case_k, 261):
        return (al_bool(al_num_eq(nth(1, ins), r)) and al_bool((not al_num_eq(nth(2, ins), r))))
    elif al_equal(__xar_case_k, 40) or al_equal(__xar_case_k, 42) or al_equal(__xar_case_k, 44) or al_equal(__xar_case_k, 120) or al_equal(__xar_case_k, 148) or al_equal(__xar_case_k, 187) or al_equal(__xar_case_k, 246) or al_equal(__xar_case_k, 247):
        return (
            al_bool(al_num_eq(nth(1, ins), r)) and
            (al_bool((not al_num_eq(nth(2, ins), r))) and al_bool((not al_num_eq(nth(3, ins), r))))
        )
    elif al_equal(__xar_case_k, 77):
        return (al_bool(al_num_eq(nth(1, ins), r)) and al_bool((not al_num_eq(nth(2, ins), r))))
    elif al_equal(__xar_case_k, 145):
        return (al_bool(al_num_eq(nth(2, ins), r)) and al_bool((not al_num_eq(nth(3, ins), r))))
    elif al_equal(__xar_case_k, 163):
        return (al_bool(al_num_eq(nth(1, ins), r)) and al_bool(al_num_eq(nth(2, ins), r)))
    else:
        return None

# Return the GPR read/write bitmask of an explicit-operand instruction safe for emergency-scratch register renaming
# away from `[rbp+off]`, or -1 if disallowed. Excludes `op 15` (`lea rip`) to preserve MIR label-escape invariants.
# local
def xa_be_x64_lv_emg_rw_mask(ins, off):
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, 1) or al_equal(__xar_case_k, 22) or al_equal(__xar_case_k, 23) or al_equal(__xar_case_k, 24) or al_equal(__xar_case_k, 25) or al_equal(__xar_case_k, 26) or al_equal(__xar_case_k, 27) or al_equal(__xar_case_k, 28) or al_equal(__xar_case_k, 263) or al_equal(__xar_case_k, 37) or al_equal(__xar_case_k, 56) or al_equal(__xar_case_k, 77) or al_equal(__xar_case_k, 163) or al_equal(__xar_case_k, 189):
        return (al_wrap((1 << (nth(1, ins) & 63))) | al_wrap((1 << (nth(2, ins) & 63))))
    elif al_equal(__xar_case_k, 4) or al_equal(__xar_case_k, 10) or al_equal(__xar_case_k, 11) or al_equal(__xar_case_k, 12) or al_equal(__xar_case_k, 16) or al_equal(__xar_case_k, 31) or al_equal(__xar_case_k, 32) or al_equal(__xar_case_k, 33) or al_equal(__xar_case_k, 34) or al_equal(__xar_case_k, 35) or al_equal(__xar_case_k, 36) or al_equal(__xar_case_k, 61) or al_equal(__xar_case_k, 62) or al_equal(__xar_case_k, 141):
        return al_wrap((1 << (nth(1, ins) & 63)))
    elif al_equal(__xar_case_k, 140):
        return al_wrap((1 << (nth(2, ins) & 63)))
    elif al_equal(__xar_case_k, 145):
        return (al_wrap((1 << (nth(2, ins) & 63))) | al_wrap((1 << (nth(3, ins) & 63))))
    elif al_equal(__xar_case_k, 2) or al_equal(__xar_case_k, 38) or al_equal(__xar_case_k, 135) or al_equal(__xar_case_k, 143) or al_equal(__xar_case_k, 245) or al_equal(__xar_case_k, 261):
        if (al_num_eq(nth(2, ins), 5) and
            (nth(3, ins) <= al_wrap((off + 7))) and
            (nth(3, ins) >= al_wrap((off - 7)))):
            return -1
        else:
            return (al_wrap((1 << (nth(1, ins) & 63))) | al_wrap((1 << (nth(2, ins) & 63))))
    elif al_equal(__xar_case_k, 14):
        if al_num_eq(nth(2, ins), 5):
            return -1
        else:
            return (al_wrap((1 << (nth(1, ins) & 63))) | al_wrap((1 << (nth(2, ins) & 63))))
    elif al_equal(__xar_case_k, 3) or al_equal(__xar_case_k, 39) or al_equal(__xar_case_k, 136) or al_equal(__xar_case_k, 144):
        if (al_num_eq(nth(1, ins), 5) and
            (nth(2, ins) <= al_wrap((off + 7))) and
            (nth(2, ins) >= al_wrap((off - 7)))):
            return -1
        else:
            return (al_wrap((1 << (nth(1, ins) & 63))) | al_wrap((1 << (nth(3, ins) & 63))))
    elif al_equal(__xar_case_k, 142):
        if (al_num_eq(nth(1, ins), 5) and
            (nth(2, ins) <= al_wrap((off + 7))) and
            (nth(2, ins) >= al_wrap((off - 7)))):
            return -1
        else:
            return al_wrap((1 << (nth(1, ins) & 63)))
    elif al_equal(__xar_case_k, 40) or al_equal(__xar_case_k, 42) or al_equal(__xar_case_k, 44) or al_equal(__xar_case_k, 120) or al_equal(__xar_case_k, 148) or al_equal(__xar_case_k, 187) or al_equal(__xar_case_k, 246) or al_equal(__xar_case_k, 247):
        if (al_num_eq(nth(2, ins), 5) or al_num_eq(nth(3, ins), 5)):
            return -1
        else:
            return (al_wrap((1 << (nth(1, ins) & 63))) | (al_wrap((1 << (nth(2, ins) & 63))) | al_wrap((1 << (nth(3, ins) & 63)))))
    elif al_equal(__xar_case_k, 41) or al_equal(__xar_case_k, 43) or al_equal(__xar_case_k, 45) or al_equal(__xar_case_k, 188) or al_equal(__xar_case_k, 248):
        if (al_num_eq(nth(1, ins), 5) or al_num_eq(nth(2, ins), 5)):
            return -1
        else:
            return (al_wrap((1 << (nth(1, ins) & 63))) | (al_wrap((1 << (nth(2, ins) & 63))) | al_wrap((1 << (nth(3, ins) & 63)))))
    else:
        return -1

# Substitute GPR `r` with caller-saved GPR `f` in an instruction approved by `xa-be-x64-lv-emg-rw-mask`.
# local
def xa_be_x64_lv_emg_sub_ins(ins, r, f):
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, 4) or al_equal(__xar_case_k, 10) or al_equal(__xar_case_k, 11) or al_equal(__xar_case_k, 12) or al_equal(__xar_case_k, 15) or al_equal(__xar_case_k, 16) or al_equal(__xar_case_k, 31) or al_equal(__xar_case_k, 32) or al_equal(__xar_case_k, 33) or al_equal(__xar_case_k, 34) or al_equal(__xar_case_k, 35) or al_equal(__xar_case_k, 36) or al_equal(__xar_case_k, 61) or al_equal(__xar_case_k, 62) or al_equal(__xar_case_k, 141):
        if al_num_eq(nth(1, ins), r):
            return cons(op, cons(f, tail(tail(ins))))
        else:
            return ins
    elif al_equal(__xar_case_k, 140):
        if al_num_eq(nth(2, ins), r):
            return [140, nth(1, ins), f]
        else:
            return ins
    elif al_equal(__xar_case_k, 1) or al_equal(__xar_case_k, 22) or al_equal(__xar_case_k, 23) or al_equal(__xar_case_k, 24) or al_equal(__xar_case_k, 25) or al_equal(__xar_case_k, 26) or al_equal(__xar_case_k, 27) or al_equal(__xar_case_k, 28) or al_equal(__xar_case_k, 263) or al_equal(__xar_case_k, 37) or al_equal(__xar_case_k, 56) or al_equal(__xar_case_k, 163) or al_equal(__xar_case_k, 189):
        a = nth(1, ins)
        b = nth(2, ins)
        if (al_num_eq(a, r) or al_num_eq(b, r)):
            return [op, (f if al_num_eq(a, r) else a), (f if al_num_eq(b, r) else b)]
        else:
            return ins
    elif al_equal(__xar_case_k, 2) or al_equal(__xar_case_k, 14) or al_equal(__xar_case_k, 38) or al_equal(__xar_case_k, 77) or al_equal(__xar_case_k, 135) or al_equal(__xar_case_k, 143) or al_equal(__xar_case_k, 245) or al_equal(__xar_case_k, 261):
        a = nth(1, ins)
        b = nth(2, ins)
        if (al_num_eq(a, r) or al_num_eq(b, r)):
            return [op, (f if al_num_eq(a, r) else a), (f if al_num_eq(b, r) else b), nth(3, ins)]
        else:
            return ins
    elif al_equal(__xar_case_k, 3) or al_equal(__xar_case_k, 39) or al_equal(__xar_case_k, 136) or al_equal(__xar_case_k, 144):
        a = nth(1, ins)
        c = nth(3, ins)
        if (al_num_eq(a, r) or al_num_eq(c, r)):
            return [op, (f if al_num_eq(a, r) else a), nth(2, ins), (f if al_num_eq(c, r) else c)]
        else:
            return ins
    elif al_equal(__xar_case_k, 142):
        if al_num_eq(nth(1, ins), r):
            return [142, f, nth(2, ins), nth(3, ins)]
        else:
            return ins
    elif al_equal(__xar_case_k, 145):
        a = nth(2, ins)
        b = nth(3, ins)
        if (al_num_eq(a, r) or al_num_eq(b, r)):
            return [145, nth(1, ins), (f if al_num_eq(a, r) else a), (f if al_num_eq(b, r) else b)]
        else:
            return ins
    elif al_equal(__xar_case_k, 40) or al_equal(__xar_case_k, 41) or al_equal(__xar_case_k, 42) or al_equal(__xar_case_k, 43) or al_equal(__xar_case_k, 44) or al_equal(__xar_case_k, 45) or al_equal(__xar_case_k, 120) or al_equal(__xar_case_k, 187) or al_equal(__xar_case_k, 188) or al_equal(__xar_case_k, 246) or al_equal(__xar_case_k, 247) or al_equal(__xar_case_k, 248):
        a = nth(1, ins)
        b = nth(2, ins)
        c = nth(3, ins)
        if (al_num_eq(a, r) or al_num_eq(b, r) or al_num_eq(c, r)):
            na = (f if al_num_eq(a, r) else a)
            nb = (f if al_num_eq(b, r) else b)
            nc = (f if al_num_eq(c, r) else c)
            t4 = tail(tail(tail(tail(ins))))
            if pairp(t4):
                return [op, na, nb, nc, head(t4)]
            else:
                return [op, na, nb, nc]
        else:
            return ins
    elif al_equal(__xar_case_k, 148):
        a = nth(1, ins)
        b = nth(2, ins)
        c = nth(3, ins)
        if (al_num_eq(a, r) or al_num_eq(b, r) or al_num_eq(c, r)):
            return [
                148,
                (f if al_num_eq(a, r) else a),
                (f if al_num_eq(b, r) else b),
                (f if al_num_eq(c, r) else c),
                nth(4, ins),
                nth(5, ins)
            ]
        else:
            return ins
    else:
        return ins

# Map `xa-be-x64-lv-emg-sub-ins` across forward list `xs`, building reversed `acc`.
# local
def xa_be_x64_lv_emg_sub_list(xs, r, f, acc):
    if (xs is None):
        return acc
    else:
        return xa_be_x64_lv_emg_sub_list(tail(xs), r, f, cons(xa_be_x64_lv_emg_sub_ins(head(xs), r, f), acc))

# Union of `xa-be-x64-lv-emg-rw-mask` over `xs`.
# local
def xa_be_x64_lv_emg_rw_all(xs, off, acc):
    if (xs is None):
        return acc
    else:
        return xa_be_x64_lv_emg_rw_all(tail(xs), off, (acc | xa_be_x64_lv_emg_rw_mask(head(xs), off)))

# Scan up to `steps` straight-line instructions after `(3 5 off r)` for its matching reload `(2 r 5 off)`.
# Returns `(list mid-fwd l-reload tail-o tail-l rw-all)` or nil.
# local
def xa_be_x64_lv_emg_find(xs, ls, off, r, steps, rw_acc, mid_rev):
    if ((xs is None) or (steps <= 0)):
        return None
    else:
        x = head(xs)
        lx = head(ls)
        if (al_num_eq(head(x), 2) and
            al_num_eq(nth(1, x), r) and
            al_num_eq(nth(2, x), 5) and
            al_num_eq(nth(3, x), off)):
            if (mid_rev is None):
                return None
            else:
                return [reverse(mid_rev), lx, tail(xs), tail(ls), rw_acc]
        else:
            rw = xa_be_x64_lv_emg_rw_mask(x, off)
            if (rw < 0):
                return None
            else:
                return xa_be_x64_lv_emg_find(tail(xs), tail(ls), off, r, al_wrap((steps - 1)), (rw_acc | rw), cons(x, mid_rev))

# Eliminate a block-local emergency scratch save/restore `(3 5 off r) <mid> (2 r 5 off)` using a dead caller-saved GPR.
# Returns `(list nlive new-out new-lives)` or nil.
def xa_be_x64_lv_elim_emg_sc(ins, out, out_lives, local_slot_m, lbl_to_bid, live_in_m, call_arity_m, ret_mask):
    off = nth(2, ins)
    r = nth(3, ins)
    if ((local_slot_m is None) or
        (not al_num_eq(nth(1, ins), 5)) or
        (not al_truthy(xa_be_x64_lv_caller_gpr_p(r))) or
        (not (off in local_slot_m))):
        return None
    else:
        hit = xa_be_x64_lv_emg_find(out, out_lives, off, r, 8, 0, None)
        if (hit is None):
            return None
        else:
            mid = nth(0, hit)
            l_rel = nth(1, hit)
            tail_o = nth(2, hit)
            tail_l = nth(3, hit)
            rw_all = nth(4, hit)
            m0 = head(mid)
            m_tail = tail(mid)
            busy_gen = ((l_rel | rw_all) | al_wrap((1 << (r & 63))))
            rew_rev = (xa_be_x64_lv_emg_sub_list(m_tail, r, nth(2, m0), None) if (al_num_eq(head(m0), 1) and
                al_num_eq(nth(1, m0), r) and
                (not al_num_eq(nth(2, m0), r)) and
                al_truthy(xa_be_x64_lv_caller_gpr_p(nth(2, m0))) and
                al_num_eq(((l_rel | xa_be_x64_lv_emg_rw_all(m_tail, off, 0)) & al_wrap((1 << (nth(2, m0) & 63)))), 0)) else ((
                lambda m1:
                    (lambda s: xa_be_x64_lv_emg_sub_list(tail(m_tail), r, s, [[head(m1), s, 11]]))(nth(2, m1))
            )(head(m_tail)) if (al_num_eq(head(m0), 1) and
                al_num_eq(nth(1, m0), r) and
                al_num_eq(nth(2, m0), 11) and
                pairp(m_tail) and
                al_truthy((
                    lambda m1:
                        (
                            (
                                (
                                    (
                                        (
                                            al_bool(al_num_eq(((l_rel | xa_be_x64_lv_emg_rw_all(tail(m_tail), off, 0)) & al_wrap((1 << (nth(2, m1) & 63)))), 0))
                                            if al_truthy(xa_be_x64_lv_caller_gpr_p(nth(2, m1)))
                                            else None
                                        )
                                        if (not al_num_eq(nth(2, m1), 11))
                                        else None
                                    )
                                    if (not al_num_eq(nth(2, m1), r))
                                    else None
                                )
                                if al_num_eq(nth(1, m1), r)
                                else None
                            )
                            if al_truthy((lambda __xar_k: (True if al_equal(__xar_k, 23) or al_equal(__xar_k, 25) or al_equal(__xar_k, 26) or al_equal(__xar_k, 27) or al_equal(__xar_k, 37) else None))(head(m1)))
                            else None
                        )
                )(head(m_tail)))) else ((
                lambda f:
                    (None if (f < 0) else xa_be_x64_lv_emg_sub_list(mid, r, f, None))
            )(xa_be_x64_lv_pick_free_sc(-1, busy_gen, [10, 1, 2, 6, 7, 8, 9, 0])) if al_truthy(xa_be_x64_lv_ovw_no_read_p(m0, r)) else None)))
            if (rew_rev is None):
                return None
            else:
                return xa_be_x64_lv_prepend_rewritten(
                    rew_rev,
                    l_rel,
                    tail_o,
                    tail_l,
                    lbl_to_bid,
                    live_in_m,
                    call_arity_m,
                    ret_mask
                )

# Fold `(4 s imm32)` + `(22/23/24/25/26/27 dst s)` into immediate ALU/cmp, or `(4 s imm32)` + `(3 5 off s)`
# into `(142 5 off imm32)` (`movq $imm32, off(%rbp)`) when `s` is dead in `l0`.
def xa_be_x64_lv_fold_imm_alu(ins, rem, o0, l0, out, out_lives, lbl_to_bid, live_in_m, call_arity_m, ret_mask):
    s = nth(1, ins)
    imm = nth(2, ins)
    o0_op = head(o0)
    nop = (lambda __xar_k: (10 if al_equal(__xar_k, 22) else (11 if al_equal(__xar_k, 23) else (12 if al_equal(__xar_k, 24) else (32 if al_equal(__xar_k, 25) else (31 if al_equal(__xar_k, 26) else (33 if al_equal(__xar_k, 27) else 0)))))))(o0_op)
    if ((nop > 0) and
        numberp(imm) and
        al_truthy(xa_be_x64_i32_fits(imm)) and
        (not al_num_eq(s, 4)) and
        (not al_num_eq(s, 5)) and
        al_num_eq(nth(2, o0), s) and
        (not al_num_eq(nth(1, o0), s)) and
        (not al_num_eq(nth(1, o0), 4)) and
        (not al_num_eq(nth(1, o0), 5)) and
        al_num_eq((l0 & al_wrap((1 << (s & 63)))), 0)):
        nins = [nop, nth(1, o0), imm]
        nlive = xa_be_x64_lv_step(nins, l0, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
        return [rem, nlive, cons(nins, tail(out)), cons(l0, tail(out_lives))]
    elif (al_num_eq(o0_op, 3) and
        al_num_eq(nth(1, o0), 5) and
        al_num_eq(nth(3, o0), s) and
        numberp(imm) and
        al_truthy(xa_be_x64_i32_fits(imm)) and
        (not al_num_eq(s, 4)) and
        (not al_num_eq(s, 5)) and
        al_num_eq((l0 & al_wrap((1 << (s & 63)))), 0)):
        nins = [142, 5, nth(2, o0), imm]
        nlive = xa_be_x64_lv_step(nins, l0, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
        return [rem, nlive, cons(nins, tail(out)), cons(l0, tail(out_lives))]
    else:
        return None

# True when `o0` is a narrow store whose value register is `dst` (not base/idx) and width `<= w`.
# local
def xa_be_x64_lv_sext_store_sub(w, dst, src, o0):
    xop = head(o0)
    if ((al_num_eq(xop, 39) or
            (al_num_eq(xop, 144) and (w >= 16)) or
            (al_num_eq(xop, 136) and (w >= 32))) and
        al_num_eq(nth(3, o0), dst) and
        (not al_num_eq(nth(1, o0), dst))):
        return [xop, nth(1, o0), nth(2, o0), src]
    elif ((al_num_eq(xop, 41) or ((al_num_eq(xop, 43) or al_num_eq(xop, 248)) and (w >= 32))) and
        al_num_eq(nth(3, o0), dst) and
        (not al_num_eq(nth(1, o0), dst)) and
        (not al_num_eq(nth(2, o0), dst))):
        t4 = tail(tail(tail(tail(o0))))
        if pairp(t4):
            return [xop, nth(1, o0), nth(2, o0), src, head(t4)]
        else:
            return [xop, nth(1, o0), nth(2, o0), src]
    else:
        return None

# Drop `(145 w dst src)` (`movsx`, including `dst == src`) right before a narrow store consuming `dst` when `dst` dies.
def xa_be_x64_lv_fold_sext_store(ins, rem, o0, l0, out, out_lives, lbl_to_bid, live_in_m, call_arity_m, ret_mask):
    w = nth(1, ins)
    dst = nth(2, ins)
    src = nth(3, ins)
    if ((al_num_eq(w, 8) or al_num_eq(w, 16) or al_num_eq(w, 32)) and
        (not al_num_eq(dst, 4)) and
        (not al_num_eq(dst, 5)) and
        (not al_num_eq(src, 4)) and
        (not al_num_eq(src, 5)) and
        al_num_eq((l0 & al_wrap((1 << (dst & 63)))), 0)):
        nins = xa_be_x64_lv_sext_store_sub(w, dst, src, o0)
        if (nins is None):
            return None
        else:
            nlive = xa_be_x64_lv_step(nins, l0, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
            return [rem, nlive, cons(nins, tail(out)), cons(l0, tail(out_lives))]
    else:
        return None

# Unscale tagged-shift roundtrips right after a 32-bit or narrower load (`movslq`/`movl`/`movzbl`/`movzwl`):
# `(shl r 3; add/sub r 8*K; sar r 3)` -> `(add/sub r K)`, `(shl r 3; lea d [r+8*K]; sar d 3)` -> `(lea d [r+K])`,
# and `(mov s r; shl s 3; lea d [s+8*K]; sar d 3)` -> `(mov s r; shl s 3; lea d [r+K])`.
def xa_be_x64_lv_unscale_narrow(ins, rem, out, out_lives, lbl_to_bid, live_in_m, call_arity_m, ret_mask):
    r = nth(1, ins)
    if (al_num_eq(r, 4) or al_num_eq(r, 5) or (tail(out) is None) or (tail(tail(out)) is None)):
        return None
    else:
        o0 = nth(0, out)
        o1 = nth(1, out)
        o2 = nth(2, out)
        l1 = nth(1, out_lives)
        l2 = nth(2, out_lives)
        if (al_num_eq(head(o0), 34) and
            al_num_eq(nth(1, o0), r) and
            al_equal(nth(2, o0), 3) and
            (al_num_eq(head(o1), 11) or al_num_eq(head(o1), 12)) and
            al_num_eq(nth(1, o1), r) and
            numberp(nth(2, o1)) and
            al_num_eq((nth(2, o1) & 7), 0) and
            al_num_eq(head(o2), 36) and
            al_num_eq(nth(1, o2), r) and
            al_equal(nth(2, o2), 3) and
            al_num_eq((l2 & 65536), 0)):
            k = (nth(2, o1) >> 3)
            rev = ([ins] if al_num_eq(k, 0) else [[head(o1), r, k], ins])
            res = xa_be_x64_lv_prepend_rewritten(
                rev,
                l2,
                tail(tail(tail(out))),
                tail(tail(tail(out_lives))),
                lbl_to_bid,
                live_in_m,
                call_arity_m,
                ret_mask
            )
            return [rem, nth(0, res), nth(1, res), nth(2, res)]
        elif (al_num_eq(head(o0), 34) and
            al_num_eq(nth(1, o0), r) and
            al_equal(nth(2, o0), 3) and
            al_num_eq(head(o1), 14) and
            al_num_eq(nth(2, o1), r) and
            (not al_num_eq(nth(1, o1), 4)) and
            (not al_num_eq(nth(1, o1), 5)) and
            numberp(nth(3, o1)) and
            al_num_eq((nth(3, o1) & 7), 0) and
            (al_num_eq(nth(1, o1), r) or al_num_eq((l1 & al_wrap((1 << (r & 63)))), 0)) and
            al_num_eq(head(o2), 36) and
            al_num_eq(nth(1, o2), nth(1, o1)) and
            al_equal(nth(2, o2), 3) and
            al_num_eq((l2 & 65536), 0)):
            d = nth(1, o1)
            k = (nth(3, o1) >> 3)
            nlea = ((None if al_num_eq(d, r) else [1, d, r]) if al_num_eq(k, 0) else [14, d, r, k])
            rev = ([ins] if (nlea is None) else [nlea, ins])
            res = xa_be_x64_lv_prepend_rewritten(
                rev,
                l2,
                tail(tail(tail(out))),
                tail(tail(tail(out_lives))),
                lbl_to_bid,
                live_in_m,
                call_arity_m,
                ret_mask
            )
            return [rem, nth(0, res), nth(1, res), nth(2, res)]
        elif (pairp(tail(tail(tail(out)))) and
            al_num_eq(head(o0), 1) and
            al_num_eq(nth(2, o0), r) and
            (not al_num_eq(nth(1, o0), r)) and
            al_truthy((
                lambda s, o3, l3:
                    (
                        al_bool(al_num_eq(head(o1), 34)) and
                        (
                            al_bool(al_num_eq(nth(1, o1), s)) and
                            (
                                al_equal(nth(2, o1), 3) and
                                (
                                    al_bool(al_num_eq(head(o2), 14)) and
                                    (
                                        al_bool(al_num_eq(nth(2, o2), s)) and
                                        (
                                            al_bool((not al_num_eq(nth(1, o2), s))) and
                                            (
                                                al_bool((not al_num_eq(nth(1, o2), r))) and
                                                (
                                                    al_bool((not al_num_eq(nth(1, o2), 4))) and
                                                    (
                                                        al_bool((not al_num_eq(nth(1, o2), 5))) and
                                                        (
                                                            numberp(nth(3, o2)) and
                                                            (
                                                                al_bool(al_num_eq((nth(3, o2) & 7), 0)) and
                                                                (
                                                                    al_bool(al_num_eq(head(o3), 36)) and
                                                                    (
                                                                        al_bool(al_num_eq(nth(1, o3), nth(1, o2))) and
                                                                        (al_equal(nth(2, o3), 3) and al_bool(al_num_eq((l3 & 65536), 0)))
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
            )(nth(1, o0), nth(3, out), nth(3, out_lives)))):
            d = nth(1, o2)
            k = (nth(3, o2) >> 3)
            l3 = nth(3, out_lives)
            nlea = ([1, d, r] if al_num_eq(k, 0) else [14, d, r, k])
            rev = [nlea, o1, o0, ins]
            res = xa_be_x64_lv_prepend_rewritten(
                rev,
                l3,
                tail(tail(tail(tail(out)))),
                tail(tail(tail(tail(out_lives)))),
                lbl_to_bid,
                live_in_m,
                call_arity_m,
                ret_mask
            )
            return [rem, nth(0, res), nth(1, res), nth(2, res)]
        else:
            return None

# True when straight-line op `x` reads no hardware flags and touches no register in `r1-bit` (safe between `shl` pair).
# local
def xa_be_x64_lv_shl_mid_ok_p(x, r1_bit):
    op = head(x)
    return (
        (
            lambda rw:
                (al_bool((rw >= 0)) and al_bool(al_num_eq((rw & r1_bit), 0)))
        )(xa_be_x64_lv_emg_rw_mask(x, 1))
        if al_truthy((lambda __xar_k: (True if al_equal(__xar_k, 1) or al_equal(__xar_k, 2) or al_equal(__xar_k, 4) or al_equal(__xar_k, 11) or al_equal(__xar_k, 12) or al_equal(__xar_k, 14) or al_equal(__xar_k, 15) or al_equal(__xar_k, 16) or al_equal(__xar_k, 23) or al_equal(__xar_k, 24) or al_equal(__xar_k, 25) or al_equal(__xar_k, 26) or al_equal(__xar_k, 27) or al_equal(__xar_k, 31) or al_equal(__xar_k, 32) or al_equal(__xar_k, 33) or al_equal(__xar_k, 34) or al_equal(__xar_k, 35) or al_equal(__xar_k, 36) or al_equal(__xar_k, 37) or al_equal(__xar_k, 38) or al_equal(__xar_k, 40) or al_equal(__xar_k, 42) or al_equal(__xar_k, 44) or al_equal(__xar_k, 56) or al_equal(__xar_k, 120) or al_equal(__xar_k, 135) or al_equal(__xar_k, 143) or al_equal(__xar_k, 145) or al_equal(__xar_k, 148) or al_equal(__xar_k, 163) or al_equal(__xar_k, 187) or al_equal(__xar_k, 189) or al_equal(__xar_k, 245) or al_equal(__xar_k, 246) or al_equal(__xar_k, 247) or al_equal(__xar_k, 261) else None))(op))
        else None
    )

# Scan up to `steps` non-flag-reading ops past `(34 r1 k)` for `(34 r2 k); (25/26/27 d s)` combining `r1` and `r2`.
# local
def xa_be_x64_lv_shl_dist_scan(r1, k, r1_bit, xs, ls, steps, mid_rev):
    if ((xs is None) or (tail(xs) is None)):
        return None
    else:
        x = head(xs)
        x1 = head(tail(xs))
        l1 = head(tail(ls))
        if (al_num_eq(head(x), 34) and
            al_equal(nth(2, x), k) and
            (not al_num_eq(nth(1, x), r1)) and
            (not al_num_eq(nth(1, x), 4)) and
            (not al_num_eq(nth(1, x), 5)) and
            al_truthy((lambda __xar_k: (True if al_equal(__xar_k, 25) or al_equal(__xar_k, 26) or al_equal(__xar_k, 27) else None))(head(x1))) and
            al_truthy((
                lambda r2, d, s:
                    (
                        (
                            (al_bool(al_num_eq(d, r1)) and al_bool(al_num_eq(s, r2))) or
                            (al_bool(al_num_eq(d, r2)) and al_bool(al_num_eq(s, r1)))
                        ) and
                        (al_bool(al_num_eq((l1 & 65536), 0)) and al_bool(al_num_eq((l1 & al_wrap((1 << (s & 63)))), 0)))
                    )
            )(nth(1, x), nth(1, x1), nth(2, x1)))):
            return [cons([34, nth(1, x1), k], cons(x1, mid_rev)), l1, tail(tail(xs)), tail(tail(ls))]
        elif (steps <= 0):
            return None
        elif al_truthy(xa_be_x64_lv_shl_mid_ok_p(x, r1_bit)):
            return xa_be_x64_lv_shl_dist_scan(r1, k, r1_bit, tail(xs), tail(ls), al_wrap((steps - 1)), cons(x, mid_rev))
        else:
            return None

# Distribute `(shl r1 k) ... (shl r2 k); (or/and/xor d s)` into `... (or/and/xor d s); (shl d k)` when `s` and flags die,
# cascading once on the newly produced `(shl d k)` so 4-way bit-packed trees collapse to a single trailing shift.
def xa_be_x64_lv_fold_shl_dist(ins, rem, out, out_lives, lbl_to_bid, live_in_m, call_arity_m, ret_mask):
    r1 = nth(1, ins)
    k = nth(2, ins)
    if ((not numberp(k)) or (k < 1) or (k > 63) or al_num_eq(r1, 4) or al_num_eq(r1, 5)):
        return None
    else:
        hit = xa_be_x64_lv_shl_dist_scan(r1, k, al_wrap((1 << (r1 & 63))), out, out_lives, 12, None)
        if (hit is None):
            return None
        else:
            rev0 = nth(0, hit)
            d1 = nth(1, head(rev0))
            hit2 = xa_be_x64_lv_shl_dist_scan(d1, k, al_wrap((1 << (d1 & 63))), nth(2, hit), nth(3, hit), 12, None)
            res = (
                xa_be_x64_lv_prepend_rewritten(
                    rev0,
                    nth(1, hit),
                    nth(2, hit),
                    nth(3, hit),
                    lbl_to_bid,
                    live_in_m,
                    call_arity_m,
                    ret_mask
                )
                if (hit2 is None)
                else xa_be_x64_lv_prepend_rewritten(
                    xa_append_fast(nth(0, hit2), tail(rev0)),
                    nth(1, hit2),
                    nth(2, hit2),
                    nth(3, hit2),
                    lbl_to_bid,
                    live_in_m,
                    call_arity_m,
                    ret_mask
                )
            )
            return [rem, nth(0, res), nth(1, res), nth(2, res)]

# Rewrite `mov r, s; <rmw r, ...>; <store(r)>` to operate in-place on dead `s`, eliminating the scratch copy.
def xa_be_x64_lv_fold_mov_rmw_st(r, s, rem, o0, out, out_lives, lbl_to_bid, live_in_m, call_arity_m, ret_mask):
    if ((tail(out) is None) or
        al_num_eq(r, s) or
        al_num_eq(r, 4) or
        al_num_eq(r, 5) or
        al_num_eq(s, 4) or
        al_num_eq(s, 5)):
        return None
    else:
        o0_op = head(o0)
        o1 = nth(1, out)
        l1 = nth(1, out_lives)
        rmw_ok = (
            (
                al_bool(al_num_eq(nth(1, o0), r)) and
                (
                    al_bool((not al_truthy((lambda __xar_k: (True if al_equal(__xar_k, 23) or al_equal(__xar_k, 24) or al_equal(__xar_k, 25) or al_equal(__xar_k, 26) or al_equal(__xar_k, 27) or al_equal(__xar_k, 37) else None))(o0_op)))) or
                    (al_bool((not al_num_eq(nth(2, o0), s))) and al_bool((not al_num_eq(nth(2, o0), r))))
                )
            )
            if al_truthy((lambda __xar_k: (True if al_equal(__xar_k, 11) or al_equal(__xar_k, 12) or al_equal(__xar_k, 23) or al_equal(__xar_k, 24) or al_equal(__xar_k, 25) or al_equal(__xar_k, 26) or al_equal(__xar_k, 27) or al_equal(__xar_k, 31) or al_equal(__xar_k, 32) or al_equal(__xar_k, 33) or al_equal(__xar_k, 34) or al_equal(__xar_k, 35) or al_equal(__xar_k, 36) or al_equal(__xar_k, 37) else None))(o0_op))
            else None
        )
        st_rw = (
            (
                lambda op1:
                    ([op1, nth(1, o1), nth(2, o1), s] if (al_truthy((lambda __xar_k: (True if al_equal(__xar_k, 3) or al_equal(__xar_k, 39) or al_equal(__xar_k, 136) or al_equal(__xar_k, 144) else None))(op1)) and
                        al_num_eq(nth(3, o1), r) and
                        (not al_num_eq(nth(1, o1), r)) and
                        (not al_num_eq(nth(1, o1), s))) else ((
                        lambda t4:
                            ([op1, nth(1, o1), nth(2, o1), s, head(t4)] if pairp(t4) else [op1, nth(1, o1), nth(2, o1), s])
                    )(tail(tail(tail(tail(o1))))) if (al_truthy((lambda __xar_k: (True if al_equal(__xar_k, 41) or al_equal(__xar_k, 43) or al_equal(__xar_k, 45) or al_equal(__xar_k, 188) or al_equal(__xar_k, 248) else None))(op1)) and
                        al_num_eq(nth(3, o1), r) and
                        (not al_num_eq(nth(1, o1), r)) and
                        (not al_num_eq(nth(2, o1), r)) and
                        (not al_num_eq(nth(1, o1), s)) and
                        (not al_num_eq(nth(2, o1), s))) else None))
            )(head(o1))
            if al_truthy(rmw_ok)
            else None
        )
        if ((not (st_rw is None)) and
            al_num_eq((l1 & al_wrap((1 << (r & 63)))), 0) and
            al_num_eq((l1 & al_wrap((1 << (s & 63)))), 0)):
            no0 = cons(o0_op, cons(s, tail(tail(o0))))
            res = xa_be_x64_lv_prepend_rewritten(
                [st_rw, no0],
                l1,
                tail(tail(out)),
                tail(tail(out_lives)),
                lbl_to_bid,
                live_in_m,
                call_arity_m,
                ret_mask
            )
            return [rem, nth(0, res), nth(1, res), nth(2, res)]
        else:
            return None

# Extra `setcc; movzx` folds: drop redundant `and r, 1` / `mov d, r; and d, 1`, and fuse spilled `mov [rbp+off], r; test r, r; jcc`.
def xa_be_x64_lv_rw_setcc_extra(ins, rem, o0, out, out_lives, lbl_to_bid, live_in_m, call_arity_m, ret_mask):
    r = nth(2, ins)
    if (pairp(tail(out)) and
        al_truthy((
            lambda o1, l1:
                (
                    al_bool(al_num_eq(head(o1), 31)) and
                    (
                        al_bool(al_num_eq(nth(1, o1), r)) and
                        (al_equal(nth(2, o1), 1) and al_bool(al_num_eq((l1 & 65536), 0)))
                    )
                )
        )(nth(1, out), nth(1, out_lives)))):
        l1 = nth(1, out_lives)
        lzx = xa_be_x64_lv_step(o0, l1, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
        nlive = ((l1 & (131071 ^ al_wrap((1 << (r & 63))))) | 65536)
        return [rem, nlive, cons(ins, cons(o0, tail(tail(out)))), cons(lzx, cons(l1, tail(tail(out_lives))))]
    elif (pairp(tail(out)) and
        pairp(tail(tail(out))) and
        al_truthy((
            lambda o1, o2, l2:
                (
                    al_bool(al_num_eq(head(o1), 1)) and
                    (
                        al_bool(al_num_eq(nth(2, o1), r)) and
                        (
                            al_bool(al_num_eq(head(o2), 31)) and
                            (
                                al_bool(al_num_eq(nth(1, o2), nth(1, o1))) and
                                (al_equal(nth(2, o2), 1) and al_bool(al_num_eq((l2 & 65536), 0)))
                            )
                        )
                    )
                )
        )(nth(1, out), nth(2, out), nth(2, out_lives)))):
        o1 = nth(1, out)
        l2 = nth(2, out_lives)
        lmv = xa_be_x64_lv_step(o1, l2, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
        lzx = xa_be_x64_lv_step(o0, lmv, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
        nlive = ((lmv & (131071 ^ al_wrap((1 << (r & 63))))) | 65536)
        return [
            rem,
            nlive,
            cons(ins, cons(o0, cons(o1, tail(tail(tail(out)))))),
            cons(lzx, cons(lmv, cons(l2, tail(tail(tail(out_lives))))))
        ]
    elif (pairp(tail(out)) and
        pairp(tail(tail(out))) and
        pairp(tail(tail(tail(out)))) and
        al_truthy((
            lambda o1, o2, o3, l3:
                (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            (
                                                xa_be_x64_lv_tgt_fl_dead_p(nth(2, o3), lbl_to_bid, live_in_m)
                                                if al_num_eq((l3 & 65536), 0)
                                                else None
                                            )
                                            if al_truthy((True if al_equal(nth(1, o3), "ne") else xa_be_x64_invertible_cc_p(nth(1, ins))))
                                            else None
                                        )
                                        if (al_equal(nth(1, o3), "e") or al_equal(nth(1, o3), "ne"))
                                        else None
                                    )
                                    if (al_num_eq(head(o3), 5) or al_num_eq(head(o3), 6))
                                    else None
                                )
                                if ((al_num_eq(head(o2), 28) and al_num_eq(nth(1, o2), r) and al_num_eq(nth(2, o2), r)) or
                                    (al_num_eq(head(o2), 10) and al_num_eq(nth(1, o2), r) and al_equal(nth(2, o2), 0)))
                                else None
                            )
                            if al_num_eq(nth(3, o1), r)
                            else None
                        )
                        if al_num_eq(nth(1, o1), 5)
                        else None
                    )
                    if al_num_eq(head(o1), 3)
                    else None
                )
        )(nth(1, out), nth(2, out), nth(3, out), nth(3, out_lives)))):
        o1 = nth(1, out)
        o3 = nth(3, out)
        l3 = nth(3, out_lives)
        eff_cc = (xa_be_x64_invert_cc(nth(1, ins)) if al_equal(nth(1, o3), "e") else nth(1, ins))
        njcc = [head(o3), eff_cc, nth(2, o3)]
        lj = xa_be_x64_lv_step(njcc, l3, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
        lst = xa_be_x64_lv_step(o1, lj, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
        lzx = xa_be_x64_lv_step(o0, lst, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
        nlive = ((lst & (131071 ^ al_wrap((1 << (r & 63))))) | 65536)
        return [
            rem,
            nlive,
            cons(ins, cons(o0, cons(o1, cons(njcc, tail(tail(tail(tail(out)))))))),
            cons(lzx, cons(lst, cons(lj, cons(l3, tail(tail(tail(tail(out_lives))))))))
        ]
    else:
        return None

# Scan up to `steps` straight-line ops after `(3 5 off src)` for its matching block-local load `(2 dst 5 off)`.
# local
def xa_be_x64_lv_pls_find(xs, ls, off, steps, rw_acc, mid_rev):
    if ((xs is None) or (steps <= 0)):
        return None
    else:
        x = head(xs)
        lx = head(ls)
        if (al_num_eq(head(x), 2) and
            al_num_eq(nth(2, x), 5) and
            al_num_eq(nth(3, x), off) and
            (not al_num_eq(nth(1, x), 4)) and
            (not al_num_eq(nth(1, x), 5))):
            return [nth(1, x), mid_rev, lx, tail(xs), tail(ls), rw_acc]
        else:
            rw = xa_be_x64_lv_emg_rw_mask(x, off)
            if (rw < 0):
                return None
            else:
                return xa_be_x64_lv_pls_find(tail(xs), tail(ls), off, al_wrap((steps - 1)), (rw_acc | rw), cons(x, mid_rev))

# Promote a strictly block-local 1-to-1 raw stack slot `(3 5 off src) <0..16 ops> (2 dst 5 off)` into a free
# caller-saved GPR (or directly reuse untouched `src`/`dst`), deleting both stack store and stack load.
# local
def xa_be_x64_lv_prom_local_slot(ins, out, out_lives, local_slot_m, lbl_to_bid, live_in_m, call_arity_m, ret_mask):
    off = nth(2, ins)
    src = nth(3, ins)
    if ((local_slot_m is None) or
        (not al_num_eq(nth(1, ins), 5)) or
        al_num_eq(src, 4) or
        al_num_eq(src, 5) or
        (not (off in local_slot_m))):
        return None
    else:
        hit = xa_be_x64_lv_pls_find(out, out_lives, off, 16, 0, None)
        if (hit is None):
            return None
        else:
            dst = nth(0, hit)
            mid_rev = nth(1, hit)
            l_ld = nth(2, hit)
            tail_o = nth(3, hit)
            tail_l = nth(4, hit)
            rw_all = nth(5, hit)
            f = (src if ((not al_num_eq(src, 11)) and al_num_eq((rw_all & al_wrap((1 << (src & 63)))), 0)) else (dst if (al_truthy(xa_be_x64_lv_caller_gpr_p(dst)) and
                al_num_eq((rw_all & al_wrap((1 << (dst & 63)))), 0)) else xa_be_x64_lv_pick_free_sc(-1, (l_ld | rw_all), [10, 8, 9, 7, 6, 2, 1, 0])))
            if (f < 0):
                return None
            else:
                w0 = (mid_rev if al_num_eq(dst, f) else cons([1, dst, f], mid_rev))
                w1 = (w0 if al_num_eq(f, src) else xa_append_fast(w0, [[1, f, src]]))
                return xa_be_x64_lv_prepend_rewritten(
                    w1,
                    l_ld,
                    tail_o,
                    tail_l,
                    lbl_to_bid,
                    live_in_m,
                    call_arity_m,
                    ret_mask
                )

# Scan IR for forward `(140 cc r); (141 r); [(3 5 off r);] (5/6 jcc L_tgt)` where `L_tgt` is a forward no-fallthrough
# single-predecessor block (`pos[L_tgt] > pos[jcc]`, `jcnt == 1`), regardless of `cold-first`.
# local
def xa_be_x64_ssc_scan(xs, idx, prev_nf, pos_m, nf_m, jcnt_m, bad_m, cand_m):
    if (xs is None):
        return [pos_m, nf_m, jcnt_m, bad_m, cand_m]
    else:
        ins = head(xs)
        op = head(ins)
        r1 = tail(xs)
        if (al_num_eq(op, 60) or al_num_eq(op, 46)):
            return None
        elif al_num_eq(op, 0):
            lbl = head(tail(ins))
            return xa_be_x64_ssc_scan(r1, al_wrap((idx + 1)), None, map_put(pos_m, lbl, idx), (map_put(nf_m, lbl, True) if al_truthy(prev_nf) else nf_m), jcnt_m, bad_m, cand_m)
        elif (al_num_eq(op, 5) or al_num_eq(op, 6)):
            tgt = nth(2, ins)
            return xa_be_x64_ssc_scan(r1, al_wrap((idx + 1)), None, pos_m, nf_m, map_put(jcnt_m, tgt, al_wrap(((jcnt_m.get(tgt) if (tgt in jcnt_m) else 0) + 1))), bad_m, cand_m)
        elif al_num_eq(op, 7):
            tgt = head(tail(ins))
            return xa_be_x64_ssc_scan(r1, al_wrap((idx + 1)), True, pos_m, nf_m, map_put(jcnt_m, tgt, al_wrap(((jcnt_m.get(tgt) if (tgt in jcnt_m) else 0) + 1))), bad_m, cand_m)
        elif (al_num_eq(op, 8) or al_num_eq(op, 9) or al_num_eq(op, 17) or al_num_eq(op, 47)):
            return xa_be_x64_ssc_scan(r1, al_wrap((idx + 1)), al_bool(al_num_eq(op, 8)), pos_m, nf_m, jcnt_m, map_put(bad_m, head(tail(ins)), True), cand_m)
        elif (al_num_eq(op, 15) or al_num_eq(op, 16)):
            return xa_be_x64_ssc_scan(r1, al_wrap((idx + 1)), None, pos_m, nf_m, jcnt_m, map_put(bad_m, nth(2, ins), True), cand_m)
        elif (al_num_eq(op, 140) and
            pairp(r1) and
            al_num_eq(head(head(r1)), 141) and
            al_num_eq(nth(1, head(r1)), nth(2, ins)) and
            (not al_num_eq(nth(2, ins), 4)) and
            (not al_num_eq(nth(2, ins), 5)) and
            pairp(tail(r1))):
            cc = nth(1, ins)
            r = nth(2, ins)
            r2 = tail(r1)
            x2 = head(r2)
            sp_p = (
                al_bool(al_num_eq(head(x2), 3)) and
                (al_bool(al_num_eq(nth(1, x2), 5)) and (al_bool(al_num_eq(nth(3, x2), r)) and pairp(tail(r2))))
            )
            jins = (head(tail(r2)) if al_truthy(sp_p) else x2)
            jop = head(jins)
            if ((al_num_eq(jop, 5) or al_num_eq(jop, 6)) and
                al_truthy(xa_be_x64_peep_local_lbl_p(nth(2, jins))) and
                (al_equal(nth(1, jins), cc) or
                    (al_truthy(xa_be_x64_invertible_cc_p(cc)) and al_equal(nth(1, jins), xa_be_x64_invert_cc(cc))))):
                tgt = nth(2, jins)
                tk = (1 if al_equal(nth(1, jins), cc) else 0)
                ft = al_wrap((1 - tk))
                ent = [r, ft, tk, (nth(2, x2) if al_truthy(sp_p) else None), None, idx]
                return xa_be_x64_ssc_scan(r1, al_wrap((idx + 1)), None, pos_m, nf_m, jcnt_m, bad_m, map_put(cand_m, tgt, ent))
            else:
                return xa_be_x64_ssc_scan(r1, al_wrap((idx + 1)), None, pos_m, nf_m, jcnt_m, bad_m, cand_m)
        else:
            return xa_be_x64_ssc_scan(r1, al_wrap((idx + 1)), al_bool(al_num_eq(op, 21)), pos_m, nf_m, jcnt_m, bad_m, cand_m)

# Keep only forward targets (`pos[lbl] > jcc-idx`) with `jcnt == 1`, no fallthrough, and not in `bad-m`.
# local
def xa_be_x64_ssc_keep(ks, pos_m, nf_m, jcnt_m, bad_m, cand_m, acc):
    if (ks is None):
        return acc
    else:
        lbl = head(ks)
        ent = cand_m.get(lbl)
        return xa_be_x64_ssc_keep(tail(ks), pos_m, nf_m, jcnt_m, bad_m, cand_m, (
            map_put(acc, lbl, ent)
            if ((lbl in nf_m) and
                (lbl in pos_m) and
                (pos_m.get(lbl) > nth(5, ent)) and
                al_equal(jcnt_m.get(lbl), 1) and
                (not (lbl in bad_m)))
            else acc
        ))

# Fail-closed forward check proving GPR `r` is dead along `xs` (using precomputed `live-in-m` at branch/label boundaries).
# local
def xa_be_x64_ssc_dead_after(xs, r, rbit, lbl_to_bid, live_in_m, lim):
    if ((xs is None) or (lim <= 0)):
        return None
    else:
        x = head(xs)
        op = head(x)
        if al_num_eq(op, 0):
            tin = xa_be_x64_lv_tgt_in(head(tail(x)), lbl_to_bid, live_in_m)
            if (tin >= 0):
                return al_bool(al_num_eq((tin & rbit), 0))
            else:
                return xa_be_x64_ssc_dead_after(tail(xs), r, rbit, lbl_to_bid, live_in_m, al_wrap((lim - 1)))
        elif (al_num_eq(op, 5) or al_num_eq(op, 6)):
            tin = xa_be_x64_lv_tgt_in(nth(2, x), lbl_to_bid, live_in_m)
            if ((tin >= 0) and al_num_eq((tin & rbit), 0)):
                return xa_be_x64_ssc_dead_after(tail(xs), r, rbit, lbl_to_bid, live_in_m, al_wrap((lim - 1)))
            else:
                return None
        elif al_num_eq(op, 7):
            tin = xa_be_x64_lv_tgt_in(head(tail(x)), lbl_to_bid, live_in_m)
            return (al_bool((tin >= 0)) and al_bool(al_num_eq((tin & rbit), 0)))
        elif al_truthy(xa_be_x64_lv_ovw_no_read_p(x, r)):
            return True
        elif (al_num_eq(op, 9) and
            al_num_eq(r, 11) and
            (not al_equal(nth(1, x), "rt_tail_guard")) and
            (not al_equal(nth(1, x), "rt_tail_guard_chk"))):
            return True
        else:
            rw = xa_be_x64_lv_emg_rw_mask(x, 1)
            if ((rw >= 0) and al_num_eq((rw & rbit), 0)):
                return xa_be_x64_ssc_dead_after(tail(xs), r, rbit, lbl_to_bid, live_in_m, al_wrap((lim - 1)))
            else:
                return None

# Rewrite `setcc; movzx; [store;] jcc L_tgt` -> `jcc L_tgt; mov r, ft; [store]` (or `movq $ft, [rbp+off]` when
# `r` is proved dead) and prepend `mov r, tk; [store]` (or `movq $tk, [rbp+off]`) at `L_tgt`, widening short
# branches (6 -> 5, 8 -> 7) across the rewritten function so added bytes stay within rel32 range.
# local
def xa_be_x64_ssc_rw(xs, keep_m, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        op = head(ins)
        r1 = tail(xs)
        if al_num_eq(op, 6):
            return xa_be_x64_ssc_rw(r1, keep_m, cons([5, nth(1, ins), nth(2, ins)], acc))
        elif al_num_eq(op, 8):
            return xa_be_x64_ssc_rw(r1, keep_m, cons([7, head(tail(ins))], acc))
        elif (al_num_eq(op, 0) and (head(tail(ins)) in keep_m)):
            ent = keep_m.get(head(tail(ins)))
            r = nth(0, ent)
            tk = nth(2, ent)
            off = nth(3, ent)
            dead_r = nth(4, ent)
            if ((not (off is None)) and al_truthy(dead_r)):
                return xa_be_x64_ssc_rw(r1, keep_m, cons([142, 5, off, tk], cons(ins, acc)))
            elif (not (off is None)):
                return xa_be_x64_ssc_rw(r1, keep_m, cons([3, 5, off, r], cons([4, r, tk], cons(ins, acc))))
            else:
                return xa_be_x64_ssc_rw(r1, keep_m, cons([4, r, tk], cons(ins, acc)))
        elif (al_num_eq(op, 140) and
            pairp(r1) and
            al_num_eq(head(head(r1)), 141) and
            al_num_eq(nth(1, head(r1)), nth(2, ins)) and
            pairp(tail(r1))):
            r = nth(2, ins)
            r2 = tail(r1)
            x2 = head(r2)
            sp_p = (
                al_bool(al_num_eq(head(x2), 3)) and
                (al_bool(al_num_eq(nth(1, x2), 5)) and (al_bool(al_num_eq(nth(3, x2), r)) and pairp(tail(r2))))
            )
            jins0 = (head(tail(r2)) if al_truthy(sp_p) else x2)
            jins = ([5, nth(1, jins0), nth(2, jins0)] if al_num_eq(head(jins0), 6) else jins0)
            after = (tail(tail(r2)) if al_truthy(sp_p) else tail(r2))
            ent = (
                keep_m.get(nth(2, jins0))
                if (al_num_eq(head(jins0), 5) or al_num_eq(head(jins0), 6))
                else None
            )
            if ((not (ent is None)) and
                al_num_eq(nth(0, ent), r) and
                al_equal(nth(3, ent), (nth(2, x2) if al_truthy(sp_p) else None))):
                ft = nth(1, ent)
                off = nth(3, ent)
                dead_r = nth(4, ent)
                if ((not (off is None)) and al_truthy(dead_r)):
                    return xa_be_x64_ssc_rw(after, keep_m, cons([142, 5, off, ft], cons(jins, acc)))
                elif (not (off is None)):
                    return xa_be_x64_ssc_rw(after, keep_m, cons([3, 5, off, r], cons([4, r, ft], cons(jins, acc))))
                else:
                    return xa_be_x64_ssc_rw(after, keep_m, cons([4, r, ft], cons(jins, acc)))
            else:
                return xa_be_x64_ssc_rw(r1, keep_m, cons(ins, acc))
        else:
            return xa_be_x64_ssc_rw(r1, keep_m, cons(ins, acc))

# Annotate each spilled `keep-m` entry with whether `r` is proved dead after `jcc` on both fallthrough and `L_tgt`.
# local
def xa_be_x64_ssc_annotate(xs, km, lbl_to_bid, live_in_m):
    if (xs is None):
        return km
    else:
        ins = head(xs)
        op = head(ins)
        r1 = tail(xs)
        if (al_num_eq(op, 140) and
            pairp(r1) and
            al_num_eq(head(head(r1)), 141) and
            al_num_eq(nth(1, head(r1)), nth(2, ins)) and
            pairp(tail(r1))):
            r = nth(2, ins)
            r2 = tail(r1)
            x2 = head(r2)
            sp_p = (
                al_bool(al_num_eq(head(x2), 3)) and
                (al_bool(al_num_eq(nth(1, x2), 5)) and (al_bool(al_num_eq(nth(3, x2), r)) and pairp(tail(r2))))
            )
            jins = (head(tail(r2)) if al_truthy(sp_p) else x2)
            after = (tail(tail(r2)) if al_truthy(sp_p) else tail(r2))
            tgt = (nth(2, jins) if (al_num_eq(head(jins), 5) or al_num_eq(head(jins), 6)) else None)
            ent = (None if (tgt is None) else km.get(tgt))
            if (al_truthy(sp_p) and
                (not (ent is None)) and
                al_num_eq(nth(0, ent), r) and
                al_equal(nth(3, ent), nth(2, x2))):
                rbit = al_wrap((1 << (r & 63)))
                tin = xa_be_x64_lv_tgt_in(tgt, lbl_to_bid, live_in_m)
                dr = (
                    (
                        xa_be_x64_ssc_dead_after(after, r, rbit, lbl_to_bid, live_in_m, 24)
                        if al_num_eq((tin & rbit), 0)
                        else None
                    )
                    if (tin >= 0)
                    else None
                )
                return xa_be_x64_ssc_annotate(after, map_put(km, tgt, [nth(0, ent), nth(1, ent), nth(2, ent), nth(3, ent), dr, nth(5, ent)]), lbl_to_bid, live_in_m)
            else:
                return xa_be_x64_ssc_annotate(r1, km, lbl_to_bid, live_in_m)
        else:
            return xa_be_x64_ssc_annotate(r1, km, lbl_to_bid, live_in_m)

# Sink `setcc; movzx; [mov [rbp+off], r;] jcc L_tgt` into `jcc L_tgt; mov r, 0/1` (or `movq $0/1, [rbp+off]`
# when `r` is proved dead) + target counterpart, enabling `cmp + jcc` macro-fusion on the hot path.
def xa_be_x64_lv_sink_setcc_cold(ir_list, cold_first, lbl_to_bid, live_in_m):
    if (ir_list is None):
        return ir_list
    else:
        sc = xa_be_x64_ssc_scan(ir_list, 0, None, {}, {}, {}, {}, {})
        if ((sc is None) or al_num_eq(al_len(sc[4]), 0)):
            return ir_list
        else:
            km0 = xa_be_x64_ssc_keep(map_keys(sc[4]), sc[0], sc[1], sc[2], sc[3], sc[4], {})
            if al_num_eq(al_len(km0), 0):
                return ir_list
            else:
                return xa_be_x64_ssc_rw(ir_list, (
                    km0
                    if ((lbl_to_bid is None) or (live_in_m is None))
                    else xa_be_x64_ssc_annotate(ir_list, km0, lbl_to_bid, live_in_m)
                ), None)

# Scan up to `steps` non-flag-reading ops past a zeroed reg `r` (`mov r, 0` / `xor r, r`) for `(28 r r); (5 "e"/"ne" L)`
# when `r` is unmodified in between and flags die after the branch. Returns `(list rev-mid post-live tail-out tail-lives)`.
# local
def xa_be_x64_lv_ztest_ok_p(x, r_bit):
    return (
        (
            lambda rw:
                (al_bool((rw >= 0)) and al_bool(al_num_eq((rw & r_bit), 0)))
        )(xa_be_x64_lv_emg_rw_mask(x, 1))
        if al_truthy((lambda __xar_k: (True if al_equal(__xar_k, 1) or al_equal(__xar_k, 2) or al_equal(__xar_k, 3) or al_equal(__xar_k, 4) or al_equal(__xar_k, 11) or al_equal(__xar_k, 12) or al_equal(__xar_k, 14) or al_equal(__xar_k, 27) or al_equal(__xar_k, 34) or al_equal(__xar_k, 35) or al_equal(__xar_k, 36) else None))(head(x)))
        else None
    )

# local
def xa_be_x64_lv_ztest_scan(r, r_bit, xs, ls, steps: int, mid_rev, lbl_to_bid, live_in_m):
    if ((xs is None) or (tail(xs) is None)):
        return None
    else:
        x = head(xs)
        x1 = head(tail(xs))
        l1 = head(tail(ls))
        if (al_num_eq(head(x), 28) and
            al_num_eq(nth(1, x), r) and
            al_num_eq(nth(2, x), r) and
            (al_num_eq(head(x1), 5) or al_num_eq(head(x1), 6)) and
            (al_equal(nth(1, x1), "ne") or
                (al_equal(nth(1, x1), "e") and
                    al_truthy(xa_be_x64_lv_tgt_fl_dead_p(nth(2, x1), lbl_to_bid, live_in_m)))) and
            al_num_eq((l1 & 65536), 0)):
            return [
                (mid_rev if al_equal(nth(1, x1), "ne") else cons([7, nth(2, x1)], mid_rev)),
                l1,
                tail(tail(xs)),
                tail(tail(ls))
            ]
        elif (steps <= 0):
            return None
        elif al_truthy(xa_be_x64_lv_ztest_ok_p(x, r_bit)):
            return xa_be_x64_lv_ztest_scan(r, r_bit, tail(xs), tail(ls), al_wrap((steps - 1)), cons(x, mid_rev), lbl_to_bid, live_in_m)
        else:
            return None

# local
def xa_be_x64_lv_fold_zero_test(ins, rem, out, out_lives, lbl_to_bid, live_in_m, call_arity_m, ret_mask):
    r = nth(1, ins)
    if (al_num_eq(r, 4) or al_num_eq(r, 5)):
        return None
    else:
        hit = xa_be_x64_lv_ztest_scan(r, al_wrap((1 << (r & 63))), out, out_lives, 6, None, lbl_to_bid, live_in_m)
        if (hit is None):
            return None
        else:
            res = xa_be_x64_lv_prepend_rewritten(
                nth(0, hit),
                nth(1, hit),
                nth(2, hit),
                nth(3, hit),
                lbl_to_bid,
                live_in_m,
                call_arity_m,
                ret_mask
            )
            nlive = nth(0, res)
            nout = nth(1, res)
            nlives = nth(2, res)
            r_live = al_bool((not al_num_eq((nlive & al_wrap((1 << (r & 63)))), 0)))
            drop_ok = (
                al_bool((not al_truthy(r_live))) and
                (al_bool(al_num_eq(head(ins), 4)) or al_bool(al_num_eq((nlive & 65536), 0)))
            )
            if (not al_truthy(drop_ok)):
                nl2 = xa_be_x64_lv_step(ins, nlive, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
                return [rem, nl2, cons(ins, nout), cons(nlive, nlives)]
            else:
                return [rem, nlive, nout, nlives]

# Dispatch extra per-opcode backward liveness folds (emergency-scratch elimination, block-local raw slot promotion,
# imm ALU/store, zero-reg test-branch fold, narrow unscaling, distributive `shl`, and dead `movsx` before narrow store).
def xa_be_x64_lv_rw_extra(ins, op, rem, o0, o0_op, l0, out, out_lives, lbl_to_bid, live_in_m, call_arity_m, ret_mask, local_slot_m):
    __xar_case_k = op
    if al_equal(__xar_case_k, 3):
        e = xa_be_x64_lv_elim_emg_sc(ins, out, out_lives, local_slot_m, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
        if (not (e is None)):
            return [rem, nth(0, e), nth(1, e), nth(2, e)]
        else:
            p = xa_be_x64_lv_prom_local_slot(ins, out, out_lives, local_slot_m, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
            if (p is None):
                return None
            else:
                return [rem, nth(0, p), nth(1, p), nth(2, p)]
    elif al_equal(__xar_case_k, 1):
        return xa_be_x64_lv_fold_bt_mask(ins, rem, out, out_lives, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
    elif al_equal(__xar_case_k, 4):
        zt = (
            xa_be_x64_lv_fold_zero_test(ins, rem, out, out_lives, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
            if al_equal(nth(2, ins), 0)
            else None
        )
        if (not (zt is None)):
            return zt
        else:
            cb = xa_be_x64_lv_fold_cmov_bool(ins, rem, out, out_lives, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
            if (not (cb is None)):
                return cb
            else:
                return xa_be_x64_lv_fold_imm_alu(ins, rem, o0, l0, out, out_lives, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
    elif al_equal(__xar_case_k, 27) or al_equal(__xar_case_k, 163):
        if al_num_eq(nth(1, ins), nth(2, ins)):
            return xa_be_x64_lv_fold_zero_test(ins, rem, out, out_lives, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
        else:
            return None
    elif al_equal(__xar_case_k, 38) or al_equal(__xar_case_k, 40) or al_equal(__xar_case_k, 42) or al_equal(__xar_case_k, 120) or al_equal(__xar_case_k, 135) or al_equal(__xar_case_k, 245) or al_equal(__xar_case_k, 246) or al_equal(__xar_case_k, 247) or al_equal(__xar_case_k, 261):
        return xa_be_x64_lv_unscale_narrow(ins, rem, out, out_lives, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
    elif al_equal(__xar_case_k, 34):
        return xa_be_x64_lv_fold_shl_dist(ins, rem, out, out_lives, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
    elif al_equal(__xar_case_k, 145):
        return xa_be_x64_lv_fold_sext_store(ins, rem, o0, l0, out, out_lives, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
    else:
        return None

# Scan function `xs` once: returns nil if indirect `jmp-r` (60) exists, else `(cons t slot-ok-p)` where `slot-ok-p`
# proves every frame access is an aligned 8-byte `(2/3/142)` slot access with zero `rbp`/`rsp` escapes.
def xa_be_x64_lr_fn_ok(xs, gc_lo, safe_min, slot_ok):
    if (xs is None):
        return cons(True, slot_ok)
    else:
        ins = head(xs)
        op = head(ins)
        r1 = tail(xs)
        if al_num_eq(op, 60):
            return None
        elif (not al_truthy(slot_ok)):
            return xa_be_x64_lr_fn_ok(r1, gc_lo, safe_min, None)
        elif ((al_num_eq(op, 2) or al_num_eq(op, 3) or al_num_eq(op, 142)) and
            al_num_eq((nth(2, ins) if al_num_eq(op, 2) else nth(1, ins)), 5) and
            (al_num_eq(op, 142) or
                al_truthy(xa_be_x64_lr_gpr_p((nth(1, ins) if al_num_eq(op, 2) else nth(3, ins)))))):
            off = (nth(3, ins) if al_num_eq(op, 2) else nth(2, ins))
            return xa_be_x64_lr_fn_ok(r1, gc_lo, safe_min, (al_bool(al_num_eq((off & 7), 0)) and (al_bool((off >= gc_lo)) or al_bool((off >= safe_min)))))
        elif al_truthy((lambda __xar_k: (None if al_equal(__xar_k, 0) or al_equal(__xar_k, 5) or al_equal(__xar_k, 6) or al_equal(__xar_k, 7) or al_equal(__xar_k, 8) or al_equal(__xar_k, 9) or al_equal(__xar_k, 20) or al_equal(__xar_k, 21) or al_equal(__xar_k, 46) or al_equal(__xar_k, 47) or al_equal(__xar_k, 48) or al_equal(__xar_k, 49) or al_equal(__xar_k, 50) or al_equal(__xar_k, 51) or al_equal(__xar_k, 52) or al_equal(__xar_k, 53) or al_equal(__xar_k, 68) or al_equal(__xar_k, 75) or al_equal(__xar_k, 82) or al_equal(__xar_k, 83) or al_equal(__xar_k, 85) or al_equal(__xar_k, 86) or al_equal(__xar_k, 87) or al_equal(__xar_k, 88) or al_equal(__xar_k, 89) or al_equal(__xar_k, 90) or al_equal(__xar_k, 91) or al_equal(__xar_k, 94) or al_equal(__xar_k, 99) or al_equal(__xar_k, 100) or al_equal(__xar_k, 101) or al_equal(__xar_k, 102) or al_equal(__xar_k, 103) or al_equal(__xar_k, 104) or al_equal(__xar_k, 105) or al_equal(__xar_k, 108) or al_equal(__xar_k, 109) or al_equal(__xar_k, 110) or al_equal(__xar_k, 112) or al_equal(__xar_k, 113) or al_equal(__xar_k, 116) or al_equal(__xar_k, 117) or al_equal(__xar_k, 118) or al_equal(__xar_k, 119) or al_equal(__xar_k, 123) or al_equal(__xar_k, 124) or al_equal(__xar_k, 125) or al_equal(__xar_k, 129) or al_equal(__xar_k, 130) or al_equal(__xar_k, 131) or al_equal(__xar_k, 133) or al_equal(__xar_k, 150) or al_equal(__xar_k, 152) or al_equal(__xar_k, 153) or al_equal(__xar_k, 154) or al_equal(__xar_k, 155) or al_equal(__xar_k, 156) or al_equal(__xar_k, 157) or al_equal(__xar_k, 158) or al_equal(__xar_k, 159) or al_equal(__xar_k, 160) or al_equal(__xar_k, 161) or al_equal(__xar_k, 162) or al_equal(__xar_k, 164) or al_equal(__xar_k, 165) or al_equal(__xar_k, 166) or al_equal(__xar_k, 167) or al_equal(__xar_k, 168) or al_equal(__xar_k, 169) or al_equal(__xar_k, 170) or al_equal(__xar_k, 172) or al_equal(__xar_k, 173) or al_equal(__xar_k, 174) or al_equal(__xar_k, 175) or al_equal(__xar_k, 176) or al_equal(__xar_k, 179) or al_equal(__xar_k, 180) or al_equal(__xar_k, 181) or al_equal(__xar_k, 184) or al_equal(__xar_k, 185) or al_equal(__xar_k, 186) or al_equal(__xar_k, 191) or al_equal(__xar_k, 192) or al_equal(__xar_k, 193) or al_equal(__xar_k, 194) or al_equal(__xar_k, 195) or al_equal(__xar_k, 198) or al_equal(__xar_k, 199) or al_equal(__xar_k, 200) or al_equal(__xar_k, 201) or al_equal(__xar_k, 202) or al_equal(__xar_k, 203) or al_equal(__xar_k, 204) or al_equal(__xar_k, 205) or al_equal(__xar_k, 206) or al_equal(__xar_k, 208) or al_equal(__xar_k, 209) or al_equal(__xar_k, 212) or al_equal(__xar_k, 213) or al_equal(__xar_k, 214) or al_equal(__xar_k, 215) or al_equal(__xar_k, 216) or al_equal(__xar_k, 217) or al_equal(__xar_k, 218) or al_equal(__xar_k, 219) or al_equal(__xar_k, 220) or al_equal(__xar_k, 221) or al_equal(__xar_k, 222) or al_equal(__xar_k, 223) or al_equal(__xar_k, 224) or al_equal(__xar_k, 225) or al_equal(__xar_k, 226) or al_equal(__xar_k, 227) or al_equal(__xar_k, 228) or al_equal(__xar_k, 229) or al_equal(__xar_k, 230) or al_equal(__xar_k, 231) or al_equal(__xar_k, 232) or al_equal(__xar_k, 233) or al_equal(__xar_k, 234) or al_equal(__xar_k, 237) or al_equal(__xar_k, 239) or al_equal(__xar_k, 240) or al_equal(__xar_k, 241) or al_equal(__xar_k, 242) or al_equal(__xar_k, 249) or al_equal(__xar_k, 250) or al_equal(__xar_k, 251) or al_equal(__xar_k, 252) or al_equal(__xar_k, 253) or al_equal(__xar_k, 254) or al_equal(__xar_k, 255) or al_equal(__xar_k, 256) or al_equal(__xar_k, 257) or al_equal(__xar_k, 258) or al_equal(__xar_k, 262) or al_equal(__xar_k, 264) or al_equal(__xar_k, 265) or al_equal(__xar_k, 267) or al_equal(__xar_k, 268) or al_equal(__xar_k, 269) or al_equal(__xar_k, 270) else (True if al_equal(__xar_k, 54) or al_equal(__xar_k, 55) or al_equal(__xar_k, 243) or al_equal(__xar_k, 244) else ((
            al_bool((not al_equal(ins, [1, 5, 4]))) and
            (
                al_bool((not al_equal(ins, [1, 4, 5]))) and
                al_bool((not (al_truthy(xa_be_x64_lr_gpr_p(nth(1, ins))) and al_truthy(xa_be_x64_lr_gpr_p(nth(2, ins))))))
            )
        ) if al_equal(__xar_k, 1) else (al_bool((not ((al_truthy(xa_be_x64_lr_gpr_p(nth(1, ins))) and al_truthy(xa_be_x64_lr_gpr_p(nth(2, ins)))) or
            ((al_equal(ins, [14, 11, 4, 8]) or al_equal(ins, [14, 11, 5, 16])) and
                pairp(r1) and
                al_equal(head(r1), [71, 224, 11])) or
            (al_equal(ins, [14, 9, 5, 16]) and pairp(r1) and al_equal(head(r1), [71, 224, 9])) or
            (al_truthy(xa_be_x64_lr_gpr_p(nth(1, ins))) and
                al_num_eq(nth(2, ins), 5) and
                (nth(3, ins) >= gc_lo) and
                pairp(r1) and
                (al_num_eq(head(head(r1)), 9) or
                    (al_equal(head(r1), [163, 11, 11]) and
                        pairp(tail(r1)) and
                        al_equal(head(tail(r1)), [71, 224, 11]) and
                        pairp(tail(tail(r1))) and
                        al_num_eq(head(nth(2, r1)), 9))))))) if al_equal(__xar_k, 14) else ((
            al_bool(al_num_eq(nth(1, ins), 4)) or
            (
                al_bool(al_num_eq(nth(1, ins), 5)) and
                al_bool((not (pairp(r1) and al_equal(head(r1), [1, 5, 4]))))
            )
        ) if al_equal(__xar_k, 18) else (al_bool(al_num_eq(nth(1, ins), 5)) if al_equal(__xar_k, 11) or al_equal(__xar_k, 12) else (al_bool(al_num_eq(nth(1, ins), 4)) if al_equal(__xar_k, 19) else ((
            al_bool((not al_equal(ins, [22, 4, 11]))) and
            (
                al_bool((not al_equal(ins, [22, 9, 4]))) and
                al_bool((not (al_truthy(xa_be_x64_lr_gpr_p(nth(1, ins))) and al_truthy(xa_be_x64_lr_gpr_p(nth(2, ins))))))
            )
        ) if al_equal(__xar_k, 22) else (al_bool((not al_truthy(xa_be_x64_lr_gpr_p(nth(1, ins))))) if al_equal(__xar_k, 4) or al_equal(__xar_k, 10) or al_equal(__xar_k, 13) or al_equal(__xar_k, 15) or al_equal(__xar_k, 16) or al_equal(__xar_k, 31) or al_equal(__xar_k, 32) or al_equal(__xar_k, 33) or al_equal(__xar_k, 34) or al_equal(__xar_k, 35) or al_equal(__xar_k, 36) or al_equal(__xar_k, 57) or al_equal(__xar_k, 58) or al_equal(__xar_k, 59) or al_equal(__xar_k, 61) or al_equal(__xar_k, 62) or al_equal(__xar_k, 63) or al_equal(__xar_k, 64) or al_equal(__xar_k, 65) or al_equal(__xar_k, 66) or al_equal(__xar_k, 67) or al_equal(__xar_k, 70) or al_equal(__xar_k, 80) or al_equal(__xar_k, 84) or al_equal(__xar_k, 93) or al_equal(__xar_k, 96) or al_equal(__xar_k, 98) or al_equal(__xar_k, 107) or al_equal(__xar_k, 115) or al_equal(__xar_k, 122) or al_equal(__xar_k, 128) or al_equal(__xar_k, 132) or al_equal(__xar_k, 137) or al_equal(__xar_k, 138) or al_equal(__xar_k, 141) or al_equal(__xar_k, 142) or al_equal(__xar_k, 151) or al_equal(__xar_k, 177) or al_equal(__xar_k, 178) or al_equal(__xar_k, 183) or al_equal(__xar_k, 207) or al_equal(__xar_k, 235) or al_equal(__xar_k, 236) or al_equal(__xar_k, 238) or al_equal(__xar_k, 260) or al_equal(__xar_k, 266) or al_equal(__xar_k, 271) or al_equal(__xar_k, 272) else (al_bool((not al_truthy(xa_be_x64_lr_gpr_p(nth(2, ins))))) if al_equal(__xar_k, 17) or al_equal(__xar_k, 71) or al_equal(__xar_k, 79) or al_equal(__xar_k, 81) or al_equal(__xar_k, 92) or al_equal(__xar_k, 95) or al_equal(__xar_k, 97) or al_equal(__xar_k, 106) or al_equal(__xar_k, 111) or al_equal(__xar_k, 114) or al_equal(__xar_k, 121) or al_equal(__xar_k, 126) or al_equal(__xar_k, 127) or al_equal(__xar_k, 134) or al_equal(__xar_k, 140) or al_equal(__xar_k, 171) or al_equal(__xar_k, 259) else (al_bool((not (al_truthy(xa_be_x64_lr_gpr_p(nth(1, ins))) and al_truthy(xa_be_x64_lr_gpr_p(nth(2, ins)))))) if al_equal(__xar_k, 2) or al_equal(__xar_k, 23) or al_equal(__xar_k, 24) or al_equal(__xar_k, 25) or al_equal(__xar_k, 26) or al_equal(__xar_k, 27) or al_equal(__xar_k, 28) or al_equal(__xar_k, 29) or al_equal(__xar_k, 30) or al_equal(__xar_k, 37) or al_equal(__xar_k, 38) or al_equal(__xar_k, 56) or al_equal(__xar_k, 69) or al_equal(__xar_k, 77) or al_equal(__xar_k, 78) or al_equal(__xar_k, 135) or al_equal(__xar_k, 139) or al_equal(__xar_k, 143) or al_equal(__xar_k, 163) or al_equal(__xar_k, 189) or al_equal(__xar_k, 211) or al_equal(__xar_k, 245) or al_equal(__xar_k, 261) else (al_bool((not (al_truthy(xa_be_x64_lr_gpr_p(nth(1, ins))) and al_truthy(xa_be_x64_lr_gpr_p(nth(3, ins)))))) if al_equal(__xar_k, 3) or al_equal(__xar_k, 39) or al_equal(__xar_k, 72) or al_equal(__xar_k, 73) or al_equal(__xar_k, 74) or al_equal(__xar_k, 136) or al_equal(__xar_k, 144) else (al_bool((not (al_truthy(xa_be_x64_lr_gpr_p(nth(2, ins))) and al_truthy(xa_be_x64_lr_gpr_p(nth(3, ins)))))) if al_equal(__xar_k, 76) or al_equal(__xar_k, 145) or al_equal(__xar_k, 196) or al_equal(__xar_k, 197) or al_equal(__xar_k, 210) else (al_bool((not (al_truthy(xa_be_x64_lr_gpr_p(nth(1, ins))) and
            al_truthy(xa_be_x64_lr_gpr_p(nth(2, ins))) and
            al_truthy(xa_be_x64_lr_gpr_p(nth(3, ins)))))) if al_equal(__xar_k, 40) or al_equal(__xar_k, 41) or al_equal(__xar_k, 42) or al_equal(__xar_k, 43) or al_equal(__xar_k, 44) or al_equal(__xar_k, 45) or al_equal(__xar_k, 120) or al_equal(__xar_k, 148) or al_equal(__xar_k, 187) or al_equal(__xar_k, 188) or al_equal(__xar_k, 190) or al_equal(__xar_k, 246) or al_equal(__xar_k, 247) or al_equal(__xar_k, 248) else True)))))))))))))))(op)):
            return xa_be_x64_lr_fn_ok(r1, gc_lo, safe_min, None)
        else:
            return xa_be_x64_lr_fn_ok(r1, gc_lo, safe_min, slot_ok)

# True when raw frame slot `[rbp+off]` is never loaded (`op 2`) outside single-block loop `(0 lh)..(5/6 "l" lh)`.
def xa_be_x64_st_slot_out_ok(xs, lh, off, st: int):
    if (xs is None):
        return al_bool(al_num_eq(st, 2))
    else:
        ins = head(xs)
        op = head(ins)
        if (al_num_eq(op, 0) and al_equal(nth(1, ins), lh)):
            if al_num_eq(st, 0):
                return xa_be_x64_st_slot_out_ok(tail(xs), lh, off, 1)
            else:
                return None
        elif (al_num_eq(st, 1) and
            (al_num_eq(op, 5) or al_num_eq(op, 6)) and
            al_equal(nth(1, ins), "l") and
            al_equal(nth(2, ins), lh)):
            return xa_be_x64_st_slot_out_ok(tail(xs), lh, off, 2)
        elif ((not al_num_eq(st, 1)) and
            al_num_eq(op, 2) and
            al_num_eq(nth(2, ins), 5) and
            al_num_eq(nth(3, ins), off)):
            return None
        else:
            return xa_be_x64_st_slot_out_ok(tail(xs), lh, off, st)

# True when GPR `r` is neither `rsp` (4) nor `rbp` (5).
# local
def xa_be_x64_lr_gpr_p(r):
    return (al_bool((not al_num_eq(r, 4))) and al_bool((not al_num_eq(r, 5))))

# Classify one straight-line loop-header prefix instruction into `(list rmask wmask wflags rslot wslot sink-ok)`, or nil.
# local
def xa_be_x64_lr_ins_info(ins, gc_lo, safe_min, init_bad, slot_ok):
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, 1) or al_equal(__xar_case_k, 14):
        d = nth(1, ins)
        s = nth(2, ins)
        if (al_truthy(xa_be_x64_lr_gpr_p(d)) and al_truthy(xa_be_x64_lr_gpr_p(s))):
            return [al_wrap((1 << (s & 63))), al_wrap((1 << (d & 63))), None, None, None, True]
        else:
            return None
    elif al_equal(__xar_case_k, 4):
        d = nth(1, ins)
        if al_truthy(xa_be_x64_lr_gpr_p(d)):
            return [0, al_wrap((1 << (d & 63))), None, None, None, True]
        else:
            return None
    elif al_equal(__xar_case_k, 163):
        d = nth(1, ins)
        if (al_num_eq(d, nth(2, ins)) and al_truthy(xa_be_x64_lr_gpr_p(d))):
            return [0, al_wrap((1 << (d & 63))), True, None, None, True]
        else:
            return None
    elif al_equal(__xar_case_k, 10) or al_equal(__xar_case_k, 13):
        r = nth(1, ins)
        if al_truthy(xa_be_x64_lr_gpr_p(r)):
            return [al_wrap((1 << (r & 63))), 0, True, None, None, None]
        else:
            return None
    elif al_equal(__xar_case_k, 22) or al_equal(__xar_case_k, 28) or al_equal(__xar_case_k, 263):
        a = nth(1, ins)
        b = nth(2, ins)
        if (al_truthy(xa_be_x64_lr_gpr_p(a)) and al_truthy(xa_be_x64_lr_gpr_p(b))):
            return [(al_wrap((1 << (a & 63))) | al_wrap((1 << (b & 63)))), 0, True, None, None, None]
        else:
            return None
    elif al_equal(__xar_case_k, 11) or al_equal(__xar_case_k, 12) or al_equal(__xar_case_k, 31) or al_equal(__xar_case_k, 32) or al_equal(__xar_case_k, 33) or al_equal(__xar_case_k, 61) or al_equal(__xar_case_k, 62) or al_equal(__xar_case_k, 266):
        d = nth(1, ins)
        if al_truthy(xa_be_x64_lr_gpr_p(d)):
            return [
                al_wrap((1 << (d & 63))),
                al_wrap((1 << (d & 63))),
                al_bool((not al_num_eq(op, 62))),
                None,
                None,
                True
            ]
        else:
            return None
    elif al_equal(__xar_case_k, 34) or al_equal(__xar_case_k, 35) or al_equal(__xar_case_k, 36) or al_equal(__xar_case_k, 183):
        d = nth(1, ins)
        k = nth(2, ins)
        if (al_truthy(xa_be_x64_lr_gpr_p(d)) and numberp(k)):
            return [
                al_wrap((1 << (d & 63))),
                al_wrap((1 << (d & 63))),
                al_bool((not al_num_eq((k & 63), 0))),
                None,
                None,
                True
            ]
        else:
            return None
    elif al_equal(__xar_case_k, 23) or al_equal(__xar_case_k, 24) or al_equal(__xar_case_k, 25) or al_equal(__xar_case_k, 26) or al_equal(__xar_case_k, 27) or al_equal(__xar_case_k, 37):
        d = nth(1, ins)
        s = nth(2, ins)
        if (al_truthy(xa_be_x64_lr_gpr_p(d)) and al_truthy(xa_be_x64_lr_gpr_p(s))):
            return [
                (
                    0
                    if (al_num_eq(op, 27) and al_num_eq(d, s))
                    else (al_wrap((1 << (d & 63))) | al_wrap((1 << (s & 63))))
                ),
                al_wrap((1 << (d & 63))),
                True,
                None,
                None,
                True
            ]
        else:
            return None
    elif al_equal(__xar_case_k, 77):
        d = nth(1, ins)
        s = nth(2, ins)
        if (al_truthy(xa_be_x64_lr_gpr_p(d)) and al_truthy(xa_be_x64_lr_gpr_p(s))):
            return [al_wrap((1 << (s & 63))), al_wrap((1 << (d & 63))), True, None, None, True]
        else:
            return None
    elif al_equal(__xar_case_k, 148):
        d = nth(1, ins)
        b = nth(2, ins)
        x = nth(3, ins)
        if (al_truthy(xa_be_x64_lr_gpr_p(d)) and
            al_truthy(xa_be_x64_lr_gpr_p(b)) and
            al_truthy(xa_be_x64_lr_gpr_p(x))):
            return [
                (al_wrap((1 << (b & 63))) | al_wrap((1 << (x & 63)))),
                al_wrap((1 << (d & 63))),
                None,
                None,
                None,
                True
            ]
        else:
            return None
    elif al_equal(__xar_case_k, 2):
        d = nth(1, ins)
        off = nth(3, ins)
        if (al_truthy(slot_ok) and
            al_num_eq(nth(2, ins), 5) and
            al_truthy(xa_be_x64_lr_gpr_p(d)) and
            (off < -8) and
            (off >= safe_min) and
            al_num_eq((off & 7), 0)):
            return [0, al_wrap((1 << (d & 63))), None, off, None, True]
        else:
            return None
    elif al_equal(__xar_case_k, 3):
        off = nth(2, ins)
        s = nth(3, ins)
        if (al_truthy(slot_ok) and
            al_num_eq(nth(1, ins), 5) and
            al_truthy(xa_be_x64_lr_gpr_p(s)) and
            (off < gc_lo) and
            (off >= safe_min) and
            al_num_eq((off & 7), 0) and
            (not (off in init_bad))):
            return [al_wrap((1 << (s & 63))), 0, None, None, off, True]
        else:
            return None
    else:
        return None

# Parse top-tested loop prefix up to `(5/6 cc L_exit)` (1..16 allowed prefix ops); returns `(list p-rev jcc rest)` or nil.
# local
def xa_be_x64_lr_parse_hdr(xs, lh, k, gc_lo, safe_min, init_bad, slot_ok, p_rev):
    if ((xs is None) or (k > 16)):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        if ((al_num_eq(op, 5) or al_num_eq(op, 6)) and
            (k > 0) and
            al_truthy(xa_be_x64_invertible_cc_p(nth(1, ins))) and
            al_truthy(xa_be_x64_peep_local_lbl_p(nth(2, ins))) and
            (not al_equal(nth(2, ins), lh))):
            return [p_rev, ins, tail(xs)]
        elif (not (xa_be_x64_lr_ins_info(ins, gc_lo, safe_min, init_bad, slot_ok) is None)):
            return xa_be_x64_lr_parse_hdr(tail(xs), lh, al_wrap((k + 1)), gc_lo, safe_min, init_bad, slot_ok, cons(ins, p_rev))
        else:
            return None

# Collect a call-free single-block loop body up to `(7/8 lh)` (1..160 ops), tracking frame slots read-before-write.
# local
def xa_be_x64_lr_scan_body(xs, lh, n, cold_first, wslots, rslots, acc):
    if ((xs is None) or (n > 160)):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        if (pairp(cold_first) and al_equal(ins, cold_first)):
            return None
        elif ((al_num_eq(op, 7) or al_num_eq(op, 8)) and al_equal(nth(1, ins), lh) and (n > 0)):
            return [acc, rslots, tail(xs)]
        elif al_truthy((lambda __xar_k: (True if al_equal(__xar_k, 0) or al_equal(__xar_k, 5) or al_equal(__xar_k, 6) or al_equal(__xar_k, 7) or al_equal(__xar_k, 8) or al_equal(__xar_k, 9) or al_equal(__xar_k, 21) or al_equal(__xar_k, 53) or al_equal(__xar_k, 59) or al_equal(__xar_k, 60) or al_equal(__xar_k, 75) else None))(op)):
            return None
        elif ((al_num_eq(op, 3) or al_num_eq(op, 142)) and al_num_eq(nth(1, ins), 5)):
            return xa_be_x64_lr_scan_body(tail(xs), lh, al_wrap((n + 1)), cold_first, map_put(wslots, nth(2, ins), True), rslots, cons(ins, acc))
        elif (al_num_eq(op, 2) and al_num_eq(nth(2, ins), 5)):
            off = nth(3, ins)
            return xa_be_x64_lr_scan_body(tail(xs), lh, al_wrap((n + 1)), cold_first, wslots, (rslots if (off in wslots) else map_put(rslots, off, True)), cons(ins, acc))
        else:
            return xa_be_x64_lr_scan_body(tail(xs), lh, al_wrap((n + 1)), cold_first, wslots, rslots, cons(ins, acc))

# Compute exact 17-bit liveness at entry of reversed body `b-rev` starting from `live-out`.
# local
def xa_be_x64_lr_body_live(b_rev, live, lbl_to_bid, live_in_m, call_arity_m, ret_mask):
    if (b_rev is None):
        return live
    else:
        return xa_be_x64_lr_body_live(tail(b_rev), xa_be_x64_lv_step(head(b_rev), live, lbl_to_bid, live_in_m, call_arity_m, ret_mask), lbl_to_bid, live_in_m, call_arity_m, ret_mask)

# Backward slice of reversed header prefix `p-rev` into `(cons p-loop-fwd p-exit-fwd)` given `(need-m, need-sl)`.
# local
def xa_be_x64_lr_slice(p_rev, gc_lo, safe_min, init_bad, slot_ok, need_m, need_sl, k_acc, e_acc):
    if (p_rev is None):
        return cons(k_acc, e_acc)
    else:
        ins = head(p_rev)
        inf = xa_be_x64_lr_ins_info(ins, gc_lo, safe_min, init_bad, slot_ok)
        rm = nth(0, inf)
        wm = nth(1, inf)
        wf = nth(2, inf)
        rs = nth(3, inf)
        ws = nth(4, inf)
        if ((not al_truthy(nth(5, inf))) or
            (not al_num_eq((wm & need_m), 0)) or
            (al_truthy(wf) and (not al_num_eq((need_m & 65536), 0))) or
            ((not (ws is None)) and (ws in need_sl))):
            return xa_be_x64_lr_slice(tail(p_rev), gc_lo, safe_min, init_bad, slot_ok, ((need_m & (131071 ^ (wm | (65536 if al_truthy(wf) else 0)))) | rm), (
                lambda ns0:
                    (ns0 if (rs is None) else map_put(ns0, rs, True))
            )((need_sl if (ws is None) else map_del(need_sl, ws))), cons(ins, k_acc), e_acc)
        else:
            return xa_be_x64_lr_slice(tail(p_rev), gc_lo, safe_min, init_bad, slot_ok, need_m, need_sl, k_acc, cons(ins, e_acc))

# Fetch symbolic GPR value `r` from `reg-m` (defaulting to `(r <id>)`).
# local
def xa_be_x64_lr_rg(reg_m, r):
    if (r in reg_m):
        return reg_m.get(r)
    else:
        return [sym("r"), r]

# Fetch symbolic frame-slot value `off` from `slot-m` (defaulting to `(s <off>)`).
# local
def xa_be_x64_lr_sg(slot_m, off):
    if (off in slot_m):
        return slot_m.get(off)
    else:
        return [sym("s"), off]

# Symbolically execute allowed prefix ops `xs` into `(list reg-m slot-m fl wslots)` for translation validation.
# local
def xa_be_x64_lr_sym_run(xs, reg_m, slot_m, fl, wsl):
    if (xs is None):
        return [reg_m, slot_m, fl, wsl]
    else:
        ins = head(xs)
        op = head(ins)
        __xar_case_k = op
        if al_equal(__xar_case_k, 1):
            return xa_be_x64_lr_sym_run(tail(xs), map_put(reg_m, nth(1, ins), xa_be_x64_lr_rg(reg_m, nth(2, ins))), slot_m, fl, wsl)
        elif al_equal(__xar_case_k, 4):
            return xa_be_x64_lr_sym_run(tail(xs), map_put(reg_m, nth(1, ins), [sym("k"), nth(2, ins)]), slot_m, fl, wsl)
        elif al_equal(__xar_case_k, 163):
            return xa_be_x64_lr_sym_run(tail(xs), map_put(reg_m, nth(1, ins), [sym("k"), 0]), slot_m, [sym("z")], wsl)
        elif al_equal(__xar_case_k, 14):
            return xa_be_x64_lr_sym_run(tail(xs), map_put(reg_m, nth(1, ins), [14, xa_be_x64_lr_rg(reg_m, nth(2, ins)), nth(3, ins)]), slot_m, fl, wsl)
        elif al_equal(__xar_case_k, 10) or al_equal(__xar_case_k, 13):
            return xa_be_x64_lr_sym_run(tail(xs), reg_m, slot_m, [op, xa_be_x64_lr_rg(reg_m, nth(1, ins)), nth(2, ins)], wsl)
        elif al_equal(__xar_case_k, 22) or al_equal(__xar_case_k, 28) or al_equal(__xar_case_k, 263):
            return xa_be_x64_lr_sym_run(tail(xs), reg_m, slot_m, [op, xa_be_x64_lr_rg(reg_m, nth(1, ins)), xa_be_x64_lr_rg(reg_m, nth(2, ins))], wsl)
        elif al_equal(__xar_case_k, 11) or al_equal(__xar_case_k, 12) or al_equal(__xar_case_k, 31) or al_equal(__xar_case_k, 32) or al_equal(__xar_case_k, 33) or al_equal(__xar_case_k, 34) or al_equal(__xar_case_k, 35) or al_equal(__xar_case_k, 36) or al_equal(__xar_case_k, 183) or al_equal(__xar_case_k, 266):
            v = [op, xa_be_x64_lr_rg(reg_m, nth(1, ins)), nth(2, ins)]
            return xa_be_x64_lr_sym_run(tail(xs), map_put(reg_m, nth(1, ins), v), slot_m, (fl if ((al_num_eq(op, 34) or al_num_eq(op, 35) or al_num_eq(op, 36) or al_num_eq(op, 183)) and
                al_num_eq((nth(2, ins) & 63), 0)) else ([sym("f"), fl, v] if al_num_eq(op, 183) else v)), wsl)
        elif al_equal(__xar_case_k, 61) or al_equal(__xar_case_k, 62):
            v = [op, xa_be_x64_lr_rg(reg_m, nth(1, ins))]
            return xa_be_x64_lr_sym_run(tail(xs), map_put(reg_m, nth(1, ins), v), slot_m, (v if al_num_eq(op, 61) else fl), wsl)
        elif al_equal(__xar_case_k, 23) or al_equal(__xar_case_k, 24) or al_equal(__xar_case_k, 25) or al_equal(__xar_case_k, 26) or al_equal(__xar_case_k, 27) or al_equal(__xar_case_k, 37):
            d = nth(1, ins)
            s = nth(2, ins)
            v = (
                [sym("k"), 0]
                if (al_num_eq(op, 27) and al_num_eq(d, s))
                else [op, xa_be_x64_lr_rg(reg_m, d), xa_be_x64_lr_rg(reg_m, s)]
            )
            return xa_be_x64_lr_sym_run(tail(xs), map_put(reg_m, d, v), slot_m, v, wsl)
        elif al_equal(__xar_case_k, 77):
            v = [77, xa_be_x64_lr_rg(reg_m, nth(2, ins)), nth(3, ins)]
            return xa_be_x64_lr_sym_run(tail(xs), map_put(reg_m, nth(1, ins), v), slot_m, v, wsl)
        elif al_equal(__xar_case_k, 148):
            return xa_be_x64_lr_sym_run(tail(xs), map_put(reg_m, nth(1, ins), [
                148,
                xa_be_x64_lr_rg(reg_m, nth(2, ins)),
                xa_be_x64_lr_rg(reg_m, nth(3, ins)),
                nth(4, ins),
                nth(5, ins)
            ]), slot_m, fl, wsl)
        elif al_equal(__xar_case_k, 2):
            return xa_be_x64_lr_sym_run(tail(xs), map_put(reg_m, nth(1, ins), xa_be_x64_lr_sg(slot_m, nth(3, ins))), slot_m, fl, wsl)
        elif al_equal(__xar_case_k, 3):
            off = nth(2, ins)
            return xa_be_x64_lr_sym_run(tail(xs), reg_m, map_put(slot_m, off, xa_be_x64_lr_rg(reg_m, nth(3, ins))), fl, map_put(wsl, off, True))
        else:
            return None

# Verify every GPR bit set in `mask` agrees between symbolic register maps `m1` and `m2`.
# local
def xa_be_x64_lr_regs_eq_p(r, mask, m1, m2):
    if (r >= 16):
        return True
    elif (al_num_eq((mask & al_wrap((1 << (r & 63)))), 0) or
        al_equal(xa_be_x64_lr_rg(m1, r), xa_be_x64_lr_rg(m2, r))):
        return xa_be_x64_lr_regs_eq_p(al_wrap((r + 1)), mask, m1, m2)
    else:
        return None

# Verify every frame offset in `offs` agrees between symbolic slot maps `s1` and `s2`.
# local
def xa_be_x64_lr_slots_eq_p(offs, s1, s2):
    if (offs is None):
        return True
    elif al_equal(xa_be_x64_lr_sg(s1, head(offs)), xa_be_x64_lr_sg(s2, head(offs))):
        return xa_be_x64_lr_slots_eq_p(tail(offs), s1, s2)
    else:
        return None

# Translation-validate both body path (`P == P_loop`) and exit path (`P == P_loop ++ P_exit`).
# local
def xa_be_x64_lr_valid_p(p_fwd, p_loop, p_exit, live_b, rslots_b, live_exit):
    s_orig = xa_be_x64_lr_sym_run(p_fwd, {}, {}, sym("init-fl"), {})
    s_loop = (None if (s_orig is None) else xa_be_x64_lr_sym_run(p_loop, {}, {}, sym("init-fl"), {}))
    s_exit = (
        None
        if (s_loop is None)
        else xa_be_x64_lr_sym_run(p_exit, nth(0, s_loop), nth(1, s_loop), nth(2, s_loop), nth(3, s_loop))
    )
    return (
        (
            (
                (
                    (
                        (
                            xa_be_x64_lr_slots_eq_p(map_keys(nth(3, s_orig)), nth(1, s_orig), nth(1, s_exit))
                            if al_truthy(xa_be_x64_lr_regs_eq_p(0, (live_exit & 65535), nth(0, s_orig), nth(0, s_exit)))
                            else None
                        )
                        if al_truthy(xa_be_x64_lr_slots_eq_p(map_keys(rslots_b), nth(1, s_orig), nth(1, s_loop)))
                        else None
                    )
                    if al_truthy(xa_be_x64_lr_regs_eq_p(0, (live_b & 65535), nth(0, s_orig), nth(0, s_loop)))
                    else None
                )
                if al_equal(nth(2, s_orig), nth(2, s_loop))
                else None
            )
            if (not al_eq(nth(2, s_orig), sym("init-fl")))
            else None
        )
        if (not (s_exit is None))
        else None
    )

# Widen short branches `(6 -> 5, 8 -> 7)` across `xs` when loop inversion adds instructions.
# local
def xa_be_x64_lr_widen(xs, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        op = head(ins)
        return xa_be_x64_lr_widen(tail(xs), cons(
            ([5, nth(1, ins), nth(2, ins)] if al_num_eq(op, 6) else ([7, nth(1, ins)] if al_num_eq(op, 8) else ins)),
            acc
        ))

# Add every frame slot the header prefix loads to the body-path slot demand (the next iteration reads it again).
# local
def xa_be_x64_lr_hdr_rsl(p, m):
    if (p is None):
        return m
    elif al_num_eq(head(head(p)), 2):
        return xa_be_x64_lr_hdr_rsl(tail(p), map_put(m, nth(3, head(p)), True))
    else:
        return xa_be_x64_lr_hdr_rsl(tail(p), m)

# Walk hot IR before `cold-first` inverting top-tested single-block loops with exit-only prefix sinking.
# local
def xa_be_x64_lr_walk(xs, cold_first, gc_lo, safe_min, init_bad, slot_ok, lbl_to_bid, live_in_m, call_arity_m, ret_mask, chg, acc):
    if (xs is None):
        if al_truthy(chg):
            return xa_be_x64_lr_widen(reverse(acc), None)
        else:
            return None
    else:
        ins = head(xs)
        op = head(ins)
        if (pairp(cold_first) and al_equal(ins, cold_first)):
            if al_truthy(chg):
                return xa_be_x64_lr_widen(xa_rev_prepend(acc, xs), None)
            else:
                return None
        elif (al_num_eq(op, 0) and numberp(nth(1, ins))):
            lh = nth(1, ins)
            hdr = xa_be_x64_lr_parse_hdr(tail(xs), lh, 0, gc_lo, safe_min, init_bad, slot_ok, None)
            bscan = (
                None
                if (hdr is None)
                else xa_be_x64_lr_scan_body(nth(2, hdr), lh, 0, cold_first, {}, {}, None)
            )
            h_in = (-1 if (bscan is None) else xa_be_x64_lv_tgt_in(lh, lbl_to_bid, live_in_m))
            e_lbl = (None if (bscan is None) else nth(2, nth(1, hdr)))
            e_in = (-1 if (bscan is None) else xa_be_x64_lv_tgt_in(e_lbl, lbl_to_bid, live_in_m))
            if ((bscan is None) or (h_in < 0) or (e_in < 0) or (not al_num_eq((e_in & 65536), 0))):
                return xa_be_x64_lr_walk(tail(xs), cold_first, gc_lo, safe_min, init_bad, slot_ok, lbl_to_bid, live_in_m, call_arity_m, ret_mask, chg, cons(ins, acc))
            else:
                b_rev = nth(0, bscan)
                rslots_b = xa_be_x64_lr_hdr_rsl(nth(0, hdr), nth(1, bscan))
                after = nth(2, bscan)
                live_b = xa_be_x64_lr_body_live(b_rev, h_in, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
                sl = (
                    None
                    if (not al_num_eq((live_b & 65536), 0))
                    else xa_be_x64_lr_slice(nth(0, hdr), gc_lo, safe_min, init_bad, slot_ok, ((live_b & 65535) | 65536), rslots_b, None, None)
                )
                p_loop = (None if (sl is None) else head(sl))
                p_exit = (None if (sl is None) else tail(sl))
                blbl = (".Llrb_" + str(lh))
                xlbl = (".Llrx_" + str(lh))
                if (not ((not (p_loop is None)) and
                    (not al_truthy(xa_be_x64_list_longer_p(p_loop, 6))) and
                    (not (blbl in lbl_to_bid)) and
                    (not (xlbl in lbl_to_bid)) and
                    al_truthy(xa_be_x64_lr_valid_p(reverse(nth(0, hdr)), p_loop, p_exit, live_b, rslots_b, e_in)))):
                    return xa_be_x64_lr_walk(tail(xs), cold_first, gc_lo, safe_min, init_bad, slot_ok, lbl_to_bid, live_in_m, call_arity_m, ret_mask, chg, cons(ins, acc))
                else:
                    cc = nth(1, nth(1, hdr))
                    inv = xa_be_x64_invert_cc(cc)
                    has_ex = pairp(p_exit)
                    a1 = cons([5, cc, (xlbl if al_truthy(has_ex) else e_lbl)], xa_rev_prepend(p_loop, cons(ins, acc)))
                    a2 = (a1 if al_truthy(xa_be_x64_list_longer_p(b_rev, 64)) else cons([51], a1))
                    a3 = cons([5, inv, blbl], xa_rev_prepend(p_loop, xa_append_fast(b_rev, cons([0, blbl], a2))))
                    a4 = cons([7, e_lbl], (xa_rev_prepend(p_exit, cons([0, xlbl], a3)) if al_truthy(has_ex) else a3))
                    return xa_be_x64_lr_walk(after, cold_first, gc_lo, safe_min, init_bad, slot_ok, lbl_to_bid, live_in_m, call_arity_m, ret_mask, True, a4)
        else:
            return xa_be_x64_lr_walk(tail(xs), cold_first, gc_lo, safe_min, init_bad, slot_ok, lbl_to_bid, live_in_m, call_arity_m, ret_mask, chg, cons(ins, acc))

# Sink exit-only instructions out of top-tested single-block loop headers and invert into bottom-tested loops
# with exact symbolic translation validation over both loop-body and exit paths.
def xa_be_x64_lv_sink_rot_loops(ir_list, cold_first, safe_slot_min, lbl_to_bid, live_in_m, call_arity_m, ret_mask):
    if ((ir_list is None) or (lbl_to_bid is None) or (live_in_m is None)):
        return ir_list
    else:
        pro = (
            xa_be_x64_lv_pro_gc_lo(ir_list, 16)
            if ((not (safe_slot_min is None)) and (safe_slot_min < 0))
            else None
        )
        gc_lo = (head(pro) if (pairp(pro) and (head(pro) < 0)) else None)
        fn_ok = xa_be_x64_lr_fn_ok(ir_list, gc_lo, (0 if (safe_slot_min is None) else safe_slot_min), al_bool((not (gc_lo is None))))
        if (fn_ok is None):
            return ir_list
        else:
            rw = xa_be_x64_lr_walk(ir_list, cold_first, (0 if (gc_lo is None) else gc_lo), (0 if (safe_slot_min is None) else safe_slot_min), ({} if (gc_lo is None) else tail(pro)), tail(fn_ok), lbl_to_bid, live_in_m, call_arity_m, ret_mask, None, None)
            if (rw is None):
                return ir_list
            else:
                return rw

