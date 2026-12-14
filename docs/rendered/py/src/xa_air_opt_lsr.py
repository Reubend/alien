# [Alien pure view (python) | 260 fns, 0 structs | 0 effectful]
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

# O(nb) incoming-edge argument collector (`blk-name -> (arg-list ...)`), replacing O(nb^2) all-block scans in `m8` & `r11ss`.
# local
def xa_air_r5_inc_ops(ops, m):
    if (ops is None):
        return m
    else:
        o = head(ops)
        tg = xa_air_v_op_tag(o)
        if al_eq(tg, sym("blk-ref")):
            tnm = str(xa_air_v_op_arg1(o))
            return xa_air_r5_inc_ops(tail(ops), map_put(m, tnm, cons(xa_air_v_op_arg2(o), m.get(tnm))))
        elif al_eq(tg, sym("sw-arm")):
            return xa_air_r5_inc_ops(cons(nth(2, o), tail(ops)), m)
        else:
            return xa_air_r5_inc_ops(tail(ops), m)

def xa_air_r5_collect_inc_args(blks: list[Any], b: int, nb: int, m):
    if (b >= nb):
        return m
    else:
        tm = xa_air_blk_term(al_vec_ref(blks, b))
        return xa_air_r5_collect_inc_args(blks, al_wrap((b + 1)), nb, (m if (tm is None) else xa_air_r5_inc_ops(xa_air_term_args(tm), m)))

# Build `idom[b] -> ascending list of direct dom-tree children` in O(nb) for fast dominated-subtree walks.
def xa_air_r5_dom_children(b: int, idom, m):
    if (b <= 0):
        return m
    else:
        p = idom.get(b)
        return xa_air_r5_dom_children(al_wrap((b - 1)), idom, (m if (p is None) else map_put(m, p, cons(b, m.get(p)))))

# O(deg_in) check whether any predecessor of `b` in `preds-m` is non-cold (`not cold` and `not pwf-cold`).
def xa_air_r5_has_hot_pred_m(blks: list[Any], ps) -> bool:
    if (ps is None):
        return None
    else:
        at = xa_air_blk_attrs(al_vec_ref(blks, head(ps)))
        if ((not al_truthy(xa_air_v_has_attr_p(at, "cold"))) and
            (not al_truthy(xa_air_v_has_attr_p(at, "pwf-cold")))):
            return True
        else:
            return xa_air_r5_has_hot_pred_m(blks, tail(ps))

# O(|m|) unordered `map-fold` collecting already-used `"ll<N>#"` prefixes from `blkidx` or `valtbl`.
def xa_air_r5_ll_used_pfx(m, acc):
    return al_map_fold((lambda u, k, _v: (
        lambda s:
            (
                (
                    lambda p:
                        (map_put(u, al_sub(s, 0, al_wrap((p + 1))), True) if (p >= 2) else u)
                )(string_find(s, "#", 2))
                if ((al_len(s) >= 4) and al_truthy(string_eq_at(s, 0, "ll")))
                else u
            )
    )((k if stringp(k) else str(k)))), acc, m)

# O(nb) `jump`/`br`-only incoming edge collector: maps `bname -> 'bad` on self-edge or non-jump/br ref, else list of edge arg-lists.
# local
def xa_air_r5_jb_mark_bad(ops, m):
    if (ops is None):
        return m
    else:
        o = head(ops)
        tg = xa_air_v_op_tag(o)
        if al_eq(tg, sym("blk-ref")):
            return xa_air_r5_jb_mark_bad(tail(ops), map_put(m, str(xa_air_v_op_arg1(o)), sym("bad")))
        elif al_eq(tg, sym("sw-arm")):
            return xa_air_r5_jb_mark_bad(cons(nth(2, o), tail(ops)), m)
        else:
            return xa_air_r5_jb_mark_bad(tail(ops), m)

# local
def xa_air_r5_jb_add_ref(ref, bnm: str, m):
    if (not al_eq(xa_air_v_op_tag(ref), sym("blk-ref"))):
        return m
    else:
        tnm = str(xa_air_v_op_arg1(ref))
        if al_equal(tnm, bnm):
            return map_put(m, tnm, sym("bad"))
        elif al_eq(m.get(tnm), sym("bad")):
            return m
        else:
            return map_put(m, tnm, cons(xa_air_v_op_arg2(ref), m.get(tnm)))

def xa_air_r5_collect_jb_inc(blks: list[Any], b: int, nb: int, m):
    if (b >= nb):
        return m
    else:
        blk = al_vec_ref(blks, b)
        tm = xa_air_blk_term(blk)
        if (tm is None):
            return xa_air_r5_collect_jb_inc(blks, al_wrap((b + 1)), nb, m)
        else:
            bnm = str(xa_air_blk_name(blk))
            top = str(xa_air_term_op(tm))
            tas = xa_air_term_args(tm)
            return xa_air_r5_collect_jb_inc(blks, al_wrap((b + 1)), nb, (xa_air_r5_jb_add_ref(nth(0, tas), bnm, m) if (al_equal(top, "jump") and al_num_eq(xa_list_len(tas), 1)) else (xa_air_r5_jb_add_ref(nth(2, tas), bnm, xa_air_r5_jb_add_ref(nth(1, tas), bnm, m)) if (al_equal(top, "br") and al_num_eq(xa_list_len(tas), 3)) else xa_air_r5_jb_mark_bad(tas, m))))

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

# Propagate `nn-m` exclusive upper bounds `0 <= v < C` into non-entry, non-handler, non-inst-target `i64` block
# parameters `p` when EVERY incoming edge `pred -> b` passes either `p` itself (inductive self-copy), an immediate
# in `[0, 67108863]`, or a var `v` proven `< C_e` on `pred -> b` (via `xa-air-r17sf-edge-ult-lim`), with >= 1 non-self edge.
# Return `-1` on unproven or unrecognized edge, `-2` if all refs to `tbnm` in `ops` were self-copies, or `hi > 0`.
# Starts with `best = -3` ("not yet seen") so any listed predecessor with no recognized ref to `tbnm` fails closed (`-1`).
# local
def xa_air_r19nn_edge_lim(p: int, tb: int, tbnm: str, j: int, pnm: str, blks: list[Any], bi, def_m, m, idom, nb: int) -> int:
    tm = xa_air_blk_term(al_vec_ref(blks, p))
    tas = (None if (tm is None) else xa_air_term_args(tm))
    return xa_air_r19nn_ops_lim(tas, p, tb, tbnm, j, pnm, blks, bi, def_m, m, idom, nb, -3)

# local
def xa_air_r19nn_ops_lim(ops, p: int, tb: int, tbnm: str, j: int, pnm: str, blks: list[Any], bi, def_m, m, idom, nb: int, best: int) -> int:
    if (ops is None):
        if al_num_eq(best, -3):
            return -1
        else:
            return best
    else:
        a = head(ops)
        tg = xa_air_v_op_tag(a)
        if (al_eq(tg, sym("blk-ref")) and al_equal(str(xa_air_v_op_arg1(a)), tbnm)):
            as_ = xa_air_v_op_arg2(a)
            if (not (j < xa_list_len(as_))):
                return -1
            else:
                op = nth(j, as_)
                ot = xa_air_v_op_tag(op)
                el = (-2 if (al_eq(ot, sym("var")) and al_equal(xa_air_v_op_arg1(op), pnm)) else (al_wrap((xa_air_v_op_arg1(op) + 1)) if (al_eq(ot, sym("imm-i")) and
                    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(op))) and
                    (xa_air_v_op_arg1(op) >= 0) and
                    (xa_air_v_op_arg1(op) < 67108864)) else (xa_air_r17sf_edge_ult_lim(p, tb, xa_air_v_op_arg1(op), blks, bi, def_m, m, idom, nb) if al_eq(ot, sym("var")) else -1)))
                if al_num_eq(el, -1):
                    return -1
                elif al_num_eq(el, -2):
                    return xa_air_r19nn_ops_lim(tail(ops), p, tb, tbnm, j, pnm, blks, bi, def_m, m, idom, nb, (-2 if al_num_eq(best, -3) else best))
                else:
                    return xa_air_r19nn_ops_lim(tail(ops), p, tb, tbnm, j, pnm, blks, bi, def_m, m, idom, nb, (el if (el > best) else best))
        elif al_eq(tg, sym("sw-arm")):
            return xa_air_r19nn_ops_lim(cons(nth(2, a), tail(ops)), p, tb, tbnm, j, pnm, blks, bi, def_m, m, idom, nb, best)
        else:
            return xa_air_r19nn_ops_lim(tail(ops), p, tb, tbnm, j, pnm, blks, bi, def_m, m, idom, nb, best)

# local
def xa_air_r19nn_preds_lim(ps, tb: int, tbnm: str, j: int, pnm: str, blks: list[Any], bi, def_m, m, idom, nb: int, hi: int) -> int:
    if (ps is None):
        return hi
    else:
        el = xa_air_r19nn_edge_lim(head(ps), tb, tbnm, j, pnm, blks, bi, def_m, m, idom, nb)
        if al_num_eq(el, -1):
            return -1
        elif al_num_eq(el, -2):
            return xa_air_r19nn_preds_lim(tail(ps), tb, tbnm, j, pnm, blks, bi, def_m, m, idom, nb, hi)
        else:
            return xa_air_r19nn_preds_lim(tail(ps), tb, tbnm, j, pnm, blks, bi, def_m, m, idom, nb, (el if (el > hi) else hi))

# local
def xa_air_r19nn_ps(ps, j: int, b: int, bnm: str, preds, blks: list[Any], bi, def_m, idom, nb: int, m, chg):
    if (ps is None):
        return cons(m, chg)
    else:
        p = head(ps)
        pnm = xa_air_v_param_name(p)
        pty = str(xa_air_v_param_type(p))
        if ((not al_equal(pty, "i64")) or (pnm in m)):
            return xa_air_r19nn_ps(tail(ps), al_wrap((j + 1)), b, bnm, preds, blks, bi, def_m, idom, nb, m, chg)
        else:
            hl = xa_air_r19nn_preds_lim(preds, b, bnm, j, pnm, blks, bi, def_m, m, idom, nb, -2)
            if (hl > 0):
                return xa_air_r19nn_ps(tail(ps), al_wrap((j + 1)), b, bnm, preds, blks, bi, def_m, idom, nb, map_put(m, pnm, cons(cons(b, hl), m.get(pnm))), True)
            else:
                return xa_air_r19nn_ps(tail(ps), al_wrap((j + 1)), b, bnm, preds, blks, bi, def_m, idom, nb, m, chg)

# local
def xa_air_r19nn_blks(blks: list[Any], b: int, nb: int, bi, preds_m, def_m, idom, it, m, chg):
    if (b >= nb):
        return cons(m, chg)
    else:
        blk = al_vec_ref(blks, b)
        bnm = str(xa_air_blk_name(blk))
        ps = xa_air_blk_params(blk)
        pr = preds_m.get(b)
        if (al_num_eq(b, 0) or
            (ps is None) or
            (pr is None) or
            (bnm in it) or
            al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))):
            return xa_air_r19nn_blks(blks, al_wrap((b + 1)), nb, bi, preds_m, def_m, idom, it, m, chg)
        else:
            r = xa_air_r19nn_ps(ps, 0, b, bnm, pr, blks, bi, def_m, idom, nb, m, chg)
            return xa_air_r19nn_blks(blks, al_wrap((b + 1)), nb, bi, preds_m, def_m, idom, it, head(r), tail(r))

def xa_air_r19_nn_bparams(blks: list[Any], nb: int, bi, preds_m, def_m, idom, m, rem: int):
    if (rem <= 0):
        return m
    else:
        it = xa_air_dbp_inst_tgts_blks(blks, 0, nb, {})
        r = xa_air_r19nn_blks(blks, 1, nb, bi, preds_m, def_m, idom, it, m, None)
        if al_truthy(tail(r)):
            return xa_air_r19_nn_bparams(blks, nb, bi, preds_m, def_m, idom, head(r), al_wrap((rem - 1)))
        else:
            return head(r)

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

# local
def xa_air_r19sb_u64_ge_p(s: int, n: int) -> bool:
    return (al_bool((n > 0)) and (al_bool((s < 0)) or al_bool((s >= n))))

# Match `(l.eq v (i S))` or `(l.ne v (i S))` (either arg order) -> `(is-ne v-nm S)` or nil.
# local
def xa_air_r19sb_match_cmp(ins):
    if ((ins is None) or (not (xa_air_inst_facts(ins) is None))):
        return None
    else:
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        if ((al_equal(op, "l.eq") or al_equal(op, "l.ne")) and al_num_eq(xa_list_len(as_), 2)):
            a0 = nth(0, as_)
            a1 = nth(1, as_)
            ne = al_equal(op, "l.ne")
            if (al_eq(xa_air_v_op_tag(a0), sym("var")) and
                al_eq(xa_air_v_op_tag(a1), sym("imm-i")) and
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a1)))):
                return [ne, xa_air_v_op_arg1(a0), xa_air_v_op_arg1(a1)]
            elif (al_eq(xa_air_v_op_tag(a1), sym("var")) and
                al_eq(xa_air_v_op_tag(a0), sym("imm-i")) and
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a0)))):
                return [ne, xa_air_v_op_arg1(a1), xa_air_v_op_arg1(a0)]
            else:
                return None
        else:
            return None

# Check whether all var args in `ops` are strictly defined in blocks dominating `hbid` (`db != hbid`).
# local
def xa_air_r19sb_ops_sdom_p(ops, hbid: int, vt, idom, nb: int) -> bool:
    if (ops is None):
        return True
    else:
        op = head(ops)
        tg = xa_air_v_op_tag(op)
        if (not al_eq(tg, sym("var"))):
            return xa_air_r19sb_ops_sdom_p(tail(ops), hbid, vt, idom, nb)
        else:
            ve = vt.get(xa_air_v_op_arg1(op))
            db = (-1 if (ve is None) else nth(3, ve))
            if (numberp(db) and
                (db >= 0) and
                (not al_num_eq(db, hbid)) and
                al_truthy(xa_air_r1_dom_p(db, hbid, idom, nb))):
                return xa_air_r19sb_ops_sdom_p(tail(ops), hbid, vt, idom, nb)
            else:
                return None

# Find param index of `xnm` in `ps` (directly if `i64`, or via `l.val.bits p` if `val`!) -> `(pidx . is-val)` or nil.
# local
def xa_air_r19sb_find_xp(ps, xnm: str, def_m, j: int):
    ins = def_m.get(xnm)
    vb_p = (
        al_bool((not (ins is None))) and
        (
            al_equal(str(xa_air_inst_op(ins)), "l.val.bits") and
            (
                pairp(xa_air_inst_args(ins)) and
                al_eq(xa_air_v_op_tag(head(xa_air_inst_args(ins))), sym("var"))
            )
        )
    )
    tgt = (xa_air_v_op_arg1(head(xa_air_inst_args(ins))) if al_truthy(vb_p) else xnm)
    return xa_air_r19sb_pidx_l(ps, tgt, vb_p, j)

# local
def xa_air_r19sb_pidx_l(ps, tgt: str, vb_p, j: int):
    if (ps is None):
        return None
    else:
        p = head(ps)
        if (al_equal(xa_air_v_param_name(p), tgt) and
            al_equal(str(xa_air_v_param_type(p)), ("val" if al_truthy(vb_p) else "i64"))):
            return cons(j, vb_p)
        else:
            return xa_air_r19sb_pidx_l(tail(ps), tgt, vb_p, al_wrap((j + 1)))

# Extract `i64` var compared against `S` corresponding to edge argument `a-op` (either `a-op` itself if `i64`,
# or `w` if `a-op = (l.fix.word w)` with explicit `(attr tag0 t)` when `vb-p`!).
# local
def xa_air_r19sb_edge_vnm(a_op, vb_p, def_m):
    if (not al_eq(xa_air_v_op_tag(a_op), sym("var"))):
        return None
    else:
        vn = xa_air_v_op_arg1(a_op)
        if (not al_truthy(vb_p)):
            return vn
        else:
            ins = def_m.get(vn)
            if ((not (ins is None)) and
                al_truthy(xa_air_opt_r16_fixword_tag0_p(ins)) and
                pairp(xa_air_inst_args(ins)) and
                al_eq(xa_air_v_op_tag(head(xa_air_inst_args(ins))), sym("var"))):
                return xa_air_v_op_arg1(head(xa_air_inst_args(ins)))
            else:
                return None

# Inspect predecessor `pb` of `hnm` (multi-param header, checked arg at `pidx`):
# return `('guard pb s e-ref h-ref)` or `('maybe pb a-op vnm)` or nil.
# local
def xa_air_r19sb_chk_pred(pb: int, blks: list[Any], hnm: str, pidx: int, vb_p, n: int, def_m):
    blk = al_vec_ref(blks, pb)
    tm = xa_air_blk_term(blk)
    top = ("" if (tm is None) else str(xa_air_term_op(tm)))
    tas = (None if (tm is None) else xa_air_term_args(tm))
    if (al_equal(top, "br") and
        al_num_eq(xa_list_len(tas), 3) and
        (xa_air_term_attrs(tm) is None) and
        al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var"))):
        r1 = nth(1, tas)
        r2 = nth(2, tas)
        t1 = (str(xa_air_v_op_arg1(r1)) if al_eq(xa_air_v_op_tag(r1), sym("blk-ref")) else "")
        t2 = (str(xa_air_v_op_arg1(r2)) if al_eq(xa_air_v_op_tag(r2), sym("blk-ref")) else "")
        in1 = al_equal(t1, hnm)
        in2 = al_equal(t2, hnm)
        if ((al_truthy(in1) and al_truthy(in2)) or ((not al_truthy(in1)) and (not al_truthy(in2)))):
            return None
        else:
            href = (r1 if al_truthy(in1) else r2)
            eref = (r2 if al_truthy(in1) else r1)
            has = xa_air_v_op_arg2(href)
            a0 = (nth(pidx, has) if (pidx < xa_list_len(has)) else None)
            vnm = (None if (a0 is None) else xa_air_r19sb_edge_vnm(a0, vb_p, def_m))
            cm = xa_air_r19sb_match_cmp(def_m.get(xa_air_v_op_arg1(nth(0, tas))))
            if ((not (vnm is None)) and
                (not (cm is None)) and
                al_equal(nth(1, cm), vnm) and
                al_eq(nth(0, cm), in1) and
                al_truthy(xa_air_r19sb_u64_ge_p(nth(2, cm), n))):
                return [sym("guard"), pb, nth(2, cm), eref, href]
            elif (not (a0 is None)):
                return [sym("maybe"), pb, a0, vnm]
            else:
                return None
    elif (al_equal(top, "jump") and
        al_num_eq(xa_list_len(tas), 1) and
        (xa_air_term_attrs(tm) is None) and
        al_eq(xa_air_v_op_tag(head(tas)), sym("blk-ref")) and
        al_equal(str(xa_air_v_op_arg1(head(tas))), hnm)):
        has = xa_air_v_op_arg2(head(tas))
        if (pidx < xa_list_len(has)):
            a0 = nth(pidx, has)
            return [sym("maybe"), pb, a0, xa_air_r19sb_edge_vnm(a0, vb_p, def_m)]
        else:
            return None
    else:
        return None

# local
def xa_air_r19sb_all_preds(ps, blks: list[Any], hnm: str, pidx: int, vb_p, n: int, def_m, s_cur, e_cur, gs, ms):
    if (ps is None):
        if ((gs is None) or (e_cur is None)):
            return None
        else:
            return [s_cur, e_cur, gs, ms]
    else:
        r = xa_air_r19sb_chk_pred(head(ps), blks, hnm, pidx, vb_p, n, def_m)
        if (r is None):
            return None
        elif al_eq(head(r), sym("guard")):
            sv = nth(2, r)
            er = nth(3, r)
            if ((e_cur is None) or (al_num_eq(sv, s_cur) and al_equal(er, e_cur))):
                return xa_air_r19sb_all_preds(tail(ps), blks, hnm, pidx, vb_p, n, def_m, sv, er, cons(r, gs), ms)
            else:
                return None
        else:
            return xa_air_r19sb_all_preds(tail(ps), blks, hnm, pidx, vb_p, n, def_m, s_cur, e_cur, gs, cons(r, ms))

# Verify every non-sentinel-guarded predecessor's argument `a0` / `vnm` provably satisfies `!= s`.
# local
def xa_air_r19sb_maybes_ok_p(ms, s: int, nn_m, idom, nb: int) -> bool:
    if (ms is None):
        return True
    else:
        m = head(ms)
        pb = nth(1, m)
        a0 = nth(2, m)
        vnm = nth(3, m)
        tg = xa_air_v_op_tag(a0)
        if (al_eq(tg, sym("imm-i")) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a0))) and
            (not al_num_eq(xa_air_v_op_arg1(a0), s))):
            return xa_air_r19sb_maybes_ok_p(tail(ms), s, nn_m, idom, nb)
        elif (not (vnm is None)):
            du = xa_air_r17sf_dom_ub(nn_m.get(vnm), pb, idom, nb, -1)
            if ((du >= 0) and ((s < 0) or (s > du))):
                return xa_air_r19sb_maybes_ok_p(tail(ms), s, nn_m, idom, nb)
            else:
                return None
        else:
            return None

# local
def xa_air_r19sb_apply_guards(gs, blks: list[Any], edits):
    if (gs is None):
        return edits
    else:
        g = head(gs)
        pb = nth(1, g)
        href = nth(4, g)
        blk = al_vec_ref(blks, pb)
        tm = xa_air_blk_term(blk)
        return xa_air_r19sb_apply_guards(tail(gs), blks, map_put(edits, pb, xa_air_mk_blk(
            pb,
            xa_air_blk_name(blk),
            xa_air_blk_params(blk),
            xa_air_blk_insts(blk),
            xa_air_mk_term("jump", [href], xa_air_term_src(tm), None),
            xa_air_blk_attrs(blk)
        )))

# True when NO sentinel-guarded predecessor `pb` in `gs` loses dominance over exit block `ebid` when edges
# move to `b -> CheckSent -> ebid` (if `pb` already dominates `b`, it still dominates `ebid` through `b`!).
# local
def xa_air_r19sb_no_gdom_p(gs, b: int, ebid: int, idom, nb: int) -> bool:
    if (gs is None):
        return True
    else:
        pb = nth(1, head(gs))
        if (al_truthy(xa_air_r1_dom_p(pb, ebid, idom, nb)) and
            (not al_truthy(xa_air_r1_dom_p(pb, b, idom, nb)))):
            return None
        else:
            return xa_air_r19sb_no_gdom_p(tail(gs), b, ebid, idom, nb)

# True when `H`'s parameter facts remain sound once sentinel `v == S` enters `H` (forbids facts on `ps[pidx]`
# other than `fix` for `vb-p`, and forbids `(range ...)` facts on any other parameter of `H`).
# local
def xa_air_r19sb_ps_safe_p(ps, j: int, pidx: int, vb_p) -> bool:
    if (ps is None):
        return True
    else:
        fs = xa_air_v_param_facts(head(ps))
        if al_truthy((
            (
                True
                if (fs is None)
                else ((al_bool((tail(fs) is None)) and al_equal(str(head(fs)), "fix")) if al_truthy(vb_p) else None)
            )
            if al_num_eq(j, pidx)
            else al_bool((not al_truthy(xa_air_v_has_fact_p(fs, "range"))))
        )):
            return xa_air_r19sb_ps_safe_p(tail(ps), al_wrap((j + 1)), pidx, vb_p)
        else:
            return None

# Try sentinel-fused BCE on non-entry multi-pred block `b > 0` (`block 0` receives external caller args!).
# local
def xa_air_r19sb_try_hdr(b: int, blks: list[Any], nb: int, preds_m, vt, bi, def_m, nn_m, idom, it, seq: int):
    blk = al_vec_ref(blks, b)
    at = xa_air_blk_attrs(blk)
    ps = xa_air_blk_params(blk)
    iv = xa_air_blk_insts(blk)
    k = al_len(iv)
    tm = xa_air_blk_term(blk)
    hnm = str(xa_air_blk_name(blk))
    pr = preds_m.get(b)
    if (not ((b > 0) and
        (not al_truthy(xa_air_v_has_attr_p(at, "handler"))) and
        (not (hnm in it)) and
        pairp(ps) and
        pairp(pr) and
        pairp(tail(pr)) and
        (k >= 1) and
        (k <= 8) and
        al_truthy(xa_air_r19sb_pure_pre_p(iv, 0, al_wrap((k - 1)))) and
        (not (tm is None)) and
        al_equal(str(xa_air_term_op(tm)), "br") and
        (xa_air_term_attrs(tm) is None) and
        al_num_eq(xa_list_len(xa_air_term_args(tm)), 3))):
        return None
    else:
        ins = al_vec_ref(iv, al_wrap((k - 1)))
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        ds = xa_air_inst_dsts(ins)
        tas = xa_air_term_args(tm)
        c_op = nth(0, tas)
        t_ref = nth(1, tas)
        f_ref = nth(2, tas)
        if (not (al_equal(op, "l.ult") and
            al_num_eq(xa_list_len(as_), 2) and
            pairp(ds) and
            (tail(ds) is None) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_)))) and
            (xa_air_v_op_arg1(nth(1, as_)) > 0) and
            al_eq(xa_air_v_op_tag(c_op), sym("var")) and
            al_equal(xa_air_v_op_arg1(c_op), xa_air_v_dst_name(head(ds))) and
            al_eq(xa_air_v_op_tag(f_ref), sym("blk-ref")))):
            return None
        else:
            xnm = xa_air_v_op_arg1(nth(0, as_))
            xp = xa_air_r19sb_find_xp(ps, xnm, def_m, 0)
            if (xp is None):
                return None
            else:
                pidx = head(xp)
                vb_p = tail(xp)
                n = xa_air_v_op_arg1(nth(1, as_))
                ar = xa_air_r19sb_all_preds(pr, blks, hnm, pidx, vb_p, n, def_m, 0, None, None, None)
                ebid = (
                    bi.get(str(xa_air_v_op_arg1(nth(1, ar))))
                    if ((not (ar is None)) and al_eq(xa_air_v_op_tag(nth(1, ar)), sym("blk-ref")))
                    else None
                )
                if ((ar is None) or
                    (ebid is None) or
                    (not al_truthy(xa_air_r19sb_ps_safe_p(ps, 0, pidx, vb_p))) or
                    (not al_truthy(xa_air_r19sb_no_gdom_p(nth(2, ar), b, ebid, idom, nb))) or
                    (not al_truthy(xa_air_r19sb_maybes_ok_p(nth(3, ar), nth(0, ar), nn_m, idom, nb))) or
                    (not al_truthy(xa_air_r19sb_ops_sdom_p(xa_air_v_op_arg2(nth(1, ar)), b, vt, idom, nb)))):
                    return None
                else:
                    sv = nth(0, ar)
                    eref = nth(1, ar)
                    gs = nth(2, ar)
                    cs_bnm = ("_r19sb_chk_" + str(seq))
                    cs_vnm = ("_r19sb_eq_" + str(seq))
                    if ((cs_vnm in vt) or (cs_bnm in bi)):
                        return None
                    else:
                        cs_blk = xa_air_mk_blk(
                            -1,
                            cs_bnm,
                            None,
                            [
                                xa_air_mk_inst(
                                    [[cs_vnm, "b1"]],
                                    "l.eq",
                                    [[sym("var"), xnm], [sym("imm-i"), sv]],
                                    None,
                                    xa_air_inst_src(ins),
                                    None
                                )
                            ],
                            xa_air_mk_term("br", [[sym("var"), cs_vnm], eref, f_ref], xa_air_term_src(tm), None),
                            ["cold"]
                        )
                        nh_blk = xa_air_mk_blk(
                            b,
                            hnm,
                            ps,
                            iv,
                            xa_air_mk_term("br", [c_op, t_ref, [sym("blk-ref"), cs_bnm, None]], xa_air_term_src(tm), None),
                            at
                        )
                        ed0 = xa_air_r19sb_apply_guards(gs, blks, map_put({}, b, nh_blk))
                        return cons(ed0, cs_blk)

# local
def xa_air_r19sb_pure_pre_p(iv: list[Any], i: int, n: int) -> bool:
    if (i >= n):
        return True
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        ds = xa_air_inst_dsts(ins)
        if (pairp(ds) and
            (tail(ds) is None) and
            (xa_air_inst_facts(ins) is None) and
            (al_equal(op, "l.add") or
                al_equal(op, "l.sub") or
                al_equal(op, "l.shl") or
                al_equal(op, "l.sar") or
                al_equal(op, "l.shr") or
                al_equal(op, "l.and") or
                al_equal(op, "l.or") or
                al_equal(op, "l.xor") or
                al_equal(op, "l.val.bits") or
                al_equal(op, "l.fix.word") or
                al_equal(op, "h.const"))):
            return xa_air_r19sb_pure_pre_p(iv, al_wrap((i + 1)), n)
        else:
            return None

# Sound return-fact coverage for leaf-loop inlining: if `cfn` is proven header-safe / non-resizing (`allow-fbip-p = t`)
# and a `ret` returns param 0 (`p0nm`), its inlined result IS caller's `arg0` with unmodified `(kind K)` & `(len-is N)`!
# local
def xa_air_r19ll_lk_facts(fs, acc):
    if (fs is None):
        return acc
    else:
        f = head(fs)
        return xa_air_r19ll_lk_facts(tail(fs), (
            cons(f, acc)
            if (pairp(f) and (al_equal(str(head(f)), "kind") or al_equal(str(head(f)), "len-is")))
            else acc
        ))

# local
def xa_air_r19ll_rets_loop(cblks: list[Any], b: int, nb: int, cvaltbl, p0nm: str, a0_lk, need_facts) -> bool:
    if (b >= nb):
        return True
    else:
        tm = xa_air_blk_term(al_vec_ref(cblks, b))
        if ((not (tm is None)) and al_equal(xa_air_opt_licm_opstr(xa_air_term_op(tm)), "ret")):
            rv = head(xa_air_term_args(tm))
            hf0 = xa_air_opt_ll_arg_facts(rv, cvaltbl, cblks)
            hf = (
                xa_append_fast(a0_lk, hf0)
                if (pairp(a0_lk) and
                    al_eq(xa_air_v_op_tag(rv), sym("var")) and
                    al_equal(xa_air_v_op_arg1(rv), p0nm))
                else hf0
            )
            if al_truthy(xa_air_opt_ll_facts_cover_p(need_facts, hf)):
                return xa_air_r19ll_rets_loop(cblks, al_wrap((b + 1)), nb, cvaltbl, p0nm, a0_lk, need_facts)
            else:
                return None
        else:
            return xa_air_r19ll_rets_loop(cblks, al_wrap((b + 1)), nb, cvaltbl, p0nm, a0_lk, need_facts)

# True when every incoming edge to callee block 0 passes param 0 (`p0nm`) unchanged.
# local
def xa_air_r19ll_p0_edges_self_p(eds, p0nm: str) -> bool:
    if (eds is None):
        return True
    else:
        op = tail(head(eds))
        if (al_eq(xa_air_v_op_tag(op), sym("var")) and al_equal(xa_air_v_op_arg1(op), p0nm)):
            return xa_air_r19ll_p0_edges_self_p(tail(eds), p0nm)
        else:
            return None

def xa_air_r19ll_rets_cover_p(cfn, cblks: list[Any], cargs, caller_vt, caller_blks, need_facts) -> bool:
    if (need_facts is None):
        return True
    else:
        cnb = al_len(cblks)
        cps = xa_air_fn_params(cfn)
        p0nm = (xa_air_v_param_name(head(cps)) if pairp(cps) else "")
        a0_lk = (
            xa_air_r19ll_lk_facts(xa_air_opt_ll_arg_facts(head(cargs), caller_vt, caller_blks), None)
            if (pairp(cargs) and
                (al_len(p0nm) > 0) and
                al_truthy(xa_air_r19ll_p0_edges_self_p(xa_air_uiv_in_edges(cblks, 0, cnb, str(xa_air_blk_name(cblks[0])), 0, None), p0nm)) and
                al_truthy(xa_air_r18lp_hdr_safe_p_ex(cfn, cblks, cnb, {}, True)))
            else None
        )
        return xa_air_r19ll_rets_loop(cblks, 0, cnb, xa_air_fn_valtbl(cfn), p0nm, a0_lk, need_facts)

# True when no block reachable from `tbid` (without passing through `bid`) references any param name in `bp-m`.
# local
def xa_air_r19sb_tbid_no_bps_p(tbid: int, bid: int, blks: list[Any], bi, bp_m) -> bool:
    return xa_air_r19sb_bfs_nobp([tbid], bid, blks, bi, bp_m, {})

# local
def xa_air_r19sb_bfs_nobp(wl, bid: int, blks: list[Any], bi, bp_m, seen) -> bool:
    if (wl is None):
        return True
    else:
        cur = head(wl)
        if (al_num_eq(cur, bid) or (cur in seen)):
            return xa_air_r19sb_bfs_nobp(tail(wl), bid, blks, bi, bp_m, seen)
        else:
            blk = al_vec_ref(blks, cur)
            iv = xa_air_blk_insts(blk)
            tm = xa_air_blk_term(blk)
            if (al_truthy(xa_air_r19ve_iv_no_forb_p(iv, 0, al_len(iv), bp_m)) and
                ((tm is None) or al_truthy(xa_air_r19ve_ops_no_forb_p(xa_air_term_args(tm), bp_m)))):
                return xa_air_r19sb_bfs_nobp((tail(wl) if (tm is None) else xa_air_r3db_targs(xa_air_term_args(tm), bi, tail(wl))), bid, blks, bi, bp_m, map_put(seen, cur, True))
            else:
                return None

