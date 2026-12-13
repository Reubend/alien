# [Alien pure view (python) | 46 fns, 0 structs | 0 effectful]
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
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# True when block `b` is tagged `cold` or `pwf-cold`, or is dominated inside the loop (below `h`) by such a block.
def xa_air_opt_loop_lsr_cold_dom_p(b: int, h: int, blocks, idom, fuel: int):
    at = xa_air_blk_attrs(al_vec_ref(blocks, b))
    p = idom.get(b)
    if (al_truthy(xa_air_opt_licm_tag_p(at, "cold")) or
        al_truthy(xa_air_opt_licm_tag_p(at, "pwf-cold"))):
        return True
    elif (al_num_eq(b, h) or (fuel <= 0) or (p is None) or al_num_eq(p, b)):
        return None
    else:
        return xa_air_opt_loop_lsr_cold_dom_p(p, h, blocks, idom, al_wrap((fuel - 1)))

# Block/inst scan rejecting `handler` blocks and `h.catch.enter`/`h.arena.{enter,exit}` ops (disables cold safepoints).
def xa_air_opt_loop_lsr_csp_scan(blocks, b: int, nb: int, i: int, insts, ni: int):
    if (i < ni):
        op = xa_air_opt_licm_opstr(xa_air_inst_op(al_vec_ref(insts, i)))
        return (
            xa_air_opt_loop_lsr_csp_scan(blocks, b, nb, al_wrap((i + 1)), insts, ni)
            if (not (al_equal(op, "h.catch.enter") or al_equal(op, "h.arena.enter") or al_equal(op, "h.arena.exit")))
            else None
        )
    elif (b >= nb):
        return True
    else:
        blk = al_vec_ref(blocks, b)
        is_ = xa_air_blk_insts(blk)
        return (
            xa_air_opt_loop_lsr_csp_scan(blocks, al_wrap((b + 1)), nb, 0, is_, al_len(is_))
            if (not al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "handler")))
            else None
        )

# Bit position (bits 0..7) of one x86-64 caller-saved GPR in `rax/rcx/rdx/rsi/rdi/r8/r9/r10`, or 0 for non-GPR/reserved.
# local
def xa_air_opt_loop_lsr_reg_bit(r) -> int:
    if al_equal(r, "rax"):
        return 1
    elif al_equal(r, "rcx"):
        return 2
    elif al_equal(r, "rdx"):
        return 4
    elif al_equal(r, "rsi"):
        return 8
    elif al_equal(r, "rdi"):
        return 16
    elif al_equal(r, "r8"):
        return 32
    elif al_equal(r, "r9"):
        return 64
    elif al_equal(r, "r10"):
        return 128
    else:
        return 0

# Union bitmask (0..255) of caller-saved GPRs in register list `rs` (`'all` means all 8 caller-saved GPRs).
# local
def xa_air_opt_loop_lsr_regs_mask(rs, m: int) -> int:
    if al_eq(rs, sym("all")):
        return 255
    elif ((rs is None) or al_num_eq(m, 255)):
        return m
    else:
        return xa_air_opt_loop_lsr_regs_mask(tail(rs), (m | xa_air_opt_loop_lsr_reg_bit(head(rs))))

# Popcount of an 8-bit caller-saved GPR clobber bitmask (0..8).
# local
def xa_air_opt_loop_lsr_pop8(m: int, acc: int) -> int:
    if al_num_eq(m, 0):
        return acc
    else:
        return xa_air_opt_loop_lsr_pop8((m & al_wrap((m - 1))), al_wrap((acc + 1)))

# Caller-saved GPR clobber bitmask (0..255) for `ins` derived from x86-64 backend constraints; `csp-here` applies
# only in `cold` blocks of CSP-eligible functions.
def xa_air_opt_loop_lsr_inst_clob_mask(ins, csp_here) -> int:
    op = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
    ln = al_len(op)
    c0 = (al_at(op, 0) if (ln > 0) else 0)
    if al_num_eq(c0, 108):
        c2 = (al_at(op, 2) if (ln > 2) else 0)
        if (al_num_eq(c2, 105) and
            al_equal(op, "l.isa") and
            al_truthy((
                lambda ka:
                    (pairp(ka) and (al_equal(tail(ka), "a64-hvc0") or al_equal(tail(ka), "a64-smc0")))
            )(xa_air_v_get_attr(xa_air_inst_attrs(ins), "isa")))):
            return 255
        else:
            return xa_air_opt_loop_lsr_regs_mask(xa_be_x64_mir_l_clobbers(op, c2, xa_air_inst_args(ins), sym("all")), 0)
    elif al_num_eq(c0, 118):
        return 0
    elif al_num_eq(c0, 104):
        info = xa_air_op_info(op)
        if ((info is None) or (not al_num_eq((nth(5, info) & 497), 0))):
            return 255
        else:
            return 0
    elif al_num_eq(c0, 99):
        if (al_equal(op, "call.ext") or al_equal(op, "call.ext.raw") or al_equal(op, "call.clo")):
            return 255
        elif al_equal(op, "call.rt"):
            as_ = xa_air_inst_args(ins)
            nm = xa_air_v_callee_name(as_)
            na = xa_list_len(as_)
            nd = xa_list_len(xa_air_inst_dsts(ins))
            if (al_equal(nm, "rt_w1d_hash_seed") and al_num_eq(na, 1) and al_num_eq(nd, 1)):
                return 0
            elif ((al_equal(nm, "rt_w1d_in_nursery") or al_equal(nm, "rt_w1d_vec_writable")) and
                al_num_eq(na, 2) and
                al_num_eq(nd, 1)):
                return 128
            elif (al_truthy(csp_here) and
                (not (stringp(nm) and al_truthy(xa_be_x64_rt_nogc_p(nm)))) and
                (not al_truthy(xa_air_opt_l_dp_nogc_call_p(op, xa_air_inst_attrs(ins))))):
                return 0
            else:
                return 255
        elif (al_truthy(csp_here) and (al_equal(op, "call") or al_equal(op, "call.u"))):
            return 0
        else:
            return 255
    else:
        return 255

