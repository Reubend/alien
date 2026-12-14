# [Alien pure view (python) | 100 fns, 0 structs | 0 effectful]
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

# Write tagged nil into RA-scheduled dead GC slots before arena exit so stale arena pointers are not evacuated.
def xa_be_x64_emit_scrub_list(locs, fr, st):
    if (locs is None):
        return st
    else:
        xloc = xa_be_x64_resolve_loc(head(locs), fr)
        return xa_be_x64_emit_scrub_list(tail(locs), fr, xa_be_x64_store_const_xloc(xloc, [sym("imm-nil")], None, None, st))

# Look up the list of GC locations to scrub at a given arena-exit instruction position.
def xa_be_x64_find_scrub_locs(ae_pos, plan):
    if (plan is None):
        return None
    elif al_num_eq(nth(0, head(plan)), ae_pos):
        return nth(1, head(plan))
    else:
        return xa_be_x64_find_scrub_locs(ae_pos, tail(plan))

# Mark every GC slot index whose interval spans linear position `t-pos` into `live-m`.
# local
def xa_be_x64_live_gc_at_ivs(ivs, t_pos, loc_map, live_m):
    if (ivs is None):
        return live_m
    else:
        iv = head(ivs)
        s = iv[2]
        e = iv[3]
        if ((s <= t_pos) and (e >= t_pos)):
            loc = loc_map.get(iv[0])
            if al_truthy(xa_air_ra_gc_slot_p(loc)):
                return xa_be_x64_live_gc_at_ivs(tail(ivs), t_pos, loc_map, map_put(live_m, nth(1, loc), True))
            else:
                return xa_be_x64_live_gc_at_ivs(tail(ivs), t_pos, loc_map, live_m)
        else:
            return xa_be_x64_live_gc_at_ivs(tail(ivs), t_pos, loc_map, live_m)

# Mark every GC slot index assigned to a target block parameter of `dblk` into `live-m`.
# local
def xa_be_x64_live_gc_bparams(bparams, vmap, loc_map, live_m):
    if (bparams is None):
        return live_m
    else:
        vid = xa_air_ra_vmap_get(vmap, xa_air_v_param_name(head(bparams)))
        loc = (None if (vid is None) else loc_map.get(vid))
        if al_truthy(xa_air_ra_gc_slot_p(loc)):
            return xa_be_x64_live_gc_bparams(tail(bparams), vmap, loc_map, map_put(live_m, nth(1, loc), True))
        else:
            return xa_be_x64_live_gc_bparams(tail(bparams), vmap, loc_map, live_m)

# Collect dead `(gc-slot k)` locations for `k` in `[k-lo, k-hi)` that were written in the loop (`written-m`) and dead at entry (`live-m`).
# local
def xa_be_x64_collect_dead_gc(k, k_hi, live_m, written_m, acc):
    if (k >= k_hi):
        return reverse(acc)
    else:
        return xa_be_x64_collect_dead_gc(al_wrap((k + 1)), k_hi, live_m, written_m, (cons([sym("gc-slot"), k], acc) if ((k in written_m) and (not (k in live_m))) else acc))

# Return true when any block-reference operand (or switch case arm, resolved through `bjoin-m`) targets `tgt-name`.
# local
def xa_be_x64_args_hit_blk_p(args, tgt_name, bjoin_m):
    if (not pairp(args)):
        return None
    else:
        a = head(args)
        tg = (xa_air_v_op_tag(a) if (pairp(a) or vecp(a)) else None)
        br0 = (a if al_eq(tg, sym("blk-ref")) else (xa_air_v_op_arg2(a) if (al_eq(tg, sym("sw-arm")) and
            (pairp(xa_air_v_op_arg2(a)) or vecp(xa_air_v_op_arg2(a))) and
            al_eq(xa_air_v_op_tag(xa_air_v_op_arg2(a)), sym("blk-ref"))) else None))
        br1 = (br0 if ((br0 is None) or (bjoin_m is None)) else xa_be_x64_resolve_bref(br0, bjoin_m, 6))
        if ((not (br1 is None)) and al_equal(xa_air_v_op_arg1(br1), tgt_name)):
            return True
        else:
            return xa_be_x64_args_hit_blk_p(tail(args), tgt_name, bjoin_m)

# Find the maximum linear end position among backedge source blocks (`start >= t-pos`) branching to `tgt-name`.
# local
def xa_be_x64_loop_max_end(blks, idx, nblks, tgt_name, t_pos, blk_spans, bjoin_m, best):
    if (idx >= nblks):
        return best
    else:
        blk = xa_air_v_blk_at(blks, idx)
        sp = blk_spans.get(idx)
        tm = xa_air_blk_term(blk)
        best1 = (
            tail(sp)
            if (pairp(sp) and
                (not (tm is None)) and
                (head(sp) >= t_pos) and
                (tail(sp) > best) and
                al_truthy(xa_be_x64_args_hit_blk_p(xa_air_term_args(tm), tgt_name, bjoin_m)))
            else best
        )
        return xa_be_x64_loop_max_end(blks, al_wrap((idx + 1)), nblks, tgt_name, t_pos, blk_spans, bjoin_m, best1)

# Return true when any GC safepoint position in `sps` falls within `[lo, hi)`.
# local
def xa_be_x64_has_sp_in_range_p(sps, lo, hi):
    if (not pairp(sps)):
        return None
    elif (head(sps) >= hi):
        return None
    elif (head(sps) >= lo):
        return True
    else:
        return xa_be_x64_has_sp_in_range_p(tail(sps), lo, hi)

# Return true when `valtbl` proves vreg `nm` can only hold a non-pointer immediate (`fix`, `bool`, or `nil`).
# local
def xa_be_x64_val_imm_p(nm, valtbl):
    ent = xa_air_v_val_entry(nm, valtbl)
    if (ent is None):
        return None
    else:
        fs = nth(2, ent)
        return al_or(
            xa_air_v_has_fact_p(fs, "fix"),
            lambda: al_or(xa_air_v_has_fact_p(fs, "bool"), lambda: xa_air_v_has_fact_p(fs, "nil"))
        )

# Return true when runtime helper `rtn` always returns a boxed non-pointer immediate `val` (fixnum, bool, or nil).
# local
def xa_be_x64_rt_imm_ret_p(rtn):
    return (
        al_equal(rtn, "rt_b_bytes_scan_atom") or
        (
            al_equal(rtn, "rt_b_bytes_skip_ws") or
            (
                al_equal(rtn, "rt_b_bytes_find_byte") or
                (
                    al_equal(rtn, "rt_b_bytes_find_byte_in") or
                    (
                        al_equal(rtn, "rt_b_bytes_find_html_special") or
                        (al_equal(rtn, "rt_b_equal") or al_equal(rtn, "rt_b_len"))
                    )
                )
            )
        )
    )

# Return true when AIR-L instruction `ins` unconditionally produces a boxed non-pointer immediate `val` (61-bit fixnum/bool/nil).
# local
def xa_be_x64_inst_imm_val_p(ins):
    op = str(xa_air_inst_op(ins))
    args = xa_air_inst_args(ins)
    if al_equal(op, "l.fix.word"):
        return True
    elif al_equal(op, "h.const"):
        return (
            (
                lambda tg:
                    (
                        True
                        if al_eq(tg, sym("imm-bool"))
                        else (
                            True
                            if al_eq(tg, sym("imm-nil"))
                            else (
                                (
                                    lambda k:
                                        ((xa_be_x64_fixnum_fits(k) if (not f64p(k)) else None) if numberp(k) else None)
                                )(xa_air_v_op_arg1(head(args)))
                                if al_eq(tg, sym("imm-i"))
                                else None
                            )
                        )
                    )
            )(xa_air_v_op_tag(head(args)))
            if pairp(args)
            else None
        )
    elif al_equal(op, "call.rt"):
        return (
            (
                xa_be_x64_rt_imm_ret_p(str(xa_air_v_op_arg1(head(args))))
                if al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym"))
                else None
            )
            if pairp(args)
            else None
        )
    else:
        return None

# Seed `name -> t` for single-dst `val` instructions in `insts[i..n)` guaranteed to produce an immediate `val`.
# local
def xa_be_x64_imm_seed_insts(insts, i: int, n: int, nm_m):
    if (i >= n):
        return nm_m
    else:
        ins = al_vec_ref(insts, i)
        ds = xa_air_inst_dsts(ins)
        m1 = (
            map_put(nm_m, xa_air_v_dst_name(head(ds)), True)
            if (pairp(ds) and
                (tail(ds) is None) and
                al_equal(str(xa_air_v_param_type(head(ds))), "val") and
                al_truthy(xa_be_x64_inst_imm_val_p(ins)))
            else nm_m
        )
        return xa_be_x64_imm_seed_insts(insts, al_wrap((i + 1)), n, m1)

# Seed `name -> t` from instruction producers across `blks[b..nb)`.
# local
def xa_be_x64_imm_seed_blks(blks, b: int, nb: int, nm_m):
    if (b >= nb):
        return nm_m
    else:
        is_ = xa_air_blk_insts(xa_air_v_blk_at(blks, b))
        return xa_be_x64_imm_seed_blks(blks, al_wrap((b + 1)), nb, xa_be_x64_imm_seed_insts(is_, 0, al_len(is_), nm_m))

# Return true when operand `op` is a known non-pointer immediate `val` (61-bit fixnum, bool, nil, or in `nm-m`).
def xa_be_x64_imm_op_p(op, nm_m):
    tg = xa_air_v_op_tag(op)
    if al_eq(tg, sym("var")):
        return al_bool((xa_air_v_op_arg1(op) in nm_m))
    elif (al_eq(tg, sym("imm-bool")) or al_eq(tg, sym("imm-nil"))):
        return True
    elif al_eq(tg, sym("imm-i")):
        k = xa_air_v_op_arg1(op)
        return ((xa_be_x64_fixnum_fits(k) if (not f64p(k)) else None) if numberp(k) else None)
    else:
        return None

# Record incoming edge operands of `bref` against block `blk`'s params: mark `bad-m` for any non-immediate arg and `seen-m` for seen params.
# local
def xa_be_x64_imm_edge_ps(ps, ops, nm_m, seen_m, bad_m):
    if ((ps is None) or (ops is None)):
        return cons(seen_m, bad_m)
    else:
        pnm = xa_air_v_param_name(head(ps))
        ok = xa_be_x64_imm_op_p(head(ops), nm_m)
        return xa_be_x64_imm_edge_ps(tail(ps), tail(ops), nm_m, map_put(seen_m, pnm, True), (bad_m if al_truthy(ok) else map_put(bad_m, pnm, True)))

# Scan terminator args `targs` for block references and update `(seen-m . bad-m)`.
# local
def xa_be_x64_imm_targs(targs, blks, blkidx, nm_m, seen_m, bad_m):
    if (not pairp(targs)):
        return cons(seen_m, bad_m)
    else:
        a = head(targs)
        tg = (xa_air_v_op_tag(a) if (pairp(a) or vecp(a)) else None)
        br = (a if al_eq(tg, sym("blk-ref")) else (xa_air_v_op_arg2(a) if ((al_eq(tg, sym("sw-arm")) or al_eq(tg, sym("case"))) and
            (pairp(xa_air_v_op_arg2(a)) or vecp(xa_air_v_op_arg2(a))) and
            al_eq(xa_air_v_op_tag(xa_air_v_op_arg2(a)), sym("blk-ref"))) else None))
        sb = (
            cons(seen_m, bad_m)
            if (br is None)
            else (
                lambda bid:
                    (
                        cons(seen_m, bad_m)
                        if (bid is None)
                        else xa_be_x64_imm_edge_ps(xa_air_blk_params(xa_air_v_blk_at(blks, bid)), xa_air_v_op_arg2(br), nm_m, seen_m, bad_m)
                    )
            )(blkidx.get(xa_air_v_op_arg1(br)))
        )
        return xa_be_x64_imm_targs(tail(targs), blks, blkidx, nm_m, head(sb), tail(sb))

# Scan all terminators in `blks[b..nb)` to build `(seen-m . bad-m)` for block-param immediate propagation.
# local
def xa_be_x64_imm_scan_edges(blks, b: int, nb: int, blkidx, nm_m, seen_m, bad_m):
    if (b >= nb):
        return cons(seen_m, bad_m)
    else:
        tm = xa_air_blk_term(xa_air_v_blk_at(blks, b))
        sb = (
            cons(seen_m, bad_m)
            if (tm is None)
            else xa_be_x64_imm_targs(xa_air_term_args(tm), blks, blkidx, nm_m, seen_m, bad_m)
        )
        return xa_be_x64_imm_scan_edges(blks, al_wrap((b + 1)), nb, blkidx, nm_m, head(sb), tail(sb))

# Promote `val` block params in `ps` that have >=1 incoming edge (`seen-m`) and zero non-imm edges (`bad-m`) into `nm-m`.
# local
def xa_be_x64_imm_prom_ps(ps, seen_m, bad_m, nm_m, chg):
    if (ps is None):
        return cons(nm_m, chg)
    else:
        p = head(ps)
        pnm = xa_air_v_param_name(p)
        add = (
            al_equal(str(xa_air_v_param_type(p)), "val") and
            (al_bool((not (pnm in nm_m))) and (al_bool((pnm in seen_m)) and al_bool((not (pnm in bad_m)))))
        )
        return xa_be_x64_imm_prom_ps(tail(ps), seen_m, bad_m, (map_put(nm_m, pnm, True) if al_truthy(add) else nm_m), (chg if al_truthy(chg) else add))

# Promote eligible non-entry non-handler block params across `blks[b..nb)`.
# local
def xa_be_x64_imm_prom_blks(blks, b: int, nb: int, seen_m, bad_m, nm_m, chg):
    if (b >= nb):
        return cons(nm_m, chg)
    else:
        blk = xa_air_v_blk_at(blks, b)
        r = (
            cons(nm_m, chg)
            if (al_num_eq(b, 0) or al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")))
            else xa_be_x64_imm_prom_ps(xa_air_blk_params(blk), seen_m, bad_m, nm_m, chg)
        )
        return xa_be_x64_imm_prom_blks(blks, al_wrap((b + 1)), nb, seen_m, bad_m, head(r), tail(r))

# Bounded fixpoint propagating non-pointer immediate `val` proofs into merge block parameters.
# local
def xa_be_x64_imm_prop_loop(blks, nb: int, blkidx, nm_m, fuel: int):
    if (fuel <= 0):
        return nm_m
    else:
        sb = xa_be_x64_imm_scan_edges(blks, 0, nb, blkidx, nm_m, {}, {})
        pr = xa_be_x64_imm_prom_blks(blks, 1, nb, head(sb), tail(sb), nm_m, None)
        if al_truthy(tail(pr)):
            return xa_be_x64_imm_prop_loop(blks, nb, blkidx, head(pr), al_wrap((fuel - 1)))
        else:
            return head(pr)

# Seed `name -> t` from `valtbl` facts across `ks`.
# local
def xa_be_x64_imm_seed_vt(ks, valtbl, nm_m):
    if (ks is None):
        return nm_m
    else:
        nm = head(ks)
        return xa_be_x64_imm_seed_vt(tail(ks), valtbl, (map_put(nm_m, nm, True) if al_truthy(xa_be_x64_val_imm_p(nm, valtbl)) else nm_m))

# Mark any `vid` that has at least one coalesced SSA name in `ks` NOT proven immediate (`nm-m`) into `bad-v`.
# local
def xa_be_x64_imm_bad_vids(ks, nm_m, vmap, bad_v):
    if (ks is None):
        return bad_v
    else:
        nm = head(ks)
        b1 = (
            bad_v
            if (nm in nm_m)
            else (
                lambda vid:
                    (bad_v if (vid is None) else map_put(bad_v, vid, True))
            )(xa_air_ra_vmap_get(vmap, nm))
        )
        return xa_be_x64_imm_bad_vids(tail(ks), nm_m, vmap, b1)

# Convert `name -> t` map `nm-m` into `vid -> t` via `vmap`, excluding any `vid` in `bad-v` (coalesced with a non-imm name).
# local
def xa_be_x64_imm_to_vids(ks, vmap, bad_v, m):
    if (ks is None):
        return m
    else:
        vid = xa_air_ra_vmap_get(vmap, head(ks))
        return xa_be_x64_imm_to_vids(tail(ks), vmap, bad_v, (m if ((vid is None) or (vid in bad_v)) else map_put(m, vid, True)))

# Build `vid -> t` for all `val` vregs in `air-fn` where EVERY SSA name mapped to `vid` is a proven immediate (`fix`/`bool`/`nil`).
# local
def xa_be_x64_imm_vid_map(air_fn, vmap):
    valtbl = xa_air_fn_valtbl(air_fn)
    valord = xa_air_fn_valord(air_fn)
    blks = xa_air_fn_blocks(air_fn)
    nb = xa_air_v_nblks(blks)
    m0 = xa_be_x64_imm_seed_vt(valord, valtbl, {})
    m1 = xa_be_x64_imm_seed_blks(blks, 0, nb, m0)
    m2 = xa_be_x64_imm_prop_loop(blks, nb, xa_air_fn_blkidx(air_fn), m1, 4)
    bad0 = xa_be_x64_imm_bad_vids(valord, m2, vmap, {})
    bad1 = xa_be_x64_imm_bad_vids(map_keys(valtbl), m2, vmap, bad0)
    bad2 = xa_be_x64_imm_bad_vids(map_keys(vmap), m2, vmap, bad1)
    return xa_be_x64_imm_to_vids(map_keys(m2), vmap, bad2, {})

# Mark every physical `(gc-slot k)` that is assigned ANY interval across the entire function not proven immediate in `imm-m`.
# A slot absent from `nonimm-slot-m` is initialized to `nil` at entry and can only ever receive immediate values anywhere in the function.
# local
def xa_be_x64_nonimm_gc_slots(ivs, loc_map, imm_m, nonimm_m):
    if (ivs is None):
        return nonimm_m
    else:
        vid = head(ivs)[0]
        loc = loc_map.get(vid)
        m1 = (
            map_put(nonimm_m, nth(1, loc), True)
            if (al_truthy(xa_air_ra_gc_slot_p(loc)) and (not (vid in imm_m)))
            else nonimm_m
        )
        return xa_be_x64_nonimm_gc_slots(tail(ivs), loc_map, imm_m, m1)

# Mark every physical `(gc-slot k)` written inside `(lo, hi]` that may ever hold a heap pointer (`nonimm-slot-m`) into `wr-m`.
# local
def xa_be_x64_written_gc_in_loop(ivs, lo, hi, loc_map, nonimm_slot_m, wr_m):
    if (ivs is None):
        return wr_m
    else:
        iv = head(ivs)
        vid = iv[0]
        s = iv[2]
        if ((s > lo) and (s <= hi)):
            loc = loc_map.get(vid)
            if (al_truthy(xa_air_ra_gc_slot_p(loc)) and (nth(1, loc) in nonimm_slot_m)):
                return xa_be_x64_written_gc_in_loop(tail(ivs), lo, hi, loc_map, nonimm_slot_m, map_put(wr_m, nth(1, loc), True))
            else:
                return xa_be_x64_written_gc_in_loop(tail(ivs), lo, hi, loc_map, nonimm_slot_m, wr_m)
        else:
            return xa_be_x64_written_gc_in_loop(tail(ivs), lo, hi, loc_map, nonimm_slot_m, wr_m)

# Return dead `(gc-slot k)` locations (excluding callee-saved root slots) to scrub on an edge into a `"loop-header"` block,
# ONLY when full RA ran (`mode != 'fast`) and `[t-pos, loop-end)` has a GC safepoint and writes to a GC slot that may hold a heap pointer.
def xa_be_x64_backedge_scrub_locs(bref, air_fn, ctx):
    fr = al_at(ctx, 4)
    ra_res = al_at(ctx, 5)
    n_gc = xa_be_x64_fr_n_gc_ra(fr)
    k_roots = xa_list_len(xa_be_x64_fr_saved_roots(fr))
    if ((not al_truthy(xa_be_x64_fr_counted_p(fr))) or
        (n_gc <= k_roots) or
        al_eq(xa_air_ra_res_mode(ra_res), sym("fast"))):
        return None
    else:
        tgt_name = xa_air_v_op_arg1(bref)
        dst_bid = (al_at(ctx, 7)).get(tgt_name)
        blks = xa_air_fn_blocks(air_fn)
        dblk = xa_air_v_blk_at(blks, dst_bid)
        battrs = xa_air_blk_attrs(dblk)
        if (not (pairp(battrs) and al_truthy(xa_air_v_has_attr_p(battrs, "loop-header")))):
            return None
        else:
            ivinfo = xa_air_ra_res_ivinfo(ra_res)
            blk_spans = (None if (ivinfo is None) else xa_air_ra_ivinfo_blk_spans(ivinfo))
            sp = (None if (blk_spans is None) else blk_spans.get(dst_bid))
            if (sp is None):
                return None
            else:
                t_pos = head(sp)
                bjoin_m = (al_at(ctx, 9) if (al_len(ctx) > 9) else None)
                loop_end = xa_be_x64_loop_max_end(blks, 0, xa_air_v_nblks(blks), tgt_name, t_pos, blk_spans, bjoin_m, tail(sp))
                if (not (al_truthy(xa_be_x64_has_sp_in_range_p(xa_air_ra_ivinfo_safepoints(ivinfo), t_pos, loop_end)) or
                    al_truthy(xa_be_x64_has_sp_in_range_p(xa_air_ra_ivinfo_csps(ivinfo), t_pos, loop_end)))):
                    return None
                else:
                    ivs = xa_air_ra_ivinfo_ivs(ivinfo)
                    loc_map = al_at(ctx, 2)
                    imm_m = xa_be_x64_imm_vid_map(air_fn, al_at(ctx, 3))
                    nonimm_m = xa_be_x64_nonimm_gc_slots(ivs, loc_map, imm_m, {})
                    wr_m = xa_be_x64_written_gc_in_loop(ivs, t_pos, loop_end, loc_map, nonimm_m, {})
                    if al_num_eq(al_len(wr_m), 0):
                        return None
                    else:
                        live0 = xa_be_x64_live_gc_at_ivs(ivs, t_pos, loc_map, {})
                        live1 = xa_be_x64_live_gc_bparams(xa_air_blk_params(dblk), al_at(ctx, 3), loc_map, live0)
                        return xa_be_x64_collect_dead_gc(k_roots, n_gc, live1, wr_m, None)

# Copy evacuated multi-value results out of GC staging slots into h.arena.exit destinations.
def xa_be_x64_move_stage_to_dsts(dsts, idx, argc, fr, loc_map, vmap, st):
    if (dsts is None):
        return st
    else:
        d = head(dsts)
        xloc = xa_be_x64_vreg_loc(xa_air_v_dst_name(d), loc_map, vmap, fr)
        st1 = (
            xa_be_x64_mov_xloc(xloc, cons(sym("mem"), xa_be_x64_stage_slot_off(fr, idx)), fr, st)
            if (idx < argc)
            else xa_be_x64_store_const_xloc(xloc, [sym("imm-nil")], None, None, st)
        )
        return xa_be_x64_move_stage_to_dsts(tail(dsts), al_wrap((idx + 1)), argc, fr, loc_map, vmap, st1)

# Lower h.arena.exit: scrub dead arena refs and call rt_arena_exit (single) or stage + rt_arena_exit_mv (multi).
def xa_be_x64_emit_arena_exit(dsts, args, ipos, ra_res, loc_map, vmap, fr, data_map, st):
    nd = xa_list_len(dsts)
    slocs = xa_be_x64_find_scrub_locs(ipos, xa_air_ra_res_scrub_plan(ra_res))
    if (nd <= 1):
        st1 = (
            xa_be_x64_load_op_gpr(head(args), 7, loc_map, vmap, fr, None, data_map, st)
            if pairp(args)
            else xa_be_x64_emit([4, 7, 7], st)
        )
        st2 = xa_be_x64_emit_scrub_list(slocs, fr, st1)
        st3 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                xa_be_x64_emit([9, "rt_arena_exit"], __th_3)
                        )(xa_be_x64_emit([71, 224, 11], __th_2))
                )(xa_be_x64_emit([4, 11, 0], __th_1))
        )(st2)
        if al_num_eq(nd, 1):
            return xa_be_x64_store_gpr(xa_be_x64_vreg_loc(xa_air_v_dst_name(head(dsts)), loc_map, vmap, fr), 0, st3)
        else:
            return st3
    else:
        argc = xa_list_len(args)
        __th_1 = st
        __th_2 = xa_be_x64_stage_args_loop(
            args,
            0,
            xa_be_x64_fr_stage_start(fr),
            loc_map,
            vmap,
            fr,
            data_map,
            __th_1
        )
        __th_3 = xa_be_x64_emit_scrub_list(slocs, fr, __th_2)
        __th_4 = xa_be_x64_emit([9, "rt_arena_exit_mv"], __th_3)
        __th_5 = xa_be_x64_move_stage_to_dsts(dsts, 0, argc, fr, loc_map, vmap, __th_4)
        return xa_be_x64_scrub_stage_slots(argc, fr, __th_5)

