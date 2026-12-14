# [Alien pure view (python) | 95 fns, 0 structs | 0 effectful]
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
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Marks all vregs participating in a block's edge copies as cross-block so the fast allocator assigns them slots.
def xa_air_ra_fast_mark_ecs(ecs, cross_m):
    if (ecs is None):
        return cross_m
    else:
        pairs = nth(1, head(ecs))
        return xa_air_ra_fast_mark_ecs(tail(ecs), xa_air_ra_fast_mark_ec_pairs(pairs, cross_m))

# Adds both destination and source vregs of edge-copy pairs into the cross-block spill map.
def xa_air_ra_fast_mark_ec_pairs(pairs, cross_m):
    if (pairs is None):
        return cross_m
    else:
        p = head(pairs)
        cm1 = map_put(map_put(cross_m, tail(p), True), head(p), True)
        return xa_air_ra_fast_mark_ec_pairs(tail(pairs), cm1)

# Single-pass O(N) use scanner detecting cross-block, safepoint-crossing, and call-crossing vregs without liveness fixpoint.
def xa_air_ra_fast_scan_uses(uses, ipos, bid, sp_cnt, call_cnt, def_blk, cross_m, sp_cross_m, call_cross_m, def_sp_m, def_call_m, fixed_m, spans):
    if (uses is None):
        return [cross_m, sp_cross_m, call_cross_m, fixed_m, spans]
    else:
        u = head(uses)
        vid = u[1]
        con = u[2]
        db = def_blk.get(vid)
        cross_p = (al_bool((db is None)) or al_bool((not al_num_eq(db, bid))))
        cm1 = (map_put(cross_m, vid, True) if al_truthy(cross_p) else cross_m)
        dsp = def_sp_m.get(vid)
        dc = def_call_m.get(vid)
        spm1 = (map_put(sp_cross_m, vid, True) if ((not (dsp is None)) and (sp_cnt > dsp)) else sp_cross_m)
        clm1 = (map_put(call_cross_m, vid, True) if ((not (dc is None)) and (call_cnt > dc)) else call_cross_m)
        fm1 = (
            map_put(fixed_m, vid, nth(1, con))
            if (pairp(con) and al_eq(head(con), sym("fixed")) and (not (vid in fixed_m)))
            else fixed_m
        )
        sp1 = xa_air_ra_iv_extend_span(vid, ipos, spans)
        return xa_air_ra_fast_scan_uses(tail(uses), ipos, bid, sp_cnt, call_cnt, def_blk, cm1, spm1, clm1, def_sp_m, def_call_m, fm1, sp1)

# Single-pass O(N) def scanner recording defining block, safepoint/call counters, arena region, and non-SSA redefinitions.
def xa_air_ra_fast_scan_defs(defs, ipos, bid, sp_cnt, call_cnt, cur_rid, def_blk, cross_m, def_sp_m, def_call_m, arena_m, fixed_m, spans):
    if (defs is None):
        return [def_blk, cross_m, def_sp_m, def_call_m, arena_m, fixed_m, spans]
    else:
        d = head(defs)
        vid = d[1]
        con = d[2]
        dpos = (ipos if al_eq(con, sym("early")) else al_wrap((ipos + 1)))
        cm1 = (map_put(cross_m, vid, True) if (vid in def_blk) else cross_m)
        db1 = map_put(def_blk, vid, bid)
        dsp1 = map_put(def_sp_m, vid, sp_cnt)
        dc1 = map_put(def_call_m, vid, call_cnt)
        am1 = (map_put(arena_m, vid, cur_rid) if (not (cur_rid is None)) else arena_m)
        fm1 = (
            map_put(fixed_m, vid, nth(1, con))
            if (pairp(con) and al_eq(head(con), sym("fixed")) and (not (vid in fixed_m)))
            else fixed_m
        )
        sp1 = xa_air_ra_iv_extend_span(vid, dpos, spans)
        return xa_air_ra_fast_scan_defs(tail(defs), ipos, bid, sp_cnt, call_cnt, cur_rid, db1, cm1, dsp1, dc1, am1, fm1, sp1)