# Build `bps[i] -> bargs[i]` substitution map when lengths match, else nil.
# local
def xa_air_r19sb_bp_sm(bps, bargs, sm):
    if ((bps is None) and (bargs is None)):
        return sm
    elif ((bps is None) or (bargs is None)):
        return None
    else:
        return xa_air_r19sb_bp_sm(tail(bps), tail(bargs), map_put(sm, xa_air_v_param_name(head(bps)), head(bargs)))

# Header-first sentinel-fused BCE: `H` checks `(l.eq x (i S)) -> br c E (B bargs...)` (or `l.ne -> B E`),
# and `B` (0 or more params, pure ALU prefix + last inst `(l.ult x (i N))`) checks `(l.ult x (i N)) -> br u Body Slow`
# with `N > 0 && (S < 0 || S >= N)`.
# - If `B` has 0 params and 1 pred (`H`): moves `B`'s prefix + `l.ult` into `H`, moves `l.eq` into cold `B`.
# - Otherwise (`bk == 1`, `B` does NOT dominate `Body` when `B` has params so `Body` cannot directly reference
#   `B`'s params!): clones `l.ult` into `H` -> `br cu Body[bps->bargs] CheckSent`, where cold `CheckSent` does
#   `(l.eq x (i S)) -> br c E (B bargs...)` (preserving `B` & `Slow` dominance 100%!).
# local
def xa_air_r19sb_try_hfirst(b: int, blks: list[Any], nb: int, preds_m, vt, bi, uc_m, idom, it, seq: int):
    blk = al_vec_ref(blks, b)
    at = xa_air_blk_attrs(blk)
    iv = xa_air_blk_insts(blk)
    k = al_len(iv)
    tm = xa_air_blk_term(blk)
    hnm = str(xa_air_blk_name(blk))
    if (not (al_truthy(xa_air_v_has_attr_p(at, "loop-header")) and
        (not al_truthy(xa_air_v_has_attr_p(at, "handler"))) and
        (not (hnm in it)) and
        (k >= 1) and
        (not (tm is None)) and
        al_equal(str(xa_air_term_op(tm)), "br") and
        (xa_air_term_attrs(tm) is None) and
        al_num_eq(xa_list_len(xa_air_term_args(tm)), 3))):
        return None
    else:
        ci = al_vec_ref(iv, al_wrap((k - 1)))
        cds = xa_air_inst_dsts(ci)
        cm = xa_air_r19sb_match_cmp(ci)
        tas = xa_air_term_args(tm)
        cdnm = (xa_air_v_dst_name(head(cds)) if (pairp(cds) and (tail(cds) is None)) else "")
        if (not ((not (cm is None)) and
            (al_len(cdnm) > 0) and
            al_equal(uc_m.get(cdnm), 1) and
            al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(0, tas)), cdnm))):
            return None
        else:
            is_ne = nth(0, cm)
            xnm = nth(1, cm)
            sv = nth(2, cm)
            eref = (nth(2, tas) if al_truthy(is_ne) else nth(1, tas))
            bref = (nth(1, tas) if al_truthy(is_ne) else nth(2, tas))
            bnm = (str(xa_air_v_op_arg1(bref)) if al_eq(xa_air_v_op_tag(bref), sym("blk-ref")) else "")
            bargs = (xa_air_v_op_arg2(bref) if al_eq(xa_air_v_op_tag(bref), sym("blk-ref")) else None)
            bid = (bi.get(bnm) if (al_len(bnm) > 0) else None)
            if ((bid is None) or
                al_num_eq(bid, b) or
                (bnm in it) or
                (al_eq(xa_air_v_op_tag(eref), sym("blk-ref")) and al_equal(str(xa_air_v_op_arg1(eref)), bnm))):
                return None
            else:
                bblk = al_vec_ref(blks, bid)
                bat = xa_air_blk_attrs(bblk)
                bps = xa_air_blk_params(bblk)
                biv = xa_air_blk_insts(bblk)
                bk = al_len(biv)
                btm = xa_air_blk_term(bblk)
                one_pred = (
                    al_bool((bps is None)) and
                    (
                        al_bool(al_num_eq(xa_list_len(preds_m.get(bid)), 1)) and
                        al_bool((not al_truthy(xa_air_v_has_attr_p(bat, "loop-header"))))
                    )
                )
                bp_sm = ({} if (bps is None) else xa_air_r19sb_bp_sm(bps, bargs, {}))
                if (not ((not (bp_sm is None)) and
                    (not al_truthy(xa_air_v_has_attr_p(bat, "handler"))) and
                    (bk >= 1) and
                    (bk <= 8) and
                    (al_truthy(one_pred) or al_num_eq(bk, 1)) and
                    al_truthy(xa_air_r19sb_pure_pre_p(biv, 0, al_wrap((bk - 1)))) and
                    (not (btm is None)) and
                    al_equal(str(xa_air_term_op(btm)), "br") and
                    (xa_air_term_attrs(btm) is None) and
                    al_num_eq(xa_list_len(xa_air_term_args(btm)), 3))):
                    return None
                else:
                    ui = al_vec_ref(biv, al_wrap((bk - 1)))
                    uas = xa_air_inst_args(ui)
                    uds = xa_air_inst_dsts(ui)
                    btas = xa_air_term_args(btm)
                    tref0 = nth(1, btas)
                    tbid = (
                        bi.get(str(xa_air_v_op_arg1(tref0)))
                        if al_eq(xa_air_v_op_tag(tref0), sym("blk-ref"))
                        else None
                    )
                    udnm = (xa_air_v_dst_name(head(uds)) if (pairp(uds) and (tail(uds) is None)) else "")
                    if (not (al_equal(str(xa_air_inst_op(ui)), "l.ult") and
                        al_num_eq(xa_list_len(uas), 2) and
                        (al_len(udnm) > 0) and
                        al_equal(uc_m.get(udnm), 1) and
                        al_eq(xa_air_v_op_tag(nth(0, uas)), sym("var")) and
                        al_equal(xa_air_v_op_arg1(nth(0, uas)), xnm) and
                        al_eq(xa_air_v_op_tag(nth(1, uas)), sym("imm-i")) and
                        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, uas)))) and
                        al_truthy(xa_air_r19sb_u64_ge_p(sv, xa_air_v_op_arg1(nth(1, uas)))) and
                        al_eq(xa_air_v_op_tag(nth(0, btas)), sym("var")) and
                        al_equal(xa_air_v_op_arg1(nth(0, btas)), udnm) and
                        (not (tbid is None)) and
                        (not al_num_eq(tbid, bid)) and
                        ((bps is None) or
                            ((not (xnm in xa_air_r18al_pnames(bps, {}))) and
                                ((not al_truthy(xa_air_r1_dom_p(bid, tbid, idom, nb))) or
                                    al_truthy(xa_air_r19sb_tbid_no_bps_p(tbid, bid, blks, bi, xa_air_r18al_pnames(bps, {})))))))):
                        return None
                    elif al_truthy(one_pred):
                        hiv_pre = xa_air_opt_ll_vec_slice(iv, 0, al_wrap((k - 1)), None)
                        nh_iv = xa_air_opt_licm_vec_append(hiv_pre, 0, al_len(hiv_pre), xa_air_vec_to_list(biv, 0, bk, None), None)
                        nh_blk = xa_air_mk_blk(
                            b,
                            hnm,
                            xa_air_blk_params(blk),
                            nh_iv,
                            xa_air_mk_term("br", [nth(0, btas), tref0, [sym("blk-ref"), bnm, None]], xa_air_term_src(tm), None),
                            at
                        )
                        nb_at = (bat if al_truthy(xa_air_v_has_attr_p(bat, "cold")) else cons("cold", bat))
                        nb_blk = xa_air_mk_blk(
                            bid,
                            bnm,
                            None,
                            [ci],
                            xa_air_mk_term(
                                "br",
                                [
                                    nth(0, tas),
                                    (nth(2, btas) if al_truthy(is_ne) else eref),
                                    (eref if al_truthy(is_ne) else nth(2, btas))
                                ],
                                xa_air_term_src(btm),
                                None
                            ),
                            nb_at
                        )
                        return cons(map_put(map_put({}, b, nh_blk), bid, nb_blk), None)
                    else:
                        cs_bnm = ("_r19sb_hf_" + str(seq))
                        cu_vnm = ("_r19sb_hu_" + str(seq))
                        tref1 = (
                            tref0
                            if (bps is None)
                            else [
                                sym("blk-ref"),
                                xa_air_v_op_arg1(tref0),
                                xa_air_opt_subst_ops(xa_air_v_op_arg2(tref0), bp_sm, None)
                            ]
                        )
                        f_tgt = (nth(2, btas) if (bps is None) else bref)
                        if ((cu_vnm in vt) or (cs_bnm in bi)):
                            return None
                        else:
                            nui = xa_air_mk_inst([[cu_vnm, "b1"]], "l.ult", uas, None, xa_air_inst_src(ui), None)
                            hiv_pre = xa_air_opt_ll_vec_slice(iv, 0, al_wrap((k - 1)), None)
                            nh_iv = xa_air_opt_licm_vec_append(hiv_pre, 0, al_len(hiv_pre), [nui], None)
                            nh_blk = xa_air_mk_blk(
                                b,
                                hnm,
                                xa_air_blk_params(blk),
                                nh_iv,
                                xa_air_mk_term(
                                    "br",
                                    [[sym("var"), cu_vnm], tref1, [sym("blk-ref"), cs_bnm, None]],
                                    xa_air_term_src(tm),
                                    None
                                ),
                                at
                            )
                            cs_blk = xa_air_mk_blk(
                                -1,
                                cs_bnm,
                                None,
                                [ci],
                                xa_air_mk_term(
                                    "br",
                                    [nth(0, tas), (f_tgt if al_truthy(is_ne) else eref), (eref if al_truthy(is_ne) else f_tgt)],
                                    xa_air_term_src(btm),
                                    None
                                ),
                                ["cold"]
                            )
                            return cons(map_put({}, b, nh_blk), cs_blk)

# local
def xa_air_vec_to_list(v: list[Any], i: int, n: int, acc):
    if (i >= n):
        return reverse(acc)
    else:
        return xa_air_vec_to_list(v, al_wrap((i + 1)), n, cons(al_vec_ref(v, i), acc))

# local
def xa_air_r19sb_scan(blks: list[Any], b: int, nb: int, preds_m, vt, bi, uc_m, def_m, nn_m, idom, it, seq: int):
    if (b >= nb):
        return None
    else:
        h0 = xa_air_r19sb_try_hfirst(b, blks, nb, preds_m, vt, bi, uc_m, idom, it, seq)
        hit = (
            h0
            if (not (h0 is None))
            else xa_air_r19sb_try_hdr(b, blks, nb, preds_m, vt, bi, def_m, nn_m, idom, it, seq)
        )
        if (not (hit is None)):
            return hit
        else:
            return xa_air_r19sb_scan(blks, al_wrap((b + 1)), nb, preds_m, vt, bi, uc_m, def_m, nn_m, idom, it, al_wrap((seq + 1)))

# local
def xa_air_r19sb_rounds(fn, rem: int):
    if (rem <= 0):
        return fn
    else:
        blks = xa_air_fn_blocks(fn)
        nb = al_len(blks)
        vt = xa_air_fn_valtbl(fn)
        bi = xa_air_fn_blkidx(fn)
        pri = xa_air_opt_blks_pri(blks, bi)
        preds_m = nth(0, pri)
        rpo = nth(1, pri)
        idom = nth(2, pri)
        if (not al_num_eq(xa_list_len(rpo), nb)):
            return fn
        else:
            def_m = nth(0, xa_air_r1_scan_blks(blks, 0, nb, {}, {}, {}, {}))
            uc_m = xa_air_opt_count_uses_blks(blks, 0, nb, {})
            nn0 = xa_air_r17sf_scan_nn(
                blks,
                0,
                nb,
                bi,
                preds_m,
                def_m,
                xa_air_r17sf_param_nn(xa_air_fn_params(fn), {})
            )
            nn_m = xa_air_r17sf_scan_nn_joins(blks, 0, nb, bi, preds_m, def_m, idom, nn0)
            it = xa_air_dbp_inst_tgts_blks(blks, 0, nb, {})
            hit = xa_air_r19sb_scan(blks, 0, nb, preds_m, vt, bi, uc_m, def_m, nn_m, idom, it, 0)
            if (hit is None):
                return fn
            else:
                bv1 = xa_air_r2_apply_edits(blks, 0, nb, head(hit), None)
                bv2 = (
                    bv1
                    if (tail(hit) is None)
                    else xa_air_opt_licm_vec_append(bv1, 0, al_len(bv1), [tail(hit)], None)
                )
                nf = xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn, bv2))
                if al_truthy(xa_air_opt_loop_fn_ok_p(nf)):
                    return xa_air_r19sb_rounds(nf, al_wrap((rem - 1)))
                else:
                    return fn

def xa_air_opt_r19_sentinel_bce_fn(fn):
    if ((not al_truthy(xa_air_opt_loop_enabled_p(fn))) or
        al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "opt-size")) or
        al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "wproof-body"))):
        return fn
    else:
        return xa_air_r19sb_rounds(fn, 4)

