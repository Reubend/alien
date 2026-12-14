# [Alien pure view (python) | 106 fns, 0 structs | 0 effectful]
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
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Counts the number of active arena frames currently nested on a LIFO region stack.
def xa_air_v_stack_arena_depth(rstk, acc):
    if (rstk is None):
        return acc
    elif al_eq(head(rstk), sym("arena")):
        return xa_air_v_stack_arena_depth(tail(rstk), al_wrap((acc + 1)))
    else:
        return xa_air_v_stack_arena_depth(tail(rstk), acc)

# Returns the innermost active (catch hid blk idx) frame on a LIFO region stack, or nil.
def xa_air_v_stack_catch_frame(rstk):
    if (rstk is None):
        return None
    elif (pairp(head(rstk)) and al_eq(head(head(rstk)), sym("catch"))):
        return head(rstk)
    else:
        return xa_air_v_stack_catch_frame(tail(rstk))

# Returns the arena nesting depth strictly below the innermost active catch frame on `rstk`.
def xa_air_v_stack_catch_arena_depth(rstk):
    if (rstk is None):
        return 0
    elif (pairp(head(rstk)) and al_eq(head(head(rstk)), sym("catch"))):
        return xa_air_v_stack_arena_depth(tail(rstk), 0)
    else:
        return xa_air_v_stack_catch_arena_depth(tail(rstk))

# Rejects handler uses of SSA values defined in the same block at or after the h.catch.enter site.
def xa_air_v_check_late_catch_vars(vars, ce_blk, ce_idx, valtbl, fn_name, blk_name, src, errs):
    if (vars is None):
        return errs
    else:
        vn = head(vars)
        ve = xa_air_v_val_entry(vn, valtbl)
        if (ve is None):
            return xa_air_v_check_late_catch_vars(tail(vars), ce_blk, ce_idx, valtbl, fn_name, blk_name, src, errs)
        else:
            def_blk = nth(3, ve)
            def_idx = nth(4, ve)
            if (al_num_eq(def_blk, ce_blk) and (def_idx >= ce_idx)):
                return xa_air_v_check_late_catch_vars(tail(vars), ce_blk, ce_idx, valtbl, fn_name, blk_name, src, xa_air_v_push_err(
                    errs,
                    fn_name,
                    blk_name,
                    src,
                    ("Catch handler uses value " + (str(vn) + " defined after h.catch.enter"))
                ))
            else:
                return xa_air_v_check_late_catch_vars(tail(vars), ce_blk, ce_idx, valtbl, fn_name, blk_name, src, errs)

# Audits all instruction and terminator uses in a handler block for post-h.catch.enter definitions.
def xa_air_v_check_late_handler_blk(hblk, ce_blk, ce_idx, valtbl, fn_name, errs):
    bname = xa_air_blk_name(hblk)
    insts = xa_air_blk_insts(hblk)
    n = xa_air_v_ninsts(insts)
    e1 = xa_air_v_check_late_handler_insts(insts, 0, n, ce_blk, ce_idx, valtbl, fn_name, bname, errs)
    term = xa_air_blk_term(hblk)
    if (term is None):
        return e1
    else:
        return xa_air_v_check_late_catch_vars(xa_air_v_term_vars(term), ce_blk, ce_idx, valtbl, fn_name, bname, xa_air_term_src(term), e1)

# Checks all instructions in a handler-reachable block for illegal late-catch variable uses.
def xa_air_v_check_late_handler_insts(insts, i, n, ce_blk, ce_idx, valtbl, fn_name, blk_name, errs):
    if (i >= n):
        return errs
    else:
        inst = xa_air_v_inst_at(insts, i)
        return xa_air_v_check_late_handler_insts(insts, al_wrap((i + 1)), n, ce_blk, ce_idx, valtbl, fn_name, blk_name, xa_air_v_check_late_catch_vars(xa_air_v_inst_vars(inst), ce_blk, ce_idx, valtbl, fn_name, blk_name, xa_air_inst_src(inst), errs))

# Enqueues unvisited successor blocks onto a traversal worklist while updating the visited set.
def xa_air_v_push_unvisited(succs, wl, visited):
    if (succs is None):
        return cons(wl, visited)
    else:
        s = head(succs)
        if al_truthy(xa_sb_has_p(s, visited)):
            return xa_air_v_push_unvisited(tail(succs), wl, visited)
        else:
            return xa_air_v_push_unvisited(tail(succs), cons(s, wl), xa_sb_put(s, True, visited))

# Worklist traversal checking all blocks reachable from a catch handler for post-h.catch.enter uses.
def xa_air_v_check_late_handler_wl(wl, visited, ce_blk, ce_idx, blocks, succs_m, valtbl, fn_name, errs):
    if (wl is None):
        return errs
    else:
        bid = head(wl)
        rem = tail(wl)
        blk = xa_air_v_blk_at(blocks, bid)
        e1 = xa_air_v_check_late_handler_blk(blk, ce_blk, ce_idx, valtbl, fn_name, errs)
        succs = xa_sb_get_val(bid, succs_m)
        pr = xa_air_v_push_unvisited(succs, rem, visited)
        return xa_air_v_check_late_handler_wl(head(pr), tail(pr), ce_blk, ce_idx, blocks, succs_m, valtbl, fn_name, e1)

# Initiates handler reachability checking (excluding re-entry to the catch block) for late variable uses.
def xa_air_v_check_late_handler_reach(hid, ce_blk, ce_idx, blocks, succs_m, valtbl, fn_name, errs):
    if al_num_eq(hid, ce_blk):
        return errs
    else:
        vis = xa_sb_put(hid, True, xa_sb_put(ce_blk, True, {}))
        return xa_air_v_check_late_handler_wl([hid], vis, ce_blk, ce_idx, blocks, succs_m, valtbl, fn_name, errs)

# Abstractly executes catch/arena enter and exit ops on the LIFO region stack, flagging non-LIFO mismatches.
def xa_air_v_step_region_insts(insts, i, n, b, rstk, blocks, blkidx, succs_m, valtbl, fn_name, blk_name, errs, handler_targets):
    if (i >= n):
        return [rstk, errs, reverse(handler_targets)]
    else:
        inst = xa_air_v_inst_at(insts, i)
        op = xa_air_inst_op(inst)
        opstr = str(op)
        flags = xa_air_v_op_flags(xa_air_op_info(op))
        src = xa_air_inst_src(inst)
        if ((not al_num_eq((flags & 128), 0)) or al_equal(opstr, "h.catch.enter")):
            hes = xa_air_v_inst_handler_edges_args(xa_air_inst_args(inst), blkidx, None)
            hid = (head(head(hes)) if pairp(hes) else None)
            e1 = (errs if (hid is None) else (xa_air_v_check_late_handler_blk(xa_air_v_blk_at(blocks, hid), b, i, valtbl, fn_name, errs) if (succs_m is None) else xa_air_v_check_late_handler_reach(hid, b, i, blocks, succs_m, valtbl, fn_name, errs)))
            nht = (handler_targets if (hid is None) else cons([hid, rstk], handler_targets))
            nr = cons([sym("catch"), hid, b, i], rstk)
            return xa_air_v_step_region_insts(insts, al_wrap((i + 1)), n, b, nr, blocks, blkidx, succs_m, valtbl, fn_name, blk_name, e1, nht)
        elif ((not al_num_eq((flags & 256), 0)) or al_equal(opstr, "h.catch.exit")):
            if ((rstk is None) or (not (pairp(head(rstk)) and al_eq(head(head(rstk)), sym("catch"))))):
                return xa_air_v_step_region_insts(insts, al_wrap((i + 1)), n, b, rstk, blocks, blkidx, succs_m, valtbl, fn_name, blk_name, xa_air_v_push_err(
                    errs,
                    fn_name,
                    blk_name,
                    src,
                    "h.catch.exit without matching active catch frame (non-LIFO)"
                ), handler_targets)
            else:
                return xa_air_v_step_region_insts(insts, al_wrap((i + 1)), n, b, tail(rstk), blocks, blkidx, succs_m, valtbl, fn_name, blk_name, errs, handler_targets)
        elif ((not al_num_eq((flags & 32), 0)) or al_equal(opstr, "h.arena.enter")):
            return xa_air_v_step_region_insts(insts, al_wrap((i + 1)), n, b, cons(sym("arena"), rstk), blocks, blkidx, succs_m, valtbl, fn_name, blk_name, errs, handler_targets)
        elif ((not al_num_eq((flags & 64), 0)) or al_equal(opstr, "h.arena.exit")):
            if ((rstk is None) or (not al_eq(head(rstk), sym("arena")))):
                return xa_air_v_step_region_insts(insts, al_wrap((i + 1)), n, b, rstk, blocks, blkidx, succs_m, valtbl, fn_name, blk_name, xa_air_v_push_err(
                    errs,
                    fn_name,
                    blk_name,
                    src,
                    "h.arena.exit without matching active arena frame (non-LIFO)"
                ), handler_targets)
            else:
                return xa_air_v_step_region_insts(insts, al_wrap((i + 1)), n, b, tail(rstk), blocks, blkidx, succs_m, valtbl, fn_name, blk_name, errs, handler_targets)
        else:
            return xa_air_v_step_region_insts(insts, al_wrap((i + 1)), n, b, rstk, blocks, blkidx, succs_m, valtbl, fn_name, blk_name, errs, handler_targets)

# Propagates an exit region stack to successor blocks and flags stack mismatches at CFG merge points.
def xa_air_v_prop_rstack_targets(targets, rstk, blocks, rstack_m, wl, in_wl, fn_name, src, errs):
    if (targets is None):
        return [rstack_m, wl, in_wl, errs]
    else:
        tb = head(targets)
        rh = xa_sb_get(tb, rstack_m)
        if (rh is None):
            wp = xa_air_v_wl_push(tb, wl, in_wl)
            return xa_air_v_prop_rstack_targets(tail(targets), rstk, blocks, xa_sb_put(tb, rstk, rstack_m), head(wp), tail(wp), fn_name, src, errs)
        elif al_equal(tail(rh), rstk):
            return xa_air_v_prop_rstack_targets(tail(targets), rstk, blocks, rstack_m, wl, in_wl, fn_name, src, errs)
        else:
            tbname = xa_air_blk_name(xa_air_v_blk_at(blocks, tb))
            return xa_air_v_prop_rstack_targets(tail(targets), rstk, blocks, rstack_m, wl, in_wl, fn_name, src, xa_air_v_push_err(
                errs,
                fn_name,
                tbname,
                src,
                ("Region stack mismatch at merge block " + str(tbname))
            ))

# Propagates the pre-catch region stack to each h.catch.enter handler target.
def xa_air_v_prop_rstack_handlers(hlist, blocks, rstack_m, wl, in_wl, fn_name, errs):
    if (hlist is None):
        return [rstack_m, wl, in_wl, errs]
    else:
        h = head(hlist)
        res = xa_air_v_prop_rstack_targets([head(h)], nth(1, h), blocks, rstack_m, wl, in_wl, fn_name, None, errs)
        return xa_air_v_prop_rstack_handlers(tail(hlist), blocks, head(res), nth(1, res), nth(2, res), fn_name, nth(3, res))

# Worklist pass verifying consistent LIFO catch/arena stacks across reachable blocks and empty stacks on exit.
def xa_air_v_region_depth_loop(wl, in_wl, blocks, blkidx, succs_m, valtbl, rstack_m, fn_name, errs):
    if (wl is None):
        return cons(rstack_m, errs)
    else:
        b = head(wl)
        rem_wl = tail(wl)
        rem_iwl = xa_air_v_set_del(b, in_wl)
        rh = xa_sb_get(b, rstack_m)
        rstk = tail(rh)
        blk = xa_air_v_blk_at(blocks, b)
        bname = xa_air_blk_name(blk)
        insts = xa_air_blk_insts(blk)
        sres = xa_air_v_step_region_insts(insts, 0, xa_air_v_ninsts(insts), b, rstk, blocks, blkidx, succs_m, valtbl, fn_name, bname, errs, None)
        orstk = head(sres)
        e1 = nth(1, sres)
        htargets = nth(2, sres)
        term = xa_air_blk_term(blk)
        e2 = (
            e1
            if (term is None)
            else (
                lambda top, tsrc:
                    ((
                        e1
                        if (orstk is None)
                        else xa_air_v_push_err(e1, fn_name, bname, tsrc, "ret with non-empty catch/arena region stack")
                    ) if al_equal(top, "ret") else ((
                        e1
                        if (orstk is None)
                        else xa_air_v_push_err(e1, fn_name, bname, tsrc, (top + " illegal inside catch/arena region"))
                    ) if al_truthy(xa_air_v_tailcall_op_p(top)) else e1))
            )(str(xa_air_term_op(term)), xa_air_term_src(term))
        )
        tedges = (None if (term is None) else xa_air_v_term_edges_loop(xa_air_term_args(term), blkidx, None))
        tsuccs = xa_air_v_edges_to_succs(tedges, None)
        pres1 = xa_air_v_prop_rstack_targets(tsuccs, orstk, blocks, rstack_m, rem_wl, rem_iwl, fn_name, (None if (term is None) else xa_air_term_src(term)), e2)
        pres2 = xa_air_v_prop_rstack_handlers(htargets, blocks, head(pres1), nth(1, pres1), nth(2, pres1), fn_name, nth(3, pres1))
        return xa_air_v_region_depth_loop(nth(1, pres2), nth(2, pres2), blocks, blkidx, succs_m, valtbl, head(pres2), fn_name, nth(3, pres2))

# Moves arena-allocated SSA values deeper than the new arena depth from live avals into the killed set.
def xa_air_v_kill_arena_above(vnames, avals, killed, new_ad):
    if (vnames is None):
        return cons(avals, killed)
    else:
        vn = head(vnames)
        ad = xa_sb_get_val(vn, avals)
        if ((not (ad is None)) and (ad > new_ad)):
            return xa_air_v_kill_arena_above(tail(vnames), xa_air_v_set_del(vn, avals), xa_sb_put(vn, True, killed), new_ad)
        else:
            return xa_air_v_kill_arena_above(tail(vnames), avals, killed, new_ad)

# Records newly defined val destinations at the current arena depth and clears them from the killed set.
def xa_air_v_add_arena_dsts(dsts, ad, avals, killed):
    if (dsts is None):
        return cons(avals, killed)
    else:
        d = head(dsts)
        nm = xa_air_v_dst_name(d)
        ty = xa_air_v_dst_type(d)
        k2 = xa_air_v_set_del(nm, killed)
        a2 = (xa_sb_put(nm, ad, avals) if ((ad > 0) and al_truthy(xa_air_v_type_is_p(ty, "val"))) else avals)
        return xa_air_v_add_arena_dsts(tail(dsts), ad, a2, k2)

# Reports verifier errors whenever an instruction or terminator references an arena val killed by h.arena.exit.
def xa_air_v_check_killed_vars(vars, killed, emit_p, fn_name, blk_name, src, errs):
    if ((emit_p is None) or (vars is None)):
        return errs
    else:
        vn = head(vars)
        if (not al_truthy(xa_sb_has_p(vn, killed))):
            return xa_air_v_check_killed_vars(tail(vars), killed, emit_p, fn_name, blk_name, src, errs)
        else:
            return xa_air_v_check_killed_vars(tail(vars), killed, emit_p, fn_name, blk_name, src, xa_air_v_push_err(
                errs,
                fn_name,
                blk_name,
                src,
                ("Use of killed arena val " + (str(vn) + " after h.arena.exit"))
            ))