# Scans one block's instructions in O(N) to gather spans, crossing flags, flag ranges, safepoints, calls, and arena exits.
def xa_air_ra_fast_scan_insts(minsts, i, n, blk_start, bid, id_map, sp_cnt, call_cnt, astk, flag_open, def_blk, cross_m, sp_cross_m, call_cross_m, def_sp_m, def_call_m, arena_m, fixed_m, spans, fr_acc, sp_acc, call_acc, clob_acc, ae_acc, fclob_acc):
    if (i >= n):
        blk_end = al_wrap((blk_start + al_wrap((2 * al_wrap((n + 1))))))
        fr_acc1 = (fr_acc if (flag_open is None) else cons(cons(flag_open, blk_end), fr_acc))
        return [
            blk_end,
            def_blk,
            cross_m,
            sp_cross_m,
            call_cross_m,
            def_sp_m,
            def_call_m,
            arena_m,
            fixed_m,
            spans,
            fr_acc1,
            sp_acc,
            call_acc,
            clob_acc,
            ae_acc,
            fclob_acc
        ]
    else:
        ipos = al_wrap((blk_start + al_wrap((2 * al_wrap((i + 1))))))
        mi = al_vec_ref(minsts, i)
        uses = mi[1]
        defs = mi[2]
        clobs = mi[3]
        fl = mi[4]
        tcall_p = (None if al_num_eq((fl & 3), 0) else xa_air_v_tailcall_op_p(mi[0]))
        sp_p = (al_bool((not al_truthy(tcall_p))) and al_bool((not al_num_eq((fl & 1), 0))))
        call_p = (al_bool((not al_truthy(tcall_p))) and al_bool((not al_num_eq((fl & 2), 0))))
        fdef_p = al_bool((not al_num_eq((fl & 4), 0)))
        fuse_p = al_bool((not al_num_eq((fl & 8), 0)))
        aenter_p = al_bool((not al_num_eq((fl & 16), 0)))
        aexit_p = al_bool((not al_num_eq((fl & 32), 0)))
        fclob_acc1 = (
            cons(ipos, fclob_acc)
            if ((not (flag_open is None)) and
                (not al_truthy(fuse_p)) and
                (al_truthy(fdef_p) or al_truthy(call_p) or al_truthy(xa_air_ra_in_list_p("flags", clobs))))
            else fclob_acc
        )
        fr_acc1 = (
            cons(cons(flag_open, ipos), fr_acc)
            if (al_truthy(fuse_p) and (not (flag_open is None)))
            else fr_acc
        )
        flag_open1 = (ipos if al_truthy(fdef_p) else (None if al_truthy(fuse_p) else flag_open))
        ur = xa_air_ra_fast_scan_uses(uses, ipos, bid, sp_cnt, call_cnt, def_blk, cross_m, sp_cross_m, call_cross_m, def_sp_m, def_call_m, fixed_m, spans)
        cross1 = nth(0, ur)
        sp_cross1 = nth(1, ur)
        call_cross1 = nth(2, ur)
        fixed1 = nth(3, ur)
        spans1 = nth(4, ur)
        sp_cnt1 = (al_wrap((sp_cnt + 1)) if al_truthy(sp_p) else sp_cnt)
        call_cnt1 = (al_wrap((call_cnt + 1)) if al_truthy(call_p) else call_cnt)
        closing_rid = (head(astk) if (al_truthy(aexit_p) and pairp(astk)) else None)
        astk_after_exit = (tail(astk) if (al_truthy(aexit_p) and pairp(astk)) else astk)
        def_rid = (head(astk_after_exit) if pairp(astk_after_exit) else None)
        dr = xa_air_ra_fast_scan_defs(defs, ipos, bid, sp_cnt1, call_cnt1, def_rid, def_blk, cross1, def_sp_m, def_call_m, arena_m, fixed1, spans1)
        def_blk1 = nth(0, dr)
        cross2 = nth(1, dr)
        def_sp1 = nth(2, dr)
        def_call1 = nth(3, dr)
        arena1 = nth(4, dr)
        fixed2 = nth(5, dr)
        spans2 = nth(6, dr)
        astk_next = (
            (
                lambda rid0:
                    cons((1 if (rid0 is None) else rid0), astk_after_exit)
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
        return xa_air_ra_fast_scan_insts(minsts, al_wrap((i + 1)), n, blk_start, bid, id_map, sp_cnt1, call_cnt1, astk_next, flag_open1, def_blk1, cross2, sp_cross1, call_cross1, def_sp1, def_call1, arena1, fixed2, spans2, fr_acc1, sp_acc1, call_acc1, clob_acc1, ae_acc1, fclob_acc1)

# Marks block parameters as cross-block (forcing dedicated slots) and records their entry spans and arena region.
def xa_air_ra_fast_scan_params(params, bid, sp_cnt, call_cnt, blk_start, in_rid, def_blk, cross_m, def_sp_m, def_call_m, arena_m, spans):
    if (params is None):
        return [def_blk, cross_m, def_sp_m, def_call_m, arena_m, spans]
    else:
        vid = head(params)
        sp1 = xa_air_ra_iv_extend_span(
            vid,
            blk_start,
            xa_air_ra_iv_extend_span(vid, al_wrap((blk_start + 1)), spans)
        )
        return xa_air_ra_fast_scan_params(tail(params), bid, sp_cnt, call_cnt, blk_start, in_rid, map_put(def_blk, vid, bid), map_put(cross_m, vid, True), map_put(def_sp_m, vid, sp_cnt), map_put(def_call_m, vid, call_cnt), (map_put(arena_m, vid, in_rid) if (not (in_rid is None)) else arena_m), sp1)

# Walks blocks in RPO order to collect all single-pass metadata needed by the O(N) fast allocator.
def xa_air_ra_fast_scan_blks(blks, ord, id_map, arena_in, cur_pos, def_blk, cross_m, sp_cross_m, call_cross_m, def_sp_m, def_call_m, arena_m, fixed_m, spans, fr_acc, sp_acc, call_acc, clob_acc, ae_acc, fclob_acc, blk_spans):
    if (ord is None):
        return [
            def_blk,
            cross_m,
            sp_cross_m,
            call_cross_m,
            arena_m,
            fixed_m,
            spans,
            reverse(fr_acc),
            reverse(sp_acc),
            reverse(call_acc),
            reverse(clob_acc),
            reverse(ae_acc),
            reverse(fclob_acc),
            blk_spans
        ]
    else:
        bid = head(ord)
        blk = al_vec_ref(blks, bid)
        blk_start = cur_pos
        astk = arena_in.get(bid)
        in_rid = (head(astk) if pairp(astk) else None)
        pr = xa_air_ra_fast_scan_params(blk[3], bid, 0, 0, blk_start, in_rid, def_blk, cross_m, def_sp_m, def_call_m, arena_m, spans)
        cm1 = xa_air_ra_fast_mark_ecs(blk[6], nth(1, pr))
        minsts = blk[4]
        ir = xa_air_ra_fast_scan_insts(minsts, 0, al_len(minsts), blk_start, bid, id_map, 0, 0, astk, None, nth(0, pr), cm1, sp_cross_m, call_cross_m, nth(2, pr), nth(3, pr), nth(4, pr), fixed_m, nth(5, pr), fr_acc, sp_acc, call_acc, clob_acc, ae_acc, fclob_acc)
        blk_end = nth(0, ir)
        bs1 = map_put(blk_spans, bid, cons(blk_start, blk_end))
        return xa_air_ra_fast_scan_blks(blks, tail(ord), id_map, arena_in, blk_end, nth(1, ir), nth(2, ir), nth(3, ir), nth(4, ir), nth(5, ir), nth(6, ir), nth(7, ir), nth(8, ir), nth(9, ir), nth(10, ir), nth(11, ir), nth(12, ir), nth(13, ir), nth(14, ir), nth(15, ir), bs1)

# Pops the next unclobbered local scratch/FP register from a block's per-block register pool.
def xa_air_ra_fast_pick_local(pool, s, e, clob_map):
    if (pool is None):
        return None
    else:
        r = head(pool)
        if al_truthy(xa_air_ra_reg_clobbered_p(r, s, e, clob_map)):
            return xa_air_ra_fast_pick_local(tail(pool), s, e, clob_map)
        else:
            return cons(r, tail(pool))

# Assigns dedicated spill slots to cross-block/safepoint/call vregs and unique per-block scratch/FP regs to block-local vregs.
def xa_air_ra_fast_assign_safe(vregs, i, n, target, cross_m, sp_cross_m, call_cross_m, arena_m, fixed_m, spans, def_blk, clob_map, allow_gc_p, loc_map, gc_next, raw_next, raw_sizes, iv_acc, blk_pools):
    if (i >= n):
        return [loc_map, gc_next, raw_next, raw_sizes, reverse(iv_acc)]
    else:
        vr = al_vec_ref(vregs, i)
        vid = vr[0]
        rep = vr[2]
        rk = xa_air_ra_rep_kind(rep)
        sph = spans.get(vid)
        s = (-1 if (sph is None) else head(sph))
        e = (-1 if (sph is None) else tail(sph))
        cross_blk_p = al_bool((vid in cross_m))
        cross_sp_p = (cross_blk_p if al_truthy(cross_blk_p) else al_bool((vid in sp_cross_m)))
        cross_call_p = (cross_blk_p if al_truthy(cross_blk_p) else al_bool((vid in call_cross_m)))
        ab_rid = arena_m.get(vid)
        fixed = fixed_m.get(vid)
        iv = [vid, rep, s, e, cross_sp_p, cross_call_p, fixed, None, ab_rid, cross_blk_p, None, sym("span")]
        my_blk0 = def_blk.get(vid)
        my_blk = (-1 if (my_blk0 is None) else my_blk0)
        ph = blk_pools.get(my_blk)
        lscr = (xa_air_ra_tgt_scratch(target) if (ph is None) else head(ph))
        lfp = (xa_air_ra_tgt_fp(target) if (ph is None) else tail(ph))
        if (al_truthy(cross_blk_p) or al_truthy(cross_sp_p) or al_truthy(cross_call_p) or (s < 0)):
            if (al_truthy(allow_gc_p) and al_eq(rk, sym("val"))):
                return xa_air_ra_fast_assign_safe(vregs, al_wrap((i + 1)), n, target, cross_m, sp_cross_m, call_cross_m, arena_m, fixed_m, spans, def_blk, clob_map, allow_gc_p, map_put(loc_map, vid, [sym("gc-slot"), gc_next]), al_wrap((gc_next + 1)), raw_next, raw_sizes, cons(iv, iv_acc), blk_pools)
            else:
                sz = (16 if al_eq(rk, sym("simd")) else 8)
                return xa_air_ra_fast_assign_safe(vregs, al_wrap((i + 1)), n, target, cross_m, sp_cross_m, call_cross_m, arena_m, fixed_m, spans, def_blk, clob_map, allow_gc_p, map_put(loc_map, vid, [sym("raw-slot"), raw_next]), gc_next, al_wrap((raw_next + 1)), map_put(raw_sizes, raw_next, sz), cons(iv, iv_acc), blk_pools)
        elif (al_eq(rk, sym("fp")) or al_eq(rk, sym("simd"))):
            pick = xa_air_ra_fast_pick_local(lfp, s, e, clob_map)
            if (not (pick is None)):
                return xa_air_ra_fast_assign_safe(vregs, al_wrap((i + 1)), n, target, cross_m, sp_cross_m, call_cross_m, arena_m, fixed_m, spans, def_blk, clob_map, allow_gc_p, map_put(loc_map, vid, head(pick)), gc_next, raw_next, raw_sizes, cons(iv, iv_acc), map_put(blk_pools, my_blk, cons(lscr, tail(pick))))
            else:
                sz = (16 if al_eq(rk, sym("simd")) else 8)
                return xa_air_ra_fast_assign_safe(vregs, al_wrap((i + 1)), n, target, cross_m, sp_cross_m, call_cross_m, arena_m, fixed_m, spans, def_blk, clob_map, allow_gc_p, map_put(loc_map, vid, [sym("raw-slot"), raw_next]), gc_next, al_wrap((raw_next + 1)), map_put(raw_sizes, raw_next, sz), cons(iv, iv_acc), blk_pools)
        else:
            pick = xa_air_ra_fast_pick_local(lscr, s, e, clob_map)
            if (not (pick is None)):
                return xa_air_ra_fast_assign_safe(vregs, al_wrap((i + 1)), n, target, cross_m, sp_cross_m, call_cross_m, arena_m, fixed_m, spans, def_blk, clob_map, allow_gc_p, map_put(loc_map, vid, head(pick)), gc_next, raw_next, raw_sizes, cons(iv, iv_acc), map_put(blk_pools, my_blk, cons(tail(pick), lfp)))
            elif (al_truthy(allow_gc_p) and al_eq(rk, sym("val"))):
                return xa_air_ra_fast_assign_safe(vregs, al_wrap((i + 1)), n, target, cross_m, sp_cross_m, call_cross_m, arena_m, fixed_m, spans, def_blk, clob_map, allow_gc_p, map_put(loc_map, vid, [sym("gc-slot"), gc_next]), al_wrap((gc_next + 1)), raw_next, raw_sizes, cons(iv, iv_acc), blk_pools)
            else:
                return xa_air_ra_fast_assign_safe(vregs, al_wrap((i + 1)), n, target, cross_m, sp_cross_m, call_cross_m, arena_m, fixed_m, spans, def_blk, clob_map, allow_gc_p, map_put(loc_map, vid, [sym("raw-slot"), raw_next]), gc_next, al_wrap((raw_next + 1)), map_put(raw_sizes, raw_next, 8), cons(iv, iv_acc), blk_pools)

# Strict O(N) fallback/sandbox register allocator requiring no backward liveness iteration while preserving all GC/ABI invariants.
def xa_air_ra_allocate_fast_opts(mfn, target, need_moves_p):
    blks = mfn[3]
    vregs = mfn[2]
    order = xa_air_ra_lin_order(mfn)
    acfg = xa_air_ra_compute_arena_cfg(blks, order)
    id_map = head(acfg)
    arena_in = tail(acfg)
    scan = xa_air_ra_fast_scan_blks(blks, order, id_map, arena_in, 0, {}, {}, {}, {}, {}, {}, {}, {}, {}, None, None, None, None, None, None, {})
    def_blk = nth(0, scan)
    cross_m = nth(1, scan)
    sp_cross_m = nth(2, scan)
    call_cross_m = nth(3, scan)
    arena_m = nth(4, scan)
    fixed_m = nth(5, scan)
    spans = nth(6, scan)
    fr_list = nth(7, scan)
    sp_list = nth(8, scan)
    call_list = nth(9, scan)
    clob_list = nth(10, scan)
    ae_list = nth(11, scan)
    fclob_list = nth(12, scan)
    blk_spans = nth(13, scan)
    clob_map = xa_air_ra_build_clob_map(target, sp_list, call_list, clob_list)
    csps = xa_air_ra_csp_positions(order, blks, blk_spans, None)
    allow_gc_p = xa_air_ra_allow_gc_spill_p(mfn, True, sp_list)
    ares = xa_air_ra_fast_assign_safe(vregs, 0, al_len(vregs), target, cross_m, sp_cross_m, call_cross_m, arena_m, fixed_m, spans, def_blk, clob_map, allow_gc_p, {}, 0, 0, {}, None, {})
    ivs = nth(4, ares)
    ivinfo = [
        sym("ra-ivinfo"),
        ivs,
        fr_list,
        sp_list,
        call_list,
        clob_list,
        ae_list,
        blk_spans,
        {},
        fclob_list,
        csps
    ]
    return xa_air_ra_finalize_frame_and_res_opts(
        sym("fast"),
        mfn,
        target,
        order,
        ivinfo,
        ivs,
        nth(0, ares),
        nth(1, ares),
        nth(2, ares),
        nth(3, ares),
        None,
        need_moves_p
    )

# Fast O(N) sandbox register allocator entry point with move-list generation enabled.
def xa_air_ra_allocate_fast(mfn, target):
    return xa_air_ra_allocate_fast_opts(mfn, target, True)

# Note: val in raw-slot is ONLY permitted when (not counted-p) (leaf/noalloc with zero safepoints & zero catch)
# Raw values (raw-int/fp/simd) crossing EITHER safepoint OR call may NEVER use scratch or fp!
def xa_air_ra_chk_loc_allowed_p(rk, cross_sp, cross_call, counted_p, loc, target):
    if al_eq(rk, sym("val")):
        if al_truthy(xa_air_ra_gc_slot_p(loc)):
            return counted_p
        elif al_truthy(xa_air_ra_raw_slot_p(loc)):
            return al_bool((not al_truthy(counted_p)))
        elif stringp(loc):
            cls = xa_air_ra_tgt_reg_class(target, loc)
            if al_eq(cls, sym("root")):
                return True
            elif al_eq(cls, sym("scratch")):
                return (al_bool((not al_truthy(cross_sp))) and al_bool((not al_truthy(cross_call))))
            else:
                return None
        else:
            return None
    elif al_eq(rk, sym("raw-int")):
        if al_truthy(xa_air_ra_raw_slot_p(loc)):
            return True
        elif al_truthy(xa_air_ra_gc_slot_p(loc)):
            return None
        elif stringp(loc):
            cls = xa_air_ra_tgt_reg_class(target, loc)
            if al_eq(cls, sym("rawsave")):
                return True
            elif al_eq(cls, sym("root")):
                return al_bool((not al_truthy(counted_p)))
            elif al_eq(cls, sym("scratch")):
                return (al_bool((not al_truthy(cross_sp))) and al_bool((not al_truthy(cross_call))))
            else:
                return None
        else:
            return None
    elif al_eq(rk, sym("fp")):
        if al_truthy(xa_air_ra_raw_slot_p(loc)):
            return True
        elif al_truthy(xa_air_ra_gc_slot_p(loc)):
            return None
        elif stringp(loc):
            cls = xa_air_ra_tgt_reg_class(target, loc)
            if al_eq(cls, sym("fpsave")):
                return True
            elif al_eq(cls, sym("fp")):
                return (al_bool((not al_truthy(cross_sp))) and al_bool((not al_truthy(cross_call))))
            else:
                return None
        else:
            return None
    elif al_eq(rk, sym("simd")):
        if al_truthy(xa_air_ra_raw_slot_p(loc)):
            return True
        elif al_truthy(xa_air_ra_gc_slot_p(loc)):
            return None
        elif stringp(loc):
            cls = xa_air_ra_tgt_reg_class(target, loc)
            return (
                al_eq(cls, sym("fp")) and
                (al_bool((not al_truthy(cross_sp))) and al_bool((not al_truthy(cross_call))))
            )
        else:
            return None
    else:
        return None

# Builds a set map of physical register names listed in `saved-roots` (unwrapping `(slot . reg)` pairs when counted).
def xa_air_ra_chk_saved_roots_set(saved_roots, counted_p, m):
    if (saved_roots is None):
        return m
    else:
        it = head(saved_roots)
        r = (tail(it) if (al_truthy(counted_p) and pairp(it)) else it)
        return xa_air_ra_chk_saved_roots_set(tail(saved_roots), counted_p, map_put(m, r, True))

# Verifies that every required callee-saved register (e.g. under `has-catch`) is present in the result's saved set.
def xa_air_ra_chk_all_present(regs, saved_m, label, errs):
    if (regs is None):
        return errs
    else:
        r = head(regs)
        if (not (r in saved_m)):
            return xa_air_ra_chk_all_present(tail(regs), saved_m, label, cons((label + (": missing saved reg " + r)), errs))
        else:
            return xa_air_ra_chk_all_present(tail(regs), saved_m, label, errs)

# Verifies exact element-by-element agreement between the result's `loc-vec` and `loc-map`.
def xa_air_ra_chk_loc_vec(vregs, i, n, loc_vec, loc_map, errs):
    if (i >= n):
        return errs
    else:
        vid = (al_vec_ref(vregs, i))[0]
        mloc = loc_map.get(vid)
        vloc = al_vec_ref(loc_vec, i)
        if al_equal(mloc, vloc):
            return xa_air_ra_chk_loc_vec(vregs, al_wrap((i + 1)), n, loc_vec, loc_map, errs)
        else:
            return xa_air_ra_chk_loc_vec(vregs, al_wrap((i + 1)), n, loc_vec, loc_map, cons(("loc-vec mismatch at index " + str(i)), errs))

# Audits every interval for completeness, R1/R2 legality, must-spill, R4 callee-save/GC-slot bounds, clobbers, and overlap buckets.
def xa_air_ra_chk_ivs_loop(ivs, loc_map, target, counted_p, k_roots, n_gc_slots, saved_root_m, saved_raw_m, saved_fp_m, clob_map, buckets, raw_sizes, errs):
    if (ivs is None):
        return [buckets, raw_sizes, errs]
    else:
        iv = head(ivs)
        vid = iv[0]
        rk = xa_air_ra_rep_kind(iv[1])
        s = iv[2]
        e = iv[3]
        cross_sp = iv[4]
        cross_call = iv[5]
        must_spill = iv[9]
        loc = loc_map.get(vid)
        if (loc is None):
            return xa_air_ra_chk_ivs_loop(tail(ivs), loc_map, target, counted_p, k_roots, n_gc_slots, saved_root_m, saved_raw_m, saved_fp_m, clob_map, buckets, raw_sizes, cons(("missing allocation for vreg " + str(vid)), errs))
        else:
            errs1 = (
                cons(("pinned/reserved reg assigned to vreg " + (str(vid) + (": " + loc))), errs)
                if (stringp(loc) and
                    (al_truthy(xa_air_ra_tgt_is_pinned_p(target, loc)) or
                        al_truthy(xa_air_ra_tgt_is_reserved_p(target, loc))))
                else errs
            )
            errs2 = (
                cons(("R1/R2 violation on vreg " + (str(vid) + (" loc=" + format_sexp(loc)))), errs1)
                if (not al_truthy(xa_air_ra_chk_loc_allowed_p(rk, cross_sp, cross_call, counted_p, loc, target)))
                else errs1
            )
            errs3 = (
                cons(("catch handler live-in not spilled for vreg " + str(vid)), errs2)
                if (al_truthy(must_spill) and (not al_truthy(xa_air_ra_any_slot_p(loc))))
                else errs2
            )
            errs4 = (
                (cons(("R4 violation: used root reg not in saved-roots: " + loc), errs3) if (al_truthy(xa_air_ra_tgt_is_root_p(target, loc)) and (not (loc in saved_root_m))) else (cons(("used rawsave reg not in saved-rawsave: " + loc), errs3) if (al_truthy(xa_air_ra_tgt_is_rawsave_p(target, loc)) and (not (loc in saved_raw_m))) else (cons(("used fpsave reg not in saved-fpsave: " + loc), errs3) if (al_truthy(xa_air_ra_tgt_is_fpsave_p(target, loc)) and (not (loc in saved_fp_m))) else errs3)))
                if stringp(loc)
                else errs3
            )
            errs5 = (
                cons(
                    ("R4 violation: gc-slot out of range or collides with saved-roots: " + format_sexp(loc)),
                    errs4
                )
                if (al_truthy(xa_air_ra_gc_slot_p(loc)) and
                    ((not al_truthy(counted_p)) or (nth(1, loc) < k_roots) or (nth(1, loc) >= n_gc_slots)))
                else errs4
            )
            errs6 = (
                cons(("clobber violation on vreg " + (str(vid) + (" reg=" + loc))), errs5)
                if (stringp(loc) and (s >= 0) and al_truthy(xa_air_ra_iv_clobbered_p(loc, iv, clob_map)))
                else errs5
            )
            raw_sizes1 = (
                (
                    lambda slot:
                        (
                            lambda sz:
                                (
                                    lambda prev_sz0:
                                        (
                                            lambda prev_sz:
                                                (map_put(raw_sizes, slot, sz) if (sz > prev_sz) else raw_sizes)
                                        )((0 if (prev_sz0 is None) else prev_sz0))
                                )(raw_sizes.get(slot))
                        )((16 if al_eq(rk, sym("simd")) else 8))
                )(nth(1, loc))
                if al_truthy(xa_air_ra_raw_slot_p(loc))
                else raw_sizes
            )
            buckets1 = (
                (lambda cur: map_put(buckets, loc, cons(iv, cur)))(buckets.get(loc))
                if ((s >= 0) and (not stringp(loc)))
                else buckets
            )
            return xa_air_ra_chk_ivs_loop(tail(ivs), loc_map, target, counted_p, k_roots, n_gc_slots, saved_root_m, saved_raw_m, saved_fp_m, clob_map, buckets1, raw_sizes1, errs6)

# Filters `act` down to intervals still unexpired at `s` (`end >= s`, order unimportant for set-wise checks).
# local
def xa_air_ra_chk_act_live(act, s: int, acc):
    if (act is None):
        return acc
    elif (head(act)[3] >= s):
        return xa_air_ra_chk_act_live(tail(act), s, cons(head(act), acc))
    else:
        return xa_air_ra_chk_act_live(tail(act), s, acc)

# Checks `cur` (ranges `crs`) against every unexpired interval in `act` for exact range overlap on `loc`.
# local
def xa_air_ra_chk_act_errs(act, cur, crs, loc, adj_m, ccm, errs):
    if (act is None):
        return errs
    else:
        p = head(act)
        ov = (
            (
                al_bool((not (al_num_eq(cur[2], p[3]) and (cons(cur[0], p[0]) in adj_m)))) and
                al_bool((not ((not (ccm is None)) and
                    al_num_eq(xa_air_ra_chk_cls(cur[0], ccm), xa_air_ra_chk_cls(p[0], ccm)))))
            )
            if al_truthy(xa_air_ra_ranges_meet_p(xa_air_ra_iv_ranges(p), crs))
            else None
        )
        return xa_air_ra_chk_act_errs(tail(act), cur, crs, loc, adj_m, ccm, (
            cons(
                ("overlap at loc " + (format_sexp(loc) + (" between vregs " + (str(p[0]) + (" and " + str(cur[0])))))),
                errs
            )
            if al_truthy(ov)
            else errs
        ))

# Checks a location's start-sorted interval list for exact live-range overlaps (tolerating edge-copy touches and copy classes).
def xa_air_ra_chk_bucket_sorted(sorted_ivs, act, loc, adj_m, ccm, errs):
    if (sorted_ivs is None):
        return errs
    else:
        cur = head(sorted_ivs)
        act1 = xa_air_ra_chk_act_live(act, cur[2], None)
        errs1 = xa_air_ra_chk_act_errs(act1, cur, xa_air_ra_iv_ranges(cur), loc, adj_m, ccm, errs)
        return xa_air_ra_chk_bucket_sorted(tail(sorted_ivs), cons(cur, act1), loc, adj_m, ccm, errs1)

# Collects `(param . source)` pairs of every block's edge copies (self-copies skipped).
def xa_air_ra_chk_adj_pairs(pairs, m):
    if (pairs is None):
        return m
    elif al_num_eq(head(head(pairs)), tail(head(pairs))):
        return xa_air_ra_chk_adj_pairs(tail(pairs), m)
    else:
        return xa_air_ra_chk_adj_pairs(tail(pairs), map_put(m, cons(head(head(pairs)), tail(head(pairs))), True))

# Builds the `(param . source)` edge-copy pair set over all blocks.
def xa_air_ra_chk_adj_blks(blks, i, n, m):
    if (i >= n):
        return m
    else:
        return xa_air_ra_chk_adj_blks(blks, al_wrap((i + 1)), n, xa_air_ra_chk_adj_ecs((al_vec_ref(blks, i))[6], m))

# Adds one block's edge-copy lists to the pair set.
def xa_air_ra_chk_adj_ecs(ecs, m):
    if (ecs is None):
        return m
    else:
        return xa_air_ra_chk_adj_ecs(tail(ecs), xa_air_ra_chk_adj_pairs(nth(1, head(ecs)), m))

# Runs non-overlap verification across every physical register and stack slot bucket.
def xa_air_ra_chk_all_buckets(keys, buckets, adj_m, ccm, errs):
    if (keys is None):
        return errs
    else:
        loc = head(keys)
        sorted = xa_air_ra_sort(buckets.get(loc), sym("iv-start"))
        return xa_air_ra_chk_all_buckets(tail(keys), buckets, adj_m, ccm, xa_air_ra_chk_bucket_sorted(sorted, None, loc, adj_m, ccm, errs))

# Verifies that counted-frame `saved-roots` occupy contiguous GC slot indices `0..k-1` in order.
def xa_air_ra_chk_saved_root_slots_order(saved_roots, idx, errs):
    if (saved_roots is None):
        return errs
    else:
        it = head(saved_roots)
        if (pairp(it) and al_num_eq(head(it), idx)):
            return xa_air_ra_chk_saved_root_slots_order(tail(saved_roots), al_wrap((idx + 1)), errs)
        else:
            return xa_air_ra_chk_saved_root_slots_order(tail(saved_roots), al_wrap((idx + 1)), cons(("R4 violation: saved-root slot mismatch at index " + str(idx)), errs))

# Verifies that every pre/post move emitted inside a live hardware condition-flag range is marked `mov-noflags`.
def xa_air_ra_chk_moves_flags(moves, flag_ranges, errs):
    if (moves is None):
        return errs
    else:
        mv = head(moves)
        pos = nth(0, mv)
        kind = nth(2, mv)
        in_fl_flag = nth(5, mv)
        flav = nth(6, mv)
        is_pre = (al_eq(kind, sym("reload")) or (al_eq(kind, sym("fixup-in")) or al_eq(kind, sym("tied-copy"))))
        need_noflags = (
            xa_air_ra_in_flag_pre_p(pos, flag_ranges)
            if al_truthy(is_pre)
            else xa_air_ra_in_flag_post_p(pos, flag_ranges)
        )
        if (al_truthy(need_noflags) and
            ((not al_truthy(in_fl_flag)) or (not al_eq(flav, sym("mov-noflags"))))):
            return xa_air_ra_chk_moves_flags(tail(moves), flag_ranges, cons(("flag-liveness violation at pos " + str(pos)), errs))
        else:
            return xa_air_ra_chk_moves_flags(tail(moves), flag_ranges, errs)

# Reports any MIR instruction recorded as illegally clobbering hardware flags inside an open flag-live range.
def xa_air_ra_chk_flag_clobs(fclobs, errs):
    if (fclobs is None):
        return errs
    else:
        return xa_air_ra_chk_flag_clobs(tail(fclobs), cons(("flag-clobbering MIR op inside flag-live range at pos " + str(head(fclobs))), errs))

# Index moves by (list pos vid kind) for O(1) lookup of fixup-in / fixup-out / tied-copy
def xa_air_ra_chk_index_moves(moves, m):
    if (moves is None):
        return m
    else:
        mv = head(moves)
        k = [nth(0, mv), nth(1, mv), nth(2, mv)]
        return xa_air_ra_chk_index_moves(tail(moves), map_put(m, k, mv))

# Verifies that every fixed-register use constraint is either directly satisfied or backed by a matching `fixup-in` move.
def xa_air_ra_chk_inst_uses_con(uses, ipos, loc_map, mv_map, errs):
    if (uses is None):
        return errs
    else:
        u = head(uses)
        vid = u[1]
        con = u[2]
        if (pairp(con) and al_eq(head(con), sym("fixed"))):
            preg = nth(1, con)
            loc = loc_map.get(vid)
            if al_equal(loc, preg):
                return xa_air_ra_chk_inst_uses_con(tail(uses), ipos, loc_map, mv_map, errs)
            else:
                mv = mv_map.get([ipos, vid, sym("fixup-in")])
                if ((not (mv is None)) and al_equal(nth(3, mv), preg) and al_equal(nth(4, mv), loc)):
                    return xa_air_ra_chk_inst_uses_con(tail(uses), ipos, loc_map, mv_map, errs)
                else:
                    return xa_air_ra_chk_inst_uses_con(tail(uses), ipos, loc_map, mv_map, cons(("fixed use constraint unlowered for vreg " + (str(vid) + (" at pos " + str(ipos)))), errs))
        else:
            return xa_air_ra_chk_inst_uses_con(tail(uses), ipos, loc_map, mv_map, errs)

# Verifies that every fixed or tied def constraint is either directly satisfied or backed by a matching `fixup-out`/`tied-copy` move.
def xa_air_ra_chk_inst_defs_con(defs, uses, ipos, loc_map, mv_map, errs):
    if (defs is None):
        return errs
    else:
        d = head(defs)
        dvid = d[1]
        con = d[2]
        dpos = (ipos if al_eq(con, sym("early")) else al_wrap((ipos + 1)))
        dloc = loc_map.get(dvid)
        if (pairp(con) and al_eq(head(con), sym("fixed"))):
            preg = nth(1, con)
            if al_equal(dloc, preg):
                return xa_air_ra_chk_inst_defs_con(tail(defs), uses, ipos, loc_map, mv_map, errs)
            else:
                mv = mv_map.get([dpos, dvid, sym("fixup-out")])
                if ((not (mv is None)) and al_equal(nth(3, mv), dloc) and al_equal(nth(4, mv), preg)):
                    return xa_air_ra_chk_inst_defs_con(tail(defs), uses, ipos, loc_map, mv_map, errs)
                else:
                    return xa_air_ra_chk_inst_defs_con(tail(defs), uses, ipos, loc_map, mv_map, cons(("fixed def constraint unlowered for vreg " + (str(dvid) + (" at pos " + str(dpos)))), errs))
        elif (pairp(con) and al_eq(head(con), sym("tied")) and pairp(tail(con))):
            uidx = nth(1, con)
            if (numberp(uidx) and (uidx >= 0) and (uidx < xa_list_len(uses))):
                uvid = (nth(uidx, uses))[1]
                uloc = loc_map.get(uvid)
                if al_equal(dloc, uloc):
                    return xa_air_ra_chk_inst_defs_con(tail(defs), uses, ipos, loc_map, mv_map, errs)
                else:
                    mv = mv_map.get([ipos, dvid, sym("tied-copy")])
                    if ((not (mv is None)) and al_equal(nth(3, mv), dloc) and al_equal(nth(4, mv), uloc)):
                        return xa_air_ra_chk_inst_defs_con(tail(defs), uses, ipos, loc_map, mv_map, errs)
                    else:
                        return xa_air_ra_chk_inst_defs_con(tail(defs), uses, ipos, loc_map, mv_map, cons(("tied def constraint unlowered for vreg " + (str(dvid) + (" at pos " + str(ipos)))), errs))
            else:
                return xa_air_ra_chk_inst_defs_con(tail(defs), uses, ipos, loc_map, mv_map, errs)
        else:
            return xa_air_ra_chk_inst_defs_con(tail(defs), uses, ipos, loc_map, mv_map, errs)

# Audits operand constraint satisfaction across every instruction in one basic block.
def xa_air_ra_chk_constraints_insts(minsts, i, n, bstart, loc_map, mv_map, errs):
    if (i >= n):
        return errs
    else:
        ipos = al_wrap((bstart + al_wrap((2 * al_wrap((i + 1))))))
        mi = al_vec_ref(minsts, i)
        uses = mi[1]
        defs = mi[2]
        __th_1 = errs
        __th_2 = xa_air_ra_chk_inst_uses_con(uses, ipos, loc_map, mv_map, __th_1)
        __th_3 = xa_air_ra_chk_inst_defs_con(defs, uses, ipos, loc_map, mv_map, __th_2)
        return xa_air_ra_chk_constraints_insts(minsts, al_wrap((i + 1)), n, bstart, loc_map, mv_map, __th_3)

# Audits operand constraint lowering across all blocks in RPO order.
def xa_air_ra_chk_constraints_blks(blks, ord, blk_spans, loc_map, mv_map, errs):
    if (ord is None):
        return errs
    else:
        bid = head(ord)
        blk = al_vec_ref(blks, bid)
        bh = blk_spans.get(bid)
        bstart = (0 if (bh is None) else head(bh))
        minsts = blk[4]
        return xa_air_ra_chk_constraints_blks(blks, tail(ord), blk_spans, loc_map, mv_map, xa_air_ra_chk_constraints_insts(minsts, 0, al_len(minsts), bstart, loc_map, mv_map, errs))

# Looks up the scrub-plan entry corresponding to an `h.arena.exit` linear position.
def xa_air_ra_chk_ae_find(ae_pos, scrub_plan):
    if (scrub_plan is None):
        return None
    elif al_num_eq(nth(0, head(scrub_plan)), ae_pos):
        return head(scrub_plan)
    else:
        return xa_air_ra_chk_ae_find(ae_pos, tail(scrub_plan))

# Reports any dead arena-born root location omitted from an `h.arena.exit` scrub list.
def xa_air_ra_chk_ae_missing(expected, scrub_m, ae_pos, errs):
    if (expected is None):
        return errs
    else:
        loc = head(expected)
        if (not (loc in scrub_m)):
            return xa_air_ra_chk_ae_missing(tail(expected), scrub_m, ae_pos, cons(("arena-exit scrub missing loc " + (format_sexp(loc) + (" at pos " + str(ae_pos)))), errs))
        else:
            return xa_air_ra_chk_ae_missing(tail(expected), scrub_m, ae_pos, errs)

# Reports any `h.arena.exit` scrub entry that would erroneously overwrite a value still live across the exit.
def xa_air_ra_chk_ae_live(scrub_locs, live_locs, ae_pos, errs):
    if (scrub_locs is None):
        return errs
    else:
        loc = head(scrub_locs)
        if (loc in live_locs):
            return xa_air_ra_chk_ae_live(tail(scrub_locs), live_locs, ae_pos, cons(
                ("arena-exit scrub overwrites live loc " + (format_sexp(loc) + (" at pos " + str(ae_pos)))),
                errs
            ))
        else:
            return xa_air_ra_chk_ae_live(tail(scrub_locs), live_locs, ae_pos, errs)

# Verifies each `h.catch.enter` handler edge from `bid` agrees with the handler block's entry arena stack.
def xa_air_ra_chk_arena_h_edges(h_edges, bid, nblks, arena_in, errs):
    if (h_edges is None):
        return errs
    else:
        he = head(h_edges)
        hid = nth(0, he)
        h_stk = nth(1, he)
        if ((hid >= 0) and
            (hid < nblks) and
            ((not (hid in arena_in)) or (not al_equal(arena_in.get(hid), h_stk)))):
            return xa_air_ra_chk_arena_h_edges(tail(h_edges), bid, nblks, arena_in, cons(("arena-cfg handler stack mismatch from block " + (str(bid) + (" to " + str(hid)))), errs))
        else:
            return xa_air_ra_chk_arena_h_edges(tail(h_edges), bid, nblks, arena_in, errs)

# Verifies every normal successor edge from `bid` (xa-air-ra-mblk-norm-succs) agrees with `out-stk` on its target's
# entry arena stack, a jump into a handler included; abnormal catch edges are left to xa-air-ra-chk-arena-h-edges.
def xa_air_ra_chk_arena_succ_edges(succs, bid, out_stk, nblks, arena_in, errs):
    if (succs is None):
        return errs
    else:
        s = head(succs)
        if ((s >= 0) and
            (s < nblks) and
            ((not (s in arena_in)) or (not al_equal(arena_in.get(s), out_stk)))):
            return xa_air_ra_chk_arena_succ_edges(tail(succs), bid, out_stk, nblks, arena_in, cons(("arena-cfg edge stack mismatch from block " + (str(bid) + (" to " + str(s)))), errs))
        else:
            return xa_air_ra_chk_arena_succ_edges(tail(succs), bid, out_stk, nblks, arena_in, errs)

# Walks reachable blocks in `ord` to confirm every normal and `h.catch.enter` edge agrees on arena-region stacks.
def xa_air_ra_chk_arena_cfg_blks(ord, blks, nblks, id_map, arena_in, cstk_in, errs):
    if (ord is None):
        return errs
    else:
        bid = head(ord)
        if (not (bid in arena_in)):
            return xa_air_ra_chk_arena_cfg_blks(tail(ord), blks, nblks, id_map, arena_in, cstk_in, errs)
        else:
            blk = al_vec_ref(blks, bid)
            minsts = xa_air_ra_mblk_minsts(blk)
            step = xa_air_ra_arena_blk_step(
                minsts,
                0,
                al_len(minsts),
                bid,
                id_map,
                arena_in.get(bid),
                cstk_in.get(bid),
                xa_air_ra_mblk_catch_enters(blk),
                None
            )
            __th_1 = errs
            __th_2 = xa_air_ra_chk_arena_h_edges(step[2], bid, nblks, arena_in, __th_1)
            __th_3 = xa_air_ra_chk_arena_succ_edges(xa_air_ra_mblk_norm_succs(blk), bid, step[0], nblks, arena_in, __th_2)
            return xa_air_ra_chk_arena_cfg_blks(tail(ord), blks, nblks, id_map, arena_in, cstk_in, __th_3)

# Independent region-based scrub verification
# Recomputes expected arena-exit scrub sets from the checker's precise live locations (`ae-m`: ae-pos -> locations of
# val vregs live across it) and checks every exit for missing scrubs and live-value clobbers.
def xa_air_ra_chk_arena_exits(ae_list, scrub_plan, ivs, loc_map, target, ae_m, errs):
    if (ae_list is None):
        return errs
    else:
        ae = head(ae_list)
        ae_pos = nth(0, ae)
        res_vids = nth(1, ae)
        closing_rid = nth(2, ae)
        lm0 = ae_m.get(ae_pos)
        live_locs = ({} if (lm0 is None) else lm0)
        expected = xa_air_ra_scrub_locs_for_ae(ivs, closing_rid, res_vids, live_locs, loc_map, target, {}, None)
        entry = xa_air_ra_chk_ae_find(ae_pos, scrub_plan)
        if (entry is None):
            return xa_air_ra_chk_arena_exits(tail(ae_list), scrub_plan, ivs, loc_map, target, ae_m, cons(("missing scrub-plan entry for arena-exit at pos " + str(ae_pos)), errs))
        else:
            slocs = nth(1, entry)
            sm = xa_air_ra_wl_set_loop(slocs, {})
            __th_1 = errs
            __th_2 = xa_air_ra_chk_ae_missing(expected, sm, ae_pos, __th_1)
            __th_3 = xa_air_ra_chk_ae_live(slocs, live_locs, ae_pos, __th_2)
            return xa_air_ra_chk_arena_exits(tail(ae_list), scrub_plan, ivs, loc_map, target, ae_m, __th_3)

# Verifies that a sequentialized parallel-copy move list contains zero illegal memory-to-memory moves.
def xa_air_ra_chk_parcopy_movs(movs, errs):
    if (movs is None):
        return errs
    else:
        m = head(movs)
        if (pairp(m) and
            al_eq(head(m), sym("mov")) and
            al_truthy(xa_air_ra_parcopy_slot_p(nth(1, m))) and
            al_truthy(xa_air_ra_parcopy_slot_p(nth(2, m)))):
            return xa_air_ra_chk_parcopy_movs(tail(movs), cons("parcopy emitted illegal mem-to-mem mov", errs))
        else:
            return xa_air_ra_chk_parcopy_movs(tail(movs), errs)

# Audits all resolved edge parallel copies for resolver errors and forbidden memory-to-memory moves.
def xa_air_ra_chk_parcopies(pcs, errs):
    if (pcs is None):
        return errs
    else:
        movs = nth(2, head(pcs))
        if (pairp(movs) and al_eq(head(movs), sym("err"))):
            return xa_air_ra_chk_parcopies(tail(pcs), cons(("parcopy error: " + nth(1, movs)), errs))
        else:
            return xa_air_ra_chk_parcopies(tail(pcs), xa_air_ra_chk_parcopy_movs(movs, errs))

# Tallies 16-byte SIMD vs 8-byte scalar raw slots observed by the checker to independently validate `raw-bytes`.
def xa_air_ra_chk_sum_raw_sizes(keys: XaAirRaIset, raw_sizes: XaAirRaIntMap, n16: int, n8: int) -> XaAirRaIntPair:
    if (keys is None):
        return cons(n16, n8)
    else:
        sz = raw_sizes.get(head(keys))
        if (sz > 8):
            return xa_air_ra_chk_sum_raw_sizes(tail(keys), raw_sizes, al_wrap((n16 + 1)), n8)
        else:
            return xa_air_ra_chk_sum_raw_sizes(tail(keys), raw_sizes, n16, al_wrap((n8 + 1)))

# True when save-plan entries `ents` hold a `(loc save-loc rk)` pair saving register `loc` with kind `rk`.
def xa_air_ra_chk_plan_has_p(ents, loc, rk):
    if (ents is None):
        return None
    elif (al_equal(nth(0, head(ents)), loc) and al_eq(nth(2, head(ents)), rk)):
        return True
    else:
        return xa_air_ra_chk_plan_has_p(tail(ents), loc, rk)

# Checks the vregs live across one checker-visited instruction (independent of the interval builder): across a call
# or safepoint they need a location legal there (R1/R2 rules with both crossing flags set); across a cold safepoint a
# caller-saved register must be saved by the plan (never a SIMD value); and no clobbered register may hold them.
def xa_air_ra_chk_precise_vids(vids, defs, sp_p, call_p, csp_p, clobs, ents, loc_map, vrep_m, target, counted_p, ipos, errs):
    if (vids is None):
        return errs
    else:
        vid = head(vids)
        loc = loc_map.get(vid)
        rk = xa_air_ra_rep_kind(vrep_m.get(vid))
        csave_p = (
            (
                al_or(xa_air_ra_tgt_is_scratch_p(target, loc), lambda: xa_air_ra_tgt_is_fp_p(target, loc))
                if stringp(loc)
                else None
            )
            if al_truthy(csp_p)
            else None
        )
        errs1 = (errs if ((loc is None) or (vid in defs)) else (cons(
            ("live-across violation on vreg " + (str(vid) + (" loc=" + (format_sexp(loc) + (" at pos " + str(ipos)))))),
            errs
        ) if ((al_truthy(sp_p) or al_truthy(call_p) or (al_truthy(csp_p) and (not al_truthy(csave_p)))) and
            (not al_truthy(xa_air_ra_chk_loc_allowed_p(rk, (sp_p if al_truthy(sp_p) else csp_p), call_p, counted_p, loc, target)))) else (cons(
            ("live-across clobber of vreg " + (str(vid) + (" reg=" + (loc + (" at pos " + str(ipos)))))),
            errs
        ) if (stringp(loc) and al_truthy(xa_air_ra_in_list_p(loc, clobs))) else (cons(
            ("cold-safepoint save missing for vreg " + (str(vid) + (" reg=" + (loc + (" at pos " + str(ipos)))))),
            errs
        ) if (al_truthy(csave_p) and
            (al_eq(rk, sym("simd")) or (not al_truthy(xa_air_ra_chk_plan_has_p(ents, loc, rk))))) else errs))))
        return xa_air_ra_chk_precise_vids(tail(vids), defs, sp_p, call_p, csp_p, clobs, ents, loc_map, vrep_m, target, counted_p, ipos, errs1)

# Removes the vregs of `opnds` from the live set map.
def xa_air_ra_chk_live_kill(opnds, live):
    if (opnds is None):
        return live
    else:
        return xa_air_ra_chk_live_kill(tail(opnds), map_del(live, head(opnds)[1]))

# Adds the vregs of `opnds` to the live set map.
def xa_air_ra_chk_live_gen(opnds, live):
    if (opnds is None):
        return live
    else:
        return xa_air_ra_chk_live_gen(tail(opnds), map_put(live, head(opnds)[1], True))

# Checker definition counts: adds one definition to the count of every operand vreg in `opnds`.
def xa_air_ra_chk_cc_count_opnds(opnds, m):
    if (opnds is None):
        return m
    else:
        v = head(opnds)[1]
        c = m.get(v)
        return xa_air_ra_chk_cc_count_opnds(tail(opnds), map_put(m, v, (1 if (c is None) else al_wrap((c + 1)))))

# Adds one definition to the count of every vreg in `vids` (block parameters).
def xa_air_ra_chk_cc_count_vids(vids, m):
    if (vids is None):
        return m
    else:
        c = m.get(head(vids))
        return xa_air_ra_chk_cc_count_vids(tail(vids), map_put(m, head(vids), (1 if (c is None) else al_wrap((c + 1)))))

# Definition counts of minsts[i..n).
def xa_air_ra_chk_cc_count_insts(minsts, i, n, m):
    if (i >= n):
        return m
    else:
        return xa_air_ra_chk_cc_count_insts(minsts, al_wrap((i + 1)), n, xa_air_ra_chk_cc_count_opnds((al_vec_ref(minsts, i))[2], m))

# Checker copy classes, computed independently of the allocator: definition counts over the blocks of the linear
# order `ord` (the blocks the allocator numbers).
def xa_air_ra_chk_cc_count(ord, blks, m):
    if (ord is None):
        return m
    else:
        blk = al_vec_ref(blks, head(ord))
        return xa_air_ra_chk_cc_count(tail(ord), blks, xa_air_ra_chk_cc_count_insts(blk[4], 0, al_len(blk[4]), xa_air_ra_chk_cc_count_vids(blk[3], m)))

# Direct sources `d -> u` of the pure copies (one def, one use, both vregs defined exactly once) in minsts[i..n).
def xa_air_ra_chk_cc_src_insts(minsts, i, n, cnt, m):
    if (i >= n):
        return m
    else:
        mi = al_vec_ref(minsts, i)
        defs = mi[2]
        uses = mi[1]
        d = (head(defs)[1] if (pairp(defs) and (tail(defs) is None)) else None)
        u = (head(uses)[1] if (pairp(uses) and (tail(uses) is None)) else None)
        return xa_air_ra_chk_cc_src_insts(minsts, al_wrap((i + 1)), n, cnt, (
            map_put(m, d, u)
            if ((not (d is None)) and
                (not (u is None)) and
                (not al_num_eq(d, u)) and
                al_equal(cnt.get(d), 1) and
                al_equal(cnt.get(u), 1) and
                al_truthy(xa_air_ra_copy_op_p(mi[0])))
            else m
        ))

# Direct copy sources over the blocks of `ord`.
def xa_air_ra_chk_cc_src(ord, blks, cnt, m):
    if (ord is None):
        return m
    else:
        minsts = (al_vec_ref(blks, head(ord)))[4]
        return xa_air_ra_chk_cc_src(tail(ord), blks, cnt, xa_air_ra_chk_cc_src_insts(minsts, 0, al_len(minsts), cnt, m))

# Follows copy sources from `v` to the class root (at most `k` hops; past that the copy `v0` is its own class).
def xa_air_ra_chk_cc_follow(v0, v, src, k):
    u = src.get(v)
    if (u is None):
        return v
    elif (k <= 0):
        return v0
    else:
        return xa_air_ra_chk_cc_follow(v0, u, src, al_wrap((k - 1)))

# Root map `vid -> root` for every copy in `ds`.
def xa_air_ra_chk_cc_roots_loop(ds, src, m):
    if (ds is None):
        return m
    else:
        return xa_air_ra_chk_cc_roots_loop(tail(ds), src, map_put(m, head(ds), xa_air_ra_chk_cc_follow(head(ds), head(ds), src, 64)))

# The checker's copy-class root map of `mfn` over its linear block order `ord`.
def xa_air_ra_chk_cc_roots(mfn, ord):
    blks = mfn[3]
    src = xa_air_ra_chk_cc_src(ord, blks, xa_air_ra_chk_cc_count(ord, blks, {}), {})
    return xa_air_ra_chk_cc_roots_loop(map_keys(src), src, {})

# Copy class of `v` (its root, or itself).
def xa_air_ra_chk_cls(v, ccm):
    r = ccm.get(v)
    if (r is None):
        return v
    else:
        return r

# A vreg among `ws` other than `v` that is live, not defined by the instruction and of another copy class, or nil.
def xa_air_ra_chk_occ_foe(ws, v, cls, live, dset, ccm):
    if (ws is None):
        return None
    elif ((not al_num_eq(head(ws), v)) and
        (head(ws) in live) and
        (not (head(ws) in dset)) and
        (not al_num_eq(xa_air_ra_chk_cls(head(ws), ccm), cls))):
        return head(ws)
    else:
        return xa_air_ra_chk_occ_foe(tail(ws), v, cls, live, dset, ccm)

# Number of live vregs among `ws`.
def xa_air_ra_chk_live_count(ws, live, k):
    if (ws is None):
        return k
    elif (head(ws) in live):
        return xa_air_ra_chk_live_count(tail(ws), live, al_wrap((k + 1)))
    else:
        return xa_air_ra_chk_live_count(tail(ws), live, k)

# Reports defs whose location holds another vreg (of another copy class) live after the instruction, or another def's
# location.
def xa_air_ra_chk_def_interf(defs, dset, live, occ, loc_map, ccm, seen, ipos, errs):
    if (defs is None):
        return errs
    else:
        d = head(defs)[1]
        loc = loc_map.get(d)
        w = (
            None
            if (loc is None)
            else xa_air_ra_chk_occ_foe(occ.get(loc), d, xa_air_ra_chk_cls(d, ccm), live, dset, ccm)
        )
        errs1 = (errs if (loc is None) else (cons(("interference: two defs share " + (format_sexp(loc) + (" at pos " + str(ipos)))), errs) if (loc in seen) else (cons(
            ("interference: def of vreg " + (str(d) + (" overwrites live vreg " + (str(w) + (" in " + (format_sexp(loc) + (" at pos " + str(ipos)))))))),
            errs
        ) if (not (w is None)) else errs)))
        return xa_air_ra_chk_def_interf(tail(defs), dset, live, occ, loc_map, ccm, (seen if (loc is None) else map_put(seen, loc, True)), ipos, errs1)

# Reports an early-clobber def sharing the location of another vreg the same instruction reads.
def xa_air_ra_chk_early_uses(d, dloc, uses, loc_map, ipos, errs):
    if (uses is None):
        return errs
    elif ((not al_num_eq(head(uses)[1], d)) and al_equal(loc_map.get(head(uses)[1]), dloc)):
        return xa_air_ra_chk_early_uses(d, dloc, tail(uses), loc_map, ipos, cons(
            ("interference: early-clobber def of vreg " + (str(d) + (" shares a use location at pos " + str(ipos)))),
            errs
        ))
    else:
        return xa_air_ra_chk_early_uses(d, dloc, tail(uses), loc_map, ipos, errs)

# Applies xa-air-ra-chk-early-uses to every early-clobber def.
def xa_air_ra_chk_early_interf(defs, uses, loc_map, ipos, errs):
    if (defs is None):
        return errs
    else:
        return xa_air_ra_chk_early_interf(tail(defs), uses, loc_map, ipos, (
            xa_air_ra_chk_early_uses(head(defs)[1], loc_map.get(head(defs)[1]), uses, loc_map, ipos, errs)
            if (al_eq(head(defs)[2], sym("early")) and (not (loc_map.get(head(defs)[1]) is None)))
            else errs
        ))

# List `ws` without `v`.
def xa_air_ra_chk_list_drop(ws, v, acc):
    if (ws is None):
        return acc
    elif al_num_eq(head(ws), v):
        return xa_air_ra_chk_list_drop(tail(ws), v, acc)
    else:
        return xa_air_ra_chk_list_drop(tail(ws), v, cons(head(ws), acc))

# Removes defs from the location occupancy map (going backward a def ends its vreg's liveness).
def xa_air_ra_chk_occ_kill(defs, occ, loc_map):
    if (defs is None):
        return occ
    else:
        d = head(defs)[1]
        loc = loc_map.get(d)
        ws = (None if (loc is None) else occ.get(loc))
        return xa_air_ra_chk_occ_kill(tail(defs), (
            occ
            if (ws is None)
            else (
                lambda ws1:
                    (map_del(occ, loc) if (ws1 is None) else map_put(occ, loc, ws1))
            )(xa_air_ra_chk_list_drop(ws, d, None))
        ), loc_map)

# Adds the vregs of `vids` (now live) to the occupancy map, reporting a location already held by a live vreg of another
# copy class; returns `(occ . errs)`.
def xa_air_ra_chk_occ_gen(vids, live, occ, loc_map, ccm, ipos, errs):
    if (vids is None):
        return cons(occ, errs)
    else:
        v = head(vids)
        loc = loc_map.get(v)
        if (loc is None):
            return xa_air_ra_chk_occ_gen(tail(vids), live, occ, loc_map, ccm, ipos, errs)
        else:
            ws = occ.get(loc)
            w = xa_air_ra_chk_occ_foe(ws, v, xa_air_ra_chk_cls(v, ccm), live, {}, ccm)
            occ1 = (occ if al_truthy(xa_air_ra_in_list_p(v, ws)) else map_put(occ, loc, cons(v, ws)))
            return xa_air_ra_chk_occ_gen(tail(vids), live, occ1, loc_map, ccm, ipos, (
                errs
                if (w is None)
                else cons(
                    ("interference: live vregs " + (str(w) + (" and " + (str(v) + (" share " + (format_sexp(loc) + (" at pos " + str(ipos)))))))),
                    errs
                )
            ))

# Use-operand vreg IDs of `opnds`.
def xa_air_ra_chk_opnd_vids(opnds, acc):
    if (opnds is None):
        return acc
    else:
        return xa_air_ra_chk_opnd_vids(tail(opnds), cons(head(opnds)[1], acc))

# Reports block parameters sharing a location with each other or with another vreg live at the block start.
def xa_air_ra_chk_param_interf(params, live, occ, loc_map, ccm, seen, bstart, errs):
    if (params is None):
        return errs
    else:
        p = head(params)
        loc = loc_map.get(p)
        w = (None if (loc is None) else xa_air_ra_chk_occ_foe(occ.get(loc), p, -1, live, {}, ccm))
        errs1 = (errs if (loc is None) else (cons(
            ("interference: two block parameters share " + (format_sexp(loc) + (" at pos " + str(bstart)))),
            errs
        ) if (loc in seen) else (cons(
            ("interference: block parameter " + (str(p) + (" overwrites live vreg " + (str(w) + (" in " + (format_sexp(loc) + (" at pos " + str(bstart)))))))),
            errs
        ) if (not (w is None)) else errs)))
        return xa_air_ra_chk_param_interf(tail(params), live, occ, loc_map, ccm, (seen if (loc is None) else map_put(seen, loc, True)), bstart, errs1)

# Reports locations holding two live vregs (pure copies of one value) across a call, safepoint, cold safepoint or
# clobbering instruction, where save plans, scrubs and GC root updates assume one vreg per location.
def xa_air_ra_chk_coloc(vids, live, occ, loc_map, ipos, errs):
    if (vids is None):
        return errs
    else:
        loc = loc_map.get(head(vids))
        return xa_air_ra_chk_coloc(tail(vids), live, occ, loc_map, ipos, (
            cons(
                ("interference: co-located copies live across pos " + (str(ipos) + (" in " + format_sexp(loc)))),
                errs
            )
            if ((not (loc is None)) and (xa_air_ra_chk_live_count(occ.get(loc), live, 0) > 1))
            else errs
        ))

# Checks one cold safepoint's save entries `((reg save-loc rk) ...)`: each register saved once and holding exactly one
# vreg live across the instruction (live after, not defined by it), of kind `rk`, so no save slot gets a stale value.
def xa_air_ra_chk_plan_ents(ents, dset, live, occ, vrep_m, seen, ipos, errs):
    if (ents is None):
        return errs
    else:
        reg = nth(0, head(ents))
        rk = nth(2, head(ents))
        ws = occ.get(reg)
        w = (head(ws) if pairp(ws) else None)
        bad = ("register saved twice" if (reg in seen) else ("saved register holds no single live-across vreg" if ((w is None) or (not (tail(ws) is None)) or (not (w in live)) or (w in dset)) else ("save kind differs from the live vreg's" if (not al_eq(xa_air_ra_rep_kind(vrep_m.get(w)), rk)) else None)))
        return xa_air_ra_chk_plan_ents(tail(ents), dset, live, occ, vrep_m, map_put(seen, reg, True), ipos, (
            errs
            if (bad is None)
            else cons(("cold-safepoint plan: " + (bad + (" (" + (str(reg) + (") at pos " + str(ipos)))))), errs)
        ))

# Locations of the `val` vregs among `vids` that are not defined by the instruction (live across an arena exit).
def xa_air_ra_chk_ae_live_locs(vids, dset, loc_map, vrep_m, m):
    if (vids is None):
        return m
    else:
        v = head(vids)
        loc = loc_map.get(v)
        return xa_air_ra_chk_ae_live_locs(tail(vids), dset, loc_map, vrep_m, (
            map_put(m, loc, True)
            if ((not (loc is None)) and
                (not (v in dset)) and
                al_eq(xa_air_ra_rep_kind(vrep_m.get(v)), sym("val")))
            else m
        ))

# Backward per-instruction liveness over one block from its live-out set, checking every vreg live across each
# non-tail call, safepoint, cold safepoint or clobbering instruction (calls and default safepoints clobber every
# caller-saved register; `plan-m` maps cold-safepoint positions to their save entries), precise interference, the
# save entries, and recording `ae-pos -> live val locations` at arena exits (using `abn-ctx` for exact suffix
# liveness when the block carries abnormal catch edges). Returns `(vec errs live occ ae-m)`.
def xa_air_ra_chk_precise_insts(minsts, i, blk_start, live, occ, loc_map, vrep_m, target, counted_p, all_caller, plan_m, ccm, ae_m, abn_ctx, errs):
    if (i < 0):
        return [errs, live, occ, ae_m]
    else:
        mi = al_vec_ref(minsts, i)
        ipos = al_wrap((blk_start + al_wrap((2 * al_wrap((i + 1))))))
        fl = mi[4]
        tcall_p = (None if al_num_eq((fl & 3), 0) else xa_air_v_tailcall_op_p(mi[0]))
        csp_p = al_bool((not al_num_eq((fl & 256), 0)))
        sp_p = (
            al_bool((not al_truthy(tcall_p))) and
            (al_bool((not al_truthy(csp_p))) and al_bool((not al_num_eq((fl & 1), 0))))
        )
        call_p = (
            al_bool((not al_truthy(tcall_p))) and
            (al_bool((not al_truthy(csp_p))) and al_bool((not al_num_eq((fl & 2), 0))))
        )
        clobs0 = mi[3]
        clobs = (all_caller if (al_truthy(call_p) or (al_truthy(sp_p) and (clobs0 is None))) else clobs0)
        defs = mi[2]
        uses = mi[1]
        dset = xa_air_ra_chk_live_gen(defs, {})
        special_p = (
            True
            if (not (clobs is None))
            else (
                sp_p
                if al_truthy(sp_p)
                else (
                    call_p
                    if al_truthy(call_p)
                    else (csp_p if al_truthy(csp_p) else al_bool((not al_num_eq((fl & 32), 0))))
                )
            )
        )
        coloc_p = (
            sp_p
            if al_truthy(sp_p)
            else (csp_p if al_truthy(csp_p) else al_bool((not al_num_eq((fl & 32), 0))))
        )
        errs1a = (
            errs
            if (not al_truthy(special_p))
            else xa_air_ra_chk_precise_vids(map_keys(live), dset, sp_p, call_p, csp_p, clobs, (plan_m.get(ipos) if al_truthy(csp_p) else None), loc_map, vrep_m, target, counted_p, ipos, errs)
        )
        errs1 = (
            errs1a
            if (not al_truthy(coloc_p))
            else xa_air_ra_chk_coloc(map_keys(live), xa_air_ra_chk_live_kill(defs, live), occ, loc_map, ipos, errs1a)
        )
        errs2 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_air_ra_chk_early_interf(defs, uses, loc_map, ipos, __th_2)
                )(xa_air_ra_chk_def_interf(defs, dset, live, occ, loc_map, ccm, {}, ipos, __th_1))
        )(errs1)
        errs3 = (
            xa_air_ra_chk_plan_ents(plan_m.get(ipos), dset, live, occ, vrep_m, {}, ipos, errs2)
            if al_truthy(csp_p)
            else errs2
        )
        ae_m1 = (
            ae_m
            if al_num_eq((fl & 32), 0)
            else map_put(ae_m, ipos, (
                xa_air_ra_ae_exact_live_locs(
                    nth(0, abn_ctx),
                    nth(1, abn_ctx),
                    i,
                    nth(2, abn_ctx),
                    nth(3, abn_ctx),
                    loc_map,
                    vrep_m
                )
                if (not (abn_ctx is None))
                else xa_air_ra_chk_ae_live_locs(map_keys(live), dset, loc_map, vrep_m, {})
            ))
        )
        live1 = xa_air_ra_chk_live_kill(defs, live)
        live2 = xa_air_ra_chk_live_gen(uses, live1)
        og = xa_air_ra_chk_occ_gen(xa_air_ra_chk_opnd_vids(uses, None), live2, xa_air_ra_chk_occ_kill(defs, occ, loc_map), loc_map, ccm, ipos, errs3)
        return xa_air_ra_chk_precise_insts(minsts, al_wrap((i - 1)), blk_start, live2, head(og), loc_map, vrep_m, target, counted_p, all_caller, plan_m, ccm, ae_m1, abn_ctx, tail(og))