# local
def xa_air_r19ve_seed_op_p(op: str) -> bool:
    return (
        al_equal(op, "l.sar") or
        (
            al_equal(op, "l.shl") or
            (
                al_equal(op, "l.add") or
                (
                    al_equal(op, "l.sub") or
                    (
                        al_equal(op, "l.mul") or
                        (
                            al_equal(op, "l.cvt.f64.i64") or
                            (
                                al_equal(op, "l.fadd") or
                                (
                                    al_equal(op, "l.fsub") or
                                    (
                                        al_equal(op, "l.fmul") or
                                        (
                                            al_equal(op, "l.fdiv") or
                                            (al_equal(op, "l.bitcast") or (al_equal(op, "h.const") or al_equal(op, "l.val.bits")))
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

# local
def xa_air_r19ve_in_op_p(op: str) -> bool:
    return (
        al_equal(op, "l.fadd") or
        (al_equal(op, "l.fsub") or (al_equal(op, "l.fmul") or al_equal(op, "l.bitcast")))
    )

# local
def xa_air_r19ve_post_op_p(op: str) -> bool:
    return (
        al_equal(op, "l.val.bits") or
        (
            al_equal(op, "l.fix.word") or
            (
                al_equal(op, "l.add") or
                (
                    al_equal(op, "l.sub") or
                    (
                        al_equal(op, "l.mul") or
                        (
                            al_equal(op, "l.shl") or
                            (
                                al_equal(op, "l.sar") or
                                (
                                    al_equal(op, "l.shr") or
                                    (
                                        al_equal(op, "l.and") or
                                        (
                                            al_equal(op, "l.or") or
                                            (
                                                al_equal(op, "l.xor") or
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
                                                                    (al_equal(op, "l.ge") or (al_equal(op, "l.select") or al_equal(op, "h.const")))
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

# local
def xa_air_r19ve_iv_ok_p(iv: list[Any], i: int, n: int, kind) -> bool:
    if (i >= n):
        return True
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        ds = xa_air_inst_dsts(ins)
        if (pairp(ds) and
            (tail(ds) is None) and
            al_truthy((xa_air_r19ve_seed_op_p(op) if al_eq(kind, sym("seed")) else ((
                al_equal(str(xa_air_v_dst_type(head(ds))), "f64")
                if al_truthy(xa_air_r19ve_in_op_p(op))
                else None
            ) if al_eq(kind, sym("in")) else xa_air_r19ve_post_op_p(op))))):
            return xa_air_r19ve_iv_ok_p(iv, al_wrap((i + 1)), n, kind)
        else:
            return None

# local
def xa_air_r19ve_blk_defset(blk, m):
    m1 = xa_air_r18al_pnames(xa_air_blk_params(blk), m)
    iv = xa_air_blk_insts(blk)
    return xa_air_r19ve_iv_defset(iv, 0, al_len(iv), m1)

# local
def xa_air_r19ve_iv_defset(iv: list[Any], i: int, n: int, m):
    if (i >= n):
        return m
    else:
        ds = xa_air_inst_dsts(al_vec_ref(iv, i))
        return xa_air_r19ve_iv_defset(iv, al_wrap((i + 1)), n, (map_put(m, xa_air_v_dst_name(head(ds)), True) if pairp(ds) else m))

# Match constant-exit block (`lim_exit` or `esc_exit`): returns `(const-inst . arg-op)` or nil.
# local
def xa_air_r19ve_const_exit(blk, post_nm: str):
    iv = xa_air_blk_insts(blk)
    k = al_len(iv)
    tm = xa_air_blk_term(blk)
    tas = (None if (tm is None) else xa_air_term_args(tm))
    if (not ((xa_air_blk_params(blk) is None) and
        (not (tm is None)) and
        al_equal(str(xa_air_term_op(tm)), "jump") and
        (xa_air_term_attrs(tm) is None) and
        al_num_eq(xa_list_len(tas), 1) and
        al_eq(xa_air_v_op_tag(head(tas)), sym("blk-ref")) and
        al_equal(str(xa_air_v_op_arg1(head(tas))), post_nm) and
        al_num_eq(xa_list_len(xa_air_v_op_arg2(head(tas))), 1))):
        return None
    else:
        rv = head(xa_air_v_op_arg2(head(tas)))
        if (al_num_eq(k, 0) and al_eq(xa_air_v_op_tag(rv), sym("imm-i"))):
            return cons(None, rv)
        elif (al_num_eq(k, 1) and
            al_equal(str(xa_air_inst_op(iv[0])), "h.const") and
            al_eq(xa_air_v_op_tag(rv), sym("var")) and
            al_equal(xa_air_v_dst_name(head(xa_air_inst_dsts(iv[0]))), xa_air_v_op_arg1(rv))):
            return cons(iv[0], rv)
        else:
            return None

# Find `iv_idx` (the single `i64` param in `h_in`, with all other params `f64`) -> `iv_idx` or `-1`.
# local
def xa_air_r19ve_hin_iv_idx(ps, j: int, iv_i: int) -> int:
    if (ps is None):
        return iv_i
    else:
        ty = str(xa_air_v_param_type(head(ps)))
        if al_equal(ty, "f64"):
            return xa_air_r19ve_hin_iv_idx(tail(ps), al_wrap((j + 1)), iv_i)
        elif (al_equal(ty, "i64") and (iv_i < 0)):
            return xa_air_r19ve_hin_iv_idx(tail(ps), al_wrap((j + 1)), j)
        else:
            return -1

# Collect post-body DAG block indices starting from `wl` (stopping at `h_out`), verifying acyclicity and purity.
# local
def xa_air_r19ve_post_dag(wl, blks: list[Any], bi, h_out: int, forb_m, seen, ord):
    if (wl is None):
        return reverse(ord)
    else:
        b = head(wl)
        if al_num_eq(b, h_out):
            return xa_air_r19ve_post_dag(tail(wl), blks, bi, h_out, forb_m, seen, ord)
        elif (b in forb_m):
            return None
        elif (b in seen):
            return xa_air_r19ve_post_dag(tail(wl), blks, bi, h_out, forb_m, seen, ord)
        elif (xa_list_len(ord) >= 16):
            return None
        else:
            blk = al_vec_ref(blks, b)
            at = xa_air_blk_attrs(blk)
            iv = xa_air_blk_insts(blk)
            tm = xa_air_blk_term(blk)
            top = ("" if (tm is None) else str(xa_air_term_op(tm)))
            if (al_truthy(xa_air_v_has_attr_p(at, "loop-header")) or
                al_truthy(xa_air_v_has_attr_p(at, "handler")) or
                (not al_truthy(xa_air_r19ve_iv_ok_p(iv, 0, al_len(iv), sym("post")))) or
                (not (al_equal(top, "jump") or al_equal(top, "br"))) or
                (not (xa_air_term_attrs(tm) is None))):
                return None
            else:
                nxt = xa_air_r3db_targs(xa_air_term_args(tm), bi, tail(wl))
                return xa_air_r19ve_post_dag(nxt, blks, bi, h_out, forb_m, map_put(seen, b, True), cons(b, ord))

# Verify post-body DAG has no internal cycles (3-color DFS on small <=16-node DAG) and no extra block params.
# local
def xa_air_r19ve_post_acyc_p(p_blks, blks: list[Any], bi, h_out: int, post_b: int) -> bool:
    return xa_air_r19ve_post_acyc_l(p_blks, blks, bi, h_out, post_b, {})

# local
def xa_air_r19ve_post_acyc_l(rem, blks: list[Any], bi, h_out: int, post_b: int, st) -> bool:
    if (rem is None):
        return True
    else:
        b = head(rem)
        if ((not al_num_eq(b, post_b)) and pairp(xa_air_blk_params(al_vec_ref(blks, b)))):
            return None
        else:
            s1 = xa_air_r19ve_dfs(b, blks, bi, h_out, st)
            if (s1 is None):
                return None
            else:
                return xa_air_r19ve_post_acyc_l(tail(rem), blks, bi, h_out, post_b, s1)

# local
def xa_air_r19ve_dfs(b: int, blks: list[Any], bi, h_out: int, st):
    if al_num_eq(b, h_out):
        return st
    elif al_eq(st.get(b), sym("done")):
        return st
    elif al_eq(st.get(b), sym("gray")):
        return None
    else:
        tm = xa_air_blk_term(al_vec_ref(blks, b))
        ts = xa_air_r3db_targs(xa_air_term_args(tm), bi, None)
        s1 = xa_air_r19ve_dfs_list(ts, blks, bi, h_out, map_put(st, b, sym("gray")))
        if (s1 is None):
            return None
        else:
            return map_put(s1, b, sym("done"))

# local
def xa_air_r19ve_dfs_list(ts, blks: list[Any], bi, h_out: int, st):
    if (ts is None):
        return st
    else:
        s1 = xa_air_r19ve_dfs(head(ts), blks, bi, h_out, st)
        if (s1 is None):
            return None
        else:
            return xa_air_r19ve_dfs_list(tail(ts), blks, bi, h_out, s1)

# Check whether operand `op` in post-body equals `x_var + step` (or `l.fix.word(x_var + step)` if `x-val-p`).
# Returns `step > 0`, `0` if outer-invariant, or `-1` if unknown.
# local
def xa_air_r19ve_next_x_step(op, xnm: str, x_val_p, def_m, inv_m) -> int:
    if (not al_eq(xa_air_v_op_tag(op), sym("var"))):
        return -1
    else:
        vn = xa_air_v_op_arg1(op)
        if (vn in inv_m):
            return 0
        else:
            ins0 = def_m.get(vn)
            ins = (
                def_m.get(xa_air_v_op_arg1(head(xa_air_inst_args(ins0))))
                if (al_truthy(x_val_p) and
                    (not (ins0 is None)) and
                    al_equal(str(xa_air_inst_op(ins0)), "l.fix.word") and
                    pairp(xa_air_inst_args(ins0)) and
                    al_eq(xa_air_v_op_tag(head(xa_air_inst_args(ins0))), sym("var")))
                else ins0
            )
            if ((not (ins is None)) and
                al_equal(str(xa_air_inst_op(ins)), "l.add") and
                al_num_eq(xa_list_len(xa_air_inst_args(ins)), 2)):
                a0 = nth(0, xa_air_inst_args(ins))
                a1 = nth(1, xa_air_inst_args(ins))
                if (al_eq(xa_air_v_op_tag(a0), sym("var")) and
                    al_equal(xa_air_v_op_arg1(a0), xnm) and
                    al_eq(xa_air_v_op_tag(a1), sym("imm-i")) and
                    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a1))) and
                    (xa_air_v_op_arg1(a1) > 0)):
                    return xa_air_v_op_arg1(a1)
                elif (al_eq(xa_air_v_op_tag(a1), sym("var")) and
                    al_equal(xa_air_v_op_arg1(a1), xnm) and
                    al_eq(xa_air_v_op_tag(a0), sym("imm-i")) and
                    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a0))) and
                    (xa_air_v_op_arg1(a0) > 0)):
                    return xa_air_v_op_arg1(a0)
                else:
                    return -1
            else:
                return -1

# Check all `H_out` jump edges from `p-blks`: return uniform `step > 0` or `-1`.
# local
def xa_air_r19ve_post_step(p_blks, blks: list[Any], hnm: str, xnm: str, x_val_p, def_m, inv_m, st: int) -> int:
    if (p_blks is None):
        return st
    else:
        blk = al_vec_ref(blks, head(p_blks))
        tm = xa_air_blk_term(blk)
        top = str(xa_air_term_op(tm))
        tas = xa_air_term_args(tm)
        if (not al_equal(top, "jump")):
            if al_truthy(xa_air_r19ve_br_no_hout_p(tas, hnm)):
                return xa_air_r19ve_post_step(tail(p_blks), blks, hnm, xnm, x_val_p, def_m, inv_m, st)
            else:
                return -1
        else:
            ref = head(tas)
            if (not al_equal(str(xa_air_v_op_arg1(ref)), hnm)):
                return xa_air_r19ve_post_step(tail(p_blks), blks, hnm, xnm, x_val_p, def_m, inv_m, st)
            else:
                as_ = xa_air_v_op_arg2(ref)
                k = (xa_air_r19ve_next_x_step(head(as_), xnm, x_val_p, def_m, inv_m) if pairp(as_) else -1)
                if (k < 0):
                    return -1
                elif al_num_eq(k, 0):
                    return xa_air_r19ve_post_step(tail(p_blks), blks, hnm, xnm, x_val_p, def_m, inv_m, st)
                elif ((st <= 0) or al_num_eq(st, k)):
                    return xa_air_r19ve_post_step(tail(p_blks), blks, hnm, xnm, x_val_p, def_m, inv_m, k)
                else:
                    return -1

# local
def xa_air_r19ve_br_no_hout_p(tas, hnm: str) -> bool:
    return (
        al_bool((not al_equal(str(xa_air_v_op_arg1(nth(1, tas))), hnm))) and
        al_bool((not al_equal(str(xa_air_v_op_arg1(nth(2, tas))), hnm)))
    )

# Verify no block in `p-blks` references any variable in `forb-vars` (inner-loop/seed defs).
# local
def xa_air_r19ve_ops_no_forb_p(ops, forb_vars) -> bool:
    if (ops is None):
        return True
    else:
        a = head(ops)
        tg = xa_air_v_op_tag(a)
        if al_eq(tg, sym("var")):
            if (xa_air_v_op_arg1(a) in forb_vars):
                return None
            else:
                return xa_air_r19ve_ops_no_forb_p(tail(ops), forb_vars)
        elif al_eq(tg, sym("blk-ref")):
            return xa_air_r19ve_ops_no_forb_p(xa_append_fast(xa_air_v_op_arg2(a), tail(ops)), forb_vars)
        elif al_eq(tg, sym("sw-arm")):
            return xa_air_r19ve_ops_no_forb_p(cons(nth(2, a), tail(ops)), forb_vars)
        else:
            return xa_air_r19ve_ops_no_forb_p(tail(ops), forb_vars)

# local
def xa_air_r19ve_post_vars_ok_p(p_blks, blks: list[Any], forb_vars) -> bool:
    if (p_blks is None):
        return True
    else:
        blk = al_vec_ref(blks, head(p_blks))
        iv = xa_air_blk_insts(blk)
        tm = xa_air_blk_term(blk)
        if (al_truthy(xa_air_r19ve_iv_no_forb_p(iv, 0, al_len(iv), forb_vars)) and
            al_truthy(xa_air_r19ve_ops_no_forb_p(xa_air_term_args(tm), forb_vars))):
            return xa_air_r19ve_post_vars_ok_p(tail(p_blks), blks, forb_vars)
        else:
            return None

# local
def xa_air_r19ve_iv_no_forb_p(iv: list[Any], i: int, n: int, forb_vars) -> bool:
    if (i >= n):
        return True
    elif al_truthy(xa_air_r19ve_ops_no_forb_p(xa_air_inst_args(al_vec_ref(iv, i)), forb_vars)):
        return xa_air_r19ve_iv_no_forb_p(iv, al_wrap((i + 1)), n, forb_vars)
    else:
        return None

# Verify `seed-b` insts depend only on `inv-m` + `xnm` + `seed-b`-local defs; collect x-tainted set.
# local
def xa_air_r19ve_seed_taint(iv: list[Any], i: int, n: int, xnm: str, inv_m, loc_m, tnt_m):
    if (i >= n):
        return tnt_m
    else:
        ins = al_vec_ref(iv, i)
        as_ = xa_air_inst_args(ins)
        dnm = xa_air_v_dst_name(head(xa_air_inst_dsts(ins)))
        if (not al_truthy(xa_air_r19ve_ops_in_p(as_, inv_m, loc_m, xnm))):
            return None
        else:
            tnt = xa_air_r19ve_ops_tnt_p(as_, xnm, tnt_m)
            return xa_air_r19ve_seed_taint(iv, al_wrap((i + 1)), n, xnm, inv_m, map_put(loc_m, dnm, True), (map_put(tnt_m, dnm, True) if al_truthy(tnt) else tnt_m))

# local
def xa_air_r19ve_ops_in_p(ops, inv_m, loc_m, xnm: str) -> bool:
    if (ops is None):
        return True
    else:
        a = head(ops)
        if ((not al_eq(xa_air_v_op_tag(a), sym("var"))) or
            al_truthy((
                lambda vn:
                    (al_equal(vn, xnm) or (al_bool((vn in inv_m)) or al_bool((vn in loc_m))))
            )(xa_air_v_op_arg1(a)))):
            return xa_air_r19ve_ops_in_p(tail(ops), inv_m, loc_m, xnm)
        else:
            return None

# local
def xa_air_r19ve_ops_tnt_p(ops, xnm: str, tnt_m) -> bool:
    if (ops is None):
        return None
    else:
        a = head(ops)
        if (al_eq(xa_air_v_op_tag(a), sym("var")) and
            al_truthy((lambda vn: (al_equal(vn, xnm) or al_bool((vn in tnt_m))))(xa_air_v_op_arg1(a)))):
            return True
        else:
            return xa_air_r19ve_ops_tnt_p(tail(ops), xnm, tnt_m)

# Collect ALL external `f64` vars referenced by `in-body` & `h-in` init args: `(seed-var . inv-f64-list)` or nil.
# local
def xa_air_r19ve_in_ext_ops(ops, loc_m, tnt_m, vt, sd_v, inv_acc):
    if (ops is None):
        return cons(sd_v, inv_acc)
    else:
        a = head(ops)
        if (not al_eq(xa_air_v_op_tag(a), sym("var"))):
            return xa_air_r19ve_in_ext_ops(tail(ops), loc_m, tnt_m, vt, sd_v, inv_acc)
        else:
            vn = xa_air_v_op_arg1(a)
            if (vn in loc_m):
                return xa_air_r19ve_in_ext_ops(tail(ops), loc_m, tnt_m, vt, sd_v, inv_acc)
            elif (not al_equal(str(xa_air_v_op_type(a, vt)), "f64")):
                return None
            elif (vn in tnt_m):
                if ((sd_v is None) or al_equal(sd_v, vn)):
                    return xa_air_r19ve_in_ext_ops(tail(ops), loc_m, tnt_m, vt, vn, inv_acc)
                else:
                    return None
            else:
                return xa_air_r19ve_in_ext_ops(tail(ops), loc_m, tnt_m, vt, sd_v, (inv_acc if al_truthy(xa_air_r19ve_mem_str_p(vn, inv_acc)) else cons(vn, inv_acc)))

# local
def xa_air_r19ve_mem_str_p(s: str, xs) -> bool:
    if (xs is None):
        return None
    elif al_equal(head(xs), s):
        return True
    else:
        return xa_air_r19ve_mem_str_p(s, tail(xs))

# local
def xa_air_r19ve_in_ext_iv(iv: list[Any], i: int, n: int, loc_m, tnt_m, vt, sd_v, inv_acc):
    if (i >= n):
        return cons(sd_v, inv_acc)
    else:
        ins = al_vec_ref(iv, i)
        dnm = xa_air_v_dst_name(head(xa_air_inst_dsts(ins)))
        r = xa_air_r19ve_in_ext_ops(xa_air_inst_args(ins), loc_m, tnt_m, vt, sd_v, inv_acc)
        if (r is None):
            return None
        else:
            return xa_air_r19ve_in_ext_iv(iv, al_wrap((i + 1)), n, map_put(loc_m, dnm, True), tnt_m, vt, head(r), tail(r))

# Rename & clone `seed-b` x-tainted insts for lane `j`.
# local
def xa_air_r19ve_clone_seed(iv: list[Any], i: int, n: int, sfx: str, tnt_m, sm, acc):
    if (i >= n):
        return cons(reverse(acc), sm)
    else:
        ins = al_vec_ref(iv, i)
        d0 = head(xa_air_inst_dsts(ins))
        dnm = xa_air_v_dst_name(d0)
        if (not (dnm in tnt_m)):
            return xa_air_r19ve_clone_seed(iv, al_wrap((i + 1)), n, sfx, tnt_m, sm, acc)
        else:
            nnm = ("_r19s" + sfx + "_" + dnm)
            nas = xa_air_opt_subst_ops(xa_air_inst_args(ins), sm, None)
            ni = xa_air_mk_inst(
                [[nnm, xa_air_v_dst_type(d0)]],
                xa_air_inst_op(ins),
                nas,
                None,
                xa_air_inst_src(ins),
                None
            )
            return xa_air_r19ve_clone_seed(iv, al_wrap((i + 1)), n, sfx, tnt_m, map_put(sm, dnm, [sym("var"), nnm]), cons(ni, acc))

# Collect pure constant/bitcast `f64` insts from `seed-b` and optional `in-pre` into `v_pre`.
# local
def xa_air_r19ve_collect_consts(iv: list[Any], i: int, n: int, tnt_m, need_m, sm, acc):
    if (i >= n):
        return cons(acc, sm)
    else:
        ins = al_vec_ref(iv, i)
        d0 = head(xa_air_inst_dsts(ins))
        dnm = xa_air_v_dst_name(d0)
        if ((dnm in tnt_m) or (not (dnm in need_m))):
            return xa_air_r19ve_collect_consts(iv, al_wrap((i + 1)), n, tnt_m, need_m, sm, acc)
        else:
            nnm = ("_r19c_" + dnm)
            ni = xa_air_mk_inst(
                [[nnm, xa_air_v_dst_type(d0)]],
                xa_air_inst_op(ins),
                xa_air_opt_subst_ops(xa_air_inst_args(ins), sm, None),
                None,
                xa_air_inst_src(ins),
                None
            )
            return xa_air_r19ve_collect_consts(iv, al_wrap((i + 1)), n, tnt_m, need_m, map_put(sm, dnm, [sym("var"), nnm]), cons(ni, acc))

# Reverse-pass complete transitive backward dependency closure over straight-line block `iv[k..0]`:
# any untainted inst whose dst is in `m` pulls ALL its var operands into `m`, preserving exact SSA dominance!
# local
def xa_air_r19ve_need_closure(iv: list[Any], k: int, tnt_m, m):
    if (k < 0):
        return m
    else:
        ins = al_vec_ref(iv, k)
        dnm = xa_air_v_dst_name(head(xa_air_inst_dsts(ins)))
        return xa_air_r19ve_need_closure(iv, al_wrap((k - 1)), tnt_m, (xa_air_r19ve_ops_varset(xa_air_inst_args(ins), m) if ((dnm in tnt_m) or (dnm in m)) else m))

# local
def xa_air_r19ve_ops_varset(ops, m):
    if (ops is None):
        return m
    else:
        a = head(ops)
        return xa_air_r19ve_ops_varset(tail(ops), (map_put(m, xa_air_v_op_arg1(a), True) if al_eq(xa_air_v_op_tag(a), sym("var")) else m))

# Emit `(v.broadcast (type (vec f64 4)) v)` for every var in `inv-f64s` -> `(insts-rev . vmap)`.
# local
def xa_air_r19ve_bcast_invs(invs, csm, vmap, acc):
    if (invs is None):
        return cons(acc, vmap)
    else:
        vn = head(invs)
        src_op = (lambda m: ([sym("var"), vn] if (m is None) else m))(csm.get(vn))
        bnm = ("_r19b_" + vn)
        v4 = [sym("vec"), "f64", 4]
        bi = xa_air_mk_inst([[bnm, v4]], "v.broadcast", [[sym("imm-type"), v4], src_op], None, None, None)
        return xa_air_r19ve_bcast_invs(tail(invs), csm, map_put(vmap, vn, [sym("var"), bnm]), cons(bi, acc))

# Vectorize `in-body` insts `0..n-2` (`l.fadd->v.add`, `l.fsub->v.sub`, `l.fmul->v.mul`, `l.bitcast->v.broadcast`).
# local
def xa_air_r19ve_vec_body(iv: list[Any], i: int, n: int, vmap, acc):
    if (i >= n):
        return cons(reverse(acc), vmap)
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        dnm = xa_air_v_dst_name(head(xa_air_inst_dsts(ins)))
        v4 = [sym("vec"), "f64", 4]
        vnm = ("_r19v_" + dnm)
        if al_equal(op, "l.bitcast"):
            snm = ("_r19vs_" + dnm)
            i0 = xa_air_mk_inst([[snm, "f64"]], "l.bitcast", xa_air_inst_args(ins), None, xa_air_inst_src(ins), None)
            i1 = xa_air_mk_inst(
                [[vnm, v4]],
                "v.broadcast",
                [[sym("imm-type"), v4], [sym("var"), snm]],
                None,
                xa_air_inst_src(ins),
                None
            )
            return xa_air_r19ve_vec_body(iv, al_wrap((i + 1)), n, map_put(vmap, dnm, [sym("var"), vnm]), cons(i1, cons(i0, acc)))
        else:
            vop = ("v.add" if al_equal(op, "l.fadd") else ("v.sub" if al_equal(op, "l.fsub") else "v.mul"))
            nas = xa_air_opt_subst_ops(xa_air_inst_args(ins), vmap, None)
            vi = xa_air_mk_inst([[vnm, v4]], vop, nas, None, xa_air_inst_src(ins), None)
            return xa_air_r19ve_vec_body(iv, al_wrap((i + 1)), n, map_put(vmap, dnm, [sym("var"), vnm]), cons(vi, acc))

# local
def xa_air_r19ve_hin_vparams(ps, in_args, j: int, iv_i: int, vmap, p_acc, a_acc):
    if (ps is None):
        return [reverse(p_acc), vmap, reverse(a_acc)]
    elif al_num_eq(j, iv_i):
        return xa_air_r19ve_hin_vparams(tail(ps), tail(in_args), al_wrap((j + 1)), iv_i, vmap, p_acc, a_acc)
    else:
        pnm = xa_air_v_param_name(head(ps))
        vnm = ("_r19vp_" + pnm)
        ia = head(in_args)
        iva = vmap.get(xa_air_v_op_arg1(ia))
        return xa_air_r19ve_hin_vparams(tail(ps), tail(in_args), al_wrap((j + 1)), iv_i, map_put(vmap, pnm, [sym("var"), vnm]), cons([vnm, [sym("vec"), "f64", 4]], p_acc), cons(iva, a_acc))

# local
def xa_air_r19ve_latch_vargs(orig_args, j: int, iv_i: int, vmap, acc):
    if (orig_args is None):
        return reverse(acc)
    elif al_num_eq(j, iv_i):
        return xa_air_r19ve_latch_vargs(tail(orig_args), al_wrap((j + 1)), iv_i, vmap, acc)
    else:
        return xa_air_r19ve_latch_vargs(tail(orig_args), al_wrap((j + 1)), iv_i, vmap, cons(head(xa_air_opt_subst_ops([head(orig_args)], vmap, None)), acc))

# local
def xa_air_r19ve_clone_p_ps(ps, sfx: str, sm, acc):
    if (ps is None):
        return cons(reverse(acc), sm)
    else:
        p = head(ps)
        nm = xa_air_v_param_name(p)
        nnm = (sfx + nm)
        ty = xa_air_v_param_type(p)
        fs = xa_air_v_param_facts(p)
        np = ([nnm, ty] if (fs is None) else [nnm, ty, fs])
        return xa_air_r19ve_clone_p_ps(tail(ps), sfx, map_put(sm, nm, [sym("var"), nnm]), cons(np, acc))

# local
def xa_air_r19ve_clone_p_maps(p_blks, blks: list[Any], sfx: str, vren, bren):
    if (p_blks is None):
        return cons(vren, bren)
    else:
        blk = al_vec_ref(blks, head(p_blks))
        bnm = str(xa_air_blk_name(blk))
        iv = xa_air_blk_insts(blk)
        v1 = xa_air_r19ve_clone_p_iv_m(iv, 0, al_len(iv), sfx, vren)
        return xa_air_r19ve_clone_p_maps(tail(p_blks), blks, sfx, v1, map_put(bren, bnm, (sfx + bnm)))

# local
def xa_air_r19ve_clone_p_iv_m(iv: list[Any], i: int, n: int, sfx: str, vren):
    if (i >= n):
        return vren
    else:
        dnm = xa_air_v_dst_name(head(xa_air_inst_dsts(al_vec_ref(iv, i))))
        return xa_air_r19ve_clone_p_iv_m(iv, al_wrap((i + 1)), n, sfx, map_put(vren, dnm, [sym("var"), (sfx + dnm)]))

# local
def xa_air_r19ve_clone_p_blk(pb: int, post_b: int, blks: list[Any], hnm: str, xnm: str, x_val_p, def_m, inv_m, j: int, p_entry_ps, vren, bren, next_tgt: str, vtos_nm: str):
    blk = al_vec_ref(blks, pb)
    bnm = str(xa_air_blk_name(blk))
    iv = xa_air_blk_insts(blk)
    tm = xa_air_blk_term(blk)
    top = str(xa_air_term_op(tm))
    tas = xa_air_term_args(tm)
    niv = xa_air_opt_bw_ren_insts(iv, 0, vren, bren, None)
    ntm = (
        (
            lambda oas:
                (
                    lambda is_step:
                        (
                            lambda ras:
                                (
                                    xa_air_mk_term(
                                        "jump",
                                        [[sym("blk-ref"), next_tgt, (tail(ras) if (j < 3) else ras)]],
                                        xa_air_term_src(tm),
                                        None
                                    )
                                    if al_truthy(is_step)
                                    else xa_air_mk_term("jump", [[sym("blk-ref"), vtos_nm, ras]], xa_air_term_src(tm), None)
                                )
                        )(xa_air_opt_subst_ops(oas, vren, None))
                )(al_bool((xa_air_r19ve_next_x_step(head(oas), xnm, x_val_p, def_m, inv_m) > 0)))
        )(xa_air_v_op_arg2(head(tas)))
        if (al_equal(top, "jump") and al_equal(str(xa_air_v_op_arg1(head(tas))), hnm))
        else xa_air_opt_bw_ren_term(tm, vren, bren, "", None)
    )
    return xa_air_mk_blk(-1, bren.get(bnm), (p_entry_ps if al_num_eq(pb, post_b) else None), niv, ntm, None)

# local
def xa_air_r19ve_clone_p_lane(p_blks, post_b: int, blks: list[Any], hnm: str, xnm: str, x_val_p, def_m, inv_m, j: int, p_entry_ps, vren, bren, next_tgt: str, vtos_nm: str, acc):
    if (p_blks is None):
        return reverse(acc)
    else:
        return xa_air_r19ve_clone_p_lane(tail(p_blks), post_b, blks, hnm, xnm, x_val_p, def_m, inv_m, j, p_entry_ps, vren, bren, next_tgt, vtos_nm, cons(
            xa_air_r19ve_clone_p_blk(head(p_blks), post_b, blks, hnm, xnm, x_val_p, def_m, inv_m, j, p_entry_ps, vren, bren, next_tgt, vtos_nm),
            acc
        ))

# local
def xa_air_r19ve_emit_lane_res(j: int, mfin: str, r_ty: str, c_esc, c_lim, acc):
    sn = ("_r19m_s" + str(j))
    an = ("_r19m_a" + str(j))
    cn = ("_r19m_c" + str(j))
    rn = ("_r19m_r" + str(j))
    i0 = (
        None
        if al_num_eq(j, 0)
        else xa_air_mk_inst([[sn, "i64"]], "l.shr", [[sym("var"), mfin], [sym("imm-i"), j]], None, None, None)
    )
    a0 = ([sym("var"), mfin] if al_num_eq(j, 0) else [sym("var"), sn])
    i1 = xa_air_mk_inst([[an, "i64"]], "l.and", [a0, [sym("imm-i"), 1]], None, None, None)
    i2 = xa_air_mk_inst([[cn, "b1"]], "l.ne", [[sym("var"), an], [sym("imm-i"), 0]], None, None, None)
    i3 = xa_air_mk_inst([[rn, r_ty]], "l.select", [[sym("var"), cn], c_esc, c_lim], None, None, None)
    a1 = (acc if (i0 is None) else cons(i0, acc))
    return cons(rn, cons(i3, cons(i2, cons(i1, a1))))

# local
def xa_air_r19ve_strset(xs, m):
    if (xs is None):
        return m
    else:
        return xa_air_r19ve_strset(tail(xs), map_put(m, head(xs), True))

# local
def xa_air_r19ve_build_pl(j: int, p_blks, post_b: int, blks: list[Any], hnm: str, xnm: str, p0_nm: str, p_rnm: str, st_ps, x_val_p, def_m, inv_m, xj_nm: str, xj_vnm: str, rj_nm: str, next_tgt: str, vtos_nm: str):
    sfx = ("_r19p" + str(j) + "_")
    pr = xa_air_r19ve_clone_p_ps(st_ps, sfx, {}, None)
    v0 = map_put(map_put(map_put(tail(pr), xnm, [sym("var"), xj_nm]), p0_nm, [sym("var"), xj_vnm]), p_rnm, [sym("var"), rj_nm])
    ms = xa_air_r19ve_clone_p_maps(p_blks, blks, sfx, v0, {})
    return xa_air_r19ve_clone_p_lane(p_blks, post_b, blks, hnm, xnm, x_val_p, def_m, inv_m, j, head(pr), head(ms), tail(ms), next_tgt, vtos_nm, None)

# local
def xa_air_r19ve_emit_pre(blks: list[Any], m):
    pre_b = nth(0, m)
    h_out = nth(1, m)
    seed_b = nth(2, m)
    in_pre = nth(3, m)
    lim_v = nth(13, m)
    step = nth(14, m)
    inv_f64s = nth(23, m)
    tnt_m = nth(24, m)
    b_pre = al_vec_ref(blks, pre_b)
    b_hout = al_vec_ref(blks, h_out)
    b_seed = al_vec_ref(blks, seed_b)
    siv = xa_air_blk_insts(b_seed)
    sn = al_len(siv)
    pre_ref = head(xa_air_term_args(xa_air_blk_term(b_pre)))
    init_args = xa_air_v_op_arg2(pre_ref)
    ip_iv = (xa_air_blk_insts(al_vec_ref(blks, in_pre)) if (in_pre >= 0) else None)
    need1 = (
        xa_air_r19ve_strset(inv_f64s, {})
        if (ip_iv is None)
        else xa_air_r19ve_need_closure(ip_iv, al_wrap((al_len(ip_iv) - 1)), {}, xa_air_r19ve_strset(inv_f64s, {}))
    )
    need0 = xa_air_r19ve_need_closure(siv, al_wrap((sn - 1)), tnt_m, need1)
    c0 = xa_air_r19ve_collect_consts(siv, 0, sn, tnt_m, need0, {}, None)
    c1 = (
        c0
        if (ip_iv is None)
        else xa_air_r19ve_collect_consts(ip_iv, 0, al_len(ip_iv), {}, need0, tail(c0), head(c0))
    )
    bc = xa_air_r19ve_bcast_invs(inv_f64s, tail(c1), {}, head(c1))
    step4 = al_wrap((4 * step))
    vpre_iv = xa_air_list_to_vec(
        reverse(
            cons(
                xa_air_mk_inst(
                    [["_r19v_lim", "i64"]],
                    "l.sub",
                    [[sym("var"), lim_v], [sym("imm-i"), step4]],
                    None,
                    None,
                    None
                ),
                head(bc)
            )
        )
    )
    b_vpre = xa_air_mk_blk(
        -1,
        "_r19v_pre",
        None,
        vpre_iv,
        xa_air_mk_term("jump", [[sym("blk-ref"), "_r19v_hdr", init_args]], None, None),
        None
    )
    b_sel = xa_air_mk_blk(
        -1,
        "_r19v_sel",
        None,
        [xa_air_mk_inst([["_r19v_hx", "b1"]], "l.cpu.has", [[sym("imm-sym"), "avx2-fma"]], None, None, None)],
        xa_air_mk_term(
            "br",
            [[sym("var"), "_r19v_hx"], [sym("blk-ref"), "_r19v_grd", None], pre_ref],
            None,
            None
        ),
        ["lv-avx2"]
    )
    b_vgrd = xa_air_mk_blk(
        -1,
        "_r19v_grd",
        None,
        [
            xa_air_mk_inst(
                [["_r19v_gv", "b1"]],
                "l.ge",
                [[sym("var"), lim_v], [sym("imm-i"), step4]],
                None,
                None,
                None
            )
        ],
        xa_air_mk_term(
            "br",
            [[sym("var"), "_r19v_gv"], [sym("blk-ref"), "_r19v_pre", None], pre_ref],
            None,
            None
        ),
        None
    )
    b_pre1 = xa_air_mk_blk(
        pre_b,
        xa_air_blk_name(b_pre),
        xa_air_blk_params(b_pre),
        xa_air_blk_insts(b_pre),
        xa_air_mk_term(
            "jump",
            [[sym("blk-ref"), "_r19v_sel", None]],
            xa_air_term_src(xa_air_blk_term(b_pre)),
            None
        ),
        xa_air_blk_attrs(b_pre)
    )
    return [b_pre1, b_sel, b_vgrd, b_vpre, tail(c1), tail(bc), b_hout]

# Emit the complete `lv-avx2` 4-wide lockstep vectorized function from verified match record `m`.
# local
def xa_air_r19ve_emit(fn, blks: list[Any], nb: int, m):
    ep = xa_air_r19ve_emit_pre(blks, m)
    b_pre1 = nth(0, ep)
    b_sel = nth(1, ep)
    b_vgrd = nth(2, ep)
    b_vpre = nth(3, ep)
    csm = nth(4, ep)
    bmap = nth(5, ep)
    b_hout = nth(6, ep)
    pre_b = nth(0, m)
    seed_b = nth(2, m)
    in_pre = nth(3, m)
    h_in = nth(4, m)
    in_body = nth(5, m)
    in_latch = nth(6, m)
    lim_ex = nth(7, m)
    esc_ex = nth(8, m)
    post_b = nth(9, m)
    p_blks = nth(10, m)
    xnm = nth(11, m)
    x_val_p = nth(12, m)
    step = nth(14, m)
    iv_i = nth(15, m)
    iv0 = nth(16, m)
    iv_lim = nth(17, m)
    iv_step = nth(18, m)
    cmp_op = nth(19, m)
    cmp_l = nth(20, m)
    cmp_r = nth(21, m)
    sd_v = nth(22, m)
    tnt_m = nth(24, m)
    def_m = nth(25, m)
    inv_m = nth(26, m)
    b_seed = al_vec_ref(blks, seed_b)
    b_hin = al_vec_ref(blks, h_in)
    b_ib = al_vec_ref(blks, in_body)
    b_il = al_vec_ref(blks, in_latch)
    b_post = al_vec_ref(blks, post_b)
    hnm = str(xa_air_blk_name(b_hout))
    ps_out = xa_air_blk_params(b_hout)
    p0_nm = xa_air_v_param_name(head(ps_out))
    vh_pr = xa_air_r19ve_clone_p_ps(ps_out, "_r19vh_", {}, None)
    vh_ps = head(vh_pr)
    vh_p0 = xa_air_v_param_name(head(vh_ps))
    vh_pvars = xa_air_r16a4_pvars(vh_ps, None)
    vl0_nm = ("_r19vh_l0" if al_truthy(x_val_p) else vh_p0)
    vh_iv = (
        [
            xa_air_mk_inst([[vl0_nm, "i64"]], "l.val.bits", [[sym("var"), vh_p0]], None, None, None),
            xa_air_mk_inst(
                [["_r19vh_ok", "b1"]],
                "l.le",
                [[sym("var"), vl0_nm], [sym("var"), "_r19v_lim"]],
                None,
                None,
                None
            )
        ]
        if al_truthy(x_val_p)
        else [
            xa_air_mk_inst(
                [["_r19vh_ok", "b1"]],
                "l.le",
                [[sym("var"), vl0_nm], [sym("var"), "_r19v_lim"]],
                None,
                None,
                None
            )
        ]
    )
    b_vh = xa_air_mk_blk(
        -1,
        "_r19v_hdr",
        vh_ps,
        vh_iv,
        xa_air_mk_term(
            "br",
            [
                [sym("var"), "_r19vh_ok"],
                [sym("blk-ref"), "_r19v_bdy", None],
                [sym("blk-ref"), "_r19v_tos", vh_pvars]
            ],
            None,
            None
        ),
        ["loop-header"]
    )
    vt_pr = xa_air_r19ve_clone_p_ps(ps_out, "_r19vt_", {}, None)
    b_vtos = xa_air_mk_blk(
        -1,
        "_r19v_tos",
        head(vt_pr),
        [xa_air_mk_inst(None, "v.zeroupper", None, None, None, None)],
        xa_air_mk_term("jump", [[sym("blk-ref"), hnm, xa_air_r16a4_pvars(head(vt_pr), None)]], None, None),
        None
    )
    xi1 = xa_air_mk_inst(
        [["_r19v_x1", "i64"]],
        "l.add",
        [[sym("var"), vl0_nm], [sym("imm-i"), step]],
        None,
        None,
        None
    )
    xi2 = xa_air_mk_inst(
        [["_r19v_x2", "i64"]],
        "l.add",
        [[sym("var"), vl0_nm], [sym("imm-i"), al_wrap((2 * step))]],
        None,
        None,
        None
    )
    xi3 = xa_air_mk_inst(
        [["_r19v_x3", "i64"]],
        "l.add",
        [[sym("var"), vl0_nm], [sym("imm-i"), al_wrap((3 * step))]],
        None,
        None,
        None
    )
    siv = xa_air_blk_insts(b_seed)
    sn = al_len(siv)
    sd0 = xa_air_r19ve_clone_seed(siv, 0, sn, "0", tnt_m, map_put(csm, xnm, [sym("var"), vl0_nm]), None)
    sd1 = xa_air_r19ve_clone_seed(siv, 0, sn, "1", tnt_m, map_put(csm, xnm, [sym("var"), "_r19v_x1"]), None)
    sd2 = xa_air_r19ve_clone_seed(siv, 0, sn, "2", tnt_m, map_put(csm, xnm, [sym("var"), "_r19v_x2"]), None)
    sd3 = xa_air_r19ve_clone_seed(siv, 0, sn, "3", tnt_m, map_put(csm, xnm, [sym("var"), "_r19v_x3"]), None)
    v2 = [sym("vec"), "f64", 2]
    v4 = [sym("vec"), "f64", 4]
    pk_is = [
        xa_air_mk_inst(
            [["_r19v_plo", v2]],
            "v.pack",
            [[sym("imm-type"), v2], tail(sd0).get(sd_v), tail(sd1).get(sd_v)],
            None,
            None,
            None
        ),
        xa_air_mk_inst(
            [["_r19v_phi", v2]],
            "v.pack",
            [[sym("imm-type"), v2], tail(sd2).get(sd_v), tail(sd3).get(sd_v)],
            None,
            None,
            None
        ),
        xa_air_mk_inst(
            [["_r19v_sd", v4]],
            "v.pack",
            [[sym("imm-type"), v4], [sym("var"), "_r19v_plo"], [sym("var"), "_r19v_phi"]],
            None,
            None,
            None
        )
    ]
    in_pre_blk = (al_vec_ref(blks, in_pre) if (in_pre >= 0) else b_seed)
    hin_init_args = xa_air_v_op_arg2(head(xa_air_term_args(xa_air_blk_term(in_pre_blk))))
    vp_r = xa_air_r19ve_hin_vparams(xa_air_blk_params(b_hin), hin_init_args, 0, iv_i, map_put(bmap, sd_v, [sym("var"), "_r19v_sd"]), None, None)
    vb_is = xa_append_fast(
        [xi1, xi2, xi3],
        xa_append_fast(
            head(sd0),
            xa_append_fast(head(sd1), xa_append_fast(head(sd2), xa_append_fast(head(sd3), pk_is)))
        )
    )
    b_vb = xa_air_mk_blk(
        -1,
        "_r19v_bdy",
        None,
        xa_air_list_to_vec(vb_is),
        xa_air_mk_term(
            "jump",
            [
                [
                    sym("blk-ref"),
                    "_r19v_inh",
                    xa_append_fast(nth(2, vp_r), [[sym("imm-i"), iv0], [sym("imm-i"), 0]])
                ]
            ],
            None,
            None
        ),
        None
    )
    vinh_ps = xa_append_fast(nth(0, vp_r), [["_r19v_iv", "i64"], ["_r19v_mk", "i64"]])
    b_vinh = xa_air_mk_blk(
        -1,
        "_r19v_inh",
        vinh_ps,
        [
            xa_air_mk_inst(
                [["_r19v_ic", "b1"]],
                "l.ge",
                [[sym("var"), "_r19v_iv"], [sym("imm-i"), iv_lim]],
                None,
                None,
                None
            )
        ],
        xa_air_mk_term(
            "br",
            [
                [sym("var"), "_r19v_ic"],
                [sym("blk-ref"), "_r19v_ind", [[sym("var"), "_r19v_mk"]]],
                [sym("blk-ref"), "_r19v_inb", None]
            ],
            None,
            None
        ),
        ["loop-header"]
    )
    ib_iv = xa_air_blk_insts(b_ib)
    ib_n = al_wrap((al_len(ib_iv) - 1))
    vbr = xa_air_r19ve_vec_body(ib_iv, 0, ib_n, nth(1, vp_r), None)
    vm2 = tail(vbr)
    vl_op = head(xa_air_opt_subst_ops([cmp_l], vm2, None))
    vr_op = head(xa_air_opt_subst_ops([cmp_r], vm2, None))
    cmp_as = ([vl_op, vr_op] if al_equal(cmp_op, "ogt") else [vr_op, vl_op])
    tail_is = [
        xa_air_mk_inst([["_r19v_gt", v4]], "v.cmpgt", cmp_as, None, None, None),
        xa_air_mk_inst(
            [["_r19v_cm", "i64"]],
            "v.movemask",
            [[sym("imm-type"), v4], [sym("var"), "_r19v_gt"]],
            None,
            None,
            None
        ),
        xa_air_mk_inst(
            [["_r19v_am", "i64"]],
            "l.or",
            [[sym("var"), "_r19v_mk"], [sym("var"), "_r19v_cm"]],
            None,
            None,
            None
        ),
        xa_air_mk_inst(
            [["_r19v_a15", "b1"]],
            "l.eq",
            [[sym("var"), "_r19v_am"], [sym("imm-i"), 15]],
            None,
            None,
            None
        )
    ]
    b_vinb = xa_air_mk_blk(
        -1,
        "_r19v_inb",
        None,
        xa_air_list_to_vec(xa_append_fast(head(vbr), tail_is)),
        xa_air_mk_term(
            "br",
            [
                [sym("var"), "_r19v_a15"],
                [sym("blk-ref"), "_r19v_ind", [[sym("var"), "_r19v_am"]]],
                [sym("blk-ref"), "_r19v_inl", None]
            ],
            None,
            None
        ),
        None
    )
    il_args = xa_air_v_op_arg2(head(xa_air_term_args(xa_air_blk_term(b_il))))
    b_vinl = xa_air_mk_blk(
        -1,
        "_r19v_inl",
        None,
        [
            xa_air_mk_inst(
                [["_r19v_iv1", "i64"]],
                "l.add",
                [[sym("var"), "_r19v_iv"], [sym("imm-i"), iv_step]],
                None,
                None,
                None
            )
        ],
        xa_air_mk_term(
            "jump",
            [
                [
                    sym("blk-ref"),
                    "_r19v_inh",
                    xa_append_fast(
                        xa_air_r19ve_latch_vargs(il_args, 0, iv_i, vm2, None),
                        [[sym("var"), "_r19v_iv1"], [sym("var"), "_r19v_am"]]
                    )
                ]
            ],
            None,
            None
        ),
        None
    )
    p_param = head(xa_air_blk_params(b_post))
    p_rnm = xa_air_v_param_name(p_param)
    p_rty = str(xa_air_v_param_type(p_param))
    ce_i = head(esc_ex)
    cl_i = head(lim_ex)
    ce_op = (tail(esc_ex) if (ce_i is None) else [sym("var"), "_r19v_ce"])
    cl_op = (tail(lim_ex) if (cl_i is None) else [sym("var"), "_r19v_cl"])
    di0 = (
        lambda a0:
            (
                lambda a1:
                    (
                        cons(
                            xa_air_mk_inst(
                                [["_r19v_x3v", "val"]],
                                "l.fix.word",
                                [[sym("var"), "_r19v_x3"]],
                                None,
                                None,
                                [["tag0", True]]
                            ),
                            cons(
                                xa_air_mk_inst(
                                    [["_r19v_x2v", "val"]],
                                    "l.fix.word",
                                    [[sym("var"), "_r19v_x2"]],
                                    None,
                                    None,
                                    [["tag0", True]]
                                ),
                                cons(
                                    xa_air_mk_inst(
                                        [["_r19v_x1v", "val"]],
                                        "l.fix.word",
                                        [[sym("var"), "_r19v_x1"]],
                                        None,
                                        None,
                                        [["tag0", True]]
                                    ),
                                    a1
                                )
                            )
                        )
                        if al_truthy(x_val_p)
                        else a1
                    )
            )((
                    a0
                    if (cl_i is None)
                    else cons(
                        xa_air_mk_inst(
                            [["_r19v_cl", p_rty]],
                            "h.const",
                            xa_air_inst_args(cl_i),
                            xa_air_inst_facts(cl_i),
                            None,
                            None
                        ),
                        a0
                    )
                ))
    )((
            None
            if (ce_i is None)
            else [
                xa_air_mk_inst(
                    [["_r19v_ce", p_rty]],
                    "h.const",
                    xa_air_inst_args(ce_i),
                    xa_air_inst_facts(ce_i),
                    None,
                    None
                )
            ]
        ))
    lr0 = xa_air_r19ve_emit_lane_res(0, "_r19v_mf", p_rty, ce_op, cl_op, di0)
    lr1 = xa_air_r19ve_emit_lane_res(1, "_r19v_mf", p_rty, ce_op, cl_op, tail(lr0))
    lr2 = xa_air_r19ve_emit_lane_res(2, "_r19v_mf", p_rty, ce_op, cl_op, tail(lr1))
    lr3 = xa_air_r19ve_emit_lane_res(3, "_r19v_mf", p_rty, ce_op, cl_op, tail(lr2))
    post_nm = str(xa_air_blk_name(b_post))
    b_vind = xa_air_mk_blk(
        -1,
        "_r19v_ind",
        [["_r19v_mf", "i64"]],
        xa_air_list_to_vec(reverse(tail(lr3))),
        xa_air_mk_term("jump", [[sym("blk-ref"), ("_r19p0_" + post_nm), tail(vh_pvars)]], None, None),
        None
    )
    p0_blks = xa_air_r19ve_build_pl(0, p_blks, post_b, blks, hnm, xnm, p0_nm, p_rnm, tail(ps_out), x_val_p, def_m, inv_m, vl0_nm, vh_p0, head(lr0), ("_r19p1_" + post_nm), "_r19v_tos")
    p1_blks = xa_air_r19ve_build_pl(1, p_blks, post_b, blks, hnm, xnm, p0_nm, p_rnm, tail(ps_out), x_val_p, def_m, inv_m, "_r19v_x1", ("_r19v_x1v" if al_truthy(x_val_p) else "_r19v_x1"), head(lr1), ("_r19p2_" + post_nm), "_r19v_tos")
    p2_blks = xa_air_r19ve_build_pl(2, p_blks, post_b, blks, hnm, xnm, p0_nm, p_rnm, tail(ps_out), x_val_p, def_m, inv_m, "_r19v_x2", ("_r19v_x2v" if al_truthy(x_val_p) else "_r19v_x2"), head(lr2), ("_r19p3_" + post_nm), "_r19v_tos")
    p3_blks = xa_air_r19ve_build_pl(3, p_blks, post_b, blks, hnm, xnm, p0_nm, p_rnm, tail(ps_out), x_val_p, def_m, inv_m, "_r19v_x3", ("_r19v_x3v" if al_truthy(x_val_p) else "_r19v_x3"), head(lr3), "_r19v_hdr", "_r19v_tos")
    bv0 = xa_air_r2_apply_edits(blks, 0, nb, map_put({}, pre_b, b_pre1), None)
    extra = xa_append_fast(
        [b_sel, b_vgrd, b_vpre, b_vh, b_vtos, b_vb, b_vinh, b_vinb, b_vinl, b_vind],
        xa_append_fast(p0_blks, xa_append_fast(p1_blks, xa_append_fast(p2_blks, p3_blks)))
    )
    bv1 = xa_air_opt_licm_vec_append(bv0, 0, al_len(bv0), extra, None)
    return xa_air_opt_lv_avx2_eff(xa_air_opt_rebuild_fn(fn, bv1))

# Structural matcher for R19-1 -> match list (27 elems) or nil.
# local
def xa_air_r19ve_match(fn, blks: list[Any], nb: int):
    vt = xa_air_fn_valtbl(fn)
    bi = xa_air_fn_blkidx(fn)
    pri = xa_air_opt_blks_pri(blks, bi)
    preds_m = nth(0, pri)
    def_m = nth(0, xa_air_r1_scan_blks(blks, 0, nb, {}, {}, {}, {}))
    b0 = blks[0]
    t0 = xa_air_blk_term(b0)
    if (not ((nb >= 8) and
        al_num_eq(xa_list_len(nth(1, pri)), nb) and
        (not (t0 is None)) and
        al_equal(str(xa_air_term_op(t0)), "jump") and
        (xa_air_term_attrs(t0) is None) and
        al_num_eq(xa_list_len(xa_air_term_args(t0)), 1) and
        al_eq(xa_air_v_op_tag(head(xa_air_term_args(t0))), sym("blk-ref")))):
        return None
    else:
        h_out = bi.get(str(xa_air_v_op_arg1(head(xa_air_term_args(t0)))))
        if ((h_out is None) or al_num_eq(h_out, 0)):
            return None
        else:
            b_hout = al_vec_ref(blks, h_out)
            ps_out = xa_air_blk_params(b_hout)
            iv_h = xa_air_blk_insts(b_hout)
            th = xa_air_blk_term(b_hout)
            kh = al_len(iv_h)
            inv_m = xa_air_r19ve_blk_defset(b0, xa_air_r18al_pnames(xa_air_fn_params(fn), {}))
            if (not (al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(b_hout), "loop-header")) and
                pairp(ps_out) and
                pairp(tail(ps_out)) and
                (not (th is None)) and
                al_equal(str(xa_air_term_op(th)), "br") and
                (xa_air_term_attrs(th) is None) and
                al_num_eq(xa_list_len(xa_air_term_args(th)), 3) and
                (al_num_eq(kh, 1) or al_num_eq(kh, 2)))):
                return None
            else:
                p0_nm = xa_air_v_param_name(head(ps_out))
                p0_ty = str(xa_air_v_param_type(head(ps_out)))
                x_val_p = (
                    al_bool(al_num_eq(kh, 2)) and
                    (
                        al_equal(p0_ty, "val") and
                        (
                            al_equal(str(xa_air_inst_op(iv_h[0])), "l.val.bits") and
                            (
                                al_eq(xa_air_v_op_tag(head(xa_air_inst_args(iv_h[0]))), sym("var")) and
                                al_equal(xa_air_v_op_arg1(head(xa_air_inst_args(iv_h[0]))), p0_nm)
                            )
                        )
                    )
                )
                xnm = (xa_air_v_dst_name(head(xa_air_inst_dsts(iv_h[0]))) if al_truthy(x_val_p) else (p0_nm if (al_num_eq(kh, 1) and al_equal(p0_ty, "i64")) else ""))
                ci = al_vec_ref(iv_h, al_wrap((kh - 1)))
                cas = xa_air_inst_args(ci)
                thas = xa_air_term_args(th)
                seed_ref = nth(2, thas)
                exit_ref = nth(1, thas)
                if (not ((al_len(xnm) > 0) and
                    al_equal(str(xa_air_inst_op(ci)), "l.ge") and
                    al_num_eq(xa_list_len(cas), 2) and
                    al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var")) and
                    al_equal(xa_air_v_op_arg1(nth(0, cas)), xnm) and
                    al_eq(xa_air_v_op_tag(nth(1, cas)), sym("var")) and
                    (xa_air_v_op_arg1(nth(1, cas)) in inv_m) and
                    al_eq(xa_air_v_op_tag(nth(0, thas)), sym("var")) and
                    al_equal(xa_air_v_op_arg1(nth(0, thas)), xa_air_v_dst_name(head(xa_air_inst_dsts(ci)))) and
                    (xa_air_v_op_arg2(exit_ref) is None) and
                    (xa_air_v_op_arg2(seed_ref) is None))):
                    return None
                else:
                    return xa_air_r19ve_match_inner(fn, blks, nb, vt, bi, preds_m, def_m, inv_m, h_out, bi.get(str(xa_air_v_op_arg1(seed_ref))), xnm, x_val_p, xa_air_v_op_arg1(nth(1, cas)))

# local
def xa_air_r19ve_match_inner(fn, blks: list[Any], nb: int, vt, bi, preds_m, def_m, inv_m, h_out: int, seed_b, xnm: str, x_val_p, lim_v: str):
    if ((seed_b is None) or (not al_num_eq(xa_list_len(preds_m.get(seed_b)), 1))):
        return None
    else:
        b_seed = al_vec_ref(blks, seed_b)
        siv = xa_air_blk_insts(b_seed)
        ts = xa_air_blk_term(b_seed)
        if (not ((xa_air_blk_params(b_seed) is None) and
            al_truthy(xa_air_r19ve_iv_ok_p(siv, 0, al_len(siv), sym("seed"))) and
            (not (ts is None)) and
            al_equal(str(xa_air_term_op(ts)), "jump") and
            (xa_air_term_attrs(ts) is None))):
            return None
        else:
            tnt_m = xa_air_r19ve_seed_taint(siv, 0, al_len(siv), xnm, inv_m, {}, {})
            nxt0 = bi.get(str(xa_air_v_op_arg1(head(xa_air_term_args(ts)))))
            is_hin0 = (
                xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blks, nxt0)), "loop-header")
                if (not (nxt0 is None))
                else None
            )
            in_pre = (
                -1
                if al_truthy(is_hin0)
                else (nxt0 if ((not (nxt0 is None)) and al_num_eq(xa_list_len(preds_m.get(nxt0)), 1)) else -1)
            )
            h_in = (nxt0 if al_truthy(is_hin0) else ((
                lambda tp:
                    (
                        bi.get(str(xa_air_v_op_arg1(head(xa_air_term_args(tp)))))
                        if ((not (tp is None)) and
                            al_equal(str(xa_air_term_op(tp)), "jump") and
                            (xa_air_term_attrs(tp) is None) and
                            al_truthy(xa_air_r19ve_iv_ok_p(xa_air_blk_insts(al_vec_ref(blks, in_pre)), 0, al_len(xa_air_blk_insts(al_vec_ref(blks, in_pre))), sym("seed"))))
                        else None
                    )
            )(xa_air_blk_term(al_vec_ref(blks, in_pre))) if (in_pre >= 0) else None))
            if ((tnt_m is None) or (h_in is None) or (not al_num_eq(xa_list_len(preds_m.get(h_in)), 2))):
                return None
            else:
                b_hin = al_vec_ref(blks, h_in)
                hps = xa_air_blk_params(b_hin)
                hiv = xa_air_blk_insts(b_hin)
                th = xa_air_blk_term(b_hin)
                iv_i = xa_air_r19ve_hin_iv_idx(hps, 0, -1)
                in_pre_blk = (al_vec_ref(blks, in_pre) if (in_pre >= 0) else b_seed)
                h_inits = xa_air_v_op_arg2(head(xa_air_term_args(xa_air_blk_term(in_pre_blk))))
                iv0_op = (
                    nth(iv_i, h_inits)
                    if ((iv_i >= 0) and al_num_eq(xa_list_len(h_inits), xa_list_len(hps)))
                    else None
                )
                if (not (al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(b_hin), "loop-header")) and
                    (iv_i >= 0) and
                    (xa_list_len(hps) >= 2) and
                    (xa_list_len(hps) <= 7) and
                    (not (iv0_op is None)) and
                    al_eq(xa_air_v_op_tag(iv0_op), sym("imm-i")) and
                    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(iv0_op))) and
                    al_num_eq(al_len(hiv), 1) and
                    al_equal(str(xa_air_inst_op(hiv[0])), "l.ge") and
                    (not (th is None)) and
                    al_equal(str(xa_air_term_op(th)), "br") and
                    (xa_air_term_attrs(th) is None))):
                    return None
                else:
                    iv_nm = xa_air_v_param_name(nth(iv_i, hps))
                    iv0 = xa_air_v_op_arg1(iv0_op)
                    hcas = xa_air_inst_args(hiv[0])
                    htas = xa_air_term_args(th)
                    lim_ex_b = bi.get(str(xa_air_v_op_arg1(nth(1, htas))))
                    in_body = bi.get(str(xa_air_v_op_arg1(nth(2, htas))))
                    if (not (al_eq(xa_air_v_op_tag(nth(0, hcas)), sym("var")) and
                        al_equal(xa_air_v_op_arg1(nth(0, hcas)), iv_nm) and
                        al_eq(xa_air_v_op_tag(nth(1, hcas)), sym("imm-i")) and
                        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, hcas)))) and
                        (xa_air_v_op_arg1(nth(1, hcas)) > iv0) and
                        al_eq(xa_air_v_op_tag(nth(0, htas)), sym("var")) and
                        al_equal(xa_air_v_op_arg1(nth(0, htas)), xa_air_v_dst_name(head(xa_air_inst_dsts(hiv[0])))) and
                        (not (lim_ex_b is None)) and
                        (not (in_body is None)) and
                        al_num_eq(xa_list_len(preds_m.get(lim_ex_b)), 1) and
                        al_num_eq(xa_list_len(preds_m.get(in_body)), 1))):
                        return None
                    else:
                        return xa_air_r19ve_match_body(fn, blks, nb, vt, bi, preds_m, def_m, inv_m, h_out, seed_b, in_pre, h_in, lim_ex_b, in_body, xnm, x_val_p, lim_v, iv_i, iv_nm, iv0, xa_air_v_op_arg1(nth(1, hcas)), h_inits, tnt_m)

# Verify every non-`iv` `h-in` init arg is a `'var` and every `in-pre` inst/init-arg avoids `in-pre`'s own params.
# local
def xa_air_r19ve_all_vars_p(ops) -> bool:
    if (ops is None):
        return True
    elif al_eq(xa_air_v_op_tag(head(ops)), sym("var")):
        return xa_air_r19ve_all_vars_p(tail(ops))
    else:
        return None

# Require every `l.bitcast` inside `in-body` to be strictly a constant `(l.bitcast (type f64) (i K))`
# with ZERO variable operands (never lane-varying or referencing non-dominating scalar `H_in` params!).
# local
def xa_air_r19ve_bitcast_imm_ok_p(iv: list[Any], i: int, n: int) -> bool:
    if (i >= n):
        return True
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        if (al_equal(op, "l.bitcast") and
            (not (al_num_eq(xa_list_len(as_), 2) and
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
                al_equal(str(xa_air_v_op_arg1(nth(0, as_))), "f64") and
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i"))))):
            return None
        else:
            return xa_air_r19ve_bitcast_imm_ok_p(iv, al_wrap((i + 1)), n)

# local
def xa_air_r19ve_inpre_clean_p(blks: list[Any], in_pre: int, h_inits, inv_m, seed_unt_m) -> bool:
    ip_blk = (al_vec_ref(blks, in_pre) if (in_pre >= 0) else None)
    ip_ps = ({} if (ip_blk is None) else xa_air_r18al_pnames(xa_air_blk_params(ip_blk), {}))
    iv = (None if (ip_blk is None) else xa_air_blk_insts(ip_blk))
    return (
        (
            (True if (ip_blk is None) else xa_air_r19ve_unt_ops_ok_p(iv, 0, al_len(iv), inv_m, seed_unt_m))
            if al_truthy(xa_air_r19ve_ops_no_forb_p(h_inits, ip_ps))
            else None
        )
        if al_truthy((True if (ip_blk is None) else xa_air_r19ve_iv_no_forb_p(iv, 0, al_len(iv), ip_ps)))
        else None
    )

# local
def xa_air_r19ve_unt_ops_ok_p(iv: list[Any], i: int, n: int, inv_m, loc_m) -> bool:
    if (i >= n):
        return True
    else:
        ins = al_vec_ref(iv, i)
        dnm = xa_air_v_dst_name(head(xa_air_inst_dsts(ins)))
        if al_truthy(xa_air_r19ve_ops_in_p(xa_air_inst_args(ins), inv_m, loc_m, "")):
            return xa_air_r19ve_unt_ops_ok_p(iv, al_wrap((i + 1)), n, inv_m, map_put(loc_m, dnm, True))
        else:
            return None

# local
def xa_air_r19ve_unt_set(iv: list[Any], i: int, n: int, tnt_m, m):
    if (i >= n):
        return m
    else:
        dnm = xa_air_v_dst_name(head(xa_air_inst_dsts(al_vec_ref(iv, i))))
        return xa_air_r19ve_unt_set(iv, al_wrap((i + 1)), n, tnt_m, (m if (dnm in tnt_m) else map_put(m, dnm, True)))

# local
def xa_air_r19ve_match_body(fn, blks: list[Any], nb: int, vt, bi, preds_m, def_m, inv_m, h_out: int, seed_b: int, in_pre: int, h_in: int, lim_ex_b: int, in_body: int, xnm: str, x_val_p, lim_v: str, iv_i: int, iv_nm: str, iv0: int, iv_lim: int, h_inits, tnt_m):
    b_ib = al_vec_ref(blks, in_body)
    ibv = xa_air_blk_insts(b_ib)
    ibk = al_len(ibv)
    tib = xa_air_blk_term(b_ib)
    if (not ((xa_air_blk_params(b_ib) is None) and
        (ibk >= 2) and
        (ibk <= 24) and
        al_truthy(xa_air_r19ve_iv_ok_p(ibv, 0, al_wrap((ibk - 1)), sym("in"))) and
        al_truthy(xa_air_r19ve_bitcast_imm_ok_p(ibv, 0, al_wrap((ibk - 1)))) and
        (not (tib is None)) and
        al_equal(str(xa_air_term_op(tib)), "br") and
        (xa_air_term_attrs(tib) is None))):
        return None
    else:
        fci = al_vec_ref(ibv, al_wrap((ibk - 1)))
        fcas = xa_air_inst_args(fci)
        fc_ok = (
            al_equal(str(xa_air_inst_op(fci)), "l.fcmp") and
            (
                al_bool(al_num_eq(xa_list_len(fcas), 3)) and
                (
                    al_eq(xa_air_v_op_tag(nth(0, fcas)), sym("imm-sym")) and
                    (
                        (
                            al_equal(str(xa_air_v_op_arg1(nth(0, fcas))), "ogt") or
                            al_equal(str(xa_air_v_op_arg1(nth(0, fcas))), "olt")
                        ) and
                        (
                            al_eq(xa_air_v_op_tag(nth(1, fcas)), sym("var")) and
                            (
                                al_eq(xa_air_v_op_tag(nth(2, fcas)), sym("var")) and
                                (
                                    al_equal(str(xa_air_v_op_type(nth(1, fcas), vt)), "f64") and
                                    (
                                        al_equal(str(xa_air_v_op_type(nth(2, fcas), vt)), "f64") and
                                        (
                                            al_eq(xa_air_v_op_tag(nth(0, xa_air_term_args(tib))), sym("var")) and
                                            al_equal(xa_air_v_op_arg1(nth(0, xa_air_term_args(tib))), xa_air_v_dst_name(head(xa_air_inst_dsts(fci))))
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
        esc_ex_b = (bi.get(str(xa_air_v_op_arg1(nth(1, xa_air_term_args(tib))))) if al_truthy(fc_ok) else None)
        in_latch = (bi.get(str(xa_air_v_op_arg1(nth(2, xa_air_term_args(tib))))) if al_truthy(fc_ok) else None)
        if ((esc_ex_b is None) or
            (in_latch is None) or
            (not al_num_eq(xa_list_len(preds_m.get(esc_ex_b)), 1)) or
            (not al_num_eq(xa_list_len(preds_m.get(in_latch)), 1))):
            return None
        else:
            b_il = al_vec_ref(blks, in_latch)
            ilv = xa_air_blk_insts(b_il)
            til = xa_air_blk_term(b_il)
            il_as = (
                xa_air_v_op_arg2(head(xa_air_term_args(til)))
                if ((xa_air_blk_params(b_il) is None) and
                    al_num_eq(al_len(ilv), 1) and
                    (not (til is None)) and
                    al_equal(str(xa_air_term_op(til)), "jump") and
                    (xa_air_term_attrs(til) is None) and
                    al_equal(str(xa_air_v_op_arg1(head(xa_air_term_args(til)))), str(xa_air_blk_name(al_vec_ref(blks, h_in)))))
                else None
            )
            iv_step = (xa_air_r19ve_next_x_step(nth(iv_i, il_as), iv_nm, None, def_m, {}) if pairp(il_as) else -1)
            t_lex = xa_air_blk_term(al_vec_ref(blks, lim_ex_b))
            post_b = (
                bi.get(str(xa_air_v_op_arg1(head(xa_air_term_args(t_lex)))))
                if ((not (t_lex is None)) and al_equal(str(xa_air_term_op(t_lex)), "jump"))
                else None
            )
            post_nm = ("" if (post_b is None) else str(xa_air_blk_name(al_vec_ref(blks, post_b))))
            lim_ex = (None if (post_b is None) else xa_air_r19ve_const_exit(al_vec_ref(blks, lim_ex_b), post_nm))
            esc_ex = (None if (post_b is None) else xa_air_r19ve_const_exit(al_vec_ref(blks, esc_ex_b), post_nm))
            if ((iv_step <= 0) or
                (iv_step > 65536) or
                (iv0 < -1048576) or
                (iv_lim > 1048576) or
                (lim_ex is None) or
                (esc_ex is None) or
                (not al_num_eq(xa_list_len(xa_air_blk_params(al_vec_ref(blks, post_b))), 1)) or
                (not al_num_eq(xa_list_len(preds_m.get(post_b)), 2))):
                return None
            else:
                hin_loc = xa_air_r18al_pnames(xa_air_blk_params(al_vec_ref(blks, h_in)), {})
                ib_loc = xa_air_r19ve_iv_defset(ibv, 0, al_wrap((ibk - 1)), hin_loc)
                s_inits = xa_air_r19ve_drop_nth(h_inits, 0, iv_i, None)
                s_latch = xa_air_r19ve_drop_nth(il_as, 0, iv_i, None)
                seed_unt = xa_air_r19ve_unt_set(xa_air_blk_insts(al_vec_ref(blks, seed_b)), 0, al_len(xa_air_blk_insts(al_vec_ref(blks, seed_b))), tnt_m, {})
                e0 = (
                    xa_air_r19ve_in_ext_iv(ibv, 0, al_wrap((ibk - 1)), hin_loc, tnt_m, vt, None, None)
                    if (al_truthy(xa_air_r19ve_all_vars_p(s_inits)) and
                        al_truthy(xa_air_r19ve_all_vars_p(s_latch)) and
                        al_truthy(xa_air_r19ve_inpre_clean_p(blks, in_pre, s_inits, inv_m, seed_unt)))
                    else None
                )
                e1 = (
                    None
                    if (e0 is None)
                    else xa_air_r19ve_in_ext_ops([nth(1, fcas), nth(2, fcas)], ib_loc, tnt_m, vt, head(e0), tail(e0))
                )
                e1b = (
                    None
                    if (e1 is None)
                    else xa_air_r19ve_in_ext_ops(s_latch, ib_loc, tnt_m, vt, head(e1), tail(e1))
                )
                e2 = (
                    None
                    if (e1b is None)
                    else xa_air_r19ve_in_ext_ops(s_inits, {}, tnt_m, vt, head(e1b), tail(e1b))
                )
                forb_b = map_put(map_put(map_put(map_put(map_put(map_put(map_put(map_put({}, 0, True), seed_b, True), in_pre, True), h_in, True), in_body, True), in_latch, True), lim_ex_b, True), esc_ex_b, True)
                p_blks = (
                    None
                    if ((e2 is None) or (head(e2) is None))
                    else xa_air_r19ve_post_dag([post_b], blks, bi, h_out, forb_b, {}, None)
                )
                forb_v = xa_air_r19ve_forb_vars(blks, [seed_b, h_in, in_body, in_latch, lim_ex_b, esc_ex_b], (xa_air_r19ve_blk_defset(al_vec_ref(blks, in_pre), {}) if (in_pre >= 0) else {}))
                p0_fix = (
                    True
                    if (not al_truthy(x_val_p))
                    else xa_air_v_has_fact_p(xa_air_v_param_facts(head(xa_air_blk_params(al_vec_ref(blks, h_out)))), "fix")
                )
                step = (
                    xa_air_r19ve_post_step(p_blks, blks, str(xa_air_blk_name(al_vec_ref(blks, h_out))), xnm, x_val_p, def_m, inv_m, 0)
                    if (al_truthy(p0_fix) and
                        pairp(p_blks) and
                        al_truthy(xa_air_r19ve_post_acyc_p(p_blks, blks, bi, h_out, post_b)) and
                        al_truthy(xa_air_r19ve_post_vars_ok_p(p_blks, blks, forb_v)))
                    else -1
                )
                if ((step <= 0) or (step > 65536) or (al_truthy(x_val_p) and (not al_num_eq((step & 7), 0)))):
                    return None
                else:
                    return [
                        0,
                        h_out,
                        seed_b,
                        in_pre,
                        h_in,
                        in_body,
                        in_latch,
                        lim_ex,
                        esc_ex,
                        post_b,
                        p_blks,
                        xnm,
                        x_val_p,
                        lim_v,
                        step,
                        iv_i,
                        iv0,
                        iv_lim,
                        iv_step,
                        str(xa_air_v_op_arg1(nth(0, fcas))),
                        nth(1, fcas),
                        nth(2, fcas),
                        head(e2),
                        tail(e2),
                        tnt_m,
                        def_m,
                        inv_m
                    ]

# local
def xa_air_r19ve_drop_nth(xs, j: int, skip: int, acc):
    if (xs is None):
        return reverse(acc)
    else:
        return xa_air_r19ve_drop_nth(tail(xs), al_wrap((j + 1)), skip, (acc if al_num_eq(j, skip) else cons(head(xs), acc)))

# local
def xa_air_r19ve_forb_vars(blks: list[Any], bs, m):
    if (bs is None):
        return m
    else:
        return xa_air_r19ve_forb_vars(blks, tail(bs), xa_air_r19ve_blk_defset(al_vec_ref(blks, head(bs)), m))

def xa_air_opt_r19_simd_early_exit_fn(fn):
    at = xa_air_fn_attrs(fn)
    blks = xa_air_fn_blocks(fn)
    nb = al_len(blks)
    bi = xa_air_fn_blkidx(fn)
    vt = xa_air_fn_valtbl(fn)
    if ((not al_truthy(xa_air_opt_loop_enabled_p(fn))) or
        (nb < 8) or
        (nb > 48) or
        al_truthy(xa_air_v_has_attr_p(at, "opt-size")) or
        al_truthy(xa_air_v_has_attr_p(at, "wproof-body")) or
        al_truthy(xa_air_v_has_attr_p(at, "ffi-export")) or
        al_truthy(xa_air_opt_lv_avx2_p(fn)) or
        al_truthy(xa_air_opt_has_handler_p(blks, 0, nb)) or
        (not al_truthy(xa_air_opt_bw_pfx_free_m(bi, "_r19"))) or
        (not al_truthy(xa_air_opt_bw_pfx_free_m(vt, "_r19")))):
        return fn
    else:
        m = xa_air_r19ve_match(fn, blks, nb)
        if (m is None):
            return fn
        else:
            out = xa_air_opt_l_cfg_dce(xa_air_r19ve_emit(fn, blks, nb, m))
            if al_truthy(xa_air_opt_loop_fn_ok_p(out)):
                return out
            else:
                return fn

# local
def xa_air_r20_add_nn_build(ks, def_m, m):
    if (ks is None):
        return m
    else:
        r = head(ks)
        ins = def_m.get(r)
        op = ("" if (ins is None) else str(xa_air_inst_op(ins)))
        as_ = (None if (ins is None) else xa_air_inst_args(ins))
        if (al_equal(op, "l.add") and al_num_eq(xa_list_len(as_), 2)):
            a0 = nth(0, as_)
            a1 = nth(1, as_)
            pr = (cons(xa_air_v_op_arg1(a0), xa_air_v_op_arg1(a1)) if (al_eq(xa_air_v_op_tag(a0), sym("var")) and
                al_eq(xa_air_v_op_tag(a1), sym("imm-i")) and
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a1))) and
                (xa_air_v_op_arg1(a1) > 0) and
                (xa_air_v_op_arg1(a1) <= 65536)) else (cons(xa_air_v_op_arg1(a1), xa_air_v_op_arg1(a0)) if (al_eq(xa_air_v_op_tag(a1), sym("var")) and
                al_eq(xa_air_v_op_tag(a0), sym("imm-i")) and
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a0))) and
                (xa_air_v_op_arg1(a0) > 0) and
                (xa_air_v_op_arg1(a0) <= 65536)) else None))
            if (pr is None):
                return xa_air_r20_add_nn_build(tail(ks), def_m, m)
            else:
                k = (head(pr) + (":" + str(tail(pr))))
                prev = m.get(k)
                return xa_air_r20_add_nn_build(tail(ks), def_m, map_put(m, k, cons(r, prev)))
        else:
            return xa_air_r20_add_nn_build(tail(ks), def_m, m)

def xa_air_r20_add_nn_map(nn_m, def_m):
    return xa_air_r20_add_nn_build(map_keys(nn_m), def_m, {})

# local
def xa_air_r20_add_nn_check(rs, b: int, nn_m, idom, nb: int, end_b: int) -> bool:
    if (rs is None):
        return None
    else:
        r = head(rs)
        ub = xa_air_r17sf_dom_ub(nn_m.get(r), b, idom, nb, -1)
        if ((ub >= 0) and
            (ub <= 268435456) and
            (al_wrap((11 + al_wrap((al_wrap((4 * ub)) + 4)))) <= end_b)):
            return True
        else:
            return xa_air_r20_add_nn_check(tail(rs), b, nn_m, idom, nb, end_b)

def xa_air_r20_add_nn_inbounds_p(idx: str, xo: int, b: int, end_b: int, nn_m, add_nn_m, idom, nb: int) -> bool:
    if ((xo <= 11) or (not al_num_eq((al_wrap((xo - 11)) & 3), 0))):
        return None
    else:
        c = (al_wrap((xo - 11)) >> 2)
        rs = add_nn_m.get((idx + (":" + str(c))))
        if (rs is None):
            return None
        else:
            return xa_air_r20_add_nn_check(rs, b, nn_m, idom, nb, end_b)

# local
def xa_air_r20dd_pure_ld_p(op: str) -> bool:
    return (
        al_equal(op, "l.load") or
        (
            al_equal(op, "l.loadx") or
            (
                al_equal(op, "l.val.bits") or
                (
                    al_equal(op, "l.fix.word") or
                    (
                        al_equal(op, "l.add") or
                        (
                            al_equal(op, "l.sub") or
                            (
                                al_equal(op, "l.mul") or
                                (
                                    al_equal(op, "l.sar") or
                                    (
                                        al_equal(op, "l.shl") or
                                        (
                                            al_equal(op, "l.shr") or
                                            (
                                                al_equal(op, "l.lshr") or
                                                (
                                                    al_equal(op, "l.sext") or
                                                    (
                                                        al_equal(op, "l.zext") or
                                                        (
                                                            al_equal(op, "l.trunc") or
                                                            (
                                                                al_equal(op, "l.and") or
                                                                (
                                                                    al_equal(op, "l.or") or
                                                                    (
                                                                        al_equal(op, "l.xor") or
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
                                                                                                        (al_equal(op, "l.ugt") or (al_equal(op, "l.uge") or al_equal(op, "l.select")))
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

# local
def xa_air_r20dd_iv_info(iv: list[Any], i: int, n: int, has_ld, has_st):
    if (i >= n):
        return cons(has_ld, has_st)
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        if (not al_truthy(xa_air_r20dd_pure_ld_p(op))):
            return None
        else:
            return xa_air_r20dd_iv_info(iv, al_wrap((i + 1)), n, (has_ld if al_truthy(has_ld) else (al_equal(op, "l.load") or al_equal(op, "l.loadx"))), (has_st if al_truthy(has_st) else None))

# local
def xa_air_r20dd_has_st_p(iv: list[Any], i: int, n: int) -> bool:
    if (i >= n):
        return None
    else:
        op = str(xa_air_inst_op(al_vec_ref(iv, i)))
        if (al_equal(op, "l.store") or al_equal(op, "l.storex")):
            return True
        else:
            return xa_air_r20dd_has_st_p(iv, al_wrap((i + 1)), n)

# local
def xa_air_r20dd_collect_defs(ps, iv: list[Any], i: int, n: int, m):
    if pairp(ps):
        return xa_air_r20dd_collect_defs(tail(ps), iv, i, n, map_put(m, xa_air_v_param_name(head(ps)), True))
    elif (i >= n):
        return m
    else:
        ds = xa_air_inst_dsts(al_vec_ref(iv, i))
        return xa_air_r20dd_collect_defs(None, iv, al_wrap((i + 1)), n, (map_put(m, xa_air_v_dst_name(head(ds)), True) if pairp(ds) else m))

# local
def xa_air_r20dd_ops_no_def_p(ops, dm) -> bool:
    if (ops is None):
        return True
    else:
        a = head(ops)
        tg = xa_air_v_op_tag(a)
        if (al_eq(tg, sym("var")) and (xa_air_v_op_arg1(a) in dm)):
            return None
        elif al_eq(tg, sym("blk-ref")):
            return xa_air_r20dd_ops_no_def_p(xa_append_fast(xa_air_v_op_arg2(a), tail(ops)), dm)
        elif al_eq(tg, sym("sw-arm")):
            return xa_air_r20dd_ops_no_def_p(cons(nth(2, a), tail(ops)), dm)
        else:
            return xa_air_r20dd_ops_no_def_p(tail(ops), dm)

# True when no `("len-of" v)` fact in `fs` references a variable in `dm`.
# local
def xa_air_r20dd_facts_no_def_p(fs, dm) -> bool:
    if (fs is None):
        return True
    elif (pairp(head(fs)) and
        al_equal(head(head(fs)), "len-of") and
        pairp(tail(head(fs))) and
        (nth(1, head(fs)) in dm)):
        return None
    else:
        return xa_air_r20dd_facts_no_def_p(tail(fs), dm)

# True when no block parameter in `ps` carries a `("len-of" v)` fact referencing `dm`.
# local
def xa_air_r20dd_params_no_def_p(ps, dm) -> bool:
    if (ps is None):
        return True
    elif al_truthy(xa_air_r20dd_facts_no_def_p(xa_air_v_param_facts(head(ps)), dm)):
        return xa_air_r20dd_params_no_def_p(tail(ps), dm)
    else:
        return None

# local
def xa_air_r20dd_iv_no_def_p(iv: list[Any], i: int, n: int, dm) -> bool:
    if (i >= n):
        return True
    else:
        ins = al_vec_ref(iv, i)
        if (al_truthy(xa_air_r20dd_ops_no_def_p(xa_air_inst_args(ins), dm)) and
            al_truthy(xa_air_r20dd_facts_no_def_p(xa_air_inst_facts(ins), dm))):
            return xa_air_r20dd_iv_no_def_p(iv, al_wrap((i + 1)), n, dm)
        else:
            return None

# local
def xa_air_r20dd_defs_local_p(blks: list[Any], b: int, nb: int, d1: int, d2: int, dm) -> bool:
    if (b >= nb):
        return True
    elif (al_num_eq(b, d1) or al_num_eq(b, d2)):
        return xa_air_r20dd_defs_local_p(blks, al_wrap((b + 1)), nb, d1, d2, dm)
    else:
        blk = al_vec_ref(blks, b)
        iv = xa_air_blk_insts(blk)
        tm = xa_air_blk_term(blk)
        if (al_truthy(xa_air_r20dd_params_no_def_p(xa_air_blk_params(blk), dm)) and
            al_truthy(xa_air_r20dd_iv_no_def_p(iv, 0, al_len(iv), dm)) and
            ((tm is None) or al_truthy(xa_air_r20dd_ops_no_def_p(xa_air_term_args(tm), dm)))):
            return xa_air_r20dd_defs_local_p(blks, al_wrap((b + 1)), nb, d1, d2, dm)
        else:
            return None

# Find the unique SSA def of `D` used outside `D` (returning `'none` if 0, var-name str if 1 used ONLY inside
# sole-pred successor `d2` and NOT in `D`'s other branch args, or `'many` if >= 2 or used outside `d2`).
# local
def xa_air_r20dd_ops_ext_def(ops, dm, found):
    if (ops is None):
        return found
    else:
        a = head(ops)
        tg = xa_air_v_op_tag(a)
        if (al_eq(tg, sym("var")) and (xa_air_v_op_arg1(a) in dm)):
            v = xa_air_v_op_arg1(a)
            if al_eq(found, sym("none")):
                return xa_air_r20dd_ops_ext_def(tail(ops), dm, v)
            elif (stringp(found) and al_equal(found, v)):
                return xa_air_r20dd_ops_ext_def(tail(ops), dm, found)
            else:
                return sym("many")
        elif al_eq(tg, sym("blk-ref")):
            return xa_air_r20dd_ops_ext_def(xa_append_fast(xa_air_v_op_arg2(a), tail(ops)), dm, found)
        elif al_eq(tg, sym("sw-arm")):
            return xa_air_r20dd_ops_ext_def(cons(nth(2, a), tail(ops)), dm, found)
        else:
            return xa_air_r20dd_ops_ext_def(tail(ops), dm, found)

# Track any `("len-of" v)` fact referent in `dm` into the unique-external-def lattice (`'none`, var-str, `'many`).
# local
def xa_air_r20dd_facts_ext_def(fs, dm, found):
    if (fs is None):
        return found
    else:
        f = head(fs)
        if (pairp(f) and al_equal(head(f), "len-of") and pairp(tail(f)) and (nth(1, f) in dm)):
            v = nth(1, f)
            if al_eq(found, sym("none")):
                return xa_air_r20dd_facts_ext_def(tail(fs), dm, v)
            elif (stringp(found) and al_equal(found, v)):
                return xa_air_r20dd_facts_ext_def(tail(fs), dm, found)
            else:
                return sym("many")
        else:
            return xa_air_r20dd_facts_ext_def(tail(fs), dm, found)

# local
def xa_air_r20dd_iv_ext_def(iv: list[Any], i: int, n: int, dm, found):
    if (i >= n):
        return found
    else:
        ins = al_vec_ref(iv, i)
        f1 = xa_air_r20dd_ops_ext_def(xa_air_inst_args(ins), dm, found)
        f2 = (
            sym("many")
            if al_eq(f1, sym("many"))
            else xa_air_r20dd_facts_ext_def(xa_air_inst_facts(ins), dm, f1)
        )
        if al_eq(f2, sym("many")):
            return sym("many")
        else:
            return xa_air_r20dd_iv_ext_def(iv, al_wrap((i + 1)), n, dm, f2)

# local
def xa_air_r20dd_blk_ext_def(blk, dm, found):
    iv = xa_air_blk_insts(blk)
    tm = xa_air_blk_term(blk)
    f1 = xa_air_r20dd_iv_ext_def(iv, 0, al_len(iv), dm, found)
    if (al_eq(f1, sym("many")) or (tm is None)):
        return f1
    else:
        return xa_air_r20dd_ops_ext_def(xa_air_term_args(tm), dm, f1)

# local
def xa_air_r20dd_try_d2_param(cand: int, d1: int, blks: list[Any], nb: int, preds_m, it, dm1, other_ref):
    if ((cand is None) or (cand <= 0) or al_num_eq(cand, d1)):
        return None
    else:
        blk = al_vec_ref(blks, cand)
        at = xa_air_blk_attrs(blk)
        ps = preds_m.get(cand)
        if (pairp(ps) and
            (tail(ps) is None) and
            al_num_eq(head(ps), d1) and
            (xa_air_blk_params(blk) is None) and
            (not al_truthy(xa_air_v_has_attr_p(at, "handler"))) and
            (not al_truthy(xa_air_v_has_attr_p(at, "cold"))) and
            (not (str(xa_air_blk_name(blk)) in it)) and
            al_truthy(xa_air_r20dd_defs_local_p(blks, 0, nb, d1, cand, dm1)) and
            al_truthy(xa_air_r20dd_ops_no_def_p(xa_air_v_op_arg2(other_ref), dm1))):
            v = xa_air_r20dd_blk_ext_def(blk, dm1, sym("none"))
            if stringp(v):
                return cons(cand, v)
            else:
                return None
        else:
            return None

# local
def xa_air_r20dd_find_st_preds(ps, d1: int, d2: int, d1nm: str, blks: list[Any], acc):
    if (ps is None):
        return reverse(acc)
    else:
        p = head(ps)
        blk = al_vec_ref(blks, p)
        at = xa_air_blk_attrs(blk)
        tm = xa_air_blk_term(blk)
        tas = (None if (tm is None) else xa_air_term_args(tm))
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
                                                xa_air_r20dd_has_st_p(xa_air_blk_insts(blk), 0, al_len(xa_air_blk_insts(blk)))
                                                if al_equal(str(xa_air_v_op_arg1(head(tas))), d1nm)
                                                else None
                                            )
                                            if al_eq(xa_air_v_op_tag(head(tas)), sym("blk-ref"))
                                            else None
                                        )
                                        if al_num_eq(xa_list_len(tas), 1)
                                        else None
                                    )
                                    if (xa_air_term_attrs(tm) is None)
                                    else None
                                )
                                if al_equal(str(xa_air_term_op(tm)), "jump")
                                else None
                            )
                            if (not (tm is None))
                            else None
                        )
                        if (not al_truthy(xa_air_v_has_attr_p(at, "handler")))
                        else None
                    )
                    if (not al_truthy(xa_air_v_has_attr_p(at, "cold")))
                    else None
                )
                if (not al_num_eq(p, d2))
                else None
            )
            if (not al_num_eq(p, d1))
            else None
        )
        return xa_air_r20dd_find_st_preds(tail(ps), d1, d2, d1nm, blks, (cons(p, acc) if al_truthy(ok) else acc))

# local
def xa_air_r20dd_find_cand(blks: list[Any], b: int, nb: int, bi, preds_m, it):
    if (b >= nb):
        return None
    else:
        blk = al_vec_ref(blks, b)
        at = xa_air_blk_attrs(blk)
        iv = xa_air_blk_insts(blk)
        tm = xa_air_blk_term(blk)
        tas = (None if (tm is None) else xa_air_term_args(tm))
        bnm = str(xa_air_blk_name(blk))
        ps = preds_m.get(b)
        if (not ((b > 0) and
            pairp(ps) and
            pairp(tail(ps)) and
            (xa_list_len(ps) <= 64) and
            (al_len(iv) >= 1) and
            (al_len(iv) <= 8) and
            (not al_truthy(xa_air_v_has_attr_p(at, "handler"))) and
            (not al_truthy(xa_air_v_has_attr_p(at, "cold"))) and
            (not (bnm in it)) and
            (not (tm is None)) and
            al_equal(str(xa_air_term_op(tm)), "br") and
            (xa_air_term_attrs(tm) is None) and
            al_num_eq(xa_list_len(tas), 3) and
            al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) and
            al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref")))):
            return xa_air_r20dd_find_cand(blks, al_wrap((b + 1)), nb, bi, preds_m, it)
        else:
            ii = xa_air_r20dd_iv_info(iv, 0, al_len(iv), None, None)
            if ((ii is None) or (not al_truthy(head(ii)))):
                return xa_air_r20dd_find_cand(blks, al_wrap((b + 1)), nb, bi, preds_m, it)
            else:
                dm1 = xa_air_r20dd_collect_defs(xa_air_blk_params(blk), iv, 0, al_len(iv), {})
                loc0 = xa_air_r20dd_defs_local_p(blks, 0, nb, b, -1, dm1)
                d2p = (
                    None
                    if al_truthy(loc0)
                    else (
                        lambda t1:
                            (
                                lambda t2:
                                    (
                                        lambda diff_p:
                                            (
                                                lambda r1:
                                                    (
                                                        r1
                                                        if (not (r1 is None))
                                                        else (
                                                            xa_air_r20dd_try_d2_param(t2, b, blks, nb, preds_m, it, dm1, nth(1, tas))
                                                            if al_truthy(diff_p)
                                                            else None
                                                        )
                                                    )
                                            )((
                                                    xa_air_r20dd_try_d2_param(t1, b, blks, nb, preds_m, it, dm1, nth(2, tas))
                                                    if al_truthy(diff_p)
                                                    else None
                                                ))
                                    )((
                                            al_bool((not (t1 is None))) and
                                            (al_bool((not (t2 is None))) and al_bool((not al_num_eq(t1, t2))))
                                        ))
                            )(bi.get(str(xa_air_v_op_arg1(nth(2, tas)))))
                    )(bi.get(str(xa_air_v_op_arg1(nth(1, tas)))))
                )
                d2 = (-1 if (d2p is None) else head(d2p))
                vout = ("" if (d2p is None) else tail(d2p))
                loc_ok = (loc0 if al_truthy(loc0) else al_bool((not (d2p is None))))
                sps = (xa_air_r20dd_find_st_preds(ps, b, d2, bnm, blks, None) if al_truthy(loc_ok) else None)
                if (al_truthy(loc_ok) and pairp(sps) and (xa_list_len(sps) <= 48)):
                    return [b, d2, vout, sps]
                else:
                    return xa_air_r20dd_find_cand(blks, al_wrap((b + 1)), nb, bi, preds_m, it)

# local
def xa_air_r20dd_bind_ps(ps, args, sm):
    if ((ps is None) or (args is None)):
        return sm
    else:
        return xa_air_r20dd_bind_ps(tail(ps), tail(args), map_put(sm, xa_air_v_param_name(head(ps)), head(args)))

# local
def xa_air_r20dd_clone_iv(iv: list[Any], i: int, n: int, sm, pfx: str, acc):
    if (i >= n):
        return cons(reverse(acc), sm)
    else:
        ins = al_vec_ref(iv, i)
        ds = xa_air_inst_dsts(ins)
        nargs = xa_air_opt_subst_ops(xa_air_inst_args(ins), sm, None)
        fs = xa_air_inst_facts(ins)
        nfacts = (
            xa_air_opt_subst_facts(fs, sm, None)
            if (pairp(fs) and al_truthy(xa_air_opt_subst_facts_need_p(fs, sm)))
            else fs
        )
        dr = (
            (
                lambda onm:
                    (
                        lambda nnm:
                            cons([[nnm, xa_air_v_dst_type(head(ds))]], map_put(sm, onm, [sym("var"), nnm]))
                    )((pfx + onm))
            )(xa_air_v_dst_name(head(ds)))
            if pairp(ds)
            else cons(ds, sm)
        )
        nins = xa_air_mk_inst(
            head(dr),
            xa_air_inst_op(ins),
            nargs,
            nfacts,
            xa_air_inst_src(ins),
            xa_air_inst_attrs(ins)
        )
        return xa_air_r20dd_clone_iv(iv, al_wrap((i + 1)), n, tail(dr), pfx, cons(nins, acc))

# local
def xa_air_r20dd_rw_br_ref(ref, d2nm: str, vout: str, sm):
    tnm = str(xa_air_v_op_arg1(ref))
    nargs0 = xa_air_opt_subst_ops(xa_air_v_op_arg2(ref), sm, None)
    nargs = (
        (
            lambda vop:
                xa_append_fast(nargs0, [vop])
        )(head(xa_air_opt_subst_ops([[sym("var"), vout]], sm, None)))
        if ((not al_equal(d2nm, "")) and al_equal(tnm, d2nm) and (not al_equal(vout, "")))
        else nargs0
    )
    return [sym("blk-ref"), tnm, nargs]

# local
def xa_air_r20dd_apply_preds(sps, d1: int, d2nm: str, vout: str, blks: list[Any], rd: int, k: int, edits):
    if (sps is None):
        return edits
    else:
        p = head(sps)
        pblk = al_vec_ref(blks, p)
        piv = xa_air_blk_insts(pblk)
        d1blk = al_vec_ref(blks, d1)
        d1iv = xa_air_blk_insts(d1blk)
        d1tm = xa_air_blk_term(d1blk)
        jargs = xa_air_v_op_arg2(head(xa_air_term_args(xa_air_blk_term(pblk))))
        sm0 = xa_air_r20dd_bind_ps(xa_air_blk_params(d1blk), jargs, {})
        pfx = ("_r20d" + (str(rd) + ("x" + (str(k) + "_"))))
        c1 = xa_air_r20dd_clone_iv(d1iv, 0, al_len(d1iv), sm0, pfx, None)
        sm1 = tail(c1)
        d1tas = xa_air_term_args(d1tm)
        nc1 = head(xa_air_opt_subst_ops([nth(0, d1tas)], sm1, None))
        ntm1 = xa_air_mk_term(
            "br",
            [
                nc1,
                xa_air_r20dd_rw_br_ref(nth(1, d1tas), d2nm, vout, sm1),
                xa_air_r20dd_rw_br_ref(nth(2, d1tas), d2nm, vout, sm1)
            ],
            xa_air_term_src(d1tm),
            None
        )
        niv1 = xa_air_list_to_vec(xa_append_fast(reverse(xa_air_opt_gvn_prefix(piv, 0, al_len(piv), None)), head(c1)))
        npblk = xa_air_mk_blk(p, xa_air_blk_name(pblk), xa_air_blk_params(pblk), niv1, ntm1, xa_air_blk_attrs(pblk))
        return xa_air_r20dd_apply_preds(tail(sps), d1, d2nm, vout, blks, rd, al_wrap((k + 1)), map_put(edits, p, npblk))

# local
def xa_air_r20dd_one(fn, rd: int):
    at = xa_air_fn_attrs(fn)
    blks = xa_air_fn_blocks(fn)
    nb = al_len(blks)
    bi = xa_air_fn_blkidx(fn)
    vt = xa_air_fn_valtbl(fn)
    p0 = ("_r20d" + (str(rd) + "x"))
    if ((not al_truthy(xa_air_opt_loop_enabled_p(fn))) or
        (nb < 6) or
        al_truthy(xa_air_v_has_attr_p(at, "opt-size"))):
        return fn
    else:
        preds_m = nth(0, xa_air_opt_blks_pri(blks, bi))
        it = xa_air_dbp_inst_tgts_blks(blks, 0, nb, {})
        hit = xa_air_r20dd_find_cand(blks, 1, nb, bi, preds_m, it)
        if ((hit is None) or
            (not al_truthy(xa_air_opt_bw_pfx_free_m(bi, p0))) or
            (not al_truthy(xa_air_opt_bw_pfx_free_m(vt, p0)))):
            return fn
        else:
            d1 = nth(0, hit)
            d2 = nth(1, hit)
            vout = nth(2, hit)
            sps = nth(3, hit)
            d2nm = (str(xa_air_blk_name(al_vec_ref(blks, d2))) if (d2 >= 0) else "")
            ed0 = xa_air_r20dd_apply_preds(sps, d1, d2nm, vout, blks, rd, 0, {})
            ed1 = (
                ed0
                if (d2 < 0)
                else (
                    lambda d1blk:
                        (
                            lambda d1tm:
                                (
                                    lambda d1tas:
                                        (
                                            lambda ntm1:
                                                (
                                                    lambda nd1:
                                                        (
                                                            lambda d2blk:
                                                                (
                                                                    lambda vpnm:
                                                                        (
                                                                            lambda vty:
                                                                                (
                                                                                    lambda d2ps:
                                                                                        (
                                                                                            lambda d2sm:
                                                                                                (
                                                                                                    lambda nd2:
                                                                                                        map_put(map_put(ed0, d1, nd1), d2, nd2)
                                                                                                )((xa_air_opt_apply_subst_blks(
                                                                                                        xa_air_list_to_vec(
                                                                                                            [
                                                                                                                xa_air_mk_blk(
                                                                                                                    d2,
                                                                                                                    d2nm,
                                                                                                                    d2ps,
                                                                                                                    xa_air_blk_insts(d2blk),
                                                                                                                    xa_air_blk_term(d2blk),
                                                                                                                    xa_air_blk_attrs(d2blk)
                                                                                                                )
                                                                                                            ]
                                                                                                        ),
                                                                                                        0,
                                                                                                        1,
                                                                                                        d2sm,
                                                                                                        None
                                                                                                    ))[0])
                                                                                        )(map_put({}, vout, [sym("var"), vpnm]))
                                                                                )(xa_append_fast(xa_air_blk_params(d2blk), [[vpnm, vty]]))
                                                                        )(xa_air_v_op_type([sym("var"), vout], vt))
                                                                )((p0 + "_p"))
                                                        )(al_vec_ref(blks, d2))
                                                )(xa_air_mk_blk(
                                                        d1,
                                                        xa_air_blk_name(d1blk),
                                                        xa_air_blk_params(d1blk),
                                                        xa_air_blk_insts(d1blk),
                                                        ntm1,
                                                        xa_air_blk_attrs(d1blk)
                                                    ))
                                        )(xa_air_mk_term(
                                                "br",
                                                [
                                                    nth(0, d1tas),
                                                    xa_air_r20dd_rw_br_ref(nth(1, d1tas), d2nm, vout, {}),
                                                    xa_air_r20dd_rw_br_ref(nth(2, d1tas), d2nm, vout, {})
                                                ],
                                                xa_air_term_src(d1tm),
                                                xa_air_term_attrs(d1tm)
                                            ))
                                )(xa_air_term_args(d1tm))
                        )(xa_air_blk_term(d1blk))
                )(al_vec_ref(blks, d1))
            )
            b1 = xa_air_r2_apply_edits(blks, 0, nb, ed1, None)
            out = xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn, b1))
            if al_truthy(xa_air_opt_loop_fn_ok_p(out)):
                return out
            else:
                return fn

# local
def xa_air_r20dd_rounds(fn, rd: int, rem: int):
    if (rem <= 0):
        return fn
    else:
        nfn = xa_air_r20dd_one(fn, rd)
        if al_eq(nfn, fn):
            return fn
        else:
            return xa_air_r20dd_rounds(nfn, al_wrap((rd + 1)), al_wrap((rem - 1)))

def xa_air_opt_r20_dup_disp_fn(fn):
    return xa_air_r20dd_rounds(fn, 0, 3)

# local
def xa_air_r20rf_isect(old, lo: int, hi: int):
    l1 = ((head(old) if (head(old) > lo) else lo) if pairp(old) else lo)
    h1 = ((tail(old) if (tail(old) < hi) else hi) if pairp(old) else hi)
    if (l1 <= h1):
        return cons(l1, h1)
    else:
        return old

# True when any operand in `ops` is a `blk-ref` targeting `bnm` (e.g. `h.catch.enter (blk h)`).
# local
def xa_air_r20rf_ops_has_blk_p(ops, bnm: str) -> bool:
    if (ops is None):
        return None
    elif (al_eq(xa_air_v_op_tag(head(ops)), sym("blk-ref")) and
        al_equal(str(xa_air_v_op_arg1(head(ops))), bnm)):
        return True
    else:
        return xa_air_r20rf_ops_has_blk_p(tail(ops), bnm)

# True when any instruction in `iv` carries an instruction-level branch/unwind edge to `bnm`.
# local
def xa_air_r20rf_inst_has_blk_p(iv: list[Any], i: int, n: int, bnm: str) -> bool:
    if (i >= n):
        return None
    elif al_truthy(xa_air_r20rf_ops_has_blk_p(xa_air_inst_args(al_vec_ref(iv, i)), bnm)):
        return True
    else:
        return xa_air_r20rf_inst_has_blk_p(iv, al_wrap((i + 1)), n, bnm)

def xa_air_r20_rf_edge_rm(b: int, blks: list[Any], bi, preds_m, def_m, vt, out_rm_m, idom):
    idb = idom.get(b)
    rm0 = (out_rm_m.get(idb) if ((b > 0) and (not (idb is None)) and (idb in out_rm_m)) else {})
    ps = preds_m.get(b)
    bblk = (al_vec_ref(blks, b) if (b > 0) else None)
    if (not ((b > 0) and
        pairp(ps) and
        (tail(ps) is None) and
        (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(bblk), "handler"))))):
        return rm0
    else:
        p = head(ps)
        pblk = al_vec_ref(blks, p)
        tm = xa_air_blk_term(pblk)
        tas = (None if (tm is None) else xa_air_term_args(tm))
        if (not ((not (tm is None)) and
            al_equal(str(xa_air_term_op(tm)), "br") and
            al_num_eq(xa_list_len(tas), 3) and
            al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) and
            al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref")))):
            return rm0
        else:
            tb = bi.get(str(xa_air_v_op_arg1(nth(1, tas))))
            fb = bi.get(str(xa_air_v_op_arg1(nth(2, tas))))
            piv = xa_air_blk_insts(pblk)
            if ((tb is None) or
                (fb is None) or
                al_num_eq(tb, fb) or
                ((not al_num_eq(b, tb)) and (not al_num_eq(b, fb))) or
                al_truthy(xa_air_r20rf_inst_has_blk_p(piv, 0, al_len(piv), str(xa_air_blk_name(bblk))))):
                return rm0
            else:
                is_t = al_bool(al_num_eq(b, tb))
                ci = def_m.get(xa_air_v_op_arg1(nth(0, tas)))
                cop = ("" if (ci is None) else str(xa_air_inst_op(ci)))
                cas = (None if (ci is None) else xa_air_inst_args(ci))
                if (not (al_num_eq(xa_list_len(cas), 2) and
                    al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var")) and
                    al_equal(str(xa_air_v_op_type(nth(0, cas), vt)), "i64") and
                    al_eq(xa_air_v_op_tag(nth(1, cas)), sym("imm-i")) and
                    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, cas)))))):
                    return rm0
                else:
                    x = xa_air_v_op_arg1(nth(0, cas))
                    k = xa_air_v_op_arg1(nth(1, cas))
                    old = rm0.get(x)
                    nr = (cons(0, al_wrap((k - 1))) if (al_equal(cop, "l.ult") and al_truthy(is_t) and (k > 0)) else (cons(0, k) if (al_equal(cop, "l.ule") and al_truthy(is_t) and (k >= 0)) else (cons(k, k) if (al_equal(cop, "l.eq") and al_truthy(is_t)) else (None if (not pairp(old)) else (cons(head(old), al_wrap((k - 1))) if (al_equal(cop, "l.lt") and al_truthy(is_t) and (k > head(old))) else (cons(k, tail(old)) if (al_equal(cop, "l.lt") and (not al_truthy(is_t))) else (cons(head(old), k) if (al_equal(cop, "l.le") and al_truthy(is_t)) else (cons(al_wrap((k + 1)), tail(old)) if (al_equal(cop, "l.le") and (not al_truthy(is_t)) and (k < tail(old))) else (cons(k, tail(old)) if (al_equal(cop, "l.ge") and al_truthy(is_t)) else (cons(head(old), al_wrap((k - 1))) if (al_equal(cop, "l.ge") and (not al_truthy(is_t)) and (k > head(old))) else (cons(al_wrap((k + 1)), tail(old)) if (al_equal(cop, "l.gt") and al_truthy(is_t) and (k < tail(old))) else (cons(head(old), k) if (al_equal(cop, "l.gt") and (not al_truthy(is_t))) else None))))))))))))
                    if (nr is None):
                        return rm0
                    else:
                        return map_put(rm0, x, xa_air_r20rf_isect(old, head(nr), tail(nr)))

# Direct AIR-L text wrapper for `xa-air-opt-r16-inl-leaf-pwf-fns` (tags functions `mod-local` and runs full AIR verifier).
def xa_air_r19_inl_pwf_text(txt: str) -> str:
    pr = xa_air_parse_str(txt)
    if (head(pr) is None):
        raise RuntimeError(tail(pr))
    else:
        m = tail(pr)
        fns = xa_air_r7m_tag_ml(xa_air_mod_funcs(m), None)
        out = xa_air_opt_r16_inl_leaf_pwf_fns(fns, xa_air_r3_ptw_twins_map(fns))
        nm = xa_air_mk_mod(xa_air_mod_name(m), xa_air_mod_data(m), out, xa_air_mod_attrs(m))
        vr = xa_air_verify_mod(nm)
        if al_truthy(head(vr)):
            return xa_air_print_mod(nm)
        else:
            raise RuntimeError(xa_air_drv_join_errs(nth(1, vr), ""))

# Fail-closed AIR-L module verifier wrapper for unit tests: returns `"OK"` iff `txt` parses and passes `xa-air-verify-mod`.
def xa_air_r19_verify_text(txt: str) -> str:
    pr = xa_air_parse_str(txt)
    if (head(pr) is None):
        return ("PARSE-ERR:" + str(tail(pr)))
    else:
        vr = xa_air_verify_mod(tail(pr))
        if al_truthy(head(vr)):
            return "OK"
        else:
            return ("VERIFY-ERR:" + xa_air_drv_join_errs(nth(1, vr), ""))

# Division rewrite record `(op t u32-p a_hi d-or-nil names-ok)` for `xa-air-opt-kd-div-rw`: d is the constant
# divisor when interval `rb` is a point, and names-ok is true when none of the multiply-high temporaries
# `_kdu_q_<dn>`, `_kdu_h_<dn>`, `_kdu_p_<dn>` already names a value in `valtbl` (distinct prefixes and the unique
# destination `dn` keep the temporaries of different rewrites apart).
def xa_air_opt_kd_drw(opstr, u32_p, ra, rb, dn, valtbl):
    sdn = str(dn)
    return [
        opstr,
        True,
        u32_p,
        tail(ra),
        (head(rb) if al_num_eq(head(rb), tail(rb)) else None),
        (
            al_bool((not (valtbl is None))) and
            al_bool((not ((("_kdu_q_" + sdn) in valtbl) or
                (("_kdu_h_" + sdn) in valtbl) or
                (("_kdu_p_" + sdn) in valtbl))))
        )
    ]

# Range-aware remainder step for `xa-air-opt-kd-step-inst` (state vec: rng loc fold cmp vbits div mul div-rw): a
# truncating `l.srem`/`l.urem` of a dividend in [0, a_hi] by a divisor in [b_lo >= 1, b_hi] equals the unsigned
# remainder and lies in [0, min(a_hi, b_hi - 1)], so record that interval (folding the floor sign fix) and mark the
# instruction for `xa-air-opt-kd-div-rw` (`xa-air-opt-kd-drw`).
def xa_air_opt_kd_rem_st(st, dn, opstr, ra, rb, valtbl):
    if (pairp(ra) and pairp(rb) and (head(ra) >= 0) and (head(rb) >= 1)):
        bm1 = (tail(rb) - 1)
        rr = cons(0, (tail(ra) if (tail(ra) < bm1) else bm1))
        return [
            map_put(st[0], dn, rr),
            map_put(st[1], dn, rr),
            st[2],
            st[3],
            st[4],
            st[5],
            st[6],
            map_put(st[7], dn, xa_air_opt_kd_drw(opstr, None, ra, rb, dn, valtbl))
        ]
    else:
        return st

# Smallest shift s in [s, 63] whose magic m = ceil(2^(64+s)/d) fits 64 bits and satisfies x' * (m*d - 2^(64+s)) <
# 2^(64+s) (`p` = 2^(64+s)) for x' = (floor(xmax/d) + 1)*d - 1 >= xmax, as `(s . m)`, else nil. Then floor(x*m / 2^(64+s))
# = floor(x/d) for every x in [0, x']: with x = q*d + r and e = m*d - 2^(64+s), x*m / 2^(64+s) = q + (r + x*e / 2^(64+s)) / d
# and r + x*e / 2^(64+s) < d. Using x' (not xmax) matches the leaf C-ABI check `xa-be-leaf-iv-gm-ineq` exactly.
def xa_air_opt_kd_umagic(d, xmax, s: int, p):
    if (s > 63):
        return None
    else:
        m = (al_div(p, d) + (0 if al_num_eq((p % d), 0) else 1))
        e = ((m * d) - p)
        xr = (((al_div(xmax, d) + 1) * d) - 1)
        if (m >= 18446744073709551616):
            return None
        elif ((xr * e) < p):
            return cons(s, m)
        else:
            return xa_air_opt_kd_umagic(d, xmax, al_wrap((s + 1)), (p * 2))

# Rewrite one range-proven division `ins` for `xa-air-opt-kd-rw-insts` from `drw` (`xa-air-opt-kd-drw`). A constant
# non-power-of-two divisor d >= 3 with a bounded magic and free temporary names becomes q = umulh(a, m) [>> s]
# (rem: a - q*d), returned as a reversed instruction list (no add/shift fixup and no sign fix: the dividend is proven
# in [0, a_hi]). Otherwise `l.udiv`/`l.urem` with `nz` (plus `u32` for 32-bit quotient operands), or nil if unchanged.
def xa_air_opt_kd_div_rw(ins, opstr, drw):
    dsts = xa_air_inst_dsts(ins)
    args = xa_air_inst_args(ins)
    src = xa_air_inst_src(ins)
    attrs0 = xa_air_inst_attrs(ins)
    rem_p = (al_equal(opstr, "l.srem") or al_equal(opstr, "l.urem"))
    xmax = nth(3, drw)
    d = nth(4, drw)
    mg = (
        xa_air_opt_kd_umagic(d, xmax, 0, 18446744073709551616)
        if (al_truthy(nth(5, drw)) and
            numberp(d) and
            (not f64p(d)) and
            (d >= 3) and
            (xa_air_opt_u64_pow2_exp(d) < 1) and
            numberp(xmax) and
            (not f64p(xmax)) and
            (xmax >= d))
        else None
    )
    if (numberp(d) and
        (not f64p(d)) and
        (d >= 1) and
        numberp(xmax) and
        (not f64p(xmax)) and
        (xmax >= 0) and
        (xmax < d)):
        return xa_air_mk_inst(
            dsts,
            "l.add",
            [(nth(0, args) if al_truthy(rem_p) else [sym("imm-i"), 0]), [sym("imm-i"), 0]],
            xa_air_inst_facts(ins),
            src,
            None
        )
    elif (not (mg is None)):
        dn = str(xa_air_v_dst_name(head(dsts)))
        a0 = nth(0, args)
        s = head(mg)
        fa = xa_air_opt_attrs_del(xa_air_opt_attrs_del(attrs0, "nz"), "u32")
        qn = (("_kdu_q_" + dn) if al_truthy(rem_p) else None)
        q_dsts = ([[qn, "i64"]] if al_truthy(rem_p) else dsts)
        hn = ("_kdu_h_" + dn)
        qi = (
            [
                xa_air_mk_inst(
                    q_dsts,
                    "l.umulh",
                    [a0, [sym("imm-i"), xa_air_opt_i64_wrap(tail(mg))]],
                    (None if al_truthy(rem_p) else xa_air_inst_facts(ins)),
                    src,
                    (None if al_truthy(rem_p) else fa)
                )
            ]
            if al_num_eq(s, 0)
            else [
                xa_air_mk_inst(
                    q_dsts,
                    "l.shr",
                    [[sym("var"), hn], [sym("imm-i"), s]],
                    (None if al_truthy(rem_p) else xa_air_inst_facts(ins)),
                    src,
                    (None if al_truthy(rem_p) else fa)
                ),
                xa_air_mk_inst(
                    [[hn, "i64"]],
                    "l.umulh",
                    [a0, [sym("imm-i"), xa_air_opt_i64_wrap(tail(mg))]],
                    None,
                    src,
                    None
                )
            ]
        )
        if (not al_truthy(rem_p)):
            return qi
        else:
            pn = ("_kdu_p_" + dn)
            return cons(
                xa_air_mk_inst(dsts, "l.sub", [a0, [sym("var"), pn]], xa_air_inst_facts(ins), src, fa),
                cons(
                    xa_air_mk_inst([[pn, "i64"]], "l.mul", [[sym("var"), qn], [sym("imm-i"), d]], None, src, None),
                    qi
                )
            )
    else:
        u32_p = nth(2, drw)
        has_nz = xa_air_opt_tags_has_p(attrs0, "nz")
        has_u32 = xa_air_opt_tags_has_p(attrs0, "u32")
        if (al_equal(opstr, "l.sdiv") or
            al_equal(opstr, "l.srem") or
            (not al_truthy(has_nz)) or
            (al_truthy(u32_p) and (not al_truthy(has_u32)))):
            a1 = (attrs0 if al_truthy(has_nz) else xa_air_opt_attrs_set(attrs0, "nz", True))
            a2 = (
                xa_air_opt_attrs_set(a1, "u32", True)
                if (al_truthy(u32_p) and (not al_truthy(has_u32)))
                else a1
            )
            return xa_air_mk_inst(
                dsts,
                ("l.urem" if al_truthy(rem_p) else "l.udiv"),
                args,
                xa_air_inst_facts(ins),
                src,
                a2
            )
        else:
            return None

# Count of `op` instructions in function `f` of optimized module `m`, or -1 when optimization failed.
# local
def xa_air_opt_kd_rem_st_n(m, f, op):
    if (m is None):
        return -1
    else:
        return xa_air_opt_loop_st_n(m, f, op)

# True when `xa-air-opt-kd-umagic` finds a magic for (d, xmax) and floor(x*m / 2^(64+s)) = floor(x/d) at each x in xs.
# local
def xa_air_opt_kd_umagic_ok(d, xmax, xs):
    mg = xa_air_opt_kd_umagic(d, xmax, 0, 18446744073709551616)
    return (
        xa_air_opt_kd_umagic_pts(d, tail(mg), xa_air_opt_kb_pow2(al_wrap((64 + head(mg)))), xs)
        if (not (mg is None))
        else None
    )

# True when floor(x*m / p) = floor(x/d) for every x in xs.
# local
def xa_air_opt_kd_umagic_pts(d, m, p, xs):
    return (
        True
        if (xs is None)
        else (
            xa_air_opt_kd_umagic_pts(d, m, p, tail(xs))
            if al_num_eq(al_div((head(xs) * m), p), al_div(head(xs), d))
            else None
        )
    )

# AIR-L self-test for range-proven remainder narrowing and bounded-dividend magic (`xa-air-opt-kd-rem-st`,
# `xa-air-opt-kd-div-rw`): non-negative `l.srem` by a positive variable divisor becomes `l.urem` with its floor sign
# fix folded; constant divisors become a fixup-free `l.umulh` sequence; unbounded or negative-divisor forms stay signed.
def xa_air_opt_kd_rem_selftest():
    src = ("(air-module kr_st\n" + "  (func kr_rem_var ((x i64) (y i64)) -> (i64) (attrs (effects div trap) loop-opt)\n" + "    (block e ((x i64) (y i64)) (= (m i64) (l.and x (i 4095))) (= (b i64) (l.and y (i 255)))\n" + "      (= (d i64) (l.add b (i 1))) (= (r i64) (l.srem m d)) (= (a i64) (l.sar r (i 63)))\n" + "      (= (o i64) (l.add r a)) (ret o)))\n" + "  (func kr_rem_const ((x i64)) -> (i64) (attrs (effects div trap) loop-opt)\n" + "    (block e ((x i64)) (= (m i64) (l.and x (i 4095))) (= (r i64) (l.srem m (i 100)))\n" + "      (= (a i64) (l.sar r (i 63))) (= (k i64) (l.and a (i 100))) (= (o i64) (l.add r k)) (ret o)))\n" + "  (func kr_div_wide ((x i64)) -> (i64) (attrs (effects div trap) loop-opt)\n" + "    (block e ((x i64)) (= (m i64) (l.and x (i 1152921504606846975))) (= (q i64) (l.sdiv m (i 7))) (ret q)))\n" + "  (func kr_rem_signed ((x i64)) -> (i64) (attrs (effects div trap) loop-opt)\n" + "    (block e ((x i64)) (= (r i64) (l.srem x (i 100))) (ret r)))\n" + "  (func kr_rem_negd ((x i64)) -> (i64) (attrs (effects div trap) loop-opt)\n" + "    (block e ((x i64)) (= (m i64) (l.and x (i 4095))) (= (r i64) (l.srem m (i -7))) (ret r)))\n" + "  (func kr_small ((x i64)) -> (i64) (attrs (effects div trap) loop-opt)\n" + "    (block e ((x i64)) (= (m i64) (l.and x (i 63))) (= (r i64) (l.srem m (i 100))) (= (q i64) (l.sdiv m (i 100)))\n" + "      (= (o i64) (l.add r q)) (ret o)))\n" + "  (func kr_name_clash ((x i64) (_kdu_q_r i64)) -> (i64) (attrs (effects div trap) loop-opt)\n" + "    (block e ((x i64) (_kdu_q_r i64)) (= (m i64) (l.and x (i 4095))) (= (r i64) (l.srem m (i 100)))\n" + "      (= (o i64) (l.add r _kdu_q_r)) (ret o))))\n")
    pr = xa_air_parse_str(src)
    if al_truthy(xa_air_err_p(pr)):
        return [("kr-parse: " + str(tail(pr)))]
    else:
        m0 = tail(pr)
        lo = xa_air_opt_l_mod(m0)
        m = (None if al_truthy(xa_air_err_p(lo)) else tail(lo))
        v1 = ([None, None] if (m is None) else xa_air_verify_mod_opts(m, True))
        return xa_air_opt_licm_st_fails(
            [
                xa_air_opt_licm_st_check(al_bool((not (head(v1) is None))), "kr-out-verify"),
                xa_air_opt_licm_st_check(
                    (
                        al_bool(al_num_eq(xa_air_opt_kd_rem_st_n(m, "kr_rem_var", "l.urem"), 1)) and
                        (
                            al_bool(al_num_eq(xa_air_opt_kd_rem_st_n(m, "kr_rem_var", "l.srem"), 0)) and
                            al_bool(al_num_eq(xa_air_opt_kd_rem_st_n(m, "kr_rem_var", "l.sar"), 0))
                        )
                    ),
                    "kr-rem-var-urem-floor-fix-folded"
                ),
                xa_air_opt_licm_st_check(
                    (
                        al_bool(al_num_eq(xa_air_opt_kd_rem_st_n(m, "kr_rem_const", "l.umulh"), 1)) and
                        (
                            al_bool(al_num_eq(xa_air_opt_kd_rem_st_n(m, "kr_rem_const", "l.srem"), 0)) and
                            (
                                al_bool(al_num_eq(xa_air_opt_kd_rem_st_n(m, "kr_rem_const", "l.urem"), 0)) and
                                (
                                    al_bool(al_num_eq(xa_air_opt_kd_rem_st_n(m, "kr_rem_const", "l.mulh"), 0)) and
                                    (
                                        al_bool(al_num_eq(xa_air_opt_kd_rem_st_n(m, "kr_rem_const", "l.sar"), 0)) and
                                        al_bool(al_num_eq(xa_air_opt_kd_rem_st_n(m, "kr_rem_const", "l.shr"), 0))
                                    )
                                )
                            )
                        )
                    ),
                    "kr-rem-const-bounded-magic"
                ),
                xa_air_opt_licm_st_check(
                    (
                        al_bool(al_num_eq(xa_air_opt_kd_rem_st_n(m, "kr_div_wide", "l.umulh"), 1)) and
                        (
                            al_bool(al_num_eq(xa_air_opt_kd_rem_st_n(m, "kr_div_wide", "l.sdiv"), 0)) and
                            (
                                al_bool(al_num_eq(xa_air_opt_kd_rem_st_n(m, "kr_div_wide", "l.udiv"), 0)) and
                                (
                                    al_bool(al_num_eq(xa_air_opt_kd_rem_st_n(m, "kr_div_wide", "l.sub"), 0)) and
                                    al_bool(al_num_eq(xa_air_opt_kd_rem_st_n(m, "kr_div_wide", "l.add"), 0))
                                )
                            )
                        )
                    ),
                    "kr-div-wide-fixup-free-magic"
                ),
                xa_air_opt_licm_st_check(
                    (
                        al_bool(al_num_eq(xa_air_opt_kd_rem_st_n(m, "kr_rem_signed", "l.umulh"), 0)) and
                        al_bool(al_num_eq(xa_air_opt_kd_rem_st_n(m, "kr_rem_signed", "l.urem"), 0))
                    ),
                    "kr-rem-unbounded-stays-signed"
                ),
                xa_air_opt_licm_st_check(
                    (
                        (
                            (
                                (
                                    nth(5, xa_air_opt_kd_drw("l.srem", None, cons(0, 9), cons(100, 100), "r", map_put({}, "x", True)))
                                    if (nth(
                                        5,
                                        xa_air_opt_kd_drw("l.srem", None, cons(0, 9), cons(100, 100), "r", map_put({}, "_kdu_q_r", True))
                                    ) is None)
                                    else None
                                )
                                if (not (xa_air_opt_kd_drw("l.srem", None, cons(0, 9), cons(100, 100), "r", map_put({}, "_kdu_q_r", True)) is None))
                                else None
                            )
                            if (xa_air_opt_kd_rem_st_n(m, "kr_name_clash", "l.shr") >= 1)
                            else None
                        )
                        if al_num_eq(xa_air_opt_kd_rem_st_n(m, "kr_name_clash", "l.srem"), 0)
                        else None
                    ),
                    "kr-temp-name-clash-falls-back"
                ),
                xa_air_opt_licm_st_check(
                    (
                        al_bool(al_num_eq(xa_air_opt_kd_rem_st_n(m, "kr_small", "l.umulh"), 0)) and
                        (
                            al_bool(al_num_eq(xa_air_opt_kd_rem_st_n(m, "kr_small", "l.mulh"), 0)) and
                            (
                                al_bool(al_num_eq(xa_air_opt_kd_rem_st_n(m, "kr_small", "l.srem"), 0)) and
                                (
                                    al_bool(al_num_eq(xa_air_opt_kd_rem_st_n(m, "kr_small", "l.sdiv"), 0)) and
                                    (
                                        al_bool(al_num_eq(xa_air_opt_kd_rem_st_n(m, "kr_small", "l.urem"), 0)) and
                                        al_bool(al_num_eq(xa_air_opt_kd_rem_st_n(m, "kr_small", "l.udiv"), 0))
                                    )
                                )
                            )
                        )
                    ),
                    "kr-dividend-below-divisor-folds"
                ),
                xa_air_opt_licm_st_check(
                    (
                        lambda w63:
                            (
                                (
                                    (
                                        (
                                            (
                                                (
                                                    al_bool((tail(xa_air_opt_kd_umagic(100, w63, 0, 18446744073709551616)) >= 9223372036854775808))
                                                    if al_truthy(xa_air_opt_kd_umagic_ok(3, w63, [0, 2, 3, (w63 - 1), w63]))
                                                    else None
                                                )
                                                if (xa_air_opt_kd_umagic((w63 - 1), w63, 0, 18446744073709551616) is None)
                                                else None
                                            )
                                            if al_truthy(xa_air_opt_kd_umagic_ok(100, w63, [0, 99, 100, (w63 - 1), w63]))
                                            else None
                                        )
                                        if al_truthy(xa_air_opt_kd_umagic_ok(7, 1152921504606846975, [0, 6, 7, 8, 1152921504606846975]))
                                        else None
                                    )
                                    if al_truthy(xa_air_opt_kd_umagic_ok(100, 1023, [0, 99, 100, 101, 1023]))
                                    else None
                                )
                                if al_equal(head(xa_air_opt_kd_umagic(100, 1023, 0, 18446744073709551616)), 0)
                                else None
                            )
                    )(9223372036854775807),
                    "kr-umagic-exact-at-bounds"
                ),
                xa_air_opt_licm_st_check(
                    (
                        al_bool(al_num_eq(xa_air_opt_kd_rem_st_n(m, "kr_rem_negd", "l.umulh"), 0)) and
                        al_bool(al_num_eq(xa_air_opt_kd_rem_st_n(m, "kr_rem_negd", "l.urem"), 0))
                    ),
                    "kr-rem-neg-divisor-stays-signed"
                )
            ],
            None
        )

# Phi-translation helpers for R17-2 `xa-air-r17sf-blks-rpo` (drops stale entries naming rebound target params).
# local
def xa_air_r17sf_edge_args(ops, bnm: str):
    if (ops is None):
        return None
    elif (al_eq(xa_air_v_op_tag(head(ops)), sym("blk-ref")) and
        al_equal(str(xa_air_v_op_arg1(head(ops))), bnm)):
        return xa_air_v_op_arg2(head(ops))
    elif al_eq(xa_air_v_op_tag(head(ops)), sym("sw-arm")):
        return xa_air_r17sf_edge_args(cons(nth(2, head(ops)), tail(ops)), bnm)
    else:
        return xa_air_r17sf_edge_args(tail(ops), bnm)

# local
def xa_air_r17sf_edge_map(ps, args, m):
    if ((ps is None) or (args is None)):
        return m
    else:
        return xa_air_r17sf_edge_map(tail(ps), tail(args), (
            map_put(m, xa_air_v_op_arg1(head(args)), xa_air_v_param_name(head(ps)))
            if al_eq(xa_air_v_op_tag(head(args)), sym("var"))
            else m
        ))

# local
def xa_air_r17sf_xlat_nm(x, em, bps):
    if (not stringp(x)):
        return x
    elif (x in em):
        return em.get(x)
    elif (xa_air_r17sp_find_pidx(bps, x, 0) >= 0):
        return sym("stale")
    else:
        return x

# local
def xa_air_r17sf_bp_p(x, bps) -> bool:
    return (stringp(x) and al_bool((xa_air_r17sp_find_pidx(bps, x, 0) >= 0)))

# local
def xa_air_r17sf_xlat_ents(ents, em, bps, acc):
    if (ents is None):
        return reverse(acc)
    else:
        e = head(ents)
        ev = nth(3, e)
        vv = al_eq(xa_air_v_op_tag(ev), sym("var"))
        vn = (xa_air_v_op_arg1(ev) if al_truthy(vv) else None)
        eb1 = xa_air_r17sf_xlat_nm(nth(0, e), em, bps)
        ei1 = xa_air_r17sf_xlat_nm(nth(1, e), em, bps)
        ev1 = (xa_air_r17sf_xlat_nm(vn, em, bps) if al_truthy(vv) else None)
        ne = [eb1, ei1, nth(2, e), ([sym("var"), ev1] if al_truthy(vv) else ev)]
        a1 = (
            acc
            if (al_eq(eb1, sym("stale")) or al_eq(ei1, sym("stale")) or al_eq(ev1, sym("stale")))
            else cons(ne, acc)
        )
        o_ok = al_bool((not (al_equal(ne, e) or
            al_truthy(xa_air_r17sf_bp_p(nth(0, e), bps)) or
            al_truthy(xa_air_r17sf_bp_p(nth(1, e), bps)) or
            al_truthy(xa_air_r17sf_bp_p(vn, bps)))))
        return xa_air_r17sf_xlat_ents(tail(ents), em, bps, (cons(e, a1) if al_truthy(o_ok) else a1))

# local
def xa_air_r17sf_edge_cnt(ops, bnm: str, k: int) -> int:
    if (ops is None):
        return k
    elif (al_eq(xa_air_v_op_tag(head(ops)), sym("blk-ref")) and
        al_equal(str(xa_air_v_op_arg1(head(ops))), bnm)):
        return xa_air_r17sf_edge_cnt(tail(ops), bnm, al_wrap((k + 1)))
    elif al_eq(xa_air_v_op_tag(head(ops)), sym("sw-arm")):
        return xa_air_r17sf_edge_cnt(cons(nth(2, head(ops)), tail(ops)), bnm, k)
    else:
        return xa_air_r17sf_edge_cnt(tail(ops), bnm, k)

def xa_air_r17sf_pred_ents(p: int, blks: list[Any], bnm: str, bps, out_m):
    pe = out_m.get(p)
    if ((pe is None) or (bps is None)):
        return pe
    else:
        tm = xa_air_blk_term(al_vec_ref(blks, p))
        tas = (None if (tm is None) else xa_air_term_args(tm))
        if (not al_num_eq(xa_air_r17sf_edge_cnt(tas, bnm, 0), 1)):
            return None
        else:
            return xa_air_r17sf_xlat_ents(pe, xa_air_r17sf_edge_map(bps, xa_air_r17sf_edge_args(tas, bnm), {}), bps, None)

# R17-6: Small Constant-Trip-Count (2..4) Counted-Loop Full Unroller (`xa-air-opt-r17-unroll-const-fn`).
# local
def xa_air_r17cu_insts_ok_p(iv: list[Any], i: int, n: int) -> bool:
    if (i >= n):
        return True
    else:
        op = str(xa_air_inst_op(al_vec_ref(iv, i)))
        if (al_equal(op, "call") or
            al_equal(op, "call.u") or
            al_equal(op, "call.clo") or
            al_equal(op, "call.ext") or
            al_equal(op, "call.ext.raw") or
            al_equal(op, "tailcall")):
            return None
        else:
            return xa_air_r17cu_insts_ok_p(iv, al_wrap((i + 1)), n)

# BFS interior loop body `B` from `body-b`, stopping at `hbid` (<= 24 blocks, <= 80 insts, call-free).
# local
def xa_air_r17cu_bfs(wl, blks: list[Any], bi, hbid: int, exit_b: int, bset, nb_in: int, ni: int):
    if (wl is None):
        return [bset, ni]
    else:
        b = head(wl)
        if (al_num_eq(b, hbid) or (b in bset)):
            return xa_air_r17cu_bfs(tail(wl), blks, bi, hbid, exit_b, bset, nb_in, ni)
        elif (al_num_eq(b, 0) or al_num_eq(b, exit_b) or (nb_in >= 24)):
            return None
        else:
            blk = al_vec_ref(blks, b)
            at = xa_air_blk_attrs(blk)
            iv = xa_air_blk_insts(blk)
            n1 = al_wrap((ni + al_len(iv)))
            tm = xa_air_blk_term(blk)
            top = ("" if (tm is None) else str(xa_air_term_op(tm)))
            if ((n1 > 80) or
                al_truthy(xa_air_v_has_attr_p(at, "handler")) or
                al_truthy(xa_air_v_has_attr_p(at, "loop-header")) or
                (not al_truthy(xa_air_r17cu_insts_ok_p(iv, 0, al_len(iv)))) or
                (not (al_equal(top, "jump") or
                    al_equal(top, "br") or
                    al_equal(top, "switch") or
                    al_equal(top, "trap") or
                    al_equal(top, "unreachable")))):
                return None
            else:
                return xa_air_r17cu_bfs(xa_rev_prepend(xa_air_r3db_targs(xa_air_term_args(tm), bi, None), tail(wl)), blks, bi, hbid, exit_b, map_put(bset, b, True), al_wrap((nb_in + 1)), n1)

# Inspect terminator edges of block `b` targeting `hnm`, `body-b`, or `bset`; returns `(list lo lbid largs)` or nil.
# local
def xa_air_r17cu_scan_ops(ops, b: int, in_b, hnm: str, body_b: int, bset, bi, lo, lbid, largs):
    if (ops is None):
        return [lo, lbid, largs]
    else:
        a = head(ops)
        if al_eq(xa_air_v_op_tag(a), sym("sw-arm")):
            return xa_air_r17cu_scan_ops(cons(nth(2, a), tail(ops)), b, in_b, hnm, body_b, bset, bi, lo, lbid, largs)
        elif al_eq(xa_air_v_op_tag(a), sym("blk-ref")):
            tnm = str(xa_air_v_op_arg1(a))
            tid = bi.get(tnm)
            ea = xa_air_v_op_arg2(a)
            if (((not al_truthy(in_b)) and (not (tid is None)) and (tid in bset)) or
                (al_truthy(in_b) and (not (tid is None)) and al_num_eq(tid, body_b))):
                return None
            elif (not al_equal(tnm, hnm)):
                return xa_air_r17cu_scan_ops(tail(ops), b, in_b, hnm, body_b, bset, bi, lo, lbid, largs)
            elif al_truthy(in_b):
                if ((lbid >= 0) or (ea is None)):
                    return None
                else:
                    return xa_air_r17cu_scan_ops(tail(ops), b, in_b, hnm, body_b, bset, bi, lo, b, ea)
            elif (pairp(ea) and
                al_eq(xa_air_v_op_tag(head(ea)), sym("imm-i")) and
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(head(ea)))) and
                (xa_air_v_op_arg1(head(ea)) >= -1048576) and
                (xa_air_v_op_arg1(head(ea)) <= 1048576) and
                ((lo is None) or al_num_eq(lo, xa_air_v_op_arg1(head(ea))))):
                return xa_air_r17cu_scan_ops(tail(ops), b, in_b, hnm, body_b, bset, bi, xa_air_v_op_arg1(head(ea)), lbid, largs)
            else:
                return None
        else:
            return xa_air_r17cu_scan_ops(tail(ops), b, in_b, hnm, body_b, bset, bi, lo, lbid, largs)

# local
def xa_air_r17cu_scan_edges(blks: list[Any], b: int, nb: int, hbid: int, hnm: str, body_b: int, bset, bi, lo, lbid, largs):
    if (b >= nb):
        return [lo, lbid, largs]
    elif al_num_eq(b, hbid):
        return xa_air_r17cu_scan_edges(blks, al_wrap((b + 1)), nb, hbid, hnm, body_b, bset, bi, lo, lbid, largs)
    else:
        tm = xa_air_blk_term(al_vec_ref(blks, b))
        in_b = al_bool((b in bset))
        r = (
            [lo, lbid, largs]
            if (tm is None)
            else xa_air_r17cu_scan_ops(xa_air_term_args(tm), b, in_b, hnm, body_b, bset, bi, lo, lbid, largs)
        )
        if (r is None):
            return None
        else:
            return xa_air_r17cu_scan_edges(blks, al_wrap((b + 1)), nb, hbid, hnm, body_b, bset, bi, nth(0, r), nth(1, r), nth(2, r))

# local
def xa_air_r17cu_add_ps(ps, m):
    if (ps is None):
        return m
    else:
        return xa_air_r17cu_add_ps(tail(ps), map_put(m, xa_air_v_param_name(head(ps)), True))

# local
def xa_air_r17cu_add_ds(ds, m):
    if (ds is None):
        return m
    else:
        return xa_air_r17cu_add_ds(tail(ds), map_put(m, xa_air_v_dst_name(head(ds)), True))

# local
def xa_air_r17cu_add_iv(iv: list[Any], i: int, n: int, m):
    if (i >= n):
        return m
    else:
        return xa_air_r17cu_add_iv(iv, al_wrap((i + 1)), n, xa_air_r17cu_add_ds(xa_air_inst_dsts(al_vec_ref(iv, i)), m))

# local
def xa_air_r17cu_body_defs(blks: list[Any], ks, m):
    if (ks is None):
        return m
    else:
        blk = al_vec_ref(blks, head(ks))
        m1 = xa_air_r17cu_add_ps(xa_air_blk_params(blk), m)
        return xa_air_r17cu_body_defs(blks, tail(ks), xa_air_r17cu_add_iv(xa_air_blk_insts(blk), 0, al_len(xa_air_blk_insts(blk)), m1))

# local
def xa_air_r17cu_ops_free_p(ops, bad_m) -> bool:
    if (ops is None):
        return True
    else:
        a = head(ops)
        tg = xa_air_v_op_tag(a)
        if al_eq(tg, sym("var")):
            if (xa_air_v_op_arg1(a) in bad_m):
                return None
            else:
                return xa_air_r17cu_ops_free_p(tail(ops), bad_m)
        elif al_eq(tg, sym("blk-ref")):
            return xa_air_r17cu_ops_free_p(xa_append_fast(xa_air_v_op_arg2(a), tail(ops)), bad_m)
        elif al_eq(tg, sym("sw-arm")):
            return xa_air_r17cu_ops_free_p(cons(nth(2, a), tail(ops)), bad_m)
        else:
            return xa_air_r17cu_ops_free_p(tail(ops), bad_m)

# local
def xa_air_r17cu_iv_free_p(iv: list[Any], i: int, n: int, bad_m) -> bool:
    if (i >= n):
        return True
    elif al_truthy(xa_air_r17cu_ops_free_p(xa_air_inst_args(al_vec_ref(iv, i)), bad_m)):
        return xa_air_r17cu_iv_free_p(iv, al_wrap((i + 1)), n, bad_m)
    else:
        return None

# local
def xa_air_r17cu_ext_clean_p(blks: list[Any], b: int, nb: int, hbid: int, bset, bad_m) -> bool:
    if (b >= nb):
        return True
    elif (al_num_eq(b, hbid) or (b in bset)):
        return xa_air_r17cu_ext_clean_p(blks, al_wrap((b + 1)), nb, hbid, bset, bad_m)
    else:
        blk = al_vec_ref(blks, b)
        iv = xa_air_blk_insts(blk)
        tm = xa_air_blk_term(blk)
        if (al_truthy(xa_air_r17cu_iv_free_p(iv, 0, al_len(iv), bad_m)) and
            ((tm is None) or al_truthy(xa_air_r17cu_ops_free_p(xa_air_term_args(tm), bad_m)))):
            return xa_air_r17cu_ext_clean_p(blks, al_wrap((b + 1)), nb, hbid, bset, bad_m)
        else:
            return None

# local
def xa_air_r17cu_map_hps(ps, pfx: str, vm):
    if (ps is None):
        return vm
    else:
        nm = xa_air_v_param_name(head(ps))
        return xa_air_r17cu_map_hps(tail(ps), pfx, map_put(vm, nm, [sym("var"), (pfx + nm)]))

# local
def xa_air_r17cu_map_ds(ds, pfx: str, vm):
    if (ds is None):
        return vm
    else:
        nm = xa_air_v_dst_name(head(ds))
        return xa_air_r17cu_map_ds(tail(ds), pfx, map_put(vm, nm, [sym("var"), (pfx + nm)]))

# local
def xa_air_r17cu_map_iv(iv: list[Any], i: int, n: int, pfx: str, vm):
    if (i >= n):
        return vm
    else:
        return xa_air_r17cu_map_iv(iv, al_wrap((i + 1)), n, pfx, xa_air_r17cu_map_ds(xa_air_inst_dsts(al_vec_ref(iv, i)), pfx, vm))

# local
def xa_air_r17cu_map_blks(blks: list[Any], ks, pfx: str, vm, bm):
    if (ks is None):
        return cons(vm, bm)
    else:
        blk = al_vec_ref(blks, head(ks))
        bnm = str(xa_air_blk_name(blk))
        vm2 = xa_air_r17cu_map_iv(xa_air_blk_insts(blk), 0, al_len(xa_air_blk_insts(blk)), pfx, xa_air_r17cu_map_hps(xa_air_blk_params(blk), pfx, vm))
        return xa_air_r17cu_map_blks(blks, tail(ks), pfx, vm2, map_put(bm, bnm, (pfx + bnm)))

# local
def xa_air_r17cu_iter_maps(blks: list[Any], ks, pfx: str, p0: str, iv_val: int, hps_rest, vmap, bmap):
    return xa_air_r17cu_map_blks(blks, ks, pfx, xa_air_r17cu_map_hps(hps_rest, pfx, map_put(vmap, p0, [sym("imm-i"), iv_val])), bmap)

# local
def xa_air_r17cu_ren_ps(ps, pfx: str, vm, acc):
    if (ps is None):
        return reverse(acc)
    else:
        p = head(ps)
        nm = (pfx + xa_air_v_param_name(p))
        ty = nth(1, p)
        np = ([nm, ty, xa_air_opt_subst_facts(nth(2, p), vm, None)] if (xa_list_len(p) >= 3) else [nm, ty])
        return xa_air_r17cu_ren_ps(tail(ps), pfx, vm, cons(np, acc))

# local
def xa_air_r17cu_ren_ds(ds, pfx: str, acc):
    if (ds is None):
        return reverse(acc)
    else:
        d = head(ds)
        return xa_air_r17cu_ren_ds(tail(ds), pfx, cons([(pfx + xa_air_v_dst_name(d)), nth(1, d)], acc))

# local
def xa_air_r17cu_ren_iv(iv: list[Any], i: int, n: int, pfx: str, vm, acc):
    if (i >= n):
        return xa_air_list_to_vec(reverse(acc))
    else:
        s = xa_air_opt_subst_inst(al_vec_ref(iv, i), vm)
        return xa_air_r17cu_ren_iv(iv, al_wrap((i + 1)), n, pfx, vm, cons(
            xa_air_mk_inst(
                xa_air_r17cu_ren_ds(xa_air_inst_dsts(s), pfx, None),
                xa_air_inst_op(s),
                xa_air_inst_args(s),
                xa_air_inst_facts(s),
                xa_air_inst_src(s),
                xa_air_inst_attrs(s)
            ),
            acc
        ))

# local
def xa_air_r17cu_ren_ref(a, bm, hnm: str, next_tgt: str, final_iv):
    tnm = str(xa_air_v_op_arg1(a))
    ea = xa_air_v_op_arg2(a)
    if al_equal(tnm, hnm):
        return [
            sym("blk-ref"),
            next_tgt,
            (tail(ea) if (final_iv is None) else cons([sym("imm-i"), final_iv], tail(ea)))
        ]
    elif (tnm in bm):
        return [sym("blk-ref"), bm.get(tnm), ea]
    else:
        return a

# local
def xa_air_r17cu_ren_ops(ops, bm, hnm: str, next_tgt: str, final_iv, acc):
    if (ops is None):
        return reverse(acc)
    else:
        a = head(ops)
        if al_eq(xa_air_v_op_tag(a), sym("sw-arm")):
            return xa_air_r17cu_ren_ops(tail(ops), bm, hnm, next_tgt, final_iv, cons([sym("sw-arm"), nth(1, a), xa_air_r17cu_ren_ref(nth(2, a), bm, hnm, next_tgt, final_iv)], acc))
        elif al_eq(xa_air_v_op_tag(a), sym("blk-ref")):
            return xa_air_r17cu_ren_ops(tail(ops), bm, hnm, next_tgt, final_iv, cons(xa_air_r17cu_ren_ref(a, bm, hnm, next_tgt, final_iv), acc))
        else:
            return xa_air_r17cu_ren_ops(tail(ops), bm, hnm, next_tgt, final_iv, cons(a, acc))

# local
def xa_air_r17cu_clone_iter(blks: list[Any], ks, body_b: int, hps_rest, pfx: str, vm, bm, hnm: str, next_tgt: str, final_iv, acc):
    if (ks is None):
        return acc
    else:
        b = head(ks)
        blk = al_vec_ref(blks, b)
        bnm = bm.get(str(xa_air_blk_name(blk)))
        ps = xa_air_r17cu_ren_ps((hps_rest if al_num_eq(b, body_b) else xa_air_blk_params(blk)), pfx, vm, None)
        niv = xa_air_r17cu_ren_iv(xa_air_blk_insts(blk), 0, al_len(xa_air_blk_insts(blk)), pfx, vm, None)
        tm0 = xa_air_opt_subst_term(xa_air_blk_term(blk), vm)
        ntm = xa_air_mk_term(
            xa_air_term_op(tm0),
            xa_air_r17cu_ren_ops(xa_air_term_args(tm0), bm, hnm, next_tgt, final_iv, None),
            xa_air_term_src(tm0),
            xa_air_term_attrs(tm0)
        )
        return xa_air_r17cu_clone_iter(blks, tail(ks), body_b, hps_rest, pfx, vm, bm, hnm, next_tgt, final_iv, cons(xa_air_mk_blk(0, bnm, ps, niv, ntm, xa_air_blk_attrs(blk)), acc))

# local
def xa_air_r17cu_clone_all(blks: list[Any], ks, body_b: int, body_nm: str, p0: str, hps_rest, lo: int, step: int, k: int, trip: int, hnm: str, base_pfx: str, acc):
    if (k >= trip):
        return reverse(acc)
    else:
        pfx = (base_pfx + (str(k) + "_"))
        mps = xa_air_r17cu_iter_maps(blks, ks, pfx, p0, al_wrap((lo + al_wrap((k * step)))), hps_rest, {}, {})
        last_p = al_bool(al_num_eq(al_wrap((k + 1)), trip))
        next_tgt = (hnm if al_truthy(last_p) else (base_pfx + (str(al_wrap((k + 1))) + ("_" + body_nm))))
        final_iv = (al_wrap((lo + al_wrap((trip * step)))) if al_truthy(last_p) else None)
        return xa_air_r17cu_clone_all(blks, ks, body_b, body_nm, p0, hps_rest, lo, step, al_wrap((k + 1)), trip, hnm, base_pfx, xa_air_r17cu_clone_iter(blks, ks, body_b, hps_rest, pfx, head(mps), tail(mps), hnm, next_tgt, final_iv, acc))

# local
def xa_air_r17cu_drop_lh(at, acc):
    if (at is None):
        return reverse(acc)
    elif al_equal(str(head(at)), "loop-header"):
        return xa_air_r17cu_drop_lh(tail(at), acc)
    else:
        return xa_air_r17cu_drop_lh(tail(at), cons(head(at), acc))

# local
def xa_air_r17cu_rw_outer(blks: list[Any], b: int, nb: int, hbid: int, hnm: str, bset, exit_ref, b0_nm: str, acc):
    if (b >= nb):
        return reverse(acc)
    else:
        if (b in bset):
            return xa_air_r17cu_rw_outer(blks, al_wrap((b + 1)), nb, hbid, hnm, bset, exit_ref, b0_nm, acc)
        elif al_num_eq(b, hbid):
            blk = al_vec_ref(blks, b)
            return xa_air_r17cu_rw_outer(blks, al_wrap((b + 1)), nb, hbid, hnm, bset, exit_ref, b0_nm, cons(
                xa_air_mk_blk(
                    0,
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    [],
                    xa_air_mk_term("jump", [exit_ref], None, None),
                    xa_air_r17cu_drop_lh(xa_air_blk_attrs(blk), None)
                ),
                acc
            ))
        else:
            blk = al_vec_ref(blks, b)
            tm = xa_air_blk_term(blk)
            ntm = (
                None
                if (tm is None)
                else xa_air_mk_term(
                    xa_air_term_op(tm),
                    xa_air_r17cu_ren_ops(xa_air_term_args(tm), {}, hnm, b0_nm, None, None),
                    xa_air_term_src(tm),
                    xa_air_term_attrs(tm)
                )
            )
            return xa_air_r17cu_rw_outer(blks, al_wrap((b + 1)), nb, hbid, hnm, bset, exit_ref, b0_nm, cons(
                xa_air_mk_blk(
                    0,
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    xa_air_blk_insts(blk),
                    ntm,
                    xa_air_blk_attrs(blk)
                ),
                acc
            ))

# Find first unrollable small constant-trip-count (2..4) loop header in `b..nb-1` and unroll it, or return `fn`.
# local
def xa_air_r17cu_try_blks(fn, blks: list[Any], b: int, nb: int, bi, def_m, uid: int):
    if (b >= nb):
        return fn
    else:
        blk = al_vec_ref(blks, b)
        at = xa_air_blk_attrs(blk)
        hps = xa_air_blk_params(blk)
        hiv = xa_air_blk_insts(blk)
        tm = xa_air_blk_term(blk)
        tas = (None if (tm is None) else xa_air_term_args(tm))
        if (al_num_eq(b, 0) or
            (not al_truthy(xa_air_v_has_attr_p(at, "loop-header"))) or
            al_truthy(xa_air_v_has_attr_p(at, "handler")) or
            al_truthy(xa_air_v_has_attr_p(at, "cold")) or
            (hps is None) or
            (not al_num_eq(al_len(hiv), 1)) or
            (tm is None) or
            (not al_equal(str(xa_air_term_op(tm)), "br")) or
            (not al_num_eq(xa_list_len(tas), 3)) or
            (not al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var"))) or
            (not al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref"))) or
            (not al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref")))):
            return xa_air_r17cu_try_blks(fn, blks, al_wrap((b + 1)), nb, bi, def_m, uid)
        else:
            p0 = xa_air_v_param_name(head(hps))
            p0_ty = str(nth(1, head(hps)))
            cins = hiv[0]
            cop = str(xa_air_inst_op(cins))
            cas = xa_air_inst_args(cins)
            cds = xa_air_inst_dsts(cins)
            cnm = (xa_air_v_dst_name(head(cds)) if pairp(cds) else "")
            is_ge = al_equal(cop, "l.ge")
            is_lt = al_equal(cop, "l.lt")
            cmp_ok = (
                (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            al_bool((xa_air_v_op_arg1(nth(1, cas)) <= 1048576))
                                            if al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, cas))))
                                            else None
                                        )
                                        if al_eq(xa_air_v_op_tag(nth(1, cas)), sym("imm-i"))
                                        else None
                                    )
                                    if al_equal(xa_air_v_op_arg1(nth(0, cas)), p0)
                                    else None
                                )
                                if al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var"))
                                else None
                            )
                            if al_num_eq(xa_list_len(cas), 2)
                            else None
                        )
                        if al_equal(cnm, xa_air_v_op_arg1(nth(0, tas)))
                        else None
                    )
                    if al_truthy((is_ge if al_truthy(is_ge) else is_lt))
                    else None
                )
                if al_equal(p0_ty, "i64")
                else None
            )
            if (not al_truthy(cmp_ok)):
                return xa_air_r17cu_try_blks(fn, blks, al_wrap((b + 1)), nb, bi, def_m, uid)
            else:
                hi = xa_air_v_op_arg1(nth(1, cas))
                hnm = str(xa_air_blk_name(blk))
                exit_ref = (nth(1, tas) if al_truthy(is_ge) else nth(2, tas))
                body_ref = (nth(2, tas) if al_truthy(is_ge) else nth(1, tas))
                exit_b = bi.get(str(xa_air_v_op_arg1(exit_ref)))
                body_b = bi.get(str(xa_air_v_op_arg1(body_ref)))
                ok_t = (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            xa_air_r17cu_ops_free_p([exit_ref], map_put({}, cnm, True))
                                            if (xa_air_blk_params(al_vec_ref(blks, body_b)) is None)
                                            else None
                                        )
                                        if (xa_air_v_op_arg2(body_ref) is None)
                                        else None
                                    )
                                    if (not al_num_eq(exit_b, body_b))
                                    else None
                                )
                                if (not al_num_eq(body_b, b))
                                else None
                            )
                            if (not al_num_eq(exit_b, b))
                            else None
                        )
                        if (not (body_b is None))
                        else None
                    )
                    if (not (exit_b is None))
                    else None
                )
                bf = (xa_air_r17cu_bfs([body_b], blks, bi, b, exit_b, {}, 0, 0) if al_truthy(ok_t) else None)
                if (bf is None):
                    return xa_air_r17cu_try_blks(fn, blks, al_wrap((b + 1)), nb, bi, def_m, uid)
                else:
                    bset = nth(0, bf)
                    er = xa_air_r17cu_scan_edges(blks, 0, nb, b, hnm, body_b, bset, bi, None, -1, None)
                    lo = (None if (er is None) else nth(0, er))
                    lbid = (-1 if (er is None) else nth(1, er))
                    largs = (None if (er is None) else nth(2, er))
                    step = (
                        (
                            lambda sins:
                                (
                                    lambda sop:
                                        (
                                            lambda sas:
                                                (xa_air_v_op_arg1(nth(1, sas)) if (al_equal(sop, "l.add") and
                                                    al_num_eq(xa_list_len(sas), 2) and
                                                    al_eq(xa_air_v_op_tag(nth(0, sas)), sym("var")) and
                                                    al_equal(xa_air_v_op_arg1(nth(0, sas)), p0) and
                                                    al_eq(xa_air_v_op_tag(nth(1, sas)), sym("imm-i")) and
                                                    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, sas))))) else (xa_air_v_op_arg1(nth(0, sas)) if (al_equal(sop, "l.add") and
                                                    al_num_eq(xa_list_len(sas), 2) and
                                                    al_eq(xa_air_v_op_tag(nth(1, sas)), sym("var")) and
                                                    al_equal(xa_air_v_op_arg1(nth(1, sas)), p0) and
                                                    al_eq(xa_air_v_op_tag(nth(0, sas)), sym("imm-i")) and
                                                    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(0, sas))))) else 0))
                                        )((None if (sins is None) else xa_air_inst_args(sins)))
                                )(("" if (sins is None) else str(xa_air_inst_op(sins))))
                        )(def_m.get(xa_air_v_op_arg1(head(largs))))
                        if ((not (lo is None)) and
                            (lbid >= 0) and
                            al_equal(str(xa_air_term_op(xa_air_blk_term(al_vec_ref(blks, lbid)))), "jump") and
                            al_num_eq(xa_list_len(largs), xa_list_len(hps)) and
                            al_eq(xa_air_v_op_tag(head(largs)), sym("var")))
                        else 0
                    )
                    trip = (
                        al_wrap((al_div(al_wrap((al_wrap((hi - lo)) - 1)), step) + 1))
                        if ((step > 0) and (step <= 64) and (lo < hi))
                        else 0
                    )
                    ks = map_keys(bset)
                    bdefs = (
                        xa_air_r17cu_body_defs(blks, ks, map_put({}, cnm, True))
                        if ((trip >= 2) and (trip <= 4))
                        else None
                    )
                    if ((bdefs is None) or
                        (not al_truthy(xa_air_r17cu_ext_clean_p(blks, 0, nb, b, bset, bdefs))) or
                        (not al_truthy(xa_air_r17cu_ext_clean_p(blks, 0, nb, b, {}, map_put({}, cnm, True)))) or
                        (not al_truthy(xa_air_r2u_facts_clean_p(fn, blks, map_put({}, p0, [sym("imm-i"), lo]))))):
                        return xa_air_r17cu_try_blks(fn, blks, al_wrap((b + 1)), nb, bi, def_m, uid)
                    else:
                        body_nm = str(xa_air_blk_name(al_vec_ref(blks, body_b)))
                        base_pfx = xa_air_r17cu_fresh_pfx(("_cu" + str(uid) + "_"), body_nm, bi, xa_air_fn_valtbl(fn), 0)
                        clones = xa_air_r17cu_clone_all(blks, ks, body_b, body_nm, p0, tail(hps), lo, step, 0, trip, hnm, base_pfx, None)
                        outer = xa_air_r17cu_rw_outer(blks, 0, nb, b, hnm, bset, exit_ref, (base_pfx + ("0_" + body_nm)), None)
                        return xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn, xa_air_list_to_vec(xa_append_fast(outer, clones))))