# Distinct caller-saved GPR clobber count (0..8) from the union of clobbered registers across `bids`.
def xa_air_opt_loop_lsr_clob(bids, fn, blocks, csp, mask: int, i: int, insts, ni: int, csp_here) -> int:
    if al_num_eq(mask, 255):
        return 8
    elif (i < ni):
        return xa_air_opt_loop_lsr_clob(bids, fn, blocks, csp, (mask | xa_air_opt_loop_lsr_inst_clob_mask(al_vec_ref(insts, i), csp_here)), al_wrap((i + 1)), insts, ni, csp_here)
    elif (bids is None):
        return xa_air_opt_loop_lsr_pop8(mask, 0)
    else:
        blk = al_vec_ref(blocks, head(bids))
        dc = xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "cold")
        fa = xa_air_fn_attrs(fn)
        is_ = xa_air_blk_insts(blk)
        csp1 = (
            (
                (
                    xa_air_opt_loop_lsr_csp_scan(blocks, 0, al_len(blocks), 0, None, 0)
                    if (not al_truthy(xa_air_opt_licm_tag_p(fa, "acr-preempt")))
                    else None
                )
                if (not al_truthy(xa_air_opt_licm_tag_p(fa, "isr")))
                else None
            )
            if (al_truthy(dc) and al_eq(csp, sym("unk")))
            else csp
        )
        return xa_air_opt_loop_lsr_clob(tail(bids), fn, blocks, csp1, mask, 0, is_, al_len(is_), (csp1 if al_truthy(dc) else None))

# True when AIR type `ty` occupies a GPR (`'gp` class or materialized `b1`; excludes FP and SIMD).
# local
def xa_air_opt_loop_lsr_gp_ty_p(ty):
    return (al_eq(xa_air_opt_licm_rclass(ty), sym("gp")) or al_equal(ty, "b1"))

# Number of GPR-occupying header parameters in `ps` (includes materialized `b1`; excludes FP and SIMD).
def xa_air_opt_loop_lsr_hdr_gp(ps, n: int) -> int:
    if (ps is None):
        return n
    else:
        return xa_air_opt_loop_lsr_hdr_gp(tail(ps), (al_wrap((n + 1)) if al_truthy(xa_air_opt_loop_lsr_gp_ty_p(nth(1, head(ps)))) else n))

# Unwraps free copy/re-tag/refine aliases (`l.val.bits`, `l.fix.word`, `l.copy`, `h.refine`) up to 8 hops.
def xa_air_opt_loop_lsr_canon_var(vn, fx, d: int):
    ins = (None if (d >= 8) else xa_air_opt_loop_def(vn, fx))
    if (ins is None):
        return vn
    else:
        op = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        if (pairp(as_) and
            al_truthy(xa_air_opt_licm_var_p(head(as_))) and
            (al_equal(op, "l.val.bits") or
                al_equal(op, "l.fix.word") or
                al_equal(op, "l.copy") or
                al_equal(op, "h.refine"))):
            return xa_air_opt_loop_lsr_canon_var(nth(1, head(as_)), fx, al_wrap((d + 1)))
        else:
            return vn

# True when `ins` defines a cheap rematerializable constant that does not permanently pin an invariant GPR.
def xa_air_opt_loop_lsr_remat_p(ins):
    return (
        (
            lambda op, as_:
                al_or(
                    (
                        (
                            (
                                (
                                    lambda tg:
                                        (
                                            al_eq(tg, sym("imm-nil")) or
                                            (
                                                al_eq(tg, sym("imm-t")) or
                                                (
                                                    al_eq(tg, sym("imm-i")) and
                                                    (
                                                        numberp(nth(1, head(as_))) and
                                                        (al_bool((nth(1, head(as_)) >= -268435456)) and al_bool((nth(1, head(as_)) < 268435456)))
                                                    )
                                                )
                                            )
                                        )
                                )(head(head(as_)))
                                if pairp(head(as_))
                                else None
                            )
                            if pairp(as_)
                            else None
                        )
                        if al_equal(op, "h.const")
                        else None
                    ),
                    lambda: (xa_air_opt_licm_no_vars_p(as_) if al_equal(op, "l.add") else None)
                )
        )(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), xa_air_inst_args(ins))
        if (not (ins is None))
        else None
    )

# Collects successor block IDs referenced by `ops` (`blk-ref` and `sw-arm` targets) into `(seen . acc)`.
# local
def xa_air_opt_loop_lsr_succs_ops(ops, blkidx, seen, acc):
    if (ops is None):
        return cons(seen, acc)
    else:
        a = head(ops)
        bn = (nth(1, a) if (pairp(a) and al_eq(head(a), sym("blk-ref"))) else (nth(1, nth(2, a)) if (pairp(a) and
            al_eq(head(a), sym("sw-arm")) and
            pairp(nth(2, a)) and
            al_eq(head(nth(2, a)), sym("blk-ref"))) else None))
        tid = (None if (bn is None) else blkidx.get(bn))
        if (numberp(tid) and (not (tid in seen))):
            return xa_air_opt_loop_lsr_succs_ops(tail(ops), blkidx, map_put(seen, tid, True), cons(tid, acc))
        else:
            return xa_air_opt_loop_lsr_succs_ops(tail(ops), blkidx, seen, acc)

