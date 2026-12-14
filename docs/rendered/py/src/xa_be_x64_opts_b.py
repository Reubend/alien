# [Alien pure view (python) | 171 fns, 0 structs | 0 effectful]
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

# Prescan `xs` for `(150 224 0)` MV-marker clears and absence of `h.catch.enter` (`(71 208 _)`) or raw TC-base
# loads (`(70 _ 0)` which could indirectly alias `gs:[224]` through memory ops).
def xa_be_x64_mv_prescan(xs, cnt):
    if (xs is None):
        return al_bool((cnt >= 1))
    else:
        ins = head(xs)
        op = head(ins)
        if ((al_num_eq(op, 71) and al_num_eq(nth(1, ins), 208)) or
            (al_num_eq(op, 70) and al_num_eq(nth(2, ins), 0))):
            return None
        elif (al_num_eq(op, 150) and al_num_eq(nth(1, ins), 224) and al_equal(nth(2, ins), 0)):
            return xa_be_x64_mv_prescan(tail(xs), al_wrap((cnt + 1)))
        else:
            return xa_be_x64_mv_prescan(tail(xs), cnt)

# True for direct calls whose entry cannot inspect the caller's `gs:[224]` MV marker: direct user functions
# `"xfn_*"` plus an explicit fail-closed allowlist of live non-MV arithmetic/allocation/collection `rt_*` helpers.
def xa_be_x64_mv_user_call_p(tgt):
    return (
        al_or(
            string_eq_at(tgt, 0, "xfn_"),
            lambda: al_or(
                xa_be_x64_peep_rt_sv_p(tgt),
                lambda: (lambda __xar_k: (True if al_equal(__xar_k, "rt_cmp_i") or al_equal(__xar_k, "rt_alloc") or al_equal(__xar_k, "rt_alloc_clo") or al_equal(__xar_k, "rt_f64_box") or al_equal(__xar_k, "rt_f64_box_slow") or al_equal(__xar_k, "rt_f64_unbox") or al_equal(__xar_k, "rt_f64_from_i64_u") or al_equal(__xar_k, "rt_i64_to_val") or al_equal(__xar_k, "rt_u64_to_val") or al_equal(__xar_k, "rt_val_to_i64") or al_equal(__xar_k, "rt_rem_slot") or al_equal(__xar_k, "rt_b_map_has") or al_equal(__xar_k, "rt_b_lt") or al_equal(__xar_k, "rt_b_gt") or al_equal(__xar_k, "rt_b_le") or al_equal(__xar_k, "rt_b_ge") or al_equal(__xar_k, "rt_b_num_eq") or al_equal(__xar_k, "rt_b_add") or al_equal(__xar_k, "rt_b_sub") or al_equal(__xar_k, "rt_b_mul") or al_equal(__xar_k, "rt_b_vec_set") or al_equal(__xar_k, "rt_b_vec_len") or al_equal(__xar_k, "rt_b_append") or al_equal(__xar_k, "rt_b_assoc") or al_equal(__xar_k, "rt_b_member") else None))(tgt)
            )
        )
        if stringp(tgt)
        else None
    )

# Classify a direct call as forcing the marker live, killing it, or passing through its liveness.
# local
def xa_be_x64_mv_call_effect(tgt, sv_m):
    if (not al_truthy(xa_be_x64_mv_user_call_p(tgt))):
        return sym("live")
    elif (al_truthy(xa_be_x64_peep_rt_sv_p(tgt)) or ((not (sv_m is None)) and (tgt in sv_m))):
        return sym("dead")
    else:
        return sym("pass")

# Backward 1-bit `gs:[224]` MV-marker liveness transfer across one instruction (using `sv-m` so known single-value
# calls that unconditionally clear `gs:[224]` before returning also kill earlier redundant clears).
def xa_be_x64_mv_step(ins, live, lbl_to_bid, live_in_m, sv_m):
    __xar_case_k = head(ins)
    if al_equal(__xar_case_k, 150):
        if (al_num_eq(nth(1, ins), 224) and al_equal(nth(2, ins), 0)):
            return None
        else:
            return live
    elif al_equal(__xar_case_k, 71):
        if al_num_eq(nth(1, ins), 224):
            return None
        else:
            return live
    elif al_equal(__xar_case_k, 70):
        if al_num_eq(nth(2, ins), 224):
            return True
        else:
            return live
    elif al_equal(__xar_case_k, 21) or al_equal(__xar_case_k, 59) or al_equal(__xar_case_k, 60):
        return True
    elif al_equal(__xar_case_k, 9):
        __xar_case_k_2 = xa_be_x64_mv_call_effect(head(tail(ins)), sv_m)
        if al_equal(__xar_case_k_2, sym("live")):
            return True
        elif al_equal(__xar_case_k_2, sym("dead")):
            return None
        else:
            return live
    elif al_equal(__xar_case_k, 7) or al_equal(__xar_case_k, 8):
        tbid = lbl_to_bid.get(nth(1, ins))
        if (tbid is None):
            return True
        else:
            return al_bool((not (live_in_m.get(tbid) is None)))
    elif al_equal(__xar_case_k, 5) or al_equal(__xar_case_k, 6):
        tbid = lbl_to_bid.get(nth(2, ins))
        return (
            live
            if al_truthy(live)
            else (True if (tbid is None) else al_bool((not (live_in_m.get(tbid) is None))))
        )
    else:
        return live

# Summarize MV live-in as true or the OR of a list of successor block ids (nil means false).
# Writes discard the downstream expression; reads and unknown exits replace it with true.
# local
def xa_be_x64_mv_blk_deps(rev_insts, deps, lbl_to_bid, sv_m):
    if (rev_insts is None):
        return deps
    else:
        ins = head(rev_insts)
        deps1 = (lambda __xar_k: ((None if (al_num_eq(head(tail(ins)), 224) and al_equal(nth(2, ins), 0)) else deps) if al_equal(__xar_k, 150) else ((None if al_num_eq(head(tail(ins)), 224) else deps) if al_equal(__xar_k, 71) else ((True if al_num_eq(nth(2, ins), 224) else deps) if al_equal(__xar_k, 70) else (True if al_equal(__xar_k, 21) or al_equal(__xar_k, 59) or al_equal(__xar_k, 60) else ((lambda __xar_k_2: (True if al_equal(__xar_k_2, sym("live")) else (None if al_equal(__xar_k_2, sym("dead")) else deps)))(xa_be_x64_mv_call_effect(head(tail(ins)), sv_m)) if al_equal(__xar_k, 9) else ((lambda bid: (True if (bid is None) else [bid]))(lbl_to_bid.get(head(tail(ins)))) if al_equal(__xar_k, 7) or al_equal(__xar_k, 8) else ((
            True
            if al_eq(deps, True)
            else (lambda bid: (True if (bid is None) else cons(bid, deps)))(lbl_to_bid.get(nth(2, ins)))
        ) if al_equal(__xar_k, 5) or al_equal(__xar_k, 6) else deps))))))))(head(ins))
        return xa_be_x64_mv_blk_deps(tail(rev_insts), deps1, lbl_to_bid, sv_m)

# Decode MV block dependencies once rather than interpreting the whole IR on every sweep.
# local
def xa_be_x64_mv_deps_vec(blks, i, nb, lbl_to_bid, sv_m, acc):
    if (i < 0):
        return xa_air_list_to_vec(acc)
    else:
        blk = al_vec_ref(blks, i)
        next = al_wrap((i + 1))
        ft = ([next] if (al_truthy(blk[3]) and (next < nb)) else None)
        deps = xa_be_x64_mv_blk_deps(blk[2], ft, lbl_to_bid, sv_m)
        return xa_be_x64_mv_deps_vec(blks, al_wrap((i - 1)), nb, lbl_to_bid, sv_m, cons(deps, acc))

# Evaluate the summary on the current sweep's live-in values.
# local
def xa_be_x64_mv_deps_live_p(deps, live_in_m):
    if al_eq(deps, True):
        return True
    elif (deps is None):
        return None
    elif al_truthy(live_in_m.get(head(deps))):
        return True
    else:
        return xa_be_x64_mv_deps_live_p(tail(deps), live_in_m)

# Iterate MV-marker liveness backwards with the original 24-sweep fail-closed cap.
# local
def xa_be_x64_mv_solve(dep_vec, i, last, live_in_m, iter, chg):
    if (i < 0):
        if (not al_truthy(chg)):
            return live_in_m
        elif (iter >= 23):
            return None
        else:
            return xa_be_x64_mv_solve(dep_vec, last, last, live_in_m, al_wrap((iter + 1)), None)
    else:
        old_in = al_bool((not (live_in_m.get(i) is None)))
        new_in = xa_be_x64_mv_deps_live_p(al_vec_ref(dep_vec, i), live_in_m)
        if al_eq(new_in, old_in):
            return xa_be_x64_mv_solve(dep_vec, al_wrap((i - 1)), last, live_in_m, iter, chg)
        else:
            return xa_be_x64_mv_solve(dep_vec, al_wrap((i - 1)), last, map_put(live_in_m, i, new_in), iter, True)

# Rewrite one block's reversed instructions dropping dead `(150 224 0)` clears whose `gs:[224]` is overwritten
# before any read, non-user call, or function exit.
def xa_be_x64_mv_rw_blk(rev_insts, live, lbl_to_bid, live_in_m, sv_m, out):
    if (rev_insts is None):
        return out
    else:
        ins = head(rev_insts)
        op = head(ins)
        if ((not al_truthy(live)) and
            al_num_eq(op, 150) and
            al_num_eq(nth(1, ins), 224) and
            al_equal(nth(2, ins), 0)):
            return xa_be_x64_mv_rw_blk(tail(rev_insts), live, lbl_to_bid, live_in_m, sv_m, out)
        else:
            return xa_be_x64_mv_rw_blk(tail(rev_insts), xa_be_x64_mv_step(ins, live, lbl_to_bid, live_in_m, sv_m), lbl_to_bid, live_in_m, sv_m, cons(ins, out))

# Prepend the rewritten reversed blocks directly onto their final suffix.
# local
def xa_be_x64_mv_emit_blks(blks, i, nb, lbl_to_bid, live_in_m, sv_m, out):
    if (i < 0):
        return out
    else:
        blk = al_vec_ref(blks, i)
        ft_p = blk[3]
        ft_in = (
            (al_bool((al_wrap((i + 1)) < nb)) and al_bool((not (live_in_m.get(al_wrap((i + 1))) is None))))
            if al_truthy(ft_p)
            else None
        )
        rw = xa_be_x64_mv_rw_blk(blk[2], ft_in, lbl_to_bid, live_in_m, sv_m, out)
        return xa_be_x64_mv_emit_blks(blks, al_wrap((i - 1)), nb, lbl_to_bid, live_in_m, sv_m, xa_append_fast(blk[1], rw))

# Forward straight-line scan from just after an MV-marker clear: t when `gs:[224]` is certainly read on the only path
# (a marker load, a function exit or a live call) before any write, branch, or end of code; nil when undecided.
def xa_be_x64_mv_scan_live_p(xs, sv_m):
    if (xs is None):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        __xar_case_k = op
        if al_equal(__xar_case_k, 150):
            if (al_num_eq(nth(1, ins), 224) and al_equal(nth(2, ins), 0)):
                return None
            else:
                return xa_be_x64_mv_scan_live_p(tail(xs), sv_m)
        elif al_equal(__xar_case_k, 71):
            if al_num_eq(nth(1, ins), 224):
                return None
            else:
                return xa_be_x64_mv_scan_live_p(tail(xs), sv_m)
        elif al_equal(__xar_case_k, 70):
            if al_num_eq(nth(2, ins), 224):
                return True
            else:
                return xa_be_x64_mv_scan_live_p(tail(xs), sv_m)
        elif al_equal(__xar_case_k, 21) or al_equal(__xar_case_k, 59) or al_equal(__xar_case_k, 60):
            return True
        elif al_equal(__xar_case_k, 9):
            __xar_case_k_2 = xa_be_x64_mv_call_effect(head(tail(ins)), sv_m)
            if al_equal(__xar_case_k_2, sym("live")):
                return True
            elif al_equal(__xar_case_k_2, sym("dead")):
                return None
            else:
                return xa_be_x64_mv_scan_live_p(tail(xs), sv_m)
        elif al_equal(__xar_case_k, 5) or al_equal(__xar_case_k, 6) or al_equal(__xar_case_k, 7) or al_equal(__xar_case_k, 8):
            return None
        else:
            return xa_be_x64_mv_scan_live_p(tail(xs), sv_m)

# True when every `(150 224 0)` clear of `xs` is followed on its single straight-line path by a certain marker read,
# so `xa-be-x64-dead-mv-clear` could drop none of them and its CFG solve can be skipped.
def xa_be_x64_mv_all_live_p(xs, sv_m):
    if (xs is None):
        return True
    elif al_truthy((
        lambda ins:
            (
                al_bool(al_num_eq(head(ins), 150)) and
                (al_bool(al_num_eq(nth(1, ins), 224)) and al_equal(nth(2, ins), 0))
            )
    )(head(xs))):
        if al_truthy(xa_be_x64_mv_scan_live_p(tail(xs), sv_m)):
            return xa_be_x64_mv_all_live_p(tail(xs), sv_m)
        else:
            return None
    else:
        return xa_be_x64_mv_all_live_p(tail(xs), sv_m)

# True when the backward marker liveness `live-in-m` leaves some `(150 224 0)` clear of a block dead, i.e. exactly when
# `xa-be-x64-mv-emit-blks` would drop an instruction (the same transfer as `xa-be-x64-mv-rw-blk`, without rebuilding).
def xa_be_x64_mv_any_dead_p(blks, i, nb, lbl_to_bid, live_in_m, sv_m):
    if (i < 0):
        return None
    else:
        blk = al_vec_ref(blks, i)
        ft_in = (
            (al_bool((al_wrap((i + 1)) < nb)) and al_bool((not (live_in_m.get(al_wrap((i + 1))) is None))))
            if al_truthy(blk[3])
            else None
        )
        if al_truthy(xa_be_x64_mv_dead_in_blk_p(blk[2], ft_in, lbl_to_bid, live_in_m, sv_m)):
            return True
        else:
            return xa_be_x64_mv_any_dead_p(blks, al_wrap((i - 1)), nb, lbl_to_bid, live_in_m, sv_m)

# True when walking one block's reversed instructions backwards from liveness `live` meets a clear while dead.
def xa_be_x64_mv_dead_in_blk_p(rev_insts, live, lbl_to_bid, live_in_m, sv_m):
    if (rev_insts is None):
        return None
    elif al_truthy((
        lambda ins:
            (
                al_bool((not al_truthy(live))) and
                (
                    al_bool(al_num_eq(head(ins), 150)) and
                    (al_bool(al_num_eq(nth(1, ins), 224)) and al_equal(nth(2, ins), 0))
                )
            )
    )(head(rev_insts))):
        return True
    else:
        return xa_be_x64_mv_dead_in_blk_p(tail(rev_insts), xa_be_x64_mv_step(head(rev_insts), live, lbl_to_bid, live_in_m, sv_m), lbl_to_bid, live_in_m, sv_m)

# Eliminate dead `(150 224 0)` (`mov gs:[224], 0`) MV-marker clears in framed, catch-free functions whenever every
# path overwrites `gs:[224]` before any MV read, runtime/indirect call, tailcall, or return. Returns `ir` itself when no
# clear can go (every clear provably read on its straight-line path, or none dead after the CFG solve).
def xa_be_x64_dead_mv_clear(ir, fr, sv_m):
    if ((ir is None) or
        al_truthy(xa_be_x64_fr_frameless_p(fr)) or
        (not al_truthy(xa_be_x64_mv_prescan(ir, 0))) or
        al_truthy(xa_be_x64_mv_all_live_p(ir, sv_m))):
        return ir
    else:
        sp = xa_be_x64_lv_split(ir, None, None, 0, None, None, None, None, None, {})
        blks_raw = nth(0, sp)
        lbl_to_bid = nth(1, sp)
        if (blks_raw is None):
            return ir
        else:
            blks = xa_air_list_to_vec(blks_raw)
            nb = al_len(blks)
            last = al_wrap((nb - 1))
            deps = xa_be_x64_mv_deps_vec(blks, last, nb, lbl_to_bid, sv_m, None)
            live_in_m = xa_be_x64_mv_solve(deps, last, last, {}, 0, None)
            if ((live_in_m is None) or
                (not al_truthy(xa_be_x64_mv_any_dead_p(blks, last, nb, lbl_to_bid, live_in_m, sv_m)))):
                return ir
            else:
                return xa_be_x64_mv_emit_blks(blks, last, nb, lbl_to_bid, live_in_m, sv_m, None)

# Run the full x86-64 peephole pipeline with explicit `mv-ret-p` multi-return liveness seeding: exact jump-table label
# seeding, forward-edge/cold-stub merges, 17-bit GPR+flag liveness with module `sv-m`, stub hoisting, runtime tail calls,
# dead MV-marker clear, scalar XMM peepholes and dead slot-store removal.
def xa_be_x64_peephole_sv_ex(ir_list, fr, has_jtbl_p, has_fp_get_p, cmod_in, cmod_out, cold_first, call_arity_m, sv_m, mv_ret_p):
    if (ir_list is None):
        return ir_list
    else:
        ref0 = (
            xa_be_x64_peep_collect_data_lbls(
                xa_cmod_xcmdata(cmod_out),
                (None if (cmod_in is None) else xa_cmod_xcmdata(cmod_in)),
                {}
            )
            if (al_truthy(has_jtbl_p) and (not (cmod_out is None)))
            else {}
        )
        li = xa_be_x64_peep_label_info_r2(ir_list, ref0, {}, {}, ref0, {}, None)
        ref_m = cons(nth(0, li), nth(1, li))
        cfg_m = [nth(2, li), nth(3, li), ref0, sv_m, has_jtbl_p]
        safe_slot_min = (0 if al_truthy(has_fp_get_p) else (xa_be_x64_fr_tmp3(fr) if (xa_be_x64_fr_alloca_base(fr) < 0) else -1000000000))
        ir0 = xa_be_x64_fwd_const_slots(ir_list, head(ref_m), fr, safe_slot_min, has_fp_get_p)
        p1 = xa_be_x64_peep_run_ex(
            ir0,
            ref_m,
            safe_slot_min,
            None,
            None,
            None,
            None,
            None,
            None,
            cfg_m,
            {},
            None
        )
        pre = xa_be_x64_ll_prescan(p1, 2, None, {})
        lc = (xa_be_x64_lea_cse(p1, head(ref_m), None, None) if al_truthy(nth(1, pre)) else p1)
        rot = xa_be_x64_loop_layout(lc, head(ref_m), cold_first, nth(0, pre), nth(2, pre))
        ref2 = xa_be_x64_collect_ref_lbls(head(rot), ref0)
        p2 = xa_be_x64_liveness_opt_r3(
            head(rot),
            ref2,
            cold_first,
            call_arity_m,
            (None if al_truthy(has_fp_get_p) else safe_slot_min),
            mv_ret_p
        )
        p2o = xa_be_x64_ovf_undo(p2, call_arity_m, mv_ret_p)
        p3 = xa_be_x64_post_lv_br_clean(p2o, ref0, cold_first, xa_be_x64_fr_counted_p(fr))
        p3h = xa_be_x64_steady_peep(p3, fr, has_fp_get_p, call_arity_m, safe_slot_min, cmod_out)
        p4 = xa_be_x64_dead_mv_clear(p3h, fr, sv_m)
        p4x = xa_be_x64_fwd_imm_ovf_stores(xa_be_x64_xs_peep(p4, fr, has_fp_get_p, safe_slot_min), safe_slot_min)
        p4n = xa_be_x64_drop_noop_tmpsave(p4x, fr, safe_slot_min, has_fp_get_p)
        return xa_be_x64_dead_slot_stores(p4n, fr, safe_slot_min, has_fp_get_p)

# Backwards-compatible 9-argument peephole entry point (`mv-ret-p` inferred from TC ops only).
def xa_be_x64_peephole_sv(ir_list, fr, has_jtbl_p, has_fp_get_p, cmod_in, cmod_out, cold_first, call_arity_m, sv_m):
    return xa_be_x64_peephole_sv_ex(ir_list, fr, has_jtbl_p, has_fp_get_p, cmod_in, cmod_out, cold_first, call_arity_m, sv_m, None)

# Backwards-compatible 8-argument peephole entry point without module-wide `sv-m`.
def xa_be_x64_peephole_ex(ir_list, fr, has_jtbl_p, has_fp_get_p, cmod_in, cmod_out, cold_first, call_arity_m):
    return xa_be_x64_peephole_sv(ir_list, fr, has_jtbl_p, has_fp_get_p, cmod_in, cmod_out, cold_first, call_arity_m, None)

# Run the x86 peephole with label and frame-slot facts gathered for this function.
def xa_be_x64_peephole(ir_list, fr, has_jtbl_p, has_fp_get_p):
    return xa_be_x64_peephole_ex(ir_list, fr, has_jtbl_p, has_fp_get_p, None, None, None, None)

# Check whether any instruction in `ir` addresses `[rbp + disp]` with `disp < limit` (O(1) jump-table dispatch).
def xa_be_x64_ins_rbp_below_p(ins, limit):
    if (not pairp(ins)):
        return None
    else:
        __xar_case_k = head(ins)
        if al_equal(__xar_case_k, 2) or al_equal(__xar_case_k, 14) or al_equal(__xar_case_k, 38) or al_equal(__xar_case_k, 81) or al_equal(__xar_case_k, 95) or al_equal(__xar_case_k, 97) or al_equal(__xar_case_k, 106) or al_equal(__xar_case_k, 111) or al_equal(__xar_case_k, 114) or al_equal(__xar_case_k, 121) or al_equal(__xar_case_k, 126) or al_equal(__xar_case_k, 127) or al_equal(__xar_case_k, 134) or al_equal(__xar_case_k, 135) or al_equal(__xar_case_k, 143) or al_equal(__xar_case_k, 245) or al_equal(__xar_case_k, 261) or al_equal(__xar_case_k, 171):
            return (al_equal(nth(2, ins), 5) and (numberp(nth(3, ins)) and al_bool((nth(3, ins) < limit))))
        elif al_equal(__xar_case_k, 3) or al_equal(__xar_case_k, 39) or al_equal(__xar_case_k, 72) or al_equal(__xar_case_k, 73) or al_equal(__xar_case_k, 74) or al_equal(__xar_case_k, 96) or al_equal(__xar_case_k, 98) or al_equal(__xar_case_k, 107) or al_equal(__xar_case_k, 115) or al_equal(__xar_case_k, 122) or al_equal(__xar_case_k, 128) or al_equal(__xar_case_k, 136) or al_equal(__xar_case_k, 142) or al_equal(__xar_case_k, 144) or al_equal(__xar_case_k, 151):
            return (al_equal(nth(1, ins), 5) and (numberp(nth(2, ins)) and al_bool((nth(2, ins) < limit))))
        elif al_equal(__xar_case_k, 148) or al_equal(__xar_case_k, 40) or al_equal(__xar_case_k, 42) or al_equal(__xar_case_k, 44) or al_equal(__xar_case_k, 187) or al_equal(__xar_case_k, 196) or al_equal(__xar_case_k, 197) or al_equal(__xar_case_k, 210) or al_equal(__xar_case_k, 120) or al_equal(__xar_case_k, 246) or al_equal(__xar_case_k, 247):
            return (al_equal(nth(2, ins), 5) or al_equal(nth(3, ins), 5))
        elif al_equal(__xar_case_k, 41) or al_equal(__xar_case_k, 43) or al_equal(__xar_case_k, 45) or al_equal(__xar_case_k, 188) or al_equal(__xar_case_k, 190) or al_equal(__xar_case_k, 211) or al_equal(__xar_case_k, 248):
            return (al_equal(nth(1, ins), 5) or al_equal(nth(2, ins), 5))
        else:
            return None

# Return true if any instruction in an x86-64 IR list accesses `[rbp + disp]` below `limit`.
def xa_be_x64_ir_uses_rbp_below_p(ir, limit):
    if (ir is None):
        return None
    elif al_truthy(xa_be_x64_ins_rbp_below_p(head(ir), limit)):
        return True
    else:
        return xa_be_x64_ir_uses_rbp_below_p(tail(ir), limit)

