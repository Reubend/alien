# [Alien pure view (python) | 203 fns, 0 structs | 0 effectful]
# effects: pmap=1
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
def al_div(a, b):  # integers: floored division; floats: IEEE 754 division; mixing int and float is an error
    if type(a) is int and type(b) is int: return a // b
    if type(a) is float and type(b) is float:
        if b == 0.0:
            if a == 0.0 or a != a: return float("nan")
            return float("-inf") if ((a < 0.0) != (str(b) == "-0.0")) else float("inf")
        return a / b
    raise TypeError("Cannot mix integer and float operands")
def al_at(v, i):  # at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
    if v is None: return None
    return v.encode("utf-8", "surrogateescape")[i] if isinstance(v, str) else v[i]
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Same-block `l.select` CSE and pure `i64`/`b1` def-near-use sinking.
# local
def xa_air_r2ss_cmp_p(op):
    return (
        al_equal(op, "l.lt") or
        (
            al_equal(op, "l.le") or
            (
                al_equal(op, "l.gt") or
                (
                    al_equal(op, "l.ge") or
                    (
                        al_equal(op, "l.eq") or
                        (al_equal(op, "l.ne") or (al_equal(op, "l.ult") or al_equal(op, "l.ule")))
                    )
                )
            )
        )
    )

# local
def xa_air_r2ss_count_sels(insts: list[Any], i: int, n: int, ns: int) -> int:
    if (i >= n):
        return ns
    else:
        ins = al_vec_ref(insts, i)
        ds = xa_air_inst_dsts(ins)
        hit = (
            al_equal(str(xa_air_inst_op(ins)), "l.select") and
            (
                pairp(ds) and
                (al_bool((tail(ds) is None)) and al_equal(str(xa_air_v_dst_type(head(ds))), "i64"))
            )
        )
        return xa_air_r2ss_count_sels(insts, al_wrap((i + 1)), n, (al_wrap((ns + 1)) if al_truthy(hit) else ns))

# local
def xa_air_r2ss_op_key(o):
    tg = xa_air_v_op_tag(o)
    if al_eq(tg, sym("var")):
        return ("v:" + xa_air_v_op_arg1(o))
    elif al_eq(tg, sym("imm-i")):
        return ("i:" + number_to_string(xa_air_v_op_arg1(o)))
    else:
        return None

# local
def xa_air_r2ss_cse_sel(insts: list[Any], i: int, n: int, seen, sub_m, acc, chg):
    if (i >= n):
        return [(xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else insts), sub_m, chg]
    else:
        ins0 = al_vec_ref(insts, i)
        ins = (
            ins0
            if al_num_eq(al_len(sub_m), 0)
            else xa_air_mk_inst(
                xa_air_inst_dsts(ins0),
                xa_air_inst_op(ins0),
                xa_air_opt_subst_ops(xa_air_inst_args(ins0), sub_m, None),
                xa_air_inst_facts(ins0),
                xa_air_inst_src(ins0),
                xa_air_inst_attrs(ins0)
            )
        )
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        ds = xa_air_inst_dsts(ins)
        if (al_equal(op, "l.select") and
            pairp(ds) and
            (tail(ds) is None) and
            al_num_eq(xa_list_len(as_), 3) and
            (xa_air_inst_facts(ins) is None) and
            (xa_air_inst_attrs(ins) is None)):
            k0 = xa_air_r2ss_op_key(nth(0, as_))
            k1 = xa_air_r2ss_op_key(nth(1, as_))
            k2 = xa_air_r2ss_op_key(nth(2, as_))
            if ((k0 is None) or (k1 is None) or (k2 is None)):
                return xa_air_r2ss_cse_sel(insts, al_wrap((i + 1)), n, seen, sub_m, cons(ins, acc), chg)
            else:
                sk = (str(xa_air_v_dst_type(head(ds))) + ("|" + (k0 + ("|" + (k1 + ("|" + k2))))))
                hit = seen.get(sk)
                if (not (hit is None)):
                    return xa_air_r2ss_cse_sel(insts, al_wrap((i + 1)), n, seen, map_put(sub_m, xa_air_v_dst_name(head(ds)), [sym("var"), hit]), acc, True)
                else:
                    return xa_air_r2ss_cse_sel(insts, al_wrap((i + 1)), n, map_put(seen, sk, xa_air_v_dst_name(head(ds))), sub_m, cons(ins, acc), chg)
        else:
            return xa_air_r2ss_cse_sel(insts, al_wrap((i + 1)), n, seen, sub_m, cons(ins, acc), chg)

# Pure non-pointer scalar ops eligible for same-block & NCA def-near-use sinking.
def xa_air_r2ss_pure_sink_p(op, dty):
    return (
        al_or(
            xa_air_r2ss_cmp_p(op),
            lambda: (
                al_equal(op, "l.sub") or
                (
                    al_equal(op, "l.add") or
                    (al_equal(op, "l.sar") or (al_equal(op, "l.shl") or al_equal(op, "l.select")))
                )
            )
        )
        if (al_equal(dty, "i64") or al_equal(dty, "b1"))
        else None
    )

# Non-safepoint non-call ops that only need their own operand deps flushed (everything else flushes all pending defs).
# local
def xa_air_r2ss_no_barrier_p(op):
    return (
        al_equal(op, "l.storex") or
        (
            al_equal(op, "l.store") or
            (
                al_equal(op, "l.loadx") or
                (
                    al_equal(op, "l.load") or
                    (
                        al_equal(op, "l.trunc") or
                        (
                            al_equal(op, "l.sext") or
                            (
                                al_equal(op, "l.zext") or
                                (
                                    al_equal(op, "l.mul") or
                                    (
                                        al_equal(op, "l.and") or
                                        (
                                            al_equal(op, "l.or") or
                                            (al_equal(op, "l.xor") or (al_equal(op, "l.shl") or al_equal(op, "l.sar")))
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

# Sink pure `i64`/`b1` defs right before their first use in the same block; flush all pending defs at any call/safepoint.
# Fail-closed: if the worklist fuel ever runs out (unreachable on acyclic SSA), return original `insts` unchanged.
# local
def xa_air_r2ss_sink_scan(insts: list[Any], i: int, n: int, pend_m, order, acc, chg):
    if (i >= n):
        tail_2 = xa_air_r2ss_flush_ord(reverse(order), pend_m, acc)
        if (tail_2 is None):
            return cons(insts, None)
        else:
            return cons((xa_air_list_to_vec(reverse(tail_2)) if al_truthy(chg) else insts), chg)
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        ds = xa_air_inst_dsts(ins)
        as_ = xa_air_inst_args(ins)
        one = (pairp(ds) and al_bool((tail(ds) is None)))
        dn = (xa_air_v_dst_name(head(ds)) if al_truthy(one) else None)
        dty = (str(xa_air_v_dst_type(head(ds))) if al_truthy(one) else "")
        if (al_truthy(one) and
            al_truthy(xa_air_r2ss_pure_sink_p(op, dty)) and
            (xa_air_inst_facts(ins) is None) and
            (xa_air_inst_attrs(ins) is None)):
            return xa_air_r2ss_sink_scan(insts, al_wrap((i + 1)), n, map_put(pend_m, dn, ins), cons(dn, order), acc, chg)
        elif ((not al_truthy(xa_air_r2ss_no_barrier_p(op))) or
            (not (xa_air_inst_facts(ins) is None)) or
            (not (xa_air_inst_attrs(ins) is None))):
            acc1 = xa_air_r2ss_flush_ord(reverse(order), pend_m, acc)
            if (acc1 is None):
                return cons(insts, None)
            else:
                return xa_air_r2ss_sink_scan(insts, al_wrap((i + 1)), n, {}, None, cons(ins, acc1), chg)
        else:
            fl = xa_air_r2ss_emit_deps(as_, pend_m, acc, None, al_wrap((al_wrap((4 * al_len(pend_m))) + 64)))
            if (fl is None):
                return cons(insts, None)
            else:
                return xa_air_r2ss_sink_scan(insts, al_wrap((i + 1)), n, nth(1, fl), order, cons(ins, nth(0, fl)), (chg if al_truthy(chg) else nth(2, fl)))

# Emit all pending defs needed by `wl` in dependency order; returns `nil` if fuel is exhausted (fail-closed).
# local
def xa_air_r2ss_emit_deps(wl, pm, acc, did, fuel: int):
    if (wl is None):
        return [acc, pm, did]
    elif (fuel <= 0):
        return None
    else:
        item = head(wl)
        rest = tail(wl)
        if (pairp(item) and al_eq(head(item), sym("emit"))):
            vn = tail(item)
            if (vn in pm):
                return xa_air_r2ss_emit_deps(rest, map_del(pm, vn), cons(pm.get(vn), acc), True, al_wrap((fuel - 1)))
            else:
                return xa_air_r2ss_emit_deps(rest, pm, acc, did, fuel)
        elif (pairp(item) and al_eq(xa_air_v_op_tag(item), sym("var"))):
            vn = xa_air_v_op_arg1(item)
            if (vn in pm):
                pi = pm.get(vn)
                return xa_air_r2ss_emit_deps(xa_append_fast(xa_air_inst_args(pi), cons(cons(sym("emit"), vn), rest)), pm, acc, did, al_wrap((fuel - 1)))
            else:
                return xa_air_r2ss_emit_deps(rest, pm, acc, did, fuel)
        else:
            return xa_air_r2ss_emit_deps(rest, pm, acc, did, fuel)

# local
def xa_air_r2ss_flush_ord(ks, pm, acc):
    if (ks is None):
        return acc
    else:
        vn = head(ks)
        if (vn in pm):
            r = xa_air_r2ss_emit_deps([[sym("var"), vn]], pm, acc, None, al_wrap((al_wrap((4 * al_len(pm))) + 64)))
            if (r is None):
                return None
            else:
                return xa_air_r2ss_flush_ord(tail(ks), nth(1, r), nth(0, r))
        else:
            return xa_air_r2ss_flush_ord(tail(ks), pm, acc)

# local
def xa_air_r2ss_blks(blocks: list[Any], b: int, nb: int, sub_m, acc, chg):
    if (b >= nb):
        return [xa_air_list_to_vec(reverse(acc)), sub_m, chg]
    else:
        blk = al_vec_ref(blocks, b)
        iv = xa_air_blk_insts(blk)
        ni = al_len(iv)
        if (xa_air_r2ss_count_sels(iv, 0, ni, 0) < 3):
            return xa_air_r2ss_blks(blocks, al_wrap((b + 1)), nb, sub_m, cons(blk, acc), chg)
        else:
            cr = xa_air_r2ss_cse_sel(iv, 0, ni, {}, {}, None, None)
            sr = xa_air_r2ss_sink_scan(nth(0, cr), 0, al_len(nth(0, cr)), {}, None, None, None)
            bchg = al_or(nth(2, cr), lambda: tail(sr))
            nblk = (
                xa_air_mk_blk(
                    b,
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    head(sr),
                    xa_air_blk_term(blk),
                    xa_air_blk_attrs(blk)
                )
                if al_truthy(bchg)
                else blk
            )
            sm1 = (
                sub_m
                if al_num_eq(al_len(nth(1, cr)), 0)
                else xa_air_r2m_merge_map(map_keys(nth(1, cr)), nth(1, cr), sub_m)
            )
            return xa_air_r2ss_blks(blocks, al_wrap((b + 1)), nb, sm1, cons(nblk, acc), (chg if al_truthy(chg) else bchg))

# Runs typed-vector/counted-loop cleanups, R2 raw-i64 vector unboxing, GC-safe GVN, and `l.select` CSE + sinking.
def xa_air_opt_r2_sched_sel_fn(fn):
    fnu = xa_air_opt_r2_unbox_i64_fn(xa_air_opt_r2_tvec_clean_fn(fn))
    fn0 = xa_air_opt_r2_gvn_fn(fnu)
    if ((not al_truthy(xa_air_opt_loop_enabled_p(fn0))) or
        al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn0), "ffi-export"))):
        return fn0
    else:
        blocks = xa_air_fn_blocks(fn0)
        nb = al_len(blocks)
        r = xa_air_r2ss_blks(blocks, 0, nb, {}, None, None)
        if (not al_truthy(nth(2, r))):
            return fn0
        else:
            blks1 = nth(0, r)
            sm = nth(1, r)
            if ((al_len(sm) > 0) and (not al_truthy(xa_air_r2u_facts_clean_p(fn0, blocks, sm)))):
                return fn0
            else:
                blks2 = (blks1 if al_num_eq(al_len(sm), 0) else xa_air_opt_apply_subst_blks(blks1, 0, nb, sm, None))
                return xa_air_opt_rebuild_fn(fn0, blks2)

# Entry-invariant branch unswitching for compact (`nb <= 24`) self-recursive functions.
# local
def xa_air_r2us_find_pred(blocks: list[Any], b: int, nb: int, b0_defs, cnt_m, best):
    if (b >= nb):
        return best
    else:
        iv = xa_air_blk_insts(al_vec_ref(blocks, b))
        r = xa_air_r2us_scan_insts(iv, 0, al_len(iv), b0_defs, cnt_m, best)
        return xa_air_r2us_find_pred(blocks, al_wrap((b + 1)), nb, b0_defs, head(r), tail(r))

# local
def xa_air_r2us_scan_insts(insts: list[Any], i: int, n: int, b0_defs, cnt_m, best):
    if (i >= n):
        return cons(cnt_m, best)
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        ok = (
            (
                (
                    (
                        (
                            xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_)))
                            if al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i"))
                            else None
                        )
                        if (xa_air_v_op_arg1(nth(0, as_)) in b0_defs)
                        else None
                    )
                    if al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var"))
                    else None
                )
                if al_num_eq(xa_list_len(as_), 2)
                else None
            )
            if (al_equal(op, "l.ge") or al_equal(op, "l.eq"))
            else None
        )
        if (not al_truthy(ok)):
            return xa_air_r2us_scan_insts(insts, al_wrap((i + 1)), n, b0_defs, cnt_m, best)
        else:
            k = (op + (":" + (xa_air_v_op_arg1(nth(0, as_)) + (":" + number_to_string(xa_air_v_op_arg1(nth(1, as_)))))))
            nc = (lambda o: (1 if (o is None) else al_wrap((o + 1))))(cnt_m.get(k))
            nbest = (
                [nc, op, xa_air_v_op_arg1(nth(0, as_)), xa_air_v_op_arg1(nth(1, as_))]
                if ((nc >= 2) and ((best is None) or (nc > nth(0, best))))
                else best
            )
            return xa_air_r2us_scan_insts(insts, al_wrap((i + 1)), n, b0_defs, map_put(cnt_m, k, nc), nbest)

# local
def xa_air_r2us_has_selfcall(blocks: list[Any], b: int, nb: int, fname):
    if (b >= nb):
        return None
    else:
        iv = xa_air_blk_insts(al_vec_ref(blocks, b))
        n = al_len(iv)
        if al_truthy(xa_air_r2us_sc_insts(iv, 0, n, fname)):
            return True
        else:
            return xa_air_r2us_has_selfcall(blocks, al_wrap((b + 1)), nb, fname)

# local
def xa_air_r2us_sc_insts(insts: list[Any], i: int, n: int, fname):
    if (i >= n):
        return None
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        if ((al_equal(op, "call") or al_equal(op, "call.u")) and
            pairp(as_) and
            al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")) and
            al_equal(str(xa_air_v_op_arg1(head(as_))), fname)):
            return True
        else:
            return xa_air_r2us_sc_insts(insts, al_wrap((i + 1)), n, fname)

# local
def xa_air_r2us_fold_insts(insts: list[Any], i: int, n: int, pop, pvar, pval: int, truth: int, acc):
    if (i >= n):
        return xa_air_list_to_vec(reverse(acc))
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        ds = xa_air_inst_dsts(ins)
        hit = (
            al_equal(op, pop) and
            (
                pairp(ds) and
                (
                    al_bool((tail(ds) is None)) and
                    (
                        al_bool(al_num_eq(xa_list_len(as_), 2)) and
                        (
                            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
                            (
                                al_equal(xa_air_v_op_arg1(nth(0, as_)), pvar) and
                                (
                                    al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
                                    al_equal(xa_air_v_op_arg1(nth(1, as_)), pval)
                                )
                            )
                        )
                    )
                )
            )
        )
        nins = (
            xa_air_mk_inst(
                ds,
                "l.eq",
                (
                    [[sym("imm-i"), 0], [sym("imm-i"), 0]]
                    if al_num_eq(truth, 1)
                    else [[sym("imm-i"), 0], [sym("imm-i"), 1]]
                ),
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            )
            if al_truthy(hit)
            else ins
        )
        return xa_air_r2us_fold_insts(insts, al_wrap((i + 1)), n, pop, pvar, pval, truth, cons(nins, acc))

# local
def xa_air_r2us_clone_rest(blocks: list[Any], b: int, nb: int, vren, bset_n, sfx, pop, pvar, pval: int, acc):
    if (b >= nb):
        return reverse(acc)
    else:
        blk = al_vec_ref(blocks, b)
        bn = (str(xa_air_blk_name(blk)) + sfx)
        nps = xa_air_r2u_ren_dsts(xa_air_blk_params(blk), vren, None)
        is0 = xa_air_r2us_fold_insts(xa_air_blk_insts(blk), 0, al_len(xa_air_blk_insts(blk)), pop, pvar, pval, 1, None)
        nis = xa_air_r2u_ren_insts(is0, 0, al_len(is0), vren, bset_n, "", "", sfx, None)
        tm = xa_air_blk_term(blk)
        ntm = (
            None
            if (tm is None)
            else xa_air_mk_term(
                xa_air_term_op(tm),
                xa_air_r2u_ren_ops(xa_air_term_args(tm), vren, bset_n, "", "", sfx, None),
                xa_air_term_src(tm),
                xa_air_term_attrs(tm)
            )
        )
        return xa_air_r2us_clone_rest(blocks, al_wrap((b + 1)), nb, vren, bset_n, sfx, pop, pvar, pval, cons(xa_air_mk_blk(-1, bn, nps, nis, ntm, xa_air_blk_attrs(blk)), acc))

# local
def xa_air_r2us_fold_false(blocks: list[Any], b: int, nb: int, pop, pvar, pval: int, acc):
    if (b >= nb):
        return reverse(acc)
    else:
        blk = al_vec_ref(blocks, b)
        nis = xa_air_r2us_fold_insts(xa_air_blk_insts(blk), 0, al_len(xa_air_blk_insts(blk)), pop, pvar, pval, 0, None)
        return xa_air_r2us_fold_false(blocks, al_wrap((b + 1)), nb, pop, pvar, pval, cons(
            xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                nis,
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            ),
            acc
        ))

# local
def xa_air_r2us_dset(blocks: list[Any], b: int, nb: int, dset, bset_n):
    if (b >= nb):
        return cons(dset, bset_n)
    else:
        blk = al_vec_ref(blocks, b)
        iv = xa_air_blk_insts(blk)
        d1 = xa_air_opt_loop_dset(xa_air_blk_params(blk), xa_air_opt_loop_dset_insts(iv, 0, al_len(iv), dset))
        return xa_air_r2us_dset(blocks, al_wrap((b + 1)), nb, d1, map_put(bset_n, str(xa_air_blk_name(blk)), True))

# Check whether `pvar` is `i64` and (`pop == "l.eq"` or `pop == "l.ge"` with `(range _ hi)` where `pval == hi * 8`),
# proving `pvar == pval` identically on the true arm!
# local
def xa_air_r2us_exact_const_p(pop, pvar, pval: int, b0, vt):
    return (
        (True if al_equal(pop, "l.eq") else ((
            lambda iv:
                (lambda n: xa_air_r2us_hi_match_p(iv, 0, n, pvar, pval, vt))(al_len(iv))
        )(xa_air_blk_insts(b0)) if al_equal(pop, "l.ge") else None))
        if al_equal(str(xa_air_v_val_type(pvar, vt)), "i64")
        else None
    )

# local
def xa_air_r2us_hi_match_p(insts: list[Any], i: int, n: int, pvar, pval: int, vt):
    if (i >= n):
        return None
    else:
        ins = al_vec_ref(insts, i)
        ds = xa_air_inst_dsts(ins)
        as_ = xa_air_inst_args(ins)
        if (pairp(ds) and
            (tail(ds) is None) and
            al_equal(xa_air_v_dst_name(head(ds)), pvar) and
            al_equal(str(xa_air_inst_op(ins)), "l.val.bits") and
            pairp(as_) and
            al_eq(xa_air_v_op_tag(head(as_)), sym("var"))):
            fs = xa_air_v_val_facts(xa_air_v_op_arg1(head(as_)), vt)
            rg = (xa_air_opt_bw_range_fact(fs) if al_truthy(xa_air_opt_tags_has_p(fs, "fix")) else None)
            return (
                (al_equal((tail(rg) * 8), pval) if al_truthy(xa_air_s3_fixnum_p(tail(rg))) else None)
                if (not (rg is None))
                else None
            )
        else:
            return xa_air_r2us_hi_match_p(insts, al_wrap((i + 1)), n, pvar, pval, vt)

# Also propagate `pvar == pval` through pure `b0` derived defs (`l.sar pvar 3`, `l.add pvar k`, `l.sub pvar k`) on the true arm!
# local
def xa_air_r2us_b0_const_map(insts: list[Any], i: int, n: int, sm):
    if (i >= n):
        return sm
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        ds = xa_air_inst_dsts(ins)
        as_ = xa_air_inst_args(ins)
        one = (
            pairp(ds) and
            (
                al_bool((tail(ds) is None)) and
                (
                    al_bool(al_num_eq(xa_list_len(as_), 2)) and
                    (al_bool((xa_air_inst_facts(ins) is None)) and al_bool((xa_air_inst_attrs(ins) is None)))
                )
            )
        )
        dn = (xa_air_v_dst_name(head(ds)) if al_truthy(one) else "")
        a0 = (
            (
                lambda o:
                    (xa_air_v_op_arg1(o) if al_eq(xa_air_v_op_tag(o), sym("imm-i")) else (xa_air_v_op_arg1(sm.get(xa_air_v_op_arg1(o))) if (al_eq(xa_air_v_op_tag(o), sym("var")) and (xa_air_v_op_arg1(o) in sm)) else None))
            )(nth(0, as_))
            if al_truthy(one)
            else None
        )
        a1 = (
            (
                lambda o:
                    (xa_air_v_op_arg1(o) if al_eq(xa_air_v_op_tag(o), sym("imm-i")) else (xa_air_v_op_arg1(sm.get(xa_air_v_op_arg1(o))) if (al_eq(xa_air_v_op_tag(o), sym("var")) and (xa_air_v_op_arg1(o) in sm)) else None))
            )(nth(1, as_))
            if al_truthy(one)
            else None
        )
        kv = (None if ((a0 is None) or
            (a1 is None) or
            (not al_truthy(xa_air_s3_fixnum_p(a0))) or
            (not al_truthy(xa_air_s3_fixnum_p(a1)))) else (xa_air_dp_sar_exact(a0, a1) if (al_equal(op, "l.sar") and (a1 >= 0) and (a1 <= 30)) else ((a0 + a1) if (al_equal(op, "l.add") and
            (a0 >= -1000000000) and
            (a0 <= 1000000000) and
            (a1 >= -1000000000) and
            (a1 <= 1000000000)) else ((a0 - a1) if (al_equal(op, "l.sub") and
            (a0 >= -1000000000) and
            (a0 <= 1000000000) and
            (a1 >= -1000000000) and
            (a1 <= 1000000000)) else None))))
        return xa_air_r2us_b0_const_map(insts, al_wrap((i + 1)), n, (sm if (kv is None) else map_put(sm, dn, [sym("imm-i"), kv])))

# local
def xa_air_r2us_sub_blks(blks, sm, acc):
    if (blks is None):
        return reverse(acc)
    else:
        blk = head(blks)
        iv = xa_air_blk_insts(blk)
        tm = xa_air_blk_term(blk)
        ni = xa_air_r2rl_sub_insts(iv, sm)
        nt = (
            None
            if (tm is None)
            else xa_air_mk_term(
                xa_air_term_op(tm),
                xa_air_opt_subst_ops(xa_air_term_args(tm), sm, None),
                xa_air_term_src(tm),
                xa_air_term_attrs(tm)
            )
        )
        return xa_air_r2us_sub_blks(tail(blks), sm, cons(
            xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                ni,
                nt,
                xa_air_blk_attrs(blk)
            ),
            acc
        ))

# Allow `nb <= 96` when the folded true arm eliminates self-calls and stays compact (`nb1 <= nb + 32`, e.g. `c == 7` frameless leaf!).
def xa_air_opt_r2_unswitch_leaf_fn(fn):
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    at = xa_air_fn_attrs(fn)
    if ((not al_truthy(xa_air_opt_loop_enabled_p(fn))) or
        al_truthy(xa_air_v_has_attr_p(at, "opt-size")) or
        al_truthy(xa_air_v_has_attr_p(at, "wproof-body")) or
        (nb < 4) or
        (nb > 96) or
        al_truthy(xa_air_opt_has_handler_p(blocks, 0, nb)) or
        (not al_truthy(xa_air_r2us_has_selfcall(blocks, 1, nb, str(xa_air_fn_name(fn)))))):
        return fn
    else:
        b0 = blocks[0]
        tm0 = xa_air_blk_term(b0)
        top0 = ("" if (tm0 is None) else str(xa_air_term_op(tm0)))
        if ((not (al_equal(top0, "jump") or al_equal(top0, "br"))) or
            (not (xa_air_term_attrs(tm0) is None)) or
            al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(b0), "loop-header"))):
            return fn
        else:
            b0_defs = xa_air_opt_loop_dset(
                xa_air_blk_params(b0),
                xa_air_opt_loop_dset_insts(xa_air_blk_insts(b0), 0, al_len(xa_air_blk_insts(b0)), {})
            )
            best = xa_air_r2us_find_pred(blocks, 1, nb, b0_defs, {}, None)
            if (best is None):
                return fn
            else:
                pop = nth(1, best)
                pvar = nth(2, best)
                pval = nth(3, best)
                vt = xa_air_fn_valtbl(fn)
                bi = xa_air_fn_blkidx(fn)
                cnm = xa_air_opt_loop_fresh_blk("_r2us_c", "", 0, vt, {})
                b0f_nm = xa_air_opt_loop_fresh_blk("us_f0_", "", 0, bi, {})
                b0t_nm = xa_air_opt_loop_fresh_blk("us_t0_", "", 0, bi, map_put({}, b0f_nm, True))
                db = xa_air_r2us_dset(blocks, 1, nb, {}, {})
                bset_n = tail(db)
                tsm = (
                    xa_air_r2us_b0_const_map(xa_air_blk_insts(b0), 0, al_len(xa_air_blk_insts(b0)), map_put({}, pvar, [sym("imm-i"), pval]))
                    if al_truthy(xa_air_r2us_exact_const_p(pop, pvar, pval, b0, vt))
                    else {}
                )
                if (not al_truthy(xa_air_r2u_facts_clean_p(fn, blocks, xa_air_r2m_merge_map(map_keys(tsm), tsm, head(db))))):
                    return fn
                else:
                    vt1 = map_put(vt, cnm, True)
                    bi1 = map_put(map_put(bi, b0f_nm, True), b0t_nm, True)
                    sfx = xa_air_r2_pick_sfx("_ust", map_keys(head(db)), map_keys(bset_n), vt1, bi1, 0)
                    vren = xa_air_r2u_build_vren(map_keys(head(db)), sfx, {})
                    b0_is = xa_air_list_to_vec(
                        xa_append_fast(
                            reverse(xa_air_opt_gvn_prefix(xa_air_blk_insts(b0), 0, al_len(xa_air_blk_insts(b0)), None)),
                            [xa_air_mk_inst([[cnm, "b1"]], pop, [[sym("var"), pvar], [sym("imm-i"), pval]], None, None, None)]
                        )
                    )
                    f_blks = xa_air_r2us_fold_false(blocks, 1, nb, pop, pvar, pval, None)
                    t_blks0 = xa_air_r2us_clone_rest(blocks, 1, nb, vren, bset_n, sfx, pop, pvar, pval, None)
                    t_blks = (xa_air_r2us_sub_blks(t_blks0, tsm, None) if (al_len(tsm) > 0) else t_blks0)
                    all_blks = (
                        (
                            lambda t_ref:
                                (
                                    lambda t_ref_cl:
                                        (
                                            lambda nb0:
                                                cons(nb0, xa_append_fast(f_blks, t_blks))
                                        )(xa_air_mk_blk(
                                                0,
                                                xa_air_blk_name(b0),
                                                xa_air_blk_params(b0),
                                                b0_is,
                                                xa_air_mk_term("br", [[sym("var"), cnm], t_ref_cl, t_ref], xa_air_term_src(tm0), None),
                                                xa_air_blk_attrs(b0)
                                            ))
                                )([sym("blk-ref"), (str(xa_air_v_op_arg1(t_ref)) + sfx), nth(2, t_ref)])
                        )(head(xa_air_term_args(tm0)))
                        if al_equal(top0, "jump")
                        else (
                            lambda nb0:
                                (
                                    lambda b0f:
                                        (
                                            lambda b0t:
                                                cons(nb0, cons(b0f, cons(b0t, xa_append_fast(f_blks, t_blks))))
                                        )(xa_air_mk_blk(
                                                -1,
                                                b0t_nm,
                                                None,
                                                xa_air_list_to_vec(None),
                                                xa_air_mk_term(
                                                    "br",
                                                    xa_air_r2u_ren_ops(xa_air_term_args(tm0), vren, bset_n, "", "", sfx, None),
                                                    xa_air_term_src(tm0),
                                                    None
                                                ),
                                                None
                                            ))
                                )(xa_air_mk_blk(-1, b0f_nm, None, xa_air_list_to_vec(None), tm0, None))
                        )(xa_air_mk_blk(
                                0,
                                xa_air_blk_name(b0),
                                xa_air_blk_params(b0),
                                b0_is,
                                xa_air_mk_term(
                                    "br",
                                    [[sym("var"), cnm], [sym("blk-ref"), b0t_nm, None], [sym("blk-ref"), b0f_nm, None]],
                                    xa_air_term_src(tm0),
                                    None
                                ),
                                xa_air_blk_attrs(b0)
                            ))
                    )
                    f1 = xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn, xa_air_list_to_vec(all_blks)))
                    if ((al_len(xa_air_fn_blocks(f1)) <= al_wrap((nb + 32))) and
                        (xa_air_r2us_count_calls(xa_air_fn_blocks(f1), 0, al_len(xa_air_fn_blocks(f1)), str(xa_air_fn_name(fn)), 0) <= xa_air_r2us_count_calls(blocks, 0, nb, str(xa_air_fn_name(fn)), 0))):
                        return f1
                    else:
                        return fn

# Correlated-branch jump threading across 0/1-param `(l.eq x K)` join blocks (stops at handlers & `inst-tgts`).
# local
def xa_air_r2jt_facts(b: int, blocks, idom, pred_cnt, def_m, inst_tgts, eq_m, ne_m, fuel: int):
    if ((b <= 0) or
        (fuel <= 0) or
        al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, b)), "handler")) or
        (str(xa_air_blk_name(al_vec_ref(blocks, b))) in inst_tgts)):
        return cons(eq_m, ne_m)
    else:
        p = idom.get(b)
        if ((p is None) or al_num_eq(p, b)):
            return cons(eq_m, ne_m)
        else:
            pblk = al_vec_ref(blocks, p)
            bnm = str(xa_air_blk_name(al_vec_ref(blocks, b)))
            tm = xa_air_blk_term(pblk)
            tas = (
                xa_air_term_args(tm)
                if (al_equal(pred_cnt.get(b), 1) and
                    (not (tm is None)) and
                    al_equal(str(xa_air_term_op(tm)), "br"))
                else None
            )
            ok = (
                al_bool((xa_list_len(tas) >= 3)) and
                (
                    al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")) and
                    (
                        al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) and
                        (
                            al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref")) and
                            al_bool((not al_equal(str(xa_air_v_op_arg1(nth(1, tas))), str(xa_air_v_op_arg1(nth(2, tas))))))
                        )
                    )
                )
            )
            is_t = (al_equal(str(xa_air_v_op_arg1(nth(1, tas))), bnm) if al_truthy(ok) else None)
            is_f = (al_equal(str(xa_air_v_op_arg1(nth(2, tas))), bnm) if al_truthy(ok) else None)
            ci = (def_m.get(xa_air_v_op_arg1(nth(0, tas))) if (al_truthy(is_t) or al_truthy(is_f)) else None)
            cop = ("" if (ci is None) else str(xa_air_inst_op(ci)))
            cas = (None if (ci is None) else xa_air_inst_args(ci))
            ceq = (
                (
                    (
                        (
                            xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, cas)))
                            if al_eq(xa_air_v_op_tag(nth(1, cas)), sym("imm-i"))
                            else None
                        )
                        if al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var"))
                        else None
                    )
                    if al_num_eq(xa_list_len(cas), 2)
                    else None
                )
                if (al_equal(cop, "l.eq") or al_equal(cop, "l.ne"))
                else None
            )
            vn = (xa_air_v_op_arg1(nth(0, cas)) if al_truthy(ceq) else None)
            kv = (xa_air_v_op_arg1(nth(1, cas)) if al_truthy(ceq) else 0)
            holds_eq = (
                al_or(
                    (al_equal(cop, "l.eq") if al_truthy(is_t) else None),
                    lambda: (al_equal(cop, "l.ne") if al_truthy(is_f) else None)
                )
                if al_truthy(ceq)
                else None
            )
            holds_ne = (
                al_or(
                    (al_equal(cop, "l.eq") if al_truthy(is_f) else None),
                    lambda: (al_equal(cop, "l.ne") if al_truthy(is_t) else None)
                )
                if al_truthy(ceq)
                else None
            )
            em1 = (map_put(eq_m, vn, kv) if (al_truthy(holds_eq) and (not (vn in eq_m))) else eq_m)
            nm1 = (map_put(ne_m, (vn + (":" + number_to_string(kv))), True) if al_truthy(holds_ne) else ne_m)
            return xa_air_r2jt_facts(p, blocks, idom, pred_cnt, def_m, inst_tgts, em1, nm1, al_wrap((fuel - 1)))

# Match a 1-instruction `(l.eq x (i K))` + `br` join block `J` (0/1 param; no `inst-tgts`, no `term-attrs`, no facts/escape).
# local
def xa_air_r2jt_match_join(fn, jblk, jid: int, blocks, nb: int, inst_tgts):
    iv = xa_air_blk_insts(jblk)
    tm = xa_air_blk_term(jblk)
    jat = xa_air_blk_attrs(jblk)
    jps = xa_air_blk_params(jblk)
    if ((not al_num_eq(al_len(iv), 1)) or
        (tm is None) or
        (not al_equal(str(xa_air_term_op(tm)), "br")) or
        (not (xa_air_term_attrs(tm) is None)) or
        (str(xa_air_blk_name(jblk)) in inst_tgts) or
        al_truthy(xa_air_v_has_attr_p(jat, "handler")) or
        al_truthy(xa_air_v_has_attr_p(jat, "loop-header")) or
        (pairp(jps) and pairp(tail(jps)))):
        return None
    else:
        ci = iv[0]
        ds = xa_air_inst_dsts(ci)
        cas = xa_air_inst_args(ci)
        tas = xa_air_term_args(tm)
        p0 = (xa_air_v_param_name(head(jps)) if pairp(jps) else None)
        cd = (xa_air_v_dst_name(head(ds)) if (pairp(ds) and (tail(ds) is None)) else None)
        esc_d = ({} if (cd is None) else (map_put({}, cd, True) if (p0 is None) else map_put(map_put({}, p0, True), cd, True)))
        p0_ok = (
            (
                (
                    (
                        (
                            xa_air_r2u_facts_clean_p(fn, blocks, esc_d)
                            if al_truthy(xa_air_r2u_no_esc(blocks, 0, nb, map_put({}, jid, True), esc_d))
                            else None
                        )
                        if ((p0 is None) or
                            (not al_equal(p0, (
                                xa_air_v_op_arg1(nth(0, cas))
                                if (pairp(cas) and al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var")))
                                else ""
                            ))))
                        else None
                    )
                    if al_truthy(xa_air_r2jt_attrs_ok_p(xa_air_inst_attrs(ci)))
                    else None
                )
                if (xa_air_inst_facts(ci) is None)
                else None
            )
            if (not (cd is None))
            else None
        )
        if (al_truthy(p0_ok) and
            al_equal(str(xa_air_inst_op(ci)), "l.eq") and
            al_num_eq(xa_list_len(cas), 2) and
            al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(1, cas)), sym("imm-i")) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, cas)))) and
            (xa_list_len(tas) >= 3) and
            al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(0, tas)), cd) and
            al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) and
            al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref")) and
            al_truthy(xa_air_r2u_no_esc_ops(nth(2, nth(1, tas)), map_put({}, cd, True))) and
            al_truthy(xa_air_r2u_no_esc_ops(nth(2, nth(2, tas)), map_put({}, cd, True)))):
            return [xa_air_v_op_arg1(nth(0, cas)), xa_air_v_op_arg1(nth(1, cas)), nth(1, tas), nth(2, tas), p0]
        else:
            return None

# local
def xa_air_r2jt_tgt_ok_p(bref, blkidx, blocks, inst_tgts):
    nm = str(xa_air_v_op_arg1(bref))
    sid = blkidx.get(nm)
    return (
        (
            (
                lambda sat:
                    (
                        al_bool((not al_truthy(xa_air_v_has_attr_p(sat, "handler")))) and
                        al_bool((not al_truthy(xa_air_v_has_attr_p(sat, "loop-header"))))
                    )
            )(xa_air_blk_attrs(al_vec_ref(blocks, sid)))
            if (not (nm in inst_tgts))
            else None
        )
        if (not (sid is None))
        else None
    )

# local
def xa_air_r2jt_scan(fn, blocks: list[Any], b: int, nb: int, blkidx, idom, pred_cnt, def_m, inst_tgts, acc, chg):
    if (b >= nb):
        return cons((xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else blocks), chg)
    else:
        blk = al_vec_ref(blocks, b)
        tm = xa_air_blk_term(blk)
        if ((tm is None) or
            (not al_equal(str(xa_air_term_op(tm)), "jump")) or
            (not (xa_air_term_attrs(tm) is None))):
            return xa_air_r2jt_scan(fn, blocks, al_wrap((b + 1)), nb, blkidx, idom, pred_cnt, def_m, inst_tgts, cons(blk, acc), chg)
        else:
            bref = head(xa_air_term_args(tm))
            jid = blkidx.get(str(xa_air_v_op_arg1(bref)))
            mj = (
                xa_air_r2jt_match_join(fn, al_vec_ref(blocks, jid), jid, blocks, nb, inst_tgts)
                if ((not (jid is None)) and (not al_num_eq(jid, b)))
                else None
            )
            if (mj is None):
                return xa_air_r2jt_scan(fn, blocks, al_wrap((b + 1)), nb, blkidx, idom, pred_cnt, def_m, inst_tgts, cons(blk, acc), chg)
            else:
                fs = xa_air_r2jt_facts(b, blocks, idom, pred_cnt, def_m, inst_tgts, {}, {}, 24)
                eq_v = head(fs).get(nth(0, mj))
                is_t = (al_bool((not (eq_v is None))) and al_equal(eq_v, nth(1, mj)))
                is_f = (
                    (al_bool((not (eq_v is None))) and al_bool((not al_equal(eq_v, nth(1, mj))))) or
                    al_bool(((nth(0, mj) + (":" + number_to_string(nth(1, mj)))) in tail(fs)))
                )
                raw_ref = (nth(2, mj) if al_truthy(is_t) else nth(3, mj))
                if ((not (al_truthy(is_t) or al_truthy(is_f))) or
                    (not al_truthy(xa_air_r2jt_tgt_ok_p(raw_ref, blkidx, blocks, inst_tgts)))):
                    return xa_air_r2jt_scan(fn, blocks, al_wrap((b + 1)), nb, blkidx, idom, pred_cnt, def_m, inst_tgts, cons(blk, acc), chg)
                else:
                    p0 = nth(4, mj)
                    jargs = nth(2, bref)
                    new_ref = (
                        head(xa_air_opt_subst_ops([raw_ref], map_put({}, p0, head(jargs)), None))
                        if ((not (p0 is None)) and pairp(jargs))
                        else raw_ref
                    )
                    nbk = xa_air_mk_blk(
                        b,
                        xa_air_blk_name(blk),
                        xa_air_blk_params(blk),
                        xa_air_blk_insts(blk),
                        xa_air_mk_term("jump", [new_ref], xa_air_term_src(tm), None),
                        xa_air_blk_attrs(blk)
                    )
                    return xa_air_r2jt_scan(fn, blocks, al_wrap((b + 1)), nb, blkidx, idom, pred_cnt, def_m, inst_tgts, cons(nbk, acc), True)

# local
def xa_air_r2jt_rounds(fn, rem: int):
    if (rem <= 0):
        return fn
    else:
        blocks = xa_air_fn_blocks(fn)
        nb = al_len(blocks)
        if (nb < 4):
            return fn
        else:
            bi = xa_air_fn_blkidx(fn)
            idom = nth(2, xa_air_opt_blks_pri(blocks, bi))
            pred_cnt = xa_air_opt_l_dp_pred_counts(blocks, 0, nb, bi, {})
            def_m = nth(0, xa_air_r1_scan_blks(blocks, 0, nb, {}, {}, {}, {}))
            inst_tgts = xa_air_dbp_inst_tgts_blks(blocks, 0, nb, {})
            r = xa_air_r2jt_scan(fn, blocks, 0, nb, bi, idom, pred_cnt, def_m, inst_tgts, None, None)
            if (not al_truthy(tail(r))):
                return fn
            else:
                return xa_air_r2jt_rounds(xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn, head(r))), al_wrap((rem - 1)))

def xa_air_opt_r2_jthread_fn(fn):
    if (not al_truthy(xa_air_opt_loop_enabled_p(fn))):
        return fn
    else:
        return xa_air_r2jt_rounds(fn, 4)

# local
def xa_air_r2us_count_calls(blocks: list[Any], b: int, nb: int, fname, acc: int) -> int:
    if (b >= nb):
        return acc
    else:
        return xa_air_r2us_count_calls(blocks, al_wrap((b + 1)), nb, fname, xa_air_r2us_cc_insts(xa_air_blk_insts(al_vec_ref(blocks, b)), 0, al_len(xa_air_blk_insts(al_vec_ref(blocks, b))), fname, acc))

# local
def xa_air_r2us_cc_insts(insts: list[Any], i: int, n: int, fname, acc: int) -> int:
    if (i >= n):
        return acc
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        hit = (
            (al_equal(op, "call") or al_equal(op, "call.u")) and
            (
                pairp(as_) and
                (
                    al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")) and
                    al_equal(str(xa_air_v_op_arg1(head(as_))), fname)
                )
            )
        )
        return xa_air_r2us_cc_insts(insts, al_wrap((i + 1)), n, fname, (al_wrap((acc + 1)) if al_truthy(hit) else acc))

# W2B-2: Preheader-guarded 4x unrolling of tight strided single-store `nogc` inner loops
# (`for (k = k0; k <= lim; k += step) buf[k] = val;`) -> 4 stores per branch + 0..3 cleanup tail.
# local
def xa_air_r2s2_find(fn, blocks: list[Any], b: int, nb: int, blkidx, preds_m, idom, inst_tgts):
    if (b >= nb):
        return None
    else:
        hblk = al_vec_ref(blocks, b)
        hnm = str(xa_air_blk_name(hblk))
        hat = xa_air_blk_attrs(hblk)
        ps = preds_m.get(b)
        hps = xa_air_blk_params(hblk)
        if ((not al_truthy(xa_air_v_has_attr_p(hat, "loop-header"))) or
            al_truthy(xa_air_v_has_attr_p(hat, "handler")) or
            (hnm in inst_tgts) or
            (not al_num_eq(xa_list_len(ps), 2))):
            return xa_air_r2s2_find(fn, blocks, al_wrap((b + 1)), nb, blkidx, preds_m, idom, inst_tgts)
        else:
            p0 = nth(0, ps)
            p1 = nth(1, ps)
            pre = (p1 if (al_truthy(xa_air_r1_dom_p(b, p0, idom, nb)) and
                (not al_truthy(xa_air_r1_dom_p(b, p1, idom, nb)))) else (p0 if (al_truthy(xa_air_r1_dom_p(b, p1, idom, nb)) and
                (not al_truthy(xa_air_r1_dom_p(b, p0, idom, nb)))) else -1))
            lat = (p1 if al_num_eq(pre, p0) else p0)
            pblk = (al_vec_ref(blocks, pre) if (pre >= 0) else None)
            lblk = (al_vec_ref(blocks, lat) if (pre >= 0) else None)
            ptm = (None if (pblk is None) else xa_air_blk_term(pblk))
            htm = xa_air_blk_term(hblk)
            his = xa_air_blk_insts(hblk)
            ltm = (None if (lblk is None) else xa_air_blk_term(lblk))
            lis = (None if (lblk is None) else xa_air_blk_insts(lblk))
            if ((pre < 0) or
                (ptm is None) or
                (not al_equal(str(xa_air_term_op(ptm)), "jump")) or
                (not (xa_air_term_attrs(ptm) is None)) or
                al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(pblk), "handler")) or
                (str(xa_air_blk_name(pblk)) in inst_tgts) or
                (htm is None) or
                (not al_equal(str(xa_air_term_op(htm)), "br")) or
                (not (xa_air_term_attrs(htm) is None)) or
                (not al_num_eq(al_len(his), 1)) or
                (ltm is None) or
                (not al_equal(str(xa_air_term_op(ltm)), "jump")) or
                (not (xa_air_term_attrs(ltm) is None)) or
                (not al_num_eq(al_len(lis), 2)) or
                al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(lblk), "handler")) or
                (str(xa_air_blk_name(lblk)) in inst_tgts) or
                (not al_num_eq(xa_list_len(hps), 2)) or
                (not al_equal(str(xa_air_v_param_type(nth(1, hps))), "i64")) or
                (not (xa_air_blk_params(lblk) is None))):
                return xa_air_r2s2_find(fn, blocks, al_wrap((b + 1)), nb, blkidx, preds_m, idom, inst_tgts)
            else:
                ci = his[0]
                cas = xa_air_inst_args(ci)
                htas = xa_air_term_args(htm)
                st_ins = lis[0]
                add_ins = lis[1]
                st_as = xa_air_inst_args(st_ins)
                add_as = xa_air_inst_args(add_ins)
                p0nm = xa_air_v_param_name(nth(0, hps))
                ivnm = xa_air_v_param_name(nth(1, hps))
                cds = xa_air_inst_dsts(ci)
                cdnm = (xa_air_v_dst_name(head(cds)) if (pairp(cds) and (tail(cds) is None)) else None)
                ltas = nth(2, head(xa_air_term_args(ltm)))
                ex_as = (
                    nth(2, nth(1, htas))
                    if ((xa_list_len(htas) >= 3) and al_eq(xa_air_v_op_tag(nth(1, htas)), sym("blk-ref")))
                    else None
                )
                st_ty = (
                    str(xa_air_v_op_arg1(nth(0, st_as)))
                    if (pairp(st_as) and al_eq(xa_air_v_op_tag(nth(0, st_as)), sym("imm-type")))
                    else ""
                )
                raw_st = (
                    al_equal(st_ty, "i8") or
                    (
                        al_equal(st_ty, "i16") or
                        (
                            al_equal(st_ty, "i32") or
                            (al_equal(st_ty, "i64") or (al_equal(st_ty, "f32") or al_equal(st_ty, "f64")))
                        )
                    )
                )
                ok = (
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
                                                                                                                                    (
                                                                                                                                        (
                                                                                                                                            (
                                                                                                                                                (
                                                                                                                                                    (
                                                                                                                                                        (
                                                                                                                                                            (
                                                                                                                                                                (
                                                                                                                                                                    (
                                                                                                                                                                        al_bool(al_num_eq(xa_list_len(ltas), 2)) and
                                                                                                                                                                        (
                                                                                                                                                                            al_eq(xa_air_v_op_tag(nth(0, ltas)), sym("var")) and
                                                                                                                                                                            (
                                                                                                                                                                                al_equal(xa_air_v_op_arg1(nth(0, ltas)), p0nm) and
                                                                                                                                                                                (
                                                                                                                                                                                    al_eq(xa_air_v_op_tag(nth(1, ltas)), sym("var")) and
                                                                                                                                                                                    al_equal(xa_air_v_op_arg1(nth(1, ltas)), xa_air_v_dst_name(head(xa_air_inst_dsts(add_ins))))
                                                                                                                                                                                )
                                                                                                                                                                            )
                                                                                                                                                                        )
                                                                                                                                                                    )
                                                                                                                                                                    if al_truthy((
                                                                                                                                                                        lambda anm:
                                                                                                                                                                            (
                                                                                                                                                                                lambda loc_d:
                                                                                                                                                                                    (
                                                                                                                                                                                        xa_air_r2u_facts_clean_p(fn, blocks, loc_d)
                                                                                                                                                                                        if al_truthy(xa_air_r2u_no_esc_ops([nth(3, st_as), nth(4, st_as), nth(5, st_as), nth(1, add_as)], loc_d))
                                                                                                                                                                                        else None
                                                                                                                                                                                    )
                                                                                                                                                                            )(map_put(map_put(map_put(map_put({}, p0nm, True), ivnm, True), cdnm, True), anm, True))
                                                                                                                                                                    )(xa_air_v_dst_name(head(xa_air_inst_dsts(add_ins)))))
                                                                                                                                                                    else None
                                                                                                                                                                )
                                                                                                                                                                if al_eq(xa_air_v_op_tag(nth(1, add_as)), sym("var"))
                                                                                                                                                                else None
                                                                                                                                                            )
                                                                                                                                                            if al_equal(xa_air_v_op_arg1(nth(0, add_as)), ivnm)
                                                                                                                                                            else None
                                                                                                                                                        )
                                                                                                                                                        if al_eq(xa_air_v_op_tag(nth(0, add_as)), sym("var"))
                                                                                                                                                        else None
                                                                                                                                                    )
                                                                                                                                                    if al_num_eq(xa_list_len(add_as), 2)
                                                                                                                                                    else None
                                                                                                                                                )
                                                                                                                                                if al_equal(str(xa_air_inst_op(add_ins)), "l.add")
                                                                                                                                                else None
                                                                                                                                            )
                                                                                                                                            if al_equal(xa_air_v_op_arg1(nth(2, st_as)), ivnm)
                                                                                                                                            else None
                                                                                                                                        )
                                                                                                                                        if al_eq(xa_air_v_op_tag(nth(2, st_as)), sym("var"))
                                                                                                                                        else None
                                                                                                                                    )
                                                                                                                                    if al_equal(xa_air_v_op_arg1(nth(1, st_as)), p0nm)
                                                                                                                                    else None
                                                                                                                                )
                                                                                                                                if al_eq(xa_air_v_op_tag(nth(1, st_as)), sym("var"))
                                                                                                                                else None
                                                                                                                            )
                                                                                                                            if (xa_air_inst_facts(st_ins) is None)
                                                                                                                            else None
                                                                                                                        )
                                                                                                                        if (xa_air_inst_attrs(st_ins) is None)
                                                                                                                        else None
                                                                                                                    )
                                                                                                                    if al_num_eq(xa_list_len(st_as), 6)
                                                                                                                    else None
                                                                                                                )
                                                                                                                if al_equal(str(xa_air_inst_op(st_ins)), "l.storex")
                                                                                                                else None
                                                                                                            )
                                                                                                            if al_truthy(xa_air_r2u_no_esc(
                                                                                                                blocks,
                                                                                                                0,
                                                                                                                nb,
                                                                                                                map_put(map_put({}, b, True), lat, True),
                                                                                                                map_put(map_put(map_put({}, p0nm, True), ivnm, True), cdnm, True)
                                                                                                            ))
                                                                                                            else None
                                                                                                        )
                                                                                                        if al_equal(blkidx.get(xa_air_v_op_arg1(nth(2, htas))), lat)
                                                                                                        else None
                                                                                                    )
                                                                                                    if al_eq(xa_air_v_op_tag(nth(2, htas)), sym("blk-ref"))
                                                                                                    else None
                                                                                                )
                                                                                                if al_equal(xa_air_v_op_arg1(head(ex_as)), p0nm)
                                                                                                else None
                                                                                            )
                                                                                            if al_eq(xa_air_v_op_tag(head(ex_as)), sym("var"))
                                                                                            else None
                                                                                        )
                                                                                        if (tail(ex_as) is None)
                                                                                        else None
                                                                                    )
                                                                                    if pairp(ex_as)
                                                                                    else None
                                                                                )
                                                                                if al_equal(xa_air_v_op_arg1(nth(0, htas)), cdnm)
                                                                                else None
                                                                            )
                                                                            if al_eq(xa_air_v_op_tag(nth(0, htas)), sym("var"))
                                                                            else None
                                                                        )
                                                                        if (xa_air_v_op_arg1(nth(1, cas)) <= 1000000000)
                                                                        else None
                                                                    )
                                                                    if (xa_air_v_op_arg1(nth(1, cas)) > 8)
                                                                    else None
                                                                )
                                                                if al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, cas))))
                                                                else None
                                                            )
                                                            if al_eq(xa_air_v_op_tag(nth(1, cas)), sym("imm-i"))
                                                            else None
                                                        )
                                                        if al_equal(xa_air_v_op_arg1(nth(0, cas)), ivnm)
                                                        else None
                                                    )
                                                    if al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var"))
                                                    else None
                                                )
                                                if al_truthy(xa_air_r2jt_attrs_ok_p(xa_air_inst_attrs(add_ins)))
                                                else None
                                            )
                                            if (xa_air_inst_facts(add_ins) is None)
                                            else None
                                        )
                                        if al_truthy(xa_air_r2jt_attrs_ok_p(xa_air_inst_attrs(ci)))
                                        else None
                                    )
                                    if (xa_air_inst_facts(ci) is None)
                                    else None
                                )
                                if al_num_eq(xa_list_len(cas), 2)
                                else None
                            )
                            if al_equal(str(xa_air_inst_op(ci)), "l.gt")
                            else None
                        )
                        if al_truthy(raw_st)
                        else None
                    )
                    if (not (cdnm is None))
                    else None
                )
                if al_truthy(ok):
                    return [b, pre, lat, xa_air_v_op_arg1(nth(1, cas)), xa_air_v_op_arg1(nth(1, add_as))]
                else:
                    return xa_air_r2s2_find(fn, blocks, al_wrap((b + 1)), nb, blkidx, preds_m, idom, inst_tgts)

def xa_air_opt_r2_unroll2_strided_fn(fn):
    if (not al_truthy(xa_air_opt_loop_enabled_p(fn))):
        return fn
    else:
        blocks = xa_air_fn_blocks(fn)
        nb = al_len(blocks)
        if (nb < 3):
            return fn
        else:
            bi = xa_air_fn_blkidx(fn)
            vt = xa_air_fn_valtbl(fn)
            idom = nth(2, xa_air_opt_blks_pri(blocks, bi))
            preds_m = xa_air_r2u_preds(blocks, 0, nb, bi, {})
            hit = xa_air_r2s2_find(fn, blocks, 1, nb, bi, preds_m, idom, xa_air_dbp_inst_tgts_blks(blocks, 0, nb, {}))
            if (hit is None):
                return fn
            else:
                hbid = nth(0, hit)
                pre = nth(1, hit)
                lat = nth(2, hit)
                lim = nth(3, hit)
                sv = nth(4, hit)
                hblk = al_vec_ref(blocks, hbid)
                hnm = str(xa_air_blk_name(hblk))
                pblk = al_vec_ref(blocks, pre)
                ptm = xa_air_blk_term(pblk)
                st_as = xa_air_inst_args((xa_air_blk_insts(al_vec_ref(blocks, lat)))[0])
                p0 = nth(0, xa_air_blk_params(hblk))
                p_args = nth(2, head(xa_air_term_args(ptm)))
                h4p_nm = xa_air_opt_loop_fresh_blk((hnm + "_s4p"), "", 0, bi, {})
                h4_nm = xa_air_opt_loop_fresh_blk((hnm + "_s4h"), "", 0, bi, map_put({}, h4p_nm, True))
                b4_nm = xa_air_opt_loop_fresh_blk(
                    (hnm + "_s4b"),
                    "",
                    0,
                    bi,
                    map_put(map_put({}, h4p_nm, True), h4_nm, True)
                )
                sm1 = xa_air_opt_loop_fresh_blk("_s4_m1", "", hbid, vt, {})
                sg = xa_air_opt_loop_fresh_blk("_s4_g", "", hbid, vt, map_put({}, sm1, True))
                s2 = xa_air_opt_loop_fresh_blk("_s4_s2", "", hbid, vt, map_put(map_put({}, sm1, True), sg, True))
                s3 = xa_air_opt_loop_fresh_blk(
                    "_s4_s3",
                    "",
                    hbid,
                    vt,
                    map_put(map_put(map_put({}, sm1, True), sg, True), s2, True)
                )
                s4 = xa_air_opt_loop_fresh_blk(
                    "_s4_s4",
                    "",
                    hbid,
                    vt,
                    map_put(map_put(map_put(map_put({}, sm1, True), sg, True), s2, True), s3, True)
                )
                lm3 = xa_air_opt_loop_fresh_blk(
                    "_s4_lm",
                    "",
                    hbid,
                    vt,
                    map_put(map_put(map_put(map_put(map_put({}, sm1, True), sg, True), s2, True), s3, True), s4, True)
                )
                tk0 = map_put(map_put(map_put(map_put(map_put(map_put({}, sm1, True), sg, True), s2, True), s3, True), s4, True), lm3, True)
                p0_4 = xa_air_opt_loop_fresh_blk("_s4_v", "", hbid, vt, tk0)
                k0 = xa_air_opt_loop_fresh_blk("_s4_k0", "", hbid, vt, map_put(tk0, p0_4, True))
                c4 = xa_air_opt_loop_fresh_blk("_s4_c", "", hbid, vt, map_put(map_put(tk0, p0_4, True), k0, True))
                k1 = xa_air_opt_loop_fresh_blk(
                    "_s4_k1",
                    "",
                    hbid,
                    vt,
                    map_put(map_put(map_put(tk0, p0_4, True), k0, True), c4, True)
                )
                k2 = xa_air_opt_loop_fresh_blk(
                    "_s4_k2",
                    "",
                    hbid,
                    vt,
                    map_put(map_put(map_put(map_put(tk0, p0_4, True), k0, True), c4, True), k1, True)
                )
                k3 = xa_air_opt_loop_fresh_blk(
                    "_s4_k3",
                    "",
                    hbid,
                    vt,
                    map_put(map_put(map_put(map_put(map_put(tk0, p0_4, True), k0, True), c4, True), k1, True), k2, True)
                )
                k4 = xa_air_opt_loop_fresh_blk(
                    "_s4_k4",
                    "",
                    hbid,
                    vt,
                    map_put(map_put(map_put(map_put(map_put(map_put(tk0, p0_4, True), k0, True), c4, True), k1, True), k2, True), k3, True)
                )
                maxs = (lim >> 2)
                h_ex = nth(1, xa_air_term_args(xa_air_blk_term(hblk)))
                ck0 = xa_air_opt_loop_fresh_blk(
                    "_s4_ck",
                    "",
                    hbid,
                    vt,
                    map_put(map_put(map_put(map_put(map_put(map_put(map_put(tk0, p0_4, True), k0, True), c4, True), k1, True), k2, True), k3, True), k4, True)
                )
                chk_nm = xa_air_opt_loop_fresh_blk(
                    (hnm + "_s4c"),
                    "",
                    0,
                    bi,
                    map_put(map_put(map_put({}, h4p_nm, True), h4_nm, True), b4_nm, True)
                )
                pis = xa_air_list_to_vec(
                    xa_append_fast(
                        reverse(xa_air_opt_gvn_prefix(xa_air_blk_insts(pblk), 0, al_len(xa_air_blk_insts(pblk)), None)),
                        [xa_air_mk_inst([[ck0, "b1"]], "l.gt", [nth(1, p_args), [sym("imm-i"), lim]], None, None, None)]
                    )
                )
                npblk = xa_air_mk_blk(
                    pre,
                    xa_air_blk_name(pblk),
                    xa_air_blk_params(pblk),
                    pis,
                    xa_air_mk_term(
                        "br",
                        [
                            [sym("var"), ck0],
                            [sym("blk-ref"), xa_air_v_op_arg1(h_ex), [nth(0, p_args)]],
                            [sym("blk-ref"), chk_nm, None]
                        ],
                        xa_air_term_src(ptm),
                        None
                    ),
                    xa_air_blk_attrs(pblk)
                )
                chk_blk = xa_air_mk_blk(
                    -1,
                    chk_nm,
                    None,
                    xa_air_list_to_vec(
                        [
                            xa_air_mk_inst([[sm1, "i64"]], "l.sub", [[sym("var"), sv], [sym("imm-i"), 1]], None, None, None),
                            xa_air_mk_inst([[sg, "b1"]], "l.ult", [[sym("var"), sm1], [sym("imm-i"), maxs]], None, None, None)
                        ]
                    ),
                    xa_air_mk_term(
                        "br",
                        [[sym("var"), sg], [sym("blk-ref"), h4p_nm, None], [sym("blk-ref"), hnm, p_args]],
                        None,
                        None
                    ),
                    None
                )
                h4p_blk = xa_air_mk_blk(
                    -1,
                    h4p_nm,
                    None,
                    xa_air_list_to_vec(
                        [
                            xa_air_mk_inst([[s2, "i64"]], "l.shl", [[sym("var"), sv], [sym("imm-i"), 1]], None, None, None),
                            xa_air_mk_inst([[s3, "i64"]], "l.add", [[sym("var"), s2], [sym("var"), sv]], None, None, None),
                            xa_air_mk_inst([[s4, "i64"]], "l.shl", [[sym("var"), sv], [sym("imm-i"), 2]], None, None, None),
                            xa_air_mk_inst([[lm3, "i64"]], "l.sub", [[sym("imm-i"), lim], [sym("var"), s3]], None, None, None)
                        ]
                    ),
                    xa_air_mk_term("jump", [[sym("blk-ref"), h4_nm, p_args]], None, None),
                    None
                )
                h4_blk = xa_air_mk_blk(
                    -1,
                    h4_nm,
                    [cons(p0_4, tail(p0)), [k0, "i64", None]],
                    xa_air_list_to_vec([xa_air_mk_inst([[c4, "b1"]], "l.gt", [[sym("var"), k0], [sym("var"), lm3]], None, None, None)]),
                    xa_air_mk_term(
                        "br",
                        [
                            [sym("var"), c4],
                            [sym("blk-ref"), hnm, [[sym("var"), p0_4], [sym("var"), k0]]],
                            [sym("blk-ref"), b4_nm, None]
                        ],
                        None,
                        None
                    ),
                    ["loop-header"]
                )
                b4_blk = xa_air_mk_blk(
                    -1,
                    b4_nm,
                    None,
                    xa_air_list_to_vec(
                        [
                            xa_air_mk_inst(
                                None,
                                "l.storex",
                                [nth(0, st_as), [sym("var"), p0_4], [sym("var"), k0], nth(3, st_as), nth(4, st_as), nth(5, st_as)],
                                None,
                                None,
                                None
                            ),
                            xa_air_mk_inst([[k1, "i64"]], "l.add", [[sym("var"), k0], [sym("var"), sv]], None, None, None),
                            xa_air_mk_inst(
                                None,
                                "l.storex",
                                [nth(0, st_as), [sym("var"), p0_4], [sym("var"), k1], nth(3, st_as), nth(4, st_as), nth(5, st_as)],
                                None,
                                None,
                                None
                            ),
                            xa_air_mk_inst([[k2, "i64"]], "l.add", [[sym("var"), k0], [sym("var"), s2]], None, None, None),
                            xa_air_mk_inst(
                                None,
                                "l.storex",
                                [nth(0, st_as), [sym("var"), p0_4], [sym("var"), k2], nth(3, st_as), nth(4, st_as), nth(5, st_as)],
                                None,
                                None,
                                None
                            ),
                            xa_air_mk_inst([[k3, "i64"]], "l.add", [[sym("var"), k0], [sym("var"), s3]], None, None, None),
                            xa_air_mk_inst(
                                None,
                                "l.storex",
                                [nth(0, st_as), [sym("var"), p0_4], [sym("var"), k3], nth(3, st_as), nth(4, st_as), nth(5, st_as)],
                                None,
                                None,
                                None
                            ),
                            xa_air_mk_inst([[k4, "i64"]], "l.add", [[sym("var"), k0], [sym("var"), s4]], None, None, None)
                        ]
                    ),
                    xa_air_mk_term(
                        "jump",
                        [[sym("blk-ref"), h4_nm, [[sym("var"), p0_4], [sym("var"), k4]]]],
                        None,
                        None
                    ),
                    None
                )
                blks1 = xa_air_r2_apply_edits(blocks, 0, nb, map_put({}, pre, npblk), None)
                return xa_air_opt_rebuild_fn(
                    fn,
                    xa_air_opt_l_append_blks(blks1, 0, nb, [chk_blk, h4p_blk, h4_blk, b4_blk], None)
                )

# W2B-1: Store-Seeded Bottom-Up 2-Lane `(vec f64 2)` SLP Vectorizer (zero false cross-field pairings).
# Step 1: Collect adjacent `f64` store seeds `(base, d) + (base, d+8)` and walk backwards through isomorphic
# `l.fadd`/`l.fsub`/`l.fmul` trees to exact `(base, o) + (base, o+8)` load pairs (`want-ld`: `p0|p1 -> t`).
# Step 2: Run the O(N) forward emitter ONLY on load pairs in `want-ld` (guaranteeing exact `(x,y)` & `(vx,vy)` pairing!).
# local
def xa_air_r2v_store_seeds(insts: list[Any], i: int, n: int, acc):
    if (al_wrap((i + 1)) >= n):
        return acc
    else:
        i0 = al_vec_ref(insts, i)
        i1 = al_vec_ref(insts, al_wrap((i + 1)))
        a0 = xa_air_inst_args(i0)
        a1 = xa_air_inst_args(i1)
        ok = (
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
                                                                    (
                                                                        al_bool(al_num_eq(al_wrap((xa_air_v_op_arg1(nth(2, a0)) + 8)), xa_air_v_op_arg1(nth(2, a1)))) and
                                                                        (
                                                                            al_bool((xa_air_inst_attrs(i0) is None)) and
                                                                            (
                                                                                al_bool((xa_air_inst_attrs(i1) is None)) and
                                                                                (
                                                                                    al_bool((xa_air_inst_facts(i0) is None)) and
                                                                                    (
                                                                                        al_bool((xa_air_inst_facts(i1) is None)) and
                                                                                        (
                                                                                            al_eq(xa_air_v_op_tag(nth(3, a0)), sym("var")) and
                                                                                            al_eq(xa_air_v_op_tag(nth(3, a1)), sym("var"))
                                                                                        )
                                                                                    )
                                                                                )
                                                                            )
                                                                        )
                                                                    )
                                                                    if al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(2, a1))))
                                                                    else None
                                                                )
                                                                if al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(2, a0))))
                                                                else None
                                                            )
                                                            if al_eq(xa_air_v_op_tag(nth(2, a1)), sym("imm-i"))
                                                            else None
                                                        )
                                                        if al_eq(xa_air_v_op_tag(nth(2, a0)), sym("imm-i"))
                                                        else None
                                                    )
                                                    if al_equal(xa_air_v_op_arg1(nth(1, a0)), xa_air_v_op_arg1(nth(1, a1)))
                                                    else None
                                                )
                                                if al_eq(xa_air_v_op_tag(nth(1, a1)), sym("var"))
                                                else None
                                            )
                                            if al_eq(xa_air_v_op_tag(nth(1, a0)), sym("var"))
                                            else None
                                        )
                                        if al_equal(str(xa_air_v_op_arg1(nth(0, a1))), "f64")
                                        else None
                                    )
                                    if al_eq(xa_air_v_op_tag(nth(0, a1)), sym("imm-type"))
                                    else None
                                )
                                if al_equal(str(xa_air_v_op_arg1(nth(0, a0))), "f64")
                                else None
                            )
                            if al_eq(xa_air_v_op_tag(nth(0, a0)), sym("imm-type"))
                            else None
                        )
                        if al_num_eq(xa_list_len(a1), 4)
                        else None
                    )
                    if al_num_eq(xa_list_len(a0), 4)
                    else None
                )
                if al_equal(str(xa_air_inst_op(i1)), "l.store")
                else None
            )
            if al_equal(str(xa_air_inst_op(i0)), "l.store")
            else None
        )
        if al_truthy(ok):
            return xa_air_r2v_store_seeds(insts, al_wrap((i + 2)), n, cons(cons(xa_air_v_op_arg1(nth(3, a0)), xa_air_v_op_arg1(nth(3, a1))), acc))
        else:
            return xa_air_r2v_store_seeds(insts, al_wrap((i + 1)), n, acc)

# local
def xa_air_r2v_want_walk(wl, def_m, pos_m, seen, want_ld, want_bin, fuel: int):
    if ((wl is None) or (fuel <= 0)):
        return cons(want_ld, want_bin)
    else:
        pr = head(wl)
        a = head(pr)
        b = tail(pr)
        pk = (a + ("|" + b))
        if (al_equal(a, b) or (pk in seen)):
            return xa_air_r2v_want_walk(tail(wl), def_m, pos_m, seen, want_ld, want_bin, fuel)
        else:
            seen1 = map_put(seen, pk, True)
            ia = def_m.get(a)
            ib = def_m.get(b)
            if ((ia is None) or (ib is None)):
                return xa_air_r2v_want_walk(tail(wl), def_m, pos_m, seen1, want_ld, want_bin, al_wrap((fuel - 1)))
            else:
                oa = str(xa_air_inst_op(ia))
                ob = str(xa_air_inst_op(ib))
                aa = xa_air_inst_args(ia)
                ab = xa_air_inst_args(ib)
                pa = pos_m.get(a)
                pb = pos_m.get(b)
                if (al_equal(oa, "l.load") and
                    al_equal(ob, "l.load") and
                    al_num_eq(xa_list_len(aa), 3) and
                    al_num_eq(xa_list_len(ab), 3) and
                    (xa_air_inst_attrs(ia) is None) and
                    (xa_air_inst_attrs(ib) is None) and
                    (xa_air_inst_facts(ia) is None) and
                    (xa_air_inst_facts(ib) is None) and
                    al_eq(xa_air_v_op_tag(nth(0, aa)), sym("imm-type")) and
                    al_equal(str(xa_air_v_op_arg1(nth(0, aa))), "f64") and
                    al_eq(xa_air_v_op_tag(nth(0, ab)), sym("imm-type")) and
                    al_equal(str(xa_air_v_op_arg1(nth(0, ab))), "f64") and
                    al_eq(xa_air_v_op_tag(nth(1, aa)), sym("var")) and
                    al_eq(xa_air_v_op_tag(nth(1, ab)), sym("var")) and
                    al_equal(xa_air_v_op_arg1(nth(1, aa)), xa_air_v_op_arg1(nth(1, ab))) and
                    al_eq(xa_air_v_op_tag(nth(2, aa)), sym("imm-i")) and
                    al_eq(xa_air_v_op_tag(nth(2, ab)), sym("imm-i")) and
                    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(2, aa)))) and
                    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(2, ab)))) and
                    al_num_eq(al_wrap((xa_air_v_op_arg1(nth(2, aa)) + 8)), xa_air_v_op_arg1(nth(2, ab)))):
                    return xa_air_r2v_want_walk(tail(wl), def_m, pos_m, seen1, map_put(want_ld, pk, cons(a, b)), want_bin, al_wrap((fuel - 1)))
                elif ((not (pa is None)) and
                    (not (pb is None)) and
                    (pa < pb) and
                    (xa_air_inst_attrs(ia) is None) and
                    (xa_air_inst_attrs(ib) is None) and
                    (xa_air_inst_facts(ia) is None) and
                    (xa_air_inst_facts(ib) is None) and
                    al_equal(oa, ob) and
                    (not (xa_air_r2v_fop(oa) is None)) and
                    al_num_eq(xa_list_len(aa), 2) and
                    al_num_eq(xa_list_len(ab), 2) and
                    al_eq(xa_air_v_op_tag(nth(0, aa)), sym("var")) and
                    al_eq(xa_air_v_op_tag(nth(0, ab)), sym("var")) and
                    al_eq(xa_air_v_op_tag(nth(1, aa)), sym("var")) and
                    al_eq(xa_air_v_op_tag(nth(1, ab)), sym("var"))):
                    wb1 = map_put(want_bin, a, [
                        b,
                        oa,
                        xa_air_v_op_arg1(nth(0, aa)),
                        xa_air_v_op_arg1(nth(1, aa)),
                        xa_air_v_op_arg1(nth(0, ab)),
                        xa_air_v_op_arg1(nth(1, ab))
                    ])
                    return xa_air_r2v_want_walk(cons(
                        cons(xa_air_v_op_arg1(nth(0, aa)), xa_air_v_op_arg1(nth(0, ab))),
                        cons(cons(xa_air_v_op_arg1(nth(1, aa)), xa_air_v_op_arg1(nth(1, ab))), tail(wl))
                    ), def_m, pos_m, seen1, want_ld, wb1, al_wrap((fuel - 1)))
                else:
                    return xa_air_r2v_want_walk(tail(wl), def_m, pos_m, seen1, want_ld, want_bin, al_wrap((fuel - 1)))

# Resolve paired operand `(a, b)` into `'vec` or `'sca` (broadcast) when BOTH are already ready in `lane-m` / `def-before`.
# local
def xa_air_r2v_pair_ready(a, b, lane_m, pair_m):
    if al_equal(a, b):
        return cons(sym("sca"), a)
    elif (not (pair_m.get((a + ("|" + b))) is None)):
        return cons(sym("vec"), pair_m.get((a + ("|" + b))))
    else:
        la = lane_m.get(a)
        lb = lane_m.get(b)
        if ((not (la is None)) and
            (not (lb is None)) and
            al_equal(nth(0, la), nth(0, lb)) and
            al_num_eq(nth(1, la), 0) and
            al_num_eq(nth(1, lb), 1)):
            return cons(sym("vec"), nth(0, la))
        else:
            return None

# local
def xa_air_r2v_v2ty():
    return [sym("vec"), "f64", 2]

# local
def xa_air_r2v_fop(op):
    if al_equal(op, "l.fadd"):
        return "v.add"
    elif al_equal(op, "l.fsub"):
        return "v.sub"
    elif al_equal(op, "l.fmul"):
        return "v.mul"
    else:
        return None

# local
def xa_air_r2v_lkey(opnd, lane_m, want_lane: int):
    if (not al_eq(xa_air_v_op_tag(opnd), sym("var"))):
        return None
    else:
        vn = xa_air_v_op_arg1(opnd)
        le = lane_m.get(vn)
        if ((not (le is None)) and al_num_eq(nth(1, le), want_lane)):
            return cons(sym("vec"), nth(0, le))
        else:
            return cons(sym("sca"), vn)

# local
def xa_air_r2v_emit_vec_op(opnd_k, v2ty, pfx, vt, taken, acc):
    if al_eq(head(opnd_k), sym("vec")):
        return [[sym("var"), tail(opnd_k)], acc, taken]
    else:
        bnm = xa_air_opt_loop_fresh_blk(pfx, "_bc", 0, vt, taken)
        bins = xa_air_mk_inst(
            [[bnm, v2ty]],
            "v.broadcast",
            [[sym("imm-type"), v2ty], [sym("var"), tail(opnd_k)]],
            None,
            None,
            None
        )
        return [[sym("var"), bnm], cons(bins, acc), map_put(taken, bnm, True)]

# local
def xa_air_r2v_blk_loop(insts: list[Any], i: int, n: int, p0_m, p1_m, want_bin, vt, taken, lane_m, pair_m, skip_b, bin_m, pend_st, fwd_m, sub_m, acc, chg):
    if (i >= n):
        return [
            (
                xa_air_list_to_vec(reverse((acc if (pend_st is None) else cons(nth(3, pend_st), acc))))
                if al_truthy(chg)
                else insts
            ),
            taken,
            sub_m,
            chg
        ]
    else:
        ins_raw = al_vec_ref(insts, i)
        ins0 = (
            ins_raw
            if al_num_eq(al_len(fwd_m), 0)
            else xa_air_mk_inst(
                xa_air_inst_dsts(ins_raw),
                xa_air_inst_op(ins_raw),
                xa_air_opt_subst_ops(xa_air_inst_args(ins_raw), fwd_m, None),
                xa_air_inst_facts(ins_raw),
                xa_air_inst_src(ins_raw),
                xa_air_inst_attrs(ins_raw)
            )
        )
        op = str(xa_air_inst_op(ins0))
        as_ = xa_air_inst_args(ins0)
        ds = xa_air_inst_dsts(ins0)
        one = (pairp(ds) and al_bool((tail(ds) is None)))
        dnm = (xa_air_v_dst_name(head(ds)) if al_truthy(one) else None)
        v2ty = xa_air_r2v_v2ty()
        if ((not (pend_st is None)) and
            al_equal(op, "l.store") and
            al_num_eq(xa_list_len(as_), 4) and
            (xa_air_inst_attrs(ins0) is None) and
            (xa_air_inst_facts(ins0) is None) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
            al_equal(str(xa_air_v_op_arg1(nth(0, as_))), "f64") and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(1, as_)), nth(0, pend_st)) and
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(2, as_)), al_wrap((nth(1, pend_st) + 8))) and
            al_eq(xa_air_v_op_tag(nth(3, as_)), sym("var")) and
            al_truthy((
                lambda blim:
                    (
                        al_bool((blim > 0)) and
                        (al_bool((nth(1, pend_st) >= 11)) and al_bool((al_wrap((nth(1, pend_st) + 16)) <= blim)))
                    )
            )(xa_air_r2v_f64_lim_scan(xa_air_v_val_facts(nth(0, pend_st), vt), -1, None))) and
            (not (pair_m.get((nth(2, pend_st) + ("|" + xa_air_v_op_arg1(nth(3, as_))))) is None))):
            vv = pair_m.get((nth(2, pend_st) + ("|" + xa_air_v_op_arg1(nth(3, as_)))))
            vst = xa_air_mk_inst(
                None,
                "v.store",
                [[sym("imm-type"), v2ty], nth(1, as_), [sym("imm-i"), nth(1, pend_st)], [sym("var"), vv]],
                None,
                None,
                None
            )
            return xa_air_r2v_blk_loop(insts, al_wrap((i + 1)), n, p0_m, p1_m, want_bin, vt, taken, lane_m, pair_m, skip_b, bin_m, None, fwd_m, sub_m, cons(vst, acc), True)
        elif (al_equal(op, "l.store") and
            al_num_eq(xa_list_len(as_), 4) and
            (xa_air_inst_attrs(ins0) is None) and
            (xa_air_inst_facts(ins0) is None) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
            al_equal(str(xa_air_v_op_arg1(nth(0, as_))), "f64") and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(2, as_)))) and
            (xa_air_v_op_arg1(nth(2, as_)) >= 0) and
            al_eq(xa_air_v_op_tag(nth(3, as_)), sym("var"))):
            acc1 = (acc if (pend_st is None) else cons(nth(3, pend_st), acc))
            return xa_air_r2v_blk_loop(insts, al_wrap((i + 1)), n, p0_m, p1_m, want_bin, vt, taken, lane_m, pair_m, skip_b, bin_m, [xa_air_v_op_arg1(nth(1, as_)), xa_air_v_op_arg1(nth(2, as_)), xa_air_v_op_arg1(nth(3, as_)), ins0], fwd_m, sub_m, acc1, chg)
        elif (not (pend_st is None)):
            return xa_air_r2v_blk_loop(insts, i, n, p0_m, p1_m, want_bin, vt, taken, lane_m, pair_m, skip_b, bin_m, None, fwd_m, sub_m, cons(nth(3, pend_st), acc), chg)
        elif (al_truthy(one) and al_equal(op, "l.load") and (dnm in p0_m)):
            p1 = p0_m.get(dnm)
            vnm = xa_air_opt_loop_fresh_blk("_slp_ld", "", i, vt, taken)
            vld = xa_air_mk_inst(
                [[vnm, v2ty]],
                "v.load",
                [[sym("imm-type"), v2ty], nth(1, as_), nth(2, as_)],
                None,
                None,
                None
            )
            e0 = xa_air_opt_loop_fresh_blk("_slp_e0_", "", i, vt, map_put(taken, vnm, True))
            e1 = xa_air_opt_loop_fresh_blk("_slp_e1_", "", i, vt, map_put(map_put(taken, vnm, True), e0, True))
            ex0 = xa_air_mk_inst(
                [[e0, "f64"]],
                "v.extract",
                [[sym("imm-type"), "f64"], [sym("var"), vnm], [sym("imm-i"), 0]],
                None,
                None,
                None
            )
            ex1 = xa_air_mk_inst(
                [[e1, "f64"]],
                "v.extract",
                [[sym("imm-type"), "f64"], [sym("var"), vnm], [sym("imm-i"), 1]],
                None,
                None,
                None
            )
            lm1 = map_put(map_put(map_put(map_put(lane_m, dnm, [vnm, 0]), p1, [vnm, 1]), e0, [vnm, 0]), e1, [vnm, 1])
            pm1 = map_put(map_put(pair_m, (dnm + ("|" + p1)), vnm), (e0 + ("|" + e1)), vnm)
            tk1 = map_put(map_put(map_put(taken, vnm, True), e0, True), e1, True)
            fm1 = map_put(map_put(fwd_m, dnm, [sym("var"), e0]), p1, [sym("var"), e1])
            sm1 = map_put(map_put(sub_m, dnm, [sym("var"), e0]), p1, [sym("var"), e1])
            return xa_air_r2v_blk_loop(insts, al_wrap((i + 1)), n, p0_m, p1_m, want_bin, vt, tk1, lm1, pm1, skip_b, bin_m, None, fm1, sm1, cons(ex1, cons(ex0, cons(vld, acc))), True)
        elif (al_truthy(one) and ((al_equal(op, "l.load") and (dnm in p1_m)) or (dnm in skip_b))):
            return xa_air_r2v_blk_loop(insts, al_wrap((i + 1)), n, p0_m, p1_m, want_bin, vt, taken, lane_m, pair_m, skip_b, bin_m, None, fwd_m, sub_m, acc, True)
        elif (al_truthy(one) and
            (dnm in want_bin) and
            al_truthy((
                lambda wb:
                    (
                        lambda ra:
                            (
                                lambda rb:
                                    (
                                        al_bool((not (ra is None))) and
                                        (al_bool((not (rb is None))) and (al_eq(head(ra), sym("vec")) or al_eq(head(rb), sym("vec"))))
                                    )
                            )(xa_air_r2v_pair_ready(nth(3, wb), nth(5, wb), lane_m, pair_m))
                    )(xa_air_r2v_pair_ready(nth(2, wb), nth(4, wb), lane_m, pair_m))
            )(want_bin.get(dnm)))):
            wb = want_bin.get(dnm)
            bnm = nth(0, wb)
            bop = nth(1, wb)
            ra = xa_air_r2v_pair_ready(nth(2, wb), nth(4, wb), lane_m, pair_m)
            rb = xa_air_r2v_pair_ready(nth(3, wb), nth(5, wb), lane_m, pair_m)
            ea = xa_air_r2v_emit_vec_op(ra, v2ty, ("_slp_a" + number_to_string(i)), vt, taken, acc)
            eb = xa_air_r2v_emit_vec_op(rb, v2ty, ("_slp_b" + number_to_string(i)), vt, nth(2, ea), nth(1, ea))
            vnm = xa_air_opt_loop_fresh_blk("_slp_v", "", i, vt, nth(2, eb))
            vins = xa_air_mk_inst([[vnm, v2ty]], xa_air_r2v_fop(bop), [nth(0, ea), nth(0, eb)], None, None, None)
            e0 = xa_air_opt_loop_fresh_blk("_slp_x0_", "", i, vt, map_put(nth(2, eb), vnm, True))
            e1 = xa_air_opt_loop_fresh_blk("_slp_x1_", "", i, vt, map_put(map_put(nth(2, eb), vnm, True), e0, True))
            ex0 = xa_air_mk_inst(
                [[e0, "f64"]],
                "v.extract",
                [[sym("imm-type"), "f64"], [sym("var"), vnm], [sym("imm-i"), 0]],
                None,
                None,
                None
            )
            ex1 = xa_air_mk_inst(
                [[e1, "f64"]],
                "v.extract",
                [[sym("imm-type"), "f64"], [sym("var"), vnm], [sym("imm-i"), 1]],
                None,
                None,
                None
            )
            tk1 = map_put(map_put(map_put(nth(2, eb), vnm, True), e0, True), e1, True)
            lm1 = map_put(map_put(map_put(map_put(lane_m, dnm, [vnm, 0]), bnm, [vnm, 1]), e0, [vnm, 0]), e1, [vnm, 1])
            pm1 = map_put(map_put(pair_m, (dnm + ("|" + bnm)), vnm), (e0 + ("|" + e1)), vnm)
            fm1 = map_put(map_put(fwd_m, dnm, [sym("var"), e0]), bnm, [sym("var"), e1])
            sm1 = map_put(map_put(sub_m, dnm, [sym("var"), e0]), bnm, [sym("var"), e1])
            return xa_air_r2v_blk_loop(insts, al_wrap((i + 1)), n, p0_m, p1_m, want_bin, vt, tk1, lm1, pm1, map_put(skip_b, bnm, True), bin_m, None, fm1, sm1, cons(ex1, cons(ex0, cons(vins, nth(1, eb)))), True)
        elif (al_truthy(one) and
            (not (xa_air_r2v_fop(op) is None)) and
            al_num_eq(xa_list_len(as_), 2) and
            (xa_air_inst_attrs(ins0) is None) and
            (xa_air_inst_facts(ins0) is None)):
            a0 = nth(0, as_)
            a1 = nth(1, as_)
            k0a = xa_air_r2v_lkey(a0, lane_m, 0)
            k0b = xa_air_r2v_lkey(a1, lane_m, 0)
            k1a = xa_air_r2v_lkey(a0, lane_m, 1)
            k1b = xa_air_r2v_lkey(a1, lane_m, 1)
            has_v0 = (
                al_bool((not (k0a is None))) and
                (
                    al_bool((not (k0b is None))) and
                    (al_eq(head(k0a), sym("vec")) or al_eq(head(k0b), sym("vec")))
                )
            )
            has_v1 = (
                al_bool((not (k1a is None))) and
                (
                    al_bool((not (k1b is None))) and
                    (al_eq(head(k1a), sym("vec")) or al_eq(head(k1b), sym("vec")))
                )
            )
            bkey1 = (
                (op + (":" + (str(head(k1a)) + (":" + (tail(k1a) + ("|" + (str(head(k1b)) + (":" + tail(k1b)))))))))
                if al_truthy(has_v1)
                else None
            )
            hit0 = (None if (bkey1 is None) else bin_m.get(bkey1))
            if (not (hit0 is None)):
                ea = xa_air_r2v_emit_vec_op(k1a, v2ty, ("_slp_a" + number_to_string(i)), vt, taken, acc)
                eb = xa_air_r2v_emit_vec_op(k1b, v2ty, ("_slp_b" + number_to_string(i)), vt, nth(2, ea), nth(1, ea))
                vnm = xa_air_opt_loop_fresh_blk("_slp_v", "", i, vt, nth(2, eb))
                vins = xa_air_mk_inst([[vnm, v2ty]], xa_air_r2v_fop(op), [nth(0, ea), nth(0, eb)], None, None, None)
                e0 = xa_air_opt_loop_fresh_blk("_slp_x0_", "", i, vt, map_put(nth(2, eb), vnm, True))
                e1 = xa_air_opt_loop_fresh_blk("_slp_x1_", "", i, vt, map_put(map_put(nth(2, eb), vnm, True), e0, True))
                ex0 = xa_air_mk_inst(
                    [[e0, "f64"]],
                    "v.extract",
                    [[sym("imm-type"), "f64"], [sym("var"), vnm], [sym("imm-i"), 0]],
                    None,
                    None,
                    None
                )
                ex1 = xa_air_mk_inst(
                    [[e1, "f64"]],
                    "v.extract",
                    [[sym("imm-type"), "f64"], [sym("var"), vnm], [sym("imm-i"), 1]],
                    None,
                    None,
                    None
                )
                tk1 = map_put(map_put(map_put(nth(2, eb), vnm, True), e0, True), e1, True)
                lm1 = map_put(map_put(map_put(map_put(lane_m, hit0, [vnm, 0]), dnm, [vnm, 1]), e0, [vnm, 0]), e1, [vnm, 1])
                pm1 = map_put(map_put(pair_m, (hit0 + ("|" + dnm)), vnm), (e0 + ("|" + e1)), vnm)
                fm1 = map_put(map_put(fwd_m, hit0, [sym("var"), e0]), dnm, [sym("var"), e1])
                sm1 = map_put(sub_m, dnm, [sym("var"), e1])
                return xa_air_r2v_blk_loop(insts, al_wrap((i + 1)), n, p0_m, p1_m, want_bin, vt, tk1, lm1, pm1, skip_b, map_del(bin_m, bkey1), None, fm1, sm1, cons(ex1, cons(ex0, cons(vins, nth(1, eb)))), True)
            elif al_truthy(has_v0):
                bkey0 = (op + (":" + (str(head(k0a)) + (":" + (tail(k0a) + ("|" + (str(head(k0b)) + (":" + tail(k0b)))))))))
                return xa_air_r2v_blk_loop(insts, al_wrap((i + 1)), n, p0_m, p1_m, want_bin, vt, taken, lane_m, pair_m, skip_b, map_put(bin_m, bkey0, dnm), None, fwd_m, sub_m, cons(ins0, acc), chg)
            else:
                return xa_air_r2v_blk_loop(insts, al_wrap((i + 1)), n, p0_m, p1_m, want_bin, vt, taken, lane_m, pair_m, skip_b, bin_m, None, fwd_m, sub_m, cons(ins0, acc), chg)
        else:
            return xa_air_r2v_blk_loop(insts, al_wrap((i + 1)), n, p0_m, p1_m, want_bin, vt, taken, lane_m, pair_m, skip_b, bin_m, None, fwd_m, sub_m, cons(ins0, acc), chg)

# local
def xa_air_r2v_blks(blocks: list[Any], b: int, nb: int, vt, taken, sub_m, acc, chg):
    if (b >= nb):
        return [xa_air_list_to_vec(reverse(acc)), sub_m, chg]
    else:
        blk = al_vec_ref(blocks, b)
        iv = xa_air_blk_insts(blk)
        ni = al_len(iv)
        seeds = (xa_air_r2v_store_seeds(iv, 0, ni, None) if (ni >= 8) else None)
        dp = (None if (seeds is None) else xa_air_r2v_def_pos(iv, 0, ni, {}, {}))
        wr = (None if (dp is None) else xa_air_r2v_want_walk(seeds, head(dp), tail(dp), {}, {}, {}, 256))
        want_ld = (None if (wr is None) else head(wr))
        want_bin = (None if (wr is None) else tail(wr))
        ldms = (
            xa_air_r2v_build_ld_maps(map_keys(want_ld), want_ld, tail(dp), iv, vt, {}, {})
            if ((not (want_ld is None)) and (al_len(want_ld) > 0))
            else None
        )
        r = (
            xa_air_r2v_blk_loop(iv, 0, ni, head(ldms), tail(ldms), want_bin, vt, taken, {}, {}, {}, {}, None, {}, {}, None, None)
            if ((not (ldms is None)) and (al_len(head(ldms)) > 0))
            else [iv, taken, {}, None]
        )
        nblk = (
            xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                nth(0, r),
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            )
            if al_truthy(nth(3, r))
            else blk
        )
        sm1 = (
            sub_m
            if al_num_eq(al_len(nth(2, r)), 0)
            else xa_air_r2m_merge_map(map_keys(nth(2, r)), nth(2, r), sub_m)
        )
        return xa_air_r2v_blks(blocks, al_wrap((b + 1)), nb, vt, nth(1, r), sm1, cons(nblk, acc), (chg if al_truthy(chg) else nth(3, r)))

def xa_air_opt_r2_slp2_fn(fn):
    as_ = xa_air_fn_attrs(fn)
    if ((not al_truthy(xa_air_opt_loop_enabled_p(fn))) or
        al_truthy(xa_air_v_has_attr_p(as_, "opt-size")) or
        al_truthy(xa_air_v_has_attr_p(as_, "no-loop-vec"))):
        return fn
    else:
        blocks = xa_air_fn_blocks(fn)
        nb = al_len(blocks)
        r = xa_air_r2v_blks(blocks, 0, nb, xa_air_fn_valtbl(fn), {}, {}, None, None)
        if (not al_truthy(nth(2, r))):
            return fn
        else:
            blks1 = nth(0, r)
            sm = nth(1, r)
            if ((al_len(sm) > 0) and (not al_truthy(xa_air_r2u_facts_clean_p(fn, blocks, sm)))):
                return fn
            else:
                blks2 = (blks1 if al_num_eq(al_len(sm), 0) else xa_air_opt_apply_subst_blks(blks1, 0, nb, sm, None))
                return xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn, blks2))

# Record derived-bound (`ubv:`/`ub8v:`) and dominating `ult` (`ul:`/`um:`) facts along one branch edge in dom-prop `ptr-m`.
def xa_air_opt_dp_rel_edge(cinfo, pol, ptr_m, srng):
    if (not pairp(cinfo)):
        return ptr_m
    else:
        op0 = head(cinfo)
        op = (op0 if al_truthy(pol) else xa_air_opt_l_dp_neg_cmp(op0))
        a = nth(1, cinfo)
        b = nth(2, cinfo)
        if (al_equal(op, "l.ult") and
            al_eq(xa_air_v_op_tag(a), sym("var")) and
            al_eq(xa_air_v_op_tag(b), sym("var"))):
            ia = xa_air_v_op_arg1(a)
            lb = xa_air_v_op_arg1(b)
            p1 = map_put(ptr_m, ("ul:" + (ia + (":" + lb))), True)
            ak = ptr_m.get(("ak:" + ia))
            br = (None if (ak is None) else srng.get(head(ak)))
            if ((not (ak is None)) and
                pairp(br) and
                (not (head(br) is None)) and
                (head(br) >= 0) and
                (not (tail(br) is None)) and
                (tail(br) <= 4611686018427387903)):
                mk = ("um:" + (head(ak) + (":" + lb)))
                old = p1.get(mk)
                p2 = map_put(p1, ("ul:" + (head(ak) + (":" + lb))), True)
                if (numberp(old) and (old >= tail(ak))):
                    return p2
                else:
                    return map_put(p2, mk, tail(ak))
            else:
                return p1
        elif (al_equal(op, "l.le") or al_equal(op, "l.lt") or al_equal(op, "l.ge") or al_equal(op, "l.gt")):
            sw = (al_equal(op, "l.ge") or al_equal(op, "l.gt"))
            lo_op = (b if al_truthy(sw) else a)
            hi_op = (a if al_truthy(sw) else b)
            st_p = (al_equal(op, "l.lt") or al_equal(op, "l.gt"))
            if (not (al_eq(xa_air_v_op_tag(lo_op), sym("var")) and al_eq(xa_air_v_op_tag(hi_op), sym("var")))):
                return ptr_m
            else:
                an = xa_air_v_op_arg1(lo_op)
                bn = xa_air_v_op_arg1(hi_op)
                ra = srng.get(an)
                if (not (pairp(ra) and (not (head(ra) is None)) and (head(ra) >= 0))):
                    return ptr_m
                else:
                    b8 = ptr_m.get(("lb8:" + bn))
                    bu = ptr_m.get(("lb:" + bn))
                    if (pairp(b8) and (al_wrap((tail(b8) + (1 if al_truthy(st_p) else 0))) >= 1)):
                        return map_put(ptr_m, ("ub8v:" + an), cons(head(b8), al_wrap((tail(b8) + (1 if al_truthy(st_p) else 0)))))
                    elif (pairp(bu) and (al_wrap((tail(bu) + (1 if al_truthy(st_p) else 0))) >= 1)):
                        return map_put(ptr_m, ("ubv:" + an), cons(head(bu), al_wrap((tail(bu) + (1 if al_truthy(st_p) else 0)))))
                    else:
                        return ptr_m
        else:
            return ptr_m

# True when `iv[i..end-1]` consists exclusively of strictly pure, non-trapping scalar instructions.
# local
def xa_air_r2tc_pure_prefix_p(iv: list[Any], i: int, end: int):
    if (i >= end):
        return True
    else:
        op = str(xa_air_inst_op(al_vec_ref(iv, i)))
        if (al_equal(op, "l.val.bits") or
            al_equal(op, "l.eq") or
            al_equal(op, "l.ne") or
            al_equal(op, "l.lt") or
            al_equal(op, "l.le") or
            al_equal(op, "l.gt") or
            al_equal(op, "l.ge") or
            al_equal(op, "l.add") or
            al_equal(op, "l.sub") or
            al_equal(op, "l.bitcast") or
            al_equal(op, "h.const")):
            return xa_air_r2tc_pure_prefix_p(iv, al_wrap((i + 1)), end)
        else:
            return None

# True when every operand in `ops` is an immediate or a direct `(var p)` belonging to entry parameter set `pset`.
# local
def xa_air_r2tc_args_in_params_p(ops, pset):
    if (ops is None):
        return True
    else:
        tg = xa_air_v_op_tag(head(ops))
        if (al_eq(tg, sym("imm-i")) or
            al_eq(tg, sym("imm-f")) or
            al_eq(tg, sym("imm-nil")) or
            al_eq(tg, sym("imm-t")) or
            al_eq(tg, sym("imm-sym")) or
            (al_eq(tg, sym("var")) and (xa_air_v_op_arg1(head(ops)) in pset))):
            return xa_air_r2tc_args_in_params_p(tail(ops), pset)
        else:
            return None

# Match a self-recursive function whose entry block has a strictly pure prefix ending in `br (l.eq (l.val.bits p_k) K) base rec`
# where `base` is empty and ends in `tailcall`/`tailcall.u` using ONLY entry parameters or immediates.
# local
def xa_air_r2tc_match(fn):
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    bi = xa_air_fn_blkidx(fn)
    if ((nb < 3) or
        al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "opt-size")) or
        al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "wproof-body"))):
        return None
    else:
        b0 = blocks[0]
        iv0 = xa_air_blk_insts(b0)
        n0 = al_len(iv0)
        tm0 = xa_air_blk_term(b0)
        if ((tm0 is None) or
            (not al_equal(str(xa_air_term_op(tm0)), "br")) or
            (not (xa_air_term_attrs(tm0) is None)) or
            (n0 < 2) or
            (n0 > 4) or
            (not al_truthy(xa_air_r2tc_pure_prefix_p(iv0, 0, al_wrap((n0 - 1)))))):
            return None
        else:
            ci = al_vec_ref(iv0, al_wrap((n0 - 1)))
            cop = str(xa_air_inst_op(ci))
            cas = xa_air_inst_args(ci)
            tas = xa_air_term_args(tm0)
            ok = (
                (
                    (
                        (
                            (
                                (
                                    al_bool((xa_list_len(tas) >= 3)) and
                                    (
                                        al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")) and
                                        (
                                            al_equal(xa_air_v_op_arg1(nth(0, tas)), xa_air_v_dst_name(head(xa_air_inst_dsts(ci)))) and
                                            (al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) and al_bool((nth(2, nth(1, tas)) is None)))
                                        )
                                    )
                                )
                                if al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, cas))))
                                else None
                            )
                            if al_eq(xa_air_v_op_tag(nth(1, cas)), sym("imm-i"))
                            else None
                        )
                        if al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var"))
                        else None
                    )
                    if al_num_eq(xa_list_len(cas), 2)
                    else None
                )
                if al_equal(cop, "l.eq")
                else None
            )
            bid = (bi.get(str(xa_air_v_op_arg1(nth(1, tas)))) if al_truthy(ok) else None)
            bb = (None if (bid is None) else al_vec_ref(blocks, bid))
            tmb = (None if (bb is None) else xa_air_blk_term(bb))
            tcop = ("" if (tmb is None) else str(xa_air_term_op(tmb)))
            pset = xa_air_opt_loop_dset(xa_air_blk_params(b0), {})
            tc_ok = (
                (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            xa_air_r2tc_args_in_params_p(tail(xa_air_term_args(tmb)), pset)
                                            if (not al_equal(str(xa_air_v_op_arg1(head(xa_air_term_args(tmb)))), str(xa_air_fn_name(fn))))
                                            else None
                                        )
                                        if al_eq(xa_air_v_op_tag(head(xa_air_term_args(tmb))), sym("imm-sym"))
                                        else None
                                    )
                                    if pairp(xa_air_term_args(tmb))
                                    else None
                                )
                                if (al_equal(tcop, "tailcall") or al_equal(tcop, "tailcall.u"))
                                else None
                            )
                            if (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(bb), "loop-header")))
                            else None
                        )
                        if (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(bb), "handler")))
                        else None
                    )
                    if al_num_eq(al_len(xa_air_blk_insts(bb)), 0)
                    else None
                )
                if (not (bb is None))
                else None
            )
            pidx = (
                xa_air_r2rl_param_of(xa_air_v_op_arg1(nth(0, cas)), xa_air_blk_params(b0), iv0, iv0, 0)
                if al_truthy(tc_ok)
                else -1
            )
            if (pidx < 0):
                return None
            else:
                return [
                    pidx,
                    xa_air_v_op_arg1(nth(1, cas)),
                    xa_air_term_args(tmb),
                    xa_air_term_attrs(tmb),
                    bid,
                    ("call.u" if al_equal(tcop, "tailcall.u") else "call")
                ]

# local
def xa_air_r2tc_find_call(blocks: list[Any], b: int, nb: int, fname, np: int, nret: int, skip_b: int, inst_tgts):
    if (b >= nb):
        return None
    else:
        blk = al_vec_ref(blocks, b)
        if (al_num_eq(b, skip_b) or
            al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")) or
            (str(xa_air_blk_name(blk)) in inst_tgts) or
            (not al_truthy(xa_air_r2rl_no_reg_p(xa_air_blk_insts(blk), 0, al_len(xa_air_blk_insts(blk)))))):
            return xa_air_r2tc_find_call(blocks, al_wrap((b + 1)), nb, fname, np, nret, skip_b, inst_tgts)
        else:
            iv = xa_air_blk_insts(blk)
            hit = xa_air_r2tc_find_inst(iv, 0, al_len(iv), fname, np, nret)
            if (hit is None):
                return xa_air_r2tc_find_call(blocks, al_wrap((b + 1)), nb, fname, np, nret, skip_b, inst_tgts)
            else:
                return cons(b, hit)

# local
def xa_air_r2tc_find_inst(insts: list[Any], i: int, n: int, fname, np: int, nret: int):
    if (i >= n):
        return None
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        ds = xa_air_inst_dsts(ins)
        as_ = xa_air_inst_args(ins)
        if ((al_equal(op, "call") or al_equal(op, "call.u")) and
            al_num_eq(xa_list_len(ds), nret) and
            (xa_air_inst_facts(ins) is None) and
            pairp(as_) and
            al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")) and
            al_equal(str(xa_air_v_op_arg1(head(as_))), fname) and
            al_num_eq(xa_list_len(tail(as_)), np)):
            return [i, ins]
        else:
            return xa_air_r2tc_find_inst(insts, al_wrap((i + 1)), n, fname, np, nret)

# local
def xa_air_r2tc_fresh_dsts(ds, pfx, k: int, vt, taken, dacc, vacc):
    if (ds is None):
        return [reverse(dacc), reverse(vacc), taken]
    else:
        d = head(ds)
        nm = xa_air_opt_loop_fresh_blk(pfx, "", k, vt, taken)
        return xa_air_r2tc_fresh_dsts(tail(ds), pfx, al_wrap((k + 1)), vt, map_put(taken, nm, True), cons([nm, xa_air_v_dst_type(d)], dacc), cons([sym("var"), nm], vacc))

def xa_air_opt_r2_rec_tc_peel_fn(fn):
    sp = xa_air_r2tc_match(fn)
    if (sp is None):
        return fn
    else:
        blocks = xa_air_fn_blocks(fn)
        nb = al_len(blocks)
        vt = xa_air_fn_valtbl(fn)
        bi = xa_air_fn_blkidx(fn)
        inst_tgts = xa_air_dbp_inst_tgts_blks(blocks, 0, nb, {})
        site = xa_air_r2tc_find_call(blocks, 1, nb, str(xa_air_fn_name(fn)), xa_list_len(xa_air_fn_params(fn)), xa_list_len(xa_air_fn_rets(fn)), nth(4, sp), inst_tgts)
        if ((site is None) or (str(xa_air_blk_name(al_vec_ref(blocks, nth(4, sp)))) in inst_tgts)):
            return fn
        else:
            pidx = nth(0, sp)
            kval = nth(1, sp)
            tc_args = nth(2, sp)
            tc_attrs = nth(3, sp)
            bid = nth(0, site)
            idx = nth(1, site)
            cins = nth(2, site)
            cds = xa_air_inst_dsts(cins)
            cargs = tail(xa_air_inst_args(cins))
            blk = al_vec_ref(blocks, bid)
            iv = xa_air_blk_insts(blk)
            ni = al_len(iv)
            ps0 = xa_air_blk_params(blocks[0])
            pmap = xa_air_r2j_bind_params(ps0, cargs, {})
            if (not al_truthy(xa_air_r2u_facts_clean_p(fn, blocks, pmap))):
                return fn
            else:
                argk = nth(pidx, cargs)
                is_val = al_equal(str(xa_air_v_param_type(nth(pidx, ps0))), "val")
                vb = xa_air_opt_loop_fresh_blk("_tcb_", "", 0, vt, {})
                cm = xa_air_opt_loop_fresh_blk("_tcc_", "", 0, vt, map_put({}, vb, True))
                tk0 = map_put(map_put({}, vb, True), cm, True)
                df = xa_air_r2tc_fresh_dsts(cds, "_tcf_", 0, vt, tk0, None, None)
                ds = xa_air_r2tc_fresh_dsts(cds, "_tcs_", 0, vt, nth(2, df), None, None)
                fnm = xa_air_opt_loop_fresh_blk("tc_fast_", "", 0, bi, {})
                snm = xa_air_opt_loop_fresh_blk("tc_slow_", "", 0, bi, map_put({}, fnm, True))
                cnm = xa_air_opt_loop_fresh_blk("tc_cont_", "", 0, bi, map_put(map_put({}, fnm, True), snm, True))
                pre_is = reverse(xa_air_opt_gvn_prefix(iv, 0, idx, None))
                chk_is = (
                    [
                        xa_air_mk_inst([[vb, "i64"]], "l.val.bits", [argk], None, None, None),
                        xa_air_mk_inst([[cm, "b1"]], "l.eq", [[sym("var"), vb], [sym("imm-i"), kval]], None, None, None)
                    ]
                    if al_truthy(is_val)
                    else [xa_air_mk_inst([[cm, "b1"]], "l.eq", [argk, [sym("imm-i"), kval]], None, None, None)]
                )
                nb_hd = xa_air_mk_blk(
                    bid,
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    xa_air_list_to_vec(xa_append_fast(pre_is, chk_is)),
                    xa_air_mk_term(
                        "br",
                        [[sym("var"), cm], [sym("blk-ref"), fnm, None], [sym("blk-ref"), snm, None]],
                        None,
                        None
                    ),
                    xa_air_blk_attrs(blk)
                )
                f_args = cons(head(tc_args), xa_air_opt_subst_ops(tail(tc_args), pmap, None))
                f_attrs = (
                    lambda mva:
                        (
                            tc_attrs
                            if ((mva is None) or (not (xa_air_v_get_attr(tc_attrs, "mv-exact") is None)))
                            else cons(["mv-exact", mva], tc_attrs)
                        )
                )(xa_air_v_get_attr(xa_air_inst_attrs(cins), "mv-exact"))
                nb_f = xa_air_mk_blk(
                    -1,
                    fnm,
                    None,
                    xa_air_list_to_vec([xa_air_mk_inst(nth(0, df), nth(5, sp), f_args, None, xa_air_inst_src(cins), f_attrs)]),
                    xa_air_mk_term("jump", [[sym("blk-ref"), cnm, nth(1, df)]], None, None),
                    None
                )
                nb_s = xa_air_mk_blk(
                    -1,
                    snm,
                    None,
                    xa_air_list_to_vec(
                        [
                            xa_air_mk_inst(
                                nth(0, ds),
                                xa_air_inst_op(cins),
                                xa_air_inst_args(cins),
                                xa_air_inst_facts(cins),
                                xa_air_inst_src(cins),
                                xa_air_inst_attrs(cins)
                            )
                        ]
                    ),
                    xa_air_mk_term("jump", [[sym("blk-ref"), cnm, nth(1, ds)]], None, None),
                    None
                )
                nb_c = xa_air_mk_blk(
                    -1,
                    cnm,
                    cds,
                    xa_air_r1_vec_slice(iv, al_wrap((idx + 1)), ni, None),
                    xa_air_blk_term(blk),
                    xa_air_r2u_strip_lh(xa_air_blk_attrs(blk), None)
                )
                blks1 = xa_air_r2_apply_edits(blocks, 0, nb, map_put({}, bid, nb_hd), None)
                return xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn, xa_air_opt_l_append_blks(blks1, 0, nb, [nb_f, nb_s, nb_c], None)))

def xa_air_r2u_ren_he_insts(iv: list[Any], i: int, n: int, vren, acc):
    if (i >= n):
        return xa_air_list_to_vec(reverse(acc))
    else:
        ins = al_vec_ref(iv, i)
        return xa_air_r2u_ren_he_insts(iv, al_wrap((i + 1)), n, vren, cons(
            xa_air_mk_inst(
                xa_air_inst_dsts(ins),
                xa_air_inst_op(ins),
                xa_air_r2u_ren_ops(xa_air_inst_args(ins), vren, {}, "", "", "", None),
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            ),
            acc
        ))

# True when any target in `he-blk`'s terminator jumps back into `lset` (must reject in-place `he-clone-p`).
# local
def xa_air_r2u_he_reenters_ops(ops, lset, bi):
    if (ops is None):
        return None
    elif al_eq(xa_air_v_op_tag(head(ops)), sym("blk-ref")):
        bid = bi.get(str(xa_air_v_op_arg1(head(ops))))
        if ((not (bid is None)) and (bid in lset)):
            return True
        else:
            return xa_air_r2u_he_reenters_ops(tail(ops), lset, bi)
    elif al_eq(xa_air_v_op_tag(head(ops)), sym("sw-arm")):
        return xa_air_r2u_he_reenters_ops(cons(nth(2, head(ops)), tail(ops)), lset, bi)
    else:
        return xa_air_r2u_he_reenters_ops(tail(ops), lset, bi)

def xa_air_r2u_he_reenters_p(he_blk, lset, bi):
    tm = xa_air_blk_term(he_blk)
    if (tm is None):
        return None
    else:
        return xa_air_r2u_he_reenters_ops(xa_air_term_args(tm), lset, bi)

# True when SSA name is a hoisted or CSE'd 64-bit constant (`_lhk_*` or `_c64_*`) that must never be folded back inline.
def xa_air_opt_r2_hoisted_var_p(name):
    return (
        (
            al_or(string_eq_at(name, 0, "_lhk_"), lambda: string_eq_at(name, 0, "_c64_"))
            if (al_len(name) >= 5)
            else None
        )
        if stringp(name)
        else None
    )

# True when AIR operand references a hoisted 64-bit constant variable (`_lhk_*` or `_c64_*`).
def xa_air_opt_r2_hoisted_op_p(opnd):
    return (
        xa_air_opt_r2_hoisted_var_p(xa_air_v_op_arg1(opnd))
        if al_eq(xa_air_v_op_tag(opnd), sym("var"))
        else None
    )

# Base-2 exponent in 1..63 for exact wrapping 64-bit powers of two (including -2^63 === 2^63 mod 2^64), else -1.
def xa_air_opt_r2_pow2_exp64(n) -> int:
    if ((not numberp(n)) or f64p(n)):
        return -1
    elif al_num_eq(n, -9223372036854775808):
        return 63
    elif (n < 2):
        return -1
    else:
        return xa_air_opt_u64_pow2_exp(n)

# Wrapping signed 64-bit constant evaluation for l.add, l.sub, and l.mul using exact arbitrary-precision arithmetic.
def xa_air_opt_r2_eval_bin64_arith(opstr, a, b):
    if (not (al_truthy(xa_air_opt_kb_word_p(a)) and al_truthy(xa_air_opt_kb_word_p(b)))):
        return None
    elif al_equal(opstr, "l.mul"):
        return cons(True, xa_air_opt_kb_wrap((a * b)))
    elif al_equal(opstr, "l.add"):
        return cons(True, xa_air_opt_kb_wrap((a + b)))
    elif al_equal(opstr, "l.sub"):
        return cons(True, xa_air_opt_kb_wrap((a - b)))
    else:
        return None

# Records non-hoisted wrapping `l.mul x C` shapes into `def-m` for downstream constant-multiply reassociation.
def xa_air_opt_r2_rec_mul_def(def_m, d0, opstr, a0, a1, ca, cb, valtbl):
    if (not al_equal(opstr, "l.mul")):
        return def_m
    elif (al_eq(xa_air_v_op_tag(a0), sym("var")) and
        (not (cb is None)) and
        al_truthy(xa_air_opt_kb_word_p(tail(cb))) and
        (not al_truthy(xa_air_opt_r2_hoisted_op_p(a1))) and
        al_equal(str(xa_air_v_op_type(a0, valtbl)), "i64")):
        return map_put(def_m, d0, [sym("mul-imm"), a0, tail(cb)])
    elif (al_eq(xa_air_v_op_tag(a1), sym("var")) and
        (not (ca is None)) and
        al_truthy(xa_air_opt_kb_word_p(tail(ca))) and
        (not al_truthy(xa_air_opt_r2_hoisted_op_p(a0))) and
        al_equal(str(xa_air_v_op_type(a1, valtbl)), "i64")):
        return map_put(def_m, d0, [sym("mul-imm"), a1, tail(ca)])
    else:
        return def_m

# Classifies combined wrapping 64-bit multiplier `c` on `x-op` into `'const`, `'copy`, `'neg`, `'shl`, or `'mul`.
# local
def xa_air_opt_r2_mul_combine(x_op, c):
    if al_num_eq(c, 0):
        return [sym("const"), None, 0]
    elif al_num_eq(c, 1):
        return [sym("copy"), x_op, 0]
    elif al_num_eq(c, -1):
        return [sym("neg"), x_op, 0]
    else:
        k = xa_air_opt_r2_pow2_exp64(c)
        if (k >= 1):
            return [sym("shl"), x_op, k]
        else:
            return [sym("mul"), x_op, c]

# Matches wrapping 64-bit `(l.mul (l.mul x C1) C2)`, `(l.mul (l.shl x k) C2)`, and `(l.mul x -1)`.
# Never touches hoisted `_lhk_*`/`_c64_*` constants or attributed instructions.
def xa_air_opt_r2_match_mul_reassoc(opstr, a0, a1, ca, cb, def_m, attrs):
    if ((not al_equal(opstr, "l.mul")) or
        (not (attrs is None)) or
        al_truthy(xa_air_opt_r2_hoisted_op_p(a0)) or
        al_truthy(xa_air_opt_r2_hoisted_op_p(a1))):
        return None
    else:
        vf = (
            (xa_air_opt_kb_word_p(tail(cb)) if (not (cb is None)) else None)
            if al_eq(xa_air_v_op_tag(a0), sym("var"))
            else None
        )
        vs = (
            (
                (xa_air_opt_kb_word_p(tail(ca)) if (not (ca is None)) else None)
                if al_eq(xa_air_v_op_tag(a1), sym("var"))
                else None
            )
            if (not al_truthy(vf))
            else None
        )
        vop = (a0 if al_truthy(vf) else (a1 if al_truthy(vs) else None))
        k2 = (tail(cb) if al_truthy(vf) else (tail(ca) if al_truthy(vs) else None))
        dv = (None if (vop is None) else def_m.get(xa_air_v_op_arg1(vop)))
        if (vop is None):
            return None
        elif (pairp(dv) and al_eq(head(dv), sym("mul-imm"))):
            return xa_air_opt_r2_mul_combine(nth(1, dv), xa_air_opt_kb_wrap((nth(2, dv) * k2)))
        elif (pairp(dv) and al_eq(head(dv), sym("shl")) and (nth(2, dv) >= 1) and (nth(2, dv) <= 63)):
            c = xa_air_opt_kb_wrap((xa_air_opt_kb_pow2(nth(2, dv)) * k2))
            pk = xa_air_opt_r2_pow2_exp64(c)
            if al_num_eq(c, 0):
                return [sym("const"), None, 0]
            elif (pk >= 1):
                return [sym("shl"), nth(1, dv), pk]
            elif ((nth(2, dv) < 3) and al_truthy(xa_air_opt_kb_imm32_p(c))):
                return [sym("mul"), nth(1, dv), c]
            else:
                return None
        elif al_num_eq(k2, -1):
            return [sym("neg"), vop, 0]
        else:
            return None

# Emits a matched wrapping constant-mul rewrite (`const`/`copy`/`neg`/`shl`/`mul`) and resumes `xa-air-opt-l-sr-insts`.
def xa_air_opt_r2_emit_mul_reassoc(insts: list[Any], i: int, n: int, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, ext1, tmp_id, acc, chg, d0, dsts, facts, isrc, attrs, ins, fit61_m, alloc_m, fstore1, mr):
    mk = head(mr)
    mx = nth(1, mr)
    mv = nth(2, mr)
    if al_eq(mk, sym("const")):
        nins = xa_air_mk_inst(dsts, "l.add", [[sym("imm-i"), mv], [sym("imm-i"), 0]], facts, isrc, attrs)
        return xa_air_opt_l_sr_insts(
            insts,
            al_wrap((i + 1)),
            n,
            valtbl,
            blocks,
            (map_put(tag0_m, d0, True) if al_num_eq((mv % 8), 0) else tag0_m),
            map_put(ci64_m, d0, mv),
            cb1_m,
            not_b1_m,
            def_m,
            map_put(subst, d0, [sym("imm-i"), mv]),
            [(map_put(fit61_m, d0, True) if al_truthy(xa_air_l_fixnum_fits(mv)) else fit61_m), alloc_m, fstore1],
            tmp_id,
            xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, True),
            True
        )
    elif al_eq(mk, sym("copy")):
        cr = xa_air_opt_l_copy_to_op(d0, mx, "i64", valtbl, tag0_m, ci64_m, def_m, fit61_m, subst)
        return xa_air_opt_l_sr_insts(
            insts,
            al_wrap((i + 1)),
            n,
            valtbl,
            blocks,
            nth(1, cr),
            nth(2, cr),
            cb1_m,
            not_b1_m,
            nth(3, cr),
            nth(0, cr),
            [nth(4, cr), alloc_m, fstore1],
            tmp_id,
            xa_air_opt_l_sr_acc(insts, i, ins, acc, chg, True),
            True
        )
    elif al_eq(mk, sym("neg")):
        nins = xa_air_mk_inst(dsts, "l.sub", [[sym("imm-i"), 0], mx], facts, isrc, attrs)
        ndef = (
            map_put(def_m, d0, [sym("mul-imm"), mx, -1])
            if (al_eq(xa_air_v_op_tag(mx), sym("var")) and al_equal(str(xa_air_v_op_type(mx, valtbl)), "i64"))
            else def_m
        )
        return xa_air_opt_l_sr_insts(
            insts,
            al_wrap((i + 1)),
            n,
            valtbl,
            blocks,
            tag0_m,
            ci64_m,
            cb1_m,
            not_b1_m,
            ndef,
            subst,
            ext1,
            tmp_id,
            xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, True),
            True
        )
    elif al_eq(mk, sym("shl")):
        nins = xa_air_mk_inst(dsts, "l.shl", [mx, [sym("imm-i"), mv]], facts, isrc, attrs)
        nt0 = (
            map_put(tag0_m, d0, True)
            if ((mv >= 3) or al_truthy(xa_air_opt_l_op_tag0_p(mx, tag0_m)))
            else tag0_m
        )
        d1 = map_put(def_m, d0, [sym("shl"), mx, mv])
        ndef = (map_put(d1, "!s3!", True) if al_num_eq(mv, 3) else d1)
        return xa_air_opt_l_sr_insts(
            insts,
            al_wrap((i + 1)),
            n,
            valtbl,
            blocks,
            nt0,
            ci64_m,
            cb1_m,
            not_b1_m,
            ndef,
            subst,
            ext1,
            tmp_id,
            xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, True),
            True
        )
    else:
        nins = xa_air_mk_inst(dsts, "l.mul", [mx, [sym("imm-i"), mv]], facts, isrc, attrs)
        nt0 = (
            map_put(tag0_m, d0, True)
            if (al_num_eq((mv % 8), 0) or al_truthy(xa_air_opt_l_op_tag0_p(mx, tag0_m)))
            else tag0_m
        )
        ndef = map_put(def_m, d0, [sym("mul-imm"), mx, mv])
        return xa_air_opt_l_sr_insts(
            insts,
            al_wrap((i + 1)),
            n,
            valtbl,
            blocks,
            nt0,
            ci64_m,
            cb1_m,
            not_b1_m,
            ndef,
            subst,
            ext1,
            tmp_id,
            xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, True),
            True
        )

# True when operand `op` has a cheap local witness of trailing zero bits for triggering KB analysis on `l.mul`.
# local
def xa_air_opt_r2_kb_tz_arg_p(op, valtbl, blocks):
    tg = xa_air_v_op_tag(op)
    if al_eq(tg, sym("imm-i")):
        k = xa_air_v_op_arg1(op)
        return (numberp(k) and (al_bool((not f64p(k))) and al_bool(al_num_eq((k % 2), 0))))
    elif al_eq(tg, sym("var")):
        vn = xa_air_v_op_arg1(op)
        if al_truthy(xa_air_opt_r2_hoisted_var_p(vn)):
            return None
        else:
            d = xa_air_opt_kb_def_of(op, valtbl, blocks)
            return (
                (
                    lambda dop:
                        (
                            al_equal(dop, "l.shl") or
                            (al_equal(dop, "l.mul") or (al_equal(dop, "l.and") or al_equal(dop, "l.val.bits")))
                        )
                )(head(d))
                if pairp(d)
                else None
            )
    else:
        return None

# Cheap KB scan trigger: returns t when `l.mul` has BOTH operands with trailing zeros so KB can fold `tz(a)+tz(b) >= 64` to 0.
def xa_air_opt_r2_kb_mul_trig_p(opstr, c2: int, ins, valtbl, blocks):
    if (not (al_num_eq(c2, 109) and al_equal(opstr, "l.mul"))):
        return None
    else:
        args = xa_air_inst_args(ins)
        return (
            (
                (
                    xa_air_opt_r2_kb_tz_arg_p(nth(1, args), valtbl, blocks)
                    if al_truthy(xa_air_opt_r2_kb_tz_arg_p(head(args), valtbl, blocks))
                    else None
                )
                if pairp(tail(args))
                else None
            )
            if pairp(args)
            else None
        )

# Lexicographic `a < b` comparison on strings in pure Stage-0 Lisp for deterministic commutative operand ordering.
# local
def xa_air_r2g_str_lt(a: str, b: str, i: int, na: int, nb: int) -> bool:
    if (i >= na):
        return al_bool((na < nb))
    elif (i >= nb):
        return None
    else:
        ca = al_at(a, i)
        cb = al_at(b, i)
        if (ca < cb):
            return True
        elif (ca > cb):
            return None
        else:
            return xa_air_r2g_str_lt(a, b, al_wrap((i + 1)), na, nb)

# Self-delimiting key fragment for one scalar AIR-L operand (`var` or `imm-i`), else nil.
# local
def xa_air_r2g_opnd_key(o):
    tg = xa_air_v_op_tag(o)
    if al_eq(tg, sym("var")):
        vn = xa_air_v_op_arg1(o)
        if stringp(vn):
            return ("v" + str(al_len(vn)) + ":" + vn)
        else:
            return None
    elif al_eq(tg, sym("imm-i")):
        v = xa_air_v_op_arg1(o)
        if (numberp(v) and (not f64p(v))):
            return ("i" + str(v) + ";")
        else:
            return None
    else:
        return None

# True when binary scalar op is commutative (`l.mul`, `l.xor`, `l.or`, `l.and`, `l.add`, `l.eq`, `l.ne`).
# local
def xa_air_r2g_comm_p(op):
    return (
        al_equal(op, "l.mul") or
        (
            al_equal(op, "l.xor") or
            (
                al_equal(op, "l.or") or
                (
                    al_equal(op, "l.and") or
                    (al_equal(op, "l.add") or (al_equal(op, "l.eq") or al_equal(op, "l.ne")))
                )
            )
        )
    )

# Canonical GVN key for same-block `b1` comparisons (`l.eq`/`l.ne`/`l.lt`..`l.uge`) feeding `l.select` CSE.
# local
def xa_air_r2g_cmp_key(op, args):
    if (not (al_num_eq(xa_list_len(args), 2) and
        (al_equal(op, "l.eq") or
            al_equal(op, "l.ne") or
            al_equal(op, "l.lt") or
            al_equal(op, "l.le") or
            al_equal(op, "l.gt") or
            al_equal(op, "l.ge") or
            al_equal(op, "l.ult") or
            al_equal(op, "l.ule") or
            al_equal(op, "l.ugt") or
            al_equal(op, "l.uge")))):
        return None
    else:
        k0 = xa_air_r2g_opnd_key(nth(0, args))
        k1 = xa_air_r2g_opnd_key(nth(1, args))
        if ((k0 is None) or (k1 is None)):
            return None
        elif (al_truthy(xa_air_r2g_comm_p(op)) and
            al_truthy(xa_air_r2g_str_lt(k1, k0, 0, al_len(k1), al_len(k0)))):
            return ("#cmp|" + op + "|" + k1 + "|" + k0)
        else:
            return ("#cmp|" + op + "|" + k0 + "|" + k1)

# Canonical GVN key for `l.mul`, `l.xor`, `l.or`, `l.and`, `l.shl`, `l.shr`, `l.sar`, `l.add`, `l.sub`, or `l.select`.
def xa_air_r2g_expr_key(op, args, allow_add_sel):
    if (al_truthy(allow_add_sel) and al_equal(op, "l.select") and al_num_eq(xa_list_len(args), 3)):
        k0 = xa_air_r2g_opnd_key(nth(0, args))
        k1 = xa_air_r2g_opnd_key(nth(1, args))
        k2 = xa_air_r2g_opnd_key(nth(2, args))
        if ((k0 is None) or (k1 is None) or (k2 is None)):
            return None
        else:
            return ("#sel|" + k0 + "|" + k1 + "|" + k2)
    elif (not al_num_eq(xa_list_len(args), 2)):
        return None
    elif (not (al_equal(op, "l.mul") or
        al_equal(op, "l.xor") or
        al_equal(op, "l.or") or
        al_equal(op, "l.and") or
        al_equal(op, "l.shl") or
        al_equal(op, "l.shr") or
        al_equal(op, "l.sar") or
        (al_truthy(allow_add_sel) and (al_equal(op, "l.add") or al_equal(op, "l.sub"))))):
        return None
    elif (al_equal(op, "l.add") and
        al_eq(xa_air_v_op_tag(nth(0, args)), sym("imm-i")) and
        al_equal(nth(1, args), [sym("imm-i"), 0])):
        return None
    else:
        k0 = xa_air_r2g_opnd_key(nth(0, args))
        k1 = xa_air_r2g_opnd_key(nth(1, args))
        if ((k0 is None) or (k1 is None)):
            return None
        elif (al_truthy(xa_air_r2g_comm_p(op)) and
            al_truthy(xa_air_r2g_str_lt(k1, k0, 0, al_len(k1), al_len(k0)))):
            return ("#bw|" + op + "|" + k1 + "|" + k0)
        else:
            return ("#bw|" + op + "|" + k0 + "|" + k1)

# Dom-prop fast-sub hook extending AIR-L GVN to `l.mul`, `l.xor`, `l.or`, `l.shr` (commutative canonicalized).
# Leaves `l.shl`/`l.sar`/`l.and` intact for pre-R2 `uiv2`/`r1-bce-win`/`r2-post-dom` pattern matchers; all 7 ops
# (`l.mul`, `l.xor`, `l.shr`, `l.shl`, `l.or`, `l.and`, `l.sar`) are GVN'd post-`uiv2` by `xa-air-opt-r2-gvn-fn`.
def xa_air_opt_r2_dp_bw_mul_sub(op, args, valtbl, add_m0):
    if (not (al_equal(op, "l.mul") or
        al_equal(op, "l.xor") or
        al_equal(op, "l.or") or
        al_equal(op, "l.shr"))):
        return None
    else:
        k = xa_air_r2g_expr_key(op, args, None)
        if (k is None):
            return None
        else:
            hit = add_m0.get(k)
            if (hit is None):
                return cons(sym("rec"), k)
            else:
                return cons(sym("hit"), hit)

# Intersects two availability maps, retaining `k -> v` only when both maps bind `k` to the exact same SSA name `v`.
# local
def xa_air_r2g_inter_ks(ks, m1, m2, out):
    if (ks is None):
        return out
    else:
        k = head(ks)
        v1 = m1.get(k)
        v2 = m2.get(k)
        return xa_air_r2g_inter_ks(tail(ks), m1, m2, (map_put(out, k, v1) if ((not (v2 is None)) and al_equal(v1, v2)) else out))

# Joins predecessor exit availability maps for a non-loop-header block; returns `(map)` if any predecessor is unvisited.
# local
def xa_air_r2g_join_preds(ps, exit_m, acc):
    if (ps is None):
        if (acc is None):
            return {}
        else:
            return acc
    else:
        em = exit_m.get(head(ps))
        if ((em is None) or al_num_eq(al_len(em), 0)):
            return {}
        elif (acc is None):
            return xa_air_r2g_join_preds(tail(ps), exit_m, em)
        else:
            n1 = al_len(acc)
            n2 = al_len(em)
            nx = (
                xa_air_r2g_inter_ks(map_keys(acc), acc, em, {})
                if (n1 <= n2)
                else xa_air_r2g_inter_ks(map_keys(em), em, acc, {})
            )
            if al_num_eq(al_len(nx), 0):
                return {}
            else:
                return xa_air_r2g_join_preds(tail(ps), exit_m, nx)

# Scans one block for GC-call-free commutative bitwise/mul/shift/select GVN; wipes `av` and `b1-av` at every call/alloc/safepoint.
# local
def xa_air_r2g_insts(insts: list[Any], i: int, n: int, av, b1_av, subst, acc, chg):
    if (i >= n):
        return [(xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else insts), av, subst, chg]
    else:
        ins0 = al_vec_ref(insts, i)
        ins = (ins0 if al_num_eq(al_len(subst), 0) else xa_air_opt_subst_inst(ins0, subst))
        sub_chg = al_bool((not al_eq(ins, ins0)))
        op = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
        attrs = xa_air_inst_attrs(ins)
        facts = xa_air_inst_facts(ins)
        dsts = xa_air_inst_dsts(ins)
        one = (pairp(dsts) and al_bool((tail(dsts) is None)))
        d0 = (xa_air_v_dst_name(head(dsts)) if al_truthy(one) else None)
        dty = (str(xa_air_v_dst_type(head(dsts))) if al_truthy(one) else "")
        keep_acc = (cons(ins, acc) if al_truthy(chg) else (cons(ins, xa_air_opt_gvn_prefix(insts, 0, i, None)) if al_truthy(sub_chg) else None))
        if (not al_truthy(xa_air_opt_l_dp_noncall_nogc_p(op, attrs))):
            return xa_air_r2g_insts(insts, al_wrap((i + 1)), n, {}, {}, subst, keep_acc, (chg if al_truthy(chg) else sub_chg))
        elif (al_truthy(one) and
            al_equal(dty, "i64") and
            (facts is None) and
            (attrs is None) and
            (not al_truthy(xa_air_opt_r2_hoisted_var_p(d0)))):
            k = xa_air_r2g_expr_key(op, xa_air_inst_args(ins), True)
            hit = (None if (k is None) else av.get(k))
            if (not (hit is None)):
                return xa_air_r2g_insts(insts, al_wrap((i + 1)), n, av, b1_av, map_put(subst, d0, [sym("var"), hit]), (acc if al_truthy(chg) else xa_air_opt_gvn_prefix(insts, 0, i, None)), True)
            elif (not (k is None)):
                return xa_air_r2g_insts(insts, al_wrap((i + 1)), n, map_put(av, k, d0), b1_av, subst, keep_acc, (chg if al_truthy(chg) else sub_chg))
            else:
                return xa_air_r2g_insts(insts, al_wrap((i + 1)), n, av, b1_av, subst, keep_acc, (chg if al_truthy(chg) else sub_chg))
        elif (al_truthy(one) and al_equal(dty, "b1") and (facts is None) and (attrs is None)):
            k = xa_air_r2g_cmp_key(op, xa_air_inst_args(ins))
            hit = (None if (k is None) else b1_av.get(k))
            if (not (hit is None)):
                return xa_air_r2g_insts(insts, al_wrap((i + 1)), n, av, b1_av, map_put(subst, d0, [sym("var"), hit]), (acc if al_truthy(chg) else xa_air_opt_gvn_prefix(insts, 0, i, None)), True)
            elif (not (k is None)):
                return xa_air_r2g_insts(insts, al_wrap((i + 1)), n, av, map_put(b1_av, k, d0), subst, keep_acc, (chg if al_truthy(chg) else sub_chg))
            else:
                return xa_air_r2g_insts(insts, al_wrap((i + 1)), n, av, b1_av, subst, keep_acc, (chg if al_truthy(chg) else sub_chg))
        else:
            return xa_air_r2g_insts(insts, al_wrap((i + 1)), n, av, b1_av, subst, keep_acc, (chg if al_truthy(chg) else sub_chg))

# Walks RPO blocks running `xa-air-r2g-insts` on non-cold blocks without ever stretching raw `i64` across calls/GC.
# local
def xa_air_r2g_rpo(rpo, blocks: list[Any], preds_m, inst_tgts, exit_m, subst, edits, chg):
    if (rpo is None):
        return [edits, subst, chg]
    else:
        b = head(rpo)
        blk = al_vec_ref(blocks, b)
        bat = xa_air_blk_attrs(blk)
        bnm = str(xa_air_blk_name(blk))
        cold_p = al_or(xa_air_v_has_attr_p(bat, "cold"), lambda: xa_air_v_has_attr_p(bat, "pwf-cold"))
        reset_p = (
            True
            if al_num_eq(b, 0)
            else (
                cold_p
                if al_truthy(cold_p)
                else al_or(
                    xa_air_v_has_attr_p(bat, "handler"),
                    lambda: al_or(xa_air_v_has_attr_p(bat, "loop-header"), lambda: al_bool((bnm in inst_tgts)))
                )
            )
        )
        av0 = ({} if al_truthy(reset_p) else xa_air_r2g_join_preds(preds_m.get(b), exit_m, None))
        iv = xa_air_blk_insts(blk)
        if al_truthy(cold_p):
            return xa_air_r2g_rpo(tail(rpo), blocks, preds_m, inst_tgts, map_put(exit_m, b, {}), subst, edits, chg)
        else:
            r = xa_air_r2g_insts(iv, 0, al_len(iv), av0, {}, subst, None, None)
            tm0 = xa_air_blk_term(blk)
            tm1 = (
                tm0
                if ((tm0 is None) or al_num_eq(al_len(nth(2, r)), 0))
                else xa_air_opt_subst_term(tm0, nth(2, r))
            )
            bchg = al_or(nth(3, r), lambda: al_bool((not al_eq(tm1, tm0))))
            ed1 = (
                map_put(edits, b, xa_air_mk_blk(b, xa_air_blk_name(blk), xa_air_blk_params(blk), nth(0, r), tm1, bat))
                if al_truthy(bchg)
                else edits
            )
            return xa_air_r2g_rpo(tail(rpo), blocks, preds_m, inst_tgts, map_put(exit_m, b, nth(1, r)), nth(2, r), ed1, (chg if al_truthy(chg) else bchg))

# Post-`uiv2`/post-`r2u` R2 AIR-L GVN for commutative `l.mul`/`l.xor`/`l.or`/`l.and`/`l.add` + shifts/sub/select.
# Strictly restricts cross-block reuse to GC-call-free dominating paths (R1-safe on x86-64 and AArch64).
def xa_air_opt_r2_gvn_fn(fn):
    if ((not al_truthy(xa_air_opt_loop_enabled_p(fn))) or
        al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "ffi-export"))):
        return fn
    else:
        blocks = xa_air_fn_blocks(fn)
        nb = al_len(blocks)
        if al_num_eq(nb, 0):
            return fn
        else:
            blkidx = xa_air_fn_blkidx(fn)
            pri = ([{}, [0], map_put({}, 0, 0)] if al_num_eq(nb, 1) else xa_air_opt_blks_pri(blocks, blkidx))
            inst_tgts = xa_air_dbp_inst_tgts_blks(blocks, 0, nb, {})
            r = xa_air_r2g_rpo(nth(1, pri), blocks, nth(0, pri), inst_tgts, {}, {}, {}, None)
            if (not al_truthy(nth(2, r))):
                return fn
            else:
                sm = nth(1, r)
                if ((al_len(sm) > 0) and (not al_truthy(xa_air_r2u_facts_clean_p(fn, blocks, sm)))):
                    return fn
                else:
                    b0 = xa_air_opt_h_merge_blks(blocks, 0, nb, nth(0, r), None)
                    b1 = (b0 if al_num_eq(al_len(sm), 0) else xa_air_opt_apply_subst_blks(b0, 0, nb, sm, None))
                    return xa_air_opt_dce_fn(xa_air_opt_rebuild_fn_bi(fn, b1, blkidx))

# Collects single-dst instruction defs (`def-m`) and packed-vector length loads (`plen-m`) across all blocks.
# local
def xa_air_r2t_prescan_is(insts: list[Any], i: int, n: int, valtbl, def_m, plen_m):
    if (i >= n):
        return cons(def_m, plen_m)
    else:
        ins = al_vec_ref(insts, i)
        ds = xa_air_inst_dsts(ins)
        one = (pairp(ds) and al_bool((tail(ds) is None)))
        d0 = (xa_air_v_dst_name(head(ds)) if al_truthy(one) else None)
        op = (xa_air_opt_licm_opstr(xa_air_inst_op(ins)) if al_truthy(one) else "")
        args = (xa_air_inst_args(ins) if al_truthy(one) else None)
        dm1 = (map_put(def_m, d0, ins) if al_truthy(one) else def_m)
        is_plen = (
            (
                (
                    (
                        (
                            (
                                (
                                    xa_air_opt_licm_pvec_kind_p(xa_air_v_val_facts(xa_air_v_op_arg1(nth(1, args)), valtbl))
                                    if al_equal(nth(2, args), [sym("imm-i"), 3])
                                    else None
                                )
                                if al_eq(xa_air_v_op_tag(nth(1, args)), sym("var"))
                                else None
                            )
                            if al_equal(str(xa_air_v_op_arg1(nth(0, args))), "i64")
                            else None
                        )
                        if al_eq(xa_air_v_op_tag(nth(0, args)), sym("imm-type"))
                        else None
                    )
                    if al_num_eq(xa_list_len(args), 3)
                    else None
                )
                if al_equal(op, "l.load")
                else None
            )
            if al_truthy(one)
            else None
        )
        return xa_air_r2t_prescan_is(insts, al_wrap((i + 1)), n, valtbl, dm1, (map_put(plen_m, d0, True) if al_truthy(is_plen) else plen_m))

# Block loop for `xa-air-r2t-prescan-is`.
# local
def xa_air_r2t_prescan(blocks: list[Any], b: int, nb: int, valtbl, def_m, plen_m):
    if (b >= nb):
        return cons(def_m, plen_m)
    else:
        iv = xa_air_blk_insts(al_vec_ref(blocks, b))
        r = xa_air_r2t_prescan_is(iv, 0, al_len(iv), valtbl, def_m, plen_m)
        return xa_air_r2t_prescan(blocks, al_wrap((b + 1)), nb, valtbl, head(r), tail(r))

# True when `vn` is provably bounded `|vn| <= lim` (used for overflow-free `(x + 8*k) >> 3` and narrowing folds).
# local
def xa_air_r2t_bounded_p(vn, def_m, valtbl, bnd_m, lim):
    if (vn in bnd_m):
        return al_bool((lim >= 1125899906842624))
    else:
        ins = def_m.get(vn)
        if (ins is None):
            return None
        else:
            op = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
            as_ = xa_air_inst_args(ins)
            if ((al_equal(op, "l.zext") or al_equal(op, "l.sext")) and al_num_eq(xa_list_len(as_), 2)):
                w = xa_air_opt_kb_width(xa_air_v_op_type(nth(1, as_), valtbl))
                return (al_bool((w > 0)) and al_bool((lim >= 4294967295)))
            elif (al_equal(op, "l.and") and al_num_eq(xa_list_len(as_), 2)):
                k = (xa_air_v_op_arg1(nth(1, as_)) if al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) else (xa_air_v_op_arg1(nth(0, as_)) if al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-i")) else None))
                return (numberp(k) and (al_bool((not f64p(k))) and (al_bool((k >= 0)) and al_bool((k <= lim)))))
            elif (al_equal(op, "l.val.bits") and pairp(as_) and al_eq(xa_air_v_op_tag(head(as_)), sym("var"))):
                fs = xa_air_v_val_facts(xa_air_v_op_arg1(head(as_)), valtbl)
                rg = (xa_air_opt_kb_param_rng(fs) if al_truthy(xa_air_v_has_fact_p(fs, "fix")) else None)
                return (pairp(rg) and (al_bool(((head(rg) * 8) >= (0 - lim))) and al_bool(((tail(rg) * 8) <= lim))))
            elif (al_equal(op, "l.shl") and
                al_num_eq(xa_list_len(as_), 2) and
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
                al_equal(nth(1, as_), [sym("imm-i"), 3])):
                return xa_air_r2t_bounded_p(xa_air_v_op_arg1(nth(0, as_)), def_m, valtbl, bnd_m, al_div(lim, 8))
            else:
                return None

# True when `vn` is provably in signed `i32` (`[-2^31, 2^31-1]`) or unsigned `[0, hi]` range.
# local
def xa_air_r2t_in_range_p(vn, def_m, valtbl, signed_i32, hi):
    ins = def_m.get(vn)
    if (ins is None):
        return None
    else:
        op = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        if (al_equal(op, "l.zext") and al_num_eq(xa_list_len(as_), 2)):
            w = xa_air_opt_kb_width(xa_air_v_op_type(nth(1, as_), valtbl))
            return (al_bool((w > 0)) and al_bool(((xa_air_opt_kb_pow2(w) - 1) <= hi)))
        elif (al_truthy(signed_i32) and al_equal(op, "l.sext") and al_num_eq(xa_list_len(as_), 2)):
            w = xa_air_opt_kb_width(xa_air_v_op_type(nth(1, as_), valtbl))
            return (al_bool((w > 0)) and al_bool((w <= 32)))
        elif (al_equal(op, "l.and") and al_num_eq(xa_list_len(as_), 2)):
            k = (xa_air_v_op_arg1(nth(1, as_)) if al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) else (xa_air_v_op_arg1(nth(0, as_)) if al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-i")) else None))
            return (numberp(k) and (al_bool((not f64p(k))) and (al_bool((k >= 0)) and al_bool((k <= hi)))))
        else:
            return None

# True when `vn` has low 3 bits provably zero (`l.and _ (8*m)` or `l.val.bits` of `fix`).
# local
def xa_air_r2t_tag0_p(vn, def_m, valtbl):
    ins = def_m.get(vn)
    if (ins is None):
        return None
    else:
        op = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        if (al_equal(op, "l.val.bits") and pairp(as_) and al_eq(xa_air_v_op_tag(head(as_)), sym("var"))):
            return xa_air_v_has_fact_p(xa_air_v_val_facts(xa_air_v_op_arg1(head(as_)), valtbl), "fix")
        elif (al_equal(op, "l.and") and al_num_eq(xa_list_len(as_), 2)):
            k = (xa_air_v_op_arg1(nth(1, as_)) if al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) else (xa_air_v_op_arg1(nth(0, as_)) if al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-i")) else None))
            return (numberp(k) and (al_bool((not f64p(k))) and al_bool(al_num_eq((k % 8), 0))))
        else:
            return None

# Matches `(l.add (var x) (i c))` / `(l.add (i c) (var x))` / `(l.sub (var x) (i c))` with `c = 8*k`, `|c| <= 2^56`.
# Returns `(cons xn k)` or nil.
# local
def xa_air_r2t_match_add8k(ins):
    if (ins is None):
        return None
    else:
        op = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        if (not ((al_equal(op, "l.add") or al_equal(op, "l.sub")) and al_num_eq(xa_list_len(as_), 2))):
            return None
        else:
            a0 = nth(0, as_)
            a1 = nth(1, as_)
            p = (cons(
                xa_air_v_op_arg1(a0),
                ((0 - xa_air_v_op_arg1(a1)) if al_equal(op, "l.sub") else xa_air_v_op_arg1(a1))
            ) if (al_eq(xa_air_v_op_tag(a0), sym("var")) and al_eq(xa_air_v_op_tag(a1), sym("imm-i"))) else (cons(xa_air_v_op_arg1(a1), xa_air_v_op_arg1(a0)) if (al_equal(op, "l.add") and
                al_eq(xa_air_v_op_tag(a1), sym("var")) and
                al_eq(xa_air_v_op_tag(a0), sym("imm-i"))) else None))
            if (pairp(p) and
                numberp(tail(p)) and
                (not f64p(tail(p))) and
                al_num_eq((tail(p) % 8), 0) and
                (tail(p) >= -72057594037927936) and
                (tail(p) <= 72057594037927936)):
                return cons(head(p), al_div(tail(p), 8))
            else:
                return None

# Counts all uses of SSA variable `vn` across instructions and terminators of `blocks[b..nb)`.
# local
def xa_air_r2t_total_uses(blocks: list[Any], b: int, nb: int, vn, acc: int) -> int:
    if (b >= nb):
        return acc
    else:
        blk = al_vec_ref(blocks, b)
        iv = xa_air_blk_insts(blk)
        a1 = xa_air_r2t_uses_is(iv, 0, al_len(iv), vn, acc)
        tm = xa_air_blk_term(blk)
        a2 = (a1 if (tm is None) else xa_air_uiv_count_ops(xa_air_term_args(tm), vn, a1))
        return xa_air_r2t_total_uses(blocks, al_wrap((b + 1)), nb, vn, a2)

# Counts uses of `vn` across `insts[i..n)`.
# local
def xa_air_r2t_uses_is(insts: list[Any], i: int, n: int, vn, acc: int) -> int:
    if (i >= n):
        return acc
    else:
        return xa_air_r2t_uses_is(insts, al_wrap((i + 1)), n, vn, xa_air_uiv_count_ops(xa_air_inst_args(al_vec_ref(insts, i)), vn, acc))

# True when instruction `ins` is a single-occurrence foldable `l.loadx`/`l.storex` index use of `vn` with `0 <= d + k*sc <= 4095`.
# local
def xa_air_r2t_foldable_memx_p(ins, vn, k) -> bool:
    op = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
    args = xa_air_inst_args(ins)
    al = xa_list_len(args)
    is_ld = al_equal(op, "l.loadx")
    is_st = al_equal(op, "l.storex")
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
                                                lambda sc:
                                                    (
                                                        lambda has_d:
                                                            (
                                                                lambda d:
                                                                    (
                                                                        numberp(sc) and
                                                                        (
                                                                            al_bool((not f64p(sc))) and
                                                                            (
                                                                                (
                                                                                    al_bool(al_num_eq(sc, 1)) or
                                                                                    (al_bool(al_num_eq(sc, 2)) or (al_bool(al_num_eq(sc, 4)) or al_bool(al_num_eq(sc, 8))))
                                                                                ) and
                                                                                (
                                                                                    numberp(d) and
                                                                                    (
                                                                                        al_bool((not f64p(d))) and
                                                                                        (al_bool(((d + (k * sc)) >= 0)) and al_bool(((d + (k * sc)) <= 4095)))
                                                                                    )
                                                                                )
                                                                            )
                                                                        )
                                                                    )
                                                            )((0 if (not al_truthy(has_d)) else (xa_air_v_op_arg1(nth(4, args)) if al_eq(xa_air_v_op_tag(nth(4, args)), sym("imm-i")) else -1)))
                                                    )((al_bool(al_num_eq(al, 5)) if al_truthy(is_ld) else al_bool(al_num_eq(al, 6))))
                                            )(xa_air_v_op_arg1(nth(3, args)))
                                            if al_truthy((
                                                is_ld
                                                if al_truthy(is_ld)
                                                else al_bool((not al_truthy(xa_air_uiv_ops_mention_p([(nth(5, args) if al_num_eq(al, 6) else nth(4, args))], vn, "__none__"))))
                                            ))
                                            else None
                                        )
                                        if (not al_truthy(xa_air_uiv_ops_mention_p([nth(1, args)], vn, "__none__")))
                                        else None
                                    )
                                    if al_eq(xa_air_v_op_tag(nth(3, args)), sym("imm-i"))
                                    else None
                                )
                                if al_equal(xa_air_v_op_arg1(nth(2, args)), vn)
                                else None
                            )
                            if al_eq(xa_air_v_op_tag(nth(2, args)), sym("var"))
                            else None
                        )
                        if al_eq(xa_air_v_op_tag(nth(0, args)), sym("imm-type"))
                        else None
                    )
                    if al_truthy((
                        (al_bool(al_num_eq(al, 4)) or al_bool(al_num_eq(al, 5)))
                        if al_truthy(is_ld)
                        else (al_bool(al_num_eq(al, 5)) or al_bool(al_num_eq(al, 6)))
                    ))
                    else None
                )
                if (xa_air_inst_attrs(ins) is None)
                else None
            )
            if (xa_air_inst_facts(ins) is None)
            else None
        )
        if al_truthy((is_ld if al_truthy(is_ld) else is_st))
        else None
    )

# Scans `insts[i..n)` stopping at the first call/GC barrier; returns `(cons count hit-barrier-p)` (`-1` on non-foldable use).
# local
def xa_air_r2t_gcfree_is(insts: list[Any], i: int, n: int, vn, k, acc: int):
    if (i >= n):
        return cons(acc, None)
    else:
        ins = al_vec_ref(insts, i)
        op = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
        if (not al_truthy(xa_air_opt_l_dp_noncall_nogc_p(op, xa_air_inst_attrs(ins)))):
            return cons(acc, True)
        elif (not al_truthy(xa_air_uiv_ops_mention_p(xa_air_inst_args(ins), vn, "__none__"))):
            return xa_air_r2t_gcfree_is(insts, al_wrap((i + 1)), n, vn, k, acc)
        elif al_truthy(xa_air_r2t_foldable_memx_p(ins, vn, k)):
            return xa_air_r2t_gcfree_is(insts, al_wrap((i + 1)), n, vn, k, al_wrap((acc + 1)))
        else:
            return cons(-1, True)

# Walks single-pred GC-free successor blocks from `(cur-b, cur-i)` counting foldable `l.loadx`/`l.storex` uses of `vn`.
# local
def xa_air_r2t_gcfree_wl(wl, blocks: list[Any], blkidx, preds_m, vn, k, acc: int, fuel: int) -> int:
    if ((wl is None) or (fuel <= 0)):
        return acc
    else:
        it = head(wl)
        b = head(it)
        i0 = tail(it)
        blk = al_vec_ref(blocks, b)
        iv = xa_air_blk_insts(blk)
        sr = xa_air_r2t_gcfree_is(iv, i0, al_len(iv), vn, k, acc)
        if (head(sr) < 0):
            return -1
        elif al_truthy(tail(sr)):
            return xa_air_r2t_gcfree_wl(tail(wl), blocks, blkidx, preds_m, vn, k, head(sr), al_wrap((fuel - 1)))
        else:
            tm = xa_air_blk_term(blk)
            top = ("" if (tm is None) else str(xa_air_term_op(tm)))
            tas = (None if (tm is None) else xa_air_term_args(tm))
            nwl = xa_air_r2t_push_sp_succs(top, tas, blocks, blkidx, preds_m, tail(wl))
            return xa_air_r2t_gcfree_wl(nwl, blocks, blkidx, preds_m, vn, k, head(sr), al_wrap((fuel - 1)))

# Pushes single-pred non-loop non-cold `jump`/`br` target blocks onto worklist `wl`.
# local
def xa_air_r2t_push_sp_succs(top, tas, blocks: list[Any], blkidx, preds_m, wl):
    refs = ([head(tas)] if (al_equal(top, "jump") and pairp(tas)) else ([nth(1, tas), nth(2, tas)] if (al_equal(top, "br") and (xa_list_len(tas) >= 3)) else None))
    return xa_air_r2t_push_refs(refs, blocks, blkidx, preds_m, wl)

# Appends eligible single-pred target blocks from `refs` onto `wl`.
# local
def xa_air_r2t_push_refs(refs, blocks: list[Any], blkidx, preds_m, wl):
    if (refs is None):
        return wl
    else:
        r = head(refs)
        tid = (blkidx.get(str(xa_air_v_op_arg1(r))) if al_eq(xa_air_v_op_tag(r), sym("blk-ref")) else None)
        ps = (None if (tid is None) else preds_m.get(tid))
        ok = (
            (
                (
                    (
                        lambda at:
                            (
                                al_bool((not al_truthy(xa_air_v_has_attr_p(at, "cold")))) and
                                (
                                    al_bool((not al_truthy(xa_air_v_has_attr_p(at, "pwf-cold")))) and
                                    (
                                        al_bool((not al_truthy(xa_air_v_has_attr_p(at, "handler")))) and
                                        al_bool((not al_truthy(xa_air_v_has_attr_p(at, "loop-header"))))
                                    )
                                )
                            )
                    )(xa_air_blk_attrs(al_vec_ref(blocks, tid)))
                    if (tail(ps) is None)
                    else None
                )
                if pairp(ps)
                else None
            )
            if (not (tid is None))
            else None
        )
        return xa_air_r2t_push_refs(tail(refs), blocks, blkidx, preds_m, (cons(cons(tid, 0), wl) if al_truthy(ok) else wl))

# True iff every use of `vn` in the whole function is a foldable `l.loadx`/`l.storex` index reachable without crossing a call/GC.
# local
def xa_air_r2t_all_memx_uses_p(blocks: list[Any], nb: int, cur_b: int, cur_i: int, blkidx, preds_m, vn, k) -> bool:
    tot = xa_air_r2t_total_uses(blocks, 0, nb, vn, 0)
    if (tot <= 0):
        return None
    else:
        return al_bool(al_num_eq(xa_air_r2t_gcfree_wl([cons(cur_b, al_wrap((cur_i + 1)))], blocks, blkidx, preds_m, vn, k, 0, 12), tot))

# Matches `(= (d0 i64) (l.sar (var a) (i 3)))` where `a = x + 8*k` (defined in GC-free `ng-def`) and `x` cannot wrap 64-bit signed.
# Returns `(list new-insts-rev tmp-id sar3-av1 addk-m1)` or nil.
# local
def xa_air_r2t_try_sar3_add(d0, dsts, isrc, args, blocks: list[Any], nb: int, cur_b: int, cur_i: int, blkidx, preds_m, def_m, ng_def, valtbl, bnd_m, sar3_av, addk_m, tmp: int):
    if (not (al_num_eq(xa_list_len(args), 2) and
        al_eq(xa_air_v_op_tag(nth(0, args)), sym("var")) and
        al_equal(nth(1, args), [sym("imm-i"), 3]))):
        return None
    else:
        ak = xa_air_r2t_match_add8k(ng_def.get(xa_air_v_op_arg1(nth(0, args))))
        if ((ak is None) or
            (not al_truthy(xa_air_r2t_bounded_p(head(ak), def_m, valtbl, bnd_m, 1152921504606846975)))):
            return None
        else:
            xn = head(ak)
            k = tail(ak)
            dx_ng = ng_def.get(xn)
            dx = def_m.get(xn)
            dxop_ng = ("" if (dx_ng is None) else xa_air_opt_licm_opstr(xa_air_inst_op(dx_ng)))
            dxas_ng = (None if (dx_ng is None) else xa_air_inst_args(dx_ng))
            dxop = ("" if (dx is None) else xa_air_opt_licm_opstr(xa_air_inst_op(dx)))
            hit = sar3_av.get(xn)
            if (al_equal(dxop_ng, "l.shl") and
                al_num_eq(xa_list_len(dxas_ng), 2) and
                al_eq(xa_air_v_op_tag(nth(0, dxas_ng)), sym("var")) and
                al_equal(nth(1, dxas_ng), [sym("imm-i"), 3]) and
                al_truthy(xa_air_r2t_bounded_p(xa_air_v_op_arg1(nth(0, dxas_ng)), def_m, valtbl, bnd_m, 144115188075855871))):
                yn = xa_air_v_op_arg1(nth(0, dxas_ng))
                ni = xa_air_mk_inst(dsts, "l.add", [[sym("var"), yn], [sym("imm-i"), k]], None, isrc, None)
                return [[ni], tmp, sar3_av, map_put(addk_m, d0, cons(yn, k))]
            elif (not (hit is None)):
                ni = xa_air_mk_inst(dsts, "l.add", [[sym("var"), hit], [sym("imm-i"), k]], None, isrc, None)
                return [[ni], tmp, sar3_av, map_put(addk_m, d0, cons(hit, k))]
            elif (al_equal(dxop_ng, "l.and") and
                al_num_eq(xa_list_len(dxas_ng), 2) and
                al_eq(xa_air_v_op_tag(nth(0, dxas_ng)), sym("var")) and
                al_eq(xa_air_v_op_tag(nth(1, dxas_ng)), sym("imm-i")) and
                al_truthy((
                    lambda m:
                        (
                            numberp(m) and
                            (
                                al_bool((not f64p(m))) and
                                (al_bool((m >= 0)) and (al_bool((m <= 1152921504606846975)) and al_bool(al_num_eq((m % 8), 0))))
                            )
                        )
                )(xa_air_v_op_arg1(nth(1, dxas_ng)))) and
                al_truthy(xa_air_r2t_all_memx_uses_p(blocks, nb, cur_b, cur_i, blkidx, preds_m, d0, k))):
                zn = xa_air_v_op_arg1(nth(0, dxas_ng))
                m = xa_air_v_op_arg1(nth(1, dxas_ng))
                dz = ng_def.get(zn)
                dzop = ("" if (dz is None) else xa_air_opt_licm_opstr(xa_air_inst_op(dz)))
                dzas = (None if (dz is None) else xa_air_inst_args(dz))
                if (al_equal(dzop, "l.sar") and
                    al_num_eq(xa_list_len(dzas), 2) and
                    al_eq(xa_air_v_op_tag(nth(0, dzas)), sym("var")) and
                    al_eq(xa_air_v_op_tag(nth(1, dzas)), sym("imm-i")) and
                    al_truthy((
                        lambda s:
                            (numberp(s) and (al_bool((not f64p(s))) and (al_bool((s >= 1)) and al_bool((s <= 60)))))
                    )(xa_air_v_op_arg1(nth(1, dzas))))):
                    s = xa_air_v_op_arg1(nth(1, dzas))
                    fr1 = xa_air_opt_fresh_var("_r2ts_", tmp, valtbl)
                    fr2 = xa_air_opt_fresh_var("_r2tm_", tail(fr1), valtbl)
                    i1 = xa_air_mk_inst(
                        [[head(fr1), "i64"]],
                        "l.sar",
                        [nth(0, dzas), [sym("imm-i"), al_wrap((s + 3))]],
                        None,
                        isrc,
                        None
                    )
                    i2 = xa_air_mk_inst(
                        [[head(fr2), "i64"]],
                        "l.and",
                        [[sym("var"), head(fr1)], [sym("imm-i"), al_div(m, 8)]],
                        None,
                        isrc,
                        None
                    )
                    i3 = xa_air_mk_inst(dsts, "l.add", [[sym("var"), head(fr2)], [sym("imm-i"), k]], None, isrc, None)
                    return [[i3, i2, i1], tail(fr2), map_put(sar3_av, xn, head(fr2)), map_put(addk_m, d0, cons(head(fr2), k))]
                else:
                    return None
            elif (al_equal(dxop, "l.val.bits") and
                al_truthy(xa_air_r2t_all_memx_uses_p(blocks, nb, cur_b, cur_i, blkidx, preds_m, d0, k))):
                fr = xa_air_opt_fresh_var("_r2tu_", tmp, valtbl)
                i1 = xa_air_mk_inst(
                    [[head(fr), "i64"]],
                    "l.sar",
                    [[sym("var"), xn], [sym("imm-i"), 3]],
                    None,
                    isrc,
                    None
                )
                i2 = xa_air_mk_inst(dsts, "l.add", [[sym("var"), head(fr)], [sym("imm-i"), k]], None, isrc, None)
                return [[i2, i1], tail(fr), map_put(sar3_av, xn, head(fr)), map_put(addk_m, d0, cons(head(fr), k))]
            else:
                return None

# Folds `(l.loadx/l.storex T base (var idx) sc [d] [val])` when `idx -> (base_idx . k)` in `addk-m` and `0 <= d+k*sc <= 4095`.
# local
def xa_air_r2t_fold_memx(ins, op, args, addk_m):
    is_ld = al_equal(op, "l.loadx")
    n = xa_list_len(args)
    ok_n = (
        (al_bool(al_num_eq(n, 4)) or al_bool(al_num_eq(n, 5)))
        if al_truthy(is_ld)
        else (al_bool(al_num_eq(n, 5)) or al_bool(al_num_eq(n, 6)))
    )
    if (not (al_truthy(ok_n) and
        (xa_air_inst_facts(ins) is None) and
        (xa_air_inst_attrs(ins) is None) and
        al_eq(xa_air_v_op_tag(nth(0, args)), sym("imm-type")) and
        al_eq(xa_air_v_op_tag(nth(2, args)), sym("var")) and
        al_eq(xa_air_v_op_tag(nth(3, args)), sym("imm-i")))):
        return None
    else:
        hit = addk_m.get(xa_air_v_op_arg1(nth(2, args)))
        sc = xa_air_v_op_arg1(nth(3, args))
        has_d = (al_bool(al_num_eq(n, 5)) if al_truthy(is_ld) else al_bool(al_num_eq(n, 6)))
        d = (0 if (not al_truthy(has_d)) else (xa_air_v_op_arg1(nth(4, args)) if al_eq(xa_air_v_op_tag(nth(4, args)), sym("imm-i")) else None))
        if ((hit is None) or
            (d is None) or
            (not numberp(sc)) or
            f64p(sc) or
            (not (al_num_eq(sc, 1) or al_num_eq(sc, 2) or al_num_eq(sc, 4) or al_num_eq(sc, 8)))):
            return None
        else:
            nd = (d + (tail(hit) * sc))
            if ((nd >= 0) and (nd <= 4095)):
                return xa_air_mk_inst(
                    xa_air_inst_dsts(ins),
                    op,
                    (
                        [nth(0, args), nth(1, args), [sym("var"), head(hit)], nth(3, args), [sym("imm-i"), nd]]
                        if al_truthy(is_ld)
                        else [
                            nth(0, args),
                            nth(1, args),
                            [sym("var"), head(hit)],
                            nth(3, args),
                            [sym("imm-i"), nd],
                            (nth(5, args) if al_truthy(has_d) else nth(4, args))
                        ]
                    ),
                    None,
                    xa_air_inst_src(ins),
                    None
                )
            else:
                return None

# Rewrites signed compare `(cmp (l.shl narrow 3) tag0_var)` -> `(cmp narrow tag0_sar3)` when `tag0_sar3` already exists.
# local
def xa_air_r2t_try_cmp_shl3(ins, op, args, def_m, valtbl, bnd_m, sar3_av):
    if (not ((al_equal(op, "l.eq") or
            al_equal(op, "l.ne") or
            al_equal(op, "l.lt") or
            al_equal(op, "l.le") or
            al_equal(op, "l.gt") or
            al_equal(op, "l.ge")) and
        al_num_eq(xa_list_len(args), 2) and
        (xa_air_inst_facts(ins) is None) and
        al_truthy(xa_air_opt_l_sr_cmp_attrs_ok_p(xa_air_inst_attrs(ins))) and
        al_eq(xa_air_v_op_tag(nth(0, args)), sym("var")) and
        al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")))):
        return None
    else:
        v0 = xa_air_v_op_arg1(nth(0, args))
        v1 = xa_air_v_op_arg1(nth(1, args))
        d0 = def_m.get(v0)
        d1 = def_m.get(v1)
        s0 = (
            al_bool((not (d0 is None))) and
            (
                al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(d0)), "l.shl") and
                (
                    al_bool(al_num_eq(xa_list_len(xa_air_inst_args(d0)), 2)) and
                    (
                        al_eq(xa_air_v_op_tag(nth(0, xa_air_inst_args(d0))), sym("var")) and
                        al_equal(nth(1, xa_air_inst_args(d0)), [sym("imm-i"), 3])
                    )
                )
            )
        )
        s1 = (
            al_bool((not al_truthy(s0))) and
            (
                al_bool((not (d1 is None))) and
                (
                    al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(d1)), "l.shl") and
                    (
                        al_bool(al_num_eq(xa_list_len(xa_air_inst_args(d1)), 2)) and
                        (
                            al_eq(xa_air_v_op_tag(nth(0, xa_air_inst_args(d1))), sym("var")) and
                            al_equal(nth(1, xa_air_inst_args(d1)), [sym("imm-i"), 3])
                        )
                    )
                )
            )
        )
        if (al_truthy(s0) and al_truthy(xa_air_r2t_tag0_p(v1, def_m, valtbl)) and (v1 in sar3_av)):
            n0 = xa_air_v_op_arg1(nth(0, xa_air_inst_args(d0)))
            if al_truthy(xa_air_r2t_bounded_p(n0, def_m, valtbl, bnd_m, 1152921504606846975)):
                return xa_air_mk_inst(
                    xa_air_inst_dsts(ins),
                    op,
                    [[sym("var"), n0], [sym("var"), sar3_av.get(v1)]],
                    None,
                    xa_air_inst_src(ins),
                    None
                )
            else:
                return None
        elif (al_truthy(s1) and al_truthy(xa_air_r2t_tag0_p(v0, def_m, valtbl)) and (v0 in sar3_av)):
            n1 = xa_air_v_op_arg1(nth(0, xa_air_inst_args(d1)))
            if al_truthy(xa_air_r2t_bounded_p(n1, def_m, valtbl, bnd_m, 1152921504606846975)):
                return xa_air_mk_inst(
                    xa_air_inst_dsts(ins),
                    op,
                    [[sym("var"), sar3_av.get(v0)], [sym("var"), n1]],
                    None,
                    xa_air_inst_src(ins),
                    None
                )
            else:
                return None
        else:
            return None

# Redundant width-mask / ext-of-trunc elimination (`l.and (l.zext narrow) full_mask`, `l.trunc (l.and x full_mask)`,
# `l.sext/l.zext (l.trunc x)` when `x` already fits). Returns `('sub . var)`, `('inst . nins)`, or nil.
# local
def xa_air_r2t_try_narrow(ins, op, args, dty, def_m, valtbl, and_m, tr_m):
    if ((not (xa_air_inst_facts(ins) is None)) or (not (xa_air_inst_attrs(ins) is None))):
        return None
    elif (al_equal(op, "l.and") and al_equal(dty, "i64") and al_num_eq(xa_list_len(args), 2)):
        a0 = nth(0, args)
        a1 = nth(1, args)
        pr = (cons(xa_air_v_op_arg1(a0), xa_air_v_op_arg1(a1)) if (al_eq(xa_air_v_op_tag(a0), sym("var")) and al_eq(xa_air_v_op_tag(a1), sym("imm-i"))) else (cons(xa_air_v_op_arg1(a1), xa_air_v_op_arg1(a0)) if (al_eq(xa_air_v_op_tag(a1), sym("var")) and al_eq(xa_air_v_op_tag(a0), sym("imm-i"))) else None))
        di = (None if (pr is None) else def_m.get(head(pr)))
        if ((not (di is None)) and
            al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(di)), "l.zext") and
            al_num_eq(xa_list_len(xa_air_inst_args(di)), 2)):
            w = xa_air_opt_kb_width(xa_air_v_op_type(nth(1, xa_air_inst_args(di)), valtbl))
            full = ((xa_air_opt_kb_pow2(w) - 1) if (w > 0) else 0)
            if ((w > 0) and
                al_truthy(xa_air_opt_kb_word_p(tail(pr))) and
                al_num_eq(xa_air_opt_kb_and(tail(pr), full), full)):
                return cons(sym("sub"), head(pr))
            else:
                return None
        else:
            return None
    elif (al_equal(op, "l.trunc") and
        al_num_eq(xa_list_len(args), 2) and
        al_eq(xa_air_v_op_tag(nth(1, args)), sym("var"))):
        w = xa_air_opt_kb_width(dty)
        hit = (and_m.get(xa_air_v_op_arg1(nth(1, args))) if (w > 0) else None)
        full = ((xa_air_opt_kb_pow2(w) - 1) if (w > 0) else 0)
        if (pairp(hit) and al_num_eq(xa_air_opt_kb_and(tail(hit), full), full)):
            return cons(
                sym("inst"),
                xa_air_mk_inst(
                    xa_air_inst_dsts(ins),
                    "l.trunc",
                    [nth(0, args), [sym("var"), head(hit)]],
                    None,
                    xa_air_inst_src(ins),
                    None
                )
            )
        else:
            return None
    elif ((al_equal(op, "l.sext") or al_equal(op, "l.zext")) and
        al_equal(dty, "i64") and
        al_num_eq(xa_list_len(args), 2) and
        al_eq(xa_air_v_op_tag(nth(1, args)), sym("var"))):
        hit = tr_m.get(xa_air_v_op_arg1(nth(1, args)))
        if (hit is None):
            return None
        else:
            tw = head(hit)
            xv = tail(hit)
            if (al_equal(op, "l.sext") and
                al_num_eq(tw, 32) and
                al_truthy(xa_air_r2t_in_range_p(xv, def_m, valtbl, True, 2147483647))):
                return cons(sym("sub"), xv)
            elif (al_equal(op, "l.zext") and
                al_num_eq(tw, 8) and
                al_truthy(xa_air_r2t_in_range_p(xv, def_m, valtbl, None, 255))):
                return cons(sym("sub"), xv)
            elif (al_equal(op, "l.zext") and
                al_num_eq(tw, 32) and
                al_truthy(xa_air_r2t_in_range_p(xv, def_m, valtbl, None, 4294967295))):
                return cons(sym("sub"), xv)
            else:
                return None
    else:
        return None

# Single-block instruction pass for `xa-air-opt-r2-tvec-clean-fn` (wipes GC-sensitive state on any call/safepoint).
# local
def xa_air_r2t_insts(insts: list[Any], i: int, n: int, blocks: list[Any], nb: int, cur_b: int, blkidx, preds_m, def_m, ng_def, valtbl, bnd_m, sar3_av, addk_m, and_m, tr_m, subst, tmp: int, acc, chg):
    if (i >= n):
        return [
            (xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else insts),
            ng_def,
            sar3_av,
            addk_m,
            and_m,
            tr_m,
            subst,
            tmp,
            chg
        ]
    else:
        ins0 = al_vec_ref(insts, i)
        ins = (ins0 if al_num_eq(al_len(subst), 0) else xa_air_opt_subst_inst(ins0, subst))
        sub_chg = al_bool((not al_eq(ins, ins0)))
        op = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
        args = xa_air_inst_args(ins)
        attrs = xa_air_inst_attrs(ins)
        facts = xa_air_inst_facts(ins)
        dsts = xa_air_inst_dsts(ins)
        one = (pairp(dsts) and al_bool((tail(dsts) is None)))
        d0 = (xa_air_v_dst_name(head(dsts)) if al_truthy(one) else None)
        dty = (str(xa_air_v_dst_type(head(dsts))) if al_truthy(one) else "")
        ng1 = (map_put(ng_def, d0, ins) if al_truthy(one) else ng_def)
        keep_acc = (cons(ins, acc) if al_truthy(chg) else (cons(ins, xa_air_opt_gvn_prefix(insts, 0, i, None)) if al_truthy(sub_chg) else None))
        if (not al_truthy(xa_air_opt_l_dp_noncall_nogc_p(op, attrs))):
            return xa_air_r2t_insts(insts, al_wrap((i + 1)), n, blocks, nb, cur_b, blkidx, preds_m, def_m, {}, valtbl, bnd_m, {}, {}, {}, {}, subst, tmp, keep_acc, (chg if al_truthy(chg) else sub_chg))
        elif (al_truthy(one) and
            al_equal(op, "l.sar") and
            al_equal(dty, "i64") and
            (facts is None) and
            (attrs is None)):
            sr = xa_air_r2t_try_sar3_add(d0, dsts, xa_air_inst_src(ins), args, blocks, nb, cur_b, i, blkidx, preds_m, def_m, ng_def, valtbl, bnd_m, sar3_av, addk_m, tmp)
            if (not (sr is None)):
                pfx = (acc if al_truthy(chg) else xa_air_opt_gvn_prefix(insts, 0, i, None))
                return xa_air_r2t_insts(insts, al_wrap((i + 1)), n, blocks, nb, cur_b, blkidx, preds_m, def_m, ng_def, valtbl, bnd_m, nth(2, sr), nth(3, sr), and_m, tr_m, subst, nth(1, sr), xa_append_fast(nth(0, sr), pfx), True)
            else:
                s1 = (
                    map_put(sar3_av, xa_air_v_op_arg1(nth(0, args)), d0)
                    if (al_num_eq(xa_list_len(args), 2) and
                        al_eq(xa_air_v_op_tag(nth(0, args)), sym("var")) and
                        al_equal(nth(1, args), [sym("imm-i"), 3]))
                    else sar3_av
                )
                return xa_air_r2t_insts(insts, al_wrap((i + 1)), n, blocks, nb, cur_b, blkidx, preds_m, def_m, ng1, valtbl, bnd_m, s1, addk_m, and_m, tr_m, subst, tmp, keep_acc, (chg if al_truthy(chg) else sub_chg))
        elif ((al_equal(op, "l.loadx") or al_equal(op, "l.storex")) and (al_len(addk_m) > 0)):
            mf = xa_air_r2t_fold_memx(ins, op, args, addk_m)
            if (not (mf is None)):
                return xa_air_r2t_insts(insts, al_wrap((i + 1)), n, blocks, nb, cur_b, blkidx, preds_m, def_m, ng1, valtbl, bnd_m, sar3_av, addk_m, and_m, tr_m, subst, tmp, cons(mf, (acc if al_truthy(chg) else xa_air_opt_gvn_prefix(insts, 0, i, None))), True)
            else:
                return xa_air_r2t_insts(insts, al_wrap((i + 1)), n, blocks, nb, cur_b, blkidx, preds_m, def_m, ng1, valtbl, bnd_m, sar3_av, addk_m, and_m, tr_m, subst, tmp, keep_acc, (chg if al_truthy(chg) else sub_chg))
        elif (al_truthy(one) and al_equal(dty, "b1") and (al_len(sar3_av) > 0)):
            cf = xa_air_r2t_try_cmp_shl3(ins, op, args, ng_def, valtbl, bnd_m, sar3_av)
            if (not (cf is None)):
                return xa_air_r2t_insts(insts, al_wrap((i + 1)), n, blocks, nb, cur_b, blkidx, preds_m, def_m, ng1, valtbl, bnd_m, sar3_av, addk_m, and_m, tr_m, subst, tmp, cons(cf, (acc if al_truthy(chg) else xa_air_opt_gvn_prefix(insts, 0, i, None))), True)
            else:
                return xa_air_r2t_insts(insts, al_wrap((i + 1)), n, blocks, nb, cur_b, blkidx, preds_m, def_m, ng1, valtbl, bnd_m, sar3_av, addk_m, and_m, tr_m, subst, tmp, keep_acc, (chg if al_truthy(chg) else sub_chg))
        elif (al_truthy(one) and
            (al_equal(op, "l.and") or
                al_equal(op, "l.trunc") or
                al_equal(op, "l.sext") or
                al_equal(op, "l.zext"))):
            nr = xa_air_r2t_try_narrow(ins, op, args, dty, ng_def, valtbl, and_m, tr_m)
            if (pairp(nr) and al_eq(head(nr), sym("sub"))):
                return xa_air_r2t_insts(insts, al_wrap((i + 1)), n, blocks, nb, cur_b, blkidx, preds_m, def_m, ng_def, valtbl, bnd_m, sar3_av, addk_m, and_m, tr_m, map_put(subst, d0, [sym("var"), tail(nr)]), tmp, (acc if al_truthy(chg) else xa_air_opt_gvn_prefix(insts, 0, i, None)), True)
            elif (pairp(nr) and al_eq(head(nr), sym("inst"))):
                return xa_air_r2t_insts(insts, al_wrap((i + 1)), n, blocks, nb, cur_b, blkidx, preds_m, def_m, ng1, valtbl, bnd_m, sar3_av, addk_m, and_m, tr_m, subst, tmp, cons(tail(nr), (acc if al_truthy(chg) else xa_air_opt_gvn_prefix(insts, 0, i, None))), True)
            else:
                and1 = (
                    map_put(and_m, d0, cons(xa_air_v_op_arg1(nth(0, args)), xa_air_v_op_arg1(nth(1, args))))
                    if (al_equal(op, "l.and") and
                        al_equal(dty, "i64") and
                        al_num_eq(xa_list_len(args), 2) and
                        al_eq(xa_air_v_op_tag(nth(0, args)), sym("var")) and
                        al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i")) and
                        al_truthy(xa_air_opt_kb_word_p(xa_air_v_op_arg1(nth(1, args)))))
                    else and_m
                )
                tr1 = (
                    map_put(tr_m, d0, cons(xa_air_opt_kb_width(dty), xa_air_v_op_arg1(nth(1, args))))
                    if (al_equal(op, "l.trunc") and
                        al_num_eq(xa_list_len(args), 2) and
                        al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")) and
                        al_equal(str(xa_air_v_op_type(nth(1, args), valtbl)), "i64") and
                        (xa_air_opt_kb_width(dty) > 0))
                    else tr_m
                )
                return xa_air_r2t_insts(insts, al_wrap((i + 1)), n, blocks, nb, cur_b, blkidx, preds_m, def_m, ng1, valtbl, bnd_m, sar3_av, addk_m, and1, tr1, subst, tmp, keep_acc, (chg if al_truthy(chg) else sub_chg))
        else:
            ak1 = (
                (
                    lambda a0, a1:
                        (map_put(addk_m, d0, cons(
                            xa_air_v_op_arg1(a0),
                            ((0 - xa_air_v_op_arg1(a1)) if al_equal(op, "l.sub") else xa_air_v_op_arg1(a1))
                        )) if (al_eq(xa_air_v_op_tag(a0), sym("var")) and
                            al_eq(xa_air_v_op_tag(a1), sym("imm-i")) and
                            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a1)))) else (map_put(addk_m, d0, cons(xa_air_v_op_arg1(a1), xa_air_v_op_arg1(a0))) if (al_equal(op, "l.add") and
                            al_eq(xa_air_v_op_tag(a1), sym("var")) and
                            al_eq(xa_air_v_op_tag(a0), sym("imm-i")) and
                            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a0)))) else addk_m))
                )(nth(0, args), nth(1, args))
                if (al_truthy(one) and
                    al_equal(dty, "i64") and
                    (facts is None) and
                    (attrs is None) and
                    (al_equal(op, "l.add") or al_equal(op, "l.sub")) and
                    al_num_eq(xa_list_len(args), 2))
                else addk_m
            )
            return xa_air_r2t_insts(insts, al_wrap((i + 1)), n, blocks, nb, cur_b, blkidx, preds_m, def_m, ng1, valtbl, bnd_m, sar3_av, ak1, and_m, tr_m, subst, tmp, keep_acc, (chg if al_truthy(chg) else sub_chg))

# Propagates `l.ult x pvec_len` bounds along a single-predecessor `br` true edge into `bnd-m`.
# local
def xa_air_r2t_edge_bnd(pblk, bnm, def_m, plen_m, bnd_m):
    tm = xa_air_blk_term(pblk)
    if (not ((not (tm is None)) and
        al_equal(str(xa_air_term_op(tm)), "br") and
        (xa_list_len(xa_air_term_args(tm)) >= 3) and
        al_eq(xa_air_v_op_tag(nth(0, xa_air_term_args(tm))), sym("var")) and
        al_eq(xa_air_v_op_tag(nth(1, xa_air_term_args(tm))), sym("blk-ref")) and
        al_equal(str(xa_air_v_op_arg1(nth(1, xa_air_term_args(tm)))), bnm) and
        (not al_equal(str(xa_air_v_op_arg1(nth(2, xa_air_term_args(tm)))), bnm)))):
        return bnd_m
    else:
        ci = def_m.get(xa_air_v_op_arg1(nth(0, xa_air_term_args(tm))))
        if ((not (ci is None)) and
            al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ci)), "l.ult") and
            al_num_eq(xa_list_len(xa_air_inst_args(ci)), 2) and
            al_eq(xa_air_v_op_tag(nth(0, xa_air_inst_args(ci))), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(ci))), sym("var")) and
            (xa_air_v_op_arg1(nth(1, xa_air_inst_args(ci))) in plen_m)):
            return map_put(bnd_m, xa_air_v_op_arg1(nth(0, xa_air_inst_args(ci))), True)
        else:
            return bnd_m

# RPO walk for `xa-air-opt-r2-tvec-clean-fn` inheriting GC-free state only across single-pred non-loop non-cold edges.
# local
def xa_air_r2t_rpo(rpo, blocks: list[Any], blkidx, preds_m, inst_tgts, def_m, plen_m, valtbl, ex_m, subst, tmp: int, edits, chg):
    if (rpo is None):
        return [edits, subst, chg]
    else:
        b = head(rpo)
        blk = al_vec_ref(blocks, b)
        bat = xa_air_blk_attrs(blk)
        bnm = str(xa_air_blk_name(blk))
        cold_p = al_or(xa_air_v_has_attr_p(bat, "cold"), lambda: xa_air_v_has_attr_p(bat, "pwf-cold"))
        ps = preds_m.get(b)
        sp = (
            head(ps)
            if ((b > 0) and
                (not al_truthy(cold_p)) and
                (not al_truthy(xa_air_v_has_attr_p(bat, "handler"))) and
                (not al_truthy(xa_air_v_has_attr_p(bat, "loop-header"))) and
                (not (bnm in inst_tgts)) and
                pairp(ps) and
                (tail(ps) is None))
            else -1
        )
        pst = (ex_m.get(sp) if (sp >= 0) else None)
        bnd0 = (
            {}
            if (pst is None)
            else xa_air_r2t_edge_bnd(al_vec_ref(blocks, sp), bnm, def_m, plen_m, nth(0, pst))
        )
        ng0 = ({} if (pst is None) else nth(1, pst))
        sar0 = ({} if (pst is None) else nth(2, pst))
        ak0 = ({} if (pst is None) else nth(3, pst))
        and0 = ({} if (pst is None) else nth(4, pst))
        tr0 = ({} if (pst is None) else nth(5, pst))
        if al_truthy(cold_p):
            return xa_air_r2t_rpo(tail(rpo), blocks, blkidx, preds_m, inst_tgts, def_m, plen_m, valtbl, ex_m, subst, tmp, edits, chg)
        else:
            iv = xa_air_blk_insts(blk)
            r = xa_air_r2t_insts(iv, 0, al_len(iv), blocks, al_len(blocks), b, blkidx, preds_m, def_m, ng0, valtbl, bnd0, sar0, ak0, and0, tr0, subst, tmp, None, None)
            tm0 = xa_air_blk_term(blk)
            tm1 = (
                tm0
                if ((tm0 is None) or al_num_eq(al_len(nth(6, r)), 0))
                else xa_air_opt_subst_term(tm0, nth(6, r))
            )
            bchg = al_or(nth(8, r), lambda: al_bool((not al_eq(tm1, tm0))))
            ed1 = (
                map_put(edits, b, xa_air_mk_blk(b, xa_air_blk_name(blk), xa_air_blk_params(blk), nth(0, r), tm1, bat))
                if al_truthy(bchg)
                else edits
            )
            ex1 = map_put(ex_m, b, [bnd0, nth(1, r), nth(2, r), nth(3, r), nth(4, r), nth(5, r)])
            return xa_air_r2t_rpo(tail(rpo), blocks, blkidx, preds_m, inst_tgts, def_m, plen_m, valtbl, ex1, nth(6, r), nth(7, r), ed1, (chg if al_truthy(chg) else bchg))

# General-purpose typed-vector / counted-loop AIR-L cleanup: `(x + 8*k) >> 3` folding into `l.loadx`/`l.storex`
# displacements, `(l.shl narrow 3)` vs `tag0` compare untagging, and redundant width-mask/ext-of-trunc elimination.
def xa_air_opt_r2_tvec_clean_fn(fn):
    if ((not al_truthy(xa_air_opt_loop_enabled_p(fn))) or
        al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "ffi-export"))):
        return fn
    else:
        blocks = xa_air_fn_blocks(fn)
        nb = al_len(blocks)
        if al_num_eq(nb, 0):
            return fn
        else:
            blkidx = xa_air_fn_blkidx(fn)
            valtbl = xa_air_fn_valtbl(fn)
            pri = ([{}, [0], map_put({}, 0, 0)] if al_num_eq(nb, 1) else xa_air_opt_blks_pri(blocks, blkidx))
            ps = xa_air_r2t_prescan(blocks, 0, nb, valtbl, {}, {})
            inst_tgts = xa_air_dbp_inst_tgts_blks(blocks, 0, nb, {})
            r = xa_air_r2t_rpo(nth(1, pri), blocks, blkidx, nth(0, pri), inst_tgts, head(ps), tail(ps), valtbl, {}, {}, 0, {}, None)
            if (not al_truthy(nth(2, r))):
                return fn
            else:
                sm = nth(1, r)
                if ((al_len(sm) > 0) and (not al_truthy(xa_air_r2u_facts_clean_p(fn, blocks, sm)))):
                    return fn
                else:
                    b0 = xa_air_opt_h_merge_blks(blocks, 0, nb, nth(0, r), None)
                    b1 = (b0 if al_num_eq(al_len(sm), 0) else xa_air_opt_apply_subst_blks(b0, 0, nb, sm, None))
                    return xa_air_opt_dce_fn(xa_air_opt_rebuild_fn_bi(fn, b1, blkidx))

# Build a valid verified AIR-L 2-load window fixture whose `b3` has a backedge from `b4` (`lh-attr` toggles `loop-header`).
# local
def xa_air_opt_r2_st_l2_src(lh_attr: str):
    return ("(air-module r2_l2_back\n" + "  (func l2_back ((m val ((kind u8-vec))) (x i64) (lim i64)) -> (i64) (attrs (effects read trap div noreturn) loop-opt)\n" + "    (block entry ((m val ((kind u8-vec))) (x i64) (lim i64))\n" + "      (= (ln i64) (l.load (type i64) m (i 3)))\n" + "      (= (c1 b1) (l.ult x ln)) (br c1 (b2 x) (trapb)))\n" + "    (block b2 ((p1 i64))\n" + "      (= (ld1 i8) (l.loadx (type i8) m p1 (i 1) (i 11)))\n" + "      (= (ex1 i64) (l.zext (type i64) ld1))\n" + "      (= (x2 i64) (l.add x (i 1))) (= (c2 b1) (l.ult x2 ln)) (br c2 (b3 x2) (trapb)))\n" + "    (block b3 ((p2 i64)) " + lh_attr + "\n" + "      (= (ld2 i8) (l.loadx (type i8) m p2 (i 1) (i 11)))\n" + "      (= (ex2 i64) (l.zext (type i64) ld2))\n" + "      (= (sum i64) (l.add ex1 ex2)) (= (done b1) (l.ge sum lim)) (br done (exit sum) (b4)))\n" + "    (block b4 () (= (nx i64) (l.and ex2 (i 7))) (jump (b3 nx)))\n" + "    (block exit ((res i64)) (ret res))\n" + "    (block trapb () (attrs cold) (trap (sym bounds)))))\n")

# Check that `xa-air-opt-r1-load2-win-fn` rejects a `b3` with a backedge and keeps `xa-air-verify-mod` clean.
# local
def xa_air_opt_r2_st_l2_ok_p(lh_attr: str):
    p = xa_air_parse_str(xa_air_opt_r2_st_l2_src(lh_attr))
    m0 = (None if al_truthy(xa_air_err_p(p)) else tail(p))
    v0 = (None if (m0 is None) else xa_air_verify_mod(m0))
    f0 = (None if (m0 is None) else head(xa_air_mod_funcs(m0)))
    f1 = (None if (f0 is None) else xa_air_opt_r1_load2_win_fn(f0))
    v1 = (None if (f1 is None) else xa_air_verify_mod(xa_air_mk_mod("r2_l2_back", None, [f1], None)))
    return (
        al_bool((not (v0 is None))) and
        (
            al_bool((not (head(v0) is None))) and
            (
                al_bool((not (v1 is None))) and
                (
                    al_bool((not (head(v1) is None))) and
                    al_bool(al_num_eq(al_len(xa_air_fn_blocks(f1)), al_len(xa_air_fn_blocks(f0))))
                )
            )
        )
    )

# Check that `xa-air-opt-r3-sink-dom-fn` preserves leading `h.refine` pinned-op prefix when sinking into a block.
# local
def xa_air_opt_r2_st_r3sd_ok_p():
    s = ("(air-module r2_r3sd_pin\n" + "  (func sink_pin ((v val) (x i64) (c b1)) -> (i64) (attrs (effects read) loop-opt)\n" + "    (block entry ((v val) (x i64) (c b1))\n" + "      (= (k i64) (l.add x (i 7))) (br c (hot) (cold)))\n" + "    (block hot ()\n" + "      (= (vr val) (h.refine v (fact (kind vec))))\n" + "      (= (ln i64) (l.load (type i64) vr (i 3)))\n" + "      (= (res i64) (l.add ln k)) (ret res))\n" + "    (block cold () (ret (i 0)))))\n")
    p = xa_air_parse_str(s)
    m0 = (None if al_truthy(xa_air_err_p(p)) else tail(p))
    v0 = (None if (m0 is None) else xa_air_verify_mod(m0))
    f0 = (None if (m0 is None) else head(xa_air_mod_funcs(m0)))
    f1 = (None if (f0 is None) else xa_air_opt_r3_sink_dom_fn(f0))
    v1 = (None if (f1 is None) else xa_air_verify_mod(xa_air_mk_mod("r2_r3sd_pin", None, [f1], None)))
    return (
        al_bool((not (v0 is None))) and
        (
            al_bool((not (head(v0) is None))) and
            (al_bool((not (v1 is None))) and al_bool((not (head(v1) is None))))
        )
    )

# Soundness regressions: SROA `l.shr` 60/61/63, R1-H `load2-win` backedge guard, R3 `sink-dom`,
# cold-sink, `uiv2`, and PWF store-chain pinned `h.refine` leading-prefix preservation.
def xa_air_opt_r2_selftest():
    sroa_u_ok = (
        al_bool(al_num_eq(xa_air_sroa_pow2(59, 1), 576460752303423488)) and
        (
            al_bool(al_num_eq(xa_air_sroa_pow2(60, 1), 1152921504606846976)) and
            (
                al_bool(al_num_eq(xa_air_sroa_pow2(61, 1), 2305843009213693952)) and
                (
                    al_equal(xa_air_sroa_fold_i64("l.shr", [[sym("imm-i"), 1152921504606846975], [sym("imm-i"), 59]], {}), 1) and
                    (
                        al_equal(xa_air_sroa_fold_i64("l.shr", [[sym("imm-i"), 104], [sym("imm-i"), 60]], {}), 0) and
                        (
                            al_equal(xa_air_sroa_fold_i64("l.shr", [[sym("imm-i"), 1152921504606846975], [sym("imm-i"), 60]], {}), 0) and
                            (
                                al_equal(xa_air_sroa_fold_i64("l.shr", [[sym("imm-i"), 1152921504606846975], [sym("imm-i"), 61]], {}), 0) and
                                al_equal(xa_air_sroa_fold_i64("l.shr", [[sym("imm-i"), 1152921504606846975], [sym("imm-i"), 63]], {}), 0)
                            )
                        )
                    )
                )
            )
        )
    )
    s_sr = ("(air-module r2_sroa_shr\n" + "  (func sroa_shr61 ((x val)) -> (i64) (attrs (effects read alloc) loop-opt)\n" + "    (block entry ((x val))\n" + "      (= (v val) (h.vec.new x))\n" + "      (= (hdr i64) (l.load (type i64) v (i -5)))\n" + "      (= (q60 i64) (l.shr hdr (i 60))) (= (q61 i64) (l.shr hdr (i 61)))\n" + "      (= (c0 b1) (l.eq q60 (i 0))) (br c0 (ok) (bad)))\n" + "    (block ok () (ret q61))\n" + "    (block bad () (ret (i 99)))))\n")
    p_sr = xa_air_parse_str(s_sr)
    m_sr = (None if al_truthy(xa_air_err_p(p_sr)) else tail(p_sr))
    f_sr = (None if (m_sr is None) else xa_air_opt_sroa_fn(head(xa_air_mod_funcs(m_sr))))
    v_sr = (
        None
        if (f_sr is None)
        else xa_air_verify_mod(xa_air_mk_mod("r2_sroa_shr", None, [f_sr], None))
    )
    sroa_ok = (
        (al_bool((not (v_sr is None))) and al_bool((not (head(v_sr) is None))))
        if al_truthy(sroa_u_ok)
        else None
    )
    l2_lh_ok = xa_air_opt_r2_st_l2_ok_p("(attrs loop-header)")
    l2_be_ok = xa_air_opt_r2_st_l2_ok_p("")
    sd_pin_ok = xa_air_opt_r2_st_r3sd_ok_p()
    cs_pin_ok = xa_air_r1_st_cs_pin_ok_p()
    u2_pin_ok = xa_air_r1_st_uiv2_pin_ok_p()
    pwf_pin_ok = xa_air_r1_st_pwf_pin_ok_p()
    return xa_air_opt_licm_st_fails(
        [
            xa_air_opt_licm_st_check(sroa_ok, "sroa-shr60-shr61-no-wrap-div0"),
            xa_air_opt_licm_st_check(l2_lh_ok, "r1-l2-reject-loop-header-b3"),
            xa_air_opt_licm_st_check(l2_be_ok, "r1-l2-reject-unmarked-backedge-b3"),
            xa_air_opt_licm_st_check(sd_pin_ok, "r3-sink-dom-after-pinned-refine"),
            xa_air_opt_licm_st_check(cs_pin_ok, "cold-sink-after-pinned-refine"),
            xa_air_opt_licm_st_check(u2_pin_ok, "uiv2-after-pinned-refine"),
            xa_air_opt_licm_st_check(pwf_pin_ok, "pwf-chain-reject-pinned-refine")
        ],
        None
    )

# Self-test guards for R2 typed-vec trunc width check and R3 dom-NCA sinking past pinned `h.refine` prefixes.
def xa_air_opt_r2_st_guards_p():
    s1 = "(air-module r2_trm (func f ((x i8)) -> (i64) (attrs loop-opt) (block entry ((x i8)) (= (a i32) (l.zext (type i32) x)) (= (b i8) (l.trunc (type i8) a)) (= (c i64) (l.zext (type i64) b)) (ret c))))"
    p1 = xa_air_parse_str(s1)
    f1 = (
        None
        if al_truthy(xa_air_err_p(p1))
        else xa_air_opt_r2_tvec_clean_fn(head(xa_air_mod_funcs(tail(p1))))
    )
    v1 = (None if (f1 is None) else xa_air_verify_mod(xa_air_mk_mod("r2_trm", None, [f1], None)))
    s2 = ("(air-module r3_ref (func f ((c b1) (p val) (k i64)) -> (i64) (attrs loop-opt) " + "(block entry ((c b1) (p val) (k i64)) (= (s i64) (l.select c (i 8) (i 0))) (= (g b1) (l.eq k (i 0))) (br g t_blk f_blk)) " + "(block t_blk () (= (pr val) (h.refine p (fact fix))) (= (pb i64) (l.val.bits pr)) (= (r i64) (l.add pb s)) (ret r)) " + "(block f_blk () (ret (i 0)))))")
    p2 = xa_air_parse_str(s2)
    f2 = (
        None
        if al_truthy(xa_air_err_p(p2))
        else xa_air_opt_r3_sink_dom_fn(head(xa_air_mod_funcs(tail(p2))))
    )
    v2 = (None if (f2 is None) else xa_air_verify_mod(xa_air_mk_mod("r3_ref", None, [f2], None)))
    return (
        al_bool((not (v1 is None))) and
        (
            al_bool((not (head(v1) is None))) and
            (al_bool((not (v2 is None))) and al_bool((not (head(v2) is None))))
        )
    )

# If `av` is defined by `(l.fix.word (var w))` in a block dominating `b`, return `w`, else nil.
def xa_air_uiv2_fixword_src(av, b: int, valtbl, blocks, idom):
    st = xa_air_opt_licm_site(av, valtbl, blocks)
    if ((st is None) or (nth(1, st) is None) or (not al_truthy(xa_air_v_dom_p(nth(0, st), b, idom)))):
        return None
    else:
        ins = nth(1, st)
        as_ = xa_air_inst_args(ins)
        if (al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "l.fix.word") and
            pairp(as_) and
            (tail(as_) is None) and
            al_eq(xa_air_v_op_tag(head(as_)), sym("var"))):
            return xa_air_v_op_arg1(head(as_))
        else:
            return None

# Find an existing `(= (dn i64) (l.sar (var bn) (i 3)))` in instruction vector `iv[i..n)`, else nil.
def xa_air_uiv2_find_sar3(iv: list[Any], i: int, n: int, bn):
    if (i >= n):
        return None
    else:
        ins = al_vec_ref(iv, i)
        as_ = xa_air_inst_args(ins)
        ds = xa_air_inst_dsts(ins)
        if (al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "l.sar") and
            pairp(ds) and
            pairp(as_) and
            pairp(tail(as_)) and
            al_eq(xa_air_v_op_tag(head(as_)), sym("var")) and
            al_equal(xa_air_v_op_arg1(head(as_)), bn) and
            al_eq(xa_air_v_op_tag(head(tail(as_))), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(head(tail(as_))), 3)):
            return xa_air_v_dst_name(head(ds))
        else:
            return xa_air_uiv2_find_sar3(iv, al_wrap((i + 1)), n, bn)

# True when `blk` is a bare `(trap (sym int))` block with zero params and zero instructions.
# local
def xa_air_r2u64_trap_int_blk_p(blk):
    tm = xa_air_blk_term(blk)
    return (
        (
            (
                (
                    (
                        lambda as_:
                            (
                                pairp(as_) and
                                (
                                    al_bool((tail(as_) is None)) and
                                    (
                                        al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")) and
                                        al_equal(str(xa_air_v_op_arg1(head(as_))), "int")
                                    )
                                )
                            )
                    )(xa_air_term_args(tm))
                    if al_equal(str(xa_air_term_op(tm)), "trap")
                    else None
                )
                if (not (tm is None))
                else None
            )
            if al_num_eq(al_len(xa_air_blk_insts(blk)), 0)
            else None
        )
        if (xa_air_blk_params(blk) is None)
        else None
    )

# Matches `((v_tag i64) (v_ov b1)) = (l.mul.ovf (var x) (i 8))` (either arg order, clean attrs/facts).
# local
def xa_air_r2u64_match_mul8(ins):
    ds = xa_air_inst_dsts(ins)
    as_ = xa_air_inst_args(ins)
    if (not (al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "l.mul.ovf") and
        (xa_air_inst_attrs(ins) is None) and
        (xa_air_inst_facts(ins) is None) and
        pairp(ds) and
        pairp(tail(ds)) and
        (tail(tail(ds)) is None) and
        al_equal(str(xa_air_v_dst_type(nth(0, ds))), "i64") and
        al_equal(str(xa_air_v_dst_type(nth(1, ds))), "b1") and
        al_num_eq(xa_list_len(as_), 2))):
        return None
    elif (al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and al_equal(nth(1, as_), [sym("imm-i"), 8])):
        return [xa_air_v_dst_name(nth(0, ds)), xa_air_v_dst_name(nth(1, ds)), xa_air_v_op_arg1(nth(0, as_))]
    elif (al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and al_equal(nth(0, as_), [sym("imm-i"), 8])):
        return [xa_air_v_dst_name(nth(0, ds)), xa_air_v_dst_name(nth(1, ds)), xa_air_v_op_arg1(nth(1, as_))]
    else:
        return None

# Matches `(d i64) = (l.loadx/l.load (type i64) (var vec) ...)` with clean attrs, returning `(d . vec)`.
# local
def xa_air_r2u64_match_i64ld(ins):
    op = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
    ds = xa_air_inst_dsts(ins)
    as_ = xa_air_inst_args(ins)
    if ((al_equal(op, "l.loadx") or al_equal(op, "l.load")) and
        (xa_air_inst_attrs(ins) is None) and
        pairp(ds) and
        (tail(ds) is None) and
        al_equal(str(xa_air_v_dst_type(head(ds))), "i64") and
        pairp(as_) and
        pairp(tail(as_)) and
        al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
        al_equal(str(xa_air_v_op_arg1(nth(0, as_))), "i64") and
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))):
        return cons(xa_air_v_dst_name(head(ds)), xa_air_v_op_arg1(nth(1, as_)))
    else:
        return None

# Counts `(var vn)` occurrences in operand list `args`.
# local
def xa_air_r2u64_occ(args, vn, n: int) -> int:
    if (args is None):
        return n
    elif (al_eq(xa_air_v_op_tag(head(args)), sym("var")) and al_equal(xa_air_v_op_arg1(head(args)), vn)):
        return xa_air_r2u64_occ(tail(args), vn, al_wrap((n + 1)))
    else:
        return xa_air_r2u64_occ(tail(args), vn, n)

# Returns the 0-based index of `(var vn)` in operand list `args`, or -1 if absent.
# local
def xa_air_r2u64_find_slot(args, vn, idx: int) -> int:
    if (args is None):
        return -1
    elif (al_eq(xa_air_v_op_tag(head(args)), sym("var")) and al_equal(xa_air_v_op_arg1(head(args)), vn)):
        return idx
    else:
        return xa_air_r2u64_find_slot(tail(args), vn, al_wrap((idx + 1)))

# True for strictly non-trapping, non-writing, non-calling AIR-L ops allowed along trap-int paths.
def xa_air_r2u64_pure_op_p(op):
    return (
        al_equal(op, "l.add") or
        (
            al_equal(op, "l.sub") or
            (
                al_equal(op, "l.mul") or
                (
                    al_equal(op, "l.and") or
                    (
                        al_equal(op, "l.or") or
                        (
                            al_equal(op, "l.xor") or
                            (
                                al_equal(op, "l.shl") or
                                (
                                    al_equal(op, "l.shr") or
                                    (
                                        al_equal(op, "l.sar") or
                                        (
                                            al_equal(op, "l.neg") or
                                            (
                                                al_equal(op, "l.not") or
                                                (
                                                    al_equal(op, "l.eq") or
                                                    (
                                                        al_equal(op, "l.ne") or
                                                        (
                                                            al_equal(op, "l.lt") or
                                                            (
                                                                al_equal(op, "l.le") or
                                                                (
                                                                    al_equal(op, "l.gt") or
                                                                    (
                                                                        al_equal(op, "l.ge") or
                                                                        (
                                                                            al_equal(op, "l.ult") or
                                                                            (
                                                                                al_equal(op, "l.ule") or
                                                                                (
                                                                                    al_equal(op, "l.ugt") or
                                                                                    (
                                                                                        al_equal(op, "l.uge") or
                                                                                        (
                                                                                            al_equal(op, "l.select") or
                                                                                            (
                                                                                                al_equal(op, "l.copy") or
                                                                                                (
                                                                                                    al_equal(op, "l.val.bits") or
                                                                                                    (
                                                                                                        al_equal(op, "l.fix.word") or
                                                                                                        (
                                                                                                            al_equal(op, "l.sext") or
                                                                                                            (
                                                                                                                al_equal(op, "l.zext") or
                                                                                                                (
                                                                                                                    al_equal(op, "l.trunc") or
                                                                                                                    (
                                                                                                                        al_equal(op, "h.const") or
                                                                                                                        (al_equal(op, "l.load") or (al_equal(op, "l.loadx") or al_equal(op, "l.mul.ovf")))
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

# True for pure non-load ops allowed inside a cold `rt_b_i64_vec_ref` block before/after the call.
# local
def xa_air_r2u64_cold_aux_p(op):
    return (
        al_equal(op, "l.add") or
        (
            al_equal(op, "l.sub") or
            (
                al_equal(op, "l.shl") or
                (
                    al_equal(op, "l.sar") or
                    (
                        al_equal(op, "l.and") or
                        (
                            al_equal(op, "l.or") or
                            (
                                al_equal(op, "l.val.bits") or
                                (al_equal(op, "l.fix.word") or (al_equal(op, "l.copy") or al_equal(op, "h.const")))
                            )
                        )
                    )
                )
            )
        )
    )

# Matches fast block `((v_fix val) = (l.fix.word v_tag))` + `(jump (join_blk args...))`.
# local
def xa_air_r2u64_fast_fixw(blk, v_tag):
    iv = xa_air_blk_insts(blk)
    tm = xa_air_blk_term(blk)
    if (not ((xa_air_blk_params(blk) is None) and
        (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))) and
        al_num_eq(al_len(iv), 1) and
        (not (tm is None)) and
        al_equal(str(xa_air_term_op(tm)), "jump") and
        pairp(xa_air_term_args(tm)) and
        al_eq(xa_air_v_op_tag(head(xa_air_term_args(tm))), sym("blk-ref")))):
        return None
    else:
        ins = iv[0]
        ds = xa_air_inst_dsts(ins)
        as_ = xa_air_inst_args(ins)
        bref = head(xa_air_term_args(tm))
        if (al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "l.fix.word") and
            pairp(ds) and
            (tail(ds) is None) and
            al_equal(str(xa_air_v_dst_type(head(ds))), "val") and
            pairp(as_) and
            (tail(as_) is None) and
            al_eq(xa_air_v_op_tag(head(as_)), sym("var")) and
            al_equal(xa_air_v_op_arg1(head(as_)), v_tag)):
            return [xa_air_v_dst_name(head(ds)), str(xa_air_v_op_arg1(bref)), xa_air_v_op_arg2(bref)]
        else:
            return None

# Scans cold block instructions verifying only aux ops + one `(call.rt rt_b_i64_vec_ref vec-v idx)`.
# local
def xa_air_r2u64_cold_scan(iv: list[Any], i: int, n: int, vec_v, found):
    if (i >= n):
        return found
    else:
        ins = al_vec_ref(iv, i)
        op = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
        ds = xa_air_inst_dsts(ins)
        as_ = xa_air_inst_args(ins)
        if ((found is None) and
            al_equal(op, "call.rt") and
            pairp(ds) and
            (tail(ds) is None) and
            al_equal(str(xa_air_v_dst_type(head(ds))), "val") and
            al_num_eq(xa_list_len(as_), 3) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-sym")) and
            al_equal(str(xa_air_v_op_arg1(nth(0, as_))), "rt_b_i64_vec_ref") and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(1, as_)), vec_v)):
            return xa_air_r2u64_cold_scan(iv, al_wrap((i + 1)), n, vec_v, cons(xa_air_v_dst_name(head(ds)), i))
        elif al_truthy(xa_air_r2u64_cold_aux_p(op)):
            return xa_air_r2u64_cold_scan(iv, al_wrap((i + 1)), n, vec_v, found)
        else:
            return None

# Matches cold block calling `rt_b_i64_vec_ref` on `vec-v` and jumping to `join-nm`.
# local
def xa_air_r2u64_cold_ref(blk, vec_v, join_nm):
    bat = xa_air_blk_attrs(blk)
    tm = xa_air_blk_term(blk)
    if (not ((xa_air_blk_params(blk) is None) and
        al_truthy(xa_air_v_has_attr_p(bat, "cold")) and
        (not al_truthy(xa_air_v_has_attr_p(bat, "handler"))) and
        (not (tm is None)) and
        al_equal(str(xa_air_term_op(tm)), "jump") and
        pairp(xa_air_term_args(tm)) and
        al_eq(xa_air_v_op_tag(head(xa_air_term_args(tm))), sym("blk-ref")) and
        al_equal(str(xa_air_v_op_arg1(head(xa_air_term_args(tm)))), join_nm))):
        return None
    else:
        iv = xa_air_blk_insts(blk)
        sc = xa_air_r2u64_cold_scan(iv, 0, al_len(iv), vec_v, None)
        if (sc is None):
            return None
        else:
            return [head(sc), tail(sc), xa_air_v_op_arg2(head(xa_air_term_args(tm)))]

# Collects all `i64` loads `(d . vec)` in `iv[i..n)` into `ld-m`.
# local
def xa_air_r2u64_blk_lds(iv: list[Any], i: int, n: int, ld_m):
    if (i >= n):
        return ld_m
    else:
        m = xa_air_r2u64_match_i64ld(al_vec_ref(iv, i))
        return xa_air_r2u64_blk_lds(iv, al_wrap((i + 1)), n, (ld_m if (m is None) else map_put(ld_m, head(m), tail(m))))

# Finds `(v_tag v_ov v_raw)` for `ov-v` in `iv[i..n)`.
# local
def xa_air_r2u64_find_mul8(iv: list[Any], i: int, n: int, ov_v):
    if (i >= n):
        return None
    else:
        m = xa_air_r2u64_match_mul8(al_vec_ref(iv, i))
        if ((not (m is None)) and al_equal(nth(1, m), ov_v)):
            return m
        else:
            return xa_air_r2u64_find_mul8(iv, al_wrap((i + 1)), n, ov_v)

# Matches an `i64-vec-ref` overflow join diamond rooted at block `b`.
# local
def xa_air_r2u64_match_diamond(blocks: list[Any], b: int, blkidx, inst_tgts, fact_m):
    blk = al_vec_ref(blocks, b)
    tm = xa_air_blk_term(blk)
    tas = (None if (tm is None) else xa_air_term_args(tm))
    if (not ((not (tm is None)) and
        al_equal(str(xa_air_term_op(tm)), "br") and
        al_num_eq(xa_list_len(tas), 3) and
        al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")) and
        al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) and
        (xa_air_v_op_arg2(nth(1, tas)) is None) and
        al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref")) and
        (xa_air_v_op_arg2(nth(2, tas)) is None))):
        return None
    else:
        iv = xa_air_blk_insts(blk)
        ni = al_len(iv)
        m8 = xa_air_r2u64_find_mul8(iv, 0, ni, xa_air_v_op_arg1(nth(0, tas)))
        vec_v = (None if (m8 is None) else (xa_air_r2u64_blk_lds(iv, 0, ni, {})).get(nth(2, m8)))
        cb = (None if (vec_v is None) else blkidx.get(str(xa_air_v_op_arg1(nth(1, tas)))))
        fb = (None if (vec_v is None) else blkidx.get(str(xa_air_v_op_arg1(nth(2, tas)))))
        fw = (
            xa_air_r2u64_fast_fixw(al_vec_ref(blocks, fb), nth(0, m8))
            if (al_truthy(vec_v) and
                al_truthy(cb) and
                al_truthy(fb) and
                (not al_num_eq(cb, fb)) and
                (not al_num_eq(cb, b)) and
                (not al_num_eq(fb, b)))
            else None
        )
        jnm = (None if (fw is None) else nth(1, fw))
        cr = (
            None
            if ((jnm is None) or (jnm in inst_tgts))
            else xa_air_r2u64_cold_ref(al_vec_ref(blocks, cb), vec_v, jnm)
        )
        jb = (None if (cr is None) else blkidx.get(jnm))
        if (jb is None):
            return None
        else:
            jblk = al_vec_ref(blocks, jb)
            jps = xa_air_blk_params(jblk)
            slot = xa_air_r2u64_find_slot(nth(2, fw), nth(0, fw), 0)
            cslot = xa_air_r2u64_find_slot(nth(2, cr), nth(0, cr), 0)
            if ((slot < 0) or
                (not al_num_eq(slot, cslot)) or
                al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(jblk), "handler")) or
                (xa_air_r2u64_occ(nth(2, fw), nth(0, fw), 0) > 1) or
                (xa_air_r2u64_occ(nth(2, cr), nth(0, cr), 0) > 1) or
                (xa_air_r2u64_occ(nth(2, fw), nth(0, m8), 0) > 0) or
                (slot >= xa_list_len(jps)) or
                (not al_equal(str(xa_air_v_param_type(nth(slot, jps))), "val")) or
                (xa_air_v_param_name(nth(slot, jps)) in fact_m)):
                return None
            else:
                return [
                    b,
                    fb,
                    cb,
                    jb,
                    slot,
                    nth(2, m8),
                    nth(0, m8),
                    nth(1, m8),
                    nth(0, fw),
                    nth(0, cr),
                    nth(2, fw),
                    nth(2, cr),
                    nth(1, cr)
                ]

# Propagates non-fixnum (`tag != 0`) taint across one block `iv[i..n)` for `xa-air-r2u64-must-trap-int`.
# local
def xa_air_r2u64_mti_insts(iv: list[Any], i: int, n: int, nfv, nfi, nzt, fb1, tb1):
    if (i >= n):
        return [nfv, nfi, nzt, fb1, tb1]
    else:
        ins = al_vec_ref(iv, i)
        op = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
        ds = xa_air_inst_dsts(ins)
        as_ = xa_air_inst_args(ins)
        one = (pairp(ds) and al_bool((tail(ds) is None)))
        d0 = (xa_air_v_dst_name(head(ds)) if al_truthy(one) else None)
        if (not al_truthy(xa_air_r2u64_pure_op_p(op))):
            return None
        elif (al_truthy(one) and
            al_equal(op, "l.val.bits") and
            pairp(as_) and
            al_eq(xa_air_v_op_tag(head(as_)), sym("var")) and
            (xa_air_v_op_arg1(head(as_)) in nfv)):
            return xa_air_r2u64_mti_insts(iv, al_wrap((i + 1)), n, nfv, map_put(nfi, d0, True), nzt, fb1, tb1)
        elif (al_truthy(one) and
            al_equal(op, "l.or") and
            al_num_eq(xa_list_len(as_), 2) and
            ((al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and (xa_air_v_op_arg1(nth(0, as_)) in nfi)) or
                (al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and (xa_air_v_op_arg1(nth(1, as_)) in nfi)))):
            return xa_air_r2u64_mti_insts(iv, al_wrap((i + 1)), n, nfv, map_put(nfi, d0, True), nzt, fb1, tb1)
        elif (al_truthy(one) and
            al_equal(op, "l.and") and
            al_num_eq(xa_list_len(as_), 2) and
            ((al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
                    (xa_air_v_op_arg1(nth(0, as_)) in nfi) and
                    al_equal(nth(1, as_), [sym("imm-i"), 7])) or
                (al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
                    (xa_air_v_op_arg1(nth(1, as_)) in nfi) and
                    al_equal(nth(0, as_), [sym("imm-i"), 7])))):
            return xa_air_r2u64_mti_insts(iv, al_wrap((i + 1)), n, nfv, nfi, map_put(nzt, d0, True), fb1, tb1)
        elif (al_truthy(one) and
            (al_equal(op, "l.eq") or al_equal(op, "l.ne")) and
            al_num_eq(xa_list_len(as_), 2) and
            ((al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
                    (xa_air_v_op_arg1(nth(0, as_)) in nzt) and
                    al_equal(nth(1, as_), [sym("imm-i"), 0])) or
                (al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
                    (xa_air_v_op_arg1(nth(1, as_)) in nzt) and
                    al_equal(nth(0, as_), [sym("imm-i"), 0])))):
            return xa_air_r2u64_mti_insts(iv, al_wrap((i + 1)), n, nfv, nfi, nzt, (map_put(fb1, d0, True) if al_equal(op, "l.eq") else fb1), (map_put(tb1, d0, True) if al_equal(op, "l.ne") else tb1))
        elif (al_truthy(one) and
            al_equal(op, "l.select") and
            al_num_eq(xa_list_len(as_), 3) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
            (xa_air_v_op_arg1(nth(1, as_)) in nfv) and
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("var")) and
            (xa_air_v_op_arg1(nth(2, as_)) in nfv)):
            return xa_air_r2u64_mti_insts(iv, al_wrap((i + 1)), n, map_put(nfv, d0, True), nfi, nzt, fb1, tb1)
        elif (al_truthy(one) and
            al_equal(op, "l.copy") and
            pairp(as_) and
            al_eq(xa_air_v_op_tag(head(as_)), sym("var"))):
            s = xa_air_v_op_arg1(head(as_))
            return xa_air_r2u64_mti_insts(iv, al_wrap((i + 1)), n, (map_put(nfv, d0, True) if (s in nfv) else nfv), (map_put(nfi, d0, True) if (s in nfi) else nfi), nzt, fb1, tb1)
        else:
            return xa_air_r2u64_mti_insts(iv, al_wrap((i + 1)), n, nfv, nfi, nzt, fb1, tb1)

# Propagates `nf-val` across a `blk-ref` edge into target block parameters.
# local
def xa_air_r2u64_mti_edge_nf(targs, bps, nfv):
    if ((targs is None) or (bps is None)):
        return nfv
    else:
        add = (
            al_eq(xa_air_v_op_tag(head(targs)), sym("var")) and
            al_bool((xa_air_v_op_arg1(head(targs)) in nfv))
        )
        return xa_air_r2u64_mti_edge_nf(tail(targs), tail(bps), (map_put(nfv, xa_air_v_param_name(head(bps)), True) if al_truthy(add) else nfv))

# Tail-recursive worklist verifier proving every path from `wl` inevitably reaches `(trap (sym int))`.
# local
def xa_air_r2u64_must_trap_int(wl, blocks: list[Any], blkidx, trap_nm, fuel: int):
    if (wl is None):
        return trap_nm
    elif (fuel <= 0):
        return None
    else:
        it = head(wl)
        rest = tail(wl)
        bid = nth(0, it)
        path = nth(4, it)
        blk = al_vec_ref(blocks, bid)
        if (bid in path):
            return None
        elif al_truthy(xa_air_r2u64_trap_int_blk_p(blk)):
            return xa_air_r2u64_must_trap_int(rest, blocks, blkidx, str(xa_air_blk_name(blk)), al_wrap((fuel - 1)))
        else:
            st = xa_air_r2u64_mti_insts(xa_air_blk_insts(blk), 0, al_len(xa_air_blk_insts(blk)), nth(1, it), nth(2, it), nth(3, it), {}, {})
            if (st is None):
                return None
            else:
                nfv1 = nth(0, st)
                nfi1 = nth(1, st)
                nzt1 = nth(2, st)
                fb1 = nth(3, st)
                tb1 = nth(4, st)
                path1 = map_put(path, bid, True)
                tm = xa_air_blk_term(blk)
                top = ("" if (tm is None) else str(xa_air_term_op(tm)))
                tas = (None if (tm is None) else xa_air_term_args(tm))
                if (al_equal(top, "jump") and pairp(tas) and al_eq(xa_air_v_op_tag(head(tas)), sym("blk-ref"))):
                    tid = blkidx.get(str(xa_air_v_op_arg1(head(tas))))
                    if (tid is None):
                        return None
                    else:
                        return xa_air_r2u64_must_trap_int(cons(
                            [
                                tid,
                                xa_air_r2u64_mti_edge_nf(xa_air_v_op_arg2(head(tas)), xa_air_blk_params(al_vec_ref(blocks, tid)), nfv1),
                                nfi1,
                                nzt1,
                                path1
                            ],
                            rest
                        ), blocks, blkidx, trap_nm, al_wrap((fuel - 1)))
                elif (al_equal(top, "br") and
                    al_num_eq(xa_list_len(tas), 3) and
                    al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) and
                    al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref"))):
                    cv = (xa_air_v_op_arg1(nth(0, tas)) if al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")) else "")
                    tid = blkidx.get(str(xa_air_v_op_arg1(nth(1, tas))))
                    fid = blkidx.get(str(xa_air_v_op_arg1(nth(2, tas))))
                    if ((tid is None) or (fid is None)):
                        return None
                    else:
                        wl1 = (
                            rest
                            if (cv in tb1)
                            else cons(
                                [
                                    fid,
                                    xa_air_r2u64_mti_edge_nf(xa_air_v_op_arg2(nth(2, tas)), xa_air_blk_params(al_vec_ref(blocks, fid)), nfv1),
                                    nfi1,
                                    nzt1,
                                    path1
                                ],
                                rest
                            )
                        )
                        wl2 = (
                            wl1
                            if (cv in fb1)
                            else cons(
                                [
                                    tid,
                                    xa_air_r2u64_mti_edge_nf(xa_air_v_op_arg2(nth(1, tas)), xa_air_blk_params(al_vec_ref(blocks, tid)), nfv1),
                                    nfi1,
                                    nzt1,
                                    path1
                                ],
                                wl1
                            )
                        )
                        return xa_air_r2u64_must_trap_int(wl2, blocks, blkidx, trap_nm, al_wrap((fuel - 1)))
                else:
                    return None

# Sub-pass 1 reverse-RPO loop redirecting proven-trapping `i64-vec-ref` overflow edges to `(trap int)`.
# local
def xa_air_r2u64_tf_loop(rev_rpo, blocks: list[Any], blkidx, inst_tgts, fact_m, chg):
    if (rev_rpo is None):
        return cons(blocks, chg)
    else:
        b = head(rev_rpo)
        dm = xa_air_r2u64_match_diamond(blocks, b, blkidx, inst_tgts, fact_m)
        tnm = (
            None
            if (dm is None)
            else (
                lambda pnm:
                    xa_air_r2u64_must_trap_int([[nth(3, dm), map_put({}, pnm, True), {}, {}, {}]], blocks, blkidx, None, 48)
            )(xa_air_v_param_name(nth(nth(4, dm), xa_air_blk_params(al_vec_ref(blocks, nth(3, dm))))))
        )
        if (tnm is None):
            return xa_air_r2u64_tf_loop(tail(rev_rpo), blocks, blkidx, inst_tgts, fact_m, chg)
        else:
            blk = al_vec_ref(blocks, b)
            tm = xa_air_blk_term(blk)
            tas = xa_air_term_args(tm)
            nblk = xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                xa_air_blk_insts(blk),
                xa_air_mk_term(
                    "br",
                    [nth(0, tas), [sym("blk-ref"), tnm, None], nth(2, tas)],
                    xa_air_term_src(tm),
                    xa_air_term_attrs(tm)
                ),
                xa_air_blk_attrs(blk)
            )
            return xa_air_r2u64_tf_loop(tail(rev_rpo), xa_air_opt_h_merge_blks(blocks, 0, al_len(blocks), map_put({}, b, nblk), None), blkidx, inst_tgts, fact_m, True)

# Sub-pass 1: redirects `i64-vec-ref` 61-bit overflow edges directly to `(trap (sym int))` when every path inevitably traps `int`.
# local
def xa_air_r2u64_trap_fold_fn(fn):
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    if (nb < 4):
        return fn
    else:
        blkidx = xa_air_fn_blkidx(fn)
        pri = xa_air_opt_blks_pri(blocks, blkidx)
        r = xa_air_r2u64_tf_loop(reverse(nth(1, pri)), blocks, blkidx, xa_air_dbp_inst_tgts_blks(blocks, 0, nb, {}), xa_air_uiv_fact_refs(fn, blocks, 0, nb, xa_air_dbp_mark_pfacts(xa_air_fn_params(fn), {})), None)
        if (not al_truthy(tail(r))):
            return fn
        else:
            return xa_air_opt_drop_dead_bp_fn(xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn, head(r))))

# Collects syntactic incoming edges `(from-bid . blk-ref-args)` per target block id from terminator ops.
# local
def xa_air_r2u64_in_ops(ops, b: int, blkidx, acc):
    if (ops is None):
        return acc
    else:
        op = head(ops)
        tg = xa_air_v_op_tag(op)
        if al_eq(tg, sym("blk-ref")):
            tid = blkidx.get(str(xa_air_v_op_arg1(op)))
            return xa_air_r2u64_in_ops(tail(ops), b, blkidx, (acc if (tid is None) else map_put(acc, tid, cons(cons(b, xa_air_v_op_arg2(op)), acc.get(tid)))))
        elif al_eq(tg, sym("sw-arm")):
            return xa_air_r2u64_in_ops(cons(nth(2, op), tail(ops)), b, blkidx, acc)
        else:
            return xa_air_r2u64_in_ops(tail(ops), b, blkidx, acc)

# Builds syntactic incoming-edge map `bid -> ((pred-bid . edge-args) ...)` across `blocks[b..nb)`.
# local
def xa_air_r2u64_in_edges(blocks: list[Any], b: int, nb: int, blkidx, acc):
    if (b >= nb):
        return acc
    else:
        tm = xa_air_blk_term(al_vec_ref(blocks, b))
        return xa_air_r2u64_in_edges(blocks, al_wrap((b + 1)), nb, blkidx, (acc if (tm is None) else xa_air_r2u64_in_ops(xa_air_term_args(tm), b, blkidx, acc)))

# True when `fn` already has read/write/alloc/move/hp/trap effects and no nogc/no-tc/wproof-body/ffi-export attrs.
# local
def xa_air_r2u64_can_rt_call_p(fn):
    at = xa_air_fn_attrs(fn)
    ef = xa_air_fn_effects(fn)
    return (
        numberp(ef) and
        (
            al_bool(al_num_eq((ef & 63), 63)) and
            (
                al_bool((not al_truthy(xa_air_v_has_attr_p(at, "nogc")))) and
                (
                    al_bool((not al_truthy(xa_air_v_has_attr_p(at, "no-tc")))) and
                    (
                        al_bool((not al_truthy(xa_air_v_has_attr_p(at, "wproof-body")))) and
                        al_bool((not al_truthy(xa_air_v_has_attr_p(at, "ffi-export"))))
                    )
                )
            )
        )
    )

# Maps generic compare runtime name to AIR-L signed/eq opcode, or nil.
def xa_air_r2u64_gen_cmp_op(rtn):
    if al_equal(rtn, "rt_b_lt"):
        return "l.lt"
    elif al_equal(rtn, "rt_b_le"):
        return "l.le"
    elif al_equal(rtn, "rt_b_gt"):
        return "l.gt"
    elif al_equal(rtn, "rt_b_ge"):
        return "l.ge"
    elif al_equal(rtn, "rt_b_num_eq"):
        return "l.eq"
    else:
        return None

# Replaces slot `slot` of operand list `args` with `new-op`.
# local
def xa_air_r2u64_set_slot(args, slot: int, new_op, i: int, acc):
    if (args is None):
        return reverse(acc)
    else:
        return xa_air_r2u64_set_slot(tail(args), slot, new_op, al_wrap((i + 1)), cons((new_op if al_num_eq(i, slot) else head(args)), acc))

# True when `opnd` is a proven `val (fix)` var or `h.const` fixnum.
def xa_air_r2u64_val_fix_p(opnd, valtbl, hc_m):
    return (
        (
            lambda vn:
                (True if (vn in hc_m) else xa_air_v_has_fact_p(xa_air_v_val_facts(vn, valtbl), "fix"))
        )(xa_air_v_op_arg1(opnd))
        if al_eq(xa_air_v_op_tag(opnd), sym("var"))
        else None
    )

# Scans all blocks collecting single-dst defs (`def-m`), fixnum `h.const`s (`hc-m`), and `l.val.bits` (`vb-m`).
# local
def xa_air_r2u64_scan_is(iv: list[Any], i: int, n: int, b: int, def_m, hc_m, vb_m):
    if (i >= n):
        return [def_m, hc_m, vb_m]
    else:
        ins = al_vec_ref(iv, i)
        op = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
        ds = xa_air_inst_dsts(ins)
        as_ = xa_air_inst_args(ins)
        one = (pairp(ds) and al_bool((tail(ds) is None)))
        d0 = (xa_air_v_dst_name(head(ds)) if al_truthy(one) else None)
        dm1 = (map_put(def_m, d0, cons(b, ins)) if al_truthy(one) else def_m)
        hc1 = (
            map_put(hc_m, d0, xa_air_v_op_arg1(head(as_)))
            if (al_truthy(one) and
                al_equal(op, "h.const") and
                pairp(as_) and
                al_eq(xa_air_v_op_tag(head(as_)), sym("imm-i")) and
                al_truthy(xa_air_l_fixnum_fits(xa_air_v_op_arg1(head(as_)))))
            else hc_m
        )
        vb1 = (
            map_put(vb_m, d0, xa_air_v_op_arg1(head(as_)))
            if (al_truthy(one) and
                al_equal(op, "l.val.bits") and
                pairp(as_) and
                al_eq(xa_air_v_op_tag(head(as_)), sym("var")))
            else vb_m
        )
        return xa_air_r2u64_scan_is(iv, al_wrap((i + 1)), n, b, dm1, hc1, vb1)

# Block loop for `xa-air-r2u64-scan-is` (also records block-param defining blocks in `def-m`).
# local
def xa_air_r2u64_scan_blks(blocks: list[Any], b: int, nb: int, def_m, hc_m, vb_m):
    if (b >= nb):
        return [def_m, hc_m, vb_m]
    else:
        blk = al_vec_ref(blocks, b)
        dm0 = xa_air_r2u64_bp_defs(xa_air_blk_params(blk), b, def_m)
        iv = xa_air_blk_insts(blk)
        r = xa_air_r2u64_scan_is(iv, 0, al_len(iv), b, dm0, hc_m, vb_m)
        return xa_air_r2u64_scan_blks(blocks, al_wrap((b + 1)), nb, nth(0, r), nth(1, r), nth(2, r))

# Records block-param defining blocks in `def-m`.
# local
def xa_air_r2u64_bp_defs(ps, b: int, def_m):
    if (ps is None):
        return def_m
    else:
        return xa_air_r2u64_bp_defs(tail(ps), b, map_put(def_m, xa_air_v_param_name(head(ps)), cons(b, None)))

# Matches binary instruction `ins` with `want-op` and `imm-want` (or two vars when `imm-want` is nil).
# local
def xa_air_r2u64_ins_bin(ins, want_op, imm_want):
    as_ = xa_air_inst_args(ins)
    if (not (al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), want_op) and
        al_num_eq(xa_list_len(as_), 2))):
        return None
    elif (imm_want is None):
        if (al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))):
            return cons(xa_air_v_op_arg1(nth(0, as_)), xa_air_v_op_arg1(nth(1, as_)))
        else:
            return None
    elif (al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and al_equal(nth(1, as_), imm_want)):
        return xa_air_v_op_arg1(nth(0, as_))
    elif (al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and al_equal(nth(0, as_), imm_want)):
        return xa_air_v_op_arg1(nth(1, as_))
    else:
        return None

# Looks up `vn` in `(bid . ins)` map `def-m` and delegates to `xa-air-r2u64-ins-bin`.
def xa_air_r2u64_def_bin(def_m, vn, want_op, imm_want):
    e = def_m.get(vn)
    if ((e is None) or (tail(e) is None)):
        return None
    else:
        return xa_air_r2u64_ins_bin(tail(e), want_op, imm_want)

# Collects exact-64-bit `i64-vec-ref` join diamonds across `blocks[b..nb)` into `dm-m` (keyed by join `p_val`).
# local
def xa_air_r2u64_find_dms(blocks: list[Any], b: int, nb: int, blkidx, inst_tgts, fact_m, in_m, dm_m):
    if (b >= nb):
        return dm_m
    else:
        dm = xa_air_r2u64_match_diamond(blocks, b, blkidx, inst_tgts, fact_m)
        if (dm is None):
            return xa_air_r2u64_find_dms(blocks, al_wrap((b + 1)), nb, blkidx, inst_tgts, fact_m, in_m, dm_m)
        else:
            fb = nth(1, dm)
            cb = nth(2, dm)
            jb = nth(3, dm)
            slot = nth(4, dm)
            pnm = xa_air_v_param_name(nth(slot, xa_air_blk_params(al_vec_ref(blocks, jb))))
            fes = in_m.get(fb)
            ces = in_m.get(cb)
            ok = (
                pairp(fes) and
                (
                    al_bool((tail(fes) is None)) and
                    (al_bool(al_num_eq(head(head(fes)), b)) and (pairp(ces) and al_bool((not (pnm in dm_m)))))
                )
            )
            return xa_air_r2u64_find_dms(blocks, al_wrap((b + 1)), nb, blkidx, inst_tgts, fact_m, in_m, (map_put(dm_m, pnm, dm) if al_truthy(ok) else dm_m))

# Finds single-pred cold `rt_b_i64_vec_ref` join params `(pnm -> (list cb v-slow slot eargs b))` for Sub-Pass 2.
# local
def xa_air_r2u64_ex_cold_refs(blocks: list[Any], b: int, nb: int, in_m, inst_tgts, fact_m, dm0, cr_m):
    if (b >= nb):
        return cr_m
    else:
        blk = al_vec_ref(blocks, b)
        es = in_m.get(b)
        ps = xa_air_blk_params(blk)
        ok = (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        lambda ctm:
                                            (al_bool((not (ctm is None))) and al_equal(str(xa_air_term_op(ctm)), "jump"))
                                    )(xa_air_blk_term(al_vec_ref(blocks, head(head(es)))))
                                    if al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, head(head(es)))), "cold"))
                                    else None
                                )
                                if (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")))
                                else None
                            )
                            if (not (str(xa_air_blk_name(blk)) in inst_tgts))
                            else None
                        )
                        if (tail(es) is None)
                        else None
                    )
                    if pairp(es)
                    else None
                )
                if pairp(ps)
                else None
            )
            if (b > 0)
            else None
        )
        cr0 = (
            cr_m
            if (not al_truthy(ok))
            else xa_air_r2u64_ex_cr_ps(ps, 0, head(head(es)), tail(head(es)), b, blocks, fact_m, dm0, cr_m)
        )
        cr1 = (cr_m if (al_len(cr0) > al_wrap((al_len(cr_m) + 1))) else cr0)
        return xa_air_r2u64_ex_cold_refs(blocks, al_wrap((b + 1)), nb, in_m, inst_tgts, fact_m, dm0, cr1)

# Helper checking params of single-cold-pred block `b` against `call.rt rt_b_i64_vec_ref` in `cb`.
# local
def xa_air_r2u64_ex_cr_ps(ps, slot: int, cb: int, eargs, b: int, blocks: list[Any], fact_m, dm0, cr_m):
    if (ps is None):
        return cr_m
    else:
        p = head(ps)
        pn = xa_air_v_param_name(p)
        a = nth(slot, eargs)
        hit = (
            (
                (
                    (
                        xa_air_r2u64_is_i64ref_def(xa_air_blk_insts(al_vec_ref(blocks, cb)), 0, al_len(xa_air_blk_insts(al_vec_ref(blocks, cb))), xa_air_v_op_arg1(a))
                        if al_eq(xa_air_v_op_tag(a), sym("var"))
                        else None
                    )
                    if (not (pn in dm0))
                    else None
                )
                if (not (pn in fact_m))
                else None
            )
            if al_equal(str(xa_air_v_param_type(p)), "val")
            else None
        )
        return xa_air_r2u64_ex_cr_ps(tail(ps), al_wrap((slot + 1)), cb, eargs, b, blocks, fact_m, dm0, (map_put(cr_m, pn, [cb, xa_air_v_op_arg1(a), slot, eargs, b]) if al_truthy(hit) else cr_m))

# True when `vn` is defined in `iv[i..n)` by `(call.rt (sym rt_b_i64_vec_ref) ...)`.
# local
def xa_air_r2u64_is_i64ref_def(iv: list[Any], i: int, n: int, vn):
    if (i >= n):
        return None
    else:
        ins = al_vec_ref(iv, i)
        ds = xa_air_inst_dsts(ins)
        as_ = xa_air_inst_args(ins)
        if (pairp(ds) and
            (tail(ds) is None) and
            al_equal(xa_air_v_dst_name(head(ds)), vn) and
            al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "call.rt") and
            pairp(as_) and
            al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")) and
            al_equal(str(xa_air_v_op_arg1(head(as_))), "rt_b_i64_vec_ref")):
            return True
        else:
            return xa_air_r2u64_is_i64ref_def(iv, al_wrap((i + 1)), n, vn)

# True when every incoming edge at `slot` of `jb` is `v-fix`/`v-slow` (for diamond), in `w-m`, or `val (fix)`.
# local
def xa_air_r2u64_ex_edges_ok(edges, slot: int, dm, w_m, valtbl, hc_m):
    if (edges is None):
        return True
    else:
        e = head(edges)
        pb = head(e)
        a = nth(slot, tail(e))
        ok = (
            True
            if ((not (dm is None)) and
                ((al_num_eq(pb, nth(1, dm)) and
                        al_eq(xa_air_v_op_tag(a), sym("var")) and
                        al_equal(xa_air_v_op_arg1(a), nth(8, dm))) or
                    (al_num_eq(pb, nth(2, dm)) and
                        al_eq(xa_air_v_op_tag(a), sym("var")) and
                        al_equal(xa_air_v_op_arg1(a), nth(9, dm)))))
            else (
                True
                if (al_eq(xa_air_v_op_tag(a), sym("var")) and (xa_air_v_op_arg1(a) in w_m))
                else xa_air_r2u64_val_fix_p(a, valtbl, hc_m)
            )
        )
        if al_truthy(ok):
            return xa_air_r2u64_ex_edges_ok(tail(edges), slot, dm, w_m, valtbl, hc_m)
        else:
            return None

# Grows candidate Exact-64-bit web `w-m` through `l.select` and `val` block-params (fixed point).
# local
def xa_air_r2u64_ex_grow_is(iv: list[Any], i: int, n: int, w_m, fact_m, valtbl, hc_m, chg):
    if (i >= n):
        return cons(w_m, chg)
    else:
        ins = al_vec_ref(iv, i)
        op = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
        ds = xa_air_inst_dsts(ins)
        as_ = xa_air_inst_args(ins)
        one = (pairp(ds) and al_bool((tail(ds) is None)))
        d0 = (xa_air_v_dst_name(head(ds)) if al_truthy(one) else None)
        if (al_truthy(one) and
            al_equal(op, "l.select") and
            al_equal(str(xa_air_v_dst_type(head(ds))), "val") and
            (xa_air_inst_facts(ins) is None) and
            (xa_air_inst_attrs(ins) is None) and
            (not (d0 in w_m)) and
            (not (d0 in fact_m)) and
            al_num_eq(xa_list_len(as_), 3) and
            al_truthy((
                lambda a, b:
                    (
                        (
                            True
                            if (al_eq(xa_air_v_op_tag(b), sym("var")) and (xa_air_v_op_arg1(b) in w_m))
                            else xa_air_r2u64_val_fix_p(b, valtbl, hc_m)
                        )
                        if al_truthy((
                            True
                            if (al_eq(xa_air_v_op_tag(a), sym("var")) and (xa_air_v_op_arg1(a) in w_m))
                            else xa_air_r2u64_val_fix_p(a, valtbl, hc_m)
                        ))
                        else None
                    )
            )(nth(1, as_), nth(2, as_)))):
            return xa_air_r2u64_ex_grow_is(iv, al_wrap((i + 1)), n, map_put(w_m, d0, sym("sel")), fact_m, valtbl, hc_m, True)
        else:
            return xa_air_r2u64_ex_grow_is(iv, al_wrap((i + 1)), n, w_m, fact_m, valtbl, hc_m, chg)

# One pass of `w-m` growth over all blocks (selects + `val` join block params).
# local
def xa_air_r2u64_ex_grow_blks(blocks: list[Any], b: int, nb: int, in_m, inst_tgts, fact_m, valtbl, hc_m, w_m, chg):
    if (b >= nb):
        return cons(w_m, chg)
    else:
        blk = al_vec_ref(blocks, b)
        bn = str(xa_air_blk_name(blk))
        es = in_m.get(b)
        w1 = (
            cons(w_m, chg)
            if (al_num_eq(b, 0) or
                (es is None) or
                al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")) or
                (bn in inst_tgts))
            else xa_air_r2u64_ex_grow_ps(xa_air_blk_params(blk), 0, es, fact_m, valtbl, hc_m, w_m, chg)
        )
        iv = xa_air_blk_insts(blk)
        w2 = xa_air_r2u64_ex_grow_is(iv, 0, al_len(iv), head(w1), fact_m, valtbl, hc_m, tail(w1))
        return xa_air_r2u64_ex_grow_blks(blocks, al_wrap((b + 1)), nb, in_m, inst_tgts, fact_m, valtbl, hc_m, head(w2), tail(w2))

# Helper adding eligible `val` block-params into `w-m`.
# local
def xa_air_r2u64_ex_grow_ps(ps, slot: int, es, fact_m, valtbl, hc_m, w_m, chg):
    if (ps is None):
        return cons(w_m, chg)
    else:
        p = head(ps)
        pn = xa_air_v_param_name(p)
        ok = (
            (
                (xa_air_r2u64_ex_edges_ok(es, slot, None, w_m, valtbl, hc_m) if (not (pn in fact_m)) else None)
                if (not (pn in w_m))
                else None
            )
            if al_equal(str(xa_air_v_param_type(p)), "val")
            else None
        )
        return xa_air_r2u64_ex_grow_ps(tail(ps), al_wrap((slot + 1)), es, fact_m, valtbl, hc_m, (map_put(w_m, pn, cons(sym("phi"), slot)) if al_truthy(ok) else w_m), (chg if al_truthy(chg) else ok))

# Scans block `iv[i..n)` for `(d i64) = (l.sar (var w) 3)` fed to an `i64` `l.storex`/`l.store`, returning `d`.
# local
def xa_air_r2u64_find_st_sar(iv: list[Any], i: int, n: int, w, sarv):
    if (i >= n):
        return None
    else:
        ins = al_vec_ref(iv, i)
        op = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
        ds = xa_air_inst_dsts(ins)
        as_ = xa_air_inst_args(ins)
        na = xa_list_len(as_)
        if ((sarv is None) and
            al_equal(op, "l.sar") and
            pairp(ds) and
            (tail(ds) is None) and
            al_num_eq(na, 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(0, as_)), w) and
            al_equal(nth(1, as_), [sym("imm-i"), 3])):
            return xa_air_r2u64_find_st_sar(iv, al_wrap((i + 1)), n, w, xa_air_v_dst_name(head(ds)))
        elif ((not (sarv is None)) and
            ((al_equal(op, "l.storex") and (na >= 5)) or (al_equal(op, "l.store") and al_num_eq(na, 4))) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
            al_equal(str(xa_air_v_op_arg1(nth(0, as_))), "i64") and
            al_truthy((
                lambda vo:
                    (al_eq(xa_air_v_op_tag(vo), sym("var")) and al_equal(xa_air_v_op_arg1(vo), sarv))
            )(nth(al_wrap((na - 1)), as_)))):
            return sarv
        else:
            return xa_air_r2u64_find_st_sar(iv, al_wrap((i + 1)), n, w, sarv)

# Scans block `iv[i..n)` for a matching `call.rt` (`iset` or generic compare) consuming `va` (and `vb` if non-nil).
# local
def xa_air_r2u64_has_rt_call(iv: list[Any], i: int, n: int, cmp_op, va, vb):
    if (i >= n):
        return None
    else:
        ins = al_vec_ref(iv, i)
        op = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        if (al_equal(op, "call.rt") and
            pairp(as_) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-sym")) and
            al_truthy((
                lambda rn:
                    (
                        (
                            al_bool(al_num_eq(xa_list_len(as_), 4)) and
                            (
                                (al_equal(rn, "rt_fbip_i64_vec_set") or al_equal(rn, "rt_b_i64_vec_set")) and
                                (
                                    al_eq(xa_air_v_op_tag(nth(3, as_)), sym("var")) and
                                    al_equal(xa_air_v_op_arg1(nth(3, as_)), va)
                                )
                            )
                        )
                        if (cmp_op is None)
                        else (
                            al_bool(al_num_eq(xa_list_len(as_), 3)) and
                            (
                                al_equal(xa_air_r2u64_gen_cmp_op(rn), cmp_op) and
                                (
                                    al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
                                    (
                                        al_equal(xa_air_v_op_arg1(nth(1, as_)), va) and
                                        (
                                            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("var")) and
                                            al_equal(xa_air_v_op_arg1(nth(2, as_)), vb)
                                        )
                                    )
                                )
                            )
                        )
                    )
            )(str(xa_air_v_op_arg1(nth(0, as_)))))):
            return True
        else:
            return xa_air_r2u64_has_rt_call(iv, al_wrap((i + 1)), n, cmp_op, va, vb)

# Finds `(cmp-dst cmp-op swapped-p)` matching `(l.lt/le/gt/ge/eq w0 w1)` in `iv[i..n)`.
# local
def xa_air_r2u64_find_fcmp(iv: list[Any], i: int, n: int, w0, w1):
    if (i >= n):
        return None
    else:
        ins = al_vec_ref(iv, i)
        op = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
        ds = xa_air_inst_dsts(ins)
        as_ = xa_air_inst_args(ins)
        if (pairp(ds) and
            (tail(ds) is None) and
            al_num_eq(xa_list_len(as_), 2) and
            (al_equal(op, "l.lt") or
                al_equal(op, "l.le") or
                al_equal(op, "l.gt") or
                al_equal(op, "l.ge") or
                al_equal(op, "l.eq")) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))):
            a0 = xa_air_v_op_arg1(nth(0, as_))
            a1 = xa_air_v_op_arg1(nth(1, as_))
            if (al_equal(a0, w0) and al_equal(a1, w1)):
                return [xa_air_v_dst_name(head(ds)), op, None]
            elif (al_equal(a0, w1) and al_equal(a1, w0)):
                return [xa_air_v_dst_name(head(ds)), op, True]
            else:
                return xa_air_r2u64_find_fcmp(iv, al_wrap((i + 1)), n, w0, w1)
        else:
            return xa_air_r2u64_find_fcmp(iv, al_wrap((i + 1)), n, w0, w1)

# Finds `(cmp-dst cmp-op q swapped-p)` matching `(l.lt/le/gt/ge/eq w (i 8*q))` or `((i 8*q) w)` with `fit61(q)`.
# local
def xa_air_r2u64_find_fcmp_c(iv: list[Any], i: int, n: int, w):
    if (i >= n):
        return None
    else:
        ins = al_vec_ref(iv, i)
        op = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
        ds = xa_air_inst_dsts(ins)
        as_ = xa_air_inst_args(ins)
        if (pairp(ds) and
            (tail(ds) is None) and
            al_num_eq(xa_list_len(as_), 2) and
            (al_equal(op, "l.lt") or
                al_equal(op, "l.le") or
                al_equal(op, "l.gt") or
                al_equal(op, "l.ge") or
                al_equal(op, "l.eq"))):
            a0 = nth(0, as_)
            a1 = nth(1, as_)
            if (al_eq(xa_air_v_op_tag(a0), sym("var")) and
                al_equal(xa_air_v_op_arg1(a0), w) and
                al_eq(xa_air_v_op_tag(a1), sym("imm-i")) and
                al_truthy((
                    lambda c:
                        (
                            (
                                (xa_air_l_fixnum_fits(al_div(c, 8)) if al_num_eq((c % 8), 0) else None)
                                if (not f64p(c))
                                else None
                            )
                            if numberp(c)
                            else None
                        )
                )(xa_air_v_op_arg1(a1)))):
                return [xa_air_v_dst_name(head(ds)), op, al_div(xa_air_v_op_arg1(a1), 8), None]
            elif (al_eq(xa_air_v_op_tag(a1), sym("var")) and
                al_equal(xa_air_v_op_arg1(a1), w) and
                al_eq(xa_air_v_op_tag(a0), sym("imm-i")) and
                al_truthy((
                    lambda c:
                        (
                            (
                                (xa_air_l_fixnum_fits(al_div(c, 8)) if al_num_eq((c % 8), 0) else None)
                                if (not f64p(c))
                                else None
                            )
                            if numberp(c)
                            else None
                        )
                )(xa_air_v_op_arg1(a0)))):
                return [xa_air_v_dst_name(head(ds)), op, al_div(xa_air_v_op_arg1(a0), 8), True]
            else:
                return xa_air_r2u64_find_fcmp_c(iv, al_wrap((i + 1)), n, w)
        else:
            return xa_air_r2u64_find_fcmp_c(iv, al_wrap((i + 1)), n, w)

# Scans block `iv[i..n)` for single-var generic compare `call.rt` (`va` in slot 1 if not swapped, slot 2 if swapped)
# whose other operand is an `h.const` fixnum equal to `q`.
# local
def xa_air_r2u64_has_rt_cmp1(iv: list[Any], i: int, n: int, cmp_op, va, q, hc_m, swapped):
    if (i >= n):
        return None
    else:
        ins = al_vec_ref(iv, i)
        as_ = xa_air_inst_args(ins)
        s = (2 if al_truthy(swapped) else 1)
        o = (1 if al_truthy(swapped) else 2)
        if (al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "call.rt") and
            al_num_eq(xa_list_len(as_), 3) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-sym")) and
            al_equal(xa_air_r2u64_gen_cmp_op(str(xa_air_v_op_arg1(nth(0, as_)))), cmp_op) and
            al_eq(xa_air_v_op_tag(nth(s, as_)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(s, as_)), va) and
            al_eq(xa_air_v_op_tag(nth(o, as_)), sym("var")) and
            (xa_air_v_op_arg1(nth(o, as_)) in hc_m) and
            al_num_eq(hc_m.get(xa_air_v_op_arg1(nth(o, as_))), q)):
            return True
        else:
            return xa_air_r2u64_has_rt_cmp1(iv, al_wrap((i + 1)), n, cmp_op, va, q, hc_m, swapped)

# Collects verified `i64-vec-set` and generic-compare uses of `w-m` across `blocks[b..nb)`.
# local
def xa_air_r2u64_ex_uses(blocks: list[Any], b: int, nb: int, blkidx, in_m, def_m, vb_m, hc_m, w_m, gc_m, is_m, wok, gs):
    if (b >= nb):
        return [gc_m, is_m, wok, gs]
    else:
        blk = al_vec_ref(blocks, b)
        tm = xa_air_blk_term(blk)
        tas = (None if (tm is None) else xa_air_term_args(tm))
        br_ok = (
            al_bool((not (tm is None))) and
            (
                al_equal(str(xa_air_term_op(tm)), "br") and
                (
                    al_bool(al_num_eq(xa_list_len(tas), 3)) and
                    (
                        al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")) and
                        (
                            al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) and
                            (
                                al_bool((xa_air_v_op_arg2(nth(1, tas)) is None)) and
                                (
                                    al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref")) and
                                    al_bool((xa_air_v_op_arg2(nth(2, tas)) is None))
                                )
                            )
                        )
                    )
                )
            )
        )
        eqv = (xa_air_v_op_arg1(nth(0, tas)) if al_truthy(br_ok) else None)
        fb = (blkidx.get(str(xa_air_v_op_arg1(nth(1, tas)))) if al_truthy(br_ok) else None)
        sb = (blkidx.get(str(xa_air_v_op_arg1(nth(2, tas)))) if al_truthy(br_ok) else None)
        andv = (None if (eqv is None) else xa_air_r2u64_def_bin(def_m, eqv, "l.eq", [sym("imm-i"), 0]))
        srcv = (None if (andv is None) else xa_air_r2u64_def_bin(def_m, andv, "l.and", [sym("imm-i"), 7]))
        f1 = (
            (
                (
                    (
                        lambda fe:
                            (pairp(fe) and (al_bool((tail(fe) is None)) and al_bool(al_num_eq(head(head(fe)), b))))
                    )(in_m.get(fb))
                    if (not al_num_eq(fb, sb))
                    else None
                )
                if (not (sb is None))
                else None
            )
            if (not (fb is None))
            else None
        )
        if ((srcv is None) or (not al_truthy(f1))):
            return xa_air_r2u64_ex_uses(blocks, al_wrap((b + 1)), nb, blkidx, in_m, def_m, vb_m, hc_m, w_m, gc_m, is_m, wok, gs)
        else:
            vn = vb_m.get(srcv)
            opair = (xa_air_r2u64_def_bin(def_m, srcv, "l.or", None) if (vn is None) else None)
            if ((not (vn is None)) and (vn in w_m)):
                siv = xa_air_blk_insts(al_vec_ref(blocks, fb))
                civ = xa_air_blk_insts(al_vec_ref(blocks, sb))
                sarv = (
                    xa_air_r2u64_find_st_sar(siv, 0, al_len(siv), srcv, None)
                    if al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, sb)), "cold"))
                    else None
                )
                s1 = (
                    lambda se:
                        (pairp(se) and (al_bool((tail(se) is None)) and al_bool(al_num_eq(head(head(se)), b))))
                )(in_m.get(sb))
                cmc = (
                    xa_air_r2u64_find_fcmp_c(siv, 0, al_len(siv), srcv)
                    if ((sarv is None) and al_truthy(s1))
                    else None
                )
                if ((not (sarv is None)) and
                    al_truthy(xa_air_r2u64_has_rt_call(civ, 0, al_len(civ), None, vn, None))):
                    return xa_air_r2u64_ex_uses(blocks, al_wrap((b + 1)), nb, blkidx, in_m, def_m, vb_m, hc_m, w_m, gc_m, map_put(is_m, b, [eqv, sarv, b, fb, sb, srcv]), map_put(map_put(map_put(wok, srcv, sym("is")), sarv, True), andv, True), gs)
                elif ((not (cmc is None)) and
                    al_truthy(xa_air_r2u64_has_rt_cmp1(civ, 0, al_len(civ), nth(1, cmc), vn, nth(2, cmc), hc_m, nth(3, cmc)))):
                    return xa_air_r2u64_ex_uses(blocks, al_wrap((b + 1)), nb, blkidx, in_m, def_m, vb_m, hc_m, w_m, map_put(gc_m, b, [
                        eqv,
                        None,
                        srcv,
                        None,
                        vn,
                        [sym("imm-i"), nth(2, cmc)],
                        nth(0, cmc),
                        nth(1, cmc),
                        nth(3, cmc),
                        b,
                        fb,
                        sb
                    ]), is_m, map_put(map_put(map_put(wok, srcv, sym("gc")), andv, True), nth(0, cmc), True), map_put(gs, sb, True))
                else:
                    return xa_air_r2u64_ex_uses(blocks, al_wrap((b + 1)), nb, blkidx, in_m, def_m, vb_m, hc_m, w_m, gc_m, is_m, wok, gs)
            elif (pairp(opair) and
                al_truthy((
                    lambda se:
                        (pairp(se) and (al_bool((tail(se) is None)) and al_bool(al_num_eq(head(head(se)), b))))
                )(in_m.get(sb)))):
                w0 = head(opair)
                w1 = tail(opair)
                v0 = vb_m.get(w0)
                v1 = vb_m.get(w1)
                fiv = xa_air_blk_insts(al_vec_ref(blocks, fb))
                cm = (
                    xa_air_r2u64_find_fcmp(fiv, 0, al_len(fiv), w0, w1)
                    if (al_truthy(v0) and al_truthy(v1) and ((v0 in w_m) or (v1 in w_m)))
                    else None
                )
                va = (v1 if (al_truthy(cm) and al_truthy(nth(2, cm))) else v0)
                vb = (v0 if (al_truthy(cm) and al_truthy(nth(2, cm))) else v1)
                wa = (w1 if (al_truthy(cm) and al_truthy(nth(2, cm))) else w0)
                wb = (w0 if (al_truthy(cm) and al_truthy(nth(2, cm))) else w1)
                siv = xa_air_blk_insts(al_vec_ref(blocks, sb))
                if (al_truthy(cm) and al_truthy(xa_air_r2u64_has_rt_call(siv, 0, al_len(siv), nth(1, cm), va, vb))):
                    wo1 = map_put(map_put(map_put(wok, srcv, True), andv, True), nth(0, cm), True)
                    wo2 = (map_put(wo1, wa, sym("gc")) if (va in w_m) else wo1)
                    wo3 = (map_put(wo2, wb, sym("gc")) if (vb in w_m) else wo2)
                    return xa_air_r2u64_ex_uses(blocks, al_wrap((b + 1)), nb, blkidx, in_m, def_m, vb_m, hc_m, w_m, map_put(gc_m, b, [eqv, srcv, wa, wb, va, vb, nth(0, cm), nth(1, cm), None, b, fb, sb]), is_m, wo3, map_put(gs, sb, True))
                else:
                    return xa_air_r2u64_ex_uses(blocks, al_wrap((b + 1)), nb, blkidx, in_m, def_m, vb_m, hc_m, w_m, gc_m, is_m, wok, gs)
            else:
                return xa_air_r2u64_ex_uses(blocks, al_wrap((b + 1)), nb, blkidx, in_m, def_m, vb_m, hc_m, w_m, gc_m, is_m, wok, gs)

# Collects all `w-m` vars whose uses (or `l.val.bits` temps) appear in unverified operands.
# local
def xa_air_r2u64_ex_bad_ops(ops, w_m, vb_m, bad_m):
    if (ops is None):
        return bad_m
    else:
        op = head(ops)
        tg = xa_air_v_op_tag(op)
        if al_eq(tg, sym("var")):
            vn = xa_air_v_op_arg1(op)
            ov = vb_m.get(vn)
            if (vn in w_m):
                return xa_air_r2u64_ex_bad_ops(tail(ops), w_m, vb_m, map_put(bad_m, vn, True))
            elif ((not (ov is None)) and (ov in w_m)):
                return xa_air_r2u64_ex_bad_ops(tail(ops), w_m, vb_m, map_put(bad_m, ov, True))
            else:
                return xa_air_r2u64_ex_bad_ops(tail(ops), w_m, vb_m, bad_m)
        elif al_eq(tg, sym("blk-ref")):
            return xa_air_r2u64_ex_bad_ops(xa_append_fast(nth(2, op), tail(ops)), w_m, vb_m, bad_m)
        elif al_eq(tg, sym("sw-arm")):
            return xa_air_r2u64_ex_bad_ops(cons(nth(2, op), tail(ops)), w_m, vb_m, bad_m)
        else:
            return xa_air_r2u64_ex_bad_ops(tail(ops), w_m, vb_m, bad_m)

# Validates instruction and terminator uses across all blocks for Sub-Pass 2.
# local
def xa_air_r2u64_ex_chk_is(iv: list[Any], i: int, n: int, cold_p, scmp_p, w_m, vb_m, wok, bad_m):
    if (i >= n):
        return bad_m
    else:
        ins = al_vec_ref(iv, i)
        op = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
        ds = xa_air_inst_dsts(ins)
        as_ = xa_air_inst_args(ins)
        one = (pairp(ds) and al_bool((tail(ds) is None)))
        d0 = (xa_air_v_dst_name(head(ds)) if al_truthy(one) else None)
        ok = al_or(
            ((al_equal(op, "l.select") and al_bool((d0 in w_m))) if al_truthy(one) else None),
            lambda: al_or(
                (
                    (
                        al_bool((d0 in wok)) and
                        (
                            al_equal(op, "l.val.bits") or
                            (
                                al_equal(op, "l.or") or
                                (
                                    al_equal(op, "l.and") or
                                    (
                                        al_equal(op, "l.sar") or
                                        (
                                            al_equal(op, "l.lt") or
                                            (
                                                al_equal(op, "l.le") or
                                                (al_equal(op, "l.gt") or (al_equal(op, "l.ge") or al_equal(op, "l.eq")))
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                    if al_truthy(one)
                    else None
                ),
                lambda: (
                    (
                        (
                            (
                                lambda rn:
                                    al_or(
                                        (
                                            (al_equal(rn, "rt_fbip_i64_vec_set") or al_equal(rn, "rt_b_i64_vec_set"))
                                            if al_truthy(cold_p)
                                            else None
                                        ),
                                        lambda: (
                                            al_bool((not (xa_air_r2u64_gen_cmp_op(rn) is None)))
                                            if al_truthy((cold_p if al_truthy(cold_p) else scmp_p))
                                            else None
                                        )
                                    )
                            )(str(xa_air_v_op_arg1(head(as_))))
                            if al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym"))
                            else None
                        )
                        if pairp(as_)
                        else None
                    )
                    if al_equal(op, "call.rt")
                    else None
                )
            )
        )
        return xa_air_r2u64_ex_chk_is(iv, al_wrap((i + 1)), n, cold_p, scmp_p, w_m, vb_m, wok, (bad_m if al_truthy(ok) else xa_air_r2u64_ex_bad_ops(as_, w_m, vb_m, bad_m)))

# Validates terminator `blk-ref` args against `w-m` block params.
# local
def xa_air_r2u64_ex_chk_bref(targs, bps, w_m, vb_m, bad_m):
    if (targs is None):
        return bad_m
    else:
        a = head(targs)
        pn = (xa_air_v_param_name(head(bps)) if pairp(bps) else None)
        ok = (
            al_bool((not (pn is None))) and
            (
                al_bool((pn in w_m)) and
                (al_eq(xa_air_v_op_tag(a), sym("var")) and al_bool((xa_air_v_op_arg1(a) in w_m)))
            )
        )
        return xa_air_r2u64_ex_chk_bref(tail(targs), (tail(bps) if pairp(bps) else None), w_m, vb_m, (bad_m if al_truthy(ok) else xa_air_r2u64_ex_bad_ops([a], w_m, vb_m, bad_m)))

# Validates all terminator operands of one block for Sub-Pass 2.
# local
def xa_air_r2u64_ex_chk_term(ops, blkidx, blocks: list[Any], w_m, vb_m, bad_m):
    if (ops is None):
        return bad_m
    else:
        op = head(ops)
        tg = xa_air_v_op_tag(op)
        if al_eq(tg, sym("blk-ref")):
            tid = blkidx.get(str(xa_air_v_op_arg1(op)))
            bps = (None if (tid is None) else xa_air_blk_params(al_vec_ref(blocks, tid)))
            return xa_air_r2u64_ex_chk_term(tail(ops), blkidx, blocks, w_m, vb_m, xa_air_r2u64_ex_chk_bref(xa_air_v_op_arg2(op), bps, w_m, vb_m, bad_m))
        elif al_eq(tg, sym("sw-arm")):
            return xa_air_r2u64_ex_chk_term(cons(nth(2, op), tail(ops)), blkidx, blocks, w_m, vb_m, bad_m)
        else:
            return xa_air_r2u64_ex_chk_term(tail(ops), blkidx, blocks, w_m, vb_m, xa_air_r2u64_ex_bad_ops([op], w_m, vb_m, bad_m))

# Scans all blocks checking every use of `w-m` vars and their `l.val.bits` temps.
# local
def xa_air_r2u64_ex_chk_blks(blocks: list[Any], b: int, nb: int, blkidx, w_m, vb_m, wok, gs, bad_m):
    if (b >= nb):
        return bad_m
    else:
        blk = al_vec_ref(blocks, b)
        iv = xa_air_blk_insts(blk)
        b1 = xa_air_r2u64_ex_chk_is(iv, 0, al_len(iv), xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold"), al_bool((b in gs)), w_m, vb_m, wok, bad_m)
        tm = xa_air_blk_term(blk)
        return xa_air_r2u64_ex_chk_blks(blocks, al_wrap((b + 1)), nb, blkidx, w_m, vb_m, wok, gs, (
            b1
            if (tm is None)
            else xa_air_r2u64_ex_chk_term(xa_air_term_args(tm), blkidx, blocks, w_m, vb_m, b1)
        ))

# Prunes `bad-m` and producer-invalidated members from `w-m`.
# local
def xa_air_r2u64_ex_prune_ks(ks, bad_m, dm_m, def_m, in_m, valtbl, hc_m, w_m, acc, chg):
    if (ks is None):
        return cons(acc, chg)
    else:
        k = head(ks)
        kind = w_m.get(k)
        drop = (True if (k in bad_m) else ((
            lambda as_:
                (
                    lambda a:
                        (
                            lambda b:
                                al_bool((not (((al_eq(xa_air_v_op_tag(a), sym("var")) and
                                            (xa_air_v_op_arg1(a) in w_m) and
                                            (not (xa_air_v_op_arg1(a) in bad_m))) or
                                        al_truthy(xa_air_r2u64_val_fix_p(a, valtbl, hc_m))) and
                                    ((al_eq(xa_air_v_op_tag(b), sym("var")) and
                                            (xa_air_v_op_arg1(b) in w_m) and
                                            (not (xa_air_v_op_arg1(b) in bad_m))) or
                                        al_truthy(xa_air_r2u64_val_fix_p(b, valtbl, hc_m))))))
                        )(nth(2, as_))
                )(nth(1, as_))
        )(xa_air_inst_args(tail(def_m.get(k)))) if al_eq(kind, sym("sel")) else ((
            lambda dm:
                al_bool((not al_truthy(xa_air_r2u64_ex_edges_ok(in_m.get(nth(3, dm)), nth(4, dm), dm, w_m, valtbl, hc_m))))
        )(dm_m.get(k)) if al_eq(kind, sym("dm")) else (None if al_eq(kind, sym("cr")) else al_bool((not al_truthy(xa_air_r2u64_ex_edges_ok(in_m.get(head(def_m.get(k))), tail(kind), None, w_m, valtbl, hc_m))))))))
        return xa_air_r2u64_ex_prune_ks(tail(ks), bad_m, dm_m, def_m, in_m, valtbl, hc_m, w_m, (acc if al_truthy(drop) else map_put(acc, k, kind)), (chg if al_truthy(chg) else drop))

# Prunes candidate Exact-64-bit web `w-m` to a verified closed fixpoint.
# local
def xa_air_r2u64_ex_fixpoint(blocks: list[Any], nb: int, blkidx, in_m, dm_m, def_m, vb_m, valtbl, hc_m, tq, w_m, rem: int):
    if (al_num_eq(al_len(w_m), 0) or (rem <= 0)):
        return [{}, {}, {}]
    else:
        ur = xa_air_r2u64_ex_uses(blocks, 0, nb, blkidx, in_m, def_m, vb_m, hc_m, w_m, {}, {}, {}, {})
        bad0 = xa_air_r2u64_ex_chk_blks(blocks, 0, nb, blkidx, w_m, vb_m, nth(2, ur), nth(3, ur), {})
        bad = xa_air_r2u64_gd_bad(
            map_keys(nth(1, ur)),
            nth(1, ur),
            def_m,
            vb_m,
            w_m,
            tq,
            0,
            xa_air_r2u64_gd_bad(map_keys(nth(0, ur)), nth(0, ur), def_m, vb_m, w_m, tq, 1, bad0)
        )
        pr = xa_air_r2u64_ex_prune_ks(map_keys(w_m), bad, dm_m, def_m, in_m, valtbl, hc_m, w_m, {}, None)
        if (not al_truthy(tail(pr))):
            return [w_m, nth(0, ur), nth(1, ur)]
        else:
            return xa_air_r2u64_ex_fixpoint(blocks, nb, blkidx, in_m, dm_m, def_m, vb_m, valtbl, hc_m, tq, head(pr), al_wrap((rem - 1)))

# Allocates fresh raw `i64` twin names for every `v` in `ks`.
# local
def xa_air_r2u64_ex_alloc_raw(ks, valtbl, tid: int, rmap):
    if (ks is None):
        return cons(rmap, tid)
    else:
        fr = xa_air_opt_fresh_var("_ex64_", tid, valtbl)
        return xa_air_r2u64_ex_alloc_raw(tail(ks), valtbl, tail(fr), map_put(rmap, head(ks), head(fr)))

# Resolves a `val` operand `opnd` to an exact raw `i64` operand via `rmap`/`hc-m` or `val.bits + sar 3`.
# local
def xa_air_r2u64_ex_raw_op(opnd, rmap, hc_m, valtbl, tid: int, prep):
    vn = (xa_air_v_op_arg1(opnd) if al_eq(xa_air_v_op_tag(opnd), sym("var")) else None)
    if ((not (vn is None)) and (vn in rmap)):
        return [[sym("var"), rmap.get(vn)], prep, tid]
    elif ((not (vn is None)) and (vn in hc_m)):
        return [[sym("imm-i"), hc_m.get(vn)], prep, tid]
    else:
        f1 = xa_air_opt_fresh_var("_exb_", tid, valtbl)
        f2 = xa_air_opt_fresh_var("_exr_", tail(f1), valtbl)
        i1 = xa_air_mk_inst([[head(f1), "i64"]], "l.val.bits", [opnd], None, None, None)
        i2 = xa_air_mk_inst(
            [[head(f2), "i64"]],
            "l.sar",
            [[sym("var"), head(f1)], [sym("imm-i"), 3]],
            None,
            None,
            None
        )
        return [[sym("var"), head(f2)], cons(i2, cons(i1, prep)), tail(f2)]

# Rewrites block params and terminator edge args for Sub-Pass 2.
# local
def xa_air_r2u64_ex_rw_ps(ps, rmap, acc):
    if (ps is None):
        return reverse(acc)
    else:
        p = head(ps)
        pn = xa_air_v_param_name(p)
        return xa_air_r2u64_ex_rw_ps(tail(ps), rmap, cons(([rmap.get(pn), "i64", None] if (pn in rmap) else p), acc))

# Rewrites edge arg list `targs` targeting `rmap` block params.
# local
def xa_air_r2u64_ex_rw_eargs(targs, bps, rmap, hc_m, valtbl, tid: int, prep, acc):
    if (targs is None):
        return [reverse(acc), prep, tid]
    else:
        a = head(targs)
        pn = (xa_air_v_param_name(head(bps)) if pairp(bps) else None)
        if ((not (pn is None)) and (pn in rmap)):
            rr = xa_air_r2u64_ex_raw_op(a, rmap, hc_m, valtbl, tid, prep)
            return xa_air_r2u64_ex_rw_eargs(tail(targs), tail(bps), rmap, hc_m, valtbl, nth(2, rr), nth(1, rr), cons(nth(0, rr), acc))
        else:
            return xa_air_r2u64_ex_rw_eargs(tail(targs), (tail(bps) if pairp(bps) else None), rmap, hc_m, valtbl, tid, prep, cons(a, acc))

# Rewrites one `blk-ref` operand targeting `rmap` block params.
# local
def xa_air_r2u64_ex_rw_bref(op, blkidx, blocks: list[Any], rmap, hc_m, valtbl, tid: int, prep):
    tb = blkidx.get(str(xa_air_v_op_arg1(op)))
    bps = (None if (tb is None) else xa_air_blk_params(al_vec_ref(blocks, tb)))
    er = xa_air_r2u64_ex_rw_eargs(xa_air_v_op_arg2(op), bps, rmap, hc_m, valtbl, tid, prep, None)
    return [[sym("blk-ref"), xa_air_v_op_arg1(op), nth(0, er)], nth(1, er), nth(2, er)]

# Rewrites terminator operands targeting `rmap` block params.
# local
def xa_air_r2u64_ex_rw_tops(ops, blkidx, blocks: list[Any], rmap, hc_m, valtbl, tid: int, prep, acc):
    if (ops is None):
        return [reverse(acc), prep, tid]
    else:
        op = head(ops)
        tg = xa_air_v_op_tag(op)
        if al_eq(tg, sym("blk-ref")):
            er = xa_air_r2u64_ex_rw_bref(op, blkidx, blocks, rmap, hc_m, valtbl, tid, prep)
            return xa_air_r2u64_ex_rw_tops(tail(ops), blkidx, blocks, rmap, hc_m, valtbl, nth(2, er), nth(1, er), cons(nth(0, er), acc))
        elif (al_eq(tg, sym("sw-arm")) and al_eq(xa_air_v_op_tag(nth(2, op)), sym("blk-ref"))):
            er = xa_air_r2u64_ex_rw_bref(nth(2, op), blkidx, blocks, rmap, hc_m, valtbl, tid, prep)
            return xa_air_r2u64_ex_rw_tops(tail(ops), blkidx, blocks, rmap, hc_m, valtbl, nth(2, er), nth(1, er), cons([sym("sw-arm"), nth(1, op), nth(0, er)], acc))
        else:
            return xa_air_r2u64_ex_rw_tops(tail(ops), blkidx, blocks, rmap, hc_m, valtbl, tid, prep, cons(op, acc))

# Boxes any `rmap` arg in a cold `call.rt` arg list via `(call.rt rt_i64_to_val raw)`.
# local
def xa_air_r2u64_ex_box_args(as_, rmap, valtbl, tid: int, prep, acc):
    if (as_ is None):
        return [reverse(acc), prep, tid]
    else:
        a = head(as_)
        if (al_eq(xa_air_v_op_tag(a), sym("var")) and (xa_air_v_op_arg1(a) in rmap)):
            fr = xa_air_opt_fresh_var("_exbx_", tid, valtbl)
            bi = xa_air_mk_inst(
                [[head(fr), "val"]],
                "call.rt",
                [[sym("imm-sym"), "rt_i64_to_val"], [sym("var"), rmap.get(xa_air_v_op_arg1(a))]],
                None,
                None,
                None
            )
            return xa_air_r2u64_ex_box_args(tail(as_), rmap, valtbl, tail(fr), cons(bi, prep), cons([sym("var"), head(fr)], acc))
        else:
            return xa_air_r2u64_ex_box_args(tail(as_), rmap, valtbl, tid, prep, cons(a, acc))

# Rewrites one block's instructions for Sub-Pass 2.
# local
def xa_air_r2u64_ex_rw_is(iv: list[Any], i: int, n: int, rmap, hc_m, valtbl, fold_eq, sar_sub, gc_or, gc_cmp, cold_v, tid: int, acc):
    if (i >= n):
        return cons(xa_air_list_to_vec(reverse(acc)), tid)
    else:
        ins = al_vec_ref(iv, i)
        op = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
        ds = xa_air_inst_dsts(ins)
        as_ = xa_air_inst_args(ins)
        one = (pairp(ds) and al_bool((tail(ds) is None)))
        d0 = (xa_air_v_dst_name(head(ds)) if al_truthy(one) else None)
        if (al_truthy(one) and al_equal(op, "l.select") and (d0 in rmap)):
            r1 = xa_air_r2u64_ex_raw_op(nth(1, as_), rmap, hc_m, valtbl, tid, acc)
            r2 = xa_air_r2u64_ex_raw_op(nth(2, as_), rmap, hc_m, valtbl, nth(2, r1), nth(1, r1))
            ni = xa_air_mk_inst(
                [[rmap.get(d0), "i64"]],
                "l.select",
                [nth(0, as_), nth(0, r1), nth(0, r2)],
                None,
                xa_air_inst_src(ins),
                None
            )
            return xa_air_r2u64_ex_rw_is(iv, al_wrap((i + 1)), n, rmap, hc_m, valtbl, fold_eq, sar_sub, gc_or, gc_cmp, cold_v, nth(2, r2), cons(ni, nth(1, r2)))
        elif (al_truthy(one) and (d0 in fold_eq)):
            return xa_air_r2u64_ex_rw_is(iv, al_wrap((i + 1)), n, rmap, hc_m, valtbl, fold_eq, sar_sub, gc_or, gc_cmp, cold_v, tid, cons(
                xa_air_mk_inst(ds, "l.eq", [[sym("imm-i"), 0], [sym("imm-i"), 0]], None, xa_air_inst_src(ins), None),
                acc
            ))
        elif (al_truthy(one) and ((d0 in sar_sub) or (d0 in gc_or))):
            tvar = (sar_sub.get(d0) if (d0 in sar_sub) else gc_or.get(d0))
            return xa_air_r2u64_ex_rw_is(iv, al_wrap((i + 1)), n, rmap, hc_m, valtbl, fold_eq, sar_sub, gc_or, gc_cmp, cold_v, tid, cons(
                xa_air_mk_inst(
                    ds,
                    "l.add",
                    [[sym("var"), tvar], [sym("imm-i"), 0]],
                    None,
                    xa_air_inst_src(ins),
                    None
                ),
                acc
            ))
        elif (al_truthy(one) and (d0 in gc_cmp)):
            ci = gc_cmp.get(d0)
            a0 = nth(1, ci)
            a1 = nth(2, ci)
            r1 = (
                [tail(a0), acc, tid]
                if al_eq(head(a0), sym("raw"))
                else (
                    lambda fr:
                        [
                            [sym("var"), head(fr)],
                            cons(
                                xa_air_mk_inst([[head(fr), "i64"]], "l.sar", [tail(a0), [sym("imm-i"), 3]], None, None, None),
                                acc
                            ),
                            tail(fr)
                        ]
                )(xa_air_opt_fresh_var("_excr_", tid, valtbl))
            )
            r2 = (
                [tail(a1), nth(1, r1), nth(2, r1)]
                if al_eq(head(a1), sym("raw"))
                else (
                    lambda fr:
                        [
                            [sym("var"), head(fr)],
                            cons(
                                xa_air_mk_inst([[head(fr), "i64"]], "l.sar", [tail(a1), [sym("imm-i"), 3]], None, None, None),
                                nth(1, r1)
                            ),
                            tail(fr)
                        ]
                )(xa_air_opt_fresh_var("_excr_", nth(2, r1), valtbl))
            )
            return xa_air_r2u64_ex_rw_is(iv, al_wrap((i + 1)), n, rmap, hc_m, valtbl, fold_eq, sar_sub, gc_or, gc_cmp, cold_v, nth(2, r2), cons(
                xa_air_mk_inst(ds, nth(0, ci), [nth(0, r1), nth(0, r2)], None, xa_air_inst_src(ins), None),
                nth(1, r2)
            ))
        elif (al_truthy(one) and (not (cold_v is None)) and al_equal(d0, head(cold_v))):
            return xa_air_r2u64_ex_rw_is(iv, al_wrap((i + 1)), n, rmap, hc_m, valtbl, fold_eq, sar_sub, gc_or, gc_cmp, cold_v, tid, cons(
                xa_air_mk_inst(
                    [[tail(cold_v), "i64"]],
                    "call.rt",
                    [[sym("imm-sym"), "rt_val_to_raw_i64"], [sym("var"), d0]],
                    None,
                    xa_air_inst_src(ins),
                    None
                ),
                cons(ins, acc)
            ))
        elif al_equal(op, "call.rt"):
            br = xa_air_r2u64_ex_box_args(as_, rmap, valtbl, tid, acc, None)
            ni = (
                ins
                if al_eq(nth(1, br), acc)
                else xa_air_mk_inst(
                    ds,
                    op,
                    nth(0, br),
                    xa_air_inst_facts(ins),
                    xa_air_inst_src(ins),
                    xa_air_inst_attrs(ins)
                )
            )
            return xa_air_r2u64_ex_rw_is(iv, al_wrap((i + 1)), n, rmap, hc_m, valtbl, fold_eq, sar_sub, gc_or, gc_cmp, cold_v, nth(2, br), cons(ni, nth(1, br)))
        elif (al_truthy(one) and
            al_equal(op, "l.val.bits") and
            pairp(as_) and
            al_eq(xa_air_v_op_tag(head(as_)), sym("var")) and
            (xa_air_v_op_arg1(head(as_)) in rmap)):
            f1 = xa_air_opt_fresh_var("_exnf_", tid, valtbl)
            f2 = xa_air_opt_fresh_var("_exnc_", tail(f1), valtbl)
            rv = [sym("var"), rmap.get(xa_air_v_op_arg1(head(as_)))]
            i1 = xa_air_mk_inst(
                [[head(f1), "i64"]],
                "l.add",
                [rv, [sym("imm-i"), 1152921504606846976]],
                None,
                None,
                None
            )
            i2 = xa_air_mk_inst(
                [[head(f2), "b1"]],
                "l.ugt",
                [[sym("var"), head(f1)], [sym("imm-i"), 2305843009213693951]],
                None,
                None,
                None
            )
            i3 = xa_air_mk_inst(ds, "l.zext", [[sym("imm-type"), "i64"], [sym("var"), head(f2)]], None, None, None)
            return xa_air_r2u64_ex_rw_is(iv, al_wrap((i + 1)), n, rmap, hc_m, valtbl, fold_eq, sar_sub, gc_or, gc_cmp, cold_v, tail(f2), cons(i3, cons(i2, cons(i1, acc))))
        else:
            return xa_air_r2u64_ex_rw_is(iv, al_wrap((i + 1)), n, rmap, hc_m, valtbl, fold_eq, sar_sub, gc_or, gc_cmp, cold_v, tid, cons(ins, acc))

# Prepares generic-compare, `iset`, and diamond rewrite maps for Sub-Pass 2.
# local
def xa_air_r2u64_ex_prep_gc(ks, gc_m, rmap, valtbl, hc_m, fold_eq, gc_or, gc_cmp):
    if (ks is None):
        return [fold_eq, gc_or, gc_cmp]
    else:
        gc = gc_m.get(head(ks))
        eqv = nth(0, gc)
        orv = nth(1, gc)
        wa = nth(2, gc)
        wb = nth(3, gc)
        va = nth(4, gc)
        vb = nth(5, gc)
        cdst = nth(6, gc)
        cop = nth(7, gc)
        sw = nth(8, gc)
        if (wb is None):
            ra = cons(sym("raw"), [sym("var"), rmap.get(va)])
            rc = cons(sym("raw"), vb)
            return xa_air_r2u64_ex_prep_gc(tail(ks), gc_m, rmap, valtbl, hc_m, map_put(fold_eq, eqv, True), gc_or, map_put(gc_cmp, cdst, ([cop, rc, ra] if al_truthy(sw) else [cop, ra, rc])))
        else:
            in0 = al_bool((va in rmap))
            in1 = al_bool((vb in rmap))
            f0 = (in0 if al_truthy(in0) else xa_air_r2u64_val_fix_p([sym("var"), va], valtbl, hc_m))
            f1 = (in1 if al_truthy(in1) else xa_air_r2u64_val_fix_p([sym("var"), vb], valtbl, hc_m))
            op0 = (cons(sym("raw"), [sym("var"), rmap.get(va)]) if al_truthy(in0) else (cons(sym("raw"), [sym("imm-i"), hc_m.get(va)]) if (va in hc_m) else cons(sym("sar"), [sym("var"), wa])))
            op1 = (cons(sym("raw"), [sym("var"), rmap.get(vb)]) if al_truthy(in1) else (cons(sym("raw"), [sym("imm-i"), hc_m.get(vb)]) if (vb in hc_m) else cons(sym("sar"), [sym("var"), wb])))
            return xa_air_r2u64_ex_prep_gc(tail(ks), gc_m, rmap, valtbl, hc_m, (map_put(fold_eq, eqv, True) if (al_truthy(f0) and al_truthy(f1)) else fold_eq), (gc_or if (al_truthy(f0) and al_truthy(f1)) else (map_put(gc_or, orv, wb) if al_truthy(in0) else (map_put(gc_or, orv, wa) if al_truthy(in1) else gc_or))), map_put(gc_cmp, cdst, [cop, op0, op1]))

# Populates `fold-eq` and `sar-sub` from verified `iset` entries.
# local
def xa_air_r2u64_ex_prep_iset(ks, is_m, vb_m, rmap, fold_eq, sar_sub):
    if (ks is None):
        return cons(fold_eq, sar_sub)
    else:
        im = is_m.get(head(ks))
        w = nth(5, im)
        return xa_air_r2u64_ex_prep_iset(tail(ks), is_m, vb_m, rmap, map_put(fold_eq, nth(0, im), True), map_put(sar_sub, nth(1, im), rmap.get(vb_m.get(w))))

# Populates `ld-jmp` and `cold-unbox` maps for diamonds in `rmap`.
# local
def xa_air_r2u64_ex_prep_dms(ks, dm_m, blocks: list[Any], rmap, in_m, valtbl, tid: int, ld_jmp, cold_un):
    if (ks is None):
        return [ld_jmp, cold_un, tid]
    else:
        pnm = head(ks)
        if (not (pnm in rmap)):
            return xa_air_r2u64_ex_prep_dms(tail(ks), dm_m, blocks, rmap, in_m, valtbl, tid, ld_jmp, cold_un)
        else:
            dm = dm_m.get(pnm)
            b = nth(0, dm)
            cb = nth(2, dm)
            jb = nth(3, dm)
            slot = nth(4, dm)
            jnm = str(xa_air_blk_name(al_vec_ref(blocks, jb)))
            lj1 = map_put(ld_jmp, b, [jnm, xa_air_r2u64_set_slot(nth(10, dm), slot, [sym("var"), nth(5, dm)], 0, None), nth(5, dm)])
            ces = in_m.get(cb)
            if (pairp(ces) and pairp(tail(ces))):
                fr = xa_air_opt_fresh_var("_exu_", tid, valtbl)
                return xa_air_r2u64_ex_prep_dms(tail(ks), dm_m, blocks, rmap, in_m, valtbl, tail(fr), lj1, map_put(cold_un, cb, [
                    nth(9, dm),
                    head(fr),
                    jnm,
                    xa_air_r2u64_set_slot(nth(11, dm), slot, [sym("var"), head(fr)], 0, None)
                ]))
            else:
                return xa_air_r2u64_ex_prep_dms(tail(ks), dm_m, blocks, rmap, in_m, valtbl, tid, lj1, cold_un)

# Populates `cold-un` entries for surviving single-cold-pred `rt_b_i64_vec_ref` join params in `cr-m`.
# local
def xa_air_r2u64_ex_prep_crs(ks, cr_m, blocks: list[Any], rmap, valtbl, tid: int, cold_un):
    if (ks is None):
        return cons(cold_un, tid)
    else:
        pnm = head(ks)
        if (not (pnm in rmap)):
            return xa_air_r2u64_ex_prep_crs(tail(ks), cr_m, blocks, rmap, valtbl, tid, cold_un)
        else:
            cr = cr_m.get(pnm)
            fr = xa_air_opt_fresh_var("_exu_", tid, valtbl)
            jnm = str(xa_air_blk_name(al_vec_ref(blocks, nth(4, cr))))
            return xa_air_r2u64_ex_prep_crs(tail(ks), cr_m, blocks, rmap, valtbl, tail(fr), map_put(cold_un, nth(0, cr), [
                nth(1, cr),
                head(fr),
                jnm,
                xa_air_r2u64_set_slot(nth(3, cr), nth(2, cr), [sym("var"), head(fr)], 0, None)
            ]))

# Rewrites all blocks for Sub-Pass 2 (`xa-air-r2u64-exact-unbox-fn`).
# local
def xa_air_r2u64_ex_rw_blks(blocks: list[Any], b: int, nb: int, blkidx, rmap, rmx, hc_m, valtbl, jf, sar_sub, gc_or, gc_cmp, ld_jmp, cold_un, tid: int, acc):
    if (b >= nb):
        return xa_air_list_to_vec(reverse(acc))
    else:
        blk = al_vec_ref(blocks, b)
        nps = xa_air_r2u64_ex_rw_ps(xa_air_blk_params(blk), rmap, None)
        cu = cold_un.get(b)
        lj = ld_jmp.get(b)
        tm = xa_air_blk_term(blk)
        ir = xa_air_r2u64_ex_rw_is(xa_air_blk_insts(blk), 0, al_len(xa_air_blk_insts(blk)), rmap, hc_m, valtbl, {}, sar_sub, gc_or, gc_cmp, (None if (cu is None) else cons(nth(0, cu), nth(1, cu))), tid, None)
        tm0 = (xa_air_mk_term(
            "jump",
            [[sym("blk-ref"), nth(0, lj), nth(1, lj)]],
            xa_air_term_src(tm),
            xa_air_term_attrs(tm)
        ) if (not (lj is None)) else (xa_air_mk_term(
            "jump",
            [[sym("blk-ref"), nth(2, cu), nth(3, cu)]],
            xa_air_term_src(tm),
            xa_air_term_attrs(tm)
        ) if (not (cu is None)) else (xa_air_mk_term(
            "jump",
            [[sym("blk-ref"), jf.get(b), None]],
            xa_air_term_src(tm),
            xa_air_term_attrs(tm)
        ) if (b in jf) else tm)))
        tr = (
            None
            if (tm0 is None)
            else xa_air_r2u64_ex_rw_tops(xa_air_term_args(tm0), blkidx, blocks, rmx, hc_m, valtbl, tail(ir), None, None)
        )
        iv1 = (
            head(ir)
            if ((tr is None) or (nth(1, tr) is None))
            else xa_air_list_to_vec(
                xa_append_fast(
                    reverse(xa_air_opt_gvn_prefix(head(ir), 0, al_len(head(ir)), None)),
                    reverse(nth(1, tr))
                )
            )
        )
        ntm = (
            None
            if (tm0 is None)
            else xa_air_mk_term(xa_air_term_op(tm0), nth(0, tr), xa_air_term_src(tm0), xa_air_term_attrs(tm0))
        )
        return xa_air_r2u64_ex_rw_blks(blocks, al_wrap((b + 1)), nb, blkidx, rmap, rmx, hc_m, valtbl, jf, sar_sub, gc_or, gc_cmp, ld_jmp, cold_un, (tail(ir) if (tr is None) else nth(2, tr)), cons(xa_air_mk_blk(b, xa_air_blk_name(blk), nps, iv1, ntm, xa_air_blk_attrs(blk)), acc))

# Adds identity `rmap` entries for the already-raw slot args of `ld-jmp` (field 2) / `cold-un` (field 1) rewrites.
# local
def xa_air_r2u64_ex_raw_ids(ks, m, fi: int, rmap):
    if (ks is None):
        return rmap
    else:
        rn = nth(fi, m.get(head(ks)))
        return xa_air_r2u64_ex_raw_ids(tail(ks), m, fi, map_put(rmap, rn, rn))

# Seeds `w-m` with keys `ks` mapped to tag `tg`.
# local
def xa_air_r2u64_ex_seed_dms(ks, tg, w_m):
    if (ks is None):
        return w_m
    else:
        return xa_air_r2u64_ex_seed_dms(tail(ks), tg, map_put(w_m, head(ks), tg))

# Fixed-point growth loop for Exact-64-bit web `w-m`.
# local
def xa_air_r2u64_ex_grow_fp(blocks: list[Any], nb: int, in_m, inst_tgts, fact_m, valtbl, hc_m, w_m, rem: int):
    if (rem <= 0):
        return w_m
    else:
        r = xa_air_r2u64_ex_grow_blks(blocks, 0, nb, in_m, inst_tgts, fact_m, valtbl, hc_m, w_m, None)
        if (not al_truthy(tail(r))):
            return head(r)
        else:
            return xa_air_r2u64_ex_grow_fp(blocks, nb, in_m, inst_tgts, fact_m, valtbl, hc_m, head(r), al_wrap((rem - 1)))

# Sub-pass 2: full-64-bit exact raw-i64 unboxing of `i64-vec-ref` -> `l.select`/phi -> `i64-vec-set` & generic `<`/`=`.
# local
def xa_air_r2u64_exact_unbox_fn(fn):
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    if ((nb < 4) or (not al_truthy(xa_air_r2u64_can_rt_call_p(fn)))):
        return fn
    else:
        blkidx = xa_air_fn_blkidx(fn)
        valtbl = xa_air_fn_valtbl(fn)
        inst_tgts = xa_air_dbp_inst_tgts_blks(blocks, 0, nb, {})
        fact_m = xa_air_uiv_fact_refs(fn, blocks, 0, nb, xa_air_dbp_mark_pfacts(xa_air_fn_params(fn), {}))
        in_m = xa_air_r2u64_in_edges(blocks, 0, nb, blkidx, {})
        dm0 = xa_air_r2u64_find_dms(blocks, 0, nb, blkidx, inst_tgts, fact_m, in_m, {})
        if al_num_eq(al_len(dm0), 0):
            return fn
        else:
            cr0 = xa_air_r2u64_ex_cold_refs(blocks, 0, nb, in_m, inst_tgts, fact_m, dm0, {})
            sc = xa_air_r2u64_scan_blks(blocks, 0, nb, {}, {}, {})
            def0 = nth(0, sc)
            hc_m = nth(1, sc)
            vb_m = nth(2, sc)
            w0 = xa_air_r2u64_ex_seed_dms(map_keys(cr0), sym("cr"), xa_air_r2u64_ex_seed_dms(map_keys(dm0), sym("dm"), {}))
            wg = xa_air_r2u64_ex_grow_fp(blocks, nb, in_m, inst_tgts, fact_m, valtbl, hc_m, w0, 8)
            fp = xa_air_r2u64_ex_fixpoint(blocks, nb, blkidx, in_m, dm0, def0, vb_m, valtbl, hc_m, xa_air_r2u64_tq_blks(blocks, 0, nb, {}, {}), wg, 8)
            wf = nth(0, fp)
            if al_num_eq(al_len(wf), 0):
                return fn
            else:
                rm_r = xa_air_r2u64_ex_alloc_raw(map_keys(wf), valtbl, 0, {})
                rmap = head(rm_r)
                tid0 = tail(rm_r)
                ir = xa_air_r2u64_ex_prep_iset(map_keys(nth(2, fp)), nth(2, fp), vb_m, rmap, {}, {})
                gr = xa_air_r2u64_ex_prep_gc(map_keys(nth(1, fp)), nth(1, fp), rmap, valtbl, hc_m, head(ir), {}, {})
                dr = xa_air_r2u64_ex_prep_dms(map_keys(dm0), dm0, blocks, rmap, in_m, valtbl, tid0, {}, {})
                cu = xa_air_r2u64_ex_prep_crs(map_keys(cr0), cr0, blocks, rmap, valtbl, nth(2, dr), nth(1, dr))
                rmx = xa_air_r2u64_ex_raw_ids(map_keys(head(cu)), head(cu), 1, xa_air_r2u64_ex_raw_ids(map_keys(nth(0, dr)), nth(0, dr), 2, rmap))
                eqb = xa_air_r2u64_eqb(map_keys(nth(1, fp)), nth(1, fp), 0, blocks, blkidx, def0, vb_m, hc_m, {})
                gp = xa_air_r2u64_gplan(
                    map_keys(nth(1, fp)),
                    nth(1, fp),
                    eqb,
                    rmap,
                    valtbl,
                    hc_m,
                    def0,
                    xa_air_r2u64_ucnt_blks(blocks, 0, nb, 0, {}),
                    xa_air_r2u64_gvc(map_keys(nth(1, fp)), nth(1, fp), eqb, {}),
                    xa_air_r2u64_eqb(map_keys(nth(2, fp)), nth(2, fp), 1, blocks, blkidx, def0, vb_m, hc_m, {}),
                    {}
                )
                nblks = xa_air_r2u64_ex_rw_blks(blocks, 0, nb, blkidx, rmap, rmx, hc_m, valtbl, head(gp), tail(ir), tail(gp), nth(2, gr), nth(0, dr), head(cu), tail(cu), None)
                return xa_air_opt_drop_dead_bp_fn(xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn, nblks)))

# True when edge `p -> b` dominates `b` (`idom[b] == p`, single arm of `p` enters `b`, all other preds are back-edges).
# local
def xa_air_r2u64_edge_dom_p(p: int, b: int, blocks: list[Any], blkidx, in_m, idom, nb: int):
    if (not al_equal(idom.get(b), p)):
        return None
    else:
        tm = xa_air_blk_term(al_vec_ref(blocks, p))
        tas = (None if (tm is None) else xa_air_term_args(tm))
        b1 = (
            al_bool((not (tm is None))) and
            (
                al_equal(str(xa_air_term_op(tm)), "br") and
                (
                    al_bool(al_num_eq(xa_list_len(tas), 3)) and
                    (
                        al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) and
                        (
                            al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref")) and
                            al_bool((not al_equal(str(xa_air_v_op_arg1(nth(1, tas))), str(xa_air_v_op_arg1(nth(2, tas))))))
                        )
                    )
                )
            )
        )
        return (xa_air_r2u64_other_preds_dom(in_m.get(b), p, b, idom, nb) if al_truthy(b1) else None)

# True when every incoming edge `(q . _)` with `q != p` is dominated by `b`.
# local
def xa_air_r2u64_other_preds_dom(es, p: int, b: int, idom, nb: int):
    if (es is None):
        return True
    elif al_num_eq(head(head(es)), p):
        return xa_air_r2u64_other_preds_dom(tail(es), p, b, idom, nb)
    elif al_truthy(xa_air_r1_dom_p(b, head(head(es)), idom, nb)):
        return xa_air_r2u64_other_preds_dom(tail(es), p, b, idom, nb)
    else:
        return None

# True when `op` is one of the six signed/equality AIR-L integer comparisons.
# local
def xa_air_r2u64_scmp_p(op):
    return (
        al_equal(op, "l.lt") or
        (
            al_equal(op, "l.le") or
            (
                al_equal(op, "l.gt") or
                (al_equal(op, "l.ge") or (al_equal(op, "l.eq") or al_equal(op, "l.ne")))
            )
        )
    )

# Resolves an operand `opnd` to its proven `fit61` raw `i64` form via `raw-m` or multiple-of-8 `imm-i`.
# local
def xa_air_r2u64_res_raw(opnd, raw_m):
    tg = xa_air_v_op_tag(opnd)
    if al_eq(tg, sym("var")):
        return raw_m.get(xa_air_v_op_arg1(opnd))
    elif al_eq(tg, sym("imm-i")):
        c = xa_air_v_op_arg1(opnd)
        if (numberp(c) and
            (not f64p(c)) and
            al_num_eq((c % 8), 0) and
            al_truthy(xa_air_l_fixnum_fits(al_div(c, 8)))):
            return [sym("imm-i"), al_div(c, 8)]
        else:
            return None
    else:
        return None

# Builds a canonical key for `(l.select c ra rb)` GVN in `sel-m`.
# local
def xa_air_r2u64_sel_key(co, ra, rb):
    k0 = xa_air_r2ss_op_key(co)
    k1 = xa_air_r2ss_op_key(ra)
    k2 = xa_air_r2ss_op_key(rb)
    if ((k0 is None) or (k1 is None) or (k2 is None)):
        return None
    else:
        return (k0 + ("|" + (k1 + ("|" + k2))))

# Prescans one block's instructions for `fit61-m`, `has-cand`, `vb-u`, `def-m`, and hot non-eliminable uses `kt-m`.
# local
def xa_air_r2u64_f61_pre_is(iv: list[Any], i: int, n: int, valtbl, hot_p, fit61_m, vb_m, s3_m, vb_u, def_m, kt_m, cand):
    if (i >= n):
        return [fit61_m, vb_m, s3_m, vb_u, def_m, kt_m, cand]
    else:
        ins = al_vec_ref(iv, i)
        op = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
        ds = xa_air_inst_dsts(ins)
        as_ = xa_air_inst_args(ins)
        na = xa_list_len(as_)
        one = (pairp(ds) and al_bool((tail(ds) is None)))
        d0 = (xa_air_v_dst_name(head(ds)) if al_truthy(one) else None)
        dm1 = (map_put(def_m, d0, ins) if al_truthy(one) else def_m)
        kt1 = (
            kt_m
            if ((not al_truthy(hot_p)) or
                al_equal(op, "l.fix.word") or
                al_equal(op, "l.select") or
                al_truthy(xa_air_r2u64_scmp_p(op)) or
                (al_equal(op, "l.sar") and al_num_eq(na, 2) and al_equal(nth(1, as_), [sym("imm-i"), 3])) or
                (al_equal(op, "l.and") and
                    al_num_eq(na, 2) and
                    (al_equal(nth(0, as_), [sym("imm-i"), 7]) or al_equal(nth(1, as_), [sym("imm-i"), 7]))))
            else xa_air_r2u64_mark_ops(as_, kt_m)
        )
        vm1 = (
            map_put(vb_m, d0, xa_air_v_op_arg1(head(as_)))
            if (al_truthy(one) and
                al_equal(op, "l.val.bits") and
                pairp(as_) and
                al_eq(xa_air_v_op_tag(head(as_)), sym("var")))
            else vb_m
        )
        s31 = (
            map_put(s3_m, d0, vm1.get(xa_air_v_op_arg1(nth(0, as_))))
            if (al_truthy(one) and
                al_equal(op, "l.sar") and
                al_num_eq(na, 2) and
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
                al_equal(nth(1, as_), [sym("imm-i"), 3]) and
                (xa_air_v_op_arg1(nth(0, as_)) in vm1))
            else s3_m
        )
        vu1 = (
            map_put(vb_u, s31.get(xa_air_v_op_arg1(nth(al_wrap((na - 1)), as_))), True)
            if (((al_equal(op, "l.storex") and (na >= 5)) or (al_equal(op, "l.store") and al_num_eq(na, 4))) and
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
                al_equal(str(xa_air_v_op_arg1(nth(0, as_))), "i64") and
                al_truthy((
                    lambda vo:
                        (al_eq(xa_air_v_op_tag(vo), sym("var")) and al_bool((xa_air_v_op_arg1(vo) in s31)))
                )(nth(al_wrap((na - 1)), as_))))
            else vb_u
        )
        is_ext = (
            (
                (
                    (
                        (
                            lambda w:
                                (al_bool((w >= 8)) and al_bool((w <= 32)))
                        )(xa_air_opt_kb_width(xa_air_v_op_type(nth(1, as_), valtbl)))
                        if al_num_eq(na, 2)
                        else None
                    )
                    if (al_equal(op, "l.sext") or al_equal(op, "l.zext"))
                    else None
                )
                if al_equal(str(xa_air_v_dst_type(head(ds))), "i64")
                else None
            )
            if al_truthy(one)
            else None
        )
        is_f61 = (
            is_ext
            if al_truthy(is_ext)
            else (
                (
                    ((
                        lambda k:
                            (numberp(k) and (al_bool((not f64p(k))) and (al_bool((k >= 3)) and al_bool((k <= 63)))))
                    )(xa_air_v_op_arg1(nth(1, as_))) if (al_equal(op, "l.sar") and
                        al_num_eq(na, 2) and
                        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i"))) else ((
                        lambda k:
                            (numberp(k) and (al_bool((not f64p(k))) and (al_bool((k >= 4)) and al_bool((k <= 63)))))
                    )(xa_air_v_op_arg1(nth(1, as_))) if (al_equal(op, "l.shr") and
                        al_num_eq(na, 2) and
                        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i"))) else ((
                        lambda k:
                            (
                                numberp(k) and
                                (al_bool((not f64p(k))) and (al_bool((k >= 0)) and al_bool((k <= 1152921504606846975))))
                            )
                    )((xa_air_v_op_arg1(nth(1, as_)) if al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) else (xa_air_v_op_arg1(nth(0, as_)) if al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-i")) else None))) if (al_equal(op, "l.and") and al_num_eq(na, 2)) else None)))
                    if al_equal(str(xa_air_v_dst_type(head(ds))), "i64")
                    else None
                )
                if al_truthy(one)
                else None
            )
        )
        f1 = (
            map_put(fit61_m, d0, (sym("ext") if al_truthy(is_ext) else True))
            if al_truthy(is_f61)
            else fit61_m
        )
        c1 = (
            cand
            if al_truthy(cand)
            else (
                True
                if (not (xa_air_r2u64_match_mul8(ins) is None))
                else (
                    (
                        al_equal(op, "l.shl") and
                        (
                            al_bool(al_num_eq(na, 2)) and
                            (
                                al_equal(nth(1, as_), [sym("imm-i"), 3]) and
                                (
                                    al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
                                    al_eq(f1.get(xa_air_v_op_arg1(nth(0, as_))), sym("ext"))
                                )
                            )
                        )
                    )
                    if al_truthy(one)
                    else None
                )
            )
        )
        return xa_air_r2u64_f61_pre_is(iv, al_wrap((i + 1)), n, valtbl, hot_p, f1, vm1, s31, vu1, dm1, kt1, c1)

# Prescans all blocks for Sub-Pass 3 (`fit61-m`, `vb-u`, `def-m`, `mul8-e`, `fix-e`, `cand`, `has-lh`, `kt-m`).
# local
def xa_air_r2u64_f61_prescan(blocks: list[Any], b: int, nb: int, blkidx, valtbl, fit61_m, vb_m, s3_m, vb_u, def_m, kt_m, m8_e, fx_e, cand, has_lh):
    if (b >= nb):
        return [fit61_m, vb_u, def_m, m8_e, fx_e, cand, has_lh, kt_m]
    else:
        blk = al_vec_ref(blocks, b)
        iv = xa_air_blk_insts(blk)
        ni = al_len(iv)
        bat = xa_air_blk_attrs(blk)
        hot_p = al_bool((not (al_truthy(xa_air_v_has_attr_p(bat, "cold")) or al_truthy(xa_air_v_has_attr_p(bat, "pwf-cold")))))
        r = xa_air_r2u64_f61_pre_is(iv, 0, ni, valtbl, hot_p, fit61_m, vb_m, s3_m, vb_u, def_m, kt_m, cand)
        tm = xa_air_blk_term(blk)
        tas = (None if (tm is None) else xa_air_term_args(tm))
        br_ok = (
            al_bool((not (tm is None))) and
            (
                al_equal(str(xa_air_term_op(tm)), "br") and
                (
                    al_bool(al_num_eq(xa_list_len(tas), 3)) and
                    (
                        al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")) and
                        (
                            al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) and
                            al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref"))
                        )
                    )
                )
            )
        )
        cv = (xa_air_v_op_arg1(nth(0, tas)) if al_truthy(br_ok) else None)
        tb = (blkidx.get(str(xa_air_v_op_arg1(nth(1, tas)))) if al_truthy(br_ok) else None)
        fb = (blkidx.get(str(xa_air_v_op_arg1(nth(2, tas)))) if al_truthy(br_ok) else None)
        m8 = (
            xa_air_r2u64_find_mul8(iv, 0, ni, cv)
            if (al_truthy(br_ok) and (not (fb is None)) and (xa_air_v_op_arg2(nth(2, tas)) is None))
            else None
        )
        m8e1 = (map_put(m8_e, b, [nth(0, m8), nth(2, m8), fb]) if (not (m8 is None)) else m8_e)
        fxe1 = (
            (
                lambda vs:
                    (fx_e if (vs is None) else map_put(fx_e, b, cons(tb, vs)))
            )(xa_air_r2u64_match_fixchk(cv, nth(4, r)))
            if (al_truthy(br_ok) and (not (tb is None)))
            else fx_e
        )
        hl1 = (has_lh if al_truthy(has_lh) else xa_air_v_has_attr_p(bat, "loop-header"))
        return xa_air_r2u64_f61_prescan(blocks, al_wrap((b + 1)), nb, blkidx, valtbl, nth(0, r), nth(1, r), nth(2, r), nth(3, r), nth(4, r), nth(5, r), m8e1, fxe1, nth(6, r), hl1)

# Matches `cv = (l.eq (l.and x 7) 0)` where `x` is `(l.val.bits v)` or `(l.or (l.val.bits v0) (l.val.bits v1))`.
# Returns list of `(v . bits-var)` pairs proven fixnum when `cv` is true, else nil.
# local
def xa_air_r2u64_match_fixchk(cv, def_m):
    di = def_m.get(cv)
    andv = (None if (di is None) else xa_air_r2u64_ins_bin(di, "l.eq", [sym("imm-i"), 0]))
    ai = (None if (andv is None) else def_m.get(andv))
    src = (None if (ai is None) else xa_air_r2u64_ins_bin(ai, "l.and", [sym("imm-i"), 7]))
    si = (None if (src is None) else def_m.get(src))
    if (si is None):
        return None
    else:
        op = xa_air_opt_licm_opstr(xa_air_inst_op(si))
        as_ = xa_air_inst_args(si)
        if (al_equal(op, "l.val.bits") and pairp(as_) and al_eq(xa_air_v_op_tag(head(as_)), sym("var"))):
            return [cons(xa_air_v_op_arg1(head(as_)), src)]
        elif (al_equal(op, "l.or") and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))):
            b0 = xa_air_v_op_arg1(nth(0, as_))
            b1 = xa_air_v_op_arg1(nth(1, as_))
            i0 = def_m.get(b0)
            i1 = def_m.get(b1)
            v0 = (
                xa_air_v_op_arg1(head(xa_air_inst_args(i0)))
                if (al_truthy(i0) and
                    al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(i0)), "l.val.bits") and
                    pairp(xa_air_inst_args(i0)) and
                    al_eq(xa_air_v_op_tag(head(xa_air_inst_args(i0))), sym("var")))
                else None
            )
            v1 = (
                xa_air_v_op_arg1(head(xa_air_inst_args(i1)))
                if (al_truthy(i1) and
                    al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(i1)), "l.val.bits") and
                    pairp(xa_air_inst_args(i1)) and
                    al_eq(xa_air_v_op_tag(head(xa_air_inst_args(i1))), sym("var")))
                else None
            )
            if (al_truthy(v0) and al_truthy(v1)):
                return [cons(v0, b0), cons(v1, b1)]
            else:
                return None
        else:
            return None

# Seeds entry `fix-m`, entry `kv_raw` pre-untagging (prepended at blk 0 start), and entry `fix-edge` `kv_raw` (appended at blk 0 end).
# local
def xa_air_r2u64_f61_entry_seeds(ps, vb_u, fx0, blocks: list[Any], blkidx, in_m, idom, nb: int, valtbl, tid: int, raw0, fix0, kve, head0):
    if pairp(ps):
        p = head(ps)
        pn = xa_air_v_param_name(p)
        pty = str(xa_air_v_param_type(p))
        isfix = (xa_air_v_has_fact_p(xa_air_v_param_facts(p), "fix") if al_equal(pty, "val") else None)
        if (al_truthy(isfix) and (pn in vb_u)):
            f1 = xa_air_opt_fresh_var("_f61b_", tid, valtbl)
            f2 = xa_air_opt_fresh_var("_f61r_", tail(f1), valtbl)
            i1 = xa_air_mk_inst([[head(f1), "i64"]], "l.val.bits", [[sym("var"), pn]], None, None, None)
            i2 = xa_air_mk_inst(
                [[head(f2), "i64"]],
                "l.sar",
                [[sym("var"), head(f1)], [sym("imm-i"), 3]],
                None,
                None,
                None
            )
            return xa_air_r2u64_f61_entry_seeds(tail(ps), vb_u, fx0, blocks, blkidx, in_m, idom, nb, valtbl, tail(f2), map_put(map_put(raw0, pn, [sym("var"), head(f2)]), head(f1), [sym("var"), head(f2)]), map_put(fix0, pn, True), kve, cons(i2, cons(i1, head0)))
        else:
            return xa_air_r2u64_f61_entry_seeds(tail(ps), vb_u, fx0, blocks, blkidx, in_m, idom, nb, valtbl, tid, raw0, (map_put(fix0, pn, True) if al_truthy(isfix) else fix0), kve, head0)
    elif ((not (fx0 is None)) and
        al_truthy(xa_air_r2u64_edge_dom_p(0, head(fx0), blocks, blkidx, in_m, idom, nb))):
        return xa_air_r2u64_f61_entry_fxe(tail(fx0), head(fx0), vb_u, valtbl, tid, raw0, fix0, kve, head0, None)
    else:
        return [raw0, fix0, kve, head0, None, tid]

# Emits `l.sar b 3` at end of entry block for each `(v . b)` checked fixnum on dominating edge `0 -> ok-b` with a `sar 3` use.
# local
def xa_air_r2u64_f61_entry_fxe(vps, ok_b: int, vb_u, valtbl, tid: int, raw0, fix0, kve, head0, tail0):
    if (vps is None):
        return [raw0, fix0, kve, head0, tail0, tid]
    else:
        vp = head(vps)
        v = head(vp)
        b = tail(vp)
        if ((v in raw0) or (not (v in vb_u))):
            return xa_air_r2u64_f61_entry_fxe(tail(vps), ok_b, vb_u, valtbl, tid, raw0, fix0, kve, head0, tail0)
        else:
            fr = xa_air_opt_fresh_var("_f61k_", tid, valtbl)
            ins = xa_air_mk_inst([[head(fr), "i64"]], "l.sar", [[sym("var"), b], [sym("imm-i"), 3]], None, None, None)
            return xa_air_r2u64_f61_entry_fxe(tail(vps), ok_b, vb_u, valtbl, tail(fr), raw0, fix0, map_put(kve, ok_b, cons([v, b, head(fr)], kve.get(ok_b))), head0, cons(ins, tail0))

# Applies `kv-edge` seeds for block `b` into `(raw0 . fix0)`.
# local
def xa_air_r2u64_f61_apply_kve(ks, raw0, fix0):
    if (ks is None):
        return cons(raw0, fix0)
    else:
        it = head(ks)
        return xa_air_r2u64_f61_apply_kve(tail(ks), map_put(map_put(raw0, nth(0, it), [sym("var"), nth(2, it)]), nth(1, it), [sym("var"), nth(2, it)]), map_put(fix0, nth(0, it), True))

# Adds `(v . b)` fix-edge pairs into `fix0`.
# local
def xa_air_r2u64_f61_add_fix(vps, fix0):
    if (vps is None):
        return fix0
    else:
        return xa_air_r2u64_f61_add_fix(tail(vps), map_put(fix0, head(head(vps)), True))

# True when every syntactic predecessor in `es` is already in `ex-fix` (all preds visited before join `b`).
# local
def xa_air_r2u64_all_preds_vis(es, ex_fix):
    if (es is None):
        return True
    elif (not (head(head(es)) in ex_fix)):
        return None
    else:
        return xa_air_r2u64_all_preds_vis(tail(es), ex_fix)

# Checks whether join-block param `p` at `slot` can be unboxed across all incoming edges `es`.
# Returns `(list edge-plan any-hot-raw)` where `edge-plan` is list of `(pred-bid . ('raw op) | ('cold-unbox val-op))`, or nil.
# local
def xa_air_r2u64_f61_join_plan(es, slot: int, pty, blocks: list[Any], ex_raw, ex_fix, plan, hot_raw):
    if (es is None):
        if al_truthy(hot_raw):
            return reverse(plan)
        else:
            return None
    else:
        e = head(es)
        pb = head(e)
        a = nth(slot, tail(e))
        cold_p = al_or(
            xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, pb)), "cold"),
            lambda: xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, pb)), "pwf-cold")
        )
        ra = xa_air_r2u64_res_raw(a, ex_raw.get(pb))
        if (not (ra is None)):
            return xa_air_r2u64_f61_join_plan(tail(es), slot, pty, blocks, ex_raw, ex_fix, cons(cons(pb, cons(sym("raw"), ra)), plan), (hot_raw if al_truthy(hot_raw) else al_bool((not al_truthy(cold_p)))))
        elif (al_truthy(cold_p) and
            al_equal(pty, "val") and
            al_eq(xa_air_v_op_tag(a), sym("var")) and
            (xa_air_v_op_arg1(a) in ex_fix.get(pb))):
            return xa_air_r2u64_f61_join_plan(tail(es), slot, pty, blocks, ex_raw, ex_fix, cons(cons(pb, cons(sym("unbox"), a)), plan), hot_raw)
        else:
            return None

# Commits a join-block unbox plan: appends `p_raw` to `add-ps`, edge args to `edge-app`, and cold unbox ops to `prep-m`.
# local
def xa_air_r2u64_f61_commit_plan(plan, b: int, valtbl, tid: int, eapp, prep_m):
    if (plan is None):
        return [eapp, prep_m, tid]
    else:
        it = head(plan)
        pb = head(it)
        ek = (number_to_string(pb) + (">" + number_to_string(b)))
        spec = tail(it)
        if al_eq(head(spec), sym("raw")):
            return xa_air_r2u64_f61_commit_plan(tail(plan), b, valtbl, tid, map_put(eapp, ek, cons(tail(spec), eapp.get(ek))), prep_m)
        else:
            f1 = xa_air_opt_fresh_var("_f61cb_", tid, valtbl)
            f2 = xa_air_opt_fresh_var("_f61cr_", tail(f1), valtbl)
            i1 = xa_air_mk_inst([[head(f1), "i64"]], "l.val.bits", [tail(spec)], None, None, None)
            i2 = xa_air_mk_inst(
                [[head(f2), "i64"]],
                "l.sar",
                [[sym("var"), head(f1)], [sym("imm-i"), 3]],
                None,
                None,
                None
            )
            return xa_air_r2u64_f61_commit_plan(tail(plan), b, valtbl, tail(f2), map_put(eapp, ek, cons([sym("var"), head(f2)], eapp.get(ek))), map_put(prep_m, pb, cons(i2, cons(i1, prep_m.get(pb)))))

# Unboxes eligible join-block params of block `b`, updating `raw0`, `fix0`, `add-ps`, `eapp`, `prep-m`, `tid`.
# local
def xa_air_r2u64_f61_join_ps(ps, slot: int, b: int, es, blocks: list[Any], fact_m, ex_raw, ex_fix, valtbl, raw0, fix0, aps, eapp, prep_m, tid: int, chg):
    if (ps is None):
        return [raw0, fix0, aps, eapp, prep_m, tid, chg]
    else:
        p = head(ps)
        pn = xa_air_v_param_name(p)
        pty = str(xa_air_v_param_type(p))
        ok0 = (
            (al_equal(pty, "val") or al_equal(pty, "i64")) and
            (al_bool((not (pn in fact_m))) and al_bool((not (pn in raw0))))
        )
        plan = (
            xa_air_r2u64_f61_join_plan(es, slot, pty, blocks, ex_raw, ex_fix, None, None)
            if al_truthy(ok0)
            else None
        )
        if (plan is None):
            return xa_air_r2u64_f61_join_ps(tail(ps), al_wrap((slot + 1)), b, es, blocks, fact_m, ex_raw, ex_fix, valtbl, raw0, fix0, aps, eapp, prep_m, tid, chg)
        else:
            fr = xa_air_opt_fresh_var("_f61p_", tid, valtbl)
            pr = head(fr)
            cr = xa_air_r2u64_f61_commit_plan(plan, b, valtbl, tail(fr), eapp, prep_m)
            return xa_air_r2u64_f61_join_ps(tail(ps), al_wrap((slot + 1)), b, es, blocks, fact_m, ex_raw, ex_fix, valtbl, map_put(raw0, pn, [sym("var"), pr]), (map_put(fix0, pn, True) if al_equal(pty, "val") else fix0), map_put(aps, b, cons([pr, "i64", None], aps.get(b))), nth(0, cr), nth(1, cr), nth(2, cr), True)

# Checks whether join param `psel` equals `(l.select pc pa pb)` on every incoming edge `es` (seeds `sel0` for `lb_21`).
# local
def xa_air_r2u64_f61_edge_sel_eq(es, ssel: int, sc: int, sa: int, sb: int, def_m):
    if (es is None):
        return True
    else:
        ea = tail(head(es))
        os = nth(ssel, ea)
        oc = nth(sc, ea)
        oa = nth(sa, ea)
        ob = nth(sb, ea)
        di = (def_m.get(xa_air_v_op_arg1(os)) if al_eq(xa_air_v_op_tag(os), sym("var")) else None)
        if ((not (di is None)) and
            al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(di)), "l.select") and
            al_num_eq(xa_list_len(xa_air_inst_args(di)), 3) and
            al_equal(nth(0, xa_air_inst_args(di)), oc) and
            al_equal(nth(1, xa_air_inst_args(di)), oa) and
            al_equal(nth(2, xa_air_inst_args(di)), ob)):
            return xa_air_r2u64_f61_edge_sel_eq(tail(es), ssel, sc, sa, sb, def_m)
        else:
            return None

# Seeds `sel0` at join block `b` when a param `p_sel` is `(l.select p_c p_a p_b)` across every incoming edge.
# local
def xa_air_r2u64_f61_seed_jsel(ps, i: int, all_ps, es, def_m, raw0, sel0):
    if (ps is None):
        return sel0
    else:
        p = head(ps)
        pn = xa_air_v_param_name(p)
        rs = raw0.get(pn)
        if (pairp(rs) and al_eq(xa_air_v_op_tag(rs), sym("var"))):
            ea0 = tail(head(es))
            os = nth(i, ea0)
            di = (def_m.get(xa_air_v_op_arg1(os)) if al_eq(xa_air_v_op_tag(os), sym("var")) else None)
            if ((not (di is None)) and
                al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(di)), "l.select") and
                al_num_eq(xa_list_len(xa_air_inst_args(di)), 3) and
                al_eq(xa_air_v_op_tag(nth(0, xa_air_inst_args(di))), sym("var")) and
                al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(di))), sym("var")) and
                al_eq(xa_air_v_op_tag(nth(2, xa_air_inst_args(di))), sym("var"))):
                as_ = xa_air_inst_args(di)
                sc = xa_air_r2u64_find_slot(ea0, xa_air_v_op_arg1(nth(0, as_)), 0)
                sa = xa_air_r2u64_find_slot(ea0, xa_air_v_op_arg1(nth(1, as_)), 0)
                sb = xa_air_r2u64_find_slot(ea0, xa_air_v_op_arg1(nth(2, as_)), 0)
                if ((sc >= 0) and
                    (sa >= 0) and
                    (sb >= 0) and
                    al_truthy(xa_air_r2u64_f61_edge_sel_eq(tail(es), i, sc, sa, sb, def_m))):
                    pc = xa_air_v_param_name(nth(sc, all_ps))
                    ra = raw0.get(xa_air_v_param_name(nth(sa, all_ps)))
                    rb = raw0.get(xa_air_v_param_name(nth(sb, all_ps)))
                    sk = (xa_air_r2u64_sel_key([sym("var"), pc], ra, rb) if (al_truthy(ra) and al_truthy(rb)) else None)
                    return xa_air_r2u64_f61_seed_jsel(tail(ps), al_wrap((i + 1)), all_ps, es, def_m, raw0, (sel0 if (sk is None) else map_put(sel0, sk, xa_air_v_op_arg1(rs))))
                else:
                    return xa_air_r2u64_f61_seed_jsel(tail(ps), al_wrap((i + 1)), all_ps, es, def_m, raw0, sel0)
            else:
                return xa_air_r2u64_f61_seed_jsel(tail(ps), al_wrap((i + 1)), all_ps, es, def_m, raw0, sel0)
        else:
            return xa_air_r2u64_f61_seed_jsel(tail(ps), al_wrap((i + 1)), all_ps, es, def_m, raw0, sel0)

# Rematerializes `val` operands in cold block `b` from their dominating `fit61` `raw-m` twins.
# local
def xa_air_r2u64_f61_cold_ops(ops, raw_m, loc_def, fact_m, valtbl, remat, tid: int, prep, acc, chg):
    if (ops is None):
        return [reverse(acc), remat, tid, prep, chg]
    else:
        op = head(ops)
        tg = xa_air_v_op_tag(op)
        if (al_eq(tg, sym("var")) and
            al_truthy((
                lambda vn:
                    (
                        al_bool((vn in raw_m)) and
                        (
                            al_bool((not (vn in loc_def))) and
                            (al_bool((not (vn in fact_m))) and al_equal(str(xa_air_v_op_type(op, valtbl)), "val"))
                        )
                    )
            )(xa_air_v_op_arg1(op)))):
            vn = xa_air_v_op_arg1(op)
            hit = remat.get(vn)
            if (not (hit is None)):
                return xa_air_r2u64_f61_cold_ops(tail(ops), raw_m, loc_def, fact_m, valtbl, remat, tid, prep, cons([sym("var"), hit], acc), True)
            else:
                r = raw_m.get(vn)
                if al_eq(xa_air_v_op_tag(r), sym("imm-i")):
                    f1 = xa_air_opt_fresh_var("_f61c_", tid, valtbl)
                    i1 = xa_air_mk_inst([[head(f1), "val"]], "h.const", [r], ["fix"], None, None)
                    return xa_air_r2u64_f61_cold_ops(tail(ops), raw_m, loc_def, fact_m, valtbl, map_put(remat, vn, head(f1)), tail(f1), cons(i1, prep), cons([sym("var"), head(f1)], acc), True)
                else:
                    f1 = xa_air_opt_fresh_var("_f61s_", tid, valtbl)
                    f2 = xa_air_opt_fresh_var("_f61v_", tail(f1), valtbl)
                    i1 = xa_air_mk_inst([[head(f1), "i64"]], "l.shl", [r, [sym("imm-i"), 3]], None, None, None)
                    i2 = xa_air_mk_inst(
                        [[head(f2), "val"]],
                        "l.fix.word",
                        [[sym("var"), head(f1)]],
                        None,
                        None,
                        [["tag0", True]]
                    )
                    return xa_air_r2u64_f61_cold_ops(tail(ops), raw_m, loc_def, fact_m, valtbl, map_put(remat, vn, head(f2)), tail(f2), cons(i2, cons(i1, prep)), cons([sym("var"), head(f2)], acc), True)
        else:
            return xa_air_r2u64_f61_cold_ops(tail(ops), raw_m, loc_def, fact_m, valtbl, remat, tid, prep, cons(op, acc), chg)

# Scans a cold block: updates `fix-m`/`raw-m` for downstream joins and rematerializes `val` call args from `raw-m`.
# local
def xa_air_r2u64_f61_cold_is(iv: list[Any], i: int, n: int, raw_m, fix_m, fit61_m, loc_def, fact_m, valtbl, remat, tid: int, acc, chg):
    if (i >= n):
        return [(xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else iv), raw_m, fix_m, remat, tid, chg]
    else:
        ins = al_vec_ref(iv, i)
        op = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
        ds = xa_air_inst_dsts(ins)
        as_ = xa_air_inst_args(ins)
        one = (pairp(ds) and al_bool((tail(ds) is None)))
        d0 = (xa_air_v_dst_name(head(ds)) if al_truthy(one) else None)
        ld1 = (map_put(loc_def, d0, True) if al_truthy(one) else loc_def)
        is_fix = (
            (
                True
                if al_equal(op, "l.fix.word")
                else al_or(
                    (
                        (
                            (
                                xa_air_l_fixnum_fits(xa_air_v_op_arg1(head(as_)))
                                if al_eq(xa_air_v_op_tag(head(as_)), sym("imm-i"))
                                else None
                            )
                            if pairp(as_)
                            else None
                        )
                        if al_equal(op, "h.const")
                        else None
                    ),
                    lambda: (
                        al_equal(op, "l.select") and
                        (
                            al_bool(al_num_eq(xa_list_len(as_), 3)) and
                            (
                                al_equal(str(xa_air_v_dst_type(head(ds))), "val") and
                                (
                                    al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
                                    (
                                        al_bool((xa_air_v_op_arg1(nth(1, as_)) in fix_m)) and
                                        (
                                            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("var")) and
                                            al_bool((xa_air_v_op_arg1(nth(2, as_)) in fix_m))
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
            if al_truthy(one)
            else None
        )
        fx1 = (map_put(fix_m, d0, True) if al_truthy(is_fix) else fix_m)
        rm1 = (map_put(raw_m, d0, raw_m.get(xa_air_v_op_arg1(head(as_)))) if (al_truthy(one) and
            al_equal(op, "l.fix.word") and
            pairp(as_) and
            al_eq(xa_air_v_op_tag(head(as_)), sym("var")) and
            (xa_air_v_op_arg1(head(as_)) in raw_m)) else (map_put(raw_m, d0, nth(0, as_)) if (al_truthy(one) and
            al_equal(op, "l.shl") and
            al_num_eq(xa_list_len(as_), 2) and
            al_equal(nth(1, as_), [sym("imm-i"), 3]) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            (xa_air_v_op_arg1(nth(0, as_)) in fit61_m)) else raw_m))
        do_remat = (al_equal(op, "call.rt") or (al_equal(op, "call") or al_equal(op, "call.u")))
        if (not al_truthy(do_remat)):
            return xa_air_r2u64_f61_cold_is(iv, al_wrap((i + 1)), n, rm1, fx1, fit61_m, ld1, fact_m, valtbl, remat, tid, (cons(ins, acc) if al_truthy(chg) else acc), chg)
        else:
            cr = xa_air_r2u64_f61_cold_ops(as_, raw_m, ld1, fact_m, valtbl, remat, tid, None, None, None)
            if (not al_truthy(nth(4, cr))):
                return xa_air_r2u64_f61_cold_is(iv, al_wrap((i + 1)), n, rm1, fx1, fit61_m, ld1, fact_m, valtbl, remat, tid, (cons(ins, acc) if al_truthy(chg) else acc), chg)
            else:
                pfx = (acc if al_truthy(chg) else xa_air_opt_gvn_prefix(iv, 0, i, None))
                ni = xa_air_mk_inst(
                    ds,
                    xa_air_inst_op(ins),
                    nth(0, cr),
                    xa_air_inst_facts(ins),
                    xa_air_inst_src(ins),
                    xa_air_inst_attrs(ins)
                )
                return xa_air_r2u64_f61_cold_is(iv, al_wrap((i + 1)), n, rm1, fx1, fit61_m, ld1, fact_m, valtbl, nth(1, cr), nth(2, cr), cons(ni, xa_append_fast(nth(3, cr), pfx)), True)

# Rewrites one non-cold block's instructions for Sub-Pass 3 (`raw-m`, `fix-m`, `sel-m`, `subst`, `tid`).
# local
def xa_air_r2u64_f61_hot_is(iv: list[Any], i: int, n: int, raw_m, fix_m, fit61_m, sel_m, subst, fact_m, valtbl, tid: int, acc, chg):
    if (i >= n):
        return [(xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else iv), raw_m, fix_m, sel_m, subst, tid, chg]
    else:
        ins0 = al_vec_ref(iv, i)
        ins = (ins0 if al_num_eq(al_len(subst), 0) else xa_air_opt_subst_inst(ins0, subst))
        schg = al_bool((not al_eq(ins, ins0)))
        op = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
        ds = xa_air_inst_dsts(ins)
        as_ = xa_air_inst_args(ins)
        at = xa_air_inst_attrs(ins)
        fs = xa_air_inst_facts(ins)
        one = (pairp(ds) and al_bool((tail(ds) is None)))
        d0 = (xa_air_v_dst_name(head(ds)) if al_truthy(one) else None)
        dty = (str(xa_air_v_dst_type(head(ds))) if al_truthy(one) else "")
        sm0 = sel_m
        fx1 = (
            map_put(fix_m, d0, True)
            if (al_truthy(one) and
                (al_equal(op, "l.fix.word") or
                    (al_equal(op, "h.const") and
                        pairp(as_) and
                        al_eq(xa_air_v_op_tag(head(as_)), sym("imm-i")) and
                        al_truthy(xa_air_l_fixnum_fits(xa_air_v_op_arg1(head(as_))))) or
                    (al_equal(op, "l.select") and
                        al_equal(dty, "val") and
                        al_num_eq(xa_list_len(as_), 3) and
                        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
                        (xa_air_v_op_arg1(nth(1, as_)) in fix_m) and
                        al_eq(xa_air_v_op_tag(nth(2, as_)), sym("var")) and
                        (xa_air_v_op_arg1(nth(2, as_)) in fix_m))))
            else fix_m
        )
        pfx = (acc if al_truthy(chg) else xa_air_opt_gvn_prefix(iv, 0, i, None))
        keep = (cons(ins, acc) if al_truthy(chg) else (cons(ins, pfx) if al_truthy(schg) else None))
        if (al_truthy(one) and
            al_equal(op, "h.const") and
            pairp(as_) and
            al_eq(xa_air_v_op_tag(head(as_)), sym("imm-i")) and
            al_truthy(xa_air_l_fixnum_fits(xa_air_v_op_arg1(head(as_))))):
            return xa_air_r2u64_f61_hot_is(iv, al_wrap((i + 1)), n, map_put(raw_m, d0, head(as_)), fx1, fit61_m, sm0, subst, fact_m, valtbl, tid, keep, (chg if al_truthy(chg) else schg))
        elif (al_truthy(one) and
            al_equal(op, "l.shl") and
            al_num_eq(xa_list_len(as_), 2) and
            al_equal(nth(1, as_), [sym("imm-i"), 3]) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            (xa_air_v_op_arg1(nth(0, as_)) in fit61_m)):
            return xa_air_r2u64_f61_hot_is(iv, al_wrap((i + 1)), n, map_put(raw_m, d0, nth(0, as_)), fx1, fit61_m, sm0, subst, fact_m, valtbl, tid, keep, (chg if al_truthy(chg) else schg))
        elif (al_truthy(one) and
            (al_equal(op, "l.fix.word") or al_equal(op, "l.val.bits") or al_equal(op, "l.copy")) and
            pairp(as_) and
            al_eq(xa_air_v_op_tag(head(as_)), sym("var"))):
            sn = xa_air_v_op_arg1(head(as_))
            sr = raw_m.get(sn)
            rm1 = (raw_m if (sr is None) else map_put(raw_m, d0, sr))
            fx2 = (map_put(fx1, d0, True) if (al_equal(op, "l.val.bits") and (sn in fx1)) else fx1)
            return xa_air_r2u64_f61_hot_is(iv, al_wrap((i + 1)), n, rm1, fx2, fit61_m, sm0, subst, fact_m, valtbl, tid, keep, (chg if al_truthy(chg) else schg))
        elif (al_truthy(one) and
            al_equal(op, "l.sar") and
            al_equal(dty, "i64") and
            (fs is None) and
            (at is None) and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
            (not (d0 in fact_m)) and
            (xa_air_v_op_arg1(nth(0, as_)) in raw_m)):
            r = raw_m.get(xa_air_v_op_arg1(nth(0, as_)))
            k = xa_air_v_op_arg1(nth(1, as_))
            if (numberp(k) and (not f64p(k)) and al_num_eq(k, 3)):
                return xa_air_r2u64_f61_hot_is(iv, al_wrap((i + 1)), n, raw_m, fx1, fit61_m, sm0, map_put(subst, d0, r), fact_m, valtbl, tid, pfx, True)
            elif (numberp(k) and
                (not f64p(k)) and
                (k > 3) and
                (k <= 63) and
                al_eq(xa_air_v_op_tag(r), sym("var"))):
                ni = xa_air_mk_inst(ds, "l.sar", [r, [sym("imm-i"), al_wrap((k - 3))]], None, xa_air_inst_src(ins), None)
                return xa_air_r2u64_f61_hot_is(iv, al_wrap((i + 1)), n, raw_m, fx1, fit61_m, sm0, subst, fact_m, valtbl, tid, cons(ni, pfx), True)
            else:
                return xa_air_r2u64_f61_hot_is(iv, al_wrap((i + 1)), n, raw_m, fx1, fit61_m, sm0, subst, fact_m, valtbl, tid, keep, (chg if al_truthy(chg) else schg))
        elif (al_truthy(one) and
            al_equal(op, "l.and") and
            al_equal(dty, "i64") and
            (fs is None) and
            (at is None) and
            al_num_eq(xa_list_len(as_), 2) and
            (not (d0 in fact_m)) and
            ((al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
                    al_equal(nth(1, as_), [sym("imm-i"), 7]) and
                    ((xa_air_v_op_arg1(nth(0, as_)) in raw_m) or (xa_air_v_op_arg1(nth(0, as_)) in fx1))) or
                (al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
                    al_equal(nth(0, as_), [sym("imm-i"), 7]) and
                    ((xa_air_v_op_arg1(nth(1, as_)) in raw_m) or (xa_air_v_op_arg1(nth(1, as_)) in fx1))))):
            return xa_air_r2u64_f61_hot_is(iv, al_wrap((i + 1)), n, raw_m, fx1, fit61_m, sm0, map_put(subst, d0, [sym("imm-i"), 0]), fact_m, valtbl, tid, pfx, True)
        elif (al_truthy(one) and
            al_equal(dty, "b1") and
            (fs is None) and
            al_truthy(xa_air_r2u64_scmp_p(op)) and
            al_num_eq(xa_list_len(as_), 2) and
            ((at is None) or al_truthy(xa_air_opt_l_sr_cmp_attrs_ok_p(at))) and
            (not (xa_air_r2u64_res_raw(nth(0, as_), raw_m) is None)) and
            (not (xa_air_r2u64_res_raw(nth(1, as_), raw_m) is None))):
            ra = xa_air_r2u64_res_raw(nth(0, as_), raw_m)
            rb = xa_air_r2u64_res_raw(nth(1, as_), raw_m)
            ni = xa_air_mk_inst(ds, op, [ra, rb], None, xa_air_inst_src(ins), None)
            return xa_air_r2u64_f61_hot_is(iv, al_wrap((i + 1)), n, raw_m, fx1, fit61_m, sm0, subst, fact_m, valtbl, tid, cons(ni, pfx), True)
        elif (al_truthy(one) and
            al_equal(op, "l.select") and
            al_equal(dty, "i64") and
            (fs is None) and
            (at is None) and
            al_num_eq(xa_list_len(as_), 3) and
            (not (d0 in fact_m)) and
            al_truthy((
                lambda sk:
                    (al_bool((not (sk is None))) and al_bool((sk in sm0)))
            )(xa_air_r2u64_sel_key(nth(0, as_), nth(1, as_), nth(2, as_))))):
            ex = sm0.get(xa_air_r2u64_sel_key(nth(0, as_), nth(1, as_), nth(2, as_)))
            return xa_air_r2u64_f61_hot_is(iv, al_wrap((i + 1)), n, raw_m, fx1, fit61_m, sm0, map_put(subst, d0, [sym("var"), ex]), fact_m, valtbl, tid, pfx, True)
        elif (al_truthy(one) and
            al_equal(op, "l.select") and
            (al_equal(dty, "val") or al_equal(dty, "i64")) and
            (fs is None) and
            (at is None) and
            al_num_eq(xa_list_len(as_), 3) and
            (not (xa_air_r2u64_res_raw(nth(1, as_), raw_m) is None)) and
            (not (xa_air_r2u64_res_raw(nth(2, as_), raw_m) is None))):
            co = nth(0, as_)
            ra = xa_air_r2u64_res_raw(nth(1, as_), raw_m)
            rb = xa_air_r2u64_res_raw(nth(2, as_), raw_m)
            sk = xa_air_r2u64_sel_key(co, ra, rb)
            hit = (None if (sk is None) else sm0.get(sk))
            if (not (hit is None)):
                return xa_air_r2u64_f61_hot_is(iv, al_wrap((i + 1)), n, map_put(raw_m, d0, [sym("var"), hit]), fx1, fit61_m, sm0, subst, fact_m, valtbl, tid, keep, (chg if al_truthy(chg) else schg))
            else:
                fr = xa_air_opt_fresh_var("_f61s_", tid, valtbl)
                sr = head(fr)
                ni = xa_air_mk_inst([[sr, "i64"]], "l.select", [co, ra, rb], None, xa_air_inst_src(ins), None)
                return xa_air_r2u64_f61_hot_is(iv, al_wrap((i + 1)), n, map_put(raw_m, d0, [sym("var"), sr]), fx1, map_put(fit61_m, sr, True), (sm0 if (sk is None) else map_put(sm0, sk, sr)), subst, fact_m, valtbl, tail(fr), cons(ins, cons(ni, pfx)), True)
        else:
            return xa_air_r2u64_f61_hot_is(iv, al_wrap((i + 1)), n, raw_m, fx1, fit61_m, sm0, subst, fact_m, valtbl, tid, keep, (chg if al_truthy(chg) else schg))

# True when every incoming edge in `es` comes from a distinct predecessor block id.
# local
def xa_air_r2u64_uniq_preds_p(es, seen):
    if (es is None):
        return True
    elif (head(head(es)) in seen):
        return None
    else:
        return xa_air_r2u64_uniq_preds_p(tail(es), map_put(seen, head(head(es)), True))

# RPO walk for Sub-Pass 3 (`fit61` raw-`i64` unboxing across dominator tree, joins, selects, and cold remat).
# local
def xa_air_r2u64_f61_rpo(rpo, blocks: list[Any], blkidx, in_m, idom, inst_tgts, fact_m, def_m, fit61_m, kt_m, m8_e, fx_e, kve, raw_e0, fix_e0, valtbl, ex_raw, ex_fix, ex_sel, aps, eapp, prep_m, edits, subst, tid: int, chg):
    if (rpo is None):
        return [edits, aps, eapp, prep_m, subst, chg]
    else:
        b = head(rpo)
        blk = al_vec_ref(blocks, b)
        bn = str(xa_air_blk_name(blk))
        bat = xa_air_blk_attrs(blk)
        nb = al_len(blocks)
        cold_p = al_or(xa_air_v_has_attr_p(bat, "cold"), lambda: xa_air_v_has_attr_p(bat, "pwf-cold"))
        p = (-1 if al_num_eq(b, 0) else (lambda ip: (-1 if (ip is None) else ip))(idom.get(b)))
        es = in_m.get(b)
        r0 = (raw_e0 if al_num_eq(b, 0) else (ex_raw.get(p) if ((p >= 0) and (p in ex_raw)) else {}))
        f0 = (fix_e0 if al_num_eq(b, 0) else (ex_fix.get(p) if ((p >= 0) and (p in ex_fix)) else {}))
        s0 = (
            ex_sel.get(p)
            if ((b > 0) and
                (not al_truthy(cold_p)) and
                (not al_truthy(xa_air_v_has_attr_p(bat, "handler"))) and
                (not al_truthy(xa_air_v_has_attr_p(bat, "loop-header"))) and
                (p >= 0) and
                (p in ex_sel))
            else {}
        )
        ed = (xa_air_r2u64_edge_dom_p(p, b, blocks, blkidx, in_m, idom, nb) if (p >= 0) else None)
        m8p = (m8_e.get(p) if al_truthy(ed) else None)
        r1 = (
            map_put(r0, nth(0, m8p), [sym("var"), nth(1, m8p)])
            if ((not (m8p is None)) and al_num_eq(nth(2, m8p), b) and (not (nth(0, m8p) in kt_m)))
            else r0
        )
        fxp = (fx_e.get(p) if al_truthy(ed) else None)
        f1 = (
            xa_air_r2u64_f61_add_fix(tail(fxp), f0)
            if ((not (fxp is None)) and al_num_eq(head(fxp), b))
            else f0
        )
        kvp = (kve.get(b) if (al_truthy(ed) and al_num_eq(p, 0)) else None)
        rk = (cons(r1, f1) if (kvp is None) else xa_air_r2u64_f61_apply_kve(kvp, r1, f1))
        r2 = head(rk)
        f2 = tail(rk)
        do_join = (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            xa_air_r2u64_all_preds_vis(es, ex_fix)
                                            if al_truthy(xa_air_r2u64_uniq_preds_p(es, {}))
                                            else None
                                        )
                                        if pairp(xa_air_blk_params(blk))
                                        else None
                                    )
                                    if pairp(tail(es))
                                    else None
                                )
                                if pairp(es)
                                else None
                            )
                            if (not (bn in inst_tgts))
                            else None
                        )
                        if (not al_truthy(xa_air_v_has_attr_p(bat, "loop-header")))
                        else None
                    )
                    if (not al_truthy(xa_air_v_has_attr_p(bat, "handler")))
                    else None
                )
                if (not al_truthy(cold_p))
                else None
            )
            if (b > 0)
            else None
        )
        jr = (
            xa_air_r2u64_f61_join_ps(xa_air_blk_params(blk), 0, b, es, blocks, fact_m, ex_raw, ex_fix, valtbl, r2, f2, aps, eapp, prep_m, tid, None)
            if al_truthy(do_join)
            else [r2, f2, aps, eapp, prep_m, tid, None]
        )
        r3 = nth(0, jr)
        f3 = nth(1, jr)
        aps1 = nth(2, jr)
        eapp1 = nth(3, jr)
        prep1 = nth(4, jr)
        tid1 = nth(5, jr)
        jchg = nth(6, jr)
        s1 = (
            xa_air_r2u64_f61_seed_jsel(xa_air_blk_params(blk), 0, xa_air_blk_params(blk), es, def_m, r3, s0)
            if (al_truthy(do_join) and al_truthy(jchg))
            else s0
        )
        iv = xa_air_blk_insts(blk)
        if al_truthy(cold_p):
            cr = xa_air_r2u64_f61_cold_is(iv, 0, al_len(iv), r3, f3, fit61_m, xa_air_r2u64_bp_defs(xa_air_blk_params(blocks[0]), 0, {}), fact_m, valtbl, {}, tid1, None, None)
            ed1 = (
                map_put(edits, b, xa_air_mk_blk(
                    b,
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    nth(0, cr),
                    xa_air_blk_term(blk),
                    bat
                ))
                if al_truthy(nth(5, cr))
                else edits
            )
            return xa_air_r2u64_f61_rpo(tail(rpo), blocks, blkidx, in_m, idom, inst_tgts, fact_m, def_m, fit61_m, kt_m, m8_e, fx_e, kve, raw_e0, fix_e0, valtbl, map_put(ex_raw, b, nth(1, cr)), map_put(ex_fix, b, nth(2, cr)), map_put(ex_sel, b, {}), aps1, eapp1, prep1, ed1, subst, nth(4, cr), (chg if al_truthy(chg) else nth(5, cr)))
        else:
            hr = xa_air_r2u64_f61_hot_is(iv, 0, al_len(iv), r3, f3, fit61_m, s1, subst, fact_m, valtbl, tid1, None, None)
            tm0 = xa_air_blk_term(blk)
            tm1 = (
                tm0
                if ((tm0 is None) or al_num_eq(al_len(nth(4, hr)), 0))
                else xa_air_opt_subst_term(tm0, nth(4, hr))
            )
            bchg = al_or(nth(6, hr), lambda: al_bool((not al_eq(tm1, tm0))))
            ed1 = (
                map_put(edits, b, xa_air_mk_blk(b, xa_air_blk_name(blk), xa_air_blk_params(blk), nth(0, hr), tm1, bat))
                if al_truthy(bchg)
                else edits
            )
            return xa_air_r2u64_f61_rpo(tail(rpo), blocks, blkidx, in_m, idom, inst_tgts, fact_m, def_m, fit61_m, kt_m, m8_e, fx_e, kve, raw_e0, fix_e0, valtbl, map_put(ex_raw, b, nth(1, hr)), map_put(ex_fix, b, nth(2, hr)), map_put(ex_sel, b, nth(3, hr)), aps1, eapp1, prep1, ed1, nth(4, hr), nth(5, hr), (chg if al_truthy(chg) else (jchg if al_truthy(jchg) else bchg)))

# Appends extra edge args from `eapp` onto one `blk-ref` operand from block `b`.
# local
def xa_air_r2u64_app_bref(op, b: int, blkidx, eapp):
    tb = blkidx.get(str(xa_air_v_op_arg1(op)))
    ex = (None if (tb is None) else eapp.get((number_to_string(b) + (">" + number_to_string(tb)))))
    if (ex is None):
        return op
    else:
        return [sym("blk-ref"), xa_air_v_op_arg1(op), xa_append_fast(xa_air_v_op_arg2(op), reverse(ex))]

# Appends extra edge args from `eapp` onto `blk-ref`/`sw-arm` terminator operands of block `b`.
# local
def xa_air_r2u64_app_tops(ops, b: int, blkidx, eapp, acc):
    if (ops is None):
        return reverse(acc)
    else:
        op = head(ops)
        tg = xa_air_v_op_tag(op)
        if al_eq(tg, sym("blk-ref")):
            return xa_air_r2u64_app_tops(tail(ops), b, blkidx, eapp, cons(xa_air_r2u64_app_bref(op, b, blkidx, eapp), acc))
        elif (al_eq(tg, sym("sw-arm")) and al_eq(xa_air_v_op_tag(nth(2, op)), sym("blk-ref"))):
            return xa_air_r2u64_app_tops(tail(ops), b, blkidx, eapp, cons([sym("sw-arm"), nth(1, op), xa_air_r2u64_app_bref(nth(2, op), b, blkidx, eapp)], acc))
        else:
            return xa_air_r2u64_app_tops(tail(ops), b, blkidx, eapp, cons(op, acc))

# Inserts reversed `h0` immediately after any leading pinned ops (`h.refine`, etc.) of `l0`.
# local
def xa_air_r2u64_ins_after_pin(l0, h0, pin_acc):
    if (pairp(l0) and al_truthy(xa_air_r1_pinned_inst_p(head(l0)))):
        return xa_air_r2u64_ins_after_pin(tail(l0), h0, cons(head(l0), pin_acc))
    else:
        return xa_append_fast(reverse(pin_acc), xa_append_fast(reverse(h0), l0))

# Applies `edits`, `aps`, `head0` (blk 0 prepend after pinned prefix), `prep-m` (pre-term insts), and `eapp` to `blocks`.
# local
def xa_air_r2u64_f61_apply(blocks: list[Any], b: int, nb: int, blkidx, edits, aps, head0, prep_m, eapp, acc):
    if (b >= nb):
        return xa_air_list_to_vec(reverse(acc))
    else:
        b0 = (edits.get(b) if (b in edits) else al_vec_ref(blocks, b))
        ap = aps.get(b)
        nps = (xa_air_blk_params(b0) if (ap is None) else xa_append_fast(xa_air_blk_params(b0), reverse(ap)))
        h0 = (head0 if al_num_eq(b, 0) else None)
        pr = prep_m.get(b)
        iv0 = xa_air_blk_insts(b0)
        iv1 = (
            iv0
            if ((h0 is None) and (pr is None))
            else (
                lambda l0:
                    (
                        lambda l1:
                            xa_air_list_to_vec((l1 if (pr is None) else xa_append_fast(l1, reverse(pr))))
                    )((l0 if (h0 is None) else xa_air_r2u64_ins_after_pin(l0, h0, None)))
            )(reverse(xa_air_opt_gvn_prefix(iv0, 0, al_len(iv0), None)))
        )
        tm0 = xa_air_blk_term(b0)
        tm1 = (
            tm0
            if ((tm0 is None) or al_num_eq(al_len(eapp), 0))
            else xa_air_mk_term(
                xa_air_term_op(tm0),
                xa_air_r2u64_app_tops(xa_air_term_args(tm0), b, blkidx, eapp, None),
                xa_air_term_src(tm0),
                xa_air_term_attrs(tm0)
            )
        )
        return xa_air_r2u64_f61_apply(blocks, al_wrap((b + 1)), nb, blkidx, edits, aps, head0, prep_m, eapp, cons(xa_air_mk_blk(b, xa_air_blk_name(b0), nps, iv1, tm1, xa_air_blk_attrs(b0)), acc))

# Sub-pass 3: dominator-scoped `fit61` raw-i64 unboxing of `l.mul.ovf x 8` & `i32`/`u8` compare, select, phi & store loops.
# local
def xa_air_r2u64_fit61_unbox_fn(fn):
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    if al_num_eq(nb, 0):
        return fn
    else:
        blkidx = xa_air_fn_blkidx(fn)
        valtbl = xa_air_fn_valtbl(fn)
        pre = xa_air_r2u64_f61_prescan(blocks, 0, nb, blkidx, valtbl, {}, {}, {}, {}, {}, {}, {}, {}, None, None)
        if (not al_truthy(nth(5, pre))):
            return fn
        else:
            pri = ([{}, [0], map_put({}, 0, 0)] if al_num_eq(nb, 1) else xa_air_opt_blks_pri(blocks, blkidx))
            rpo = nth(1, pri)
            idom = nth(2, pri)
            in_m = xa_air_r2u64_in_edges(blocks, 0, nb, blkidx, {})
            inst_tgts = xa_air_dbp_inst_tgts_blks(blocks, 0, nb, {})
            fact_m = xa_air_uiv_fact_refs(fn, blocks, 0, nb, xa_air_dbp_mark_pfacts(xa_air_fn_params(fn), {}))
            has_m8 = al_bool((al_len(nth(3, pre)) > 0))
            es = (
                xa_air_r2u64_f61_entry_seeds(xa_air_blk_params(blocks[0]), nth(1, pre), (nth(4, pre)).get(0), blocks, blkidx, in_m, idom, nb, valtbl, 0, {}, {}, {}, None)
                if (al_truthy(nth(6, pre)) and al_truthy(has_m8))
                else [{}, {}, {}, None, None, 0]
            )
            prep0 = ({} if (nth(4, es) is None) else map_put({}, 0, nth(4, es)))
            rr = xa_air_r2u64_f61_rpo(rpo, blocks, blkidx, in_m, idom, inst_tgts, fact_m, nth(2, pre), nth(0, pre), nth(7, pre), nth(3, pre), nth(4, pre), nth(2, es), nth(0, es), nth(1, es), valtbl, {}, {}, {}, {}, {}, prep0, {}, {}, nth(5, es), None)
            if (not al_truthy(nth(5, rr))):
                return fn
            else:
                sm = nth(4, rr)
                if ((al_len(sm) > 0) and (not al_truthy(xa_air_r2u_facts_clean_p(fn, blocks, sm)))):
                    return fn
                else:
                    b0 = xa_air_r2u64_f61_apply(blocks, 0, nb, blkidx, nth(0, rr), nth(1, rr), nth(3, es), nth(3, rr), nth(2, rr), None)
                    f0 = xa_air_opt_l_cfg_dce(
                        xa_air_opt_rebuild_fn(
                            fn,
                            (b0 if al_num_eq(al_len(sm), 0) else xa_air_opt_apply_subst_blks(b0, 0, nb, sm, None))
                        )
                    )
                    f1 = (xa_air_opt_l_cfg_dce(xa_air_opt_l_sr(f0)) if al_truthy(has_m8) else f0)
                    return xa_air_opt_l_cfg_dce(xa_air_opt_drop_dead_bp_fn(f1))

# Returns source `i64` var when `vn` is defined by `(l.fix.word (var w))`, else nil.
# local
def xa_air_r2u64_fixw_src(def_m, vn):
    e = def_m.get(vn)
    if (pairp(e) and
        (not (tail(e) is None)) and
        al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(tail(e))), "l.fix.word") and
        pairp(xa_air_inst_args(tail(e))) and
        al_eq(xa_air_v_op_tag(head(xa_air_inst_args(tail(e)))), sym("var"))):
        return xa_air_v_op_arg1(head(xa_air_inst_args(tail(e))))
    else:
        return None

# True when `iv[i..n)` holds a store of `stv` targeting the exact same `(vec, idx)` as the slow `i64_vec_set` call.
def xa_air_r2u64_store_match_p(iv: list[Any], i: int, n: int, stv, vec_2, idx, def_m, vb_m, hc_m):
    if (i >= n):
        return None
    else:
        ins = al_vec_ref(iv, i)
        op = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        na = xa_list_len(as_)
        if (al_equal(op, "l.store") and
            al_num_eq(na, 4) and
            al_eq(xa_air_v_op_tag(nth(3, as_)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(3, as_)), stv) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(1, as_)), vec_2) and
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i"))):
            d = xa_air_v_op_arg1(nth(2, as_))
            return (
                al_bool((d >= 11)) and
                (
                    al_bool(al_num_eq((al_wrap((d - 11)) % 8), 0)) and
                    (al_bool((idx in hc_m)) and al_bool(al_num_eq(hc_m.get(idx), al_div(al_wrap((d - 11)), 8))))
                )
            )
        elif (al_equal(op, "l.storex") and
            al_num_eq(na, 6) and
            al_eq(xa_air_v_op_tag(nth(5, as_)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(5, as_)), stv) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(1, as_)), vec_2) and
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(3, as_)), sym("imm-i")) and
            al_eq(xa_air_v_op_tag(nth(4, as_)), sym("imm-i"))):
            ixv = xa_air_v_op_arg1(nth(2, as_))
            sc = xa_air_v_op_arg1(nth(3, as_))
            d = xa_air_v_op_arg1(nth(4, as_))
            w2 = xa_air_r2u64_fixw_src(def_m, idx)
            if (al_num_eq(sc, 1) and al_num_eq(d, 11)):
                return (al_equal(vb_m.get(ixv), idx) or al_equal(w2, ixv))
            elif (al_num_eq(sc, 1) and al_num_eq((al_wrap((d - 11)) % 8), 0) and (not (w2 is None))):
                off = al_wrap((d - 11))
                e = def_m.get(w2)
                b2 = al_or(
                    xa_air_r2u64_def_bin(def_m, w2, "l.add", [sym("imm-i"), off]),
                    lambda: (
                        xa_air_v_op_arg1(nth(0, xa_air_inst_args(tail(e))))
                        if (pairp(e) and
                            (not (tail(e) is None)) and
                            al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(tail(e))), "l.sub") and
                            al_num_eq(xa_list_len(xa_air_inst_args(tail(e))), 2) and
                            al_eq(xa_air_v_op_tag(nth(0, xa_air_inst_args(tail(e)))), sym("var")) and
                            al_equal(nth(1, xa_air_inst_args(tail(e))), [sym("imm-i"), al_wrap((0 - off))]))
                        else None
                    )
                )
                return (
                    al_bool((not (b2 is None))) and
                    (
                        al_equal(b2, ixv) or
                        (al_bool((b2 in vb_m)) and (al_bool((ixv in vb_m)) and al_equal(vb_m.get(b2), vb_m.get(ixv))))
                    )
                )
            elif (al_num_eq(sc, 8) and al_num_eq(d, 11)):
                return (
                    True
                    if ((not (w2 is None)) and
                        al_equal(xa_air_r2u64_def_bin(def_m, w2, "l.shl", [sym("imm-i"), 3]), ixv))
                    else (
                        lambda s1:
                            (al_bool((not (s1 is None))) and al_equal(vb_m.get(s1), idx))
                    )(xa_air_r2u64_def_bin(def_m, ixv, "l.sar", [sym("imm-i"), 3]))
                )
            else:
                return None
        else:
            return xa_air_r2u64_store_match_p(iv, al_wrap((i + 1)), n, stv, vec_2, idx, def_m, vb_m, hc_m)

# Public entry: general-purpose raw-i64 unboxing of `i64-vec-ref`/`i32-vec-ref`/`u8-vec-ref` compare, select, phi & store loops.
def xa_air_opt_r2_unbox_i64_fn(fn):
    if ((not al_truthy(xa_air_opt_loop_enabled_p(fn))) or
        al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "ffi-export"))):
        return fn
    else:
        __th_1 = fn
        __th_2 = xa_air_r2u64_trap_fold_fn(__th_1)
        __th_3 = xa_air_r2u64_exact_unbox_fn(__th_2)
        return xa_air_r2u64_fit61_unbox_fn(__th_3)