# Collects all CFG successor IDs of block `blk` (both terminator targets and abnormal instruction `blk-ref` targets).
# local
def xa_air_opt_loop_lsr_blk_succs(blk, blkidx, i: int, insts: list[Any], ni: int, seen, acc):
    if (i < ni):
        r = xa_air_opt_loop_lsr_succs_ops(xa_air_inst_args(al_vec_ref(insts, i)), blkidx, seen, acc)
        return xa_air_opt_loop_lsr_blk_succs(blk, blkidx, al_wrap((i + 1)), insts, ni, head(r), tail(r))
    else:
        tm = xa_air_blk_term(blk)
        if (tm is None):
            return acc
        else:
            return tail(xa_air_opt_loop_lsr_succs_ops(xa_air_term_args(tm), blkidx, seen, acc))

# Prepends unvisited successors `ss` to `wl` and marks them in `reach`, returning `(wl . reach)`.
# local
def xa_air_opt_loop_lsr_add_unseen(ss, wl, reach):
    if (ss is None):
        return cons(wl, reach)
    elif (head(ss) in reach):
        return xa_air_opt_loop_lsr_add_unseen(tail(ss), wl, reach)
    else:
        return xa_air_opt_loop_lsr_add_unseen(tail(ss), cons(head(ss), wl), map_put(reach, head(ss), True))

# Collects blocks reachable from header `h` up to `cap`, returning `(reach . succ-m)` or nil on cap overflow.
# local
def xa_air_opt_loop_lsr_reach(wl, blocks, blkidx, reach, succ_m, cap: int):
    if (al_len(reach) > cap):
        return None
    elif (wl is None):
        return cons(reach, succ_m)
    else:
        b = head(wl)
        blk = al_vec_ref(blocks, b)
        is_ = xa_air_blk_insts(blk)
        ss = xa_air_opt_loop_lsr_blk_succs(blk, blkidx, 0, is_, al_len(is_), {}, None)
        pr = xa_air_opt_loop_lsr_add_unseen(ss, tail(wl), reach)
        return xa_air_opt_loop_lsr_reach(head(pr), blocks, blkidx, tail(pr), map_put(succ_m, b, ss), cap)

# Filters `rpo` to blocks in `reach`, reversing into reverse-RPO order.
# local
def xa_air_opt_loop_lsr_rev_reach(rpo, reach, acc):
    if (rpo is None):
        return acc
    elif (head(rpo) in reach):
        return xa_air_opt_loop_lsr_rev_reach(tail(rpo), reach, cons(head(rpo), acc))
    else:
        return xa_air_opt_loop_lsr_rev_reach(tail(rpo), reach, acc)

# Records upward-exposed `'var` reads from `ops` (including `blk-ref`/`sw-arm` edge args) not in `defs`.
# local
def xa_air_opt_loop_lsr_ops_uses(ops, defs, uses):
    if (ops is None):
        return uses
    else:
        a = head(ops)
        if al_truthy(xa_air_opt_licm_var_p(a)):
            vn = nth(1, a)
            return xa_air_opt_loop_lsr_ops_uses(tail(ops), defs, (uses if ((vn in defs) or (vn in uses)) else map_put(uses, vn, True)))
        elif (pairp(a) and al_eq(head(a), sym("blk-ref"))):
            return xa_air_opt_loop_lsr_ops_uses(xa_append_fast(nth(2, a), tail(ops)), defs, uses)
        elif (pairp(a) and
            al_eq(head(a), sym("sw-arm")) and
            pairp(nth(2, a)) and
            al_eq(head(nth(2, a)), sym("blk-ref"))):
            return xa_air_opt_loop_lsr_ops_uses(xa_append_fast(nth(2, nth(2, a)), tail(ops)), defs, uses)
        else:
            return xa_air_opt_loop_lsr_ops_uses(tail(ops), defs, uses)

# Scans `insts[i..ni)` forward, recording upward-exposed reads in `uses` and definitions in `defs`.
# local
def xa_air_opt_loop_lsr_blk_ud(insts: list[Any], i: int, ni: int, uses, defs):
    if (i >= ni):
        return cons(uses, defs)
    else:
        ins = al_vec_ref(insts, i)
        u1 = xa_air_opt_loop_lsr_ops_uses(xa_air_inst_args(ins), defs, uses)
        d1 = xa_air_opt_licm_name_set(xa_air_opt_licm_dst_list(xa_air_inst_dsts(ins), None), defs)
        return xa_air_opt_loop_lsr_blk_ud(insts, al_wrap((i + 1)), ni, u1, d1)

# Builds `(uses . defs)` map for every block in `rbids` (params in `defs`, terminator/exit edge args in `uses`).
# local
def xa_air_opt_loop_lsr_ud_map(rbids, blocks, acc):
    if (rbids is None):
        return acc
    else:
        b = head(rbids)
        blk = al_vec_ref(blocks, b)
        is_ = xa_air_blk_insts(blk)
        tm = xa_air_blk_term(blk)
        pd = xa_air_opt_licm_name_set(xa_air_opt_licm_dst_list(xa_air_blk_params(blk), None), {})
        ud = xa_air_opt_loop_lsr_blk_ud(is_, 0, al_len(is_), {}, pd)
        u2 = (
            head(ud)
            if (tm is None)
            else xa_air_opt_loop_lsr_ops_uses(xa_air_term_args(tm), tail(ud), head(ud))
        )
        return xa_air_opt_loop_lsr_ud_map(tail(rbids), blocks, map_put(acc, b, cons(u2, tail(ud))))