# Independent hole-aware crossing and interference check over every block (live-in/live-out sets from the shared
# liveness solver and `cstk-in` for exact post-arena-exit suffix liveness); returns `(errs . ae-m)`.
def xa_air_ra_chk_precise_blks(ord, blks, blk_spans, live_in, live_out, cstk_in, loc_map, vrep_m, target, counted_p, plan_m, ccm, ae_m, errs):
    if (ord is None):
        return cons(errs, ae_m)
    else:
        bid = head(ord)
        bs = blk_spans.get(bid)
        blk = al_vec_ref(blks, bid)
        minsts = blk[4]
        lo = (al_vec_ref(live_out, bid) if (bid < al_len(live_out)) else None)
        if (bs is None):
            return xa_air_ra_chk_precise_blks(tail(ord), blks, blk_spans, live_in, live_out, cstk_in, loc_map, vrep_m, target, counted_p, plan_m, ccm, ae_m, errs)
        else:
            live0 = xa_air_ra_wl_set_loop(lo, {})
            og = xa_air_ra_chk_occ_gen(lo, live0, {}, loc_map, ccm, tail(bs), errs)
            abn_ctx = ([blks, bid, live_in, cstk_in] if al_truthy(xa_air_ra_mblk_has_norm_succs_p(blk)) else None)
            r = xa_air_ra_chk_precise_insts(minsts, al_wrap((al_len(minsts) - 1)), head(bs), live0, head(og), loc_map, vrep_m, target, counted_p, xa_air_ra_tgt_all_caller(target), plan_m, ccm, ae_m, abn_ctx, tail(og))
            errs1 = xa_air_ra_chk_param_interf(blk[3], r[1], r[2], loc_map, ccm, {}, head(bs), r[0])
            return xa_air_ra_chk_precise_blks(tail(ord), blks, blk_spans, live_in, live_out, cstk_in, loc_map, vrep_m, target, counted_p, plan_m, ccm, r[3], errs1)

