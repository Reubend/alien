# [Alien pure view (python) | 206 fns, 0 structs | 0 effectful]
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
def al_sub(s, i, j):  # sub: byte-string slice; bytes that are not valid UTF-8 are kept as surrogate escapes
    if not isinstance(s, str): return s[i:j]
    return s.encode("utf-8", "surrogateescape")[i:j].decode("utf-8", "surrogateescape")
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error
def al_map_fold(fn, init, m):  # unordered fold calling fn(acc, k, v) for each entry
    if not callable(fn): raise TypeError("map-fold: expected function")
    if not isinstance(m, dict): raise TypeError("map-fold: expected map")
    acc = init
    for k, v in m.items(): acc = fn(acc, k, v)
    return acc
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# src/xa_air_opt_airl_a2.aln -- AIR-L Allocation Coalescing and Jump Threading (companion shard of src/xa_air_opt_airl_a.aln)
# Allocation Coalescing (straight-line barrier-free runs, total <= YOUNG_MAX=32768)
# Extracts the constant 8-byte-aligned size (8..YOUNG_MAX) of an l.alloc eligible for coalescing, or -1.
def xa_air_opt_l_const_alloc_size(ins):
    op = xa_air_inst_op(ins)
    if al_equal((op if stringp(op) else str(op)), "l.alloc"):
        args = xa_air_inst_args(ins)
        if (pairp(args) and
            pairp(tail(args)) and
            al_eq(xa_air_v_op_tag(nth(0, args)), sym("imm-i")) and
            al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i"))):
            sz = xa_air_v_op_arg1(nth(0, args))
            if ((sz >= 8) and (sz <= xa_air_young_max()) and al_num_eq((sz % 8), 0)):
                return sz
            else:
                return -1
        else:
            return -1
    else:
        return -1

# Identifies instructions that may GC, trap, call, or write-barrier, terminating an allocation-coalescing run.
def xa_air_opt_l_coalesce_barrier_p(ins):
    op = xa_air_inst_op(ins)
    opstr = str(op)
    info = xa_air_op_info(op)
    if (info is None):
        return True
    else:
        flags = xa_air_v_op_flags(info)
        eff = xa_air_opt_inst_eff_with_info(ins, info)
        return (
            True
            if (not al_num_eq((eff & 508), 0))
            else (
                True
                if (not al_num_eq((flags & 1001), 0))
                else al_or(
                    xa_air_v_any_call_op_p(opstr),
                    lambda: (
                        al_equal(opstr, "h.mv.call") or
                        (
                            al_equal(opstr, "l.alloc") or
                            (
                                al_equal(opstr, "l.alloc.fill") or
                                (
                                    al_equal(opstr, "l.store.wb") or
                                    (
                                        al_equal(opstr, "l.memcpy") or
                                        (
                                            al_equal(opstr, "l.memset") or
                                            (
                                                al_equal(opstr, "l.tc.store") or
                                                (
                                                    al_equal(opstr, "l.sys") or
                                                    (
                                                        al_equal(opstr, "h.arena.enter") or
                                                        (
                                                            al_equal(opstr, "h.arena.exit") or
                                                            (
                                                                al_equal(opstr, "h.catch.enter") or
                                                                (al_equal(opstr, "h.catch.exit") or al_equal(opstr, "h.fuel"))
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

# Strips prior alloc-batch-total and alloc-batch-member attributes so coalescing annotation stays idempotent.
def xa_air_opt_l_strip_batch_attrs(attrs):
    return xa_air_opt_attrs_del(xa_air_opt_attrs_del(attrs, "alloc-batch-total"), "alloc-batch-member")

# Clears stale allocation-coalescing attributes from an l.alloc instruction before re-marking.
def xa_air_opt_l_clear_batch_inst(ins):
    if al_equal(str(xa_air_inst_op(ins)), "l.alloc"):
        return xa_air_mk_inst(
            xa_air_inst_dsts(ins),
            xa_air_inst_op(ins),
            xa_air_inst_args(ins),
            xa_air_inst_facts(ins),
            xa_air_inst_src(ins),
            xa_air_opt_l_strip_batch_attrs(xa_air_inst_attrs(ins))
        )
    else:
        return ins

# Rewrites a block's instructions to stamp coalesced l.alloc leaders with alloc-batch-total and followers with alloc-batch-member.
def xa_air_opt_l_mark_batch_insts(insts, i, n, batch_map, acc):
    if (i >= n):
        return xa_air_list_to_vec(reverse(acc))
    else:
        ins = xa_air_opt_l_clear_batch_inst(al_vec_ref(insts, i))
        bval = (None if (batch_map is None) else batch_map.get(i))
        nins = (
            ins
            if (bval is None)
            else (
                lambda nattrs:
                    xa_air_mk_inst(
                        xa_air_inst_dsts(ins),
                        xa_air_inst_op(ins),
                        xa_air_inst_args(ins),
                        xa_air_inst_facts(ins),
                        xa_air_inst_src(ins),
                        nattrs
                    )
            )((
                    xa_air_opt_attrs_set(xa_air_inst_attrs(ins), "alloc-batch-member", True)
                    if al_eq(bval, sym("member"))
                    else xa_air_opt_attrs_set(xa_air_inst_attrs(ins), "alloc-batch-total", bval)
                ))
        )
        return xa_air_opt_l_mark_batch_insts(insts, al_wrap((i + 1)), n, batch_map, cons(nins, acc))

# Records a completed run of 2+ barrier-free l.alloc instructions into the batch-annotation map.
def xa_air_opt_l_flush_batch(leader_idx, members, total, batch_map):
    if ((leader_idx < 0) or (members is None)):
        return batch_map
    else:
        return xa_air_opt_l_flush_members(members, map_put(({} if (batch_map is None) else batch_map), leader_idx, total))

# Marks every follower instruction index of a coalesced allocation batch as 'member.
def xa_air_opt_l_flush_members(members, batch_map):
    if (members is None):
        return batch_map
    else:
        return xa_air_opt_l_flush_members(tail(members), map_put(batch_map, head(members), sym("member")))

# Scans a block linearly to partition barrier-free constant l.alloc runs whose total size fits in YOUNG_MAX.
def xa_air_opt_l_scan_coalesce(insts, i, n, leader_idx, members, total, batch_map):
    if (i >= n):
        return xa_air_opt_l_flush_batch(leader_idx, members, total, batch_map)
    else:
        ins = al_vec_ref(insts, i)
        sz = xa_air_opt_l_const_alloc_size(ins)
        if (sz > 0):
            if ((leader_idx >= 0) and ((total + sz) <= xa_air_young_max())):
                return xa_air_opt_l_scan_coalesce(insts, al_wrap((i + 1)), n, leader_idx, cons(i, members), (total + sz), batch_map)
            else:
                bm1 = xa_air_opt_l_flush_batch(leader_idx, members, total, batch_map)
                return xa_air_opt_l_scan_coalesce(insts, al_wrap((i + 1)), n, i, None, sz, bm1)
        elif ((leader_idx >= 0) and al_truthy(xa_air_opt_l_coalesce_barrier_p(ins))):
            bm1 = xa_air_opt_l_flush_batch(leader_idx, members, total, batch_map)
            return xa_air_opt_l_scan_coalesce(insts, al_wrap((i + 1)), n, -1, None, 0, bm1)
        else:
            return xa_air_opt_l_scan_coalesce(insts, al_wrap((i + 1)), n, leader_idx, members, total, batch_map)

# True when any l.alloc in insts[i..n) carries a prior alloc-batch-total or alloc-batch-member attribute.
def xa_air_opt_l_has_batch_attr_p(insts, i, n):
    if (i >= n):
        return None
    else:
        ins = al_vec_ref(insts, i)
        if (al_equal(str(xa_air_inst_op(ins)), "l.alloc") and
            al_truthy((
                lambda at:
                    (
                        al_or(
                            xa_air_v_has_attr_p(at, "alloc-batch-total"),
                            lambda: xa_air_v_has_attr_p(at, "alloc-batch-member")
                        )
                        if pairp(at)
                        else None
                    )
            )(xa_air_inst_attrs(ins)))):
            return True
        else:
            return xa_air_opt_l_has_batch_attr_p(insts, al_wrap((i + 1)), n)

# Annotates coalesced allocation batches within a single basic block, stripping any stale batch attributes.
def xa_air_opt_l_coalesce_blk(blk):
    insts = xa_air_blk_insts(blk)
    n = al_len(insts)
    bm = (None if (n < 2) else xa_air_opt_l_scan_coalesce(insts, 0, n, -1, None, 0, None))
    if ((bm is None) and (not al_truthy(xa_air_opt_l_has_batch_attr_p(insts, 0, n)))):
        return cons(blk, None)
    else:
        ninsts = xa_air_opt_l_mark_batch_insts(insts, 0, n, bm, None)
        return cons(
            xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                ninsts,
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            ),
            True
        )

# Runs allocation-coalescing batch annotation across every block in a block vector.
def xa_air_opt_l_coalesce_blks(blocks, b, nb, acc, changed):
    if (b >= nb):
        if (changed is None):
            return cons(blocks, None)
        else:
            return cons(xa_air_list_to_vec(reverse(acc)), True)
    else:
        br = xa_air_opt_l_coalesce_blk(al_vec_ref(blocks, b))
        return xa_air_opt_l_coalesce_blks(blocks, al_wrap((b + 1)), nb, cons(head(br), acc), (changed if al_truthy(changed) else tail(br)))

# L-level Jump Threading, Unreachable Block Pruning & Effect-Safe DCE
# Detects an empty, parameterless, non-entry/non-handler/non-loop-header jump-only block and returns its target 'blk-ref.
def xa_air_opt_l_passthru_target(blk):
    bparams = xa_air_blk_params(blk)
    binsts = xa_air_blk_insts(blk)
    if (al_num_eq(xa_air_blk_id(blk), 0) or pairp(bparams) or (not al_num_eq(al_len(binsts), 0))):
        return None
    else:
        term = xa_air_blk_term(blk)
        battrs = xa_air_blk_attrs(blk)
        targs = (None if (term is None) else xa_air_term_args(term))
        if ((not (term is None)) and
            al_truthy((lambda top: al_equal((top if stringp(top) else str(top)), "jump"))(xa_air_term_op(term))) and
            pairp(targs) and
            (not al_truthy(xa_air_opt_tags_has_p(battrs, "handler"))) and
            (not al_truthy(xa_air_opt_tags_has_p(battrs, "loop-header")))):
            tgt = head(targs)
            if (al_eq(xa_air_v_op_tag(tgt), sym("blk-ref")) and
                (not al_equal(xa_air_v_op_arg1(tgt), xa_air_blk_name(blk)))):
                return tgt
            else:
                return None
        else:
            return None

# Shares a whole-function use count lazily across the structurally eligible branch joins and identity forwarders.
def xa_air_opt_l_build_pt_cbr_maps(blocks, b, nb, uses_m, pt_m, cbr_m):
    if (b >= nb):
        return cons(pt_m, cbr_m)
    else:
        blk = al_vec_ref(blocks, b)
        bname = xa_air_blk_name(blk)
        pt = xa_air_opt_l_passthru_target(blk)
        fwd = (xa_air_opt_l_fwd_id_cand(blk) if (pt is None) else None)
        cand = (xa_air_opt_l_cbr_candidate(blk) if ((pt is None) and (fwd is None)) else None)
        nu = (
            xa_air_opt_count_uses_blks(blocks, 0, nb, {})
            if (((not (fwd is None)) or (not (cand is None))) and (uses_m is None))
            else uses_m
        )
        npt = (map_put(pt_m, bname, pt) if (not (pt is None)) else (map_put(pt_m, bname, head(fwd)) if ((not (fwd is None)) and al_truthy(xa_air_opt_l_cbr_single_uses_p(tail(fwd), nu))) else pt_m))
        ncbr = (
            map_put(cbr_m, bname, head(cand))
            if ((not (cand is None)) and al_truthy(xa_air_opt_l_cbr_single_uses_p(tail(cand), nu)))
            else cbr_m
        )
        return xa_air_opt_l_build_pt_cbr_maps(blocks, al_wrap((b + 1)), nb, nu, npt, ncbr)

# First pass of xa-air-opt-l-pt-cbr-maps: the passthrough map plus the threading/forwarder candidates in block order.
# Returns `(pt-m cands-rev want nw)`.
def xa_air_opt_l_pt_cbr_scan(blocks, b, nb, pt_m, cands, want, nw: int):
    if (b >= nb):
        return [pt_m, cands, want, nw]
    else:
        blk = al_vec_ref(blocks, b)
        bname = xa_air_blk_name(blk)
        pt = xa_air_opt_l_passthru_target(blk)
        fwd = (xa_air_opt_l_fwd_id_cand(blk) if (pt is None) else None)
        cand = (xa_air_opt_l_cbr_candidate(blk) if ((pt is None) and (fwd is None)) else None)
        if (not (pt is None)):
            return xa_air_opt_l_pt_cbr_scan(blocks, al_wrap((b + 1)), nb, map_put(pt_m, bname, pt), cands, want, nw)
        elif (not (fwd is None)):
            wr = xa_air_opt_l_cbr_want_names(tail(fwd), want, nw)
            return xa_air_opt_l_pt_cbr_scan(blocks, al_wrap((b + 1)), nb, pt_m, cons(cons(bname, cons(sym("fwd-cand"), fwd)), cands), head(wr), tail(wr))
        elif (cand is None):
            return xa_air_opt_l_pt_cbr_scan(blocks, al_wrap((b + 1)), nb, pt_m, cands, want, nw)
        else:
            wr = xa_air_opt_l_cbr_want_names(tail(cand), want, nw)
            return xa_air_opt_l_pt_cbr_scan(blocks, al_wrap((b + 1)), nb, pt_m, cons(cons(bname, cand), cands), head(wr), tail(wr))

# Gives each not yet wanted name a fresh counter slot; returns `(want . nw)`.
def xa_air_opt_l_cbr_want_names(names, want, nw: int):
    if (names is None):
        return cons(want, nw)
    elif (head(names) in want):
        return xa_air_opt_l_cbr_want_names(tail(names), want, nw)
    else:
        return xa_air_opt_l_cbr_want_names(tail(names), map_put(want, head(names), nw), al_wrap((nw + 1)))

# Counts the uses of wanted names into their slots of `cnt` in place, walking operands exactly like
# xa-air-opt-count-uses-ops (edge arguments of `blk-ref` and `sw-arm` operands included).
# local
# !unique: cnt: !i64-vec, -> !i64-vec
def xa_air_opt_l_cbr_count_ops(wl, want, cnt: list[int]) -> list[int]:
    if (wl is None):
        return cnt
    else:
        op = head(wl)
        rem = tail(wl)
        if (not pairp(op)):
            return xa_air_opt_l_cbr_count_ops(rem, want, cnt)
        else:
            tag = head(op)
            if al_eq(tag, sym("var")):
                k = want.get(head(tail(op)))
                if (k is None):
                    return xa_air_opt_l_cbr_count_ops(rem, want, cnt)
                else:
                    return xa_air_opt_l_cbr_count_ops(rem, want, i64_vec_set(cnt, k, al_wrap((al_vec_ref(cnt, k) + 1))))
            elif al_eq(tag, sym("blk-ref")):
                args = nth(2, op)
                return xa_air_opt_l_cbr_count_ops((args if (rem is None) else xa_rev_prepend(args, rem)), want, cnt)
            elif al_eq(tag, sym("sw-arm")):
                bref = nth(2, op)
                if (pairp(bref) and al_eq(head(bref), sym("blk-ref"))):
                    args = nth(2, bref)
                    return xa_air_opt_l_cbr_count_ops((args if (rem is None) else xa_rev_prepend(args, rem)), want, cnt)
                else:
                    return xa_air_opt_l_cbr_count_ops(rem, want, cnt)
            else:
                return xa_air_opt_l_cbr_count_ops(rem, want, cnt)

# Counts wanted-name uses over one block's instruction arguments.
# local
# !unique: cnt: !i64-vec, -> !i64-vec
def xa_air_opt_l_cbr_count_insts(insts, i: int, n: int, want, cnt: list[int]) -> list[int]:
    if (i >= n):
        return cnt
    else:
        return xa_air_opt_l_cbr_count_insts(insts, al_wrap((i + 1)), n, want, xa_air_opt_l_cbr_count_ops(xa_air_inst_args(al_vec_ref(insts, i)), want, cnt))

# Counts wanted-name uses over every block's instructions and terminator, like xa-air-opt-count-uses-blks.
# local
# !unique: cnt: !i64-vec, -> !i64-vec
def xa_air_opt_l_cbr_count_blks(blocks, b: int, nb: int, want, cnt: list[int]) -> list[int]:
    if (b >= nb):
        return cnt
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        term = xa_air_blk_term(blk)
        return xa_air_opt_l_cbr_count_blks(blocks, al_wrap((b + 1)), nb, want, xa_air_opt_l_cbr_count_ops((None if (term is None) else xa_air_term_args(term)), want, xa_air_opt_l_cbr_count_insts(insts, 0, al_len(insts), want, cnt)))

# True when every name of a candidate has exactly one use in the counter slots.
def xa_air_opt_l_cbr_single_slots_p(names, want, cnt):
    return (
        True
        if (names is None)
        else (
            xa_air_opt_l_cbr_single_slots_p(tail(names), want, cnt)
            if al_num_eq(al_vec_ref(cnt, want.get(head(names))), 1)
            else None
        )
    )

# Records each candidate whose names are all single-use into `(pt-m . cbr-m)`.
def xa_air_opt_l_cbr_collect_ex(cands_rev, want, cnt, pt_m, cbr_m):
    if (cands_rev is None):
        return cons(pt_m, cbr_m)
    else:
        c = head(cands_rev)
        if al_eq(head(tail(c)), sym("fwd-cand")):
            fc = tail(tail(c))
            return xa_air_opt_l_cbr_collect_ex(tail(cands_rev), want, cnt, (
                map_put(pt_m, head(c), head(fc))
                if al_truthy(xa_air_opt_l_cbr_single_slots_p(tail(fc), want, cnt))
                else pt_m
            ), cbr_m)
        else:
            return xa_air_opt_l_cbr_collect_ex(tail(cands_rev), want, cnt, pt_m, (
                map_put(cbr_m, head(c), head(tail(c)))
                if al_truthy(xa_air_opt_l_cbr_single_slots_p(tail(tail(c)), want, cnt))
                else cbr_m
            ))

# Passthrough and boolean-select threading maps `(pt-m . cbr-m)`, equal to xa-air-opt-l-build-pt-cbr-maps' but counting
# only the uses of the candidates' single-use names (in a dense counter vector) instead of every SSA name.
def xa_air_opt_l_pt_cbr_maps(blocks, nb: int):
    sc = xa_air_opt_l_pt_cbr_scan(blocks, 0, nb, {}, None, {}, 0)
    cands = nth(1, sc)
    nw = nth(3, sc)
    if (cands is None):
        return cons(nth(0, sc), {})
    elif (nw > xa_air_opt_dense_cap()):
        return xa_air_opt_l_build_pt_cbr_maps(blocks, 0, nb, None, {}, {})
    else:
        cnt = xa_air_opt_l_cbr_count_blks(blocks, 0, nb, nth(2, sc), ([0] * (1 if al_num_eq(nw, 0) else nw)))
        return xa_air_opt_l_cbr_collect_ex(cands, nth(2, sc), cnt, nth(0, sc), {})

# Scans a predecessor for selected booleans and local constants; resolves the truth of the given edge argument.
def xa_air_opt_l_scan_pred_selects(insts, i, n, def_m, sel_m, arg_op):
    if (i >= n):
        kind = xa_air_opt_val_kind(arg_op, def_m)
        if al_eq(kind, sym("k-nil")):
            return sym("nil-val")
        elif al_eq(kind, sym("k-non-nil")):
            return sym("non-nil-val")
        else:
            return sel_m.get(xa_air_v_op_arg1(arg_op))
    else:
        ins = al_vec_ref(insts, i)
        op = xa_air_inst_op(ins)
        opstr = (op if stringp(op) else str(op))
        dsts = xa_air_inst_dsts(ins)
        args = xa_air_inst_args(ins)
        d0 = (xa_air_v_dst_name(head(dsts)) if pairp(dsts) else None)
        if (not stringp(d0)):
            return xa_air_opt_l_scan_pred_selects(insts, al_wrap((i + 1)), n, def_m, sel_m, arg_op)
        elif (al_equal(opstr, "h.const") and pairp(args)):
            atag = xa_air_v_op_tag(nth(0, args))
            if al_eq(atag, sym("imm-nil")):
                return xa_air_opt_l_scan_pred_selects(insts, al_wrap((i + 1)), n, map_put(def_m, d0, [sym("const-nil")]), sel_m, arg_op)
            elif (al_eq(atag, sym("imm-t")) or
                al_eq(atag, sym("imm-sym")) or
                al_eq(atag, sym("imm-i")) or
                al_eq(atag, sym("imm-f")) or
                al_eq(atag, sym("imm-str")) or
                al_eq(atag, sym("imm-data"))):
                return xa_air_opt_l_scan_pred_selects(insts, al_wrap((i + 1)), n, map_put(def_m, d0, [sym("const-non-nil")]), sel_m, arg_op)
            else:
                return xa_air_opt_l_scan_pred_selects(insts, al_wrap((i + 1)), n, def_m, sel_m, arg_op)
        elif al_equal(opstr, "l.tag"):
            return xa_air_opt_l_scan_pred_selects(insts, al_wrap((i + 1)), n, map_put(def_m, d0, [sym("const-non-nil")]), sel_m, arg_op)
        elif (al_equal(opstr, "l.select") and pairp(args) and pairp(tail(args)) and pairp(tail(tail(args)))):
            c_op = nth(0, args)
            tk = xa_air_opt_val_kind(nth(1, args), def_m)
            fk = xa_air_opt_val_kind(nth(2, args), def_m)
            nsel = (
                map_put(sel_m, d0, [c_op, al_eq(tk, sym("k-non-nil"))])
                if (al_eq(xa_air_v_op_tag(c_op), sym("var")) and
                    (not (tk is None)) and
                    (not (fk is None)) and
                    (not al_eq(tk, fk)))
                else sel_m
            )
            return xa_air_opt_l_scan_pred_selects(insts, al_wrap((i + 1)), n, def_m, nsel, arg_op)
        else:
            return xa_air_opt_l_scan_pred_selects(insts, al_wrap((i + 1)), n, def_m, sel_m, arg_op)

# Follows chains of parameterless and identity-forwarding passthrough-jump blocks (up to 32 hops, cycle-guarded).
def xa_air_opt_l_resolve_blkref(bref, pt_m, visited, steps):
    if ((steps >= 32) or (not (pairp(bref) and al_eq(head(bref), sym("blk-ref"))))):
        return bref
    else:
        bname = nth(1, bref)
        bargs = nth(2, bref)
        if (bname in visited):
            return bref
        else:
            tgt = pt_m.get(bname)
            if (tgt is None):
                return bref
            elif ((bargs is None) and pairp(tgt) and al_eq(head(tgt), sym("blk-ref"))):
                return xa_air_opt_l_resolve_blkref(tgt, pt_m, map_put(visited, bname, True), al_wrap((steps + 1)))
            elif (pairp(bargs) and
                pairp(tgt) and
                al_eq(head(tgt), sym("fwd-id")) and
                al_num_eq(xa_list_len(bargs), head(tail(tgt)))):
                return xa_air_opt_l_resolve_blkref([sym("blk-ref"), tail(tail(tgt)), bargs], pt_m, map_put(visited, bname, True), al_wrap((steps + 1)))
            else:
                return bref

# Threads passthrough targets inside a single 'blk-ref or 'sw-arm operand.
def xa_air_opt_l_thread_op(opnd, pt_m):
    if (not pairp(opnd)):
        return cons(opnd, None)
    else:
        tag = head(opnd)
        if al_eq(tag, sym("blk-ref")):
            res = xa_air_opt_l_resolve_blkref(opnd, pt_m, {}, 0)
            return cons(res, al_bool((not al_eq(res, opnd))))
        elif al_eq(tag, sym("sw-arm")):
            bref = nth(2, opnd)
            res = xa_air_opt_l_resolve_blkref(bref, pt_m, {}, 0)
            if al_eq(res, bref):
                return cons(opnd, None)
            else:
                return cons([sym("sw-arm"), nth(1, opnd), res], True)
        else:
            return cons(opnd, None)

# Threads passthrough targets across an operand list for terminators or h.case instructions.
def xa_air_opt_l_thread_ops(ops, pt_m, acc, chg):
    if (ops is None):
        return cons(reverse(acc), chg)
    else:
        r = xa_air_opt_l_thread_op(head(ops), pt_m)
        return xa_air_opt_l_thread_ops(tail(ops), pt_m, cons(head(r), acc), (chg if al_truthy(chg) else tail(r)))

# Threads one `br` arm passing branch condition `cname` (known `truth-p` on this arm) into a `b1-direct` cbr block.
def xa_air_opt_l_thread_br_arm(bref, cname, truth_p, pt_m, cbr_m):
    if (not al_eq(xa_air_v_op_tag(bref), sym("blk-ref"))):
        return cons(bref, None)
    else:
        bname = xa_air_v_op_arg1(bref)
        bargs = xa_air_v_op_arg2(bref)
        if (pairp(bargs) and
            (tail(bargs) is None) and
            al_eq(xa_air_v_op_tag(head(bargs)), sym("var")) and
            al_equal(xa_air_v_op_arg1(head(bargs)), cname)):
            cbr = cbr_m.get(bname)
            if ((not (cbr is None)) and al_eq(nth(0, cbr), sym("b1-direct"))):
                raw = (nth(1, cbr) if al_truthy(truth_p) else nth(2, cbr))
                res = (raw if al_num_eq(al_len(pt_m), 0) else xa_air_opt_l_resolve_blkref(raw, pt_m, {}, 0))
                return cons(res, True)
            else:
                return cons(bref, None)
        else:
            return cons(bref, None)

# Rewrites a jump passing a b1 or boolean-selected val, or a br arm passing its own condition, into a cbr-m join block.
def xa_air_opt_l_thread_cbr_term(term, insts, pt_m, cbr_m):
    if ((term is None) or al_num_eq(al_len(cbr_m), 0)):
        return cons(term, None)
    else:
        top = str(xa_air_term_op(term))
        targs = xa_air_term_args(term)
        if (al_equal(top, "br") and
            pairp(targs) and
            pairp(tail(targs)) and
            pairp(tail(tail(targs))) and
            al_eq(xa_air_v_op_tag(nth(0, targs)), sym("var"))):
            cname = xa_air_v_op_arg1(nth(0, targs))
            tr = xa_air_opt_l_thread_br_arm(nth(1, targs), cname, True, pt_m, cbr_m)
            fr = xa_air_opt_l_thread_br_arm(nth(2, targs), cname, None, pt_m, cbr_m)
            if (al_truthy(tail(tr)) or al_truthy(tail(fr))):
                return cons(
                    xa_air_mk_term(
                        "br",
                        [nth(0, targs), head(tr), head(fr)],
                        xa_air_term_src(term),
                        xa_air_term_attrs(term)
                    ),
                    True
                )
            else:
                return cons(term, None)
        elif (not (al_equal(top, "jump") and
            pairp(targs) and
            (tail(targs) is None) and
            al_eq(xa_air_v_op_tag(head(targs)), sym("blk-ref")))):
            return cons(term, None)
        else:
            bref0 = head(targs)
            bref = (bref0 if al_num_eq(al_len(pt_m), 0) else xa_air_opt_l_resolve_blkref(bref0, pt_m, {}, 0))
            bname = xa_air_v_op_arg1(bref)
            bargs = xa_air_v_op_arg2(bref)
            cbr = (cbr_m.get(bname) if (pairp(bargs) and (tail(bargs) is None)) else None)
            if (cbr is None):
                return cons(term, None)
            else:
                arg_op = head(bargs)
                ckind = nth(0, cbr)
                t_ref0 = nth(1, cbr)
                f_ref0 = nth(2, cbr)
                t_ref = (t_ref0 if al_num_eq(al_len(pt_m), 0) else xa_air_opt_l_resolve_blkref(t_ref0, pt_m, {}, 0))
                f_ref = (f_ref0 if al_num_eq(al_len(pt_m), 0) else xa_air_opt_l_resolve_blkref(f_ref0, pt_m, {}, 0))
                if (not al_eq(xa_air_v_op_tag(arg_op), sym("var"))):
                    return cons(term, None)
                elif al_eq(ckind, sym("b1-direct")):
                    return cons(
                        xa_air_mk_term("br", [arg_op, t_ref, f_ref], xa_air_term_src(term), xa_air_term_attrs(term)),
                        True
                    )
                else:
                    si = xa_air_opt_l_scan_pred_selects(insts, 0, al_len(insts), {}, {}, arg_op)
                    want_non_nil_for_t = al_eq(ckind, sym("val-not-nil"))
                    if (si is None):
                        return cons(term, None)
                    elif (al_eq(si, sym("nil-val")) or al_eq(si, sym("non-nil-val"))):
                        target = (t_ref if al_eq(al_eq(si, sym("non-nil-val")), want_non_nil_for_t) else f_ref)
                        return cons(xa_air_mk_term("jump", [target], xa_air_term_src(term), xa_air_term_attrs(term)), True)
                    else:
                        flag_op = nth(0, si)
                        flag_to_t = al_eq(nth(1, si), want_non_nil_for_t)
                        return cons(
                            xa_air_mk_term(
                                "br",
                                [flag_op, (t_ref if al_truthy(flag_to_t) else f_ref), (f_ref if al_truthy(flag_to_t) else t_ref)],
                                xa_air_term_src(term),
                                xa_air_term_attrs(term)
                            ),
                            True
                        )

# Applies conditional-branch threading first and falls back to passthrough threading on jump/br/switch terminators.
def xa_air_opt_l_thread_term(term, insts, pt_m, cbr_m):
    if (term is None):
        return cons(None, None)
    else:
        cr = xa_air_opt_l_thread_cbr_term(term, insts, pt_m, cbr_m)
        t1 = head(cr)
        cchg = tail(cr)
        if (not (cchg is None)):
            return cons(xa_air_opt_collapse_same_br(t1), True)
        else:
            opstr = str(xa_air_term_op(t1))
            if ((al_len(pt_m) > 0) and
                (al_equal(opstr, "jump") or al_equal(opstr, "br") or al_equal(opstr, "switch"))):
                r = xa_air_opt_l_thread_ops(xa_air_term_args(t1), pt_m, None, None)
                if (tail(r) is None):
                    return cons(t1, None)
                else:
                    nt = xa_air_mk_term(xa_air_term_op(t1), head(r), xa_air_term_src(t1), xa_air_term_attrs(t1))
                    return cons((xa_air_opt_collapse_same_br(nt) if al_equal(opstr, "br") else nt), True)
            else:
                return cons(t1, None)

# Threads passthrough block references embedded inside h.case instructions within a block.
def xa_air_opt_l_thread_insts(insts, i, n, pt_m, acc, chg):
    if ((i >= n) or al_num_eq(al_len(pt_m), 0)):
        if ((chg is None) or al_num_eq(al_len(pt_m), 0)):
            return cons(insts, None)
        else:
            return cons(xa_air_list_to_vec(reverse(acc)), chg)
    else:
        ins = al_vec_ref(insts, i)
        op = xa_air_inst_op(ins)
        ir = (
            (
                lambda r:
                    (
                        cons(ins, None)
                        if (tail(r) is None)
                        else cons(
                            xa_air_mk_inst(
                                xa_air_inst_dsts(ins),
                                op,
                                head(r),
                                xa_air_inst_facts(ins),
                                xa_air_inst_src(ins),
                                xa_air_inst_attrs(ins)
                            ),
                            True
                        )
                    )
            )(xa_air_opt_l_thread_ops(xa_air_inst_args(ins), pt_m, None, None))
            if (al_equal(op, "h.case") or al_eq(op, sym("h.case")))
            else cons(ins, None)
        )
        return xa_air_opt_l_thread_insts(insts, al_wrap((i + 1)), n, pt_m, cons(head(ir), acc), (chg if al_truthy(chg) else tail(ir)))

# Applies instruction (optional h.case scan) and terminator jump threading across every block in a function.
def xa_air_opt_l_thread_blks_opt(blocks, b, nb, pt_m, cbr_m, scan_insts_p, acc, chg):
    if (b >= nb):
        return cons(xa_air_list_to_vec(reverse(acc)), chg)
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        ir = (
            xa_air_opt_l_thread_insts(insts, 0, al_len(insts), pt_m, None, None)
            if al_truthy(scan_insts_p)
            else cons(insts, None)
        )
        tr = xa_air_opt_l_thread_term(xa_air_blk_term(blk), insts, pt_m, cbr_m)
        bchg = al_or(tail(ir), lambda: tail(tr))
        nblk = (
            blk
            if (bchg is None)
            else xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                head(ir),
                head(tr),
                xa_air_blk_attrs(blk)
            )
        )
        return xa_air_opt_l_thread_blks_opt(blocks, al_wrap((b + 1)), nb, pt_m, cbr_m, scan_insts_p, cons(nblk, acc), (chg if al_truthy(chg) else bchg))

# Orchestrates AIR-L passthrough and boolean-select conditional jump threading, optionally skipping h.case scans.
def xa_air_opt_l_jump_thread_core_opt(blocks, scan_insts_p):
    nb = al_len(blocks)
    maps = xa_air_opt_l_pt_cbr_maps(blocks, nb)
    pt_m = head(maps)
    cbr_m = tail(maps)
    if (al_num_eq(al_len(pt_m), 0) and al_num_eq(al_len(cbr_m), 0)):
        return cons(blocks, None)
    else:
        return xa_air_opt_l_thread_blks_opt(blocks, 0, nb, pt_m, cbr_m, scan_insts_p, None, None)

# Orchestrates AIR-L passthrough and boolean-select conditional jump threading over a block vector.
def xa_air_opt_l_jump_thread_core(blocks):
    return xa_air_opt_l_jump_thread_core_opt(blocks, True)

# Combined AIR-L CFG cleanup pass: jump threading -> unreachable block pruning -> `!map` reverse-RPO DCE (reusing RPO & `blkidx`,
# falling back to use-count DCE whenever handler blocks or `h.case` instructions exist).
def xa_air_opt_l_cfg_dce(fn):
    blocks0 = xa_air_fn_blocks(fn)
    blkidx0 = xa_air_fn_blkidx(fn)
    tr = xa_air_opt_l_jump_thread_core(blocks0)
    pr = xa_air_opt_prune_unreachable_with_rpo(head(tr), blkidx0, None)
    pblks = nth(0, pr)
    exc = al_or(
        xa_air_opt_has_handler_p(pblks, 0, al_len(pblks)),
        lambda: xa_air_opt_rpo_has_hcase_p(nth(3, pr), pblks)
    )
    dr = xa_air_opt_dce_after_prune(pr, exc)
    if (al_truthy(tail(tr)) or al_truthy(nth(2, pr)) or al_truthy(tail(dr))):
        return xa_air_opt_rebuild_fn_bi(fn, head(dr), nth(1, pr))
    else:
        return fn

# Zero-live-range boolean constant folding for dominated `sandbox != 2` and `wp > 0` guards in AIR-L.
# Every folded predicate becomes a compile-time b1 constant without extending any SSA live range (MIR Rule R1).
# True for FFI runtime calls that enforce the Tier-1 `sandbox == 2` trap on entry and never mutate TC[sandbox].
def xa_air_opt_l_sbpos_rt_gated_p(rtn):
    return (
        al_equal(rtn, "rt_ffi_find_json_special") or
        (
            al_equal(rtn, "rt_ffi_skip_json_ws") or
            (
                al_equal(rtn, "rt_ffi_span_eq") or
                (
                    al_equal(rtn, "rt_ffi_memeq") or
                    (
                        al_equal(rtn, "rt_ffi_copy_at") or
                        (
                            al_equal(rtn, "rt_ffi_memcpy") or
                            (
                                al_equal(rtn, "rt_ffi_memset") or
                                (
                                    al_equal(rtn, "rt_ffi_read_u8") or
                                    (
                                        al_equal(rtn, "rt_ffi_write_u8") or
                                        (
                                            al_equal(rtn, "rt_ffi_read_i64") or
                                            (
                                                al_equal(rtn, "rt_ffi_read_i64_fx") or
                                                (
                                                    al_equal(rtn, "rt_ffi_write_i64") or
                                                    (
                                                        al_equal(rtn, "rt_ffi_read_i32") or
                                                        (
                                                            al_equal(rtn, "rt_ffi_read_u32") or
                                                            (
                                                                al_equal(rtn, "rt_ffi_write_i32") or
                                                                (
                                                                    al_equal(rtn, "rt_ffi_read_u32_be") or
                                                                    (
                                                                        al_equal(rtn, "rt_ffi_write_u32_be") or
                                                                        (
                                                                            al_equal(rtn, "rt_ffi_read_u64_be") or
                                                                            (
                                                                                al_equal(rtn, "rt_ffi_write_u64_be") or
                                                                                (
                                                                                    al_equal(rtn, "rt_ffi_read_f64") or
                                                                                    (
                                                                                        al_equal(rtn, "rt_ffi_write_f64") or
                                                                                        (
                                                                                            al_equal(rtn, "rt_ffi_read_f32") or
                                                                                            (
                                                                                                al_equal(rtn, "rt_ffi_write_f32") or
                                                                                                (
                                                                                                    al_equal(rtn, "rt_ffi_f64_dot_ptr_u") or
                                                                                                    (
                                                                                                        al_equal(rtn, "rt_ffi_parse_f64_to") or
                                                                                                        (
                                                                                                            al_equal(rtn, "rt_ffi_scan_copy_json_str") or
                                                                                                            (
                                                                                                                al_equal(rtn, "rt_ffi_parse_i64_to") or
                                                                                                                (
                                                                                                                    al_equal(rtn, "rt_ffi_read_leb128_to") or
                                                                                                                    (
                                                                                                                        al_equal(rtn, "rt_ffi_read_zigzag_to") or
                                                                                                                        (
                                                                                                                            al_equal(rtn, "rt_ffi_read_zigzag_array") or
                                                                                                                            (
                                                                                                                                al_equal(rtn, "rt_ffi_write_leb128") or
                                                                                                                                (
                                                                                                                                    al_equal(rtn, "rt_ffi_write_zigzag") or
                                                                                                                                    (
                                                                                                                                        al_equal(rtn, "rt_ffi_write_zigzag_from") or
                                                                                                                                        (
                                                                                                                                            al_equal(rtn, "rt_ffi_write_zigzag_array") or
                                                                                                                                            (al_equal(rtn, "rt_ffi_write_bytes") or al_equal(rtn, "rt_ffi_write_i64_dec"))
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

# True for verified call.rt targets that cannot mutate TC[sandbox] (Tier-1 FFI, read-only scan/string, pure numeric).
def xa_air_opt_l_sbpos_rt_pure_p(rtn):
    return al_or(
        xa_air_opt_l_sbpos_rt_gated_p(rtn),
        lambda: (
            al_equal(rtn, "rt_b_bytes_find_json_special") or
            (
                al_equal(rtn, "rt_b_bytes_skip_json_ws") or
                (
                    al_equal(rtn, "rt_b_bytes_find_byte") or
                    (
                        al_equal(rtn, "rt_b_bytes_find_byte_in") or
                        (
                            al_equal(rtn, "rt_b_bytes_find_html_special") or
                            (
                                al_equal(rtn, "rt_b_bytes_u32_at") or
                                (
                                    al_equal(rtn, "rt_b_string_eq_at") or
                                    (
                                        al_equal(rtn, "rt_b_char_code_at") or
                                        (
                                            al_equal(rtn, "rt_add2") or
                                            (
                                                al_equal(rtn, "rt_sub2") or
                                                (
                                                    al_equal(rtn, "rt_mul2") or
                                                    (
                                                        al_equal(rtn, "rt_add2_fold") or
                                                        (
                                                            al_equal(rtn, "rt_sub2_fold") or
                                                            (
                                                                al_equal(rtn, "rt_mul2_fold") or
                                                                (
                                                                    al_equal(rtn, "rt_b_lt") or
                                                                    (
                                                                        al_equal(rtn, "rt_b_le") or
                                                                        (
                                                                            al_equal(rtn, "rt_b_gt") or
                                                                            (al_equal(rtn, "rt_b_ge") or (al_equal(rtn, "rt_b_eq") or al_equal(rtn, "rt_f64_unbox")))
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

# Allowlist of non-call AIR-L/AIR-H instructions that cannot mutate TC[sandbox] (all stores/calls clear by default).
def xa_air_opt_l_sbpos_safe_op_p(op):
    if (al_len(op) < 3):
        return None
    else:
        c0 = al_at(op, 0)
        c2 = al_at(op, 2)
        if al_num_eq(c0, 104):
            return (
                al_equal(op, "h.const") or
                (
                    al_equal(op, "h.refine") or
                    (al_equal(op, "h.check") or (al_equal(op, "h.is") or al_equal(op, "h.copy")))
                )
            )
        elif (not al_num_eq(c0, 108)):
            return None
        elif al_num_eq(c2, 97):
            return (al_equal(op, "l.add") or (al_equal(op, "l.add.ovf") or al_equal(op, "l.and")))
        elif al_num_eq(c2, 98):
            return (al_equal(op, "l.bits.f64") or (al_equal(op, "l.bitcast") or al_equal(op, "l.bswap")))
        elif al_num_eq(c2, 99):
            return (
                al_equal(op, "l.copy") or
                (
                    al_equal(op, "l.clz") or
                    (
                        al_equal(op, "l.ctz") or
                        (
                            al_equal(op, "l.cvt.f64.f32") or
                            (
                                al_equal(op, "l.cvt.f32.f64") or
                                (al_equal(op, "l.cvt.f64.i64") or al_equal(op, "l.cvt.i64.f64"))
                            )
                        )
                    )
                )
            )
        elif al_num_eq(c2, 101):
            return al_equal(op, "l.eq")
        elif al_num_eq(c2, 102):
            return (
                al_equal(op, "l.fix.word") or
                (
                    al_equal(op, "l.fadd") or
                    (
                        al_equal(op, "l.fsub") or
                        (
                            al_equal(op, "l.fmul") or
                            (
                                al_equal(op, "l.fdiv") or
                                (
                                    al_equal(op, "l.feq") or
                                    (
                                        al_equal(op, "l.flt") or
                                        (
                                            al_equal(op, "l.fle") or
                                            (
                                                al_equal(op, "l.fgt") or
                                                (
                                                    al_equal(op, "l.fge") or
                                                    (
                                                        al_equal(op, "l.fne") or
                                                        (
                                                            al_equal(op, "l.f64.to.i64") or
                                                            (
                                                                al_equal(op, "l.f64.bits") or
                                                                (
                                                                    al_equal(op, "l.fmin") or
                                                                    (
                                                                        al_equal(op, "l.fmax") or
                                                                        (
                                                                            al_equal(op, "l.fcmp") or
                                                                            (
                                                                                al_equal(op, "l.fsqrt") or
                                                                                (
                                                                                    al_equal(op, "l.ffloor") or
                                                                                    (
                                                                                        al_equal(op, "l.fceil") or
                                                                                        (al_equal(op, "l.ftrunc") or (al_equal(op, "l.fma") or al_equal(op, "l.fmsub")))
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
        elif al_num_eq(c2, 103):
            return (al_equal(op, "l.gt") or al_equal(op, "l.ge"))
        elif al_num_eq(c2, 105):
            return (al_equal(op, "l.i64.to.ptr") or al_equal(op, "l.i64.to.f64"))
        elif al_num_eq(c2, 108):
            return (
                al_equal(op, "l.load") or
                (
                    al_equal(op, "l.loadx") or
                    (al_equal(op, "l.load.imm") or (al_equal(op, "l.lt") or al_equal(op, "l.le")))
                )
            )
        elif al_num_eq(c2, 109):
            return (al_equal(op, "l.mul") or (al_equal(op, "l.mul.ovf") or al_equal(op, "l.memcpy")))
        elif al_num_eq(c2, 110):
            return (
                al_equal(op, "l.ne") or
                (al_equal(op, "l.neg") or (al_equal(op, "l.not") or al_equal(op, "l.nop")))
            )
        elif al_num_eq(c2, 111):
            return al_equal(op, "l.or")
        elif al_num_eq(c2, 112):
            return (al_equal(op, "l.ptr.to.i64") or al_equal(op, "l.popcnt"))
        elif al_num_eq(c2, 115):
            return (
                al_equal(op, "l.sub") or
                (
                    al_equal(op, "l.sub.ovf") or
                    (
                        al_equal(op, "l.shl") or
                        (
                            al_equal(op, "l.shr") or
                            (
                                al_equal(op, "l.sar") or
                                (
                                    al_equal(op, "l.select") or
                                    (al_equal(op, "l.sext") or (al_equal(op, "l.store") or al_equal(op, "l.storex")))
                                )
                            )
                        )
                    )
                )
            )
        elif al_num_eq(c2, 116):
            return (al_equal(op, "l.tag") or (al_equal(op, "l.tc.load") or al_equal(op, "l.trunc")))
        elif al_num_eq(c2, 117):
            return (
                al_equal(op, "l.untag") or
                (
                    al_equal(op, "l.ult") or
                    (al_equal(op, "l.ule") or (al_equal(op, "l.ugt") or al_equal(op, "l.uge")))
                )
            )
        elif al_num_eq(c2, 118):
            return al_equal(op, "l.val.bits")
        elif al_num_eq(c2, 120):
            return al_equal(op, "l.xor")
        elif al_num_eq(c2, 122):
            return al_equal(op, "l.zext")
        else:
            return None

# True when an instruction is a canonical unindexed `(l.tc.load (type i64) (sym sandbox))` with no special attrs.
def xa_air_opt_l_sbpos_tc_sb_p(op, args, attrs):
    return (
        al_equal(op, "l.tc.load") and
        (
            al_bool((attrs is None)) and
            (
                pairp(args) and
                (
                    pairp(tail(args)) and
                    (
                        al_bool((tail(tail(args)) is None)) and
                        (
                            al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")) and
                            (
                                al_equal(str(xa_air_v_op_arg1(head(args))), "i64") and
                                (
                                    al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-sym")) and
                                    al_equal(str(xa_air_v_op_arg1(nth(1, args))), "sandbox")
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# Returns the SSA var name when `args` holds one `'var` and one `(imm-i want)` in either order, else nil.
def xa_air_opt_l_sbpos_var_imm(args, want):
    if (pairp(args) and pairp(tail(args)) and (tail(tail(args)) is None)):
        a = head(args)
        b = nth(1, args)
        if (al_eq(xa_air_v_op_tag(a), sym("var")) and
            al_eq(xa_air_v_op_tag(b), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(b), want)):
            return xa_air_v_op_arg1(a)
        elif (al_eq(xa_air_v_op_tag(b), sym("var")) and
            al_eq(xa_air_v_op_tag(a), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(a), want)):
            return xa_air_v_op_arg1(b)
        else:
            return None
    else:
        return None

# Returns the SSA var name `v` for `(l.gt v (i 0))` or `(l.lt (i 0) v)`, else nil.
def xa_air_opt_l_sbpos_gt0_var(op, args):
    if (pairp(args) and pairp(tail(args)) and (tail(tail(args)) is None)):
        a = head(args)
        b = nth(1, args)
        if (al_equal(op, "l.gt") and
            al_eq(xa_air_v_op_tag(a), sym("var")) and
            al_eq(xa_air_v_op_tag(b), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(b), 0)):
            return xa_air_v_op_arg1(a)
        elif (al_equal(op, "l.lt") and
            al_eq(xa_air_v_op_tag(a), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(a), 0) and
            al_eq(xa_air_v_op_tag(b), sym("var"))):
            return xa_air_v_op_arg1(b)
        else:
            return None
    else:
        return None

# Extracts an SSA var name from `(nth k args)` when the operand is `'var`, else nil. Used to record proven
# non-null pointer slots on return from verified FFI runtime calls.
def xa_air_opt_l_sbpos_nth_var_name(args, k):
    n = xa_list_len(args)
    if (k < n):
        a = nth(k, args)
        if ((not (a is None)) and al_eq(xa_air_v_op_tag(a), sym("var"))):
            return xa_air_v_op_arg1(a)
        else:
            return None
    else:
        return None

# Puts `v` into `m` when `v` is non-nil; returns `m` unchanged otherwise.
def xa_air_opt_l_sbpos_maybe_put(m, v):
    if (v is None):
        return m
    else:
        return map_put(m, v, True)

# Records proven (val.bits p) > 0 on canonical user-space platforms (< 2^63); never populate with weaker !=0 facts pointer arguments guaranteed on normal return from verified FFI runtime calls.
def xa_air_opt_l_sbpos_rt_nz_args(rtn, args, zero_m, nz_m):
    a1 = (nth(1, args) if pairp(tail(args)) else None)
    p1 = (
        xa_air_v_op_arg1(a1)
        if ((not (a1 is None)) and al_eq(xa_air_v_op_tag(a1), sym("var")))
        else None
    )
    if (p1 is None):
        return nz_m
    elif (al_equal(rtn, "rt_ffi_find_json_special") or
        al_equal(rtn, "rt_ffi_skip_json_ws") or
        al_equal(rtn, "rt_ffi_span_eq") or
        al_equal(rtn, "rt_ffi_memset")):
        return map_put(nz_m, p1, True)
    elif al_equal(rtn, "rt_ffi_memcpy"):
        m1 = map_put(nz_m, p1, True)
        a2 = (nth(2, args) if pairp(tail(tail(args))) else None)
        if ((not (a2 is None)) and al_eq(xa_air_v_op_tag(a2), sym("var"))):
            return map_put(m1, xa_air_v_op_arg1(a2), True)
        else:
            return m1
    elif (al_equal(rtn, "rt_ffi_copy_at") or
        al_equal(rtn, "rt_ffi_memeq") or
        al_equal(rtn, "rt_ffi_write_zigzag_from") or
        al_equal(rtn, "rt_ffi_write_zigzag_array")):
        m1 = map_put(nz_m, p1, True)
        a3 = (nth(3, args) if (pairp(tail(tail(args))) and pairp(tail(tail(tail(args))))) else None)
        if ((not (a3 is None)) and al_eq(xa_air_v_op_tag(a3), sym("var"))):
            return map_put(m1, xa_air_v_op_arg1(a3), True)
        else:
            return m1
    elif (al_equal(rtn, "rt_ffi_scan_copy_json_str") or
        al_equal(rtn, "rt_ffi_parse_i64_to") or
        al_equal(rtn, "rt_ffi_parse_f64_to") or
        al_equal(rtn, "rt_ffi_read_leb128_to") or
        al_equal(rtn, "rt_ffi_read_zigzag_to") or
        al_equal(rtn, "rt_ffi_read_zigzag_array")):
        m1 = map_put(nz_m, p1, True)
        return xa_air_opt_l_sbpos_maybe_put(m1, xa_air_opt_l_sbpos_nth_var_name(args, 4))
    elif (al_equal(rtn, "rt_ffi_read_u8") or
        al_equal(rtn, "rt_ffi_write_u8") or
        al_equal(rtn, "rt_ffi_read_i64") or
        al_equal(rtn, "rt_ffi_read_i64_fx") or
        al_equal(rtn, "rt_ffi_write_i64") or
        al_equal(rtn, "rt_ffi_read_i32") or
        al_equal(rtn, "rt_ffi_read_u32") or
        al_equal(rtn, "rt_ffi_write_i32") or
        al_equal(rtn, "rt_ffi_read_u32_be") or
        al_equal(rtn, "rt_ffi_write_u32_be") or
        al_equal(rtn, "rt_ffi_read_u64_be") or
        al_equal(rtn, "rt_ffi_write_u64_be") or
        al_equal(rtn, "rt_ffi_read_f64") or
        al_equal(rtn, "rt_ffi_write_f64") or
        al_equal(rtn, "rt_ffi_read_f32") or
        al_equal(rtn, "rt_ffi_write_f32") or
        al_equal(rtn, "rt_ffi_write_leb128") or
        al_equal(rtn, "rt_ffi_write_zigzag") or
        al_equal(rtn, "rt_ffi_write_bytes") or
        al_equal(rtn, "rt_ffi_write_i64_dec") or
        al_equal(rtn, "rt_ffi_ptr_add")):
        return map_put(nz_m, p1, True)
    else:
        return nz_m

# True when a `call.rt` target is verified to return a tagged fixnum on every normal-return path.
def xa_air_opt_l_sbpos_rt_fix_ret_p(rtn):
    return (
        al_equal(rtn, "rt_ffi_read_u8") or
        (
            al_equal(rtn, "rt_ffi_read_i64_fx") or
            (
                al_equal(rtn, "rt_ffi_read_i32") or
                (
                    al_equal(rtn, "rt_ffi_read_u32") or
                    (
                        al_equal(rtn, "rt_ffi_read_u32_be") or
                        (
                            al_equal(rtn, "rt_ffi_scan_copy_json_str") or
                            (
                                al_equal(rtn, "rt_ffi_parse_i64_to") or
                                (
                                    al_equal(rtn, "rt_ffi_parse_f64_to") or
                                    (
                                        al_equal(rtn, "rt_ffi_read_leb128_to") or
                                        (
                                            al_equal(rtn, "rt_ffi_read_zigzag_to") or
                                            (
                                                al_equal(rtn, "rt_ffi_read_zigzag_array") or
                                                (
                                                    al_equal(rtn, "rt_ffi_write_leb128") or
                                                    (
                                                        al_equal(rtn, "rt_ffi_write_zigzag") or
                                                        (
                                                            al_equal(rtn, "rt_ffi_write_zigzag_from") or
                                                            (
                                                                al_equal(rtn, "rt_ffi_write_zigzag_array") or
                                                                (
                                                                    al_equal(rtn, "rt_ffi_write_bytes") or
                                                                    (
                                                                        al_equal(rtn, "rt_ffi_write_i64_dec") or
                                                                        (al_equal(rtn, "rt_ffi_find_json_special") or al_equal(rtn, "rt_ffi_skip_json_ws"))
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

# True when operand `opnd` is a proven fixnum SSA variable under `fix-v` (raw `'imm-i` immediates are never
# treated as tagged `val` fixnums, preventing any unboxed-immediate confusion on `l.select` or block edges).
def xa_air_opt_l_sbpos_op_is_fix_p(opnd, ptype, fix_v):
    return (al_eq(xa_air_v_op_tag(opnd), sym("var")) and al_bool((xa_air_v_op_arg1(opnd) in fix_v)))

# True for instruction forms that introduce a fresh provably-fix-tagged value: `l.fix.word`, any
# instruction whose refinement facts already carry the "fix" bit, fixnum `h.const` / copy / refine / select,
# or single-dst `call.rt` to a runtime routine proven to always return a tagged fixnum on normal return.
def xa_air_opt_l_sbpos_def_adds_fix_p(op, ins, fix_v):
    if al_equal(op, "l.fix.word"):
        return True
    elif al_truthy(xa_air_v_has_fact_p(xa_air_inst_facts(ins), "fix")):
        return True
    elif al_equal(op, "h.const"):
        dsts = xa_air_inst_dsts(ins)
        args = xa_air_inst_args(ins)
        return (
            (
                (
                    (
                        (
                            (
                                xa_air_l_fixnum_fits(xa_air_v_op_arg1(head(args)))
                                if al_eq(xa_air_v_op_tag(head(args)), sym("imm-i"))
                                else None
                            )
                            if al_equal(str(xa_air_v_param_type(head(dsts))), "val")
                            else None
                        )
                        if (tail(args) is None)
                        else None
                    )
                    if pairp(args)
                    else None
                )
                if (tail(dsts) is None)
                else None
            )
            if pairp(dsts)
            else None
        )
    elif (al_equal(op, "h.refine") or al_equal(op, "h.copy") or al_equal(op, "l.copy")):
        args = xa_air_inst_args(ins)
        return (
            pairp(args) and
            (
                al_eq(xa_air_v_op_tag(head(args)), sym("var")) and
                al_bool((xa_air_v_op_arg1(head(args)) in fix_v))
            )
        )
    elif al_equal(op, "l.select"):
        dsts = xa_air_inst_dsts(ins)
        args = xa_air_inst_args(ins)
        return (
            (
                (
                    (
                        (
                            (
                                lambda dty:
                                    (
                                        (
                                            xa_air_opt_l_sbpos_op_is_fix_p(nth(2, args), dty, fix_v)
                                            if al_truthy(xa_air_opt_l_sbpos_op_is_fix_p(nth(1, args), dty, fix_v))
                                            else None
                                        )
                                        if al_equal(str(dty), "val")
                                        else None
                                    )
                            )(xa_air_v_param_type(head(dsts)))
                            if pairp(tail(tail(args)))
                            else None
                        )
                        if pairp(tail(args))
                        else None
                    )
                    if pairp(args)
                    else None
                )
                if (tail(dsts) is None)
                else None
            )
            if pairp(dsts)
            else None
        )
    elif al_equal(op, "call.rt"):
        args = xa_air_inst_args(ins)
        a0 = (head(args) if pairp(args) else None)
        return (
            (
                xa_air_opt_l_sbpos_rt_fix_ret_p(str(xa_air_v_op_arg1(a0)))
                if al_eq(xa_air_v_op_tag(a0), sym("imm-sym"))
                else None
            )
            if (not (a0 is None))
            else None
        )
    else:
        return None

# Seeds the entry fix-v set from function parameters (block 0's params) that carry the "fix" refinement fact,
# so closed-world guard-elided `i64`/fixnum params participate in the `(l.gt (l.val.bits p) 0)` fold.
def xa_air_opt_l_sbpos_init_fix_v_params(params, acc):
    if (params is None):
        return acc
    else:
        p = head(params)
        return xa_air_opt_l_sbpos_init_fix_v_params(tail(params), (
            map_put(acc, xa_air_v_param_name(p), True)
            if al_truthy(xa_air_v_has_fact_p(xa_air_v_param_facts(p), "fix"))
            else acc
        ))

# Unified in-place `!map` prescan over reachable blocks in RPO order, tracking `has-cand` and `has-sb` (`l.tc.load sandbox`).
# local
# !unique: zero_m: !map, vb_m: !map, a7_m: !map, fix_m: !map, nfix_m: !map, gt0_m: !map
def xa_air_opt_l_sbpos_prescan_u(rpo, blocks: list[Any], insts, i: int, ni: int, has_cand, has_sb, zero_m: dict[Any, Any], vb_m: dict[Any, Any], a7_m: dict[Any, Any], fix_m: dict[Any, Any], nfix_m: dict[Any, Any], gt0_m: dict[Any, Any]):
    if (i < ni):
        ins = al_vec_ref(insts, i)
        op0 = xa_air_inst_op(ins)
        op = (op0 if stringp(op0) else str(op0))
        c0 = (al_at(op, 0) if (al_len(op) > 2) else 0)
        c2 = (al_at(op, 2) if (al_len(op) > 2) else 0)
        if (not ((al_num_eq(c0, 104) and al_num_eq(c2, 99)) or
            (al_num_eq(c0, 108) and
                (al_num_eq(c2, 118) or
                    al_num_eq(c2, 97) or
                    al_num_eq(c2, 101) or
                    al_num_eq(c2, 110) or
                    al_num_eq(c2, 103) or
                    al_num_eq(c2, 108) or
                    al_num_eq(c2, 116))))):
            return xa_air_opt_l_sbpos_prescan_u(rpo, blocks, insts, al_wrap((i + 1)), ni, has_cand, has_sb, zero_m, vb_m, a7_m, fix_m, nfix_m, gt0_m)
        else:
            dsts = xa_air_inst_dsts(ins)
            d0 = (xa_air_v_dst_name(head(dsts)) if (pairp(dsts) and (tail(dsts) is None)) else None)
            args = xa_air_inst_args(ins)
            z_hit = (
                al_bool((not (d0 is None))) and
                (
                    al_bool(al_num_eq(c0, 104)) and
                    (
                        al_equal(op, "h.const") and
                        (
                            pairp(args) and
                            (
                                al_bool((tail(args) is None)) and
                                (al_eq(xa_air_v_op_tag(head(args)), sym("imm-i")) and al_equal(xa_air_v_op_arg1(head(args)), 0))
                            )
                        )
                    )
                )
            )
            vb_hit = (
                al_bool((not (d0 is None))) and
                (
                    al_bool(al_num_eq(c2, 118)) and
                    (
                        al_equal(op, "l.val.bits") and
                        (
                            pairp(args) and
                            (al_bool((tail(args) is None)) and al_eq(xa_air_v_op_tag(head(args)), sym("var")))
                        )
                    )
                )
            )
            vb1: dict[Any, Any] = (map_put(vb_m, d0, xa_air_v_op_arg1(head(args))) if al_truthy(vb_hit) else vb_m)  # !unique
            a7v = (
                xa_air_opt_l_sbpos_var_imm(args, 7)
                if ((not (d0 is None)) and al_num_eq(c2, 97) and al_equal(op, "l.and"))
                else None
            )
            a71: dict[Any, Any] = (map_put(a7_m, d0, vb1.get(a7v)) if ((not (a7v is None)) and (a7v in vb1)) else a7_m)  # !unique
            eq0v = (
                xa_air_opt_l_sbpos_var_imm(args, 0)
                if ((not (d0 is None)) and al_num_eq(c2, 101) and al_equal(op, "l.eq"))
                else None
            )
            fix_val = (a71.get(eq0v) if (not (eq0v is None)) else None)
            fix_hit = al_bool((not (fix_val is None)))
            ne0v = (
                xa_air_opt_l_sbpos_var_imm(args, 0)
                if ((not (d0 is None)) and al_num_eq(c2, 110) and al_equal(op, "l.ne"))
                else None
            )
            nfix_val = (a71.get(ne0v) if (not (ne0v is None)) else None)
            nfix_hit = al_bool((not (nfix_val is None)))
            gtv = (
                xa_air_opt_l_sbpos_gt0_var(op, args)
                if ((al_num_eq(c2, 103) or al_num_eq(c2, 108)) and (not (d0 is None)))
                else None
            )
            sb_hit = (xa_air_opt_l_sbpos_tc_sb_p(op, args, xa_air_inst_attrs(ins)) if al_num_eq(c2, 116) else None)
            return xa_air_opt_l_sbpos_prescan_u(rpo, blocks, insts, al_wrap((i + 1)), ni, (
                has_cand
                if al_truthy(has_cand)
                else (
                    sb_hit
                    if al_truthy(sb_hit)
                    else (True if (not (gtv is None)) else (fix_hit if al_truthy(fix_hit) else nfix_hit))
                )
            ), (has_sb if al_truthy(has_sb) else sb_hit), (map_put(zero_m, d0, True) if al_truthy(z_hit) else zero_m), vb1, a71, (map_put(fix_m, d0, fix_val) if al_truthy(fix_hit) else fix_m), (map_put(nfix_m, d0, nfix_val) if al_truthy(nfix_hit) else nfix_m), (map_put(gt0_m, d0, gtv) if (not (gtv is None)) else gt0_m))
    elif (rpo is None):
        return [has_cand, zero_m, vb_m, fix_m, nfix_m, gt0_m, has_sb]
    else:
        nis = xa_air_blk_insts(al_vec_ref(blocks, head(rpo)))
        return xa_air_opt_l_sbpos_prescan_u(tail(rpo), blocks, nis, 0, al_len(nis), has_cand, has_sb, zero_m, vb_m, a7_m, fix_m, nfix_m, gt0_m)

# Prescans all reachable blocks in RPO order using in-place `!map`s so every SSA def is seen before its uses.
def xa_air_opt_l_sbpos_prescan_rpo(rpo, blocks, has_cand, zero_m, vb_m, a7_m, fix_m, nfix_m, gt0_m):
    return xa_air_opt_l_sbpos_prescan_u(rpo, blocks, None, 0, 0, has_cand, None, {}, {}, {}, {}, {}, {})

# Intersects keys of `ks` against `other`, accumulating matching entries into `acc`.
# Unordered `map-fold` intersection of two boolean fact maps (order-independent, zero `map-keys` sort).
# local
def xa_air_opt_l_sbpos_map_inter_fold(m1, other):
    return al_map_fold((lambda acc, k, _v: (map_put(acc, k, True) if (k in other) else acc)), {}, m1)

# Computes the key intersection of two boolean fact maps (every value is `t`): an operand contained in the other is
# the result as is; otherwise the smaller map's keys are folded.
def xa_air_opt_l_sbpos_map_inter(m1, m2):
    n1 = al_len(m1)
    n2 = al_len(m2)
    if al_eq(m1, m2):
        return m1
    elif (al_num_eq(n1, 0) or al_num_eq(n2, 0)):
        return {}
    elif (n1 <= n2):
        if al_truthy(xa_air_v_set_keys_sub_p(m1, m2)):
            return m1
        else:
            return xa_air_opt_l_sbpos_map_inter_fold(m1, m2)
    elif al_truthy(xa_air_v_set_keys_sub_p(m2, m1)):
        return m2
    else:
        return xa_air_opt_l_sbpos_map_inter_fold(m2, m1)

# True when two boolean fact maps contain the exact same key set.
def xa_air_opt_l_sbpos_map_eq_p(m1, m2):
    return (xa_air_v_set_keys_sub_p(m1, m2) if al_num_eq(al_len(m1), al_len(m2)) else None)

# Lattice meet of two dataflow states (`'top` is the identity element).
def xa_air_opt_l_sbpos_meet(s1, s2):
    if (al_eq(s1, sym("top")) or al_eq(s1, s2)):
        return s2
    elif al_eq(s2, sym("top")):
        return s1
    else:
        return [
            (nth(0, s2) if al_truthy(nth(0, s1)) else None),
            xa_air_opt_l_sbpos_map_inter(nth(1, s1), nth(1, s2)),
            xa_air_opt_l_sbpos_map_inter(nth(2, s1), nth(2, s2)),
            xa_air_opt_l_sbpos_map_inter(nth(3, s1), nth(3, s2)),
            xa_air_opt_l_sbpos_map_inter(nth(4, s1), nth(4, s2))
        ]

# Exact structural equality on two concrete dataflow states (for fixpoint convergence).
def xa_air_opt_l_sbpos_state_eq_p(s1, s2):
    if al_eq(s1, s2):
        return True
    elif (al_eq(s1, sym("top")) or al_eq(s2, sym("top"))):
        return None
    else:
        return (
            (
                (
                    (
                        xa_air_opt_l_sbpos_map_eq_p(nth(4, s1), nth(4, s2))
                        if al_truthy(xa_air_opt_l_sbpos_map_eq_p(nth(3, s1), nth(3, s2)))
                        else None
                    )
                    if al_truthy(xa_air_opt_l_sbpos_map_eq_p(nth(2, s1), nth(2, s2)))
                    else None
                )
                if al_truthy(xa_air_opt_l_sbpos_map_eq_p(nth(1, s1), nth(1, s2)))
                else None
            )
            if al_eq(nth(0, s1), nth(0, s2))
            else None
        )

# Transfers `(sb-not2 pos-m pos-v nz-v fix-v)` plus intra-block `sb-loads`/`sb-eq2s` across one block's instructions.
def xa_air_opt_l_sbpos_xfer_insts(insts, i, n, sb, pos_m, pos_v, nz_v, fix_v, sb_loads, sb_eq2s, zero_m):
    if (i >= n):
        return cons([sb, pos_m, pos_v, nz_v, fix_v], sb_eq2s)
    else:
        ins = al_vec_ref(insts, i)
        op0 = xa_air_inst_op(ins)
        op = (op0 if stringp(op0) else str(op0))
        dsts = xa_air_inst_dsts(ins)
        d0 = (xa_air_v_dst_name(head(dsts)) if (pairp(dsts) and (tail(dsts) is None)) else None)
        args = xa_air_inst_args(ins)
        attrs = xa_air_inst_attrs(ins)
        fix_v_2 = (
            map_put(fix_v, d0, True)
            if ((not (d0 is None)) and al_truthy(xa_air_opt_l_sbpos_def_adds_fix_p(op, ins, fix_v)))
            else fix_v
        )
        if ((not (d0 is None)) and
            al_equal(op, "call.rt") and
            pairp(args) and
            al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym"))):
            rtn = str(xa_air_v_op_arg1(head(args)))
            nz1 = xa_air_opt_l_sbpos_rt_nz_args(rtn, args, zero_m, nz_v)
            if al_truthy(xa_air_opt_l_sbpos_rt_gated_p(rtn)):
                return xa_air_opt_l_sbpos_xfer_insts(insts, al_wrap((i + 1)), n, True, pos_m, pos_v, nz1, fix_v_2, sb_loads, sb_eq2s, zero_m)
            elif al_truthy(xa_air_opt_l_sbpos_rt_pure_p(rtn)):
                return xa_air_opt_l_sbpos_xfer_insts(insts, al_wrap((i + 1)), n, sb, pos_m, pos_v, nz1, fix_v_2, sb_loads, sb_eq2s, zero_m)
            else:
                return xa_air_opt_l_sbpos_xfer_insts(insts, al_wrap((i + 1)), n, None, pos_m, pos_v, nz1, fix_v_2, {}, {}, zero_m)
        elif ((not (d0 is None)) and al_truthy(xa_air_opt_l_sbpos_tc_sb_p(op, args, attrs))):
            return xa_air_opt_l_sbpos_xfer_insts(insts, al_wrap((i + 1)), n, sb, pos_m, pos_v, nz_v, fix_v_2, map_put(sb_loads, d0, True), sb_eq2s, zero_m)
        elif ((not (d0 is None)) and al_equal(op, "l.eq")):
            sbm = xa_air_opt_l_sbpos_var_imm(args, 2)
            eq1 = (map_put(sb_eq2s, d0, True) if ((not (sbm is None)) and (sbm in sb_loads)) else sb_eq2s)
            return xa_air_opt_l_sbpos_xfer_insts(insts, al_wrap((i + 1)), n, sb, pos_m, pos_v, nz_v, fix_v_2, sb_loads, eq1, zero_m)
        elif al_truthy(xa_air_opt_l_sbpos_safe_op_p(op)):
            return xa_air_opt_l_sbpos_xfer_insts(insts, al_wrap((i + 1)), n, sb, pos_m, pos_v, nz_v, fix_v_2, sb_loads, sb_eq2s, zero_m)
        else:
            return xa_air_opt_l_sbpos_xfer_insts(insts, al_wrap((i + 1)), n, None, pos_m, pos_v, nz_v, fix_v_2, {}, {}, zero_m)

# Removes all block-parameter names in `params` from `fix-v` (conservative fallback for unmatched/mismatched edges).
def xa_air_opt_l_sbpos_del_params(params, fix_v):
    if (params is None):
        return fix_v
    else:
        pn = xa_air_v_param_name(head(params))
        return xa_air_opt_l_sbpos_del_params(tail(params), (map_del(fix_v, pn) if (pn in fix_v) else fix_v))

# Simultaneously binds `params` from incoming `eargs` against snapshot `old-fix`, setting proven-fix params and
# clearing non-fix params so backedges cannot retain stale loop-header facts from prior fixpoint iterations.
def xa_air_opt_l_sbpos_bind_params_loop(params, eargs, old_fix, cur_fix):
    if (params is None):
        return cur_fix
    else:
        p = head(params)
        pn = xa_air_v_param_name(p)
        pt = xa_air_v_param_type(p)
        ok = al_or(
            xa_air_v_has_fact_p(xa_air_v_param_facts(p), "fix"),
            lambda: xa_air_opt_l_sbpos_op_is_fix_p(head(eargs), pt, old_fix)
        )
        nf = (map_put(cur_fix, pn, True) if al_truthy(ok) else (map_del(cur_fix, pn) if (pn in cur_fix) else cur_fix))
        return xa_air_opt_l_sbpos_bind_params_loop(tail(params), tail(eargs), old_fix, nf)

# Applies incoming edge argument list `eargs` to target block parameters `bparams` on state `st`.
def xa_air_opt_l_sbpos_with_edge_params(st, bparams, eargs):
    if (bparams is None):
        return st
    else:
        old_fx = nth(4, st)
        new_fx = (
            xa_air_opt_l_sbpos_bind_params_loop(bparams, eargs, old_fx, old_fx)
            if al_num_eq(xa_list_len(bparams), xa_list_len(eargs))
            else xa_air_opt_l_sbpos_del_params(bparams, old_fx)
        )
        return [nth(0, st), nth(1, st), nth(2, st), nth(3, st), new_fx]

# Conservatively clears all `bparams` from `st`'s `fix-v` when no matching edge-argument list is available.
def xa_air_opt_l_sbpos_clear_edge_params(st, bparams):
    if (bparams is None):
        return st
    else:
        return [nth(0, st), nth(1, st), nth(2, st), nth(3, st), xa_air_opt_l_sbpos_del_params(bparams, nth(4, st))]

# Refines a `br` predecessor's exit state for its true (`is-true-p=t`) or false arm when `bt != bf`.
def xa_air_opt_l_sbpos_br_arm_state(out_pair, c_op, is_true_p, bt, bf, info):
    st = head(out_pair)
    sb_eq2s = tail(out_pair)
    if ((not al_eq(xa_air_v_op_tag(c_op), sym("var"))) or
        (bt is None) or
        (bf is None) or
        al_num_eq(bt, bf)):
        return st
    else:
        cn = xa_air_v_op_arg1(c_op)
        sb = nth(0, st)
        pos_m = nth(1, st)
        pos_v = nth(2, st)
        nz_v = nth(3, st)
        fix_v = nth(4, st)
        vb_m = nth(2, info)
        fix_m = nth(3, info)
        gt0_m = nth(5, info)
        if (not al_truthy(is_true_p)):
            if (cn in sb_eq2s):
                return [True, pos_m, pos_v, nz_v, fix_v]
            else:
                return st
        else:
            gv = gt0_m.get(cn)
            gp = (None if (gv is None) else vb_m.get(gv))
            pos1 = (pos_m if (gv is None) else map_put(pos_m, gv, True))
            pv1 = (pos_v if (gp is None) else map_put(pos_v, gp, True))
            nz1 = (nz_v if (gp is None) else map_put(nz_v, gp, True))
            fp = fix_m.get(cn)
            fx1 = (fix_v if (fp is None) else map_put(fix_v, fp, True))
            return [sb, pos1, pv1, nz1, fx1]

# Meets all `switch` outgoing arms targeting `dst-b` (with their edge argument lists) into `acc`, returning `(cons acc hit-p)`.
def xa_air_opt_l_sbpos_meet_sw_edges(sargs, st, blkidx, dst_b, bparams, acc, hit_p):
    if (sargs is None):
        return cons(acc, hit_p)
    else:
        a = head(sargs)
        tag = xa_air_v_op_tag(a)
        bref = (a if al_eq(tag, sym("blk-ref")) else (xa_air_v_op_arg2(a) if al_eq(tag, sym("sw-arm")) else None))
        if ((not (bref is None)) and
            al_eq(xa_air_v_op_tag(bref), sym("blk-ref")) and
            al_equal(blkidx.get(xa_air_v_op_arg1(bref)), dst_b)):
            return xa_air_opt_l_sbpos_meet_sw_edges(tail(sargs), st, blkidx, dst_b, bparams, xa_air_opt_l_sbpos_meet(acc, xa_air_opt_l_sbpos_with_edge_params(st, bparams, xa_air_v_op_arg2(bref))), True)
        else:
            return xa_air_opt_l_sbpos_meet_sw_edges(tail(sargs), st, blkidx, dst_b, bparams, acc, hit_p)

# Meets every outgoing CFG edge from one predecessor `term` targeting `dst-b`, refining branch guards before
# binding `bparams` from each edge's argument list (handling multi-edge `br`/`switch` joins soundly).
def xa_air_opt_l_sbpos_meet_pred_edges(out_pair, term, blkidx, info, dst_b, bparams, acc):
    st = head(out_pair)
    top = ("" if (term is None) else str(xa_air_term_op(term)))
    targs = (None if (term is None) else xa_air_term_args(term))
    if (al_equal(top, "jump") and
        pairp(targs) and
        al_eq(xa_air_v_op_tag(head(targs)), sym("blk-ref")) and
        al_equal(blkidx.get(xa_air_v_op_arg1(head(targs))), dst_b)):
        return xa_air_opt_l_sbpos_meet(acc, xa_air_opt_l_sbpos_with_edge_params(st, bparams, xa_air_v_op_arg2(head(targs))))
    elif (al_equal(top, "br") and pairp(targs) and pairp(tail(targs)) and pairp(tail(tail(targs)))):
        c_op = nth(0, targs)
        bt_op = nth(1, targs)
        bf_op = nth(2, targs)
        bt = (blkidx.get(xa_air_v_op_arg1(bt_op)) if al_eq(xa_air_v_op_tag(bt_op), sym("blk-ref")) else None)
        bf = (blkidx.get(xa_air_v_op_arg1(bf_op)) if al_eq(xa_air_v_op_tag(bf_op), sym("blk-ref")) else None)
        hit_t = al_equal(bt, dst_b)
        hit_f = al_equal(bf, dst_b)
        acc1 = (
            xa_air_opt_l_sbpos_meet(acc, xa_air_opt_l_sbpos_with_edge_params(xa_air_opt_l_sbpos_br_arm_state(out_pair, c_op, True, bt, bf, info), bparams, xa_air_v_op_arg2(bt_op)))
            if al_truthy(hit_t)
            else acc
        )
        acc2 = (
            xa_air_opt_l_sbpos_meet(acc1, xa_air_opt_l_sbpos_with_edge_params(xa_air_opt_l_sbpos_br_arm_state(out_pair, c_op, None, bt, bf, info), bparams, xa_air_v_op_arg2(bf_op)))
            if al_truthy(hit_f)
            else acc1
        )
        if (al_truthy(hit_t) or al_truthy(hit_f)):
            return acc2
        else:
            return xa_air_opt_l_sbpos_meet(acc, xa_air_opt_l_sbpos_clear_edge_params(st, bparams))
    elif (al_equal(top, "switch") and pairp(targs)):
        r = xa_air_opt_l_sbpos_meet_sw_edges(tail(targs), st, blkidx, dst_b, bparams, acc, None)
        if al_truthy(tail(r)):
            return head(r)
        else:
            return xa_air_opt_l_sbpos_meet(acc, xa_air_opt_l_sbpos_clear_edge_params(st, bparams))
    else:
        return xa_air_opt_l_sbpos_meet(acc, xa_air_opt_l_sbpos_clear_edge_params(st, bparams))

# Meets incoming edge states from predecessor list `ps` into accumulator `acc` (`'top` until a visited pred is seen).
def xa_air_opt_l_sbpos_meet_preds(ps, dst_b, bparams, blocks, out_m, blkidx, info, acc):
    if (ps is None):
        return acc
    else:
        p = head(ps)
        op = out_m.get(p)
        if (op is None):
            return xa_air_opt_l_sbpos_meet_preds(tail(ps), dst_b, bparams, blocks, out_m, blkidx, info, acc)
        else:
            return xa_air_opt_l_sbpos_meet_preds(tail(ps), dst_b, bparams, blocks, out_m, blkidx, info, xa_air_opt_l_sbpos_meet_pred_edges(op, xa_air_blk_term(al_vec_ref(blocks, p)), blkidx, info, dst_b, bparams, acc))

# Entry/handler/unreachable fallback: carries the per-fn `init-fix-v` seeded from (facts fix) params so
# immutable parameter facts hold on every reachable block including handlers.
def xa_air_opt_l_sbpos_bot_init(init_fix_v):
    return [None, {}, {}, {}, init_fix_v]

# Fast transfer over one block when `has-sb == nil` and `gt0-m` is empty: only tracks `fix-v` additions (zero map allocs).
# local
def xa_air_opt_l_sbpos_xfer_fix_only(insts, i: int, n: int, fix_v):
    if (i >= n):
        return fix_v
    else:
        ins = al_vec_ref(insts, i)
        dsts = xa_air_inst_dsts(ins)
        d0 = (xa_air_v_dst_name(head(dsts)) if (pairp(dsts) and (tail(dsts) is None)) else None)
        if (d0 is None):
            return xa_air_opt_l_sbpos_xfer_fix_only(insts, al_wrap((i + 1)), n, fix_v)
        else:
            op0 = xa_air_inst_op(ins)
            op = (op0 if stringp(op0) else str(op0))
            return xa_air_opt_l_sbpos_xfer_fix_only(insts, al_wrap((i + 1)), n, (
                map_put(fix_v, d0, True)
                if al_truthy(xa_air_opt_l_sbpos_def_adds_fix_p(op, ins, fix_v))
                else fix_v
            ))

# Fused `!map` (`in-m`) bounded optimistic fixpoint solver (up to `max-iter` RPO sweeps).
# local
# !unique: in_m: !map
def xa_air_opt_l_sbpos_fix_u(iter, max_iter, full_rpo, rpo, blocks, preds, blkidx, info, init_bot, in_m: dict[Any, Any], out_m, chg):
    if (rpo is None):
        if (not al_truthy(chg)):
            return cons(in_m, out_m)
        elif (al_wrap((iter + 1)) >= max_iter):
            return None
        else:
            return xa_air_opt_l_sbpos_fix_u(al_wrap((iter + 1)), max_iter, full_rpo, full_rpo, blocks, preds, blkidx, info, init_bot, in_m, out_m, None)
    else:
        b = head(rpo)
        ps = preds.get(b)
        bparams = (None if al_num_eq(b, 0) else xa_air_blk_params(al_vec_ref(blocks, b)))
        st_in0 = (init_bot if (al_num_eq(b, 0) or al_eq(ps, sym("handler")) or (ps is None)) else (
            lambda m:
                (init_bot if al_eq(m, sym("top")) else m)
        )(xa_air_opt_l_sbpos_meet_preds(ps, b, bparams, blocks, out_m, blkidx, info, sym("top"))))
        st_in = (
            st_in0
            if (bparams is None)
            else [
                nth(0, st_in0),
                nth(1, st_in0),
                nth(2, st_in0),
                nth(3, st_in0),
                xa_air_opt_l_sbpos_init_fix_v_params(bparams, nth(4, st_in0))
            ]
        )
        prev_in = in_m.get(b)
        bchg = (
            al_bool((prev_in is None)) or
            al_bool((not al_truthy(xa_air_opt_l_sbpos_state_eq_p(prev_in, st_in))))
        )
        insts = xa_air_blk_insts(al_vec_ref(blocks, b))
        fix_only = (al_bool((not al_truthy(nth(6, info)))) and al_bool(al_num_eq(al_len(nth(5, info)), 0)))
        out_pair = (
            (
                (
                    lambda fx1:
                        cons(
                            (
                                st_in
                                if al_eq(fx1, nth(4, st_in))
                                else [None, nth(1, st_in), nth(2, st_in), nth(3, st_in), fx1]
                            ),
                            {}
                        )
                )(xa_air_opt_l_sbpos_xfer_fix_only(insts, 0, al_len(insts), nth(4, st_in)))
                if al_truthy(fix_only)
                else xa_air_opt_l_sbpos_xfer_insts(insts, 0, al_len(insts), nth(0, st_in), nth(1, st_in), nth(2, st_in), nth(3, st_in), nth(4, st_in), {}, {}, nth(1, info))
            )
            if (al_truthy(bchg) or (out_m.get(b) is None))
            else out_m.get(b)
        )
        return xa_air_opt_l_sbpos_fix_u(iter, max_iter, full_rpo, tail(rpo), blocks, preds, blkidx, info, init_bot, (map_put(in_m, b, st_in) if al_truthy(bchg) else in_m), (map_put(out_m, b, out_pair) if al_truthy(bchg) else out_m), (chg if al_truthy(chg) else bchg))

# Bounded optimistic fixpoint solver (up to `max-iter` RPO sweeps); returns `(cons in-m out-m)` or nil.
def xa_air_opt_l_sbpos_fixpoint(iter, max_iter, rpo, blocks, preds, blkidx, info, init_bot, in_m, out_m):
    if (iter >= max_iter):
        return None
    else:
        return xa_air_opt_l_sbpos_fix_u(iter, max_iter, rpo, rpo, blocks, preds, blkidx, info, init_bot, ({} if al_num_eq(al_len(in_m), 0) else xa_air_copy_to_umap(map_keys(in_m), in_m, {})), out_m, None)

# True when `(signed-i64 v) > 0` is guaranteed by `pos-m`, `pos-v`, or `nz-v` + `fix-v`.
def xa_air_opt_l_sbpos_pos_proven_p(v, pos_m, pos_v, nz_v, fix_v, vb_m):
    if (v in pos_m):
        return True
    else:
        p = vb_m.get(v)
        if (p is None):
            return None
        else:
            return (al_bool((p in pos_v)) or (al_bool((p in nz_v)) and al_bool((p in fix_v))))

# Rewrites one block's instructions using the converged entry state, folding proven `sandbox == 2` and `v > 0` tests.
def xa_air_opt_l_sbpos_rw_insts(insts, i, n, sb, pos_m, pos_v, nz_v, fix_v, sb_loads, info, folded_b1, acc, chg):
    if (i >= n):
        return [(xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else insts), folded_b1, chg]
    else:
        ins = al_vec_ref(insts, i)
        op0 = xa_air_inst_op(ins)
        op = (op0 if stringp(op0) else str(op0))
        dsts = xa_air_inst_dsts(ins)
        d0 = (xa_air_v_dst_name(head(dsts)) if (pairp(dsts) and (tail(dsts) is None)) else None)
        args = xa_air_inst_args(ins)
        attrs = xa_air_inst_attrs(ins)
        zero_m = nth(1, info)
        vb_m = nth(2, info)
        fix_v_2 = (
            map_put(fix_v, d0, True)
            if ((not (d0 is None)) and al_truthy(xa_air_opt_l_sbpos_def_adds_fix_p(op, ins, fix_v)))
            else fix_v
        )
        if ((not (d0 is None)) and
            al_truthy(sb) and
            al_equal(op, "l.eq") and
            al_truthy((
                lambda sbm:
                    (al_bool((not (sbm is None))) and al_bool((sbm in sb_loads)))
            )(xa_air_opt_l_sbpos_var_imm(args, 2)))):
            acc0 = (acc if al_truthy(chg) else xa_air_opt_gvn_prefix(insts, 0, i, None))
            nins = xa_air_opt_l_b1_fold_inst(dsts, xa_air_inst_src(ins), attrs, None)
            return xa_air_opt_l_sbpos_rw_insts(insts, al_wrap((i + 1)), n, sb, pos_m, pos_v, nz_v, fix_v_2, sb_loads, info, map_put(folded_b1, d0, sym("false")), cons(nins, acc0), True)
        elif ((not (d0 is None)) and
            al_truthy((
                lambda gv:
                    (
                        xa_air_opt_l_sbpos_pos_proven_p(gv, pos_m, pos_v, nz_v, fix_v_2, vb_m)
                        if (not (gv is None))
                        else None
                    )
            )(xa_air_opt_l_sbpos_gt0_var(op, args)))):
            acc0 = (acc if al_truthy(chg) else xa_air_opt_gvn_prefix(insts, 0, i, None))
            nins = xa_air_opt_l_b1_fold_inst(dsts, xa_air_inst_src(ins), attrs, True)
            return xa_air_opt_l_sbpos_rw_insts(insts, al_wrap((i + 1)), n, sb, pos_m, pos_v, nz_v, fix_v_2, sb_loads, info, map_put(folded_b1, d0, sym("true")), cons(nins, acc0), True)
        elif ((not (d0 is None)) and
            al_truthy((
                lambda fix_m:
                    (lambda fv: (al_bool((not (fv is None))) and al_bool((fv in fix_v_2))))(fix_m.get(d0))
            )(nth(3, info)))):
            acc0 = (acc if al_truthy(chg) else xa_air_opt_gvn_prefix(insts, 0, i, None))
            nins = xa_air_opt_l_b1_fold_inst(dsts, xa_air_inst_src(ins), attrs, True)
            return xa_air_opt_l_sbpos_rw_insts(insts, al_wrap((i + 1)), n, sb, pos_m, pos_v, nz_v, fix_v_2, sb_loads, info, map_put(folded_b1, d0, sym("true")), cons(nins, acc0), True)
        elif ((not (d0 is None)) and
            al_truthy((
                lambda nfix_m:
                    (lambda nfv: (al_bool((not (nfv is None))) and al_bool((nfv in fix_v_2))))(nfix_m.get(d0))
            )(nth(4, info)))):
            acc0 = (acc if al_truthy(chg) else xa_air_opt_gvn_prefix(insts, 0, i, None))
            nins = xa_air_opt_l_b1_fold_inst(dsts, xa_air_inst_src(ins), attrs, None)
            return xa_air_opt_l_sbpos_rw_insts(insts, al_wrap((i + 1)), n, sb, pos_m, pos_v, nz_v, fix_v_2, sb_loads, info, map_put(folded_b1, d0, sym("false")), cons(nins, acc0), True)
        elif ((not (d0 is None)) and
            al_equal(op, "call.rt") and
            pairp(args) and
            al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym"))):
            rtn = str(xa_air_v_op_arg1(head(args)))
            nz1 = xa_air_opt_l_sbpos_rt_nz_args(rtn, args, zero_m, nz_v)
            sb1 = (True if al_truthy(xa_air_opt_l_sbpos_rt_gated_p(rtn)) else (sb if al_truthy(xa_air_opt_l_sbpos_rt_pure_p(rtn)) else None))
            sl1 = (sb_loads if al_truthy(xa_air_opt_l_sbpos_rt_pure_p(rtn)) else {})
            return xa_air_opt_l_sbpos_rw_insts(insts, al_wrap((i + 1)), n, sb1, pos_m, pos_v, nz1, fix_v_2, sl1, info, folded_b1, (cons(ins, acc) if al_truthy(chg) else acc), chg)
        elif ((not (d0 is None)) and al_truthy(xa_air_opt_l_sbpos_tc_sb_p(op, args, attrs))):
            return xa_air_opt_l_sbpos_rw_insts(insts, al_wrap((i + 1)), n, sb, pos_m, pos_v, nz_v, fix_v_2, map_put(sb_loads, d0, True), info, folded_b1, (cons(ins, acc) if al_truthy(chg) else acc), chg)
        elif al_truthy(xa_air_opt_l_sbpos_safe_op_p(op)):
            return xa_air_opt_l_sbpos_rw_insts(insts, al_wrap((i + 1)), n, sb, pos_m, pos_v, nz_v, fix_v_2, sb_loads, info, folded_b1, (cons(ins, acc) if al_truthy(chg) else acc), chg)
        else:
            return xa_air_opt_l_sbpos_rw_insts(insts, al_wrap((i + 1)), n, None, pos_m, pos_v, nz_v, fix_v_2, {}, info, folded_b1, (cons(ins, acc) if al_truthy(chg) else acc), chg)

# Rewrites all reachable blocks in RPO order using the converged dataflow states and folds `br` on folded b1s.
def xa_air_opt_l_sbpos_rw_rpo(rpo, blocks, in_m, info, folded_b1, blks_m):
    if (rpo is None):
        return blks_m
    else:
        b = head(rpo)
        blk = al_vec_ref(blocks, b)
        st = in_m.get(b)
        insts = xa_air_blk_insts(blk)
        rr = xa_air_opt_l_sbpos_rw_insts(insts, 0, al_len(insts), nth(0, st), nth(1, st), nth(2, st), nth(3, st), nth(4, st), {}, info, folded_b1, None, None)
        ninsts = nth(0, rr)
        fb1 = nth(1, rr)
        ichg = nth(2, rr)
        term = xa_air_blk_term(blk)
        nterm = (term if al_num_eq(al_len(fb1), 0) else xa_air_opt_cfold_term(term, fb1))
        tchg = al_bool((not al_eq(nterm, term)))
        bm1 = (
            map_put(blks_m, b, xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                ninsts,
                nterm,
                xa_air_blk_attrs(blk)
            ))
            if (al_truthy(ichg) or al_truthy(tchg))
            else blks_m
        )
        return xa_air_opt_l_sbpos_rw_rpo(tail(rpo), blocks, in_m, info, fb1, bm1)

# Copies `blocks[0..nb)` into a list with `extra` appended.
def xa_air_opt_l_append_blks(blocks, i, nb, extra, acc):
    if (i >= nb):
        return xa_air_list_to_vec(xa_append_fast(reverse(acc), extra))
    else:
        return xa_air_opt_l_append_blks(blocks, al_wrap((i + 1)), nb, extra, cons(al_vec_ref(blocks, i), acc))

# True when operand list `ops` references SSA name `v1` or `v2` (strictly tail-recursive worklist).
def xa_air_opt_l_sbpos_ops_use2_p(ops, v1, v2):
    if (ops is None):
        return None
    else:
        o = head(ops)
        tg = xa_air_v_op_tag(o)
        if (al_eq(tg, sym("var")) and
            al_truthy((lambda nm: (al_equal(nm, v1) or al_equal(nm, v2)))(xa_air_v_op_arg1(o)))):
            return True
        elif al_eq(tg, sym("blk-ref")):
            return xa_air_opt_l_sbpos_ops_use2_p(xa_append_fast(xa_air_v_op_arg2(o), tail(ops)), v1, v2)
        elif al_eq(tg, sym("sw-arm")):
            return xa_air_opt_l_sbpos_ops_use2_p(cons(xa_air_v_op_arg2(o), tail(ops)), v1, v2)
        else:
            return xa_air_opt_l_sbpos_ops_use2_p(tail(ops), v1, v2)

# True when any instruction in `insts[i..n)` references SSA name `v1` or `v2`.
# local
def xa_air_opt_l_sbpos_insts_use2_p(insts, i, n, v1, v2):
    if (i >= n):
        return None
    elif al_truthy(xa_air_opt_l_sbpos_ops_use2_p(xa_air_inst_args(al_vec_ref(insts, i)), v1, v2)):
        return True
    else:
        return xa_air_opt_l_sbpos_insts_use2_p(insts, al_wrap((i + 1)), n, v1, v2)

# True when any name in `(name ...)` entry list `es` starts with `pfx` or equals `v1` or `v2` (allocation-free prefix
# test: this scan runs over every SSA definition once per sandbox-peeling candidate header).
# local
def xa_air_opt_l_sbpos_entries_hit_p(es, pfx, pn, v1, v2):
    if (es is None):
        return None
    else:
        nm = head(head(es))
        if (al_equal(nm, v1) or
            al_equal(nm, v2) or
            (stringp(nm) and (al_len(nm) >= pn) and al_truthy(string_eq_at(nm, 0, pfx)))):
            return True
        else:
            return xa_air_opt_l_sbpos_entries_hit_p(tail(es), pfx, pn, v1, v2)

# True when any instruction in `insts[i..n)` defines a name hitting `pfx`/`v1`/`v2`.
# local
def xa_air_opt_l_sbpos_insts_def_hit_p(insts, i, n, pfx, pn, v1, v2):
    if (i >= n):
        return None
    elif al_truthy(xa_air_opt_l_sbpos_entries_hit_p(xa_air_inst_dsts(al_vec_ref(insts, i)), pfx, pn, v1, v2)):
        return True
    else:
        return xa_air_opt_l_sbpos_insts_def_hit_p(insts, al_wrap((i + 1)), n, pfx, pn, v1, v2)

# True when any block in `blocks[i..nb)` defines an SSA param/dst colliding with `pfx`/`v1`/`v2`.
def xa_air_opt_l_sbpos_ssa_clash_p(blocks, i, nb, pfx, pn, v1, v2):
    if (i >= nb):
        return None
    else:
        blk = al_vec_ref(blocks, i)
        insts = xa_air_blk_insts(blk)
        if (al_truthy(xa_air_opt_l_sbpos_entries_hit_p(xa_air_blk_params(blk), pfx, pn, v1, v2)) or
            al_truthy(xa_air_opt_l_sbpos_insts_def_hit_p(insts, 0, al_len(insts), pfx, pn, v1, v2))):
            return True
        else:
            return xa_air_opt_l_sbpos_ssa_clash_p(blocks, al_wrap((i + 1)), nb, pfx, pn, v1, v2)

# True when any block other than `skip-b` references `v1` or `v2`.
def xa_air_opt_l_sbpos_used_other_p(blocks, i, nb, skip_b, v1, v2):
    if (i >= nb):
        return None
    elif al_num_eq(i, skip_b):
        return xa_air_opt_l_sbpos_used_other_p(blocks, al_wrap((i + 1)), nb, skip_b, v1, v2)
    else:
        blk = al_vec_ref(blocks, i)
        insts = xa_air_blk_insts(blk)
        term = xa_air_blk_term(blk)
        if (al_truthy(xa_air_opt_l_sbpos_insts_use2_p(insts, 0, al_len(insts), v1, v2)) or
            ((not (term is None)) and
                al_truthy(xa_air_opt_l_sbpos_ops_use2_p(xa_air_term_args(term), v1, v2)))):
            return True
        else:
            return xa_air_opt_l_sbpos_used_other_p(blocks, al_wrap((i + 1)), nb, skip_b, v1, v2)

# Scans `insts[i..n)` skipping pure ops (`xa-air-opt-l-sbpos-safe-op-p`) for a leading sandbox-gated `call.rt`.
# local
def xa_air_opt_l_sbpos_lead_gated_call_p(insts, i, n):
    if (i >= n):
        return None
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        args = xa_air_inst_args(ins)
        if ((al_equal(op, "call.rt") or al_equal(op, "tailcall.rt")) and
            pairp(args) and
            al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym"))):
            return xa_air_opt_l_sbpos_rt_gated_p(str(xa_air_v_op_arg1(head(args))))
        elif al_truthy(xa_air_opt_l_sbpos_safe_op_p(op)):
            return xa_air_opt_l_sbpos_lead_gated_call_p(insts, al_wrap((i + 1)), n)
        else:
            return None

# True when block `lt-idx` unconditionally raises a Tier-1 sandbox capability trap when `sandbox == 2`.
def xa_air_opt_l_sbpos_is_sbtrap_blk_p(blocks, lt_idx):
    if (lt_idx is None):
        return None
    else:
        blk = al_vec_ref(blocks, lt_idx)
        insts = xa_air_blk_insts(blk)
        n = al_len(insts)
        term = xa_air_blk_term(blk)
        if (al_num_eq(n, 0) and
            (not (term is None)) and
            al_equal(str(xa_air_term_op(term)), "trap") and
            pairp(xa_air_term_args(term)) and
            al_eq(xa_air_v_op_tag(head(xa_air_term_args(term))), sym("imm-sym")) and
            al_equal(str(xa_air_v_op_arg1(head(xa_air_term_args(term)))), "cap")):
            return True
        elif (n >= 1):
            return xa_air_opt_l_sbpos_lead_gated_call_p(insts, 0, n)
        else:
            return None

# Inspects all incoming edges from `ps` into `dst-b`: returns `(cons has-t has-nil)` if every edge is `jump`/`br`
# with computed exit state, else `nil`.
def xa_air_opt_l_sbpos_pred_sb_mix(ps, dst_b, blocks, out_m, blkidx, info, has_t, has_nil):
    if (ps is None):
        if (al_truthy(has_t) and al_truthy(has_nil)):
            return cons(has_t, has_nil)
        else:
            return None
    else:
        p = head(ps)
        op = out_m.get(p)
        term = xa_air_blk_term(al_vec_ref(blocks, p))
        top = ("" if (term is None) else str(xa_air_term_op(term)))
        targs = (None if (term is None) else xa_air_term_args(term))
        if (op is None):
            return None
        elif (al_equal(top, "jump") and
            pairp(targs) and
            al_eq(xa_air_v_op_tag(head(targs)), sym("blk-ref")) and
            al_equal(blkidx.get(xa_air_v_op_arg1(head(targs))), dst_b)):
            sb = nth(0, head(op))
            return xa_air_opt_l_sbpos_pred_sb_mix(tail(ps), dst_b, blocks, out_m, blkidx, info, (has_t if al_truthy(has_t) else sb), (has_nil if al_truthy(has_nil) else al_bool((not al_truthy(sb)))))
        elif (al_equal(top, "br") and pairp(targs) and pairp(tail(targs)) and pairp(tail(tail(targs)))):
            c_op = nth(0, targs)
            bt = (
                blkidx.get(xa_air_v_op_arg1(nth(1, targs)))
                if al_eq(xa_air_v_op_tag(nth(1, targs)), sym("blk-ref"))
                else None
            )
            bf = (
                blkidx.get(xa_air_v_op_arg1(nth(2, targs)))
                if al_eq(xa_air_v_op_tag(nth(2, targs)), sym("blk-ref"))
                else None
            )
            ht = al_equal(bt, dst_b)
            hf = al_equal(bf, dst_b)
            sbt = (
                nth(0, xa_air_opt_l_sbpos_br_arm_state(op, c_op, True, bt, bf, info))
                if al_truthy(ht)
                else None
            )
            sbf = (
                nth(0, xa_air_opt_l_sbpos_br_arm_state(op, c_op, None, bt, bf, info))
                if al_truthy(hf)
                else None
            )
            if (not (al_truthy(ht) or al_truthy(hf))):
                return None
            else:
                return xa_air_opt_l_sbpos_pred_sb_mix(tail(ps), dst_b, blocks, out_m, blkidx, info, (
                    has_t
                    if al_truthy(has_t)
                    else al_or((sbt if al_truthy(ht) else None), lambda: (sbf if al_truthy(hf) else None))
                ), (
                    has_nil
                    if al_truthy(has_nil)
                    else al_or(
                        (al_bool((not al_truthy(sbt))) if al_truthy(ht) else None),
                        lambda: (al_bool((not al_truthy(sbf))) if al_truthy(hf) else None)
                    )
                ))
        else:
            return None

# Builds fresh pre-check block params and forwarding var args mirroring `bparams`.
def xa_air_opt_l_sbpos_mk_pre_params(bparams, pfx, k, pacc, aacc):
    if (bparams is None):
        return cons(reverse(pacc), reverse(aacc))
    else:
        p = head(bparams)
        qnm = (pfx + str(k))
        pt = xa_air_v_param_type(p)
        pf = xa_air_v_param_facts(p)
        qp = ([qnm, pt] if (pf is None) else [qnm, pt, pf])
        return xa_air_opt_l_sbpos_mk_pre_params(tail(bparams), pfx, al_wrap((k + 1)), cons(qp, pacc), cons([sym("var"), qnm], aacc))

# Redirects `sb == nil` edges targeting `dst-b` inside predecessor `p` to `pre-name`.
def xa_air_opt_l_sbpos_redir_preds(ps, dst_b, pre_name, blocks, out_m, blkidx, info, blks_m):
    if (ps is None):
        return blks_m
    else:
        p = head(ps)
        blk = (lambda m: (al_vec_ref(blocks, p) if (m is None) else m))(blks_m.get(p))
        op = out_m.get(p)
        term = xa_air_blk_term(blk)
        top = str(xa_air_term_op(term))
        targs = xa_air_term_args(term)
        nterm = ((
            term
            if (al_truthy(nth(0, head(op))) or
                (not (pairp(targs) and
                    al_eq(xa_air_v_op_tag(head(targs)), sym("blk-ref")) and
                    al_equal(blkidx.get(xa_air_v_op_arg1(head(targs))), dst_b))))
            else xa_air_mk_term(
                "jump",
                [[sym("blk-ref"), pre_name, xa_air_v_op_arg2(head(targs))]],
                xa_air_term_src(term),
                xa_air_term_attrs(term)
            )
        ) if al_equal(top, "jump") else ((
            lambda c_op:
                (
                    lambda bt_op:
                        (
                            lambda bf_op:
                                (
                                    lambda bt:
                                        (
                                            lambda bf:
                                                (
                                                    lambda rt:
                                                        (
                                                            lambda rf:
                                                                (
                                                                    xa_air_mk_term(
                                                                        "br",
                                                                        [
                                                                            c_op,
                                                                            ([sym("blk-ref"), pre_name, xa_air_v_op_arg2(bt_op)] if al_truthy(rt) else bt_op),
                                                                            ([sym("blk-ref"), pre_name, xa_air_v_op_arg2(bf_op)] if al_truthy(rf) else bf_op)
                                                                        ],
                                                                        xa_air_term_src(term),
                                                                        xa_air_term_attrs(term)
                                                                    )
                                                                    if (al_truthy(rt) or al_truthy(rf))
                                                                    else term
                                                                )
                                                        )((
                                                                al_equal(bf, dst_b) and
                                                                al_bool((not al_truthy(nth(0, xa_air_opt_l_sbpos_br_arm_state(op, c_op, None, bt, bf, info)))))
                                                            ))
                                                )((
                                                        al_equal(bt, dst_b) and
                                                        al_bool((not al_truthy(nth(0, xa_air_opt_l_sbpos_br_arm_state(op, c_op, True, bt, bf, info)))))
                                                    ))
                                        )(blkidx.get(xa_air_v_op_arg1(bf_op)))
                                )(blkidx.get(xa_air_v_op_arg1(bt_op)))
                        )(nth(2, targs))
                )(nth(1, targs))
        )(nth(0, targs)) if al_equal(top, "br") else term))
        return xa_air_opt_l_sbpos_redir_preds(tail(ps), dst_b, pre_name, blocks, out_m, blkidx, info, (
            blks_m
            if al_eq(nterm, term)
            else map_put(blks_m, p, xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                xa_air_blk_insts(blk),
                nterm,
                xa_air_blk_attrs(blk)
            ))
        ))

# Finds the first loop-header sandbox-check block with mixed `sb == nil` (entry) and `sb == t` (back-edge)
# predecessors and peels a pre-check block on entry edges so back-edges skip `tc.load sandbox` (W12C).
# local
def xa_air_opt_l_sbpos_try_split_loop(rpo, blocks, preds, in_m, out_m, blkidx, info, nb):
    if (rpo is None):
        return None
    else:
        b = head(rpo)
        st = in_m.get(b)
        ps = preds.get(b)
        if (al_num_eq(b, 0) or
            (st is None) or
            al_truthy(nth(0, st)) or
            al_eq(ps, sym("handler")) or
            (not pairp(ps)) or
            (not pairp(tail(ps)))):
            return xa_air_opt_l_sbpos_try_split_loop(tail(rpo), blocks, preds, in_m, out_m, blkidx, info, nb)
        else:
            blk = al_vec_ref(blocks, b)
            bn = xa_air_blk_name(blk)
            insts = xa_air_blk_insts(blk)
            term = xa_air_blk_term(blk)
            pre_name = ("__sbpre_" + str(nb))
            trp_name = ("__sbtrp_" + str(nb))
            ppfx = ("__sbp_" + str(nb) + "_")
            v_sb2 = ("__sbv_" + str(nb))
            v_eq2 = ("__sbe_" + str(nb))
            if ((not al_num_eq(al_len(insts), 2)) or
                (term is None) or
                (not al_equal(str(xa_air_term_op(term)), "br")) or
                (pre_name in blkidx) or
                (trp_name in blkidx)):
                return xa_air_opt_l_sbpos_try_split_loop(tail(rpo), blocks, preds, in_m, out_m, blkidx, info, nb)
            else:
                i0 = insts[0]
                i1 = insts[1]
                d0s = xa_air_inst_dsts(i0)
                d1s = xa_air_inst_dsts(i1)
                vsb = (xa_air_v_dst_name(head(d0s)) if (pairp(d0s) and (tail(d0s) is None)) else None)
                veq = (xa_air_v_dst_name(head(d1s)) if (pairp(d1s) and (tail(d1s) is None)) else None)
                targs = xa_air_term_args(term)
                c_op = nth(0, targs)
                bt_op = nth(1, targs)
                bf_op = nth(2, targs)
                if ((not (vsb is None)) and
                    (not (veq is None)) and
                    al_truthy(xa_air_opt_l_sbpos_tc_sb_p(str(xa_air_inst_op(i0)), xa_air_inst_args(i0), xa_air_inst_attrs(i0))) and
                    al_equal(str(xa_air_inst_op(i1)), "l.eq") and
                    al_equal(xa_air_opt_l_sbpos_var_imm(xa_air_inst_args(i1), 2), vsb) and
                    al_eq(xa_air_v_op_tag(c_op), sym("var")) and
                    al_equal(xa_air_v_op_arg1(c_op), veq) and
                    al_eq(xa_air_v_op_tag(bt_op), sym("blk-ref")) and
                    al_eq(xa_air_v_op_tag(bf_op), sym("blk-ref")) and
                    (not al_equal(xa_air_v_op_arg1(bt_op), bn)) and
                    (not al_equal(xa_air_v_op_arg1(bf_op), bn)) and
                    (not al_equal(xa_air_v_op_arg1(bt_op), xa_air_v_op_arg1(bf_op))) and
                    al_truthy(xa_air_opt_l_sbpos_is_sbtrap_blk_p(blocks, blkidx.get(xa_air_v_op_arg1(bt_op)))) and
                    (not al_truthy(xa_air_opt_l_sbpos_ops_use2_p(xa_air_v_op_arg2(bt_op), vsb, veq))) and
                    (not al_truthy(xa_air_opt_l_sbpos_ops_use2_p(xa_air_v_op_arg2(bf_op), vsb, veq))) and
                    (not al_truthy(xa_air_opt_l_sbpos_used_other_p(blocks, 0, nb, b, vsb, veq))) and
                    (not (xa_air_opt_l_sbpos_pred_sb_mix(ps, b, blocks, out_m, blkidx, info, None, None) is None)) and
                    (not al_truthy(xa_air_opt_l_sbpos_ssa_clash_p(blocks, 0, nb, ppfx, al_len(ppfx), v_sb2, v_eq2)))):
                    pp = xa_air_opt_l_sbpos_mk_pre_params(xa_air_blk_params(blk), ppfx, 0, None, None)
                    pi0 = xa_air_mk_inst(
                        [[v_sb2, "i64"]],
                        "l.tc.load",
                        [[sym("imm-type"), "i64"], [sym("imm-sym"), "sandbox"]],
                        None,
                        None,
                        None
                    )
                    pi1 = xa_air_mk_inst([[v_eq2, "b1"]], "l.eq", [[sym("var"), v_sb2], [sym("imm-i"), 2]], None, None, None)
                    pterm = xa_air_mk_term(
                        "br",
                        [[sym("var"), v_eq2], [sym("blk-ref"), trp_name, None], [sym("blk-ref"), bn, tail(pp)]],
                        None,
                        None
                    )
                    b_pre = xa_air_mk_blk(nb, pre_name, head(pp), xa_air_list_to_vec([pi0, pi1]), pterm, None)
                    b_trp = xa_air_mk_blk(
                        al_wrap((nb + 1)),
                        trp_name,
                        None,
                        xa_air_list_to_vec(None),
                        xa_air_mk_term("trap", [[sym("imm-sym"), "cap"]], None, None),
                        ["cold"]
                    )
                    b_new = xa_air_mk_blk(
                        xa_air_blk_id(blk),
                        bn,
                        xa_air_blk_params(blk),
                        xa_air_list_to_vec(None),
                        xa_air_mk_term("jump", [bf_op], xa_air_term_src(term), xa_air_term_attrs(term)),
                        xa_air_blk_attrs(blk)
                    )
                    bm0 = xa_air_opt_l_sbpos_redir_preds(ps, b, pre_name, blocks, out_m, blkidx, info, map_put({}, b, b_new))
                    merged = xa_air_opt_h_merge_blks(blocks, 0, nb, bm0, None)
                    return xa_air_opt_l_append_blks(merged, 0, nb, [b_pre, b_trp], None)
                else:
                    return xa_air_opt_l_sbpos_try_split_loop(tail(rpo), blocks, preds, in_m, out_m, blkidx, info, nb)

# Forward dataflow pass folding dominated `sandbox == 2` and `wp > 0` guards to compile-time b1 constants,
# plus W12C loop-header sandbox pre-check peeling when entry has `sb=nil` and back-edges prove `sb=t`.
def xa_air_opt_l_sb_pos_core(blocks, blkidx, rr_opt, has_hnd, has_hcase):
    nb = al_len(blocks)
    if ((nb <= 1) or al_truthy(has_hcase)):
        return cons(blocks, None)
    else:
        rr = (xa_air_opt_blks_rpo_opt(blocks, blkidx, has_hnd) if (rr_opt is None) else rr_opt)
        rpo = head(rr)
        info = xa_air_opt_l_sbpos_prescan_rpo(rpo, blocks, None, {}, {}, {}, {}, {}, {})
        if (not al_truthy(nth(0, info))):
            return cons(blocks, None)
        else:
            preds = xa_air_opt_gvn_preds_opt(rpo, blocks, blkidx, {}, (has_hnd if al_truthy(has_hnd) else has_hcase))
            if (preds is None):
                return cons(blocks, None)
            else:
                init_fix_v = xa_air_opt_l_sbpos_init_fix_v_params(xa_air_blk_params(blocks[0]), {})
                init_bot = xa_air_opt_l_sbpos_bot_init(init_fix_v)
                fxp = xa_air_opt_l_sbpos_fixpoint(0, 12, rpo, blocks, preds, blkidx, info, init_bot, {}, {})
                if (fxp is None):
                    return cons(blocks, None)
                else:
                    in_m = head(fxp)
                    out_m = tail(fxp)
                    blks_m = xa_air_opt_l_sbpos_rw_rpo(rpo, blocks, in_m, info, {}, {})
                    if (al_len(blks_m) > 0):
                        return cons(xa_air_opt_h_merge_blks(blocks, 0, nb, blks_m, None), True)
                    elif (not al_truthy(nth(6, info))):
                        return cons(blocks, None)
                    else:
                        cands = xa_air_opt_l_sbpos_split_cands(rpo, blocks, preds, in_m, out_m, blkidx, info, None)
                        s1 = (
                            None
                            if (cands is None)
                            else xa_air_opt_l_sbpos_try_split_loop(cands, blocks, preds, in_m, out_m, blkidx, info, nb)
                        )
                        sblks = (
                            s1
                            if (al_truthy(s1) or (cands is None))
                            else xa_air_opt_l_sbpos_try_split_hdr(cands, blocks, preds, in_m, out_m, blkidx, info, nb)
                        )
                        if (sblks is None):
                            return cons(blocks, None)
                        else:
                            return cons(sblks, True)

# Push every incoming `'var` argument at slot `j` across `edges` onto `(wl . m)` when not yet visited.
# local
def xa_air_opt_l_sc_push_edges(edges, j, wl, m):
    if (edges is None):
        return cons(wl, m)
    else:
        ea = head(edges)
        arg = (nth(j, ea) if (j < xa_list_len(ea)) else None)
        if ((not (arg is None)) and al_eq(xa_air_v_op_tag(arg), sym("var"))):
            an = xa_air_v_op_arg1(arg)
            if (an in m):
                return xa_air_opt_l_sc_push_edges(tail(edges), j, wl, m)
            else:
                return xa_air_opt_l_sc_push_edges(tail(edges), j, cons(an, wl), map_put(m, an, True))
        else:
            return xa_air_opt_l_sc_push_edges(tail(edges), j, wl, m)

# Full O(V+E) backward worklist closure from mutating base vars across both `h.refine` origins and CFG block-param
# edges (`in-edges-m`), guaranteeing no single or composed substitution can feed an immutable value to `l.store.wb`,
# `l.memcpy`, or `l.memset`.
# local
def xa_air_opt_l_sc_mut_wl(wl, m, valtbl, orig_blocks, in_edges_m):
    if (wl is None):
        return m
    else:
        vn = head(wl)
        rest = tail(wl)
        ri = xa_air_v_refine_info(vn, valtbl, orig_blocks)
        p1 = (
            cons(cons(head(ri), rest), map_put(m, head(ri), True))
            if ((not (ri is None)) and (not (head(ri) is None)) and (not (head(ri) in m)))
            else cons(rest, m)
        )
        ve = valtbl.get(vn)
        if ((not (ve is None)) and al_equal(str(nth(5, ve)), "param")):
            b = nth(3, ve)
            edges = in_edges_m.get(b)
            j = (
                -1
                if (edges is None)
                else xa_air_h2l_bparam_pos(xa_air_blk_params(al_vec_ref(orig_blocks, b)), vn, 0)
            )
            p2 = (xa_air_opt_l_sc_push_edges(edges, j, head(p1), tail(p1)) if (j >= 0) else p1)
            return xa_air_opt_l_sc_mut_wl(head(p2), tail(p2), valtbl, orig_blocks, in_edges_m)
        else:
            return xa_air_opt_l_sc_mut_wl(head(p1), tail(p1), valtbl, orig_blocks, in_edges_m)

# Collect direct `'var` base operands of `l.store.wb`/`l.memcpy`/`l.memset` in instructions `[i, ni)` onto `(wl . m)`.
# local
def xa_air_opt_l_sc_seed_insts(insts, i, ni, wl, m):
    if (i >= ni):
        return cons(wl, m)
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        args = xa_air_inst_args(ins)
        base = (nth(1, xa_air_v_mem_operands(args)) if al_equal(op, "l.store.wb") else ((head(args) if pairp(args) else None) if (al_equal(op, "l.memcpy") or al_equal(op, "l.memset")) else None))
        if ((not (base is None)) and al_eq(xa_air_v_op_tag(base), sym("var"))):
            bn = xa_air_v_op_arg1(base)
            if (bn in m):
                return xa_air_opt_l_sc_seed_insts(insts, al_wrap((i + 1)), ni, wl, m)
            else:
                return xa_air_opt_l_sc_seed_insts(insts, al_wrap((i + 1)), ni, cons(bn, wl), map_put(m, bn, True))
        else:
            return xa_air_opt_l_sc_seed_insts(insts, al_wrap((i + 1)), ni, wl, m)

# Scan all blocks `[b, nb)` once to collect initial mutating base seeds.
# local
def xa_air_opt_l_sc_seed_blks(blocks, b, nb, wl, m):
    if (b >= nb):
        return cons(wl, m)
    else:
        is_ = xa_air_blk_insts(al_vec_ref(blocks, b))
        p = xa_air_opt_l_sc_seed_insts(is_, 0, al_len(is_), wl, m)
        return xa_air_opt_l_sc_seed_blks(blocks, al_wrap((b + 1)), nb, head(p), tail(p))

# Compute once per function the backward closure of all SSA vars that can reach `l.store.wb`/`l.memcpy`/`l.memset`.
def xa_air_opt_l_sc_build_mut_set(orig_blocks, in_edges_m, valtbl):
    seeds = xa_air_opt_l_sc_seed_blks(orig_blocks, 0, al_len(orig_blocks), None, {})
    if (head(seeds) is None):
        return tail(seeds)
    else:
        return xa_air_opt_l_sc_mut_wl(head(seeds), tail(seeds), valtbl, orig_blocks, in_edges_m)

# True when substituting `pname` with `root-nm` preserves AIR verifier immutability rules: always true for non-immutable
# values, and also true for immediate scalar constants (`fix`, `nil` tag 7, or `symbol` such as `t`) provided `pname`
# is not in `mut-m`.
def xa_air_opt_l_sc_imm_ok_p(pname, root_nm, ve, valtbl, orig_blocks, mut_m):
    if (not al_truthy(xa_air_v_val_immutable_p(root_nm, valtbl, orig_blocks))):
        return True
    else:
        return (
            (
                lambda vf:
                    al_or(
                        xa_air_opt_tags_has_p(vf, "fix"),
                        lambda: al_or(
                            (lambda tf: (pairp(tf) and al_equal(tail(tf), 7)))(xa_air_v_get_fact(vf, "tag")),
                            lambda: (lambda kf: (pairp(kf) and al_equal(str(tail(kf)), "symbol")))(xa_air_v_get_fact(vf, "kind"))
                        )
                    )
            )(nth(2, ve))
            if (not (pname in mut_m))
            else None
        )

# Fold `(l.storex (type T) base (l.add idx (i k)) (i sc) [(i d)] val)` to `(l.storex (type T) base idx (i sc) (i k*sc+d) val)`.
# Requires null `facts`/`attrs` so no index-dependent attribute can become stale.
def xa_word_l_fold_storex_add(args, facts, isrc, attrs, def_m):
    n = xa_list_len(args)
    if ((not (facts is None)) or
        (not (attrs is None)) or
        (n < 5) or
        (n > 6) or
        (not al_eq(xa_air_v_op_tag(nth(0, args)), sym("imm-type"))) or
        (not al_eq(xa_air_v_op_tag(nth(2, args)), sym("var"))) or
        (not al_eq(xa_air_v_op_tag(nth(3, args)), sym("imm-i")))):
        return None
    else:
        di = def_m.get(xa_air_v_op_arg1(nth(2, args)))
        if ((di is None) or
            (not al_eq(head(di), sym("add-imm"))) or
            (not al_eq(xa_air_v_op_tag(nth(1, di)), sym("var")))):
            return None
        else:
            k = nth(2, di)
            sc = xa_air_v_op_arg1(nth(3, args))
            d = (
                (xa_air_v_op_arg1(nth(4, args)) if al_eq(xa_air_v_op_tag(nth(4, args)), sym("imm-i")) else None)
                if al_num_eq(n, 6)
                else 0
            )
            val_op = (nth(5, args) if al_num_eq(n, 6) else nth(4, args))
            if ((d is None) or
                (not numberp(k)) or
                f64p(k) or
                (not al_truthy(xa_air_s3_fixnum_p(sc))) or
                (sc < 1) or
                (sc > 8) or
                (k < -268435456) or
                (k > 268435456)):
                return None
            else:
                comb = ((k * sc) + d)
                if ((comb >= 0) and (comb <= 2147483647)):
                    return xa_air_mk_inst(
                        None,
                        "l.storex",
                        [nth(0, args), nth(1, args), nth(1, di), nth(3, args), [sym("imm-i"), comb], val_op],
                        facts,
                        isrc,
                        attrs
                    )
                else:
                    return None

# Extract exact non-negative `(len-is K)` constant from a fact list, or nil.
# local
def xa_air_dp_len_is_fact(fs):
    if (fs is None):
        return None
    elif (pairp(head(fs)) and
        al_equal(str(head(head(fs))), "len-is") and
        pairp(tail(head(fs))) and
        numberp(nth(1, head(fs))) and
        (not f64p(nth(1, head(fs)))) and
        (nth(1, head(fs)) >= 0) and
        (nth(1, head(fs)) <= 1125899906842623)):
        return nth(1, head(fs))
    else:
        return xa_air_dp_len_is_fact(tail(fs))

# True when `fs` proves a vector kind whose element count lives at tagged offset `+3`.
# local
def xa_air_dp_vec_kind_p(fs):
    if (fs is None):
        return None
    elif (pairp(head(fs)) and
        al_equal(str(head(head(fs))), "kind") and
        pairp(tail(head(fs))) and
        al_truthy((
            lambda k:
                (
                    al_equal(k, "vec") or
                    (
                        al_equal(k, "i64-vec") or
                        (
                            al_equal(k, "i32-vec") or
                            (al_equal(k, "f64-vec") or (al_equal(k, "f32-vec") or al_equal(k, "u8-vec")))
                        )
                    )
                )
        )(str(nth(1, head(fs)))))):
        return True
    else:
        return xa_air_dp_vec_kind_p(tail(fs))

# True when `fs` proves a packed vector kind (excluding plain `vec` which admits raw structs 120/152) whose element count always lives at `+3`.
# local
def xa_air_dp_packed_vec_kind_p(fs):
    if (fs is None):
        return None
    elif (pairp(head(fs)) and
        al_equal(str(head(head(fs))), "kind") and
        pairp(tail(head(fs))) and
        al_truthy((
            lambda k:
                (
                    al_equal(k, "i64-vec") or
                    (
                        al_equal(k, "i32-vec") or
                        (al_equal(k, "f64-vec") or (al_equal(k, "f32-vec") or al_equal(k, "u8-vec")))
                    )
                )
        )(str(nth(1, head(fs)))))):
        return True
    else:
        return xa_air_dp_packed_vec_kind_p(tail(fs))

# Largest power-of-two factor <= 2^16 dividing nonzero mask `m` (so every value matching `m` is a multiple of it).
def xa_air_opt_kb_low_step(m, step: int):
    if ((step >= 65536) or (not al_num_eq((m % al_wrap((step * 2))), 0))):
        return step
    else:
        return xa_air_opt_kb_low_step(m, al_wrap((step * 2)))

# Align non-negative `lo` up to the next multiple of `step` (`2^k >= 2`, dividing mask `m`).
def xa_air_opt_kb_align_lo(lo, step):
    if ((lo is None) or (lo < 0) or (step <= 1)):
        return lo
    else:
        r = (lo % step)
        if al_num_eq(r, 0):
            return lo
        else:
            return (lo + (step - r))

# Align non-negative `hi` down to the previous multiple of `step` (`2^k >= 2`, dividing mask `m`).
def xa_air_opt_kb_align_hi(hi, step):
    if ((hi is None) or (hi < 0) or (step <= 1)):
        return hi
    else:
        return (hi - (hi % step))

# Fast-path dom-prop hook: folds fact-free `(l.load (type i64) vec 3)` -> `(imm . K)` for `(len-is K)` vectors,
# CSEs immutable fixed-length vector length loads via `"vl:"`, scaled length shifts `(l.shl lv 3)` via `"s3:"`, and
# pure `(l.val.bits fix_v)` within call-free regions via `"vb:"` (`(hit . prev)` / `(rec . key)`).
def xa_air_opt_dp_fast_sub(one, op, dty, args, facts, attrs, valtbl, ptr_m, add_m0):
    if (not (al_truthy(one) and al_equal(dty, "i64") and (facts is None) and (attrs is None))):
        return None
    elif (al_equal(op, "l.load") and
        pairp(args) and
        pairp(tail(args)) and
        pairp(tail(tail(args))) and
        al_eq(xa_air_v_op_tag(nth(0, args)), sym("imm-type")) and
        al_equal(str(xa_air_v_op_arg1(nth(0, args))), "i64") and
        al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")) and
        al_eq(xa_air_v_op_tag(nth(2, args)), sym("imm-i")) and
        al_num_eq(xa_air_v_op_arg1(nth(2, args)), 3)):
        vn = xa_air_v_op_arg1(nth(1, args))
        rv = (
            lambda r:
                (vn if (r is None) else r)
        )((ptr_m.get(("ref:" + vn)) if (al_len(ptr_m) > 0) else None))
        fs = xa_air_v_val_facts(vn, valtbl)
        rfs = (fs if al_equal(rv, vn) else xa_air_v_val_facts(rv, valtbl))
        k0 = (xa_air_dp_len_is_fact(fs) if al_truthy(xa_air_dp_vec_kind_p(fs)) else None)
        k = (k0 if (not (k0 is None)) else (xa_air_dp_len_is_fact(rfs) if al_truthy(xa_air_dp_vec_kind_p(rfs)) else None))
        if (not (k is None)):
            return cons(sym("imm"), k)
        elif (al_truthy(xa_air_dp_packed_vec_kind_p(fs)) or
            al_truthy(xa_air_dp_packed_vec_kind_p(rfs)) or
            ((al_len(ptr_m) > 0) and
                ((("pv:" + vn) in ptr_m) or
                    (("pv:" + rv) in ptr_m) or
                    (("s104:" + vn) in ptr_m) or
                    (("s104:" + rv) in ptr_m)))):
            ck = ("vl:" + rv)
            hit = add_m0.get(ck)
            if (hit is None):
                return cons(sym("rec"), ck)
            else:
                return cons(sym("hit"), hit)
        else:
            return None
    elif (al_equal(op, "l.shl") and
        pairp(args) and
        pairp(tail(args)) and
        al_eq(xa_air_v_op_tag(head(args)), sym("var")) and
        al_equal(nth(1, args), [sym("imm-i"), 3]) and
        (al_len(ptr_m) > 0) and
        (("lv:" + xa_air_v_op_arg1(head(args))) in ptr_m)):
        k = ("s3:" + xa_air_v_op_arg1(head(args)))
        hit = add_m0.get(k)
        if (hit is None):
            return cons(sym("rec"), k)
        else:
            return cons(sym("hit"), hit)
    elif (al_equal(op, "l.val.bits") and pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("var"))):
        vn = xa_air_v_op_arg1(head(args))
        fs = xa_air_v_val_facts(vn, valtbl)
        if (not al_truthy(xa_air_v_has_fact_p(fs, "fix"))):
            return None
        else:
            k = ("vb:" + vn)
            hit = add_m0.get(k)
            if (hit is None):
                return cons(sym("rec"), k)
            else:
                return cons(sym("hit"), hit)
    else:
        return xa_air_opt_r2_dp_bw_mul_sub(op, args, valtbl, add_m0)

# ---- Shared Closed-World Candidate & Escape Scanner (AIR-H and AIR-L) ----
# Mark any `(sym name)` / `(imm-sym name)` / `(sym-addr name)` or closure/raw data payload name in `stk` as escaped.
def xa_air_ipa2_scan_data(stk, esc_m):
    if (stk is None):
        return esc_m
    else:
        x = head(stk)
        r = tail(stk)
        if (not pairp(x)):
            return xa_air_ipa2_scan_data(r, esc_m)
        elif ((al_eq(head(x), sym("sym")) or
                al_eq(head(x), sym("imm-sym")) or
                al_eq(head(x), sym("sym-addr"))) and
            pairp(tail(x))):
            return xa_air_ipa2_scan_data(r, map_put(esc_m, str(head(tail(x))), True))
        elif (pairp(tail(x)) and
            pairp(tail(tail(x))) and
            al_truthy((lambda k: (al_equal(k, "closure") or al_equal(k, "raw")))(str(nth(1, x))))):
            return xa_air_ipa2_scan_data(r, xa_air_dbp_mark_facts([nth(2, x)], esc_m))
        else:
            return xa_air_ipa2_scan_data(cons(head(x), cons(tail(x), r)), esc_m)

# Mark any `imm-sym` (and its checked wproof partner, if a worker symbol) inside operand list `ops` as escaped.
# local
def xa_air_ipa2_esc_ops(ops, esc_m):
    if (ops is None):
        return esc_m
    else:
        op = head(ops)
        tg = (head(op) if pairp(op) else None)
        if al_eq(tg, sym("imm-sym")):
            s = str(nth(1, op))
            pt = xa_air_wproof_partner(s)
            e1 = map_put(esc_m, s, True)
            return xa_air_ipa2_esc_ops(tail(ops), (e1 if (pt is None) else map_put(e1, pt, True)))
        elif al_eq(tg, sym("blk-ref")):
            return xa_air_ipa2_esc_ops(xa_append_fast(nth(2, op), tail(ops)), esc_m)
        elif al_eq(tg, sym("sw-arm")):
            return xa_air_ipa2_esc_ops(cons(nth(2, op), tail(ops)), esc_m)
        else:
            return xa_air_ipa2_esc_ops(tail(ops), esc_m)

# Scan instructions of one block for symbol escapes and direct call targets.
# local
def xa_air_ipa2_scan_insts(insts, i: int, n: int, esc_m, called_m):
    if (i >= n):
        return cons(esc_m, called_m)
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        args = xa_air_inst_args(ins)
        if ((al_equal(op, "call") or al_equal(op, "call.u")) and
            pairp(args) and
            al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym"))):
            tgt = str(xa_air_v_op_arg1(head(args)))
            return xa_air_ipa2_scan_insts(insts, al_wrap((i + 1)), n, xa_air_ipa2_esc_ops(tail(args), esc_m), map_put(called_m, tgt, True))
        else:
            return xa_air_ipa2_scan_insts(insts, al_wrap((i + 1)), n, xa_air_ipa2_esc_ops(args, esc_m), called_m)

# Scan all blocks of one function for symbol escapes and direct call/tailcall targets.
# local
def xa_air_ipa2_scan_blks(blks, b: int, nb: int, esc_m, called_m):
    if (b >= nb):
        return cons(esc_m, called_m)
    else:
        blk = al_vec_ref(blks, b)
        insts = xa_air_blk_insts(blk)
        ir = xa_air_ipa2_scan_insts(insts, 0, al_len(insts), esc_m, called_m)
        tm = xa_air_blk_term(blk)
        top = ("" if (tm is None) else str(xa_air_term_op(tm)))
        targs = (None if (tm is None) else xa_air_term_args(tm))
        if ((al_equal(top, "tailcall") or al_equal(top, "tailcall.u")) and
            pairp(targs) and
            al_eq(xa_air_v_op_tag(head(targs)), sym("imm-sym"))):
            tgt = str(xa_air_v_op_arg1(head(targs)))
            return xa_air_ipa2_scan_blks(blks, al_wrap((b + 1)), nb, xa_air_ipa2_esc_ops(tail(targs), head(ir)), map_put(tail(ir), tgt, True))
        else:
            return xa_air_ipa2_scan_blks(blks, al_wrap((b + 1)), nb, xa_air_ipa2_esc_ops(targs, head(ir)), tail(ir))

# Scan all functions for escapes and direct call targets.
# local
def xa_air_ipa2_scan_fns(fns, esc_m, called_m):
    if (fns is None):
        return cons(esc_m, called_m)
    else:
        blks = xa_air_fn_blocks(head(fns))
        r = xa_air_ipa2_scan_blks(blks, 0, al_len(blks), esc_m, called_m)
        return xa_air_ipa2_scan_fns(tail(fns), head(r), tail(r))

# True when `fn` is a non-escaping `mod-local` (or `ipa-owner` / PTW twin) candidate called directly.
# local
def xa_air_ipa2_cand_p(fn, esc_m, called_m):
    nm = str(xa_air_fn_name(fn))
    attrs = xa_air_fn_attrs(fn)
    blks = xa_air_fn_blocks(fn)
    return (
        (
            (
                al_bool((not al_truthy(xa_air_v_has_attr_p(attrs, "entry")))) and
                (
                    al_bool((not al_truthy(xa_air_v_has_attr_p(attrs, "ffi-export")))) and
                    (
                        al_bool((not al_truthy(xa_air_v_has_attr_p(attrs, "isr")))) and
                        (
                            al_bool((not al_truthy(xa_air_v_has_attr_p(attrs, "no-tc")))) and
                            (
                                al_bool((not al_truthy(xa_air_v_has_attr_p(attrs, "noguard")))) and
                                (al_bool((not (nm in esc_m))) and al_bool((nm in called_m)))
                            )
                        )
                    )
                )
            )
            if al_truthy(al_or(
                xa_air_v_has_attr_p(attrs, "mod-local"),
                lambda: al_bool((not (xa_air_v_get_attr(attrs, "ipa-owner") is None)))
            ))
            else None
        )
        if (al_len(blks) > 0)
        else None
    )

# Build map of eligible candidate function names -> fn.
# local
def xa_air_ipa2_build_cands(fns, esc_m, called_m, cands):
    if (fns is None):
        return cands
    else:
        fn = head(fns)
        return xa_air_ipa2_build_cands(tail(fns), esc_m, called_m, (
            map_put(cands, str(xa_air_fn_name(fn)), fn)
            if al_truthy(xa_air_ipa2_cand_p(fn, esc_m, called_m))
            else cands
        ))

# ---- 1. Closed-World AIR-H Proper-List (`plist`) GFP ----
# Seed optimistic `t` for candidate val params, candidate returns, and non-handler val block params.
# local
def xa_air_ipa_pl_seed_params(ps, key_pfx, idx: int, pm):
    if (ps is None):
        return pm
    else:
        p = head(ps)
        return xa_air_ipa_pl_seed_params(tail(ps), key_pfx, al_wrap((idx + 1)), (
            map_put(pm, (key_pfx + str(idx)), True)
            if al_equal(str(xa_air_v_param_type(p)), "val")
            else pm
        ))

# Seed optimistic `bpl` entries for blocks `b..nb-1` of function `nm` (never handler or `h.case`/`inst-tgts` blocks).
# local
def xa_air_ipa_pl_seed_blks(nm, blks, b: int, nb: int, inst_tgts, bpl):
    if (b >= nb):
        return bpl
    else:
        blk = al_vec_ref(blks, b)
        bn = str(xa_air_blk_name(blk))
        nbpl = (
            bpl
            if (al_num_eq(b, 0) or
                al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")) or
                (bn in inst_tgts))
            else xa_air_ipa_pl_seed_params(xa_air_blk_params(blk), (nm + ":" + (bn + ":")), 0, bpl)
        )
        return xa_air_ipa_pl_seed_blks(nm, blks, al_wrap((b + 1)), nb, inst_tgts, nbpl)

# Seed initial optimistic `(param-pl ret-pl bpl)` across all functions, honoring `rpos` `(rpo . inst-tgts)` maps.
# local
def xa_air_ipa_pl_seed_fns(fns, rpos, cands, ppl, rpl, bpl):
    if (fns is None):
        return [ppl, rpl, bpl]
    else:
        fn = head(fns)
        nm = str(xa_air_fn_name(fn))
        blks = xa_air_fn_blocks(fn)
        nb = al_len(blks)
        ri = rpos.get(nm)
        it = (tail(ri) if pairp(ri) else {})
        b0_it = (al_bool((nb > 0)) and al_bool((str(xa_air_blk_name(blks[0])) in it)))
        is_c = (al_bool((nm in cands)) and al_bool((not al_truthy(b0_it))))
        ppl1 = (
            xa_air_ipa_pl_seed_params(xa_air_fn_params(fn), (nm + ":"), 0, ppl)
            if al_truthy(is_c)
            else ppl
        )
        rpl1 = (
            map_put(rpl, nm, True)
            if (al_truthy(is_c) and
                al_num_eq(xa_list_len(xa_air_fn_rets(fn)), 1) and
                al_equal(str(head(xa_air_fn_rets(fn))), "val"))
            else rpl
        )
        bpl1 = xa_air_ipa_pl_seed_blks(nm, blks, 0, nb, it, bpl)
        return xa_air_ipa_pl_seed_fns(tail(fns), rpos, cands, ppl1, rpl1, bpl1)

# True when operand `op` is proven proper-list under local `lm`.
# local
def xa_air_ipa_pl_op_p(op, lm):
    tg = xa_air_v_op_tag(op)
    if al_eq(tg, sym("imm-nil")):
        return True
    elif al_eq(tg, sym("var")):
        return al_bool((not (lm.get(xa_air_v_op_arg1(op)) is None)))
    else:
        return None

# Load block `b`'s entry params into local `lm` from frozen `ppl`/`bpl`.
# local
def xa_air_ipa_pl_load_bp(ps, key_pfx, idx: int, src_m, lm):
    if (ps is None):
        return lm
    else:
        p = head(ps)
        return xa_air_ipa_pl_load_bp(tail(ps), key_pfx, al_wrap((idx + 1)), src_m, (
            map_put(lm, xa_air_v_param_name(p), True)
            if (not (src_m.get((key_pfx + str(idx))) is None))
            else lm
        ))

# Prune target key-prefix entries for any arg in `args` not proven `plist` in `lm`.
# local
def xa_air_ipa_pl_check_args(args, key_pfx, idx: int, arity: int, lm, m, chg):
    if (idx >= arity):
        return cons(m, chg)
    else:
        k = (key_pfx + str(idx))
        ok = (xa_air_ipa_pl_op_p(head(args), lm) if pairp(args) else None)
        was = al_bool((not (m.get(k) is None)))
        return xa_air_ipa_pl_check_args((tail(args) if pairp(args) else None), key_pfx, al_wrap((idx + 1)), arity, lm, (map_del(m, k) if (al_truthy(was) and (not al_truthy(ok))) else m), (chg if al_truthy(chg) else (al_bool((not al_truthy(ok))) if al_truthy(was) else None)))

# Prune `plist` param facts on candidate `tgt` and, for a W13-C worker symbol, its checked fallback partner.
# local
def xa_air_ipa_pl_check_site(tgt, args, cands, lm, nppl, chg):
    cfn = cands.get(tgt)
    pr1 = (
        cons(nppl, chg)
        if (cfn is None)
        else xa_air_ipa_pl_check_args(args, (tgt + ":"), 0, xa_list_len(xa_air_fn_params(cfn)), lm, nppl, chg)
    )
    pt = xa_air_wproof_partner(tgt)
    pfn = (None if (pt is None) else cands.get(pt))
    if (pfn is None):
        return pr1
    else:
        return xa_air_ipa_pl_check_args(args, (pt + ":"), 0, xa_list_len(xa_air_fn_params(pfn)), lm, head(pr1), tail(pr1))

# Transfer one block's instructions for `plist` GFP, pruning callee params in `nppl`.
# local
def xa_air_ipa_pl_insts(insts, i: int, n: int, cands, rpl, lm, nppl, chg):
    if (i >= n):
        return [lm, nppl, chg]
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        args = xa_air_inst_args(ins)
        dsts = xa_air_inst_dsts(ins)
        one = (pairp(dsts) and al_bool((tail(dsts) is None)))
        d0 = (xa_air_v_dst_name(head(dsts)) if al_truthy(one) else None)
        is_call = (
            (al_equal(op, "call") or al_equal(op, "call.u")) and
            (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")))
        )
        tgt = (str(xa_air_v_op_arg1(head(args))) if al_truthy(is_call) else None)
        cfn = (None if (tgt is None) else cands.get(tgt))
        pr = (
            cons(nppl, chg)
            if (tgt is None)
            else xa_air_ipa_pl_check_site(tgt, tail(args), cands, lm, nppl, chg)
        )
        is_pl = (None if (not al_truthy(one)) else (True if (al_equal(op, "h.const") and pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-nil"))) else (xa_air_ipa_pl_op_p(nth(1, args), lm) if (al_equal(op, "h.cons") and pairp(args) and pairp(tail(args))) else (xa_air_ipa_pl_op_p(head(args), lm) if ((al_equal(op, "h.cdr") or al_equal(op, "h.refine")) and pairp(args)) else (al_bool((not (rpl.get(tgt) is None))) if (not (cfn is None)) else None)))))
        return xa_air_ipa_pl_insts(insts, al_wrap((i + 1)), n, cands, rpl, (map_put(lm, d0, True) if al_truthy(is_pl) else lm), head(pr), tail(pr))

# Prune `nppl` (for block-0 back-edges!) and `nbpl` across all `blk-ref`/`sw-arm` outgoing edges in `ops`.
# local
def xa_air_ipa_pl_term_edges(nm, ops, blkidx, blks, lm, nppl, nbpl, chg):
    if (ops is None):
        return [nppl, nbpl, chg]
    else:
        op = head(ops)
        tg = xa_air_v_op_tag(op)
        if al_eq(tg, sym("blk-ref")):
            tbn = str(xa_air_v_op_arg1(op))
            tbi = blkidx.get(tbn)
            targs = nth(2, op)
            if (tbi is None):
                return xa_air_ipa_pl_term_edges(nm, tail(ops), blkidx, blks, lm, nppl, nbpl, chg)
            elif al_num_eq(tbi, 0):
                pr = xa_air_ipa_pl_check_args(targs, (nm + ":"), 0, xa_list_len(xa_air_blk_params(blks[0])), lm, nppl, chg)
                return xa_air_ipa_pl_term_edges(nm, tail(ops), blkidx, blks, lm, head(pr), nbpl, tail(pr))
            else:
                pr = xa_air_ipa_pl_check_args(targs, (nm + ":" + (tbn + ":")), 0, xa_list_len(xa_air_blk_params(al_vec_ref(blks, tbi))), lm, nbpl, chg)
                return xa_air_ipa_pl_term_edges(nm, tail(ops), blkidx, blks, lm, nppl, head(pr), tail(pr))
        elif al_eq(tg, sym("sw-arm")):
            return xa_air_ipa_pl_term_edges(nm, cons(nth(2, op), tail(ops)), blkidx, blks, lm, nppl, nbpl, chg)
        else:
            return xa_air_ipa_pl_term_edges(nm, tail(ops), blkidx, blks, lm, nppl, nbpl, chg)

# Transfer one block (and its terminator) during one `plist` GFP round.
# local
def xa_air_ipa_pl_blk(fn, b, cands, ppl, rpl, bpl, nppl, nrpl, nbpl, chg, lm):
    nm = str(xa_air_fn_name(fn))
    blks = xa_air_fn_blocks(fn)
    blk = al_vec_ref(blks, b)
    bp = xa_air_blk_params(blk)
    pfx = ((nm + ":") if al_num_eq(b, 0) else (nm + ":" + (str(xa_air_blk_name(blk)) + ":")))
    lm0 = xa_air_ipa_pl_load_bp(bp, pfx, 0, (ppl if al_num_eq(b, 0) else bpl), lm)
    insts = xa_air_blk_insts(blk)
    ir = xa_air_ipa_pl_insts(insts, 0, al_len(insts), cands, rpl, lm0, nppl, chg)
    lm1 = nth(0, ir)
    np1 = nth(1, ir)
    ch1 = nth(2, ir)
    tm = xa_air_blk_term(blk)
    top = ("" if (tm is None) else str(xa_air_term_op(tm)))
    targs = (None if (tm is None) else xa_air_term_args(tm))
    er = xa_air_ipa_pl_term_edges(nm, targs, xa_air_fn_blkidx(fn), blks, lm1, np1, nbpl, ch1)
    np2 = nth(0, er)
    nb1 = nth(1, er)
    ch2 = nth(2, er)
    is_tc = (
        (al_equal(top, "tailcall") or al_equal(top, "tailcall.u")) and
        (pairp(targs) and al_eq(xa_air_v_op_tag(head(targs)), sym("imm-sym")))
    )
    tgt = (str(xa_air_v_op_arg1(head(targs))) if al_truthy(is_tc) else None)
    cfn = (None if (tgt is None) else cands.get(tgt))
    tc_pr = (
        cons(np2, ch2)
        if (tgt is None)
        else xa_air_ipa_pl_check_site(tgt, tail(targs), cands, lm1, np2, ch2)
    )
    was_r = al_bool((not (nrpl.get(nm) is None)))
    bad_r = (
        (al_bool((not (pairp(targs) and (tail(targs) is None) and al_truthy(xa_air_ipa_pl_op_p(head(targs), lm1))))) if al_equal(top, "ret") else ((al_bool((cfn is None)) or al_bool((rpl.get(tgt) is None))) if al_truthy(is_tc) else (None if (al_equal(top, "jump") or
            al_equal(top, "br") or
            al_equal(top, "switch") or
            al_equal(top, "trap") or
            al_equal(top, "unreachable") or
            al_equal(top, "")) else True)))
        if al_truthy(was_r)
        else None
    )
    return [
        lm1,
        head(tc_pr),
        (map_del(nrpl, nm) if al_truthy(bad_r) else nrpl),
        nb1,
        al_or(tail(tc_pr), lambda: bad_r)
    ]

# Transfer all blocks of one function in RPO order for one `plist` GFP round.
# local
def xa_air_ipa_pl_fn_rpo(fn, rpo, cands, ppl, rpl, bpl, nppl, nrpl, nbpl, chg, lm):
    if (rpo is None):
        return [nppl, nrpl, nbpl, chg]
    else:
        r = xa_air_ipa_pl_blk(fn, head(rpo), cands, ppl, rpl, bpl, nppl, nrpl, nbpl, chg, lm)
        return xa_air_ipa_pl_fn_rpo(fn, tail(rpo), cands, ppl, rpl, bpl, nth(1, r), nth(2, r), nth(3, r), nth(4, r), nth(0, r))

# One synchronous GFP round over all module functions.
# local
def xa_air_ipa_pl_round(fns, rpos, cands, ppl, rpl, bpl, nppl, nrpl, nbpl, chg):
    if (fns is None):
        return [nppl, nrpl, nbpl, chg]
    else:
        fn = head(fns)
        nm = str(xa_air_fn_name(fn))
        ri = rpos.get(nm)
        rpo = (head(ri) if pairp(ri) else None)
        r = (
            [nppl, nrpl, nbpl, chg]
            if (rpo is None)
            else xa_air_ipa_pl_fn_rpo(fn, rpo, cands, ppl, rpl, bpl, nppl, nrpl, nbpl, chg, {})
        )
        return xa_air_ipa_pl_round(tail(fns), rpos, cands, ppl, rpl, bpl, nth(0, r), nth(1, r), nth(2, r), nth(3, r))

# Build map `fn-name -> (rpo . inst-tgts)` (including handler AND `h.case`-reachable blocks!) once before the GFP loop.
# local
def xa_air_ipa_pl_rpos(fns, acc):
    if (fns is None):
        return acc
    else:
        fn = head(fns)
        blks = xa_air_fn_blocks(fn)
        nb = al_len(blks)
        return xa_air_ipa_pl_rpos(tail(fns), (
            acc
            if al_num_eq(nb, 0)
            else (
                lambda it:
                    (
                        lambda scan_i:
                            map_put(acc, str(xa_air_fn_name(fn)), cons(head(xa_air_opt_blks_rpo_opt(blks, xa_air_fn_blkidx(fn), scan_i)), it))
                    )(al_or(xa_air_opt_has_handler_p(blks, 0, nb), lambda: al_bool((al_len(it) > 0))))
            )(xa_air_dbp_inst_tgts_blks(blks, 0, nb, {}))
        ))

# Run synchronous `plist` GFP up to 12 rounds; fail-closed returning nil if unconverged.
# local
def xa_air_ipa_pl_gfp(fns, rpos, cands, ppl, rpl, bpl, rem: int):
    if (rem <= 0):
        return None
    else:
        r = xa_air_ipa_pl_round(fns, rpos, cands, ppl, rpl, bpl, ppl, rpl, bpl, None)
        if al_truthy(nth(3, r)):
            return xa_air_ipa_pl_gfp(fns, rpos, cands, nth(0, r), nth(1, r), nth(2, r), al_wrap((rem - 1)))
        else:
            return [nth(0, r), nth(1, r), nth(2, r)]

# Add `(kind list)` fact to param list `ps` for indices marked in `src-m` under `key-pfx`.
# local
def xa_air_ipa_pl_stamp_ps(ps, key_pfx, idx: int, src_m, acc, chg):
    if (ps is None):
        return cons(reverse(acc), chg)
    else:
        p = head(ps)
        k = (key_pfx + str(idx))
        fs = xa_air_v_param_facts(p)
        add_p = (
            al_bool((not (src_m.get(k) is None))) and
            (
                al_bool((not al_truthy(xa_air_sbb_has_kind_p(fs, "list")))) and
                al_bool((not al_truthy(xa_air_sbb_has_kind_p(fs, "pair"))))
            )
        )
        return xa_air_ipa_pl_stamp_ps(tail(ps), key_pfx, al_wrap((idx + 1)), src_m, cons(
            (
                [xa_air_v_param_name(p), xa_air_v_param_type(p), cons(["kind", "list"], fs)]
                if al_truthy(add_p)
                else p
            ),
            acc
        ), (chg if al_truthy(chg) else add_p))

# Stamp `(kind list)` on proven-`plist` `h.cdr` instructions in one block.
# local
def xa_air_ipa_pl_rw_insts(insts, i: int, n: int, cands, rpl, lm, acc, chg):
    if (i >= n):
        return [lm, (xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else insts), chg]
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        args = xa_air_inst_args(ins)
        dsts = xa_air_inst_dsts(ins)
        one = (pairp(dsts) and al_bool((tail(dsts) is None)))
        d0 = (xa_air_v_dst_name(head(dsts)) if al_truthy(one) else None)
        is_call = (
            (al_equal(op, "call") or al_equal(op, "call.u")) and
            (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")))
        )
        tgt = (str(xa_air_v_op_arg1(head(args))) if al_truthy(is_call) else None)
        is_pl = (None if (not al_truthy(one)) else (True if (al_equal(op, "h.const") and pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-nil"))) else (xa_air_ipa_pl_op_p(nth(1, args), lm) if (al_equal(op, "h.cons") and pairp(args) and pairp(tail(args))) else (xa_air_ipa_pl_op_p(head(args), lm) if ((al_equal(op, "h.cdr") or al_equal(op, "h.refine")) and pairp(args)) else (al_bool((not (rpl.get(tgt) is None))) if ((not (tgt is None)) and (tgt in cands)) else None)))))
        fs = xa_air_inst_facts(ins)
        stamp_p = (
            (
                al_equal(op, "h.cdr") and
                (
                    al_bool((not al_truthy(xa_air_sbb_has_kind_p(fs, "list")))) and
                    al_bool((not al_truthy(xa_air_sbb_has_kind_p(fs, "pair"))))
                )
            )
            if al_truthy(is_pl)
            else None
        )
        nins = (
            xa_air_mk_inst(
                dsts,
                xa_air_inst_op(ins),
                args,
                cons(["kind", "list"], fs),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            )
            if al_truthy(stamp_p)
            else ins
        )
        nacc = (cons(nins, acc) if al_truthy(chg) else (cons(nins, xa_air_opt_gvn_prefix(insts, 0, i, None)) if al_truthy(stamp_p) else None))
        return xa_air_ipa_pl_rw_insts(insts, al_wrap((i + 1)), n, cands, rpl, (map_put(lm, d0, True) if al_truthy(is_pl) else lm), nacc, (chg if al_truthy(chg) else stamp_p))

# Rewrite all blocks of one function with converged `plist` facts.
# local
def xa_air_ipa_pl_rw_fn(fn, rpo, cands, ppl, rpl, bpl):
    nm = str(xa_air_fn_name(fn))
    blks = xa_air_fn_blocks(fn)
    nb = al_len(blks)
    fp_r = (
        xa_air_ipa_pl_stamp_ps(xa_air_fn_params(fn), (nm + ":"), 0, ppl, None, None)
        if (nm in cands)
        else cons(xa_air_fn_params(fn), None)
    )
    edits = xa_air_ipa_pl_rw_blks(nm, blks, rpo, cands, ppl, rpl, bpl, {}, {}, None)
    if ((not al_truthy(tail(fp_r))) and al_num_eq(al_len(head(edits)), 0)):
        return fn
    else:
        nblks = (
            blks
            if al_num_eq(al_len(head(edits)), 0)
            else xa_air_opt_h_merge_blks(blks, 0, nb, head(edits), None)
        )
        fn1 = xa_air_mk_fn(
            xa_air_fn_name(fn),
            head(fp_r),
            xa_air_fn_rets(fn),
            xa_air_fn_effects(fn),
            xa_air_fn_caps(fn),
            nblks,
            {},
            None,
            {},
            xa_air_fn_attrs(fn)
        )
        return xa_air_opt_rebuild_fn(fn1, nblks)

# RPO rewrite loop over blocks of `nm`.
# local
def xa_air_ipa_pl_rw_blks(nm, blks, rpo, cands, ppl, rpl, bpl, lm, edits, chg):
    if (rpo is None):
        return cons(edits, chg)
    else:
        b = head(rpo)
        blk = al_vec_ref(blks, b)
        pfx = ((nm + ":") if al_num_eq(b, 0) else (nm + ":" + (str(xa_air_blk_name(blk)) + ":")))
        src_m = (ppl if al_num_eq(b, 0) else bpl)
        bp_r = xa_air_ipa_pl_stamp_ps(xa_air_blk_params(blk), pfx, 0, src_m, None, None)
        lm0 = xa_air_ipa_pl_load_bp(xa_air_blk_params(blk), pfx, 0, src_m, lm)
        insts = xa_air_blk_insts(blk)
        ir = xa_air_ipa_pl_rw_insts(insts, 0, al_len(insts), cands, rpl, lm0, None, None)
        bchg = al_or(tail(bp_r), lambda: nth(2, ir))
        ned = (
            map_put(edits, b, xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                head(bp_r),
                nth(1, ir),
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            ))
            if al_truthy(bchg)
            else edits
        )
        return xa_air_ipa_pl_rw_blks(nm, blks, tail(rpo), cands, ppl, rpl, bpl, nth(0, ir), ned, (chg if al_truthy(chg) else bchg))

# Apply `xa-air-ipa-pl-rw-fn` over all module functions.
# local
def xa_air_ipa_pl_apply_fns(fns, rpos, cands, ppl, rpl, bpl, acc):
    if (fns is None):
        return reverse(acc)
    else:
        fn = head(fns)
        ri = rpos.get(str(xa_air_fn_name(fn)))
        rpo = (head(ri) if pairp(ri) else None)
        return xa_air_ipa_pl_apply_fns(tail(fns), rpos, cands, ppl, rpl, bpl, cons((fn if (rpo is None) else xa_air_ipa_pl_rw_fn(fn, rpo, cands, ppl, rpl, bpl)), acc))

# Whole-module AIR-H proper-list GFP pass: stamps `(kind list)` onto proven proper-list params and `h.cdr` results,
# honoring module-data symbol escapes from `data-kinds` and abnormal `h.case`/handler control flow.
def xa_air_ipa_plist_mod(funcs, data_kinds):
    if (funcs is None):
        return funcs
    else:
        esc0 = (
            {}
            if (data_kinds is None)
            else (lambda de: ({} if (de is None) else de))(data_kinds.get(sym("data-esc")))
        )
        sc = xa_air_ipa2_scan_fns(funcs, esc0, {})
        cands = xa_air_ipa2_build_cands(funcs, head(sc), tail(sc), {})
        if al_num_eq(al_len(cands), 0):
            return funcs
        else:
            rpos = xa_air_ipa_pl_rpos(funcs, {})
            sd = xa_air_ipa_pl_seed_fns(funcs, rpos, cands, {}, {}, {})
            fxp = xa_air_ipa_pl_gfp(funcs, rpos, cands, nth(0, sd), nth(1, sd), nth(2, sd), 12)
            if (fxp is None):
                return funcs
            else:
                return xa_air_ipa_pl_apply_fns(funcs, rpos, cands, nth(0, fxp), nth(1, fxp), nth(2, fxp), None)

# ---- 2. Closed-World AIR-L Exact Vector Length `(len-is K)` + Interval `(range lo hi)` IPA ----
# True when `rtn` is a runtime vector constructor taking length `n` as arg1.
# local
def xa_air_ipa_lr_make_rt_p(rtn):
    return (
        al_equal(rtn, "rt_b_vec_make") or
        (
            al_equal(rtn, "rt_b_i64_vec_make") or
            (
                al_equal(rtn, "rt_b_i32_vec_make") or
                (
                    al_equal(rtn, "rt_b_f64_vec_make") or
                    (al_equal(rtn, "rt_b_f32_vec_make") or al_equal(rtn, "rt_b_u8_vec_make"))
                )
            )
        )
    )

# True when `rtn` is a runtime vector element setter/mutator preserving arg0's exact length.
# local
def xa_air_ipa_lr_set_rt_p(rtn):
    return (
        True
        if al_equal(rtn, "rt_b_vec_set")
        else (True if al_equal(rtn, "rt_fbip_vec_set") else xa_air_opt_dp_len_pres_rt_p(rtn))
    )

# Meet two exact-length lattice values (`'top`, `(len . K)`, `'bot`).
# local
def xa_air_ipa_lr_len_meet(a, b):
    if ((a is None) or al_eq(a, sym("top"))):
        return b
    elif ((b is None) or al_eq(b, sym("top"))):
        return a
    elif (al_eq(a, sym("bot")) or al_eq(b, sym("bot"))):
        return sym("bot")
    elif (pairp(a) and pairp(b) and al_num_eq(tail(a), tail(b))):
        return a
    else:
        return sym("bot")

# Join two half-bounded signed intervals (`'bot` = unseen, `(lo . hi)` where `nil` = `±∞`, `'top` = `(-∞, +∞)`).
# Sound directional widening sends any moving bound directly to `nil` (`±∞`), never a fake finite cap.
def xa_air_ipa_lr_rng_join(a, b, widen_p: bool):
    if ((a is None) or al_eq(a, sym("bot"))):
        return b
    elif ((b is None) or al_eq(b, sym("bot"))):
        return a
    elif (al_eq(a, sym("top")) or al_eq(b, sym("top"))):
        return sym("top")
    else:
        lo1 = head(a)
        hi1 = tail(a)
        lo2 = head(b)
        hi2 = tail(b)
        lo_moved = (None if (lo1 is None) else (True if (lo2 is None) else al_bool((lo2 < lo1))))
        hi_moved = (None if (hi1 is None) else (True if (hi2 is None) else al_bool((hi2 > hi1))))
        if ((not al_truthy(lo_moved)) and (not al_truthy(hi_moved))):
            return a
        else:
            nlo = (None if ((lo1 is None) or (lo2 is None)) else ((
                (-1048576 if (lo2 >= -1048576) else (-2147483648 if (lo2 >= -2147483648) else (-1152921504606846976 if (lo2 >= -1152921504606846976) else None)))
                if al_truthy(widen_p)
                else lo2
            ) if al_truthy(lo_moved) else lo1))
            nhi = (None if ((hi1 is None) or (hi2 is None)) else ((
                (1048576 if (hi2 <= 1048576) else (2147483647 if (hi2 <= 2147483647) else (1152921504606846975 if (hi2 <= 1152921504606846975) else None)))
                if al_truthy(widen_p)
                else hi2
            ) if al_truthy(hi_moved) else hi1))
            if ((nlo is None) and (nhi is None)):
                return sym("top")
            else:
                return cons(nlo, nhi)

# True when half-bounded interval `v` has finite `lo <= hi` (or at least one side unbounded).
def xa_air_ipa_lr_rng_ok_p(lo, hi):
    return (
        al_bool((not ((lo is None) and (hi is None)))) and
        (al_bool((lo is None)) or (al_bool((hi is None)) or al_bool((lo <= hi))))
    )

# Shift a bounded interval `(lo . hi)` by constant `k`; returns nil (`'top`) if either input bound is `nil`
# (unbounded) or either shifted bound leaves `±2^62`, preventing 64-bit wraparound from leaving a false half-bound.
# local
def xa_air_ipa_lr_shift_rng(r, k):
    if ((head(r) is None) or (tail(r) is None)):
        return None
    else:
        lo0 = (head(r) + k)
        hi0 = (tail(r) + k)
        if ((lo0 >= -4611686018427387904) and (hi0 <= 4611686018427387903)):
            return cons(lo0, hi0)
        else:
            return None

# Intersect two half-bounded intervals `(lo0 . hi0)` and `(lo1 . hi1)`.
# local
def xa_air_ipa_lr_inter_rng(v0, v1):
    lo = (head(v1) if (head(v0) is None) else (head(v0) if (head(v1) is None) else (head(v0) if (head(v0) > head(v1)) else head(v1))))
    hi = (tail(v1) if (tail(v0) is None) else (tail(v0) if (tail(v1) is None) else (tail(v0) if (tail(v0) < tail(v1)) else tail(v1))))
    if al_truthy(xa_air_ipa_lr_rng_ok_p(lo, hi)):
        return cons(lo, hi)
    else:
        return v0

# Evaluate an `i64` operand's half-bounded signed interval under `rm` and `addk-m` (`'bot`, `(lo . hi)`, or `'top`).
# local
def xa_air_ipa_lr_i64_rng(op, rm, addk_m):
    tg = xa_air_v_op_tag(op)
    if al_eq(tg, sym("imm-i")):
        k = xa_air_v_op_arg1(op)
        if (numberp(k) and (not f64p(k))):
            return cons(k, k)
        else:
            return sym("top")
    elif al_eq(tg, sym("var")):
        vn = xa_air_v_op_arg1(op)
        v0 = rm.get(vn)
        ak = (None if (addk_m is None) else addk_m.get(vn))
        v1 = (
            None
            if (ak is None)
            else (
                lambda br:
                    (sym("bot") if al_eq(br, sym("bot")) else (xa_air_ipa_lr_shift_rng(br, tail(ak)) if pairp(br) else None))
            )(rm.get(head(ak)))
        )
        if (al_eq(v0, sym("bot")) or al_eq(v1, sym("bot"))):
            return sym("bot")
        elif (pairp(v0) and pairp(v1)):
            return xa_air_ipa_lr_inter_rng(v0, v1)
        elif pairp(v1):
            return v1
        elif pairp(v0):
            return v0
        else:
            return sym("top")
    else:
        return sym("top")

# Evaluate a `val` fixnum operand's half-bounded untagged integer interval (`'bot`, `(lo . hi)`, or `'top`) under `vrm`.
def xa_air_ipa_lr_val_rng(op, vrm):
    if al_eq(xa_air_v_op_tag(op), sym("var")):
        v = vrm.get(xa_air_v_op_arg1(op))
        if al_eq(v, sym("bot")):
            return sym("bot")
        elif pairp(v):
            return v
        else:
            return sym("top")
    else:
        return sym("top")

# Evaluate a `val` vector operand's exact length lattice value under `lm`.
# local
def xa_air_ipa_lr_val_len(op, lm):
    if al_eq(xa_air_v_op_tag(op), sym("var")):
        v = lm.get(xa_air_v_op_arg1(op))
        if (v is None):
            return sym("bot")
        else:
            return v
    else:
        return sym("bot")

# Refine half-bounded interval `rm` along true (`pol=t`) or false (`pol=nil`) branch edge of `(op a b)`.
# Never fabricates a finite bound on an unbounded (`nil`) side except from an explicit comparison bound.
def xa_air_ipa_lr_edge_rm(ci, pol, rm, addk_m):
    if (not pairp(ci)):
        return rm
    else:
        op0 = nth(0, ci)
        op = (op0 if al_truthy(pol) else ("l.ge" if al_equal(op0, "l.lt") else ("l.lt" if al_equal(op0, "l.ge") else ("l.gt" if al_equal(op0, "l.le") else ("l.le" if al_equal(op0, "l.gt") else ("l.ne" if al_equal(op0, "l.eq") else ("l.eq" if al_equal(op0, "l.ne") else "")))))))
        a = nth(1, ci)
        b = nth(2, ci)
        ra = xa_air_ipa_lr_i64_rng(a, rm, addk_m)
        rb = xa_air_ipa_lr_i64_rng(b, rm, addk_m)
        av = (xa_air_v_op_arg1(a) if al_eq(xa_air_v_op_tag(a), sym("var")) else None)
        bv = (xa_air_v_op_arg1(b) if al_eq(xa_air_v_op_tag(b), sym("var")) else None)
        if (al_equal(op, "") or
            al_eq(ra, sym("bot")) or
            al_eq(rb, sym("bot")) or
            ((av is None) and (bv is None))):
            return rm
        elif ((not (av is None)) and pairp(rb)):
            lo0 = (head(ra) if pairp(ra) else None)
            hi0 = (tail(ra) if pairp(ra) else None)
            blo = head(rb)
            bhi = tail(rb)
            nlo = ((blo if ((lo0 is None) or (blo > lo0)) else lo0) if ((al_equal(op, "l.ge") or al_equal(op, "l.eq")) and (not (blo is None))) else ((lambda tlo: (tlo if ((lo0 is None) or (tlo > lo0)) else lo0))((blo + 1)) if (al_equal(op, "l.gt") and (not (blo is None)) and (blo < 4611686018427387903)) else ((lo0 + 1) if (al_equal(op, "l.ne") and
                (not (blo is None)) and
                (not (bhi is None)) and
                al_num_eq(blo, bhi) and
                (not (lo0 is None)) and
                al_num_eq(lo0, blo)) else lo0)))
            nhi = ((bhi if ((hi0 is None) or (bhi < hi0)) else hi0) if ((al_equal(op, "l.le") or al_equal(op, "l.eq")) and (not (bhi is None))) else ((lambda thi: (thi if ((hi0 is None) or (thi < hi0)) else hi0))((bhi - 1)) if (al_equal(op, "l.lt") and (not (bhi is None)) and (bhi > -4611686018427387904)) else ((hi0 - 1) if (al_equal(op, "l.ne") and
                (not (blo is None)) and
                (not (bhi is None)) and
                al_num_eq(blo, bhi) and
                (not (hi0 is None)) and
                al_num_eq(hi0, bhi)) else hi0)))
            if al_truthy(xa_air_ipa_lr_rng_ok_p(nlo, nhi)):
                return map_put(rm, av, cons(nlo, nhi))
            else:
                return rm
        elif ((not (bv is None)) and pairp(ra)):
            return xa_air_ipa_lr_edge_rm([
                ("l.gt" if al_equal(op, "l.lt") else ("l.ge" if al_equal(op, "l.le") else ("l.lt" if al_equal(op, "l.gt") else ("l.le" if al_equal(op, "l.ge") else op)))),
                b,
                a
            ], True, rm, addk_m)
        else:
            return rm

# Align finite endpoints of `l.val.bits(fix)` bounds in `rm` to multiples of 8 and propagate back to `vrm`.
# local
def xa_air_ipa_lr_sync_one(an, rm, vbits_m, vrm):
    v1 = (None if (an is None) else vbits_m.get(an))
    r1 = (None if (v1 is None) else rm.get(an))
    if (not ((not (v1 is None)) and pairp(r1))):
        return cons(rm, vrm)
    else:
        lo = (None if (head(r1) is None) else xa_air_dp_sar_exact((head(r1) + 7), 3))
        hi = (None if (tail(r1) is None) else xa_air_dp_sar_exact(tail(r1), 3))
        if al_truthy(xa_air_ipa_lr_rng_ok_p(lo, hi)):
            return cons(
                map_put(rm, an, cons((None if (lo is None) else (lo * 8)), (None if (hi is None) else (hi * 8)))),
                map_put(vrm, v1, cons(lo, hi))
            )
        else:
            return cons(rm, vrm)

# Sync both operands of comparison `ci` between `rm` and `vrm`, returning `(rm . vrm)`.
# local
def xa_air_ipa_lr_sync_vrm(ci, rm, vbits_m, vrm):
    if (not pairp(ci)):
        return cons(rm, vrm)
    else:
        a = nth(1, ci)
        b = nth(2, ci)
        an = (xa_air_v_op_arg1(a) if al_eq(xa_air_v_op_tag(a), sym("var")) else None)
        bn = (xa_air_v_op_arg1(b) if al_eq(xa_air_v_op_tag(b), sym("var")) else None)
        p1 = xa_air_ipa_lr_sync_one(an, rm, vbits_m, vrm)
        return xa_air_ipa_lr_sync_one(bn, head(p1), vbits_m, tail(p1))

# Load block 0 entry params from frozen `(plen-m prng-m)` into `(lm vrm)`; unseen candidate params stay `'top`/`'bot`.
def xa_air_ipa_lr_load_entry(nm, is_cand, ps, idx: int, plen_m, prng_m, lm, vrm):
    if (ps is None):
        return cons(lm, vrm)
    else:
        p = head(ps)
        pn = xa_air_v_param_name(p)
        pfs = xa_air_v_param_facts(p)
        k = (nm + ":" + str(idx))
        lv = (plen_m.get(k) if al_truthy(is_cand) else None)
        rv = (prng_m.get(k) if al_truthy(is_cand) else None)
        lm1 = (map_put(lm, pn, lv) if (pairp(lv) and al_eq(head(lv), sym("len"))) else (map_put(lm, pn, sym("top")) if (al_truthy(is_cand) and
            ((lv is None) or al_eq(lv, sym("top"))) and
            al_truthy(xa_air_dp_vec_kind_p(pfs))) else (map_put(lm, pn, cons(sym("len"), xa_air_dp_len_is_fact(pfs))) if (not (xa_air_dp_len_is_fact(pfs) is None)) else lm)))
        vrm1 = (map_put(vrm, pn, rv) if pairp(rv) else (map_put(vrm, pn, sym("bot")) if (al_truthy(is_cand) and
            ((rv is None) or al_eq(rv, sym("bot"))) and
            al_truthy(xa_air_v_has_fact_p(pfs, "fix"))) else (map_put(vrm, pn, xa_air_opt_kb_param_rng(pfs)) if ((not al_truthy(is_cand)) and
            al_truthy(xa_air_v_has_fact_p(pfs, "fix")) and
            pairp(xa_air_opt_kb_param_rng(pfs))) else vrm)))
        return xa_air_ipa_lr_load_entry(nm, is_cand, tail(ps), al_wrap((idx + 1)), plen_m, prng_m, lm1, vrm1)

# Load non-entry block params from `(blen-m brng-m)`; handler blocks ALWAYS load conservative `'bot`-len / `'top`-range!
def xa_air_ipa_lr_load_bp(pfx, is_handler, ps, idx: int, blen_m, brng_m, lm, vrm):
    if (al_truthy(is_handler) or (ps is None)):
        return cons(lm, vrm)
    else:
        p = head(ps)
        pn = xa_air_v_param_name(p)
        pty = str(xa_air_v_param_type(p))
        pfs = xa_air_v_param_facts(p)
        k = (pfx + str(idx))
        lv = blen_m.get(k)
        rv = brng_m.get(k)
        lm1 = (map_put(lm, pn, lv) if (pairp(lv) and al_eq(head(lv), sym("len"))) else (map_put(lm, pn, sym("top")) if (((lv is None) or al_eq(lv, sym("top"))) and al_equal(pty, "val")) else lm))
        vrm1 = (map_put(vrm, pn, rv) if pairp(rv) else (map_put(vrm, pn, sym("bot")) if (((rv is None) or al_eq(rv, sym("bot"))) and al_equal(pty, "val")) else vrm))
        return xa_air_ipa_lr_load_bp(pfx, None, tail(ps), al_wrap((idx + 1)), blen_m, brng_m, lm1, vrm1)

# Merge one call (`blk-edge-p = nil`) or intra-function block edge (`blk-edge-p = t`) into `(nplen nprng chg)`.
# `self-id` (`x := x`) is ONLY permitted on intra-function block edges (never across distinct functions!).
def xa_air_ipa_lr_merge_call(tgt, blk_edge_p, args, ps, idx: int, lm, vrm, nplen, nprng, widen_p, chg):
    if (ps is None):
        return [nplen, nprng, chg]
    else:
        p = head(ps)
        pn = xa_air_v_param_name(p)
        pty = str(xa_air_v_param_type(p))
        pfs = xa_air_v_param_facts(p)
        k = (tgt + ":" + str(idx))
        has_a = pairp(args)
        a = (head(args) if al_truthy(has_a) else None)
        self_id = (
            (
                (al_eq(xa_air_v_op_tag(a), sym("var")) and al_equal(xa_air_v_op_arg1(a), pn))
                if al_truthy(has_a)
                else None
            )
            if al_truthy(blk_edge_p)
            else None
        )
        old_l = nplen.get(k)
        new_l = (old_l if al_truthy(self_id) else (xa_air_ipa_lr_len_meet(old_l, (xa_air_ipa_lr_val_len(a, lm) if al_truthy(has_a) else sym("bot"))) if al_equal(pty, "val") else sym("bot")))
        l_chg = al_bool((not al_equal(old_l, new_l)))
        old_r = nprng.get(k)
        new_r = (old_r if al_truthy(self_id) else (xa_air_ipa_lr_rng_join(old_r, (xa_air_ipa_lr_val_rng(a, vrm) if al_truthy(has_a) else sym("top")), widen_p) if (al_equal(pty, "val") and (al_truthy(blk_edge_p) or al_truthy(xa_air_v_has_fact_p(pfs, "fix")))) else sym("top")))
        r_chg = al_bool((not al_equal(old_r, new_r)))
        return xa_air_ipa_lr_merge_call(tgt, blk_edge_p, (tail(args) if al_truthy(has_a) else None), tail(ps), al_wrap((idx + 1)), lm, vrm, (map_put(nplen, k, new_l) if al_truthy(l_chg) else nplen), (map_put(nprng, k, new_r) if al_truthy(r_chg) else nprng), widen_p, (chg if al_truthy(chg) else (l_chg if al_truthy(l_chg) else r_chg)))

# Merge call arguments into candidate `tgt` and, for a W13-C worker symbol, its checked fallback partner so any
# later `xa-air-wproof-l-check` demotion cannot invalidate inferred `(len-is K)` or `(range lo hi)` facts.
def xa_air_ipa_lr_merge_site(tgt, args, cands, lm, vrm, nplen, nprng, widen_p, chg):
    cfn = cands.get(tgt)
    mr1 = (
        [nplen, nprng, chg]
        if (cfn is None)
        else xa_air_ipa_lr_merge_call(tgt, None, args, xa_air_fn_params(cfn), 0, lm, vrm, nplen, nprng, widen_p, chg)
    )
    pt = xa_air_wproof_partner(tgt)
    pfn = (None if (pt is None) else cands.get(pt))
    if (pfn is None):
        return mr1
    else:
        return xa_air_ipa_lr_merge_call(pt, None, args, xa_air_fn_params(pfn), 0, lm, vrm, nth(0, mr1), nth(1, mr1), widen_p, nth(2, mr1))

# Transfer instructions in one AIR-L block for `(len-is K)` + `(range lo hi)` IPA.
# local
def xa_air_ipa_lr_insts(insts, i: int, n: int, valtbl, cands, lpres, rlen_m, rrng_m, lm, rm, vrm, vbits_m, addk_m, cmp_m, nplen, nprng, widen_p, chg):
    if (i >= n):
        return [lm, rm, vrm, vbits_m, addk_m, cmp_m, nplen, nprng, chg]
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        args = xa_air_inst_args(ins)
        dsts = xa_air_inst_dsts(ins)
        one = (pairp(dsts) and al_bool((tail(dsts) is None)))
        d0 = (xa_air_v_dst_name(head(dsts)) if al_truthy(one) else None)
        is_call = (
            (al_equal(op, "call") or al_equal(op, "call.u")) and
            (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")))
        )
        tgt = (str(xa_air_v_op_arg1(head(args))) if al_truthy(is_call) else None)
        cfn = (None if (tgt is None) else cands.get(tgt))
        mr = (
            [nplen, nprng, chg]
            if (tgt is None)
            else xa_air_ipa_lr_merge_site(tgt, tail(args), cands, lm, vrm, nplen, nprng, widen_p, chg)
        )
        lm1 = (lm if (not al_truthy(one)) else ((
            lambda rtn:
                ((
                    lambda nr:
                        (
                            map_put(lm, d0, cons(sym("len"), head(nr)))
                            if (pairp(nr) and
                                (not (head(nr) is None)) and
                                (not (tail(nr) is None)) and
                                al_num_eq(head(nr), tail(nr)) and
                                (head(nr) >= 0) and
                                (head(nr) <= 1048576))
                            else lm
                        )
                )(xa_air_ipa_lr_val_rng(nth(1, args), vrm)) if (al_truthy(xa_air_ipa_lr_make_rt_p(rtn)) and pairp(tail(args))) else ((
                    lambda lv:
                        (
                            map_put(lm, d0, lv)
                            if (al_eq(lv, sym("top")) or (pairp(lv) and al_eq(head(lv), sym("len"))))
                            else lm
                        )
                )(xa_air_ipa_lr_val_len(nth(1, args), lm)) if (al_truthy(xa_air_ipa_lr_set_rt_p(rtn)) and pairp(tail(args))) else lm))
        )(str(xa_air_v_op_arg1(head(args)))) if (al_equal(op, "call.rt") and pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym"))) else ((
            lambda lv:
                (
                    map_put(lm, d0, lv)
                    if (al_eq(lv, sym("top")) or (pairp(lv) and al_eq(head(lv), sym("len"))))
                    else lm
                )
        )(xa_air_ipa_lr_val_len(head(args), lm)) if (al_equal(op, "h.refine") and pairp(args)) else ((
            lambda lv:
                (
                    map_put(lm, d0, lv)
                    if (al_eq(lv, sym("top")) or (pairp(lv) and al_eq(head(lv), sym("len"))))
                    else lm
                )
        )(xa_air_ipa_lr_val_len(nth(1, args), lm)) if ((not (tgt is None)) and (tgt in lpres) and pairp(tail(args))) else ((
            lambda rl:
                (map_put(lm, d0, sym("top")) if ((rl is None) or al_eq(rl, sym("top"))) else (map_put(lm, d0, rl) if (pairp(rl) and al_eq(head(rl), sym("len"))) else lm))
        )(rlen_m.get(tgt)) if (not (cfn is None)) else lm)))))
        vrm1 = (vrm if (not al_truthy(one)) else ((
            lambda k:
                (
                    map_put(vrm, d0, cons(k, k))
                    if (numberp(k) and (not f64p(k)) and (k >= -1152921504606846976) and (k <= 1152921504606846975))
                    else vrm
                )
        )(xa_air_v_op_arg1(head(args))) if (al_equal(op, "h.const") and pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-i"))) else ((
            lambda ir:
                (map_put(vrm, d0, sym("bot")) if al_eq(ir, sym("bot")) else ((
                    lambda lo:
                        (
                            lambda hi:
                                (
                                    lambda lo1:
                                        (
                                            lambda hi1:
                                                (map_put(vrm, d0, cons(lo1, hi1)) if al_truthy(xa_air_ipa_lr_rng_ok_p(lo1, hi1)) else vrm)
                                        )((
                                                hi
                                                if ((not (hi is None)) and (hi >= -1152921504606846976) and (hi <= 1152921504606846975))
                                                else None
                                            ))
                                )((
                                        lo
                                        if ((not (lo is None)) and (lo >= -1152921504606846976) and (lo <= 1152921504606846975))
                                        else None
                                    ))
                        )((None if (tail(ir) is None) else xa_air_dp_sar_exact(tail(ir), 3)))
                )((None if (head(ir) is None) else xa_air_dp_sar_exact(head(ir), 3))) if pairp(ir) else vrm))
        )(xa_air_ipa_lr_i64_rng(head(args), rm, addk_m)) if (al_equal(op, "l.fix.word") and pairp(args)) else ((
            lambda vr:
                (map_put(vrm, d0, vr) if (al_eq(vr, sym("bot")) or pairp(vr)) else vrm)
        )(xa_air_ipa_lr_val_rng(head(args), vrm)) if (al_equal(op, "h.refine") and pairp(args)) else ((
            lambda vr:
                (map_put(vrm, d0, vr) if (al_eq(vr, sym("bot")) or pairp(vr)) else vrm)
        )(xa_air_ipa_lr_rng_join(xa_air_ipa_lr_val_rng(nth(1, args), vrm), xa_air_ipa_lr_val_rng(nth(2, args), vrm), None)) if (al_equal(op, "l.select") and pairp(args) and pairp(tail(args)) and pairp(tail(tail(args)))) else ((
            lambda rr:
                (map_put(vrm, d0, sym("bot")) if ((rr is None) or al_eq(rr, sym("bot"))) else (map_put(vrm, d0, rr) if pairp(rr) else vrm))
        )(rrng_m.get(tgt)) if (not (cfn is None)) else vrm))))))
        vbits1 = (
            map_put(vbits_m, d0, xa_air_v_op_arg1(head(args)))
            if (al_truthy(one) and
                al_equal(op, "l.val.bits") and
                pairp(args) and
                al_eq(xa_air_v_op_tag(head(args)), sym("var")) and
                al_truthy(xa_air_v_has_fact_p(xa_air_v_val_facts(xa_air_v_op_arg1(head(args)), valtbl), "fix")))
            else vbits_m
        )
        addk1 = (
            (
                lambda a0, a1:
                    ((
                        lambda k:
                            map_put(addk_m, d0, cons(xa_air_v_op_arg1(a0), (k if al_equal(op, "l.add") else (0 - k))))
                    )(xa_air_v_op_arg1(a1)) if (al_eq(xa_air_v_op_tag(a0), sym("var")) and
                        al_eq(xa_air_v_op_tag(a1), sym("imm-i")) and
                        numberp(xa_air_v_op_arg1(a1)) and
                        (not f64p(xa_air_v_op_arg1(a1)))) else (map_put(addk_m, d0, cons(xa_air_v_op_arg1(a1), xa_air_v_op_arg1(a0))) if (al_equal(op, "l.add") and
                        al_eq(xa_air_v_op_tag(a1), sym("var")) and
                        al_eq(xa_air_v_op_tag(a0), sym("imm-i")) and
                        numberp(xa_air_v_op_arg1(a0)) and
                        (not f64p(xa_air_v_op_arg1(a0)))) else addk_m))
            )(nth(0, args), nth(1, args))
            if (al_truthy(one) and
                (al_equal(op, "l.add") or al_equal(op, "l.sub")) and
                pairp(args) and
                pairp(tail(args)))
            else addk_m
        )
        rm1 = (rm if (not al_truthy(one)) else ((
            lambda vr:
                (map_put(rm, d0, sym("bot")) if al_eq(vr, sym("bot")) else ((
                    lambda lo, hi:
                        (map_put(rm, d0, cons(lo, hi)) if al_truthy(xa_air_ipa_lr_rng_ok_p(lo, hi)) else rm)
                )((None if (head(vr) is None) else (head(vr) * 8)), (None if (tail(vr) is None) else (tail(vr) * 8))) if pairp(vr) else rm))
        )(xa_air_ipa_lr_val_rng(head(args), vrm1)) if (al_equal(op, "l.val.bits") and pairp(args)) else xa_air_ipa_lr_i64_op(d0, op, args, valtbl, lm1, rm, addk_m)))
        cmp1 = (
            map_put(cmp_m, d0, [op, nth(0, args), nth(1, args)])
            if (al_truthy(one) and
                pairp(args) and
                pairp(tail(args)) and
                (al_equal(op, "l.lt") or
                    al_equal(op, "l.le") or
                    al_equal(op, "l.gt") or
                    al_equal(op, "l.ge") or
                    al_equal(op, "l.eq") or
                    al_equal(op, "l.ne")))
            else cmp_m
        )
        return xa_air_ipa_lr_insts(insts, al_wrap((i + 1)), n, valtbl, cands, lpres, rlen_m, rrng_m, lm1, rm1, vrm1, vbits1, addk1, cmp1, nth(0, mr), nth(1, mr), widen_p, nth(2, mr))

# Interval transfer for one `i64`-producing AIR-L instruction (load len, bitops, shifts, add/sub, sext/zext, select).
# local
def xa_air_ipa_lr_i64_op(d0, op, args, valtbl, lm1, rm, addk_m):
    if (al_equal(op, "l.load") and
        al_num_eq(xa_list_len(args), 3) and
        al_eq(xa_air_v_op_tag(nth(0, args)), sym("imm-type")) and
        al_equal(str(xa_air_v_op_arg1(nth(0, args))), "i64") and
        al_eq(xa_air_v_op_tag(nth(2, args)), sym("imm-i"))):
        off = xa_air_v_op_arg1(nth(2, args))
        if al_num_eq(off, 3):
            lv = xa_air_ipa_lr_val_len(nth(1, args), lm1)
            if al_eq(lv, sym("top")):
                return map_put(rm, d0, sym("bot"))
            elif (pairp(lv) and al_eq(head(lv), sym("len"))):
                return map_put(rm, d0, cons(tail(lv), tail(lv)))
            elif al_truthy(xa_air_opt_licm_vec_len_args_p(args, valtbl)):
                return map_put(rm, d0, cons(0, 1152921504606846975))
            else:
                return rm
        elif (al_num_eq(off, 6) and al_truthy(xa_air_opt_licm_vec_len_args_p(args, valtbl))):
            return map_put(rm, d0, cons(0, 1152921504606846975))
        else:
            return rm
    elif (al_equal(op, "l.ctz") or al_equal(op, "l.clz") or al_equal(op, "l.popcnt")):
        return map_put(rm, d0, cons(0, 64))
    elif (al_equal(op, "l.sext") or al_equal(op, "l.zext")):
        s = (
            nth(1, args)
            if (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")))
            else head(args)
        )
        sty = ("" if (s is None) else str(xa_air_v_op_type(s, valtbl)))
        sp = al_equal(op, "l.sext")
        if ((not al_truthy(sp)) and al_equal(sty, "b1")):
            return map_put(rm, d0, cons(0, 1))
        elif al_equal(sty, "i8"):
            return map_put(rm, d0, (cons(-128, 127) if al_truthy(sp) else cons(0, 255)))
        elif al_equal(sty, "i16"):
            return map_put(rm, d0, (cons(-32768, 32767) if al_truthy(sp) else cons(0, 65535)))
        elif al_equal(sty, "i32"):
            return map_put(rm, d0, (cons(-2147483648, 2147483647) if al_truthy(sp) else cons(0, 4294967295)))
        else:
            return rm
    elif (al_equal(op, "l.and") and pairp(args) and pairp(tail(args))):
        a0 = nth(0, args)
        a1 = nth(1, args)
        r0 = xa_air_ipa_lr_i64_rng(a0, rm, addk_m)
        r1 = xa_air_ipa_lr_i64_rng(a1, rm, addk_m)
        k = (xa_air_v_op_arg1(a1) if (al_eq(xa_air_v_op_tag(a1), sym("imm-i")) and
            al_truthy(xa_air_opt_kb_word_p(xa_air_v_op_arg1(a1))) and
            (xa_air_v_op_arg1(a1) >= 0)) else (xa_air_v_op_arg1(a0) if (al_eq(xa_air_v_op_tag(a0), sym("imm-i")) and
            al_truthy(xa_air_opt_kb_word_p(xa_air_v_op_arg1(a0))) and
            (xa_air_v_op_arg1(a0) >= 0)) else None))
        nn0 = (pairp(r0) and (al_bool((not (head(r0) is None))) and al_bool((head(r0) >= 0))))
        nn1 = (pairp(r1) and (al_bool((not (head(r1) is None))) and al_bool((head(r1) >= 0))))
        nhi = ((tail(r0) if (tail(r0) < k) else k) if ((not (k is None)) and al_truthy(nn0) and (not (tail(r0) is None))) else ((tail(r1) if (tail(r1) < k) else k) if ((not (k is None)) and al_truthy(nn1) and (not (tail(r1) is None))) else (k if (not (k is None)) else (tail(r0) if (al_truthy(nn0) and (not (tail(r0) is None))) else (tail(r1) if (al_truthy(nn1) and (not (tail(r1) is None))) else None)))))
        if ((not (nhi is None)) or al_truthy(nn0) or al_truthy(nn1)):
            return map_put(rm, d0, cons(0, nhi))
        else:
            return rm
    elif (al_equal(op, "l.sar") and
        pairp(args) and
        pairp(tail(args)) and
        al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i")) and
        al_truthy(xa_air_opt_kb_word_p(xa_air_v_op_arg1(nth(1, args))))):
        ra = xa_air_ipa_lr_i64_rng(nth(0, args), rm, addk_m)
        k = xa_air_opt_kb_shcount(xa_air_v_op_arg1(nth(1, args)))
        if al_eq(ra, sym("bot")):
            return map_put(rm, d0, sym("bot"))
        elif pairp(ra):
            lo0 = (None if (head(ra) is None) else xa_air_dp_sar_exact(head(ra), k))
            hi0 = (None if (tail(ra) is None) else xa_air_dp_sar_exact(tail(ra), k))
            if al_truthy(xa_air_ipa_lr_rng_ok_p(lo0, hi0)):
                return map_put(rm, d0, cons(lo0, hi0))
            else:
                return rm
        else:
            return rm
    elif (al_equal(op, "l.shl") and
        pairp(args) and
        pairp(tail(args)) and
        al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i")) and
        al_num_eq(xa_air_v_op_arg1(nth(1, args)), 3)):
        ra = xa_air_ipa_lr_i64_rng(nth(0, args), rm, addk_m)
        if al_eq(ra, sym("bot")):
            return map_put(rm, d0, sym("bot"))
        elif (pairp(ra) and (not (head(ra) is None)) and (not (tail(ra) is None))):
            lo0 = (head(ra) * 8)
            hi0 = (tail(ra) * 8)
            if ((lo0 >= -9223372036854775808) and (hi0 <= 9223372036854775807)):
                return map_put(rm, d0, cons(lo0, hi0))
            else:
                return rm
        else:
            return rm
    elif ((al_equal(op, "l.add") or al_equal(op, "l.sub")) and pairp(args) and pairp(tail(args))):
        ra = xa_air_ipa_lr_i64_rng(nth(0, args), rm, addk_m)
        rb = xa_air_ipa_lr_i64_rng(nth(1, args), rm, addk_m)
        if (al_eq(ra, sym("bot")) or al_eq(rb, sym("bot"))):
            return map_put(rm, d0, sym("bot"))
        elif (pairp(ra) and
            pairp(rb) and
            (not (head(ra) is None)) and
            (not (tail(ra) is None)) and
            (not (head(rb) is None)) and
            (not (tail(rb) is None))):
            sub_p = al_equal(op, "l.sub")
            lo0 = ((head(ra) - tail(rb)) if al_truthy(sub_p) else (head(ra) + head(rb)))
            hi0 = ((tail(ra) - head(rb)) if al_truthy(sub_p) else (tail(ra) + tail(rb)))
            if ((lo0 >= -9223372036854775808) and (hi0 <= 9223372036854775807)):
                return map_put(rm, d0, cons(lo0, hi0))
            else:
                return rm
        else:
            return rm
    elif (al_equal(op, "l.select") and pairp(args) and pairp(tail(args)) and pairp(tail(tail(args)))):
        r = xa_air_ipa_lr_rng_join(xa_air_ipa_lr_i64_rng(nth(1, args), rm, addk_m), xa_air_ipa_lr_i64_rng(nth(2, args), rm, addk_m), None)
        if (al_eq(r, sym("bot")) or pairp(r)):
            return map_put(rm, d0, r)
        else:
            return rm
    else:
        return rm

# Merge outgoing edge args into block-entry maps `(nplen nprng blen brng)` and per-block predecessor state `pred-st`.
# Back-edges to block 0 (entry-block loop headers!) merge into `nplen`/`nprng` so entry params soundly include loop values.
# local
def xa_air_ipa_lr_push_edge(nm, tref, blkidx, blks, lm, rm, vrm, vbits_m, addk_m, nplen, nprng, blen, brng, pred_st, widen_p, chg):
    tbn = str(xa_air_v_op_arg1(tref))
    tbi = blkidx.get(tbn)
    targs = nth(2, tref)
    if (tbi is None):
        return [nplen, nprng, blen, brng, pred_st, chg]
    elif al_num_eq(tbi, 0):
        bps = xa_air_blk_params(blks[0])
        mr = xa_air_ipa_lr_merge_call(nm, True, targs, bps, 0, lm, vrm, nplen, nprng, widen_p, chg)
        return [nth(0, mr), nth(1, mr), blen, brng, map_put(pred_st, 0, sym("multi")), nth(2, mr)]
    else:
        tblk = al_vec_ref(blks, tbi)
        bps = xa_air_blk_params(tblk)
        mr = (
            [blen, brng, chg]
            if al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(tblk), "handler"))
            else xa_air_ipa_lr_merge_call((nm + ":" + tbn), True, targs, bps, 0, lm, vrm, blen, brng, widen_p, chg)
        )
        ps1 = (
            lambda old:
                (
                    map_put(pred_st, tbi, [lm, rm, vrm, vbits_m, addk_m])
                    if (old is None)
                    else map_put(pred_st, tbi, sym("multi"))
                )
        )(pred_st.get(tbi))
        return [nplen, nprng, nth(0, mr), nth(1, mr), ps1, nth(2, mr)]

# Push all switch target edges in `ops` into `(nplen nprng blen brng pred-st chg)`.
# local
def xa_air_ipa_lr_push_sw(nm, ops, blkidx, blks, lm, rm, vrm, vbits_m, addk_m, nplen, nprng, blen, brng, pred_st, widen_p, chg):
    if (ops is None):
        return [nplen, nprng, blen, brng, pred_st, chg]
    else:
        op = head(ops)
        tg = xa_air_v_op_tag(op)
        if al_eq(tg, sym("blk-ref")):
            e = xa_air_ipa_lr_push_edge(nm, op, blkidx, blks, lm, rm, vrm, vbits_m, addk_m, nplen, nprng, blen, brng, pred_st, widen_p, chg)
            return xa_air_ipa_lr_push_sw(nm, tail(ops), blkidx, blks, lm, rm, vrm, vbits_m, addk_m, nth(0, e), nth(1, e), nth(2, e), nth(3, e), nth(4, e), widen_p, nth(5, e))
        elif al_eq(tg, sym("sw-arm")):
            return xa_air_ipa_lr_push_sw(nm, cons(nth(2, op), tail(ops)), blkidx, blks, lm, rm, vrm, vbits_m, addk_m, nplen, nprng, blen, brng, pred_st, widen_p, chg)
        else:
            return xa_air_ipa_lr_push_sw(nm, tail(ops), blkidx, blks, lm, rm, vrm, vbits_m, addk_m, nplen, nprng, blen, brng, pred_st, widen_p, chg)

# Mark any target block `tbi` with `rpo-pos(b) >= rpo-pos(tbi)` as a back-edge target in `be-m`.
# local
def xa_air_ipa_lr_be_ops(ops, b_pos: int, blkidx, rpo_pos, be_m):
    if (ops is None):
        return be_m
    else:
        op = head(ops)
        tg = xa_air_v_op_tag(op)
        if al_eq(tg, sym("blk-ref")):
            tbi = blkidx.get(str(xa_air_v_op_arg1(op)))
            tpos = (None if (tbi is None) else rpo_pos.get(tbi))
            return xa_air_ipa_lr_be_ops(tail(ops), b_pos, blkidx, rpo_pos, (map_put(be_m, tbi, True) if ((not (tpos is None)) and (b_pos >= tpos)) else be_m))
        elif al_eq(tg, sym("sw-arm")):
            return xa_air_ipa_lr_be_ops(cons(nth(2, op), tail(ops)), b_pos, blkidx, rpo_pos, be_m)
        else:
            return xa_air_ipa_lr_be_ops(tail(ops), b_pos, blkidx, rpo_pos, be_m)

# Collect exact set of back-edge target block IDs in `blks` from RPO numbering (never trusting `loop-header` attrs).
# local
def xa_air_ipa_lr_be_scan(rpo, blks, blkidx, rpo_pos, be_m):
    if (rpo is None):
        return be_m
    else:
        b = head(rpo)
        tm = xa_air_blk_term(al_vec_ref(blks, b))
        bpos = rpo_pos.get(b)
        return xa_air_ipa_lr_be_scan(tail(rpo), blks, blkidx, rpo_pos, (
            be_m
            if ((tm is None) or (bpos is None))
            else xa_air_ipa_lr_be_ops(xa_air_term_args(tm), bpos, blkidx, rpo_pos, be_m)
        ))

# Transfer one AIR-L function in RPO during one IPA round (inheriting strict-dominator exit state at joins).
# `pi = (rpo idom be-m inst-tgts)`; back-edge targets load frozen `blen`/`brng`, and handler/`inst-tgts` blocks stay top/bot.
# local
def xa_air_ipa_lr_fn_rpo(fn, rpo, pi, cands, lpres, plen, rlen, blen, prng, brng, rrng, pred_st, exit_st, nplen, nrlen, nblen, nprng, nbrng, nrrng, widen_p, chg):
    if (rpo is None):
        return [nplen, nrlen, nblen, nprng, nbrng, nrrng, chg]
    else:
        b = head(rpo)
        nm = str(xa_air_fn_name(fn))
        blks = xa_air_fn_blocks(fn)
        blk = al_vec_ref(blks, b)
        blkidx = xa_air_fn_blkidx(fn)
        idom = nth(1, pi)
        be_m = nth(2, pi)
        inst_tgts = nth(3, pi)
        bn = str(xa_air_blk_name(blk))
        pst0 = pred_st.get(b)
        is_be = al_bool((b in be_m))
        is_hnd = al_or(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"), lambda: al_bool((bn in inst_tgts)))
        pst = (None if al_truthy(is_hnd) else (pst0 if ((not al_truthy(is_be)) and pairp(pst0)) else ((lambda d: (None if (d is None) else exit_st.get(d)))(idom.get(b)) if (b > 0) else None)))
        lm0 = (nth(0, pst) if pairp(pst) else {})
        rm0 = (nth(1, pst) if pairp(pst) else {})
        vrm0 = (nth(2, pst) if pairp(pst) else {})
        vb0 = (nth(3, pst) if pairp(pst) else {})
        ak0 = (nth(4, pst) if pairp(pst) else {})
        bpr = (xa_air_ipa_lr_load_entry(nm, (al_bool((nm in cands)) and al_bool((not al_truthy(is_hnd)))), xa_air_blk_params(blk), 0, plen, prng, lm0, vrm0) if al_num_eq(b, 0) else (xa_air_ipa_lr_load_bp((nm + ":" + (bn + ":")), is_hnd, xa_air_blk_params(blk), 0, blen, brng, lm0, vrm0) if al_truthy(is_be) else xa_air_ipa_lr_load_bp((nm + ":" + (bn + ":")), is_hnd, xa_air_blk_params(blk), 0, nblen, nbrng, lm0, vrm0)))
        insts = xa_air_blk_insts(blk)
        ir = xa_air_ipa_lr_insts(insts, 0, al_len(insts), xa_air_fn_valtbl(fn), cands, lpres, rlen, rrng, head(bpr), rm0, tail(bpr), vb0, ak0, {}, nplen, nprng, widen_p, chg)
        lm1 = nth(0, ir)
        rm1 = nth(1, ir)
        vrm1 = nth(2, ir)
        vb1 = nth(3, ir)
        ak1 = nth(4, ir)
        cm1 = nth(5, ir)
        np1 = nth(6, ir)
        npr1 = nth(7, ir)
        ch1 = nth(8, ir)
        ex1 = map_put(exit_st, b, [lm1, rm1, vrm1, vb1, ak1])
        tm = xa_air_blk_term(blk)
        top = ("" if (tm is None) else str(xa_air_term_op(tm)))
        targs = (None if (tm is None) else xa_air_term_args(tm))
        if (al_equal(top, "br") and pairp(targs) and pairp(tail(targs)) and pairp(tail(tail(targs)))):
            cop = nth(0, targs)
            ci = (cm1.get(xa_air_v_op_arg1(cop)) if al_eq(xa_air_v_op_tag(cop), sym("var")) else None)
            pt = xa_air_ipa_lr_sync_vrm(ci, xa_air_ipa_lr_edge_rm(ci, True, rm1, ak1), vb1, vrm1)
            pf = xa_air_ipa_lr_sync_vrm(ci, xa_air_ipa_lr_edge_rm(ci, None, rm1, ak1), vb1, vrm1)
            e1 = xa_air_ipa_lr_push_edge(nm, nth(1, targs), blkidx, blks, lm1, head(pt), tail(pt), vb1, ak1, np1, npr1, nblen, nbrng, pred_st, widen_p, ch1)
            e2 = xa_air_ipa_lr_push_edge(nm, nth(2, targs), blkidx, blks, lm1, head(pf), tail(pf), vb1, ak1, nth(0, e1), nth(1, e1), nth(2, e1), nth(3, e1), nth(4, e1), widen_p, nth(5, e1))
            return xa_air_ipa_lr_fn_rpo(fn, tail(rpo), pi, cands, lpres, plen, rlen, blen, prng, brng, rrng, nth(4, e2), ex1, nth(0, e2), nrlen, nth(2, e2), nth(1, e2), nth(3, e2), nrrng, widen_p, nth(5, e2))
        elif (al_equal(top, "jump") and pairp(targs)):
            e1 = xa_air_ipa_lr_push_edge(nm, head(targs), blkidx, blks, lm1, rm1, vrm1, vb1, ak1, np1, npr1, nblen, nbrng, pred_st, widen_p, ch1)
            return xa_air_ipa_lr_fn_rpo(fn, tail(rpo), pi, cands, lpres, plen, rlen, blen, prng, brng, rrng, nth(4, e1), ex1, nth(0, e1), nrlen, nth(2, e1), nth(1, e1), nth(3, e1), nrrng, widen_p, nth(5, e1))
        elif al_equal(top, "switch"):
            e1 = xa_air_ipa_lr_push_sw(nm, targs, blkidx, blks, lm1, rm1, vrm1, vb1, ak1, np1, npr1, nblen, nbrng, pred_st, widen_p, ch1)
            return xa_air_ipa_lr_fn_rpo(fn, tail(rpo), pi, cands, lpres, plen, rlen, blen, prng, brng, rrng, nth(4, e1), ex1, nth(0, e1), nrlen, nth(2, e1), nth(1, e1), nth(3, e1), nrrng, widen_p, nth(5, e1))
        elif ((al_equal(top, "tailcall") or al_equal(top, "tailcall.u")) and
            pairp(targs) and
            al_eq(xa_air_v_op_tag(head(targs)), sym("imm-sym"))):
            tgt = str(xa_air_v_op_arg1(head(targs)))
            cfn = cands.get(tgt)
            mr = xa_air_ipa_lr_merge_site(tgt, tail(targs), cands, lm1, vrm1, np1, npr1, widen_p, ch1)
            old_rl = nrlen.get(nm)
            new_rl = (
                xa_air_ipa_lr_len_meet(old_rl, (sym("bot") if (cfn is None) else rlen.get(tgt)))
                if (nm in cands)
                else sym("bot")
            )
            rl_chg = (al_bool((nm in cands)) and al_bool((not al_equal(old_rl, new_rl))))
            old_rr = nrrng.get(nm)
            trr = (sym("top") if (cfn is None) else (lambda v: (sym("bot") if (v is None) else v))(rrng.get(tgt)))
            new_rr = (xa_air_ipa_lr_rng_join(old_rr, trr, widen_p) if (nm in cands) else sym("top"))
            rr_chg = (al_bool((nm in cands)) and al_bool((not al_equal(old_rr, new_rr))))
            return xa_air_ipa_lr_fn_rpo(fn, tail(rpo), pi, cands, lpres, plen, rlen, blen, prng, brng, rrng, pred_st, ex1, nth(0, mr), (map_put(nrlen, nm, new_rl) if al_truthy(rl_chg) else nrlen), nblen, nth(1, mr), nbrng, (map_put(nrrng, nm, new_rr) if al_truthy(rr_chg) else nrrng), widen_p, al_or(nth(2, mr), lambda: (rl_chg if al_truthy(rl_chg) else rr_chg)))
        elif al_equal(top, "ret"):
            old_rl = nrlen.get(nm)
            ret_l = (
                xa_air_ipa_lr_val_len(head(targs), lm1)
                if (pairp(targs) and (tail(targs) is None))
                else sym("bot")
            )
            new_rl = (xa_air_ipa_lr_len_meet(old_rl, ret_l) if (nm in cands) else sym("bot"))
            rl_chg = (al_bool((nm in cands)) and al_bool((not al_equal(old_rl, new_rl))))
            old_rr = nrrng.get(nm)
            ret_r = (
                xa_air_ipa_lr_val_rng(head(targs), vrm1)
                if (pairp(targs) and (tail(targs) is None))
                else sym("top")
            )
            new_rr = (xa_air_ipa_lr_rng_join(old_rr, ret_r, widen_p) if (nm in cands) else sym("top"))
            rr_chg = (al_bool((nm in cands)) and al_bool((not al_equal(old_rr, new_rr))))
            return xa_air_ipa_lr_fn_rpo(fn, tail(rpo), pi, cands, lpres, plen, rlen, blen, prng, brng, rrng, pred_st, ex1, np1, (map_put(nrlen, nm, new_rl) if al_truthy(rl_chg) else nrlen), nblen, npr1, nbrng, (map_put(nrrng, nm, new_rr) if al_truthy(rr_chg) else nrrng), widen_p, (ch1 if al_truthy(ch1) else (rl_chg if al_truthy(rl_chg) else rr_chg)))
        else:
            old_rl = nrlen.get(nm)
            bad_r = (
                al_bool((nm in cands)) and
                al_bool((not (al_equal(top, "trap") or al_equal(top, "unreachable") or al_equal(top, ""))))
            )
            rl_chg = (al_bool((not al_eq(old_rl, sym("bot")))) if al_truthy(bad_r) else None)
            old_rr = nrrng.get(nm)
            rr_chg = (al_bool((not al_eq(old_rr, sym("top")))) if al_truthy(bad_r) else None)
            return xa_air_ipa_lr_fn_rpo(fn, tail(rpo), pi, cands, lpres, plen, rlen, blen, prng, brng, rrng, pred_st, ex1, np1, (map_put(nrlen, nm, sym("bot")) if al_truthy(rl_chg) else nrlen), nblen, npr1, nbrng, (map_put(nrrng, nm, sym("top")) if al_truthy(rr_chg) else nrrng), widen_p, (ch1 if al_truthy(ch1) else (rl_chg if al_truthy(rl_chg) else rr_chg)))

# Build map `fn-name -> (list rpo idom be-m inst-tgts)` once before the AIR-L IPA fixpoint loop.
# Functions with non-handler `h.case` targets include all body-referenced blocks in `rpo` with empty conservative `idom`.
# Compute `(fn-name . (list rpo idom be-m inst-tgts))` for one function (pure, order-independent).
# local
def xa_air_ipa_lr_pri_one(fn):
    blks = xa_air_fn_blocks(fn)
    nb = al_len(blks)
    blkidx = xa_air_fn_blkidx(fn)
    if al_num_eq(nb, 0):
        return None
    else:
        it = xa_air_dbp_inst_tgts_blks(blks, 0, nb, {})
        has_it = al_bool((al_len(it) > 0))
        nm = str(xa_air_fn_name(fn))
        if al_num_eq(nb, 1):
            rpo = [0]
            rpos = map_put({}, 0, 0)
            return cons(nm, [rpo, map_put({}, 0, 0), xa_air_ipa_lr_be_scan(rpo, blks, blkidx, rpos, {}), it])
        elif (al_truthy(has_it) and (not al_truthy(xa_air_opt_has_handler_p(blks, 0, nb)))):
            rpo = head(xa_air_opt_blks_rpo_opt(blks, blkidx, True))
            rpos = xa_air_opt_build_rpo_num(rpo, 0, {})
            return cons(nm, [rpo, {}, xa_air_ipa_lr_be_scan(rpo, blks, blkidx, rpos, {}), it])
        else:
            pri = xa_air_opt_blks_pri(blks, blkidx)
            rpo = nth(1, pri)
            rpos = xa_air_opt_build_rpo_num(rpo, 0, {})
            return cons(nm, [rpo, nth(2, pri), xa_air_ipa_lr_be_scan(rpo, blks, blkidx, rpos, {}), it])

# local
def xa_air_ipa_lr_pris_put(v: list[Any], i: int, n: int, acc):
    if (i >= n):
        return acc
    else:
        p = al_vec_ref(v, i)
        return xa_air_ipa_lr_pris_put(v, al_wrap((i + 1)), n, (acc if (p is None) else map_put(acc, head(p), tail(p))))

def xa_air_ipa_lr_pris(fns, acc):
    if (al_num_eq(al_len(acc), 0) and (xa_list_len(fns) >= 8)):
        rv = pmap_vec(xa_air_ipa_lr_pri_one, xa_air_list_to_vec(fns))
        return xa_air_ipa_lr_pris_put(rv, 0, al_len(rv), {})
    elif (fns is None):
        return acc
    else:
        p = xa_air_ipa_lr_pri_one(head(fns))
        return xa_air_ipa_lr_pris(tail(fns), (acc if (p is None) else map_put(acc, head(p), tail(p))))

# True when no function name in `fns` contains `:` (guarantees first-`:` prefix slicing in `xa-air-ipa-lr-slice-by-fn` is injective).
# local
def xa_air_ipa_lr_no_colon_fns_p(fns) -> bool:
    if (fns is None):
        return True
    elif (string_find(str(xa_air_fn_name(head(fns))), ":", 0) >= 0):
        return None
    else:
        return xa_air_ipa_lr_no_colon_fns_p(tail(fns))

# Group `nm:bn:idx -> v` entries of `bm` by function-name prefix `nm` (before first `:`) in O(|bm|) once per round,
# so each parallel `xa-air-ipa-lr-round-one` worker receives its exact seeded `nblen`/`nbrng` slice (100% sequential parity).
# local
def xa_air_ipa_lr_slice_by_fn(bm):
    if al_num_eq(al_len(bm), 0):
        return {}
    else:
        return al_map_fold((lambda acc, k, v: (
            lambda s:
                (
                    lambda p:
                        (
                            acc
                            if (p < 0)
                            else (
                                lambda fnm:
                                    (lambda old: map_put(acc, fnm, map_put(({} if (old is None) else old), k, v)))(acc.get(fnm))
                            )(al_sub(s, 0, p))
                        )
                )(string_find(s, ":", 0))
        )((k if stringp(k) else str(k)))), {}, bm)

# Merge one worker's delta length/range maps into `(nplen nrlen nblen nprng nbrng nrrng chg)` deterministically.
# local
def xa_air_ipa_lr_merge_len_m(dm, acc, chg):
    return al_map_fold((lambda st, k, v: (
        lambda m:
            (
                lambda old:
                    (
                        lambda nv:
                            (st if al_equal(old, nv) else cons(map_put(m, k, nv), True))
                    )(xa_air_ipa_lr_len_meet(old, v))
            )(m.get(k))
    )(head(st))), cons(acc, chg), dm)

# local
def xa_air_ipa_lr_merge_rng_m(dm, acc, widen_p, chg):
    return al_map_fold((lambda st, k, v: (
        lambda m:
            (
                lambda old:
                    (
                        lambda nv:
                            (st if al_equal(old, nv) else cons(map_put(m, k, nv), True))
                    )(xa_air_ipa_lr_rng_join(old, v, widen_p))
            )(m.get(k))
    )(head(st))), cons(acc, chg), dm)

# local
def xa_air_ipa_lr_round_one(t0):
    fn = nth(0, t0)
    sh = nth(1, t0)
    nm = str(xa_air_fn_name(fn))
    pi = (nth(0, sh)).get(nm)
    if (pi is None):
        return None
    else:
        bl0 = (lambda m: ({} if (m is None) else m))((nth(10, sh)).get(nm))
        br0 = (lambda m: ({} if (m is None) else m))((nth(11, sh)).get(nm))
        return xa_air_ipa_lr_fn_rpo(fn, nth(0, pi), pi, nth(1, sh), nth(2, sh), nth(3, sh), nth(4, sh), nth(5, sh), nth(6, sh), nth(7, sh), nth(8, sh), {}, {}, {}, {}, bl0, {}, br0, {}, nth(9, sh), None)

# local
def xa_air_ipa_lr_round_mk(fns, sh, acc):
    if (fns is None):
        return xa_air_list_to_vec(reverse(acc))
    else:
        return xa_air_ipa_lr_round_mk(tail(fns), sh, cons([head(fns), sh], acc))

# local
def xa_air_ipa_lr_round_merge(rv: list[Any], i: int, n: int, nplen, nrlen, nblen, nprng, nbrng, nrrng, widen_p, chg):
    if (i >= n):
        return [nplen, nrlen, nblen, nprng, nbrng, nrrng, chg]
    else:
        r = al_vec_ref(rv, i)
        if (r is None):
            return xa_air_ipa_lr_round_merge(rv, al_wrap((i + 1)), n, nplen, nrlen, nblen, nprng, nbrng, nrrng, widen_p, chg)
        else:
            p1 = xa_air_ipa_lr_merge_len_m(nth(0, r), nplen, chg)
            p2 = xa_air_ipa_lr_merge_len_m(nth(1, r), nrlen, tail(p1))
            p3 = xa_air_ipa_lr_merge_len_m(nth(2, r), nblen, tail(p2))
            p4 = xa_air_ipa_lr_merge_rng_m(nth(3, r), nprng, widen_p, tail(p3))
            p5 = xa_air_ipa_lr_merge_rng_m(nth(4, r), nbrng, widen_p, tail(p4))
            p6 = xa_air_ipa_lr_merge_rng_m(nth(5, r), nrrng, widen_p, tail(p5))
            return xa_air_ipa_lr_round_merge(rv, al_wrap((i + 1)), n, head(p1), head(p2), head(p3), head(p4), head(p5), head(p6), widen_p, tail(p6))

# Sequential fallback loop for `xa-air-ipa-lr-round` (used on widening rounds, < 8 fns, or colon-bearing fn names).
# local
def xa_air_ipa_lr_round_seq(fns, pris, cands, lpres, plen, rlen, blen, prng, brng, rrng, nplen, nrlen, nblen, nprng, nbrng, nrrng, widen_p, chg):
    if (fns is None):
        return [nplen, nrlen, nblen, nprng, nbrng, nrrng, chg]
    else:
        fn = head(fns)
        nm = str(xa_air_fn_name(fn))
        pi = pris.get(nm)
        r = (
            [nplen, nrlen, nblen, nprng, nbrng, nrrng, chg]
            if (pi is None)
            else xa_air_ipa_lr_fn_rpo(fn, nth(0, pi), pi, cands, lpres, plen, rlen, blen, prng, brng, rrng, {}, {}, nplen, nrlen, nblen, nprng, nbrng, nrrng, widen_p, chg)
        )
        return xa_air_ipa_lr_round_seq(tail(fns), pris, cands, lpres, plen, rlen, blen, prng, brng, rrng, nth(0, r), nth(1, r), nth(2, r), nth(3, r), nth(4, r), nth(5, r), widen_p, nth(6, r))

# One synchronous IPA round over all module functions (exact parallel `pmap-vec` for `not widen-p` rounds >= 8 fns
# with colon-free function names, pre-slicing `nblen`/`nbrng` per function for 100% sequential parity).
def xa_air_ipa_lr_round(fns, pris, cands, lpres, plen, rlen, blen, prng, brng, rrng, nplen, nrlen, nblen, nprng, nbrng, nrrng, widen_p, chg):
    if ((not al_truthy(widen_p)) and
        (xa_list_len(fns) >= 8) and
        al_truthy(xa_air_ipa_lr_no_colon_fns_p(fns))):
        bl_by = xa_air_ipa_lr_slice_by_fn(nblen)
        br_by = xa_air_ipa_lr_slice_by_fn(nbrng)
        sh = [pris, cands, lpres, plen, rlen, blen, prng, brng, rrng, None, bl_by, br_by]
        rv = pmap_vec(xa_air_ipa_lr_round_one, xa_air_ipa_lr_round_mk(fns, sh, None))
        return xa_air_ipa_lr_round_merge(rv, 0, al_len(rv), nplen, nrlen, nblen, nprng, nbrng, nrrng, None, chg)
    else:
        return xa_air_ipa_lr_round_seq(fns, pris, cands, lpres, plen, rlen, blen, prng, brng, rrng, nplen, nrlen, nblen, nprng, nbrng, nrrng, widen_p, chg)

# Unordered `map-fold` Cousot narrowing intersection (exact equivalent of `xa-air-ipa-lr-narrow-inter`, zero `map-keys`).
# local
def xa_air_ipa_lr_narrow_inter_fold(m_old, m_new):
    return al_map_fold((lambda out, k, ov: (
        None
        if (out is None)
        else (
            lambda nv:
                (out if ((ov is None) or al_eq(ov, sym("bot"))) else (map_put(out, k, ov) if ((nv is None) or al_eq(nv, sym("bot")) or al_eq(nv, sym("top"))) else (map_put(out, k, nv) if al_eq(ov, sym("top")) else ((
                    lambda lo:
                        (
                            lambda hi:
                                (map_put(out, k, cons(lo, hi)) if al_truthy(xa_air_ipa_lr_rng_ok_p(lo, hi)) else None)
                        )((tail(nv) if (tail(ov) is None) else (tail(ov) if (tail(nv) is None) else (tail(nv) if (tail(nv) < tail(ov)) else tail(ov)))))
                )((head(nv) if (head(ov) is None) else (head(ov) if (head(nv) is None) else (head(nv) if (head(nv) > head(ov)) else head(ov))))) if (pairp(ov) and pairp(nv)) else None))))
        )(m_new.get(k))
    )), {}, m_old)

# Sound Cousot narrowing loop (`rem` steps) `X_{k+1} = X_k ∩ F(X_k)` from verified post-fixpoint `X_0`.
def xa_air_ipa_lr_narrow(fns, pris, cands, lpres, plen, rlen, blen, prng, brng, rrng, rem: int):
    if (rem <= 0):
        return [plen, rlen, blen, prng, brng, rrng]
    else:
        nr = xa_air_ipa_lr_round(fns, pris, cands, lpres, plen, rlen, blen, prng, brng, rrng, plen, rlen, blen, {}, {}, {}, None, None)
        pr1 = xa_air_ipa_lr_narrow_inter_fold(prng, nth(3, nr))
        br1 = (None if (pr1 is None) else xa_air_ipa_lr_narrow_inter_fold(brng, nth(4, nr)))
        rr1 = (None if (br1 is None) else xa_air_ipa_lr_narrow_inter_fold(rrng, nth(5, nr)))
        if ((pr1 is None) or (br1 is None) or (rr1 is None)):
            return [plen, rlen, blen, {}, {}, {}]
        elif (al_equal(pr1, prng) and al_equal(br1, brng) and al_equal(rr1, rrng)):
            return [plen, rlen, blen, pr1, br1, rr1]
        else:
            return xa_air_ipa_lr_narrow(fns, pris, cands, lpres, plen, rlen, blen, pr1, br1, rr1, al_wrap((rem - 1)))

# Iterate AIR-L IPA fixpoint (exact rounds 0..11, directional widening 12..35, then 8 Cousot narrowing steps).
# local
def xa_air_ipa_lr_fixpoint(fns, pris, cands, lpres, plen, rlen, blen, prng, brng, rrng, rnd: int):
    if (rnd >= 36):
        return None
    else:
        widen_p = al_bool((rnd >= 12))
        r = xa_air_ipa_lr_round(fns, pris, cands, lpres, plen, rlen, blen, prng, brng, rrng, plen, rlen, blen, prng, brng, rrng, widen_p, None)
        if al_truthy(nth(6, r)):
            return xa_air_ipa_lr_fixpoint(fns, pris, cands, lpres, nth(0, r), nth(1, r), nth(2, r), nth(3, r), nth(4, r), nth(5, r), al_wrap((rnd + 1)))
        else:
            return xa_air_ipa_lr_narrow(fns, pris, cands, lpres, nth(0, r), nth(1, r), nth(2, r), nth(3, r), nth(4, r), nth(5, r), 8)

# Check whether length maps `(plen rlen blen)` stabilized between two rounds.
# local
def xa_air_ipa_lr_len_only_fp(fns, pris, cands, lpres, plen, rlen, blen, rnd: int):
    if (rnd >= 18):
        return None
    else:
        r = xa_air_ipa_lr_round(fns, pris, cands, lpres, plen, rlen, blen, {}, {}, {}, plen, rlen, blen, {}, {}, {}, True, None)
        if (al_equal(plen, nth(0, r)) and al_equal(rlen, nth(1, r)) and al_equal(blen, nth(2, r))):
            return [nth(0, r), nth(1, r), nth(2, r), {}, {}, {}]
        else:
            return xa_air_ipa_lr_len_only_fp(fns, pris, cands, lpres, nth(0, r), nth(1, r), nth(2, r), al_wrap((rnd + 1)))

# Replace or insert `(range lo hi)` in fact list `fs`, returning `(fs1 . chg)` only if strictly tighter.
# local
def xa_air_ipa_lr_add_rng(fs, lo, hi):
    old = xa_air_opt_kb_param_rng(fs)
    if (pairp(old) and (head(old) >= lo) and (tail(old) <= hi)):
        return cons(fs, None)
    else:
        nlo = ((lo if (lo > head(old)) else head(old)) if pairp(old) else lo)
        nhi = ((hi if (hi < tail(old)) else tail(old)) if pairp(old) else hi)
        if (nlo > nhi):
            return cons(fs, None)
        else:
            return cons(cons(["range", nlo, nhi], xa_air_ipa_lr_drop_rng(fs, None)), True)

# Remove existing `(range ...)` facts from `fs`.
def xa_air_ipa_lr_drop_rng(fs, acc):
    if (fs is None):
        return reverse(acc)
    elif (pairp(head(fs)) and al_equal(str(head(head(fs))), "range")):
        return xa_air_ipa_lr_drop_rng(tail(fs), acc)
    else:
        return xa_air_ipa_lr_drop_rng(tail(fs), cons(head(fs), acc))

# Stamp converged `(len-is K)` and `(range lo hi)` onto param list `ps` under `key-pfx`.
def xa_air_ipa_lr_stamp_ps(ps, key_pfx, idx: int, len_m, rng_m, acc, chg):
    if (ps is None):
        return cons(reverse(acc), chg)
    else:
        p = head(ps)
        k = (key_pfx + ":" + str(idx))
        fs0 = xa_air_v_param_facts(p)
        lv = len_m.get(k)
        add_l = (
            (
                (
                    al_bool((xa_air_dp_len_is_fact(fs0) is None))
                    if al_truthy(xa_air_dp_vec_kind_p(fs0))
                    else None
                )
                if al_eq(head(lv), sym("len"))
                else None
            )
            if pairp(lv)
            else None
        )
        fs1 = (cons(["len-is", tail(lv)], fs0) if al_truthy(add_l) else fs0)
        rv = rng_m.get(k)
        rr = (
            (
                lambda rlo, rhi:
                    (
                        xa_air_ipa_lr_add_rng(fs1, rlo, rhi)
                        if ((rlo <= rhi) and ((rlo > -1152921504606846976) or (rhi < 1152921504606846975)))
                        else cons(fs1, None)
                    )
            )((-1152921504606846976 if (head(rv) is None) else head(rv)), (1152921504606846975 if (tail(rv) is None) else tail(rv)))
            if (pairp(rv) and al_truthy(xa_air_v_has_fact_p(fs1, "fix")))
            else cons(fs1, None)
        )
        pchg = (add_l if al_truthy(add_l) else tail(rr))
        return xa_air_ipa_lr_stamp_ps(tail(ps), key_pfx, al_wrap((idx + 1)), len_m, rng_m, cons(([xa_air_v_param_name(p), xa_air_v_param_type(p), head(rr)] if al_truthy(pchg) else p), acc), (chg if al_truthy(chg) else pchg))

# Stamp converged facts onto non-entry, non-handler, non-`inst-tgts` blocks (params + call-result lengths/ranges) of `fn`.
def xa_air_ipa_lr_stamp_blks(nm, blks, b: int, nb: int, is_cand, inst_tgts, rlen, rrng, blen, brng, edits):
    if (b >= nb):
        return edits
    else:
        blk = al_vec_ref(blks, b)
        bn = str(xa_air_blk_name(blk))
        bps = xa_air_blk_params(blk)
        bp_r = (
            cons(bps, None)
            if ((not al_truthy(is_cand)) or
                (bps is None) or
                al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")) or
                (bn in inst_tgts))
            else xa_air_ipa_lr_stamp_ps(bps, (nm + ":" + bn), 0, blen, brng, None, None)
        )
        insts = xa_air_blk_insts(blk)
        ir = xa_air_ipa_lr_stamp_insts(insts, 0, al_len(insts), rlen, rrng, None, None)
        return xa_air_ipa_lr_stamp_blks(nm, blks, al_wrap((b + 1)), nb, is_cand, inst_tgts, rlen, rrng, blen, brng, (
            map_put(edits, b, xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                head(bp_r),
                head(ir),
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            ))
            if (al_truthy(tail(bp_r)) or al_truthy(tail(ir)))
            else edits
        ))

# Stamp converged facts onto entry/loop params and call-result lengths/ranges, applying `rel-m` `len-sub` seeds via `dom-prop`.
# Apply inferred IPA facts to one function (pure, order-preserving `pmap-vec` worker for >= 8 fns).
# local
def xa_air_ipa_lr_apply_one(t0):
    fn = head(t0)
    sh = tail(t0)
    pris = nth(0, sh)
    cands = nth(1, sh)
    plen = nth(2, sh)
    rlen = nth(3, sh)
    blen = nth(4, sh)
    prng = nth(5, sh)
    brng = nth(6, sh)
    rrng = nth(7, sh)
    rel_m = nth(8, sh)
    nm = str(xa_air_fn_name(fn))
    is_cand = al_bool((nm in cands))
    pi = pris.get(nm)
    inst_tgts = (nth(3, pi) if pairp(pi) else {})
    blks = xa_air_fn_blocks(fn)
    nb = al_len(blks)
    if al_num_eq(nb, 0):
        return fn
    else:
        b0 = blks[0]
        b0_ok = (al_bool((not (str(xa_air_blk_name(b0)) in inst_tgts))) if al_truthy(is_cand) else None)
        rseed = (
            xa_air_ipa_lsub_seed_ps(nm, xa_air_blk_params(b0), 0, xa_air_blk_params(b0), rel_m, None, {})
            if al_truthy(b0_ok)
            else {}
        )
        has_rel = al_bool((al_len(rseed) > 0))
        fp_r = (
            xa_air_ipa_lr_stamp_ps(xa_air_fn_params(fn), nm, 0, plen, prng, None, None)
            if al_truthy(b0_ok)
            else cons(xa_air_fn_params(fn), None)
        )
        bp_r = (
            xa_air_ipa_lr_stamp_ps(xa_air_blk_params(b0), nm, 0, plen, prng, None, None)
            if al_truthy(b0_ok)
            else cons(xa_air_blk_params(b0), None)
        )
        i0 = xa_air_blk_insts(b0)
        ir0 = xa_air_ipa_lr_stamp_insts(i0, 0, al_len(i0), rlen, rrng, None, None)
        ed0 = (
            map_put({}, 0, xa_air_mk_blk(
                0,
                xa_air_blk_name(b0),
                head(bp_r),
                head(ir0),
                xa_air_blk_term(b0),
                xa_air_blk_attrs(b0)
            ))
            if (al_truthy(tail(bp_r)) or al_truthy(tail(ir0)))
            else {}
        )
        edits = xa_air_ipa_lr_stamp_blks(nm, blks, 1, nb, is_cand, inst_tgts, rlen, rrng, blen, brng, ed0)
        if ((not al_truthy(tail(fp_r))) and al_num_eq(al_len(edits), 0) and (not al_truthy(has_rel))):
            return fn
        else:
            nblks = (blks if al_num_eq(al_len(edits), 0) else xa_air_opt_h_merge_blks(blks, 0, nb, edits, None))
            fn1 = (
                fn
                if ((not al_truthy(tail(fp_r))) and al_num_eq(al_len(edits), 0))
                else xa_air_opt_rebuild_fn(
                    xa_air_mk_fn(
                        xa_air_fn_name(fn),
                        head(fp_r),
                        xa_air_fn_rets(fn),
                        xa_air_fn_effects(fn),
                        xa_air_fn_caps(fn),
                        nblks,
                        {},
                        None,
                        {},
                        xa_air_fn_attrs(fn)
                    ),
                    nblks
                )
            )
            fn1r = (xa_air_opt_l_dom_prop_core_rel(fn1, rseed) if al_truthy(has_rel) else fn1)
            if (al_eq(fn1r, fn) and (not al_truthy(tail(fp_r))) and al_num_eq(al_len(edits), 0)):
                return fn
            else:
                return xa_air_opt_unbox_tag_iv_fn(xa_air_opt_drop_dead_bp_fn(xa_air_opt_licm_fn(xa_air_opt_l_fn_pre(fn1r))))

# local
def xa_air_ipa_lr_apply_fns(fns, pris, cands, plen, rlen, blen, prng, brng, rrng, rel_m, acc):
    sh = [pris, cands, plen, rlen, blen, prng, brng, rrng, rel_m]
    if ((acc is None) and (xa_list_len(fns) >= 8)):
        return xa_be_x64_vec_to_list(pmap_vec(xa_air_ipa_lr_apply_one, xa_air_opt_par_mk_tasks(fns, sh, None)))
    elif (fns is None):
        return reverse(acc)
    else:
        return xa_air_ipa_lr_apply_fns(tail(fns), pris, cands, plen, rlen, blen, prng, brng, rrng, rel_m, cons(xa_air_ipa_lr_apply_one(cons(head(fns), sh)), acc))

# Whole-module AIR-L IPA pass inferring exact `(len-is K)`, `(range lo hi)`, and relational `len(s) - K` bounds.
def xa_air_ipa_len_range_l_mod(fns, mod_data):
    if (fns is None):
        return fns
    else:
        sc = xa_air_ipa2_scan_fns(fns, xa_air_ipa2_scan_data(mod_data, {}), {})
        cands = xa_air_ipa2_build_cands(fns, head(sc), tail(sc), {})
        if al_num_eq(al_len(cands), 0):
            return fns
        else:
            pris = xa_air_ipa_lr_pris(fns, {})
            lpres = xa_air_ipa_lr_lpres(fns, pris, {})
            fxp0 = xa_air_ipa_lr_fixpoint(fns, pris, cands, lpres, {}, {}, {}, {}, {}, {}, 0)
            fxp = (xa_air_ipa_lr_len_only_fp(fns, pris, cands, lpres, {}, {}, {}, 0) if (fxp0 is None) else fxp0)
            rel_m = xa_air_ipa_lsub_mod(fns, pris, cands)
            if ((fxp is None) and al_num_eq(al_len(rel_m), 0)):
                return fns
            else:
                return xa_air_ipa_lr_apply_fns(fns, pris, cands, ({} if (fxp is None) else nth(0, fxp)), ({} if (fxp is None) else nth(1, fxp)), ({} if (fxp is None) else nth(2, fxp)), ({} if (fxp is None) else nth(3, fxp)), ({} if (fxp is None) else nth(4, fxp)), ({} if (fxp is None) else nth(5, fxp)), rel_m, None)

# ---- 5. Callee-Clean x86-64 `"sv-nomv"` Promotion ----
# Audited single-value, non-closure runtime entries guaranteed never to write a non-zero `gs:[224]` MV marker.
# Excludes all closure/HOF/JIT/try/parallel/unwind/MV entries (`rt_call_clo*`, `rt_apply*`, `rt_b_apply`,
# `rt_b_funcall`, `rt_b_xa_*`, `rt_b_map_fold`, `rt_b_pvec_fold`, `rt_b_pmap*`, `rt_b_pfold*`, `rt_ffi_f64_dot_norm_ptr`,
# `rt_unwind_return`, `rt_tail_guard`, `rt_w2s_*`, `rt_w2p_*`, `rt_pool_*`, `rt_acr_*`).
# local
def xa_air_ipa_svnm_rt_set(xs, m):
    if (xs is None):
        return m
    else:
        return xa_air_ipa_svnm_rt_set(tail(xs), map_put(m, head(xs), True))

# O(1) membership map of audited single-value non-closure runtime entries (built once per module pass).
def xa_air_ipa_svnm_x64_rt_map():
    return xa_air_ipa_svnm_rt_set([
        "rt_prim_oob",
        "rt_prim_oob_val",
        "rt_err_i32_rng",
        "rt_err_u8_rng",
        "rt_err_type",
        "rt_err_type_val",
        "rt_err_pair",
        "rt_err_pair_val",
        "rt_err_not_num",
        "rt_err_not_num_val",
        "rt_err_not_str",
        "rt_err_not_str_val",
        "rt_err_not_vec",
        "rt_err_arity",
        "rt_err_notfn",
        "rt_err_i64_val",
        "rt_err_len_type",
        "rt_err_str_big",
        "rt_div_zero",
        "rt_sb_stack_err",
        "rt_sb_cap_err",
        "rt_b_error",
        "rt_fatal_str",
        "rt_rem_slot",
        "rt_alloc",
        "rt_alloc_slow",
        "rt_alloc_clo",
        "rt_cons_slow",
        "rt_str_alloc",
        "rt_str_alloc_slow",
        "rt_vec_slow",
        "rt_f64_box",
        "rt_i64_to_val",
        "rt_val_to_i64",
        "rt_val_to_raw_i64",
        "rt_try_unbox_i64",
        "rt_w1d_vec_writable",
        "rt_w1d_in_nursery",
        "rt_arena_enter",
        "rt_arena_exit",
        "rt_b_car",
        "rt_b_cdr",
        "rt_b_list",
        "rt_b_length",
        "rt_b_len",
        "rt_b_nth",
        "rt_b_elt",
        "rt_b_append",
        "rt_b_member",
        "rt_b_assoc",
        "rt_b_vec",
        "rt_b_vec_len",
        "rt_b_vec_set",
        "rt_fbip_vec_set",
        "rt_b_list_to_vec",
        "rt_b_put",
        "rt_b_make_map",
        "rt_b_map_has",
        "rt_b_map_del",
        "rt_b_map_keys",
        "rt_b_map_len",
        "rt_fbip_map_put",
        "rt_b_string_length",
        "rt_b_string_append",
        "rt_b_string_join",
        "rt_b_string_ref",
        "rt_b_char_code",
        "rt_b_char_code_at",
        "rt_b_string_downcase",
        "rt_b_string_eq_at",
        "rt_b_string_find",
        "rt_b_symbol_to_string",
        "rt_b_string_to_symbol",
        "rt_b_number_to_string",
        "rt_b_string_to_number",
        "rt_b_int",
        "rt_b_str",
        "rt_b_sym",
        "rt_b_f64",
        "rt_b_format_sexp",
        "rt_b_format_program",
        "rt_b_parse_lisp",
        "rt_b_print",
        "rt_b_print_str",
        "rt_b_print_err",
        "rt_b_print_err_str",
        "rt_b_write_stdout",
        "rt_b_read_file",
        "rt_b_write_file",
        "rt_b_read_line",
        "rt_b_bytes_write_file",
        "rt_b_write_elf_raw",
        "rt_b_sys_time_ns",
        "rt_b_sys_wall_seconds",
        "rt_b_sys_argv",
        "rt_b_cli_args",
        "rt_b_sys_stat",
        "rt_b_sys_exec",
        "rt_b_add",
        "rt_b_sub",
        "rt_b_mul",
        "rt_b_lt",
        "rt_b_gt",
        "rt_b_le",
        "rt_b_ge",
        "rt_b_num_eq",
        "rt_b_numberp",
        "rt_b_null",
        "rt_b_not",
        "rt_b_pairp",
        "rt_b_symbolp",
        "rt_b_stringp",
        "rt_b_functionp",
        "rt_b_vecp",
        "rt_b_eq",
        "rt_b_fx_add",
        "rt_b_fx_sub",
        "rt_b_fx_mul",
        "rt_b_fx_div",
        "rt_b_fx_mod",
        "rt_b_fx_lt",
        "rt_b_fx_gt",
        "rt_b_fx_le",
        "rt_b_fx_ge",
        "rt_b_fx_eq",
        "rt_b_fxand",
        "rt_b_fxor",
        "rt_b_fxxor",
        "rt_b_fxshl",
        "rt_b_fxshr",
        "rt_b_fxmulhi",
        "rt_b_i64_vec_make",
        "rt_b_i64_vec_len",
        "rt_b_i64_vec_ref",
        "rt_b_i64_vec_set",
        "rt_fbip_i64_vec_set",
        "rt_b_i32_vec_make",
        "rt_b_i32_vec_len",
        "rt_b_i32_vec_ref",
        "rt_b_i32_vec_set",
        "rt_fbip_i32_vec_set",
        "rt_b_u8_vec_make",
        "rt_b_u8_vec_len",
        "rt_b_u8_vec_ref",
        "rt_b_u8_vec_set",
        "rt_fbip_u8_vec_set",
        "rt_b_u8_vec_copy",
        "rt_fbip_u8_vec_copy",
        "rt_b_f64_vec_make",
        "rt_b_f64_vec_len",
        "rt_b_f64_vec_ref",
        "rt_b_f64_vec_set",
        "rt_fbip_f64_vec_set",
        "rt_b_f32_vec_make",
        "rt_b_f32_vec_len",
        "rt_b_f32_vec_ref",
        "rt_b_f32_vec_set",
        "rt_fbip_f32_vec_set",
        "rt_b_strbuf_make",
        "rt_b_strbuf_push",
        "rt_b_strbuf_push_byte",
        "rt_b_strbuf_finish",
        "rt_fbip_strbuf_push",
        "rt_fbip_strbuf_push_byte",
        "rt_b_bytes_len",
        "rt_b_bytes_byte",
        "rt_b_bytes_concat",
        "rt_b_bytes_u32",
        "rt_b_bytes_u64",
        "rt_b_bytes_from_str",
        "rt_b_bytes_to_str",
        "rt_b_bytes_sub",
        "rt_b_pvec_make",
        "rt_b_pvec_len",
        "rt_b_pvec_get",
        "rt_b_pvec_set",
        "rt_b_pvec_push",
        "rt_b_slice_len",
        "rt_b_slice_ref",
        "rt_b_slice_to_string"
    ], {})

# Strict O(1) allowlist check for runtime entries proven single-value and `gs:[224]`-neutral.
# local
def xa_air_ipa_svnm_x64_rt_ok_p(rtn, rt_m):
    return al_or(xa_be_x64_peep_rt_sv_p(rtn), lambda: al_bool((rtn in rt_m)))

# Record callee `tgt` and, for a W13-C worker symbol, its checked fallback partner in `deps`.
# local
def xa_air_ipa_svnm_add_dep(tgt, deps):
    pt = xa_air_wproof_partner(tgt)
    if (pt is None):
        return cons(tgt, deps)
    else:
        return cons(pt, cons(tgt, deps))

# Strict positive allowlist for instructions guaranteed never to dirty `gs:[224]`:
# non-TLS/non-syscall `l.*`, SIMD `v.*`, `h.const`, `h.refine`, direct `call`/`call.u`, and audited `call.rt`.
# local
def xa_air_ipa_svnm_x64_insts(insts, i: int, n: int, rt_m, deps):
    if (al_eq(deps, sym("bad")) or (i >= n)):
        return deps
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        args = xa_air_inst_args(ins)
        if (al_equal(op, "call") or al_equal(op, "call.u")):
            if (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym"))):
                return xa_air_ipa_svnm_x64_insts(insts, al_wrap((i + 1)), n, rt_m, xa_air_ipa_svnm_add_dep(str(xa_air_v_op_arg1(head(args))), deps))
            else:
                return sym("bad")
        elif al_equal(op, "call.rt"):
            rtn = (
                str(xa_air_v_op_arg1(head(args)))
                if (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")))
                else None
            )
            if ((not (rtn is None)) and al_truthy(xa_air_ipa_svnm_x64_rt_ok_p(rtn, rt_m))):
                return xa_air_ipa_svnm_x64_insts(insts, al_wrap((i + 1)), n, rt_m, deps)
            else:
                return sym("bad")
        elif (al_equal(op, "h.const") or
            al_equal(op, "h.refine") or
            al_truthy(string_eq_at(op, 0, "v.")) or
            al_truthy((
                lambda info:
                    (
                        al_bool((not (info is None))) and
                        (
                            al_equal(nth(0, info), "l") and
                            (
                                al_bool((not al_equal(op, "l.tc.store"))) and
                                (al_bool((not al_equal(op, "l.sys"))) and al_bool((not al_equal(op, "l.arena.exit"))))
                            )
                        )
                    )
            )(xa_air_op_info(op)))):
            return xa_air_ipa_svnm_x64_insts(insts, al_wrap((i + 1)), n, rt_m, deps)
        else:
            return sym("bad")

# Strict positive allowlist for blocks/terminators guaranteed never to dirty `gs:[224]`.
# local
def xa_air_ipa_svnm_x64_blks(blks, b: int, nb: int, raw_mv_p, rt_m, deps):
    if (al_eq(deps, sym("bad")) or (b >= nb)):
        return deps
    else:
        blk = al_vec_ref(blks, b)
        insts = xa_air_blk_insts(blk)
        d1 = (
            sym("bad")
            if al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))
            else xa_air_ipa_svnm_x64_insts(insts, 0, al_len(insts), rt_m, deps)
        )
        tm = xa_air_blk_term(blk)
        top = ("" if (tm is None) else str(xa_air_term_op(tm)))
        targs = (None if (tm is None) else xa_air_term_args(tm))
        d2 = (sym("bad") if al_eq(d1, sym("bad")) else ((
            xa_air_ipa_svnm_add_dep(str(xa_air_v_op_arg1(head(targs))), d1)
            if (pairp(targs) and al_eq(xa_air_v_op_tag(head(targs)), sym("imm-sym")))
            else sym("bad")
        ) if (al_equal(top, "tailcall") or al_equal(top, "tailcall.u")) else (d1 if (al_equal(top, "ret") and (xa_list_len(targs) <= (4 if al_truthy(raw_mv_p) else 1))) else (d1 if (al_equal(top, "jump") or
            al_equal(top, "br") or
            al_equal(top, "switch") or
            al_equal(top, "trap") or
            al_equal(top, "unreachable")) else sym("bad")))))
        return xa_air_ipa_svnm_x64_blks(blks, al_wrap((b + 1)), nb, raw_mv_p, rt_m, d2)

# Seed `(clean-m deps-al)` for all non-empty single-value (or `raw-mv` `<= 4` ret) functions whose direct body cannot dirty `gs:[224]`.
# local
def xa_air_ipa_svnm_x64_seed(fns, rt_m, clean_m, deps_al):
    if (fns is None):
        return cons(clean_m, deps_al)
    else:
        fn = head(fns)
        nm = str(xa_air_fn_name(fn))
        attrs = xa_air_fn_attrs(fn)
        blks = xa_air_fn_blocks(fn)
        nb = al_len(blks)
        raw_mv_p = xa_air_v_has_attr_p(attrs, "raw-mv")
        sv_p = (
            (
                (
                    al_bool((xa_list_len(xa_air_fn_rets(fn)) <= 4))
                    if al_truthy(raw_mv_p)
                    else al_bool((xa_list_len(xa_air_fn_rets(fn)) <= 1))
                )
                if (not al_truthy(xa_air_v_has_attr_p(attrs, "var-results")))
                else None
            )
            if (nb > 0)
            else None
        )
        ds = (xa_air_ipa_svnm_x64_blks(blks, 0, nb, raw_mv_p, rt_m, None) if al_truthy(sv_p) else sym("bad"))
        if al_eq(ds, sym("bad")):
            return xa_air_ipa_svnm_x64_seed(tail(fns), rt_m, clean_m, deps_al)
        else:
            return xa_air_ipa_svnm_x64_seed(tail(fns), rt_m, map_put(clean_m, nm, True), (deps_al if (ds is None) else cons(cons(nm, ds), deps_al)))

# GFP prune of callee-clean functions that cannot leave a non-zero `gs:[224]` MV marker.
# local
def xa_air_ipa_svnm_x64_prune(al, clean_m, keep, chg):
    if (al is None):
        if al_truthy(chg):
            return xa_air_ipa_svnm_x64_prune(keep, clean_m, None, None)
        else:
            return clean_m
    else:
        nm = head(head(al))
        ds = tail(head(al))
        if (not (nm in clean_m)):
            return xa_air_ipa_svnm_x64_prune(tail(al), clean_m, keep, chg)
        elif al_truthy(xa_air_pwf_ro_cs_in_p(ds, clean_m)):
            return xa_air_ipa_svnm_x64_prune(tail(al), clean_m, cons(head(al), keep), chg)
        else:
            return xa_air_ipa_svnm_x64_prune(tail(al), map_del(clean_m, nm), keep, True)

# Promote `"sv-nomv-a64"` functions into x86-64 `"sv-nomv"` `ok-m` when every transitive callee is single-value
# clean (so the function can never leave a non-zero `gs:[224]` marker and has zero MV callers).
def xa_air_ipa_svnm_x64_clean(fns, a64_m, ok_m):
    return xa_air_ipa_svnm_x64_merge(map_keys(a64_m), xa_air_ipa_svnm_x64_clean_map(fns), ok_m)

# Add every key of `a64-m` present in `clean-m` into `ok-m`.
# local
def xa_air_ipa_svnm_x64_merge(ks, clean_m, ok_m):
    if (ks is None):
        return ok_m
    else:
        k = head(ks)
        return xa_air_ipa_svnm_x64_merge(tail(ks), clean_m, (map_put(ok_m, k, True) if (k in clean_m) else ok_m))

# Replace `"sv-nomv-a64"` with `"sv-nomv"` in `attrs`.
# local
def xa_air_ipa_svnm_upgrade_attrs(attrs, acc):
    if (attrs is None):
        return cons("sv-nomv", reverse(acc))
    elif al_equal(head(attrs), "sv-nomv-a64"):
        return xa_air_ipa_svnm_upgrade_attrs(tail(attrs), acc)
    else:
        return xa_air_ipa_svnm_upgrade_attrs(tail(attrs), cons(head(attrs), acc))

# Compute the greatest-fixpoint map of functions whose transitive call graph never writes a non-zero `gs:[224]`.
def xa_air_ipa_svnm_x64_clean_map(fns):
    sd = xa_air_ipa_svnm_x64_seed(fns, xa_air_ipa_svnm_x64_rt_map(), {}, None)
    return xa_air_ipa_svnm_x64_prune(tail(sd), head(sd), None, None)

# Post-PTW pass upgrading `"sv-nomv-a64"` functions (incl. freshly expanded `nogc` `__pwf` twins) to `"sv-nomv"`
# once their transitive call graph is proven single-value clean.
def xa_air_ipa_svnm_promote_x64(fns):
    return xa_air_ipa_svnm_promote_loop(fns, xa_air_ipa_svnm_x64_clean_map(fns), None)

# Upgrade each `"sv-nomv-a64"` function proven single-value clean in `clean-m` to `"sv-nomv"`.
# local
def xa_air_ipa_svnm_promote_loop(fns, clean_m, acc):
    if (fns is None):
        return reverse(acc)
    else:
        fn = head(fns)
        nm = str(xa_air_fn_name(fn))
        attrs = xa_air_fn_attrs(fn)
        up_p = (
            (
                al_bool((not al_truthy(xa_air_v_has_attr_p(attrs, "sv-nomv"))))
                if al_truthy(xa_air_v_has_attr_p(attrs, "sv-nomv-a64"))
                else None
            )
            if (nm in clean_m)
            else None
        )
        return xa_air_ipa_svnm_promote_loop(tail(fns), clean_m, cons(
            (
                xa_air_mk_fn(
                    xa_air_fn_name(fn),
                    xa_air_fn_params(fn),
                    xa_air_fn_rets(fn),
                    xa_air_fn_effects(fn),
                    xa_air_fn_caps(fn),
                    xa_air_fn_blocks(fn),
                    xa_air_fn_valtbl(fn),
                    xa_air_fn_valord(fn),
                    xa_air_fn_blkidx(fn),
                    xa_air_ipa_svnm_upgrade_attrs(attrs, None)
                )
                if al_truthy(up_p)
                else fn
            ),
            acc
        ))

# Re-runs strength reduction, jump threading, and CFG/param simplification up to `rem` rounds on `-O2` functions
# after `sc` merges single-pred blocks and exposes new local constant folds (such as `l.val.bits (h.const ...)`).
def xa_air_opt_l_sc_sr_cascade(blks, blkidx, valtbl, rr, has_hnd, has_hcase, chg, rem):
    if ((rem <= 0) or (al_len(blks) <= 1)):
        return [blks, blkidx, chg, rr]
    else:
        vr0 = xa_air_opt_rebuild_vt_loop(blks, 0, al_len(blks), {}, None, 0)
        vt0 = (valtbl if (vr0 is None) else nth(0, vr0))
        sr = xa_air_opt_l_sr_with_rpo_opt(blks, vt0, blkidx, has_hnd)
        sr_blks = nth(0, sr)
        sr_chg = nth(1, sr)
        if (not al_truthy(sr_chg)):
            return [blks, blkidx, chg, rr]
        else:
            tr = xa_air_opt_l_jump_thread_core_opt(sr_blks, has_hcase)
            sc = xa_air_opt_l_simp_cfg_core(
                head(tr),
                blks,
                blkidx,
                vt0,
                None,
                (has_hnd if al_truthy(has_hnd) else has_hcase),
                has_hcase
            )
            sc_blks = nth(0, sc)
            sc_bi = nth(1, sc)
            sc_chg = nth(2, sc)
            sc_rr = nth(3, sc)
            if (al_truthy(tail(tr)) or al_truthy(sc_chg)):
                return xa_air_opt_l_sc_sr_cascade(sc_blks, sc_bi, vt0, sc_rr, has_hnd, has_hcase, True, al_wrap((rem - 1)))
            else:
                return [sc_blks, sc_bi, True, sc_rr]

# Collects vars consumed outside `(l.eq|l.ne X 0)` (car) and outside `(l.and X 7)` (cdr) across all blocks.
def xa_air_r2u64_tq_blks(blocks: list[Any], b: int, nb: int, zq, aq):
    if (b >= nb):
        return cons(zq, aq)
    else:
        blk = al_vec_ref(blocks, b)
        iv = xa_air_blk_insts(blk)
        tm = xa_air_blk_term(blk)
        r = xa_air_r2u64_tq_is(iv, 0, al_len(iv), zq, aq)
        ta = (None if (tm is None) else xa_air_term_args(tm))
        return xa_air_r2u64_tq_blks(blocks, al_wrap((b + 1)), nb, xa_air_dbp_mark_ops(ta, head(r)), xa_air_dbp_mark_ops(ta, tail(r)))

# Instruction loop for `xa-air-r2u64-tq-blks`.
# local
def xa_air_r2u64_tq_is(iv: list[Any], i: int, n: int, zq, aq):
    if (i >= n):
        return cons(zq, aq)
    else:
        ins = al_vec_ref(iv, i)
        op = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        two = al_bool(al_num_eq(xa_list_len(as_), 2))
        zt = (
            (
                (al_equal(op, "l.eq") or al_equal(op, "l.ne")) and
                (al_equal(nth(0, as_), [sym("imm-i"), 0]) or al_equal(nth(1, as_), [sym("imm-i"), 0]))
            )
            if al_truthy(two)
            else None
        )
        at = (
            (
                al_equal(op, "l.and") and
                (al_equal(nth(0, as_), [sym("imm-i"), 7]) or al_equal(nth(1, as_), [sym("imm-i"), 7]))
            )
            if al_truthy(two)
            else None
        )
        return xa_air_r2u64_tq_is(iv, al_wrap((i + 1)), n, (zq if al_truthy(zt) else xa_air_dbp_mark_ops(as_, zq)), (aq if al_truthy(at) else xa_air_dbp_mark_ops(as_, aq)))

# Marks web operands bad when a guard's tag word (or two-var `l.or`) feeds anything but a fixnum test.
def xa_air_r2u64_gd_bad(ks, m, def_m, vb_m, w_m, tq, two: int, bad_m):
    if (ks is None):
        return bad_m
    else:
        g = m.get(head(ks))
        andv = xa_air_r2u64_def_bin(def_m, nth(0, g), "l.eq", [sym("imm-i"), 0])
        orv = (nth(1, g) if al_num_eq(two, 1) else None)
        ok = (
            al_bool((not (andv is None))) and
            (
                al_bool((not (andv in head(tq)))) and
                (al_bool((orv is None)) or al_bool((not (orv in tail(tq)))))
            )
        )
        vs = ([nth(4, g), nth(5, g)] if al_num_eq(two, 1) else [vb_m.get(nth(5, g))])
        return xa_air_r2u64_gd_bad(tail(ks), m, def_m, vb_m, w_m, tq, two, (bad_m if al_truthy(ok) else xa_air_r2u64_gd_mark(vs, w_m, bad_m)))

# Puts every web member name of `vs` into `bad-m`.
# local
def xa_air_r2u64_gd_mark(vs, w_m, bad_m):
    if (vs is None):
        return bad_m
    elif ((not pairp(head(vs))) and (not (head(vs) is None)) and (head(vs) in w_m)):
        return xa_air_r2u64_gd_mark(tail(vs), w_m, map_put(bad_m, head(vs), True))
    else:
        return xa_air_r2u64_gd_mark(tail(vs), w_m, bad_m)

# Canonical operand for arm equivalence: an `h.const` fixnum var becomes its immediate.
# local
def xa_air_r2u64_cq(op, hc_m):
    if (al_eq(xa_air_v_op_tag(op), sym("var")) and (xa_air_v_op_arg1(op) in hc_m)):
        return [sym("imm-i"), hc_m.get(xa_air_v_op_arg1(op))]
    else:
        return op

# True when operand `op` is `(var vn)`.
# local
def xa_air_r2u64_isv(op, vn):
    return (
        al_bool((not (vn is None))) and
        (al_eq(xa_air_v_op_tag(op), sym("var")) and al_equal(xa_air_v_op_arg1(op), vn))
    )

# Reversed `(dst a b)` selects of arm `iv` on condition `cv`, or 'bad when the arm holds unexpected ops or >1 store/call
# (`mode`: 0=fast cmp, 1=slow cmp, 2=fast vec-set, 3=slow vec-set).
# local
def xa_air_r2u64_arm_sels(iv: list[Any], i: int, n: int, cv, stv, mode: int, seen, hc_m, acc):
    if (i >= n):
        return acc
    else:
        ins = al_vec_ref(iv, i)
        op = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        ds = xa_air_inst_dsts(ins)
        d0 = (xa_air_v_dst_name(head(ds)) if (pairp(ds) and (tail(ds) is None)) else None)
        na = xa_list_len(as_)
        rn = (
            str(xa_air_v_op_arg1(head(as_)))
            if (pairp(as_) and al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")))
            else ""
        )
        if ((mode < 2) and
            (not (d0 is None)) and
            al_equal(op, "l.select") and
            al_num_eq(na, 3) and
            al_truthy(xa_air_r2u64_isv(nth(0, as_), cv))):
            return xa_air_r2u64_arm_sels(iv, al_wrap((i + 1)), n, cv, stv, mode, seen, hc_m, cons([d0, xa_air_r2u64_cq(nth(1, as_), hc_m), xa_air_r2u64_cq(nth(2, as_), hc_m)], acc))
        elif ((not (d0 is None)) and al_truthy(xa_air_r2u64_pure_op_p(op))):
            return xa_air_r2u64_arm_sels(iv, al_wrap((i + 1)), n, cv, stv, mode, seen, hc_m, acc)
        elif (al_num_eq(mode, 2) and
            (not al_truthy(seen)) and
            (al_equal(op, "l.storex") or al_equal(op, "l.store")) and
            (na > 0) and
            al_truthy(xa_air_r2u64_isv(nth(al_wrap((na - 1)), as_), stv))):
            return xa_air_r2u64_arm_sels(iv, al_wrap((i + 1)), n, cv, stv, mode, True, hc_m, acc)
        elif ((not al_truthy(seen)) and
            (not (d0 is None)) and
            al_equal(op, "call.rt") and
            ((al_num_eq(mode, 1) and (not (xa_air_r2u64_gen_cmp_op(rn) is None))) or
                (al_num_eq(mode, 3) and
                    (al_equal(rn, "rt_fbip_i64_vec_set") or al_equal(rn, "rt_b_i64_vec_set"))))):
            return xa_air_r2u64_arm_sels(iv, al_wrap((i + 1)), n, cv, stv, mode, True, hc_m, acc)
        else:
            return sym("bad")

# Slow-arm boolean: dst of `(l.ne (l.val.bits r) (i 7))` over a generic-compare result `r`, else nil.
# local
def xa_air_r2u64_slow_bool(iv: list[Any], i: int, n: int, r, b):
    if (i >= n):
        return None
    else:
        ins = al_vec_ref(iv, i)
        op = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        ds = xa_air_inst_dsts(ins)
        d0 = (xa_air_v_dst_name(head(ds)) if (pairp(ds) and (tail(ds) is None)) else None)
        if ((not (d0 is None)) and
            (r is None) and
            al_equal(op, "call.rt") and
            pairp(as_) and
            al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")) and
            (not (xa_air_r2u64_gen_cmp_op(str(xa_air_v_op_arg1(head(as_)))) is None))):
            return xa_air_r2u64_slow_bool(iv, al_wrap((i + 1)), n, d0, b)
        elif ((not (d0 is None)) and
            (b is None) and
            al_equal(op, "l.val.bits") and
            pairp(as_) and
            al_truthy(xa_air_r2u64_isv(head(as_), r))):
            return xa_air_r2u64_slow_bool(iv, al_wrap((i + 1)), n, r, d0)
        elif ((not (d0 is None)) and
            al_equal(op, "l.ne") and
            al_num_eq(xa_list_len(as_), 2) and
            al_truthy(xa_air_r2u64_isv(nth(0, as_), b)) and
            al_equal(nth(1, as_), [sym("imm-i"), 7])):
            return d0
        else:
            return xa_air_r2u64_slow_bool(iv, al_wrap((i + 1)), n, r, b)

# `(list dst vec idx)` of the first `rt_fbip_i64_vec_set` / `rt_b_i64_vec_set` call in `iv`, else nil.
# local
def xa_air_r2u64_vset_call(iv: list[Any], i: int, n: int):
    if (i >= n):
        return None
    else:
        ins = al_vec_ref(iv, i)
        as_ = xa_air_inst_args(ins)
        ds = xa_air_inst_dsts(ins)
        if (al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "call.rt") and
            pairp(ds) and
            (tail(ds) is None) and
            al_num_eq(xa_list_len(as_), 4) and
            al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("var")) and
            al_truthy((
                lambda rn:
                    (al_equal(rn, "rt_fbip_i64_vec_set") or al_equal(rn, "rt_b_i64_vec_set"))
            )(str(xa_air_v_op_arg1(head(as_)))))):
            return [xa_air_v_dst_name(head(ds)), xa_air_v_op_arg1(nth(1, as_)), xa_air_v_op_arg1(nth(2, as_))]
        else:
            return xa_air_r2u64_vset_call(iv, al_wrap((i + 1)), n)

# Pairs fast/slow selects position-wise (equal canonical arms) into `sp` (fast dst -> slow dst), or nil.
# local
def xa_air_r2u64_pair_sels(fs, ss, sp):
    if ((fs is None) and (ss is None)):
        return sp
    elif ((fs is None) or (ss is None)):
        return None
    elif (al_equal(nth(1, head(fs)), nth(1, head(ss))) and al_equal(nth(2, head(fs)), nth(2, head(ss)))):
        return xa_air_r2u64_pair_sels(tail(fs), tail(ss), map_put(sp, nth(0, head(fs)), nth(0, head(ss))))
    else:
        return None

# Operand equality across arms: canonical equality, the arm conditions, paired selects, or vec-set result vs vector.
# local
def xa_air_r2u64_op_eq(f, s, fc, sc, sp, vs):
    fv = (xa_air_v_op_arg1(f) if al_eq(xa_air_v_op_tag(f), sym("var")) else None)
    sv = (xa_air_v_op_arg1(s) if al_eq(xa_air_v_op_tag(s), sym("var")) else None)
    return (
        al_equal(f, s) or
        (
            al_bool((not (fv is None))) and
            (
                al_bool((not (sv is None))) and
                (
                    (al_bool((not (fc is None))) and (al_equal(fv, fc) and al_equal(sv, sc))) or
                    (
                        (al_bool((fv in sp)) and al_equal(sp.get(fv), sv)) or
                        (al_bool((not (vs is None))) and (al_equal(sv, head(vs)) and al_equal(fv, nth(1, vs))))
                    )
                )
            )
        )
    )

# Edge args equal across arms; a slow `(i 0)` may feed a `pwf_` writable-flag param (a conservative flag).
# local
def xa_air_r2u64_eargs_eq(fa, sa, ps, fc, sc, sp, vs, hc_m):
    if ((fa is None) and (sa is None)):
        return True
    elif ((fa is None) or (sa is None)):
        return None
    elif (al_truthy(xa_air_r2u64_op_eq(xa_air_r2u64_cq(head(fa), hc_m), xa_air_r2u64_cq(head(sa), hc_m), fc, sc, sp, vs)) or
        (al_equal(head(sa), [sym("imm-i"), 0]) and
            pairp(ps) and
            al_truthy((
                lambda pn:
                    (al_bool((al_len(pn) > 4)) and al_equal(al_sub(pn, 0, 4), "pwf_"))
            )(str(xa_air_v_param_name(head(ps))))))):
        return xa_air_r2u64_eargs_eq(tail(fa), tail(sa), (tail(ps) if pairp(ps) else None), fc, sc, sp, vs, hc_m)
    else:
        return None

# Terminator operands equal across arms (same targets; see `xa-air-r2u64-eargs-eq` / `xa-air-r2u64-op-eq`).
# local
def xa_air_r2u64_tm_eq(fo, so, fc, sc, sp, vs, hc_m, blkidx, blocks: list[Any]):
    if ((fo is None) and (so is None)):
        return True
    elif ((fo is None) or (so is None)):
        return None
    elif al_eq(xa_air_v_op_tag(head(fo)), sym("blk-ref")):
        tb = blkidx.get(str(xa_air_v_op_arg1(head(fo))))
        return (
            (
                (
                    (
                        xa_air_r2u64_tm_eq(tail(fo), tail(so), fc, sc, sp, vs, hc_m, blkidx, blocks)
                        if al_truthy(xa_air_r2u64_eargs_eq(xa_air_v_op_arg2(head(fo)), xa_air_v_op_arg2(head(so)), xa_air_blk_params(al_vec_ref(blocks, tb)), fc, sc, sp, vs, hc_m))
                        else None
                    )
                    if al_equal(str(xa_air_v_op_arg1(head(fo))), str(xa_air_v_op_arg1(head(so))))
                    else None
                )
                if al_eq(xa_air_v_op_tag(head(so)), sym("blk-ref"))
                else None
            )
            if (not (tb is None))
            else None
        )
    elif al_truthy(xa_air_r2u64_op_eq(xa_air_r2u64_cq(head(fo), hc_m), xa_air_r2u64_cq(head(so), hc_m), fc, sc, sp, vs)):
        return xa_air_r2u64_tm_eq(tail(fo), tail(so), fc, sc, sp, vs, hc_m, blkidx, blocks)
    else:
        return None

# True when guard arms `fb` (fast compare `fc` / store of `stv`) and `sb` (runtime slow path) reach the same
# continuation once the compare/store is exact, so the guard may fold to `jump fb` (path-specialized arms keep guard).
# local
def xa_air_r2u64_arms_eq_p(blocks: list[Any], blkidx, fb: int, sb: int, fc, stv, def_m, vb_m, hc_m):
    fbk = al_vec_ref(blocks, fb)
    sbk = al_vec_ref(blocks, sb)
    fiv = xa_air_blk_insts(fbk)
    siv = xa_air_blk_insts(sbk)
    sc = xa_air_r2u64_slow_bool(siv, 0, al_len(siv), None, None)
    vs = (None if (stv is None) else xa_air_r2u64_vset_call(siv, 0, al_len(siv)))
    fm = (0 if (stv is None) else 2)
    sm = (1 if (stv is None) else 3)
    fs = xa_air_r2u64_arm_sels(fiv, 0, al_len(fiv), fc, stv, fm, None, hc_m, None)
    ss = xa_air_r2u64_arm_sels(siv, 0, al_len(siv), sc, None, sm, None, hc_m, None)
    ft = xa_air_blk_term(fbk)
    st = xa_air_blk_term(sbk)
    sp = (
        None
        if (al_eq(fs, sym("bad")) or al_eq(ss, sym("bad")))
        else xa_air_r2u64_pair_sels(fs, ss, {})
    )
    return (
        (
            (
                (
                    (
                        (
                            xa_air_r2u64_tm_eq(xa_air_term_args(ft), xa_air_term_args(st), fc, sc, sp, vs, hc_m, blkidx, blocks)
                            if al_truthy((
                                True
                                if (stv is None)
                                else (
                                    xa_air_r2u64_store_match_p(fiv, 0, al_len(fiv), stv, nth(1, vs), nth(2, vs), def_m, vb_m, hc_m)
                                    if (not (vs is None))
                                    else None
                                )
                            ))
                            else None
                        )
                        if ((fc is None) or (not (sc is None)))
                        else None
                    )
                    if al_equal(str(xa_air_term_op(ft)), str(xa_air_term_op(st)))
                    else None
                )
                if (not (st is None))
                else None
            )
            if (not (ft is None))
            else None
        )
        if (not (sp is None))
        else None
    )

# Guard blocks whose arms are equivalent: `b -> fb name` over `m` entries (`iset` 1 = vec-set entries).
def xa_air_r2u64_eqb(ks, m, iset: int, blocks: list[Any], blkidx, def_m, vb_m, hc_m, acc):
    if (ks is None):
        return acc
    else:
        e = m.get(head(ks))
        bo = (2 if al_num_eq(iset, 1) else 9)
        b = nth(bo, e)
        fb = nth(al_wrap((bo + 1)), e)
        sb = nth(al_wrap((bo + 2)), e)
        ok = xa_air_r2u64_arms_eq_p(blocks, blkidx, fb, sb, (None if al_num_eq(iset, 1) else nth(6, e)), (nth(1, e) if al_num_eq(iset, 1) else None), def_m, vb_m, hc_m)
        return xa_air_r2u64_eqb(tail(ks), m, iset, blocks, blkidx, def_m, vb_m, hc_m, (map_put(acc, b, str(xa_air_blk_name(al_vec_ref(blocks, fb)))) if al_truthy(ok) else acc))

# True when generic-compare operand `v` is a raw web member or a proven fixnum.
# local
def xa_air_r2u64_fxop_p(v, rmap, valtbl, hc_m):
    return (
        (
            (True if (v in rmap) else xa_air_r2u64_val_fix_p([sym("var"), v], valtbl, hc_m))
            if (not pairp(v))
            else None
        )
        if (not (v is None))
        else None
    )

# Counts `(var x)` operand uses in `ops` (edge args and switch arms included) into `m`.
def xa_air_r2u64_ucnt_ops(ops, m):
    if (ops is None):
        return m
    else:
        op = head(ops)
        tg = xa_air_v_op_tag(op)
        if al_eq(tg, sym("var")):
            vn = xa_air_v_op_arg1(op)
            c = m.get(vn)
            return xa_air_r2u64_ucnt_ops(tail(ops), map_put(m, vn, (1 if (c is None) else al_wrap((c + 1)))))
        elif al_eq(tg, sym("blk-ref")):
            return xa_air_r2u64_ucnt_ops(xa_append_fast(nth(2, op), tail(ops)), m)
        elif al_eq(tg, sym("sw-arm")):
            return xa_air_r2u64_ucnt_ops(cons(nth(2, op), tail(ops)), m)
        else:
            return xa_air_r2u64_ucnt_ops(tail(ops), m)

# Operand use counts over all instructions and terminators of `blocks[b..nb)`.
def xa_air_r2u64_ucnt_blks(blocks: list[Any], b: int, nb: int, i: int, m):
    if (b >= nb):
        return m
    elif (i >= al_len(xa_air_blk_insts(al_vec_ref(blocks, b)))):
        tm = xa_air_blk_term(al_vec_ref(blocks, b))
        return xa_air_r2u64_ucnt_blks(blocks, al_wrap((b + 1)), nb, 0, (m if (tm is None) else xa_air_r2u64_ucnt_ops(xa_air_term_args(tm), m)))
    else:
        return xa_air_r2u64_ucnt_blks(blocks, b, nb, al_wrap((i + 1)), xa_air_r2u64_ucnt_ops(xa_air_inst_args(al_vec_ref(xa_air_blk_insts(al_vec_ref(blocks, b)), i)), m))

# Equivalent-arm generic-compare sites per guard `eqv`.
def xa_air_r2u64_gvc(ks, gc_m, eqb, acc):
    if (ks is None):
        return acc
    else:
        e = nth(0, gc_m.get(head(ks)))
        c = acc.get(e)
        return xa_air_r2u64_gvc(tail(ks), gc_m, eqb, (map_put(acc, e, (1 if (c is None) else al_wrap((c + 1)))) if (head(ks) in eqb) else acc))

# Guard plan over equivalent-arm compare guards: fold (`jf`: `b -> fb name`) when both operands are exact; else drop
# the exact operand's tag from a two-var guard (`go`: orv -> kept bits var) when its chain feeds only such branches.
def xa_air_r2u64_gplan(ks, gc_m, eqb, rmap, valtbl, hc_m, def_m, ucnt, vc, jf, go):
    if (ks is None):
        return cons(jf, go)
    else:
        b = head(ks)
        e = gc_m.get(b)
        eqv = nth(0, e)
        orv = nth(1, e)
        f0 = xa_air_r2u64_fxop_p(nth(4, e), rmap, valtbl, hc_m)
        f1 = (True if (nth(3, e) is None) else xa_air_r2u64_fxop_p(nth(5, e), rmap, valtbl, hc_m))
        andv = xa_air_r2u64_def_bin(def_m, eqv, "l.eq", [sym("imm-i"), 0])
        solo = (
            al_bool((not (andv is None))) and
            (
                al_bool((not (orv is None))) and
                (
                    al_equal(ucnt.get(eqv), vc.get(eqv)) and
                    (al_equal(ucnt.get(andv), 1) and al_equal(ucnt.get(orv), 1))
                )
            )
        )
        return xa_air_r2u64_gplan(tail(ks), gc_m, eqb, rmap, valtbl, hc_m, def_m, ucnt, vc, (map_put(jf, b, eqb.get(b)) if ((b in eqb) and al_truthy(f0) and al_truthy(f1)) else jf), (go if ((not (b in eqb)) or (al_truthy(f0) and al_truthy(f1)) or (not al_truthy(solo))) else (map_put(go, orv, nth(3, e)) if (nth(4, e) in rmap) else (map_put(go, orv, nth(2, e)) if (nth(5, e) in rmap) else go))))