# Unions `lin[s] \ defs` for every successor `s` in `ss` into `acc`.
# local
def xa_air_opt_loop_lsr_succs_in(ss, lin, defs, acc):
    if (ss is None):
        return acc
    else:
        li = lin.get(head(ss))
        return xa_air_opt_loop_lsr_succs_in(tail(ss), lin, defs, (acc if (li is None) else xa_air_opt_licm_lv_union(map_keys(li), li, defs, acc)))

# One backward CFG liveness pass over `rbids`: `lin[b] = uses[b] U ((U_{s in succs[b]} lin[s]) \ defs[b])`.
# local
def xa_air_opt_loop_lsr_live_pass(rbids, ud_m, succ_m, lin, chg):
    if (rbids is None):
        return cons(lin, chg)
    else:
        b = head(rbids)
        ud = ud_m.get(b)
        old = lin.get(b)
        in1 = xa_air_opt_loop_lsr_succs_in(succ_m.get(b), lin, tail(ud), head(ud))
        grew = (al_bool((old is None)) or al_bool((not al_num_eq(al_len(in1), al_len(old)))))
        return xa_air_opt_loop_lsr_live_pass(tail(rbids), ud_m, succ_m, map_put(lin, b, in1), (chg if al_truthy(chg) else grew))

# Iterates backward CFG liveness to a fixpoint over `rbids` (returns nil if cap `lim` is exceeded).
# local
def xa_air_opt_loop_lsr_live_fix(rbids, ud_m, succ_m, lin, k: int, lim: int):
    r = xa_air_opt_loop_lsr_live_pass(rbids, ud_m, succ_m, lin, None)
    if (not al_truthy(tail(r))):
        return head(r)
    elif (k >= lim):
        return None
    else:
        return xa_air_opt_loop_lsr_live_fix(rbids, ud_m, succ_m, head(r), al_wrap((k + 1)), lim)

# Counts distinct canonicalized non-rematerializable GPR values in `ks` defined outside loop `lp`.
# Materialized `b1` values occupy `raw-int` GPRs across the loop (only intra-block flag-resident compares stay in
# RFLAGS, and those are defined inside `lp` rather than crossing from outside `lp` into header `h`).
# local
def xa_air_opt_loop_lsr_count_gp(ks, lp, fx, inv) -> int:
    if (ks is None):
        return al_len(inv)
    else:
        u = xa_air_opt_loop_lsr_canon_var(head(ks), fx, 0)
        vt = fx[2]
        st = (
            xa_air_opt_licm_site(u, vt, fx[0])
            if ((not (u in inv)) and al_truthy(xa_air_opt_loop_lsr_gp_ty_p(xa_air_opt_licm_type_of(u, vt))))
            else None
        )
        add = (
            pairp(st) and
            (
                al_bool((not (nth(0, st) in lp[1]))) and
                al_bool((not al_truthy(xa_air_opt_loop_lsr_remat_p(nth(1, st)))))
            )
        )
        return xa_air_opt_loop_lsr_count_gp(tail(ks), lp, fx, (map_put(inv, u, True) if al_truthy(add) else inv))

# Counts distinct meaningful `'gp` values live-through loop `lp` (live-in at header `h` via CFG liveness).
# Fails closed to 8 if the reachable CFG exceeds the liveness budget.
def xa_air_opt_loop_lsr_inv_gp(lp, fx) -> int:
    h = lp[0]
    blocks = fx[0]
    blkidx = fx[1]
    rr = xa_air_opt_loop_lsr_reach([h], blocks, blkidx, map_put({}, h, True), {}, 512)
    if (rr is None):
        return 8
    else:
        rb0 = xa_air_opt_loop_lsr_rev_reach(fx[4], head(rr), None)
        rbids = (rb0 if al_num_eq(xa_list_len(rb0), al_len(head(rr))) else map_keys(head(rr)))
        ud_m = xa_air_opt_loop_lsr_ud_map(rbids, blocks, {})
        lin = xa_air_opt_loop_lsr_live_fix(rbids, ud_m, tail(rr), {}, 0, 32)
        if (lin is None):
            return 8
        else:
            lh = lin.get(h)
            if (lh is None):
                return 0
            else:
                return xa_air_opt_loop_lsr_count_gp(map_keys(lh), lp, fx, {})

# Applies `xa-air-m4b-opt-l-fn-pre` to each function in `fns` (used by `xa-air-opt-ptw-order-dump`).
# local
def xa_air_opt_r4_m4b_pre_loop(fns, acc):
    if (fns is None):
        return reverse(acc)
    else:
        return xa_air_opt_r4_m4b_pre_loop(tail(fns), cons(xa_air_m4b_opt_l_fn_pre(head(fns)), acc))

# Applies `xa-air-m4b-opt-l-fn-post-ro` to each function in `fns` (used by `xa-air-opt-ptw-order-dump`).
# local
def xa_air_opt_r4_m4b_post_loop(fns, ro_fns, acc):
    if (fns is None):
        return reverse(acc)
    else:
        return xa_air_opt_r4_m4b_post_loop(tail(fns), ro_fns, cons(xa_air_m4b_opt_l_fn_post_ro(head(fns), ro_fns), acc))