# Lower h.catch.enter: push a 32-byte catch frame (prev, rbp, rsp, handler-rip) onto the
# thread-context catch stack (gs:[208]) with overflow trap to rt_err_catch_depth.
def xa_be_x64_emit_catch_enter(args, blk_lbl_map, bmap, st):
    bref = head(args)
    hbid = bmap.get(xa_air_v_op_arg1(bref))
    hlbl = xa_be_x64_block_label(blk_lbl_map, hbid)
    lz_r = xa_be_x64_new_lbl(".Lctz_", st)
    lzer = head(lz_r)
    lp_r = xa_be_x64_new_lbl(".Lctp_", tail(lz_r))
    lpush = head(lp_r)
    le_r = xa_be_x64_new_lbl(".Lcte_", tail(lp_r))
    lerr = head(le_r)
    __th_1 = tail(le_r)
    __th_2 = xa_be_x64_emit([70, 10, 208], __th_1)
    __th_3 = xa_be_x64_emit([10, 10, 0], __th_2)
    __th_4 = xa_be_x64_emit([5, "e", lzer], __th_3)
    __th_5 = xa_be_x64_emit([14, 11, 10, 32], __th_4)
    __th_6 = xa_be_x64_emit([70, 0, 0], __th_5)
    __th_7 = xa_be_x64_emit([11, 0, 63392], __th_6)
    __th_8 = xa_be_x64_emit([22, 11, 0], __th_7)
    __th_9 = xa_be_x64_emit([5, "ae", lerr], __th_8)
    __th_10 = xa_be_x64_emit_cold([0, lerr], __th_9)
    __th_11 = xa_be_x64_emit_cold([9, "rt_err_catch_depth"], __th_10)
    __th_12 = xa_be_x64_emit_cold([75], __th_11)
    __th_13 = xa_be_x64_emit([7, lpush], __th_12)
    __th_14 = xa_be_x64_emit([0, lzer], __th_13)
    __th_15 = xa_be_x64_emit([70, 11, 0], __th_14)
    __th_16 = xa_be_x64_emit([11, 11, 8704], __th_15)
    __th_17 = xa_be_x64_emit([0, lpush], __th_16)
    __th_18 = xa_be_x64_emit([3, 11, 0, 10], __th_17)
    __th_19 = xa_be_x64_emit([3, 11, 8, 5], __th_18)
    __th_20 = xa_be_x64_emit([3, 11, 16, 4], __th_19)
    __th_21 = xa_be_x64_emit([15, 0, hlbl], __th_20)
    __th_22 = xa_be_x64_emit([3, 11, 24, 0], __th_21)
    __th_23 = xa_be_x64_emit([71, 208, 11], __th_22)
    __th_24 = xa_be_x64_emit([163, 0, 0], __th_23)
    __th_25 = xa_be_x64_emit([163, 10, 10], __th_24)
    return xa_be_x64_emit([163, 11, 11], __th_25)

# Lower l.clz via `bsr` + `xor 63` with an explicit zero branch returning 64 (baseline x86-64, no LZCNT required).
def xa_be_x64_emit_clz_clean(dst_xloc, op_a, loc_map, vmap, fr, data_map, st):
    dg = xa_be_x64_op_gpr_id(dst_xloc)
    r_d = (dg if (dg >= 0) else 11)
    ag = (
        xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_a), loc_map, vmap, fr))
        if al_eq(xa_air_v_op_tag(op_a), sym("var"))
        else -1
    )
    src_r = (ag if ((ag >= 0) and (not al_num_eq(ag, r_d))) else 11)
    lzero_r = xa_be_x64_new_lbl(".Lclz0_", st)
    lzero = head(lzero_r)
    ldn_r = xa_be_x64_new_lbl(".Lclzd_", tail(lzero_r))
    ldn = head(ldn_r)
    st0 = (
        tail(ldn_r)
        if al_num_eq(src_r, ag)
        else xa_be_x64_load_op_gpr(op_a, 11, loc_map, vmap, fr, None, data_map, tail(ldn_r))
    )
    if ((not al_num_eq(r_d, 11)) and (not al_num_eq(src_r, 11))):
        __th_1 = st0
        __th_2 = xa_be_x64_emit([4, 11, 127], __th_1)
        __th_3 = xa_be_x64_emit([139, r_d, src_r], __th_2)
        __th_4 = xa_be_x64_emit([76, "e", r_d, 11], __th_3)
        __th_5 = xa_be_x64_emit([33, r_d, 63], __th_4)
        return xa_be_x64_store_gpr(dst_xloc, r_d, __th_5)
    elif (not al_num_eq(r_d, 11)):
        __th_1 = st0
        __th_2 = xa_be_x64_emit([4, r_d, 127], __th_1)
        __th_3 = xa_be_x64_emit([139, 11, 11], __th_2)
        __th_4 = xa_be_x64_emit([76, "ne", r_d, 11], __th_3)
        __th_5 = xa_be_x64_emit([33, r_d, 63], __th_4)
        return xa_be_x64_store_gpr(dst_xloc, r_d, __th_5)
    else:
        __th_1 = st0
        __th_2 = xa_be_x64_emit([28, src_r, src_r], __th_1)
        __th_3 = xa_be_x64_emit([5, "e", lzero], __th_2)
        __th_4 = xa_be_x64_emit([139, r_d, src_r], __th_3)
        __th_5 = xa_be_x64_emit([33, r_d, 63], __th_4)
        __th_6 = xa_be_x64_emit([7, ldn], __th_5)
        __th_7 = xa_be_x64_emit([0, lzero], __th_6)
        __th_8 = xa_be_x64_emit([4, r_d, 64], __th_7)
        __th_9 = xa_be_x64_emit([0, ldn], __th_8)
        return xa_be_x64_store_gpr(dst_xloc, r_d, __th_9)

# Load an operand into an XMM register, pooling `imm-f` constants and narrowing to f32 via cvtsd2ss when ety is "f32".
def xa_be_x64_load_op_xmm_typed(op, ety, xreg, loc_map, vmap, fr, data_map, st):
    return xa_be_x64_load_op_xmm_pooled(op, ety, xreg, loc_map, vmap, fr, data_map, st)

# Encode AVX2 `vpcmpgtb ymm_dst, ymm_src1, ymm_src2` (3-byte VEX `C4 b1 b2 64 ModRM`) padded with a 3-byte NOP
# (`0F 1F 00`) as a positive 56-bit fixnum for opcode 46 (`quad-data`).
# local
def xa_be_x64_vpcmpgtb_q64(dst, src1, src2):
    rb = (0 if (dst >= 8) else 1)
    bb = (0 if (src2 >= 8) else 1)
    b1 = (al_wrap((rb << 7)) | (64 | (al_wrap((bb << 5)) | 1)))
    b2 = (al_wrap((al_wrap((15 - src1)) << 3)) | 5)
    modrm = (192 | (al_wrap(((dst & 7) << 3)) | (src2 & 7)))
    lo = (196 | (al_wrap((b1 << 8)) | (al_wrap((b2 << 16)) | al_wrap((100 << 24)))))
    hi = (modrm | 2035456)
    return (lo | al_wrap((hi << 32)))

# Encode AVX2 `vpcmpgtd ymm_dst, ymm_src1, ymm_src2` (3-byte VEX `C4 b1 b2 66 ModRM` + 3-byte NOP `0F 1F 00`).
# local
def xa_be_x64_vpcmpgtd_q64(dst, src1, src2):
    rb = (0 if (dst >= 8) else 1)
    bb = (0 if (src2 >= 8) else 1)
    b1 = (al_wrap((rb << 7)) | (64 | (al_wrap((bb << 5)) | 1)))
    b2 = (al_wrap((al_wrap((15 - src1)) << 3)) | 5)
    modrm = (192 | (al_wrap(((dst & 7) << 3)) | (src2 & 7)))
    lo = (196 | (al_wrap((b1 << 8)) | (al_wrap((b2 << 16)) | al_wrap((102 << 24)))))
    hi = (modrm | 2035456)
    return (lo | al_wrap((hi << 32)))

# Encode AVX `vmovmskps r32, ymm_src` (3-byte VEX `C4 b1 7C 50 ModRM` + 3-byte NOP `0F 1F 00`).
# local
def xa_be_x64_vmovmskps_q64(dg, sx):
    rb = (0 if (dg >= 8) else 1)
    bb = (0 if (sx >= 8) else 1)
    b1 = (al_wrap((rb << 7)) | (64 | (al_wrap((bb << 5)) | 1)))
    modrm = (192 | (al_wrap(((dg & 7) << 3)) | (sx & 7)))
    lo = (196 | (al_wrap((b1 << 8)) | (al_wrap((124 << 16)) | al_wrap((80 << 24)))))
    hi = (modrm | 2035456)
    return (lo | al_wrap((hi << 32)))

# Encode AVX `vmovmskpd r32, ymm_src` (3-byte VEX `C4 b1 7D 50 ModRM` + 3-byte NOP `0F 1F 00`).
# local
def xa_be_x64_vmovmskpd_q64(dg, sx):
    rb = (0 if (dg >= 8) else 1)
    bb = (0 if (sx >= 8) else 1)
    b1 = (al_wrap((rb << 7)) | (64 | (al_wrap((bb << 5)) | 1)))
    modrm = (192 | (al_wrap(((dg & 7) << 3)) | (sx & 7)))
    lo = (196 | (al_wrap((b1 << 8)) | (al_wrap((125 << 16)) | al_wrap((80 << 24)))))
    hi = (modrm | 2035456)
    return (lo | al_wrap((hi << 32)))

# Encode AVX `vcmppd ymm_dst, ymm_src1, ymm_src2, imm` prefixed with canonical 2-byte NOP `66 90`
# with `imm` in `{0 (EQ_OQ), 1 (LT_OS)}` (< 8, so the 8-byte word fits strictly inside a positive 57-bit fixnum).
# local
def xa_be_x64_vcmppd_q64(dst, src1, src2, imm):
    rb = (0 if (dst >= 8) else 1)
    bb = (0 if (src2 >= 8) else 1)
    b1 = (al_wrap((rb << 7)) | (64 | (al_wrap((bb << 5)) | 1)))
    b2 = (al_wrap((al_wrap((15 - src1)) << 3)) | 5)
    modrm = (192 | (al_wrap(((dst & 7) << 3)) | (src2 & 7)))
    lo = (102 | (al_wrap((144 << 8)) | (al_wrap((196 << 16)) | al_wrap((b1 << 24)))))
    hi = (b2 | (al_wrap((194 << 8)) | (al_wrap((modrm << 16)) | al_wrap((imm << 24)))))
    return (lo | al_wrap((hi << 32)))

# Float/SIMD binary op helper on XMM (dst = op-a op op-b; preserves operand order for NaN payload parity;
# `f32-cvt-p` promotes f32->f64->op->f32; `simd16-p` uses 128b save/restore).
def xa_be_x64_emit_xmm_binop_ex(xx_op, dst_xloc, op_a, op_b, loc_map, vmap, fr, data_map, st, ety, f32_cvt_p, simd16_p):
    dx = xa_be_x64_op_xmm_id(dst_xloc)
    b_var_p = al_eq(xa_air_v_op_tag(op_b), sym("var"))
    b_xloc = (xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_b), loc_map, vmap, fr) if al_truthy(b_var_p) else None)
    a_xloc = (
        xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_a), loc_map, vmap, fr)
        if al_eq(xa_air_v_op_tag(op_a), sym("var"))
        else None
    )
    bx = (xa_be_x64_op_xmm_id(b_xloc) if al_truthy(b_var_p) else -1)
    ax = (-1 if (a_xloc is None) else xa_be_x64_op_xmm_id(a_xloc))
    tmp0 = xa_be_x64_fr_tmp0(fr)
    tmp1 = xa_be_x64_fr_tmp1(fr)
    ld_op = (97 if (al_truthy(simd16_p) or al_truthy(xa_be_x64_fr_has_simd(fr))) else 95)
    st_op = (98 if (al_truthy(simd16_p) or al_truthy(xa_be_x64_fr_has_simd(fr))) else 96)
    imm_b_f32 = (al_equal(ety, "f32") and al_bool((not al_truthy(b_var_p))))
    r_d = (dx if (dx >= 0) else xa_be_x64_pick_xmm_temp(fr, ([bx] if (bx >= 0) else None)))
    st0 = (xa_be_x64_emit_xmm_tmp_save_op(fr, st_op, tmp0, r_d, st) if (dx < 0) else st)
    if (al_truthy(f32_cvt_p) or
        al_truthy(imm_b_f32) or
        ((bx >= 0) and al_num_eq(bx, r_d) and (not al_equal(a_xloc, b_xloc)))):
        t1 = xa_be_x64_pick_xmm_temp(fr, [r_d, (ax if (ax >= 0) else -1), (bx if (bx >= 0) else -1)])
        s1 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                xa_be_x64_load_op_xmm_typed(op_a, ety, r_d, loc_map, vmap, fr, data_map, __th_3)
                        )(xa_be_x64_load_op_xmm_typed(op_b, ety, t1, loc_map, vmap, fr, data_map, __th_2))
                )(xa_be_x64_emit_xmm_tmp_save_op(fr, st_op, tmp1, t1, __th_1))
        )(st0)
        s2 = (
            (
                lambda __th_1:
                    (
                        lambda __th_2:
                            (
                                lambda __th_3:
                                    (
                                        lambda __th_4:
                                            xa_be_x64_emit([117, r_d, r_d], __th_4)
                                    )(xa_be_x64_emit([xx_op, r_d, t1], __th_3))
                            )(xa_be_x64_emit([116, t1, t1], __th_2))
                    )(xa_be_x64_emit([116, r_d, r_d], __th_1))
            )(s1)
            if al_truthy(f32_cvt_p)
            else xa_be_x64_emit([xx_op, r_d, t1], s1)
        )
        s3 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_x64_store_xmm(dst_xloc, r_d, fr, __th_2)
                )(xa_be_x64_emit_xmm_tmp_rest_op(fr, ld_op, t1, tmp1, __th_1))
        )(s2)
        if (dx < 0):
            return xa_be_x64_emit_xmm_tmp_rest_op(fr, ld_op, r_d, tmp0, s3)
        else:
            return s3
    else:
        st1 = xa_be_x64_load_op_xmm_typed(op_a, ety, r_d, loc_map, vmap, fr, data_map, st0)
        st2 = (
            xa_be_x64_emit([xx_op, r_d, bx], st1)
            if (bx >= 0)
            else (
                lambda t1:
                    (
                        lambda __th_1:
                            (
                                lambda __th_2:
                                    (
                                        lambda __th_3:
                                            (
                                                lambda __th_4:
                                                    xa_be_x64_emit_xmm_tmp_rest_op(fr, ld_op, t1, tmp1, __th_4)
                                            )(xa_be_x64_emit([xx_op, r_d, t1], __th_3))
                                    )(xa_be_x64_load_op_xmm_typed(op_b, ety, t1, loc_map, vmap, fr, data_map, __th_2))
                            )(xa_be_x64_emit_xmm_tmp_save_op(fr, st_op, tmp1, t1, __th_1))
                    )(st1)
            )(xa_be_x64_pick_xmm_temp(fr, [r_d]))
        )
        st3 = xa_be_x64_store_xmm(dst_xloc, r_d, fr, st2)
        if (dx < 0):
            return xa_be_x64_emit_xmm_tmp_rest_op(fr, ld_op, r_d, tmp0, st3)
        else:
            return st3

# Emit `ucomisd` (promoting f32 operands via cvtss2sd and swapping operands for lt/le/ugt/uge)
# without clobbering live XMM vregs, returning the normalized predicate.
def xa_be_x64_emit_fcmp_flags(args, valtbl, loc_map, vmap, fr, data_map, st):
    has_pred = (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")))
    pred0 = (string_downcase(xa_air_v_op_arg1(head(args))) if al_truthy(has_pred) else "eq")
    pred = ("eq" if al_equal(pred0, "==") else ("une" if al_equal(pred0, "!=") else ("olt" if al_equal(pred0, "<") else ("ole" if al_equal(pred0, "<=") else ("ogt" if al_equal(pred0, ">") else ("oge" if al_equal(pred0, ">=") else pred0))))))
    rem = (tail(args) if al_truthy(has_pred) else args)
    op_a = nth(0, rem)
    op_b = nth(1, rem)
    f32_p = al_or(
        xa_air_v_type_is_p(xa_air_v_op_type(op_a, valtbl), "f32"),
        lambda: xa_air_v_type_is_p(xa_air_v_op_type(op_b, valtbl), "f32")
    )
    swap_p = (
        al_equal(pred, "olt") or
        (
            al_equal(pred, "lt") or
            (
                al_equal(pred, "ole") or
                (al_equal(pred, "le") or (al_equal(pred, "ugt") or al_equal(pred, "uge")))
            )
        )
    )
    lhs = (op_b if al_truthy(swap_p) else op_a)
    rhs = (op_a if al_truthy(swap_p) else op_b)
    lx = (
        xa_be_x64_op_xmm_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(lhs), loc_map, vmap, fr))
        if al_eq(xa_air_v_op_tag(lhs), sym("var"))
        else -1
    )
    rx = (
        xa_be_x64_op_xmm_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(rhs), loc_map, vmap, fr))
        if al_eq(xa_air_v_op_tag(rhs), sym("var"))
        else -1
    )
    tmp0 = xa_be_x64_fr_tmp0(fr)
    tmp1 = xa_be_x64_fr_tmp1(fr)
    need_tl = (f32_p if al_truthy(f32_p) else al_bool((lx < 0)))
    need_tr = (f32_p if al_truthy(f32_p) else al_bool((rx < 0)))
    tl = (lx if (not al_truthy(need_tl)) else xa_be_x64_pick_xmm_temp(fr, ([rx] if (rx >= 0) else None)))
    tr = (
        rx
        if (not al_truthy(need_tr))
        else xa_be_x64_pick_xmm_temp(fr, [tl, (lx if (lx >= 0) else -1)])
    )
    s0 = (
        (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_x64_load_op_xmm_typed(lhs, ("f32" if al_truthy(f32_p) else "f64"), tl, loc_map, vmap, fr, data_map, __th_2)
                )(xa_be_x64_emit_xmm_tmp_save(fr, 5, tmp0, tl, __th_1))
        )(st)
        if al_truthy(need_tl)
        else st
    )
    s0b = (xa_be_x64_emit([116, tl, tl], s0) if al_truthy(f32_p) else s0)
    s1 = (
        (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_x64_load_op_xmm_typed(rhs, ("f32" if al_truthy(f32_p) else "f64"), tr, loc_map, vmap, fr, data_map, __th_2)
                )(xa_be_x64_emit_xmm_tmp_save(fr, 5, tmp1, tr, __th_1))
        )(s0b)
        if al_truthy(need_tr)
        else s0b
    )
    s1b = (xa_be_x64_emit([116, tr, tr], s1) if al_truthy(f32_p) else s1)
    s2 = xa_be_x64_emit([91, tl, tr], s1b)
    s3 = (xa_be_x64_emit_xmm_tmp_rest(fr, tr, 5, tmp1, s2) if al_truthy(need_tr) else s2)
    s4 = (xa_be_x64_emit_xmm_tmp_rest(fr, tl, 5, tmp0, s3) if al_truthy(need_tl) else s3)
    return cons(pred, s4)