# local
def xa_air_r17cu_fresh_pfx(stem: str, body_nm: str, bi, vt, k: int) -> str:
    pfx = (stem + (str(k) + "_"))
    probe = (pfx + ("0_" + body_nm))
    if ((probe in bi) or (probe in vt)):
        return xa_air_r17cu_fresh_pfx(stem, body_nm, bi, vt, al_wrap((k + 1)))
    else:
        return pfx

# local
def xa_air_r17cu_rounds(fn, rem: int, uid: int):
    if (rem <= 0):
        return fn
    else:
        blks = xa_air_fn_blocks(fn)
        nb = al_len(blks)
        f1 = xa_air_r17cu_try_blks(fn, blks, 1, nb, xa_air_fn_blkidx(fn), nth(0, xa_air_r1_scan_blks(blks, 0, nb, {}, {}, {}, {})), uid)
        if al_eq(f1, fn):
            return fn
        else:
            return xa_air_r17cu_rounds(f1, al_wrap((rem - 1)), al_wrap((uid + 1)))

# Unroll up to 8 small constant-trip-count (`2..4`) counted loops in `fn` (skipped on `opt-size`).
def xa_air_opt_r17_unroll_const_fn(fn):
    if ((not al_truthy(xa_air_opt_loop_enabled_p(fn))) or
        al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "opt-size"))):
        return fn
    else:
        return xa_air_r17cu_rounds(fn, 8, 0)