# Debugging entry (`alien-compiler --call xa-air-opt-ptw-order-dump --file-arg f.air`): dumps `(std-pre m4b-pre std-post m4b-post)`
# printed AIR-L strings to verify shift-factoring pass order and parity across both the standard and M4b pipelines.
def xa_air_opt_ptw_order_dump(src):
    pr = xa_air_parse_str(src)
    if al_truthy(xa_air_err_p(pr)):
        return tail(pr)
    else:
        m = tail(pr)
        nm = xa_air_mod_name(m)
        md = xa_air_mod_data(m)
        at = xa_air_mod_attrs(m)
        fns0 = xa_air_opt_kd_mod_pass(xa_air_mod_funcs(m), md)
        sp = xa_air_opt_l_fns_pre_loop(fns0, None)
        mp = xa_air_opt_r4_m4b_pre_loop(fns0, None)
        so = xa_air_ptw_post_fns_data(xa_air_ptw_mod_pass_safe(sp, md), md)
        m0 = xa_air_ipa_svnm_promote_x64(xa_air_opt_l_inline_ro_loop_fns(xa_air_ipa_len_range_l_mod(xa_air_ptw_mod_pass_safe(mp, md), md)))
        mo = xa_air_opt_r2_post_mod_data(
            xa_air_opt_l_inline_straight_mod(xa_air_opt_r4_m4b_post_loop(m0, xa_air_pwf_ro_fns(m0, {}), None)),
            md
        )
        return [
            xa_air_print_mod(xa_air_mk_mod(nm, md, sp, at)),
            xa_air_print_mod(xa_air_mk_mod(nm, md, mp, at)),
            xa_air_print_mod(xa_air_mk_mod(nm, md, so, at)),
            xa_air_print_mod(xa_air_mk_mod(nm, md, mo, at))
        ]

# Collect `sb-m` (`var -> t` for `(l.tc.load (type i64) (sym sandbox))`) and `cmp-m` (`var -> 'f|'t` for `==2` / `!=2`).
# local
def xa_air_nosb2_scan_insts(insts, i: int, n: int, sb_m, cmp_m):
    if (i >= n):
        return cons(sb_m, cmp_m)
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        ds = xa_air_inst_dsts(ins)
        as_ = xa_air_inst_args(ins)
        if (pairp(ds) and (tail(ds) is None) and al_truthy(xa_air_opt_licm_sandbox_tc_p(op, as_))):
            return xa_air_nosb2_scan_insts(insts, al_wrap((i + 1)), n, map_put(sb_m, xa_air_v_dst_name(head(ds)), True), cmp_m)
        elif (pairp(ds) and
            (tail(ds) is None) and
            (al_equal(op, "l.eq") or al_equal(op, "l.ne")) and
            pairp(as_) and
            pairp(tail(as_)) and
            (tail(tail(as_)) is None) and
            al_truthy((
                lambda a0, a1:
                    (
                        (
                            al_eq(xa_air_v_op_tag(a0), sym("var")) and
                            (
                                al_bool((xa_air_v_op_arg1(a0) in sb_m)) and
                                (al_eq(xa_air_v_op_tag(a1), sym("imm-i")) and al_equal(xa_air_v_op_arg1(a1), 2))
                            )
                        ) or
                        (
                            al_eq(xa_air_v_op_tag(a1), sym("var")) and
                            (
                                al_bool((xa_air_v_op_arg1(a1) in sb_m)) and
                                (al_eq(xa_air_v_op_tag(a0), sym("imm-i")) and al_equal(xa_air_v_op_arg1(a0), 2))
                            )
                        )
                    )
            )(nth(0, as_), nth(1, as_)))):
            return xa_air_nosb2_scan_insts(insts, al_wrap((i + 1)), n, sb_m, map_put(cmp_m, xa_air_v_dst_name(head(ds)), (sym("f") if al_equal(op, "l.eq") else True)))
        else:
            return xa_air_nosb2_scan_insts(insts, al_wrap((i + 1)), n, sb_m, cmp_m)

# Scan all blocks of a function for `sandbox == 2` / `sandbox != 2` comparisons (two passes handle reverse block order).
# local
def xa_air_nosb2_scan_blks(blks, b: int, nb: int, sb_m, cmp_m):
    if (b >= nb):
        return cons(sb_m, cmp_m)
    else:
        is_ = xa_air_blk_insts(al_vec_ref(blks, b))
        r = xa_air_nosb2_scan_insts(is_, 0, al_len(is_), sb_m, cmp_m)
        return xa_air_nosb2_scan_blks(blks, al_wrap((b + 1)), nb, head(r), tail(r))

# Rewrite `l.eq/l.ne sb 2` instructions to constant comparisons (`0 == 1` / `0 == 0`) for any non-branch uses (e.g. `l.select`).
# local
def xa_air_nosb2_rw_insts(insts, i: int, n: int, cmp_m, acc, chg):
    if (i >= n):
        return cons(xa_air_list_to_vec(reverse(acc)), chg)
    else:
        ins = al_vec_ref(insts, i)
        ds = xa_air_inst_dsts(ins)
        k = (cmp_m.get(xa_air_v_dst_name(head(ds))) if (pairp(ds) and (tail(ds) is None)) else None)
        if (k is None):
            return xa_air_nosb2_rw_insts(insts, al_wrap((i + 1)), n, cmp_m, cons(ins, acc), chg)
        else:
            nins = xa_air_mk_inst(
                ds,
                "l.eq",
                [[sym("imm-i"), 0], [sym("imm-i"), (0 if al_eq(k, True) else 1)]],
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            )
            return xa_air_nosb2_rw_insts(insts, al_wrap((i + 1)), n, cmp_m, cons(nins, acc), True)