# Materialize an IEEE-754 floating-point comparison (ordered/unordered NaN semantics) to 0/1 in a GPR.
def xa_be_x64_emit_fcmp(dst_xloc, args, valtbl, loc_map, vmap, fr, data_map, st):
    res = xa_be_x64_emit_fcmp_flags(args, valtbl, loc_map, vmap, fr, data_map, st)
    pred = head(res)
    s4 = tail(res)
    tmp0 = xa_be_x64_fr_tmp0(fr)
    dg = xa_be_x64_op_gpr_id(dst_xloc)
    t0 = (xa_be_x64_pick_gpr_temp(None) if (dg < 0) else -1)
    rd2 = (dg if (dg >= 0) else t0)
    s5 = (xa_be_x64_emit([3, 5, tmp0, rd2], s4) if (dg < 0) else s4)
    s6 = ((
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (lambda __th_4: xa_be_x64_emit([76, "b", rd2, 11], __th_4))(xa_be_x64_emit([4, 11, 0], __th_3))
                    )(xa_be_x64_emit([141, rd2], __th_2))
            )(xa_be_x64_emit([140, "e", rd2], __th_1))
    )(s5) if (al_equal(pred, "oeq") or al_equal(pred, "eq")) else ((
        lambda __th_1:
            (lambda __th_2: xa_be_x64_emit([141, rd2], __th_2))(xa_be_x64_emit([140, "e", rd2], __th_1))
    )(s5) if al_equal(pred, "ueq") else ((
        lambda __th_1:
            (lambda __th_2: xa_be_x64_emit([141, rd2], __th_2))(xa_be_x64_emit([140, "ne", rd2], __th_1))
    )(s5) if al_equal(pred, "one") else ((
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (lambda __th_4: xa_be_x64_emit([76, "b", rd2, 11], __th_4))(xa_be_x64_emit([4, 11, 1], __th_3))
                    )(xa_be_x64_emit([141, rd2], __th_2))
            )(xa_be_x64_emit([140, "ne", rd2], __th_1))
    )(s5) if (al_equal(pred, "une") or al_equal(pred, "ne")) else ((
        lambda __th_1:
            (lambda __th_2: xa_be_x64_emit([141, rd2], __th_2))(xa_be_x64_emit([140, "b", rd2], __th_1))
    )(s5) if (al_equal(pred, "ult") or al_equal(pred, "ugt")) else ((
        lambda __th_1:
            (lambda __th_2: xa_be_x64_emit([141, rd2], __th_2))(xa_be_x64_emit([140, "be", rd2], __th_1))
    )(s5) if (al_equal(pred, "ule") or al_equal(pred, "uge")) else ((
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (lambda __th_4: xa_be_x64_emit([76, "ne", rd2, 11], __th_4))(xa_be_x64_emit([4, 11, 1], __th_3))
                    )(xa_be_x64_emit([141, rd2], __th_2))
            )(xa_be_x64_emit([140, "ae", rd2], __th_1))
    )(s5) if al_equal(pred, "ord") else ((
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (lambda __th_4: xa_be_x64_emit([76, "ne", rd2, 11], __th_4))(xa_be_x64_emit([4, 11, 0], __th_3))
                    )(xa_be_x64_emit([141, rd2], __th_2))
            )(xa_be_x64_emit([140, "b", rd2], __th_1))
    )(s5) if al_equal(pred, "uno") else (
        lambda cc:
            (
                lambda __th_1:
                    (lambda __th_2: xa_be_x64_emit([141, rd2], __th_2))(xa_be_x64_emit([140, cc, rd2], __th_1))
            )(s5)
    )((
            "ae"
            if (al_equal(pred, "ole") or al_equal(pred, "le") or al_equal(pred, "oge") or al_equal(pred, "ge"))
            else "a"
        ))))))))))
    if (dg >= 0):
        return s6
    else:
        __th_1 = s6
        __th_2 = xa_be_x64_store_gpr(dst_xloc, rd2, __th_1)
        return xa_be_x64_emit([2, rd2, 5, tmp0], __th_2)

# Emit a runtime CPUID feature-bit probe (preserving rbx, checking max leaf and optional
# OSXSAVE/XGETBV YMM state) returning 0/1.
def xa_be_x64_emit_cpuid_bit(leaf, subleaf, reg_id, mask, need_xgetbv, d0_xloc, fr, st):
    tmp0 = xa_be_x64_fr_tmp0(fr)
    lfail_r = xa_be_x64_new_lbl(".Lcpf_", st)
    lfail = head(lfail_r)
    ldone_r = xa_be_x64_new_lbl(".Lcpd_", tail(lfail_r))
    ldone = head(ldone_r)
    is_ext = al_bool((leaf >= 2147483648))
    st1 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            (lambda __th_6: xa_be_x64_emit([5, "b", lfail], __th_6))(xa_be_x64_emit([22, 0, 11], __th_5))
                                    )(xa_be_x64_emit([4, 11, leaf], __th_4))
                            )(xa_be_x64_emit([103], __th_3))
                    )(xa_be_x64_emit([4, 0, (2147483648 if al_truthy(is_ext) else 0)], __th_2))
            )(xa_be_x64_emit([3, 5, tmp0, 3], __th_1))
    )(tail(ldone_r))
    st2 = (
        (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (
                                    lambda __th_4:
                                        (
                                            lambda __th_5:
                                                (
                                                    lambda __th_6:
                                                        (
                                                            lambda __th_7:
                                                                (
                                                                    lambda __th_8:
                                                                        (
                                                                            lambda __th_9:
                                                                                (lambda __th_10: xa_be_x64_emit([5, "ne", lfail], __th_10))(xa_be_x64_emit([10, 0, 6], __th_9))
                                                                        )(xa_be_x64_emit([31, 0, 6], __th_8))
                                                                )(xa_be_x64_emit([104], __th_7))
                                                        )(xa_be_x64_emit([27, 1, 1], __th_6))
                                                )(xa_be_x64_emit([5, "ne", lfail], __th_5))
                                        )(xa_be_x64_emit([10, 1, 402653184], __th_4))
                                )(xa_be_x64_emit([31, 1, 402653184], __th_3))
                        )(xa_be_x64_emit([103], __th_2))
                )(xa_be_x64_emit([4, 0, 1], __th_1))
        )(st1)
        if al_truthy(need_xgetbv)
        else st1
    )
    st3 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            (
                                                lambda __th_6:
                                                    (
                                                        lambda __th_7:
                                                            (
                                                                lambda __th_8:
                                                                    (
                                                                        lambda __th_9:
                                                                            (
                                                                                lambda __th_10:
                                                                                    (
                                                                                        lambda __th_11:
                                                                                            (lambda __th_12: xa_be_x64_emit([2, 3, 5, tmp0], __th_12))(xa_be_x64_emit([0, ldone], __th_11))
                                                                                    )(xa_be_x64_emit([4, 11, 0], __th_10))
                                                                            )(xa_be_x64_emit([0, lfail], __th_9))
                                                                    )(xa_be_x64_emit([7, ldone], __th_8))
                                                            )(xa_be_x64_emit([4, 11, 1], __th_7))
                                                    )(xa_be_x64_emit([5, "e", lfail], __th_6))
                                            )(xa_be_x64_emit([28, reg_id, 11], __th_5))
                                    )(xa_be_x64_emit([4, 11, mask], __th_4))
                            )(xa_be_x64_emit([103], __th_3))
                    )(xa_be_x64_emit([4, 1, subleaf], __th_2))
            )(xa_be_x64_emit([4, 0, leaf], __th_1))
    )(st2)
    return xa_be_x64_store_gpr(d0_xloc, 11, st3)

# Lower l.cpu.has for named x86-64 ISA features (sse2, sse4.2, popcnt, fma, avx2, bmi1/tzcnt, bmi2, lzcnt) by CPUID,
# and `avx2-fma` (the vectorizer's 256-bit arm select) as one load of the cached startup flag `rt_has_avx2_fma` (AVX2 +
# FMA + OS-enabled YMM state, see m4b_detect_cpu_features), which clobbers no register beyond the destination.
def xa_be_x64_emit_cpu_has(d0_xloc, args, fr, st):
    a0 = (head(args) if pairp(args) else None)
    raw = (
        string_downcase(xa_air_v_op_arg1(a0))
        if ((not (a0 is None)) and stringp(xa_air_v_op_arg1(a0)))
        else ""
    )
    dg = xa_be_x64_op_gpr_id(d0_xloc)
    if (al_equal(raw, "avx2-fma") or
        al_equal(raw, "f16c") or
        al_equal(raw, "sse41") or
        al_equal(raw, "avx512vl-dq")):
        label = ("rt_has_f16c" if al_equal(raw, "f16c") else ("rt_has_sse41" if al_equal(raw, "sse41") else ("rt_has_avx512vl_dq" if al_equal(raw, "avx512vl-dq") else "rt_has_avx2_fma")))
        if (dg >= 0):
            return xa_be_x64_emit([16, dg, label], st)
        else:
            __th_1 = st
            __th_2 = xa_be_x64_emit([16, 11, label], __th_1)
            return xa_be_x64_store_gpr(d0_xloc, 11, __th_2)
    elif al_equal(raw, "sse2"):
        return xa_be_x64_emit_cpuid_bit(1, 0, 2, 67108864, None, d0_xloc, fr, st)
    elif al_equal(raw, "sse4.1"):
        return xa_be_x64_emit_cpuid_bit(1, 0, 1, 524288, None, d0_xloc, fr, st)
    elif al_equal(raw, "sse4.2"):
        return xa_be_x64_emit_cpuid_bit(1, 0, 1, 1048576, None, d0_xloc, fr, st)
    elif al_equal(raw, "popcnt"):
        return xa_be_x64_emit_cpuid_bit(1, 0, 1, 8388608, None, d0_xloc, fr, st)
    elif al_equal(raw, "fma"):
        return xa_be_x64_emit_cpuid_bit(1, 0, 1, 4096, True, d0_xloc, fr, st)
    elif al_equal(raw, "avx2"):
        return xa_be_x64_emit_cpuid_bit(7, 0, 3, 32, True, d0_xloc, fr, st)
    elif (al_equal(raw, "bmi1") or al_equal(raw, "tzcnt")):
        return xa_be_x64_emit_cpuid_bit(7, 0, 3, 8, None, d0_xloc, fr, st)
    elif al_equal(raw, "bmi2"):
        return xa_be_x64_emit_cpuid_bit(7, 0, 3, 256, None, d0_xloc, fr, st)
    elif al_equal(raw, "lzcnt"):
        return xa_be_x64_emit_cpuid_bit(2147483649, 0, 1, 32, None, d0_xloc, fr, st)
    else:
        return xa_be_x64_store_const_xloc(d0_xloc, [sym("imm-i"), 0], None, None, st)

# Lower l.tc.load from a named thread-context `gs:` slot (direct displacement or indexed off `gs:[0]`).
def xa_be_x64_emit_tc_load(dst_xloc, args, d0_ty, loc_map, vmap, fr, data_map, st):
    has_ty = (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")))
    rem = (tail(args) if al_truthy(has_ty) else args)
    sname = xa_air_v_tc_slot_name(head(rem))
    sinfo = xa_air_tc_slot_info(sname)
    off = nth(0, sinfo)
    has_idx = al_bool((xa_list_len(rem) >= 2))
    op_idx = (nth(1, rem) if al_truthy(has_idx) else None)
    idx_imm = (
        (
            xa_be_x64_i32_fits((off + (8 * xa_air_v_op_arg1(op_idx))))
            if al_eq(xa_air_v_op_tag(op_idx), sym("imm-i"))
            else None
        )
        if al_truthy(has_idx)
        else None
    )
    eff_off = ((off + (8 * xa_air_v_op_arg1(op_idx))) if al_truthy(idx_imm) else off)
    if ((not al_truthy(has_idx)) or al_truthy(idx_imm)):
        if al_truthy(xa_air_v_float_type_p(d0_ty)):
            dx = xa_be_x64_op_xmm_id(dst_xloc)
            if (dx >= 0):
                __th_1 = st
                __th_2 = xa_be_x64_emit([70, 11, eff_off], __th_1)
                return xa_be_x64_emit([79, dx, 11], __th_2)
            else:
                __th_1 = st
                __th_2 = xa_be_x64_emit([70, 11, eff_off], __th_1)
                return xa_be_x64_store_gpr(dst_xloc, 11, __th_2)
        else:
            dg = xa_be_x64_op_gpr_id(dst_xloc)
            if (dg >= 0):
                return xa_be_x64_emit([70, dg, eff_off], st)
            else:
                __th_1 = st
                __th_2 = xa_be_x64_emit([70, 11, eff_off], __th_1)
                return xa_be_x64_store_gpr(dst_xloc, 11, __th_2)
    else:
        dg = xa_be_x64_op_gpr_id(dst_xloc)
        areg = xa_be_x64_pick_gpr_temp(([dg] if (dg >= 0) else None))
        t0 = xa_be_x64_pick_gpr_temp(([dg, areg] if (dg >= 0) else [areg]))
        tmp0 = xa_be_x64_fr_tmp0(fr)
        tmp1 = xa_be_x64_fr_tmp1(fr)
        mty = ("f64" if al_truthy(xa_air_v_float_type_p(d0_ty)) else "i64")
        __th_1 = st
        __th_2 = xa_be_x64_emit([3, 5, tmp0, areg], __th_1)
        __th_3 = xa_be_x64_emit([3, 5, tmp1, t0], __th_2)
        __th_4 = xa_be_x64_load_op_gpr(op_idx, areg, loc_map, vmap, fr, None, data_map, __th_3)
        __th_5 = xa_be_x64_emit([34, areg, 3], __th_4)
        __th_6 = xa_be_x64_emit([70, t0, 0], __th_5)
        __th_7 = xa_be_x64_emit([23, areg, t0], __th_6)
        __th_8 = xa_be_x64_emit([2, t0, 5, tmp1], __th_7)
        __th_9 = xa_be_x64_load_from_mem(dst_xloc, mty, areg, off, fr, __th_8)
        return xa_be_x64_emit([2, areg, 5, tmp0], __th_9)

# Emit a direct store into thread-context slot `[gs:off]` from a GPR, XMM register, i32 immediate, or materialized operand.
def xa_be_x64_emit_tc_store_direct(off, op_v, loc_map, vmap, fr, data_map, st):
    v_var_p = al_eq(xa_air_v_op_tag(op_v), sym("var"))
    vxloc = (xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_v), loc_map, vmap, fr) if al_truthy(v_var_p) else None)
    vg = (xa_be_x64_op_gpr_id(vxloc) if al_truthy(v_var_p) else -1)
    vx = (xa_be_x64_op_xmm_id(vxloc) if al_truthy(v_var_p) else -1)
    if (vg >= 0):
        return xa_be_x64_emit([71, off, vg], st)
    elif (vx >= 0):
        __th_1 = st
        __th_2 = xa_be_x64_emit([80, 11, vx], __th_1)
        return xa_be_x64_emit([71, off, 11], __th_2)
    else:
        imm32 = xa_be_x64_const_i32_if_ok(op_v, None, data_map)
        if (not (imm32 is None)):
            return xa_be_x64_emit([150, off, imm32], st)
        else:
            __th_1 = st
            __th_2 = xa_be_x64_load_op_gpr(op_v, 11, loc_map, vmap, fr, None, data_map, __th_1)
            return xa_be_x64_emit([71, off, 11], __th_2)

# Lower l.tc.store into a named thread-context `gs:` slot (2-arg direct or 3-arg indexed).
def xa_be_x64_emit_tc_store(args, loc_map, vmap, fr, data_map, st):
    has_ty = (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")))
    rem = (tail(args) if al_truthy(has_ty) else args)
    sname = xa_air_v_tc_slot_name(head(rem))
    sinfo = xa_air_tc_slot_info(sname)
    off = nth(0, sinfo)
    nrem = xa_list_len(rem)
    if al_num_eq(nrem, 2):
        return xa_be_x64_emit_tc_store_direct(off, nth(1, rem), loc_map, vmap, fr, data_map, st)
    else:
        op_idx = nth(1, rem)
        op_v = nth(2, rem)
        idx_imm = (
            xa_be_x64_i32_fits((off + (8 * xa_air_v_op_arg1(op_idx))))
            if al_eq(xa_air_v_op_tag(op_idx), sym("imm-i"))
            else None
        )
        vg = (
            xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_v), loc_map, vmap, fr))
            if al_eq(xa_air_v_op_tag(op_v), sym("var"))
            else -1
        )
        mty = (str(xa_air_v_op_arg1(head(args))) if al_truthy(has_ty) else "i64")
        if al_truthy(idx_imm):
            return xa_be_x64_emit_tc_store_direct((off + (8 * xa_air_v_op_arg1(op_idx))), op_v, loc_map, vmap, fr, data_map, st)
        else:
            areg = xa_be_x64_pick_gpr_temp(([vg] if (vg >= 0) else None))
            tmp0 = xa_be_x64_fr_tmp0(fr)
            __th_1 = st
            __th_2 = xa_be_x64_emit([3, 5, tmp0, areg], __th_1)
            __th_3 = xa_be_x64_load_op_gpr(op_idx, areg, loc_map, vmap, fr, None, data_map, __th_2)
            __th_4 = xa_be_x64_emit([34, areg, 3], __th_3)
            __th_5 = xa_be_x64_emit([70, 11, 0], __th_4)
            __th_6 = xa_be_x64_emit([23, areg, 11], __th_5)
            __th_7 = xa_be_x64_store_to_mem(mty, areg, off, op_v, None, loc_map, vmap, fr, data_map, __th_6)
            return xa_be_x64_emit([2, areg, 5, tmp0], __th_7)

# Return the lane bitmask (0xff, 0xffff, or 0xffffffff) for sub-64-bit atomic emulation.
def xa_be_x64_sub64_mask(mty):
    if (al_equal(mty, "b1") or al_equal(mty, "i8")):
        return 255
    elif al_equal(mty, "i16"):
        return 65535
    else:
        return 4294967295