# Map each cold-safepoint instruction position in block `minsts` to `t` if GC-capable (bit 1 set) or `nil` if nogc.
def xa_air_ra_chk_csp_insts(minsts, i, n, blk_start, m):
    if (i >= n):
        return m
    else:
        fl = (al_vec_ref(minsts, i))[4]
        return xa_air_ra_chk_csp_insts(minsts, al_wrap((i + 1)), n, blk_start, (
            m
            if al_num_eq((fl & 256), 0)
            else map_put(m, al_wrap((blk_start + al_wrap((2 * al_wrap((i + 1)))))), al_bool((not al_num_eq((fl & 1), 0))))
        ))

# Build `pos -> gc-capable-p` map over all cold-safepoint instructions of `mfn`.
def xa_air_ra_chk_csp_map(ord, blks, blk_spans, m):
    if (ord is None):
        return m
    else:
        bid = head(ord)
        bs = blk_spans.get(bid)
        minsts = (al_vec_ref(blks, bid))[4]
        return xa_air_ra_chk_csp_map(tail(ord), blks, blk_spans, (m if (bs is None) else xa_air_ra_chk_csp_insts(minsts, 0, al_len(minsts), head(bs), m)))

# True when a cold safepoint at a position of `ps` may GC (`csp-m`, see xa-air-ra-chk-csp-map): it needs a counted
# frame even when the MIR summary (mfn slot 4) misses it; a nogc one (flag 256 alone) does not.
def xa_air_ra_chk_gc_csp_p(ps, csp_m):
    if (ps is None):
        return None
    elif al_truthy(csp_m.get(head(ps))):
        return True
    else:
        return xa_air_ra_chk_gc_csp_p(tail(ps), csp_m)