# Rewrite `(br c t-tgt f-tgt)` to `(jump f-tgt)` / `(jump t-tgt)` when `c` is in `cmp-m` (strict 3-arg `br` arity check).
# local
def xa_air_nosb2_rw_term(tm, cmp_m):
    if ((tm is None) or (not al_equal(str(xa_air_term_op(tm)), "br"))):
        return cons(tm, None)
    else:
        as_ = xa_air_term_args(tm)
        ok3 = (
            pairp(as_) and
            (pairp(tail(as_)) and (pairp(tail(tail(as_))) and al_bool((tail(tail(tail(as_))) is None))))
        )
        c = (head(as_) if al_truthy(ok3) else None)
        k = (
            cmp_m.get(xa_air_v_op_arg1(c))
            if ((not (c is None)) and al_eq(xa_air_v_op_tag(c), sym("var")))
            else None
        )
        if (k is None):
            return cons(tm, None)
        else:
            return cons(
                xa_air_mk_term(
                    "jump",
                    [(nth(1, as_) if al_eq(k, True) else nth(2, as_))],
                    xa_air_term_src(tm),
                    xa_air_term_attrs(tm)
                ),
                True
            )

# Rewrite all blocks of `fn` using `cmp-m`.
# local
def xa_air_nosb2_rw_blks(blks, b: int, nb: int, cmp_m, acc, chg):
    if (b >= nb):
        return cons(xa_air_list_to_vec(reverse(acc)), chg)
    else:
        blk = al_vec_ref(blks, b)
        is_ = xa_air_blk_insts(blk)
        ri = xa_air_nosb2_rw_insts(is_, 0, al_len(is_), cmp_m, None, None)
        rt = xa_air_nosb2_rw_term(xa_air_blk_term(blk), cmp_m)
        c1 = al_or(tail(ri), lambda: tail(rt))
        nb1 = (
            xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                head(ri),
                head(rt),
                xa_air_blk_attrs(blk)
            )
            if al_truthy(c1)
            else blk
        )
        return xa_air_nosb2_rw_blks(blks, al_wrap((b + 1)), nb, cmp_m, cons(nb1, acc), (chg if al_truthy(chg) else c1))

# Fold `(l.tc.load sandbox) == 2` -> false in one AIR-L function, then clean up CFG & dead code.
def xa_air_opt_no_sb2_fn(fn):
    blks = xa_air_fn_blocks(fn)
    nb = al_len(blks)
    s0 = xa_air_nosb2_scan_blks(blks, 0, nb, {}, {})
    s1 = (
        s0
        if al_num_eq(al_len(head(s0)), 0)
        else xa_air_nosb2_scan_blks(blks, 0, nb, head(s0), tail(s0))
    )
    cmp_m = tail(s1)
    if al_num_eq(al_len(cmp_m), 0):
        return fn
    else:
        rw = xa_air_nosb2_rw_blks(blks, 0, nb, cmp_m, None, None)
        if (not al_truthy(tail(rw))):
            return fn
        else:
            return xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn, head(rw)))

# Fold `(l.tc.load sandbox) == 2` -> false across a list of AIR-L functions.
def xa_air_opt_no_sb2_fns(fns, acc):
    if (fns is None):
        return reverse(acc)
    else:
        return xa_air_opt_no_sb2_fns(tail(fns), cons(xa_air_opt_no_sb2_fn(head(fns)), acc))

# Public entry: fold unreachable `sandbox == 2` checks across a non-JIT, non-sandbox AIR-L module.
def xa_air_opt_no_sb2_mod(lmod):
    return xa_air_mk_mod(
        xa_air_mod_name(lmod),
        xa_air_mod_data(lmod),
        xa_air_opt_no_sb2_fns(xa_air_mod_funcs(lmod), None),
        xa_air_mod_attrs(lmod)
    )

# True when any block in `blks[b..nb)` carries the `"loop-header"` attribute (shared R3/R5 fast guard).
def xa_air_r5_has_lh_p(blks: list[Any], b: int, nb: int) -> bool:
    if (b >= nb):
        return None
    elif al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blks, b)), "loop-header")):
        return True
    else:
        return xa_air_r5_has_lh_p(blks, al_wrap((b + 1)), nb)

# Allocation-free tail-recursive check whether operand list `ops` references SSA variable `pnm`.
def xa_air_r5ub_ops_has_var(ops, pnm) -> bool:
    if (ops is None):
        return None
    else:
        a = head(ops)
        tg = xa_air_v_op_tag(a)
        if (al_eq(tg, sym("var")) and al_equal(xa_air_v_op_arg1(a), pnm)):
            return True
        elif al_eq(tg, sym("blk-ref")):
            return xa_air_r5ub_ops_has_var(xa_append_fast(xa_air_v_op_arg2(a), tail(ops)), pnm)
        elif al_eq(tg, sym("sw-arm")):
            return xa_air_r5ub_ops_has_var(cons(nth(2, a), tail(ops)), pnm)
        else:
            return xa_air_r5ub_ops_has_var(tail(ops), pnm)