# Atomic CAS retry loop for <64b widths (i8, i16, i32, f32) mapped onto aligned 64-bit qword
def xa_be_x64_emit_sub64_atomic(kind, mty, dsts, args, loc_map, vmap, fr, data_map, st):
    op_base = nth(0, args)
    op_off = nth(1, args)
    is_cas = al_equal(kind, "cas")
    is_xadd = al_equal(kind, "xadd")
    is_store = al_equal(kind, "store")
    op_old = (nth(2, args) if al_truthy(is_cas) else None)
    op_val = (nth(3, args) if al_truthy(is_cas) else nth(2, args))
    mask = xa_be_x64_sub64_mask(mty)
    d0_xloc = (
        xa_be_x64_vreg_loc(xa_air_v_dst_name(nth(0, dsts)), loc_map, vmap, fr)
        if pairp(dsts)
        else None
    )
    d1_xloc = (
        xa_be_x64_vreg_loc(xa_air_v_dst_name(nth(1, dsts)), loc_map, vmap, fr)
        if (al_truthy(is_cas) and (xa_list_len(dsts) >= 2))
        else None
    )
    d0g = (-1 if (d0_xloc is None) else xa_be_x64_op_gpr_id(d0_xloc))
    d1g = (-1 if (d1_xloc is None) else xa_be_x64_op_gpr_id(d1_xloc))
    save_rax = (al_bool((not al_num_eq(d0g, 0))) and al_bool((not al_num_eq(d1g, 0))))
    t0 = xa_be_x64_pick_gpr_temp([0, 1])
    t1 = xa_be_x64_pick_gpr_temp([0, 1, t0])
    t2 = xa_be_x64_pick_gpr_temp([0, 1, t0, t1])
    tmp0 = xa_be_x64_fr_tmp0(fr)
    tmp1 = xa_be_x64_fr_tmp1(fr)
    tmp2 = xa_be_x64_fr_tmp2(fr)
    tmp3 = xa_be_x64_fr_tmp3(fr)
    lloop_r = xa_be_x64_new_lbl(".Ls64lp_", st)
    lloop = head(lloop_r)
    lfail_r = xa_be_x64_new_lbl(".Ls64fl_", tail(lloop_r))
    lfail = head(lfail_r)
    ldone_r = xa_be_x64_new_lbl(".Ls64dn_", tail(lfail_r))
    ldone = head(ldone_r)
    s0 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (lambda __th_4: xa_be_x64_emit([18, t2], __th_4))(xa_be_x64_emit([18, t1], __th_3))
                    )(xa_be_x64_emit([18, t0], __th_2))
            )(xa_be_x64_emit([18, 1], __th_1))
    )(tail(ldone_r))
    s0b = (xa_be_x64_emit([18, 0], s0) if al_truthy(save_rax) else s0)
    s1 = (
        lambda __th_1:
            (
                lambda __th_2:
                    xa_be_x64_emit([3, 5, tmp1, 11], __th_2)
            )(xa_be_x64_load_op_gpr(op_val, 11, loc_map, vmap, fr, None, data_map, __th_1))
    )(s0b)
    s1b = (
        (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_x64_emit([3, 5, tmp3, 11], __th_2)
                )(xa_be_x64_load_op_gpr(op_old, 11, loc_map, vmap, fr, None, data_map, __th_1))
        )(s1)
        if al_truthy(is_cas)
        else s1
    )
    s2 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            (
                                                lambda __th_6:
                                                    (
                                                        lambda __th_7:
                                                            (
                                                                lambda __th_8:
                                                                    (
                                                                        lambda __th_9:
                                                                            (
                                                                                lambda __th_10:
                                                                                    (
                                                                                        lambda __th_11:
                                                                                            xa_be_x64_emit([2, t1, 5, tmp1], __th_11)
                                                                                    )(xa_be_x64_emit([3, 5, tmp0, 11], __th_10))
                                                                            )(xa_be_x64_emit([62, 11], __th_9))
                                                                    )(xa_be_x64_emit([57, 11], __th_8))
                                                            )(xa_be_x64_emit([4, 11, mask], __th_7))
                                                    )(xa_be_x64_emit([31, t0, -8], __th_6))
                                            )(xa_be_x64_emit([1, t0, 11], __th_5))
                                    )(xa_be_x64_emit([34, 1, 3], __th_4))
                            )(xa_be_x64_emit([31, 1, 7], __th_3))
                    )(xa_be_x64_emit([1, 1, 11], __th_2))
            )(xa_be_x64_emit_addr_add(11, op_base, op_off, loc_map, vmap, fr, data_map, __th_1))
    )(s1b)
    s2b = ((
        lambda __th_1:
            (
                lambda __th_2:
                    (lambda __th_3: xa_be_x64_emit([141, t1], __th_3))(xa_be_x64_emit([140, "ne", t1], __th_2))
            )(xa_be_x64_emit([28, t1, t1], __th_1))
    )(s2) if al_equal(mty, "b1") else (xa_be_x64_emit([31, t1, 255], s2) if al_equal(mty, "i8") else (xa_be_x64_emit([31, t1, 65535], s2) if al_equal(mty, "i16") else xa_be_x64_emit([56, t1, t1], s2))))
    s3 = (
        (
            lambda st_o:
                ((
                    lambda __th_1:
                        (
                            lambda __th_2:
                                (lambda __th_3: xa_be_x64_emit([141, t2], __th_3))(xa_be_x64_emit([140, "ne", t2], __th_2))
                        )(xa_be_x64_emit([28, t2, t2], __th_1))
                )(st_o) if al_equal(mty, "b1") else (xa_be_x64_emit([31, t2, 255], st_o) if al_equal(mty, "i8") else (xa_be_x64_emit([31, t2, 65535], st_o) if al_equal(mty, "i16") else xa_be_x64_emit([56, t2, t2], st_o))))
        )(xa_be_x64_emit([2, t2, 5, tmp3], s2b))
        if al_truthy(is_cas)
        else s2b
    )
    s4 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (lambda __th_4: xa_be_x64_emit([58, 0], __th_4))(xa_be_x64_emit([3, 5, tmp1, 0], __th_3))
                    )(xa_be_x64_emit([0, lloop], __th_2))
            )(xa_be_x64_emit([2, 0, t0, 0], __th_1))
    )(s3)
    s4b = ((
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (lambda __th_4: xa_be_x64_emit([141, 0], __th_4))(xa_be_x64_emit([140, "ne", 0], __th_3))
                    )(xa_be_x64_emit([28, 0, 0], __th_2))
            )(xa_be_x64_emit([31, 0, 255], __th_1))
    )(s4) if al_equal(mty, "b1") else (xa_be_x64_emit([31, 0, 255], s4) if al_equal(mty, "i8") else (xa_be_x64_emit([31, 0, 65535], s4) if al_equal(mty, "i16") else xa_be_x64_emit([56, 0, 0], s4))))
    s4c = xa_be_x64_emit([3, 5, tmp2, 0], s4b)
    s5 = ((
        lambda __th_1:
            (
                lambda __th_2:
                    (lambda __th_3: xa_be_x64_emit([1, 0, t1], __th_3))(xa_be_x64_emit([5, "ne", lfail], __th_2))
            )(xa_be_x64_emit([22, 0, t2], __th_1))
    )(s4c) if al_truthy(is_cas) else ((lambda __th_1: xa_be_x64_emit([23, 0, t1], __th_1))(s4c) if al_truthy(is_xadd) else (lambda __th_1: xa_be_x64_emit([1, 0, t1], __th_1))(s4c)))
    s5b = (xa_be_x64_emit([31, 0, 1], s5) if al_equal(mty, "b1") else (xa_be_x64_emit([31, 0, 255], s5) if al_equal(mty, "i8") else (xa_be_x64_emit([31, 0, 65535], s5) if al_equal(mty, "i16") else xa_be_x64_emit([56, 0, 0], s5))))
    s6 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            (
                                                lambda __th_6:
                                                    (
                                                        lambda __th_7:
                                                            (
                                                                lambda __th_8:
                                                                    (
                                                                        lambda __th_9:
                                                                            (
                                                                                lambda __th_10:
                                                                                    (
                                                                                        lambda __th_11:
                                                                                            (
                                                                                                lambda __th_12:
                                                                                                    (
                                                                                                        lambda __th_13:
                                                                                                            (
                                                                                                                lambda __th_14:
                                                                                                                    (
                                                                                                                        lambda __th_15:
                                                                                                                            (
                                                                                                                                lambda __th_16:
                                                                                                                                    (lambda __th_17: xa_be_x64_emit([0, ldone], __th_17))(xa_be_x64_emit([3, 5, tmp3, 11], __th_16))
                                                                                                                            )(xa_be_x64_emit([4, 11, 0], __th_15))
                                                                                                                    )(xa_be_x64_emit([0, lfail], __th_14))
                                                                                                            )(xa_be_x64_emit([7, ldone], __th_13))
                                                                                                    )(xa_be_x64_emit([3, 5, tmp3, 11], __th_12))
                                                                                            )(xa_be_x64_emit([4, 11, 1], __th_11))
                                                                                    )(xa_be_x64_emit([5, "ne", lloop], __th_10))
                                                                            )(xa_be_x64_emit([74, t0, 0, 11], __th_9))
                                                                    )(xa_be_x64_emit([2, 0, 5, tmp1], __th_8))
                                                            )(xa_be_x64_emit([25, 11, 0], __th_7))
                                                    )(xa_be_x64_emit([19, 0], __th_6))
                                            )(xa_be_x64_emit([26, 11, 0], __th_5))
                                    )(xa_be_x64_emit([2, 0, 5, tmp0], __th_4))
                            )(xa_be_x64_emit([18, 0], __th_3))
                    )(xa_be_x64_emit([2, 11, 5, tmp1], __th_2))
            )(xa_be_x64_emit([57, 0], __th_1))
    )(s5b)
    s9 = (xa_be_x64_emit([19, 0], s6) if al_truthy(save_rax) else s6)
    s10 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (lambda __th_4: xa_be_x64_emit([19, 1], __th_4))(xa_be_x64_emit([19, t0], __th_3))
                    )(xa_be_x64_emit([19, t1], __th_2))
            )(xa_be_x64_emit([19, t2], __th_1))
    )(s9)
    s11 = (
        s10
        if (d0_xloc is None)
        else (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                xa_be_x64_store_gpr(d0_xloc, 11, __th_3)
                        )(xa_be_x64_wrap_reg_width(11, mty, True, __th_2))
                )(xa_be_x64_emit([2, 11, 5, tmp2], __th_1))
        )(s10)
    )
    if (not (d1_xloc is None)):
        __th_1 = s11
        __th_2 = xa_be_x64_emit([2, 11, 5, tmp3], __th_1)
        return xa_be_x64_store_gpr(d1_xloc, 11, __th_2)
    else:
        return s11

# SIMD type helper: (list ety lanes eb tot-bytes)
def xa_be_x64_vec_info(vty):
    if (pairp(vty) and al_eq(head(vty), sym("vec"))):
        ety = str(nth(1, vty))
        lanes = nth(2, vty)
        eb = xa_air_scalar_type_bytes(ety)
        return [ety, lanes, eb, al_wrap((lanes * eb))]
    else:
        return ["f64", 2, 8, 16]

# Lower 128-bit (or sub-128-bit 4B/8B) vector memory loads into an XMM register or SIMD spill slot (a folded
# displacement, xa-be-x64-vsib-fold-fn, rides on the final load). Uses reserved scratch r11 so no live GPR is spilled.
def xa_be_x64_emit_v_load(d0_xloc, d0_ty, rem, loc_map, vmap, fr, data_map, st):
    vi = xa_be_x64_vec_info(d0_ty)
    tb = nth(3, vi)
    dx = xa_be_x64_op_xmm_id(d0_xloc)
    tx = (dx if (dx >= 0) else xa_be_x64_pick_xmm_temp(fr, None))
    tmp0 = xa_be_x64_fr_tmp0(fr)
    d = xa_be_x64_v_ext_disp(tail(tail(rem)))
    s0 = (xa_be_x64_emit_xmm_tmp_save_op(fr, 98, tmp0, tx, st) if (dx < 0) else st)
    s1 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            xa_be_x64_store_xmm(d0_xloc, tx, fr, __th_3)
                    )(xa_be_x64_emit(
                            ([114, tx, 11, d] if (tb <= 4) else ([95, tx, 11, d] if (tb <= 8) else [97, tx, 11, d])),
                            __th_2
                        ))
            )(xa_be_x64_emit_addr_add(11, nth(0, rem), nth(1, rem), loc_map, vmap, fr, data_map, __th_1))
    )(s0)
    if (dx < 0):
        return xa_be_x64_emit_xmm_tmp_rest_op(fr, 97, tx, tmp0, s1)
    else:
        return s1

# Lower 128-bit (or sub-128-bit 4B/8B) vector memory stores from an XMM operand (with any folded displacement).
# Loads the value into `tx` before computing the address into reserved scratch `r11` so no live GPR is spilled.
def xa_be_x64_emit_v_store(vty, rem, loc_map, vmap, fr, data_map, st):
    vi = xa_be_x64_vec_info(vty)
    tb = nth(3, vi)
    tx = xa_be_x64_pick_xmm_temp(fr, None)
    tmp0 = xa_be_x64_fr_tmp0(fr)
    d = xa_be_x64_v_ext_disp(tail(tail(tail(rem))))
    __th_1 = st
    __th_2 = xa_be_x64_emit_xmm_tmp_save_op(fr, 98, tmp0, tx, __th_1)
    __th_3 = xa_be_x64_load_op_xmm(nth(2, rem), tx, loc_map, vmap, fr, data_map, __th_2)
    __th_4 = xa_be_x64_emit_addr_add(11, nth(0, rem), nth(1, rem), loc_map, vmap, fr, data_map, __th_3)
    __th_5 = xa_be_x64_emit(
        ([115, 11, d, tx] if (tb <= 4) else ([96, 11, d, tx] if (tb <= 8) else [98, 11, d, tx])),
        __th_4
    )
    return xa_be_x64_emit_xmm_tmp_rest_op(fr, 97, tx, tmp0, __th_5)

# Precompute the 64-bit replicated lane pattern for a compile-time integer v.broadcast constant (i8/i16/i32/i64).
# Returns a signed two's-complement i64 suitable for opcode 4 (mov-ri / movabs), or nil for non-integer lanes.
def xa_be_x64_const_bcast_rep64(ety, imm):
    if al_equal(ety, "i8"):
        c = (imm % 256)
        if al_num_eq(c, 0):
            return 0
        else:
            return xa_be_x64_u64_to_i64((c * 72340172838076673))
    elif al_equal(ety, "i16"):
        c = (imm % 65536)
        if al_num_eq(c, 0):
            return 0
        else:
            return xa_be_x64_u64_to_i64((c * 281479271743489))
    elif al_equal(ety, "i32"):
        c = (imm % 4294967296)
        if al_num_eq(c, 0):
            return 0
        else:
            return xa_be_x64_u64_to_i64((c * 4294967297))
    elif al_equal(ety, "i64"):
        c = (imm % 18446744073709551616)
        if al_num_eq(c, 0):
            return 0
        else:
            return xa_be_x64_u64_to_i64(c)
    else:
        return None

# Emit a deduplicated 16-byte static data constant and load it into `tx` via single-instruction RIP-relative `movdqu`,
# avoiding `lea r11`, `r11` clobber, 10-byte `movabsq`, GPR->XMM crossing, and `punpcklqdq`.
# local
def xa_be_x64_emit_const_v16_load(rep64, tx, st):
    return xa_be_x64_emit_pool_v16_load(rep64, rep64, "xbx_vb16_", tx, st)

# Lower v.broadcast by replicating a scalar across all 128-bit XMM lanes (movddup, shifts+punpcklqdq, or byte-splat multiply).
def xa_be_x64_emit_v_broadcast(d0_xloc, d0_ty, src_op, loc_map, vmap, fr, data_map, st):
    vi = xa_be_x64_vec_info(d0_ty)
    ety = nth(0, vi)
    dx = xa_be_x64_op_xmm_id(d0_xloc)
    tx = (dx if (dx >= 0) else xa_be_x64_pick_xmm_temp(fr, None))
    tmp0 = xa_be_x64_fr_tmp0(fr)
    tmp1 = xa_be_x64_fr_tmp1(fr)
    const_rep = (
        xa_be_x64_const_bcast_rep64(ety, xa_air_v_op_arg1(src_op))
        if al_eq(xa_air_v_op_tag(src_op), sym("imm-i"))
        else None
    )
    s0 = (xa_be_x64_emit([98, 5, tmp0, tx], st) if (dx < 0) else st)
    s1 = ((
        lambda __th_1:
            (
                lambda __th_2:
                    xa_be_x64_emit([101, tx, tx], __th_2)
            )(xa_be_x64_load_op_xmm(src_op, tx, loc_map, vmap, fr, data_map, __th_1))
    )(s0) if al_equal(ety, "f64") else ((
        lambda t0:
            (
                lambda __th_1:
                    (
                        lambda __th_2:
                            (
                                lambda __th_3:
                                    (
                                        lambda __th_4:
                                            (
                                                lambda __th_5:
                                                    (
                                                        lambda __th_6:
                                                            (
                                                                lambda __th_7:
                                                                    (
                                                                        lambda __th_8:
                                                                            (
                                                                                lambda __th_9:
                                                                                    (
                                                                                        lambda __th_10:
                                                                                            xa_be_x64_emit([2, t0, 5, tmp1], __th_10)
                                                                                    )(xa_be_x64_emit([85, tx, tx], __th_9))
                                                                            )(xa_be_x64_emit([79, tx, 11], __th_8))
                                                                    )(xa_be_x64_emit([25, 11, t0], __th_7))
                                                            )(xa_be_x64_emit([34, t0, 32], __th_6))
                                                    )(xa_be_x64_emit([1, t0, 11], __th_5))
                                            )(xa_be_x64_emit([56, 11, 11], __th_4))
                                    )(xa_be_x64_emit([80, 11, tx], __th_3))
                            )(xa_be_x64_load_op_xmm_typed(src_op, "f32", tx, loc_map, vmap, fr, data_map, __th_2))
                    )(xa_be_x64_emit([3, 5, tmp1, t0], __th_1))
            )(s0)
    )(xa_be_x64_pick_gpr_temp(None)) if al_equal(ety, "f32") else ((
        xa_be_x64_emit([168, tx, tx], s0)
        if al_num_eq(const_rep, 0)
        else xa_be_x64_emit_const_v16_load(const_rep, tx, s0)
    ) if (not (const_rep is None)) else ((
        lambda __th_1:
            (
                lambda __th_2:
                    (lambda __th_3: xa_be_x64_emit([85, tx, tx], __th_3))(xa_be_x64_emit([79, tx, 11], __th_2))
            )(xa_be_x64_load_op_gpr(src_op, 11, loc_map, vmap, fr, None, data_map, __th_1))
    )(s0) if al_equal(ety, "i64") else ((
        lambda t0:
            (
                lambda __th_1:
                    (
                        lambda __th_2:
                            (
                                lambda __th_3:
                                    (
                                        lambda __th_4:
                                            (
                                                lambda __th_5:
                                                    (
                                                        lambda __th_6:
                                                            (
                                                                lambda __th_7:
                                                                    (
                                                                        lambda __th_8:
                                                                            (lambda __th_9: xa_be_x64_emit([2, t0, 5, tmp1], __th_9))(xa_be_x64_emit([85, tx, tx], __th_8))
                                                                    )(xa_be_x64_emit([79, tx, 11], __th_7))
                                                            )(xa_be_x64_emit([25, 11, t0], __th_6))
                                                    )(xa_be_x64_emit([34, t0, 32], __th_5))
                                            )(xa_be_x64_emit([1, t0, 11], __th_4))
                                    )(xa_be_x64_emit([56, 11, 11], __th_3))
                            )(xa_be_x64_load_op_gpr(src_op, 11, loc_map, vmap, fr, None, data_map, __th_2))
                    )(xa_be_x64_emit([3, 5, tmp1, t0], __th_1))
            )(s0)
    )(xa_be_x64_pick_gpr_temp(None)) if al_equal(ety, "i32") else (
        lambda t0, mask, mul_k:
            (
                lambda __th_1:
                    (
                        lambda __th_2:
                            (
                                lambda __th_3:
                                    (
                                        lambda __th_4:
                                            (
                                                lambda __th_5:
                                                    (
                                                        lambda __th_6:
                                                            (
                                                                lambda __th_7:
                                                                    (lambda __th_8: xa_be_x64_emit([2, t0, 5, tmp1], __th_8))(xa_be_x64_emit([85, tx, tx], __th_7))
                                                            )(xa_be_x64_emit([79, tx, 11], __th_6))
                                                    )(xa_be_x64_emit([37, 11, t0], __th_5))
                                            )(xa_be_x64_emit([4, t0, mul_k], __th_4))
                                    )(xa_be_x64_emit([31, 11, mask], __th_3))
                            )(xa_be_x64_load_op_gpr(src_op, 11, loc_map, vmap, fr, None, data_map, __th_2))
                    )(xa_be_x64_emit([3, 5, tmp1, t0], __th_1))
            )(s0)
    )(xa_be_x64_pick_gpr_temp(None), (65535 if al_equal(ety, "i16") else 255), (281479271743489 if al_equal(ety, "i16") else 72340172838076673)))))))
    s2 = xa_be_x64_store_xmm(d0_xloc, tx, fr, s1)
    if (dx < 0):
        return xa_be_x64_emit([97, tx, 5, tmp0], s2)
    else:
        return s2

# Sign-extend rax (0) and r11 (11) to lane width `ety` and compute signed `rax > r11` as -1 / 0 in rax.
# local
def xa_be_x64_simd_int_cmpgt(ety, st):
    sh = (56 if al_equal(ety, "i8") else (48 if al_equal(ety, "i16") else (32 if al_equal(ety, "i32") else 0)))
    s0 = (
        (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (lambda __th_4: xa_be_x64_emit([36, 11, sh], __th_4))(xa_be_x64_emit([34, 11, sh], __th_3))
                        )(xa_be_x64_emit([36, 0, sh], __th_2))
                )(xa_be_x64_emit([34, 0, sh], __th_1))
        )(st)
        if (sh > 0)
        else st
    )
    __th_1 = s0
    __th_2 = xa_be_x64_emit([22, 0, 11], __th_1)
    __th_3 = xa_be_x64_emit([4, 0, 0], __th_2)
    __th_4 = xa_be_x64_emit([4, 11, -1], __th_3)
    return xa_be_x64_emit([76, "g", 0, 11], __th_4)