# Save plan sanity: positions ascending, unique and cold safepoints (`csp-m`), every save slot a dedicated location
# (a GC slot at or above `gc-floor` and below `n-gc-slots`, or a non-negative raw slot no vreg owns) never shared by
# two saves of one position, every saved register caller-saved.
def xa_air_ra_chk_save_plan(plan, prev, csp_m, gc_floor, n_gc_slots, owned_m, target, errs):
    if (plan is None):
        return errs
    else:
        ent = head(plan)
        pos = head(ent)
        gc_cap_p = csp_m.get(pos)
        __th_1 = (cons(("save plan position out of order: " + str(pos)), errs) if (pos <= prev) else (cons(("save plan position is no cold safepoint: " + str(pos)), errs) if (not (pos in csp_m)) else errs))
        __th_2 = xa_air_ra_chk_save_slots(tail(ent), gc_floor, n_gc_slots, gc_cap_p, owned_m, target, {}, pos, __th_1)
        return xa_air_ra_chk_save_plan(tail(plan), pos, csp_m, gc_floor, n_gc_slots, owned_m, target, __th_2)

# Checks one position's `(reg save-loc rk)` pairs (see xa-air-ra-chk-save-plan).
def xa_air_ra_chk_save_slots(pairs, gc_floor, n_gc_slots, gc_cap_p, owned_m, target, seen, pos, errs):
    if (pairs is None):
        return errs
    else:
        reg = nth(0, head(pairs))
        sl = nth(1, head(pairs))
        rk = nth(2, head(pairs))
        bad = ("saved register not caller-saved" if (not (stringp(reg) and
            (al_truthy(xa_air_ra_tgt_is_scratch_p(target, reg)) or
                al_truthy(xa_air_ra_tgt_is_fp_p(target, reg))))) else ("shared save slot" if (sl in seen) else ("save slot owned by a vreg" if (sl in owned_m) else ((
            None
            if (al_truthy(xa_air_ra_gc_slot_p(sl)) and (nth(1, sl) >= gc_floor) and (nth(1, sl) < n_gc_slots))
            else "val save outside the GC save area"
        ) if (al_eq(rk, sym("val")) and (al_truthy(gc_cap_p) or (n_gc_slots > 0))) else (None if (al_truthy(xa_air_ra_raw_slot_p(sl)) and (nth(1, sl) >= 0)) else "raw save not in a raw slot")))))
        return xa_air_ra_chk_save_slots(tail(pairs), gc_floor, n_gc_slots, gc_cap_p, owned_m, target, map_put(seen, sl, True), pos, (errs if (bad is None) else cons((bad + (" at pos " + str(pos))), errs)))