# True when `iv[i..n)` contains an `(l.load (type i64) _ (i 3))` vector-length load.
# local
def xa_air_r5_iv_has_lenload_p(iv: list[Any], i: int, n: int) -> bool:
    if (i >= n):
        return None
    else:
        ins = al_vec_ref(iv, i)
        as_ = xa_air_inst_args(ins)
        if (al_equal(str(xa_air_inst_op(ins)), "l.load") and
            al_num_eq(xa_list_len(as_), 3) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
            al_equal(str(xa_air_v_op_arg1(nth(0, as_))), "i64") and
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(2, as_)), 3)):
            return True
        else:
            return xa_air_r5_iv_has_lenload_p(iv, al_wrap((i + 1)), n)

# True when any block in `blks[b..nb)` contains an `(l.load (type i64) _ (i 3))` vector-length load.
def xa_air_r5_has_lenload_p(blks: list[Any], b: int, nb: int) -> bool:
    if (b >= nb):
        return None
    else:
        iv = xa_air_blk_insts(al_vec_ref(blks, b))
        if al_truthy(xa_air_r5_iv_has_lenload_p(iv, 0, al_len(iv))):
            return True
        else:
            return xa_air_r5_has_lenload_p(blks, al_wrap((b + 1)), nb)

# Single-pass opcode bitmask scan for `xa-air-opt-r5-post-fn` fast-path guards (zero map allocations).
# Bits: 1=loop-header, 2=l.load i64 3, 4=l.sar, 8=l.shl, 16=l.ult, 32=l.ge -2^31, 64=trunc/sext/loadx/storex, 128=cold.
# local
def xa_air_r5_scan_iv(iv: list[Any], i: int, n: int, fl: int) -> int:
    if ((i >= n) or al_num_eq((fl & 126), 126)):
        return fl
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        f1 = ((fl | 4) if al_equal(op, "l.sar") else ((fl | 8) if al_equal(op, "l.shl") else ((fl | 16) if al_equal(op, "l.ult") else ((fl | 64) if (al_equal(op, "l.trunc") or
            al_equal(op, "l.sext") or
            al_equal(op, "l.loadx") or
            al_equal(op, "l.storex")) else ((fl | 2) if (al_equal(op, "l.load") and
            al_num_eq(xa_list_len(as_), 3) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
            al_equal(str(xa_air_v_op_arg1(nth(0, as_))), "i64") and
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(2, as_)), 3)) else ((fl | 32) if (al_equal(op, "l.ge") and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(1, as_)), -2147483648)) else fl))))))
        return xa_air_r5_scan_iv(iv, al_wrap((i + 1)), n, f1)

# Accumulate `xa-air-r5-scan-iv` bits plus `"loop-header"` (1) and `"cold"` (128) across `blks[b..nb)`.
def xa_air_r5_scan_flags(blks: list[Any], b: int, nb: int, fl: int) -> int:
    if ((b >= nb) or al_num_eq(fl, 255)):
        return fl
    else:
        blk = al_vec_ref(blks, b)
        at = xa_air_blk_attrs(blk)
        iv = xa_air_blk_insts(blk)
        f1 = ((fl | 1) if al_truthy(xa_air_v_has_attr_p(at, "loop-header")) else fl)
        f2 = ((f1 | 128) if al_truthy(xa_air_v_has_attr_p(at, "cold")) else f1)
        return xa_air_r5_scan_flags(blks, al_wrap((b + 1)), nb, xa_air_r5_scan_iv(iv, 0, al_len(iv), f2))

# Checks `iv[i..n)` for redundant-BCE collapse: `'slow` requires read-only pure non-trapping non-`l.ult` non-SIMD ops; `'fast` forbids `v.*` ops.
# local
def xa_air_r3db_iv_ok_p(iv: list[Any], i: int, n: int, mode) -> bool:
    if (i >= n):
        return True
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        if ((al_len(op) >= 2) and al_equal(al_sub(op, 0, 2), "v.")):
            return None
        elif al_eq(mode, sym("fast")):
            return xa_air_r3db_iv_ok_p(iv, al_wrap((i + 1)), n, mode)
        else:
            info = xa_air_op_info(op)
            if ((info is None) or
                al_truthy(xa_air_v_any_call_op_p(op)) or
                al_equal(op, "l.ult") or
                (not al_num_eq((nth(4, info) & 510), 0)) or
                (not al_num_eq((nth(5, info) & 2031), 0))):
                return None
            else:
                return xa_air_r3db_iv_ok_p(iv, al_wrap((i + 1)), n, mode)

# Pushes target block indices from terminator operand list `as` onto `wl`.
# local
def xa_air_r3db_targs(as_, bi, wl):
    if (as_ is None):
        return wl
    elif (pairp(head(as_)) and al_eq(head(head(as_)), sym("blk-ref"))):
        ti = bi.get(nth(1, head(as_)))
        return xa_air_r3db_targs(tail(as_), bi, (wl if (ti is None) else cons(ti, wl)))
    elif (pairp(head(as_)) and al_eq(head(head(as_)), sym("sw-arm"))):
        return xa_air_r3db_targs(cons(nth(2, head(as_)), tail(as_)), bi, wl)
    else:
        return xa_air_r3db_targs(tail(as_), bi, wl)