# Steps arena-lifetime tracking across a block, killing values on h.arena.exit and collecting handler snapshots.
def xa_air_v_step_arena_insts(insts, i, n, rstk, avals, killed, ordered_vars, blkidx, emit_p, fn_name, blk_name, errs, handler_outs):
    if (i >= n):
        return [rstk, avals, killed, errs, handler_outs]
    else:
        inst = xa_air_v_inst_at(insts, i)
        op = xa_air_inst_op(inst)
        opstr = str(op)
        flags = xa_air_v_op_flags(xa_air_op_info(op))
        dsts = xa_air_inst_dsts(inst)
        src = xa_air_inst_src(inst)
        ad = xa_air_v_stack_arena_depth(rstk, 0)
        e1 = xa_air_v_check_killed_vars(xa_air_v_inst_vars(inst), killed, emit_p, fn_name, blk_name, src, errs)
        cf = xa_air_v_stack_catch_frame(rstk)
        nh1 = (
            (
                lambda hid:
                    (
                        lambda h_ad:
                            (
                                lambda akeys:
                                    (
                                        lambda kres:
                                            cons([[[hid, None, True]], head(kres), tail(kres)], handler_outs)
                                    )(xa_air_v_kill_arena_above(akeys, avals, killed, h_ad))
                            )((None if ((avals is None) or al_num_eq(al_len(avals), 0)) else map_keys(avals)))
                    )(xa_air_v_stack_catch_arena_depth(rstk))
            )(nth(1, cf))
            if ((not (cf is None)) and (not (nth(1, cf) is None)) and al_truthy(xa_air_v_any_call_op_p(opstr)))
            else handler_outs
        )
        if ((not al_num_eq((flags & 128), 0)) or al_equal(opstr, "h.catch.enter")):
            hedges = xa_air_v_inst_handler_edges_args(xa_air_inst_args(inst), blkidx, None)
            akeys = (None if ((avals is None) or al_num_eq(al_len(avals), 0)) else map_keys(avals))
            res = xa_air_v_kill_arena_above(akeys, avals, killed, ad)
            hout = [hedges, head(res), tail(res)]
            dk = xa_air_v_add_arena_dsts(dsts, ad, avals, killed)
            hid = (head(head(hedges)) if pairp(hedges) else None)
            nr = cons([sym("catch"), hid, 0, 0], rstk)
            return xa_air_v_step_arena_insts(insts, al_wrap((i + 1)), n, nr, head(dk), tail(dk), ordered_vars, blkidx, emit_p, fn_name, blk_name, e1, cons(hout, nh1))
        elif ((not al_num_eq((flags & 256), 0)) or al_equal(opstr, "h.catch.exit")):
            nr = (
                tail(rstk)
                if (pairp(rstk) and pairp(head(rstk)) and al_eq(head(head(rstk)), sym("catch")))
                else rstk
            )
            nad = xa_air_v_stack_arena_depth(nr, 0)
            dk = xa_air_v_add_arena_dsts(dsts, nad, avals, killed)
            return xa_air_v_step_arena_insts(insts, al_wrap((i + 1)), n, nr, head(dk), tail(dk), ordered_vars, blkidx, emit_p, fn_name, blk_name, e1, nh1)
        elif ((not al_num_eq((flags & 32), 0)) or al_equal(opstr, "h.arena.enter")):
            nr = cons(sym("arena"), rstk)
            nad = al_wrap((ad + 1))
            dk = xa_air_v_add_arena_dsts(dsts, nad, avals, killed)
            return xa_air_v_step_arena_insts(insts, al_wrap((i + 1)), n, nr, head(dk), tail(dk), ordered_vars, blkidx, emit_p, fn_name, blk_name, e1, nh1)
        elif ((not al_num_eq((flags & 64), 0)) or al_equal(opstr, "h.arena.exit")):
            nr = (tail(rstk) if (pairp(rstk) and al_eq(head(rstk), sym("arena"))) else rstk)
            nad = xa_air_v_stack_arena_depth(nr, 0)
            akeys = (None if ((avals is None) or al_num_eq(al_len(avals), 0)) else map_keys(avals))
            kres = xa_air_v_kill_arena_above(akeys, avals, killed, nad)
            dk = xa_air_v_add_arena_dsts(dsts, nad, head(kres), tail(kres))
            return xa_air_v_step_arena_insts(insts, al_wrap((i + 1)), n, nr, head(dk), tail(dk), ordered_vars, blkidx, emit_p, fn_name, blk_name, e1, nh1)
        else:
            dk = xa_air_v_add_arena_dsts(dsts, ad, avals, killed)
            return xa_air_v_step_arena_insts(insts, al_wrap((i + 1)), n, rstk, head(dk), tail(dk), ordered_vars, blkidx, emit_p, fn_name, blk_name, e1, nh1)

# Joins two arena-depth maps at a merge point by taking the maximum (deepest) arena depth per value.
def xa_air_v_merge_arena_vals_loop(keys, m1, m2, acc):
    if (keys is None):
        return acc
    else:
        k = head(keys)
        v1 = xa_sb_get_val(k, m1)
        v2 = xa_sb_get_val(k, m2)
        if ((v1 is None) and (v2 is None)):
            return xa_air_v_merge_arena_vals_loop(tail(keys), m1, m2, acc)
        elif (v1 is None):
            return xa_air_v_merge_arena_vals_loop(tail(keys), m1, m2, xa_sb_put(k, v2, acc))
        elif (v2 is None):
            return xa_air_v_merge_arena_vals_loop(tail(keys), m1, m2, xa_sb_put(k, v1, acc))
        else:
            v = (v1 if (v1 >= v2) else v2)
            return xa_air_v_merge_arena_vals_loop(tail(keys), m1, m2, xa_sb_put(k, v, acc))

# Checks key-by-key depth equality between two arena-value depth maps of equal size.
def xa_air_v_arena_vals_eq_loop(keys, m1, m2):
    if (keys is None):
        return True
    else:
        k = head(keys)
        v1 = xa_sb_get_val(k, m1)
        v2 = xa_sb_get_val(k, m2)
        if ((v1 is None) and (v2 is None)):
            return xa_air_v_arena_vals_eq_loop(tail(keys), m1, m2)
        elif ((v1 is None) or (v2 is None)):
            return None
        elif al_num_eq(v1, v2):
            return xa_air_v_arena_vals_eq_loop(tail(keys), m1, m2)
        else:
            return None

# Tests whether two arena-value depth maps are identical for dataflow fixpoint convergence.
def xa_air_v_arena_vals_eq_p(m1, m2, ordered_vars):
    n1 = (0 if (m1 is None) else al_len(m1))
    n2 = (0 if (m2 is None) else al_len(m2))
    if (not al_num_eq(n1, n2)):
        return None
    elif al_num_eq(n1, 0):
        return True
    else:
        return xa_air_v_arena_vals_eq_loop(map_keys(m1), m1, m2)

# Transfers arena-depth and killed status from edge arguments to a successor block's parameters.
def xa_air_v_arena_edge_params(arg_ops, params, tb_ad, aout, kout, aacc, kacc):
    if ((arg_ops is None) or (params is None)):
        return cons(aacc, kacc)
    else:
        aop = head(arg_ops)
        bp = head(params)
        bnm = xa_air_v_param_name(bp)
        bty = xa_air_v_param_type(bp)
        if al_eq(xa_air_v_op_tag(aop), sym("var")):
            anm = xa_air_v_op_arg1(aop)
            k2 = (kacc if (not al_truthy(xa_sb_has_p(anm, kout))) else xa_sb_put(bnm, True, kacc))
            ad = xa_sb_get_val(anm, aout)
            a2 = (
                xa_sb_put(bnm, ad, aacc)
                if (al_truthy(xa_air_v_type_is_p(bty, "val")) and (not (ad is None)))
                else aacc
            )
            return xa_air_v_arena_edge_params(tail(arg_ops), tail(params), tb_ad, aout, kout, a2, k2)
        else:
            return xa_air_v_arena_edge_params(tail(arg_ops), tail(params), tb_ad, aout, kout, aacc, kacc)

# Propagates arena-value and killed sets across outgoing CFG edges, enqueuing successors on changes.
def xa_air_v_prop_arena_edges(edges, aout, kout, blocks, rstack_m, ain_m, kin_m, wl, in_wl, ordered_vars):
    if (edges is None):
        return [ain_m, kin_m, wl, in_wl]
    else:
        ed = head(edges)
        tb = head(ed)
        arg_ops = nth(1, ed)
        tblk = xa_air_v_blk_at(blocks, tb)
        tparams = xa_air_blk_params(tblk)
        rh = xa_sb_get(tb, rstack_m)
        tb_ad = (0 if (rh is None) else xa_air_v_stack_arena_depth(tail(rh), 0))
        aclean = xa_air_v_set_del_params(tparams, aout)
        kclean = xa_air_v_set_del_params(tparams, kout)
        ep = xa_air_v_arena_edge_params(arg_ops, tparams, tb_ad, aout, kout, aclean, kclean)
        edge_a = head(ep)
        edge_k = tail(ep)
        old_ah = xa_sb_get(tb, ain_m)
        old_kh = xa_sb_get(tb, kin_m)
        seen_p = al_bool((not (old_ah is None)))
        new_a = (edge_a if (seen_p is None) else (edge_a if ((tail(old_ah) is None) or al_num_eq(al_len(tail(old_ah)), 0)) else (tail(old_ah) if ((edge_a is None) or al_num_eq(al_len(edge_a), 0)) else xa_air_v_merge_arena_vals_loop(map_keys(edge_a), tail(old_ah), edge_a, tail(old_ah)))))
        new_k = (edge_k if (seen_p is None) else xa_air_v_set_union(tail(old_kh), edge_k, ordered_vars))
        changed = (
            True
            if (seen_p is None)
            else (
                True
                if (not al_truthy(xa_air_v_arena_vals_eq_p(tail(old_ah), new_a, ordered_vars)))
                else xa_air_v_set_grew_p(tail(old_kh), new_k)
            )
        )
        wp = (xa_air_v_wl_push(tb, wl, in_wl) if al_truthy(changed) else cons(wl, in_wl))
        return xa_air_v_prop_arena_edges(tail(edges), aout, kout, blocks, rstack_m, xa_sb_put(tb, new_a, ain_m), xa_sb_put(tb, new_k, kin_m), head(wp), tail(wp), ordered_vars)

# Propagates mid-block catch/call arena snapshots to handler targets during arena dataflow.
def xa_air_v_prop_arena_handlers(houts, blocks, rstack_m, ain_m, kin_m, wl, in_wl, ordered_vars):
    if (houts is None):
        return [ain_m, kin_m, wl, in_wl]
    else:
        ho = head(houts)
        res = xa_air_v_prop_arena_edges(head(ho), nth(1, ho), nth(2, ho), blocks, rstack_m, ain_m, kin_m, wl, in_wl, ordered_vars)
        return xa_air_v_prop_arena_handlers(tail(houts), blocks, rstack_m, head(res), nth(1, res), nth(2, res), nth(3, res), ordered_vars)

# Forward fixpoint dataflow computing may-be-arena-allocated and may-be-killed value sets across blocks.
def xa_air_v_arena_df_loop(wl, in_wl, blocks, blkidx, rstack_m, ain_m, kin_m, ordered_vars):
    if (wl is None):
        return cons(ain_m, kin_m)
    else:
        b = head(wl)
        rem_wl = tail(wl)
        rem_iwl = xa_air_v_set_del(b, in_wl)
        rh = xa_sb_get(b, rstack_m)
        if (rh is None):
            return xa_air_v_arena_df_loop(rem_wl, rem_iwl, blocks, blkidx, rstack_m, ain_m, kin_m, ordered_vars)
        else:
            rstk = tail(rh)
            blk = xa_air_v_blk_at(blocks, b)
            insts = xa_air_blk_insts(blk)
            ai = (lambda h: ({} if (h is None) else tail(h)))(xa_sb_get(b, ain_m))
            ki = (lambda h: ({} if (h is None) else tail(h)))(xa_sb_get(b, kin_m))
            sres = xa_air_v_step_arena_insts(insts, 0, xa_air_v_ninsts(insts), rstk, ai, ki, ordered_vars, blkidx, None, None, None, None, None)
            orstk = head(sres)
            aout = nth(1, sres)
            kout = nth(2, sres)
            houts0 = nth(4, sres)
            term = xa_air_blk_term(blk)
            cf = xa_air_v_stack_catch_frame(orstk)
            houts = (
                (
                    lambda hid:
                        (
                            lambda h_ad:
                                (
                                    lambda akeys:
                                        (
                                            lambda kres:
                                                cons([[[hid, None, True]], head(kres), tail(kres)], houts0)
                                        )(xa_air_v_kill_arena_above(akeys, aout, kout, h_ad))
                                )((None if ((aout is None) or al_num_eq(al_len(aout), 0)) else map_keys(aout)))
                        )(xa_air_v_stack_catch_arena_depth(orstk))
                )(nth(1, cf))
                if ((not (term is None)) and
                    (not (cf is None)) and
                    (not (nth(1, cf) is None)) and
                    al_equal(str(xa_air_term_op(term)), "h.catch-ret"))
                else houts0
            )
            tedges = (None if (term is None) else xa_air_v_term_edges_loop(xa_air_term_args(term), blkidx, None))
            p1 = xa_air_v_prop_arena_edges(tedges, aout, kout, blocks, rstack_m, ain_m, kin_m, rem_wl, rem_iwl, ordered_vars)
            p2 = xa_air_v_prop_arena_handlers(houts, blocks, rstack_m, head(p1), nth(1, p1), nth(2, p1), nth(3, p1), ordered_vars)
            return xa_air_v_arena_df_loop(nth(2, p2), nth(3, p2), blocks, blkidx, rstack_m, head(p2), nth(1, p2), ordered_vars)

# Emits final use-after-h.arena.exit diagnostics across all blocks using the converged arena dataflow result.
def xa_air_v_arena_emit_blks(blocks, b, nb, rstack_m, ain_m, kin_m, ordered_vars, blkidx, fn_name, errs):
    if (b >= nb):
        return errs
    else:
        rh = xa_sb_get(b, rstack_m)
        rstk = (None if (rh is None) else tail(rh))
        blk = xa_air_v_blk_at(blocks, b)
        bname = xa_air_blk_name(blk)
        insts = xa_air_blk_insts(blk)
        ai = (lambda h: ({} if (h is None) else tail(h)))(xa_sb_get(b, ain_m))
        ki = (lambda h: ({} if (h is None) else tail(h)))(xa_sb_get(b, kin_m))
        sres = xa_air_v_step_arena_insts(insts, 0, xa_air_v_ninsts(insts), rstk, ai, ki, ordered_vars, blkidx, True, fn_name, bname, errs, None)
        kout = nth(2, sres)
        e1 = nth(3, sres)
        term = xa_air_blk_term(blk)
        e2 = (
            e1
            if (term is None)
            else xa_air_v_check_killed_vars(xa_air_v_term_vars(term), kout, True, fn_name, bname, xa_air_term_src(term), e1)
        )
        return xa_air_v_arena_emit_blks(blocks, al_wrap((b + 1)), nb, rstack_m, ain_m, kin_m, ordered_vars, blkidx, fn_name, e2)