# Extract the known tagged-fixnum `i64` bit word of `val` operand `op` via `def-m`, or nil.
# local
def xa_air_r17us_fix_word(op, def_m):
    if (not al_eq(xa_air_v_op_tag(op), sym("var"))):
        return None
    else:
        ins = def_m.get(xa_air_v_op_arg1(op))
        iop = ("" if (ins is None) else str(xa_air_inst_op(ins)))
        ias = (None if (ins is None) else xa_air_inst_args(ins))
        if (al_equal(iop, "l.fix.word") and al_num_eq(xa_list_len(ias), 1)):
            return nth(0, ias)
        elif (al_equal(iop, "h.const") and
            al_num_eq(xa_list_len(ias), 1) and
            al_eq(xa_air_v_op_tag(nth(0, ias)), sym("imm-i")) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(0, ias)))) and
            (xa_air_v_op_arg1(nth(0, ias)) >= -1048576) and
            (xa_air_v_op_arg1(nth(0, ias)) <= 1048576)):
            return [sym("imm-i"), al_wrap((xa_air_v_op_arg1(nth(0, ias)) << 3))]
        else:
            return None

# Step 1: hoist untagged `i64` select alongside `val` `(l.select c a b)` and map `(l.val.bits v_sel) -> _r17us_`.
# local
def xa_air_r17us_hoist_iv(iv: list[Any], i: int, n: int, def_m, vt, sel_w, sub_m, acc, chg):
    if (i >= n):
        return [(xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else iv), sel_w, sub_m, chg]
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        ds = xa_air_inst_dsts(ins)
        if (al_equal(op, "l.select") and
            al_num_eq(xa_list_len(as_), 3) and
            pairp(ds) and
            (tail(ds) is None) and
            al_equal(str(nth(1, head(ds))), "val") and
            (xa_air_inst_attrs(ins) is None)):
            wa = xa_air_r17us_fix_word(nth(1, as_), def_m)
            wb = (None if (wa is None) else xa_air_r17us_fix_word(nth(2, as_), def_m))
            dnm = xa_air_v_dst_name(head(ds))
            if ((wb is None) or (dnm in sel_w)):
                return xa_air_r17us_hoist_iv(iv, al_wrap((i + 1)), n, def_m, vt, sel_w, sub_m, cons(ins, acc), chg)
            else:
                wnm = xa_air_opt_loop_fresh_blk("_r17us_", dnm, 0, vt, {})
                wins = xa_air_mk_inst([[wnm, "i64"]], "l.select", [nth(0, as_), wa, wb], None, None, None)
                return xa_air_r17us_hoist_iv(iv, al_wrap((i + 1)), n, def_m, vt, map_put(sel_w, dnm, wnm), sub_m, cons(wins, cons(ins, acc)), True)
        elif (al_equal(op, "l.val.bits") and
            al_num_eq(xa_list_len(as_), 1) and
            pairp(ds) and
            (tail(ds) is None) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            (xa_air_inst_facts(ins) is None) and
            (xa_air_inst_attrs(ins) is None)):
            v = xa_air_v_op_arg1(nth(0, as_))
            fw = ([sym("var"), sel_w.get(v)] if (v in sel_w) else xa_air_r17us_fix_word(nth(0, as_), def_m))
            if (fw is None):
                return xa_air_r17us_hoist_iv(iv, al_wrap((i + 1)), n, def_m, vt, sel_w, sub_m, cons(ins, acc), chg)
            else:
                return xa_air_r17us_hoist_iv(iv, al_wrap((i + 1)), n, def_m, vt, sel_w, map_put(sub_m, xa_air_v_dst_name(head(ds)), fw), acc, True)
        else:
            return xa_air_r17us_hoist_iv(iv, al_wrap((i + 1)), n, def_m, vt, sel_w, sub_m, cons(ins, acc), chg)