# Emit scalar emulation for one SIMD lane (f32, f64 or integer i8/i16/i32/i64) operating in tmp0/tmp1/tmp2; an op
# the lane type has no emulation for fails closed instead of falling into another op's sequence.
def xa_be_x64_simd_lane_step(opstr, ety, off, tmp0, tmp1, tmp2, tx, t2, st):
    d_a = al_wrap((tmp0 + off))
    d_b = al_wrap((tmp1 + off))
    d_c = al_wrap((tmp2 + off))
    fopc = xa_be_x64_simd_flt_lane_opc(opstr, ety)
    if (not (fopc is None)):
        return xa_be_x64_simd_flt_lane_binop(fopc, ety, d_a, d_b, tx, t2, st)
    elif al_equal(ety, "f64"):
        raise RuntimeError(("x64 SIMD: no f64 lane emulation for " + opstr))
    elif al_equal(ety, "f32"):
        if al_equal(opstr, "v.fma"):
            __th_1 = st
            __th_2 = xa_be_x64_emit([114, tx, 5, d_a], __th_1)
            __th_3 = xa_be_x64_emit([114, t2, 5, d_b], __th_2)
            __th_4 = xa_be_x64_emit([116, tx, tx], __th_3)
            __th_5 = xa_be_x64_emit([116, t2, t2], __th_4)
            __th_6 = xa_be_x64_emit([88, tx, t2], __th_5)
            __th_7 = xa_be_x64_emit([114, t2, 5, d_c], __th_6)
            __th_8 = xa_be_x64_emit([116, t2, t2], __th_7)
            __th_9 = xa_be_x64_emit([86, tx, t2], __th_8)
            __th_10 = xa_be_x64_emit([117, tx, tx], __th_9)
            return xa_be_x64_emit([115, 5, d_a, tx], __th_10)
        elif (al_equal(opstr, "v.cmpeq") or al_equal(opstr, "v.cmpgt")):
            lf_r = xa_be_x64_new_lbl(".Lvf32cf_", st)
            lf = head(lf_r)
            ldn_r = xa_be_x64_new_lbl(".Lvf32cd_", tail(lf_r))
            ldn = head(ldn_r)
            s0 = (
                lambda __th_1:
                    (
                        lambda __th_2:
                            (
                                lambda __th_3:
                                    (
                                        lambda __th_4:
                                            (lambda __th_5: xa_be_x64_emit([91, tx, t2], __th_5))(xa_be_x64_emit([116, t2, t2], __th_4))
                                    )(xa_be_x64_emit([116, tx, tx], __th_3))
                            )(xa_be_x64_emit([114, t2, 5, d_b], __th_2))
                    )(xa_be_x64_emit([114, tx, 5, d_a], __th_1))
            )(tail(ldn_r))
            s1 = (
                xa_be_x64_emit([5, "be", lf], s0)
                if al_equal(opstr, "v.cmpgt")
                else (
                    lambda __th_1:
                        (lambda __th_2: xa_be_x64_emit([5, "ne", lf], __th_2))(xa_be_x64_emit([5, "b", lf], __th_1))
                )(s0)
            )
            __th_1 = s1
            __th_2 = xa_be_x64_emit([4, 11, -1], __th_1)
            __th_3 = xa_be_x64_emit([7, ldn], __th_2)
            __th_4 = xa_be_x64_emit([0, lf], __th_3)
            __th_5 = xa_be_x64_emit([4, 11, 0], __th_4)
            __th_6 = xa_be_x64_emit([0, ldn], __th_5)
            return xa_be_x64_emit([136, 5, d_a, 11], __th_6)
        else:
            raise RuntimeError(("x64 SIMD: no f32 lane emulation for " + opstr))
    else:
        ld_ins = (38 if al_equal(ety, "i8") else (135 if al_equal(ety, "i32") else 2))
        s1 = (
            (
                lambda __th_1:
                    (
                        lambda __th_2:
                            (
                                lambda __th_3:
                                    (lambda __th_4: xa_be_x64_emit([25, 0, 11], __th_4))(xa_be_x64_emit([34, 11, 8], __th_3))
                            )(xa_be_x64_emit([38, 11, 5, al_wrap((d_a + 1))], __th_2))
                    )(xa_be_x64_emit([38, 0, 5, d_a], __th_1))
            )(st)
            if al_equal(ety, "i16")
            else xa_be_x64_emit([ld_ins, 0, 5, d_a], st)
        )
        s2 = (
            (
                lambda __th_1:
                    (
                        lambda __th_2:
                            (
                                lambda __th_3:
                                    (
                                        lambda __th_4:
                                            (
                                                lambda __th_5:
                                                    (lambda __th_6: xa_be_x64_emit([19, 0], __th_6))(xa_be_x64_emit([25, 11, 0], __th_5))
                                            )(xa_be_x64_emit([34, 0, 8], __th_4))
                                    )(xa_be_x64_emit([38, 0, 5, al_wrap((d_b + 1))], __th_3))
                            )(xa_be_x64_emit([18, 0], __th_2))
                    )(xa_be_x64_emit([38, 11, 5, d_b], __th_1))
            )(s1)
            if al_equal(ety, "i16")
            else xa_be_x64_emit([ld_ins, 11, 5, d_b], s1)
        )
        s3 = (xa_be_x64_emit([23, 0, 11], s2) if al_equal(opstr, "v.add") else (xa_be_x64_emit([24, 0, 11], s2) if al_equal(opstr, "v.sub") else (xa_be_x64_emit([37, 0, 11], s2) if al_equal(opstr, "v.mul") else ((
            lambda s3a:
                (
                    (
                        lambda __th_1:
                            (
                                lambda __th_2:
                                    (
                                        lambda __th_3:
                                            (
                                                lambda __th_4:
                                                    (lambda __th_5: xa_be_x64_emit([23, 0, 11], __th_5))(xa_be_x64_emit([34, 11, 8], __th_4))
                                            )(xa_be_x64_emit([38, 11, 5, al_wrap((d_c + 1))], __th_3))
                                    )(xa_be_x64_emit([23, 0, 11], __th_2))
                            )(xa_be_x64_emit([38, 11, 5, d_c], __th_1))
                    )(s3a)
                    if al_equal(ety, "i16")
                    else (
                        lambda __th_1:
                            (
                                lambda __th_2:
                                    xa_be_x64_emit([23, 0, 11], __th_2)
                            )(xa_be_x64_emit([ld_ins, 11, 5, d_c], __th_1))
                    )(s3a)
                )
        )(xa_be_x64_emit([37, 0, 11], s2)) if al_equal(opstr, "v.fma") else (xa_be_x64_simd_int_cmpgt(ety, s2) if al_equal(opstr, "v.cmpgt") else (xa_be_x64_simd_int_minmax(opstr, ety, s2) if (al_equal(opstr, "v.min") or al_equal(opstr, "v.max")) else ((
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (lambda __th_4: xa_be_x64_emit([76, "e", 0, 11], __th_4))(xa_be_x64_emit([4, 11, -1], __th_3))
                        )(xa_be_x64_emit([4, 0, 0], __th_2))
                )(xa_be_x64_emit([22, 0, 11], __th_1))
        )(s2) if al_equal(opstr, "v.cmpeq") else raise_err(("x64 SIMD: no integer lane emulation for " + opstr)))))))))
        if al_equal(ety, "i8"):
            return xa_be_x64_emit([39, 5, d_a, 0], s3)
        elif al_equal(ety, "i16"):
            __th_1 = s3
            __th_2 = xa_be_x64_emit([39, 5, d_a, 0], __th_1)
            __th_3 = xa_be_x64_emit([35, 0, 8], __th_2)
            return xa_be_x64_emit([39, 5, al_wrap((d_a + 1)), 0], __th_3)
        elif al_equal(ety, "i32"):
            return xa_be_x64_emit([136, 5, d_a, 0], s3)
        else:
            return xa_be_x64_emit([3, 5, d_a, 0], s3)

# Unroll scalar lane-by-lane emulation for SIMD ops without a baseline SSE2 instruction (e.g. v.cmpeq f64, i32/f32 ops).
def xa_be_x64_simd_lane_loop(opstr, ety, idx, lanes, eb, tmp0, tmp1, tmp2, tx, t2, st):
    if (idx >= lanes):
        return st
    else:
        off = al_wrap((idx * eb))
        st1 = (
            (
                lambda lf_r:
                    (
                        lambda lf:
                            (
                                lambda ldn_r:
                                    (
                                        lambda ldn:
                                            (
                                                lambda s0:
                                                    (
                                                        lambda s1:
                                                            (
                                                                lambda __th_1:
                                                                    (
                                                                        lambda __th_2:
                                                                            (
                                                                                lambda __th_3:
                                                                                    (
                                                                                        lambda __th_4:
                                                                                            (
                                                                                                lambda __th_5:
                                                                                                    (
                                                                                                        lambda __th_6:
                                                                                                            xa_be_x64_emit([3, 5, al_wrap((tmp0 + off)), 11], __th_6)
                                                                                                    )(xa_be_x64_emit([0, ldn], __th_5))
                                                                                            )(xa_be_x64_emit([4, 11, 0], __th_4))
                                                                                    )(xa_be_x64_emit([0, lf], __th_3))
                                                                            )(xa_be_x64_emit([7, ldn], __th_2))
                                                                    )(xa_be_x64_emit([4, 11, -1], __th_1))
                                                            )(s1)
                                                    )((
                                                            xa_be_x64_emit([5, "be", lf], s0)
                                                            if al_equal(opstr, "v.cmpgt")
                                                            else (
                                                                lambda __th_1:
                                                                    (lambda __th_2: xa_be_x64_emit([5, "ne", lf], __th_2))(xa_be_x64_emit([5, "b", lf], __th_1))
                                                            )(s0)
                                                        ))
                                            )((
                                                    lambda __th_1:
                                                        (
                                                            lambda __th_2:
                                                                (
                                                                    lambda __th_3:
                                                                        xa_be_x64_emit([91, tx, t2], __th_3)
                                                                )(xa_be_x64_emit([95, t2, 5, al_wrap((tmp1 + off))], __th_2))
                                                        )(xa_be_x64_emit([95, tx, 5, al_wrap((tmp0 + off))], __th_1))
                                                )(tail(ldn_r)))
                                    )(head(ldn_r))
                            )(xa_be_x64_new_lbl(".Lvf64cd_", tail(lf_r)))
                    )(head(lf_r))
            )(xa_be_x64_new_lbl(".Lvf64cf_", st))
            if (al_equal(ety, "f64") and (al_equal(opstr, "v.cmpeq") or al_equal(opstr, "v.cmpgt")))
            else xa_be_x64_simd_lane_step(opstr, ety, off, tmp0, tmp1, tmp2, tx, t2, st)
        )
        return xa_be_x64_simd_lane_loop(opstr, ety, al_wrap((idx + 1)), lanes, eb, tmp0, tmp1, tmp2, tx, t2, st1)

# Spill vector inputs into tmp0..tmp2, run scalar lane-by-lane emulation, and reload the 128-bit result.
def xa_be_x64_emit_v_lane_op(opstr, d0_xloc, vty, op_a, op_b, op_c, loc_map, vmap, fr, data_map, st):
    vi = xa_be_x64_vec_info(vty)
    ety = nth(0, vi)
    lanes = nth(1, vi)
    eb = nth(2, vi)
    tmp0 = xa_be_x64_fr_tmp0(fr)
    tmp1 = xa_be_x64_fr_tmp1(fr)
    tmp2 = xa_be_x64_fr_tmp2(fr)
    bx = (
        xa_be_x64_op_xmm_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_b), loc_map, vmap, fr))
        if ((not (op_b is None)) and al_eq(xa_air_v_op_tag(op_b), sym("var")))
        else -1
    )
    cx = (
        xa_be_x64_op_xmm_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_c), loc_map, vmap, fr))
        if ((not (op_c is None)) and al_eq(xa_air_v_op_tag(op_c), sym("var")))
        else -1
    )
    tx = xa_be_x64_pick_xmm_temp(fr, [bx, cx])
    t2 = xa_be_x64_pick_xmm_temp(fr, [tx, bx, cx])
    is_fl = (al_equal(ety, "f64") or al_equal(ety, "f32"))
    s0 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (lambda __th_3: xa_be_x64_emit([98, 4, 16, t2], __th_3))(xa_be_x64_emit([98, 4, 0, tx], __th_2))
            )(xa_be_x64_emit([12, 4, 32], __th_1))
    )(st)
    s1 = (s0 if al_truthy(is_fl) else xa_be_x64_emit([18, 0], s0))
    s2 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    xa_be_x64_emit([98, 5, tmp1, tx], __th_4)
                            )(xa_be_x64_load_op_xmm(op_b, tx, loc_map, vmap, fr, data_map, __th_3))
                    )(xa_be_x64_emit([98, 5, tmp0, tx], __th_2))
            )(xa_be_x64_load_op_xmm(op_a, tx, loc_map, vmap, fr, data_map, __th_1))
    )(s1)
    s3 = (
        s2
        if (op_c is None)
        else (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_x64_emit([98, 5, tmp2, tx], __th_2)
                )(xa_be_x64_load_op_xmm(op_c, tx, loc_map, vmap, fr, data_map, __th_1))
        )(s2)
    )
    s4 = xa_be_x64_simd_lane_loop(opstr, ety, 0, lanes, eb, tmp0, tmp1, tmp2, tx, t2, s3)
    s5 = (s4 if al_truthy(is_fl) else xa_be_x64_emit([19, 0], s4))
    s6 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (lambda __th_3: xa_be_x64_emit([11, 4, 32], __th_3))(xa_be_x64_emit([97, tx, 4, 0], __th_2))
            )(xa_be_x64_emit([97, t2, 4, 16], __th_1))
    )(s5)
    dx = xa_be_x64_op_xmm_id(d0_xloc)
    if (dx >= 0):
        return xa_be_x64_emit([97, dx, 5, tmp0], s6)
    else:
        return xa_be_x64_mov_xloc(d0_xloc, cons(sym("mem-simd"), tmp0), fr, s6)

# Lower v.add, v.sub, v.mul, v.min, v.max, v.cmpeq, v.cmpgt using native SSE2 when available, else lane emulation.
def xa_be_x64_emit_v_binop(opstr, d0_xloc, args, valtbl, loc_map, vmap, fr, data_map, st):
    op_a = nth(0, args)
    op_b = nth(1, args)
    vty = xa_air_v_op_type(op_a, valtbl)
    vi = xa_be_x64_vec_info(vty)
    ety = nth(0, vi)
    tb = nth(3, vi)
    opc = (xa_be_x64_v_binop_opc_16(opstr, ety) if al_num_eq(tb, 16) else None)
    if (not (opc is None)):
        return xa_be_x64_emit_xmm_binop_ex(opc, d0_xloc, op_a, op_b, loc_map, vmap, fr, data_map, st, (ety if al_truthy(xa_be_x64_v_float_p(ety)) else "i64"), None, True)
    else:
        return xa_be_x64_emit_v_lane_op(opstr, d0_xloc, vty, op_a, op_b, None, loc_map, vmap, fr, data_map, st)

# Find an allocated XMM operand, or report that it needs materialization.
def xa_be_x64_op_xmm_reg(op, loc_map, vmap, fr):
    if al_eq(xa_air_v_op_tag(op), sym("var")):
        return xa_be_x64_op_xmm_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op), loc_map, vmap, fr))
    else:
        return -1

# Preserve borrowed XMM/YMM temporaries around VEX ops, using 8-byte movsd when the function has no SIMD.
# local
def xa_be_x64_fpx_save(xs, off, save, fr, st):
    if (xs is None):
        return st
    else:
        simd = xa_be_x64_fr_has_simd(fr)
        step = (32 if al_truthy(simd) else 16)
        ins = (([128, 4, off, head(xs)] if al_truthy(save) else [127, head(xs), 4, off]) if al_truthy(simd) else ([96, 4, off, head(xs)] if al_truthy(save) else [95, head(xs), 4, off]))
        return xa_be_x64_fpx_save(tail(xs), al_wrap((off + step)), save, fr, xa_be_x64_emit(ins, st))

# F16C widens the low four half lanes; a legacy shuffle selects lanes 4..7 without modifying the input.
# local
def xa_be_x64_f16_widen(vec_p, dst, a, hi, lm, vm, fr, dm, st):
    dx = xa_be_x64_op_xmm_id(dst)
    r = (dx if (dx >= 0) else xa_be_x64_pick_xmm_temp(fr, None))
    saved = ([r] if ((dx < 0) and (not al_truthy(xa_be_x64_xmm_free_p(fr, r)))) else None)
    nb = (32 if al_truthy(xa_be_x64_fr_has_simd(fr)) else 16)
    s = (
        (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_x64_fpx_save(saved, 0, True, fr, __th_2)
                )(xa_be_x64_emit([12, 4, nb], __th_1))
        )(st)
        if al_truthy(saved)
        else st
    )
    v = (
        xa_be_x64_load_op_xmm(a, r, lm, vm, fr, dm, s)
        if al_truthy(vec_p)
        else (
            lambda __th_1:
                (
                    lambda __th_2:
                        (lambda __th_3: xa_be_x64_emit([79, r, 11], __th_3))(xa_be_x64_emit([31, 11, 65535], __th_2))
                )(xa_be_x64_load_op_gpr(a, 11, lm, vm, fr, None, dm, __th_1))
        )(s)
    )
    o = (
        lambda __th_1:
            (lambda __th_2: xa_be_x64_store_xmm(dst, r, fr, __th_2))(xa_be_x64_emit([225, r, r], __th_1))
    )((xa_be_x64_emit([155, r, r, 238], v) if al_truthy(hi) else v))
    if al_truthy(saved):
        __th_1 = o
        __th_2 = xa_be_x64_fpx_save(saved, 0, None, fr, __th_1)
        return xa_be_x64_emit([11, 4, nb], __th_2)
    else:
        return o

# Narrow one lane and canonicalize every half NaN in the integer domain, ignoring the converted NaN's sign/payload.
# local
def xa_be_x64_f16_narrow_s(dst, x, lm, vm, fr, dm, st):
    r = xa_be_x64_pick_xmm_temp(fr, None)
    saved = (None if al_truthy(xa_be_x64_xmm_free_p(fr, r)) else [r])
    nb = (32 if al_truthy(xa_be_x64_fr_has_simd(fr)) else 16)
    nan = xa_be_x64_new_lbl(".Lf16nan_", st)
    done = xa_be_x64_new_lbl(".Lf16ok_", tail(nan))
    s0 = (
        (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_x64_fpx_save(saved, 0, True, fr, __th_2)
                )(xa_be_x64_emit([12, 4, nb], __th_1))
        )(tail(done))
        if al_truthy(saved)
        else tail(done)
    )
    s1 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            (
                                                lambda __th_6:
                                                    (
                                                        lambda __th_7:
                                                            (
                                                                lambda __th_8:
                                                                    (
                                                                        lambda __th_9:
                                                                            (
                                                                                lambda __th_10:
                                                                                    (
                                                                                        lambda __th_11:
                                                                                            (
                                                                                                lambda __th_12:
                                                                                                    (
                                                                                                        lambda __th_13:
                                                                                                            (
                                                                                                                lambda __th_14:
                                                                                                                    (
                                                                                                                        lambda __th_15:
                                                                                                                            (
                                                                                                                                lambda __th_16:
                                                                                                                                    (
                                                                                                                                        lambda __th_17:
                                                                                                                                            xa_be_x64_store_gpr(dst, 11, __th_17)
                                                                                                                                    )(xa_be_x64_emit([0, head(done)], __th_16))
                                                                                                                            )(xa_be_x64_emit([4, 11, 32256], __th_15))
                                                                                                                    )(xa_be_x64_emit([0, head(nan)], __th_14))
                                                                                                            )(xa_be_x64_emit([5, "be", head(done)], __th_13))
                                                                                                    )(xa_be_x64_emit([10, 11, 31744], __th_12))
                                                                                            )(xa_be_x64_emit([5, "ae", head(done)], __th_11))
                                                                                    )(xa_be_x64_emit([10, 11, 32768], __th_10))
                                                                            )(xa_be_x64_emit([5, "a", head(nan)], __th_9))
                                                                    )(xa_be_x64_emit([10, 11, 64512], __th_8))
                                                            )(xa_be_x64_emit([31, 11, 65535], __th_7))
                                                    )(xa_be_x64_emit([80, 11, r], __th_6))
                                            )(xa_be_x64_emit([226, r, r, 0], __th_5))
                                    )(xa_be_x64_emit([79, r, 11], __th_4))
                            )(xa_be_x64_emit([56, 11, 11], __th_3))
                    )(xa_be_x64_emit([80, 11, r], __th_2))
            )(xa_be_x64_load_op_xmm_typed(x, "f32", r, lm, vm, fr, dm, __th_1))
    )(s0)
    if al_truthy(saved):
        __th_1 = s1
        __th_2 = xa_be_x64_fpx_save(saved, 0, None, fr, __th_1)
        return xa_be_x64_emit([11, 4, nb], __th_2)
    else:
        return s1

# Convert the two halves with RNE and blend in the positive canonical NaN using packed unordered masks.
# local
def xa_be_x64_f16_narrow_v(dst, lo, hi, lm, vm, fr, dm, st):
    avoid = [xa_be_x64_op_xmm_id(dst), xa_be_x64_v_op_xid(lo, lm, vm, fr), xa_be_x64_v_op_xid(hi, lm, vm, fr)]
    a = xa_be_x64_sdot_temp(avoid)
    b = xa_be_x64_sdot_temp(cons(a, avoid))
    m = xa_be_x64_sdot_temp(cons(b, cons(a, avoid)))
    n = xa_be_x64_sdot_temp(cons(m, cons(b, cons(a, avoid))))
    xs = [a, b, m, n]
    __th_1 = st
    __th_2 = xa_be_x64_emit([12, 4, 128], __th_1)
    __th_3 = xa_be_x64_fpx_save(xs, 0, True, fr, __th_2)
    __th_4 = xa_be_x64_load_op_xmm(lo, m, lm, vm, fr, dm, __th_3)
    __th_5 = xa_be_x64_load_op_xmm(hi, n, lm, vm, fr, dm, __th_4)
    __th_6 = xa_be_x64_emit([226, a, m, 0], __th_5)
    __th_7 = xa_be_x64_emit([226, b, n, 0], __th_6)
    __th_8 = xa_be_x64_emit([85, a, b], __th_7)
    __th_9 = xa_be_x64_emit([223, m, m, 3], __th_8)
    __th_10 = xa_be_x64_emit([223, n, n, 3], __th_9)
    __th_11 = xa_be_x64_emit([222, m, n], __th_10)
    __th_12 = xa_be_x64_emit([4, 11, 9079395389357981184], __th_11)
    __th_13 = xa_be_x64_emit([79, b, 11], __th_12)
    __th_14 = xa_be_x64_emit([85, b, b], __th_13)
    __th_15 = xa_be_x64_emit([195, b, m], __th_14)
    __th_16 = xa_be_x64_emit([224, m, a], __th_15)
    __th_17 = xa_be_x64_emit([83, m, b], __th_16)
    __th_18 = xa_be_x64_store_xmm(dst, m, fr, __th_17)
    __th_19 = xa_be_x64_fpx_save(xs, 0, None, fr, __th_18)
    return xa_be_x64_emit([11, 4, 128], __th_19)

# Select only the hot, feature-marked FP16 forms; the other arm has already become an ordinary runtime call.
def xa_be_x64_emit_f16(ins, dst, lm, vm, fr, dm, st):
    op = xa_air_inst_op(ins)
    args = xa_air_inst_args(ins)
    xa_be_x64_fpx_require(ins, "f16c")
    if al_equal(op, "l.f16.widen"):
        return xa_be_x64_f16_widen(None, dst, head(args), None, lm, vm, fr, dm, st)
    elif al_equal(op, "l.f16.narrow"):
        return xa_be_x64_f16_narrow_s(dst, head(args), lm, vm, fr, dm, st)
    elif al_equal(op, "v.f16.widen"):
        return xa_be_x64_f16_widen(True, dst, head(args), al_equal(nth(1, args), [sym("imm-i"), 1]), lm, vm, fr, dm, st)
    else:
        return xa_be_x64_f16_narrow_v(dst, head(args), nth(1, args), lm, vm, fr, dm, st)