# Adds the raw save slots of a save plan (8 bytes each) to the checker's raw slot size map so the raw area must
# cover them too.
def xa_air_ra_chk_plan_raw_sizes(plan, m):
    if (plan is None):
        return m
    else:
        return xa_air_ra_chk_plan_raw_sizes(tail(plan), xa_air_ra_chk_pairs_raw_sizes(tail(head(plan)), m))

# Adds one position's raw save slots to the raw slot size map (see xa-air-ra-chk-plan-raw-sizes).
def xa_air_ra_chk_pairs_raw_sizes(pairs, m):
    if (pairs is None):
        return m
    elif (al_truthy(xa_air_ra_raw_slot_p(nth(1, head(pairs)))) and
        (not (nth(1, nth(1, head(pairs))) in m))):
        return xa_air_ra_chk_pairs_raw_sizes(tail(pairs), map_put(m, nth(1, nth(1, head(pairs))), 8))
    else:
        return xa_air_ra_chk_pairs_raw_sizes(tail(pairs), m)

# Collects every stack slot location assigned to a vreg.
def xa_air_ra_chk_owned_slots(vregs, i, n, loc_map, m):
    if (i >= n):
        return m
    else:
        loc = loc_map.get((al_vec_ref(vregs, i))[0])
        return xa_air_ra_chk_owned_slots(vregs, al_wrap((i + 1)), n, loc_map, (map_put(m, loc, True) if al_truthy(xa_air_ra_any_slot_p(loc)) else m))