# Verifies every block reachable from `wl` satisfies `mode` (`'slow` forbids traps/calls/side-effects/`l.ult`/SIMD; `'fast` forbids SIMD).
# local
def xa_air_r3db_reach_ok_p(wl, seen, blocks: list[Any], bi, mode) -> bool:
    if (wl is None):
        return True
    elif (head(wl) in seen):
        return xa_air_r3db_reach_ok_p(tail(wl), seen, blocks, bi, mode)
    else:
        b = head(wl)
        blk = al_vec_ref(blocks, b)
        iv = xa_air_blk_insts(blk)
        tm = xa_air_blk_term(blk)
        top = ("" if (tm is None) else str(xa_air_term_op(tm)))
        if (not al_truthy(xa_air_r3db_iv_ok_p(iv, 0, al_len(iv), mode))):
            return None
        elif (al_equal(top, "jump") or al_equal(top, "br") or al_equal(top, "switch")):
            return xa_air_r3db_reach_ok_p(xa_air_r3db_targs(xa_air_term_args(tm), bi, tail(wl)), map_put(seen, b, True), blocks, bi, mode)
        elif (al_equal(top, "ret") or
            al_equal(top, "tailcall") or
            al_equal(top, "tailcall.u") or
            (al_eq(mode, sym("fast")) and (al_equal(top, "trap") or al_equal(top, "unreachable")))):
            return xa_air_r3db_reach_ok_p(tail(wl), map_put(seen, b, True), blocks, bi, mode)
        else:
            return None

# Collapses redundant BCE-versioning dispatches whose slow fallback loop is already trap-free and `l.ult`-free.
# local
def xa_air_r3db_scan(blocks: list[Any], d: int, nb: int, bi, acc, chg):
    if (d >= nb):
        return cons((xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else blocks), chg)
    else:
        blk = al_vec_ref(blocks, d)
        tm = xa_air_blk_term(blk)
        tas = (None if (tm is None) else xa_air_term_args(tm))
        r1 = (
            nth(1, tas)
            if ((not (tm is None)) and
                al_equal(str(xa_air_term_op(tm)), "br") and
                al_num_eq(xa_list_len(tas), 3) and
                (xa_air_term_attrs(tm) is None))
            else None
        )
        r2 = (None if (r1 is None) else nth(2, tas))
        si = (bi.get(nth(1, r1)) if (pairp(r1) and al_eq(head(r1), sym("blk-ref"))) else None)
        ti = (
            bi.get(nth(1, r2))
            if (pairp(r2) and al_eq(head(r2), sym("blk-ref")) and (nth(2, r2) is None))
            else None
        )
        tb = (
            al_vec_ref(blocks, ti)
            if ((not (si is None)) and
                (not (ti is None)) and
                (not al_num_eq(ti, d)) and
                (not al_num_eq(si, d)) and
                (not al_num_eq(ti, si)))
            else None
        )
        ttm = (
            xa_air_blk_term(tb)
            if ((not (tb is None)) and
                (xa_air_blk_params(tb) is None) and
                (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(tb), "lv-wdisp"))) and
                al_truthy(xa_air_r3db_iv_ok_p(xa_air_blk_insts(tb), 0, al_len(xa_air_blk_insts(tb)), sym("slow"))))
            else None
        )
        ttas = (
            xa_air_term_args(ttm)
            if ((not (ttm is None)) and
                al_equal(str(xa_air_term_op(ttm)), "br") and
                al_num_eq(xa_list_len(xa_air_term_args(ttm)), 3) and
                (xa_air_term_attrs(ttm) is None))
            else None
        )
        fr = (None if (ttas is None) else nth(1, ttas))
        sr2 = (None if (ttas is None) else nth(2, ttas))
        fi = (
            bi.get(nth(1, fr))
            if (pairp(fr) and
                al_eq(head(fr), sym("blk-ref")) and
                pairp(sr2) and
                al_eq(head(sr2), sym("blk-ref")) and
                al_equal(nth(1, sr2), nth(1, r1)) and
                al_equal(nth(2, sr2), nth(2, r1)) and
                al_equal(nth(2, fr), nth(2, r1)))
            else None
        )
        fb = (
            al_vec_ref(blocks, fi)
            if ((not (fi is None)) and
                (not al_num_eq(fi, si)) and
                (not al_num_eq(fi, ti)) and
                (not al_num_eq(fi, d)))
            else None
        )
        hit = (
            (
                (
                    (
                        xa_air_r3db_reach_ok_p([fi], {}, blocks, bi, sym("fast"))
                        if al_truthy(xa_air_r3db_reach_ok_p([si], {}, blocks, bi, sym("slow")))
                        else None
                    )
                    if (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(fb), "lv-wfh")))
                    else None
                )
                if al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(fb), "lv-bce-fh"))
                else None
            )
            if (not (fb is None))
            else None
        )
        nbk = (
            xa_air_mk_blk(
                d,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                xa_air_blk_insts(blk),
                xa_air_mk_term("jump", [r1], xa_air_term_src(tm), None),
                xa_air_blk_attrs(blk)
            )
            if al_truthy(hit)
            else blk
        )
        return xa_air_r3db_scan(blocks, al_wrap((d + 1)), nb, bi, cons(nbk, acc), (chg if al_truthy(chg) else hit))

# Public entry: drop duplicate BCE-free loop clones left behind when post-IPA dominator propagation clears the fallback loop.
def xa_air_opt_r3_drop_dup_bce_fn(fn):
    blocks = xa_air_fn_blocks(fn)
    nb = (al_len(blocks) if vecp(blocks) else 0)
    if ((not al_truthy(xa_air_opt_loop_enabled_p(fn))) or
        (nb < 4) or
        al_truthy(xa_air_opt_has_handler_p(blocks, 0, nb))):
        return fn
    else:
        r = xa_air_r3db_scan(blocks, 0, nb, xa_air_fn_blkidx(fn), None, None)
        if (not al_truthy(tail(r))):
            return fn
        else:
            out = xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn, head(r)))
            if al_truthy(xa_air_opt_loop_fn_ok_p(out)):
                return out
            else:
                return fn