# local
def xa_air_r17us_hoist_blks(rpo, blks: list[Any], def_m, vt, sel_w, sub_m, edits, chg):
    if (rpo is None):
        return [xa_air_r2_apply_edits(blks, 0, al_len(blks), edits, None), sub_m, chg]
    else:
        b = head(rpo)
        blk = al_vec_ref(blks, b)
        iv = xa_air_blk_insts(blk)
        r = xa_air_r17us_hoist_iv(iv, 0, al_len(iv), def_m, vt, sel_w, {}, None, None)
        bchg = nth(3, r)
        edits1 = (
            map_put(edits, b, xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                nth(0, r),
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            ))
            if al_truthy(bchg)
            else edits
        )
        sm1 = (
            sub_m
            if al_num_eq(al_len(nth(2, r)), 0)
            else xa_air_r2m_merge_map(map_keys(nth(2, r)), nth(2, r), sub_m)
        )
        return xa_air_r17us_hoist_blks(tail(rpo), blks, def_m, vt, nth(1, r), sm1, edits1, (chg if al_truthy(chg) else bchg))

# Helper: match `(var v)` mapped in `unsc-m` (`v -> (unscaled-var . (lo . hi))`) OR `(imm-i 8*K)`.
# local
def xa_air_r17us_unsc_op(op, unsc_m):
    if (al_eq(xa_air_v_op_tag(op), sym("imm-i")) and
        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(op))) and
        al_num_eq((xa_air_v_op_arg1(op) & 7), 0) and
        (xa_air_v_op_arg1(op) >= -8388608) and
        (xa_air_v_op_arg1(op) <= 8388608)):
        k = (xa_air_v_op_arg1(op) >> 3)
        return [[sym("imm-i"), k], k, k]
    elif (al_eq(xa_air_v_op_tag(op), sym("var")) and (xa_air_v_op_arg1(op) in unsc_m)):
        return unsc_m.get(xa_air_v_op_arg1(op))
    else:
        return None