# One past the highest GC slot index any vreg owns, and at least `floor` (the first free GC save slot index).
def xa_air_ra_chk_gc_floor(vregs, i, n, loc_map, floor):
    if (i >= n):
        return floor
    else:
        loc = loc_map.get((al_vec_ref(vregs, i))[0])
        return xa_air_ra_chk_gc_floor(vregs, al_wrap((i + 1)), n, loc_map, (
            al_wrap((nth(1, loc) + 1))
            if (al_truthy(xa_air_ra_gc_slot_p(loc)) and (nth(1, loc) >= floor))
            else floor
        ))

# Indexes a save plan by position.
def xa_air_ra_chk_plan_map(plan, m):
    if (plan is None):
        return m
    else:
        return xa_air_ra_chk_plan_map(tail(plan), map_put(m, head(head(plan)), tail(head(plan))))

# Independent post-allocation soundness verifier checking liveness, R1/R2/R4 invariants, overlaps, alignment, constraints, flags, parcopies, and scrubs.
# Post-RA soundness checker entry point. The arena region pass refuses an ambiguous function by raising, which
# must not escape a verifier whose contract is `(ok-p errs)`, so that case is reported here as an ordinary error.
def xa_air_ra_check_result(mfn, target, res):
    pr = xa_air_ra_arena_cfg_probe(xa_air_ra_mfn_blks(mfn))
    bid = nth(2, pr)
    if (bid is None):
        return xa_air_ra_check_result_core(mfn, target, res, pr)
    else:
        return [None, [("arena-cfg ambiguous region stack at block " + str(bid))]]

# Full post-RA soundness check of one allocation, reached once the arena region CFG probe `pr` is unambiguous.
def xa_air_ra_check_result_core(mfn, target, res, pr):
    order = xa_air_ra_lin_order(mfn)
    liv = xa_air_ra_liveness(mfn, order, 0)
    errs0 = (["liveness worklist truncated before fixpoint"] if (not (nth(3, liv) is None)) else None)
    ivinfo = xa_air_ra_build_intervals(mfn, order, nth(0, liv), nth(1, liv))
    ivs = xa_air_ra_ivinfo_ivs(ivinfo)
    clob_map = xa_air_ra_build_clob_map(
        target,
        xa_air_ra_ivinfo_safepoints(ivinfo),
        xa_air_ra_ivinfo_calls(ivinfo),
        xa_air_ra_ivinfo_clobbers(ivinfo)
    )
    vregs = mfn[2]
    nv = al_len(vregs)
    loc_map = xa_air_ra_res_loc_map(res)
    loc_vec = xa_air_ra_res_loc_vec(res)
    counted_p = xa_air_ra_res_counted_p(res)
    n_gc_slots = xa_air_ra_res_n_gc_slots(res)
    saved_roots = xa_air_ra_res_saved_roots(res)
    saved_rawsave = xa_air_ra_res_saved_rawsave(res)
    saved_fpsave = xa_air_ra_res_saved_fpsave(res)
    k_roots = xa_list_len(saved_roots)
    saved_root_m = xa_air_ra_chk_saved_roots_set(saved_roots, counted_p, {})
    saved_raw_m = xa_air_ra_wl_set_loop(saved_rawsave, {})
    saved_fp_m = xa_air_ra_wl_set_loop(saved_fpsave, {})
    raw_bytes = xa_air_ra_res_raw_bytes(res)
    tot_bytes = xa_air_ra_res_total_frame_bytes(res)
    align = xa_air_ra_tgt_stack_align(target)
    has_catch = al_bool((not (mfn[5] is None)))
    csp_m = xa_air_ra_chk_csp_map(order, mfn[3], xa_air_ra_ivinfo_blk_spans(ivinfo), {})
    has_sp = (
        True
        if (not (mfn[4] is None))
        else (
            True
            if (not (xa_air_ra_ivinfo_safepoints(ivinfo) is None))
            else (has_catch if al_truthy(has_catch) else xa_air_ra_chk_gc_csp_p(map_keys(csp_m), csp_m))
        )
    )
    errs1 = (xa_air_ra_chk_saved_root_slots_order(saved_roots, 0, errs0) if al_truthy(counted_p) else (cons("uncounted frame must have n-gc-slots = 0", errs0) if (not al_num_eq(n_gc_slots, 0)) else errs0))
    errs2 = (
        cons("safepointing/catch function must have counted frame", errs1)
        if (al_truthy(has_sp) and (not al_truthy(counted_p)))
        else errs1
    )
    errs3 = (
        (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                xa_air_ra_chk_all_present(xa_air_ra_tgt_fpsave(target), saved_fp_m, "has-catch fpsave", __th_3)
                        )(xa_air_ra_chk_all_present(xa_air_ra_tgt_rawsave(target), saved_raw_m, "has-catch rawsave", __th_2))
                )(xa_air_ra_chk_all_present(xa_air_ra_tgt_root(target), saved_root_m, "has-catch root", __th_1))
        )(errs2)
        if al_truthy(has_catch)
        else errs2
    )
    errs4 = (
        cons("loc-vec length mismatch", errs3)
        if ((not vecp(loc_vec)) or (not al_num_eq(al_len(loc_vec), nv)))
        else xa_air_ra_chk_loc_vec(vregs, 0, nv, loc_vec, loc_map, errs3)
    )
    chk = xa_air_ra_chk_ivs_loop(ivs, loc_map, target, counted_p, k_roots, n_gc_slots, saved_root_m, saved_raw_m, saved_fp_m, clob_map, {}, {}, errs4)
    buckets = nth(0, chk)
    raw_sizes = xa_air_ra_chk_plan_raw_sizes(xa_air_ra_res_save_plan(res), nth(1, chk))
    errs5 = nth(2, chk)
    rstats = xa_air_ra_chk_sum_raw_sizes(map_keys(raw_sizes), raw_sizes, 0, 0)
    n16 = head(rstats)
    n8 = tail(rstats)
    eff_align = (xa_air_ra_max2(16, align) if (n16 > 0) else align)
    save_raw_bytes = al_wrap((8 * al_wrap(((0 if al_truthy(counted_p) else k_roots) + al_wrap((xa_list_len(saved_rawsave) + xa_list_len(saved_fpsave)))))))
    req_raw = xa_air_ra_align_up(
        al_wrap((al_wrap((16 * n16)) + al_wrap((al_wrap((8 * n8)) + save_raw_bytes)))),
        eff_align
    )
    hdr_gc_bytes = (al_wrap((8 * al_wrap((1 + n_gc_slots)))) if al_truthy(counted_p) else 0)
    errs6 = (
        cons(("raw-bytes not aligned to " + str(eff_align)), errs5)
        if (not al_num_eq((raw_bytes % eff_align), 0))
        else errs5
    )
    errs7 = (
        cons(("raw-bytes too small: " + (str(raw_bytes) + (" < " + str(req_raw)))), errs6)
        if (raw_bytes < req_raw)
        else errs6
    )
    errs8 = (
        cons("total-frame-bytes smaller than hdr+gc+raw", errs7)
        if (tot_bytes < al_wrap((hdr_gc_bytes + raw_bytes)))
        else errs7
    )
    errs9 = (
        cons("A64 total frame bytes not 16-byte aligned", errs8)
        if (al_num_eq(align, 16) and (not al_num_eq((tot_bytes % 16), 0)))
        else errs8
    )
    errs10 = (
        cons("A64 counted GC area not 16-byte aligned", errs9)
        if (al_num_eq(align, 16) and al_truthy(counted_p) and (not al_num_eq((hdr_gc_bytes % 16), 0)))
        else errs9
    )
    errs11 = xa_air_ra_chk_all_buckets(map_keys(buckets), buckets, xa_air_ra_chk_adj_blks(mfn[3], 0, al_len(mfn[3]), {}), xa_air_ra_chk_cc_roots(mfn, order), errs10)
    errs12 = xa_air_ra_chk_moves_flags(xa_air_ra_res_moves(res), xa_air_ra_ivinfo_flag_ranges(ivinfo), errs11)
    errs13 = xa_air_ra_chk_flag_clobs(xa_air_ra_ivinfo_flag_clobs(ivinfo), errs12)
    mv_map = xa_air_ra_chk_index_moves(xa_air_ra_res_moves(res), {})
    errs14 = xa_air_ra_chk_constraints_blks(mfn[3], order, xa_air_ra_ivinfo_blk_spans(ivinfo), loc_map, mv_map, errs13)
    errs15 = xa_air_ra_chk_parcopies(xa_air_ra_res_parcopies(res), errs14)
    plan = xa_air_ra_res_save_plan(res)
    owned_m = xa_air_ra_chk_owned_slots(vregs, 0, nv, loc_map, {})
    gc_floor = xa_air_ra_chk_gc_floor(vregs, 0, nv, loc_map, k_roots)
    acfg_id_map = nth(0, pr)
    acfg_arena_in = nth(1, pr)
    acfg_cstk_in = nth(3, pr)
    prec = xa_air_ra_chk_precise_blks(order, mfn[3], xa_air_ra_ivinfo_blk_spans(ivinfo), nth(0, liv), nth(1, liv), acfg_cstk_in, loc_map, xa_air_ra_build_vrep_map(vregs, 0, nv, {}), target, counted_p, xa_air_ra_chk_plan_map(plan, {}), xa_air_ra_chk_cc_roots(mfn, order), {}, errs15)
    errs16a = xa_air_ra_chk_arena_exits(xa_air_ra_ivinfo_arena_exits(ivinfo), xa_air_ra_res_scrub_plan(res), ivs, loc_map, target, tail(prec), head(prec))
    errs16 = (
        errs16a
        if al_num_eq(al_len(acfg_id_map), 0)
        else xa_air_ra_chk_arena_cfg_blks(order, xa_air_ra_mfn_blks(mfn), al_len(xa_air_ra_mfn_blks(mfn)), acfg_id_map, acfg_arena_in, acfg_cstk_in, errs16a)
    )
    errs18 = xa_air_ra_chk_save_plan(plan, -1, csp_m, gc_floor, n_gc_slots, owned_m, target, errs16)
    errs19 = (
        xa_air_ra_chk_a64_csp_blks(mfn[3], 0, al_len(mfn[3]), counted_p, plan, errs18)
        if al_equal(xa_air_ra_tgt_name(target), "aarch64")
        else errs18
    )
    final_errs = reverse(errs19)
    return [al_bool((final_errs is None)), final_errs]