# Checks unreachable blocks in isolation for non-LIFO region ops and ret/tailcall with open regions.
def xa_air_v_check_unreach_regions(blocks, b, nb, rstack_m, blkidx, succs_m, valtbl, fn_name, errs):
    if (b >= nb):
        return errs
    elif al_truthy(xa_sb_has_p(b, rstack_m)):
        return xa_air_v_check_unreach_regions(blocks, al_wrap((b + 1)), nb, rstack_m, blkidx, succs_m, valtbl, fn_name, errs)
    else:
        blk = xa_air_v_blk_at(blocks, b)
        bname = xa_air_blk_name(blk)
        insts = xa_air_blk_insts(blk)
        sres = xa_air_v_step_region_insts(insts, 0, xa_air_v_ninsts(insts), b, None, blocks, blkidx, succs_m, valtbl, fn_name, bname, errs, None)
        orstk = head(sres)
        e1 = nth(1, sres)
        term = xa_air_blk_term(blk)
        e2 = (
            e1
            if (term is None)
            else (
                lambda top, tsrc:
                    (xa_air_v_push_err(e1, fn_name, bname, tsrc, "ret with non-empty catch/arena region stack") if (al_equal(top, "ret") and (not (orstk is None))) else (xa_air_v_push_err(e1, fn_name, bname, tsrc, (top + " illegal inside catch/arena region")) if (al_truthy(xa_air_v_tailcall_op_p(top)) and (not (orstk is None))) else e1))
            )(str(xa_air_term_op(term)), xa_air_term_src(term))
        )
        return xa_air_v_check_unreach_regions(blocks, al_wrap((b + 1)), nb, rstack_m, blkidx, succs_m, valtbl, fn_name, e2)

# Orchestrates LIFO catch/arena stack verification and (when arena ops exist) arena lifetime kill checking.
def xa_air_v_check_regions_cfg(fn, ordered_vars, check_arena_p, succs_m, errs):
    blocks = xa_air_fn_blocks(fn)
    nb = xa_air_v_nblks(blocks)
    blkidx = xa_air_fn_blkidx(fn)
    valtbl = xa_air_fn_valtbl(fn)
    fn_name = xa_air_fn_name(fn)
    dres = xa_air_v_region_depth_loop([0], xa_sb_put(0, True, {}), blocks, blkidx, succs_m, valtbl, xa_sb_put(0, None, {}), fn_name, errs)
    rstack_m = head(dres)
    e1 = tail(dres)
    e2 = xa_air_v_check_unreach_regions(blocks, 0, nb, rstack_m, blkidx, succs_m, valtbl, fn_name, e1)
    if (check_arena_p is None):
        return cons(rstack_m, e2)
    else:
        ares = xa_air_v_arena_df_loop([0], xa_sb_put(0, True, {}), blocks, blkidx, rstack_m, xa_sb_put(0, {}, {}), xa_sb_put(0, {}, {}), ordered_vars)
        return cons(
            rstack_m,
            xa_air_v_arena_emit_blks(blocks, 0, nb, rstack_m, head(ares), tail(ares), ordered_vars, blkidx, fn_name, e2)
        )

# Builds the CFG and runs region verification with optional arena-kill checking.
def xa_air_v_check_regions_ext(fn, ordered_vars, check_arena_p, errs):
    blocks = xa_air_fn_blocks(fn)
    nb = xa_air_v_nblks(blocks)
    blkidx = xa_air_fn_blkidx(fn)
    cfg = xa_air_v_build_cfg_loop(blocks, 0, nb, blkidx, {}, {}, {}, {}, {})
    return xa_air_v_check_regions_cfg(fn, ordered_vars, check_arena_p, nth(1, cfg), errs)

# Runs full catch/arena region and arena-kill verification on a function.
def xa_air_v_check_regions(fn, ordered_vars, errs):
    return xa_air_v_check_regions_ext(fn, ordered_vars, True, errs)

# Tests whether any var operand in an argument list is present in a taint or tracking map.
def xa_air_v_args_any_in_map_p(args, m):
    if (args is None):
        return None
    else:
        a = head(args)
        if (al_eq(xa_air_v_op_tag(a), sym("var")) and al_truthy(xa_sb_has_p(xa_air_v_op_arg1(a), m))):
            return True
        else:
            return xa_air_v_args_any_in_map_p(tail(args), m)

# Tests whether an instruction introduces or propagates a raw heap ptr (l.addr/l.alloc or tainted ptr input).
def xa_air_v_inst_defines_heap_ptr_p(inst, hptrs):
    dsts = xa_air_inst_dsts(inst)
    opstr = str(xa_air_inst_op(inst))
    if (dsts is None):
        return None
    elif (al_equal(opstr, "l.addr") or al_equal(opstr, "l.alloc") or al_equal(opstr, "l.alloc.fill")):
        return True
    elif al_truthy(xa_air_v_type_is_p(xa_air_v_dst_type(head(dsts)), "ptr")):
        return xa_air_v_args_any_in_map_p(xa_air_inst_args(inst), hptrs)
    else:
        return None

# Scans a block's instructions to taint newly defined heap-derived ptr SSA values.
def xa_air_v_heap_ptr_insts(insts, i, n, m, changed):
    if (i >= n):
        return cons(m, changed)
    else:
        inst = xa_air_v_inst_at(insts, i)
        dsts = xa_air_inst_dsts(inst)
        if (pairp(dsts) and al_truthy(xa_air_v_inst_defines_heap_ptr_p(inst, m))):
            dnm = xa_air_v_dst_name(head(dsts))
            if (not al_truthy(xa_sb_has_p(dnm, m))):
                return xa_air_v_heap_ptr_insts(insts, al_wrap((i + 1)), n, xa_sb_put(dnm, True, m), True)
            else:
                return xa_air_v_heap_ptr_insts(insts, al_wrap((i + 1)), n, m, changed)
        else:
            return xa_air_v_heap_ptr_insts(insts, al_wrap((i + 1)), n, m, changed)

# Propagates heap-pointer taint from CFG edge arguments into successor block parameters.
def xa_air_v_heap_ptr_edge_params(arg_ops, params, hptrs, changed):
    if ((arg_ops is None) or (params is None)):
        return cons(hptrs, changed)
    else:
        aop = head(arg_ops)
        pname = xa_air_v_param_name(head(params))
        if (al_eq(xa_air_v_op_tag(aop), sym("var")) and
            al_truthy(xa_sb_has_p(xa_air_v_op_arg1(aop), hptrs)) and
            (not al_truthy(xa_sb_has_p(pname, hptrs)))):
            return xa_air_v_heap_ptr_edge_params(tail(arg_ops), tail(params), xa_sb_put(pname, True, hptrs), True)
        else:
            return xa_air_v_heap_ptr_edge_params(tail(arg_ops), tail(params), hptrs, changed)

# Propagates heap-pointer taint along all outgoing CFG edges of a block.
def xa_air_v_heap_ptr_prop_edges(edges, blocks, hptrs, changed):
    if (edges is None):
        return cons(hptrs, changed)
    else:
        ed = head(edges)
        tb = head(ed)
        tparams = xa_air_blk_params(xa_air_v_blk_at(blocks, tb))
        res = xa_air_v_heap_ptr_edge_params(nth(1, ed), tparams, hptrs, changed)
        return xa_air_v_heap_ptr_prop_edges(tail(edges), blocks, head(res), tail(res))

# Iterates heap-pointer taint propagation over all blocks and edges until fixpoint.
def xa_air_v_heap_ptr_fixpoint(blocks, b, nb, edges_m, hptrs, changed):
    if (b >= nb):
        if (changed is None):
            return hptrs
        else:
            return xa_air_v_heap_ptr_fixpoint(blocks, 0, nb, edges_m, hptrs, None)
    else:
        blk = xa_air_v_blk_at(blocks, b)
        insts = xa_air_blk_insts(blk)
        r1 = xa_air_v_heap_ptr_insts(insts, 0, xa_air_v_ninsts(insts), hptrs, changed)
        edges = xa_sb_get_val(b, edges_m)
        r2 = xa_air_v_heap_ptr_prop_edges(edges, blocks, head(r1), tail(r1))
        return xa_air_v_heap_ptr_fixpoint(blocks, al_wrap((b + 1)), nb, edges_m, head(r2), tail(r2))

# Computes the set of all SSA ptr values that may point into the GC-managed heap.
def xa_air_v_compute_heap_ptrs(blocks, edges_m):
    return xa_air_v_heap_ptr_fixpoint(blocks, 0, xa_air_v_nblks(blocks), edges_m, {}, None)

# Lists low-level store/atomic opcodes that bypass the GC write barrier and require a young base for val stores.
def xa_air_v_wb_op_p(opstr):
    return (
        al_equal(opstr, "l.store") or
        (
            al_equal(opstr, "l.store.vol") or
            (
                al_equal(opstr, "l.storex") or
                (
                    al_equal(opstr, "l.store.rel") or
                    (
                        al_equal(opstr, "l.store.sc") or
                        (al_equal(opstr, "l.cas") or (al_equal(opstr, "l.xchg") or al_equal(opstr, "v.store")))
                    )
                )
            )
        )
    )