# Use a negated-product FMA for scalar subtraction so input NaN signs are not changed before propagation.
def xa_be_x64_emit_hw_fma_ex(packed_p, sub_p, ety, dst, op_a, op_b, op_c, loc_map, vmap, fr, data_map, st):
    dx = xa_be_x64_op_xmm_id(dst)
    ax = xa_be_x64_op_xmm_reg(op_a, loc_map, vmap, fr)
    bx = xa_be_x64_op_xmm_reg(op_b, loc_map, vmap, fr)
    cx = xa_be_x64_op_xmm_reg(op_c, loc_map, vmap, fr)
    rd = (dx if (dx >= 0) else xa_be_x64_pick_xmm_temp(fr, [ax, bx, cx]))
    forbid = [rd, ax, bx, cx]
    save_a = (al_bool((ax < 0)) or (al_bool(al_num_eq(ax, rd)) and al_bool((not al_num_eq(cx, rd)))))
    ra = (xa_be_x64_pick_xmm_temp(fr, forbid) if al_truthy(save_a) else ax)
    same_ab = (al_equal(op_a, op_b) if al_truthy(save_a) else None)
    save_b = (
        al_bool((not al_truthy(same_ab))) and
        (al_bool((bx < 0)) or (al_bool(al_num_eq(bx, rd)) and al_bool((not al_num_eq(cx, rd)))))
    )
    rb = (ra if al_truthy(same_ab) else (xa_be_x64_pick_xmm_temp(fr, cons(ra, forbid)) if al_truthy(save_b) else bx))
    saved = xa_append_fast(
        ([rd] if ((dx < 0) and (not al_truthy(xa_be_x64_xmm_free_p(fr, rd)))) else None),
        xa_append_fast(
            ([ra] if (al_truthy(save_a) and (not al_truthy(xa_be_x64_xmm_free_p(fr, ra)))) else None),
            ([rb] if (al_truthy(save_b) and (not al_truthy(xa_be_x64_xmm_free_p(fr, rb)))) else None)
        )
    )
    nb = al_wrap((xa_list_len(saved) * (32 if al_truthy(xa_be_x64_fr_has_simd(fr)) else 16)))
    s0 = (
        (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_x64_fpx_save(saved, 0, True, fr, __th_2)
                )(xa_be_x64_emit([12, 4, nb], __th_1))
        )(st)
        if al_truthy(saved)
        else st
    )
    s1 = (
        xa_be_x64_load_op_xmm_typed(op_a, ety, ra, loc_map, vmap, fr, data_map, s0)
        if al_truthy(save_a)
        else s0
    )
    s2 = (
        xa_be_x64_load_op_xmm_typed(op_b, ety, rb, loc_map, vmap, fr, data_map, s1)
        if al_truthy(save_b)
        else s1
    )
    opc = ((125 if al_equal(ety, "f32") else 110) if al_truthy(packed_p) else ((216 if al_equal(ety, "f32") else 215) if al_truthy(sub_p) else (162 if al_equal(ety, "f32") else 161)))
    s3 = (
        lambda __th_1:
            (
                lambda __th_2:
                    xa_be_x64_emit(([opc, rd, ra, rb, 0] if al_truthy(packed_p) else [opc, rd, ra, rb]), __th_2)
            )(xa_be_x64_load_op_xmm_typed(op_c, ety, rd, loc_map, vmap, fr, data_map, __th_1))
    )(s2)
    s4 = xa_be_x64_store_xmm(dst, rd, fr, s3)
    if al_truthy(saved):
        __th_1 = s4
        __th_2 = xa_be_x64_fpx_save(saved, 0, None, fr, __th_1)
        return xa_be_x64_emit([11, 4, nb], __th_2)
    else:
        return s4

# Select the feature-marked 128-bit FP FMA or the unchanged integer lane emulation.
def xa_be_x64_emit_v_fma(ins, d0_xloc, args, valtbl, loc_map, vmap, fr, data_map, st):
    op_a = nth(0, args)
    op_b = nth(1, args)
    op_c = nth(2, args)
    vty = xa_air_v_op_type(op_a, valtbl)
    vi = xa_be_x64_vec_info(vty)
    ety = nth(0, vi)
    lanes = nth(1, vi)
    if ((al_equal(ety, "f64") and al_num_eq(lanes, 2)) or
        (al_equal(ety, "f32") and al_num_eq(lanes, 4))):
        xa_be_x64_fpx_require(ins, "fma3")
        return xa_be_x64_emit_hw_fma_ex(True, None, ety, d0_xloc, op_a, op_b, op_c, loc_map, vmap, fr, data_map, st)
    elif al_truthy(xa_air_v_float_type_p(ety)):
        raise RuntimeError("x64 FP v.fma has no legal native lowering")
    else:
        return xa_be_x64_emit_v_lane_op("v.fma", d0_xloc, vty, op_a, op_b, op_c, loc_map, vmap, fr, data_map, st)

# Extract the high-byte sign bit of each multi-byte lane from a pmovmskb result into consecutive low bits.
def xa_be_x64_pack_movemask_loop(idx, lanes, eb, rd, tmp0, st):
    if (idx >= lanes):
        return st
    else:
        st1 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                xa_be_x64_emit([31, 11, 1], __th_3)
                        )(xa_be_x64_emit([35, 11, al_wrap((al_wrap((idx * eb)) + al_wrap((eb - 1))))], __th_2))
                )(xa_be_x64_emit([2, 11, 5, tmp0], __th_1))
        )(st)
        return xa_be_x64_pack_movemask_loop(al_wrap((idx + 1)), lanes, eb, rd, tmp0, (
            xa_be_x64_emit([25, rd, 11], st1)
            if al_num_eq(idx, 0)
            else (
                lambda __th_1:
                    (lambda __th_2: xa_be_x64_emit([25, rd, 11], __th_2))(xa_be_x64_emit([34, 11, idx], __th_1))
            )(st1)
        ))

# Lower v.movemask via SSE2 `pmovmskb`, masking for sub-16-byte vectors or packing wider-lane sign bits.
def xa_be_x64_emit_v_movemask(d0_xloc, src_op, valtbl, loc_map, vmap, fr, data_map, st):
    vty = xa_air_v_op_type(src_op, valtbl)
    vi = xa_be_x64_vec_info(vty)
    lanes = nth(1, vi)
    eb = nth(2, vi)
    dg = xa_be_x64_op_gpr_id(d0_xloc)
    t0 = (dg if (dg >= 0) else xa_be_x64_pick_gpr_temp(None))
    tx = xa_be_x64_pick_xmm_temp(fr, None)
    tmp0 = xa_be_x64_fr_tmp0(fr)
    tmp1 = xa_be_x64_fr_tmp1(fr)
    s0 = (xa_be_x64_emit([3, 5, tmp1, t0], st) if (dg < 0) else st)
    s1 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (lambda __th_4: xa_be_x64_emit([97, tx, 5, tmp0], __th_4))(xa_be_x64_emit([84, t0, tx], __th_3))
                    )(xa_be_x64_load_op_xmm(src_op, tx, loc_map, vmap, fr, data_map, __th_2))
            )(xa_be_x64_emit([98, 5, tmp0, tx], __th_1))
    )(s0)
    s2 = (
        (
            lambda lmask:
                (xa_be_x64_emit([31, t0, lmask], s1) if (lanes < 16) else s1)
        )(al_wrap((al_wrap((1 << (lanes & 63))) - 1)))
        if al_num_eq(eb, 1)
        else (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                xa_be_x64_pack_movemask_loop(0, lanes, eb, t0, tmp0, __th_3)
                        )(xa_be_x64_emit([4, t0, 0], __th_2))
                )(xa_be_x64_emit([3, 5, tmp0, t0], __th_1))
        )(s1)
    )
    s3 = xa_be_x64_store_gpr(d0_xloc, t0, s2)
    if (dg < 0):
        return xa_be_x64_emit([2, t0, 5, tmp1], s3)
    else:
        return s3

# Emit one horizontal floating-point reduction step (add, mul, or NaN-propagating min/max) on XMM accumulators.
def xa_be_x64_simd_red_float_step(rop, ety, d_x, tx, t2, st):
    s0 = (
        (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_x64_emit([116, t2, t2], __th_2)
                )(xa_be_x64_emit([114, t2, 5, d_x], __th_1))
        )(st)
        if al_equal(ety, "f32")
        else xa_be_x64_emit([95, t2, 5, d_x], st)
    )
    if al_equal(rop, "mul"):
        return xa_be_x64_emit([88, tx, t2], s0)
    elif (al_equal(rop, "min") or al_equal(rop, "max")):
        lsk_r = xa_be_x64_new_lbl(".Lvrfs_", s0)
        lsk = head(lsk_r)
        lcp_r = xa_be_x64_new_lbl(".Lvrfc_", tail(lsk_r))
        lcp = head(lcp_r)
        cc = ("ae" if al_equal(rop, "min") else "be")
        __th_1 = tail(lcp_r)
        __th_2 = xa_be_x64_emit([91, tx, tx], __th_1)
        __th_3 = xa_be_x64_emit([5, "b", lsk], __th_2)
        __th_4 = xa_be_x64_emit([91, t2, t2], __th_3)
        __th_5 = xa_be_x64_emit([5, "b", lcp], __th_4)
        __th_6 = xa_be_x64_emit([91, t2, tx], __th_5)
        __th_7 = xa_be_x64_emit([5, cc, lsk], __th_6)
        __th_8 = xa_be_x64_emit([0, lcp], __th_7)
        __th_9 = xa_be_x64_emit([94, tx, t2], __th_8)
        return xa_be_x64_emit([0, lsk], __th_9)
    else:
        return xa_be_x64_emit([86, tx, t2], s0)

# Unroll horizontal floating-point vector reduction across lanes 1..N-1.
def xa_be_x64_simd_red_float_loop(rop, ety, idx, lanes, eb, tmp0, tx, t2, st):
    if (idx >= lanes):
        return st
    else:
        return xa_be_x64_simd_red_float_loop(rop, ety, al_wrap((idx + 1)), lanes, eb, tmp0, tx, t2, xa_be_x64_simd_red_float_step(rop, ety, al_wrap((tmp0 + al_wrap((idx * eb)))), tx, t2, st))

# Unroll horizontal integer vector reduction (add/mul/and/or/xor/signed min/max) across lanes 1..N-1.
def xa_be_x64_simd_red_int_loop(rop, ety, idx, lanes, eb, tmp0, r_acc, st):
    if (idx >= lanes):
        return st
    else:
        d_x = al_wrap((tmp0 + al_wrap((idx * eb))))
        s1 = (xa_be_x64_emit([38, 11, 5, d_x], st) if al_equal(ety, "i8") else ((
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (
                                    lambda __th_4:
                                        (
                                            lambda __th_5:
                                                (lambda __th_6: xa_be_x64_emit([19, r_acc], __th_6))(xa_be_x64_emit([25, 11, r_acc], __th_5))
                                        )(xa_be_x64_emit([34, r_acc, 8], __th_4))
                                )(xa_be_x64_emit([38, r_acc, 5, al_wrap((d_x + 1))], __th_3))
                        )(xa_be_x64_emit([18, r_acc], __th_2))
                )(xa_be_x64_emit([38, 11, 5, d_x], __th_1))
        )(st) if al_equal(ety, "i16") else (xa_be_x64_emit([135, 11, 5, d_x], st) if al_equal(ety, "i32") else xa_be_x64_emit([2, 11, 5, d_x], st))))
        sh = (56 if al_equal(ety, "i8") else (48 if al_equal(ety, "i16") else (32 if al_equal(ety, "i32") else 0)))
        s2 = (
            (
                lambda __th_1:
                    (lambda __th_2: xa_be_x64_emit([36, 11, sh], __th_2))(xa_be_x64_emit([34, 11, sh], __th_1))
            )(s1)
            if ((al_equal(rop, "min") or al_equal(rop, "max")) and (sh > 0))
            else s1
        )
        s3 = (xa_be_x64_emit([37, r_acc, 11], s2) if al_equal(rop, "mul") else (xa_be_x64_emit([26, r_acc, 11], s2) if al_equal(rop, "and") else (xa_be_x64_emit([25, r_acc, 11], s2) if al_equal(rop, "or") else (xa_be_x64_emit([27, r_acc, 11], s2) if al_equal(rop, "xor") else ((
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_x64_emit([76, "l", r_acc, 11], __th_2)
                )(xa_be_x64_emit([22, 11, r_acc], __th_1))
        )(s2) if al_equal(rop, "min") else ((
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_x64_emit([76, "g", r_acc, 11], __th_2)
                )(xa_be_x64_emit([22, 11, r_acc], __th_1))
        )(s2) if al_equal(rop, "max") else xa_be_x64_emit([23, r_acc, 11], s2)))))))
        return xa_be_x64_simd_red_int_loop(rop, ety, al_wrap((idx + 1)), lanes, eb, tmp0, r_acc, s3)

# Lower v.reduce by spilling the vector to tmp0 and folding all lanes into a scalar GPR or XMM result.
def xa_be_x64_emit_v_reduce(d0_xloc, args, valtbl, loc_map, vmap, fr, data_map, st):
    a0 = head(args)
    has_rop = (pairp(args) and al_eq(xa_air_v_op_tag(a0), sym("imm-sym")))
    rop = (string_downcase(xa_air_v_op_arg1(a0)) if al_truthy(has_rop) else "add")
    rem = (tail(args) if al_truthy(has_rop) else args)
    has_ty = (pairp(rem) and al_eq(xa_air_v_op_tag(head(rem)), sym("imm-type")))
    src_op = (nth(1, rem) if al_truthy(has_ty) else head(rem))
    vty = xa_air_v_op_type(src_op, valtbl)
    vi = xa_be_x64_vec_info(vty)
    ety = nth(0, vi)
    lanes = nth(1, vi)
    eb = nth(2, vi)
    is_fl = (al_equal(ety, "f64") or al_equal(ety, "f32"))
    tmp0 = xa_be_x64_fr_tmp0(fr)
    tmp1 = xa_be_x64_fr_tmp1(fr)
    tx = (
        xa_be_x64_op_xmm_id(d0_xloc)
        if (xa_be_x64_op_xmm_id(d0_xloc) >= 0)
        else xa_be_x64_pick_xmm_temp(fr, None)
    )
    if al_truthy(is_fl):
        dx = xa_be_x64_op_xmm_id(d0_xloc)
        t2 = xa_be_x64_pick_xmm_temp(fr, [tx])
        s0 = (xa_be_x64_emit([98, 5, tmp1, tx], st) if (dx < 0) else st)
        s1 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (
                                    lambda __th_4:
                                        xa_be_x64_emit([98, 5, tmp0, tx], __th_4)
                                )(xa_be_x64_load_op_xmm(src_op, tx, loc_map, vmap, fr, data_map, __th_3))
                        )(xa_be_x64_emit([98, 4, 0, t2], __th_2))
                )(xa_be_x64_emit([12, 4, 16], __th_1))
        )(s0)
        s2 = ((lambda __th_1: xa_be_x64_emit([116, tx, tx], __th_1))(s1) if al_equal(ety, "f32") else s1)
        s3 = xa_be_x64_simd_red_float_loop(rop, ety, 1, lanes, eb, tmp0, tx, t2, s2)
        s4 = (xa_be_x64_emit([117, tx, tx], s3) if al_equal(ety, "f32") else s3)
        s5 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                xa_be_x64_store_xmm(d0_xloc, tx, fr, __th_3)
                        )(xa_be_x64_emit([11, 4, 16], __th_2))
                )(xa_be_x64_emit([97, t2, 4, 0], __th_1))
        )(s4)
        if (dx < 0):
            return xa_be_x64_emit([97, tx, 5, tmp1], s5)
        else:
            return s5
    else:
        dg = xa_be_x64_op_gpr_id(d0_xloc)
        rd = (dg if (dg >= 0) else xa_be_x64_pick_gpr_temp(None))
        s0 = (xa_be_x64_emit([3, 5, tmp1, rd], st) if (dg < 0) else st)
        s1 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (
                                    lambda __th_4:
                                        (
                                            lambda __th_5:
                                                (lambda __th_6: xa_be_x64_emit([11, 4, 16], __th_6))(xa_be_x64_emit([97, tx, 4, 0], __th_5))
                                        )(xa_be_x64_emit([98, 5, tmp0, tx], __th_4))
                                )(xa_be_x64_load_op_xmm(src_op, tx, loc_map, vmap, fr, data_map, __th_3))
                        )(xa_be_x64_emit([98, 4, 0, tx], __th_2))
                )(xa_be_x64_emit([12, 4, 16], __th_1))
        )(s0)
        s2 = (xa_be_x64_emit([38, rd, 5, tmp0], s1) if al_equal(ety, "i8") else ((
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (lambda __th_4: xa_be_x64_emit([25, rd, 11], __th_4))(xa_be_x64_emit([34, 11, 8], __th_3))
                        )(xa_be_x64_emit([38, 11, 5, al_wrap((tmp0 + 1))], __th_2))
                )(xa_be_x64_emit([38, rd, 5, tmp0], __th_1))
        )(s1) if al_equal(ety, "i16") else (xa_be_x64_emit([135, rd, 5, tmp0], s1) if al_equal(ety, "i32") else xa_be_x64_emit([2, rd, 5, tmp0], s1))))
        sh = (56 if al_equal(ety, "i8") else (48 if al_equal(ety, "i16") else (32 if al_equal(ety, "i32") else 0)))
        s2b = (
            (
                lambda __th_1:
                    (lambda __th_2: xa_be_x64_emit([36, rd, sh], __th_2))(xa_be_x64_emit([34, rd, sh], __th_1))
            )(s2)
            if ((al_equal(rop, "min") or al_equal(rop, "max")) and (sh > 0))
            else s2
        )
        s3 = xa_be_x64_simd_red_int_loop(rop, ety, 1, lanes, eb, tmp0, rd, s2b)
        s4 = xa_be_x64_wrap_reg_width(rd, ety, True, s3)
        s5 = xa_be_x64_store_gpr(d0_xloc, rd, s4)
        if (dg < 0):
            return xa_be_x64_emit([2, rd, 5, tmp1], s5)
        else:
            return s5

# Test whether an AIR opcode name is one of the 10 integer comparison ops (l.eq..l.uge).
def xa_be_x64_cmp_op_p(opstr):
    n = al_len(opstr)
    if ((n < 4) or (n > 5) or (not al_num_eq(al_at(opstr, 0), 108))):
        return None
    else:
        __xar_case_k = al_at(opstr, 2)
        if al_equal(__xar_case_k, 101):
            return al_equal(opstr, "l.eq")
        elif al_equal(__xar_case_k, 110):
            return al_equal(opstr, "l.ne")
        elif al_equal(__xar_case_k, 108):
            return (al_equal(opstr, "l.lt") or al_equal(opstr, "l.le"))
        elif al_equal(__xar_case_k, 103):
            return (al_equal(opstr, "l.gt") or al_equal(opstr, "l.ge"))
        elif al_equal(__xar_case_k, 117):
            return (
                al_equal(opstr, "l.ult") or
                (al_equal(opstr, "l.ule") or (al_equal(opstr, "l.ugt") or al_equal(opstr, "l.uge")))
            )
        else:
            return None

# Map an AIR integer comparison opcode to its x86-64 condition code string (e, ne, l, le, g, ge, b, be, a, ae).
def xa_be_x64_cmp_op_cc(opstr):
    if al_equal(opstr, "l.eq"):
        return "e"
    elif al_equal(opstr, "l.ne"):
        return "ne"
    elif al_equal(opstr, "l.lt"):
        return "l"
    elif al_equal(opstr, "l.le"):
        return "le"
    elif al_equal(opstr, "l.gt"):
        return "g"
    elif al_equal(opstr, "l.ge"):
        return "ge"
    elif al_equal(opstr, "l.ult"):
        return "b"
    elif al_equal(opstr, "l.ule"):
        return "be"
    elif al_equal(opstr, "l.ugt"):
        return "a"
    else:
        return "ae"

# Return an operand's allocated GPR id if it is a GPR-resident vreg, or -1.
def xa_be_x64_sel_op_gpr(op, loc_map, vmap, fr):
    if al_eq(xa_air_v_op_tag(op), sym("var")):
        return xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op), loc_map, vmap, fr))
    else:
        return -1

# Check whether a select arm can feed branchless cmovcc (either a constant or a GPR-resident vreg).
def xa_be_x64_sel_arm_ok_p(op, loc_map, vmap, fr):
    return (
        al_bool((not al_eq(xa_air_v_op_tag(op), sym("var")))) or
        al_bool((xa_be_x64_sel_op_gpr(op, loc_map, vmap, fr) >= 0))
    )

# Check whether materializing a constant operand leaves RFLAGS untouched (avoiding `add` on string tags).
def xa_be_x64_const_flags_safe_p(op):
    tag = xa_air_v_op_tag(op)
    return (
        al_eq(tag, sym("imm-nil")) or
        (
            al_eq(tag, sym("imm-t")) or
            (
                al_eq(tag, sym("imm-i")) or
                (
                    al_eq(tag, sym("imm-sym")) or
                    (al_eq(tag, sym("imm-str")) and al_bool(al_num_eq(al_len(xa_air_v_op_arg1(op)), 0)))
                )
            )
        )
    )

# Load a select arm (already in a GPR or constant) into a target GPR for branchless cmov setup.
def xa_be_x64_emit_sel_load_gpr(op, reg, gpr_id, data_map, st):
    if (gpr_id >= 0):
        if al_num_eq(reg, gpr_id):
            return st
        else:
            return xa_be_x64_emit([1, reg, gpr_id], st)
    else:
        return xa_be_x64_load_const_reg(op, reg, None, data_map, st)

# Emit the minimal branchless `cmovcc` sequence given RFLAGS set from the select condition and aliasing info.
def xa_be_x64_emit_sel_cmov(dg, op_t, tg, op_f, fg, data_map, st):
    if (al_num_eq(dg, tg) and al_num_eq(dg, fg)):
        return st
    elif al_num_eq(dg, tg):
        st1 = (st if (fg >= 0) else xa_be_x64_load_const_reg(op_f, 11, None, data_map, st))
        return xa_be_x64_emit([76, "e", dg, (fg if (fg >= 0) else 11)], st1)
    elif al_num_eq(dg, fg):
        st1 = (st if (tg >= 0) else xa_be_x64_load_const_reg(op_t, 11, None, data_map, st))
        return xa_be_x64_emit([76, "ne", dg, (tg if (tg >= 0) else 11)], st1)
    else:
        st1 = xa_be_x64_emit_sel_load_gpr(op_f, dg, fg, data_map, st)
        st2 = (st1 if (tg >= 0) else xa_be_x64_load_const_reg(op_t, 11, None, data_map, st1))
        return xa_be_x64_emit([76, "ne", dg, (tg if (tg >= 0) else 11)], st2)