# Step 2: unscale `shl 3` chains (`l.add 8*D`, `l.gt 8*C`, `l.select 8*K`, `l.sar 3`), CSE duplicate `l.select`,
# and track exact `[lo, hi]` intervals to fold provably-true `l.ge _ -2^31` & `sext(trunc(v)) == v` branches.
# local
def xa_air_r17us_unsc_iv(iv: list[Any], i: int, n: int, vt, unsc_m, rng_m, gt_m, tru_m, sel_m, sub_m, acc, chg):
    if (i >= n):
        return [
            (xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else iv),
            unsc_m,
            rng_m,
            gt_m,
            tru_m,
            sel_m,
            sub_m,
            chg
        ]
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        ds = xa_air_inst_dsts(ins)
        dnm = (xa_air_v_dst_name(head(ds)) if (pairp(ds) and (tail(ds) is None)) else "")
        d64 = (al_bool((not al_equal(dnm, ""))) and al_equal(str(nth(1, head(ds))), "i64"))
        if (al_equal(op, "l.sext") and
            al_num_eq(xa_list_len(as_), 2) and
            al_truthy(d64) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
            al_equal(str(xa_air_v_op_arg1(nth(0, as_))), "i64") and
            al_equal(str(xa_air_v_op_type(nth(1, as_), vt)), "i32")):
            rm1 = map_put(rng_m, dnm, cons(-2147483648, 2147483647))
            rm2 = (
                map_put(rm1, ("sx:" + dnm), rng_m.get(("tr:" + xa_air_v_op_arg1(nth(1, as_)))))
                if (al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
                    (("tr:" + xa_air_v_op_arg1(nth(1, as_))) in rng_m))
                else rm1
            )
            return xa_air_r17us_unsc_iv(iv, al_wrap((i + 1)), n, vt, unsc_m, rm2, gt_m, tru_m, sel_m, sub_m, cons(ins, acc), chg)
        elif (al_equal(op, "l.shl") and
            al_num_eq(xa_list_len(as_), 2) and
            al_truthy(d64) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(1, as_)), 3) and
            (xa_air_v_op_arg1(nth(0, as_)) in rng_m) and
            al_truthy((
                lambda rg:
                    (al_bool((head(rg) >= -1152921504606846976)) and al_bool((tail(rg) <= 1152921504606846975)))
            )(rng_m.get(xa_air_v_op_arg1(nth(0, as_)))))):
            rg = rng_m.get(xa_air_v_op_arg1(nth(0, as_)))
            lo = head(rg)
            hi = tail(rg)
            rm1 = (
                map_put(rng_m, dnm, cons(al_wrap((lo << 3)), al_wrap((hi << 3))))
                if ((lo >= 0) and (hi <= 67108864))
                else rng_m
            )
            return xa_air_r17us_unsc_iv(iv, al_wrap((i + 1)), n, vt, map_put(unsc_m, dnm, [nth(0, as_), lo, hi]), rm1, gt_m, tru_m, sel_m, sub_m, cons(ins, acc), chg)
        elif (al_equal(op, "l.shl") and
            al_num_eq(xa_list_len(as_), 2) and
            al_truthy(d64) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(1, as_)), 6) and
            (xa_air_inst_facts(ins) is None) and
            (xa_air_v_op_arg1(nth(0, as_)) in rng_m) and
            (head(rng_m.get(xa_air_v_op_arg1(nth(0, as_)))) >= -2147483648) and
            (tail(rng_m.get(xa_air_v_op_arg1(nth(0, as_)))) <= 2147483647)):
            s3 = xa_air_opt_loop_fresh_blk("_r17s3_", dnm, 0, vt, {})
            i3 = xa_air_mk_inst([[s3, "i64"]], "l.shl", [nth(0, as_), [sym("imm-i"), 3]], None, None, None)
            v0 = xa_air_v_op_arg1(nth(0, as_))
            rg = rng_m.get(v0)
            lo3 = al_wrap((head(rg) << 3))
            hi3 = al_wrap((tail(rg) << 3))
            return xa_air_r17us_unsc_iv(iv, al_wrap((i + 1)), n, vt, map_put(unsc_m, dnm, [[sym("var"), s3], lo3, hi3]), map_put(rng_m, s3, cons(lo3, hi3)), gt_m, tru_m, sel_m, sub_m, cons(ins, cons(i3, acc)), True)
        elif (al_equal(op, "l.add") and
            al_num_eq(xa_list_len(as_), 2) and
            al_truthy(d64) and
            (xa_air_inst_facts(ins) is None) and
            ((al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
                    (xa_air_v_op_arg1(nth(0, as_)) in unsc_m) and
                    al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i"))) or
                (al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
                    (xa_air_v_op_arg1(nth(1, as_)) in unsc_m) and
                    al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-i"))))):
            v0p = al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var"))
            vnm = xa_air_v_op_arg1((nth(0, as_) if al_truthy(v0p) else nth(1, as_)))
            k8 = xa_air_v_op_arg1((nth(1, as_) if al_truthy(v0p) else nth(0, as_)))
            ui = unsc_m.get(vnm)
            if (al_truthy(xa_air_s3_fixnum_p(k8)) and
                al_num_eq((k8 & 7), 0) and
                (k8 >= -8192) and
                (k8 <= 8192) and
                (nth(1, ui) >= -1099511627776) and
                (nth(2, ui) <= 1099511627776)):
                d = (k8 >> 3)
                lo1 = (nth(1, ui) + d)
                hi1 = (nth(2, ui) + d)
                unm = xa_air_opt_loop_fresh_blk("_r17ua_", dnm, 0, vt, {})
                uins = xa_air_mk_inst([[unm, "i64"]], "l.add", [nth(0, ui), [sym("imm-i"), d]], None, None, None)
                return xa_air_r17us_unsc_iv(iv, al_wrap((i + 1)), n, vt, map_put(unsc_m, dnm, [[sym("var"), unm], lo1, hi1]), map_put(rng_m, unm, cons(lo1, hi1)), gt_m, tru_m, sel_m, sub_m, cons(ins, cons(uins, acc)), True)
            else:
                return xa_air_r17us_unsc_iv(iv, al_wrap((i + 1)), n, vt, unsc_m, rng_m, gt_m, tru_m, sel_m, sub_m, cons(ins, acc), chg)
        elif (al_equal(op, "l.add") and
            al_num_eq(xa_list_len(as_), 2) and
            al_truthy(d64) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            (xa_air_v_op_arg1(nth(0, as_)) in rng_m) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_)))) and
            (xa_air_v_op_arg1(nth(1, as_)) >= -1024) and
            (xa_air_v_op_arg1(nth(1, as_)) <= 1024) and
            al_truthy((
                lambda rg:
                    (al_bool((head(rg) >= -4611686018427387904)) and al_bool((tail(rg) <= 4611686018427387903)))
            )(rng_m.get(xa_air_v_op_arg1(nth(0, as_)))))):
            rg = rng_m.get(xa_air_v_op_arg1(nth(0, as_)))
            d = xa_air_v_op_arg1(nth(1, as_))
            return xa_air_r17us_unsc_iv(iv, al_wrap((i + 1)), n, vt, unsc_m, map_put(rng_m, dnm, cons((head(rg) + d), (tail(rg) + d))), gt_m, tru_m, sel_m, sub_m, cons(ins, acc), chg)
        elif (al_equal(op, "l.gt") and
            al_num_eq(xa_list_len(as_), 2) and
            (not al_equal(dnm, "")) and
            (xa_air_inst_facts(ins) is None) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            al_equal(str(xa_air_v_op_type(nth(0, as_), vt)), "i64") and
            (xa_air_v_op_arg1(nth(0, as_)) in unsc_m) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_)))) and
            al_num_eq((xa_air_v_op_arg1(nth(1, as_)) & 7), 0) and
            (xa_air_v_op_arg1(nth(1, as_)) >= -8388608) and
            (xa_air_v_op_arg1(nth(1, as_)) <= 8388608)):
            vnm = xa_air_v_op_arg1(nth(0, as_))
            ui = unsc_m.get(vnm)
            c = (xa_air_v_op_arg1(nth(1, as_)) >> 3)
            nins = xa_air_mk_inst(ds, "l.gt", [nth(0, ui), [sym("imm-i"), c]], None, xa_air_inst_src(ins), None)
            unm = (xa_air_v_op_arg1(nth(0, ui)) if al_eq(xa_air_v_op_tag(nth(0, ui)), sym("var")) else vnm)
            return xa_air_r17us_unsc_iv(iv, al_wrap((i + 1)), n, vt, unsc_m, rng_m, map_put(map_put(gt_m, dnm, cons(vnm, c)), ("u:" + dnm), cons(unm, c)), tru_m, sel_m, sub_m, cons(nins, acc), True)
        elif (al_equal(op, "l.select") and
            al_num_eq(xa_list_len(as_), 3) and
            al_truthy(d64) and
            (xa_air_inst_facts(ins) is None)):
            ua = xa_air_r17us_unsc_op(nth(1, as_), unsc_m)
            ub = xa_air_r17us_unsc_op(nth(2, as_), unsc_m)
            a_op = (
                sub_m.get(xa_air_v_op_arg1(nth(1, as_)))
                if (al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and (xa_air_v_op_arg1(nth(1, as_)) in sub_m))
                else nth(1, as_)
            )
            b_op = (
                sub_m.get(xa_air_v_op_arg1(nth(2, as_)))
                if (al_eq(xa_air_v_op_tag(nth(2, as_)), sym("var")) and (xa_air_v_op_arg1(nth(2, as_)) in sub_m))
                else nth(2, as_)
            )
            ckey = [nth(0, as_), a_op, b_op]
            if (ckey in sel_m):
                hit = sel_m.get(ckey)
                hn = head(hit)
                hr = tail(hit)
                return xa_air_r17us_unsc_iv(iv, al_wrap((i + 1)), n, vt, unsc_m, (rng_m if (hr is None) else map_put(rng_m, dnm, hr)), gt_m, tru_m, sel_m, map_put(sub_m, dnm, [sym("var"), hn]), acc, True)
            elif ((not (ua is None)) and (not (ub is None))):
                gi = (
                    gt_m.get(xa_air_v_op_arg1(nth(0, as_)))
                    if al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var"))
                    else None
                )
                b_hi = (
                    tail(gi)
                    if ((not (gi is None)) and
                        al_eq(xa_air_v_op_tag(nth(2, as_)), sym("var")) and
                        al_equal(head(gi), xa_air_v_op_arg1(nth(2, as_))) and
                        (tail(gi) < nth(2, ub)))
                    else nth(2, ub)
                )
                lo = (nth(1, ua) if (nth(1, ua) < nth(1, ub)) else nth(1, ub))
                hi = (nth(2, ua) if (nth(2, ua) > b_hi) else b_hi)
                unm = xa_air_opt_loop_fresh_blk("_r17ue_", dnm, 0, vt, {})
                ukey = [nth(0, as_), nth(0, ua), nth(0, ub)]
                uins = xa_air_mk_inst([[unm, "i64"]], "l.select", [nth(0, as_), nth(0, ua), nth(0, ub)], None, None, None)
                return xa_air_r17us_unsc_iv(iv, al_wrap((i + 1)), n, vt, map_put(unsc_m, dnm, [[sym("var"), unm], lo, hi]), map_put(rng_m, unm, cons(lo, hi)), gt_m, tru_m, map_put(sel_m, ukey, cons(unm, cons(lo, hi))), sub_m, cons(ins, cons(uins, acc)), True)
            elif (al_eq(xa_air_v_op_tag(a_op), sym("imm-i")) and
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a_op))) and
                al_eq(xa_air_v_op_tag(b_op), sym("var")) and
                (xa_air_v_op_arg1(b_op) in rng_m)):
                ka = xa_air_v_op_arg1(a_op)
                bn = xa_air_v_op_arg1(b_op)
                br = rng_m.get(bn)
                gi = (
                    gt_m.get(("u:" + xa_air_v_op_arg1(nth(0, as_))))
                    if al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var"))
                    else None
                )
                b_hi = (
                    tail(gi)
                    if ((not (gi is None)) and al_equal(head(gi), bn) and (tail(gi) < tail(br)))
                    else tail(br)
                )
                lo = (ka if (ka < head(br)) else head(br))
                hi = (ka if (ka > b_hi) else b_hi)
                return xa_air_r17us_unsc_iv(iv, al_wrap((i + 1)), n, vt, unsc_m, map_put(rng_m, dnm, cons(lo, hi)), gt_m, tru_m, map_put(sel_m, ckey, cons(dnm, cons(lo, hi))), sub_m, cons(ins, acc), chg)
            else:
                return xa_air_r17us_unsc_iv(iv, al_wrap((i + 1)), n, vt, unsc_m, rng_m, gt_m, tru_m, sel_m, sub_m, cons(ins, acc), chg)
        elif (al_equal(op, "l.sar") and
            al_num_eq(xa_list_len(as_), 2) and
            al_truthy(d64) and
            (xa_air_inst_facts(ins) is None) and
            (xa_air_inst_attrs(ins) is None) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            (xa_air_v_op_arg1(nth(0, as_)) in unsc_m) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(1, as_)), 3)):
            ui = unsc_m.get(xa_air_v_op_arg1(nth(0, as_)))
            return xa_air_r17us_unsc_iv(iv, al_wrap((i + 1)), n, vt, unsc_m, map_put(rng_m, dnm, cons(nth(1, ui), nth(2, ui))), gt_m, tru_m, sel_m, map_put(sub_m, dnm, nth(0, ui)), acc, True)
        elif (al_equal(op, "l.ult") and
            al_num_eq(xa_list_len(as_), 2) and
            (not al_equal(dnm, "")) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            al_equal(str(xa_air_v_op_type(nth(0, as_), vt)), "i64") and
            (xa_air_v_op_arg1(nth(0, as_)) in rng_m) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_)))) and
            (xa_air_v_op_arg1(nth(1, as_)) > 0) and
            al_truthy((
                lambda rg:
                    (al_bool((head(rg) >= 0)) and al_bool((tail(rg) < xa_air_v_op_arg1(nth(1, as_)))))
            )(rng_m.get(xa_air_v_op_arg1(nth(0, as_)))))):
            return xa_air_r17us_unsc_iv(iv, al_wrap((i + 1)), n, vt, unsc_m, rng_m, gt_m, map_put(tru_m, dnm, True), sel_m, sub_m, cons(ins, acc), chg)
        elif (al_equal(op, "l.ge") and
            al_num_eq(xa_list_len(as_), 2) and
            (not al_equal(dnm, "")) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            al_equal(str(xa_air_v_op_type(nth(0, as_), vt)), "i64") and
            (xa_air_v_op_arg1(nth(0, as_)) in rng_m) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(1, as_)), -2147483648) and
            (head(rng_m.get(xa_air_v_op_arg1(nth(0, as_)))) >= -2147483648)):
            return xa_air_r17us_unsc_iv(iv, al_wrap((i + 1)), n, vt, unsc_m, rng_m, gt_m, map_put(tru_m, dnm, True), sel_m, sub_m, cons(ins, acc), chg)
        elif (al_equal(op, "l.trunc") and
            al_num_eq(xa_list_len(as_), 2) and
            (not al_equal(dnm, "")) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
            al_equal(str(xa_air_v_op_arg1(nth(0, as_))), "i32") and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
            al_equal(str(xa_air_v_op_type(nth(1, as_), vt)), "i64") and
            (xa_air_v_op_arg1(nth(1, as_)) in rng_m) and
            (head(rng_m.get(xa_air_v_op_arg1(nth(1, as_)))) >= -2147483648) and
            (tail(rng_m.get(xa_air_v_op_arg1(nth(1, as_)))) <= 2147483647)):
            return xa_air_r17us_unsc_iv(iv, al_wrap((i + 1)), n, vt, unsc_m, map_put(rng_m, ("tr:" + dnm), xa_air_v_op_arg1(nth(1, as_))), gt_m, tru_m, sel_m, sub_m, cons(ins, acc), chg)
        elif (al_equal(op, "l.eq") and
            al_num_eq(xa_list_len(as_), 2) and
            (not al_equal(dnm, "")) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
            al_truthy((
                lambda s0, s1:
                    (
                        (al_bool((not (s0 is None))) and al_equal(s0, xa_air_v_op_arg1(nth(1, as_)))) or
                        (al_bool((not (s1 is None))) and al_equal(s1, xa_air_v_op_arg1(nth(0, as_))))
                    )
            )(rng_m.get(("sx:" + xa_air_v_op_arg1(nth(0, as_)))), rng_m.get(("sx:" + xa_air_v_op_arg1(nth(1, as_))))))):
            return xa_air_r17us_unsc_iv(iv, al_wrap((i + 1)), n, vt, unsc_m, rng_m, gt_m, map_put(tru_m, dnm, True), sel_m, sub_m, cons(ins, acc), chg)
        else:
            return xa_air_r17us_unsc_iv(iv, al_wrap((i + 1)), n, vt, unsc_m, rng_m, gt_m, tru_m, sel_m, sub_m, cons(ins, acc), chg)

# Seed `rng-m` at block `b` from its immediate-dominator's `br (l.ult x:i64 C) b _` edge (`0 <= x <= C - 1`) when `b` has sole pred `sp`.
# local
def xa_air_r17us_seed_br_rng(b: int, sp: int, blks: list[Any], bi, preds_m, def_m, vt, ir):
    ps = preds_m.get(b)
    if (not ((sp >= 0) and pairp(ps) and (tail(ps) is None) and al_num_eq(head(ps), sp))):
        return ir
    else:
        tm = xa_air_blk_term(al_vec_ref(blks, sp))
        tas = (None if (tm is None) else xa_air_term_args(tm))
        if ((tm is None) or
            (not al_equal(str(xa_air_term_op(tm)), "br")) or
            (not al_num_eq(xa_list_len(tas), 3)) or
            (not al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var"))) or
            (not al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref"))) or
            (not al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref")))):
            return ir
        else:
            tb = bi.get(str(xa_air_v_op_arg1(nth(1, tas))))
            fb = bi.get(str(xa_air_v_op_arg1(nth(2, tas))))
            cins = def_m.get(xa_air_v_op_arg1(nth(0, tas)))
            cop = ("" if (cins is None) else str(xa_air_inst_op(cins)))
            cas = (None if (cins is None) else xa_air_inst_args(cins))
            if (al_equal(cop, "l.ult") and
                al_num_eq(xa_list_len(cas), 2) and
                (not (tb is None)) and
                al_num_eq(tb, b) and
                (not al_equal(tb, fb)) and
                al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var")) and
                al_equal(str(xa_air_v_op_type(nth(0, cas), vt)), "i64") and
                al_eq(xa_air_v_op_tag(nth(1, cas)), sym("imm-i")) and
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, cas)))) and
                (xa_air_v_op_arg1(nth(1, cas)) > 0) and
                (xa_air_v_op_arg1(nth(1, cas)) <= 67108864)):
                return map_put(ir, xa_air_v_op_arg1(nth(0, cas)), cons(0, al_wrap((xa_air_v_op_arg1(nth(1, cas)) - 1))))
            else:
                return ir

# local
def xa_air_r17us_unsc_blks(rpo, blks: list[Any], bi, preds_m, idom, def_m, vt, out_u, out_r, out_g, out_t, out_s, sub_m, edits, chg):
    if (rpo is None):
        return [xa_air_r2_apply_edits(blks, 0, al_len(blks), edits, None), sub_m, chg]
    else:
        b = head(rpo)
        blk = al_vec_ref(blks, b)
        iv = xa_air_blk_insts(blk)
        tm = xa_air_blk_term(blk)
        sp = (idom.get(b) if ((b > 0) and (b in idom)) else -1)
        iu = (out_u.get(sp) if ((sp >= 0) and (sp in out_u)) else {})
        ir0 = (out_r.get(sp) if ((sp >= 0) and (sp in out_r)) else {})
        ir = xa_air_r17us_seed_br_rng(b, sp, blks, bi, preds_m, def_m, vt, ir0)
        ig = (out_g.get(sp) if ((sp >= 0) and (sp in out_g)) else {})
        it = (out_t.get(sp) if ((sp >= 0) and (sp in out_t)) else {})
        is_ = (out_s.get(sp) if ((sp >= 0) and (sp in out_s)) else {})
        r = xa_air_r17us_unsc_iv(iv, 0, al_len(iv), vt, iu, ir, ig, it, is_, {}, None, None)
        t_m = nth(4, r)
        tas = (None if (tm is None) else xa_air_term_args(tm))
        fold_br = (
            al_bool((not (tm is None))) and
            (
                al_equal(str(xa_air_term_op(tm)), "br") and
                (
                    al_bool(al_num_eq(xa_list_len(tas), 3)) and
                    (
                        al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")) and
                        al_bool((xa_air_v_op_arg1(nth(0, tas)) in t_m))
                    )
                )
            )
        )
        ntm = (
            xa_air_mk_term("jump", [nth(1, tas)], xa_air_term_src(tm), xa_air_term_attrs(tm))
            if al_truthy(fold_br)
            else tm
        )
        bchg = al_or(nth(7, r), lambda: fold_br)
        edits1 = (
            map_put(edits, b, xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                nth(0, r),
                ntm,
                xa_air_blk_attrs(blk)
            ))
            if al_truthy(bchg)
            else edits
        )
        sm1 = (
            sub_m
            if al_num_eq(al_len(nth(6, r)), 0)
            else xa_air_r2m_merge_map(map_keys(nth(6, r)), nth(6, r), sub_m)
        )
        return xa_air_r17us_unsc_blks(tail(rpo), blks, bi, preds_m, idom, def_m, vt, map_put(out_u, b, nth(1, r)), map_put(out_r, b, nth(2, r)), map_put(out_g, b, nth(3, r)), map_put(out_t, b, t_m), map_put(out_s, b, nth(5, r)), sm1, edits1, (chg if al_truthy(chg) else bchg))