# Extracts the stored value operand(s) from a barrier-less store, l.xchg, or l.cas instruction.
def xa_air_v_wb_val_ops(opstr, args):
    has_ty = (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")))
    rem = (tail(args) if al_truthy(has_ty) else args)
    if (al_equal(opstr, "l.store") or
        al_equal(opstr, "l.store.vol") or
        al_equal(opstr, "l.store.rel") or
        al_equal(opstr, "l.store.sc") or
        al_equal(opstr, "l.xchg")):
        if (pairp(rem) and pairp(tail(tail(rem)))):
            return [nth(2, rem)]
        else:
            return None
    elif al_equal(opstr, "l.cas"):
        if (pairp(rem) and pairp(tail(tail(tail(rem))))):
            return [nth(2, rem), nth(3, rem)]
        else:
            return None
    elif (al_equal(opstr, "l.storex") or al_equal(opstr, "v.store")):
        if pairp(rem):
            return [head(reverse(rem))]
        else:
            return None
    else:
        return None

# Tests whether any operand in a list has GC-managed val type.
def xa_air_v_any_op_is_val_p(ops, valtbl):
    if (ops is None):
        return None
    elif al_truthy(xa_air_v_type_is_p(xa_air_v_op_type(head(ops), valtbl), "val")):
        return True
    else:
        return xa_air_v_any_op_is_val_p(tail(ops), valtbl)

# Rejects barrier-less val stores into a val or heap-ptr base not provably young (requiring l.store.wb).
def xa_air_v_check_wb_inst(inst, valtbl, hptrs, yset, emit_p, fn_name, blk_name, errs):
    if (emit_p is None):
        return errs
    else:
        opstr = str(xa_air_inst_op(inst))
        if (xa_air_v_wb_op_p(opstr) is None):
            return errs
        else:
            args = xa_air_inst_args(inst)
            has_ty = (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")))
            mty = (xa_air_v_op_arg1(head(args)) if al_truthy(has_ty) else None)
            rem = (tail(args) if al_truthy(has_ty) else args)
            base_op = (head(rem) if pairp(rem) else None)
            val_ops = xa_air_v_wb_val_ops(opstr, args)
            is_val_store = al_or(xa_air_v_type_is_p(mty, "val"), lambda: xa_air_v_any_op_is_val_p(val_ops, valtbl))
            if ((is_val_store is None) or (not al_eq(xa_air_v_op_tag(base_op), sym("var")))):
                return errs
            else:
                bname = xa_air_v_op_arg1(base_op)
                bty = xa_air_v_val_type(bname, valtbl)
                needs_young = al_or(xa_air_v_type_is_p(bty, "val"), lambda: xa_sb_has_p(bname, hptrs))
                if (al_truthy(needs_young) and (not al_truthy(xa_sb_has_p(bname, yset)))):
                    return xa_air_v_push_err(
                        errs,
                        fn_name,
                        blk_name,
                        xa_air_inst_src(inst),
                        xa_cat4("Plain ", opstr, " of val into non-young base ", (str(bname) + " (requires l.store.wb)"))
                    )
                else:
                    return errs

# Tests whether an h.refine operand list attempts to assert the young fact.
def xa_air_v_args_have_young_fact_p(args):
    if (args is None):
        return None
    else:
        a = head(args)
        if (al_eq(xa_air_v_op_tag(a), sym("imm-fact")) and al_equal(str(xa_air_v_op_arg1(a)), "young")):
            return True
        else:
            return xa_air_v_args_have_young_fact_p(tail(args))

# Rejects destinations carrying a young fact not backed by the verifier's recomputed young set.
def xa_air_v_check_young_dsts(dsts, opstr, args, valtbl, inst_facts, yset, emit_p, fn_name, blk_name, src, errs):
    if ((emit_p is None) or (dsts is None)):
        return errs
    else:
        dname = xa_air_v_dst_name(head(dsts))
        vfacts = xa_air_v_val_facts(dname, valtbl)
        has_y = al_or(
            xa_air_v_has_fact_p(vfacts, "young"),
            lambda: al_or(
                xa_air_v_has_fact_p(inst_facts, "young"),
                lambda: (xa_air_v_args_have_young_fact_p(args) if al_equal(opstr, "h.refine") else None)
            )
        )
        if (al_truthy(has_y) and (not al_truthy(xa_sb_has_p(dname, yset)))):
            return xa_air_v_check_young_dsts(tail(dsts), opstr, args, valtbl, inst_facts, yset, emit_p, fn_name, blk_name, src, xa_air_v_push_err(
                errs,
                fn_name,
                blk_name,
                src,
                ("Value " + (str(dname) + " carries young fact but is not provably young"))
            ))
        else:
            return xa_air_v_check_young_dsts(tail(dsts), opstr, args, valtbl, inst_facts, yset, emit_p, fn_name, blk_name, src, errs)

# Recomputes provably young values through a block, killing at safepoints/arenas and birthing on small l.alloc.
def xa_air_v_step_young_insts(insts, i, n, yset, valtbl, hptrs, fn_map, priv_p, emit_p, fn_name, blk_name, errs):
    if (i >= n):
        return cons(yset, errs)
    else:
        inst = xa_air_v_inst_at(insts, i)
        op = xa_air_inst_op(inst)
        opstr = str(op)
        args = xa_air_inst_args(inst)
        dsts = xa_air_inst_dsts(inst)
        ifacts = xa_air_inst_facts(inst)
        src = xa_air_inst_src(inst)
        flags = xa_air_v_op_flags(xa_air_op_info(op))
        e1 = (
            errs
            if al_truthy(priv_p)
            else xa_air_v_check_wb_inst(inst, valtbl, hptrs, yset, emit_p, fn_name, blk_name, errs)
        )
        kills_y = al_or(
            xa_air_v_safepoint_op_p(inst, opstr, flags, fn_map, priv_p),
            lambda: (
                al_bool((not al_num_eq((flags & 96), 0))) or
                (al_equal(opstr, "h.arena.enter") or al_equal(opstr, "h.arena.exit"))
            )
        )
        y1 = ({} if al_truthy(kills_y) else yset)
        y2 = ((
            (
                lambda sz:
                    (
                        xa_sb_put(xa_air_v_dst_name(head(dsts)), True, y1)
                        if ((sz > 0) and (sz <= xa_air_young_max()) and al_num_eq((sz % 8), 0))
                        else y1
                    )
            )(xa_air_v_op_arg1(head(args)))
            if (pairp(dsts) and pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-i")))
            else y1
        ) if (al_equal(opstr, "l.alloc") or al_equal(opstr, "l.alloc.fill")) else ((
            xa_sb_put(xa_air_v_dst_name(head(dsts)), True, y1)
            if (pairp(dsts) and
                pairp(args) and
                al_eq(xa_air_v_op_tag(head(args)), sym("var")) and
                al_truthy(xa_sb_has_p(xa_air_v_op_arg1(head(args)), y1)))
            else y1
        ) if al_equal(opstr, "l.tag") else xa_air_v_set_del_dsts(dsts, y1)))
        e2 = xa_air_v_check_young_dsts(dsts, opstr, args, valtbl, ifacts, y2, emit_p, fn_name, blk_name, src, e1)
        return xa_air_v_step_young_insts(insts, al_wrap((i + 1)), n, y2, valtbl, hptrs, fn_map, priv_p, emit_p, fn_name, blk_name, e2)

# Propagates provably young membership from CFG edge arguments to successor block parameters.
def xa_air_v_young_edge_params(arg_ops, params, yout, m):
    if ((arg_ops is None) or (params is None)):
        return m
    else:
        aop = head(arg_ops)
        pname = xa_air_v_param_name(head(params))
        if (al_eq(xa_air_v_op_tag(aop), sym("var")) and
            al_truthy(xa_sb_has_p(xa_air_v_op_arg1(aop), yout))):
            return xa_air_v_young_edge_params(tail(arg_ops), tail(params), yout, xa_sb_put(pname, True, m))
        else:
            return xa_air_v_young_edge_params(tail(arg_ops), tail(params), yout, m)

# Computes the must-be-young set at block entry by intersecting incoming edges (emptying on handler edges).
def xa_air_v_young_meet_in(in_edges, bparams, yout_m, ordered_vars, acc, has_any):
    if (in_edges is None):
        if al_truthy(has_any):
            return acc
        else:
            return {}
    else:
        ed = head(in_edges)
        pred = head(ed)
        arg_ops = nth(1, ed)
        handler_p = nth(2, ed)
        ph = xa_sb_get(pred, yout_m)
        if (ph is None):
            return xa_air_v_young_meet_in(tail(in_edges), bparams, yout_m, ordered_vars, acc, has_any)
        elif al_truthy(handler_p):
            return {}
        else:
            py = tail(ph)
            clean_py = xa_air_v_set_del_params(bparams, py)
            edge_y = xa_air_v_young_edge_params(arg_ops, bparams, py, clean_py)
            if (has_any is None):
                return xa_air_v_young_meet_in(tail(in_edges), bparams, yout_m, ordered_vars, edge_y, True)
            else:
                return xa_air_v_young_meet_in(tail(in_edges), bparams, yout_m, ordered_vars, xa_air_v_set_inter(acc, edge_y, ordered_vars), True)

# Tests whether a block's instruction sequence contains any non-tail call instruction.
def xa_air_v_blk_has_catch_call_p(insts, i, n):
    if (i >= n):
        return None
    else:
        opstr = str(xa_air_inst_op(xa_air_v_inst_at(insts, i)))
        if al_truthy(xa_air_v_any_call_op_p(opstr)):
            return True
        else:
            return xa_air_v_blk_has_catch_call_p(insts, al_wrap((i + 1)), n)

# Forward must-analysis worklist computing provably young entry and exit sets across reachable blocks.
def xa_air_v_young_df_loop(wl, in_wl, blocks, succs_m, in_edges_m, yin_m, yout_m, valtbl, hptrs, fn_map, priv_p, ordered_vars):
    if (wl is None):
        return cons(yin_m, yout_m)
    else:
        b = head(wl)
        rem_wl = tail(wl)
        rem_iwl = xa_air_v_set_del(b, in_wl)
        blk = xa_air_v_blk_at(blocks, b)
        bparams = xa_air_blk_params(blk)
        new_yin = (
            {}
            if al_num_eq(b, 0)
            else (
                lambda ies:
                    xa_air_v_young_meet_in(ies, bparams, yout_m, ordered_vars, None, None)
            )(xa_sb_get_val(b, in_edges_m))
        )
        old_yin_h = xa_sb_get(b, yin_m)
        old_yout_h = xa_sb_get(b, yout_m)
        need_run = (
            al_bool((old_yout_h is None)) or
            (
                al_bool((old_yin_h is None)) or
                al_bool((not al_truthy(xa_air_v_set_eq_p(tail(old_yin_h), new_yin, ordered_vars))))
            )
        )
        if (need_run is None):
            return xa_air_v_young_df_loop(rem_wl, rem_iwl, blocks, succs_m, in_edges_m, yin_m, yout_m, valtbl, hptrs, fn_map, priv_p, ordered_vars)
        else:
            insts = xa_air_blk_insts(blk)
            sres = xa_air_v_step_young_insts(insts, 0, xa_air_v_ninsts(insts), new_yin, valtbl, hptrs, fn_map, priv_p, None, None, None, None)
            new_yout = head(sres)
            succs = xa_sb_get_val(b, succs_m)
            wp = (
                xa_air_v_wl_push_list(succs, rem_wl, rem_iwl)
                if ((old_yout_h is None) or
                    (not al_truthy(xa_air_v_set_eq_p(tail(old_yout_h), new_yout, ordered_vars))))
                else cons(rem_wl, rem_iwl)
            )
            return xa_air_v_young_df_loop(head(wp), tail(wp), blocks, succs_m, in_edges_m, xa_sb_put(b, new_yin, yin_m), xa_sb_put(b, new_yout, yout_m), valtbl, hptrs, fn_map, priv_p, ordered_vars)

# Rejects block parameters carrying a young fact that does not hold on all incoming paths.
def xa_air_v_check_young_blk_params(params, yin, valtbl, fn_name, blk_name, errs):
    if (params is None):
        return errs
    else:
        p = head(params)
        nm = xa_air_v_param_name(p)
        pfacts = xa_air_v_param_facts(p)
        vfacts = xa_air_v_val_facts(nm, valtbl)
        has_y = al_or(xa_air_v_has_fact_p(pfacts, "young"), lambda: xa_air_v_has_fact_p(vfacts, "young"))
        if (al_truthy(has_y) and (not al_truthy(xa_sb_has_p(nm, yin)))):
            return xa_air_v_check_young_blk_params(tail(params), yin, valtbl, fn_name, blk_name, xa_air_v_push_err(
                errs,
                fn_name,
                blk_name,
                None,
                ("Parameter " + (str(nm) + " carries young fact but is not provably young on all paths"))
            ))
        else:
            return xa_air_v_check_young_blk_params(tail(params), yin, valtbl, fn_name, blk_name, errs)

# Emits young-fact and write-barrier violations across all blocks using converged young entry sets.
def xa_air_v_young_emit_blks(blocks, b, nb, rpo_num, yin_m, valtbl, hptrs, fn_map, priv_p, fn_name, errs):
    if (b >= nb):
        return errs
    else:
        blk = xa_air_v_blk_at(blocks, b)
        bname = xa_air_blk_name(blk)
        yin = (
            {}
            if (not al_truthy(xa_sb_has_p(b, rpo_num)))
            else (lambda h: ({} if (h is None) else tail(h)))(xa_sb_get(b, yin_m))
        )
        e1 = xa_air_v_check_young_blk_params(xa_air_blk_params(blk), yin, valtbl, fn_name, bname, errs)
        insts = xa_air_blk_insts(blk)
        sres = xa_air_v_step_young_insts(insts, 0, xa_air_v_ninsts(insts), yin, valtbl, hptrs, fn_map, priv_p, True, fn_name, bname, e1)
        return xa_air_v_young_emit_blks(blocks, al_wrap((b + 1)), nb, rpo_num, yin_m, valtbl, hptrs, fn_map, priv_p, fn_name, tail(sres))

# Runs the young recomputation dataflow pass and checks young facts and write-barrier invariants.
def xa_air_v_check_young_and_wb(fn, rpo, rpo_num, succs_m, in_edges_m, hptrs, fn_map, priv_p, ordered_vars, errs):
    blocks = xa_air_fn_blocks(fn)
    nb = xa_air_v_nblks(blocks)
    valtbl = xa_air_fn_valtbl(fn)
    fn_name = xa_air_fn_name(fn)
    winit = xa_air_v_wl_init_loop(rpo, None, {})
    dfres = xa_air_v_young_df_loop(head(winit), tail(winit), blocks, succs_m, in_edges_m, {}, {}, valtbl, hptrs, fn_map, priv_p, ordered_vars)
    return xa_air_v_young_emit_blks(blocks, 0, nb, rpo_num, head(dfres), valtbl, hptrs, fn_map, priv_p, fn_name, errs)

# Reports Rule P1 violations when an instruction or terminator reads a raw ptr poisoned by a safepoint.
def xa_air_v_check_p1_vars(vars, poisoned, emit_p, fn_name, blk_name, src, errs):
    if ((emit_p is None) or (vars is None)):
        return errs
    else:
        vn = head(vars)
        if (not al_truthy(xa_sb_has_p(vn, poisoned))):
            return xa_air_v_check_p1_vars(tail(vars), poisoned, emit_p, fn_name, blk_name, src, errs)
        else:
            return xa_air_v_check_p1_vars(tail(vars), poisoned, emit_p, fn_name, blk_name, src, xa_air_v_push_err(
                errs,
                fn_name,
                blk_name,
                src,
                ("Rule P1 violation: ptr " + (str(vn) + " used after a safepoint"))
            ))

# Reports Rule P1 violations when a live heap ptr is passed to a safepointing external or closure call.
def xa_air_v_check_p1_call_ptrs(vars, defd, emit_p, opstr, fn_name, blk_name, src, errs):
    if ((emit_p is None) or (vars is None)):
        return errs
    else:
        vn = head(vars)
        if (not al_truthy(xa_sb_has_p(vn, defd))):
            return xa_air_v_check_p1_call_ptrs(tail(vars), defd, emit_p, opstr, fn_name, blk_name, src, errs)
        else:
            return xa_air_v_check_p1_call_ptrs(tail(vars), defd, emit_p, opstr, fn_name, blk_name, src, xa_air_v_push_err(
                errs,
                fn_name,
                blk_name,
                src,
                xa_cat4("Rule P1 violation: live heap ptr ", str(vn), " passed to safepointing ", opstr)
            ))

# Marks all currently live ptr variables in defd as poisoned upon crossing a GC safepoint.
def xa_air_v_poison_all(keys, defd, poisoned):
    if (keys is None):
        return poisoned
    else:
        k = head(keys)
        if (not al_truthy(xa_sb_has_p(k, defd))):
            return xa_air_v_poison_all(tail(keys), defd, poisoned)
        else:
            return xa_air_v_poison_all(tail(keys), defd, xa_sb_put(k, True, poisoned))

# Records newly defined ptr-typed instruction destinations into the live defd set.
def xa_air_v_add_ptr_dsts(dsts, defd):
    if (dsts is None):
        return defd
    else:
        d = head(dsts)
        nd = (
            xa_sb_put(xa_air_v_dst_name(d), True, defd)
            if al_truthy(xa_air_v_type_is_p(xa_air_v_dst_type(d), "ptr"))
            else defd
        )
        return xa_air_v_add_ptr_dsts(tail(dsts), nd)

# Propagates safepoint poisoning to ptr destinations derived from already-poisoned operands.
def xa_air_v_poison_ptr_dsts(dsts, poisoned):
    if (dsts is None):
        return poisoned
    else:
        d = head(dsts)
        np = (
            xa_sb_put(xa_air_v_dst_name(d), True, poisoned)
            if al_truthy(xa_air_v_type_is_p(xa_air_v_dst_type(d), "ptr"))
            else poisoned
        )
        return xa_air_v_poison_ptr_dsts(tail(dsts), np)

# Rule P1 pseudo-root standing for every memory word that may hold a stored raw ptr: a safepoint poisons it like a
# live SSA ptr, and a ptr reloaded from memory afterwards inherits that poison ("(mem)" is never an AIR SSA name).
def xa_air_v_p1_mem_key():
    return "(mem)"

# True when a store or atomic writes a live SSA ptr (a member of `defd`) into memory.
def xa_air_v_p1_stores_ptr_p(opstr, args, defd):
    return (
        (
            lambda v:
                (xa_sb_has_p(xa_air_v_op_arg1(v), defd) if al_eq(xa_air_v_op_tag(v), sym("var")) else None)
        )(xa_air_v_last_arg(args))
        if al_truthy(xa_air_v_ptr_mem_store_op_p(opstr))
        else None
    )

# True iff every block in vector `blks[i..n)` already holds vector-form instructions.
# local
def xa_air_v_p1_blks_vec_p(blks, i: int, n: int) -> bool:
    if (i >= n):
        return True
    elif (not vecp(xa_air_blk_insts(al_vec_ref(blks, i)))):
        return None
    else:
        return xa_air_v_p1_blks_vec_p(blks, al_wrap((i + 1)), n)

# Normalizes list-form blocks and per-block instruction lists into flat vectors for dense P1 checking.
# local
def xa_air_v_p1_norm(src, i: int, n: int, acc) -> list[Any]:
    if al_truthy((al_bool((i >= n)) if vecp(src) else al_bool((src is None)))):
        return xa_air_list_to_vec(reverse(acc))
    else:
        blk = (al_vec_ref(src, i) if vecp(src) else head(src))
        is_ = xa_air_blk_insts(blk)
        nb = (
            blk
            if vecp(is_)
            else xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                xa_air_list_to_vec(is_),
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            )
        )
        return xa_air_v_p1_norm((src if vecp(src) else tail(src)), al_wrap((i + 1)), n, cons(nb, acc))

# Runs Rule P1 verification on `fn` using dense bitsets (normalizing list-form AIR fixtures once if needed).
def xa_air_v_p1_run(fn, rpo_num, rstack_m, fn_map, priv_p, errs):
    raw = xa_air_fn_blocks(fn)
    blocks = ((
        raw
        if al_truthy(xa_air_v_p1_blks_vec_p(raw, 0, al_len(raw)))
        else xa_air_v_p1_norm(raw, 0, al_len(raw), None)
    ) if vecp(raw) else ([] if (raw is None) else xa_air_v_p1_norm(raw, 0, 0, None)))
    nb = al_len(blocks)
    valtbl = xa_air_fn_valtbl(fn)
    if (nb <= 0):
        return errs
    else:
        c1 = xa_air_v_p1_col_all(
            xa_air_fn_params(fn),
            blocks,
            0,
            nb,
            None,
            None,
            0,
            None,
            0,
            None,
            valtbl,
            {},
            1,
            None
        )
        if (not al_truthy(nth(2, c1))):
            return errs
        else:
            pmap = nth(0, c1)
            nbits = nth(1, c1)
            nw = al_wrap((al_wrap((al_wrap((nbits - 1)) // 58)) + 1))
            zbs = (0 if al_num_eq(nw, 1) else ([0] * nw))
            b0d0 = xa_air_v_p1_bs_seed(xa_air_fn_params(fn), valtbl, pmap, zbs, nw)
            b0d = xa_air_v_p1_bs_seed(xa_air_blk_params(blocks[0]), valtbl, pmap, b0d0, nw)
            ctx = [pmap, nw, zbs, blocks, xa_air_fn_blkidx(fn), fn_map, priv_p, rstack_m, xa_air_fn_name(fn)]
            df = xa_air_v_p1_bs_df(
                [0],
                ctx,
                vec_set(xa_air_mk_vec_fill(nb, zbs), 0, b0d),
                xa_air_mk_vec_fill(nb, zbs),
                i64_vec_set(([0] * nb), 0, 1),
                i64_vec_set(([0] * nb), 0, 1)
            )
            return xa_air_v_p1_bs_emit(blocks, 0, nb, rpo_num, nth(0, df), nth(1, df), nth(2, df), ctx, errs)

# Transfers live and poisoned ptr status from CFG edge arguments to successor block parameters.
def xa_air_v_p1_edge_params(arg_ops, params, dout, pout, dacc, pacc):
    if ((arg_ops is None) or (params is None)):
        return cons(dacc, pacc)
    else:
        aop = head(arg_ops)
        pname = xa_air_v_param_name(head(params))
        if al_eq(xa_air_v_op_tag(aop), sym("var")):
            anm = xa_air_v_op_arg1(aop)
            d2 = (dacc if (not al_truthy(xa_sb_has_p(anm, dout))) else xa_sb_put(pname, True, dacc))
            p2 = (pacc if (not al_truthy(xa_sb_has_p(anm, pout))) else xa_sb_put(pname, True, pacc))
            return xa_air_v_p1_edge_params(tail(arg_ops), tail(params), dout, pout, d2, p2)
        else:
            return xa_air_v_p1_edge_params(tail(arg_ops), tail(params), dout, pout, dacc, pacc)

# Propagates Rule P1 defd and poisoned sets along outgoing CFG edges, enqueuing successors on growth.
def xa_air_v_p1_prop_edges(edges, dout, pout, blocks, din_m, pin_m, wl, in_wl, ordered_vars):
    if (edges is None):
        return [din_m, pin_m, wl, in_wl]
    else:
        ed = head(edges)
        tb = head(ed)
        arg_ops = nth(1, ed)
        tblk = xa_air_v_blk_at(blocks, tb)
        tparams = xa_air_blk_params(tblk)
        dclean = xa_air_v_set_del_params(tparams, dout)
        pclean = xa_air_v_set_del_params(tparams, pout)
        ep = xa_air_v_p1_edge_params(arg_ops, tparams, dout, pout, dclean, pclean)
        edge_d = head(ep)
        edge_p = tail(ep)
        old_dh = xa_sb_get(tb, din_m)
        old_ph = xa_sb_get(tb, pin_m)
        seen_p = al_bool((not (old_dh is None)))
        new_d = (edge_d if (seen_p is None) else xa_air_v_set_union(tail(old_dh), edge_d, ordered_vars))
        new_p = (edge_p if (seen_p is None) else xa_air_v_set_union(tail(old_ph), edge_p, ordered_vars))
        changed = (
            True
            if (seen_p is None)
            else al_or(
                xa_air_v_set_grew_p(tail(old_dh), new_d),
                lambda: xa_air_v_set_grew_p(tail(old_ph), new_p)
            )
        )
        wp = (xa_air_v_wl_push(tb, wl, in_wl) if al_truthy(changed) else cons(wl, in_wl))
        return xa_air_v_p1_prop_edges(tail(edges), dout, pout, blocks, xa_sb_put(tb, new_d, din_m), xa_sb_put(tb, new_p, pin_m), head(wp), tail(wp), ordered_vars)

# Propagates mid-block catch/call Rule P1 states (with live ptrs poisoned) to handler targets.
def xa_air_v_p1_prop_handlers(hstates, blkidx, blocks, din_m, pin_m, wl, in_wl, ordered_vars):
    if (hstates is None):
        return [din_m, pin_m, wl, in_wl]
    else:
        hs = head(hstates)
        raw = head(hs)
        hedges = (
            raw
            if (pairp(raw) and pairp(head(raw)) and numberp(head(head(raw))))
            else xa_air_v_inst_handler_edges_args(raw, blkidx, None)
        )
        res = xa_air_v_p1_prop_edges(hedges, nth(1, hs), nth(2, hs), blocks, din_m, pin_m, wl, in_wl, ordered_vars)
        return xa_air_v_p1_prop_handlers(tail(hstates), blkidx, blocks, head(res), nth(1, res), nth(2, res), nth(3, res), ordered_vars)

# Determines whether a tailcall terminator may trigger GC, honoring callee effects and privileged nogc.
def xa_air_v_tailcall_safepoint_p(term, fn_map, priv_p):
    opstr = str(xa_air_term_op(term))
    args = xa_air_term_args(term)
    attrs = xa_air_term_attrs(term)
    if (al_equal(opstr, "tailcall") or al_equal(opstr, "tailcall.u")):
        cname = xa_air_v_callee_name(args)
        if (cname is None):
            return True
        else:
            callee = xa_sb_get_val(cname, fn_map)
            if (callee is None):
                return True
            else:
                ceff = xa_air_fn_effects(callee)
                if (ceff is None):
                    return None
                else:
                    return al_bool((not al_num_eq((ceff & 28), 0)))
    elif al_equal(opstr, "tailcall.clo"):
        return True
    elif al_equal(opstr, "tailcall.rt"):
        ng = xa_air_v_get_attr(attrs, "nogc")
        aeres = xa_air_v_attr_eff_mask(attrs, 0, None)
        if (al_truthy(priv_p) and
            (not (ng is None)) and
            (not (tail(ng) is None)) and
            al_num_eq((tail(aeres) & 28), 0)):
            return None
        else:
            return True
    else:
        return None

# Maps a numeric heap header kind byte (8, 16, 24, 32, 48, or default) to its 3-bit runtime pointer tag.
def xa_air_v_hdr_kind_tag(kind):
    if al_num_eq(kind, 8):
        return 1
    elif al_num_eq(kind, 16):
        return 2
    elif al_num_eq(kind, 24):
        return 3
    elif al_num_eq(kind, 32):
        return 4
    elif al_num_eq(kind, 48):
        return 6
    else:
        return 5

# Validates that an allocation header's low kind byte matches a defined heap object kind.
def xa_air_v_hdr_kind_valid_p(kind):
    return (
        al_bool(al_num_eq(kind, 8)) or
        (
            al_bool(al_num_eq(kind, 16)) or
            (
                al_bool(al_num_eq(kind, 24)) or
                (
                    al_bool(al_num_eq(kind, 32)) or
                    (
                        al_bool(al_num_eq(kind, 40)) or
                        (
                            al_bool(al_num_eq(kind, 48)) or
                            (
                                al_bool(al_num_eq(kind, 56)) or
                                (
                                    al_bool(al_num_eq(kind, 72)) or
                                    (
                                        al_bool(al_num_eq(kind, 88)) or
                                        (
                                            al_bool(al_num_eq(kind, 104)) or
                                            (
                                                al_bool(al_num_eq(kind, 120)) or
                                                (
                                                    al_bool(al_num_eq(kind, 136)) or
                                                    (
                                                        al_bool(al_num_eq(kind, 152)) or
                                                        (
                                                            al_bool(al_num_eq(kind, 168)) or
                                                            (
                                                                al_bool(al_num_eq(kind, 176)) or
                                                                (
                                                                    al_bool(al_num_eq(kind, 184)) or
                                                                    (
                                                                        al_bool(al_num_eq(kind, 200)) or
                                                                        (
                                                                            al_bool(al_num_eq(kind, 216)) or
                                                                            (
                                                                                al_bool(al_num_eq(kind, 208)) or
                                                                                (al_bool(al_num_eq(kind, 232)) or al_bool(al_num_eq(kind, 248)))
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

# Identifies heap object header kinds that contain at least one GC-traced `val` field.
def xa_air_v_hdr_kind_has_val_p(kind):
    return (
        al_bool(al_num_eq(kind, 8)) or
        (
            al_bool(al_num_eq(kind, 24)) or
            (
                al_bool(al_num_eq(kind, 32)) or
                (
                    al_bool(al_num_eq(kind, 40)) or
                    (
                        al_bool(al_num_eq(kind, 104)) or
                        (
                            al_bool(al_num_eq(kind, 120)) or
                            (
                                al_bool(al_num_eq(kind, 152)) or
                                (
                                    al_bool(al_num_eq(kind, 168)) or
                                    (
                                        al_bool(al_num_eq(kind, 176)) or
                                        (al_bool(al_num_eq(kind, 200)) or al_bool(al_num_eq(kind, 232)))
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# Validates that an allocation byte size satisfies the exact or minimum size rule for a heap header kind.
def xa_air_v_hdr_kind_size_ok_p(kind, sz):
    if al_num_eq(kind, 8):
        return al_bool(al_num_eq(sz, 24))
    elif (al_num_eq(kind, 40) or al_num_eq(kind, 72) or al_num_eq(kind, 216)):
        return al_bool(al_num_eq(sz, 16))
    elif (al_num_eq(kind, 168) or al_num_eq(kind, 176)):
        return al_bool(al_num_eq(sz, 24))
    elif (al_num_eq(kind, 24) or al_num_eq(kind, 200)):
        return al_bool(al_num_eq(sz, 32))
    elif al_num_eq(kind, 48):
        return al_bool((sz >= 24))
    elif al_num_eq(kind, 32):
        return al_bool((sz >= 40))
    elif al_num_eq(kind, 208):
        return al_bool((sz >= 56))
    elif (al_num_eq(kind, 16) or
        al_num_eq(kind, 56) or
        al_num_eq(kind, 88) or
        al_num_eq(kind, 104) or
        al_num_eq(kind, 120) or
        al_num_eq(kind, 136) or
        al_num_eq(kind, 152) or
        al_num_eq(kind, 184) or
        al_num_eq(kind, 232) or
        al_num_eq(kind, 248)):
        return al_bool((sz >= 16))
    else:
        return None

# Identifies internal runtime header kinds whose allocation is restricted to privileged modules.
def xa_air_v_hdr_kind_priv_alloc_p(kind):
    return (
        al_bool(al_num_eq(kind, 24)) or
        (
            al_bool(al_num_eq(kind, 32)) or
            (
                al_bool(al_num_eq(kind, 168)) or
                (
                    al_bool(al_num_eq(kind, 176)) or
                    (
                        al_bool(al_num_eq(kind, 200)) or
                        (al_bool(al_num_eq(kind, 208)) or al_bool(al_num_eq(kind, 232)))
                    )
                )
            )
        )
    )

# Identifies header kinds with non-`val` payload fields that cannot be initialized solely via `l.alloc.fill`.
def xa_air_v_hdr_kind_no_fill_p(kind):
    return al_or(
        xa_air_v_hdr_kind_priv_alloc_p(kind),
        lambda: (al_bool(al_num_eq(kind, 120)) or al_bool(al_num_eq(kind, 152)))
    )

# Checks whether a byte range `[off, off + width)` overlaps any GC-traced `val` field for a header kind and size.
def xa_air_v_hdr_range_hits_val_p(kind, hsz, off, width):
    end = (off + width)
    if al_num_eq(kind, 8):
        return (al_bool((off < 24)) and al_bool((end > 8)))
    elif (al_num_eq(kind, 24) or
        al_num_eq(kind, 40) or
        al_num_eq(kind, 120) or
        al_num_eq(kind, 152) or
        al_num_eq(kind, 176) or
        al_num_eq(kind, 200)):
        return (al_bool((off < 16)) and al_bool((end > 8)))
    elif al_num_eq(kind, 168):
        return (al_bool((off < 24)) and al_bool((end > 16)))
    elif al_num_eq(kind, 32):
        return (al_bool((off < hsz)) and al_bool((end > 32)))
    elif (al_num_eq(kind, 104) or al_num_eq(kind, 232)):
        return (al_bool((off < hsz)) and al_bool((end > 16)))
    else:
        return None

# Extracts the destination base-pointer operand from bulk, indexed, vector, or atomic write ops, or nil.
def xa_air_v_write_base_op(opstr, args):
    if (al_equal(opstr, "l.memset") or al_equal(opstr, "l.memcpy")):
        if pairp(args):
            return head(args)
        else:
            return None
    elif (al_equal(opstr, "l.storex") or
        al_equal(opstr, "v.store") or
        al_equal(opstr, "l.cas") or
        al_equal(opstr, "l.xadd") or
        al_equal(opstr, "l.xchg")):
        rem = (tail(args) if (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type"))) else args)
        if pairp(rem):
            return head(rem)
        else:
            return None
    else:
        return None

# Generates an 8-byte-stepped list of field byte offsets up to a size limit for init checking.
def xa_air_v_seq_offs(off, lim, acc):
    if (off >= lim):
        return reverse(acc)
    else:
        return xa_air_v_seq_offs(al_wrap((off + 8)), lim, cons(off, acc))

# Computes required val field offsets to initialize before l.tag (or fill-only for large variable objects).
def xa_air_v_req_init_offsets(hdr):
    if ((hdr is None) or (not numberp(hdr)) or (hdr < 0) or (not al_num_eq((hdr % 8), 0))):
        return None
    else:
        kind = (hdr % 256)
        sz = al_div((hdr - (hdr % 256)), 256)
        if al_num_eq(kind, 8):
            return [8, 16]
        elif al_num_eq(kind, 24):
            return [8]
        elif al_num_eq(kind, 40):
            return [8]
        elif al_num_eq(kind, 120):
            return [8]
        elif al_num_eq(kind, 152):
            return [8]
        elif al_num_eq(kind, 168):
            return [16]
        elif al_num_eq(kind, 176):
            return [8]
        elif al_num_eq(kind, 200):
            return [8]
        elif al_num_eq(kind, 32):
            if (sz > 4096):
                return [sym("fill-only")]
            elif (sz >= 40):
                return xa_air_v_seq_offs(32, sz, None)
            else:
                return None
        elif (al_num_eq(kind, 104) or al_num_eq(kind, 232)):
            if (sz > 4096):
                return [sym("fill-only")]
            elif (sz >= 24):
                return xa_air_v_seq_offs(16, sz, None)
            else:
                return None
        else:
            return None

# Verifies that every required val field offset of an l.alloc pointer was initialized before l.tag.
def xa_air_v_check_req_offs(req, wmap, any_p, pname, fn_name, blk_name, src, errs):
    if (al_truthy(any_p) or (req is None)):
        return errs
    elif al_eq(head(req), sym("fill-only")):
        return xa_air_v_push_err(
            errs,
            fn_name,
            blk_name,
            src,
            ("Large variable-size val allocation " + (str(pname) + " requires l.alloc.fill before l.tag"))
        )
    else:
        off = head(req)
        if (not al_truthy(xa_sb_has_p(off, wmap))):
            return xa_air_v_check_req_offs(tail(req), wmap, any_p, pname, fn_name, blk_name, src, xa_air_v_push_err(
                errs,
                fn_name,
                blk_name,
                src,
                xa_cat4(
                    "l.alloc ptr ",
                    str(pname),
                    " missing val l.store init at offset ",
                    xa_cat3(str(off), " before l.tag", "")
                )
            ))
        else:
            return xa_air_v_check_req_offs(tail(req), wmap, any_p, pname, fn_name, blk_name, src, errs)

# Emits diagnostics for any l.alloc pointers left untagged at a safepoint, catch edge, or exit.
def xa_air_v_emit_untagged_errs(keys, untagged, msg_sfx, fn_name, blk_name, src, errs):
    if (keys is None):
        return errs
    else:
        k = head(keys)
        if (not al_truthy(xa_sb_has_p(k, untagged))):
            return xa_air_v_emit_untagged_errs(tail(keys), untagged, msg_sfx, fn_name, blk_name, src, errs)
        else:
            return xa_air_v_emit_untagged_errs(tail(keys), untagged, msg_sfx, fn_name, blk_name, src, xa_air_v_push_err(errs, fn_name, blk_name, src, xa_cat3("l.alloc result ", str(k), msg_sfx)))

# Validates constant l.alloc/l.alloc.fill size alignment, header kind validity, and header/size agreement.
def xa_air_v_check_alloc_imm_args(opstr, args, valtbl, data_map, priv_p, fn_name, blk_name, src, errs):
    a0 = (nth(0, args) if pairp(args) else None)
    a1 = (nth(1, args) if (pairp(args) and pairp(tail(args))) else None)
    a2 = (nth(2, args) if (pairp(args) and pairp(tail(args)) and pairp(tail(tail(args)))) else None)
    is_fill = al_equal(opstr, "l.alloc.fill")
    fill_val_p = (xa_air_v_op_is_val_p(a2, valtbl, data_map) if al_truthy(is_fill) else None)
    has_sz = al_eq(xa_air_v_op_tag(a0), sym("imm-i"))
    sz = (xa_air_v_op_arg1(a0) if al_truthy(has_sz) else None)
    e1 = (
        xa_air_v_push_err(
            errs,
            fn_name,
            blk_name,
            src,
            (opstr + " constant size must be >= 8 and 8-byte aligned")
        )
        if (al_truthy(has_sz) and ((sz < 8) or (not al_num_eq((sz % 8), 0))))
        else errs
    )
    has_hdr = al_eq(xa_air_v_op_tag(a1), sym("imm-i"))
    hdr = (xa_air_v_op_arg1(a1) if al_truthy(has_hdr) else None)
    if (has_hdr is None):
        if (priv_p is None):
            return xa_air_v_push_err(
                e1,
                fn_name,
                blk_name,
                src,
                (opstr + " requires constant header in unprivileged mode")
            )
        else:
            return e1
    elif ((hdr < 0) or (not al_num_eq((hdr % 8), 0))):
        return xa_air_v_push_err(
            e1,
            fn_name,
            blk_name,
            src,
            (opstr + " constant header must be >= 0 and multiple of 8")
        )
    else:
        kind = (hdr % 256)
        hsz = al_div((hdr - kind), 256)
        ea = (
            e1
            if al_truthy(xa_air_v_hdr_kind_valid_p(kind))
            else xa_air_v_push_err(e1, fn_name, blk_name, src, (opstr + (" unknown header kind " + str(kind))))
        )
        ea2 = (
            xa_air_v_push_err(
                ea,
                fn_name,
                blk_name,
                src,
                xa_cat4(opstr, " header kind ", str(kind), (" invalid size " + str(hsz)))
            )
            if (al_truthy(xa_air_v_hdr_kind_valid_p(kind)) and
                (not al_truthy(xa_air_v_hdr_kind_size_ok_p(kind, hsz))))
            else ea
        )
        eb = (xa_air_v_push_err(
            ea2,
            fn_name,
            blk_name,
            src,
            xa_cat4(opstr, " header size ", str(hsz), (" does not match alloc size " + str(sz)))
        ) if (al_truthy(has_sz) and (not al_num_eq(hsz, sz))) else (xa_air_v_push_err(
            ea2,
            fn_name,
            blk_name,
            src,
            (opstr + " with constant header requires matching constant size")
        ) if ((has_sz is None) and (priv_p is None)) else ea2))
        ec = (xa_air_v_push_err(
            eb,
            fn_name,
            blk_name,
            src,
            xa_cat4(opstr, " on header kind ", str(kind), " requires privileged module")
        ) if ((priv_p is None) and al_truthy(xa_air_v_hdr_kind_priv_alloc_p(kind))) else (xa_air_v_push_err(
            eb,
            fn_name,
            blk_name,
            src,
            ("l.alloc.fill not allowed on mixed-layout header kind " + str(kind))
        ) if ((priv_p is None) and al_truthy(is_fill) and al_truthy(xa_air_v_hdr_kind_no_fill_p(kind))) else eb))
        if (al_truthy(is_fill) and
            (not al_truthy(fill_val_p)) and
            (al_truthy(xa_air_v_hdr_kind_has_val_p(kind)) or (not (xa_air_v_req_init_offsets(hdr) is None)))):
            return xa_air_v_push_err(
                ec,
                fn_name,
                blk_name,
                src,
                ("l.alloc.fill on GC-scanned header kind " + (str(kind) + " requires tagged val fill operand"))
            )
        elif ((priv_p is None) and
            al_truthy(is_fill) and
            al_truthy(fill_val_p) and
            (not al_truthy(xa_air_v_hdr_kind_has_val_p(kind)))):
            return xa_air_v_push_err(
                ec,
                fn_name,
                blk_name,
                src,
                ("l.alloc.fill with tagged val fill not allowed on raw header kind " + str(kind))
            )
        else:
            return ec

# Validates writes to an untagged unprivileged allocation before `l.tag`, blocking header/OOB/raw-into-val stores.
def xa_air_v_check_untagged_store(opstr, args, st, valtbl, data_map, priv_p, fn_name, blk_name, src, emit_p, errs):
    mops = xa_air_v_mem_operands(args)
    mty = nth(0, mops)
    off_op = nth(2, mops)
    val_op = nth(3, mops)
    vty = xa_air_v_op_type(val_op, valtbl)
    val_store_ok = (
        xa_air_v_op_is_val_p(val_op, valtbl, data_map)
        if al_truthy((
            True
            if al_equal(opstr, "l.store.wb")
            else (True if (mty is None) else xa_air_v_type_is_p(mty, "val"))
        ))
        else None
    )
    hdr = head(st)
    wmap = nth(1, st)
    pref = nth(2, st)
    has_hdr = (numberp(hdr) and (al_bool((hdr >= 0)) and al_bool(al_num_eq((hdr % 8), 0))))
    kind = ((hdr % 256) if al_truthy(has_hdr) else -1)
    hsz = (al_div((hdr - kind), 256) if al_truthy(has_hdr) else 0)
    tb = (xa_air_type_bytes(mty) if (not (mty is None)) else (xa_air_type_bytes(vty) if (not (vty is None)) else 8))
    sw = (tb if (tb > 0) else 8)
    if (not al_eq(xa_air_v_op_tag(off_op), sym("imm-i"))):
        e1 = (
            xa_air_v_push_err(
                errs,
                fn_name,
                blk_name,
                src,
                (opstr + " to untagged l.alloc ptr requires constant offset")
            )
            if (al_truthy(emit_p) and (priv_p is None))
            else errs
        )
        return cons(st, e1)
    else:
        off = xa_air_v_op_arg1(off_op)
        if ((priv_p is None) and al_truthy(has_hdr) and ((off < 8) or ((off + sw) > hsz))):
            e1 = (
                xa_air_v_push_err(
                    errs,
                    fn_name,
                    blk_name,
                    src,
                    xa_cat4(opstr, " to untagged l.alloc ptr offset ", str(off), " out of payload bounds")
                )
                if al_truthy(emit_p)
                else errs
            )
            return cons(st, e1)
        elif (al_truthy(has_hdr) and al_truthy(xa_air_v_hdr_range_hits_val_p(kind, hsz, off, sw))):
            if (al_truthy(val_store_ok) and al_num_eq(sw, 8) and al_num_eq((off % 8), 0)):
                return cons([hdr, xa_sb_put(off, True, wmap), pref], errs)
            else:
                e1 = (
                    xa_air_v_push_err(
                        errs,
                        fn_name,
                        blk_name,
                        src,
                        xa_cat4(
                            opstr,
                            " non-val or unaligned write to GC-scanned offset ",
                            str(off),
                            " of untagged l.alloc ptr"
                        )
                    )
                    if (al_truthy(emit_p) and (priv_p is None))
                    else errs
                )
                return cons([hdr, xa_air_v_set_del(off, wmap), pref], e1)
        elif ((priv_p is None) and al_truthy(has_hdr) and al_num_eq(kind, 104) and (off < 16)):
            if (al_num_eq(off, 8) and
                al_num_eq(sw, 8) and
                al_truthy(xa_air_v_type_is_p(vty, "i64")) and
                al_eq(xa_air_v_op_tag(val_op), sym("imm-i")) and
                (xa_air_v_op_arg1(val_op) >= 0) and
                (xa_air_v_op_arg1(val_op) <= al_div((hsz - 16), 8))):
                return cons([hdr, xa_sb_put(sym("vec-len-ok"), True, wmap), pref], errs)
            else:
                e1 = (
                    xa_air_v_push_err(
                        errs,
                        fn_name,
                        blk_name,
                        src,
                        (opstr + " to untagged vec length at offset 8 must be constant i64 in 0..(sz-16)/8")
                    )
                    if al_truthy(emit_p)
                    else errs
                )
                return cons([hdr, xa_air_v_set_del(sym("vec-len-ok"), wmap), pref], e1)
        elif al_truthy(val_store_ok):
            return cons([hdr, xa_sb_put(off, True, wmap), pref], errs)
        else:
            return cons(st, errs)

# Steps through one block tracking untagged `l.alloc` pointers and checking pre-`l.tag` init and safepoint safety.
def xa_air_v_step_alloc_insts(insts, i, n, rstk, untagged, valtbl, data_map, fn_map, priv_p, ordered_vars, emit_p, fn_name, blk_name, errs):
    if (i >= n):
        return [rstk, untagged, errs]
    else:
        inst = xa_air_v_inst_at(insts, i)
        op = xa_air_inst_op(inst)
        opstr = str(op)
        args = xa_air_inst_args(inst)
        dsts = xa_air_inst_dsts(inst)
        src = xa_air_inst_src(inst)
        flags = xa_air_v_op_flags(xa_air_op_info(op))
        sp_p = xa_air_v_is_safepoint_p(inst, fn_map, priv_p)
        if (al_equal(opstr, "l.alloc") or al_equal(opstr, "l.alloc.fill")):
            e0 = (
                xa_air_v_check_alloc_imm_args(opstr, args, valtbl, data_map, priv_p, fn_name, blk_name, src, errs)
                if al_truthy(emit_p)
                else errs
            )
            e1 = (
                xa_air_v_emit_untagged_errs(ordered_vars, untagged, " not tagged with l.tag before safepoint", fn_name, blk_name, src, e0)
                if (al_truthy(emit_p) and (al_len(untagged) > 0))
                else e0
            )
            u1 = ({} if al_truthy(sp_p) else untagged)
            hdr = (
                xa_air_v_op_arg1(nth(1, args))
                if (pairp(args) and pairp(tail(args)) and al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i")))
                else None
            )
            prefilled = (
                (
                    (
                        (xa_air_v_op_is_val_p(nth(2, args), valtbl, data_map) if pairp(tail(tail(args))) else None)
                        if pairp(tail(args))
                        else None
                    )
                    if pairp(args)
                    else None
                )
                if al_equal(opstr, "l.alloc.fill")
                else None
            )
            u2 = (xa_sb_put(xa_air_v_dst_name(head(dsts)), [hdr, {}, prefilled], u1) if pairp(dsts) else u1)
            return xa_air_v_step_alloc_insts(insts, al_wrap((i + 1)), n, rstk, u2, valtbl, data_map, fn_map, priv_p, ordered_vars, emit_p, fn_name, blk_name, e1)
        elif (al_equal(opstr, "l.store") or
            al_equal(opstr, "l.store.vol") or
            al_equal(opstr, "l.store.rel") or
            al_equal(opstr, "l.store.sc") or
            al_equal(opstr, "l.store.wb")):
            mops = xa_air_v_mem_operands(args)
            base_op = nth(1, mops)
            bnm = (xa_air_v_op_arg1(base_op) if al_eq(xa_air_v_op_tag(base_op), sym("var")) else None)
            st = (None if (bnm is None) else xa_sb_get_val(bnm, untagged))
            if (st is None):
                return xa_air_v_step_alloc_insts(insts, al_wrap((i + 1)), n, rstk, untagged, valtbl, data_map, fn_map, priv_p, ordered_vars, emit_p, fn_name, blk_name, errs)
            else:
                sr = xa_air_v_check_untagged_store(opstr, args, st, valtbl, data_map, priv_p, fn_name, blk_name, src, emit_p, errs)
                u1 = xa_sb_put(bnm, head(sr), untagged)
                return xa_air_v_step_alloc_insts(insts, al_wrap((i + 1)), n, rstk, u1, valtbl, data_map, fn_map, priv_p, ordered_vars, emit_p, fn_name, blk_name, tail(sr))
        elif al_equal(opstr, "l.tag"):
            p_op = (head(args) if pairp(args) else None)
            t_op = (nth(1, args) if (pairp(args) and pairp(tail(args))) else None)
            pname = (xa_air_v_op_arg1(p_op) if al_eq(xa_air_v_op_tag(p_op), sym("var")) else None)
            st = (None if (pname is None) else xa_sb_get_val(pname, untagged))
            e1 = (
                errs
                if ((emit_p is None) or (st is None))
                else (
                    lambda hdr:
                        (
                            lambda e_tag:
                                (
                                    lambda e_vlen:
                                        (
                                            lambda req:
                                                xa_air_v_check_req_offs(req, nth(1, st), nth(2, st), pname, fn_name, blk_name, src, e_vlen)
                                        )((None if al_truthy(nth(2, st)) else xa_air_v_req_init_offsets(hdr)))
                                )((
                                        xa_air_v_push_err(
                                            e_tag,
                                            fn_name,
                                            blk_name,
                                            src,
                                            ("vec allocation " + (str(pname) + " missing valid i64 length store at offset 8 before l.tag"))
                                        )
                                        if ((priv_p is None) and
                                            numberp(hdr) and
                                            (hdr >= 0) and
                                            al_num_eq((hdr % 8), 0) and
                                            al_num_eq((hdr % 256), 104) and
                                            (not al_truthy(xa_sb_has_p(sym("vec-len-ok"), nth(1, st)))))
                                        else e_tag
                                    ))
                        )((
                                (
                                    lambda kind:
                                        (
                                            lambda exp_tg:
                                                (
                                                    lambda got_tg:
                                                        (
                                                            errs
                                                            if al_num_eq(got_tg, exp_tg)
                                                            else xa_air_v_push_err(
                                                                errs,
                                                                fn_name,
                                                                blk_name,
                                                                src,
                                                                xa_cat5(
                                                                    "l.tag tag ",
                                                                    str(got_tg),
                                                                    " does not match header kind ",
                                                                    str(kind),
                                                                    (" (expected " + (str(exp_tg) + ")"))
                                                                )
                                                            )
                                                        )
                                                )(xa_air_v_op_arg1(t_op))
                                        )(xa_air_v_hdr_kind_tag(kind))
                                )((hdr % 256))
                                if (numberp(hdr) and
                                    (hdr >= 0) and
                                    al_num_eq((hdr % 8), 0) and
                                    al_eq(xa_air_v_op_tag(t_op), sym("imm-i")))
                                else errs
                            ))
                )(head(st))
            )
            u1 = (untagged if (pname is None) else xa_air_v_set_del(pname, untagged))
            return xa_air_v_step_alloc_insts(insts, al_wrap((i + 1)), n, rstk, u1, valtbl, data_map, fn_map, priv_p, ordered_vars, emit_p, fn_name, blk_name, e1)
        else:
            wbase = (xa_air_v_write_base_op(opstr, args) if (al_truthy(emit_p) and (priv_p is None)) else None)
            e0 = (
                xa_air_v_push_err(
                    errs,
                    fn_name,
                    blk_name,
                    src,
                    xa_cat3("Illegal ", opstr, " on untagged l.alloc ptr before l.tag")
                )
                if ((not (wbase is None)) and
                    al_eq(xa_air_v_op_tag(wbase), sym("var")) and
                    al_truthy(xa_sb_has_p(xa_air_v_op_arg1(wbase), untagged)))
                else errs
            )
            is_ce = (al_bool((not al_num_eq((flags & 128), 0))) or al_equal(opstr, "h.catch.enter"))
            in_catch = al_bool((not (xa_air_v_stack_catch_frame(rstk) is None)))
            is_catch_call = (xa_air_v_any_call_op_p(opstr) if al_truthy(in_catch) else None)
            e1 = (
                xa_air_v_emit_untagged_errs(ordered_vars, untagged, (
                    " not tagged with l.tag before catch handler edge"
                    if (al_truthy(is_ce) or al_truthy(is_catch_call))
                    else " not tagged with l.tag before safepoint"
                ), fn_name, blk_name, src, e0)
                if (al_truthy(emit_p) and
                    (al_truthy(sp_p) or al_truthy(is_ce) or al_truthy(is_catch_call)) and
                    (al_len(untagged) > 0))
                else e0
            )
            nr = (cons([sym("catch"), None, 0, 0], rstk) if al_truthy(is_ce) else ((
                tail(rstk)
                if (pairp(rstk) and pairp(head(rstk)) and al_eq(head(head(rstk)), sym("catch")))
                else rstk
            ) if ((not al_num_eq((flags & 256), 0)) or al_equal(opstr, "h.catch.exit")) else (cons(sym("arena"), rstk) if ((not al_num_eq((flags & 32), 0)) or al_equal(opstr, "h.arena.enter")) else ((tail(rstk) if (pairp(rstk) and al_eq(head(rstk), sym("arena"))) else rstk) if ((not al_num_eq((flags & 64), 0)) or al_equal(opstr, "h.arena.exit")) else rstk))))
            u1 = ({} if al_truthy(sp_p) else xa_air_v_set_del_dsts(dsts, untagged))
            return xa_air_v_step_alloc_insts(insts, al_wrap((i + 1)), n, nr, u1, valtbl, data_map, fn_map, priv_p, ordered_vars, emit_p, fn_name, blk_name, e1)

# Intersects two initialized-offset maps so only offsets written on all incoming paths stay proven.
def xa_air_v_alloc_merge_wmap_loop(offs, w1, w2, acc):
    if (offs is None):
        return acc
    else:
        off = head(offs)
        if (al_truthy(xa_sb_has_p(off, w1)) and al_truthy(xa_sb_has_p(off, w2))):
            return xa_air_v_alloc_merge_wmap_loop(tail(offs), w1, w2, xa_sb_put(off, True, acc))
        else:
            return xa_air_v_alloc_merge_wmap_loop(tail(offs), w1, w2, acc)

# Tests equality between two initialized-offset sets for allocation dataflow convergence.
def xa_air_v_alloc_wmap_eq_p(w1, w2):
    n1 = al_len(w1)
    n2 = al_len(w2)
    if (not al_num_eq(n1, n2)):
        return None
    elif al_num_eq(n1, 0):
        return True
    else:
        return al_bool(al_num_eq(al_len(xa_air_v_alloc_merge_wmap_loop(map_keys(w1), w1, w2, {})), n1))

# Merges two (hdr wmap prefilled) tracking records for the same untagged allocation at a CFG join.
def xa_air_v_alloc_merge_one(st1, st2):
    hdr = (head(st1) if al_equal(head(st1), head(st2)) else None)
    w1 = nth(1, st1)
    w2 = nth(1, st2)
    w = xa_air_v_alloc_merge_wmap_loop(map_keys(w1), w1, w2, {})
    anyp = (nth(2, st2) if al_truthy(nth(2, st1)) else None)
    return [hdr, w, anyp]

# Joins two untagged-allocation maps at a merge point, combining records for shared pointers.
def xa_air_v_alloc_merge_loop(keys, u1, u2, acc):
    if (keys is None):
        return acc
    else:
        k = head(keys)
        s1 = xa_sb_get_val(k, u1)
        s2 = xa_sb_get_val(k, u2)
        if ((s1 is None) and (s2 is None)):
            return xa_air_v_alloc_merge_loop(tail(keys), u1, u2, acc)
        elif (s1 is None):
            return xa_air_v_alloc_merge_loop(tail(keys), u1, u2, xa_sb_put(k, s2, acc))
        elif (s2 is None):
            return xa_air_v_alloc_merge_loop(tail(keys), u1, u2, xa_sb_put(k, s1, acc))
        else:
            return xa_air_v_alloc_merge_loop(tail(keys), u1, u2, xa_sb_put(k, xa_air_v_alloc_merge_one(s1, s2), acc))

# Checks key-by-key equality between two untagged-allocation tracking maps of equal size.
def xa_air_v_alloc_eq_loop(keys, u1, u2):
    if (keys is None):
        return True
    else:
        k = head(keys)
        s1 = xa_sb_get_val(k, u1)
        s2 = xa_sb_get_val(k, u2)
        if ((s1 is None) and (s2 is None)):
            return xa_air_v_alloc_eq_loop(tail(keys), u1, u2)
        elif ((s1 is None) or (s2 is None)):
            return None
        else:
            if (al_equal(head(s1), head(s2)) and
                al_equal(nth(2, s1), nth(2, s2)) and
                al_truthy(xa_air_v_alloc_wmap_eq_p(nth(1, s1), nth(1, s2)))):
                return xa_air_v_alloc_eq_loop(tail(keys), u1, u2)
            else:
                return None

# Tests whether two untagged-allocation maps are identical for fixpoint termination.
def xa_air_v_alloc_eq_p(u1, u2, ordered_vars):
    n1 = (0 if (u1 is None) else al_len(u1))
    n2 = (0 if (u2 is None) else al_len(u2))
    if (not al_num_eq(n1, n2)):
        return None
    elif al_num_eq(n1, 0):
        return True
    else:
        return xa_air_v_alloc_eq_loop(map_keys(u1), u1, u2)

# Transfers untagged-allocation tracking state from CFG edge arguments into successor block parameters.
def xa_air_v_alloc_edge_params(arg_ops, params, uout, acc):
    if ((arg_ops is None) or (params is None)):
        return acc
    else:
        aop = head(arg_ops)
        pname = xa_air_v_param_name(head(params))
        if al_eq(xa_air_v_op_tag(aop), sym("var")):
            st = xa_sb_get_val(xa_air_v_op_arg1(aop), uout)
            if (st is None):
                return xa_air_v_alloc_edge_params(tail(arg_ops), tail(params), uout, acc)
            else:
                return xa_air_v_alloc_edge_params(tail(arg_ops), tail(params), uout, xa_sb_put(pname, st, acc))
        else:
            return xa_air_v_alloc_edge_params(tail(arg_ops), tail(params), uout, acc)

# Propagates untagged-allocation tracking across outgoing CFG edges, enqueuing successors on changes.
def xa_air_v_alloc_prop_edges(edges, uout, blocks, uin_m, wl, in_wl, ordered_vars):
    if (edges is None):
        return [uin_m, wl, in_wl]
    else:
        ed = head(edges)
        tb = head(ed)
        arg_ops = nth(1, ed)
        tparams = xa_air_blk_params(xa_air_v_blk_at(blocks, tb))
        uclean = xa_air_v_set_del_params(tparams, uout)
        edge_u = xa_air_v_alloc_edge_params(arg_ops, tparams, uout, uclean)
        old_h = xa_sb_get(tb, uin_m)
        new_u = (edge_u if (old_h is None) else (edge_u if ((tail(old_h) is None) or al_num_eq(al_len(tail(old_h)), 0)) else (tail(old_h) if ((edge_u is None) or al_num_eq(al_len(edge_u), 0)) else xa_air_v_alloc_merge_loop(map_keys(edge_u), tail(old_h), edge_u, tail(old_h)))))
        changed = (
            al_bool((old_h is None)) or
            al_bool((not al_truthy(xa_air_v_alloc_eq_p(tail(old_h), new_u, ordered_vars))))
        )
        wp = (xa_air_v_wl_push(tb, wl, in_wl) if al_truthy(changed) else cons(wl, in_wl))
        return xa_air_v_alloc_prop_edges(tail(edges), uout, blocks, xa_sb_put(tb, new_u, uin_m), head(wp), tail(wp), ordered_vars)

# Forward fixpoint dataflow tracking untagged l.alloc pointers and initialized offsets across blocks.
def xa_air_v_alloc_df_loop(wl, in_wl, blocks, blkidx, rstack_m, uin_m, valtbl, data_map, fn_map, priv_p, ordered_vars):
    if (wl is None):
        return uin_m
    else:
        b = head(wl)
        rem_wl = tail(wl)
        rem_iwl = xa_air_v_set_del(b, in_wl)
        rh = xa_sb_get(b, rstack_m)
        rstk = (None if (rh is None) else tail(rh))
        blk = xa_air_v_blk_at(blocks, b)
        insts = xa_air_blk_insts(blk)
        ui = (lambda h: ({} if (h is None) else tail(h)))(xa_sb_get(b, uin_m))
        sres = xa_air_v_step_alloc_insts(insts, 0, xa_air_v_ninsts(insts), rstk, ui, valtbl, data_map, fn_map, priv_p, ordered_vars, None, None, None, None)
        uout = nth(1, sres)
        term = xa_air_blk_term(blk)
        tedges = (None if (term is None) else xa_air_v_term_edges_loop(xa_air_term_args(term), blkidx, None))
        r1 = xa_air_v_alloc_prop_edges(tedges, uout, blocks, uin_m, rem_wl, rem_iwl, ordered_vars)
        return xa_air_v_alloc_df_loop(nth(1, r1), nth(2, r1), blocks, blkidx, rstack_m, head(r1), valtbl, data_map, fn_map, priv_p, ordered_vars)

# Identifies function-exiting terminators (ret, trap, h.catch-ret, tailcalls) where untagged allocs are forbidden.
def xa_air_v_alloc_exit_term_p(top):
    return (
        True
        if al_equal(top, "ret")
        else (
            True
            if al_equal(top, "trap")
            else (True if al_equal(top, "h.catch-ret") else xa_air_v_tailcall_op_p(top))
        )
    )

# Emits final allocation-initialization and untagged-pointer diagnostics across all blocks.
def xa_air_v_alloc_emit_blks(blocks, b, nb, rpo_num, rstack_m, uin_m, valtbl, data_map, fn_map, priv_p, ordered_vars, fn_name, errs):
    if (b >= nb):
        return errs
    else:
        blk = xa_air_v_blk_at(blocks, b)
        bname = xa_air_blk_name(blk)
        insts = xa_air_blk_insts(blk)
        rh = xa_sb_get(b, rstack_m)
        rstk = (None if (rh is None) else tail(rh))
        ui = (
            {}
            if (not al_truthy(xa_sb_has_p(b, rpo_num)))
            else (lambda h: ({} if (h is None) else tail(h)))(xa_sb_get(b, uin_m))
        )
        sres = xa_air_v_step_alloc_insts(insts, 0, xa_air_v_ninsts(insts), rstk, ui, valtbl, data_map, fn_map, priv_p, ordered_vars, True, fn_name, bname, errs)
        uout = nth(1, sres)
        e1 = nth(2, sres)
        term = xa_air_blk_term(blk)
        if ((not (term is None)) and
            al_truthy(xa_air_v_alloc_exit_term_p(str(xa_air_term_op(term)))) and
            (al_len(uout) > 0)):
            return xa_air_v_alloc_emit_blks(blocks, al_wrap((b + 1)), nb, rpo_num, rstack_m, uin_m, valtbl, data_map, fn_map, priv_p, ordered_vars, fn_name, xa_air_v_emit_untagged_errs(ordered_vars, uout, (" not tagged with l.tag before " + str(xa_air_term_op(term))), fn_name, bname, xa_air_term_src(term), e1))
        else:
            return xa_air_v_alloc_emit_blks(blocks, al_wrap((b + 1)), nb, rpo_num, rstack_m, uin_m, valtbl, data_map, fn_map, priv_p, ordered_vars, fn_name, e1)

# Seeds the entry block's Rule P1 live-pointer set with any ptr-typed function or entry-block parameters.
def xa_air_v_seed_ptr_params(params, valtbl, acc):
    if (params is None):
        return acc
    else:
        p = head(params)
        nm = xa_air_v_param_name(p)
        ty = xa_air_v_param_type(p)
        vty = xa_air_v_val_type(nm, valtbl)
        nacc = (
            xa_sb_put(nm, True, acc)
            if (al_truthy(xa_air_v_type_is_p(ty, "ptr")) or al_truthy(xa_air_v_type_is_p(vty, "ptr")))
            else acc
        )
        return xa_air_v_seed_ptr_params(tail(params), valtbl, nacc)

# Runs Rule P1 safepoint checking and/or l.alloc -> init -> l.tag verification as gated by flags.
def xa_air_v_check_p1_and_alloc_ext(fn, rpo_num, rstack_m, data_map, fn_map, priv_p, ordered_vars, do_p1, do_alloc, errs):
    blocks = xa_air_fn_blocks(fn)
    nb = xa_air_v_nblks(blocks)
    blkidx = xa_air_fn_blkidx(fn)
    valtbl = xa_air_fn_valtbl(fn)
    fn_name = xa_air_fn_name(fn)
    e1 = (errs if (do_p1 is None) else xa_air_v_p1_run(fn, rpo_num, rstack_m, fn_map, priv_p, errs))
    if (do_alloc is None):
        return e1
    else:
        uin_m = xa_air_v_alloc_df_loop([0], xa_sb_put(0, True, {}), blocks, blkidx, rstack_m, xa_sb_put(0, {}, {}), valtbl, data_map, fn_map, priv_p, ordered_vars)
        return xa_air_v_alloc_emit_blks(blocks, 0, nb, rpo_num, rstack_m, uin_m, valtbl, data_map, fn_map, priv_p, ordered_vars, fn_name, e1)

# Runs both Rule P1 and allocation-lifecycle verification unconditionally on a function.
def xa_air_v_check_p1_and_alloc(fn, rpo_num, rstack_m, fn_map, priv_p, ordered_vars, errs):
    return xa_air_v_check_p1_and_alloc_ext(fn, rpo_num, rstack_m, {}, fn_map, priv_p, ordered_vars, True, True, errs)

# Tests whether an SSA variable or its h.refine root has been consumed by an in-place reuse op.
def xa_air_v_var_consumed_p(vn, consumed, valtbl, blocks):
    root = xa_air_v_refine_root(vn, valtbl, blocks, {}, 0)
    return al_or(xa_sb_has_p(vn, consumed), lambda: xa_sb_has_p(root, consumed))

# Emits diagnostics when an instruction or terminator reads a value already consumed by a reuse op.
def xa_air_v_check_consumed_vars(vars, consumed, valtbl, blocks, emit_p, fn_name, blk_name, src, errs):
    if ((emit_p is None) or (vars is None)):
        return errs
    else:
        vn = head(vars)
        if (xa_air_v_var_consumed_p(vn, consumed, valtbl, blocks) is None):
            return xa_air_v_check_consumed_vars(tail(vars), consumed, valtbl, blocks, emit_p, fn_name, blk_name, src, errs)
        else:
            return xa_air_v_check_consumed_vars(tail(vars), consumed, valtbl, blocks, emit_p, fn_name, blk_name, src, xa_air_v_push_err(
                errs,
                fn_name,
                blk_name,
                src,
                ("Use of consumed value " + (str(vn) + " after reuse op"))
            ))

# Increments root SSA use counts for each variable operand after resolving through h.refine chains.
def xa_air_v_inc_use_vars(vars, valtbl, blocks, uses_m):
    if (vars is None):
        return uses_m
    else:
        root = xa_air_v_refine_root(head(vars), valtbl, blocks, {}, 0)
        cur = xa_sb_get_val(root, uses_m)
        nuses = xa_sb_put(root, (1 if (cur is None) else al_wrap((cur + 1))), uses_m)
        return xa_air_v_inc_use_vars(tail(vars), valtbl, blocks, nuses)

# Tallies non-h.refine root SSA uses across all instructions in a block for single-use uniqueness checks.
def xa_air_v_count_uses_insts(insts, i, n, valtbl, blocks, uses_m):
    if (i >= n):
        return uses_m
    else:
        inst = xa_air_v_inst_at(insts, i)
        opstr = str(xa_air_inst_op(inst))
        nuses = (
            uses_m
            if al_equal(opstr, "h.refine")
            else xa_air_v_inc_use_vars(xa_air_v_inst_vars(inst), valtbl, blocks, uses_m)
        )
        return xa_air_v_count_uses_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, nuses)

# Computes total root SSA use counts across all blocks' instructions and terminators in a function.
def xa_air_v_count_fn_uses(blocks, b, nb, valtbl, uses_m):
    if (b >= nb):
        return uses_m
    else:
        blk = xa_air_v_blk_at(blocks, b)
        insts = xa_air_blk_insts(blk)
        u1 = xa_air_v_count_uses_insts(insts, 0, xa_air_v_ninsts(insts), valtbl, blocks, uses_m)
        term = xa_air_blk_term(blk)
        u2 = (u1 if (term is None) else xa_air_v_inc_use_vars(xa_air_v_term_vars(term), valtbl, blocks, u1))
        return xa_air_v_count_fn_uses(blocks, al_wrap((b + 1)), nb, valtbl, u2)

# Verifies consuming reuse ops (unique non-constant single-use operand, no same-inst reuse) and tracks consumed roots.
def xa_air_v_step_consume_insts(insts, i, n, rstk, consumed, valtbl, blocks, blkidx, uses_m, emit_p, fn_name, blk_name, errs, houts):
    if (i >= n):
        return [rstk, consumed, errs, houts]
    else:
        inst = xa_air_v_inst_at(insts, i)
        op = xa_air_inst_op(inst)
        opstr = str(op)
        flags = xa_air_v_op_flags(xa_air_op_info(op))
        args = xa_air_inst_args(inst)
        dsts = xa_air_inst_dsts(inst)
        src = xa_air_inst_src(inst)
        e1 = xa_air_v_check_consumed_vars(xa_air_v_inst_vars(inst), consumed, valtbl, blocks, emit_p, fn_name, blk_name, src, errs)
        is_cons = xa_air_v_is_consuming_p(inst)
        cargs = (
            tail(args)
            if ((al_equal(opstr, "call.rt") or
                    al_equal(opstr, "tailcall.rt") or
                    al_equal(opstr, "call") or
                    al_equal(opstr, "call.u") or
                    al_equal(opstr, "tailcall")) and
                pairp(args) and
                al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")))
            else args
        )
        e2 = (
            (
                (
                    lambda xnm:
                        (
                            lambda ea:
                                (
                                    lambda rest_vars:
                                        (
                                            lambda eb:
                                                (
                                                    lambda root:
                                                        (
                                                            lambda uc:
                                                                (
                                                                    xa_air_v_push_err(
                                                                        eb,
                                                                        fn_name,
                                                                        blk_name,
                                                                        src,
                                                                        ("Consuming reuse op requires single-use unique operand on " + (str(xnm) + (" (uses=" + (str(uc) + ")"))))
                                                                    )
                                                                    if (uc > 1)
                                                                    else eb
                                                                )
                                                        )((lambda u: (0 if (u is None) else u))(xa_sb_get_val(root, uses_m)))
                                                )(xa_air_v_refine_root(xnm, valtbl, blocks, {}, 0))
                                        )((
                                                xa_air_v_push_err(
                                                    ea,
                                                    fn_name,
                                                    blk_name,
                                                    src,
                                                    ("Consumed value " + (str(xnm) + " reused in same instruction args"))
                                                )
                                                if al_truthy(xa_air_v_in_list_p(xnm, rest_vars))
                                                else ea
                                            ))
                                )(xa_air_v_collect_vars_wl(tail(cargs), None))
                        )((
                                e1
                                if (al_truthy(xa_air_v_chain_has_fact_loop(xnm, "unique", valtbl, blocks, {}, 0)) and
                                    (xa_air_v_val_const_origin_loop(xnm, valtbl, blocks, {}, 0) is None))
                                else xa_air_v_push_err(
                                    e1,
                                    fn_name,
                                    blk_name,
                                    src,
                                    ("Consuming reuse op requires unique non-constant operand on " + str(xnm))
                                )
                            ))
                )(xa_air_v_op_arg1(head(cargs)))
                if (pairp(cargs) and al_eq(xa_air_v_op_tag(head(cargs)), sym("var")))
                else xa_air_v_push_err(e1, fn_name, blk_name, src, "Consuming reuse op requires var as first operand")
            )
            if (al_truthy(emit_p) and al_truthy(is_cons))
            else e1
        )
        c1 = xa_air_v_set_del_dsts(dsts, consumed)
        c2 = (
            (
                lambda xnm:
                    (
                        lambda root:
                            xa_sb_put(root, True, xa_sb_put(xnm, True, c1))
                    )(xa_air_v_refine_root(xnm, valtbl, blocks, {}, 0))
            )(xa_air_v_op_arg1(head(cargs)))
            if (al_truthy(is_cons) and pairp(cargs) and al_eq(xa_air_v_op_tag(head(cargs)), sym("var")))
            else c1
        )
        cf = xa_air_v_stack_catch_frame(rstk)
        nh1 = (
            cons([[[nth(1, cf), None, True]], c2], houts)
            if ((not (cf is None)) and (not (nth(1, cf) is None)) and al_truthy(xa_air_v_any_call_op_p(opstr)))
            else houts
        )
        if ((not al_num_eq((flags & 128), 0)) or al_equal(opstr, "h.catch.enter")):
            hes = xa_air_v_inst_handler_edges_args(args, blkidx, None)
            hid = (head(head(hes)) if pairp(hes) else None)
            return xa_air_v_step_consume_insts(insts, al_wrap((i + 1)), n, cons([sym("catch"), hid, 0, 0], rstk), c2, valtbl, blocks, blkidx, uses_m, emit_p, fn_name, blk_name, e2, cons([hes, c2], nh1))
        elif ((not al_num_eq((flags & 256), 0)) or al_equal(opstr, "h.catch.exit")):
            nr = (
                tail(rstk)
                if (pairp(rstk) and pairp(head(rstk)) and al_eq(head(head(rstk)), sym("catch")))
                else rstk
            )
            return xa_air_v_step_consume_insts(insts, al_wrap((i + 1)), n, nr, c2, valtbl, blocks, blkidx, uses_m, emit_p, fn_name, blk_name, e2, nh1)
        elif ((not al_num_eq((flags & 32), 0)) or al_equal(opstr, "h.arena.enter")):
            return xa_air_v_step_consume_insts(insts, al_wrap((i + 1)), n, cons(sym("arena"), rstk), c2, valtbl, blocks, blkidx, uses_m, emit_p, fn_name, blk_name, e2, nh1)
        elif ((not al_num_eq((flags & 64), 0)) or al_equal(opstr, "h.arena.exit")):
            nr = (tail(rstk) if (pairp(rstk) and al_eq(head(rstk), sym("arena"))) else rstk)
            return xa_air_v_step_consume_insts(insts, al_wrap((i + 1)), n, nr, c2, valtbl, blocks, blkidx, uses_m, emit_p, fn_name, blk_name, e2, nh1)
        else:
            return xa_air_v_step_consume_insts(insts, al_wrap((i + 1)), n, rstk, c2, valtbl, blocks, blkidx, uses_m, emit_p, fn_name, blk_name, e2, nh1)

# Propagates consumed-value status from CFG edge arguments to successor block parameters.
def xa_air_v_consume_edge_params(arg_ops, params, cout, valtbl, blocks, acc):
    if ((arg_ops is None) or (params is None)):
        return acc
    else:
        aop = head(arg_ops)
        pname = xa_air_v_param_name(head(params))
        if (al_eq(xa_air_v_op_tag(aop), sym("var")) and
            al_truthy(xa_air_v_var_consumed_p(xa_air_v_op_arg1(aop), cout, valtbl, blocks))):
            return xa_air_v_consume_edge_params(tail(arg_ops), tail(params), cout, valtbl, blocks, xa_sb_put(pname, True, acc))
        else:
            return xa_air_v_consume_edge_params(tail(arg_ops), tail(params), cout, valtbl, blocks, acc)

# Propagates the may-be-consumed value set along outgoing CFG edges, enqueuing successors on growth.
def xa_air_v_consume_prop(edges, cout, blocks, cin_m, wl, in_wl, valtbl, ordered_vars):
    if (edges is None):
        return [cin_m, wl, in_wl]
    else:
        ed = head(edges)
        tb = head(ed)
        arg_ops = nth(1, ed)
        tparams = xa_air_blk_params(xa_air_v_blk_at(blocks, tb))
        cclean = xa_air_v_set_del_params(tparams, cout)
        edge_c = xa_air_v_consume_edge_params(arg_ops, tparams, cout, valtbl, blocks, cclean)
        old_h = xa_sb_get(tb, cin_m)
        new_c = (edge_c if (old_h is None) else xa_air_v_set_union(tail(old_h), edge_c, ordered_vars))
        changed = (True if (old_h is None) else xa_air_v_set_grew_p(tail(old_h), new_c))
        wp = (xa_air_v_wl_push(tb, wl, in_wl) if al_truthy(changed) else cons(wl, in_wl))
        return xa_air_v_consume_prop(tail(edges), cout, blocks, xa_sb_put(tb, new_c, cin_m), head(wp), tail(wp), valtbl, ordered_vars)

# Propagates mid-block consumed sets to catch handler targets along exception edges.
def xa_air_v_consume_prop_handlers(houts, blocks, cin_m, wl, in_wl, valtbl, ordered_vars):
    if (houts is None):
        return [cin_m, wl, in_wl]
    else:
        ho = head(houts)
        res = xa_air_v_consume_prop(head(ho), nth(1, ho), blocks, cin_m, wl, in_wl, valtbl, ordered_vars)
        return xa_air_v_consume_prop_handlers(tail(houts), blocks, head(res), nth(1, res), nth(2, res), valtbl, ordered_vars)

# Forward fixpoint dataflow computing may-be-consumed SSA values across all reachable blocks.
def xa_air_v_consume_df_loop(wl, in_wl, blocks, blkidx, rstack_m, cin_m, valtbl, ordered_vars):
    if (wl is None):
        return cin_m
    else:
        b = head(wl)
        rem_wl = tail(wl)
        rem_iwl = xa_air_v_set_del(b, in_wl)
        rh = xa_sb_get(b, rstack_m)
        rstk = (None if (rh is None) else tail(rh))
        blk = xa_air_v_blk_at(blocks, b)
        insts = xa_air_blk_insts(blk)
        ci = (lambda h: ({} if (h is None) else tail(h)))(xa_sb_get(b, cin_m))
        sres = xa_air_v_step_consume_insts(insts, 0, xa_air_v_ninsts(insts), rstk, ci, valtbl, blocks, blkidx, None, None, None, None, None, None)
        orstk = head(sres)
        cout = nth(1, sres)
        houts0 = nth(3, sres)
        term = xa_air_blk_term(blk)
        cf = xa_air_v_stack_catch_frame(orstk)
        houts = (
            cons([[[nth(1, cf), None, True]], cout], houts0)
            if ((not (term is None)) and
                (not (cf is None)) and
                (not (nth(1, cf) is None)) and
                al_equal(str(xa_air_term_op(term)), "h.catch-ret"))
            else houts0
        )
        tedges = (None if (term is None) else xa_air_v_term_edges_loop(xa_air_term_args(term), blkidx, None))
        p1 = xa_air_v_consume_prop(tedges, cout, blocks, cin_m, rem_wl, rem_iwl, valtbl, ordered_vars)
        p2 = xa_air_v_consume_prop_handlers(houts, blocks, head(p1), nth(1, p1), nth(2, p1), valtbl, ordered_vars)
        return xa_air_v_consume_df_loop(nth(1, p2), nth(2, p2), blocks, blkidx, rstack_m, head(p2), valtbl, ordered_vars)

# Emits final use-after-consume and reuse-precondition diagnostics across all blocks.
def xa_air_v_consume_emit_blks(blocks, b, nb, rpo_num, rstack_m, cin_m, valtbl, blkidx, uses_m, fn_name, errs):
    if (b >= nb):
        return errs
    else:
        blk = xa_air_v_blk_at(blocks, b)
        bname = xa_air_blk_name(blk)
        insts = xa_air_blk_insts(blk)
        rh = xa_sb_get(b, rstack_m)
        rstk = (None if (rh is None) else tail(rh))
        ci = (
            {}
            if (not al_truthy(xa_sb_has_p(b, rpo_num)))
            else (lambda h: ({} if (h is None) else tail(h)))(xa_sb_get(b, cin_m))
        )
        sres = xa_air_v_step_consume_insts(insts, 0, xa_air_v_ninsts(insts), rstk, ci, valtbl, blocks, blkidx, uses_m, True, fn_name, bname, errs, None)
        cout = nth(1, sres)
        e1 = nth(2, sres)
        term = xa_air_blk_term(blk)
        e2 = (
            e1
            if (term is None)
            else xa_air_v_check_consumed_vars(xa_air_v_term_vars(term), cout, valtbl, blocks, True, fn_name, bname, xa_air_term_src(term), e1)
        )
        return xa_air_v_consume_emit_blks(blocks, al_wrap((b + 1)), nb, rpo_num, rstack_m, cin_m, valtbl, blkidx, uses_m, fn_name, e2)

# Runs consume-on-reuse dataflow and error emission using a precomputed root use-count map.
def xa_air_v_check_consume_uses(fn, rpo_num, rstack_m, ordered_vars, uses_m, errs):
    blocks = xa_air_fn_blocks(fn)
    nb = xa_air_v_nblks(blocks)
    blkidx = xa_air_fn_blkidx(fn)
    valtbl = xa_air_fn_valtbl(fn)
    fn_name = xa_air_fn_name(fn)
    cin_m = xa_air_v_consume_df_loop([0], xa_sb_put(0, True, {}), blocks, blkidx, rstack_m, xa_sb_put(0, {}, {}), valtbl, ordered_vars)
    return xa_air_v_consume_emit_blks(blocks, 0, nb, rpo_num, rstack_m, cin_m, valtbl, blkidx, uses_m, fn_name, errs)

# Counts root SSA uses and runs full consume-on-reuse verification on a function.
def xa_air_v_check_consume(fn, rpo_num, rstack_m, ordered_vars, errs):
    blocks = xa_air_fn_blocks(fn)
    nb = xa_air_v_nblks(blocks)
    valtbl = xa_air_fn_valtbl(fn)
    uses_m = xa_air_v_count_fn_uses(blocks, 0, nb, valtbl, {})
    return xa_air_v_check_consume_uses(fn, rpo_num, rstack_m, ordered_vars, uses_m, errs)