# True when resolved location `xloc` is an 8-byte scalar GPR or stack slot (never an XMM/SIMD vector).
# local
def xa_be_x64_sel_scalar_xloc_p(xloc):
    return (pairp(xloc) and (al_eq(head(xloc), sym("gpr")) or al_eq(head(xloc), sym("mem"))))

# True when select arm `op` is a scalar constant, GPR, or 8-byte stack slot eligible for branchless `cmovcc`.
# local
def xa_be_x64_sel_scalar_op_p(op, loc_map, vmap, fr):
    return (
        True
        if (not al_eq(xa_air_v_op_tag(op), sym("var")))
        else xa_be_x64_sel_scalar_xloc_p(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op), loc_map, vmap, fr))
    )

# Branchless `cmovcc` fallback for scalar `l.select` when arms or dst are spilled or constants clobber RFLAGS:
# preserves constant-time `l.select` semantics under register pressure (matching AArch64 `csel`).
# local
def xa_be_x64_emit_sel_cmov_spill(d0_xloc, op_c, op_t, op_f, loc_map, vmap, fr, data_map, st):
    dg = xa_be_x64_op_gpr_id(d0_xloc)
    cg = xa_be_x64_sel_op_gpr(op_c, loc_map, vmap, fr)
    tg = xa_be_x64_sel_op_gpr(op_t, loc_map, vmap, fr)
    tmp0 = xa_be_x64_fr_tmp0(fr)
    tmp1 = xa_be_x64_fr_tmp1(fr)
    tmp2 = xa_be_x64_fr_tmp2(fr)
    if ((dg >= 0) and (cg >= 0) and (not al_num_eq(cg, dg)) and (not al_num_eq(cg, 11))):
        if al_num_eq(tg, dg):
            __th_1 = st
            __th_2 = xa_be_x64_load_op_gpr(op_f, 11, loc_map, vmap, fr, None, data_map, __th_1)
            __th_3 = xa_be_x64_emit([28, cg, cg], __th_2)
            return xa_be_x64_emit([76, "e", dg, 11], __th_3)
        else:
            __th_1 = st
            __th_2 = xa_be_x64_load_op_gpr(op_f, dg, loc_map, vmap, fr, None, data_map, __th_1)
            __th_3 = xa_be_x64_load_op_gpr(op_t, 11, loc_map, vmap, fr, None, data_map, __th_2)
            __th_4 = xa_be_x64_emit([28, cg, cg], __th_3)
            return xa_be_x64_emit([76, "ne", dg, 11], __th_4)
    elif (dg >= 0):
        __th_1 = st
        __th_2 = xa_be_x64_load_op_gpr(op_c, 11, loc_map, vmap, fr, None, data_map, __th_1)
        __th_3 = xa_be_x64_emit([3, 5, tmp2, 11], __th_2)
        __th_4 = xa_be_x64_load_op_gpr(op_t, 11, loc_map, vmap, fr, None, data_map, __th_3)
        __th_5 = xa_be_x64_emit([3, 5, tmp1, 11], __th_4)
        __th_6 = xa_be_x64_load_op_gpr(op_f, dg, loc_map, vmap, fr, None, data_map, __th_5)
        __th_7 = xa_be_x64_emit([2, 11, 5, tmp2], __th_6)
        __th_8 = xa_be_x64_emit([28, 11, 11], __th_7)
        __th_9 = xa_be_x64_emit([2, 11, 5, tmp1], __th_8)
        return xa_be_x64_emit([76, "ne", dg, 11], __th_9)
    else:
        rd = xa_be_x64_pick_gpr_temp(None)
        __th_1 = st
        __th_2 = xa_be_x64_load_op_gpr(op_c, 11, loc_map, vmap, fr, None, data_map, __th_1)
        __th_3 = xa_be_x64_emit([3, 5, tmp2, 11], __th_2)
        __th_4 = xa_be_x64_load_op_gpr(op_t, 11, loc_map, vmap, fr, None, data_map, __th_3)
        __th_5 = xa_be_x64_emit([3, 5, tmp1, 11], __th_4)
        __th_6 = xa_be_x64_load_op_gpr(op_f, 11, loc_map, vmap, fr, None, data_map, __th_5)
        __th_7 = xa_be_x64_emit([3, 5, tmp0, rd], __th_6)
        __th_8 = xa_be_x64_emit([1, rd, 11], __th_7)
        __th_9 = xa_be_x64_emit([2, 11, 5, tmp2], __th_8)
        __th_10 = xa_be_x64_emit([28, 11, 11], __th_9)
        __th_11 = xa_be_x64_emit([2, 11, 5, tmp1], __th_10)
        __th_12 = xa_be_x64_emit([76, "ne", rd, 11], __th_11)
        __th_13 = xa_be_x64_emit([1, 11, rd], __th_12)
        __th_14 = xa_be_x64_emit([2, rd, 5, tmp0], __th_13)
        return xa_be_x64_store_gpr(d0_xloc, 11, __th_14)

# Fallback lowering for l.select (uses branchless cmovcc for all scalar selects; triggers framed retry when tmp0..2 needed).
def xa_be_x64_emit_sel_branch(d0_xloc, op_c, op_t, op_f, loc_map, vmap, fr, data_map, st):
    if (al_truthy(xa_be_x64_sel_scalar_xloc_p(d0_xloc)) and
        al_truthy(xa_be_x64_sel_scalar_op_p(op_t, loc_map, vmap, fr)) and
        al_truthy(xa_be_x64_sel_scalar_op_p(op_f, loc_map, vmap, fr))):
        return xa_be_x64_emit_sel_cmov_spill(d0_xloc, op_c, op_t, op_f, loc_map, vmap, fr, data_map, st)
    else:
        lf_r = xa_be_x64_new_lbl(".Lself_", st)
        lf = head(lf_r)
        ldn_r = xa_be_x64_new_lbl(".Lseldn_", tail(lf_r))
        ldn = head(ldn_r)
        __th_1 = tail(ldn_r)
        __th_2 = xa_be_x64_load_op_gpr(op_c, 11, loc_map, vmap, fr, None, data_map, __th_1)
        __th_3 = xa_be_x64_emit([28, 11, 11], __th_2)
        __th_4 = xa_be_x64_emit([5, "e", lf], __th_3)
        __th_5 = xa_be_x64_move_op_to_xloc(d0_xloc, op_t, loc_map, vmap, fr, None, data_map, __th_4)
        __th_6 = xa_be_x64_emit([7, ldn], __th_5)
        __th_7 = xa_be_x64_emit([0, lf], __th_6)
        __th_8 = xa_be_x64_move_op_to_xloc(d0_xloc, op_f, loc_map, vmap, fr, None, data_map, __th_7)
        return xa_be_x64_emit([0, ldn], __th_8)

# Lower l.select: use branchless `test` + `cmovcc` when safe (handling dst==cond/true/false aliases), else branch.
def xa_be_x64_emit_select(d0_xloc, op_c, op_t, op_f, loc_map, vmap, fr, data_map, st):
    dg = xa_be_x64_op_gpr_id(d0_xloc)
    if (not ((dg >= 0) and
        al_truthy(xa_be_x64_sel_arm_ok_p(op_t, loc_map, vmap, fr)) and
        al_truthy(xa_be_x64_sel_arm_ok_p(op_f, loc_map, vmap, fr)))):
        return xa_be_x64_emit_sel_branch(d0_xloc, op_c, op_t, op_f, loc_map, vmap, fr, data_map, st)
    else:
        tg = xa_be_x64_sel_op_gpr(op_t, loc_map, vmap, fr)
        fg = xa_be_x64_sel_op_gpr(op_f, loc_map, vmap, fr)
        cg = xa_be_x64_sel_op_gpr(op_c, loc_map, vmap, fr)
        safe_t = (True if (tg >= 0) else xa_be_x64_const_flags_safe_p(op_t))
        safe_f = (True if (fg >= 0) else xa_be_x64_const_flags_safe_p(op_f))
        if (al_truthy(safe_t) and al_truthy(safe_f)):
            st1 = (
                xa_be_x64_emit([28, cg, cg], st)
                if (cg >= 0)
                else (
                    lambda __th_1:
                        (
                            lambda __th_2:
                                xa_be_x64_emit([28, 11, 11], __th_2)
                        )(xa_be_x64_load_op_gpr(op_c, 11, loc_map, vmap, fr, None, data_map, __th_1))
                )(st)
            )
            return xa_be_x64_emit_sel_cmov(dg, op_t, tg, op_f, fg, data_map, st1)
        elif ((cg >= 0) and (not al_num_eq(cg, dg))):
            if (al_num_eq(dg, tg) and al_num_eq(dg, fg)):
                return st
            elif al_num_eq(dg, tg):
                st1 = (st if (fg >= 0) else xa_be_x64_load_const_reg(op_f, 11, None, data_map, st))
                __th_1 = st1
                __th_2 = xa_be_x64_emit([28, cg, cg], __th_1)
                return xa_be_x64_emit([76, "e", dg, (fg if (fg >= 0) else 11)], __th_2)
            elif al_num_eq(dg, fg):
                st1 = (st if (tg >= 0) else xa_be_x64_load_const_reg(op_t, 11, None, data_map, st))
                __th_1 = st1
                __th_2 = xa_be_x64_emit([28, cg, cg], __th_1)
                return xa_be_x64_emit([76, "ne", dg, (tg if (tg >= 0) else 11)], __th_2)
            else:
                st1 = xa_be_x64_emit_sel_load_gpr(op_f, dg, fg, data_map, st)
                st2 = (st1 if (tg >= 0) else xa_be_x64_load_const_reg(op_t, 11, None, data_map, st1))
                __th_1 = st2
                __th_2 = xa_be_x64_emit([28, cg, cg], __th_1)
                return xa_be_x64_emit([76, "ne", dg, (tg if (tg >= 0) else 11)], __th_2)
        else:
            return xa_be_x64_emit_sel_branch(d0_xloc, op_c, op_t, op_f, loc_map, vmap, fr, data_map, st)

# Emit unrolled 8-byte load/store pairs (rsi -> rdi via r11) for small constant-length l.memcpy.
def xa_be_x64_emit_memcpy_imm_qwords(off, rem, st):
    if (rem < 8):
        return cons(off, st)
    else:
        return xa_be_x64_emit_memcpy_imm_qwords(al_wrap((off + 8)), al_wrap((rem - 8)), (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_x64_emit([3, 7, off, 11], __th_2)
                )(xa_be_x64_emit([2, 11, 6, off], __th_1))
        )(st))

# Emit unrolled 1-byte load/store pairs for trailing bytes (<4) of a constant-length l.memcpy.
def xa_be_x64_emit_memcpy_imm_bytes(off, rem, st):
    if (rem <= 0):
        return st
    else:
        return xa_be_x64_emit_memcpy_imm_bytes(al_wrap((off + 1)), al_wrap((rem - 1)), (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_x64_emit([39, 7, off, 11], __th_2)
                )(xa_be_x64_emit([38, 11, 6, off], __th_1))
        )(st))

# Emit a load-all-before-store copy for constant l.memcpy <= 32B (using only rdi/rsi/rdx/rcx/r11 already
# clobbered by l.memcpy for overlap consistency), and unrolled 8B/4B/1B chunks for 33..64B.
def xa_be_x64_emit_memcpy_imm(off, rem, st):
    if (rem <= 0):
        return st
    elif al_num_eq(rem, 1):
        __th_1 = st
        __th_2 = xa_be_x64_emit([38, 11, 6, off], __th_1)
        return xa_be_x64_emit([39, 7, off, 11], __th_2)
    elif (rem <= 3):
        s1 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_x64_emit([38, 1, 6, al_wrap((off + 1))], __th_2)
                )(xa_be_x64_emit([38, 11, 6, off], __th_1))
        )(st)
        if al_num_eq(rem, 2):
            __th_1 = s1
            __th_2 = xa_be_x64_emit([39, 7, off, 11], __th_1)
            return xa_be_x64_emit([39, 7, al_wrap((off + 1)), 1], __th_2)
        else:
            __th_1 = s1
            __th_2 = xa_be_x64_emit([38, 2, 6, al_wrap((off + 2))], __th_1)
            __th_3 = xa_be_x64_emit([39, 7, off, 11], __th_2)
            __th_4 = xa_be_x64_emit([39, 7, al_wrap((off + 1)), 1], __th_3)
            return xa_be_x64_emit([39, 7, al_wrap((off + 2)), 2], __th_4)
    elif al_num_eq(rem, 4):
        __th_1 = st
        __th_2 = xa_be_x64_emit([135, 11, 6, off], __th_1)
        return xa_be_x64_emit([136, 7, off, 11], __th_2)
    elif (rem <= 7):
        t4 = al_wrap((off + al_wrap((rem - 4))))
        __th_1 = st
        __th_2 = xa_be_x64_emit([135, 11, 6, off], __th_1)
        __th_3 = xa_be_x64_emit([135, 1, 6, t4], __th_2)
        __th_4 = xa_be_x64_emit([136, 7, off, 11], __th_3)
        return xa_be_x64_emit([136, 7, t4, 1], __th_4)
    elif al_num_eq(rem, 8):
        __th_1 = st
        __th_2 = xa_be_x64_emit([2, 11, 6, off], __th_1)
        return xa_be_x64_emit([3, 7, off, 11], __th_2)
    elif (rem <= 16):
        t8 = al_wrap((off + al_wrap((rem - 8))))
        __th_1 = st
        __th_2 = xa_be_x64_emit([2, 11, 6, off], __th_1)
        __th_3 = xa_be_x64_emit([2, 1, 6, t8], __th_2)
        __th_4 = xa_be_x64_emit([3, 7, off, 11], __th_3)
        return xa_be_x64_emit([3, 7, t8, 1], __th_4)
    elif (rem <= 24):
        t8 = al_wrap((off + al_wrap((rem - 8))))
        __th_1 = st
        __th_2 = xa_be_x64_emit([2, 11, 6, off], __th_1)
        __th_3 = xa_be_x64_emit([2, 1, 6, al_wrap((off + 8))], __th_2)
        __th_4 = xa_be_x64_emit([2, 2, 6, t8], __th_3)
        __th_5 = xa_be_x64_emit([3, 7, off, 11], __th_4)
        __th_6 = xa_be_x64_emit([3, 7, al_wrap((off + 8)), 1], __th_5)
        return xa_be_x64_emit([3, 7, t8, 2], __th_6)
    elif (rem <= 32):
        t8 = al_wrap((off + al_wrap((rem - 8))))
        __th_1 = st
        __th_2 = xa_be_x64_emit([2, 11, 6, off], __th_1)
        __th_3 = xa_be_x64_emit([2, 1, 6, al_wrap((off + 8))], __th_2)
        __th_4 = xa_be_x64_emit([2, 2, 6, al_wrap((off + 16))], __th_3)
        __th_5 = xa_be_x64_emit([2, 6, 6, t8], __th_4)
        __th_6 = xa_be_x64_emit([3, 7, off, 11], __th_5)
        __th_7 = xa_be_x64_emit([3, 7, al_wrap((off + 8)), 1], __th_6)
        __th_8 = xa_be_x64_emit([3, 7, al_wrap((off + 16)), 2], __th_7)
        return xa_be_x64_emit([3, 7, t8, 6], __th_8)
    else:
        qr = xa_be_x64_emit_memcpy_imm_qwords(off, rem, st)
        off1 = head(qr)
        st1 = tail(qr)
        rem1 = (rem & 7)
        has4 = al_bool((rem1 >= 4))
        st2 = (
            (
                lambda __th_1:
                    (
                        lambda __th_2:
                            xa_be_x64_emit([136, 7, off1, 11], __th_2)
                    )(xa_be_x64_emit([135, 11, 6, off1], __th_1))
            )(st1)
            if al_truthy(has4)
            else st1
        )
        return xa_be_x64_emit_memcpy_imm_bytes((al_wrap((off1 + 4)) if al_truthy(has4) else off1), (al_wrap((rem1 - 4)) if al_truthy(has4) else rem1), st2)

# XMM register id of a vector var operand, or -1 (a spilled vreg or a constant).
def xa_be_x64_v_op_xid(op, loc_map, vmap, fr):
    if (pairp(op) and al_eq(xa_air_v_op_tag(op), sym("var"))):
        return xa_be_x64_op_xmm_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op), loc_map, vmap, fr))
    else:
        return -1

# Byte width of an AIR vector type, or 0 for a non-vector type.
def xa_be_x64_v_bytes(vty):
    if (pairp(vty) and al_eq(head(vty), sym("vec"))):
        return nth(3, xa_be_x64_vec_info(vty))
    else:
        return 0

# Opcode of a register-resident vector binop: 3-operand VEX for 32-byte vectors (AVX/AVX2; the bitwise `v.or` /
# integer-lane `v.xor` are vpor / vpxor for every lane width) and 2-address SSE2/SSE for 16-byte vectors; nil for a
# lane type without a native form (the lane-emulation lowering handles it).
def xa_be_x64_v_binop_opc(opstr, ety, tb):
    if al_num_eq(tb, 32):
        if al_equal(opstr, "v.add"):
            if al_equal(ety, "f64"):
                return 108
            elif al_equal(ety, "f32"):
                return 123
            elif al_equal(ety, "i32"):
                return 129
            elif al_equal(ety, "i64"):
                return 172
            else:
                return None
        elif al_equal(opstr, "v.sub"):
            if al_equal(ety, "f64"):
                return 212
            else:
                return None
        elif al_equal(opstr, "v.mul"):
            if al_equal(ety, "f64"):
                return 109
            elif al_equal(ety, "f32"):
                return 124
            elif al_equal(ety, "i32"):
                return 130
            else:
                return None
        elif al_equal(opstr, "v.div"):
            if al_equal(ety, "f64"):
                return 213
            else:
                return None
        elif al_equal(opstr, "v.cmpeq"):
            if al_equal(ety, "i8"):
                return 131
            elif al_equal(ety, "f64"):
                return sym("vcmpeqpd")
            else:
                return None
        elif al_equal(opstr, "v.cmpgt"):
            if al_equal(ety, "i8"):
                return sym("vpcmpgtb")
            elif al_equal(ety, "i32"):
                return sym("vpcmpgtd")
            elif al_equal(ety, "f64"):
                return sym("vcmpgtpd")
            else:
                return None
        elif al_equal(opstr, "v.or"):
            return 174
        elif al_equal(opstr, "v.xor"):
            if al_truthy(xa_be_x64_v_float_p(ety)):
                return None
            else:
                return 113
        else:
            return None
    elif al_num_eq(tb, 16):
        return xa_be_x64_v_binop_opc_16(opstr, ety)
    else:
        return None

# Register-resident vector binop: 32-byte forms are 3-operand VEX; 16-byte forms are 2-address SSE, computing
# `a op b` in place when dst = a, after a register copy when dst is distinct, and commuted for integer lanes or the
# bitwise `v.or` when dst = b (float arithmetic keeps the `a op b` operand order, so NaN-payload selection matches
# the scalar path).
def xa_be_x64_v_fast_binop(opstr, args, d0_xloc, d0_ty, valtbl, loc_map, vmap, fr, st):
    op_a = nth(0, args)
    op_b = nth(1, args)
    vty = xa_air_v_op_type(op_a, valtbl)
    vi = xa_be_x64_vec_info(vty)
    ety = nth(0, vi)
    tb = xa_be_x64_v_bytes(vty)
    opc = xa_be_x64_v_binop_opc(opstr, ety, tb)
    dx = xa_be_x64_op_xmm_id(d0_xloc)
    ax = xa_be_x64_v_op_xid(op_a, loc_map, vmap, fr)
    bx = xa_be_x64_v_op_xid(op_b, loc_map, vmap, fr)
    if ((dx < 0) or (ax < 0) or (bx < 0)):
        return None
    elif (al_num_eq(tb, 16) and al_equal(ety, "i32") and al_equal(opstr, "v.mul")):
        return xa_be_x64_v_fast_i32_mul(dx, ax, bx, fr, st)
    elif (al_num_eq(tb, 16) and
        al_equal(ety, "i32") and
        (al_equal(opstr, "v.min") or al_equal(opstr, "v.max"))):
        return xa_be_x64_v_fast_i32_minmax(al_equal(opstr, "v.min"), dx, ax, bx, fr, st)
    elif (opc is None):
        return None
    elif al_num_eq(tb, 32):
        if al_eq(opc, sym("vpcmpgtb")):
            return xa_be_x64_emit([46, xa_be_x64_vpcmpgtb_q64(dx, ax, bx)], st)
        elif al_eq(opc, sym("vpcmpgtd")):
            return xa_be_x64_emit([46, xa_be_x64_vpcmpgtd_q64(dx, ax, bx)], st)
        elif al_eq(opc, sym("vcmpeqpd")):
            return xa_be_x64_emit([46, xa_be_x64_vcmppd_q64(dx, ax, bx, 0)], st)
        elif al_eq(opc, sym("vcmpgtpd")):
            return xa_be_x64_emit([46, xa_be_x64_vcmppd_q64(dx, bx, ax, 1)], st)
        else:
            return xa_be_x64_emit([opc, dx, ax, bx], st)
    elif al_num_eq(dx, ax):
        return xa_be_x64_emit([opc, dx, bx], st)
    elif (not al_num_eq(dx, bx)):
        __th_1 = st
        __th_2 = xa_be_x64_emit([152, dx, ax], __th_1)
        return xa_be_x64_emit([opc, dx, bx], __th_2)
    elif (al_equal(opstr, "v.cmpgt") or
        al_equal(opstr, "v.sub") or
        al_equal(opstr, "v.min") or
        al_equal(opstr, "v.max") or
        (al_truthy(xa_be_x64_v_float_p(ety)) and
            (not (al_equal(opstr, "v.or") or al_equal(opstr, "v.and") or al_equal(opstr, "v.xor"))))):
        return None
    else:
        return xa_be_x64_emit([opc, dx, ax], st)