# AArch64 cold-safepoint kinds (W13-A): every MIR flag-256 instruction of blocks [i, n) is a flag-257 `l.alloc` or a
# clobber-free `call` / `call.u` / `call.rt` that kept its safepoint and call bits (never `call.clo`, `call.ext*`, a
# `nogc` or NHR-demoted call), and a plan holding a GC save slot needs a counted frame.
def xa_air_ra_chk_a64_csp_blks(blks, i, n, counted_p, plan, errs):
    if (i >= n):
        if ((not al_truthy(counted_p)) and al_truthy(xa_air_ra_chk_plan_has_gc_p(plan))):
            return cons("A64 cold-safepoint save plan holds a GC save slot in an uncounted frame", errs)
        else:
            return errs
    else:
        ms = (al_vec_ref(blks, i))[4]
        return xa_air_ra_chk_a64_csp_blks(blks, al_wrap((i + 1)), n, counted_p, plan, xa_air_ra_chk_a64_csp_insts(ms, 0, al_len(ms), errs))

# Per-instruction body of xa-air-ra-chk-a64-csp-blks over minsts[i, n).
def xa_air_ra_chk_a64_csp_insts(ms, i, n, errs):
    if (i >= n):
        return errs
    else:
        mi = al_vec_ref(ms, i)
        op = mi[0]
        fl = mi[4]
        bad = (
            al_bool((not al_num_eq((fl & 256), 0))) and
            al_bool((not al_truthy((
                al_bool(al_num_eq((fl & 259), 257))
                if al_equal(op, "l.alloc")
                else (
                    (al_equal(op, "call") or (al_equal(op, "call.u") or al_equal(op, "call.rt"))) and
                    (al_bool(al_num_eq((fl & 3), 3)) and al_bool((mi[3] is None)))
                )
            ))))
        )
        return xa_air_ra_chk_a64_csp_insts(ms, al_wrap((i + 1)), n, (
            cons(("A64 cold safepoint on an ineligible instruction: " + str(op)), errs)
            if al_truthy(bad)
            else errs
        ))

# True when a save plan `((pos (reg save-loc rk) ...) ...)` uses a GC save slot.
def xa_air_ra_chk_plan_has_gc_p(plan):
    if (plan is None):
        return None
    elif al_truthy(xa_air_ra_chk_ents_have_gc_p(tail(head(plan)))):
        return True
    else:
        return xa_air_ra_chk_plan_has_gc_p(tail(plan))

# True when one position's save entries use a GC save slot.
def xa_air_ra_chk_ents_have_gc_p(ents):
    if (ents is None):
        return None
    elif al_truthy(xa_air_ra_gc_slot_p(nth(1, head(ents)))):
        return True
    else:
        return xa_air_ra_chk_ents_have_gc_p(tail(ents))

# Removes the occupancy entry for `vid` from `occ`.
# local
def xa_air_ra_occ_drop_vid(occ, vid: int, acc):
    if (occ is None):
        return reverse(acc)
    elif al_num_eq(tail(tail(head(occ)))[0], vid):
        return xa_rev_prepend(acc, tail(occ))
    else:
        return xa_air_ra_occ_drop_vid(tail(occ), vid, cons(head(occ), acc))

# True when any vreg in `ps` is currently assigned register name `reg-s` in `loc-map`.
# local
def xa_air_ra_recoal_has_reg_p(ps, reg_s, loc_map):
    if (ps is None):
        return None
    elif al_equal(loc_map.get(head(ps)), reg_s):
        return True
    else:
        return xa_air_ra_recoal_has_reg_p(tail(ps), reg_s, loc_map)

# Looks up total edge weight of register index `r` in `(idx . w)` list `ws` (0 if absent).
# local
def xa_air_ra_recoal_reg_w(ws, r: int) -> int:
    if (ws is None):
        return 0
    elif al_num_eq(head(head(ws)), r):
        return tail(head(ws))
    else:
        return xa_air_ra_recoal_reg_w(tail(ws), r)

# Picks the heaviest register `r != cur` from `(idx . w)` list `ws` beating `best-w` that fits `rs` without soft hit.
# local
def xa_air_ra_recoal_best(ws, cur: int, occ, rs, softv, vid: int, best: int, best_w: int) -> int:
    if (ws is None):
        return best
    else:
        r = head(head(ws))
        w = tail(head(ws))
        if ((not al_num_eq(r, cur)) and
            (w > best_w) and
            al_truthy(xa_air_ra_lx_fits_all_p(al_vec_ref(occ, r), rs)) and
            ((softv is None) or
                (al_vec_ref(softv, r) is None) or
                (not al_truthy(xa_air_ra_soft_hit_p(al_vec_ref(softv, r), vid, rs))))):
            return xa_air_ra_recoal_best(tail(ws), cur, occ, rs, softv, vid, r, w)
        else:
            return xa_air_ra_recoal_best(tail(ws), cur, occ, rs, softv, vid, best, best_w)

# Post-scan weighted edge-copy re-coalescing: moves non-fixed intervals (whose tie hints are unsatisfied and have no
# coalesced tie-child) into an already-used `ein`/`eout` partner register strictly increasing total coalesced edge weight.
def xa_air_ra_lx_recoal_loop(ivs, cx, loc_map, occ, used: int):
    if (ivs is None):
        return loc_map
    else:
        iv = head(ivs)
        vid = iv[0]
        ein = xa_air_ra_iv_ein(iv)
        eout = xa_air_ra_iv_eout(iv)
        ecw = (cx[14] if (al_len(cx) > 14) else None)
        cur_s = (
            loc_map.get(vid)
            if ((not (ecw is None)) and
                ((not (ein is None)) or (not (eout is None))) and
                (iv[2] >= 0) and
                (iv[6] is None) and
                (xa_air_ra_iv_croot(iv) is None))
            else None
        )
        t0 = iv[7]
        t2 = xa_air_ra_iv_tied2(iv)
        if ((not stringp(cur_s)) or
            ((not (t0 is None)) and al_equal(loc_map.get(t0), cur_s)) or
            ((not (t2 is None)) and al_equal(loc_map.get(t2), cur_s)) or
            ((al_len(cx) > 16) and al_truthy(xa_air_ra_recoal_has_reg_p(cx[16].get(vid), cur_s, loc_map)))):
            return xa_air_ra_lx_recoal_loop(tail(ivs), cx, loc_map, occ, used)
        else:
            code = xa_air_ra_lx_cand_code(iv, cx[3])
            cur = cx[5].get(cur_s)
            pmask = cx[7]
            cmask = (0 if (code is None) else (xa_air_ra_bm_andnot(pmask[1], pmask[0]) if (al_num_eq(code, 1) and (xa_air_ra_iv_class(iv) in cx[13])) else al_vec_ref(pmask, code)))
            elig = (
                0
                if ((code is None) or (cur is None))
                else (xa_air_ra_bm_andnot(cmask, xa_air_ra_lx_clob_mask(iv, cx)) & used)
            )
            rs = xa_air_ra_iv_ranges(iv)
            wmask = (0 if al_num_eq(elig, 0) else (elig | al_wrap((1 << (cur & 63)))))
            ws = (
                None
                if al_num_eq(elig, 0)
                else xa_air_ra_pw_add(
                    eout,
                    vid,
                    None,
                    loc_map,
                    cx[5],
                    ecw,
                    wmask,
                    xa_air_ra_pw_add(ein, vid, True, loc_map, cx[5], ecw, wmask, None)
                )
            )
            cw = (0 if (ws is None) else xa_air_ra_recoal_reg_w(ws, cur))
            r = (-1 if (ws is None) else xa_air_ra_recoal_best(ws, cur, occ, rs, cx[11], vid, -1, cw))
            if (r < 0):
                return xa_air_ra_lx_recoal_loop(tail(ivs), cx, loc_map, occ, used)
            else:
                occ1 = vec_set(occ, cur, xa_air_ra_occ_drop_vid(al_vec_ref(occ, cur), vid, None))
                occ2 = vec_set(occ1, r, cons(cons(iv[3], cons(rs, iv)), al_vec_ref(occ1, r)))
                return xa_air_ra_lx_recoal_loop(tail(ivs), cx, map_put(loc_map, vid, al_vec_ref(cx[4], r)), occ2, used)

# True when MIR instruction `mi` defines `cv` as a branch-fusible compare, fcmp, or overflow/carry flag.
# local
def xa_air_ra_fused_cmp_def_p(mi, cv: int) -> bool:
    op = mi[0]
    ds = mi[2]
    if (pairp(ds) and (tail(ds) is None) and al_num_eq(head(ds)[1], cv)):
        return (
            al_equal(op, "l.ult") or
            (
                al_equal(op, "l.lt") or
                (
                    al_equal(op, "l.eq") or
                    (
                        al_equal(op, "l.ne") or
                        (
                            al_equal(op, "l.gt") or
                            (
                                al_equal(op, "l.ge") or
                                (
                                    al_equal(op, "l.le") or
                                    (
                                        al_equal(op, "l.ule") or
                                        (al_equal(op, "l.ugt") or (al_equal(op, "l.uge") or al_equal(op, "l.fcmp")))
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    elif (pairp(ds) and pairp(tail(ds)) and al_num_eq(head(tail(ds))[1], cv)):
        return (
            al_equal(op, "l.add.ovf") or
            (
                al_equal(op, "l.sub.ovf") or
                (al_equal(op, "l.mul.ovf") or (al_equal(op, "l.add.c") or al_equal(op, "l.sub.c")))
            )
        )
    else:
        return None

# Discounts pure-immediate x86-64 `l.add` constants (`uses == nil`, weight <= 450) so live loop values beat remat constants.
# local
# !unique: wm: !i64-vec, -> !i64-vec
def xa_air_ra_wv_const_insts(minsts, i: int, n: int, wm: list[int]) -> list[int]:
    if (i >= n):
        return wm
    else:
        mi = al_vec_ref(minsts, i)
        ds = mi[2]
        v = (
            head(ds)[1]
            if ((mi[1] is None) and pairp(ds) and (tail(ds) is None) and al_equal(mi[0], "l.add"))
            else -1
        )
        c = (al_vec_ref(wm, v) if (numberp(v) and (v >= 0) and (v < al_len(wm))) else 0)
        return xa_air_ra_wv_const_insts(minsts, al_wrap((i + 1)), n, (i64_vec_set(wm, v, xa_air_ra_max2(1, (c >> 4))) if ((c > 0) and (c <= 450)) else wm))

# Zeros spill weight for single-use branch-fused `b1` flags (`cmp/fcmp/ovf + br`) and discounts x86-64 `l.add` constants.
# local
# !unique: wm: !i64-vec, -> !i64-vec
def xa_air_ra_wv_post_blks(ord, blks, dv, x64_p, wm: list[int]) -> list[int]:
    if (ord is None):
        return wm
    else:
        bid = head(ord)
        blk = al_vec_ref(blks, bid)
        ms = blk[4]
        nm = al_len(ms)
        bw = xa_air_ra_w_blk_bw(blk, bid, dv)
        w1: list[int] = (xa_air_ra_wv_const_insts(ms, 0, nm, wm) if al_truthy(x64_p) else wm)  # !unique
        tm = (al_vec_ref(ms, al_wrap((nm - 1))) if (nm >= 2) else None)
        tus = (tm[1] if ((not (tm is None)) and al_equal(tm[0], "br")) else None)
        cv = (head(tus)[1] if (pairp(tus) and (tail(tus) is None)) else -1)
        zero_p = (
            (
                (
                    (
                        xa_air_ra_fused_cmp_def_p(al_vec_ref(ms, al_wrap((nm - 2))), cv)
                        if al_num_eq(al_vec_ref(w1, cv), al_wrap((bw * 2)))
                        else None
                    )
                    if (cv < al_len(w1))
                    else None
                )
                if (cv >= 0)
                else None
            )
            if numberp(cv)
            else None
        )
        return xa_air_ra_wv_post_blks(tail(ord), blks, dv, x64_p, (i64_vec_set(w1, cv, 0) if al_truthy(zero_p) else w1))

# Computes target-aware loop-depth spill weights (fused-`b1` zeroing and x86-64 const decay before `pwf_` downweight).
def xa_air_ra_compute_weights_impl(order, blks, vregs, target):
    dv = xa_air_ra_loop_depths(order, blks)
    n = (xa_air_ra_w_dense_len(vregs, 0, al_len(vregs), 0) if vecp(vregs) else -1)
    if (n < 0):
        return xa_air_ra_w_blks(order, blks, dv, {})
    else:
        return xa_air_ra_wv_depri_pwf(
            vregs,
            0,
            al_len(vregs),
            xa_air_ra_wv_post_blks(order, blks, dv, (al_bool((not (target is None))) and al_equal(xa_air_ra_tgt_name(target), "x86-64")), xa_air_ra_wv_blks(order, blks, dv, ([0] * n)))
        )