# Apply R17-7 tagged-fixnum `l.select` unboxing + unscaled `i32` range-check elision to `fn`.
def xa_air_opt_r17_untag_select_fn(fn):
    if (not al_truthy(xa_air_opt_loop_enabled_p(fn))):
        return fn
    else:
        blks = xa_air_fn_blocks(fn)
        nb = al_len(blks)
        vt = xa_air_fn_valtbl(fn)
        bi = xa_air_fn_blkidx(fn)
        pri = xa_air_opt_blks_pri(blks, bi)
        rpo = nth(1, pri)
        def_m = nth(0, xa_air_r1_scan_blks(blks, 0, nb, {}, {}, {}, {}))
        r1 = (
            xa_air_r17us_hoist_blks(rpo, blks, def_m, vt, {}, {}, {}, None)
            if al_num_eq(xa_list_len(rpo), nb)
            else None
        )
        f1 = (
            fn
            if ((r1 is None) or (not al_truthy(nth(2, r1))))
            else (
                lambda sm0:
                    (
                        lambda n0:
                            (
                                lambda sm:
                                    (
                                        fn
                                        if ((sm is None) or ((al_len(sm) > 0) and (not al_truthy(xa_air_r2u_facts_clean_p(fn, blks, sm)))))
                                        else (
                                            lambda b2:
                                                xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn, b2))
                                        )((
                                                nth(0, r1)
                                                if al_num_eq(al_len(sm), 0)
                                                else xa_air_opt_apply_subst_blks(nth(0, r1), 0, nb, sm, None)
                                            ))
                                    )
                            )((sm0 if al_num_eq(n0, 0) else xa_air_r2m_flatten(map_keys(sm0), sm0, al_wrap((n0 + 2)), {})))
                    )(al_len(sm0))
            )(nth(1, r1))
        )
        blks2 = xa_air_fn_blocks(f1)
        nb2 = al_len(blks2)
        vt2 = xa_air_fn_valtbl(f1)
        bi2 = xa_air_fn_blkidx(f1)
        pri2 = xa_air_opt_blks_pri(blks2, bi2)
        rpo2 = nth(1, pri2)
        def_m2 = nth(0, xa_air_r1_scan_blks(blks2, 0, nb2, {}, {}, {}, {}))
        r2 = (
            xa_air_r17us_unsc_blks(rpo2, blks2, bi2, nth(0, pri2), nth(2, pri2), def_m2, vt2, {}, {}, {}, {}, {}, {}, {}, None)
            if al_num_eq(xa_list_len(rpo2), nb2)
            else None
        )
        if ((r2 is None) or (not al_truthy(nth(2, r2)))):
            return f1
        else:
            sm0 = nth(1, r2)
            n0 = al_len(sm0)
            sm = (sm0 if al_num_eq(n0, 0) else xa_air_r2m_flatten(map_keys(sm0), sm0, al_wrap((n0 + 2)), {}))
            if ((sm is None) or
                ((al_len(sm) > 0) and (not al_truthy(xa_air_r2u_facts_clean_p(f1, blks2, sm))))):
                return f1
            else:
                b2 = (
                    nth(0, r2)
                    if al_num_eq(al_len(sm), 0)
                    else xa_air_opt_apply_subst_blks(nth(0, r2), 0, nb2, sm, None)
                )
                return xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(f1, b2))

# R17-8: Disjoint-Store Reordering for Cross-Edge STLF (`xa-air-opt-r17-stlf-sink-fn`).
# local
def xa_air_r17ss_hdr_load(iv: list[Any], i: int, n: int):
    if (i >= n):
        return None
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        if (al_equal(op, "l.loadx") and
            al_num_eq(xa_list_len(as_), 5) and
            (xa_air_inst_attrs(ins) is None) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
            al_equal(str(xa_air_v_op_arg1(nth(0, as_))), "i32") and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(3, as_)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(3, as_)), 4) and
            al_eq(xa_air_v_op_tag(nth(4, as_)), sym("imm-i")) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(4, as_))))):
            return [xa_air_v_op_arg1(nth(1, as_)), xa_air_v_op_arg1(nth(2, as_)), xa_air_v_op_arg1(nth(4, as_))]
        elif al_truthy(xa_air_r17sp_pure_op_p(op)):
            return xa_air_r17ss_hdr_load(iv, al_wrap((i + 1)), n)
        else:
            return None

# local
def xa_air_r17ss_find_stx(iv: list[Any], i: int, n: int, base: str, idx: str, off: int, best: int) -> int:
    if (i >= n):
        return best
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        hit = (
            al_equal(op, "l.storex") and
            (
                al_bool(al_num_eq(xa_list_len(as_), 6)) and
                (
                    al_bool((xa_air_inst_attrs(ins) is None)) and
                    (
                        al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
                        (
                            al_equal(str(xa_air_v_op_arg1(nth(0, as_))), "i32") and
                            (
                                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
                                (
                                    al_equal(xa_air_v_op_arg1(nth(1, as_)), base) and
                                    (
                                        al_eq(xa_air_v_op_tag(nth(2, as_)), sym("var")) and
                                        (
                                            al_equal(xa_air_v_op_arg1(nth(2, as_)), idx) and
                                            (
                                                al_eq(xa_air_v_op_tag(nth(3, as_)), sym("imm-i")) and
                                                (
                                                    al_equal(xa_air_v_op_arg1(nth(3, as_)), 4) and
                                                    (
                                                        al_eq(xa_air_v_op_tag(nth(4, as_)), sym("imm-i")) and
                                                        al_equal(xa_air_v_op_arg1(nth(4, as_)), off)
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
        return xa_air_r17ss_find_stx(iv, al_wrap((i + 1)), n, base, idx, off, (i if al_truthy(hit) else best))

# local
def xa_air_r17ss_tail_ok_p(iv: list[Any], i: int, n: int, base: str, idx: str, off: int, def_m, blks: list[Any], nb: int) -> bool:
    if (i >= n):
        return True
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        if al_truthy(xa_air_r17sp_pure_op_p(op)):
            return xa_air_r17ss_tail_ok_p(iv, al_wrap((i + 1)), n, base, idx, off, def_m, blks, nb)
        elif (al_equal(op, "l.store") and
            al_num_eq(xa_list_len(as_), 4) and
            (xa_air_inst_attrs(ins) is None) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
            al_equal(str(xa_air_v_op_arg1(nth(0, as_))), "i32") and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(1, as_)), base) and
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(2, as_)))) and
            al_truthy(xa_air_r17sp_stride_disj_p(idx, off, xa_air_v_op_arg1(nth(2, as_)), def_m, blks, nb))):
            return xa_air_r17ss_tail_ok_p(iv, al_wrap((i + 1)), n, base, idx, off, def_m, blks, nb)
        else:
            return None

# local
def xa_air_r17ss_move_end(iv: list[Any], i: int, n: int, k: int, acc):
    if (i >= n):
        return xa_air_list_to_vec(reverse(cons(al_vec_ref(iv, k), acc)))
    else:
        return xa_air_r17ss_move_end(iv, al_wrap((i + 1)), n, k, (acc if al_num_eq(i, k) else cons(al_vec_ref(iv, i), acc)))

# local
def xa_air_r17ss_scan_blks(blks: list[Any], b: int, nb: int, bi, def_m, acc, chg):
    if (b >= nb):
        return cons((xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else blks), chg)
    else:
        blk = al_vec_ref(blks, b)
        at = xa_air_blk_attrs(blk)
        tm = xa_air_blk_term(blk)
        tas = (None if (tm is None) else xa_air_term_args(tm))
        nblk = (
            blk
            if (al_truthy(xa_air_v_has_attr_p(at, "cold")) or
                (tm is None) or
                (not al_equal(str(xa_air_term_op(tm)), "jump")) or
                (not al_num_eq(xa_list_len(tas), 1)) or
                (not al_eq(xa_air_v_op_tag(head(tas)), sym("blk-ref"))))
            else (
                lambda ti:
                    (
                        lambda targs:
                            (
                                lambda hblk:
                                    (
                                        lambda hl:
                                            (
                                                lambda pk:
                                                    (
                                                        lambda aop:
                                                            (
                                                                blk
                                                                if ((aop is None) or (not al_eq(xa_air_v_op_tag(aop), sym("var"))))
                                                                else (
                                                                    lambda iv:
                                                                        (
                                                                            lambda ni:
                                                                                (
                                                                                    lambda base:
                                                                                        (
                                                                                            lambda idx:
                                                                                                (
                                                                                                    lambda off:
                                                                                                        (
                                                                                                            lambda k:
                                                                                                                (
                                                                                                                    xa_air_mk_blk(
                                                                                                                        b,
                                                                                                                        xa_air_blk_name(blk),
                                                                                                                        xa_air_blk_params(blk),
                                                                                                                        xa_air_r17ss_move_end(iv, 0, ni, k, None),
                                                                                                                        tm,
                                                                                                                        at
                                                                                                                    )
                                                                                                                    if ((k >= 0) and
                                                                                                                        (k < al_wrap((ni - 1))) and
                                                                                                                        al_truthy(xa_air_r17ss_tail_ok_p(iv, al_wrap((k + 1)), ni, base, idx, off, def_m, blks, nb)))
                                                                                                                    else blk
                                                                                                                )
                                                                                                        )(xa_air_r17ss_find_stx(iv, 0, ni, base, idx, off, -1))
                                                                                                )(nth(2, hl))
                                                                                        )(xa_air_v_op_arg1(aop))
                                                                                )(nth(0, hl))
                                                                        )(al_len(iv))
                                                                )(xa_air_blk_insts(blk))
                                                            )
                                                    )((nth(pk, targs) if ((pk >= 0) and (pk < xa_list_len(targs))) else None))
                                            )((-1 if (hl is None) else xa_air_r17sp_find_pidx(xa_air_blk_params(hblk), nth(1, hl), 0)))
                                    )((
                                            None
                                            if (hblk is None)
                                            else xa_air_r17ss_hdr_load(xa_air_blk_insts(hblk), 0, al_len(xa_air_blk_insts(hblk)))
                                        ))
                            )((None if (ti is None) else al_vec_ref(blks, ti)))
                    )(xa_air_v_op_arg2(head(tas)))
            )(bi.get(str(xa_air_v_op_arg1(head(tas)))))
        )
        return xa_air_r17ss_scan_blks(blks, al_wrap((b + 1)), nb, bi, def_m, cons(nblk, acc), (chg if al_truthy(chg) else al_bool((not al_eq(nblk, blk)))))

# Sink proven-disjoint `l.storex` to block end before `jump H` when `H` leads with matching `l.loadx`.
def xa_air_opt_r17_stlf_sink_fn(fn):
    if ((not al_truthy(xa_air_opt_loop_enabled_p(fn))) or (al_len(xa_air_fn_blocks(fn)) < 3)):
        return fn
    else:
        blks = xa_air_fn_blocks(fn)
        nb = al_len(blks)
        r = xa_air_r17ss_scan_blks(blks, 0, nb, xa_air_fn_blkidx(fn), nth(0, xa_air_r1_scan_blks(blks, 0, nb, {}, {}, {}, {})), None, None)
        if al_truthy(tail(r)):
            return xa_air_opt_rebuild_fn(fn, head(r))
        else:
            return fn

# True when `b -> (tb, fb)` is an `r3-win-guard` fast/slow split so `r13-scale-guard` may route `false` straight to `fb`.
def xa_air_r13sg_wg_direct_p(blks: list[Any], b: int, tb: int, fb: int, pc) -> bool:
    return (
        (
            (
                (
                    xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blks, fb)), "cold")
                    if al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blks, fb)), "r3wg-done"))
                    else None
                )
                if (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blks, tb)), "cold")))
                else None
            )
            if al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blks, b)), "r3wg-done"))
            else None
        )
        if al_equal(pc.get(fb), 1)
        else None
    )

# Prepend `ains` onto sole-pred slow block `fb` in `ed` when `direct-f` drops `_r13sg_c` and `fb` still uses `anm`.
def xa_air_r13sg_sink_a_fb(ed, blks: list[Any], fb: int, ains):
    fblk = al_vec_ref(blks, fb)
    fiv = xa_air_blk_insts(fblk)
    return map_put(ed, fb, xa_air_mk_blk(
        fb,
        xa_air_blk_name(fblk),
        xa_air_blk_params(fblk),
        xa_air_list_to_vec(cons(ains, reverse(xa_air_opt_gvn_prefix(fiv, 0, al_len(fiv), None)))),
        xa_air_blk_term(fblk),
        xa_air_blk_attrs(fblk)
    ))

# R17-9: Greatest-Fixed-Point Loop-Invariant Block-Parameter Elimination (`xa-air-opt-r17-inv-bparam-fn`).
# local
def xa_air_r17ip_fact_in_p(f, fs) -> bool:
    if (fs is None):
        return None
    elif al_equal(head(fs), f):
        return True
    else:
        return xa_air_r17ip_fact_in_p(f, tail(fs))

# local
def xa_air_r17ip_facts_cover_p(pfs, rfs) -> bool:
    if (pfs is None):
        return True
    elif al_truthy(xa_air_r17ip_fact_in_p(head(pfs), rfs)):
        return xa_air_r17ip_facts_cover_p(tail(pfs), rfs)
    else:
        return None

# local
def xa_air_r17ip_seed_ps(ps, rty: str, rfs, vt, eq_m):
    if (ps is None):
        return eq_m
    else:
        p = head(ps)
        pnm = xa_air_v_param_name(p)
        pfs = xa_air_v_val_facts(pnm, vt)
        ok = (
            (
                xa_air_r17ip_facts_cover_p(pfs, rfs)
                if (not al_truthy(xa_air_v_has_fact_p(pfs, "unique")))
                else None
            )
            if al_equal(str(nth(1, p)), rty)
            else None
        )
        return xa_air_r17ip_seed_ps(tail(ps), rty, rfs, vt, (map_put(eq_m, pnm, True) if al_truthy(ok) else eq_m))

# local
def xa_air_r17ip_seed_blks(blks: list[Any], b: int, nb: int, rty: str, rfs, vt, it, eq_m):
    if (b >= nb):
        return eq_m
    else:
        blk = al_vec_ref(blks, b)
        eq1 = (
            eq_m
            if (al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")) or
                (str(xa_air_blk_name(blk)) in it))
            else xa_air_r17ip_seed_ps(xa_air_blk_params(blk), rty, rfs, vt, eq_m)
        )
        return xa_air_r17ip_seed_blks(blks, al_wrap((b + 1)), nb, rty, rfs, vt, it, eq1)

# local
def xa_air_r17ip_drop_args(ps, args, eq_m, chg):
    if ((ps is None) or (args is None)):
        return cons(eq_m, chg)
    else:
        pnm = xa_air_v_param_name(head(ps))
        a = head(args)
        if ((pnm in eq_m) and
            (not (al_eq(xa_air_v_op_tag(a), sym("var")) and (xa_air_v_op_arg1(a) in eq_m)))):
            return xa_air_r17ip_drop_args(tail(ps), tail(args), map_del(eq_m, pnm), True)
        else:
            return xa_air_r17ip_drop_args(tail(ps), tail(args), eq_m, chg)

# local
def xa_air_r17ip_drop_ops(ops, blks: list[Any], bi, eq_m, chg):
    if (ops is None):
        return cons(eq_m, chg)
    else:
        a = head(ops)
        if al_eq(xa_air_v_op_tag(a), sym("blk-ref")):
            tid = bi.get(str(xa_air_v_op_arg1(a)))
            r = (
                cons(eq_m, chg)
                if (tid is None)
                else xa_air_r17ip_drop_args(xa_air_blk_params(al_vec_ref(blks, tid)), xa_air_v_op_arg2(a), eq_m, chg)
            )
            return xa_air_r17ip_drop_ops(tail(ops), blks, bi, head(r), tail(r))
        elif al_eq(xa_air_v_op_tag(a), sym("sw-arm")):
            return xa_air_r17ip_drop_ops(cons(nth(2, a), tail(ops)), blks, bi, eq_m, chg)
        else:
            return xa_air_r17ip_drop_ops(tail(ops), blks, bi, eq_m, chg)

# local
def xa_air_r17ip_fp_round(blks: list[Any], b: int, nb: int, bi, eq_m, chg):
    if (b >= nb):
        return cons(eq_m, chg)
    else:
        tm = xa_air_blk_term(al_vec_ref(blks, b))
        r = (
            cons(eq_m, chg)
            if (tm is None)
            else xa_air_r17ip_drop_ops(xa_air_term_args(tm), blks, bi, eq_m, chg)
        )
        return xa_air_r17ip_fp_round(blks, al_wrap((b + 1)), nb, bi, head(r), tail(r))

# local
def xa_air_r17ip_fp(blks: list[Any], nb: int, bi, eq_m, rem: int):
    if (rem <= 0):
        return {}
    else:
        r = xa_air_r17ip_fp_round(blks, 0, nb, bi, eq_m, None)
        if (not al_truthy(tail(r))):
            return head(r)
        else:
            return xa_air_r17ip_fp(blks, nb, bi, head(r), al_wrap((rem - 1)))

# local
def xa_air_r17ip_filter_ps(ps, eq_m, root: str, acc):
    if (ps is None):
        return reverse(acc)
    else:
        pnm = xa_air_v_param_name(head(ps))
        return xa_air_r17ip_filter_ps(tail(ps), eq_m, root, (acc if ((pnm in eq_m) and (not al_equal(pnm, root))) else cons(head(ps), acc)))

# local
def xa_air_r17ip_filter_args(ps, args, eq_m, root: str, acc):
    if ((ps is None) or (args is None)):
        return reverse(acc)
    else:
        pnm = xa_air_v_param_name(head(ps))
        return xa_air_r17ip_filter_args(tail(ps), tail(args), eq_m, root, (acc if ((pnm in eq_m) and (not al_equal(pnm, root))) else cons(head(args), acc)))

# local
def xa_air_r17ip_rw_ops(ops, blks: list[Any], bi, eq_m, root: str, acc):
    if (ops is None):
        return reverse(acc)
    else:
        a = head(ops)
        if al_eq(xa_air_v_op_tag(a), sym("blk-ref")):
            tid = bi.get(str(xa_air_v_op_arg1(a)))
            na = (
                a
                if ((tid is None) or al_num_eq(tid, 0))
                else [
                    sym("blk-ref"),
                    xa_air_v_op_arg1(a),
                    xa_air_r17ip_filter_args(xa_air_blk_params(al_vec_ref(blks, tid)), xa_air_v_op_arg2(a), eq_m, root, None)
                ]
            )
            return xa_air_r17ip_rw_ops(tail(ops), blks, bi, eq_m, root, cons(na, acc))
        elif (al_eq(xa_air_v_op_tag(a), sym("sw-arm")) and al_eq(xa_air_v_op_tag(nth(2, a)), sym("blk-ref"))):
            r = nth(2, a)
            tid = bi.get(str(xa_air_v_op_arg1(r)))
            nr = (
                r
                if ((tid is None) or al_num_eq(tid, 0))
                else [
                    sym("blk-ref"),
                    xa_air_v_op_arg1(r),
                    xa_air_r17ip_filter_args(xa_air_blk_params(al_vec_ref(blks, tid)), xa_air_v_op_arg2(r), eq_m, root, None)
                ]
            )
            return xa_air_r17ip_rw_ops(tail(ops), blks, bi, eq_m, root, cons([sym("sw-arm"), nth(1, a), nr], acc))
        else:
            return xa_air_r17ip_rw_ops(tail(ops), blks, bi, eq_m, root, cons(a, acc))

# local
def xa_air_r17ip_rw_blks(blks: list[Any], b: int, nb: int, bi, eq_m, root: str, acc):
    if (b >= nb):
        return xa_air_list_to_vec(reverse(acc))
    else:
        blk = al_vec_ref(blks, b)
        tm = xa_air_blk_term(blk)
        nps = (
            xa_air_blk_params(blk)
            if al_num_eq(b, 0)
            else xa_air_r17ip_filter_ps(xa_air_blk_params(blk), eq_m, root, None)
        )
        ntm = (
            None
            if (tm is None)
            else xa_air_mk_term(
                xa_air_term_op(tm),
                xa_air_r17ip_rw_ops(xa_air_term_args(tm), blks, bi, eq_m, root, None),
                xa_air_term_src(tm),
                xa_air_term_attrs(tm)
            )
        )
        return xa_air_r17ip_rw_blks(blks, al_wrap((b + 1)), nb, bi, eq_m, root, cons(
            xa_air_mk_blk(b, xa_air_blk_name(blk), nps, xa_air_blk_insts(blk), ntm, xa_air_blk_attrs(blk)),
            acc
        ))

# local
def xa_air_r17ip_mk_sub(ks, root: str, m):
    if (ks is None):
        return m
    else:
        return xa_air_r17ip_mk_sub(tail(ks), root, (m if al_equal(head(ks), root) else map_put(m, head(ks), [sym("var"), root])))

# local
def xa_air_r17ip_try_roots(fn, roots, pidx: int):
    if (roots is None):
        return fn
    else:
        blks = xa_air_fn_blocks(fn)
        nb = al_len(blks)
        bi = xa_air_fn_blkidx(fn)
        vt = xa_air_fn_valtbl(fn)
        b0nm = str(xa_air_blk_name(blks[0]))
        p = head(roots)
        root = xa_air_v_param_name(p)
        rty = str(nth(1, p))
        rfs = xa_air_v_val_facts(root, vt)
        it = xa_air_dbp_inst_tgts_blks(blks, 0, nb, {})
        eq0 = (
            xa_air_r17ip_seed_blks(blks, 1, nb, rty, rfs, vt, it, map_put({}, root, True))
            if (al_equal(rty, "val") and
                (not al_truthy(xa_air_v_has_fact_p(rfs, "fix"))) and
                (not (rfs is None)) and
                al_truthy(xa_air_r17rp_b0_inv_p(blks, 0, nb, b0nm, pidx, root)))
            else {}
        )
        eq1 = (eq0 if (al_len(eq0) <= 1) else xa_air_r17ip_fp(blks, nb, bi, eq0, 16))
        sm = ({} if (al_len(eq1) <= 1) else xa_air_r17ip_mk_sub(map_keys(eq1), root, {}))
        if al_num_eq(al_len(sm), 0):
            return xa_air_r17ip_try_roots(fn, tail(roots), al_wrap((pidx + 1)))
        else:
            return xa_air_r17ip_try_roots(xa_air_opt_rebuild_fn(
                fn,
                xa_air_opt_apply_subst_blks(xa_air_r17ip_rw_blks(blks, 0, nb, bi, eq1, root, None), 0, nb, sm, None)
            ), tail(roots), al_wrap((pidx + 1)))

# True when `blks` contains at least one backedge (`tid <= b`) (acyclic DAGs use `l-dead-bparam`).
# local
def xa_air_r17ip_ops_back_p(ops, b: int, bi) -> bool:
    if (ops is None):
        return None
    else:
        a = head(ops)
        if al_eq(xa_air_v_op_tag(a), sym("blk-ref")):
            tid = bi.get(str(xa_air_v_op_arg1(a)))
            if ((not (tid is None)) and (tid <= b)):
                return True
            else:
                return xa_air_r17ip_ops_back_p(tail(ops), b, bi)
        elif al_eq(xa_air_v_op_tag(a), sym("sw-arm")):
            return xa_air_r17ip_ops_back_p(cons(nth(2, a), tail(ops)), b, bi)
        else:
            return xa_air_r17ip_ops_back_p(tail(ops), b, bi)

# local
def xa_air_r17ip_has_loop_p(blks: list[Any], b: int, nb: int, bi) -> bool:
    if (b >= nb):
        return None
    else:
        tm = xa_air_blk_term(al_vec_ref(blks, b))
        if ((not (tm is None)) and al_truthy(xa_air_r17ip_ops_back_p(xa_air_term_args(tm), b, bi))):
            return True
        else:
            return xa_air_r17ip_has_loop_p(blks, al_wrap((b + 1)), nb, bi)

# Collapse loop-invariant non-fix typed `val` container block-parameter cycles back to entry params.
def xa_air_opt_r17_inv_bparam_fn(fn):
    blks = xa_air_fn_blocks(fn)
    nb = al_len(blks)
    if ((not al_truthy(xa_air_opt_loop_enabled_p(fn))) or
        (nb < 3) or
        (not al_truthy(xa_air_r17ip_has_loop_p(blks, 0, nb, xa_air_fn_blkidx(fn))))):
        return fn
    else:
        return xa_air_r17ip_try_roots(fn, xa_air_blk_params(blks[0]), 0)

# R17-10: No-Alloc Leaf Return-Parameter Propagation (`xa-air-opt-r17-ret-param-fns`).
# local
def xa_air_r17rp_noalloc_iv(iv: list[Any], i: int, n: int) -> bool:
    if (i >= n):
        return True
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        if al_equal(op, "call.rt"):
            if (al_num_eq(xa_list_len(as_), 1) and
                al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")) and
                al_truthy((
                    lambda sn:
                        (
                            al_equal(sn, "rt_err_i32_rng") or
                            (al_equal(sn, "rt_err_u8_rng") or (al_equal(sn, "rt_prim_oob") or al_equal(sn, "rt_div_zero")))
                        )
                )(str(xa_air_v_op_arg1(head(as_)))))):
                return xa_air_r17rp_noalloc_iv(iv, al_wrap((i + 1)), n)
            else:
                return None
        elif (al_truthy(string_eq_at(op, 0, "call")) or
            al_truthy(string_eq_at(op, 0, "l.alloc")) or
            (al_truthy(string_eq_at(op, 0, "h.")) and (not al_equal(op, "h.const")))):
            return None
        else:
            return xa_air_r17rp_noalloc_iv(iv, al_wrap((i + 1)), n)

# local
def xa_air_r17rp_fn_k(blks: list[Any], b: int, nb: int, pmap, cur: int) -> int:
    if (b >= nb):
        return cur
    else:
        blk = al_vec_ref(blks, b)
        iv = xa_air_blk_insts(blk)
        tm = xa_air_blk_term(blk)
        top = ("" if (tm is None) else str(xa_air_term_op(tm)))
        tas = (None if (tm is None) else xa_air_term_args(tm))
        if ((not al_truthy(xa_air_r17rp_noalloc_iv(iv, 0, al_len(iv)))) or
            al_truthy(xa_air_v_tailcall_op_p(top))):
            return -1
        elif al_equal(top, "ret"):
            if (al_num_eq(xa_list_len(tas), 1) and
                al_eq(xa_air_v_op_tag(head(tas)), sym("var")) and
                (xa_air_v_op_arg1(head(tas)) in pmap)):
                k = pmap.get(xa_air_v_op_arg1(head(tas)))
                if ((cur < 0) or al_num_eq(cur, k)):
                    return xa_air_r17rp_fn_k(blks, al_wrap((b + 1)), nb, pmap, k)
                else:
                    return -1
            else:
                return -1
        else:
            return xa_air_r17rp_fn_k(blks, al_wrap((b + 1)), nb, pmap, cur)

# local
def xa_air_r17rp_pmap(ps, k: int, m):
    if (ps is None):
        return m
    else:
        return xa_air_r17rp_pmap(tail(ps), al_wrap((k + 1)), map_put(m, xa_air_v_param_name(head(ps)), k))

# local
def xa_air_r17rp_b0_ops_inv_p(ops, b0nm: str, k: int, pnm: str) -> bool:
    if (ops is None):
        return True
    else:
        a = head(ops)
        if (al_eq(xa_air_v_op_tag(a), sym("blk-ref")) and al_equal(str(xa_air_v_op_arg1(a)), b0nm)):
            ea = xa_air_v_op_arg2(a)
            if ((k < xa_list_len(ea)) and al_equal(nth(k, ea), [sym("var"), pnm])):
                return xa_air_r17rp_b0_ops_inv_p(tail(ops), b0nm, k, pnm)
            else:
                return None
        elif al_eq(xa_air_v_op_tag(a), sym("sw-arm")):
            return xa_air_r17rp_b0_ops_inv_p(cons(nth(2, a), tail(ops)), b0nm, k, pnm)
        else:
            return xa_air_r17rp_b0_ops_inv_p(tail(ops), b0nm, k, pnm)

# local
def xa_air_r17rp_b0_inv_p(blks: list[Any], b: int, nb: int, b0nm: str, k: int, pnm: str) -> bool:
    if (b >= nb):
        return True
    else:
        tm = xa_air_blk_term(al_vec_ref(blks, b))
        if ((tm is None) or al_truthy(xa_air_r17rp_b0_ops_inv_p(xa_air_term_args(tm), b0nm, k, pnm))):
            return xa_air_r17rp_b0_inv_p(blks, al_wrap((b + 1)), nb, b0nm, k, pnm)
        else:
            return None

# local
def xa_air_r17rp_scan_fns(fns, m):
    if (fns is None):
        return m
    else:
        fn = head(fns)
        at = xa_air_fn_attrs(fn)
        blks = xa_air_fn_blocks(fn)
        nb = al_len(blks)
        ps = xa_air_fn_params(fn)
        ok = (
            (
                al_bool((not al_truthy(xa_air_v_has_attr_p(at, "ffi-export")))) and
                (
                    al_bool((not al_truthy(xa_air_v_has_attr_p(at, "wproof-body")))) and
                    (al_bool(al_num_eq(xa_list_len(xa_air_fn_rets(fn)), 1)) and al_bool((nb >= 1)))
                )
            )
            if al_truthy(xa_air_v_has_attr_p(at, "sv-nomv"))
            else None
        )
        k0 = (xa_air_r17rp_fn_k(blks, 0, nb, xa_air_r17rp_pmap(ps, 0, {}), -1) if al_truthy(ok) else -1)
        k = (
            k0
            if ((k0 >= 0) and
                (k0 < xa_list_len(ps)) and
                al_truthy(xa_air_r17rp_b0_inv_p(blks, 0, nb, str(xa_air_blk_name(blks[0])), k0, xa_air_v_param_name(nth(k0, ps)))))
            else -1
        )
        return xa_air_r17rp_scan_fns(tail(fns), (map_put(m, str(xa_air_fn_name(fn)), k) if (k >= 0) else m))

# local
def xa_air_r17rp_sub_iv(iv: list[Any], i: int, n: int, rp_m, vt, sm):
    if (i >= n):
        return sm
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        ds = xa_air_inst_dsts(ins)
        if ((al_equal(op, "call") or al_equal(op, "call.u")) and
            pairp(ds) and
            (tail(ds) is None) and
            pairp(as_) and
            al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")) and
            (str(xa_air_v_op_arg1(head(as_))) in rp_m)):
            k = rp_m.get(str(xa_air_v_op_arg1(head(as_))))
            cargs = tail(as_)
            a = (nth(k, cargs) if (k < xa_list_len(cargs)) else None)
            dnm = xa_air_v_dst_name(head(ds))
            dty = str(nth(1, head(ds)))
            if ((not (a is None)) and
                al_eq(xa_air_v_op_tag(a), sym("var")) and
                al_truthy((
                    lambda v:
                        (
                            lambda dfs:
                                (
                                    lambda vfs:
                                        (
                                            (
                                                (
                                                    (
                                                        xa_air_r17ip_facts_cover_p(dfs, vfs)
                                                        if (not al_truthy(xa_air_v_has_fact_p(dfs, "unique")))
                                                        else None
                                                    )
                                                    if (not al_truthy(xa_air_v_has_fact_p(vfs, "unique")))
                                                    else None
                                                )
                                                if al_equal(str(xa_air_v_op_type(a, vt)), dty)
                                                else None
                                            )
                                            if (not al_equal(v, dnm))
                                            else None
                                        )
                                )(xa_air_v_val_facts(v, vt))
                        )(xa_air_v_val_facts(dnm, vt))
                )(xa_air_v_op_arg1(a)))):
                return xa_air_r17rp_sub_iv(iv, al_wrap((i + 1)), n, rp_m, vt, map_put(sm, dnm, a))
            else:
                return xa_air_r17rp_sub_iv(iv, al_wrap((i + 1)), n, rp_m, vt, sm)
        else:
            return xa_air_r17rp_sub_iv(iv, al_wrap((i + 1)), n, rp_m, vt, sm)

# local
def xa_air_r17rp_sub_blks(blks: list[Any], b: int, nb: int, rp_m, vt, sm):
    if (b >= nb):
        return sm
    else:
        iv = xa_air_blk_insts(al_vec_ref(blks, b))
        return xa_air_r17rp_sub_blks(blks, al_wrap((b + 1)), nb, rp_m, vt, xa_air_r17rp_sub_iv(iv, 0, al_len(iv), rp_m, vt, sm))

# local
def xa_air_r17rp_apply_fns(fns, rp_m, acc):
    if (fns is None):
        return reverse(acc)
    else:
        fn = head(fns)
        blks = xa_air_fn_blocks(fn)
        nb = al_len(blks)
        sm0 = (
            xa_air_r17rp_sub_blks(blks, 0, nb, rp_m, xa_air_fn_valtbl(fn), {})
            if al_truthy(xa_air_opt_loop_enabled_p(fn))
            else {}
        )
        n0 = al_len(sm0)
        sm = (sm0 if al_num_eq(n0, 0) else xa_air_r2m_flatten(map_keys(sm0), sm0, al_wrap((n0 + 2)), {}))
        fn1 = (
            fn
            if ((sm is None) or al_num_eq(al_len(sm), 0))
            else xa_air_opt_r17_inv_bparam_fn(xa_air_opt_rebuild_fn(fn, xa_air_opt_apply_subst_blks(blks, 0, nb, sm, None)))
        )
        return xa_air_r17rp_apply_fns(tail(fns), rp_m, cons(fn1, acc))

# Substitute uses of `d = (call g a0..ak..)` with `a_k` for no-alloc `sv-nomv` leaves always returning invariant param `k`.
def xa_air_opt_r17_ret_param_fns(fns):
    rp_m = xa_air_r17rp_scan_fns(fns, {})
    if al_num_eq(al_len(rp_m), 0):
        return fns
    else:
        return xa_air_r17rp_apply_fns(fns, rp_m, None)