# Rewrite (or drop when 0) the prologue `sub rsp, old-sub` instruction before the first body block label.
def xa_be_x64_patch_prologue_sub(xs, old_sub, new_sub, seen_pro, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        op = head(ins)
        if (al_truthy(seen_pro) and
            al_num_eq(op, 12) and
            al_num_eq(nth(1, ins), 4) and
            al_num_eq(nth(2, ins), old_sub)):
            if (new_sub > 0):
                return xa_rev_prepend(acc, cons([12, 4, new_sub], tail(xs)))
            else:
                return xa_rev_prepend(acc, tail(xs))
        elif (al_truthy(seen_pro) and al_num_eq(op, 0)):
            return xa_rev_prepend(acc, xs)
        else:
            return xa_be_x64_patch_prologue_sub(tail(xs), old_sub, new_sub, (
                seen_pro
                if al_truthy(seen_pro)
                else (
                    al_bool(al_num_eq(op, 1)) and
                    (al_bool(al_num_eq(nth(1, ins), 5)) and al_bool(al_num_eq(nth(2, ins), 4)))
                )
            ), cons(ins, acc))

# Shrink a framed function's prologue `sub rsp` when scratch slots below `pos-after-prof` were never referenced.
def xa_be_x64_trim_frame(ir_list, fr):
    pos_prof = xa_be_x64_fr_pos_after_prof(fr)
    top_used = xa_be_x64_fr_top_used(fr)
    if (al_truthy(xa_be_x64_fr_frameless_p(fr)) or
        (xa_be_x64_fr_alloca_base(fr) < 0) or
        (xa_be_x64_fr_tier2_out_bytes(fr) > 0) or
        (pos_prof is None) or
        (top_used is None)):
        return ir_list
    else:
        old_raw_sub = xa_be_x64_fr_raw_sub(fr)
        new_tot = xa_be_x64_align_up(pos_prof, 16)
        new_raw_sub = al_wrap((new_tot - top_used))
        if ((new_raw_sub >= 0) and
            (new_raw_sub < old_raw_sub) and
            (not al_truthy(xa_be_x64_ir_uses_rbp_below_p(ir_list, al_wrap((0 - pos_prof)))))):
            return xa_be_x64_patch_prologue_sub(ir_list, old_raw_sub, new_raw_sub, None, None)
        else:
            return ir_list

# Build `(list cs-pairs cs-off-m cs-mask)` from `saved-raw-offs` (`((reg-name . off) ...)`).
def xa_be_x64_rcs_build_saved(raw_offs, pairs, off_m, mask):
    if (raw_offs is None):
        return [reverse(pairs), off_m, mask]
    else:
        p = head(raw_offs)
        gid = xa_be_x64_gpr_id(head(p))
        off = tail(p)
        return xa_be_x64_rcs_build_saved(tail(raw_offs), cons(cons(gid, off), pairs), map_put(off_m, off, gid), (mask | al_wrap((1 << (gid & 63)))))

# Verify every reference to a saved-callee slot `[rbp+off]` is strictly its canonical save/restore and check for
# disqualifying instructions (`lea [rbp-...]`, `syscall`, `cpuid`, `xgetbv`, `jmp-r`); returns `(cons ok-p has-call-p)`.
def xa_be_x64_rcs_check(xs, cs_off_m, has_call):
    if (xs is None):
        return cons(True, has_call)
    else:
        ins = head(xs)
        op = head(ins)
        __xar_case_k = op
        if al_equal(__xar_case_k, 53) or al_equal(__xar_case_k, 60) or al_equal(__xar_case_k, 103) or al_equal(__xar_case_k, 104) or al_equal(__xar_case_k, 227) or al_equal(__xar_case_k, 228) or al_equal(__xar_case_k, 229) or al_equal(__xar_case_k, 230) or al_equal(__xar_case_k, 231) or al_equal(__xar_case_k, 232) or al_equal(__xar_case_k, 233) or al_equal(__xar_case_k, 234) or al_equal(__xar_case_k, 235) or al_equal(__xar_case_k, 236) or al_equal(__xar_case_k, 237):
            return cons(None, None)
        elif al_equal(__xar_case_k, 9) or al_equal(__xar_case_k, 59):
            return xa_be_x64_rcs_check(tail(xs), cs_off_m, True)
        elif al_equal(__xar_case_k, 3):
            if (al_num_eq(nth(1, ins), 5) and (nth(2, ins) in cs_off_m)):
                if al_num_eq(nth(3, ins), cs_off_m.get(nth(2, ins))):
                    return xa_be_x64_rcs_check(tail(xs), cs_off_m, has_call)
                else:
                    return cons(None, None)
            else:
                return xa_be_x64_rcs_check(tail(xs), cs_off_m, has_call)
        elif al_equal(__xar_case_k, 2):
            if (al_num_eq(nth(2, ins), 5) and (nth(3, ins) in cs_off_m)):
                if al_num_eq(nth(1, ins), cs_off_m.get(nth(3, ins))):
                    return xa_be_x64_rcs_check(tail(xs), cs_off_m, has_call)
                else:
                    return cons(None, None)
            else:
                return xa_be_x64_rcs_check(tail(xs), cs_off_m, has_call)
        elif al_equal(__xar_case_k, 14) or al_equal(__xar_case_k, 148):
            if (al_num_eq(nth(2, ins), 5) and ((nth(3, ins) if al_num_eq(op, 14) else nth(5, ins)) < 0)):
                return cons(None, None)
            else:
                return xa_be_x64_rcs_check(tail(xs), cs_off_m, has_call)
        elif al_equal(__xar_case_k, 38) or al_equal(__xar_case_k, 135) or al_equal(__xar_case_k, 143) or al_equal(__xar_case_k, 245) or al_equal(__xar_case_k, 261):
            if (al_num_eq(nth(2, ins), 5) and (nth(3, ins) in cs_off_m)):
                return cons(None, None)
            else:
                return xa_be_x64_rcs_check(tail(xs), cs_off_m, has_call)
        elif al_equal(__xar_case_k, 39) or al_equal(__xar_case_k, 136) or al_equal(__xar_case_k, 142) or al_equal(__xar_case_k, 144):
            if (al_num_eq(nth(1, ins), 5) and (nth(2, ins) in cs_off_m)):
                return cons(None, None)
            else:
                return xa_be_x64_rcs_check(tail(xs), cs_off_m, has_call)
        elif al_equal(__xar_case_k, 40) or al_equal(__xar_case_k, 42) or al_equal(__xar_case_k, 44) or al_equal(__xar_case_k, 187) or al_equal(__xar_case_k, 196) or al_equal(__xar_case_k, 197) or al_equal(__xar_case_k, 120) or al_equal(__xar_case_k, 246) or al_equal(__xar_case_k, 247):
            if al_num_eq(nth(2, ins), 5):
                return cons(None, None)
            else:
                return xa_be_x64_rcs_check(tail(xs), cs_off_m, has_call)
        elif al_equal(__xar_case_k, 41) or al_equal(__xar_case_k, 43) or al_equal(__xar_case_k, 45) or al_equal(__xar_case_k, 188) or al_equal(__xar_case_k, 190) or al_equal(__xar_case_k, 248) or al_equal(__xar_case_k, 72) or al_equal(__xar_case_k, 73) or al_equal(__xar_case_k, 74):
            if al_num_eq(nth(1, ins), 5):
                return cons(None, None)
            else:
                return xa_be_x64_rcs_check(tail(xs), cs_off_m, has_call)
        elif al_equal(__xar_case_k, 210):
            if (al_num_eq(nth(2, ins), 5) or al_num_eq(nth(3, ins), 5)):
                return cons(None, None)
            else:
                return xa_be_x64_rcs_check(tail(xs), cs_off_m, has_call)
        elif al_equal(__xar_case_k, 211):
            if (al_num_eq(nth(1, ins), 5) or al_num_eq(nth(2, ins), 5)):
                return cons(None, None)
            else:
                return xa_be_x64_rcs_check(tail(xs), cs_off_m, has_call)
        else:
            return xa_be_x64_rcs_check(tail(xs), cs_off_m, has_call)

# Strip canonical callee-saved saves/restores for slots in `off-m` from IR (used for interference analysis).
def xa_be_x64_rcs_mask_sr(xs, off_m, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        op = head(ins)
        if ((al_num_eq(op, 3) and al_num_eq(nth(1, ins), 5) and (nth(2, ins) in off_m)) or
            (al_num_eq(op, 2) and al_num_eq(nth(2, ins), 5) and (nth(3, ins) in off_m))):
            return xa_be_x64_rcs_mask_sr(tail(xs), off_m, acc)
        else:
            return xa_be_x64_rcs_mask_sr(tail(xs), off_m, cons(ins, acc))

# Return the 16-bit mask of GPRs written or implicitly clobbered by `ins` (65535 on unmodeled ops).
# Local jumps `(7|8 lbl)` with `lbl` in `lbl-to-bid` clobber nothing; external tailcalls clobber caller-saved regs.
def xa_be_x64_rcs_def_mask(ins, lbl_to_bid):
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, 0) or al_equal(__xar_case_k, 3) or al_equal(__xar_case_k, 5) or al_equal(__xar_case_k, 6) or al_equal(__xar_case_k, 10) or al_equal(__xar_case_k, 13) or al_equal(__xar_case_k, 17) or al_equal(__xar_case_k, 18) or al_equal(__xar_case_k, 20) or al_equal(__xar_case_k, 21) or al_equal(__xar_case_k, 22) or al_equal(__xar_case_k, 28) or al_equal(__xar_case_k, 263) or al_equal(__xar_case_k, 39) or al_equal(__xar_case_k, 41) or al_equal(__xar_case_k, 43) or al_equal(__xar_case_k, 45) or al_equal(__xar_case_k, 188) or al_equal(__xar_case_k, 190) or al_equal(__xar_case_k, 248) or al_equal(__xar_case_k, 51) or al_equal(__xar_case_k, 191) or al_equal(__xar_case_k, 71) or al_equal(__xar_case_k, 75) or al_equal(__xar_case_k, 186) or al_equal(__xar_case_k, 79) or al_equal(__xar_case_k, 81) or al_equal(__xar_case_k, 82) or al_equal(__xar_case_k, 83) or al_equal(__xar_case_k, 85) or al_equal(__xar_case_k, 86) or al_equal(__xar_case_k, 87) or al_equal(__xar_case_k, 88) or al_equal(__xar_case_k, 89) or al_equal(__xar_case_k, 90) or al_equal(__xar_case_k, 91) or al_equal(__xar_case_k, 92) or al_equal(__xar_case_k, 94) or al_equal(__xar_case_k, 95) or al_equal(__xar_case_k, 96) or al_equal(__xar_case_k, 97) or al_equal(__xar_case_k, 98) or al_equal(__xar_case_k, 99) or al_equal(__xar_case_k, 100) or al_equal(__xar_case_k, 101) or al_equal(__xar_case_k, 102) or al_equal(__xar_case_k, 105) or al_equal(__xar_case_k, 106) or al_equal(__xar_case_k, 107) or al_equal(__xar_case_k, 108) or al_equal(__xar_case_k, 109) or al_equal(__xar_case_k, 110) or al_equal(__xar_case_k, 111) or al_equal(__xar_case_k, 112) or al_equal(__xar_case_k, 113) or al_equal(__xar_case_k, 114) or al_equal(__xar_case_k, 115) or al_equal(__xar_case_k, 116) or al_equal(__xar_case_k, 117) or al_equal(__xar_case_k, 118) or al_equal(__xar_case_k, 119) or al_equal(__xar_case_k, 121) or al_equal(__xar_case_k, 122) or al_equal(__xar_case_k, 123) or al_equal(__xar_case_k, 124) or al_equal(__xar_case_k, 125) or al_equal(__xar_case_k, 126) or al_equal(__xar_case_k, 127) or al_equal(__xar_case_k, 128) or al_equal(__xar_case_k, 129) or al_equal(__xar_case_k, 130) or al_equal(__xar_case_k, 131) or al_equal(__xar_case_k, 133) or al_equal(__xar_case_k, 134) or al_equal(__xar_case_k, 136) or al_equal(__xar_case_k, 142) or al_equal(__xar_case_k, 144) or al_equal(__xar_case_k, 150) or al_equal(__xar_case_k, 151) or al_equal(__xar_case_k, 152) or al_equal(__xar_case_k, 153) or al_equal(__xar_case_k, 154) or al_equal(__xar_case_k, 155) or al_equal(__xar_case_k, 156) or al_equal(__xar_case_k, 157) or al_equal(__xar_case_k, 158) or al_equal(__xar_case_k, 159) or al_equal(__xar_case_k, 160) or al_equal(__xar_case_k, 161) or al_equal(__xar_case_k, 162) or al_equal(__xar_case_k, 164) or al_equal(__xar_case_k, 165) or al_equal(__xar_case_k, 166) or al_equal(__xar_case_k, 167) or al_equal(__xar_case_k, 168) or al_equal(__xar_case_k, 169) or al_equal(__xar_case_k, 170) or al_equal(__xar_case_k, 171) or al_equal(__xar_case_k, 172) or al_equal(__xar_case_k, 173) or al_equal(__xar_case_k, 174) or al_equal(__xar_case_k, 175) or al_equal(__xar_case_k, 176) or al_equal(__xar_case_k, 179) or al_equal(__xar_case_k, 180) or al_equal(__xar_case_k, 181) or al_equal(__xar_case_k, 184) or al_equal(__xar_case_k, 185) or al_equal(__xar_case_k, 192) or al_equal(__xar_case_k, 193) or al_equal(__xar_case_k, 194) or al_equal(__xar_case_k, 195) or al_equal(__xar_case_k, 196) or al_equal(__xar_case_k, 197) or al_equal(__xar_case_k, 198) or al_equal(__xar_case_k, 199) or al_equal(__xar_case_k, 200) or al_equal(__xar_case_k, 201) or al_equal(__xar_case_k, 202) or al_equal(__xar_case_k, 203) or al_equal(__xar_case_k, 204) or al_equal(__xar_case_k, 205) or al_equal(__xar_case_k, 206) or al_equal(__xar_case_k, 208) or al_equal(__xar_case_k, 209) or al_equal(__xar_case_k, 210) or al_equal(__xar_case_k, 211) or al_equal(__xar_case_k, 212) or al_equal(__xar_case_k, 213) or al_equal(__xar_case_k, 214) or al_equal(__xar_case_k, 215) or al_equal(__xar_case_k, 216) or al_equal(__xar_case_k, 217) or al_equal(__xar_case_k, 218) or al_equal(__xar_case_k, 219) or al_equal(__xar_case_k, 220) or al_equal(__xar_case_k, 221) or al_equal(__xar_case_k, 222) or al_equal(__xar_case_k, 223) or al_equal(__xar_case_k, 224) or al_equal(__xar_case_k, 225) or al_equal(__xar_case_k, 226) or al_equal(__xar_case_k, 262) or al_equal(__xar_case_k, 264) or al_equal(__xar_case_k, 265):
        return 0
    elif al_equal(__xar_case_k, 7) or al_equal(__xar_case_k, 8):
        if ((not (lbl_to_bid is None)) and (not (lbl_to_bid.get(nth(1, ins)) is None))):
            return 0
        else:
            return 4039
    elif al_equal(__xar_case_k, 9) or al_equal(__xar_case_k, 59):
        return 4039
    elif al_equal(__xar_case_k, 1) or al_equal(__xar_case_k, 2) or al_equal(__xar_case_k, 4) or al_equal(__xar_case_k, 11) or al_equal(__xar_case_k, 12) or al_equal(__xar_case_k, 14) or al_equal(__xar_case_k, 15) or al_equal(__xar_case_k, 16) or al_equal(__xar_case_k, 19) or al_equal(__xar_case_k, 23) or al_equal(__xar_case_k, 24) or al_equal(__xar_case_k, 25) or al_equal(__xar_case_k, 26) or al_equal(__xar_case_k, 27) or al_equal(__xar_case_k, 29) or al_equal(__xar_case_k, 30) or al_equal(__xar_case_k, 31) or al_equal(__xar_case_k, 32) or al_equal(__xar_case_k, 33) or al_equal(__xar_case_k, 34) or al_equal(__xar_case_k, 35) or al_equal(__xar_case_k, 36) or al_equal(__xar_case_k, 37) or al_equal(__xar_case_k, 38) or al_equal(__xar_case_k, 40) or al_equal(__xar_case_k, 42) or al_equal(__xar_case_k, 44) or al_equal(__xar_case_k, 187) or al_equal(__xar_case_k, 245) or al_equal(__xar_case_k, 246) or al_equal(__xar_case_k, 247) or al_equal(__xar_case_k, 56) or al_equal(__xar_case_k, 61) or al_equal(__xar_case_k, 62) or al_equal(__xar_case_k, 69) or al_equal(__xar_case_k, 70) or al_equal(__xar_case_k, 77) or al_equal(__xar_case_k, 78) or al_equal(__xar_case_k, 189) or al_equal(__xar_case_k, 80) or al_equal(__xar_case_k, 84) or al_equal(__xar_case_k, 93) or al_equal(__xar_case_k, 120) or al_equal(__xar_case_k, 132) or al_equal(__xar_case_k, 135) or al_equal(__xar_case_k, 137) or al_equal(__xar_case_k, 183) or al_equal(__xar_case_k, 138) or al_equal(__xar_case_k, 207) or al_equal(__xar_case_k, 139) or al_equal(__xar_case_k, 141) or al_equal(__xar_case_k, 143) or al_equal(__xar_case_k, 148) or al_equal(__xar_case_k, 163) or al_equal(__xar_case_k, 261):
        return al_wrap((1 << (nth(1, ins) & 63)))
    elif al_equal(__xar_case_k, 76) or al_equal(__xar_case_k, 140) or al_equal(__xar_case_k, 145):
        return al_wrap((1 << (nth(2, ins) & 63)))
    elif al_equal(__xar_case_k, 72) or al_equal(__xar_case_k, 73):
        return al_wrap((1 << (nth(3, ins) & 63)))
    elif al_equal(__xar_case_k, 74):
        return 1
    elif al_equal(__xar_case_k, 52):
        return 4
    elif al_equal(__xar_case_k, 54) or al_equal(__xar_case_k, 55):
        return 194
    elif al_equal(__xar_case_k, 243) or al_equal(__xar_case_k, 244):
        return 131
    elif al_equal(__xar_case_k, 57) or al_equal(__xar_case_k, 58) or al_equal(__xar_case_k, 67):
        return (2 | al_wrap((1 << (nth(1, ins) & 63))))
    elif al_equal(__xar_case_k, 63) or al_equal(__xar_case_k, 64) or al_equal(__xar_case_k, 65) or al_equal(__xar_case_k, 66) or al_equal(__xar_case_k, 238) or al_equal(__xar_case_k, 68):
        return 5
    else:
        return 65535

# Update interference bitmasks for every callee-saved GPR in `cs-list` at one instruction with `def-m`, `live`, `nlive`.
def xa_be_x64_rcs_upd_interf(cs_list, def_m, live, nlive, interf):
    if (cs_list is None):
        return interf
    else:
        cs = head(head(cs_list))
        csb = al_wrap((1 << (cs & 63)))
        touch = (
            al_bool((not al_num_eq((def_m & csb), 0))) or
            (al_bool((not al_num_eq((live & csb), 0))) or al_bool((not al_num_eq((nlive & csb), 0))))
        )
        return xa_be_x64_rcs_upd_interf(tail(cs_list), def_m, live, nlive, (
            (
                lambda cur:
                    map_put(interf, cs, ((0 if (cur is None) else cur) | ((def_m | (live | nlive)) & 65535)))
            )(interf.get(cs))
            if al_truthy(touch)
            else interf
        ))

# Walk one block's reversed instructions backward accumulating exact GPR interference for `cs-list`.
def xa_be_x64_rcs_interf_blk(rev_insts, live, cs_list, lbl_to_bid, live_in_m, call_arity_m, ret_mask, interf):
    if (rev_insts is None):
        return interf
    else:
        ins = head(rev_insts)
        rem = tail(rev_insts)
        if (al_num_eq(head(ins), 141) and
            pairp(rem) and
            al_num_eq(head(head(rem)), 140) and
            al_num_eq(nth(2, head(rem)), nth(1, ins))):
            r = nth(1, ins)
            db = al_wrap((1 << (r & 63)))
            nlive = ((live & (131071 ^ db)) | 65536)
            i1 = xa_be_x64_rcs_upd_interf(cs_list, db, live, nlive, interf)
            return xa_be_x64_rcs_interf_blk(tail(rem), nlive, cs_list, lbl_to_bid, live_in_m, call_arity_m, ret_mask, i1)
        else:
            nlive = xa_be_x64_lv_step(ins, live, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
            def_m = xa_be_x64_rcs_def_mask(ins, lbl_to_bid)
            i1 = xa_be_x64_rcs_upd_interf(cs_list, def_m, live, nlive, interf)
            return xa_be_x64_rcs_interf_blk(rem, nlive, cs_list, lbl_to_bid, live_in_m, call_arity_m, ret_mask, i1)

# Accumulate exact GPR interference across all blocks `0..nb-1`.
def xa_be_x64_rcs_interf_blks(blks, i, nb, cs_list, lbl_to_bid, live_in_m, call_arity_m, ret_mask, interf):
    if (i >= nb):
        return interf
    else:
        blk = al_vec_ref(blks, i)
        ft_p = al_at(blk, 3)
        ft_raw = (
            xa_be_x64_lv_get(live_in_m, al_wrap((i + 1)))
            if (al_truthy(ft_p) and (al_wrap((i + 1)) < nb))
            else None
        )
        live_out = (0 if (ft_raw is None) else ft_raw)
        i1 = xa_be_x64_rcs_interf_blk(al_at(blk, 2), live_out, cs_list, lbl_to_bid, live_in_m, call_arity_m, ret_mask, interf)
        return xa_be_x64_rcs_interf_blks(blks, al_wrap((i + 1)), nb, cs_list, lbl_to_bid, live_in_m, call_arity_m, ret_mask, i1)

# Greedily assign free caller-saved GPRs from `(10 0 1 2 6 7 8 9)` to non-interfering callee-saved GPRs in `cs-list`.
def xa_be_x64_rcs_assign(cs_list, interf, used_t, remap_m, drop_off_m):
    if (cs_list is None):
        return cons(remap_m, drop_off_m)
    else:
        p = head(cs_list)
        cs = head(p)
        off = tail(p)
        im0 = interf.get(cs)
        im = ((0 if (im0 is None) else im0) | used_t)
        t_reg = xa_be_x64_lv_pick_free_sc(-1, im, [10, 0, 1, 2, 6, 7, 8, 9])
        if (t_reg < 0):
            return xa_be_x64_rcs_assign(tail(cs_list), interf, used_t, remap_m, drop_off_m)
        else:
            return xa_be_x64_rcs_assign(tail(cs_list), interf, (used_t | al_wrap((1 << (t_reg & 63)))), map_put(remap_m, cs, t_reg), map_put(drop_off_m, off, cs))

# Lookup remapped GPR id for `r` in `remap-m`, returning `r` when unmapped.
def xa_be_x64_rcs_r(r, remap_m):
    h = remap_m.get(r)
    if (h is None):
        return r
    else:
        return h

# Substitute all GPR operands of `ins` according to `remap-m` (returns `'drop` on self-move `(1 r r)`).
def xa_be_x64_rcs_subst_ins(ins, remap_m):
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, 0) or al_equal(__xar_case_k, 5) or al_equal(__xar_case_k, 6) or al_equal(__xar_case_k, 7) or al_equal(__xar_case_k, 8) or al_equal(__xar_case_k, 9) or al_equal(__xar_case_k, 20) or al_equal(__xar_case_k, 21) or al_equal(__xar_case_k, 46) or al_equal(__xar_case_k, 47) or al_equal(__xar_case_k, 48) or al_equal(__xar_case_k, 49) or al_equal(__xar_case_k, 50) or al_equal(__xar_case_k, 51) or al_equal(__xar_case_k, 191) or al_equal(__xar_case_k, 52) or al_equal(__xar_case_k, 53) or al_equal(__xar_case_k, 54) or al_equal(__xar_case_k, 55) or al_equal(__xar_case_k, 243) or al_equal(__xar_case_k, 244) or al_equal(__xar_case_k, 68) or al_equal(__xar_case_k, 75) or al_equal(__xar_case_k, 186) or al_equal(__xar_case_k, 82) or al_equal(__xar_case_k, 83) or al_equal(__xar_case_k, 85) or al_equal(__xar_case_k, 86) or al_equal(__xar_case_k, 87) or al_equal(__xar_case_k, 88) or al_equal(__xar_case_k, 89) or al_equal(__xar_case_k, 90) or al_equal(__xar_case_k, 91) or al_equal(__xar_case_k, 94) or al_equal(__xar_case_k, 99) or al_equal(__xar_case_k, 100) or al_equal(__xar_case_k, 101) or al_equal(__xar_case_k, 102) or al_equal(__xar_case_k, 103) or al_equal(__xar_case_k, 104) or al_equal(__xar_case_k, 105) or al_equal(__xar_case_k, 108) or al_equal(__xar_case_k, 109) or al_equal(__xar_case_k, 110) or al_equal(__xar_case_k, 112) or al_equal(__xar_case_k, 113) or al_equal(__xar_case_k, 116) or al_equal(__xar_case_k, 117) or al_equal(__xar_case_k, 118) or al_equal(__xar_case_k, 119) or al_equal(__xar_case_k, 123) or al_equal(__xar_case_k, 124) or al_equal(__xar_case_k, 125) or al_equal(__xar_case_k, 129) or al_equal(__xar_case_k, 130) or al_equal(__xar_case_k, 131) or al_equal(__xar_case_k, 133) or al_equal(__xar_case_k, 150) or al_equal(__xar_case_k, 152) or al_equal(__xar_case_k, 153) or al_equal(__xar_case_k, 154) or al_equal(__xar_case_k, 155) or al_equal(__xar_case_k, 156) or al_equal(__xar_case_k, 157) or al_equal(__xar_case_k, 158) or al_equal(__xar_case_k, 159) or al_equal(__xar_case_k, 160) or al_equal(__xar_case_k, 161) or al_equal(__xar_case_k, 162) or al_equal(__xar_case_k, 164) or al_equal(__xar_case_k, 165) or al_equal(__xar_case_k, 166) or al_equal(__xar_case_k, 167) or al_equal(__xar_case_k, 168) or al_equal(__xar_case_k, 169) or al_equal(__xar_case_k, 170) or al_equal(__xar_case_k, 172) or al_equal(__xar_case_k, 173) or al_equal(__xar_case_k, 174) or al_equal(__xar_case_k, 175) or al_equal(__xar_case_k, 176) or al_equal(__xar_case_k, 179) or al_equal(__xar_case_k, 180) or al_equal(__xar_case_k, 181) or al_equal(__xar_case_k, 184) or al_equal(__xar_case_k, 185) or al_equal(__xar_case_k, 192) or al_equal(__xar_case_k, 193) or al_equal(__xar_case_k, 194) or al_equal(__xar_case_k, 195) or al_equal(__xar_case_k, 198) or al_equal(__xar_case_k, 199) or al_equal(__xar_case_k, 200) or al_equal(__xar_case_k, 201) or al_equal(__xar_case_k, 202) or al_equal(__xar_case_k, 203) or al_equal(__xar_case_k, 204) or al_equal(__xar_case_k, 205) or al_equal(__xar_case_k, 206) or al_equal(__xar_case_k, 208) or al_equal(__xar_case_k, 209) or al_equal(__xar_case_k, 212) or al_equal(__xar_case_k, 213) or al_equal(__xar_case_k, 214) or al_equal(__xar_case_k, 215) or al_equal(__xar_case_k, 216) or al_equal(__xar_case_k, 217) or al_equal(__xar_case_k, 218) or al_equal(__xar_case_k, 219) or al_equal(__xar_case_k, 220) or al_equal(__xar_case_k, 221) or al_equal(__xar_case_k, 222) or al_equal(__xar_case_k, 223) or al_equal(__xar_case_k, 224) or al_equal(__xar_case_k, 225) or al_equal(__xar_case_k, 226) or al_equal(__xar_case_k, 262) or al_equal(__xar_case_k, 264) or al_equal(__xar_case_k, 265):
        return ins
    elif al_equal(__xar_case_k, 1):
        d = xa_be_x64_rcs_r(nth(1, ins), remap_m)
        s = xa_be_x64_rcs_r(nth(2, ins), remap_m)
        if al_num_eq(d, s):
            return sym("drop")
        else:
            return [1, d, s]
    elif al_equal(__xar_case_k, 18) or al_equal(__xar_case_k, 19) or al_equal(__xar_case_k, 57) or al_equal(__xar_case_k, 58) or al_equal(__xar_case_k, 59) or al_equal(__xar_case_k, 60) or al_equal(__xar_case_k, 61) or al_equal(__xar_case_k, 62) or al_equal(__xar_case_k, 63) or al_equal(__xar_case_k, 64) or al_equal(__xar_case_k, 65) or al_equal(__xar_case_k, 66) or al_equal(__xar_case_k, 238) or al_equal(__xar_case_k, 67) or al_equal(__xar_case_k, 138) or al_equal(__xar_case_k, 207) or al_equal(__xar_case_k, 141):
        return [op, xa_be_x64_rcs_r(nth(1, ins), remap_m)]
    elif al_equal(__xar_case_k, 4) or al_equal(__xar_case_k, 10) or al_equal(__xar_case_k, 11) or al_equal(__xar_case_k, 12) or al_equal(__xar_case_k, 13) or al_equal(__xar_case_k, 15) or al_equal(__xar_case_k, 16) or al_equal(__xar_case_k, 31) or al_equal(__xar_case_k, 32) or al_equal(__xar_case_k, 33) or al_equal(__xar_case_k, 34) or al_equal(__xar_case_k, 35) or al_equal(__xar_case_k, 36) or al_equal(__xar_case_k, 70) or al_equal(__xar_case_k, 80) or al_equal(__xar_case_k, 84) or al_equal(__xar_case_k, 93) or al_equal(__xar_case_k, 132) or al_equal(__xar_case_k, 137) or al_equal(__xar_case_k, 183):
        return [op, xa_be_x64_rcs_r(nth(1, ins), remap_m), nth(2, ins)]
    elif al_equal(__xar_case_k, 17) or al_equal(__xar_case_k, 71) or al_equal(__xar_case_k, 79) or al_equal(__xar_case_k, 92):
        return [op, nth(1, ins), xa_be_x64_rcs_r(nth(2, ins), remap_m)]
    elif al_equal(__xar_case_k, 22) or al_equal(__xar_case_k, 23) or al_equal(__xar_case_k, 24) or al_equal(__xar_case_k, 25) or al_equal(__xar_case_k, 26) or al_equal(__xar_case_k, 27) or al_equal(__xar_case_k, 28) or al_equal(__xar_case_k, 263) or al_equal(__xar_case_k, 29) or al_equal(__xar_case_k, 30) or al_equal(__xar_case_k, 37) or al_equal(__xar_case_k, 56) or al_equal(__xar_case_k, 69) or al_equal(__xar_case_k, 78) or al_equal(__xar_case_k, 189) or al_equal(__xar_case_k, 139) or al_equal(__xar_case_k, 163):
        return [op, xa_be_x64_rcs_r(nth(1, ins), remap_m), xa_be_x64_rcs_r(nth(2, ins), remap_m)]
    elif al_equal(__xar_case_k, 2) or al_equal(__xar_case_k, 14) or al_equal(__xar_case_k, 38) or al_equal(__xar_case_k, 77) or al_equal(__xar_case_k, 135) or al_equal(__xar_case_k, 143) or al_equal(__xar_case_k, 245) or al_equal(__xar_case_k, 261):
        return [op, xa_be_x64_rcs_r(nth(1, ins), remap_m), xa_be_x64_rcs_r(nth(2, ins), remap_m), nth(3, ins)]
    elif al_equal(__xar_case_k, 3) or al_equal(__xar_case_k, 39) or al_equal(__xar_case_k, 72) or al_equal(__xar_case_k, 73) or al_equal(__xar_case_k, 74) or al_equal(__xar_case_k, 136) or al_equal(__xar_case_k, 144):
        return [op, xa_be_x64_rcs_r(nth(1, ins), remap_m), nth(2, ins), xa_be_x64_rcs_r(nth(3, ins), remap_m)]
    elif al_equal(__xar_case_k, 142):
        return [142, xa_be_x64_rcs_r(nth(1, ins), remap_m), nth(2, ins), nth(3, ins)]
    elif al_equal(__xar_case_k, 76):
        return [76, nth(1, ins), xa_be_x64_rcs_r(nth(2, ins), remap_m), xa_be_x64_rcs_r(nth(3, ins), remap_m)]
    elif al_equal(__xar_case_k, 140):
        return [140, nth(1, ins), xa_be_x64_rcs_r(nth(2, ins), remap_m)]
    elif al_equal(__xar_case_k, 145):
        return [145, nth(1, ins), xa_be_x64_rcs_r(nth(2, ins), remap_m), xa_be_x64_rcs_r(nth(3, ins), remap_m)]
    elif al_equal(__xar_case_k, 148):
        return [
            148,
            xa_be_x64_rcs_r(nth(1, ins), remap_m),
            xa_be_x64_rcs_r(nth(2, ins), remap_m),
            xa_be_x64_rcs_r(nth(3, ins), remap_m),
            nth(4, ins),
            nth(5, ins)
        ]
    elif al_equal(__xar_case_k, 40) or al_equal(__xar_case_k, 42) or al_equal(__xar_case_k, 44) or al_equal(__xar_case_k, 187) or al_equal(__xar_case_k, 120) or al_equal(__xar_case_k, 246) or al_equal(__xar_case_k, 247):
        t4 = tail(tail(tail(tail(ins))))
        if pairp(t4):
            return [
                op,
                xa_be_x64_rcs_r(nth(1, ins), remap_m),
                xa_be_x64_rcs_r(nth(2, ins), remap_m),
                xa_be_x64_rcs_r(nth(3, ins), remap_m),
                head(t4)
            ]
        else:
            return [
                op,
                xa_be_x64_rcs_r(nth(1, ins), remap_m),
                xa_be_x64_rcs_r(nth(2, ins), remap_m),
                xa_be_x64_rcs_r(nth(3, ins), remap_m)
            ]
    elif al_equal(__xar_case_k, 41) or al_equal(__xar_case_k, 43) or al_equal(__xar_case_k, 45) or al_equal(__xar_case_k, 188) or al_equal(__xar_case_k, 248):
        t4 = tail(tail(tail(tail(ins))))
        if pairp(t4):
            return [
                op,
                xa_be_x64_rcs_r(nth(1, ins), remap_m),
                xa_be_x64_rcs_r(nth(2, ins), remap_m),
                xa_be_x64_rcs_r(nth(3, ins), remap_m),
                head(t4)
            ]
        else:
            return [
                op,
                xa_be_x64_rcs_r(nth(1, ins), remap_m),
                xa_be_x64_rcs_r(nth(2, ins), remap_m),
                xa_be_x64_rcs_r(nth(3, ins), remap_m)
            ]
    elif al_equal(__xar_case_k, 81) or al_equal(__xar_case_k, 95) or al_equal(__xar_case_k, 97) or al_equal(__xar_case_k, 106) or al_equal(__xar_case_k, 111) or al_equal(__xar_case_k, 114) or al_equal(__xar_case_k, 121) or al_equal(__xar_case_k, 126) or al_equal(__xar_case_k, 127) or al_equal(__xar_case_k, 134) or al_equal(__xar_case_k, 171):
        return [op, nth(1, ins), xa_be_x64_rcs_r(nth(2, ins), remap_m), nth(3, ins)]
    elif al_equal(__xar_case_k, 196) or al_equal(__xar_case_k, 197):
        return [
            op,
            nth(1, ins),
            xa_be_x64_rcs_r(nth(2, ins), remap_m),
            xa_be_x64_rcs_r(nth(3, ins), remap_m),
            nth(4, ins),
            nth(5, ins)
        ]
    elif al_equal(__xar_case_k, 210):
        return [
            op,
            nth(1, ins),
            xa_be_x64_rcs_r(nth(2, ins), remap_m),
            xa_be_x64_rcs_r(nth(3, ins), remap_m),
            nth(4, ins),
            nth(5, ins),
            nth(6, ins)
        ]
    elif al_equal(__xar_case_k, 211):
        return [
            op,
            xa_be_x64_rcs_r(nth(1, ins), remap_m),
            xa_be_x64_rcs_r(nth(2, ins), remap_m),
            nth(3, ins),
            nth(4, ins),
            nth(5, ins),
            nth(6, ins)
        ]
    elif al_equal(__xar_case_k, 96) or al_equal(__xar_case_k, 98) or al_equal(__xar_case_k, 107) or al_equal(__xar_case_k, 115) or al_equal(__xar_case_k, 122) or al_equal(__xar_case_k, 128) or al_equal(__xar_case_k, 151):
        return [op, xa_be_x64_rcs_r(nth(1, ins), remap_m), nth(2, ins), nth(3, ins)]
    elif al_equal(__xar_case_k, 190):
        return [
            190,
            xa_be_x64_rcs_r(nth(1, ins), remap_m),
            xa_be_x64_rcs_r(nth(2, ins), remap_m),
            xa_be_x64_rcs_r(nth(3, ins), remap_m),
            nth(4, ins),
            nth(5, ins)
        ]
    else:
        return ins

# Rewrite IR applying `remap-m` and dropping saves/restores for slots in `drop-off-m`.
def xa_be_x64_rcs_rewrite(xs, remap_m, drop_off_m, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        op = head(ins)
        if ((al_num_eq(op, 3) and al_num_eq(nth(1, ins), 5) and (nth(2, ins) in drop_off_m)) or
            (al_num_eq(op, 2) and al_num_eq(nth(2, ins), 5) and (nth(3, ins) in drop_off_m))):
            return xa_be_x64_rcs_rewrite(tail(xs), remap_m, drop_off_m, acc)
        else:
            rw = xa_be_x64_rcs_subst_ins(ins, remap_m)
            return xa_be_x64_rcs_rewrite(tail(xs), remap_m, drop_off_m, (acc if al_eq(rw, sym("drop")) else cons(rw, acc)))

# Check whether an uncounted leaf IR list uses `rbp` (5) or `rsp` (4) ONLY in canonical frame setup/teardown
# and the entry stack guard `(22 4 11)`.
def xa_be_x64_rcs_can_strip_frame_p(xs, seen_pro):
    if (xs is None):
        return seen_pro
    else:
        ins = head(xs)
        op = head(ins)
        if ((not al_truthy(seen_pro)) and al_truthy(xa_be_x64_tier2_in_p(xs))):
            return None
        elif al_equal(ins, [22, 4, 11]):
            return xa_be_x64_rcs_can_strip_frame_p(tail(xs), seen_pro)
        elif ((not al_truthy(seen_pro)) and
            al_equal(ins, [18, 5]) and
            pairp(tail(xs)) and
            al_equal(nth(1, xs), [1, 5, 4]) and
            pairp(tail(tail(xs))) and
            al_equal(nth(2, xs), [20, 0])):
            after3 = tail(tail(tail(xs)))
            if (pairp(after3) and al_num_eq(head(head(after3)), 12) and al_num_eq(nth(1, head(after3)), 4)):
                return xa_be_x64_rcs_can_strip_frame_p(tail(after3), True)
            else:
                return xa_be_x64_rcs_can_strip_frame_p(after3, True)
        elif (al_truthy(seen_pro) and
            al_equal(ins, [1, 4, 5]) and
            pairp(tail(xs)) and
            al_equal(nth(1, xs), [19, 5])):
            return xa_be_x64_rcs_can_strip_frame_p(tail(tail(xs)), True)
        else:
            u = xa_be_x64_lv_sc_rw_mask(ins, 0)
            if (al_num_eq(op, 0) or
                al_num_eq(op, 5) or
                al_num_eq(op, 6) or
                al_num_eq(op, 7) or
                al_num_eq(op, 8) or
                al_num_eq(op, 21) or
                al_num_eq(op, 51) or
                al_num_eq(op, 191) or
                al_num_eq(op, 52) or
                al_num_eq(op, 54) or
                al_num_eq(op, 55) or
                al_num_eq(op, 243) or
                al_num_eq(op, 244) or
                al_num_eq(op, 68) or
                al_num_eq(op, 75) or
                al_num_eq(op, 186) or
                al_num_eq(op, 82) or
                al_num_eq(op, 83) or
                al_num_eq(op, 85) or
                al_num_eq(op, 86) or
                al_num_eq(op, 87) or
                al_num_eq(op, 88) or
                al_num_eq(op, 89) or
                al_num_eq(op, 90) or
                al_num_eq(op, 91) or
                al_num_eq(op, 94) or
                al_num_eq(op, 99) or
                al_num_eq(op, 100) or
                al_num_eq(op, 101) or
                al_num_eq(op, 102) or
                al_num_eq(op, 116) or
                al_num_eq(op, 117) or
                al_num_eq(op, 118) or
                al_num_eq(op, 119) or
                al_num_eq(op, 152) or
                al_num_eq(op, 168) or
                al_num_eq(op, 179) or
                al_num_eq(op, 180) or
                al_num_eq(op, 181) or
                al_num_eq(op, 184) or
                al_num_eq(op, 185) or
                al_num_eq(op, 192) or
                al_num_eq(op, 193) or
                al_num_eq(op, 194) or
                al_num_eq(op, 195) or
                ((op >= 198) and (op <= 206)) or
                al_num_eq(op, 208) or
                al_num_eq(op, 209) or
                ((op >= 212) and (op <= 226)) or
                al_num_eq(op, 262) or
                al_num_eq(op, 264) or
                al_num_eq(op, 265)):
                return xa_be_x64_rcs_can_strip_frame_p(tail(xs), seen_pro)
            elif (al_num_eq(op, 57) or
                al_num_eq(op, 58) or
                al_num_eq(op, 63) or
                al_num_eq(op, 64) or
                al_num_eq(op, 65) or
                al_num_eq(op, 66) or
                al_num_eq(op, 238) or
                al_num_eq(op, 67) or
                al_num_eq(op, 80) or
                al_num_eq(op, 84) or
                al_num_eq(op, 93) or
                al_num_eq(op, 96) or
                al_num_eq(op, 98) or
                al_num_eq(op, 115) or
                al_num_eq(op, 137) or
                al_num_eq(op, 183) or
                al_num_eq(op, 138) or
                al_num_eq(op, 207) or
                al_num_eq(op, 151)):
                if (al_num_eq(nth(1, ins), 4) or al_num_eq(nth(1, ins), 5)):
                    return None
                else:
                    return xa_be_x64_rcs_can_strip_frame_p(tail(xs), seen_pro)
            elif (al_num_eq(op, 79) or
                al_num_eq(op, 81) or
                al_num_eq(op, 92) or
                al_num_eq(op, 95) or
                al_num_eq(op, 97) or
                al_num_eq(op, 114)):
                if (al_num_eq(nth(2, ins), 4) or al_num_eq(nth(2, ins), 5)):
                    return None
                else:
                    return xa_be_x64_rcs_can_strip_frame_p(tail(xs), seen_pro)
            elif (al_num_eq(op, 69) or al_num_eq(op, 78) or al_num_eq(op, 189) or al_num_eq(op, 139)):
                if (al_num_eq(nth(1, ins), 4) or
                    al_num_eq(nth(1, ins), 5) or
                    al_num_eq(nth(2, ins), 4) or
                    al_num_eq(nth(2, ins), 5)):
                    return None
                else:
                    return xa_be_x64_rcs_can_strip_frame_p(tail(xs), seen_pro)
            elif ((u >= 0) and al_num_eq((u & 48), 0)):
                return xa_be_x64_rcs_can_strip_frame_p(tail(xs), seen_pro)
            else:
                return None

# Strip canonical uncounted frame setup `(18 5) (1 5 4) (20 0) [(12 4 N)]` and epilogues `(1 4 5) (19 5)`.
def xa_be_x64_rcs_strip_frame(xs, seen_pro, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        if ((not al_truthy(seen_pro)) and
            al_equal(ins, [18, 5]) and
            pairp(tail(xs)) and
            al_equal(nth(1, xs), [1, 5, 4]) and
            pairp(tail(tail(xs))) and
            al_equal(nth(2, xs), [20, 0])):
            after3 = tail(tail(tail(xs)))
            if (pairp(after3) and al_num_eq(head(head(after3)), 12) and al_num_eq(nth(1, head(after3)), 4)):
                return xa_be_x64_rcs_strip_frame(tail(after3), True, acc)
            else:
                return xa_be_x64_rcs_strip_frame(after3, True, acc)
        elif (al_truthy(seen_pro) and
            al_equal(ins, [1, 4, 5]) and
            pairp(tail(xs)) and
            al_equal(nth(1, xs), [19, 5])):
            return xa_be_x64_rcs_strip_frame(tail(tail(xs)), True, acc)
        else:
            return xa_be_x64_rcs_strip_frame(tail(xs), seen_pro, cons(ins, acc))

# Mark any callee-saved GPR unexpectedly live at function entry as non-remappable (65535).
def xa_be_x64_rcs_ban_entry_live(cs_list, entry_in, interf):
    if (cs_list is None):
        return interf
    else:
        cs = head(head(cs_list))
        return xa_be_x64_rcs_ban_entry_live(tail(cs_list), entry_in, (
            map_put(interf, cs, 65535)
            if (not al_num_eq((entry_in & al_wrap((1 << (cs & 63)))), 0))
            else interf
        ))

# Filter `saved-raw-offs` down to entries whose save slot was not dropped by `drop-off-m`.
# local
def xa_be_x64_rcs_kept_raw_offs(pairs, drop_off_m, acc):
    if (pairs is None):
        return reverse(acc)
    else:
        p = head(pairs)
        return xa_be_x64_rcs_kept_raw_offs(tail(pairs), drop_off_m, (acc if (tail(p) in drop_off_m) else cons(p, acc)))

# Replace the uncounted prologue's `(20 old-hdr)` immediately after `(18 5) (1 5 4)` with `(20 new-hdr)`.
# local
def xa_be_x64_rcs_patch_hdr(xs, old_hdr, new_hdr, acc):
    if (xs is None):
        return reverse(acc)
    elif (al_equal(head(xs), [18, 5]) and
        pairp(tail(xs)) and
        al_equal(nth(1, xs), [1, 5, 4]) and
        pairp(tail(tail(xs))) and
        al_equal(nth(2, xs), [20, old_hdr])):
        return xa_rev_prepend(cons([20, new_hdr], cons([1, 5, 4], cons([18, 5], acc))), tail(tail(tail(xs))))
    else:
        return xa_be_x64_rcs_patch_hdr(tail(xs), old_hdr, new_hdr, cons(head(xs), acc))

# Post-liveness callee-saved register remapper for uncounted framed functions: uses exact 17-bit interference (with
# explicit `mv-ret-p` keeping `rdx`/`rcx`/`r8` live at `ret` for `raw-mv` and multi-return `no-tc` functions) to remap
# callee-saved GPRs into free caller-saved GPRs, drops their saves/restores (updating any no-heap-regs header tag),
# and recovers a 100% frameless leaf whenever all callee-saved regs, calls, and frame accesses vanish.
def xa_be_x64_remap_callee_saved_ex(ir0, fr, clo_self_vids, has_fp_get_p, call_arity_m, mv_ret_p):
    if ((ir0 is None) or
        al_truthy(xa_be_x64_fr_frameless_p(fr)) or
        al_truthy(xa_be_x64_fr_counted_p(fr)) or
        (not (xa_be_x64_fr_prof_fid(fr) is None)) or
        al_truthy(xa_be_x64_fr_has_simd(fr)) or
        (xa_be_x64_fr_alloca_base(fr) < 0) or
        al_truthy(has_fp_get_p)):
        return ir0
    elif (xa_be_x64_fr_saved_raw_offs(fr) is None):
        ir = xa_be_x64_tc_ovf_leaf_fwd(ir0)
        if al_truthy(xa_be_x64_rcs_can_strip_frame_p(ir, None)):
            return xa_be_x64_rcs_strip_frame(ir, None, None)
        else:
            return ir
    else:
        ir = xa_be_x64_tc_ovf_leaf_fwd(ir0)
        sraw = xa_be_x64_fr_saved_raw_offs(fr)
        sb = xa_be_x64_rcs_build_saved(sraw, None, {}, 0)
        cs_list = nth(0, sb)
        cs_off_m = nth(1, sb)
        cs_mask = nth(2, sb)
        chk = xa_be_x64_rcs_check(ir, cs_off_m, None)
        if (not al_truthy(head(chk))):
            return ir
        else:
            has_call = tail(chk)
            ir_m = xa_be_x64_rcs_mask_sr(ir, cs_off_m, None)
            sp = xa_be_x64_lv_split(ir_m, None, None, 0, None, None, None, mv_ret_p, None, {})
            blks_raw = nth(0, sp)
            lbl_to_bid = nth(1, sp)
            ret_mask = ((61759 if al_truthy(nth(2, sp)) else 61497) & (131071 ^ cs_mask))
            if (blks_raw is None):
                return ir
            else:
                blks = xa_be_x64_lv_prep_blks(blks_raw, lbl_to_bid, call_arity_m, ret_mask, None)
                nb = al_len(blks)
                live_in_m = xa_be_x64_lv_solve(blks, nb)
                if (live_in_m is None):
                    return ir
                else:
                    entry_in0 = xa_be_x64_lv_get(live_in_m, 0)
                    entry_in = ((0 if (entry_in0 is None) else entry_in0) | (1024 if pairp(clo_self_vids) else 0))
                    init_interf = xa_be_x64_rcs_ban_entry_live(cs_list, entry_in, {})
                    i0 = xa_be_x64_rcs_interf_blks(blks, 0, nb, cs_list, lbl_to_bid, live_in_m, call_arity_m, ret_mask, init_interf)
                    asgn = xa_be_x64_rcs_assign(cs_list, i0, (1024 if pairp(clo_self_vids) else 0), {}, {})
                    remap_m = head(asgn)
                    drop_off_m = tail(asgn)
                    if al_num_eq(al_len(remap_m), 0):
                        return ir
                    else:
                        ir_rw0 = xa_be_x64_rcs_rewrite(ir, remap_m, drop_off_m, None)
                        old_hdr = xa_be_x64_nhr_hdr_tag(sraw)
                        new_hdr = (
                            0
                            if al_num_eq(old_hdr, 0)
                            else xa_be_x64_nhr_hdr_tag(xa_be_x64_rcs_kept_raw_offs(sraw, drop_off_m, None))
                        )
                        ir_rw = (
                            ir_rw0
                            if al_num_eq(old_hdr, new_hdr)
                            else xa_be_x64_rcs_patch_hdr(ir_rw0, old_hdr, new_hdr, None)
                        )
                        if ((not al_truthy(has_call)) and
                            al_num_eq(al_len(drop_off_m), xa_list_len(cs_list)) and
                            al_truthy(xa_be_x64_rcs_can_strip_frame_p(ir_rw, None))):
                            return xa_be_x64_rcs_strip_frame(ir_rw, None, None)
                        else:
                            return ir_rw

# Backwards-compatible 5-argument callee-saved remapper entry point (`mv-ret-p` inferred from TC ops only).
def xa_be_x64_remap_callee_saved(ir, fr, clo_self_vids, has_fp_get_p, call_arity_m):
    return xa_be_x64_remap_callee_saved_ex(ir, fr, clo_self_vids, has_fp_get_p, call_arity_m, None)

# Return `(cons rmask wmask)` of GPRs read/written by a pure/load/cmp instruction allowed in shrink-wrap hoisted
# prefixes or clean early-exit bodies, or nil on disallowed ops (calls, stores, push/pop, branches, or unmodeled ops).
def xa_be_x64_sw_pure_info(ins, allow_gsi_p):
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, 1):
        return cons(al_wrap((1 << (nth(2, ins) & 63))), al_wrap((1 << (nth(1, ins) & 63))))
    elif al_equal(__xar_case_k, 4) or al_equal(__xar_case_k, 15) or al_equal(__xar_case_k, 16) or al_equal(__xar_case_k, 70):
        return cons(0, al_wrap((1 << (nth(1, ins) & 63))))
    elif al_equal(__xar_case_k, 10) or al_equal(__xar_case_k, 13):
        return cons(al_wrap((1 << (nth(1, ins) & 63))), 0)
    elif al_equal(__xar_case_k, 22) or al_equal(__xar_case_k, 28) or al_equal(__xar_case_k, 263):
        return cons((al_wrap((1 << (nth(1, ins) & 63))) | al_wrap((1 << (nth(2, ins) & 63)))), 0)
    elif al_equal(__xar_case_k, 11) or al_equal(__xar_case_k, 12) or al_equal(__xar_case_k, 31) or al_equal(__xar_case_k, 32) or al_equal(__xar_case_k, 33) or al_equal(__xar_case_k, 34) or al_equal(__xar_case_k, 35) or al_equal(__xar_case_k, 36) or al_equal(__xar_case_k, 61) or al_equal(__xar_case_k, 62) or al_equal(__xar_case_k, 137) or al_equal(__xar_case_k, 183) or al_equal(__xar_case_k, 138) or al_equal(__xar_case_k, 207) or al_equal(__xar_case_k, 141):
        b = al_wrap((1 << (nth(1, ins) & 63)))
        return cons(b, b)
    elif al_equal(__xar_case_k, 23) or al_equal(__xar_case_k, 24) or al_equal(__xar_case_k, 25) or al_equal(__xar_case_k, 26) or al_equal(__xar_case_k, 37):
        db = al_wrap((1 << (nth(1, ins) & 63)))
        return cons((db | al_wrap((1 << (nth(2, ins) & 63)))), db)
    elif al_equal(__xar_case_k, 27) or al_equal(__xar_case_k, 163):
        d = nth(1, ins)
        s = nth(2, ins)
        if al_num_eq(d, s):
            return cons(0, al_wrap((1 << (d & 63))))
        else:
            return cons((al_wrap((1 << (d & 63))) | al_wrap((1 << (s & 63)))), al_wrap((1 << (d & 63))))
    elif al_equal(__xar_case_k, 56) or al_equal(__xar_case_k, 69) or al_equal(__xar_case_k, 77) or al_equal(__xar_case_k, 78) or al_equal(__xar_case_k, 189) or al_equal(__xar_case_k, 139):
        return cons(al_wrap((1 << (nth(2, ins) & 63))), al_wrap((1 << (nth(1, ins) & 63))))
    elif al_equal(__xar_case_k, 2) or al_equal(__xar_case_k, 14) or al_equal(__xar_case_k, 38) or al_equal(__xar_case_k, 135) or al_equal(__xar_case_k, 143) or al_equal(__xar_case_k, 245) or al_equal(__xar_case_k, 261):
        return cons(al_wrap((1 << (nth(2, ins) & 63))), al_wrap((1 << (nth(1, ins) & 63))))
    elif al_equal(__xar_case_k, 40) or al_equal(__xar_case_k, 42) or al_equal(__xar_case_k, 44) or al_equal(__xar_case_k, 187) or al_equal(__xar_case_k, 120) or al_equal(__xar_case_k, 148) or al_equal(__xar_case_k, 246) or al_equal(__xar_case_k, 247):
        return cons(
            (al_wrap((1 << (nth(2, ins) & 63))) | al_wrap((1 << (nth(3, ins) & 63)))),
            al_wrap((1 << (nth(1, ins) & 63)))
        )
    elif al_equal(__xar_case_k, 76):
        db = al_wrap((1 << (nth(2, ins) & 63)))
        return cons((db | al_wrap((1 << (nth(3, ins) & 63)))), db)
    elif al_equal(__xar_case_k, 140):
        b = al_wrap((1 << (nth(2, ins) & 63)))
        return cons(b, b)
    elif al_equal(__xar_case_k, 145):
        return cons(al_wrap((1 << (nth(3, ins) & 63))), al_wrap((1 << (nth(2, ins) & 63))))
    elif al_equal(__xar_case_k, 150):
        if al_truthy(allow_gsi_p):
            return cons(0, 0)
        else:
            return None
    else:
        return None

# Return the bitmask of GPRs read or written by a pure/load/cmp instruction allowed in shrink-wrap hoisted prefixes
# or clean early-exit bodies (returns -1 on disallowed ops such as calls, stores, push/pop, or branches).
def xa_be_x64_sw_pure_rw(ins, allow_gsi_p):
    pi = xa_be_x64_sw_pure_info(ins, allow_gsi_p)
    if (pi is None):
        return -1
    else:
        return (head(pi) | tail(pi))

# True when `r` is a callee-saved GPR (`rbx`=3, `r12`=12, `r13`=13, `r14`=14, `r15`=15) eligible for entry-copy sinking.
def xa_be_x64_sw_cs_reg_p(r):
    return (
        al_bool(al_num_eq(r, 3)) or
        (
            al_bool(al_num_eq(r, 12)) or
            (al_bool(al_num_eq(r, 13)) or (al_bool(al_num_eq(r, 14)) or al_bool(al_num_eq(r, 15))))
        )
    )

# True when `r` is a caller-saved GPR (`rax,rcx,rdx,rsi,rdi,r8,r9,r10`, never `rsp`/`rbp`/`r11`/`r12`/`r13`) safe as
# a sunk entry-copy source (none has low 3 bits == 4, so SIB substitution is always legal).
def xa_be_x64_sw_caller_src_p(r):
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

# Verify every callee-saved GPR in `{3, 12, 13, 14, 15}` read by `rmask` has an active entry copy in `cs-copy-m`.
def xa_be_x64_sw_cs_reads_ok_p(rmask, cs_copy_m):
    return (
        (al_bool(al_num_eq((rmask & 8), 0)) or al_bool((3 in cs_copy_m))) and
        (
            (al_bool(al_num_eq((rmask & 4096), 0)) or al_bool((12 in cs_copy_m))) and
            (
                (al_bool(al_num_eq((rmask & 8192), 0)) or al_bool((13 in cs_copy_m))) and
                (
                    (al_bool(al_num_eq((rmask & 16384), 0)) or al_bool((14 in cs_copy_m))) and
                    (al_bool(al_num_eq((rmask & 32768), 0)) or al_bool((15 in cs_copy_m)))
                )
            )
        )
    )

# Verify no callee-saved GPR read by `rmask` maps via `cs-copy-m` to a source register already overwritten in `written`.
def xa_be_x64_sw_cs_srcs_unclob_p(rmask, cs_copy_m, written):
    return (
        (
            al_bool(al_num_eq((rmask & 8), 0)) or
            al_bool(al_num_eq((written & al_wrap((1 << (cs_copy_m.get(3) & 63)))), 0))
        ) and
        (
            (
                al_bool(al_num_eq((rmask & 4096), 0)) or
                al_bool(al_num_eq((written & al_wrap((1 << (cs_copy_m.get(12) & 63)))), 0))
            ) and
            (
                (
                    al_bool(al_num_eq((rmask & 8192), 0)) or
                    al_bool(al_num_eq((written & al_wrap((1 << (cs_copy_m.get(13) & 63)))), 0))
                ) and
                (
                    (
                        al_bool(al_num_eq((rmask & 16384), 0)) or
                        al_bool(al_num_eq((written & al_wrap((1 << (cs_copy_m.get(14) & 63)))), 0))
                    ) and
                    (
                        al_bool(al_num_eq((rmask & 32768), 0)) or
                        al_bool(al_num_eq((written & al_wrap((1 << (cs_copy_m.get(15) & 63)))), 0))
                    )
                )
            )
        )
    )

# Forward-substitute `cs-copy-m` into a straight-line pure body, checking `forbid-wm` and source clobbers;
# returns `(list t rewritten-body written-mask)` or `(list nil nil 0)`.
def xa_be_x64_sw_subst_body(body, cs_copy_m, written, forbid_wm, allow_gsi_p, acc):
    if (body is None):
        return [True, reverse(acc), written]
    else:
        ins = head(body)
        pi = xa_be_x64_sw_pure_info(ins, allow_gsi_p)
        if (pi is None):
            return [None, None, 0]
        else:
            rm = head(pi)
            wm = tail(pi)
            if ((not al_num_eq((rm & 48), 0)) or
                (not al_num_eq((wm & forbid_wm), 0)) or
                (not al_truthy(xa_be_x64_sw_cs_reads_ok_p(rm, cs_copy_m))) or
                (not al_truthy(xa_be_x64_sw_cs_srcs_unclob_p(rm, cs_copy_m, written)))):
                return [None, None, 0]
            else:
                rw = (ins if al_num_eq(al_len(cs_copy_m), 0) else xa_be_x64_rcs_subst_ins(ins, cs_copy_m))
                if al_eq(rw, sym("drop")):
                    return xa_be_x64_sw_subst_body(tail(body), cs_copy_m, written, forbid_wm, allow_gsi_p, acc)
                else:
                    return xa_be_x64_sw_subst_body(tail(body), cs_copy_m, (written | wm), forbid_wm, allow_gsi_p, cons(rw, acc))

# Index the first occurrence of each local label for split-exit checks. IR tails are shared, not copied.
# local
def xa_be_x64_sw_local_tails(xs, m):
    if (xs is None):
        return m
    else:
        ins = head(xs)
        if (al_num_eq(head(ins), 0) and al_truthy(xa_be_x64_peep_local_lbl_p(nth(1, ins)))):
            lbl = nth(1, ins)
            return xa_be_x64_sw_local_tails(tail(xs), (m if (lbl in m) else map_put(m, lbl, tail(xs))))
        else:
            return xa_be_x64_sw_local_tails(tail(xs), m)

# Split a framed function IR into `(list pre-pro pro-rev rest spill-reg-mask)` for early-exit shrink-wrapping,
# absorbing up to 2 initial entry-param spills `(3 5 off caller-reg)` right after the prologue; returns nil on mismatch.
def xa_be_x64_sw_split_pro(xs, phase, pre_acc, pro_acc, nsp, spill_m):
    if (xs is None):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        __xar_case_k = phase
        if al_equal(__xar_case_k, 0):
            if (al_num_eq(op, 0) or
                al_equal(ins, [70, 11, 504]) or
                al_equal(ins, [22, 4, 11]) or
                al_equal(ins, [5, "be", "rt_sb_stack_err"])):
                return xa_be_x64_sw_split_pro(tail(xs), 0, cons(ins, pre_acc), pro_acc, nsp, spill_m)
            elif al_equal(ins, [18, 5]):
                return xa_be_x64_sw_split_pro(tail(xs), 1, pre_acc, cons(ins, pro_acc), nsp, spill_m)
            else:
                return None
        elif al_equal(__xar_case_k, 1):
            if al_equal(ins, [1, 5, 4]):
                return xa_be_x64_sw_split_pro(tail(xs), 2, pre_acc, cons(ins, pro_acc), nsp, spill_m)
            else:
                return None
        elif al_equal(__xar_case_k, 2):
            if (al_num_eq(op, 20) and numberp(nth(1, ins))):
                return xa_be_x64_sw_split_pro(tail(xs), 3, pre_acc, cons(ins, pro_acc), nsp, spill_m)
            else:
                return None
        elif al_equal(__xar_case_k, 3):
            if ((al_num_eq(op, 18) and
                    al_truthy((
                        lambda r:
                            (al_bool(al_num_eq(r, 3)) or (al_bool(al_num_eq(r, 14)) or al_bool(al_num_eq(r, 15))))
                    )(nth(1, ins)))) or
                al_equal(ins, [20, 7])):
                return xa_be_x64_sw_split_pro(tail(xs), 3, pre_acc, cons(ins, pro_acc), nsp, spill_m)
            elif (al_num_eq(op, 12) and al_num_eq(nth(1, ins), 4)):
                return xa_be_x64_sw_split_pro(tail(xs), 4, pre_acc, cons(ins, pro_acc), nsp, spill_m)
            else:
                return xa_be_x64_sw_split_pro(xs, 4, pre_acc, pro_acc, nsp, spill_m)
        elif al_equal(__xar_case_k, 4):
            if (al_num_eq(op, 3) and
                al_num_eq(nth(1, ins), 5) and
                (nth(2, ins) < -8) and
                al_truthy(xa_be_x64_sw_cs_reg_p(nth(3, ins)))):
                return xa_be_x64_sw_split_pro(tail(xs), 4, pre_acc, cons(ins, pro_acc), nsp, spill_m)
            elif (al_num_eq(op, 142) and
                al_num_eq(nth(1, ins), 5) and
                (nth(2, ins) < -8) and
                al_equal(nth(3, ins), 7)):
                return xa_be_x64_sw_split_pro(tail(xs), 4, pre_acc, cons(ins, pro_acc), nsp, spill_m)
            else:
                return xa_be_x64_sw_split_pro(xs, 5, pre_acc, pro_acc, nsp, spill_m)
        elif al_equal(__xar_case_k, 5):
            if ((nsp < 2) and
                al_num_eq(op, 3) and
                al_num_eq(nth(1, ins), 5) and
                (nth(2, ins) < -8) and
                al_truthy((
                    lambda r:
                        (
                            al_bool(al_num_eq(r, 0)) or
                            (
                                al_bool(al_num_eq(r, 1)) or
                                (
                                    al_bool(al_num_eq(r, 2)) or
                                    (
                                        al_bool(al_num_eq(r, 6)) or
                                        (al_bool(al_num_eq(r, 7)) or (al_bool(al_num_eq(r, 8)) or al_bool(al_num_eq(r, 9))))
                                    )
                                )
                            )
                        )
                )(nth(3, ins)))):
                return xa_be_x64_sw_split_pro(tail(xs), 5, pre_acc, cons(ins, pro_acc), al_wrap((nsp + 1)), (spill_m | al_wrap((1 << (nth(3, ins) & 63)))))
            else:
                return [reverse(pre_acc), reverse(pro_acc), xs, spill_m]
        else:
            return None

# Parse a clean epilogue tail `[0..5 callee restores]; (1 4 5); (19 5); (21) | (7 ext-lbl)`, returning the terminator or nil.
def xa_be_x64_sw_parse_epi(xs, nrest):
    if (xs is None):
        return None
    elif ((nrest < 5) and
        al_num_eq(head(head(xs)), 2) and
        al_num_eq(nth(2, head(xs)), 5) and
        (nth(3, head(xs)) < 0) and
        al_truthy(xa_be_x64_sw_cs_reg_p(nth(1, head(xs))))):
        return xa_be_x64_sw_parse_epi(tail(xs), al_wrap((nrest + 1)))
    elif (al_equal(head(xs), [1, 4, 5]) and
        pairp(tail(xs)) and
        al_equal(nth(1, xs), [19, 5]) and
        pairp(tail(tail(xs)))):
        tm = nth(2, xs)
        top = head(tm)
        if al_num_eq(top, 21):
            return tm
        elif (al_num_eq(top, 7) and (not al_truthy(xa_be_x64_peep_local_lbl_p(nth(1, tm))))):
            return tm
        else:
            return None
    else:
        return None

# Parse a clean early-exit block body (0..6 pure ops + clean epilogue), returning `(cons body term)` or nil.
# When `allow-empty-tail-p` is nil, reject empty-body external tailcalls `(7 ext)` so downstream `xa-peep-opt`
# never threads `(5 cc L); L: (7 ext)` into a cross-function `jcc` disallowed by `alien-ir-verify`.
def xa_be_x64_sw_parse_exit_body(xs, k, acc, allow_empty_tail_p):
    epi = xa_be_x64_sw_parse_epi(xs, 0)
    if (not (epi is None)):
        if ((acc is None) and al_num_eq(head(epi), 7) and (not al_truthy(allow_empty_tail_p))):
            return None
        else:
            return cons(reverse(acc), epi)
    elif ((xs is None) or (k >= 6)):
        return None
    else:
        ins = head(xs)
        rw = xa_be_x64_sw_pure_rw(ins, True)
        dm = xa_be_x64_rcs_def_mask(ins, None)
        if ((rw >= 0) and al_num_eq((rw & 48), 0) and al_num_eq((dm & 61496), 0)):
            return xa_be_x64_sw_parse_exit_body(tail(xs), al_wrap((k + 1)), cons(ins, acc), allow_empty_tail_p)
        else:
            return None

# Parse the bounded 1-hop split shape before looking up its continuation. The caller still checks incoming RFLAGS.
# Returns `(list 'split chk-body cc2 L_framed eb)` or nil.
def xa_be_x64_sw_parse_split_exit(xs, k, acc, allow_empty_tail_p):
    if (xs is None):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        if (al_num_eq(op, 5) and al_truthy(xa_be_x64_peep_local_lbl_p(nth(2, ins)))):
            eb = xa_be_x64_sw_parse_exit_body(tail(xs), 0, None, allow_empty_tail_p)
            if (eb is None):
                return None
            else:
                return [sym("split"), reverse(acc), nth(1, ins), nth(2, ins), eb]
        elif (k >= 3):
            return None
        else:
            pi = xa_be_x64_sw_pure_info(ins, None)
            if ((not (pi is None)) and al_num_eq((head(pi) & 48), 0) and al_num_eq((tail(pi) & 61496), 0)):
                return xa_be_x64_sw_parse_split_exit(tail(xs), al_wrap((k + 1)), cons(ins, acc), allow_empty_tail_p)
            else:
                return None

# Collect candidate local `jcc` target labels reachable in the pure straight-line entry prefix (sinking entry copies
# `mov cs, caller` into `cs-copy-m`), as a fast O(1) filter before scanning exit blocks.
def xa_be_x64_sw_prefix_cands(xs, cs_copy_m, forbid_wm, written, cand_m):
    if (xs is None):
        return cand_m
    else:
        ins = head(xs)
        op = head(ins)
        if al_num_eq(op, 5):
            tgt = nth(2, ins)
            if al_truthy(xa_be_x64_peep_local_lbl_p(tgt)):
                return xa_be_x64_sw_prefix_cands(tail(xs), cs_copy_m, forbid_wm, written, map_put(({} if (cand_m is None) else cand_m), tgt, True))
            else:
                return cand_m
        elif (al_num_eq(op, 1) and
            al_truthy(xa_be_x64_sw_cs_reg_p(nth(1, ins))) and
            al_truthy(xa_be_x64_sw_caller_src_p(nth(2, ins))) and
            (not (nth(1, ins) in cs_copy_m)) and
            al_num_eq((written & al_wrap((1 << (nth(2, ins) & 63)))), 0)):
            return xa_be_x64_sw_prefix_cands(tail(xs), map_put(cs_copy_m, nth(1, ins), nth(2, ins)), (forbid_wm | al_wrap((1 << (nth(2, ins) & 63)))), written, cand_m)
        elif (al_num_eq(op, 3) and
            al_num_eq(nth(1, ins), 5) and
            (nth(2, ins) < -8) and
            al_truthy(xa_be_x64_sw_caller_src_p(nth(3, ins))) and
            al_num_eq((written & al_wrap((1 << (nth(3, ins) & 63)))), 0)):
            return xa_be_x64_sw_prefix_cands(tail(xs), cs_copy_m, (forbid_wm | al_wrap((1 << (nth(3, ins) & 63)))), written, cand_m)
        else:
            pi = xa_be_x64_sw_pure_info(ins, None)
            if ((not (pi is None)) and
                al_num_eq((head(pi) & 48), 0) and
                al_num_eq((tail(pi) & forbid_wm), 0) and
                al_truthy(xa_be_x64_sw_cs_reads_ok_p(head(pi), cs_copy_m))):
                return xa_be_x64_sw_prefix_cands(tail(xs), cs_copy_m, forbid_wm, (written | tail(pi)), cand_m)
            else:
                return cand_m

# True when `xs` is a cold straight-line noreturn trap body ending in `(9 noreturn-rt) (75)` within `k` ops
# and `r11` is dead on entry (never read before overwritten, so `.Lswp_` stack-guard writes to `r11` are safe).
def xa_be_x64_sw_trap_body_p(xs, k, r11_def_p):
    if ((xs is None) or (k < 0)):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        if al_num_eq(op, 9):
            return (
                (pairp(tail(xs)) and al_equal(head(tail(xs)), [75]))
                if al_truthy(xa_be_x64_gcd_noreturn_lbl_p(nth(1, ins)))
                else None
            )
        elif (al_num_eq(op, 0) or
            al_num_eq(op, 5) or
            al_num_eq(op, 6) or
            al_num_eq(op, 7) or
            al_num_eq(op, 8) or
            al_num_eq(op, 18) or
            al_num_eq(op, 19) or
            al_num_eq(op, 20) or
            al_num_eq(op, 21) or
            al_num_eq(op, 53) or
            al_num_eq(op, 59) or
            al_num_eq(op, 60)):
            return None
        elif al_truthy(r11_def_p):
            return xa_be_x64_sw_trap_body_p(tail(xs), al_wrap((k - 1)), True)
        elif (((al_num_eq(op, 4) or al_num_eq(op, 15) or al_num_eq(op, 16) or al_num_eq(op, 70)) and
                al_num_eq(nth(1, ins), 11)) or
            ((al_num_eq(op, 1) or
                    al_num_eq(op, 2) or
                    al_num_eq(op, 14) or
                    al_num_eq(op, 38) or
                    al_num_eq(op, 135) or
                    al_num_eq(op, 143) or
                    al_num_eq(op, 245) or
                    al_num_eq(op, 261)) and
                al_num_eq(nth(1, ins), 11) and
                (not al_num_eq(nth(2, ins), 11))) or
            (al_num_eq(op, 163) and al_num_eq(nth(1, ins), 11) and al_num_eq(nth(2, ins), 11))):
            return xa_be_x64_sw_trap_body_p(tail(xs), al_wrap((k - 1)), True)
        else:
            gm = xa_be_x64_ccw_ins_gpr_mask(ins)
            if ((gm >= 0) and al_num_eq((gm & 2048), 0)):
                return xa_be_x64_sw_trap_body_p(tail(xs), al_wrap((k - 1)), None)
            else:
                return None

# Collect clean direct, 1-hop split, or cold noreturn trap targets for prefix shrink-wrapping (SysV-only caller).
def xa_be_x64_sw_collect_exits(xs, full_rest, cand_m, allow_empty_tail_p, allow_split_p, forbid_m, win64_p, tails, m):
    if (xs is None):
        return m
    else:
        ins = head(xs)
        if (al_num_eq(head(ins), 0) and (nth(1, ins) in cand_m)):
            eb = xa_be_x64_sw_parse_exit_body(tail(xs), 0, None, allow_empty_tail_p)
            if (not (eb is None)):
                return xa_be_x64_sw_collect_exits(tail(xs), full_rest, cand_m, allow_empty_tail_p, allow_split_p, forbid_m, win64_p, tails, map_put(m, nth(1, ins), cons(sym("direct"), eb)))
            else:
                split = (
                    xa_be_x64_sw_parse_split_exit(tail(xs), 0, None, allow_empty_tail_p)
                    if al_truthy(allow_split_p)
                    else None
                )
                if (split is None):
                    index = (xa_be_x64_sw_local_tails(full_rest, {}) if (tails is None) else tails)
                    lcfg = xa_be_x64_sw_parse_leaf_cfg(nth(1, ins), index, forbid_m, win64_p)
                    m1 = (map_put(m, nth(1, ins), lcfg) if (not (lcfg is None)) else (map_put(m, nth(1, ins), sym("trap")) if (al_truthy(allow_split_p) and
                        al_truthy(xa_be_x64_sw_trap_body_p(tail(xs), 16, None)) and
                        al_truthy(xa_be_x64_peep_flags_dead_next_p(tail(xs), None, 16))) else m))
                    return xa_be_x64_sw_collect_exits(tail(xs), full_rest, cand_m, allow_empty_tail_p, allow_split_p, forbid_m, win64_p, index, m1)
                else:
                    index = (xa_be_x64_sw_local_tails(full_rest, {}) if (tails is None) else tails)
                    target = index.get(nth(3, split))
                    m1 = (
                        map_put(m, nth(1, ins), split)
                        if al_truthy(xa_be_x64_peep_flags_dead_next_p(target, None, 16))
                        else m
                    )
                    return xa_be_x64_sw_collect_exits(tail(xs), full_rest, cand_m, allow_empty_tail_p, allow_split_p, forbid_m, win64_p, index, m1)
        else:
            return xa_be_x64_sw_collect_exits(tail(xs), full_rest, cand_m, allow_empty_tail_p, allow_split_p, forbid_m, win64_p, tails, m)

# Build a validated frameless exit stub spec for `spec` under active `cs-copy-m`, `forbid-wm`, `sunk-movs`, and
# `allow-empty-tail-p` (re-checking emptiness after `'drop` self-move elision so `xa-peephole-o2` never threads a
# cross-function `jcc` disallowed by `alien-ir-verify`), or nil.
def xa_be_x64_sw_build_stub(spec, cs_copy_m, forbid_wm, sunk_movs, allow_empty_tail_p):
    if al_eq(head(spec), sym("leaf-cfg")):
        return spec
    elif al_eq(head(spec), sym("direct")):
        eb = tail(spec)
        term = tail(eb)
        sb = xa_be_x64_sw_subst_body(head(eb), cs_copy_m, 0, 61496, True, None)
        if (al_truthy(nth(0, sb)) and
            (al_truthy(allow_empty_tail_p) or (not al_num_eq(head(term), 7)) or pairp(nth(1, sb)))):
            return [sym("direct"), nth(1, sb), term]
        else:
            return None
    else:
        chk_body = nth(1, spec)
        cc2 = nth(2, spec)
        lfrm = nth(3, spec)
        eb = nth(4, spec)
        term = tail(eb)
        sb1 = xa_be_x64_sw_subst_body(chk_body, cs_copy_m, 0, forbid_wm, None, None)
        if (not al_truthy(nth(0, sb1))):
            return None
        else:
            sb2 = xa_be_x64_sw_subst_body(head(eb), cs_copy_m, nth(2, sb1), 61496, True, None)
            if (al_truthy(nth(0, sb2)) and
                (al_truthy(allow_empty_tail_p) or (not al_num_eq(head(term), 7)) or pairp(nth(1, sb2)))):
                return [sym("split"), nth(1, sb1), cc2, lfrm, nth(1, sb2), term, reverse(sunk_movs), cs_copy_m]
            else:
                return None

# Scan the straight-line entry prefix of `rest` for the longest hoistable sequence ending at a validated early-exit
# `jcc` where RFLAGS is dead before entering the prologue; sinks `mov cs, caller` copies into `sunk-movs`.
def xa_be_x64_sw_scan_prefix(xs, clean_exits, cs_copy_m, sunk_movs, forbid_wm, written, allow_et, pfx_acc, best):
    if (xs is None):
        return best
    else:
        ins = head(xs)
        r1 = tail(xs)
        op = head(ins)
        if al_num_eq(op, 5):
            lex = nth(2, ins)
            spec = (clean_exits.get(lex) if (lex in clean_exits) else None)
            if al_eq(spec, sym("trap")):
                return xa_be_x64_sw_scan_prefix(r1, clean_exits, cs_copy_m, sunk_movs, forbid_wm, written, allow_et, cons([sym("sw-trap"), nth(1, ins), lex, reverse(sunk_movs)], pfx_acc), best)
            elif (spec is None):
                return best
            else:
                built = xa_be_x64_sw_build_stub(spec, cs_copy_m, forbid_wm, sunk_movs, allow_et)
                if (built is None):
                    return best
                else:
                    pfx1 = cons([sym("sw-br"), nth(1, ins), lex, built], pfx_acc)
                    nbest = (
                        [pfx1, r1, reverse(sunk_movs)]
                        if al_truthy(xa_be_x64_peep_flags_dead_next_p(r1, None, 16))
                        else best
                    )
                    return xa_be_x64_sw_scan_prefix(r1, clean_exits, cs_copy_m, sunk_movs, forbid_wm, written, allow_et, pfx1, nbest)
        elif (al_num_eq(op, 1) and
            al_truthy(xa_be_x64_sw_cs_reg_p(nth(1, ins))) and
            al_truthy(xa_be_x64_sw_caller_src_p(nth(2, ins))) and
            (not (nth(1, ins) in cs_copy_m)) and
            al_num_eq((written & al_wrap((1 << (nth(2, ins) & 63)))), 0)):
            return xa_be_x64_sw_scan_prefix(r1, clean_exits, map_put(cs_copy_m, nth(1, ins), nth(2, ins)), cons(ins, sunk_movs), (forbid_wm | al_wrap((1 << (nth(2, ins) & 63)))), written, allow_et, pfx_acc, best)
        elif (al_num_eq(op, 3) and
            al_num_eq(nth(1, ins), 5) and
            (nth(2, ins) < -8) and
            al_truthy(xa_be_x64_sw_caller_src_p(nth(3, ins))) and
            al_num_eq((written & al_wrap((1 << (nth(3, ins) & 63)))), 0)):
            return xa_be_x64_sw_scan_prefix(r1, clean_exits, cs_copy_m, cons(ins, sunk_movs), (forbid_wm | al_wrap((1 << (nth(3, ins) & 63)))), written, allow_et, pfx_acc, best)
        else:
            pi = xa_be_x64_sw_pure_info(ins, None)
            if ((not (pi is None)) and
                al_num_eq((head(pi) & 48), 0) and
                al_num_eq((tail(pi) & forbid_wm), 0) and
                al_truthy(xa_be_x64_sw_cs_reads_ok_p(head(pi), cs_copy_m))):
                rw = (ins if al_num_eq(al_len(cs_copy_m), 0) else xa_be_x64_rcs_subst_ins(ins, cs_copy_m))
                return xa_be_x64_sw_scan_prefix(r1, clean_exits, cs_copy_m, sunk_movs, forbid_wm, (written | tail(pi)), allow_et, (pfx_acc if al_eq(rw, sym("drop")) else cons(rw, pfx_acc)), best)
            else:
                return best

# Map a SysV GPR argument register id (`rdi=7,rsi=6,rdx=2,rcx=1,r8=8,r9=9`) to its 0..5 GPR parameter index, or -1.
def xa_be_x64_sw_arg_reg_idx(r):
    __xar_case_k = r
    if al_equal(__xar_case_k, 7):
        return 0
    elif al_equal(__xar_case_k, 6):
        return 1
    elif al_equal(__xar_case_k, 2):
        return 2
    elif al_equal(__xar_case_k, 1):
        return 3
    elif al_equal(__xar_case_k, 8):
        return 4
    elif al_equal(__xar_case_k, 9):
        return 5
    else:
        return -1

# Build map `gidx -> bool` indicating whether the `gidx`-th GPR parameter of `params` has GC-tagged AIR type `"val"`.
def xa_be_x64_sw_val_param_map(params, gidx, m):
    if (params is None):
        return m
    else:
        pty = xa_air_v_param_type(head(params))
        rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep(pty))
        if (al_eq(rk, sym("fp")) or al_eq(rk, sym("simd"))):
            return xa_be_x64_sw_val_param_map(tail(params), gidx, m)
        else:
            return xa_be_x64_sw_val_param_map(tail(params), al_wrap((gidx + 1)), map_put(m, gidx, al_equal(str(pty), "val")))

# Collect distinct GC-tagged `"val"` incoming argument registers from `cs-map` (returning nil if any value is not
# a distinct SysV GPR `"val"` parameter).
def xa_be_x64_sw_save_args(ks, cs_map, vp_m, seen, acc):
    if (ks is None):
        return reverse(acc)
    else:
        ar = cs_map.get(head(ks))
        gi = xa_be_x64_sw_arg_reg_idx(ar)
        if ((gi >= 0) and al_eq(vp_m.get(gi), True) and (not (ar in seen))):
            return xa_be_x64_sw_save_args(tail(ks), cs_map, vp_m, map_put(seen, ar, True), cons(ar, acc))
        else:
            return None

# Compute the 16-bit register bitmask for a list of hardware GPR ids.
def xa_be_x64_sw_args_mask(rs, m):
    if (rs is None):
        return m
    else:
        return xa_be_x64_sw_args_mask(tail(rs), (m | al_wrap((1 << (head(rs) & 63)))))

# Extract the first `push-i N` (`op 20`) header value from prologue `pro`, or -1.
def xa_be_x64_sw_pro_hdr(pro):
    if (pro is None):
        return -1
    elif al_num_eq(head(head(pro)), 20):
        return nth(1, head(pro))
    else:
        return xa_be_x64_sw_pro_hdr(tail(pro))

# Find label `(0 lbl)` in `xs` starting at index `idx`, returning `(cons idx-after-lbl tail-after-lbl)` or nil.
def xa_be_x64_sw_find_lbl(xs, lbl, idx):
    if (xs is None):
        return None
    elif (al_num_eq(head(head(xs)), 0) and al_equal(nth(1, head(xs)), lbl)):
        return cons(al_wrap((idx + 1)), tail(xs))
    else:
        return xa_be_x64_sw_find_lbl(tail(xs), lbl, al_wrap((idx + 1)))

# Return true if any call instruction in block `insts` has >1 live destination vregs (actually receiving MV lanes).
def xa_be_x64_blk_has_mv_dst_p(insts, i, n, use_cnt_m):
    if (i >= n):
        return None
    else:
        ins = xa_air_v_inst_at(insts, i)
        if (al_truthy(xa_air_v_any_call_op_p(xa_air_inst_op(ins))) and
            al_truthy((
                lambda dsts:
                    al_bool((xa_list_len((dsts if (use_cnt_m is None) else xa_be_x64_mv_live_dsts(dsts, use_cnt_m))) > 1))
            )(xa_air_inst_dsts(ins)))):
            return True
        else:
            return xa_be_x64_blk_has_mv_dst_p(insts, al_wrap((i + 1)), n, use_cnt_m)

# Return true if any block in `air-l-fn` has a call with >1 live destination vregs (multi-value receive).
def xa_be_x64_fn_has_mv_call_loop(blks, i, n, use_cnt_m):
    if (i >= n):
        return None
    elif al_truthy((
        lambda insts:
            xa_be_x64_blk_has_mv_dst_p(insts, 0, xa_air_v_ninsts(insts), use_cnt_m)
    )(xa_air_blk_insts(xa_air_v_blk_at(blks, i)))):
        return True
    else:
        return xa_be_x64_fn_has_mv_call_loop(blks, al_wrap((i + 1)), n, use_cnt_m)

# Return true if IR list `xs` reads the `gs:[224]` MV marker (`(70 _ 224)`).
def xa_be_x64_ir_reads_mv_p(xs):
    if (xs is None):
        return None
    elif (al_num_eq(head(head(xs)), 70) and al_num_eq(nth(2, head(xs)), 224)):
        return True
    else:
        return xa_be_x64_ir_reads_mv_p(tail(xs))

# True for direct callees safe to outline in a `.Lswm_` mini-frame: either proven single-value via `sv-m`/`rt-sv-p`
# (excluding `rt_cmp`), or a standard SysV non-`rt_cmp` `mv-user-call-p` callee when `no-mv-rx-p` proves the caller
# never consumes secondary MV return lanes (`rdx`/`rcx`/`r8`/`gs:[224]`) so `.Lswp_` arg reloads cannot clobber them.
def xa_be_x64_sw_fc_callee_ok_p(tgt, sv_m, no_mv_rx_p):
    return (
        (
            True
            if ((not (sv_m is None)) and (tgt in sv_m))
            else al_or(
                xa_be_x64_peep_rt_sv_p(tgt),
                lambda: (xa_be_x64_mv_user_call_p(tgt) if al_truthy(no_mv_rx_p) else None)
            )
        )
        if (not al_equal(tgt, "rt_cmp"))
        else None
    )

# Parse `0..4` setup moves before `(9 callee)`, substituting `cs-map` and rejecting flag-reading ops (`76`/`140`)
# or cross-move write-before-read hazards; returns `(list setup-rw callee idx-after-call tail-after-call)` or nil.
def xa_be_x64_sw_fc_setup(xs, idx, k, cs_map, sv_m, no_mv_rx_p, written_m, acc):
    if (xs is None):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        if (al_num_eq(op, 9) and al_truthy(xa_be_x64_sw_fc_callee_ok_p(nth(1, ins), sv_m, no_mv_rx_p))):
            return [reverse(acc), nth(1, ins), al_wrap((idx + 1)), tail(xs)]
        elif ((k >= 4) or al_num_eq(op, 76) or al_num_eq(op, 140)):
            return None
        else:
            pi = xa_be_x64_sw_pure_info(ins, None)
            if ((not (pi is None)) and
                al_num_eq((head(pi) & 48), 0) and
                al_num_eq((tail(pi) & 61496), 0) and
                al_truthy(xa_be_x64_sw_cs_reads_ok_p(head(pi), cs_map))):
                rw = xa_be_x64_rcs_subst_ins(ins, cs_map)
                if al_eq(rw, sym("drop")):
                    return xa_be_x64_sw_fc_setup(tail(xs), al_wrap((idx + 1)), al_wrap((k + 1)), cs_map, sv_m, no_mv_rx_p, written_m, acc)
                else:
                    rpi = xa_be_x64_sw_pure_info(rw, None)
                    if ((not (rpi is None)) and al_num_eq((head(rpi) & written_m), 0)):
                        return xa_be_x64_sw_fc_setup(tail(xs), al_wrap((idx + 1)), al_wrap((k + 1)), cs_map, sv_m, no_mv_rx_p, (written_m | tail(rpi)), cons(rw, acc))
                    else:
                        return None
            else:
                return None

# Parse `1..4` post-call check ops (touching no callee-saved/rsp/rbp regs and writing none of `save-args-m`) ending
# at `(5 cc_ret L_ret)`, returning `(list check-ops cc-ret lret slow-idx tail-after-jcc)` or nil.
def xa_be_x64_sw_fc_check(xs, idx, k, save_args_m, acc):
    if (xs is None):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        if (al_num_eq(op, 5) and
            (k > 0) and
            al_truthy(xa_be_x64_peep_local_lbl_p(nth(2, ins))) and
            al_truthy(xa_be_x64_peep_flags_dead_next_p(tail(xs), None, 12))):
            return [reverse(acc), nth(1, ins), nth(2, ins), al_wrap((idx + 1)), tail(xs)]
        elif (k >= 4):
            return None
        else:
            pi = xa_be_x64_sw_pure_info(ins, None)
            if ((not (pi is None)) and
                al_num_eq(((head(pi) | tail(pi)) & 61496), 0) and
                al_num_eq((tail(pi) & save_args_m), 0)):
                return xa_be_x64_sw_fc_check(tail(xs), al_wrap((idx + 1)), al_wrap((k + 1)), save_args_m, cons(ins, acc))
            else:
                return None

# Detect a 1-call fast-return continuation at `lcont` in `rem`: `setup; call callee; check; jcc L_ret; L_slow`
# where `L_ret` is a clean return epilogue touching no callee-saved regs. Returns `(list setup callee check cc-ret ret-body slow-idx)` or nil.
def xa_be_x64_sw_parse_fast_call(rem, lcont, cs_map, sv_m, no_mv_rx_p, save_args_m):
    found = xa_be_x64_sw_find_lbl(rem, lcont, 0)
    if (found is None):
        return None
    else:
        su = xa_be_x64_sw_fc_setup(tail(found), head(found), 0, cs_map, sv_m, no_mv_rx_p, 0, None)
        if (su is None):
            return None
        else:
            ck = xa_be_x64_sw_fc_check(nth(3, su), nth(2, su), 0, save_args_m, None)
            if (ck is None):
                return None
            else:
                ret_found = xa_be_x64_sw_find_lbl(rem, nth(2, ck), 0)
                if (ret_found is None):
                    return None
                else:
                    eb = xa_be_x64_sw_parse_exit_body(tail(ret_found), 0, None, None)
                    if ((not (eb is None)) and al_num_eq(head(tail(eb)), 21)):
                        sb = xa_be_x64_sw_subst_body(head(eb), {}, 0, 61496, True, None)
                        if al_truthy(nth(0, sb)):
                            return [nth(0, su), nth(1, su), nth(0, ck), nth(1, ck), nth(1, sb), nth(3, ck)]
                        else:
                            return None
                    else:
                        return None

# Push each incoming `"val"` argument register in `args` onto the counted mini-frame stack.
def xa_be_x64_sw_push_args(args, acc):
    if (args is None):
        return acc
    else:
        return xa_be_x64_sw_push_args(tail(args), cons([18, head(args)], acc))

# Collect caller-reg bitmask spilled by sunk `(3 5 off caller)` entries in `xs` for mini-frame safety.
# local
def xa_be_x64_sw_sunk_spill_m(xs, m):
    if (xs is None):
        return m
    else:
        x = head(xs)
        return xa_be_x64_sw_sunk_spill_m(tail(xs), ((m | al_wrap((1 << (nth(3, x) & 63)))) if al_num_eq(head(x), 3) else m))

# Reload each saved argument register in `args` from mini-frame slots `[rbp-16], [rbp-24], ...` on the slow path.
def xa_be_x64_sw_reload_args(args, idx, acc):
    if (args is None):
        return acc
    else:
        return xa_be_x64_sw_reload_args(tail(args), al_wrap((idx + 1)), cons([2, head(args), 5, al_wrap((-16 - al_wrap((8 * idx))))], acc))

# Splice injected `.Lsws_` labels from `inj-m` (`idx -> lbl`) into `xs` starting at instruction index `idx`.
def xa_be_x64_sw_inject_lbls(xs, idx, inj_m, acc):
    if (xs is None):
        return reverse(acc)
    else:
        lbl = inj_m.get(idx)
        return xa_be_x64_sw_inject_lbls(tail(xs), al_wrap((idx + 1)), inj_m, cons(head(xs), (acc if (lbl is None) else cons([0, lbl], acc))))

# Check mini-frame eligibility for a `'split` stub's `cs-copy-m`, returning the ordered list of `"val"` argument
# registers to save in `.Lswm_` or nil when ineligible.
def xa_be_x64_sw_mini_save_args(cs_copy_m, air_l_fn, fr, pro, spill_m):
    if ((not (air_l_fn is None)) and
        al_truthy(xa_be_x64_fr_counted_p(fr)) and
        (al_len(cs_copy_m) > 0) and
        al_num_eq(al_len(cs_copy_m), xa_list_len(xa_be_x64_fr_saved_roots(fr)))):
        vp_m = xa_be_x64_sw_val_param_map(xa_air_fn_params(air_l_fn), 0, {})
        sa = xa_be_x64_sw_save_args(map_keys(cs_copy_m), cs_copy_m, vp_m, {}, None)
        ka = (0 if (sa is None) else xa_list_len(sa))
        nt = xa_be_x64_fr_n_tot(fr)
        ph = xa_be_x64_sw_pro_hdr(pro)
        if ((ka > 0) and
            al_num_eq((spill_m & (65535 ^ xa_be_x64_sw_args_mask(sa, 0))), 0) and
            ((al_num_eq(ka, nt) and al_num_eq(ph, nt)) or ((ka < nt) and (ph >= 0) and (ph < nt)))):
            return sa
        else:
            return None
    else:
        return None

# Drop redundant `(150 224 0)` clears from a mini-frame fast return whose SV callee already zeroed `gs:[224]`.
# local
def xa_be_x64_sw_drop_mvclr(xs, acc):
    if (xs is None):
        return reverse(acc)
    elif al_equal(head(xs), [150, 224, 0]):
        return xa_be_x64_sw_drop_mvclr(tail(xs), acc)
    else:
        return xa_be_x64_sw_drop_mvclr(tail(xs), cons(head(xs), acc))

# Materialize hoisted prefix `sw-br`/`sw-trap` entries into frameless `.Lsw_` exit stubs and deduplicated `.Lswp_`
# prologue bridges (outlining eligible single-value 1-call fast-return split continuations into `.Lswm_` mini-frames).
def xa_be_x64_sw_rewrite_pfx(xs, pro, rem, air_l_fn, fr, spill_m, sv_m, use_cnt_m, stub_lbl_m, inj_m, cmod, pfx_acc, stubs_acc):
    if (xs is None):
        return [reverse(pfx_acc), reverse(stubs_acc), inj_m, cmod]
    else:
        ins = head(xs)
        if al_eq(head(ins), sym("sw-trap")):
            cc = nth(1, ins)
            ltrap = nth(2, ins)
            smovs = nth(3, ins)
            tkey = cons(ltrap, xa_list_len(smovs))
            if (tkey in stub_lbl_m):
                return xa_be_x64_sw_rewrite_pfx(tail(xs), pro, rem, air_l_fn, fr, spill_m, sv_m, use_cnt_m, stub_lbl_m, inj_m, cmod, cons([5, cc, stub_lbl_m.get(tkey)], pfx_acc), stubs_acc)
            else:
                lp = xa_cmod_label(".Lswp_", cmod)
                plbl = head(lp)
                cmod1 = tail(lp)
                st1 = cons([7, ltrap], xa_rev_prepend(smovs, xa_rev_prepend(pro, cons([0, plbl], stubs_acc))))
                return xa_be_x64_sw_rewrite_pfx(tail(xs), pro, rem, air_l_fn, fr, spill_m, sv_m, use_cnt_m, map_put(stub_lbl_m, tkey, plbl), inj_m, cmod1, cons([5, cc, plbl], pfx_acc), st1)
        elif al_eq(head(ins), sym("sw-br")):
            cc = nth(1, ins)
            lex = nth(2, ins)
            built = nth(3, ins)
            if (al_eq(head(built), sym("direct")) and
                (lex in stub_lbl_m) and
                al_equal(tail(stub_lbl_m.get(lex)), built)):
                return xa_be_x64_sw_rewrite_pfx(tail(xs), pro, rem, air_l_fn, fr, spill_m, sv_m, use_cnt_m, stub_lbl_m, inj_m, cmod, cons([5, cc, head(stub_lbl_m.get(lex))], pfx_acc), stubs_acc)
            else:
                lp = xa_cmod_label(".Lsw_", cmod)
                slbl = head(lp)
                cmod1 = tail(lp)
                if al_eq(head(built), sym("leaf-cfg")):
                    er = xa_be_x64_sw_emit_leaf_cfg(built, slbl, cmod1, stubs_acc)
                    return xa_be_x64_sw_rewrite_pfx(tail(xs), pro, rem, air_l_fn, fr, spill_m, sv_m, use_cnt_m, stub_lbl_m, inj_m, tail(er), cons([5, cc, slbl], pfx_acc), head(er))
                elif al_eq(head(built), sym("direct")):
                    st1 = cons(nth(2, built), xa_rev_prepend(nth(1, built), cons([0, slbl], stubs_acc)))
                    return xa_be_x64_sw_rewrite_pfx(tail(xs), pro, rem, air_l_fn, fr, spill_m, sv_m, use_cnt_m, map_put(stub_lbl_m, lex, cons(slbl, built)), inj_m, cmod1, cons([5, cc, slbl], pfx_acc), st1)
                else:
                    cs_copy_m = nth(7, built)
                    save_args = xa_be_x64_sw_mini_save_args(cs_copy_m, air_l_fn, fr, pro, xa_be_x64_sw_sunk_spill_m(nth(6, built), spill_m))
                    no_mv_rx_p = (
                        (
                            (
                                al_bool((not al_truthy(xa_be_x64_ir_reads_mv_p(rem))))
                                if al_truthy((
                                    lambda blks:
                                        al_bool((not al_truthy(xa_be_x64_fn_has_mv_call_loop(blks, 0, xa_air_v_nblks(blks), use_cnt_m))))
                                )(xa_air_fn_blocks(air_l_fn)))
                                else None
                            )
                            if (not (air_l_fn is None))
                            else None
                        )
                        if pairp(save_args)
                        else None
                    )
                    fc = (
                        xa_be_x64_sw_parse_fast_call(rem, nth(3, built), cs_copy_m, sv_m, no_mv_rx_p, xa_be_x64_sw_args_mask(save_args, 0))
                        if pairp(save_args)
                        else None
                    )
                    if (not (fc is None)):
                        k_args = xa_list_len(save_args)
                        lm_p = xa_cmod_label(".Lswm_", cmod1)
                        mlbl = head(lm_p)
                        lp2 = xa_cmod_label(".Lswp_", tail(lm_p))
                        plbl = head(lp2)
                        slow_i = nth(5, fc)
                        has_si = al_bool((slow_i in inj_m))
                        ls_p = (
                            cons(inj_m.get(slow_i), tail(lp2))
                            if al_truthy(has_si)
                            else xa_cmod_label(".Lsws_", tail(lp2))
                        )
                        slbl2 = head(ls_p)
                        cmod2 = tail(ls_p)
                        inj1 = (inj_m if al_truthy(has_si) else map_put(inj_m, slow_i, slbl2))
                        st1 = cons(
                            nth(5, built),
                            xa_rev_prepend(
                                nth(4, built),
                                cons([5, nth(2, built), mlbl], xa_rev_prepend(nth(1, built), cons([0, slbl], stubs_acc)))
                            )
                        )
                        a0 = cons([20, k_args], cons([1, 5, 4], cons([18, 5], cons([0, mlbl], st1))))
                        a1 = xa_be_x64_sw_push_args(save_args, a0)
                        a2 = (cons([12, 4, 8], a1) if al_num_eq((k_args & 1), 0) else a1)
                        a3 = cons([9, nth(1, fc)], xa_rev_prepend(nth(0, fc), a2))
                        a4 = cons([5, xa_be_x64_invert_cc(nth(3, fc)), plbl], xa_rev_prepend(nth(2, fc), a3))
                        fc_sv_p = al_or(
                            xa_be_x64_peep_rt_sv_p(nth(1, fc)),
                            lambda: (al_bool((not (sv_m is None))) and al_bool((nth(1, fc) in sv_m)))
                        )
                        ret_body = (xa_be_x64_sw_drop_mvclr(nth(4, fc), None) if al_truthy(fc_sv_p) else nth(4, fc))
                        a5 = cons([21], cons([19, 5], cons([1, 4, 5], xa_rev_prepend(ret_body, a4))))
                        a6 = xa_be_x64_sw_reload_args(save_args, 0, cons([0, plbl], a5))
                        a7 = cons(
                            [7, slbl2],
                            xa_rev_prepend(nth(6, built), xa_rev_prepend(pro, cons([19, 5], cons([1, 4, 5], a6))))
                        )
                        return xa_be_x64_sw_rewrite_pfx(tail(xs), pro, rem, air_l_fn, fr, spill_m, sv_m, use_cnt_m, stub_lbl_m, inj1, cmod2, cons([5, cc, slbl], pfx_acc), a7)
                    else:
                        lp2 = xa_cmod_label(".Lswp_", cmod1)
                        plbl = head(lp2)
                        cmod2 = tail(lp2)
                        st1 = cons(
                            nth(5, built),
                            xa_rev_prepend(
                                nth(4, built),
                                cons([5, nth(2, built), plbl], xa_rev_prepend(nth(1, built), cons([0, slbl], stubs_acc)))
                            )
                        )
                        st2 = cons([7, nth(3, built)], xa_rev_prepend(nth(6, built), xa_rev_prepend(pro, cons([0, plbl], st1))))
                        return xa_be_x64_sw_rewrite_pfx(tail(xs), pro, rem, air_l_fn, fr, spill_m, sv_m, use_cnt_m, stub_lbl_m, inj_m, cmod2, cons([5, cc, slbl], pfx_acc), st2)
        else:
            return xa_be_x64_sw_rewrite_pfx(tail(xs), pro, rem, air_l_fn, fr, spill_m, sv_m, use_cnt_m, stub_lbl_m, inj_m, cmod, cons(ins, pfx_acc), stubs_acc)

# Pure-read entry loop shrink-wrapping (`xa-be-x64-sw-readloop-ret`): clones a small caller-saved read-only entry loop
# (like `List` `tail-tak`'s `is-shorter-than`) before `pre-pro` + `pro` so early-return calls execute 100% framelessly
# while preserving the original framed loop for self-tail-recursion.
# local
def xa_be_x64_sw_rl_peel_cs(xs, cs_m, sunk, forbid_wm):
    if (xs is None):
        return [cs_m, reverse(sunk), forbid_wm, xs]
    else:
        ins = head(xs)
        op = head(ins)
        if (al_num_eq(op, 1) and
            al_truthy(xa_be_x64_sw_cs_reg_p(nth(1, ins))) and
            al_truthy(xa_be_x64_sw_caller_src_p(nth(2, ins))) and
            (not (nth(1, ins) in cs_m)) and
            al_num_eq((forbid_wm & al_wrap((1 << (nth(2, ins) & 63)))), 0)):
            return xa_be_x64_sw_rl_peel_cs(tail(xs), map_put(cs_m, nth(1, ins), nth(2, ins)), cons(ins, sunk), (forbid_wm | al_wrap((1 << (nth(2, ins) & 63)))))
        else:
            return [cs_m, reverse(sunk), forbid_wm, xs]

# Scan up to `left` pure read-only instructions after `cs-m` copies until `(7 L_ret)` immediately followed by `(0 L_slow)`.
# Returns `(list body-fwd in-lbls-map ret-lbl slow-lbl tail-from-slow)` or nil.
# local
def xa_be_x64_sw_rl_scan(xs, cs_m, forbid_wm, left, in_lbls, acc):
    if ((xs is None) or (left <= 0)):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        if (al_num_eq(op, 7) and
            pairp(tail(xs)) and
            al_num_eq(head(head(tail(xs))), 0) and
            al_truthy(xa_be_x64_peep_local_lbl_p(nth(1, ins))) and
            al_truthy(xa_be_x64_peep_local_lbl_p(nth(1, head(tail(xs)))))):
            return [reverse(cons(ins, acc)), in_lbls, nth(1, ins), nth(1, head(tail(xs))), tail(xs)]
        elif al_num_eq(op, 0):
            if (not al_truthy(xa_be_x64_peep_local_lbl_p(nth(1, ins)))):
                return None
            else:
                return xa_be_x64_sw_rl_scan(tail(xs), cs_m, forbid_wm, al_wrap((left - 1)), map_put(in_lbls, nth(1, ins), True), cons(ins, acc))
        elif (al_num_eq(op, 51) or al_num_eq(op, 5) or al_num_eq(op, 7)):
            if ((not al_num_eq(op, 51)) and
                (not al_truthy(xa_be_x64_peep_local_lbl_p((nth(2, ins) if al_num_eq(op, 5) else nth(1, ins)))))):
                return None
            else:
                return xa_be_x64_sw_rl_scan(tail(xs), cs_m, forbid_wm, al_wrap((left - 1)), in_lbls, cons(ins, acc))
        else:
            pi = xa_be_x64_sw_pure_info(ins, None)
            if ((not (pi is None)) and
                al_num_eq((head(pi) & 48), 0) and
                al_num_eq((tail(pi) & forbid_wm), 0) and
                al_truthy(xa_be_x64_sw_cs_reads_ok_p(head(pi), cs_m))):
                rw = xa_be_x64_rcs_subst_ins(ins, cs_m)
                return xa_be_x64_sw_rl_scan(tail(xs), cs_m, forbid_wm, al_wrap((left - 1)), in_lbls, (acc if al_eq(rw, sym("drop")) else cons(rw, acc)))
            else:
                return None

# Validate branch/jump targets in `body` (every target in `in-lbls`, `ret-lbl`, or `slow-lbl`; at least 1 back-edge).
# local
def xa_be_x64_sw_rl_tgts_ok(xs, in_lbls, ret_lbl, slow_lbl, seen_lbls, has_back):
    if (xs is None):
        return has_back
    else:
        ins = head(xs)
        op = head(ins)
        if al_num_eq(op, 0):
            return xa_be_x64_sw_rl_tgts_ok(tail(xs), in_lbls, ret_lbl, slow_lbl, map_put(seen_lbls, nth(1, ins), True), has_back)
        elif (al_num_eq(op, 5) or al_num_eq(op, 7)):
            tgt = (nth(2, ins) if al_num_eq(op, 5) else nth(1, ins))
            if (tgt in in_lbls):
                return xa_be_x64_sw_rl_tgts_ok(tail(xs), in_lbls, ret_lbl, slow_lbl, seen_lbls, (has_back if al_truthy(has_back) else al_bool((tgt in seen_lbls))))
            elif (al_equal(tgt, ret_lbl) or al_equal(tgt, slow_lbl)):
                return xa_be_x64_sw_rl_tgts_ok(tail(xs), in_lbls, ret_lbl, slow_lbl, seen_lbls, has_back)
            else:
                return None
        else:
            return xa_be_x64_sw_rl_tgts_ok(tail(xs), in_lbls, ret_lbl, slow_lbl, seen_lbls, has_back)

# Allocate fresh `.Lswl_` clone labels for all labels in `ks`.
# local
def xa_be_x64_sw_rl_fresh_lbls(ks, m, cmod):
    if (ks is None):
        return cons(m, cmod)
    else:
        lp = xa_cmod_label(".Lswl_", cmod)
        return xa_be_x64_sw_rl_fresh_lbls(tail(ks), map_put(m, head(ks), head(lp)), tail(lp))

# Rename labels in cloned loop body (`in-lbls -> lmap`, `ret-lbl -> rlbl`, `slow-lbl -> slbl`).
# local
def xa_be_x64_sw_rl_ren(xs, lmap, ret_lbl, rlbl, slow_lbl, slbl, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        op = head(ins)
        ni = ([0, lmap.get(nth(1, ins))] if al_num_eq(op, 0) else ((
            lambda t0:
                [5, nth(1, ins), (lmap.get(t0) if (t0 in lmap) else (rlbl if al_equal(t0, ret_lbl) else slbl))]
        )(nth(2, ins)) if al_num_eq(op, 5) else ((
            lambda t0:
                [7, (lmap.get(t0) if (t0 in lmap) else (rlbl if al_equal(t0, ret_lbl) else slbl))]
        )(nth(1, ins)) if al_num_eq(op, 7) else ins)))
        return xa_be_x64_sw_rl_ren(tail(xs), lmap, ret_lbl, rlbl, slow_lbl, slbl, cons(ni, acc))

# True when `xs` (a cold trap block tail) consists solely of 1..2 0-arg `rt_err_*`/`rt_prim_*` calls ending in `pause` (75).
# local
def xa_be_x64_sw_cold_err_trap_p(xs, calls):
    if (xs is None):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        if (al_num_eq(op, 75) and (calls >= 1)):
            return True
        elif (al_num_eq(op, 9) and
            (calls < 2) and
            stringp(nth(1, ins)) and
            (not al_equal(nth(1, ins), "rt_err_i64_msg")) and
            (al_truthy(string_eq_at(nth(1, ins), 0, "rt_err_")) or
                al_truthy(string_eq_at(nth(1, ins), 0, "rt_prim_")))):
            return xa_be_x64_sw_cold_err_trap_p(tail(xs), al_wrap((calls + 1)))
        else:
            return None

# Pure-read entry loop shrink-wrapping: keeps `pre-pro` (entry labels + `%gs:0x1f8` stack guard) strictly BEFORE
# the cloned frameless loop so stack checks always execute before any load, while hoisting `pro` (frame setup +
# callee-saved spills) off early-returning leaf calls.
# local
def xa_be_x64_sw_readloop_ret(ir, pre_pro, pro, rest, fr, spill_m, cmod):
    if ((cmod is None) or al_truthy(xa_tgt_win64_abi_p(xa_cmod_target_desc(cmod)))):
        return cons(ir, cmod)
    else:
        forbid0 = (61496 | spill_m)
        pr = xa_be_x64_sw_rl_peel_cs(rest, {}, None, forbid0)
        cs_m = nth(0, pr)
        sunk = nth(1, pr)
        forbid1 = nth(2, pr)
        after_cs = nth(3, pr)
        if al_num_eq(al_len(cs_m), 0):
            return cons(ir, cmod)
        else:
            sc = xa_be_x64_sw_rl_scan(after_cs, cs_m, forbid1, 24, {}, None)
            if (sc is None):
                return cons(ir, cmod)
            else:
                body = nth(0, sc)
                in_lbls = nth(1, sc)
                ret_lbl = nth(2, sc)
                slow_lbl = nth(3, sc)
                tail_slow = nth(4, sc)
                if ((ret_lbl in in_lbls) or
                    (slow_lbl in in_lbls) or
                    al_equal(ret_lbl, slow_lbl) or
                    (not al_truthy(xa_be_x64_sw_rl_tgts_ok(body, in_lbls, ret_lbl, slow_lbl, {}, None))) or
                    (not al_truthy(xa_be_x64_peep_flags_dead_next_p(tail(tail_slow), None, 16)))):
                    return cons(ir, cmod)
                else:
                    cand_m = map_put({}, ret_lbl, True)
                    ex = xa_be_x64_sw_collect_exits(rest, rest, cand_m, None, None, forbid1, True, None, {})
                    spec = ex.get(ret_lbl)
                    built = (
                        xa_be_x64_sw_build_stub(spec, cs_m, forbid1, sunk, None)
                        if ((not (spec is None)) and al_eq(head(spec), sym("direct")))
                        else None
                    )
                    if ((built is None) or (not al_num_eq(head(nth(2, built)), 21))):
                        return cons(ir, cmod)
                    else:
                        fl = xa_be_x64_sw_rl_fresh_lbls(map_keys(in_lbls), {}, cmod)
                        lpr = xa_cmod_label(".Lswr_", tail(fl))
                        rlbl = head(lpr)
                        lps = xa_cmod_label(".Lsws_", tail(lpr))
                        slbl = head(lps)
                        cmod2 = tail(lps)
                        cloned = xa_be_x64_sw_rl_ren(body, head(fl), ret_lbl, rlbl, slow_lbl, slbl, None)
                        rstub = cons([0, rlbl], xa_append_fast(nth(1, built), [nth(2, built)]))
                        slow_ent = cons([0, slbl], xa_append_fast(pro, xa_append_fast(sunk, [[7, slow_lbl]])))
                        ir1 = xa_append_fast(
                            pre_pro,
                            xa_append_fast(cloned, xa_append_fast(rstub, xa_append_fast(slow_ent, after_cs)))
                        )
                        return cons(ir1, cmod2)

# Collect branch target labels from `xs` (up to `left` insts) into `m`.
# local
def xa_be_x64_sw_sr_cands(xs, left, m):
    if ((xs is None) or (left <= 0)):
        return m
    else:
        ins = head(xs)
        op = head(ins)
        return xa_be_x64_sw_sr_cands(tail(xs), al_wrap((left - 1)), (
            map_put(m, nth(2, ins), True)
            if (al_num_eq(op, 5) and al_truthy(xa_be_x64_peep_local_lbl_p(nth(2, ins))))
            else m
        ))

# Scan `xs` trying each `(5 cc L_ret)` whose `L_ret` is in `ex` as `'direct`. Cold error-trap branches `(5 cc L_trap)`
# are allowed ONLY strictly BEFORE any `mov-mr32` store (`not seen-st`), so no observable store precedes any trap.
# local
def xa_be_x64_sw_sr_find(xs, forbid_wm, ex, ref_m, tails, seen_st, left, acc):
    if ((xs is None) or (left <= 0)):
        return None
    else:
        ins = head(xs)
        r1 = tail(xs)
        op = head(ins)
        if (al_num_eq(op, 0) and
            al_truthy(xa_be_x64_peep_local_lbl_p(nth(1, ins))) and
            (not (nth(1, ins) in ref_m))):
            return xa_be_x64_sw_sr_find(r1, forbid_wm, ex, ref_m, tails, seen_st, al_wrap((left - 1)), acc)
        elif al_num_eq(op, 5):
            tgt = nth(2, ins)
            sp = ex.get(tgt)
            if (pairp(sp) and
                al_eq(head(sp), sym("direct")) and
                al_truthy(xa_be_x64_peep_flags_dead_next_p(r1, None, 16))):
                return [reverse(acc), nth(1, ins), tgt, sp, r1]
            elif ((not al_truthy(seen_st)) and
                al_truthy(xa_be_x64_peep_local_lbl_p(tgt)) and
                (tgt in tails) and
                al_truthy(xa_be_x64_sw_cold_err_trap_p(tails.get(tgt), 0))):
                return xa_be_x64_sw_sr_find(r1, forbid_wm, ex, ref_m, tails, seen_st, al_wrap((left - 1)), cons([sym("sw-tr"), nth(1, ins), tgt], acc))
            else:
                return None
        elif (al_num_eq(op, 136) and
            (not al_num_eq(nth(1, ins), 4)) and
            (not al_num_eq(nth(1, ins), 5)) and
            al_num_eq((al_wrap((1 << (nth(1, ins) & 63))) & 61496), 0) and
            al_num_eq((al_wrap((1 << (nth(3, ins) & 63))) & 61496), 0)):
            return xa_be_x64_sw_sr_find(r1, forbid_wm, ex, ref_m, tails, True, al_wrap((left - 1)), cons(ins, acc))
        else:
            pi = xa_be_x64_sw_pure_info(ins, None)
            if ((not (pi is None)) and
                al_num_eq((head(pi) & 61496), 0) and
                al_num_eq((tail(pi) & forbid_wm), 0)):
                return xa_be_x64_sw_sr_find(r1, forbid_wm, ex, ref_m, tails, seen_st, al_wrap((left - 1)), cons(ins, acc))
            else:
                return None

# Rewrite `'sw-tr` cold error-trap branches in hoisted prefix to fresh `.Lswt_` stubs running `pro + (7 L_trap)`.
# local
def xa_be_x64_sw_sr_rw_traps(xs, pro, cmod, pfx_acc, st_acc):
    if (xs is None):
        return [reverse(pfx_acc), st_acc, cmod]
    else:
        ins = head(xs)
        if al_eq(head(ins), sym("sw-tr")):
            lp = xa_cmod_label(".Lswt_", cmod)
            tlbl = head(lp)
            cmod1 = tail(lp)
            stub = cons([0, tlbl], xa_append_fast(pro, [[7, nth(2, ins)]]))
            return xa_be_x64_sw_sr_rw_traps(tail(xs), pro, cmod1, cons([5, nth(1, ins), tlbl], pfx_acc), xa_append_fast(st_acc, stub))
        else:
            return xa_be_x64_sw_sr_rw_traps(tail(xs), pro, cmod, cons(ins, pfx_acc), st_acc)

# Store-prefix early-return shrink-wrapping: keeps `pre-pro` (entry labels + `%gs:0x1f8` stack guard) strictly BEFORE
# `pfx` so no memory access or store ever executes ahead of stack checking, and allows no trap after a store.
# local
def xa_be_x64_sw_store_ret(ir, pre_pro, pro, rest, fr, spill_m, cmod):
    if ((cmod is None) or al_truthy(xa_tgt_win64_abi_p(xa_cmod_target_desc(cmod)))):
        return cons(ir, cmod)
    else:
        forbid = (61496 | spill_m)
        cands = xa_be_x64_sw_sr_cands(rest, 16, {})
        if al_num_eq(al_len(cands), 0):
            return cons(ir, cmod)
        else:
            ref_m = xa_be_x64_collect_ref_lbls(rest, {})
            tails = xa_be_x64_sw_local_tails(rest, {})
            ex = xa_be_x64_sw_collect_exits(rest, rest, cands, None, None, forbid, True, None, {})
            hit = xa_be_x64_sw_sr_find(rest, forbid, ex, ref_m, tails, None, 16, None)
            if (hit is None):
                return cons(ir, cmod)
            else:
                built = xa_be_x64_sw_build_stub(nth(3, hit), {}, forbid, None, None)
                if ((built is None) or (not al_num_eq(head(nth(2, built)), 21))):
                    return cons(ir, cmod)
                else:
                    rw = xa_be_x64_sw_sr_rw_traps(nth(0, hit), pro, cmod, None, None)
                    lps = xa_cmod_label(".Lsws_", nth(2, rw))
                    slbl = head(lps)
                    cmod2 = tail(lps)
                    inv_cc = xa_be_x64_invert_cc(nth(1, hit))
                    rfall = xa_append_fast(nth(1, built), [nth(2, built)])
                    pfx = xa_append_fast(nth(0, rw), cons([5, inv_cc, slbl], rfall))
                    tail_2 = cons([0, slbl], xa_append_fast(pro, xa_append_fast(nth(4, hit), nth(1, rw))))
                    ir1 = xa_append_fast(pre_pro, xa_append_fast(pfx, tail_2))
                    return cons(ir1, cmod2)

# Fallback shrink-wrap: try fallthrough early-return, then store-prefix early-return, then pure-read entry loop shrink-wrapping.
# local
def xa_be_x64_sw_fallback(ir, pre_pro, pro, rest, fr, spill_m, cmod):
    r1 = xa_be_x64_sw_fallthrough_ret(ir, pre_pro, pro, rest, fr, spill_m, cmod)
    if (not al_eq(head(r1), ir)):
        return r1
    else:
        r2 = xa_be_x64_sw_store_ret(ir, pre_pro, pro, rest, fr, spill_m, cmod)
        if (not al_eq(head(r2), ir)):
            return r2
        else:
            return xa_be_x64_sw_readloop_ret(ir, pre_pro, pro, rest, fr, spill_m, cmod)

# Rotation pin: `(t t t t t)` for header-loaded slot kept, exit-only store sunk, and `mov`/`lea rbp` escapes fail closed.
def xa_be_x64_lr_selftest():
    a = [
        [18, 5],
        [1, 5, 4],
        [20, 0],
        [12, 4, 32],
        [3, 5, -24, 7],
        [4, 6, 10],
        [4, 0, 0],
        [0, 1],
        [2, 2, 5, -24],
        [11, 2, 1],
        [3, 5, -24, 2],
        [22, 2, 6],
        [5, "ge", 2],
        [11, 0, 1],
        [7, 1],
        [0, 2],
        [1, 4, 5],
        [19, 5],
        [21]
    ]
    b = [
        [18, 5],
        [1, 5, 4],
        [20, 0],
        [12, 4, 32],
        [4, 6, 10],
        [4, 0, 0],
        [0, 1],
        [1, 2, 7],
        [11, 2, 1],
        [3, 5, -24, 2],
        [22, 2, 6],
        [5, "ge", 2],
        [11, 0, 1],
        [11, 7, 1],
        [7, 1],
        [0, 2],
        [2, 0, 5, -24],
        [1, 4, 5],
        [19, 5],
        [21]
    ]
    c = [
        [18, 5],
        [1, 5, 4],
        [20, 0],
        [12, 4, 32],
        [1, 10, 5],
        [4, 6, 10],
        [4, 0, 0],
        [0, 1],
        [3, 5, -24, 7],
        [22, 7, 6],
        [5, "ge", 2],
        [2, 8, 10, -24],
        [23, 0, 8],
        [11, 7, 1],
        [7, 1],
        [0, 2],
        [1, 4, 5],
        [19, 5],
        [21]
    ]
    d = [
        [18, 5],
        [1, 5, 4],
        [20, 0],
        [12, 4, 32],
        [14, 10, 5, -8],
        [4, 6, 10],
        [4, 0, 0],
        [0, 1],
        [3, 5, -24, 7],
        [22, 7, 6],
        [5, "ge", 2],
        [2, 8, 10, -16],
        [23, 0, 8],
        [11, 7, 1],
        [7, 1],
        [0, 2],
        [1, 4, 5],
        [19, 5],
        [21]
    ]
    ra = xa_be_x64_liveness_opt_r3(a, xa_be_x64_collect_ref_lbls(a, {}), None, None, -1000000000, None)
    rb = xa_be_x64_liveness_opt_r3(b, xa_be_x64_collect_ref_lbls(b, {}), None, None, -1000000000, None)
    rc = xa_be_x64_liveness_opt_r3(c, xa_be_x64_collect_ref_lbls(c, {}), None, None, -1000000000, None)
    rd = xa_be_x64_liveness_opt_r3(d, xa_be_x64_collect_ref_lbls(d, {}), None, None, -1000000000, None)
    return [
        al_bool((member([0, ".Llrx_1"], ra) is None)),
        al_bool((not (member([5, "l", ".Llrb_1"], member([3, 5, -24, 2], tail(member([3, 5, -24, 2], ra)))) is None))),
        al_equal(head(tail(member([0, ".Llrx_1"], rb))), [3, 5, -24, 2]),
        al_bool((member([0, ".Llrx_1"], rc) is None)),
        al_bool((member([0, ".Llrx_1"], rd) is None))
    ]

# Early-exit prologue shrink-wrapping with optional single-value 1-call fast-return mini-frame outlining: hoist
# straight-line pure entry checks and direct or 1-hop split early-exit branches above `push rbp`, outlining eligible
# single-value 1-call fast-return continuations with a minimal zero-callee-save counted GC frame.
def xa_be_x64_shrink_wrap_ex(ir, air_l_fn, fr, fn_lbl, noguard_p, sv_m, use_cnt_m, cmod):
    return xa_be_x64_avx2_vec_wrap(
        (
            cons(ir, cmod)
            if ((ir is None) or
                al_truthy(xa_be_x64_fr_frameless_p(fr)) or
                (not (xa_be_x64_fr_prof_fid(fr) is None)) or
                (xa_be_x64_fr_alloca_base(fr) < 0) or
                al_truthy(xa_cmod_sandbox_p(cmod)))
            else (
                lambda sp:
                    (
                        cons(ir, cmod)
                        if (sp is None)
                        else (
                            lambda pre_pro:
                                (
                                    lambda pro:
                                        (
                                            lambda rest:
                                                (
                                                    lambda spill_m:
                                                        (
                                                            lambda forbid_wm:
                                                                (
                                                                    lambda cand_m:
                                                                        (
                                                                            xa_be_x64_sw_fallback(ir, pre_pro, pro, rest, fr, spill_m, cmod)
                                                                            if ((cand_m is None) or
                                                                                ((not (cmod is None)) and al_truthy(xa_tgt_win64_abi_p(xa_cmod_target_desc(cmod)))))
                                                                            else (
                                                                                lambda allow_et:
                                                                                    (
                                                                                        lambda allow_split:
                                                                                            (
                                                                                                lambda clean_exits:
                                                                                                    (
                                                                                                        xa_be_x64_sw_fallback(ir, pre_pro, pro, rest, fr, spill_m, cmod)
                                                                                                        if al_num_eq(al_len(clean_exits), 0)
                                                                                                        else (
                                                                                                            lambda cut:
                                                                                                                (
                                                                                                                    xa_be_x64_sw_fallback(ir, pre_pro, pro, rest, fr, spill_m, cmod)
                                                                                                                    if (cut is None)
                                                                                                                    else (
                                                                                                                        lambda rem:
                                                                                                                            (
                                                                                                                                lambda sunk_movs:
                                                                                                                                    (
                                                                                                                                        lambda rw:
                                                                                                                                            (
                                                                                                                                                lambda pfx_rw:
                                                                                                                                                    (
                                                                                                                                                        lambda stubs:
                                                                                                                                                            (
                                                                                                                                                                lambda inj_m:
                                                                                                                                                                    (
                                                                                                                                                                        lambda cmod1:
                                                                                                                                                                            (
                                                                                                                                                                                lambda rem1:
                                                                                                                                                                                    (
                                                                                                                                                                                        lambda body_tail:
                                                                                                                                                                                            (
                                                                                                                                                                                                lambda pro_tail:
                                                                                                                                                                                                    (
                                                                                                                                                                                                        lambda ir1:
                                                                                                                                                                                                            cons(ir1, cmod1)
                                                                                                                                                                                                    )(xa_append_fast(pre_pro, xa_append_fast(pfx_rw, xa_append_fast(pro, pro_tail))))
                                                                                                                                                                                            )((body_tail if (sunk_movs is None) else xa_append_fast(sunk_movs, body_tail)))
                                                                                                                                                                                    )((rem1 if (stubs is None) else xa_append_fast(rem1, stubs)))
                                                                                                                                                                            )((rem if al_num_eq(al_len(inj_m), 0) else xa_be_x64_sw_inject_lbls(rem, 0, inj_m, None)))
                                                                                                                                                                    )(nth(3, rw))
                                                                                                                                                            )(nth(2, rw))
                                                                                                                                                    )(nth(1, rw))
                                                                                                                                            )(nth(0, rw))
                                                                                                                                    )(xa_be_x64_sw_rewrite_pfx(reverse(nth(0, cut)), pro, rem, air_l_fn, fr, spill_m, sv_m, use_cnt_m, {}, {}, cmod, None, None))
                                                                                                                            )(nth(2, cut))
                                                                                                                    )(nth(1, cut))
                                                                                                                )
                                                                                                        )(xa_be_x64_sw_scan_prefix(rest, clean_exits, {}, None, forbid_wm, 0, allow_et, None, None))
                                                                                                    )
                                                                                            )(xa_be_x64_sw_collect_exits(rest, rest, cand_m, allow_et, allow_split, forbid_wm, None, None, {}))
                                                                                    )(al_bool((xa_list_len(pro) <= 16)))
                                                                            )((
                                                                                    (
                                                                                        stringp(fn_lbl) and
                                                                                        (
                                                                                            al_bool((al_len(fn_lbl) >= 3)) and
                                                                                            (
                                                                                                al_bool(al_num_eq(al_at(fn_lbl, 0), 114)) and
                                                                                                (al_bool(al_num_eq(al_at(fn_lbl, 1), 116)) and al_bool(al_num_eq(al_at(fn_lbl, 2), 95)))
                                                                                            )
                                                                                        )
                                                                                    )
                                                                                    if al_truthy(noguard_p)
                                                                                    else None
                                                                                ))
                                                                        )
                                                                )(xa_be_x64_sw_prefix_cands(rest, {}, forbid_wm, 0, None))
                                                        )((61496 | spill_m))
                                                )(nth(3, sp))
                                        )(nth(2, sp))
                                )(nth(1, sp))
                        )(nth(0, sp))
                    )
            )(xa_be_x64_sw_split_pro(ir, 0, None, None, 0, 0))
        ),
        air_l_fn,
        fr
    )

# Backwards-compatible 5-argument entry point for early-exit prologue shrink-wrapping.
def xa_be_x64_shrink_wrap(ir, fr, fn_lbl, noguard_p, cmod):
    return xa_be_x64_shrink_wrap_ex(ir, None, fr, fn_lbl, noguard_p, None, None, cmod)

# Collect the label set of the maximal trailing all-cold suffix of `ord` (non-entry `(attrs cold)` blocks only;
# excludes `bjoin-m` boolean-join blocks so hot paths like `numberp` fixnum joins stay frameless under `cold-call-wrap`).
def xa_be_x64_cold_lbl_set(ord, blks, bjoin_m, blk_lbl_map, m):
    if (ord is None):
        return m
    else:
        bid = head(ord)
        blk = xa_air_v_blk_at(blks, bid)
        cold_p = (
            (xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold") if pairp(xa_air_blk_attrs(blk)) else None)
            if (not al_num_eq(bid, 0))
            else None
        )
        return xa_be_x64_cold_lbl_set(tail(ord), blks, bjoin_m, blk_lbl_map, (
            map_put(({} if (m is None) else m), xa_be_x64_block_label(blk_lbl_map, bid), True)
            if al_truthy(cold_p)
            else None
        ))

# Collect local labels whose entire block is a bare external tailcall `(0 L) (7 ext)` (which `xa-peephole-o2` would
# otherwise thread from `(5 cc L)` into an illegal cross-function `jcc`).
def xa_be_x64_ext_tail_lbls(xs, m):
    if ((xs is None) or (tail(xs) is None)):
        return m
    else:
        i0 = head(xs)
        i1 = head(tail(xs))
        if (al_num_eq(head(i0), 0) and
            al_truthy(xa_be_x64_peep_local_lbl_p(nth(1, i0))) and
            al_num_eq(head(i1), 7) and
            (not al_truthy(xa_be_x64_peep_local_lbl_p(nth(1, i1)))) and
            (not al_equal(nth(1, i1), "rt_tail_guard")) and
            (not al_equal(nth(1, i1), "rt_tail_guard_chk"))):
            return xa_be_x64_ext_tail_lbls(tail(xs), map_put(m, nth(1, i0), nth(1, i1)))
        else:
            return xa_be_x64_ext_tail_lbls(tail(xs), m)

# Scan up to `k` straight-line instructions ending in `(21)` (`ret`), returning `(cons body rest)` or nil.
def xa_be_x64_scan_short_ret(xs, k, acc):
    if (xs is None):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        if al_num_eq(op, 21):
            return cons(reverse(cons(ins, acc)), tail(xs))
        elif ((k <= 0) or
            al_num_eq(op, 0) or
            al_num_eq(op, 5) or
            al_num_eq(op, 6) or
            al_num_eq(op, 7) or
            al_num_eq(op, 8) or
            al_num_eq(op, 9) or
            al_num_eq(op, 59) or
            al_num_eq(op, 60) or
            al_num_eq(op, 75) or
            al_num_eq(op, 186)):
            return None
        else:
            return xa_be_x64_scan_short_ret(tail(xs), al_wrap((k - 1)), cons(ins, acc))

# Rewrite `(5 cc L_tail); <short-ret>` where `L_tail` is a bare external tailcall `(7 ext)` into
# `(5 inv-cc L_ret); (7 ext); (0 L_ret); <short-ret>` so downstream jump threading never emits cross-function `jcc`.
def xa_be_x64_fix_ext_jcc_loop(xs, tail_m, cmod, acc):
    if (xs is None):
        return cons(reverse(acc), cmod)
    else:
        ins = head(xs)
        if (al_num_eq(head(ins), 5) and (nth(2, ins) in tail_m)):
            sr = xa_be_x64_scan_short_ret(tail(xs), 6, None)
            if (sr is None):
                return xa_be_x64_fix_ext_jcc_loop(tail(xs), tail_m, cmod, cons(ins, acc))
            else:
                lp = xa_cmod_label(".Lxt_", cmod)
                rlbl = head(lp)
                cmod1 = tail(lp)
                ext = tail_m.get(nth(2, ins))
                inv = xa_be_x64_invert_cc(nth(1, ins))
                acc1 = xa_rev_prepend(head(sr), cons([0, rlbl], cons([7, ext], cons([5, inv, rlbl], acc))))
                return xa_be_x64_fix_ext_jcc_loop(tail(sr), tail_m, cmod1, acc1)
        else:
            return xa_be_x64_fix_ext_jcc_loop(tail(xs), tail_m, cmod, cons(ins, acc))

# Collect local labels targeted by a conditional jump `(5/6 cc L)` in `xs` that are in `tail-m`.
def xa_be_x64_ext_jcc_used(xs, tail_m, m):
    if (xs is None):
        return m
    else:
        ins = head(xs)
        return xa_be_x64_ext_jcc_used(tail(xs), tail_m, (
            map_put(m, nth(2, ins), True)
            if ((al_num_eq(head(ins), 5) or al_num_eq(head(ins), 6)) and (nth(2, ins) in tail_m))
            else m
        ))

# Insert `(163 11 11)` (`xor r11d, r11d`, zero-latency 3B scratch zero) at any remaining bare `(0 L) (7 ext)` block
# targeted by a `jcc` so downstream `xa-peephole-o2` never threads `jcc L` into an illegal cross-function `jcc ext`.
def xa_be_x64_guard_ext_tails(xs, guard_m, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        return xa_be_x64_guard_ext_tails(tail(xs), guard_m, (
            cons([163, 11, 11], cons(ins, acc))
            if (al_num_eq(head(ins), 0) and (nth(1, ins) in guard_m))
            else cons(ins, acc)
        ))

# Eliminate `(5 cc L)` branches to empty external-tailcall labels in frameless (or remapper-stripped) functions.
def xa_be_x64_fix_ext_jcc(ir, fr, cmod, stripped_p):
    if (not (al_truthy(stripped_p) or al_truthy(xa_be_x64_fr_frameless_p(fr)))):
        return cons(ir, cmod)
    else:
        tm = xa_be_x64_ext_tail_lbls(ir, {})
        if al_num_eq(al_len(tm), 0):
            return cons(ir, cmod)
        else:
            r1 = xa_be_x64_fix_ext_jcc_loop(ir, tm, cmod, None)
            ir1 = head(r1)
            gm = xa_be_x64_ext_jcc_used(ir1, tm, {})
            return cons((ir1 if al_num_eq(al_len(gm), 0) else xa_be_x64_guard_ext_tails(ir1, gm, None)), tail(r1))

# Map SysV GPR parameter count `0..6` to its 16-bit incoming argument register mask (`rdi,rsi,rdx,rcx,r8,r9`).
def xa_be_x64_ccw_entry_mask(gcnt):
    __xar_case_k = gcnt
    if al_equal(__xar_case_k, 0):
        return 0
    elif al_equal(__xar_case_k, 1):
        return 128
    elif al_equal(__xar_case_k, 2):
        return 192
    elif al_equal(__xar_case_k, 3):
        return 196
    elif al_equal(__xar_case_k, 4):
        return 198
    elif al_equal(__xar_case_k, 5):
        return 454
    else:
        return 966

# True when a cold-suffix block `xs` has zero calls, touches neither `rsp` nor `rbp` (except canonical epilogue
# ops/cs-restores), and ends with an unconditional transfer before the next label (so it stays frameless in `hot-ir`).
# local
def xa_be_x64_ccw_blk_callfree_p(xs, last_op):
    if (xs is None):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        if al_num_eq(op, 0):
            return (
                al_bool(al_num_eq(last_op, 7)) or
                (
                    al_bool(al_num_eq(last_op, 8)) or
                    (al_bool(al_num_eq(last_op, 21)) or al_bool(al_num_eq(last_op, 60)))
                )
            )
        elif (al_num_eq(op, 21) or
            al_equal(ins, [1, 4, 5]) or
            al_equal(ins, [19, 5]) or
            (al_num_eq(op, 2) and
                al_num_eq(nth(2, ins), 5) and
                al_truthy((
                    lambda d:
                        (
                            al_bool(al_num_eq(d, 3)) or
                            (
                                al_bool(al_num_eq(d, 12)) or
                                (al_bool(al_num_eq(d, 13)) or (al_bool(al_num_eq(d, 14)) or al_bool(al_num_eq(d, 15))))
                            )
                        )
                )(nth(1, ins))))):
            return xa_be_x64_ccw_blk_callfree_p(tail(xs), op)
        else:
            gm = xa_be_x64_ccw_ins_gpr_mask(ins)
            if ((gm >= 0) and al_num_eq((gm & 48), 0)):
                return xa_be_x64_ccw_blk_callfree_p(tail(xs), op)
            else:
                return None

# Split at the first frame-needing cold boundary only if the hot prefix contains no calls and cannot fall through.
def xa_be_x64_ccw_split_cold_loop(xs, cold_m, seen_cold, acc):
    if (xs is None):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        __xar_case_k = op
        if al_equal(__xar_case_k, 9) or al_equal(__xar_case_k, 59):
            return None
        elif al_equal(__xar_case_k, 0):
            sc = (seen_cold if al_truthy(seen_cold) else al_bool((nth(1, ins) in cold_m)))
            if (al_truthy(sc) and (not al_truthy(xa_be_x64_ccw_blk_callfree_p(tail(xs), -1)))):
                return (
                    (lambda __xar_k: (cons(reverse(acc), xs) if al_equal(__xar_k, 7) or al_equal(__xar_k, 8) or al_equal(__xar_k, 21) or al_equal(__xar_k, 60) or al_equal(__xar_k, 75) else None))(head(head(acc)))
                    if pairp(acc)
                    else None
                )
            else:
                return xa_be_x64_ccw_split_cold_loop(tail(xs), cold_m, sc, cons(ins, acc))
        else:
            return xa_be_x64_ccw_split_cold_loop(tail(xs), cold_m, seen_cold, cons(ins, acc))

# Backwards-compatible 3-arg wrapper for `xa-be-x64-ccw-split-cold-loop`.
def xa_be_x64_ccw_split_cold(xs, cold_m, acc):
    return xa_be_x64_ccw_split_cold_loop(xs, cold_m, None, acc)

# Split `hot-ir` into `(list pre-pro pro-frame hot-body cs-offs)` where `pro-frame` is strictly the stack frame
# setup (counted with `n-tot == |cs-offs|` or uncounted with raw saves) and `cs-offs` is `((cs . rbp-off) ...)`.
def xa_be_x64_ccw_split_pro(xs, phase, pre_acc, pro_acc, n_hdr, cs_offs):
    if (xs is None):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        __xar_case_k = phase
        if al_equal(__xar_case_k, 0):
            if (al_num_eq(op, 0) or
                al_equal(ins, [70, 11, 504]) or
                al_equal(ins, [22, 4, 11]) or
                al_equal(ins, [5, "be", "rt_sb_stack_err"])):
                return xa_be_x64_ccw_split_pro(tail(xs), 0, cons(ins, pre_acc), pro_acc, n_hdr, cs_offs)
            elif al_equal(ins, [18, 5]):
                return xa_be_x64_ccw_split_pro(tail(xs), 1, pre_acc, cons(ins, pro_acc), n_hdr, cs_offs)
            else:
                return None
        elif al_equal(__xar_case_k, 1):
            if al_equal(ins, [1, 5, 4]):
                return xa_be_x64_ccw_split_pro(tail(xs), 2, pre_acc, cons(ins, pro_acc), n_hdr, cs_offs)
            else:
                return None
        elif al_equal(__xar_case_k, 2):
            if (al_num_eq(op, 20) and numberp(nth(1, ins)) and (nth(1, ins) >= 0)):
                return xa_be_x64_ccw_split_pro(tail(xs), 3, pre_acc, cons(ins, pro_acc), nth(1, ins), cs_offs)
            else:
                return None
        elif al_equal(__xar_case_k, 3):
            if (al_num_eq(op, 18) and
                al_truthy((
                    lambda r:
                        (al_bool(al_num_eq(r, 3)) or (al_bool(al_num_eq(r, 14)) or al_bool(al_num_eq(r, 15))))
                )(nth(1, ins)))):
                off = al_wrap((-16 - al_wrap((8 * xa_list_len(cs_offs)))))
                return xa_be_x64_ccw_split_pro(tail(xs), 3, pre_acc, cons(ins, pro_acc), n_hdr, cons(cons(nth(1, ins), off), cs_offs))
            elif al_equal(ins, [20, 7]):
                return None
            elif (al_num_eq(op, 12) and al_num_eq(nth(1, ins), 4)):
                return xa_be_x64_ccw_split_pro(tail(xs), 4, pre_acc, cons(ins, pro_acc), n_hdr, cs_offs)
            else:
                return xa_be_x64_ccw_split_pro(xs, 4, pre_acc, pro_acc, n_hdr, cs_offs)
        elif al_equal(__xar_case_k, 4):
            if (al_num_eq(n_hdr, 0) and
                al_num_eq(op, 3) and
                al_num_eq(nth(1, ins), 5) and
                (nth(2, ins) < -8) and
                al_truthy((
                    lambda r:
                        (al_bool(al_num_eq(r, 3)) or (al_bool(al_num_eq(r, 14)) or al_bool(al_num_eq(r, 15))))
                )(nth(3, ins)))):
                return xa_be_x64_ccw_split_pro(tail(xs), 4, pre_acc, cons(ins, pro_acc), n_hdr, cons(cons(nth(3, ins), nth(2, ins)), cs_offs))
            elif (al_num_eq(op, 142) and
                al_num_eq(nth(1, ins), 5) and
                (nth(2, ins) < -8) and
                al_equal(nth(3, ins), 7)):
                return None
            else:
                cs_fwd = reverse(cs_offs)
                if (al_num_eq(n_hdr, 0) or al_num_eq(n_hdr, xa_list_len(cs_fwd))):
                    return [reverse(pre_acc), reverse(pro_acc), xs, cs_fwd]
                else:
                    return None
        else:
            return None

# Prepend `n` nil-slot pushes `(20 7)` onto `acc`.
# local
def xa_be_x64_ccw_push_nils(n, acc):
    if (n <= 0):
        return acc
    else:
        return xa_be_x64_ccw_push_nils(al_wrap((n - 1)), cons([20, 7], acc))

# Restore a `gcd`-shortened cold prologue `(20 k-cs) ... (12 4 sub)` to full `(20 n-tot) ... (20 7)*extra [(12 4 ns)]`
# so `.Lhc_` never sets MIR running-count bit 1024 and `.Lch_` merges cleanly back into frameless hot blocks.
# local
def xa_be_x64_ccw_unroll_gcd_pro(xs, n_tot, extra, acc):
    if (xs is None):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        if al_num_eq(op, 20):
            return xa_be_x64_ccw_unroll_gcd_pro(tail(xs), n_tot, extra, cons([20, n_tot], acc))
        elif (al_num_eq(op, 12) and al_num_eq(nth(1, ins), 4) and (tail(xs) is None)):
            ns = al_wrap((nth(2, ins) - al_wrap((8 * extra))))
            if (ns < 0):
                return None
            else:
                a1 = xa_be_x64_ccw_push_nils(extra, acc)
                return reverse((cons([12, 4, ns], a1) if (ns > 0) else a1))
        else:
            return xa_be_x64_ccw_unroll_gcd_pro(tail(xs), n_tot, extra, cons(ins, acc))

# Collect all label definitions `(0 lbl)` in `xs` into map `m`.
def xa_be_x64_ccw_collect_lbls(xs, m):
    if (xs is None):
        return m
    else:
        ins = head(xs)
        return xa_be_x64_ccw_collect_lbls(tail(xs), (map_put(m, nth(1, ins), True) if al_num_eq(head(ins), 0) else m))

# Build a lookup map of callee-saved GPR ids present in `cs-offs`.
def xa_be_x64_ccw_cs_set(cs_offs, m):
    if (cs_offs is None):
        return m
    else:
        return xa_be_x64_ccw_cs_set(tail(cs_offs), map_put(m, head(head(cs_offs)), True))

# Peel leading `(1 cs arg)` entry-parameter copies from `hot-body`, returning `(cons entry-copy-m rest)`.
def xa_be_x64_ccw_peel_entry_copies(xs, cs_set, copy_m):
    if (xs is None):
        return cons(copy_m, xs)
    else:
        ins = head(xs)
        if (al_num_eq(head(ins), 1) and
            (nth(1, ins) in cs_set) and
            (not (nth(1, ins) in copy_m)) and
            al_truthy((
                lambda s:
                    (
                        al_bool(al_num_eq(s, 0)) or
                        (
                            al_bool(al_num_eq(s, 1)) or
                            (
                                al_bool(al_num_eq(s, 2)) or
                                (
                                    al_bool(al_num_eq(s, 6)) or
                                    (al_bool(al_num_eq(s, 7)) or (al_bool(al_num_eq(s, 8)) or al_bool(al_num_eq(s, 9))))
                                )
                            )
                        )
                    )
            )(nth(2, ins)))):
            return xa_be_x64_ccw_peel_entry_copies(tail(xs), cs_set, map_put(copy_m, nth(1, ins), nth(2, ins)))
        else:
            return cons(copy_m, xs)

# Verify `cold-ir` contains at least one `call` and no nested frame ops, catch/MV ops, or indirect jumps.
def xa_be_x64_ccw_check_cold(xs, has_call):
    if (xs is None):
        return has_call
    else:
        ins = head(xs)
        op = head(ins)
        if al_num_eq(op, 9):
            return xa_be_x64_ccw_check_cold(tail(xs), True)
        elif (al_num_eq(op, 53) or
            al_num_eq(op, 59) or
            al_num_eq(op, 60) or
            al_num_eq(op, 103) or
            al_num_eq(op, 104) or
            al_equal(ins, [18, 5]) or
            al_equal(ins, [1, 5, 4]) or
            (al_num_eq(op, 71) and (al_num_eq(nth(1, ins), 208) or al_num_eq(nth(1, ins), 224))) or
            (al_num_eq(op, 70) and al_num_eq(nth(2, ins), 224))):
            return None
        else:
            return xa_be_x64_ccw_check_cold(tail(xs), has_call)

# Match a canonical epilogue `[restore each (cs . off) in cs-offs]; (1 4 5); (19 5); (21)` at the head of `xs`,
# returning `(cons t tail-after-ret)` or nil on mismatch (wrapping in a pair so an empty tail `nil` is truthy).
def xa_be_x64_ccw_match_epi(xs, cs_offs):
    if pairp(cs_offs):
        if (pairp(xs) and al_equal(head(xs), [2, head(head(cs_offs)), 5, tail(head(cs_offs))])):
            return xa_be_x64_ccw_match_epi(tail(xs), tail(cs_offs))
        else:
            return None
    elif (pairp(xs) and
        al_equal(head(xs), [1, 4, 5]) and
        pairp(tail(xs)) and
        al_equal(nth(1, xs), [19, 5]) and
        pairp(tail(tail(xs))) and
        al_equal(nth(2, xs), [21])):
        return cons(True, tail(tail(tail(xs))))
    else:
        return None

# Return the 16-bit bitmask of GPRs read or written by a non-call, non-frame instruction, or -1 if disallowed.
def xa_be_x64_ccw_ins_gpr_mask(ins):
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, 0) or al_equal(__xar_case_k, 5) or al_equal(__xar_case_k, 6) or al_equal(__xar_case_k, 7) or al_equal(__xar_case_k, 8) or al_equal(__xar_case_k, 51) or al_equal(__xar_case_k, 191) or al_equal(__xar_case_k, 150):
        return 0
    elif al_equal(__xar_case_k, 4) or al_equal(__xar_case_k, 10) or al_equal(__xar_case_k, 11) or al_equal(__xar_case_k, 12) or al_equal(__xar_case_k, 13) or al_equal(__xar_case_k, 15) or al_equal(__xar_case_k, 16) or al_equal(__xar_case_k, 31) or al_equal(__xar_case_k, 32) or al_equal(__xar_case_k, 33) or al_equal(__xar_case_k, 34) or al_equal(__xar_case_k, 35) or al_equal(__xar_case_k, 36) or al_equal(__xar_case_k, 61) or al_equal(__xar_case_k, 62) or al_equal(__xar_case_k, 70) or al_equal(__xar_case_k, 137) or al_equal(__xar_case_k, 183) or al_equal(__xar_case_k, 138) or al_equal(__xar_case_k, 207) or al_equal(__xar_case_k, 141):
        return al_wrap((1 << (nth(1, ins) & 63)))
    elif al_equal(__xar_case_k, 17) or al_equal(__xar_case_k, 71) or al_equal(__xar_case_k, 79) or al_equal(__xar_case_k, 92) or al_equal(__xar_case_k, 140):
        return al_wrap((1 << (nth(2, ins) & 63)))
    elif al_equal(__xar_case_k, 1) or al_equal(__xar_case_k, 22) or al_equal(__xar_case_k, 23) or al_equal(__xar_case_k, 24) or al_equal(__xar_case_k, 25) or al_equal(__xar_case_k, 26) or al_equal(__xar_case_k, 27) or al_equal(__xar_case_k, 28) or al_equal(__xar_case_k, 263) or al_equal(__xar_case_k, 29) or al_equal(__xar_case_k, 30) or al_equal(__xar_case_k, 37) or al_equal(__xar_case_k, 56) or al_equal(__xar_case_k, 69) or al_equal(__xar_case_k, 77) or al_equal(__xar_case_k, 78) or al_equal(__xar_case_k, 189) or al_equal(__xar_case_k, 139) or al_equal(__xar_case_k, 163):
        return (al_wrap((1 << (nth(1, ins) & 63))) | al_wrap((1 << (nth(2, ins) & 63))))
    elif al_equal(__xar_case_k, 2) or al_equal(__xar_case_k, 14) or al_equal(__xar_case_k, 38) or al_equal(__xar_case_k, 135) or al_equal(__xar_case_k, 143) or al_equal(__xar_case_k, 245) or al_equal(__xar_case_k, 261):
        return (al_wrap((1 << (nth(1, ins) & 63))) | al_wrap((1 << (nth(2, ins) & 63))))
    elif al_equal(__xar_case_k, 3) or al_equal(__xar_case_k, 39) or al_equal(__xar_case_k, 136) or al_equal(__xar_case_k, 144):
        return (al_wrap((1 << (nth(1, ins) & 63))) | al_wrap((1 << (nth(3, ins) & 63))))
    elif al_equal(__xar_case_k, 142):
        return al_wrap((1 << (nth(1, ins) & 63)))
    elif al_equal(__xar_case_k, 76) or al_equal(__xar_case_k, 145):
        return (al_wrap((1 << (nth(2, ins) & 63))) | al_wrap((1 << (nth(3, ins) & 63))))
    elif al_equal(__xar_case_k, 40) or al_equal(__xar_case_k, 42) or al_equal(__xar_case_k, 44) or al_equal(__xar_case_k, 187) or al_equal(__xar_case_k, 120) or al_equal(__xar_case_k, 148) or al_equal(__xar_case_k, 246) or al_equal(__xar_case_k, 247):
        return (al_wrap((1 << (nth(1, ins) & 63))) | (al_wrap((1 << (nth(2, ins) & 63))) | al_wrap((1 << (nth(3, ins) & 63)))))
    elif al_equal(__xar_case_k, 41) or al_equal(__xar_case_k, 43) or al_equal(__xar_case_k, 45) or al_equal(__xar_case_k, 188) or al_equal(__xar_case_k, 190) or al_equal(__xar_case_k, 248):
        return (al_wrap((1 << (nth(1, ins) & 63))) | (al_wrap((1 << (nth(2, ins) & 63))) | al_wrap((1 << (nth(3, ins) & 63)))))
    else:
        return -1

# Validate `hot-body` (after entry param copies): zero calls, only canonical epilogue `ret` exits, only aligned 8B
# raw `[rbp-off]` slots below `gc-floor`, and collect `(list used-mask raw-slot-map hc-tgt-map)` or nil on bail.
def xa_be_x64_ccw_scan_hot(xs, cs_offs, gc_floor, cold_lbls, hot_lbls, used_m, raw_m, hc_m):
    if (xs is None):
        return [used_m, raw_m, hc_m]
    else:
        epi_res = xa_be_x64_ccw_match_epi(xs, cs_offs)
        if (not (epi_res is None)):
            return xa_be_x64_ccw_scan_hot(tail(epi_res), cs_offs, gc_floor, cold_lbls, hot_lbls, (used_m | 1), raw_m, hc_m)
        else:
            ins = head(xs)
            op = head(ins)
            if (al_num_eq(op, 9) or
                al_num_eq(op, 21) or
                al_num_eq(op, 59) or
                al_num_eq(op, 60) or
                al_num_eq(op, 75) or
                al_num_eq(op, 186) or
                (al_num_eq(op, 71) and (al_num_eq(nth(1, ins), 208) or al_num_eq(nth(1, ins), 224))) or
                (al_num_eq(op, 70) and al_num_eq(nth(2, ins), 224))):
                return None
            elif (al_num_eq(op, 5) or al_num_eq(op, 6)):
                tgt = nth(2, ins)
                if (tgt in cold_lbls):
                    return xa_be_x64_ccw_scan_hot(tail(xs), cs_offs, gc_floor, cold_lbls, hot_lbls, used_m, raw_m, map_put(hc_m, tgt, True))
                elif (tgt in hot_lbls):
                    return xa_be_x64_ccw_scan_hot(tail(xs), cs_offs, gc_floor, cold_lbls, hot_lbls, used_m, raw_m, hc_m)
                else:
                    return None
            elif (al_num_eq(op, 7) or al_num_eq(op, 8)):
                tgt = nth(1, ins)
                if (tgt in cold_lbls):
                    return xa_be_x64_ccw_scan_hot(tail(xs), cs_offs, gc_floor, cold_lbls, hot_lbls, used_m, raw_m, map_put(hc_m, tgt, True))
                elif (tgt in hot_lbls):
                    return xa_be_x64_ccw_scan_hot(tail(xs), cs_offs, gc_floor, cold_lbls, hot_lbls, used_m, raw_m, hc_m)
                else:
                    return None
            elif (al_num_eq(op, 2) and al_num_eq(nth(2, ins), 5)):
                r = nth(1, ins)
                off = nth(3, ins)
                if ((off < gc_floor) and
                    al_num_eq((off & 7), 0) and
                    (not al_num_eq(r, 4)) and
                    (not al_num_eq(r, 5))):
                    return xa_be_x64_ccw_scan_hot(tail(xs), cs_offs, gc_floor, cold_lbls, hot_lbls, (used_m | al_wrap((1 << (r & 63)))), map_put(raw_m, off, True), hc_m)
                else:
                    return None
            elif (al_num_eq(op, 3) and al_num_eq(nth(1, ins), 5)):
                off = nth(2, ins)
                r = nth(3, ins)
                if ((off < gc_floor) and
                    al_num_eq((off & 7), 0) and
                    (not al_num_eq(r, 4)) and
                    (not al_num_eq(r, 5))):
                    return xa_be_x64_ccw_scan_hot(tail(xs), cs_offs, gc_floor, cold_lbls, hot_lbls, (used_m | al_wrap((1 << (r & 63)))), map_put(raw_m, off, True), hc_m)
                else:
                    return None
            elif (al_num_eq(op, 142) and al_num_eq(nth(1, ins), 5)):
                off = nth(2, ins)
                if ((off < gc_floor) and al_num_eq((off & 7), 0)):
                    return xa_be_x64_ccw_scan_hot(tail(xs), cs_offs, gc_floor, cold_lbls, hot_lbls, used_m, map_put(raw_m, off, True), hc_m)
                else:
                    return None
            else:
                gm = xa_be_x64_ccw_ins_gpr_mask(ins)
                if ((gm < 0) or (not al_num_eq((gm & 48), 0))):
                    return None
                else:
                    return xa_be_x64_ccw_scan_hot(tail(xs), cs_offs, gc_floor, cold_lbls, hot_lbls, (used_m | gm), raw_m, hc_m)

# Assign free caller-saved GPRs to every saved callee-saved register in `cs-offs` (reusing untouched entry-copy
# argument registers first so entry moves disappear completely); returns `(list cs-remap taken-m)` or nil.
def xa_be_x64_ccw_assign_cs(cs_offs, entry_copy_m, used_m, entry_arg_m, taken_m, cs_remap):
    if (cs_offs is None):
        return [cs_remap, taken_m]
    else:
        cs = head(head(cs_offs))
        pref = entry_copy_m.get(cs)
        pref_ok = (
            al_bool((not (pref is None))) and
            al_bool(al_num_eq(((used_m | taken_m) & al_wrap((1 << (pref & 63)))), 0))
        )
        pick = (
            pref
            if al_truthy(pref_ok)
            else xa_be_x64_lv_pick_free_sc(-1, (used_m | (entry_arg_m | taken_m)), [10, 8, 9, 7, 6, 2, 1])
        )
        if (pick < 0):
            return None
        else:
            return xa_be_x64_ccw_assign_cs(tail(cs_offs), entry_copy_m, used_m, entry_arg_m, (taken_m | al_wrap((1 << (pick & 63)))), map_put(cs_remap, cs, pick))

# Assign free caller-saved GPRs to every raw `[rbp-off]` slot in `raw-offs`; returns `raw-remap` (`off -> reg`) or nil.
def xa_be_x64_ccw_assign_raw(raw_offs, used_m, entry_arg_m, taken_m, raw_remap):
    if (raw_offs is None):
        return raw_remap
    else:
        off = head(raw_offs)
        pick = xa_be_x64_lv_pick_free_sc(-1, (used_m | (entry_arg_m | taken_m)), [8, 9, 10, 7, 6, 2, 1])
        if (pick < 0):
            return None
        else:
            return xa_be_x64_ccw_assign_raw(tail(raw_offs), used_m, entry_arg_m, (taken_m | al_wrap((1 << (pick & 63)))), map_put(raw_remap, off, pick))

# Check that every cold target in `hc-m` is flags-dead on entry (safe after `pro-frame`'s `sub rsp`).
def xa_be_x64_ccw_cold_fdead_ok_p(xs, hc_m):
    if (xs is None):
        return True
    elif (al_num_eq(head(head(xs)), 0) and (nth(1, head(xs)) in hc_m)):
        return (
            xa_be_x64_ccw_cold_fdead_ok_p(tail(xs), hc_m)
            if al_truthy(xa_be_x64_peep_flags_dead_next_p(tail(xs), None, 12))
            else None
        )
    else:
        return xa_be_x64_ccw_cold_fdead_ok_p(tail(xs), hc_m)

# Allocate `.Lhc_` hot-to-cold bridge labels for every target label in `tgts`.
def xa_be_x64_ccw_alloc_hc(tgts, m, cmod):
    if (tgts is None):
        return cons(m, cmod)
    else:
        lp = xa_cmod_label(".Lhc_", cmod)
        return xa_be_x64_ccw_alloc_hc(tail(tgts), map_put(m, head(tgts), head(lp)), tail(lp))

# Return true when `r11` (bit 2048) is provably dead on entry to `xs` (checked conservatively via straight-line
# kills/exits and `lv-in` at branch/label targets).
def xa_be_x64_ccw_r11_dead_p(xs, lv_l2b, lv_in, fuel):
    if ((fuel <= 0) or (xs is None)):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        if al_num_eq(op, 21):
            return True
        elif (al_num_eq(op, 0) or al_num_eq(op, 7) or al_num_eq(op, 8)):
            bid = lv_l2b.get(nth(1, ins))
            return (al_bool((not (bid is None))) and al_bool(al_num_eq((xa_be_x64_lv_get(lv_in, bid) & 2048), 0)))
        elif (al_num_eq(op, 5) or al_num_eq(op, 6)):
            bid = lv_l2b.get(nth(2, ins))
            return (
                (
                    xa_be_x64_ccw_r11_dead_p(tail(xs), lv_l2b, lv_in, al_wrap((fuel - 1)))
                    if al_num_eq((xa_be_x64_lv_get(lv_in, bid) & 2048), 0)
                    else None
                )
                if (not (bid is None))
                else None
            )
        elif ((al_num_eq(op, 4) or al_num_eq(op, 15) or al_num_eq(op, 16) or al_num_eq(op, 70)) and
            al_num_eq(nth(1, ins), 11)):
            return True
        elif ((al_num_eq(op, 1) or
                al_num_eq(op, 2) or
                al_num_eq(op, 14) or
                al_num_eq(op, 38) or
                al_num_eq(op, 135) or
                al_num_eq(op, 143) or
                al_num_eq(op, 245) or
                al_num_eq(op, 261)) and
            al_num_eq(nth(1, ins), 11) and
            (not al_num_eq(nth(2, ins), 11))):
            return True
        elif (al_num_eq(op, 163) and al_num_eq(nth(1, ins), 11) and al_num_eq(nth(2, ins), 11)):
            return True
        else:
            gm = xa_be_x64_ccw_ins_gpr_mask(ins)
            if ((gm >= 0) and al_num_eq((gm & 2048), 0)):
                return xa_be_x64_ccw_r11_dead_p(tail(xs), lv_l2b, lv_in, al_wrap((fuel - 1)))
            else:
                return None

# Compute the union of `lv-in` register bitmasks across all cold entry labels in `tgts` (65535 if any is missing).
def xa_be_x64_ccw_cold_live_u(tgts, lv_l2b, lv_in, acc):
    if (tgts is None):
        return acc
    else:
        bid = lv_l2b.get(head(tgts))
        if (bid is None):
            return 65535
        else:
            return xa_be_x64_ccw_cold_live_u(tail(tgts), lv_l2b, lv_in, (acc | xa_be_x64_lv_get(lv_in, bid)))

# Compute the 16-bit mask of all hot caller-saved registers assigned in map `m`.
def xa_be_x64_ccw_vals_mask(ks, m, acc):
    if (ks is None):
        return acc
    else:
        return xa_be_x64_ccw_vals_mask(tail(ks), m, (acc | al_wrap((1 << (m.get(head(ks)) & 63)))))

# Rewrite `hot-body` to run 100% frameless: drop canonical epilogues, remap `cs -> hot[cs]`, promote raw slots to
# their assigned caller-saved GPRs (folding `(2 11 5 off) (10 11 imm)` into `(10 hot[off] imm)` when `r11` is dead),
# and redirect cold branches to `.Lhc_` bridges.
def xa_be_x64_ccw_rw_hot(xs, cs_offs, cs_remap, raw_remap, hc_lbl_m, lv_l2b, lv_in, acc):
    if (xs is None):
        return reverse(acc)
    else:
        epi_res = xa_be_x64_ccw_match_epi(xs, cs_offs)
        if (not (epi_res is None)):
            return xa_be_x64_ccw_rw_hot(tail(epi_res), cs_offs, cs_remap, raw_remap, hc_lbl_m, lv_l2b, lv_in, cons([21], acc))
        else:
            ins = head(xs)
            op = head(ins)
            if ((al_num_eq(op, 5) or al_num_eq(op, 6)) and (nth(2, ins) in hc_lbl_m)):
                return xa_be_x64_ccw_rw_hot(tail(xs), cs_offs, cs_remap, raw_remap, hc_lbl_m, lv_l2b, lv_in, cons([op, nth(1, ins), hc_lbl_m.get(nth(2, ins))], acc))
            elif ((al_num_eq(op, 7) or al_num_eq(op, 8)) and (nth(1, ins) in hc_lbl_m)):
                return xa_be_x64_ccw_rw_hot(tail(xs), cs_offs, cs_remap, raw_remap, hc_lbl_m, lv_l2b, lv_in, cons([op, hc_lbl_m.get(nth(1, ins))], acc))
            elif (al_num_eq(op, 3) and al_num_eq(nth(1, ins), 5) and (nth(2, ins) in raw_remap)):
                hr = raw_remap.get(nth(2, ins))
                sr = xa_be_x64_rcs_r(nth(3, ins), cs_remap)
                return xa_be_x64_ccw_rw_hot(tail(xs), cs_offs, cs_remap, raw_remap, hc_lbl_m, lv_l2b, lv_in, (acc if al_num_eq(hr, sr) else cons([1, hr, sr], acc)))
            elif (al_num_eq(op, 142) and al_num_eq(nth(1, ins), 5) and (nth(2, ins) in raw_remap)):
                return xa_be_x64_ccw_rw_hot(tail(xs), cs_offs, cs_remap, raw_remap, hc_lbl_m, lv_l2b, lv_in, cons([4, raw_remap.get(nth(2, ins)), nth(3, ins)], acc))
            elif (al_num_eq(op, 2) and al_num_eq(nth(2, ins), 5) and (nth(3, ins) in raw_remap)):
                dr = xa_be_x64_rcs_r(nth(1, ins), cs_remap)
                hr = raw_remap.get(nth(3, ins))
                if (al_num_eq(dr, 11) and
                    pairp(tail(xs)) and
                    al_num_eq(head(head(tail(xs))), 10) and
                    al_num_eq(nth(1, head(tail(xs))), 11) and
                    al_truthy(xa_be_x64_ccw_r11_dead_p(tail(tail(xs)), lv_l2b, lv_in, 16))):
                    return xa_be_x64_ccw_rw_hot(tail(tail(xs)), cs_offs, cs_remap, raw_remap, hc_lbl_m, lv_l2b, lv_in, cons([10, hr, nth(2, head(tail(xs)))], acc))
                else:
                    return xa_be_x64_ccw_rw_hot(tail(xs), cs_offs, cs_remap, raw_remap, hc_lbl_m, lv_l2b, lv_in, (acc if al_num_eq(dr, hr) else cons([1, dr, hr], acc)))
            else:
                rw = xa_be_x64_rcs_subst_ins(ins, cs_remap)
                return xa_be_x64_ccw_rw_hot(tail(xs), cs_offs, cs_remap, raw_remap, hc_lbl_m, lv_l2b, lv_in, (acc if al_eq(rw, sym("drop")) else cons(rw, acc)))

# Compute the 16-bit mask of all callee-saved registers present in `cs-offs`.
def xa_be_x64_ccw_cs_mask(cs_offs, acc):
    if (cs_offs is None):
        return acc
    else:
        return xa_be_x64_ccw_cs_mask(tail(cs_offs), (acc | al_wrap((1 << (head(head(cs_offs)) & 63)))))

# Return `(cons must-dm may-dm)` for one instruction masked to `cs-all-m` (conditional or unmodeled ops update may-only).
def xa_be_x64_ccw_ins_cs_def(ins, cs_all_m):
    op = head(ins)
    if (al_num_eq(op, 76) or al_num_eq(op, 140) or al_num_eq(op, 145)):
        return cons(0, (al_wrap((1 << (nth(2, ins) & 63))) & cs_all_m))
    else:
        dm = xa_be_x64_rcs_def_mask(ins, None)
        if al_num_eq(dm, 65535):
            return cons(0, cs_all_m)
        else:
            m = (dm & cs_all_m)
            return cons(m, m)

# Propagate one `(must, may)` state into a target label map entry, returning `(list reach-m must-m may-m chg)`.
def xa_be_x64_ccw_def_edge(lbl, cur_must, cur_may, reach_m, must_m, may_m, chg):
    if (not (lbl in reach_m)):
        return [map_put(reach_m, lbl, True), map_put(must_m, lbl, cur_must), map_put(may_m, lbl, cur_may), True]
    else:
        om = must_m.get(lbl)
        oy = may_m.get(lbl)
        nm = (om & cur_must)
        ny = (oy | cur_may)
        if (al_num_eq(nm, om) and al_num_eq(ny, oy)):
            return [reach_m, must_m, may_m, chg]
        else:
            return [reach_m, map_put(must_m, lbl, nm), map_put(may_m, lbl, ny), True]

# Seed `reach-m`/`must-m`/`may-m` for cold-to-hot return labels in `ch-ks` (each `.Lch_` restores all GC roots).
def xa_be_x64_ccw_def_seed_ch(ch_ks, cs_all_m, reach_m, must_m, may_m):
    if (ch_ks is None):
        return [reach_m, must_m, may_m]
    else:
        lh = head(ch_ks)
        return xa_be_x64_ccw_def_seed_ch(tail(ch_ks), cs_all_m, map_put(reach_m, lh, True), map_put(must_m, lh, cs_all_m), map_put(may_m, lh, cs_all_m))

# Run one forward pass over `hot-body` propagating must-def and may-def masks across hot labels and `.Lhc_` edges.
def xa_be_x64_ccw_def_pass(xs, cs_offs, cs_all_m, cold_lbls, hot_lbls, reach_m, must_m, may_m, hc_r, hc_m, hc_y, reached, cur_m, cur_y, chg):
    if (xs is None):
        return [reach_m, must_m, may_m, hc_r, hc_m, hc_y, chg]
    else:
        epi_res = xa_be_x64_ccw_match_epi(xs, cs_offs)
        if (not (epi_res is None)):
            return xa_be_x64_ccw_def_pass(tail(epi_res), cs_offs, cs_all_m, cold_lbls, hot_lbls, reach_m, must_m, may_m, hc_r, hc_m, hc_y, None, 0, 0, chg)
        else:
            ins = head(xs)
            op = head(ins)
            if al_num_eq(op, 0):
                lbl = nth(1, ins)
                u = (
                    xa_be_x64_ccw_def_edge(lbl, cur_m, cur_y, reach_m, must_m, may_m, chg)
                    if al_truthy(reached)
                    else [reach_m, must_m, may_m, chg]
                )
                r1 = nth(0, u)
                m1 = nth(1, u)
                y1 = nth(2, u)
                c1 = nth(3, u)
                nr = al_bool((lbl in r1))
                return xa_be_x64_ccw_def_pass(tail(xs), cs_offs, cs_all_m, cold_lbls, hot_lbls, r1, m1, y1, hc_r, hc_m, hc_y, nr, (m1.get(lbl) if al_truthy(nr) else 0), (y1.get(lbl) if al_truthy(nr) else 0), c1)
            elif (not al_truthy(reached)):
                return xa_be_x64_ccw_def_pass(tail(xs), cs_offs, cs_all_m, cold_lbls, hot_lbls, reach_m, must_m, may_m, hc_r, hc_m, hc_y, None, 0, 0, chg)
            elif (al_num_eq(op, 5) or al_num_eq(op, 6)):
                tgt = nth(2, ins)
                if (tgt in cold_lbls):
                    u = xa_be_x64_ccw_def_edge(tgt, cur_m, cur_y, hc_r, hc_m, hc_y, chg)
                    return xa_be_x64_ccw_def_pass(tail(xs), cs_offs, cs_all_m, cold_lbls, hot_lbls, reach_m, must_m, may_m, nth(0, u), nth(1, u), nth(2, u), True, cur_m, cur_y, nth(3, u))
                elif (tgt in hot_lbls):
                    u = xa_be_x64_ccw_def_edge(tgt, cur_m, cur_y, reach_m, must_m, may_m, chg)
                    return xa_be_x64_ccw_def_pass(tail(xs), cs_offs, cs_all_m, cold_lbls, hot_lbls, nth(0, u), nth(1, u), nth(2, u), hc_r, hc_m, hc_y, True, cur_m, cur_y, nth(3, u))
                else:
                    return xa_be_x64_ccw_def_pass(tail(xs), cs_offs, cs_all_m, cold_lbls, hot_lbls, reach_m, must_m, may_m, hc_r, hc_m, hc_y, True, cur_m, cur_y, chg)
            elif (al_num_eq(op, 7) or al_num_eq(op, 8)):
                tgt = nth(1, ins)
                if (tgt in cold_lbls):
                    u = xa_be_x64_ccw_def_edge(tgt, cur_m, cur_y, hc_r, hc_m, hc_y, chg)
                    return xa_be_x64_ccw_def_pass(tail(xs), cs_offs, cs_all_m, cold_lbls, hot_lbls, reach_m, must_m, may_m, nth(0, u), nth(1, u), nth(2, u), None, 0, 0, nth(3, u))
                elif (tgt in hot_lbls):
                    u = xa_be_x64_ccw_def_edge(tgt, cur_m, cur_y, reach_m, must_m, may_m, chg)
                    return xa_be_x64_ccw_def_pass(tail(xs), cs_offs, cs_all_m, cold_lbls, hot_lbls, nth(0, u), nth(1, u), nth(2, u), hc_r, hc_m, hc_y, None, 0, 0, nth(3, u))
                else:
                    return xa_be_x64_ccw_def_pass(tail(xs), cs_offs, cs_all_m, cold_lbls, hot_lbls, reach_m, must_m, may_m, hc_r, hc_m, hc_y, None, 0, 0, chg)
            elif (al_num_eq(op, 21) or al_num_eq(op, 60) or al_num_eq(op, 75)):
                return xa_be_x64_ccw_def_pass(tail(xs), cs_offs, cs_all_m, cold_lbls, hot_lbls, reach_m, must_m, may_m, hc_r, hc_m, hc_y, None, 0, 0, chg)
            else:
                d = xa_be_x64_ccw_ins_cs_def(ins, cs_all_m)
                return xa_be_x64_ccw_def_pass(tail(xs), cs_offs, cs_all_m, cold_lbls, hot_lbls, reach_m, must_m, may_m, hc_r, hc_m, hc_y, True, (cur_m | head(d)), (cur_y | tail(d)), chg)

# Iterate the forward must-def/may-def pass on `hot-body` to fixpoint (bounded by `fuel`); returns `(list hc-r hc-m hc-y)` or nil.
def xa_be_x64_ccw_def_fix(hot_body, cs_offs, cs_all_m, cold_lbls, hot_lbls, reach_m, must_m, may_m, hc_r, hc_m, hc_y, fuel):
    if (fuel <= 0):
        return None
    else:
        r = xa_be_x64_ccw_def_pass(hot_body, cs_offs, cs_all_m, cold_lbls, hot_lbls, reach_m, must_m, may_m, hc_r, hc_m, hc_y, True, 0, 0, None)
        if al_truthy(nth(6, r)):
            return xa_be_x64_ccw_def_fix(hot_body, cs_offs, cs_all_m, cold_lbls, hot_lbls, nth(0, r), nth(1, r), nth(2, r), nth(3, r), nth(4, r), nth(5, r), al_wrap((fuel - 1)))
        else:
            return [nth(3, r), nth(4, r), nth(5, r)]

# Verify no `.Lhc_` bridge has a live `cs` root that is only partially defined across incoming hot paths (`may && !must`).
def xa_be_x64_ccw_hc_defs_ok_p(tgts, cs_all_m, lbl_to_bid, live_in_m, hc_r, hc_m, hc_y):
    if (tgts is None):
        return True
    else:
        lc = head(tgts)
        bid = lbl_to_bid.get(lc)
        lr0 = (None if (bid is None) else xa_be_x64_lv_get(live_in_m, bid))
        live_lc = (65535 if (lr0 is None) else lr0)
        must_lc = (hc_m.get(lc) if (lc in hc_r) else 0)
        may_lc = (hc_y.get(lc) if (lc in hc_r) else 0)
        partial = ((live_lc & cs_all_m) & (may_lc & (must_lc ^ 65535)))
        if al_num_eq(partial, 0):
            return xa_be_x64_ccw_hc_defs_ok_p(tail(tgts), cs_all_m, lbl_to_bid, live_in_m, hc_r, hc_m, hc_y)
        else:
            return None

# Emit `.Lhc_` hot-to-cold bridge stubs: run `pro-frame`, populate live and definitely-defined `cs` roots from `hot[cs]`
# (or tagged nil 7 when dead or never written on hot paths into `Lc` for GC safety), spill promoted raw regs, and jump to `Lc`.
def xa_be_x64_ccw_hc_cs_moves(cs_offs, cs_remap, live_lc, must_lc, acc):
    if (cs_offs is None):
        return acc
    else:
        cs = head(head(cs_offs))
        bit = al_wrap((1 << (cs & 63)))
        copy_p = (al_bool((not al_num_eq((live_lc & bit), 0))) and al_bool((not al_num_eq((must_lc & bit), 0))))
        return xa_be_x64_ccw_hc_cs_moves(tail(cs_offs), cs_remap, live_lc, must_lc, cons(([1, cs, cs_remap.get(cs)] if al_truthy(copy_p) else [4, cs, 7]), acc))

# Emit raw-slot spill stores `(3 5 off hot[off])` inside a `.Lhc_` bridge stub.
def xa_be_x64_ccw_hc_raw_moves(raw_offs, raw_remap, acc):
    if (raw_offs is None):
        return acc
    else:
        off = head(raw_offs)
        return xa_be_x64_ccw_hc_raw_moves(tail(raw_offs), raw_remap, cons([3, 5, off, raw_remap.get(off)], acc))

# Build all `.Lhc_` hot-to-cold bridge stubs for targets in `tgts`.
def xa_be_x64_ccw_build_hc(tgts, pro_frame, cs_offs, cs_remap, raw_offs, raw_remap, hc_lbl_m, lbl_to_bid, live_in_m, hc_r, hc_m, acc):
    if (tgts is None):
        return reverse(acc)
    else:
        lc = head(tgts)
        bid = lbl_to_bid.get(lc)
        lr0 = (None if (bid is None) else xa_be_x64_lv_get(live_in_m, bid))
        a3 = xa_be_x64_ccw_hc_raw_moves(raw_offs, raw_remap, xa_be_x64_ccw_hc_cs_moves(cs_offs, cs_remap, (65535 if (lr0 is None) else lr0), (hc_m.get(lc) if (lc in hc_r) else 0), xa_rev_prepend(pro_frame, cons([0, hc_lbl_m.get(lc)], acc))))
        return xa_be_x64_ccw_build_hc(tail(tgts), pro_frame, cs_offs, cs_remap, raw_offs, raw_remap, hc_lbl_m, lbl_to_bid, live_in_m, hc_r, hc_m, cons([7, lc], a3))

# Rewrite `cold-ir` redirecting every jump/jcc targeting a hot label `Lh` to a shared `.Lch_` return-to-hot bridge.
def xa_be_x64_ccw_rw_cold(xs, hot_lbls, ch_m, cmod, acc):
    if (xs is None):
        return [reverse(acc), ch_m, cmod]
    else:
        ins = head(xs)
        op = head(ins)
        jcc_p = (al_bool(al_num_eq(op, 5)) or al_bool(al_num_eq(op, 6)))
        lh = (nth(2, ins) if al_truthy(jcc_p) else (nth(1, ins) if (al_num_eq(op, 7) or al_num_eq(op, 8)) else None))
        if ((not (lh is None)) and (lh in hot_lbls)):
            has_p = al_bool((lh in ch_m))
            lp = (cons(ch_m.get(lh), cmod) if al_truthy(has_p) else xa_cmod_label(".Lch_", cmod))
            blbl = head(lp)
            return xa_be_x64_ccw_rw_cold(tail(xs), hot_lbls, (ch_m if al_truthy(has_p) else map_put(ch_m, lh, blbl)), tail(lp), cons(([op, nth(1, ins), blbl] if al_truthy(jcc_p) else [op, blbl]), acc))
        else:
            return xa_be_x64_ccw_rw_cold(tail(xs), hot_lbls, ch_m, cmod, cons(ins, acc))

# Emit cold-to-hot moves `(1 hot[cs] cs)` inside a `.Lch_` bridge stub (flag-free).
def xa_be_x64_ccw_ch_cs_moves(cs_offs, cs_remap, acc):
    if (cs_offs is None):
        return acc
    else:
        cs = head(head(cs_offs))
        return xa_be_x64_ccw_ch_cs_moves(tail(cs_offs), cs_remap, cons([1, cs_remap.get(cs), cs], acc))

# Emit cold-to-hot raw slot reloads `(2 hot[off] 5 off)` inside a `.Lch_` bridge stub (flag-free).
def xa_be_x64_ccw_ch_raw_moves(raw_offs, raw_remap, acc):
    if (raw_offs is None):
        return acc
    else:
        off = head(raw_offs)
        return xa_be_x64_ccw_ch_raw_moves(tail(raw_offs), raw_remap, cons([2, raw_remap.get(off), 5, off], acc))

# Emit canonical callee-saved restores `(2 cs 5 save-off)` inside a `.Lch_` bridge stub (flag-free).
def xa_be_x64_ccw_ch_restores(cs_offs, acc):
    if (cs_offs is None):
        return acc
    else:
        p = head(cs_offs)
        return xa_be_x64_ccw_ch_restores(tail(cs_offs), cons([2, head(p), 5, tail(p)], acc))

# Build all `.Lch_` cold-to-hot return bridge stubs (100% flag-preserving: moves + restores + mov rsp,rbp + pop rbp).
def xa_be_x64_ccw_build_ch(lhs, ch_m, cs_offs, cs_remap, raw_offs, raw_remap, acc):
    if (lhs is None):
        return reverse(acc)
    else:
        lh = head(lhs)
        blbl = ch_m.get(lh)
        a4 = xa_be_x64_ccw_ch_restores(cs_offs, xa_be_x64_ccw_ch_raw_moves(raw_offs, raw_remap, xa_be_x64_ccw_ch_cs_moves(cs_offs, cs_remap, cons([0, blbl], acc))))
        return xa_be_x64_ccw_build_ch(tail(lhs), ch_m, cs_offs, cs_remap, raw_offs, raw_remap, cons([7, lh], cons([19, 5], cons([1, 4, 5], a4))))

# Drop running-count `[rbp-8]` header stores `(142 5 -8 _)` from `cold-ir` once `.Lhc_` pushes full `n-tot`.
# local
def xa_be_x64_ccw_strip_hdr_st(xs, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        return xa_be_x64_ccw_strip_hdr_st(tail(xs), (
            acc
            if (al_num_eq(head(ins), 142) and al_num_eq(nth(1, ins), 5) and al_num_eq(nth(2, ins), -8))
            else cons(ins, acc)
        ))

# Verify fail-closed that cold-only extra GC slots `[gc-floor .. extra-hi)` in `cold-ir` are never read before
# being written in the same straight-line cold block and that every cold `call` has `[rbp-8]` updated to cover them.
def xa_be_x64_ccw_cold_gcs_ok_p(xs, gc_floor, extra_hi, wr_m, max_k, cur_hdr):
    if (xs is None):
        return True
    else:
        ins = head(xs)
        op = head(ins)
        if (al_num_eq(op, 0) or
            al_num_eq(op, 7) or
            al_num_eq(op, 8) or
            al_num_eq(op, 21) or
            al_num_eq(op, 75)):
            return xa_be_x64_ccw_cold_gcs_ok_p(tail(xs), gc_floor, extra_hi, {}, 0, 0)
        elif (al_num_eq(op, 142) and
            al_num_eq(nth(1, ins), 5) and
            al_num_eq(nth(2, ins), -8) and
            numberp(nth(3, ins))):
            return xa_be_x64_ccw_cold_gcs_ok_p(tail(xs), gc_floor, extra_hi, wr_m, max_k, nth(3, ins))
        elif (al_num_eq(op, 3) and al_num_eq(nth(1, ins), 5) and al_num_eq(nth(2, ins), -8)):
            return None
        elif ((al_num_eq(op, 3) or al_num_eq(op, 142)) and
            al_num_eq(nth(1, ins), 5) and
            (nth(2, ins) >= gc_floor) and
            (nth(2, ins) < extra_hi)):
            off = nth(2, ins)
            k = al_wrap((al_wrap((al_wrap((0 - off)) // 8)) - 1))
            return xa_be_x64_ccw_cold_gcs_ok_p(tail(xs), gc_floor, extra_hi, map_put(wr_m, off, True), (k if (k > max_k) else max_k), cur_hdr)
        elif ((al_num_eq(op, 2) or
                al_num_eq(op, 38) or
                al_num_eq(op, 135) or
                al_num_eq(op, 143) or
                al_num_eq(op, 245) or
                al_num_eq(op, 261)) and
            al_num_eq(nth(2, ins), 5) and
            (nth(3, ins) >= gc_floor) and
            (nth(3, ins) < extra_hi)):
            if (nth(3, ins) in wr_m):
                return xa_be_x64_ccw_cold_gcs_ok_p(tail(xs), gc_floor, extra_hi, wr_m, max_k, cur_hdr)
            else:
                return None
        elif (al_num_eq(op, 9) and (max_k > 0) and (cur_hdr < max_k)):
            return None
        elif al_truthy((lambda __xar_k: ((
            al_bool(al_num_eq(nth(2, ins), 5)) and
            (al_bool((nth(3, ins) >= gc_floor)) and al_bool((nth(3, ins) < extra_hi)))
        ) if al_equal(__xar_k, 14) else (al_bool(al_num_eq(nth(1, ins), 5)) if al_equal(__xar_k, 39) or al_equal(__xar_k, 72) or al_equal(__xar_k, 73) or al_equal(__xar_k, 74) or al_equal(__xar_k, 96) or al_equal(__xar_k, 98) or al_equal(__xar_k, 115) or al_equal(__xar_k, 136) or al_equal(__xar_k, 144) or al_equal(__xar_k, 151) else (al_bool(al_num_eq(nth(2, ins), 5)) if al_equal(__xar_k, 81) or al_equal(__xar_k, 95) or al_equal(__xar_k, 97) or al_equal(__xar_k, 114) else ((al_bool(al_num_eq(nth(2, ins), 5)) or al_bool(al_num_eq(nth(3, ins), 5))) if al_equal(__xar_k, 40) or al_equal(__xar_k, 42) or al_equal(__xar_k, 44) or al_equal(__xar_k, 120) or al_equal(__xar_k, 148) or al_equal(__xar_k, 187) or al_equal(__xar_k, 196) or al_equal(__xar_k, 197) or al_equal(__xar_k, 210) else ((al_bool(al_num_eq(nth(1, ins), 5)) or al_bool(al_num_eq(nth(2, ins), 5))) if al_equal(__xar_k, 41) or al_equal(__xar_k, 43) or al_equal(__xar_k, 45) or al_equal(__xar_k, 188) or al_equal(__xar_k, 190) or al_equal(__xar_k, 211) else None))))))(op)):
            return None
        else:
            return xa_be_x64_ccw_cold_gcs_ok_p(tail(xs), gc_floor, extra_hi, wr_m, max_k, cur_hdr)

# Cold-call frameless hot-path shrink-wrapping: for functions whose `call` instructions live exclusively in the
# out-of-line cold suffix (`gcd-cold-m`), remap callee-saved roots and raw slots in the call-free hot path into free
# caller-saved GPRs, run the hot path 100% frameless, and construct/tear down the canonical counted/uncounted frame
# strictly on hot<->cold bridge edges (supporting zero-CS and cold-safepoint GC save-slot frames).
def xa_be_x64_cold_call_wrap(ir, air_l_fn, fr, gcd_cold_m, clo_self_vids, has_jtbl_p, has_fp_get_p, call_arity_m, cmod):
    if ((ir is None) or
        al_truthy(xa_be_x64_fr_frameless_p(fr)) or
        (gcd_cold_m is None) or
        al_num_eq(al_len(gcd_cold_m), 0) or
        al_truthy(has_jtbl_p) or
        al_truthy(has_fp_get_p) or
        (not (xa_be_x64_fr_prof_fid(fr) is None)) or
        al_truthy(xa_be_x64_fr_has_simd(fr)) or
        (xa_be_x64_fr_alloca_base(fr) < 0) or
        pairp(clo_self_vids) or
        ((not (air_l_fn is None)) and
            al_truthy((
                lambda rg:
                    (
                        al_bool((rg >= 2)) and
                        al_bool((not (al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(air_l_fn), "raw-mv")) and
                            (rg <= 4) and
                            (xa_be_x64_fr_saved_roots(fr) is None))))
                    )
            )(xa_be_x64_ret_gpr_count(xa_air_fn_rets(air_l_fn), 0)))) or
        ((not (cmod is None)) and al_truthy(xa_tgt_win64_abi_p(xa_cmod_target_desc(cmod)))) or
        al_truthy(xa_cmod_sandbox_p(cmod))):
        return cons(ir, cmod)
    else:
        pk = xa_be_x64_count_params_kinds(xa_air_fn_params(air_l_fn), 0, 0)
        gcnt = head(pk)
        sc = (xa_be_x64_ccw_split_cold(ir, gcd_cold_m, None) if (gcnt <= 6) else None)
        if (sc is None):
            return cons(ir, cmod)
        else:
            hot_ir = head(sc)
            cold_ir = tail(sc)
            if (not al_truthy(xa_be_x64_ccw_check_cold(cold_ir, None))):
                return cons(ir, cmod)
            else:
                sp = xa_be_x64_ccw_split_pro(hot_ir, 0, None, None, 0, None)
                if (sp is None):
                    return cons(ir, cmod)
                else:
                    pre_pro = nth(0, sp)
                    pro_frame = nth(1, sp)
                    hot_body = nth(2, sp)
                    cs_offs = nth(3, sp)
                    k_cs = xa_list_len(cs_offs)
                    n_tot = xa_be_x64_fr_n_tot(fr)
                    unroll_p = (al_bool((n_tot > k_cs)) if al_truthy(xa_be_x64_fr_counted_p(fr)) else None)
                    pro_use = (
                        xa_be_x64_ccw_unroll_gcd_pro(pro_frame, n_tot, al_wrap((n_tot - k_cs)), None)
                        if al_truthy(unroll_p)
                        else pro_frame
                    )
                    gc_floor = (
                        al_wrap((-8 - al_wrap((8 * n_tot))))
                        if al_truthy(xa_be_x64_fr_counted_p(fr))
                        else al_wrap((-8 - al_wrap((8 * k_cs))))
                    )
                    extra_gc_ok = (
                        (
                            True
                            if (not al_truthy(unroll_p))
                            else xa_be_x64_ccw_cold_gcs_ok_p(cold_ir, gc_floor, al_wrap((-8 - al_wrap((8 * k_cs)))), {}, 0, 0)
                        )
                        if (not (pro_use is None))
                        else None
                    )
                    cs_set = xa_be_x64_ccw_cs_set(cs_offs, {})
                    ec = xa_be_x64_ccw_peel_entry_copies(hot_body, cs_set, {})
                    entry_copy_m = head(ec)
                    hot_after_ec = tail(ec)
                    hot_lbls = xa_be_x64_ccw_collect_lbls(hot_body, {})
                    cold_lbls = xa_be_x64_ccw_collect_lbls(cold_ir, {})
                    hs = (
                        xa_be_x64_ccw_scan_hot(hot_after_ec, cs_offs, gc_floor, cold_lbls, hot_lbls, 0, {}, {})
                        if al_truthy(extra_gc_ok)
                        else None
                    )
                    if ((hs is None) or al_num_eq(al_len(nth(2, hs)), 0)):
                        return cons(ir, cmod)
                    else:
                        used_m0 = nth(0, hs)
                        raw_m = nth(1, hs)
                        hc_m = nth(2, hs)
                        rg = (0 if (air_l_fn is None) else xa_be_x64_ret_gpr_count(xa_air_fn_rets(air_l_fn), 0))
                        used_m = (used_m0 | (262 if (rg >= 4) else (6 if al_num_eq(rg, 3) else (4 if al_num_eq(rg, 2) else 0))))
                        entry_arg_m = xa_be_x64_ccw_entry_mask(gcnt)
                        ca = xa_be_x64_ccw_assign_cs(cs_offs, entry_copy_m, used_m, entry_arg_m, 0, {})
                        if (ca is None):
                            return cons(ir, cmod)
                        else:
                            cs_remap = nth(0, ca)
                            taken_m = nth(1, ca)
                            raw_offs = map_keys(raw_m)
                            raw_remap = xa_be_x64_ccw_assign_raw(raw_offs, used_m, entry_arg_m, taken_m, {})
                            if ((raw_remap is None) or (not al_truthy(xa_be_x64_ccw_cold_fdead_ok_p(cold_ir, hc_m)))):
                                return cons(ir, cmod)
                            else:
                                lv_sp = xa_be_x64_lv_split(ir, None, None, 0, None, None, None, None, None, {})
                                lv_blks_raw = nth(0, lv_sp)
                                lv_l2b = nth(1, lv_sp)
                                lv_rmask = (
                                    61759
                                    if (al_truthy(nth(2, lv_sp)) or
                                        ((not (air_l_fn is None)) and (xa_be_x64_ret_gpr_count(xa_air_fn_rets(air_l_fn), 0) >= 2)))
                                    else 61497
                                )
                                lv_blks = (
                                    None
                                    if (lv_blks_raw is None)
                                    else xa_be_x64_lv_prep_blks(lv_blks_raw, lv_l2b, call_arity_m, lv_rmask, None)
                                )
                                lv_in = (None if (lv_blks is None) else xa_be_x64_lv_solve(lv_blks, al_len(lv_blks)))
                                if (lv_in is None):
                                    return cons(ir, cmod)
                                else:
                                    hc_tgts = map_keys(hc_m)
                                    all_hot_m = (taken_m | xa_be_x64_ccw_vals_mask(raw_offs, raw_remap, 0))
                                    cold_lu = xa_be_x64_ccw_cold_live_u(hc_tgts, lv_l2b, lv_in, 0)
                                    if (not al_num_eq((cold_lu & (all_hot_m & entry_arg_m)), 0)):
                                        return cons(ir, cmod)
                                    else:
                                        ha = xa_be_x64_ccw_alloc_hc(hc_tgts, {}, cmod)
                                        hc_lbl_m = head(ha)
                                        cmod1 = tail(ha)
                                        cr = xa_be_x64_ccw_rw_cold(cold_ir, hot_lbls, {}, cmod1, None)
                                        cold_rw0 = nth(0, cr)
                                        ch_m = nth(1, cr)
                                        cmod2 = nth(2, cr)
                                        cold_rw = (xa_be_x64_ccw_strip_hdr_st(cold_rw0, None) if al_truthy(unroll_p) else cold_rw0)
                                        cs_all_m = xa_be_x64_ccw_cs_mask(cs_offs, 0)
                                        seed_ch = xa_be_x64_ccw_def_seed_ch(map_keys(ch_m), cs_all_m, {}, {}, {})
                                        hdefs = xa_be_x64_ccw_def_fix(hot_body, cs_offs, cs_all_m, cold_lbls, hot_lbls, nth(0, seed_ch), nth(1, seed_ch), nth(2, seed_ch), {}, {}, {}, 16)
                                        if ((hdefs is None) or
                                            (not al_truthy(xa_be_x64_ccw_hc_defs_ok_p(hc_tgts, cs_all_m, lv_l2b, lv_in, nth(0, hdefs), nth(1, hdefs), nth(2, hdefs))))):
                                            return cons(ir, cmod)
                                        else:
                                            hot_rw = xa_be_x64_ccw_rw_hot(hot_body, cs_offs, cs_remap, raw_remap, hc_lbl_m, lv_l2b, lv_in, None)
                                            hc_br = xa_be_x64_ccw_build_hc(hc_tgts, pro_use, cs_offs, cs_remap, raw_offs, raw_remap, hc_lbl_m, lv_l2b, lv_in, nth(0, hdefs), nth(1, hdefs), None)
                                            ch_br = xa_be_x64_ccw_build_ch(map_keys(ch_m), ch_m, cs_offs, cs_remap, raw_offs, raw_remap, None)
                                            out_ir = xa_append_fast(
                                                pre_pro,
                                                xa_append_fast(hot_rw, xa_append_fast(hc_br, xa_append_fast(cold_rw, ch_br)))
                                            )
                                            return cons(out_ir, cmod2)

# True when GPR `r` is one of the five x86-64 callee-saved registers (rbx, r12..r15) in a `no-tc` function.
# local
def xa_be_x64_crf_cs_p(r):
    return (
        al_bool(al_num_eq(r, 3)) or
        (
            al_bool(al_num_eq(r, 12)) or
            (al_bool(al_num_eq(r, 13)) or (al_bool(al_num_eq(r, 14)) or al_bool(al_num_eq(r, 15))))
        )
    )

# Match consecutive prologue callee-saved stores `(3 5 off r)` (distinct cs regs, off < -8); returns `(saves . rest)`.
# local
def xa_be_x64_crf_match_saves(xs, seen, acc):
    if (pairp(xs) and
        pairp(head(xs)) and
        al_num_eq(head(head(xs)), 3) and
        al_num_eq(nth(1, head(xs)), 5) and
        (nth(2, head(xs)) < -8) and
        al_truthy(xa_be_x64_crf_cs_p(nth(3, head(xs)))) and
        (not (nth(3, head(xs)) in seen))):
        off = nth(2, head(xs))
        r = nth(3, head(xs))
        return xa_be_x64_crf_match_saves(tail(xs), map_put(seen, r, True), cons(cons(off, r), acc))
    else:
        return cons(reverse(acc), xs)

# Match canonical uncounted prologue `(18 5) (1 5 4) (20 hdr) [(12 4 sub-k)] [(3 5 off r)...]`; returns `(saves . rest)` or nil.
# local
def xa_be_x64_crf_match_pro(xs):
    if (pairp(xs) and
        al_equal(head(xs), [18, 5]) and
        pairp(tail(xs)) and
        al_equal(head(tail(xs)), [1, 5, 4]) and
        pairp(tail(tail(xs))) and
        pairp(head(tail(tail(xs)))) and
        al_num_eq(head(head(tail(tail(xs)))), 20)):
        r0 = tail(tail(tail(xs)))
        r1 = (
            tail(r0)
            if (pairp(r0) and
                pairp(head(r0)) and
                al_num_eq(head(head(r0)), 12) and
                al_num_eq(nth(1, head(r0)), 4))
            else r0
        )
        return xa_be_x64_crf_match_saves(r1, {}, None)
    else:
        return None

# Match exact epilogue restore sequence for `saves` followed by `(1 4 5) (19 5) (21)`; returns tail starting at `(21)` or nil.
# local
def xa_be_x64_crf_match_epi(xs, saves):
    if (saves is None):
        if (pairp(xs) and
            al_equal(head(xs), [1, 4, 5]) and
            pairp(tail(xs)) and
            al_equal(head(tail(xs)), [19, 5]) and
            pairp(tail(tail(xs))) and
            al_equal(head(tail(tail(xs))), [21])):
            return tail(tail(xs))
        else:
            return None
    else:
        sv = head(saves)
        if (pairp(xs) and
            pairp(head(xs)) and
            al_num_eq(head(head(xs)), 2) and
            al_num_eq(nth(1, head(xs)), tail(sv)) and
            al_num_eq(nth(2, head(xs)), 5) and
            al_num_eq(nth(3, head(xs)), head(sv))):
            return xa_be_x64_crf_match_epi(tail(xs), tail(saves))
        else:
            return xa_be_x64_crf_match_epi(xs, tail(saves))

# True when any integer register operand of `ins` touches `rsp` (4) or `rbp` (5), or the op is stack/indirect/syscall
# or an unlisted 0-operand instruction (e.g. `cpuid` 103, `rep movs` 54/55).
# local
def xa_be_x64_crf_bad_ins_p(ins):
    op = head(ins)
    if (al_num_eq(op, 0) or
        al_num_eq(op, 5) or
        al_num_eq(op, 6) or
        al_num_eq(op, 7) or
        al_num_eq(op, 8) or
        al_num_eq(op, 9) or
        al_num_eq(op, 21) or
        al_num_eq(op, 50) or
        al_num_eq(op, 51) or
        al_num_eq(op, 52) or
        al_num_eq(op, 75) or
        al_num_eq(op, 150) or
        al_num_eq(op, 186) or
        al_num_eq(op, 191)):
        return None
    elif (al_num_eq(op, 18) or
        al_num_eq(op, 19) or
        al_num_eq(op, 20) or
        al_num_eq(op, 53) or
        al_num_eq(op, 54) or
        al_num_eq(op, 55) or
        al_num_eq(op, 243) or
        al_num_eq(op, 244) or
        al_num_eq(op, 59) or
        al_num_eq(op, 60) or
        al_num_eq(op, 103) or
        (tail(ins) is None)):
        return True
    else:
        return xa_be_x64_crf_any_spbp_p(tail(ins), op, 1)

# True when any GPR-typed operand position of `ins` (starting at 1-based position `p`) is 4 (`rsp`) or 5 (`rbp`).
# local
def xa_be_x64_crf_any_spbp_p(args, op, p):
    if (args is None):
        return None
    else:
        a = head(args)
        is_reg = (
            (lambda __xar_k: ((al_bool(al_num_eq(p, 1)) or al_bool(al_num_eq(p, 2))) if al_equal(__xar_k, 1) or al_equal(__xar_k, 22) or al_equal(__xar_k, 23) or al_equal(__xar_k, 24) or al_equal(__xar_k, 25) or al_equal(__xar_k, 26) or al_equal(__xar_k, 27) or al_equal(__xar_k, 28) or al_equal(__xar_k, 263) or al_equal(__xar_k, 29) or al_equal(__xar_k, 30) or al_equal(__xar_k, 37) or al_equal(__xar_k, 56) or al_equal(__xar_k, 69) or al_equal(__xar_k, 78) or al_equal(__xar_k, 139) or al_equal(__xar_k, 189) or al_equal(__xar_k, 163) else ((al_bool(al_num_eq(p, 1)) or al_bool(al_num_eq(p, 2))) if al_equal(__xar_k, 2) or al_equal(__xar_k, 14) or al_equal(__xar_k, 38) or al_equal(__xar_k, 135) or al_equal(__xar_k, 143) or al_equal(__xar_k, 245) or al_equal(__xar_k, 261) else ((al_bool(al_num_eq(p, 1)) or al_bool(al_num_eq(p, 3))) if al_equal(__xar_k, 3) or al_equal(__xar_k, 39) or al_equal(__xar_k, 136) or al_equal(__xar_k, 144) or al_equal(__xar_k, 72) or al_equal(__xar_k, 73) or al_equal(__xar_k, 74) else (al_bool(al_num_eq(p, 1)) if al_equal(__xar_k, 4) or al_equal(__xar_k, 10) or al_equal(__xar_k, 11) or al_equal(__xar_k, 12) or al_equal(__xar_k, 13) or al_equal(__xar_k, 31) or al_equal(__xar_k, 32) or al_equal(__xar_k, 33) or al_equal(__xar_k, 34) or al_equal(__xar_k, 35) or al_equal(__xar_k, 36) or al_equal(__xar_k, 57) or al_equal(__xar_k, 58) or al_equal(__xar_k, 61) or al_equal(__xar_k, 62) or al_equal(__xar_k, 63) or al_equal(__xar_k, 64) or al_equal(__xar_k, 65) or al_equal(__xar_k, 66) or al_equal(__xar_k, 238) or al_equal(__xar_k, 67) or al_equal(__xar_k, 70) or al_equal(__xar_k, 137) or al_equal(__xar_k, 138) or al_equal(__xar_k, 207) or al_equal(__xar_k, 141) or al_equal(__xar_k, 142) or al_equal(__xar_k, 183) else ((al_bool(al_num_eq(p, 2)) if al_num_eq(op, 17) else al_bool(al_num_eq(p, 1))) if al_equal(__xar_k, 15) or al_equal(__xar_k, 16) or al_equal(__xar_k, 17) else ((al_bool(al_num_eq(p, 1)) or (al_bool(al_num_eq(p, 2)) or al_bool(al_num_eq(p, 3)))) if al_equal(__xar_k, 40) or al_equal(__xar_k, 42) or al_equal(__xar_k, 44) or al_equal(__xar_k, 120) or al_equal(__xar_k, 148) or al_equal(__xar_k, 187) or al_equal(__xar_k, 190) or al_equal(__xar_k, 246) or al_equal(__xar_k, 247) else ((al_bool(al_num_eq(p, 1)) or (al_bool(al_num_eq(p, 2)) or al_bool(al_num_eq(p, 3)))) if al_equal(__xar_k, 41) or al_equal(__xar_k, 43) or al_equal(__xar_k, 45) or al_equal(__xar_k, 188) or al_equal(__xar_k, 248) else ((al_bool(al_num_eq(p, 2)) or al_bool(al_num_eq(p, 3))) if al_equal(__xar_k, 76) or al_equal(__xar_k, 145) else ((al_bool(al_num_eq(p, 1)) or al_bool(al_num_eq(p, 2))) if al_equal(__xar_k, 77) else (al_bool(al_num_eq(p, 2)) if al_equal(__xar_k, 71) or al_equal(__xar_k, 140) else True)))))))))))(op)
            if numberp(a)
            else None
        )
        if (al_truthy(is_reg) and (al_num_eq(a, 4) or al_num_eq(a, 5))):
            return True
        else:
            return xa_be_x64_crf_any_spbp_p(tail(args), op, al_wrap((p + 1)))

# Collect all defined labels in `xs` into a map so non-local tail jumps can be rejected.
# local
def xa_be_x64_crf_lbls(xs, m):
    if (xs is None):
        return m
    elif al_num_eq(head(head(xs)), 0):
        return xa_be_x64_crf_lbls(tail(xs), map_put(m, nth(1, head(xs)), True))
    else:
        return xa_be_x64_crf_lbls(tail(xs), m)

# Bitmask of callee-saved GPRs (`rbx=3, r12..r15`) referenced by `ins`, or all 5 (`61448`) for unlisted ops
# (including any unlisted 0-operand op such as `103` `cpuid`, which implicitly clobbers `rbx`).
def xa_be_x64_crf_ins_cs_mask(ins):
    op = head(ins)
    if (al_num_eq(op, 0) or
        al_num_eq(op, 5) or
        al_num_eq(op, 6) or
        al_num_eq(op, 7) or
        al_num_eq(op, 8) or
        al_num_eq(op, 9) or
        al_num_eq(op, 21) or
        al_num_eq(op, 50) or
        al_num_eq(op, 51) or
        al_num_eq(op, 52) or
        al_num_eq(op, 75) or
        al_num_eq(op, 150) or
        al_num_eq(op, 186) or
        al_num_eq(op, 191)):
        return 0
    elif (tail(ins) is None):
        return 61448
    else:
        return xa_be_x64_crf_args_cs_mask(tail(ins), op, 1, 0)

# Accumulates callee-saved GPR bits across known GPR operand positions of `op`; returns `61448` if `op` is unlisted.
# local
def xa_be_x64_crf_args_cs_mask(args, op, p, mask):
    if (args is None):
        return mask
    else:
        a = head(args)
        kind = (lambda __xar_k: ((1 if (al_num_eq(p, 1) or al_num_eq(p, 2)) else 0) if al_equal(__xar_k, 1) or al_equal(__xar_k, 22) or al_equal(__xar_k, 23) or al_equal(__xar_k, 24) or al_equal(__xar_k, 25) or al_equal(__xar_k, 26) or al_equal(__xar_k, 27) or al_equal(__xar_k, 28) or al_equal(__xar_k, 263) or al_equal(__xar_k, 29) or al_equal(__xar_k, 30) or al_equal(__xar_k, 37) or al_equal(__xar_k, 56) or al_equal(__xar_k, 69) or al_equal(__xar_k, 78) or al_equal(__xar_k, 139) or al_equal(__xar_k, 189) or al_equal(__xar_k, 163) else ((1 if (al_num_eq(p, 1) or al_num_eq(p, 2)) else 0) if al_equal(__xar_k, 2) or al_equal(__xar_k, 14) or al_equal(__xar_k, 38) or al_equal(__xar_k, 135) or al_equal(__xar_k, 143) or al_equal(__xar_k, 245) or al_equal(__xar_k, 261) else ((1 if (al_num_eq(p, 1) or al_num_eq(p, 3)) else 0) if al_equal(__xar_k, 3) or al_equal(__xar_k, 39) or al_equal(__xar_k, 136) or al_equal(__xar_k, 144) or al_equal(__xar_k, 72) or al_equal(__xar_k, 73) or al_equal(__xar_k, 74) else ((1 if al_num_eq(p, 1) else 0) if al_equal(__xar_k, 4) or al_equal(__xar_k, 10) or al_equal(__xar_k, 11) or al_equal(__xar_k, 12) or al_equal(__xar_k, 13) or al_equal(__xar_k, 31) or al_equal(__xar_k, 32) or al_equal(__xar_k, 33) or al_equal(__xar_k, 34) or al_equal(__xar_k, 35) or al_equal(__xar_k, 36) or al_equal(__xar_k, 57) or al_equal(__xar_k, 58) or al_equal(__xar_k, 61) or al_equal(__xar_k, 62) or al_equal(__xar_k, 63) or al_equal(__xar_k, 64) or al_equal(__xar_k, 65) or al_equal(__xar_k, 66) or al_equal(__xar_k, 238) or al_equal(__xar_k, 67) or al_equal(__xar_k, 70) or al_equal(__xar_k, 137) or al_equal(__xar_k, 138) or al_equal(__xar_k, 207) or al_equal(__xar_k, 141) or al_equal(__xar_k, 142) or al_equal(__xar_k, 183) else ((
            1
            if al_truthy((al_bool(al_num_eq(p, 2)) if al_num_eq(op, 17) else al_bool(al_num_eq(p, 1))))
            else 0
        ) if al_equal(__xar_k, 15) or al_equal(__xar_k, 16) or al_equal(__xar_k, 17) else ((1 if (al_num_eq(p, 1) or al_num_eq(p, 2) or al_num_eq(p, 3)) else 0) if al_equal(__xar_k, 40) or al_equal(__xar_k, 42) or al_equal(__xar_k, 44) or al_equal(__xar_k, 120) or al_equal(__xar_k, 148) or al_equal(__xar_k, 187) or al_equal(__xar_k, 190) or al_equal(__xar_k, 246) or al_equal(__xar_k, 247) else ((1 if (al_num_eq(p, 1) or al_num_eq(p, 2) or al_num_eq(p, 3)) else 0) if al_equal(__xar_k, 41) or al_equal(__xar_k, 43) or al_equal(__xar_k, 45) or al_equal(__xar_k, 188) or al_equal(__xar_k, 248) else ((1 if (al_num_eq(p, 2) or al_num_eq(p, 3)) else 0) if al_equal(__xar_k, 76) or al_equal(__xar_k, 145) else ((1 if (al_num_eq(p, 1) or al_num_eq(p, 2)) else 0) if al_equal(__xar_k, 77) else ((1 if al_num_eq(p, 2) else 0) if al_equal(__xar_k, 71) or al_equal(__xar_k, 140) else 2)))))))))))(op)
        if al_num_eq(kind, 2):
            return 61448
        elif (al_num_eq(kind, 1) and numberp(a) and al_truthy(xa_be_x64_crf_cs_p(a))):
            return xa_be_x64_crf_args_cs_mask(tail(args), op, al_wrap((p + 1)), (mask | al_wrap((1 << (a & 63)))))
        else:
            return xa_be_x64_crf_args_cs_mask(tail(args), op, al_wrap((p + 1)), mask)

# Keeps only callee-saved entries `(off . r)` from `saves` whose bit `r` is set in `used-cs`.
# local
def xa_be_x64_crf_filter_saves(saves, used_cs, acc):
    if (saves is None):
        return reverse(acc)
    else:
        sv = head(saves)
        return xa_be_x64_crf_filter_saves(tail(saves), used_cs, (cons(sv, acc) if (not al_num_eq((used_cs & al_wrap((1 << (tail(sv) & 63)))), 0)) else acc))

# True when `saves` keeps either pinned heap register (`r12` or `r13`), which R4 requires inside a framed header.
# local
def xa_be_x64_crf_has_heap_p(saves):
    if (saves is None):
        return None
    elif (al_num_eq(tail(head(saves)), 12) or al_num_eq(tail(head(saves)), 13)):
        return True
    else:
        return xa_be_x64_crf_has_heap_p(tail(saves))

# Scan `xs` validating single-prologue, zero spill/rbp/rsp usage, exact epilogues, and tracking calls, trap jumps
# and actually-used callee-saved GPRs. Returns `(list saves has-ret-call has-trap-call has-trap-jmp used-cs)` or nil.
# local
def xa_be_x64_crf_scan(xs, lbls, pro_saves, has_ret_call, has_trap_call, has_trap_jmp, used_cs):
    if (xs is None):
        if (pro_saves is None):
            return None
        else:
            return [head(pro_saves), has_ret_call, has_trap_call, has_trap_jmp, used_cs]
    else:
        ins = head(xs)
        op = head(ins)
        if ((pro_saves is None) and
            al_equal(ins, [70, 11, 504]) and
            pairp(tail(xs)) and
            al_equal(head(tail(xs)), [22, 4, 11]) and
            pairp(tail(tail(xs))) and
            al_equal(head(tail(tail(xs))), [5, "be", "rt_sb_stack_err"])):
            return xa_be_x64_crf_scan(tail(tail(tail(xs))), lbls, pro_saves, has_ret_call, has_trap_call, has_trap_jmp, used_cs)
        elif ((pro_saves is None) and al_equal(ins, [18, 5])):
            pm = xa_be_x64_crf_match_pro(xs)
            if (pm is None):
                return None
            else:
                return xa_be_x64_crf_scan(tail(pm), lbls, [head(pm)], has_ret_call, has_trap_call, has_trap_jmp, used_cs)
        elif ((not (pro_saves is None)) and
            al_truthy((lambda em: al_bool((not (em is None))))(xa_be_x64_crf_match_epi(xs, head(pro_saves))))):
            return xa_be_x64_crf_scan(tail(xa_be_x64_crf_match_epi(xs, head(pro_saves))), lbls, pro_saves, has_ret_call, has_trap_call, has_trap_jmp, used_cs)
        elif al_num_eq(op, 9):
            if al_truthy(xa_be_x64_noreturn_rt_p(nth(1, ins))):
                return xa_be_x64_crf_scan(tail(xs), lbls, pro_saves, has_ret_call, True, has_trap_jmp, used_cs)
            else:
                return xa_be_x64_crf_scan(tail(xs), lbls, pro_saves, True, has_trap_call, has_trap_jmp, used_cs)
        elif (al_num_eq(op, 5) or al_num_eq(op, 6)):
            tgt = nth(2, ins)
            if (tgt in lbls):
                return xa_be_x64_crf_scan(tail(xs), lbls, pro_saves, has_ret_call, has_trap_call, has_trap_jmp, used_cs)
            elif al_truthy(xa_be_x64_noreturn_rt_p(tgt)):
                return xa_be_x64_crf_scan(tail(xs), lbls, pro_saves, has_ret_call, has_trap_call, True, used_cs)
            else:
                return None
        elif (al_num_eq(op, 7) or al_num_eq(op, 8)):
            tgt = nth(1, ins)
            if (tgt in lbls):
                return xa_be_x64_crf_scan(tail(xs), lbls, pro_saves, has_ret_call, has_trap_call, has_trap_jmp, used_cs)
            elif al_truthy(xa_be_x64_noreturn_rt_p(tgt)):
                return xa_be_x64_crf_scan(tail(xs), lbls, pro_saves, has_ret_call, has_trap_call, True, used_cs)
            else:
                return None
        elif al_truthy(xa_be_x64_crf_bad_ins_p(ins)):
            return None
        else:
            return xa_be_x64_crf_scan(tail(xs), lbls, pro_saves, has_ret_call, has_trap_call, has_trap_jmp, (used_cs | xa_be_x64_crf_ins_cs_mask(ins)))

# Build reversed push prologue / pop epilogue lists for `saves` and 8-byte alignment pad `pad8`.
# local
def xa_be_x64_crf_push_rev(saves, pad8, acc):
    if (saves is None):
        if al_truthy(pad8):
            return cons([12, 4, 8], acc)
        else:
            return acc
    else:
        return xa_be_x64_crf_push_rev(tail(saves), pad8, cons([18, tail(head(saves))], acc))

# Build reversed pop epilogue list (in reverse LIFO order) for `saves` and 8-byte alignment pad `pad8`.
# local
def xa_be_x64_crf_pop_rev(saves, pad8):
    return xa_be_x64_crf_pop_loop(reverse(saves), ([[11, 4, 8]] if al_truthy(pad8) else None))

# Loop helper appending `(19 r)` onto reversed epilogue accumulator `acc`.
# local
def xa_be_x64_crf_pop_loop(rsaves, acc):
    if (rsaves is None):
        return acc
    else:
        return xa_be_x64_crf_pop_loop(tail(rsaves), cons([19, tail(head(rsaves))], acc))

# True when every returning call in `xs` is a direct non-runtime `(9 tgt)` tail call immediately before a matched epilogue.
# Rejects indirect call/jump/syscall opcodes (`59`/`60`/`53`) explicitly so `tail-opt` never disagrees with `has-ret-call`.
# local
def xa_be_x64_crf_all_tail_p(xs, saves):
    if (xs is None):
        return True
    else:
        op = head(head(xs))
        if (al_num_eq(op, 59) or al_num_eq(op, 60) or al_num_eq(op, 53)):
            return None
        elif (al_num_eq(op, 9) and (not al_truthy(xa_be_x64_noreturn_rt_p(nth(1, head(xs)))))):
            tgt = nth(1, head(xs))
            return (
                (
                    (
                        xa_be_x64_crf_all_tail_p(tail(xa_be_x64_crf_match_epi(tail(xs), saves)), saves)
                        if (not (xa_be_x64_crf_match_epi(tail(xs), saves) is None))
                        else None
                    )
                    if (not ((al_len(tgt) >= 3) and al_truthy(string_eq_at(tgt, 0, "rt_"))))
                    else None
                )
                if stringp(tgt)
                else None
            )
        else:
            return xa_be_x64_crf_all_tail_p(tail(xs), saves)

# Rewrite the validated IR replacing the rbp prologue and every matched epilogue with push/pop / sub-rsp.
# When `pad-traps` is true (zero returning calls, even push count), emit `(12 4 8)` immediately before each cold
# noreturn trap `call` so SysV 16-byte stack alignment holds at every call with zero hot-path overhead.
# When `tail-opt` is true (`kept == nil` and every returning call is a tail call), emit `(7 tgt)` with no stack pad.
# local
def xa_be_x64_crf_rewrite(xs, saves, pro_rev, epi_rev, pad_traps, tail_opt, done_pro, acc):
    if (xs is None):
        return reverse(acc)
    elif ((not al_truthy(done_pro)) and al_equal(head(xs), [18, 5])):
        pm = xa_be_x64_crf_match_pro(xs)
        return xa_be_x64_crf_rewrite(tail(pm), saves, pro_rev, epi_rev, pad_traps, tail_opt, True, append(pro_rev, acc))
    elif (al_truthy(tail_opt) and
        al_num_eq(head(head(xs)), 9) and
        (not al_truthy(xa_be_x64_noreturn_rt_p(nth(1, head(xs)))))):
        em = xa_be_x64_crf_match_epi(tail(xs), saves)
        return xa_be_x64_crf_rewrite(tail(em), saves, pro_rev, epi_rev, pad_traps, tail_opt, done_pro, cons([7, nth(1, head(xs))], acc))
    elif al_truthy((lambda em: al_bool((not (em is None))))(xa_be_x64_crf_match_epi(xs, saves))):
        em = xa_be_x64_crf_match_epi(xs, saves)
        return xa_be_x64_crf_rewrite(tail(em), saves, pro_rev, epi_rev, pad_traps, tail_opt, done_pro, cons([21], append(epi_rev, acc)))
    elif (al_truthy(pad_traps) and
        al_num_eq(head(head(xs)), 9) and
        al_truthy(xa_be_x64_noreturn_rt_p(nth(1, head(xs))))):
        return xa_be_x64_crf_rewrite(tail(xs), saves, pro_rev, epi_rev, pad_traps, tail_opt, done_pro, cons(head(xs), cons([12, 4, 8], acc)))
    else:
        return xa_be_x64_crf_rewrite(tail(xs), saves, pro_rev, epi_rev, pad_traps, tail_opt, done_pro, cons(head(xs), acc))

# Build a map from label -> remaining instruction tail for O(1) dead-register checks at branch targets.
def xa_be_x64_pp_lbl_tails(xs, m):
    if (xs is None):
        return m
    elif al_num_eq(head(head(xs)), 0):
        return xa_be_x64_pp_lbl_tails(tail(xs), map_put(m, nth(1, head(xs)), tail(xs)))
    else:
        return xa_be_x64_pp_lbl_tails(tail(xs), m)

# Post-liveness `tzcnt` coalescing: `(189 d s) (1 r d) ...` -> `(189 r s) ...` once `p2` drops dead shift copies.
# local
def xa_be_x64_pp_tzcnt_coal(d, s, r, rest, fuel: int, single_ret_p, acc):
    if ((rest is None) or (fuel <= 0)):
        return None
    else:
        ins = head(rest)
        op = head(ins)
        if (al_num_eq(op, 21) and
            (not al_num_eq(d, 0)) and
            (not al_num_eq(d, 3)) and
            (not al_num_eq(d, 4)) and
            (not al_num_eq(d, 5)) and
            (not al_num_eq(d, 12)) and
            (not al_num_eq(d, 13)) and
            (not al_num_eq(d, 14)) and
            (not al_num_eq(d, 15)) and
            (al_truthy(single_ret_p) or
                ((not al_num_eq(d, 1)) and (not al_num_eq(d, 2)) and (not al_num_eq(d, 8))))):
            return xa_rev_prepend(cons(ins, acc), tail(rest))
        elif (al_num_eq(op, 4) and (not al_num_eq(head(tail(ins)), r))):
            if al_num_eq(head(tail(ins)), d):
                return xa_rev_prepend(acc, rest)
            else:
                return xa_be_x64_pp_tzcnt_coal(d, s, r, tail(rest), al_wrap((fuel - 1)), single_ret_p, cons(ins, acc))
        elif ((al_num_eq(op, 34) or al_num_eq(op, 35) or al_num_eq(op, 36)) and
            (not al_num_eq(head(tail(ins)), r)) and
            (not al_num_eq(head(tail(ins)), d))):
            return xa_be_x64_pp_tzcnt_coal(d, s, r, tail(rest), al_wrap((fuel - 1)), single_ret_p, cons(ins, acc))
        elif ((al_num_eq(op, 57) or al_num_eq(op, 58) or al_num_eq(op, 67)) and
            (not al_num_eq(d, 1)) and
            (not al_num_eq(r, 1)) and
            (not al_num_eq(head(tail(ins)), r)) and
            (not al_num_eq(head(tail(ins)), d))):
            return xa_be_x64_pp_tzcnt_coal(d, s, r, tail(rest), al_wrap((fuel - 1)), single_ret_p, cons(ins, acc))
        elif ((al_num_eq(op, 23) or
                al_num_eq(op, 24) or
                al_num_eq(op, 25) or
                al_num_eq(op, 26) or
                al_num_eq(op, 27)) and
            (not al_num_eq(head(tail(ins)), r)) and
            (not al_num_eq(head(tail(ins)), d))):
            s2 = (r if al_num_eq(nth(2, ins), d) else nth(2, ins))
            return xa_be_x64_pp_tzcnt_coal(d, s, r, tail(rest), al_wrap((fuel - 1)), single_ret_p, cons([op, head(tail(ins)), s2], acc))
        elif ((al_num_eq(op, 188) or al_num_eq(op, 45)) and
            (not al_num_eq(nth(1, ins), d)) and
            (not al_num_eq(nth(2, ins), d))):
            sv = (r if al_num_eq(nth(3, ins), d) else nth(3, ins))
            nins = (
                [op, nth(1, ins), nth(2, ins), sv, nth(4, ins)]
                if pairp(tail(tail(tail(tail(ins)))))
                else [op, nth(1, ins), nth(2, ins), sv]
            )
            return xa_be_x64_pp_tzcnt_coal(d, s, r, tail(rest), al_wrap((fuel - 1)), single_ret_p, cons(nins, acc))
        elif (al_num_eq(op, 148) and
            (not al_num_eq(head(tail(ins)), r)) and
            (not al_num_eq(head(tail(ins)), d))):
            b = (r if al_num_eq(nth(2, ins), d) else nth(2, ins))
            ix = (r if al_num_eq(nth(3, ins), d) else nth(3, ins))
            if al_num_eq(ix, 4):
                return None
            else:
                return xa_be_x64_pp_tzcnt_coal(d, s, r, tail(rest), al_wrap((fuel - 1)), single_ret_p, cons([148, head(tail(ins)), b, ix, nth(4, ins), nth(5, ins)], acc))
        else:
            return None

# True when `xs` only uses `rcx` (1) as shift count in `(57/58/67 r)` before `rcx` dies (no other reads of `rcx` or flags).
# local
def xa_be_x64_pp_rcx_shift_only_p(xs, lt_m, fuel: int, single_ret_p):
    if ((xs is None) or (fuel <= 0)):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        if (al_num_eq(op, 57) or al_num_eq(op, 58) or al_num_eq(op, 67)):
            return (
                xa_be_x64_pp_const_ret_p(1, tail(xs), 8, single_ret_p)
                if (not al_num_eq(head(tail(ins)), 1))
                else None
            )
        elif (al_num_eq(op, 10) or al_num_eq(op, 12) or al_num_eq(op, 11) or al_num_eq(op, 4)):
            return (
                xa_be_x64_pp_rcx_shift_only_p(tail(xs), lt_m, al_wrap((fuel - 1)), single_ret_p)
                if (not al_num_eq(head(tail(ins)), 1))
                else None
            )
        elif al_num_eq(op, 22):
            return (
                (
                    xa_be_x64_pp_rcx_shift_only_p(tail(xs), lt_m, al_wrap((fuel - 1)), single_ret_p)
                    if (not al_num_eq(nth(2, ins), 1))
                    else None
                )
                if (not al_num_eq(head(tail(ins)), 1))
                else None
            )
        elif (al_num_eq(op, 5) or al_num_eq(op, 6)):
            return (
                xa_be_x64_pp_rcx_shift_only_p(tail(xs), lt_m, al_wrap((fuel - 1)), single_ret_p)
                if al_truthy(xa_be_x64_pp_dead_at_lbl_p(1, nth(2, ins), lt_m, single_ret_p))
                else None
            )
        else:
            return None

# Skip a short prefix of instructions that do not touch GPR `r` (stopping at `(0 L)` labels, indirect transfers, or returns)
# before an equality compare on `r`. Returns `(cons rev-prefix tail)` or nil.
# local
def xa_be_x64_pp_skip_indep(r, xs, lt_m, fuel: int, single_ret_p, acc):
    if ((xs is None) or (fuel <= 0)):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        if (al_num_eq(op, 10) and al_num_eq(head(tail(ins)), r)):
            return cons(acc, xs)
        elif (al_num_eq(op, 51) or al_num_eq(op, 191)):
            return xa_be_x64_pp_skip_indep(r, tail(xs), lt_m, al_wrap((fuel - 1)), single_ret_p, cons(ins, acc))
        elif ((al_num_eq(op, 5) or al_num_eq(op, 6)) and
            al_truthy(xa_be_x64_pp_dead_at_tgt_p(r, nth(2, ins), lt_m, single_ret_p))):
            return xa_be_x64_pp_skip_indep(r, tail(xs), lt_m, al_wrap((fuel - 1)), single_ret_p, cons(ins, acc))
        elif ((al_num_eq(op, 1) or
                al_num_eq(op, 2) or
                al_num_eq(op, 14) or
                al_num_eq(op, 22) or
                al_num_eq(op, 26) or
                al_num_eq(op, 28) or
                al_num_eq(op, 263) or
                al_num_eq(op, 38) or
                al_num_eq(op, 135) or
                al_num_eq(op, 143) or
                al_num_eq(op, 245) or
                al_num_eq(op, 261)) and
            (not al_num_eq(head(tail(ins)), r)) and
            (not al_num_eq(nth(2, ins), r))):
            return xa_be_x64_pp_skip_indep(r, tail(xs), lt_m, al_wrap((fuel - 1)), single_ret_p, cons(ins, acc))
        elif ((al_num_eq(op, 4) or al_num_eq(op, 10) or al_num_eq(op, 31) or al_num_eq(op, 141)) and
            (not al_num_eq(head(tail(ins)), r))):
            return xa_be_x64_pp_skip_indep(r, tail(xs), lt_m, al_wrap((fuel - 1)), single_ret_p, cons(ins, acc))
        elif (al_num_eq(op, 140) and (not al_num_eq(nth(2, ins), r))):
            return xa_be_x64_pp_skip_indep(r, tail(xs), lt_m, al_wrap((fuel - 1)), single_ret_p, cons(ins, acc))
        else:
            return None

# Fold `(143 r b d) (31 r 65535)` (`movswq` + `and 0xffff`) when `r` is only tested for zero (`e`/`ne` -> macro-fused
# `test r, r`) or compared for equality against 16-bit constants (`0..65535` -> signed `sext16` compare without `and`).
# Returns `(cons emitted-rev rest)` or nil.
# local
def xa_be_x64_pp_try_u16_mask(ins, r1, lt_m, single_ret_p):
    r = head(tail(ins))
    if (al_num_eq(r, 4) or
        al_num_eq(r, 5) or
        (r1 is None) or
        (not al_num_eq(head(head(r1)), 31)) or
        (not al_num_eq(head(tail(head(r1))), r)) or
        (not al_equal(nth(2, head(r1)), 65535)) or
        (tail(r1) is None)):
        return None
    else:
        r2 = tail(r1)
        i2 = head(r2)
        op2 = head(i2)
        if ((al_num_eq(op2, 5) or al_num_eq(op2, 6)) and
            (al_equal(head(tail(i2)), "e") or al_equal(head(tail(i2)), "ne")) and
            al_truthy(xa_be_x64_pp_flags_dead_p(tail(r2), 16)) and
            al_truthy(xa_be_x64_pp_flags_dead_p(lt_m.get(nth(2, i2)), 16)) and
            al_truthy(xa_be_x64_pp_dead_at_tgt_p(r, nth(2, i2), lt_m, single_ret_p)) and
            al_truthy(xa_be_x64_pp_overwrites_soon_sr_p(r, tail(r2), lt_m, 24, single_ret_p))):
            return cons([i2, [28, r, r], ins], tail(r2))
        elif ((al_num_eq(op2, 144) or al_num_eq(op2, 39)) and
            al_num_eq(nth(3, i2), r) and
            (not al_num_eq(nth(1, i2), r)) and
            al_truthy(xa_be_x64_pp_overwrites_soon_sr_p(r, tail(r2), lt_m, 40, single_ret_p)) and
            al_truthy(xa_be_x64_pp_flags_dead_p(tail(r2), 16))):
            return cons([i2, ins], tail(r2))
        else:
            sk = (
                xa_be_x64_pp_skip_indep(r, r2, lt_m, 24, single_ret_p, None)
                if al_truthy(xa_be_x64_pp_flags_dead_p(r2, 16))
                else None
            )
            if (sk is None):
                return None
            else:
                pre_rev = head(sk)
                c2 = tail(sk)
                ci = head(c2)
                if (not (al_num_eq(head(ci), 10) and
                    al_num_eq(head(tail(ci)), r) and
                    numberp(nth(2, ci)) and
                    (nth(2, ci) >= 0) and
                    (nth(2, ci) <= 65535) and
                    pairp(tail(c2)) and
                    (al_num_eq(head(head(tail(c2))), 5) or al_num_eq(head(head(tail(c2))), 6)) and
                    (al_equal(head(tail(head(tail(c2)))), "e") or al_equal(head(tail(head(tail(c2)))), "ne")) and
                    al_truthy(xa_be_x64_pp_dead_at_tgt_p(r, nth(2, head(tail(c2))), lt_m, single_ret_p)) and
                    al_truthy(xa_be_x64_pp_flags_dead_p(lt_m.get(nth(2, head(tail(c2)))), 16)))):
                    return None
                else:
                    k1 = nth(2, ci)
                    sk1 = ((k1 - 65536) if (k1 >= 32768) else k1)
                    j1 = head(tail(c2))
                    r3 = tail(tail(c2))
                    mid = xa_append_fast(pre_rev, [ins])
                    if (al_truthy(xa_be_x64_pp_overwrites_soon_sr_p(r, r3, lt_m, 8, single_ret_p)) and
                        al_truthy(xa_be_x64_pp_flags_dead_p(r3, 16))):
                        return cons(cons(j1, cons([10, r, sk1], mid)), r3)
                    elif (pairp(r3) and
                        al_num_eq(head(head(r3)), 10) and
                        al_num_eq(head(tail(head(r3))), r) and
                        numberp(nth(2, head(r3))) and
                        (nth(2, head(r3)) >= 0) and
                        (nth(2, head(r3)) <= 65535) and
                        pairp(tail(r3)) and
                        (al_num_eq(head(head(tail(r3))), 5) or al_num_eq(head(head(tail(r3))), 6)) and
                        (al_equal(head(tail(head(tail(r3)))), "e") or al_equal(head(tail(head(tail(r3)))), "ne")) and
                        al_truthy(xa_be_x64_pp_dead_at_tgt_p(r, nth(2, head(tail(r3))), lt_m, single_ret_p)) and
                        al_truthy(xa_be_x64_pp_flags_dead_p(lt_m.get(nth(2, head(tail(r3)))), 16)) and
                        al_truthy(xa_be_x64_pp_flags_dead_p(tail(tail(r3)), 16)) and
                        al_truthy(xa_be_x64_pp_overwrites_soon_sr_p(r, tail(tail(r3)), lt_m, 16, single_ret_p))):
                        k2 = nth(2, head(r3))
                        sk2 = ((k2 - 65536) if (k2 >= 32768) else k2)
                        j2 = head(tail(r3))
                        return cons(cons(j2, cons([10, r, sk2], cons(j1, cons([10, r, sk1], mid)))), tail(tail(r3)))
                    else:
                        return None

# Post-liveness raw micro-peepholes:
# (1) `(10 r K) (5 cc L) (12 r K)` -> `(12 r K) (5 cc L)` when `r` is dead at `L` (exact same flags on x86-64);
# (2) `(189 d s) (1 r d)` coalesced to `(189 r s)` after `p2` removes dead shift-result copies;
# (3) `(1 11 a) (1 a b) (24 a 11) (22 a c) (5 cc L)` -> `(1 11 b) (24 11 a) (22 11 c) (5 cc L)` when `a` dies.
# local
def xa_be_x64_pp_raw_loop(xs, lt_m, align32_p, single_ret_p, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        op = head(ins)
        r1 = tail(xs)
        if (al_num_eq(op, 10) and
            pairp(r1) and
            (al_num_eq(head(head(r1)), 5) or al_num_eq(head(head(r1)), 6)) and
            pairp(tail(r1)) and
            al_num_eq(head(head(tail(r1))), 12) and
            al_truthy((
                lambda r, k, j, subi:
                    (
                        (
                            xa_be_x64_pp_dead_at_lbl_p(r, nth(2, j), lt_m, single_ret_p)
                            if al_equal(nth(2, subi), k)
                            else None
                        )
                        if al_num_eq(head(tail(subi)), r)
                        else None
                    )
            )(head(tail(ins)), nth(2, ins), head(r1), head(tail(r1))))):
            return xa_be_x64_pp_raw_loop(tail(tail(r1)), lt_m, align32_p, single_ret_p, cons(head(r1), cons(head(tail(r1)), acc)))
        elif (al_num_eq(op, 189) and
            pairp(r1) and
            al_num_eq(head(head(r1)), 1) and
            al_num_eq(nth(2, head(r1)), head(tail(ins))) and
            al_truthy((
                lambda r, d:
                    (
                        al_bool((not al_num_eq(r, d))) and
                        (al_bool((not al_num_eq(r, 4))) and al_bool((not al_num_eq(r, 5))))
                    )
            )(head(tail(head(r1))), head(tail(ins))))):
            d = head(tail(ins))
            s = nth(2, ins)
            r = head(tail(head(r1)))
            coal = xa_be_x64_pp_tzcnt_coal(d, s, r, tail(r1), 12, single_ret_p, None)
            if (coal is None):
                return xa_be_x64_pp_raw_loop(r1, lt_m, align32_p, single_ret_p, cons(ins, acc))
            else:
                acc0 = (
                    tail(acc)
                    if ((not al_num_eq(d, s)) and
                        pairp(acc) and
                        al_num_eq(head(head(acc)), 163) and
                        al_num_eq(head(tail(head(acc))), d) and
                        al_num_eq(nth(2, head(acc)), d))
                    else acc
                )
                acc1 = (acc0 if al_num_eq(r, s) else cons([163, r, r], acc0))
                return xa_be_x64_pp_raw_loop(coal, lt_m, align32_p, single_ret_p, cons([189, r, s], acc1))
        elif (al_num_eq(op, 1) and
            al_num_eq(head(tail(ins)), 11) and
            pairp(r1) and
            al_num_eq(head(head(r1)), 1) and
            pairp(tail(r1)) and
            al_num_eq(head(head(tail(r1))), 24) and
            pairp(tail(tail(r1))) and
            al_num_eq(head(head(tail(tail(r1)))), 22) and
            pairp(tail(tail(tail(r1)))) and
            (al_num_eq(head(head(tail(tail(tail(r1))))), 5) or
                al_num_eq(head(head(tail(tail(tail(r1))))), 6)) and
            al_truthy((
                lambda a:
                    (
                        lambda b:
                            (
                                lambda subi:
                                    (
                                        lambda cmpi:
                                            (
                                                lambda j:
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
                                                                                                    xa_be_x64_pp_overwrites_soon_sr_p(11, tail(tail(tail(tail(r1)))), lt_m, 10, single_ret_p)
                                                                                                    if al_truthy(xa_be_x64_pp_overwrites_soon_sr_p(a, tail(tail(tail(tail(r1)))), lt_m, 10, single_ret_p))
                                                                                                    else None
                                                                                                )
                                                                                                if al_truthy(xa_be_x64_pp_dead_at_lbl_p(11, nth(2, j), lt_m, single_ret_p))
                                                                                                else None
                                                                                            )
                                                                                            if al_truthy(xa_be_x64_pp_dead_at_lbl_p(a, nth(2, j), lt_m, single_ret_p))
                                                                                            else None
                                                                                        )
                                                                                        if (not al_num_eq(nth(2, cmpi), a))
                                                                                        else None
                                                                                    )
                                                                                    if (not al_num_eq(nth(2, cmpi), 11))
                                                                                    else None
                                                                                )
                                                                                if al_num_eq(head(tail(cmpi)), a)
                                                                                else None
                                                                            )
                                                                            if al_num_eq(nth(2, subi), 11)
                                                                            else None
                                                                        )
                                                                        if al_num_eq(head(tail(subi)), a)
                                                                        else None
                                                                    )
                                                                    if al_num_eq(head(tail(head(r1))), a)
                                                                    else None
                                                                )
                                                                if (not al_num_eq(a, b))
                                                                else None
                                                            )
                                                            if (not al_num_eq(b, 11))
                                                            else None
                                                        )
                                                        if (not al_num_eq(a, 11))
                                                        else None
                                                    )
                                            )(head(tail(tail(tail(r1)))))
                                    )(head(tail(tail(r1))))
                            )(head(tail(r1)))
                    )(nth(2, head(r1)))
            )(nth(2, ins)))):
            a = nth(2, ins)
            b = nth(2, head(r1))
            cmpi = head(tail(tail(r1)))
            j = head(tail(tail(tail(r1))))
            rest = tail(tail(tail(tail(r1))))
            return xa_be_x64_pp_raw_loop(rest, lt_m, align32_p, single_ret_p, cons(j, cons([22, 11, nth(2, cmpi)], cons([24, 11, a], cons([1, 11, b], acc)))))
        elif (al_num_eq(op, 31) and
            al_num_eq(head(tail(ins)), 1) and
            al_equal(nth(2, ins), 63) and
            pairp(r1) and
            (al_num_eq(head(head(r1)), 10) or
                al_num_eq(head(head(r1)), 12) or
                al_num_eq(head(head(r1)), 22)) and
            al_truthy(xa_be_x64_pp_rcx_shift_only_p(r1, lt_m, 8, single_ret_p))):
            return xa_be_x64_pp_raw_loop(r1, lt_m, align32_p, single_ret_p, acc)
        elif (al_num_eq(op, 34) and
            al_truthy((lambda k: (al_bool((k >= 1)) and al_bool((k <= 3))))(nth(2, ins))) and
            (not al_num_eq(head(tail(ins)), 4)) and
            (not al_num_eq(head(tail(ins)), 5)) and
            pairp(r1) and
            al_num_eq(head(head(r1)), 23) and
            al_num_eq(head(tail(head(r1))), head(tail(ins))) and
            (not al_num_eq(nth(2, head(r1)), head(tail(ins)))) and
            (not al_num_eq(nth(2, head(r1)), 4)) and
            (not al_num_eq(nth(2, head(r1)), 5)) and
            pairp(tail(r1)) and
            al_num_eq(head(head(tail(r1))), 21)):
            return xa_be_x64_pp_raw_loop(tail(r1), lt_m, align32_p, single_ret_p, cons([148, head(tail(ins)), nth(2, head(r1)), head(tail(ins)), nth(2, ins), 0], acc))
        elif (al_num_eq(op, 1) and
            al_num_eq(nth(2, ins), 11) and
            (not al_num_eq(head(tail(ins)), 11)) and
            (not al_num_eq(head(tail(ins)), 4)) and
            (not al_num_eq(head(tail(ins)), 5)) and
            pairp(r1) and
            al_num_eq(head(head(r1)), 33) and
            al_num_eq(head(tail(head(r1))), head(tail(ins))) and
            al_equal(nth(2, head(r1)), -1) and
            pairp(tail(r1)) and
            al_num_eq(head(head(tail(r1))), 190) and
            al_num_eq(nth(3, head(tail(r1))), head(tail(ins))) and
            (not al_num_eq(nth(1, head(tail(r1))), head(tail(ins)))) and
            (not al_num_eq(nth(2, head(tail(r1))), head(tail(ins)))) and
            (not al_num_eq(nth(1, head(tail(r1))), 11)) and
            (not al_num_eq(nth(2, head(tail(r1))), 11)) and
            al_truthy(xa_be_x64_pp_overwrites_soon_sr_p(head(tail(ins)), tail(tail(r1)), lt_m, 8, single_ret_p)) and
            al_truthy(xa_be_x64_pp_overwrites_soon_sr_p(11, tail(tail(r1)), lt_m, 8, single_ret_p))):
            rmw = head(tail(r1))
            aop = nth(5, rmw)
            inv = (
                [62, 11]
                if (al_num_eq(aop, 23) or
                    al_num_eq(aop, 24) or
                    al_num_eq(aop, 25) or
                    al_num_eq(aop, 26) or
                    al_num_eq(aop, 27))
                else [33, 11, -1]
            )
            return xa_be_x64_pp_raw_loop(tail(tail(r1)), lt_m, align32_p, single_ret_p, cons([190, nth(1, rmw), nth(2, rmw), 11, nth(4, rmw), aop], cons(inv, acc)))
        elif (al_num_eq(op, 143) and (not (xa_be_x64_pp_try_u16_mask(ins, r1, lt_m, single_ret_p) is None))):
            m = xa_be_x64_pp_try_u16_mask(ins, r1, lt_m, single_ret_p)
            return xa_be_x64_pp_raw_loop(tail(m), lt_m, align32_p, single_ret_p, append(head(m), acc))
        elif (al_num_eq(op, 34) and (not (xa_be_x64_pp_try_shl_lea(ins, r1, acc, lt_m) is None))):
            m = xa_be_x64_pp_try_shl_lea(ins, r1, acc, lt_m)
            return xa_be_x64_pp_raw_loop(nth(2, m), lt_m, align32_p, single_ret_p, append(nth(0, m), nth(1, m)))
        elif (al_truthy(align32_p) and
            al_num_eq(op, 51) and
            pairp(acc) and
            al_truthy((
                lambda pop:
                    (
                        al_bool(al_num_eq(pop, 7)) or
                        (al_bool(al_num_eq(pop, 8)) or (al_bool(al_num_eq(pop, 21)) or al_bool(al_num_eq(pop, 75))))
                    )
            )(head(head(acc)))) and
            pairp(r1) and
            al_num_eq(head(head(r1)), 0) and
            al_truthy(xa_be_x64_pp_tight_loop_p(nth(1, head(r1)), tail(r1), 42))):
            return xa_be_x64_pp_raw_loop(r1, lt_m, align32_p, single_ret_p, cons([191], acc))
        elif (al_num_eq(op, 3) and
            al_num_eq(nth(1, ins), 5) and
            (nth(2, ins) < -8) and
            (not al_num_eq(nth(3, ins), 4)) and
            (not al_num_eq(nth(3, ins), 5)) and
            pairp(r1) and
            al_num_eq(head(head(r1)), 2) and
            al_num_eq(nth(2, head(r1)), 5) and
            al_num_eq(nth(3, head(r1)), nth(2, ins)) and
            (not al_num_eq(head(tail(head(r1))), 4)) and
            (not al_num_eq(head(tail(head(r1))), 5))):
            d = head(tail(head(r1)))
            s = nth(3, ins)
            return xa_be_x64_pp_raw_loop(tail(r1), lt_m, align32_p, single_ret_p, (cons(ins, acc) if al_num_eq(d, s) else cons([1, d, s], cons(ins, acc))))
        elif (al_num_eq(op, 142) and
            al_num_eq(nth(1, ins), 5) and
            (nth(2, ins) < -8) and
            pairp(r1) and
            al_num_eq(head(head(r1)), 2) and
            al_num_eq(nth(2, head(r1)), 5) and
            al_num_eq(nth(3, head(r1)), nth(2, ins)) and
            (not al_num_eq(head(tail(head(r1))), 4)) and
            (not al_num_eq(head(tail(head(r1))), 5))):
            d = head(tail(head(r1)))
            k = nth(3, ins)
            rep = (
                [163, d, d]
                if (al_equal(k, 0) and al_truthy(xa_be_x64_pp_flags_dead_p(tail(r1), 16)))
                else [4, d, k]
            )
            return xa_be_x64_pp_raw_loop(tail(r1), lt_m, align32_p, single_ret_p, cons(rep, cons(ins, acc)))
        elif (al_num_eq(op, 4) and
            numberp(nth(2, ins)) and
            (nth(2, ins) > 0) and
            (nth(2, ins) <= 9223372036854775807) and
            pairp(r1) and
            al_num_eq(head(head(r1)), 28) and
            al_num_eq(head(tail(head(r1))), head(tail(ins))) and
            al_num_eq(nth(2, head(r1)), head(tail(ins))) and
            pairp(tail(r1)) and
            (al_num_eq(head(head(tail(r1))), 5) or al_num_eq(head(head(tail(r1))), 6)) and
            al_truthy((
                lambda cc:
                    (al_equal(cc, "le") or (al_equal(cc, "l") or (al_equal(cc, "e") or al_equal(cc, "s"))))
            )(head(tail(head(tail(r1)))))) and
            al_truthy(xa_be_x64_pp_flags_dead_p(tail(tail(r1)), 16))):
            return xa_be_x64_pp_raw_loop(tail(tail(r1)), lt_m, align32_p, single_ret_p, cons(ins, acc))
        elif (al_num_eq(op, 2) and
            (not al_num_eq(head(tail(ins)), 4)) and
            (not al_num_eq(head(tail(ins)), 5)) and
            al_num_eq(nth(2, ins), 5) and
            (nth(3, ins) < -8) and
            pairp(r1) and
            al_num_eq(head(head(r1)), 12) and
            al_num_eq(head(tail(head(r1))), head(tail(ins))) and
            pairp(tail(r1)) and
            al_num_eq(head(head(tail(r1))), 3) and
            al_num_eq(nth(1, head(tail(r1))), 5) and
            al_num_eq(nth(3, head(tail(r1))), head(tail(ins))) and
            (not al_num_eq(nth(2, head(tail(r1))), nth(3, ins))) and
            pairp(tail(tail(r1))) and
            al_equal(head(tail(tail(r1))), ins) and
            pairp(tail(tail(tail(r1)))) and
            al_num_eq(head(head(tail(tail(tail(r1))))), 12) and
            al_num_eq(head(tail(head(tail(tail(tail(r1)))))), head(tail(ins))) and
            pairp(tail(tail(tail(tail(r1))))) and
            al_num_eq(head(head(tail(tail(tail(tail(r1)))))), 3) and
            al_num_eq(nth(1, head(tail(tail(tail(tail(r1)))))), 5) and
            al_num_eq(nth(3, head(tail(tail(tail(tail(r1)))))), head(tail(ins))) and
            (not al_num_eq(nth(2, head(tail(tail(tail(tail(r1)))))), nth(3, ins)))):
            r = head(tail(ins))
            k1 = nth(2, head(r1))
            st1 = head(tail(r1))
            k2 = nth(2, head(tail(tail(tail(r1)))))
            st2 = head(tail(tail(tail(tail(r1)))))
            rest2 = tail(tail(tail(tail(tail(r1)))))
            dk12 = (k2 - k1)
            has3 = (
                pairp(rest2) and
                (
                    al_equal(head(rest2), ins) and
                    (
                        pairp(tail(rest2)) and
                        (
                            al_bool(al_num_eq(head(head(tail(rest2))), 12)) and
                            (
                                al_bool(al_num_eq(head(tail(head(tail(rest2)))), r)) and
                                (
                                    pairp(tail(tail(rest2))) and
                                    (
                                        al_bool(al_num_eq(head(head(tail(tail(rest2)))), 3)) and
                                        (
                                            al_bool(al_num_eq(nth(1, head(tail(tail(rest2)))), 5)) and
                                            (
                                                al_bool(al_num_eq(nth(3, head(tail(tail(rest2)))), r)) and
                                                al_bool((not al_num_eq(nth(2, head(tail(tail(rest2)))), nth(3, ins))))
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
            k3 = (nth(2, head(tail(rest2))) if al_truthy(has3) else 0)
            dk23 = (k3 - k2)
            if (al_truthy(has3) and
                al_truthy(xa_be_x64_i32_fits(dk12)) and
                al_truthy(xa_be_x64_i32_fits(dk23)) and
                al_truthy(xa_be_x64_pp_flags_dead_p(tail(tail(tail(rest2))), 16))):
                return xa_be_x64_pp_raw_loop(tail(tail(tail(rest2))), lt_m, align32_p, single_ret_p, cons(
                    head(tail(tail(rest2))),
                    cons([12, r, dk23], cons(st2, cons([12, r, dk12], cons(st1, cons(head(r1), cons(ins, acc))))))
                ))
            elif (al_truthy(xa_be_x64_i32_fits(dk12)) and al_truthy(xa_be_x64_pp_flags_dead_p(rest2, 16))):
                return xa_be_x64_pp_raw_loop(rest2, lt_m, align32_p, single_ret_p, cons(st2, cons([12, r, dk12], cons(st1, cons(head(r1), cons(ins, acc))))))
            else:
                return xa_be_x64_pp_raw_loop(r1, lt_m, align32_p, single_ret_p, cons(ins, acc))
        else:
            m = xa_be_x64_pp_try_r2(ins, r1, lt_m, single_ret_p)
            if (not (m is None)):
                return xa_be_x64_pp_raw_loop(tail(m), lt_m, align32_p, single_ret_p, append(head(m), acc))
            else:
                return xa_be_x64_pp_raw_loop(r1, lt_m, align32_p, single_ret_p, cons(ins, acc))

# Post-liveness fold of `(34 d k)` (k in 1..3) + `(11 d imm)` / `(14 t d imm)` + optional `(2 tmp 5 off)` +
# `(148 dst b idx 0 d2)` into one scaled `lea-sib` when `d` and flags are dead after. Also coalesces an identical
# preceding stack reload `(2 d 5 off)` in `acc` with `(2 tmp 5 off)`. Returns `(list rev-out new-acc rest)`.
# local
def xa_be_x64_pp_try_shl_lea(ins, r1, acc, lt_m):
    d = head(tail(ins))
    k = nth(2, ins)
    if ((r1 is None) or
        (tail(r1) is None) or
        (not numberp(k)) or
        (k < 1) or
        (k > 3) or
        al_num_eq(d, 4) or
        al_num_eq(d, 5)):
        return None
    else:
        ins1 = head(r1)
        op1 = head(ins1)
        if (not ((al_num_eq(op1, 11) and al_num_eq(head(tail(ins1)), d)) or
            (al_num_eq(op1, 14) and
                al_num_eq(nth(2, ins1), d) and
                (not al_num_eq(head(tail(ins1)), 4)) and
                (not al_num_eq(head(tail(ins1)), 5))))):
            return None
        else:
            treg = head(tail(ins1))
            imm = (nth(2, ins1) if al_num_eq(op1, 11) else nth(3, ins1))
            m1 = head(tail(r1))
            skip_ld = (
                al_bool(al_num_eq(head(m1), 2)) and
                (
                    al_bool(al_num_eq(nth(2, m1), 5)) and
                    (
                        al_bool((not al_num_eq(head(tail(m1)), d))) and
                        (
                            al_bool((not al_num_eq(head(tail(m1)), treg))) and
                            (pairp(tail(tail(r1))) and al_bool(al_num_eq(head(head(tail(tail(r1)))), 148)))
                        )
                    )
                )
            )
            ins2 = (head(tail(tail(r1))) if al_truthy(skip_ld) else m1)
            r3 = (tail(tail(tail(r1))) if al_truthy(skip_ld) else tail(tail(r1)))
            if (not (al_num_eq(head(ins2), 148) and al_num_eq(nth(4, ins2), 0))):
                return None
            else:
                dst = nth(1, ins2)
                b = nth(2, ins2)
                i = nth(3, ins2)
                sum_2 = (imm + nth(5, ins2))
                other = (b if (al_num_eq(i, treg) and (not al_num_eq(b, treg)) and (not al_num_eq(b, d))) else (i if (al_num_eq(b, treg) and (not al_num_eq(i, treg)) and (not al_num_eq(i, d))) else -1))
                same_slot = (
                    (
                        pairp(acc) and
                        (
                            al_bool(al_num_eq(head(head(acc)), 2)) and
                            (
                                al_bool(al_num_eq(head(tail(head(acc))), d)) and
                                (
                                    al_bool(al_num_eq(nth(2, head(acc)), 5)) and
                                    (
                                        al_bool(al_num_eq(nth(3, head(acc)), nth(3, m1))) and
                                        (al_bool((not al_num_eq(head(tail(m1)), 4))) and al_bool((not al_num_eq(head(tail(m1)), 5))))
                                    )
                                )
                            )
                        )
                    )
                    if al_truthy(skip_ld)
                    else None
                )
                if ((other >= 0) and
                    al_truthy(xa_be_x64_i32_fits(sum_2)) and
                    (not (al_num_eq(other, 5) and (sum_2 < 0))) and
                    ((not al_truthy(skip_ld)) or
                        ((not al_num_eq(head(tail(m1)), other)) and (not al_num_eq(head(tail(m1)), dst)))) and
                    (al_num_eq(dst, d) or al_truthy(xa_be_x64_pp_overwrites_soon_p(d, r3, lt_m, 8))) and
                    (al_num_eq(treg, d) or
                        al_num_eq(dst, treg) or
                        al_truthy(xa_be_x64_pp_overwrites_soon_p(treg, r3, lt_m, 8))) and
                    al_truthy(xa_be_x64_pp_flags_dead_p(r3, 16))):
                    if al_truthy(same_slot):
                        return [[[148, dst, other, head(tail(m1)), k, sum_2], m1], tail(acc), r3]
                    else:
                        nlea = [148, dst, other, d, k, sum_2]
                        return [([nlea, m1] if al_truthy(skip_ld) else [nlea]), acc, r3]
                else:
                    return None

# Emit 4-lane scalar fold of already-prepped 256-bit `pipe-y` via `hi-y`/`t-y`/`k-out`, prepended onto reversed `acc`.
def xa_be_x64_lf_emit_fold4(pipe_y, hi_y, t_y, k_out, fold, acc):
    a1 = xa_rev_prepend(fold, cons([260, k_out, pipe_y], cons([258, hi_y, pipe_y, 1], acc)))
    a2 = xa_rev_prepend(fold, cons([260, k_out, t_y], cons([255, t_y, pipe_y, 238], a1)))
    a3 = xa_rev_prepend(fold, cons([260, k_out, hi_y], a2))
    return xa_rev_prepend(fold, cons([260, k_out, t_y], cons([255, t_y, hi_y, 238], a3)))

# Build 4 forward scalar lane lists loading `[base + u-idx + disp + 32 + 8*j]` followed by `lane0`.
# local
def xa_be_x64_lf_sc_lanes(dst, base, u_idx, disp, lane0, j: int, acc):
    if (j < 0):
        return acc
    else:
        return xa_be_x64_lf_sc_lanes(dst, base, u_idx, disp, lane0, al_wrap((j - 1)), cons(cons([187, dst, base, u_idx, (disp + al_wrap((32 + al_wrap((8 * j)))))], lane0), acc))

# True when scalar fold instruction list `xs` contains an integer multiply (`op 37` or `op 77`).
def xa_be_x64_lf_has_mul_p(xs):
    if (xs is None):
        return None
    elif (al_num_eq(head(head(xs)), 37) or al_num_eq(head(head(xs)), 77)):
        return True
    else:
        return xa_be_x64_lf_has_mul_p(tail(xs))

# Build 4 forward lane extract+fold lists for prepped Mode-4 vector `py` via `hi`/`ty`/`k-out`.
# local
def xa_be_x64_lf_fold_lanes(py, hi, ty, k_out, fold):
    return [
        cons([258, hi, py, 1], cons([260, k_out, py], fold)),
        cons([255, ty, py, 238], cons([260, k_out, ty], fold)),
        cons([260, k_out, hi], fold),
        cons([255, ty, hi, 238], cons([260, k_out, ty], fold))
    ]

# Emit one pure-AVX2 Mode-4 pipeline step: load `[base+u-idx+ndisp]` and interleave `prep-fwd` (writing disjoint `pdst`)
# with folding `psrc`.
# local
def xa_be_x64_lf_pipe_step(base, u_idx, ndisp, prep_fwd, psrc, hi, ty, k_out, fold, acc):
    return xa_be_x64_avx_interleave(
        xa_be_x64_lf_fold_lanes(psrc, hi, ty, k_out, fold),
        prep_fwd,
        4,
        cons([210, 0, base, u_idx, ndisp, 0, 3], acc)
    )

# Build Hybrid Mode 4 (64 B/iter: 1-stage software-pipelined 4-lane AVX2 + 4 interleaved scalar lanes), or nil.
def xa_be_x64_lf_build_hyb64(lh, lf, u_idx, lim2, pins, n2, tdag, u1, orig_rev, cmod):
    kind = nth(0, lf)
    cnt = nth(1, lf)
    lim = nth(2, lf)
    idx_r = nth(3, lf)
    step = nth(4, lf)
    base = nth(5, lf)
    disp = nth(6, lf)
    inv_consts = nth(8, lf)
    k_out = nth(9, lf)
    k_tid = nth(10, lf)
    fold = nth(11, lf)
    dst = nth(15, lf)
    lane0 = nth(16, lf)
    pipe_y = n2
    hi_y = al_wrap((n2 + 1))
    t_y = al_wrap((n2 + 2))
    fys = tail(xa_be_x64_avx_free_list(al_wrap((n2 + 3)), None))
    loc0 = i64_vec_set(([-1] * al_len(tdag)), 0, 0)
    dr = xa_be_x64_avx_emit_v256_loop(
        1,
        al_len(tdag),
        tdag,
        None,
        u1,
        ([0] * 1),
        loc0,
        pins,
        None,
        None,
        fys,
        None
    )
    if (dr is None):
        return None
    else:
        prep_rev = xa_be_x64_avx_retarget_y(nth(4, dr), al_vec_ref(nth(0, dr), k_tid), pipe_y)
        al = xa_be_x64_avx_alloc_lbls(3, cmod, None)
        ls = head(al)
        cm1 = tail(al)
        l_vec = nth(0, ls)
        l_sc = nth(1, ls)
        l_done = nth(2, ls)
        p0 = cons(
            [5, "ge", l_sc],
            cons(([22, cnt, lim] if al_eq(kind, sym("jl-r")) else [10, cnt, lim]), [[0, lh]])
        )
        p1 = (
            cons([5, "o", l_sc], cons([11, u_idx, step], cons([1, u_idx, lim], p0)))
            if al_eq(kind, sym("jl-r"))
            else p0
        )
        p2 = cons(
            [5, "l", l_sc],
            cons(
                [10, u_idx, al_wrap((4 * step))],
                cons(
                    [5, "o", l_sc],
                    cons([24, u_idx, cnt], cons(([1, u_idx, lim] if al_eq(kind, sym("jl-r")) else [4, u_idx, lim]), p1))
                )
            )
        )
        p2b = (
            cons([5, "o", l_sc], cons([12, lim2, al_wrap((2 * step))], cons([1, lim2, lim], p2)))
            if al_eq(kind, sym("jl-r"))
            else p2
        )
        p3 = cons([5, "e", l_sc], cons([28, u_idx, u_idx], cons([16, u_idx, "rt_has_avx2_fma"], p2b)))
        p4 = xa_be_x64_avx_emit_v256_masks(
            pins,
            xa_be_x64_avx_emit_consts(inv_consts, 0, pins[0], pins[1], u_idx, p3)
        )
        p5 = (
            cons([36, u_idx, 3], cons([1, u_idx, cnt], p4))
            if al_num_eq(step, 256)
            else cons([1, u_idx, cnt], p4)
        )
        p6 = xa_append_fast(prep_rev, cons([210, 0, base, u_idx, disp, 0, 3], p5))
        b0 = cons([210, 0, base, u_idx, (disp + 64), 0, 3], cons([0, l_vec], cons([191], p6)))
        b1 = xa_be_x64_lf_emit_fold4(pipe_y, hi_y, t_y, k_out, fold, b0)
        b2 = xa_be_x64_avx_interleave(
            xa_be_x64_lf_sc_lanes(dst, base, u_idx, disp, lane0, 3, None),
            reverse(prep_rev),
            4,
            b1
        )
        b3 = cons(
            [5, "l", l_vec],
            cons(
                ([22, cnt, lim2] if al_eq(kind, sym("jl-r")) else [10, cnt, (lim - al_wrap((2 * step)))]),
                cons([11, cnt, al_wrap((2 * step))], cons([11, u_idx, 64], b2))
            )
        )
        e0 = xa_be_x64_lf_emit_fold4(pipe_y, hi_y, t_y, k_out, fold, b3)
        e1 = cons([11, cnt, step], cons([105], e0))
        e2 = (cons([36, idx_r, 3], cons([1, idx_r, cnt], e1)) if (idx_r >= 0) else e1)
        e3 = cons([5, "ge", l_done], cons(([22, cnt, lim] if al_eq(kind, sym("jl-r")) else [10, cnt, lim]), e2))
        sc = cons([0, l_sc], xa_append_fast(xa_be_x64_avx_retarget_sc(orig_rev, l_sc), [[0, l_done]]))
        return cons(xa_rev_prepend(e3, sc), cm1)

# Build pure-AVX2 1-stage ping-pong 64 B/iter Mode-4 loop (`pa`/`pb` disjoint ping-pong, zero extra scalar multiplies), or nil.
def xa_be_x64_lf_build_pipe64(lh, lf, u_idx, pins, n2, tdag, u1, orig_rev, cmod):
    kind = nth(0, lf)
    cnt = nth(1, lf)
    lim = nth(2, lf)
    idx_r = nth(3, lf)
    step = nth(4, lf)
    base = nth(5, lf)
    disp = nth(6, lf)
    inv_consts = nth(8, lf)
    k_out = nth(9, lf)
    k_tid = nth(10, lf)
    fold = nth(11, lf)
    pa = n2
    pb = al_wrap((n2 + 1))
    hi = al_wrap((n2 + 2))
    ty = al_wrap((n2 + 3))
    fys = tail(xa_be_x64_avx_free_list(al_wrap((n2 + 4)), None))
    loc0 = i64_vec_set(([-1] * al_len(tdag)), 0, 0)
    dr = xa_be_x64_avx_emit_v256_loop(
        1,
        al_len(tdag),
        tdag,
        None,
        u1,
        ([0] * 1),
        loc0,
        pins,
        None,
        None,
        fys,
        None
    )
    if (dr is None):
        return None
    else:
        res_y = al_vec_ref(nth(0, dr), k_tid)
        pa_rev = xa_be_x64_avx_retarget_y(nth(4, dr), res_y, pa)
        pb_rev = xa_be_x64_avx_retarget_y(nth(4, dr), res_y, pb)
        pa_fwd = reverse(pa_rev)
        pb_fwd = reverse(pb_rev)
        al = xa_be_x64_avx_alloc_lbls(3, cmod, None)
        ls = head(al)
        cm1 = tail(al)
        l_vec = nth(0, ls)
        l_sc = nth(1, ls)
        l_done = nth(2, ls)
        p0 = cons(
            [5, "ge", l_sc],
            cons(([22, cnt, lim] if al_eq(kind, sym("jl-r")) else [10, cnt, lim]), [[0, lh]])
        )
        p1 = (
            cons([5, "o", l_sc], cons([11, u_idx, al_wrap((2 * step))], cons([1, u_idx, lim], p0)))
            if al_eq(kind, sym("jl-r"))
            else p0
        )
        p2 = cons(
            [5, "l", l_sc],
            cons(
                [10, u_idx, al_wrap((6 * step))],
                cons(
                    [5, "o", l_sc],
                    cons([24, u_idx, cnt], cons(([1, u_idx, lim] if al_eq(kind, sym("jl-r")) else [4, u_idx, lim]), p1))
                )
            )
        )
        p3 = cons([5, "e", l_sc], cons([28, u_idx, u_idx], cons([16, u_idx, "rt_has_avx2_fma"], p2)))
        p4 = xa_be_x64_avx_emit_v256_masks(
            pins,
            xa_be_x64_avx_emit_consts(inv_consts, 0, pins[0], pins[1], u_idx, p3)
        )
        p5 = cons(
            [11, cnt, al_wrap((2 * step))],
            (
                cons([36, u_idx, 3], cons([1, u_idx, cnt], p4))
                if al_num_eq(step, 256)
                else cons([1, u_idx, cnt], p4)
            )
        )
        p6 = xa_append_fast(pa_rev, cons([210, 0, base, u_idx, disp, 0, 3], p5))
        b0 = cons([0, l_vec], cons([191], p6))
        b1 = xa_be_x64_lf_pipe_step(base, u_idx, (disp + 32), pb_fwd, pa, hi, ty, k_out, fold, b0)
        b2 = xa_be_x64_lf_pipe_step(base, u_idx, (disp + 64), pa_fwd, pb, hi, ty, k_out, fold, b1)
        b3 = cons(
            [5, "l", l_vec],
            cons(
                ([22, cnt, lim] if al_eq(kind, sym("jl-r")) else [10, cnt, lim]),
                cons([11, cnt, al_wrap((2 * step))], cons([11, u_idx, 64], b2))
            )
        )
        e0 = xa_be_x64_lf_emit_fold4(pa, hi, ty, k_out, fold, b3)
        e1 = cons([12, cnt, step], cons([105], e0))
        e2 = (cons([36, idx_r, 3], cons([1, idx_r, cnt], e1)) if (idx_r >= 0) else e1)
        e3 = cons([5, "ge", l_done], cons(([22, cnt, lim] if al_eq(kind, sym("jl-r")) else [10, cnt, lim]), e2))
        sc = cons([0, l_sc], xa_append_fast(xa_be_x64_avx_retarget_sc(orig_rev, l_sc), [[0, l_done]]))
        return cons(xa_rev_prepend(e3, sc), cm1)