# Whether a vector lane element type is floating point.
def xa_be_x64_v_float_p(ety):
    return (al_equal(ety, "f64") or al_equal(ety, "f32"))

# Register-resident 32-byte `v.fma` (dst = a*b + c) as `vfmadd231` accumulating into the addend's register: the RA
# ties dst to c, otherwise c is first copied into a distinct dst. The 231 form keeps the operand order of the
# reference kernels (and of their NaN-payload selection). When the RA gives dst a dying multiplicand's register
# instead (c stays live), `vfmadd213` computes the same single-rounding a*b + c in place.
def xa_be_x64_v_fast_fma(args, d0_xloc, d0_ty, loc_map, vmap, fr, st):
    vi = xa_be_x64_vec_info(d0_ty)
    ety = nth(0, vi)
    tb = nth(3, vi)
    opc = (
        (110 if al_equal(ety, "f64") else (125 if al_equal(ety, "f32") else None))
        if al_num_eq(tb, 32)
        else None
    )
    opc213 = (175 if al_equal(ety, "f64") else 176)
    dx = xa_be_x64_op_xmm_id(d0_xloc)
    ax = xa_be_x64_v_op_xid(nth(0, args), loc_map, vmap, fr)
    bx = xa_be_x64_v_op_xid(nth(1, args), loc_map, vmap, fr)
    cx = xa_be_x64_v_op_xid(nth(2, args), loc_map, vmap, fr)
    if ((opc is None) or (dx < 0) or (ax < 0) or (bx < 0) or (cx < 0)):
        return None
    elif al_num_eq(dx, cx):
        return xa_be_x64_emit([opc, dx, ax, bx], st)
    elif al_num_eq(dx, ax):
        return xa_be_x64_emit([opc213, dx, bx, cx], st)
    elif al_num_eq(dx, bx):
        return xa_be_x64_emit([opc213, dx, ax, cx], st)
    else:
        __th_1 = st
        __th_2 = xa_be_x64_emit([164, dx, cx], __th_1)
        return xa_be_x64_emit([opc, dx, ax, bx], __th_2)

# Register-resident `v.broadcast`: a zero splat is the xor idiom; 32-byte f64/f32/i8 splats are AVX2
# vbroadcastsd/vbroadcastss/vpbroadcastb from a register (a spilled f64/f32 scalar is first loaded into the
# destination register itself) and 32-byte i32/i64 splats `movq xmm, gpr` (a spilled scalar or literal through r11)
# then vbroadcastss/vbroadcastsd, which copy the low lane bits unchanged; a 16-byte i8 splat multiplies the low byte by
# 0x01010101 in r11 and pshufd-replicates the dword; a 16-byte f64 splat is unpcklpd. Other forms return nil
# (xa-be-x64-wide-bcast-bad-p mirrors the 32-byte cases).
def xa_be_x64_v_fast_broadcast(src_op, d0_xloc, d0_ty, loc_map, vmap, fr, st):
    vi = xa_be_x64_vec_info(d0_ty)
    ety = nth(0, vi)
    tb = nth(3, vi)
    dx = xa_be_x64_op_xmm_id(d0_xloc)
    tag = xa_air_v_op_tag(src_op)
    zero_p = (
        (al_eq(tag, sym("imm-i")) and al_equal(xa_air_v_op_arg1(src_op), 0)) or
        (al_eq(tag, sym("imm-f")) and al_equal(xa_air_v_op_arg1(src_op), "0.0"))
    )
    if (dx < 0):
        return None
    elif al_truthy(zero_p):
        if al_num_eq(tb, 32):
            return xa_be_x64_emit([113, dx, dx, dx], st)
        elif al_num_eq(tb, 16):
            return xa_be_x64_emit([168, dx, dx], st)
        else:
            return None
    elif (al_num_eq(tb, 32) and (al_equal(ety, "f64") or al_equal(ety, "f32"))):
        sx = xa_be_x64_v_op_xid(src_op, loc_map, vmap, fr)
        opc = (165 if al_equal(ety, "f64") else 166)
        sl = (
            xa_be_x64_vreg_loc(xa_air_v_op_arg1(src_op), loc_map, vmap, fr)
            if al_eq(tag, sym("var"))
            else None
        )
        if (sx >= 0):
            return xa_be_x64_emit([opc, dx, sx], st)
        elif (al_equal(ety, "f64") and pairp(sl) and al_eq(head(sl), sym("mem"))):
            return xa_be_x64_emit([111, dx, 5, tail(sl)], st)
        elif al_eq(tag, sym("var")):
            __th_1 = st
            __th_2 = xa_be_x64_load_op_xmm(src_op, dx, loc_map, vmap, fr, None, __th_1)
            return xa_be_x64_emit([opc, dx, dx], __th_2)
        elif (al_equal(ety, "f64") and al_eq(tag, sym("imm-f"))):
            __th_1 = st
            __th_2 = xa_be_x64_load_op_xmm(src_op, dx, loc_map, vmap, fr, None, __th_1)
            return xa_be_x64_emit([opc, dx, dx], __th_2)
        else:
            return None
    elif (al_num_eq(tb, 32) and al_equal(ety, "i8")):
        sg = xa_be_x64_sel_op_gpr(src_op, loc_map, vmap, fr)
        if (sg < 0):
            return None
        else:
            __th_1 = st
            __th_2 = xa_be_x64_emit([79, dx, sg], __th_1)
            return xa_be_x64_emit([133, dx, dx], __th_2)
    elif (al_num_eq(tb, 32) and (al_equal(ety, "i32") or al_equal(ety, "i64"))):
        sg = xa_be_x64_sel_op_gpr(src_op, loc_map, vmap, fr)
        bop = (166 if al_equal(ety, "i32") else 165)
        if (sg >= 0):
            __th_1 = st
            __th_2 = xa_be_x64_emit([79, dx, sg], __th_1)
            return xa_be_x64_emit([bop, dx, dx], __th_2)
        elif (al_eq(tag, sym("var")) or al_eq(tag, sym("imm-i"))):
            __th_1 = st
            __th_2 = xa_be_x64_load_op_gpr(src_op, 11, loc_map, vmap, fr, None, None, __th_1)
            __th_3 = xa_be_x64_emit([79, dx, 11], __th_2)
            return xa_be_x64_emit([bop, dx, dx], __th_3)
        else:
            return None
    elif al_num_eq(tb, 16):
        return xa_be_x64_v_fast_broadcast_16(ety, src_op, dx, loc_map, vmap, fr, st)
    else:
        return None

# Register-resident SIMD lowering (the hot path of the runtime vector kernels): vector operands in XMM/YMM
# registers and addresses as a base GPR plus an i32 immediate or a GPR offset, so each v.* op is one or two
# instructions with no stack staging. Returns nil when an operand is spilled or a form has no native encoding;
# the caller then uses the memory-staged 128-bit lowering, and fails closed for 256-bit vectors.
def xa_be_x64_emit_v_fast(opstr, args, d0_xloc, d0_ty, valtbl, loc_map, vmap, fr, st):
    has_ty = (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")))
    rem = (tail(args) if al_truthy(has_ty) else args)
    if al_equal(opstr, "v.load"):
        vi = xa_be_x64_vec_info(d0_ty)
        fl = xa_be_x64_v_float_p(nth(0, vi))
        tb = nth(3, vi)
        dx = xa_be_x64_op_xmm_id(d0_xloc)
        opc = ((106 if al_truthy(fl) else 127) if al_num_eq(tb, 32) else ((97 if al_truthy(fl) else 81) if al_num_eq(tb, 16) else None))
        if ((opc is None) or (dx < 0)):
            return None
        else:
            ad = xa_be_x64_v_mem_addr(nth(0, rem), nth(1, rem), tail(tail(rem)), loc_map, vmap, fr, st)
            return xa_be_x64_v_mem_emit(ad, opc, dx, xa_be_x64_v_kind(tb, fl), None)
    elif al_equal(opstr, "v.store"):
        vty = (xa_air_v_op_arg1(head(args)) if al_truthy(has_ty) else xa_air_v_op_type(nth(2, rem), valtbl))
        vi = xa_be_x64_vec_info(vty)
        fl = xa_be_x64_v_float_p(nth(0, vi))
        tb = xa_be_x64_v_bytes(vty)
        sx = xa_be_x64_v_op_xid(nth(2, rem), loc_map, vmap, fr)
        opc = ((107 if al_truthy(fl) else 128) if al_num_eq(tb, 32) else ((98 if al_truthy(fl) else 151) if al_num_eq(tb, 16) else None))
        if ((opc is None) or (sx < 0)):
            return None
        else:
            ad = xa_be_x64_v_mem_addr(nth(0, rem), nth(1, rem), tail(tail(tail(rem))), loc_map, vmap, fr, st)
            return xa_be_x64_v_mem_emit(ad, opc, sx, xa_be_x64_v_kind(tb, fl), True)
    elif (al_equal(opstr, "v.add") or
        al_equal(opstr, "v.sub") or
        al_equal(opstr, "v.mul") or
        al_equal(opstr, "v.min") or
        al_equal(opstr, "v.max") or
        al_equal(opstr, "v.cmpeq") or
        al_equal(opstr, "v.cmpgt") or
        al_equal(opstr, "v.or") or
        al_equal(opstr, "v.and") or
        al_equal(opstr, "v.xor") or
        al_equal(opstr, "v.div")):
        return xa_be_x64_v_fast_binop(opstr, args, d0_xloc, d0_ty, valtbl, loc_map, vmap, fr, st)
    elif al_equal(opstr, "v.sqrt"):
        return xa_be_x64_v_fast_sqrt(head(rem), d0_xloc, d0_ty, loc_map, vmap, fr, st)
    elif al_equal(opstr, "v.fma"):
        return xa_be_x64_v_fast_fma(args, d0_xloc, d0_ty, loc_map, vmap, fr, st)
    elif al_equal(opstr, "v.broadcast"):
        return xa_be_x64_v_fast_broadcast(head(rem), d0_xloc, d0_ty, loc_map, vmap, fr, st)
    elif al_equal(opstr, "v.movemask"):
        src_op = head(rem)
        sty = xa_air_v_op_type(src_op, valtbl)
        ety = nth(0, xa_be_x64_vec_info(sty))
        tb = xa_be_x64_v_bytes(sty)
        sx = xa_be_x64_v_op_xid(src_op, loc_map, vmap, fr)
        opc = (132 if (al_equal(ety, "i8") and al_num_eq(tb, 32)) else (84 if (al_equal(ety, "i8") and al_num_eq(tb, 16)) else (sym("vmovmskps") if (al_equal(ety, "i32") and al_num_eq(tb, 32)) else (sym("vmovmskpd") if (al_equal(ety, "f64") and al_num_eq(tb, 32)) else None))))
        dg = xa_be_x64_op_gpr_id(d0_xloc)
        if ((opc is None) or (sx < 0)):
            return None
        elif al_eq(opc, sym("vmovmskps")):
            if (dg >= 0):
                return xa_be_x64_emit([46, xa_be_x64_vmovmskps_q64(dg, sx)], st)
            else:
                __th_1 = st
                __th_2 = xa_be_x64_emit([46, xa_be_x64_vmovmskps_q64(11, sx)], __th_1)
                return xa_be_x64_store_gpr(d0_xloc, 11, __th_2)
        elif al_eq(opc, sym("vmovmskpd")):
            if (dg >= 0):
                return xa_be_x64_emit([46, xa_be_x64_vmovmskpd_q64(dg, sx)], st)
            else:
                __th_1 = st
                __th_2 = xa_be_x64_emit([46, xa_be_x64_vmovmskpd_q64(11, sx)], __th_1)
                return xa_be_x64_store_gpr(d0_xloc, 11, __th_2)
        elif (dg >= 0):
            return xa_be_x64_emit([opc, dg, sx], st)
        else:
            __th_1 = st
            __th_2 = xa_be_x64_emit([opc, 11, sx], __th_1)
            return xa_be_x64_store_gpr(d0_xloc, 11, __th_2)
    elif al_equal(opstr, "v.widen"):
        tb = xa_be_x64_v_bytes(d0_ty)
        ety = nth(0, xa_be_x64_vec_info(d0_ty))
        dx = xa_be_x64_op_xmm_id(d0_xloc)
        sx = xa_be_x64_v_op_xid(head(rem), loc_map, vmap, fr)
        if (al_num_eq(tb, 32) and (dx >= 0) and (sx >= 0)):
            return xa_be_x64_emit([(167 if al_equal(ety, "f64") else 173), dx, sx], st)
        else:
            return None
    elif al_equal(opstr, "v.zeroupper"):
        return xa_be_x64_emit([105], st)
    elif al_equal(opstr, "v.extract"):
        return xa_be_x64_v_fast_extract(head(rem), xa_air_v_op_arg1(nth(1, rem)), d0_xloc, d0_ty, valtbl, loc_map, vmap, fr, st)
    else:
        return None

# Register-resident `v.extract`: the high 16-byte half of a 32-byte vector is vextractf128 (the low half is the
# register itself, copied with a VEX move); f64 lane k is half k/2 then unpckhpd for odd k; f32 lane k is half k/4
# then pshufd. Copies of 16-byte sources stay legacy-SSE (valid on SSE2-only hosts). Other forms return nil.
def xa_be_x64_v_fast_extract(src_op, k, d0_xloc, d0_ty, valtbl, loc_map, vmap, fr, st):
    sty = xa_air_v_op_type(src_op, valtbl)
    sb = xa_be_x64_v_bytes(sty)
    ety = nth(0, xa_be_x64_vec_info(sty))
    sx = xa_be_x64_v_op_xid(src_op, loc_map, vmap, fr)
    dx = xa_be_x64_op_xmm_id(d0_xloc)
    copy_op = (164 if al_num_eq(sb, 32) else 152)
    if ((sx < 0) or (dx < 0) or (not numberp(k))):
        return None
    elif (pairp(d0_ty) and al_eq(head(d0_ty), sym("vec"))):
        if (not (al_num_eq(xa_be_x64_v_bytes(d0_ty), 16) and al_num_eq(sb, 32))):
            return None
        elif al_num_eq(k, 0):
            if al_num_eq(dx, sx):
                return st
            else:
                return xa_be_x64_emit([164, dx, sx], st)
        elif al_num_eq(k, 1):
            return xa_be_x64_emit([112, dx, sx, 1], st)
        else:
            return None
    elif al_equal(ety, "f64"):
        hi_p = (al_bool(al_num_eq(sb, 32)) and al_bool((k >= 2)))
        s1 = (xa_be_x64_emit([112, dx, sx, 1], st) if al_truthy(hi_p) else (st if al_num_eq(dx, sx) else xa_be_x64_emit([copy_op, dx, sx], st)))
        if al_num_eq((k & 1), 1):
            return xa_be_x64_emit([102, dx, dx], s1)
        else:
            return s1
    elif al_equal(ety, "f32"):
        hi_p = (al_bool(al_num_eq(sb, 32)) and al_bool((k >= 4)))
        s1 = (xa_be_x64_emit([112, dx, sx, 1], st) if al_truthy(hi_p) else st)
        src = (dx if al_truthy(hi_p) else sx)
        kk = (k & 3)
        if (not al_num_eq(kk, 0)):
            return xa_be_x64_emit([155, dx, src, kk], s1)
        elif al_num_eq(dx, src):
            return s1
        else:
            return xa_be_x64_emit([copy_op, dx, src], s1)
    else:
        return None

# Whether a SIMD instruction touches a 32-byte vector (its result, stored value or movemask source), whose only
# lowering is the register-resident fast path: the 16-byte memory-staged paths would silently truncate it.
def xa_be_x64_v_wide_inst_p(opstr, args, d0_ty, valtbl):
    return al_or(xa_be_x64_wide_ty_p(d0_ty), lambda: xa_be_x64_wide_ops_p(args, valtbl))

# Memory-staged `v.extract` from a source of at most 16 bytes in any location (spilled vector, integer lane, 16-byte
# sub-vector): the source is staged into tmp0 through a saved XMM temp; a float lane or a 4/8/16-byte sub-vector is
# loaded from tmp0 into the destination through that temp, an integer lane loads 8 bytes into r11 and is
# sign-extended from its width (the AArch64 lowering's convention). 256-bit sources never get here (fail closed).
def xa_be_x64_emit_v_extract_mem(src_op, k, d0_xloc, d0_ty, valtbl, loc_map, vmap, fr, data_map, st):
    sty = xa_air_v_op_type(src_op, valtbl)
    svi = xa_be_x64_vec_info(sty)
    ety = nth(0, svi)
    eb = nth(2, svi)
    vec_p = (pairp(d0_ty) and al_eq(head(d0_ty), sym("vec")))
    db = (xa_be_x64_v_bytes(d0_ty) if al_truthy(vec_p) else eb)
    tmp0 = xa_be_x64_fr_tmp0(fr)
    off = al_wrap((tmp0 + al_wrap((k * db))))
    dx = xa_be_x64_op_xmm_id(d0_xloc)
    tx = xa_be_x64_pick_xmm_temp(fr, ([dx] if (dx >= 0) else None))
    s0 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    xa_be_x64_emit([98, 5, tmp0, tx], __th_4)
                            )(xa_be_x64_load_op_xmm(src_op, tx, loc_map, vmap, fr, data_map, __th_3))
                    )(xa_be_x64_emit([98, 4, 0, tx], __th_2))
            )(xa_be_x64_emit([12, 4, 16], __th_1))
    )(st)
    s1 = (
        (
            lambda ld:
                (
                    lambda __th_1:
                        (
                            lambda __th_2:
                                xa_be_x64_store_xmm(d0_xloc, tx, fr, __th_2)
                        )(xa_be_x64_emit([ld, tx, 5, off], __th_1))
                )(s0)
        )((97 if al_num_eq(db, 16) else (95 if al_num_eq(db, 8) else (114 if al_num_eq(db, 4) else raise_err(("x64 SIMD: v.extract of a " + (str(db) + "-byte part is unsupported")))))))
        if (al_truthy(vec_p) or al_truthy(xa_be_x64_v_float_p(ety)))
        else (
            lambda sh:
                (
                    lambda s2:
                        (
                            lambda s3:
                                xa_be_x64_store_gpr(d0_xloc, 11, s3)
                        )((
                                (
                                    lambda __th_1:
                                        (lambda __th_2: xa_be_x64_emit([36, 11, sh], __th_2))(xa_be_x64_emit([34, 11, sh], __th_1))
                                )(s2)
                                if (sh > 0)
                                else s2
                            ))
                )(xa_be_x64_emit([2, 11, 5, off], s0))
        )(al_wrap((64 - al_wrap((8 * eb)))))
    )
    __th_1 = s1
    __th_2 = xa_be_x64_emit([97, tx, 4, 0], __th_1)
    return xa_be_x64_emit([11, 4, 16], __th_2)

# Memory-staged `v.widen` into a destination of at most 16 bytes (f32 lanes to f64, i32 lanes to i64, sign-extended)
# for operands in any location: the source is staged into tmp0 through a saved XMM temp, each low lane is
# converted into tmp1 (cvtss2sd, or an r11 shl/sar sign extension), and tmp1 is stored to the destination.
def xa_be_x64_emit_v_widen_mem(src_op, d0_xloc, d0_ty, loc_map, vmap, fr, data_map, st):
    vi = xa_be_x64_vec_info(d0_ty)
    lanes = nth(1, vi)
    fl_p = al_equal(nth(0, vi), "f64")
    tmp0 = xa_be_x64_fr_tmp0(fr)
    tmp1 = xa_be_x64_fr_tmp1(fr)
    dx = xa_be_x64_op_xmm_id(d0_xloc)
    tx = xa_be_x64_pick_xmm_temp(fr, ([dx] if (dx >= 0) else None))
    __th_1 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    xa_be_x64_emit([98, 5, tmp0, tx], __th_4)
                            )(xa_be_x64_load_op_xmm(src_op, tx, loc_map, vmap, fr, data_map, __th_3))
                    )(xa_be_x64_emit([98, 4, 0, tx], __th_2))
            )(xa_be_x64_emit([12, 4, 16], __th_1))
    )(st)
    __th_2 = xa_be_x64_emit_v_widen_lanes(0, lanes, fl_p, tmp0, tmp1, tx, __th_1)
    __th_3 = xa_be_x64_emit([97, tx, 5, tmp1], __th_2)
    __th_4 = xa_be_x64_store_xmm(d0_xloc, tx, fr, __th_3)
    __th_5 = xa_be_x64_emit([97, tx, 4, 0], __th_4)
    return xa_be_x64_emit([11, 4, 16], __th_5)

# Converts staged lanes k..lanes-1 of `xa-be-x64-emit-v-widen-mem` (4-byte sources in tmp0, 8-byte results in tmp1).
def xa_be_x64_emit_v_widen_lanes(k, lanes, fl_p, tmp0, tmp1, tx, st):
    if (k >= lanes):
        return st
    else:
        return xa_be_x64_emit_v_widen_lanes(al_wrap((k + 1)), lanes, fl_p, tmp0, tmp1, tx, (
            (
                lambda __th_1:
                    (
                        lambda __th_2:
                            (
                                lambda __th_3:
                                    xa_be_x64_emit([96, 5, al_wrap((tmp1 + al_wrap((8 * k)))), tx], __th_3)
                            )(xa_be_x64_emit([116, tx, tx], __th_2))
                    )(xa_be_x64_emit([114, tx, 5, al_wrap((tmp0 + al_wrap((4 * k))))], __th_1))
            )(st)
            if al_truthy(fl_p)
            else (
                lambda __th_1:
                    (
                        lambda __th_2:
                            (
                                lambda __th_3:
                                    (
                                        lambda __th_4:
                                            xa_be_x64_emit([3, 5, al_wrap((tmp1 + al_wrap((8 * k)))), 11], __th_4)
                                    )(xa_be_x64_emit([36, 11, 32], __th_3))
                            )(xa_be_x64_emit([34, 11, 32], __th_2))
                    )(xa_be_x64_emit([2, 11, 5, al_wrap((tmp0 + al_wrap((4 * k))))], __th_1))
            )(st)
        ))

