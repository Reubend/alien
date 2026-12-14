# [Alien pure view (python) | 132 fns, 0 structs | 0 effectful]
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

# Collect (dst-param-loc . src-arg-loc) parallel-copy pairs for variable arguments on a block edge; 32-byte vector
# params move as "ymmN" register pairs (all 256 bits), never through 16-byte slots.
def xa_be_x64_bref_var_pairs(bparams, arg_ops, vmap, loc_map, vrep_m, acc):
    if ((bparams is None) or (arg_ops is None)):
        return reverse(acc)
    else:
        p = head(bparams)
        aop = head(arg_ops)
        dvid = (
            xa_air_ra_vmap_get(vmap, xa_air_v_param_name(p))
            if al_eq(xa_air_v_op_tag(aop), sym("var"))
            else None
        )
        svid = (None if (dvid is None) else xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(aop)))
        dloc = (None if (svid is None) else loc_map.get(dvid))
        sloc = (None if (dloc is None) else loc_map.get(svid))
        acc1 = (acc if (sloc is None) else (cons(cons(xa_be_x64_ymm_loc(dloc), xa_be_x64_ymm_loc(sloc)), acc) if (xa_be_x64_v_bytes(xa_air_v_param_type(p)) > 16) else cons(
            cons(xa_air_ra_parcopy_tag_loc(dvid, dloc, vrep_m), xa_air_ra_parcopy_tag_loc(svid, sloc, vrep_m)),
            acc
        )))
        return xa_be_x64_bref_var_pairs(tail(bparams), tail(arg_ops), vmap, loc_map, vrep_m, acc1)

# Whether any edge-copy pair moves a 256-bit "ymmN" register location.
def xa_be_x64_pairs_have_ymm_p(pairs):
    if (pairs is None):
        return None
    elif ((xa_be_x64_ymm_id(head(head(pairs))) >= 0) or (xa_be_x64_ymm_id(tail(head(pairs))) >= 0)):
        return True
    else:
        return xa_be_x64_pairs_have_ymm_p(tail(pairs))

# Rename every "xmmN" register location of an edge holding a 256-bit copy to "ymmN" so parallel-copy moves all 256 bits.
def xa_be_x64_pairs_widen(pairs, acc):
    if (pairs is None):
        return reverse(acc)
    else:
        p = head(pairs)
        d = head(p)
        s = tail(p)
        d1 = (("ymm" + str(xa_be_x64_xmm_id(d))) if (xa_be_x64_xmm_id(d) >= 0) else d)
        s1 = (("ymm" + str(xa_be_x64_xmm_id(s))) if (xa_be_x64_xmm_id(s) >= 0) else s)
        return xa_be_x64_pairs_widen(tail(pairs), cons(cons(d1, s1), acc))

# Resolve SSA block-argument variable transfers on an outgoing edge into a cycle-free move list
# (fast-pathing 0/1-move non-SIMD edges to skip YMM widening and full parallel-copy cycle resolution).
def xa_be_x64_bref_edge_movs(bref, air_fn, ctx):
    bargs = xa_air_v_op_arg2(bref)
    if (bargs is None):
        return None
    else:
        fr = al_at(ctx, 4)
        dblk = xa_air_v_blk_at(xa_air_fn_blocks(air_fn), (al_at(ctx, 7)).get(xa_air_v_op_arg1(bref)))
        pairs0 = xa_be_x64_bref_var_pairs(xa_air_blk_params(dblk), bargs, al_at(ctx, 3), al_at(ctx, 2), xa_be_x64_fr_vrep_m(fr), None)
        if (pairs0 is None):
            return None
        else:
            pairs = (
                xa_be_x64_pairs_widen(pairs0, None)
                if (al_truthy(xa_be_x64_fr_has_simd(fr)) and al_truthy(xa_be_x64_pairs_have_ymm_p(pairs0)))
                else pairs0
            )
            if (tail(pairs) is None):
                d = head(head(pairs))
                s = tail(head(pairs))
                if al_equal(d, s):
                    return None
                else:
                    return [[sym("mov"), d, s]]
            else:
                movs = xa_be_x64_resolve_parcopy_fr(pairs, fr)
                if (pairp(movs) and al_eq(head(movs), sym("err"))):
                    raise RuntimeError(("Edge parcopy error: " + nth(1, movs)))
                else:
                    return movs

# Materialize constant block arguments into their target block-parameter locations on an outgoing edge.
def xa_be_x64_const_edge_args(bparams, arg_ops, loc_map, vmap, fr, data_map, st):
    if ((bparams is None) or (arg_ops is None)):
        return st
    else:
        p = head(bparams)
        aop = head(arg_ops)
        return xa_be_x64_const_edge_args(tail(bparams), tail(arg_ops), loc_map, vmap, fr, data_map, (
            st
            if al_eq(xa_air_v_op_tag(aop), sym("var"))
            else xa_be_x64_move_op_to_xloc(
                xa_be_x64_vreg_loc(xa_air_v_param_name(p), loc_map, vmap, fr),
                aop,
                loc_map,
                vmap,
                fr,
                xa_air_v_type_is_p(xa_air_v_param_type(p), "val"),
                data_map,
                st
            )
        ))

# Return true if a block reference passes any non-variable (constant) edge argument.
def xa_be_x64_edge_has_const_p(arg_ops):
    if (arg_ops is None):
        return None
    elif (not al_eq(xa_air_v_op_tag(head(arg_ops)), sym("var"))):
        return True
    else:
        return xa_be_x64_edge_has_const_p(tail(arg_ops))

# Check whether branching to a block reference requires emitting any variable/constant edge copies or loop-header GC scrubs.
def xa_be_x64_bref_has_copies_p(bref, air_fn, ctx):
    bargs = xa_air_v_op_arg2(bref)
    return al_or(
        (
            al_or(
                xa_be_x64_edge_has_const_p(bargs),
                lambda: pairp(xa_be_x64_bref_edge_movs(bref, air_fn, ctx))
            )
            if (not (bargs is None))
            else None
        ),
        lambda: pairp(xa_be_x64_backedge_scrub_locs(bref, air_fn, ctx))
    )

# Emit pre-resolved variable parcopy moves, constant argument materializations, and loop-header dead GC-slot scrubs.
def xa_be_x64_emit_edge_copies_movs(movs, bref, air_fn, ctx, st):
    bargs = xa_air_v_op_arg2(bref)
    slocs = xa_be_x64_backedge_scrub_locs(bref, air_fn, ctx)
    fr = al_at(ctx, 4)
    st1 = (st if (movs is None) else xa_be_x64_emit_parcopy_movs(movs, fr, st))
    st2 = (
        st1
        if (bargs is None)
        else (
            lambda dblk:
                xa_be_x64_const_edge_args(xa_air_blk_params(dblk), bargs, al_at(ctx, 2), al_at(ctx, 3), fr, al_at(ctx, 1), st1)
        )(xa_air_v_blk_at(xa_air_fn_blocks(air_fn), (al_at(ctx, 7)).get(xa_air_v_op_arg1(bref))))
    )
    if (slocs is None):
        return st2
    else:
        return xa_be_x64_emit_scrub_list(slocs, fr, st2)

# Resolve and emit all variable/constant SSA block-argument transfers and loop-header GC scrubs for one CFG edge.
def xa_be_x64_emit_edge_copies(src_bid, bref, air_fn, ctx, st):
    return xa_be_x64_emit_edge_copies_movs(xa_be_x64_bref_edge_movs(bref, air_fn, ctx), bref, air_fn, ctx, st)

# Emit edge copies for a block reference and jump to its label unless it falls through to next-bid.
def xa_be_x64_emit_jump_to_bref(src_bid, bref0, next_bid, air_fn, ctx, st):
    bjoin_m = al_at(ctx, 9)
    bref = (bref0 if (bjoin_m is None) else xa_be_x64_resolve_bref(bref0, bjoin_m, 6))
    dst_bid = (al_at(ctx, 7)).get(xa_air_v_op_arg1(bref))
    st1 = xa_be_x64_emit_edge_copies(src_bid, bref, air_fn, ctx, st)
    if ((not (next_bid is None)) and al_num_eq(dst_bid, next_bid)):
        return st1
    else:
        return xa_be_x64_emit([7, xa_be_x64_block_label(al_at(ctx, 6), dst_bid)], st1)

# Materialize immediate arguments (with per-item boxing and f32/f64 typing) into target GPR/XMM regs.
def xa_be_x64_load_imm_typed_args(items, loc_map, vmap, fr, data_map, st):
    if (items is None):
        return st
    else:
        it = head(items)
        rname = nth(0, it)
        op = nth(1, it)
        box_p = nth(2, it)
        ety = nth(3, it)
        gid = xa_be_x64_gpr_id(rname)
        if (gid >= 0):
            return xa_be_x64_load_imm_typed_args(tail(items), loc_map, vmap, fr, data_map, xa_be_x64_load_const_reg(op, gid, box_p, data_map, st))
        else:
            xid = xa_be_x64_xmm_id(rname)
            return xa_be_x64_load_imm_typed_args(tail(items), loc_map, vmap, fr, data_map, xa_be_x64_load_op_xmm_typed(op, ety, xid, loc_map, vmap, fr, data_map, st))

# Split `ret` operands into GPR return items and FP/SIMD return items while preserving vector types.
# Count GPR return lanes of `rets` (FP/SIMD reps return in XMM regs), matching `xa-be-x64-partition-ret-args`.
def xa_be_x64_ret_gpr_count(rets, n):
    if (rets is None):
        return n
    else:
        r0 = head(rets)
        rty = ("val" if (r0 is None) else (r0 if pairp(r0) else str(r0)))
        rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep(rty))
        return xa_be_x64_ret_gpr_count(tail(rets), (n if (al_eq(rk, sym("fp")) or al_eq(rk, sym("simd"))) else al_wrap((n + 1))))

def xa_be_x64_partition_ret_args(args, rets, valtbl, gacc, facc):
    if (args is None):
        return cons(reverse(gacc), reverse(facc))
    else:
        op = head(args)
        rty0 = (head(rets) if pairp(rets) else xa_air_v_op_type(op, valtbl))
        rty = (None if (rty0 is None) else (rty0 if pairp(rty0) else str(rty0)))
        rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep(("val" if (rty is None) else rty)))
        fp_or_simd = (al_eq(rk, sym("fp")) or al_eq(rk, sym("simd")))
        item = cons(op, rty)
        nrets = (tail(rets) if pairp(rets) else None)
        if al_truthy(fp_or_simd):
            return xa_be_x64_partition_ret_args(tail(args), nrets, valtbl, gacc, cons(item, facc))
        else:
            return xa_be_x64_partition_ret_args(tail(args), nrets, valtbl, cons(item, gacc), facc)

# Separate typed operands into register parcopy pairs (for vregs) and immediate load descriptors.
def xa_be_x64_typed_reg_pairs(items, regs, rk_simd_p, vmap, loc_map, reg_acc, imm_acc):
    if ((items is None) or (regs is None)):
        return cons(reverse(reg_acc), reverse(imm_acc))
    else:
        it = head(items)
        op = head(it)
        rty = tail(it)
        rname = head(regs)
        rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep(("val" if (rty is None) else rty)))
        simd_p = (al_eq(rk, sym("simd")) if al_truthy(rk_simd_p) else None)
        box_p = al_equal(str(rty), "val")
        if al_eq(xa_air_v_op_tag(op), sym("var")):
            loc0 = loc_map.get(xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(op)))
            loc = (
                [sym("simd-slot"), nth(1, loc0)]
                if (al_truthy(simd_p) and al_truthy(xa_air_ra_raw_slot_p(loc0)))
                else loc0
            )
            return xa_be_x64_typed_reg_pairs(tail(items), tail(regs), rk_simd_p, vmap, loc_map, cons(cons(rname, loc), reg_acc), imm_acc)
        else:
            return xa_be_x64_typed_reg_pairs(tail(items), tail(regs), rk_simd_p, vmap, loc_map, reg_acc, cons([rname, op, box_p, rty], imm_acc))

# Store multi-value GPR return values at indices 4..7 into thread-context mv-roots (gs:[232..256]).
def xa_be_x64_store_mv_extra_typed(items, idx, loc_map, vmap, fr, data_map, st):
    if (items is None):
        return st
    elif (idx < 4):
        return xa_be_x64_store_mv_extra_typed(tail(items), al_wrap((idx + 1)), loc_map, vmap, fr, data_map, st)
    elif (not al_truthy(xa_be_x64_mv_off_ok_p(idx))):
        raise RuntimeError(("x64 MV return overflow: mv-roots max 4 qwords (TC 232..263), got idx " + str(idx)))
    else:
        it = head(items)
        op = head(it)
        box_p = al_equal(str(tail(it)), "val")
        gs_off = al_wrap((232 + al_wrap((8 * al_wrap((idx - 4))))))
        return xa_be_x64_store_mv_extra_typed(tail(items), al_wrap((idx + 1)), loc_map, vmap, fr, data_map, (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_x64_emit([71, gs_off, 11], __th_2)
                )(xa_be_x64_load_op_gpr(op, 11, loc_map, vmap, fr, box_p, data_map, __th_1))
        )(st))

# Check whether an AIR-L function is a host-ABI no-TC routine (explicit `no-tc` attr or `noguard` containing `call.ext.raw`),
# so `ret` omits the `gs:[224] = 0` multi-value marker clear that would fault on host `gs:`.
def xa_be_x64_insts_has_ext_raw_p(insts, i, n):
    if (i >= n):
        return None
    elif al_equal(str(xa_air_inst_op(xa_air_v_inst_at(insts, i))), "call.ext.raw"):
        return True
    else:
        return xa_be_x64_insts_has_ext_raw_p(insts, al_wrap((i + 1)), n)

# Scan blocks of air-fn for any call.ext.raw instruction.
def xa_be_x64_blks_has_ext_raw_p(blks, i, n):
    if (i >= n):
        return None
    else:
        insts = xa_air_blk_insts(xa_air_v_blk_at(blks, i))
        if al_truthy(xa_be_x64_insts_has_ext_raw_p(insts, 0, xa_air_v_ninsts(insts))):
            return True
        else:
            return xa_be_x64_blks_has_ext_raw_p(blks, al_wrap((i + 1)), n)

# Return true when air-fn executes on host gs: without an Alien TC (suppresses gs:[224] MV clear on ret).
def xa_be_x64_fn_no_tc_p(air_fn):
    attrs = xa_air_fn_attrs(air_fn)
    return al_or(
        xa_air_v_has_attr_p(attrs, "no-tc"),
        lambda: (
            (
                lambda blks:
                    xa_be_x64_blks_has_ext_raw_p(blks, 0, xa_air_v_nblks(blks))
            )(xa_air_fn_blocks(air_fn))
            if al_truthy(xa_air_v_has_attr_p(attrs, "noguard"))
            else None
        )
    )

# Emit a function `ret` terminator, placing scalar/FP return values in ABI registers and spilling multi-value
# returns >4 into thread-context `mv-roots` (gs:[232..256]).
def xa_be_x64_emit_ret(args, air_fn, ctx, st):
    fr = al_at(ctx, 4)
    loc_map = al_at(ctx, 2)
    vmap = al_at(ctx, 3)
    data_map = al_at(ctx, 1)
    valtbl = xa_air_fn_valtbl(air_fn)
    no_tc_p = xa_be_x64_fn_no_tc_p(air_fn)
    raw_mv_p = xa_air_int_fn_raw_mv_p(air_fn)
    win64_p = (
        (xa_tgt_win64_abi_p(al_at(ctx, 13)) if (not (al_at(ctx, 13) is None)) else None)
        if (al_len(ctx) > 13)
        else None
    )
    part = xa_be_x64_partition_ret_args(args, xa_air_fn_rets(air_fn), valtbl, None, None)
    gpr_items = head(part)
    fp_items = tail(part)
    nf = xa_list_len(fp_items)
    ng = xa_list_len(gpr_items)
    _fp_chk = (raise_err(("x64 raw-mv ret overflow: ng=" + (str(ng) + (" nf=" + str(nf))))) if (al_truthy(raw_mv_p) and
        ((nf > xa_be_x64_raw_mv_fp_limit(win64_p)) or (ng > 4) or (al_wrap((ng + nf)) > 8))) else (raise_err(("x64 ret FP overflow: max 8 FP/SIMD return regs, got " + str(nf))) if (not al_truthy(xa_be_x64_fp_ret_count_ok_p(nf))) else None))
    tfp = ["xmm0", "xmm1", "xmm2", "xmm3", "xmm4", "xmm5", "xmm6", "xmm7"]
    fp_sp = (
        cons(None, None)
        if (fp_items is None)
        else xa_be_x64_typed_reg_pairs(fp_items, tfp, True, vmap, loc_map, None, None)
    )
    fp_movs = (None if (head(fp_sp) is None) else xa_air_ra_resolve_parcopy(head(fp_sp), "r11"))
    st_fp = (
        raise_err(("Ret FP parcopy error: " + nth(1, fp_movs)))
        if (pairp(fp_movs) and al_eq(head(fp_movs), sym("err")))
        else (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_x64_load_imm_typed_args(tail(fp_sp), loc_map, vmap, fr, data_map, __th_2)
                )(xa_be_x64_emit_parcopy_movs(fp_movs, fr, __th_1))
        )(st)
    )
    if al_num_eq(ng, 0):
        st1 = xa_be_x64_emit([4, 0, 7], st_fp)
        __th_1 = (st1 if (al_truthy(no_tc_p) or al_truthy(raw_mv_p)) else xa_be_x64_emit([150, 224, 0], st1))
        __th_2 = xa_be_x64_emit_prof_exit(fr, __th_1)
        __th_3 = xa_be_x64_emit_epilogue(fr, __th_2)
        return xa_be_x64_emit([21], __th_3)
    elif al_num_eq(ng, 1):
        it0 = head(gpr_items)
        a0 = head(it0)
        box0 = al_equal(str(tail(it0)), "val")
        st1 = xa_be_x64_load_op_gpr(a0, 0, loc_map, vmap, fr, box0, data_map, st_fp)
        __th_1 = (st1 if (al_truthy(no_tc_p) or al_truthy(raw_mv_p)) else xa_be_x64_emit([150, 224, 0], st1))
        __th_2 = xa_be_x64_emit_prof_exit(fr, __th_1)
        __th_3 = xa_be_x64_emit_epilogue(fr, __th_2)
        return xa_be_x64_emit([21], __th_3)
    else:
        st1 = (
            st_fp
            if al_truthy(raw_mv_p)
            else xa_be_x64_store_mv_extra_typed(gpr_items, 0, loc_map, vmap, fr, data_map, st_fp)
        )
        mv_pairs = xa_be_x64_typed_reg_pairs(gpr_items, ["rax", "rdx", "rcx", "r8"], None, vmap, loc_map, None, None)
        reg_pairs = head(mv_pairs)
        imm_items = tail(mv_pairs)
        movs = (None if (reg_pairs is None) else xa_air_ra_resolve_parcopy(reg_pairs, "r11"))
        st2 = (
            raise_err(("Ret MV parcopy error: " + nth(1, movs)))
            if (pairp(movs) and al_eq(head(movs), sym("err")))
            else xa_be_x64_emit_parcopy_movs(movs, fr, st1)
        )
        st3 = xa_be_x64_load_imm_typed_args(imm_items, loc_map, vmap, fr, data_map, st2)
        frameless_p = xa_be_x64_fr_frameless_p(fr)
        st4 = (
            st3
            if (al_truthy(no_tc_p) or al_truthy(raw_mv_p))
            else (
                lambda __th_1:
                    (
                        lambda __th_2:
                            (
                                lambda __th_3:
                                    (
                                        lambda __th_4:
                                            xa_be_x64_emit([71, 224, 11], __th_4)
                                    )(xa_be_x64_emit(([14, 11, 4, 8] if al_truthy(frameless_p) else [14, 11, 5, 16]), __th_3))
                            )(xa_be_x64_emit([71, 216, 11], __th_2))
                    )(xa_be_x64_emit([4, 11, ng], __th_1))
            )(st3)
        )
        __th_1 = st4
        __th_2 = xa_be_x64_emit_prof_exit(fr, __th_1)
        __th_3 = xa_be_x64_emit_epilogue(fr, __th_2)
        return xa_be_x64_emit([21], __th_3)

# Store extra multi-value catch-ret operands (index >= 4) into thread-context mv-roots (gs:[232..256]).
def xa_be_x64_store_mv_extra(args, idx, box_p, loc_map, vmap, fr, data_map, st):
    if (args is None):
        return st
    elif (idx < 4):
        return xa_be_x64_store_mv_extra(tail(args), al_wrap((idx + 1)), box_p, loc_map, vmap, fr, data_map, st)
    elif (not al_truthy(xa_be_x64_mv_off_ok_p(idx))):
        raise RuntimeError(("x64 MV catch-ret overflow: mv-roots max 4 qwords (TC 232..263), got idx " + str(idx)))
    else:
        gs_off = al_wrap((232 + al_wrap((8 * al_wrap((idx - 4))))))
        return xa_be_x64_store_mv_extra(tail(args), al_wrap((idx + 1)), box_p, loc_map, vmap, fr, data_map, (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_x64_emit([71, gs_off, 11], __th_2)
                )(xa_be_x64_load_op_gpr(head(args), 11, loc_map, vmap, fr, box_p, data_map, __th_1))
        )(st))

# Partition operands for MV catch-ret or l.sys into fixed-register parcopy pairs and immediate items.
def xa_be_x64_mv_reg_pairs_typed(args, regs, box_p, loc_map, vmap, reg_acc, imm_acc):
    if ((args is None) or (regs is None)):
        return cons(reverse(reg_acc), reverse(imm_acc))
    else:
        op = head(args)
        rname = head(regs)
        if al_eq(xa_air_v_op_tag(op), sym("var")):
            loc = loc_map.get(xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(op)))
            return xa_be_x64_mv_reg_pairs_typed(tail(args), tail(regs), box_p, loc_map, vmap, cons(cons(rname, loc), reg_acc), imm_acc)
        else:
            return xa_be_x64_mv_reg_pairs_typed(tail(args), tail(regs), box_p, loc_map, vmap, reg_acc, cons([rname, op, box_p, "val"], imm_acc))

# Forward an active multi-value return across a frame-retaining tailcall by re-stamping
# gs:[224] with the caller's expected rsp before running epilogue and `ret`.
def xa_be_x64_emit_mv_fwd_epilogue(fr, st):
    lskip_r = xa_be_x64_new_lbl(".Lmvfw_", st)
    lskip = head(lskip_r)
    __th_1 = tail(lskip_r)
    __th_2 = xa_be_x64_emit([70, 9, 224], __th_1)
    __th_3 = xa_be_x64_emit([22, 9, 4], __th_2)
    __th_4 = xa_be_x64_emit([5, "ne", lskip], __th_3)
    __th_5 = xa_be_x64_emit([14, 9, 5, 16], __th_4)
    __th_6 = xa_be_x64_emit([71, 224, 9], __th_5)
    __th_7 = xa_be_x64_emit([0, lskip], __th_6)
    __th_8 = xa_be_x64_emit_prof_exit(fr, __th_7)
    __th_9 = xa_be_x64_emit_epilogue(fr, __th_8)
    return xa_be_x64_emit([21], __th_9)

# Map an AIR tailcall `(attr ret-guard <kind>)` attribute to its x86-64 `rt_tail_guard` descriptor code (0..23), or nil.
def xa_be_x64_retguard_code(attrs):
    a = xa_air_v_get_attr(attrs, "ret-guard")
    if (a is None):
        return None
    else:
        match tail(a):
            case "any":
                return 0
            case "fix":
                return 1
            case "f64":
                return 2
            case "string" | "str":
                return 3
            case "symbol" | "sym":
                return 4
            case "pair":
                return 5
            case "list":
                return 6
            case "vec":
                return 7
            case "map":
                return 8
            case "closure" | "clo" | "fn":
                return 9
            case "slice":
                return 10
            case "pid":
                return 11
            case "i64-vec":
                return 12
            case "f64-vec":
                return 13
            case "f32-vec":
                return 14
            case "i32-vec":
                return 15
            case "u8-vec":
                return 16
            case "number":
                return 17
            case "bigint":
                return 18
            case "future":
                return 19
            case "raw-f64-struct":
                return 20
            case "raw-i64-struct":
                return 21
            case "ext-bytes":
                return 22
            case "mut-bytes":
                return 23
            case _:
                return None

# Lower tailcall.clo: inline tag-4/arity check + true tail jump (or rt_tail_guard) for matching closures,
# falling back to GC-staged rt_call_clo + MV-forwarding or ret-guard epilogue for variadic or mismatched calls.
def xa_be_x64_emit_tailcall_clo(args, attrs, air_fn, ctx, st):
    op_clo = head(args)
    cargs = tail(args)
    argc = xa_list_len(cargs)
    fr = al_at(ctx, 4)
    loc_map = al_at(ctx, 2)
    vmap = al_at(ctx, 3)
    data_map = al_at(ctx, 1)
    valtbl = xa_air_fn_valtbl(air_fn)
    tg = xa_be_x64_retguard_code(attrs)
    lslow_r = xa_be_x64_new_lbl(".Ltcslw_", st)
    lslow = head(lslow_r)
    st0 = tail(lslow_r)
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
                                            (
                                                lambda __th_6:
                                                    (
                                                        lambda __th_7:
                                                            (
                                                                lambda __th_8:
                                                                    xa_be_x64_emit([5, "ne", lslow], __th_8)
                                                            )(xa_be_x64_emit([10, 11, argc], __th_7))
                                                    )(xa_be_x64_emit([2, 11, 11, 12], __th_6))
                                            )(xa_be_x64_load_op_gpr(op_clo, 11, loc_map, vmap, fr, None, data_map, __th_5))
                                    )(xa_be_x64_emit([5, "ne", lslow], __th_4))
                            )(xa_be_x64_emit([10, 11, 4], __th_3))
                    )(xa_be_x64_emit([31, 11, 7], __th_2))
            )(xa_be_x64_load_op_gpr(op_clo, 11, loc_map, vmap, fr, None, data_map, __th_1))
    )(st0)
    clo_pair = (
        [cons("r10", loc_map.get(xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(op_clo))))]
        if al_eq(xa_air_v_op_tag(op_clo), sym("var"))
        else None
    )
    st2 = xa_be_x64_emit_fixed_args_setup(cargs, clo_pair, valtbl, loc_map, vmap, fr, data_map, st1)
    st3 = (
        st2
        if al_eq(xa_air_v_op_tag(op_clo), sym("var"))
        else xa_be_x64_load_op_gpr(op_clo, 10, loc_map, vmap, fr, None, data_map, st2)
    )
    st4a = (
        lambda __th_1:
            (
                lambda __th_2:
                    (lambda __th_3: xa_be_x64_emit([2, 11, 10, 4], __th_3))(xa_be_x64_emit_epilogue(fr, __th_2))
            )(xa_be_x64_emit_prof_exit(fr, __th_1))
    )(st3)
    st4 = (
        xa_be_x64_emit([60, 11], st4a)
        if (tg is None)
        else (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_x64_emit([7, "rt_tail_guard"], __th_2)
                )(xa_be_x64_emit([4, 0, tg], __th_1))
        )(st4a)
    )
    st5 = (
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
                                                                            xa_be_x64_scrub_stage_slots(argc, fr, __th_9)
                                                                    )(xa_be_x64_emit([9, "rt_call_clo"], __th_8))
                                                            )(xa_be_x64_emit([71, 224, 11], __th_7))
                                                    )(xa_be_x64_emit([4, 11, 0], __th_6))
                                            )(xa_be_x64_emit(
                                                    ([4, 2, 0] if al_num_eq(argc, 0) else [14, 2, 5, xa_be_x64_stage_argv_off(fr, argc)]),
                                                    __th_5
                                                ))
                                    )(xa_be_x64_emit([4, 6, argc], __th_4))
                            )(xa_be_x64_load_op_gpr(op_clo, 7, loc_map, vmap, fr, None, data_map, __th_3))
                    )(xa_be_x64_stage_argv_loop(cargs, 0, argc, fr, loc_map, vmap, data_map, __th_2))
            )(xa_be_x64_emit([0, lslow], __th_1))
    )(st4)
    if (tg is None):
        return xa_be_x64_emit_mv_fwd_epilogue(fr, st5)
    else:
        __th_1 = st5
        __th_2 = xa_be_x64_emit([4, 11, tg], __th_1)
        __th_3 = xa_be_x64_emit([9, "rt_tail_guard_chk"], __th_2)
        __th_4 = xa_be_x64_emit_prof_exit(fr, __th_3)
        __th_5 = xa_be_x64_emit_epilogue(fr, __th_4)
        return xa_be_x64_emit([21], __th_5)

# Lower a sparse `switch` terminator as a linear chain of compare-and-branch arm checks.
def xa_be_x64_emit_switch_arms(src_bid, op_scrut, scrut_val_p, arms, def_bref, next_bid, air_fn, ctx, st):
    if (arms is None):
        return xa_be_x64_emit_jump_to_bref(src_bid, def_bref, next_bid, air_fn, ctx, st)
    else:
        arm = head(arms)
        key = xa_air_v_op_arg1(arm)
        bref = xa_air_v_op_arg2(arm)
        bname = xa_air_v_op_arg1(bref)
        dst_bid = (al_at(ctx, 7)).get(bname)
        dst_lbl = xa_be_x64_block_label(al_at(ctx, 6), dst_bid)
        fr = al_at(ctx, 4)
        loc_map = al_at(ctx, 2)
        vmap = al_at(ctx, 3)
        data_map = al_at(ctx, 1)
        key_op = ([sym("imm-sym"), key] if stringp(key) else ([sym("imm-i"), key] if al_truthy(scrut_val_p) else [sym("imm-i"), key]))
        sg = (
            xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_scrut), loc_map, vmap, fr))
            if al_eq(xa_air_v_op_tag(op_scrut), sym("var"))
            else -1
        )
        movs = xa_be_x64_bref_edge_movs(bref, air_fn, ctx)
        has_ec = al_or(
            xa_be_x64_edge_has_const_p(xa_air_v_op_arg2(bref)),
            lambda: (pairp(movs) or pairp(xa_be_x64_backedge_scrub_locs(bref, air_fn, ctx)))
        )
        st_cmp = ((
            lambda kval:
                xa_be_x64_emit([10, sg, kval], st)
        )(((key * 8) if al_truthy(scrut_val_p) else key)) if ((sg >= 0) and
            numberp(key) and
            al_truthy((
                lambda kval:
                    (xa_be_x64_i32_fits(kval) if (not (kval is None)) else None)
            )((
                    ((key * 8) if al_truthy(xa_be_x64_fixnum_fits(key)) else None)
                    if al_truthy(scrut_val_p)
                    else key
                )))) else ((
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_x64_emit([22, sg, 11], __th_2)
                )(xa_be_x64_load_const_reg(key_op, 11, scrut_val_p, data_map, __th_1))
        )(st) if (sg >= 0) else (
            lambda t0, tmp0:
                (
                    lambda __th_1:
                        (
                            lambda __th_2:
                                (
                                    lambda __th_3:
                                        (
                                            lambda __th_4:
                                                (lambda __th_5: xa_be_x64_emit([2, t0, 5, tmp0], __th_5))(xa_be_x64_emit([22, t0, 11], __th_4))
                                        )(xa_be_x64_load_const_reg(key_op, 11, scrut_val_p, data_map, __th_3))
                                )(xa_be_x64_load_op_gpr(op_scrut, t0, loc_map, vmap, fr, None, data_map, __th_2))
                        )(xa_be_x64_emit([3, 5, tmp0, t0], __th_1))
                )(st)
        )(xa_be_x64_pick_gpr_temp(None), xa_be_x64_fr_tmp0(fr))))
        if (not al_truthy(has_ec)):
            return xa_be_x64_emit_switch_arms(src_bid, op_scrut, scrut_val_p, tail(arms), def_bref, next_bid, air_fn, ctx, xa_be_x64_emit([5, "e", dst_lbl], st_cmp))
        else:
            lnxt_r = xa_be_x64_new_lbl(".Lswn_", st_cmp)
            lnxt = head(lnxt_r)
            st2 = (
                lambda __th_1:
                    (
                        lambda __th_2:
                            (
                                lambda __th_3:
                                    (lambda __th_4: xa_be_x64_emit([0, lnxt], __th_4))(xa_be_x64_emit([7, dst_lbl], __th_3))
                            )(xa_be_x64_emit_edge_copies_movs(movs, bref, air_fn, ctx, __th_2))
                    )(xa_be_x64_emit([5, "ne", lnxt], __th_1))
            )(tail(lnxt_r))
            return xa_be_x64_emit_switch_arms(src_bid, op_scrut, scrut_val_p, tail(arms), def_bref, next_bid, air_fn, ctx, st2)

# Collect the block ids a switch's arms reach directly (resolved through bjoin-m): the first arm per key whose edge
# needs no constant or move copies, matching xa-be-x64-jtbl-prep-arms; returns (cons seen-keys target-set).
def xa_be_x64_jtbl_collect_arms(arms, bmap, bjoin_m, air_fn, ctx0, seen, acc):
    if (arms is None):
        return cons(seen, acc)
    else:
        key = xa_air_v_op_arg1(head(arms))
        bref0 = xa_air_v_op_arg2(head(arms))
        bref = (bref0 if (bjoin_m is None) else xa_be_x64_resolve_bref(bref0, bjoin_m, 6))
        bid = bmap.get(xa_air_v_op_arg1(bref))
        direct_p = (
            al_bool((not (key in seen))) and
            al_bool((not al_truthy(xa_be_x64_bref_has_copies_p(bref, air_fn, ctx0))))
        )
        return xa_be_x64_jtbl_collect_arms(tail(arms), bmap, bjoin_m, air_fn, ctx0, map_put(seen, key, True), (
            acc
            if ((not al_truthy(direct_p)) or (bid is None) or (bid in acc))
            else map_put(acc, bid, True)
        ))

# Scan blocks for jump-table switch terminators and allocate one global `xjta_b_*` label per unique target block
# (starting with `xjta_` so `alien-ir-verify` resolves it as a jump-table target) with zero trampoline jumps.
def xa_be_x64_alloc_jtbl_blk_lbls_loop(bids, lbl_m, cmod):
    if (bids is None):
        return cons(lbl_m, cmod)
    else:
        bid = head(bids)
        lp = xa_cmod_next_id(cmod)
        cm1 = tail(lp)
        jbl = xa_obj_sym("xjta_b_", head(lp), cm1)
        return xa_be_x64_alloc_jtbl_blk_lbls_loop(tail(bids), map_put(lbl_m, bid, jbl), cm1)

# Scan emitted blocks of `air-fn` for the blocks dense switch jump tables reference directly in .data (copy-free arms
# and copy-free defaults of gapped tables only, so no alias is emitted unreferenced).
def xa_be_x64_scan_jtbl_targets(ord, blks, valtbl, bmap, bjoin_m, air_fn, ctx0, acc):
    if (ord is None):
        return acc
    else:
        blk = xa_air_v_blk_at(blks, head(ord))
        tm = xa_air_blk_term(blk)
        if ((not (tm is None)) and
            al_truthy((lambda top: (al_eq(top, sym("switch")) or al_equal(str(top), "switch")))(xa_air_term_op(tm)))):
            jinfo = xa_be_x64_switch_jtbl_info_fn(air_fn, xa_air_term_args(tm), valtbl)
            if (jinfo is None):
                return xa_be_x64_scan_jtbl_targets(tail(ord), blks, valtbl, bmap, bjoin_m, air_fn, ctx0, acc)
            else:
                ar = xa_be_x64_jtbl_collect_arms(nth(4, jinfo), bmap, bjoin_m, air_fn, ctx0, {}, acc)
                seen = head(ar)
                acc1 = tail(ar)
                has_gap = al_bool((al_len(seen) < nth(3, jinfo)))
                dbref0 = nth(5, jinfo)
                dbref = (dbref0 if (bjoin_m is None) else xa_be_x64_resolve_bref(dbref0, bjoin_m, 6))
                dbid = bmap.get(xa_air_v_op_arg1(dbref))
                acc2 = (
                    acc1
                    if ((not al_truthy(has_gap)) or
                        (dbid is None) or
                        (dbid in acc1) or
                        al_truthy(xa_be_x64_bref_has_copies_p(dbref, air_fn, ctx0)))
                    else map_put(acc1, dbid, True)
                )
                return xa_be_x64_scan_jtbl_targets(tail(ord), blks, valtbl, bmap, bjoin_m, air_fn, ctx0, acc2)
        else:
            return xa_be_x64_scan_jtbl_targets(tail(ord), blks, valtbl, bmap, bjoin_m, air_fn, ctx0, acc)

# Allocate global `xjta_b_*` entry alias labels for exactly the blocks a dense jump table references directly in .data.
# `ctx0` is the emission context without its alias map, enough to compute edge copies.
def xa_be_x64_alloc_jtbl_blk_lbls(air_fn, emit_ord, bmap, bjoin_m, ctx0, cmod):
    blks = xa_air_fn_blocks(air_fn)
    tset = xa_be_x64_scan_jtbl_targets(emit_ord, blks, xa_air_fn_valtbl(air_fn), bmap, bjoin_m, air_fn, ctx0, {})
    if al_num_eq(al_len(tset), 0):
        return cons(None, cmod)
    else:
        return xa_be_x64_alloc_jtbl_blk_lbls_loop(map_keys(tset), {}, cmod)

# Assign jump-table targets for each distinct switch key (keeping first arm on duplicates):
# copy-free arms point straight to the target block's global `xjta_b_*` alias with zero trampoline.
def xa_be_x64_jtbl_prep_arms(src_bid, arms, kmap, tramps, air_fn, ctx, st):
    if (arms is None):
        return [kmap, reverse(tramps), st]
    else:
        arm = head(arms)
        key = xa_air_v_op_arg1(arm)
        bref0 = xa_air_v_op_arg2(arm)
        if (key in kmap):
            return xa_be_x64_jtbl_prep_arms(src_bid, tail(arms), kmap, tramps, air_fn, ctx, st)
        else:
            bjoin_m = al_at(ctx, 9)
            bref = (bref0 if (bjoin_m is None) else xa_be_x64_resolve_bref(bref0, bjoin_m, 6))
            bname = xa_air_v_op_arg1(bref)
            dst_bid = (al_at(ctx, 7)).get(bname)
            dst_lbl = xa_be_x64_block_label(al_at(ctx, 6), dst_bid)
            jbl = (
                (al_at(ctx, 12)).get(dst_bid)
                if ((al_len(ctx) > 12) and (not (al_at(ctx, 12) is None)))
                else None
            )
            movs = xa_be_x64_bref_edge_movs(bref, air_fn, ctx)
            has_ec = al_or(
                xa_be_x64_edge_has_const_p(xa_air_v_op_arg2(bref)),
                lambda: (pairp(movs) or pairp(xa_be_x64_backedge_scrub_locs(bref, air_fn, ctx)))
            )
            if ((not al_truthy(has_ec)) and (not (jbl is None))):
                return xa_be_x64_jtbl_prep_arms(src_bid, tail(arms), map_put(kmap, key, jbl), tramps, air_fn, ctx, st)
            else:
                lp = xa_be_x64_new_data_lbl("xjta_", st)
                tlbl = head(lp)
                return xa_be_x64_jtbl_prep_arms(src_bid, tail(arms), map_put(kmap, key, tlbl), cons([tlbl, bref, dst_lbl], tramps), air_fn, ctx, tail(lp))

# Emit contiguous 8-byte label relocation entries in .data for a dense switch jump table.
def xa_be_x64_emit_jtbl_data(cur, lim, kmap, def_target, cm):
    if (cur >= lim):
        return cm
    else:
        hit = kmap.get(cur)
        return xa_be_x64_emit_jtbl_data((cur + 1), lim, kmap, def_target, xa_cmod_emit_data([47, (def_target if (hit is None) else hit)], cm))

# Emit per-arm jump-table landing pads that execute SSA edge copies before jumping to the target block.
def xa_be_x64_emit_jtbl_tramps(src_bid, tramps, air_fn, ctx, st):
    if (tramps is None):
        return st
    else:
        tr = head(tramps)
        tlbl = nth(0, tr)
        bref = nth(1, tr)
        dst_lbl = nth(2, tr)
        st1 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                xa_be_x64_emit([7, dst_lbl], __th_3)
                        )(xa_be_x64_emit_edge_copies(src_bid, bref, air_fn, ctx, __th_2))
                )(xa_be_x64_emit([0, tlbl], __th_1))
        )(st)
        return xa_be_x64_emit_jtbl_tramps(src_bid, tail(tramps), air_fn, ctx, st1)

# Lower a dense integer `switch` into an O(1) bounds-checked jump table (handling fixnum tag check/untag
# for val scrutinees, indirect `jmp r11`, direct copy-free targets, and safe temp restoration).
def xa_be_x64_emit_switch_jtbl(src_bid, info, next_bid, air_fn, ctx, st):
    op_scrut = nth(0, info)
    scrut_val_p = nth(1, info)
    mn = nth(2, info)
    span = nth(3, info)
    arms = nth(4, info)
    def_bref0 = nth(5, info)
    bjoin_m = al_at(ctx, 9)
    def_bref = (def_bref0 if (bjoin_m is None) else xa_be_x64_resolve_bref(def_bref0, bjoin_m, 6))
    fr = al_at(ctx, 4)
    loc_map = al_at(ctx, 2)
    vmap = al_at(ctx, 3)
    data_map = al_at(ctx, 1)
    bmap = al_at(ctx, 7)
    blk_lbl_map = al_at(ctx, 6)
    def_bid = bmap.get(xa_air_v_op_arg1(def_bref))
    def_lbl = xa_be_x64_block_label(blk_lbl_map, def_bid)
    def_jbl = (
        (al_at(ctx, 12)).get(def_bid)
        if ((al_len(ctx) > 12) and (not (al_at(ctx, 12) is None)))
        else None
    )
    def_has_ec = xa_be_x64_bref_has_copies_p(def_bref, air_fn, ctx)
    sg = (
        xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_scrut), loc_map, vmap, fr))
        if al_eq(xa_air_v_op_tag(op_scrut), sym("var"))
        else -1
    )
    direct_reg_p = (
        al_bool(al_num_eq(mn, 0)) and
        (
            al_bool((not al_truthy(scrut_val_p))) and
            (
                al_bool((sg >= 0)) and
                (al_bool((not al_num_eq(sg, 11))) and al_bool((not al_num_eq((sg & 7), 4))))
            )
        )
    )
    dl_r = (cons(None, st) if al_truthy(direct_reg_p) else xa_be_x64_new_lbl(".Lswdr_", st))
    def_entry = head(dl_r)
    pr = xa_be_x64_jtbl_prep_arms(src_bid, arms, {}, None, air_fn, ctx, tail(dl_r))
    kmap = nth(0, pr)
    tramps = nth(1, pr)
    st1 = nth(2, pr)
    has_gap = al_bool((al_len(kmap) < span))
    direct_def_p = (
        (al_bool((not al_truthy(def_has_ec))) and al_bool((not (def_jbl is None))))
        if al_truthy(has_gap)
        else al_bool((not al_truthy(def_has_ec)))
    )
    dt_r = (cons((def_jbl if al_truthy(has_gap) else def_lbl), st1) if al_truthy(direct_def_p) else (xa_be_x64_new_data_lbl("xjtd_", st1) if al_truthy(has_gap) else xa_be_x64_new_lbl(".Lswd_", st1)))
    def_target = head(dt_r)
    jlp = xa_be_x64_new_data_lbl("xjtbl_", tail(dt_r))
    jtbl_lbl = head(jlp)
    st2 = tail(jlp)
    cm1 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            xa_be_x64_emit_jtbl_data(mn, (mn + span), kmap, def_target, __th_3)
                    )(xa_cmod_emit_data([0, jtbl_lbl], __th_2))
            )(xa_cmod_emit_data([50], __th_1))
    )(nth(2, st2))
    st3 = [nth(0, st2), nth(1, st2), cm1]
    if al_truthy(direct_reg_p):
        st4 = (
            st3
            if al_truthy(xa_be_x64_switch_masked_p(air_fn, src_bid, xa_air_v_op_arg1(op_scrut), span))
            else xa_be_x64_emit_seq([[10, sg, span], [5, "ae", (def_lbl if al_truthy(direct_def_p) else def_target)]], st3)
        )
        st5 = xa_be_x64_emit_jtbl_tramps(src_bid, tramps, air_fn, ctx, xa_be_x64_emit_seq([[15, 11, jtbl_lbl], [44, 11, 11, sg], [60, 11]], st4))
        if al_truthy(direct_def_p):
            return st5
        else:
            return xa_be_x64_emit_jump_to_bref(src_bid, def_bref, next_bid, air_fn, ctx, xa_be_x64_emit([0, def_target], st5))
    else:
        return xa_be_x64_emit_switch_jtbl_tmp(src_bid, op_scrut, scrut_val_p, mn, span, def_bref, def_entry, def_target, direct_def_p, jtbl_lbl, tramps, next_bid, air_fn, ctx, st3)

# General jump-table dispatch: loads the scrutinee into a saved temp, untags/rebases it, bounds-checks against the
# span and restores the temp on both the table and default paths.
def xa_be_x64_emit_switch_jtbl_tmp(src_bid, op_scrut, scrut_val_p, mn, span, def_bref, def_entry, def_target, direct_def_p, jtbl_lbl, tramps, next_bid, air_fn, ctx, st3):
    fr = al_at(ctx, 4)
    loc_map = al_at(ctx, 2)
    vmap = al_at(ctx, 3)
    data_map = al_at(ctx, 1)
    t0 = xa_be_x64_pick_gpr_temp(None)
    tmp0 = xa_be_x64_fr_tmp0(fr)
    st4 = (
        lambda __th_1:
            (
                lambda __th_2:
                    xa_be_x64_load_op_gpr(op_scrut, t0, loc_map, vmap, fr, None, data_map, __th_2)
            )(xa_be_x64_emit([3, 5, tmp0, t0], __th_1))
    )(st3)
    st5 = (
        (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                xa_be_x64_emit([36, t0, 3], __th_3)
                        )(xa_be_x64_emit([5, "ne", def_entry], __th_2))
                )(xa_be_x64_emit([13, t0, 7], __th_1))
        )(st4)
        if al_truthy(scrut_val_p)
        else st4
    )
    st6 = (st5 if al_num_eq(mn, 0) else (xa_be_x64_emit([12, t0, mn], st5) if al_truthy(xa_be_x64_i32_fits(mn)) else (
        lambda __th_1:
            (lambda __th_2: xa_be_x64_emit([24, t0, 11], __th_2))(xa_be_x64_emit([4, 11, mn], __th_1))
    )(st5)))
    st7 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            xa_be_x64_emit_seq([[0, def_entry], [2, t0, 5, tmp0]], __th_3)
                    )(xa_be_x64_emit_jtbl_tramps(src_bid, tramps, air_fn, ctx, __th_2))
            )(xa_be_x64_emit_seq([
                    [10, t0, span],
                    [5, "ae", def_entry],
                    [15, 11, jtbl_lbl],
                    [44, 11, 11, t0],
                    [2, t0, 5, tmp0],
                    [60, 11]
                ], __th_1))
    )(st6)
    st8 = (st7 if al_truthy(direct_def_p) else xa_be_x64_emit([0, def_target], st7))
    return xa_be_x64_emit_jump_to_bref(src_bid, def_bref, next_bid, air_fn, ctx, st8)

# True when switch scrutinee `nm` is defined in block `bid` by `l.and` with a constant mask in [0, span), so the
# table index is always in range and its bounds check is redundant.
def xa_be_x64_switch_masked_p(air_fn, bid, nm, span):
    insts = xa_air_blk_insts(xa_air_v_blk_at(xa_air_fn_blocks(air_fn), bid))
    return xa_be_x64_switch_masked_loop(insts, al_wrap((xa_air_v_ninsts(insts) - 1)), nm, span)

# Scans a block backwards for the definition of `nm` (see xa-be-x64-switch-masked-p). Narrow results are kept
# sign-extended in their 64-bit register, so the mask must also clear the type's sign bit (i8 needs a mask below
# 128; i16/i32/i64 are covered by span <= 256); other result types never qualify.
def xa_be_x64_switch_masked_loop(insts, i, nm, span):
    if (i < 0):
        return None
    else:
        ins = xa_air_v_inst_at(insts, i)
        dsts = xa_air_inst_dsts(ins)
        if (pairp(dsts) and al_equal(xa_air_v_dst_name(head(dsts)), nm)):
            args = xa_air_inst_args(ins)
            a1 = (nth(1, args) if (pairp(args) and pairp(tail(args))) else None)
            m = (xa_air_v_op_arg1(a1) if (pairp(a1) and al_eq(xa_air_v_op_tag(a1), sym("imm-i"))) else None)
            dty = str(xa_air_v_dst_type(head(dsts)))
            lim = (span if (al_equal(dty, "i64") or al_equal(dty, "i32") or al_equal(dty, "i16")) else ((span if (span < 128) else 128) if al_equal(dty, "i8") else 0))
            return (
                al_equal(str(xa_air_inst_op(ins)), "l.and") and
                (numberp(m) and (al_bool((m >= 0)) and al_bool((m < lim))))
            )
        else:
            return xa_be_x64_switch_masked_loop(insts, al_wrap((i - 1)), nm, span)

# Return the logical inverse of an x86-64 condition code (e.g. "e" <-> "ne", "l" <-> "ge").
def xa_be_x64_invert_cc(cc):
    match cc:
        case "e":
            return "ne"
        case "ne":
            return "e"
        case "l":
            return "ge"
        case "ge":
            return "l"
        case "le":
            return "g"
        case "g":
            return "le"
        case "b":
            return "ae"
        case "ae":
            return "b"
        case "be":
            return "a"
        case "a":
            return "be"
        case "o":
            return "no"
        case "no":
            return "o"
        case "s":
            return "ns"
        case "ns":
            return "s"
        case _:
            raise RuntimeError(("x64: cannot invert condition code " + str(cc)))

# Emit a cold out-of-line edge-copy stub into `cold-acc` and return the updated codegen state.
def xa_be_x64_emit_cold_edge_stub(lbl, movs, bref, tgt_lbl, air_fn, ctx, st):
    sc0 = [cons([0, lbl], nth(1, st)), nth(0, st), nth(2, st)]
    sc1 = xa_be_x64_emit_edge_copies_movs(movs, bref, air_fn, ctx, sc0)
    sc2 = xa_be_x64_emit([7, tgt_lbl], sc1)
    return [nth(1, sc2), nth(0, sc2), nth(2, sc2)]

# True when block `bid` is a loop header (`"loop-header"` attr), so edge copies targeting it stay inline.
# local
def xa_be_x64_blk_lh_p(air_fn, bid):
    if (bid < 0):
        return None
    else:
        battrs = xa_air_blk_attrs(xa_air_v_blk_at(xa_air_fn_blocks(air_fn), bid))
        return (xa_air_v_has_attr_p(battrs, "loop-header") if pairp(battrs) else None)

# Emit a conditional branch from live RFLAGS with fallthrough optimization and out-of-line cold edge-copy stubs
# whenever the copy-free arm falls straight through to `next-bid` (keeping hot loop back-edge copies inline).
def xa_be_x64_emit_cc_br(cc, bid, tbref0, fbref0, next_bid, air_fn, ctx, st):
    blk_lbl_map = al_at(ctx, 6)
    bmap = al_at(ctx, 7)
    bjoin_m = al_at(ctx, 9)
    tbref = (tbref0 if (bjoin_m is None) else xa_be_x64_resolve_bref(tbref0, bjoin_m, 6))
    fbref = (fbref0 if (bjoin_m is None) else xa_be_x64_resolve_bref(fbref0, bjoin_m, 6))
    tbid = bmap.get(xa_air_v_op_arg1(tbref))
    fbid = bmap.get(xa_air_v_op_arg1(fbref))
    tlbl = xa_be_x64_block_label(blk_lbl_map, tbid)
    flbl = xa_be_x64_block_label(blk_lbl_map, fbid)
    tmovs = xa_be_x64_bref_edge_movs(tbref, air_fn, ctx)
    fmovs = xa_be_x64_bref_edge_movs(fbref, air_fn, ctx)
    tec_p = al_or(
        xa_be_x64_edge_has_const_p(xa_air_v_op_arg2(tbref)),
        lambda: (pairp(tmovs) or pairp(xa_be_x64_backedge_scrub_locs(tbref, air_fn, ctx)))
    )
    fec_p = al_or(
        xa_be_x64_edge_has_const_p(xa_air_v_op_arg2(fbref)),
        lambda: (pairp(fmovs) or pairp(xa_be_x64_backedge_scrub_locs(fbref, air_fn, ctx)))
    )
    t_lh = (True if al_num_eq(tbid, bid) else xa_be_x64_blk_lh_p(air_fn, tbid))
    f_lh = (True if al_num_eq(fbid, bid) else xa_be_x64_blk_lh_p(air_fn, fbid))
    inv_cc = xa_be_x64_invert_cc(cc)
    if ((not al_truthy(tec_p)) and (not al_truthy(fec_p))):
        if ((not (next_bid is None)) and al_num_eq(fbid, next_bid)):
            return xa_be_x64_emit([5, cc, tlbl], st)
        elif ((not (next_bid is None)) and al_num_eq(tbid, next_bid)):
            return xa_be_x64_emit([5, inv_cc, flbl], st)
        else:
            __th_1 = st
            __th_2 = xa_be_x64_emit([5, cc, tlbl], __th_1)
            return xa_be_x64_emit([7, flbl], __th_2)
    elif (al_truthy(tec_p) and (not al_truthy(fec_p))):
        if ((not (next_bid is None)) and
            al_num_eq(fbid, next_bid) and
            (not al_num_eq(tbid, fbid)) and
            ((not al_truthy(t_lh)) or al_truthy(f_lh))):
            lt_r = xa_be_x64_new_lbl(".Lbte_", st)
            lt = head(lt_r)
            st1 = xa_be_x64_emit([5, cc, lt], tail(lt_r))
            return xa_be_x64_emit_cold_edge_stub(lt, tmovs, tbref, tlbl, air_fn, ctx, st1)
        else:
            st1 = (
                lambda __th_1:
                    (
                        lambda __th_2:
                            xa_be_x64_emit_edge_copies_movs(tmovs, tbref, air_fn, ctx, __th_2)
                    )(xa_be_x64_emit([5, inv_cc, flbl], __th_1))
            )(st)
            if ((not (next_bid is None)) and al_num_eq(tbid, next_bid)):
                return st1
            else:
                return xa_be_x64_emit([7, tlbl], st1)
    elif ((not al_truthy(tec_p)) and al_truthy(fec_p)):
        if ((not (next_bid is None)) and
            al_num_eq(tbid, next_bid) and
            (not al_num_eq(tbid, fbid)) and
            ((not al_truthy(f_lh)) or al_truthy(t_lh))):
            lf_r = xa_be_x64_new_lbl(".Lbfe_", st)
            lf = head(lf_r)
            st1 = xa_be_x64_emit([5, inv_cc, lf], tail(lf_r))
            return xa_be_x64_emit_cold_edge_stub(lf, fmovs, fbref, flbl, air_fn, ctx, st1)
        else:
            st1 = (
                lambda __th_1:
                    (
                        lambda __th_2:
                            xa_be_x64_emit_edge_copies_movs(fmovs, fbref, air_fn, ctx, __th_2)
                    )(xa_be_x64_emit([5, cc, tlbl], __th_1))
            )(st)
            if ((not (next_bid is None)) and al_num_eq(fbid, next_bid)):
                return st1
            else:
                return xa_be_x64_emit([7, flbl], st1)
    else:
        lf_r = xa_be_x64_new_lbl(".Lbrf_", st)
        lf = head(lf_r)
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
                                                xa_be_x64_emit_edge_copies_movs(fmovs, fbref, air_fn, ctx, __th_5)
                                        )(xa_be_x64_emit([0, lf], __th_4))
                                )(xa_be_x64_emit([7, tlbl], __th_3))
                        )(xa_be_x64_emit_edge_copies_movs(tmovs, tbref, air_fn, ctx, __th_2))
                )(xa_be_x64_emit([5, inv_cc, lf], __th_1))
        )(tail(lf_r))
        if ((not (next_bid is None)) and al_num_eq(fbid, next_bid)):
            return st1
        else:
            return xa_be_x64_emit([7, flbl], st1)

# Emit the 2-branch RFLAGS sequence required for compound IEEE-754 predicates (oeq, une, ord, uno) after ucomisd.
def xa_be_x64_emit_fcmp2_br(pred, bid, tbref0, fbref0, next_bid, air_fn, ctx, st):
    blk_lbl_map = al_at(ctx, 6)
    bmap = al_at(ctx, 7)
    bjoin_m = al_at(ctx, 9)
    tbref = (tbref0 if (bjoin_m is None) else xa_be_x64_resolve_bref(tbref0, bjoin_m, 6))
    fbref = (fbref0 if (bjoin_m is None) else xa_be_x64_resolve_bref(fbref0, bjoin_m, 6))
    tbid = bmap.get(xa_air_v_op_arg1(tbref))
    fbid = bmap.get(xa_air_v_op_arg1(fbref))
    tlbl = xa_be_x64_block_label(blk_lbl_map, tbid)
    flbl = xa_be_x64_block_label(blk_lbl_map, fbid)
    tmovs = xa_be_x64_bref_edge_movs(tbref, air_fn, ctx)
    fmovs = xa_be_x64_bref_edge_movs(fbref, air_fn, ctx)
    tec_p = al_or(
        xa_be_x64_edge_has_const_p(xa_air_v_op_arg2(tbref)),
        lambda: (pairp(tmovs) or pairp(xa_be_x64_backedge_scrub_locs(tbref, air_fn, ctx)))
    )
    fec_p = al_or(
        xa_be_x64_edge_has_const_p(xa_air_v_op_arg2(fbref)),
        lambda: (pairp(fmovs) or pairp(xa_be_x64_backedge_scrub_locs(fbref, air_fn, ctx)))
    )
    tr_r = (xa_be_x64_new_lbl(".Lft_", st) if al_truthy(tec_p) else cons(tlbl, st))
    t_edge = head(tr_r)
    fr_r = (xa_be_x64_new_lbl(".Lff_", tail(tr_r)) if al_truthy(fec_p) else cons(flbl, tail(tr_r)))
    f_edge = head(fr_r)
    s0 = tail(fr_r)
    s1 = ((
        lambda __th_1:
            (
                lambda __th_2:
                    (lambda __th_3: xa_be_x64_emit([7, f_edge], __th_3))(xa_be_x64_emit([5, "e", t_edge], __th_2))
            )(xa_be_x64_emit([5, "b", f_edge], __th_1))
    )(s0) if (al_equal(pred, "oeq") or al_equal(pred, "eq")) else ((
        lambda __th_1:
            (
                lambda __th_2:
                    (lambda __th_3: xa_be_x64_emit([7, f_edge], __th_3))(xa_be_x64_emit([5, "b", t_edge], __th_2))
            )(xa_be_x64_emit([5, "ne", t_edge], __th_1))
    )(s0) if (al_equal(pred, "une") or al_equal(pred, "ne")) else ((
        lambda __th_1:
            (
                lambda __th_2:
                    (lambda __th_3: xa_be_x64_emit([7, f_edge], __th_3))(xa_be_x64_emit([5, "ae", t_edge], __th_2))
            )(xa_be_x64_emit([5, "ne", t_edge], __th_1))
    )(s0) if al_equal(pred, "ord") else (
        lambda __th_1:
            (
                lambda __th_2:
                    (lambda __th_3: xa_be_x64_emit([7, f_edge], __th_3))(xa_be_x64_emit([5, "b", t_edge], __th_2))
            )(xa_be_x64_emit([5, "ne", f_edge], __th_1))
    )(s0))))
    s2 = (
        (
            lambda st1:
                (
                    st1
                    if ((not (next_bid is None)) and al_num_eq(tbid, next_bid) and (not al_truthy(fec_p)))
                    else xa_be_x64_emit([7, tlbl], st1)
                )
        )((
                lambda __th_1:
                    (
                        lambda __th_2:
                            xa_be_x64_emit_edge_copies_movs(tmovs, tbref, air_fn, ctx, __th_2)
                    )(xa_be_x64_emit([0, t_edge], __th_1))
            )(s1))
        if al_truthy(tec_p)
        else s1
    )
    if al_truthy(fec_p):
        st2 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_x64_emit_edge_copies_movs(fmovs, fbref, air_fn, ctx, __th_2)
                )(xa_be_x64_emit([0, f_edge], __th_1))
        )(s2)
        if ((not (next_bid is None)) and al_num_eq(fbid, next_bid)):
            return st2
        else:
            return xa_be_x64_emit([7, flbl], st2)
    else:
        return s2

# Count vreg uses inside a `blk-ref` or `sw-arm` without allocating a worklist.
# local
# !unique: m: !map, -> !map
def xa_be_x64_count_bargs(ops, m: dict[Any, Any]) -> dict[Any, Any]:
    if (ops is None):
        return m
    else:
        op = head(ops)
        if al_eq(xa_air_v_op_tag(op), sym("var")):
            vn = xa_air_v_op_arg1(op)
            c = m.get(vn)
            return xa_be_x64_count_bargs(tail(ops), map_put(m, vn, (1 if (c is None) else al_wrap((c + 1)))))
        else:
            return xa_be_x64_count_bargs(tail(ops), m)

# Direct traversal counting vreg occurrences across operands, block refs, and switch arms.
# local
# !unique: m: !map, -> !map
def xa_be_x64_count_ops_wl(wl, m: dict[Any, Any]) -> dict[Any, Any]:
    if (wl is None):
        return m
    else:
        op = head(wl)
        rest = tail(wl)
        tag = xa_air_v_op_tag(op)
        if al_eq(tag, sym("var")):
            vn = xa_air_v_op_arg1(op)
            c = m.get(vn)
            return xa_be_x64_count_ops_wl(rest, map_put(m, vn, (1 if (c is None) else al_wrap((c + 1)))))
        elif al_eq(tag, sym("blk-ref")):
            bargs = xa_air_v_op_arg2(op)
            return xa_be_x64_count_ops_wl(rest, (m if (bargs is None) else xa_be_x64_count_bargs(bargs, m)))
        elif al_eq(tag, sym("sw-arm")):
            bargs = xa_air_v_op_arg2(xa_air_v_op_arg2(op))
            return xa_be_x64_count_ops_wl(rest, (m if (bargs is None) else xa_be_x64_count_bargs(bargs, m)))
        else:
            return xa_be_x64_count_ops_wl(rest, m)

# Accumulate vreg use counts across all instructions in a block.
# local
# !unique: m: !map, -> !map
def xa_be_x64_count_insts_uses(insts, i, n, m: dict[Any, Any]) -> dict[Any, Any]:
    if (i >= n):
        return m
    else:
        ins = xa_air_v_inst_at(insts, i)
        return xa_be_x64_count_insts_uses(insts, al_wrap((i + 1)), n, xa_be_x64_count_ops_wl(xa_air_inst_args(ins), m))

# Compute per-vreg use counts across a whole function to identify single-use compare/ovf flags for branch fusion.
# local
# !unique: m: !map
def xa_be_x64_count_fn_uses_blks(blks, i, n, m: dict[Any, Any]) -> dict[Any, Any]:
    if (i >= n):
        return m
    else:
        blk = xa_air_v_blk_at(blks, i)
        insts = xa_air_blk_insts(blk)
        m1: dict[Any, Any] = xa_be_x64_count_insts_uses(insts, 0, xa_air_v_ninsts(insts), m)  # !unique
        tm = xa_air_blk_term(blk)
        if (tm is None):
            return xa_be_x64_count_fn_uses_blks(blks, al_wrap((i + 1)), n, m1)
        else:
            return xa_be_x64_count_fn_uses_blks(blks, al_wrap((i + 1)), n, xa_be_x64_count_ops_wl(xa_air_term_args(tm), m1))

# Use count of AIR variable `name` (nil when unused) in a use-count table: `(vec vmap counts)` from
# `xa-be-x64-count-fn-uses` (counts: an i64-vec indexed by vreg id), or a name -> count map.
def xa_be_x64_use_cnt(ucm, name):
    if vecp(ucm):
        vid = xa_air_ra_vmap_get(ucm[0], name)
        if (vid is None):
            return None
        else:
            c = al_vec_ref(ucm[1], vid)
            if al_num_eq(c, 0):
                return None
            else:
                return c
    else:
        return ucm.get(name)

# Counts one use of variable `vn` in slot `vid` of `cv`, or flags slot `nv` for a name without a vreg id.
# local
# !unique: cv: !i64-vec, -> !i64-vec
def xa_be_x64_ucnt_one(vn, vmap, nv: int, cv: list[int]) -> list[int]:
    vid = xa_air_ra_vmap_get(vmap, vn)
    if (numberp(vid) and (vid >= 0) and (vid < nv)):
        return i64_vec_set(cv, vid, al_wrap((al_vec_ref(cv, vid) + 1)))
    else:
        return i64_vec_set(cv, nv, 1)

# xa-be-x64-count-bargs over vreg-id slots.
# local
# !unique: cv: !i64-vec, -> !i64-vec
def xa_be_x64_ucnt_bargs(ops, vmap, nv: int, cv: list[int]) -> list[int]:
    if (ops is None):
        return cv
    else:
        op = head(ops)
        if al_eq(xa_air_v_op_tag(op), sym("var")):
            return xa_be_x64_ucnt_bargs(tail(ops), vmap, nv, xa_be_x64_ucnt_one(xa_air_v_op_arg1(op), vmap, nv, cv))
        else:
            return xa_be_x64_ucnt_bargs(tail(ops), vmap, nv, cv)

# xa-be-x64-count-ops-wl over vreg-id slots.
# local
# !unique: cv: !i64-vec, -> !i64-vec
def xa_be_x64_ucnt_ops(wl, vmap, nv: int, cv: list[int]) -> list[int]:
    if (wl is None):
        return cv
    else:
        op = head(wl)
        rest = tail(wl)
        tag = xa_air_v_op_tag(op)
        if al_eq(tag, sym("var")):
            return xa_be_x64_ucnt_ops(rest, vmap, nv, xa_be_x64_ucnt_one(xa_air_v_op_arg1(op), vmap, nv, cv))
        elif al_eq(tag, sym("blk-ref")):
            bargs = xa_air_v_op_arg2(op)
            return xa_be_x64_ucnt_ops(rest, vmap, nv, (cv if (bargs is None) else xa_be_x64_ucnt_bargs(bargs, vmap, nv, cv)))
        elif al_eq(tag, sym("sw-arm")):
            bargs = xa_air_v_op_arg2(xa_air_v_op_arg2(op))
            return xa_be_x64_ucnt_ops(rest, vmap, nv, (cv if (bargs is None) else xa_be_x64_ucnt_bargs(bargs, vmap, nv, cv)))
        else:
            return xa_be_x64_ucnt_ops(rest, vmap, nv, cv)

# xa-be-x64-count-insts-uses over vreg-id slots.
# local
# !unique: cv: !i64-vec, -> !i64-vec
def xa_be_x64_ucnt_insts(insts, i, n, vmap, nv: int, cv: list[int]) -> list[int]:
    if (i >= n):
        return cv
    else:
        ins = xa_air_v_inst_at(insts, i)
        return xa_be_x64_ucnt_insts(insts, al_wrap((i + 1)), n, vmap, nv, xa_be_x64_ucnt_ops(xa_air_inst_args(ins), vmap, nv, cv))

# xa-be-x64-count-fn-uses-blks over vreg-id slots.
# local
# !unique: cv: !i64-vec, -> !i64-vec
def xa_be_x64_ucnt_blks(blks, i, n, vmap, nv: int, cv: list[int]) -> list[int]:
    if (i >= n):
        return cv
    else:
        blk = xa_air_v_blk_at(blks, i)
        insts = xa_air_blk_insts(blk)
        cv1: list[int] = xa_be_x64_ucnt_insts(insts, 0, xa_air_v_ninsts(insts), vmap, nv, cv)  # !unique
        tm = xa_air_blk_term(blk)
        if (tm is None):
            return xa_be_x64_ucnt_blks(blks, al_wrap((i + 1)), n, vmap, nv, cv1)
        else:
            return xa_be_x64_ucnt_blks(blks, al_wrap((i + 1)), n, vmap, nv, xa_be_x64_ucnt_ops(xa_air_term_args(tm), vmap, nv, cv1))

# Use counts of a function's AIR variables for xa-be-x64-use-cnt: one slot per vreg id of an `nv + 1` slot i64-vec
# filled in place (no allocation, so it stays young) when it fits the dense-table cap and every used name has a vreg
# id (slot `nv` flags one that does not), else the name -> count map of xa-be-x64-count-fn-uses-blks.
def xa_be_x64_count_fn_uses(blks, nblks, vmap, nv):
    if ((nv <= 0) or (nv >= xa_be_x64_live_vids_cap())):
        return xa_be_x64_count_fn_uses_blks(blks, 0, nblks, {})
    else:
        cv = xa_be_x64_ucnt_blks(blks, 0, nblks, vmap, nv, ([0] * (al_wrap((nv + 1)))))
        if al_num_eq(al_vec_ref(cv, nv), 0):
            return [vmap, cv]
        else:
            return xa_be_x64_count_fn_uses_blks(blks, 0, nblks, {})

# Count occurrences of variable `cname` in a block-reference argument list.
def xa_be_x64_bref_var_count_loop(cname, ops, acc):
    if (ops is None):
        return acc
    else:
        op = head(ops)
        return xa_be_x64_bref_var_count_loop(cname, tail(ops), (
            al_wrap((acc + 1))
            if (al_eq(xa_air_v_op_tag(op), sym("var")) and al_equal(xa_air_v_op_arg1(op), cname))
            else acc
        ))

# Check that substituting an integer constant for `cname` in edge arguments never feeds a `val`-typed block parameter.
def xa_be_x64_bref_subst_safe_loop(cname, bparams, ops):
    if ((bparams is None) or (ops is None)):
        return True
    elif (al_eq(xa_air_v_op_tag(head(ops)), sym("var")) and
        al_equal(xa_air_v_op_arg1(head(ops)), cname) and
        al_truthy(xa_air_v_type_is_p(xa_air_v_param_type(head(bparams)), "val"))):
        return None
    else:
        return xa_be_x64_bref_subst_safe_loop(cname, tail(bparams), tail(ops))

# Check whether replacing condition variable `cname` with a boolean immediate in `bref` is type-safe for its target block.
def xa_be_x64_bref_subst_safe_p(cname, bref, air_fn, bmap):
    bname = xa_air_v_op_arg1(bref)
    bargs = xa_air_v_op_arg2(bref)
    if (bargs is None):
        return True
    else:
        dst_bid = bmap.get(bname)
        dblk = xa_air_v_blk_at(xa_air_fn_blocks(air_fn), dst_bid)
        return xa_be_x64_bref_subst_safe_loop(cname, xa_air_blk_params(dblk), bargs)

# Replace every variable reference to `cname` in an edge argument list with `(imm-i imm-val)`.
def xa_be_x64_bref_subst_args(cname, imm_val, ops, acc):
    if (ops is None):
        return reverse(acc)
    else:
        op = head(ops)
        return xa_be_x64_bref_subst_args(cname, imm_val, tail(ops), cons(
            (
                [sym("imm-i"), imm_val]
                if (al_eq(xa_air_v_op_tag(op), sym("var")) and al_equal(xa_air_v_op_arg1(op), cname))
                else op
            ),
            acc
        ))

# Substitute known branch condition value `imm-val` for `cname` inside a block reference's arguments.
def xa_be_x64_bref_subst(cname, imm_val, bref):
    bargs = xa_air_v_op_arg2(bref)
    if (bargs is None):
        return bref
    else:
        return [sym("blk-ref"), xa_air_v_op_arg1(bref), xa_be_x64_bref_subst_args(cname, imm_val, bargs, None)]

# Low-bit mask m = 2^n - 1 (1 <= m <= 127) whose `test` stays the compact imm8 form, as a predicate.
def xa_be_x64_low_mask_p(m):
    __xar_case_k = m
    if al_equal(__xar_case_k, 1) or al_equal(__xar_case_k, 3) or al_equal(__xar_case_k, 7) or al_equal(__xar_case_k, 15) or al_equal(__xar_case_k, 31) or al_equal(__xar_case_k, 63) or al_equal(__xar_case_k, 127):
        return True
    else:
        return None

# Recognize a single-use `t = l.and x m` (64-bit, low-bit mask m, x a vreg) compared by `l.eq`/`l.ne` against a
# nonzero k with k <= m. `(x & m) == k` holds exactly when `((x - k) & m) == 0`, so the tag check lowers to
# `lea s, [x - k]; test s, m` (one instruction less than `mov`/`and`/`cmp`, and `x` stays intact for copy
# propagation). Returns `(list 'lea cc x-op k m t-name)` or nil.
def xa_be_x64_and_tag_info(prev_ins, last_ins, use_cnt_m):
    pop0 = xa_air_inst_op(prev_ins)
    pop = (pop0 if stringp(pop0) else str(pop0))
    largs = (xa_air_inst_args(last_ins) if al_equal(pop, "l.and") else None)
    la0 = nth(0, largs)
    la1 = nth(1, largs)
    tk = (None if (largs is None) else (cons(xa_air_v_op_arg1(la0), xa_air_v_op_arg1(la1)) if (al_eq(xa_air_v_op_tag(la0), sym("var")) and al_eq(xa_air_v_op_tag(la1), sym("imm-i"))) else (cons(xa_air_v_op_arg1(la1), xa_air_v_op_arg1(la0)) if (al_eq(xa_air_v_op_tag(la1), sym("var")) and al_eq(xa_air_v_op_tag(la0), sym("imm-i"))) else None)))
    pdsts = (None if (tk is None) else xa_air_inst_dsts(prev_ins))
    if ((tk is None) or
        (not numberp(tail(tk))) or
        (not al_equal(xa_be_x64_use_cnt(use_cnt_m, head(tk)), 1)) or
        (not (pairp(pdsts) and
            (tail(pdsts) is None) and
            al_equal(xa_air_v_dst_name(head(pdsts)), head(tk)) and
            al_truthy(xa_be_x64_w64_p(str(xa_air_v_dst_type(head(pdsts)))))))):
        return None
    else:
        k = tail(tk)
        pargs = xa_air_inst_args(prev_ins)
        p0 = nth(0, pargs)
        p1 = nth(1, pargs)
        xm = (cons(p0, xa_air_v_op_arg1(p1)) if (al_eq(xa_air_v_op_tag(p0), sym("var")) and al_eq(xa_air_v_op_tag(p1), sym("imm-i"))) else (cons(p1, xa_air_v_op_arg1(p0)) if (al_eq(xa_air_v_op_tag(p1), sym("var")) and al_eq(xa_air_v_op_tag(p0), sym("imm-i"))) else None))
        if ((not (xm is None)) and
            numberp(tail(xm)) and
            al_truthy(xa_be_x64_low_mask_p(tail(xm))) and
            (k >= 1) and
            (k <= tail(xm))):
            return [
                sym("lea"),
                ("e" if al_equal(str(xa_air_inst_op(last_ins)), "l.eq") else "ne"),
                head(xm),
                k,
                tail(xm),
                head(tk)
            ]
        else:
            return None

# Check if (l.and ...) + (l.eq/l.ne t 0) can fuse into a single x86 test + jcc; a compare against a nonzero
# constant falls back to the `lea`+`test` form of `xa-be-x64-and-tag-info`.
def xa_be_x64_and_test_info(prev_ins, last_ins, use_cnt_m, loc_map, vmap, fr):
    lop0 = xa_air_inst_op(last_ins)
    lop = (lop0 if stringp(lop0) else str(lop0))
    if (not (al_equal(lop, "l.eq") or al_equal(lop, "l.ne"))):
        return None
    else:
        largs = xa_air_inst_args(last_ins)
        la0 = nth(0, largs)
        la1 = nth(1, largs)
        tname = (xa_air_v_op_arg1(la0) if (al_eq(xa_air_v_op_tag(la0), sym("var")) and
            al_eq(xa_air_v_op_tag(la1), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(la1), 0)) else (xa_air_v_op_arg1(la1) if (al_eq(xa_air_v_op_tag(la1), sym("var")) and
            al_eq(xa_air_v_op_tag(la0), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(la0), 0)) else None))
        pop0 = xa_air_inst_op(prev_ins)
        pop = (pop0 if stringp(pop0) else str(pop0))
        if ((tname is None) or
            (not al_equal(xa_be_x64_use_cnt(use_cnt_m, tname), 1)) or
            (not al_equal(pop, "l.and"))):
            if (tname is None):
                return xa_be_x64_and_tag_info(prev_ins, last_ins, use_cnt_m)
            else:
                return None
        else:
            pdsts = xa_air_inst_dsts(prev_ins)
            if (not (pairp(pdsts) and
                (tail(pdsts) is None) and
                al_equal(xa_air_v_dst_name(head(pdsts)), tname) and
                al_truthy(xa_be_x64_w64_p(str(xa_air_v_dst_type(head(pdsts))))))):
                return None
            else:
                pargs = xa_air_inst_args(prev_ins)
                p0 = nth(0, pargs)
                p1 = nth(1, pargs)
                cc = ("e" if al_equal(lop, "l.eq") else "ne")
                if (al_eq(xa_air_v_op_tag(p1), sym("imm-i")) and
                    al_truthy(xa_be_x64_i32_fits(xa_air_v_op_arg1(p1)))):
                    return [sym("imm"), cc, p0, xa_air_v_op_arg1(p1)]
                elif (al_eq(xa_air_v_op_tag(p0), sym("imm-i")) and
                    al_truthy(xa_be_x64_i32_fits(xa_air_v_op_arg1(p0)))):
                    return [sym("imm"), cc, p1, xa_air_v_op_arg1(p0)]
                elif (al_eq(xa_air_v_op_tag(p1), sym("imm-i")) and
                    al_eq(xa_air_v_op_tag(p0), sym("var")) and
                    (not (fr is None))):
                    g0 = xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(p0), loc_map, vmap, fr))
                    if (g0 >= 0):
                        return [sym("imm64"), cc, g0, xa_air_v_op_arg1(p1)]
                    else:
                        return None
                elif (al_eq(xa_air_v_op_tag(p0), sym("imm-i")) and
                    al_eq(xa_air_v_op_tag(p1), sym("var")) and
                    (not (fr is None))):
                    g1 = xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(p1), loc_map, vmap, fr))
                    if (g1 >= 0):
                        return [sym("imm64"), cc, g1, xa_air_v_op_arg1(p0)]
                    else:
                        return None
                elif (al_eq(xa_air_v_op_tag(p0), sym("var")) and al_eq(xa_air_v_op_tag(p1), sym("var"))):
                    g0 = xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(p0), loc_map, vmap, fr))
                    g1 = xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(p1), loc_map, vmap, fr))
                    if ((g0 >= 0) and (g1 >= 0)):
                        return [sym("rr"), cc, g0, g1]
                    else:
                        return None
                else:
                    return None

# Returns 0 (not fusible), 1 (1-insn cmp/fcmp/ovf+br), 2 (2-insn l.and + l.eq/ne 0 + br) or 3 (2-insn inline TC-window
# probe `call.rt rt_w1d_vec_writable|rt_w1d_in_nursery` + l.eq/ne 0 + br, `xa-be-x64-wr-test-info`).
# When from-bjoin-p is true, tbref/fbref came from a bool-join block J (not exclusively this block),
# so edge-arg substitution is disallowed and uc == 1 is required strictly.
def xa_be_x64_fusible_br_kind(insts, ni, term, use_cnt_m, air_fn, ctx, from_bjoin_p):
    if ((ni <= 0) or
        (term is None) or
        al_truthy((
            lambda top:
                al_bool((not al_equal((top if stringp(top) else str(top)), "br")))
        )(xa_air_term_op(term)))):
        return 0
    else:
        targs = xa_air_term_args(term)
        if ((targs is None) or (not al_eq(xa_air_v_op_tag(head(targs)), sym("var")))):
            return 0
        else:
            cname = xa_air_v_op_arg1(head(targs))
            uc = xa_be_x64_use_cnt(use_cnt_m, cname)
            tbref = nth(1, targs)
            fbref = nth(2, targs)
            nt_uses = (
                0
                if al_truthy(from_bjoin_p)
                else xa_be_x64_bref_var_count_loop(cname, xa_air_v_op_arg2(tbref), 0)
            )
            nf_uses = (
                0
                if al_truthy(from_bjoin_p)
                else xa_be_x64_bref_var_count_loop(cname, xa_air_v_op_arg2(fbref), 0)
            )
            n_edge = al_wrap((nt_uses + nf_uses))
            if ((uc is None) or (not al_num_eq(uc, al_wrap((1 + n_edge))))):
                return 0
            elif ((n_edge > 0) and
                ((not al_truthy(xa_be_x64_bref_subst_safe_p(cname, tbref, air_fn, al_at(ctx, 7)))) or
                    (not al_truthy(xa_be_x64_bref_subst_safe_p(cname, fbref, air_fn, al_at(ctx, 7)))))):
                return 0
            else:
                last_ins = xa_air_v_inst_at(insts, al_wrap((ni - 1)))
                lop0 = xa_air_inst_op(last_ins)
                lop = (lop0 if stringp(lop0) else str(lop0))
                ldsts = xa_air_inst_dsts(last_ins)
                if ((ni >= 2) and
                    (al_equal(lop, "l.ne") or al_equal(lop, "l.eq")) and
                    (not al_equal(xa_air_v_op_arg1(tbref), xa_air_v_op_arg1(fbref))) and
                    pairp(ldsts) and
                    (tail(ldsts) is None) and
                    al_equal(xa_air_v_dst_name(head(ldsts)), cname) and
                    (not (xa_be_x64_wr_test_info(xa_air_v_inst_at(insts, al_wrap((ni - 2))), last_ins, use_cnt_m) is None))):
                    return 3
                elif (al_truthy(xa_be_x64_cmp_op_p(lop)) or al_equal(lop, "l.fcmp")):
                    if (pairp(ldsts) and (tail(ldsts) is None) and al_equal(xa_air_v_dst_name(head(ldsts)), cname)):
                        if ((ni >= 2) and
                            (not (xa_be_x64_and_test_info(xa_air_v_inst_at(insts, al_wrap((ni - 2))), last_ins, use_cnt_m, al_at(ctx, 2), al_at(ctx, 3), al_at(ctx, 4)) is None))):
                            return 2
                        else:
                            return 1
                    else:
                        return 0
                elif (al_equal(lop, "l.add.ovf") or
                    al_equal(lop, "l.sub.ovf") or
                    al_equal(lop, "l.mul.ovf") or
                    al_equal(lop, "l.add.c") or
                    al_equal(lop, "l.sub.c")):
                    if (pairp(ldsts) and pairp(tail(ldsts)) and al_equal(xa_air_v_dst_name(nth(1, ldsts)), cname)):
                        return 1
                    else:
                        return 0
                elif al_equal(lop, "l.cas"):
                    if (pairp(ldsts) and
                        pairp(tail(ldsts)) and
                        al_equal(xa_air_v_dst_name(nth(1, ldsts)), cname) and
                        al_truthy(xa_be_x64_cas64_p(last_ins))):
                        return 1
                    else:
                        return 0
                else:
                    return 0

# Check if a block's `br` consumes a single-use flag produced by the immediately preceding cmp/fcmp/ovf/cas op.
def xa_be_x64_fusible_br_p(insts, ni, term, use_cnt_m):
    if ((ni <= 0) or
        (term is None) or
        al_truthy((
            lambda top:
                al_bool((not al_equal((top if stringp(top) else str(top)), "br")))
        )(xa_air_term_op(term)))):
        return None
    else:
        targs = xa_air_term_args(term)
        if ((targs is None) or (not al_eq(xa_air_v_op_tag(head(targs)), sym("var")))):
            return None
        else:
            cname = xa_air_v_op_arg1(head(targs))
            uc = xa_be_x64_use_cnt(use_cnt_m, cname)
            if ((uc is None) or (not al_num_eq(uc, 1))):
                return None
            else:
                last_ins = xa_air_v_inst_at(insts, al_wrap((ni - 1)))
                lop0 = xa_air_inst_op(last_ins)
                lop = (lop0 if stringp(lop0) else str(lop0))
                ldsts = xa_air_inst_dsts(last_ins)
                if (al_truthy(xa_be_x64_cmp_op_p(lop)) or al_equal(lop, "l.fcmp")):
                    return (
                        pairp(ldsts) and
                        (al_bool((tail(ldsts) is None)) and al_equal(xa_air_v_dst_name(head(ldsts)), cname))
                    )
                elif (al_equal(lop, "l.add.ovf") or
                    al_equal(lop, "l.sub.ovf") or
                    al_equal(lop, "l.mul.ovf") or
                    al_equal(lop, "l.add.c") or
                    al_equal(lop, "l.sub.c")):
                    return (pairp(ldsts) and (pairp(tail(ldsts)) and al_equal(xa_air_v_dst_name(nth(1, ldsts)), cname)))
                elif al_equal(lop, "l.cas"):
                    return (
                        (
                            (xa_be_x64_cas64_p(last_ins) if al_equal(xa_air_v_dst_name(nth(1, ldsts)), cname) else None)
                            if pairp(tail(ldsts))
                            else None
                        )
                        if pairp(ldsts)
                        else None
                    )
                else:
                    return None

# Lower a fused `l.and` + `l.eq`/`l.ne 0` + `br` sequence directly into x86-64 `test` and conditional jump.
def xa_be_x64_lower_fused_and_br(bid, prev_ins, last_ins, term, next_bid, air_fn, ctx, st):
    targs = xa_air_term_args(term)
    cname = xa_air_v_op_arg1(head(targs))
    tbref = xa_be_x64_bref_subst(cname, 1, nth(1, targs))
    fbref = xa_be_x64_bref_subst(cname, 0, nth(2, targs))
    data_map = al_at(ctx, 1)
    loc_map = al_at(ctx, 2)
    vmap = al_at(ctx, 3)
    fr = al_at(ctx, 4)
    tinfo = xa_be_x64_and_test_info(prev_ins, last_ins, al_at(ctx, 8), loc_map, vmap, fr)
    kind = nth(0, tinfo)
    cc = nth(1, tinfo)
    st1 = ((
        lambda op_x:
            (
                lambda k:
                    (
                        lambda mask:
                            (
                                lambda sg0:
                                    (
                                        lambda xg:
                                            (
                                                lambda sg:
                                                    (
                                                        (
                                                            lambda __th_1:
                                                                (
                                                                    lambda __th_2:
                                                                        xa_be_x64_emit([13, sg, mask], __th_2)
                                                                )(xa_be_x64_emit([14, sg, xg, al_wrap((0 - k))], __th_1))
                                                        )(st)
                                                        if ((xg >= 0) and (not al_num_eq(xg, 4)))
                                                        else (
                                                            lambda __th_1:
                                                                (
                                                                    lambda __th_2:
                                                                        (
                                                                            lambda __th_3:
                                                                                xa_be_x64_emit([13, sg, mask], __th_3)
                                                                        )(xa_be_x64_emit([14, sg, sg, al_wrap((0 - k))], __th_2))
                                                                )(xa_be_x64_load_op_gpr(op_x, sg, loc_map, vmap, fr, None, data_map, __th_1))
                                                        )(st)
                                                    )
                                            )((
                                                    sg0
                                                    if ((sg0 >= 0) and
                                                        (not al_num_eq(sg0, 4)) and
                                                        (not al_num_eq(sg0, 5)) and
                                                        (not al_num_eq(sg0, xg)))
                                                    else 11
                                                ))
                                    )(xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_x), loc_map, vmap, fr)))
                            )(xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(nth(5, tinfo), loc_map, vmap, fr)))
                    )(nth(4, tinfo))
            )(nth(3, tinfo))
    )(nth(2, tinfo)) if al_eq(kind, sym("lea")) else ((
        lambda op_x:
            (
                lambda mask:
                    (
                        lambda xg:
                            (
                                xa_be_x64_emit([13, xg, mask], st)
                                if (xg >= 0)
                                else (
                                    lambda __th_1:
                                        (
                                            lambda __th_2:
                                                xa_be_x64_emit([13, 11, mask], __th_2)
                                        )(xa_be_x64_load_op_gpr(op_x, 11, loc_map, vmap, fr, None, data_map, __th_1))
                                )(st)
                            )
                    )((
                            xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_x), loc_map, vmap, fr))
                            if al_eq(xa_air_v_op_tag(op_x), sym("var"))
                            else -1
                        ))
            )(nth(3, tinfo))
    )(nth(2, tinfo)) if al_eq(kind, sym("imm")) else ((
        lambda __th_1:
            (
                lambda __th_2:
                    xa_be_x64_emit([28, nth(2, tinfo), 11], __th_2)
            )(xa_be_x64_emit([4, 11, nth(3, tinfo)], __th_1))
    )(st) if al_eq(kind, sym("imm64")) else xa_be_x64_emit([28, nth(2, tinfo), nth(3, tinfo)], st))))
    return xa_be_x64_emit_cc_br(cc, bid, tbref, fbref, next_bid, air_fn, ctx, st1)

# Recognize the inline TC-window probe `w = call.rt rt_w1d_vec_writable|rt_w1d_in_nursery(obj)` (single use) tested
# by `l.ne w 0` / `l.eq w 0` (either operand order) as the last two instructions of a block, so its `br` lowers to
# direct jumps (`xa-be-x64-lower-fused-wr-br`). Returns `(list vw-p eq-p obj-op)` or nil.
def xa_be_x64_wr_test_info(prev_ins, last_ins, use_cnt_m):
    lop0 = xa_air_inst_op(last_ins)
    lop = (lop0 if stringp(lop0) else str(lop0))
    pop0 = xa_air_inst_op(prev_ins)
    pop = (pop0 if stringp(pop0) else str(pop0))
    if (not ((al_equal(lop, "l.eq") or al_equal(lop, "l.ne")) and al_equal(pop, "call.rt"))):
        return None
    else:
        largs = xa_air_inst_args(last_ins)
        la0 = nth(0, largs)
        la1 = nth(1, largs)
        wname = (xa_air_v_op_arg1(la0) if (al_eq(xa_air_v_op_tag(la0), sym("var")) and
            al_eq(xa_air_v_op_tag(la1), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(la1), 0)) else (xa_air_v_op_arg1(la1) if (al_eq(xa_air_v_op_tag(la1), sym("var")) and
            al_eq(xa_air_v_op_tag(la0), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(la0), 0)) else None))
        pargs = xa_air_inst_args(prev_ins)
        pdsts = xa_air_inst_dsts(prev_ins)
        rtn = xa_air_v_callee_name(pargs)
        if ((not (wname is None)) and
            al_num_eq(xa_list_len(largs), 2) and
            (al_equal(rtn, "rt_w1d_vec_writable") or al_equal(rtn, "rt_w1d_in_nursery")) and
            al_num_eq(xa_list_len(pargs), 2) and
            pairp(pdsts) and
            (tail(pdsts) is None) and
            al_equal(xa_air_v_dst_name(head(pdsts)), wname) and
            al_equal(xa_be_x64_use_cnt(use_cnt_m, wname), 1)):
            return [al_equal(rtn, "rt_w1d_vec_writable"), al_equal(lop, "l.eq"), nth(1, pargs)]
        else:
            return None

# Lower a fused TC-window probe + `l.eq`/`l.ne 0` + `br` (fusible kind 3) as direct jumps: the probe's miss edge
# (an out-of-line copy stub when the edge carries block arguments) and its writable edge (copies inline after the hot
# nursery window), so neither the probe's 0/1 result nor the b1 compare is materialized.
def xa_be_x64_lower_fused_wr_br(bid, prev_ins, last_ins, term, next_bid, air_fn, ctx, st):
    targs = xa_air_term_args(term)
    cname = xa_air_v_op_arg1(head(targs))
    tbref0 = xa_be_x64_bref_subst(cname, 1, nth(1, targs))
    fbref0 = xa_be_x64_bref_subst(cname, 0, nth(2, targs))
    info = xa_be_x64_wr_test_info(prev_ins, last_ins, al_at(ctx, 8))
    eq_p = nth(1, info)
    bjoin_m = al_at(ctx, 9)
    wbref1 = (fbref0 if al_truthy(eq_p) else tbref0)
    nbref1 = (tbref0 if al_truthy(eq_p) else fbref0)
    wbref = (wbref1 if (bjoin_m is None) else xa_be_x64_resolve_bref(wbref1, bjoin_m, 6))
    nbref = (nbref1 if (bjoin_m is None) else xa_be_x64_resolve_bref(nbref1, bjoin_m, 6))
    wbid = (al_at(ctx, 7)).get(xa_air_v_op_arg1(wbref))
    nbid = (al_at(ctx, 7)).get(xa_air_v_op_arg1(nbref))
    wlbl = xa_be_x64_block_label(al_at(ctx, 6), wbid)
    nlbl = xa_be_x64_block_label(al_at(ctx, 6), nbid)
    wmovs = xa_be_x64_bref_edge_movs(wbref, air_fn, ctx)
    nmovs = xa_be_x64_bref_edge_movs(nbref, air_fn, ctx)
    wec_p = al_or(
        xa_be_x64_edge_has_const_p(xa_air_v_op_arg2(wbref)),
        lambda: (pairp(wmovs) or pairp(xa_be_x64_backedge_scrub_locs(wbref, air_fn, ctx)))
    )
    nec_p = al_or(
        xa_be_x64_edge_has_const_p(xa_air_v_op_arg2(nbref)),
        lambda: (pairp(nmovs) or pairp(xa_be_x64_backedge_scrub_locs(nbref, air_fn, ctx)))
    )
    nr = (xa_be_x64_new_lbl(".Lvwn_", st) if al_truthy(nec_p) else cons(nlbl, st))
    st1 = (
        xa_be_x64_emit_cold_edge_stub(head(nr), nmovs, nbref, nlbl, air_fn, ctx, tail(nr))
        if al_truthy(nec_p)
        else tail(nr)
    )
    wr = (xa_be_x64_new_lbl(".Lvww_", st1) if al_truthy(wec_p) else cons(wlbl, st1))
    w_next_p = (al_bool((not (next_bid is None))) and al_bool(al_num_eq(wbid, next_bid)))
    st2 = xa_be_x64_emit_wr_probe_br(
        nth(0, info),
        nth(2, info),
        head(wr),
        head(nr),
        (wec_p if al_truthy(wec_p) else w_next_p),
        al_at(ctx, 2),
        al_at(ctx, 3),
        al_at(ctx, 4),
        al_at(ctx, 1),
        tail(wr)
    )
    if al_truthy(wec_p):
        st3 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_x64_emit_edge_copies_movs(wmovs, wbref, air_fn, ctx, __th_2)
                )(xa_be_x64_emit([0, head(wr)], __th_1))
        )(st2)
        if al_truthy(w_next_p):
            return st3
        else:
            return xa_be_x64_emit([7, wlbl], st3)
    else:
        return st2

# Lower a fused compare/fcmp/ovf + `br` pair directly from RFLAGS without materializing a b1 boolean.
def xa_be_x64_lower_fused_br(bid, last_ins, term, next_bid, air_fn, ctx, st):
    lop0 = xa_air_inst_op(last_ins)
    lop = (lop0 if stringp(lop0) else str(lop0))
    largs = xa_air_inst_args(last_ins)
    ldsts = xa_air_inst_dsts(last_ins)
    targs = xa_air_term_args(term)
    cname = xa_air_v_op_arg1(head(targs))
    tbref = xa_be_x64_bref_subst(cname, 1, nth(1, targs))
    fbref = xa_be_x64_bref_subst(cname, 0, nth(2, targs))
    data_map = al_at(ctx, 1)
    loc_map = al_at(ctx, 2)
    vmap = al_at(ctx, 3)
    fr = al_at(ctx, 4)
    valtbl = xa_air_fn_valtbl(air_fn)
    if al_truthy(xa_be_x64_cmp_op_p(lop)):
        cc0 = xa_be_x64_cmp_op_cc(lop)
        cres = xa_be_x64_emit_cmp_flags_cc(
            cc0,
            None,
            nth(0, largs),
            nth(1, largs),
            loc_map,
            vmap,
            fr,
            data_map,
            st
        )
        return xa_be_x64_emit_cc_br(head(cres), bid, tbref, fbref, next_bid, air_fn, ctx, tail(cres))
    elif al_equal(lop, "l.fcmp"):
        fres = xa_be_x64_emit_fcmp_flags(largs, valtbl, loc_map, vmap, fr, data_map, st)
        pred = head(fres)
        st1 = tail(fres)
        if (al_equal(pred, "oeq") or
            al_equal(pred, "eq") or
            al_equal(pred, "une") or
            al_equal(pred, "ne") or
            al_equal(pred, "ord") or
            al_equal(pred, "uno")):
            return xa_be_x64_emit_fcmp2_br(pred, bid, tbref, fbref, next_bid, air_fn, ctx, st1)
        elif al_equal(pred, "ueq"):
            return xa_be_x64_emit_cc_br("e", bid, tbref, fbref, next_bid, air_fn, ctx, st1)
        elif al_equal(pred, "one"):
            return xa_be_x64_emit_cc_br("ne", bid, tbref, fbref, next_bid, air_fn, ctx, st1)
        elif (al_equal(pred, "ult") or al_equal(pred, "ugt")):
            return xa_be_x64_emit_cc_br("b", bid, tbref, fbref, next_bid, air_fn, ctx, st1)
        elif (al_equal(pred, "ule") or al_equal(pred, "uge")):
            return xa_be_x64_emit_cc_br("be", bid, tbref, fbref, next_bid, air_fn, ctx, st1)
        elif (al_equal(pred, "ole") or al_equal(pred, "le") or al_equal(pred, "oge") or al_equal(pred, "ge")):
            return xa_be_x64_emit_cc_br("ae", bid, tbref, fbref, next_bid, air_fn, ctx, st1)
        else:
            return xa_be_x64_emit_cc_br("a", bid, tbref, fbref, next_bid, air_fn, ctx, st1)
    elif al_equal(lop, "l.cas"):
        has_ty = (pairp(largs) and al_eq(xa_air_v_op_tag(head(largs)), sym("imm-type")))
        rem = (tail(largs) if al_truthy(has_ty) else largs)
        d0_xloc = xa_be_x64_vreg_loc(xa_air_v_dst_name(head(ldsts)), loc_map, vmap, fr)
        st1 = xa_be_x64_emit_cas64_core(
            d0_xloc,
            nth(0, rem),
            nth(1, rem),
            nth(2, rem),
            nth(3, rem),
            loc_map,
            vmap,
            fr,
            data_map,
            st
        )
        return xa_be_x64_emit_cc_br("e", bid, tbref, fbref, next_bid, air_fn, ctx, st1)
    else:
        d0_xloc = xa_be_x64_vreg_loc(xa_air_v_dst_name(head(ldsts)), loc_map, vmap, fr)
        rr_op = (23 if (al_equal(lop, "l.add.ovf") or al_equal(lop, "l.add.c")) else (24 if (al_equal(lop, "l.sub.ovf") or al_equal(lop, "l.sub.c")) else 37))
        cc = ("b" if (al_equal(lop, "l.add.c") or al_equal(lop, "l.sub.c")) else "o")
        st1 = xa_be_x64_emit_alu_ovf_core(
            rr_op,
            cc,
            d0_xloc,
            None,
            None,
            nth(0, largs),
            nth(1, largs),
            loc_map,
            vmap,
            fr,
            data_map,
            st
        )
        return xa_be_x64_emit_cc_br(cc, bid, tbref, fbref, next_bid, air_fn, ctx, st1)

# Return true if any block in `blks` carries the `"handler"` attribute (local `xa-try` catch landing pad).
def xa_be_x64_fn_has_handler_p(blks, i, n):
    if (i >= n):
        return None
    elif al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(xa_air_v_blk_at(blks, i)), "handler")):
        return True
    else:
        return xa_be_x64_fn_has_handler_p(blks, al_wrap((i + 1)), n)

# Nil-fill counted GC spill slots `s .. lim - 1` inside a cold noreturn `(trap user ...)` block after staging
# its `argv` so `xa-gcd-run` kills those slots locally instead of nil-filling them in the hot function prologue.
def xa_be_x64_emit_nil_gc_range(s, lim, st):
    if (s >= lim):
        return st
    else:
        return xa_be_x64_emit_nil_gc_range(al_wrap((s + 1)), lim, xa_be_x64_emit([142, 5, xa_be_x64_gc_slot_off(s), 7], st))

# Emit an x86-64 inline trap call, establishing an rbp frame first when frameless so backtraces include the leaf.
def xa_be_x64_emit_trap_call(lbl, fr, st):
    st1 = (
        xa_be_x64_emit_seq([[18, 5], [1, 5, 4]], st)
        if al_truthy(xa_be_x64_fr_frameless_p(fr))
        else st
    )
    return xa_be_x64_emit_seq([[9, lbl], [75]], st1)

# Emit a cold-path x86-64 trap call with a minimal rbp frame when frameless so backtraces preserve the trapping leaf.
def xa_be_x64_emit_trap_call_cold(lbl, fr, st):
    st1 = (
        xa_be_x64_emit_cold([1, 5, 4], xa_be_x64_emit_cold([18, 5], st))
        if al_truthy(xa_be_x64_fr_frameless_p(fr))
        else st
    )
    return xa_be_x64_emit_cold([75], xa_be_x64_emit_cold([9, lbl], st1))

# Map an AIR trap kind (type, bounds, div0, arity, overflow, cap, stack, fuel, oom, etc.) to its runtime trap symbol.
def xa_be_x64_trap_label(kind):
    match kind:
        case "type":
            return "rt_err_type"
        case "pair":
            return "rt_err_pair"
        case "int":
            return "rt_err_not_num"
        case "i64":
            return "rt_err_i64_val"
        case "bounds":
            return "rt_prim_oob"
        case "div0":
            return "rt_div_zero"
        case "arity":
            return "rt_err_arity"
        case "overflow":
            return "rt_err_i64raw_ovf"
        case "cap":
            return "rt_sb_cap_err"
        case "stack":
            return "rt_sb_stack_err"
        case "fuel":
            return "rt_sandbox_fuel_err"
        case "oom":
            return "rt_gc_oom"
        case _:
            return "rt_err_type"

# Lower all AIR block terminators (jump, br, switch, ret, tailcall/*, h.catch-ret with arena unwind, trap, unreachable).
def xa_be_x64_lower_term(bid, term, next_bid, air_fn, ctx, st):
    if (term is None):
        return st
    else:
        op0 = xa_air_term_op(term)
        opstr = (op0 if stringp(op0) else str(op0))
        args = xa_air_term_args(term)
        fn_lbl_map = al_at(ctx, 0)
        data_map = al_at(ctx, 1)
        loc_map = al_at(ctx, 2)
        vmap = al_at(ctx, 3)
        fr = al_at(ctx, 4)
        ra_res = al_at(ctx, 5)
        blk_lbl_map = al_at(ctx, 6)
        bmap = al_at(ctx, 7)
        valtbl = xa_air_fn_valtbl(air_fn)
        pcs = xa_air_ra_res_parcopies(ra_res)
        if al_equal(opstr, "jump"):
            return xa_be_x64_emit_jump_to_bref(bid, head(args), next_bid, air_fn, ctx, st)
        elif al_equal(opstr, "br"):
            op_c = nth(0, args)
            tbref = nth(1, args)
            fbref = nth(2, args)
            cg = (
                xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_c), loc_map, vmap, fr))
                if al_eq(xa_air_v_op_tag(op_c), sym("var"))
                else -1
            )
            st_tst = (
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
            return xa_be_x64_emit_cc_br("ne", bid, tbref, fbref, next_bid, air_fn, ctx, st_tst)
        elif al_equal(opstr, "switch"):
            jinfo = xa_be_x64_switch_jtbl_info_fn(air_fn, args, valtbl)
            if (not (jinfo is None)):
                return xa_be_x64_emit_switch_jtbl(bid, jinfo, next_bid, air_fn, ctx, st)
            else:
                op_scrut = head(args)
                sty = xa_air_v_op_type(op_scrut, valtbl)
                scrut_val_p = xa_air_v_type_is_p(sty, "val")
                rev_rest = reverse(tail(args))
                def_bref = head(rev_rest)
                arms = reverse(tail(rev_rest))
                return xa_be_x64_emit_switch_arms(bid, op_scrut, scrut_val_p, arms, def_bref, next_bid, air_fn, ctx, st)
        elif al_equal(opstr, "ret"):
            return xa_be_x64_emit_ret(args, air_fn, ctx, st)
        elif (al_equal(opstr, "tailcall") or al_equal(opstr, "tailcall.u")):
            cname = xa_air_v_callee_name(args)
            flbl = xa_be_x64_fn_lbl(cname, fn_lbl_map)
            tg = xa_be_x64_retguard_code(xa_air_term_attrs(term))
            td = (ctx[13] if (al_len(ctx) > 13) else None)
            st0 = (
                xa_be_x64_emit_abi_args_setup(
                    term,
                    tail(args),
                    None,
                    valtbl,
                    loc_map,
                    vmap,
                    fr,
                    data_map,
                    td,
                    True,
                    st
                )
                if (not (xa_air_int_abi_attr(term) is None))
                else xa_be_x64_emit_fixed_args_setup(tail(args), None, valtbl, loc_map, vmap, fr, data_map, st)
            )
            st1 = (
                lambda __th_1:
                    (lambda __th_2: xa_be_x64_emit_epilogue(fr, __th_2))(xa_be_x64_emit_prof_exit(fr, __th_1))
            )(st0)
            if (tg is None):
                return xa_be_x64_emit([7, flbl], st1)
            else:
                __th_1 = st1
                __th_2 = xa_be_x64_emit([15, 11, flbl], __th_1)
                __th_3 = xa_be_x64_emit([4, 0, tg], __th_2)
                return xa_be_x64_emit([7, "rt_tail_guard"], __th_3)
        elif al_equal(opstr, "tailcall.clo"):
            return xa_be_x64_emit_tailcall_clo(args, xa_air_term_attrs(term), air_fn, ctx, st)
        elif al_equal(opstr, "tailcall.rt"):
            return xa_be_x64_lower_term_tailcall_rt(args, term, valtbl, loc_map, vmap, fr, data_map, st)
        elif al_equal(opstr, "h.catch-ret"):
            return xa_be_x64_lower_term_catch_ret(args, loc_map, vmap, fr, data_map, st)
        elif al_equal(opstr, "trap"):
            return xa_be_x64_lower_term_trap(args, air_fn, loc_map, vmap, fr, data_map, st)
        elif al_equal(opstr, "unreachable"):
            return xa_be_x64_emit_trap_call("rt_err_type", fr, st)
        else:
            raise RuntimeError(("Unknown AIR terminator: " + opstr))

# Lower a `tailcall.rt` terminator (variadic RT ABI via (argc, argv_ptr) or SysV fixed-arg ABI).
def xa_be_x64_lower_term_tailcall_rt(args, term, valtbl, loc_map, vmap, fr, data_map, st):
    rt_name = xa_air_v_callee_name(args)
    cargs = tail(args)
    var_p = xa_be_x64_rt_variadic_p(rt_name)
    tg = xa_be_x64_retguard_code(xa_air_term_attrs(term))
    if al_truthy(var_p):
        argc = xa_list_len(cargs)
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
                                                (
                                                    lambda __th_6:
                                                        xa_be_x64_scrub_stage_slots(argc, fr, __th_6)
                                                )(xa_be_x64_emit([9, rt_name], __th_5))
                                        )(xa_be_x64_emit([150, 224, 0], __th_4))
                                )(xa_be_x64_emit(
                                        ([4, 6, 0] if al_num_eq(argc, 0) else [14, 6, 5, xa_be_x64_stage_argv_off(fr, argc)]),
                                        __th_3
                                    ))
                        )(xa_be_x64_emit([4, 7, argc], __th_2))
                )(xa_be_x64_stage_argv_loop(cargs, 0, argc, fr, loc_map, vmap, data_map, __th_1))
        )(st)
        if (tg is None):
            return xa_be_x64_emit_mv_fwd_epilogue(fr, st1)
        else:
            __th_1 = st1
            __th_2 = xa_be_x64_emit([4, 11, tg], __th_1)
            __th_3 = xa_be_x64_emit([9, "rt_tail_guard_chk"], __th_2)
            __th_4 = xa_be_x64_emit_prof_exit(fr, __th_3)
            __th_5 = xa_be_x64_emit_epilogue(fr, __th_4)
            return xa_be_x64_emit([21], __th_5)
    else:
        st1 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (lambda __th_3: xa_be_x64_emit_epilogue(fr, __th_3))(xa_be_x64_emit_prof_exit(fr, __th_2))
                )(xa_be_x64_emit_fixed_args_setup(cargs, None, valtbl, loc_map, vmap, fr, data_map, __th_1))
        )(st)
        if (tg is None):
            return xa_be_x64_emit([7, rt_name], st1)
        else:
            __th_1 = st1
            __th_2 = xa_be_x64_emit([15, 11, rt_name], __th_1)
            __th_3 = xa_be_x64_emit([4, 0, tg], __th_2)
            return xa_be_x64_emit([7, "rt_tail_guard"], __th_3)

# Emit a list of x86-64 IR instructions sequentially into codegen state `st`.
# local
def xa_be_x64_emit_seq(xs, st):
    if (xs is None):
        return st
    else:
        return xa_be_x64_emit_seq(tail(xs), xa_be_x64_emit(head(xs), st))

# Lower an `h.catch-ret` terminator unwinding active arenas and returning 0/1/N values to the handler.
def xa_be_x64_lower_term_catch_ret(args, loc_map, vmap, fr, data_map, st):
    m = xa_list_len(args)
    if al_num_eq(m, 0):
        return xa_be_x64_emit_seq([[150, 224, 0], [4, 7, 7], [7, "rt_unwind_return"]], st)
    elif al_num_eq(m, 1):
        __th_1 = st
        __th_2 = xa_be_x64_emit([150, 224, 0], __th_1)
        __th_3 = xa_be_x64_load_op_gpr(head(args), 7, loc_map, vmap, fr, True, data_map, __th_2)
        return xa_be_x64_emit([7, "rt_unwind_return"], __th_3)
    else:
        lnoa_r = xa_be_x64_new_lbl(".Lcrna_", st)
        lnoa = head(lnoa_r)
        st1 = xa_be_x64_store_mv_extra(args, 0, True, loc_map, vmap, fr, data_map, tail(lnoa_r))
        mv_pairs = xa_be_x64_mv_reg_pairs_typed(args, ["rdi", "rdx", "rcx", "r8"], True, loc_map, vmap, None, None)
        movs = (None if (head(mv_pairs) is None) else xa_air_ra_resolve_parcopy(head(mv_pairs), "r11"))
        __th_1 = (
            raise_err(("catch-ret parcopy err: " + nth(1, movs)))
            if (pairp(movs) and al_eq(head(movs), sym("err")))
            else xa_be_x64_emit_parcopy_movs(movs, fr, st1)
        )
        __th_2 = xa_be_x64_load_imm_typed_args(tail(mv_pairs), loc_map, vmap, fr, data_map, __th_1)
        return xa_be_x64_emit_seq([
            [70, 9, 208],
            [10, 9, 0],
            [5, "e", "rt_unwind_return"],
            [70, 0, 65496],
            [10, 0, 0],
            [5, "e", lnoa],
            [18, 7],
            [18, 2],
            [18, 1],
            [18, 8],
            [18, 9],
            [1, 10, 4],
            [31, 4, -16],
            [18, 10],
            [12, 4, 8],
            [2, 7, 9, 8],
            [1, 6, 9],
            [9, "rt_arena_unwind_to"],
            [11, 4, 8],
            [19, 10],
            [1, 4, 10],
            [19, 9],
            [19, 8],
            [19, 1],
            [19, 2],
            [19, 7],
            [0, lnoa],
            [4, 11, m],
            [71, 216, 11],
            [2, 10, 9, 16],
            [71, 224, 10],
            [2, 10, 9, 0],
            [71, 208, 10],
            [2, 5, 9, 8],
            [2, 4, 9, 16],
            [2, 11, 9, 24],
            [1, 0, 7],
            [60, 11]
        ], __th_2)

# Lower a `trap` terminator (user `error` w/ argv, typed `i64`-guard trap w/ bad value, or unary rt_err_* trap).
def xa_be_x64_lower_term_trap(args, air_fn, loc_map, vmap, fr, data_map, st):
    kind = str(xa_air_v_op_arg1(head(args)))
    if al_equal(kind, "leaf_bail"):
        return xa_be_x64_leaf_bail_lower(data_map, st)
    elif al_equal(kind, "user"):
        targs = tail(args)
        argc = xa_list_len(targs)
        st1 = xa_be_x64_stage_argv_loop(targs, 0, argc, fr, loc_map, vmap, data_map, st)
        st2 = (
            xa_be_x64_emit_nil_gc_range(xa_list_len(xa_be_x64_fr_saved_roots(fr)), xa_be_x64_fr_stage_start(fr), st1)
            if ((argc > 0) and
                al_truthy(xa_be_x64_fr_counted_p(fr)) and
                al_truthy(xa_cmod_o2_p(nth(2, st1))) and
                (xa_be_x64_fr_n_tot(fr) <= 50) and
                al_truthy((
                    lambda fblks:
                        al_bool((not al_truthy(xa_be_x64_fn_has_handler_p(fblks, 0, xa_air_v_nblks(fblks)))))
                )(xa_air_fn_blocks(air_fn))))
            else st1
        )
        __th_1 = st2
        __th_2 = xa_be_x64_emit([4, 7, argc], __th_1)
        __th_3 = xa_be_x64_emit(
            ([4, 6, 0] if al_num_eq(argc, 0) else [14, 6, 5, xa_be_x64_stage_argv_off(fr, argc)]),
            __th_2
        )
        return xa_be_x64_emit_trap_call("rt_b_error", fr, __th_3)
    elif (al_equal(kind, "i64") and pairp(tail(args))):
        __th_1 = st
        __th_2 = xa_be_x64_load_op_gpr(nth(1, args), 7, loc_map, vmap, fr, None, data_map, __th_1)
        __th_3 = xa_be_x64_emit([1, 6, 7], __th_2)
        return xa_be_x64_emit_trap_call(xa_be_x64_trap_label(kind), fr, __th_3)
    else:
        return xa_be_x64_emit_trap_call(xa_be_x64_trap_label(kind), fr, st)

# Gather RA locations, resolved x64 operands, and liveness flags for a catch handler block's parameters.
def xa_be_x64_collect_handler_params(params, loc_map, vmap, fr, ra_acc, xl_acc, live_acc):
    if (params is None):
        return [reverse(ra_acc), reverse(xl_acc), reverse(live_acc)]
    else:
        pname = xa_air_v_param_name(head(params))
        vid = xa_air_ra_vmap_get(vmap, pname)
        live_p = xa_be_x64_live_vid_p(xa_be_x64_fr_live_m(fr), vid)
        raloc = loc_map.get(vid)
        xloc = xa_be_x64_resolve_loc(raloc, fr)
        return xa_be_x64_collect_handler_params(tail(params), loc_map, vmap, fr, cons(raloc, ra_acc), cons(xloc, xl_acc), cons(live_p, live_acc))

# Emit catch-handler landing-pad prologue: restore callee-saved roots, scrub non-payload caller-saved regs
# (TC catch pointers and dead thrower regs), and receive caught payloads while clearing the MV marker.
def xa_be_x64_emit_handler_entry(blk, ctx, st):
    fr = al_at(ctx, 4)
    loc_map = al_at(ctx, 2)
    vmap = al_at(ctx, 3)
    params = xa_air_blk_params(blk)
    np = xa_list_len(params)
    st0 = xa_be_x64_restore_roots_counted(xa_be_x64_fr_saved_roots(fr), 0, st)
    st1 = xa_be_x64_emit_seq([[163, 6, 6], [163, 7, 7], [163, 9, 9], [163, 10, 10]], st0)
    if al_num_eq(np, 0):
        return xa_be_x64_emit_seq([[163, 1, 1], [163, 2, 2], [163, 8, 8], [150, 224, 0]], st1)
    elif al_num_eq(np, 1):
        p0 = head(params)
        pname = xa_air_v_param_name(p0)
        live0 = xa_be_x64_vname_live_p(pname, vmap, xa_be_x64_fr_live_m(fr))
        st1b = xa_be_x64_emit_seq([[163, 1, 1], [163, 2, 2], [163, 8, 8]], st1)
        st2 = (
            xa_be_x64_store_gpr(xa_be_x64_vreg_loc(pname, loc_map, vmap, fr), 0, st1b)
            if al_truthy(live0)
            else st1b
        )
        return xa_be_x64_emit([150, 224, 0], st2)
    else:
        hp = xa_be_x64_collect_handler_params(params, loc_map, vmap, fr, None, None, None)
        st2 = xa_be_x64_emit_mv_gpr_recv_core(nth(0, hp), nth(1, hp), nth(2, hp), fr, None, st1)
        return xa_be_x64_scrub_unused_mv_regs(nth(1, hp), nth(2, hp), 0, st2)

# Classify a narrow l.load*/l.loadx plus the single-use l.zext/l.sext of its result as one fused load: 'zext (emit
# the zero-extending load) or 'sext (the plain movsx/movsxd load already sign-extends to 64 bits), else nil.
def xa_be_x64_fusible_load_ext_kind(ins0, ins1, use_cnt_m):
    op1_raw = xa_air_inst_op(ins1)
    op1 = (op1_raw if stringp(op1_raw) else str(op1_raw))
    ek = (sym("zext") if al_equal(op1, "l.zext") else (sym("sext") if al_equal(op1, "l.sext") else None))
    if (ek is None):
        return None
    else:
        op0_raw = xa_air_inst_op(ins0)
        op0 = (op0_raw if stringp(op0_raw) else str(op0_raw))
        if (not (al_equal(op0, "l.load") or
            al_equal(op0, "l.load.imm") or
            al_equal(op0, "l.load.vol") or
            al_equal(op0, "l.load.acq") or
            al_equal(op0, "l.load.sc") or
            al_equal(op0, "l.loadx"))):
            return None
        else:
            d0s = xa_air_inst_dsts(ins0)
            d1s = xa_air_inst_dsts(ins1)
            if (not (pairp(d0s) and (tail(d0s) is None) and pairp(d1s) and (tail(d1s) is None))):
                return None
            else:
                ld0 = head(d0s)
                vname = xa_air_v_dst_name(ld0)
                dty0 = str(xa_air_v_dst_type(ld0))
                args0 = xa_air_inst_args(ins0)
                has_ty0 = (pairp(args0) and al_eq(xa_air_v_op_tag(head(args0)), sym("imm-type")))
                mty0 = (str(xa_air_v_op_arg1(head(args0))) if al_truthy(has_ty0) else dty0)
                args1 = xa_air_inst_args(ins1)
                has_ty1 = (pairp(args1) and al_eq(xa_air_v_op_tag(head(args1)), sym("imm-type")))
                src1 = (nth(1, args1) if al_truthy(has_ty1) else head(args1))
                dty1 = str(xa_air_v_dst_type(head(d1s)))
                if (al_equal(xa_be_x64_use_cnt(use_cnt_m, vname), 1) and
                    al_eq(xa_air_v_op_tag(src1), sym("var")) and
                    al_equal(xa_air_v_op_arg1(src1), vname) and
                    al_truthy((
                        (
                            (
                                al_equal(mty0, "i8") and
                                (al_equal(dty0, "i8") and (al_equal(dty1, "i64") or al_equal(dty1, "i32")))
                            ) or
                            (
                                (
                                    al_equal(mty0, "i16") and
                                    (al_equal(dty0, "i16") and (al_equal(dty1, "i64") or al_equal(dty1, "i32")))
                                ) or
                                (al_equal(mty0, "i32") and (al_equal(dty0, "i32") and al_equal(dty1, "i64")))
                            )
                        )
                        if al_eq(ek, sym("zext"))
                        else (
                            al_equal(mty0, dty0) and
                            (
                                al_equal(dty1, "i64") and
                                (al_equal(mty0, "i8") or (al_equal(mty0, "i16") or al_equal(mty0, "i32")))
                            )
                        )
                    ))):
                    return ek
                else:
                    return None

# Fuse a single-use integer comparison immediately feeding `l.select` into direct `cmp` + `cmovcc`,
# avoiding `setcc` + `movzx` + `test` materialization while respecting operand aliasing and flag safety.
def xa_be_x64_try_cmp_select(ins0, ins1, ctx, st):
    op1_raw = xa_air_inst_op(ins1)
    op1 = (op1_raw if stringp(op1_raw) else str(op1_raw))
    if (not al_equal(op1, "l.select")):
        return None
    else:
        op0_raw = xa_air_inst_op(ins0)
        op0 = (op0_raw if stringp(op0_raw) else str(op0_raw))
        if (not al_truthy(xa_be_x64_cmp_op_p(op0))):
            return None
        else:
            d0s = xa_air_inst_dsts(ins0)
            d1s = xa_air_inst_dsts(ins1)
            a1s = xa_air_inst_args(ins1)
            if (not (pairp(d0s) and
                (tail(d0s) is None) and
                pairp(d1s) and
                (tail(d1s) is None) and
                pairp(a1s) and
                al_eq(xa_air_v_op_tag(head(a1s)), sym("var")))):
                return None
            else:
                cname = xa_air_v_dst_name(head(d0s))
                if (not (al_equal(xa_air_v_op_arg1(head(a1s)), cname) and
                    al_equal(xa_be_x64_use_cnt(al_at(ctx, 8), cname), 1))):
                    return None
                else:
                    data_map = al_at(ctx, 1)
                    loc_map = al_at(ctx, 2)
                    vmap = al_at(ctx, 3)
                    fr = al_at(ctx, 4)
                    dst_xloc = xa_be_x64_vreg_loc(xa_air_v_dst_name(head(d1s)), loc_map, vmap, fr)
                    dg = xa_be_x64_op_gpr_id(dst_xloc)
                    op_t = nth(1, a1s)
                    op_f = nth(2, a1s)
                    if (not ((dg >= 0) and
                        al_truthy(xa_be_x64_sel_arm_ok_p(op_t, loc_map, vmap, fr)) and
                        al_truthy(xa_be_x64_sel_arm_ok_p(op_f, loc_map, vmap, fr)))):
                        return None
                    else:
                        a0s = xa_air_inst_args(ins0)
                        op_a = nth(0, a0s)
                        op_b = nth(1, a0s)
                        ag = xa_be_x64_sel_op_gpr(op_a, loc_map, vmap, fr)
                        bg = xa_be_x64_sel_op_gpr(op_b, loc_map, vmap, fr)
                        tg = xa_be_x64_sel_op_gpr(op_t, loc_map, vmap, fr)
                        fg = xa_be_x64_sel_op_gpr(op_f, loc_map, vmap, fr)
                        safe_t = (True if (tg >= 0) else xa_be_x64_const_flags_safe_p(op_t))
                        safe_f = (True if (fg >= 0) else xa_be_x64_const_flags_safe_p(op_f))
                        cc0 = xa_be_x64_cmp_op_cc(op0)
                        dg_free = (al_bool((not al_num_eq(dg, ag))) and al_bool((not al_num_eq(dg, bg))))
                        if (al_num_eq(dg, tg) and al_num_eq(dg, fg)):
                            return st
                        elif (al_num_eq(dg, tg) and al_truthy(safe_f)):
                            cres = xa_be_x64_emit_cmp_flags_cc(cc0, [dg], op_a, op_b, loc_map, vmap, fr, data_map, st)
                            inv = xa_be_x64_invert_cc(head(cres))
                            s1 = (tail(cres) if (fg >= 0) else xa_be_x64_load_const_reg(op_f, 11, None, data_map, tail(cres)))
                            return xa_be_x64_emit([76, inv, dg, (fg if (fg >= 0) else 11)], s1)
                        elif (al_num_eq(dg, fg) and al_truthy(safe_t)):
                            cres = xa_be_x64_emit_cmp_flags_cc(cc0, [dg], op_a, op_b, loc_map, vmap, fr, data_map, st)
                            eff = head(cres)
                            s1 = (tail(cres) if (tg >= 0) else xa_be_x64_load_const_reg(op_t, 11, None, data_map, tail(cres)))
                            return xa_be_x64_emit([76, eff, dg, (tg if (tg >= 0) else 11)], s1)
                        elif (al_truthy(dg_free) and al_truthy(safe_t)):
                            s0 = xa_be_x64_emit_sel_load_gpr(op_f, dg, fg, data_map, st)
                            forb = ([dg, tg] if (tg >= 0) else [dg])
                            cres = xa_be_x64_emit_cmp_flags_cc(cc0, forb, op_a, op_b, loc_map, vmap, fr, data_map, s0)
                            eff = head(cres)
                            s1 = (tail(cres) if (tg >= 0) else xa_be_x64_load_const_reg(op_t, 11, None, data_map, tail(cres)))
                            return xa_be_x64_emit([76, eff, dg, (tg if (tg >= 0) else 11)], s1)
                        elif (al_truthy(dg_free) and al_truthy(safe_f)):
                            s0 = xa_be_x64_emit_sel_load_gpr(op_t, dg, tg, data_map, st)
                            forb = ([dg, fg] if (fg >= 0) else [dg])
                            cres = xa_be_x64_emit_cmp_flags_cc(cc0, forb, op_a, op_b, loc_map, vmap, fr, data_map, s0)
                            inv = xa_be_x64_invert_cc(head(cres))
                            s1 = (tail(cres) if (fg >= 0) else xa_be_x64_load_const_reg(op_f, 11, None, data_map, tail(cres)))
                            return xa_be_x64_emit([76, inv, dg, (fg if (fg >= 0) else 11)], s1)
                        elif (al_truthy(safe_t) and al_truthy(safe_f)):
                            cres = xa_be_x64_emit_cmp_flags_cc(cc0, None, op_a, op_b, loc_map, vmap, fr, data_map, st)
                            eff = head(cres)
                            s1 = xa_be_x64_emit_sel_load_gpr(op_f, dg, fg, data_map, tail(cres))
                            s2 = (s1 if (tg >= 0) else xa_be_x64_load_const_reg(op_t, 11, None, data_map, s1))
                            return xa_be_x64_emit([76, eff, dg, (tg if (tg >= 0) else 11)], s2)
                        else:
                            return None

# Fuse `(l.shl idx k)` (k in 1..3) + `(l.add|l.ptr.add base s)` [+ `(l.load|l.store p disp)` [+ `l.zext`]]
# into a single SIB `lea-sib` or indexed SIB load/store, and `(l.add|l.ptr.add base idx)` + i8 load/store into SIB.
# Returns `(cons consumed-count new-st)` on match, else nil.
# local
def xa_be_x64_try_shl_add_mem(insts, i, n, air_fn, ctx, st, ins0, shl_p):
    d0s = xa_air_inst_dsts(ins0)
    use_cnt_m = al_at(ctx, 8)
    data_map = al_at(ctx, 1)
    loc_map = al_at(ctx, 2)
    vmap = al_at(ctx, 3)
    fr = al_at(ctx, 4)
    if (al_truthy(shl_p) and
        pairp(d0s) and
        (tail(d0s) is None) and
        al_truthy(xa_be_x64_w64_p(str(xa_air_v_dst_type(head(d0s)))))):
        sname = xa_air_v_dst_name(head(d0s))
        a0s = xa_air_inst_args(ins0)
        op_idx = nth(0, a0s)
        op_k = nth(1, a0s)
        k = (xa_air_v_op_arg1(op_k) if al_eq(xa_air_v_op_tag(op_k), sym("imm-i")) else -1)
        ig = xa_be_x64_sel_op_gpr(op_idx, loc_map, vmap, fr)
        if (not (numberp(k) and
            (k >= 1) and
            (k <= 3) and
            (ig >= 0) and
            (not al_num_eq((ig & 7), 4)) and
            al_equal(xa_be_x64_use_cnt(use_cnt_m, sname), 1))):
            return None
        else:
            ins1 = xa_air_v_inst_at(insts, al_wrap((i + 1)))
            op1_raw = xa_air_inst_op(ins1)
            op1 = (op1_raw if stringp(op1_raw) else str(op1_raw))
            d1s = xa_air_inst_dsts(ins1)
            if (not ((al_equal(op1, "l.add") or al_equal(op1, "l.ptr.add")) and
                pairp(d1s) and
                (tail(d1s) is None) and
                al_truthy(xa_be_x64_w64_p(str(xa_air_v_dst_type(head(d1s))))))):
                return None
            else:
                a1s = xa_air_inst_args(ins1)
                x0 = nth(0, a1s)
                x1 = nth(1, a1s)
                op_base = (x0 if (al_eq(xa_air_v_op_tag(x1), sym("var")) and al_equal(xa_air_v_op_arg1(x1), sname)) else (x1 if (al_eq(xa_air_v_op_tag(x0), sym("var")) and al_equal(xa_air_v_op_arg1(x0), sname)) else None))
                bg = (-1 if (op_base is None) else xa_be_x64_sel_op_gpr(op_base, loc_map, vmap, fr))
                pname = xa_air_v_dst_name(head(d1s))
                if (bg < 0):
                    return None
                else:
                    mem3 = (
                        xa_be_x64_try_sib_mem_tail(insts, al_wrap((i + 2)), n, pname, bg, ig, k, air_fn, ctx, st)
                        if ((al_wrap((i + 2)) < n) and
                            al_equal(xa_be_x64_use_cnt(use_cnt_m, pname), 1) and
                            al_truthy(xa_be_x64_sib_regs_ok_p(bg, ig)) and
                            (al_num_eq(k, 3) or al_num_eq(k, 2)))
                        else None
                    )
                    if (not (mem3 is None)):
                        return cons(al_wrap((2 + head(mem3))), tail(mem3))
                    else:
                        p_xloc = xa_be_x64_vreg_loc(pname, loc_map, vmap, fr)
                        dg = xa_be_x64_op_gpr_id(p_xloc)
                        rd = (dg if (dg >= 0) else 11)
                        return cons(
                            2,
                            (
                                lambda __th_1:
                                    (
                                        lambda __th_2:
                                            xa_be_x64_store_gpr(p_xloc, rd, __th_2)
                                    )(xa_be_x64_emit([148, rd, bg, ig, k, 0], __th_1))
                            )(st)
                        )
    elif ((not al_truthy(shl_p)) and
        pairp(d0s) and
        (tail(d0s) is None) and
        al_truthy(xa_be_x64_w64_p(str(xa_air_v_dst_type(head(d0s)))))):
        pname = xa_air_v_dst_name(head(d0s))
        a0s = xa_air_inst_args(ins0)
        g0 = xa_be_x64_sel_op_gpr(nth(0, a0s), loc_map, vmap, fr)
        g1 = xa_be_x64_sel_op_gpr(nth(1, a0s), loc_map, vmap, fr)
        if (not (al_equal(xa_be_x64_use_cnt(use_cnt_m, pname), 1) and
            (al_truthy(xa_be_x64_sib_regs_ok_p(g0, g1)) or al_truthy(xa_be_x64_sib_regs_ok_p(g1, g0))))):
            return None
        else:
            swap_p = al_bool((not al_truthy(xa_be_x64_sib_regs_ok_p(g0, g1))))
            sb = (g1 if al_truthy(swap_p) else g0)
            si = (g0 if al_truthy(swap_p) else g1)
            mem2 = xa_be_x64_try_sib_mem_tail(insts, al_wrap((i + 1)), n, pname, sb, si, 0, air_fn, ctx, st)
            if (mem2 is None):
                return None
            else:
                return cons(al_wrap((1 + head(mem2))), tail(mem2))
    else:
        return None

# Match a trailing non-atomic `l.load`/`l.load.imm` (plus optional `l.zext`) or `l.store` consuming pointer `pname`
# computed as `bg + ig*(1<<k)` (k in {0,2,3}) and emit one direct x86-64 SIB memory op.
def xa_be_x64_try_sib_mem_tail(insts, m_idx, n, pname, bg, ig, k, air_fn, ctx, st):
    ins = xa_air_v_inst_at(insts, m_idx)
    op_raw = xa_air_inst_op(ins)
    op = (op_raw if stringp(op_raw) else str(op_raw))
    args = xa_air_inst_args(ins)
    has_ty = (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")))
    rem = (tail(args) if al_truthy(has_ty) else args)
    op_b = (nth(0, rem) if pairp(rem) else None)
    op_off = (nth(1, rem) if (pairp(rem) and pairp(tail(rem))) else None)
    disp = (
        xa_air_v_op_arg1(op_off)
        if ((not (op_off is None)) and
            al_eq(xa_air_v_op_tag(op_off), sym("imm-i")) and
            al_truthy(xa_be_x64_i32_fits(xa_air_v_op_arg1(op_off))))
        else None
    )
    data_map = al_at(ctx, 1)
    loc_map = al_at(ctx, 2)
    vmap = al_at(ctx, 3)
    fr = al_at(ctx, 4)
    if (not ((not (op_b is None)) and
        al_eq(xa_air_v_op_tag(op_b), sym("var")) and
        al_equal(xa_air_v_op_arg1(op_b), pname) and
        (not (disp is None)) and
        (not (al_num_eq(bg, 5) and (disp < 0))))):
        return None
    elif (al_equal(op, "l.load") or al_equal(op, "l.load.imm")):
        dsts = xa_air_inst_dsts(ins)
        d0 = head(dsts)
        dty = str(xa_air_v_dst_type(d0))
        mty = (str(xa_air_v_op_arg1(head(args))) if al_truthy(has_ty) else dty)
        if ((al_num_eq(k, 3) or al_num_eq(k, 0)) and
            al_truthy(xa_be_x64_w64_p(mty)) and
            al_truthy(xa_be_x64_w64_p(dty))):
            dx = xa_be_x64_vreg_loc(xa_air_v_dst_name(d0), loc_map, vmap, fr)
            dg = xa_be_x64_op_gpr_id(dx)
            rd = (dg if (dg >= 0) else 11)
            lop = (44 if al_num_eq(k, 3) else 187)
            return cons(
                1,
                (
                    lambda __th_1:
                        (
                            lambda __th_2:
                                xa_be_x64_store_gpr(dx, rd, __th_2)
                        )(xa_be_x64_emit(([lop, rd, bg, ig] if al_num_eq(disp, 0) else [lop, rd, bg, ig, disp]), __th_1))
                )(st)
            )
        elif ((al_equal(mty, "f64") or al_equal(mty, "f32")) and
            al_equal(mty, dty) and
            (xa_be_x64_op_xmm_id(xa_be_x64_vreg_loc(xa_air_v_dst_name(d0), loc_map, vmap, fr)) >= 0)):
            return cons(
                1,
                xa_be_x64_emit(
                    [
                        (196 if al_equal(mty, "f64") else 197),
                        xa_be_x64_op_xmm_id(xa_be_x64_vreg_loc(xa_air_v_dst_name(d0), loc_map, vmap, fr)),
                        bg,
                        ig,
                        disp,
                        k
                    ],
                    st
                )
            )
        elif (al_num_eq(k, 2) and al_equal(mty, "i32") and al_equal(dty, "i32")):
            ek = (
                xa_be_x64_fusible_load_ext_kind(ins, xa_air_v_inst_at(insts, al_wrap((m_idx + 1))), al_at(ctx, 8))
                if (al_wrap((m_idx + 1)) < n)
                else None
            )
            d_ins = (ins if (ek is None) else xa_air_v_inst_at(insts, al_wrap((m_idx + 1))))
            dx = xa_be_x64_vreg_loc(xa_air_v_dst_name(head(xa_air_inst_dsts(d_ins))), loc_map, vmap, fr)
            dg = xa_be_x64_op_gpr_id(dx)
            rd = (dg if (dg >= 0) else 11)
            opc = (42 if al_eq(ek, sym("zext")) else 120)
            return cons(
                (1 if (ek is None) else 2),
                (
                    lambda __th_1:
                        (
                            lambda __th_2:
                                xa_be_x64_store_gpr(dx, rd, __th_2)
                        )(xa_be_x64_emit(([opc, rd, bg, ig] if al_num_eq(disp, 0) else [opc, rd, bg, ig, disp]), __th_1))
                )(st)
            )
        elif (al_num_eq(k, 0) and al_equal(mty, "i8") and al_equal(dty, "i8")):
            ek = (
                xa_be_x64_fusible_load_ext_kind(ins, xa_air_v_inst_at(insts, al_wrap((m_idx + 1))), al_at(ctx, 8))
                if (al_wrap((m_idx + 1)) < n)
                else None
            )
            d_ins = (ins if (ek is None) else xa_air_v_inst_at(insts, al_wrap((m_idx + 1))))
            dx = xa_be_x64_vreg_loc(xa_air_v_dst_name(head(xa_air_inst_dsts(d_ins))), loc_map, vmap, fr)
            dg = xa_be_x64_op_gpr_id(dx)
            rd = (dg if (dg >= 0) else 11)
            st1 = xa_be_x64_emit(([40, rd, bg, ig] if al_num_eq(disp, 0) else [40, rd, bg, ig, disp]), st)
            return cons(
                (1 if (ek is None) else 2),
                xa_be_x64_store_gpr(
                    dx,
                    rd,
                    (st1 if al_eq(ek, sym("zext")) else xa_be_x64_wrap_reg_width(rd, "i8", True, st1))
                )
            )
        else:
            return None
    elif al_equal(op, "l.store"):
        op_val = nth(2, rem)
        vty = xa_air_v_op_type(op_val, xa_air_fn_valtbl(air_fn))
        mty = str((xa_air_v_op_arg1(head(args)) if al_truthy(has_ty) else (vty if (not (vty is None)) else "i64")))
        sop = (45 if (al_num_eq(k, 3) and al_truthy(xa_be_x64_w64_p(mty))) else (188 if (al_num_eq(k, 0) and al_truthy(xa_be_x64_w64_p(mty))) else (43 if (al_num_eq(k, 2) and al_equal(mty, "i32")) else (41 if (al_num_eq(k, 0) and al_equal(mty, "i8")) else 0))))
        if al_num_eq(sop, 0):
            return None
        else:
            vg = xa_be_x64_sel_op_gpr(op_val, loc_map, vmap, fr)
            if (vg >= 0):
                return cons(1, xa_be_x64_emit(([sop, bg, ig, vg] if al_num_eq(disp, 0) else [sop, bg, ig, vg, disp]), st))
            else:
                return cons(
                    1,
                    (
                        lambda __th_1:
                            (
                                lambda __th_2:
                                    xa_be_x64_emit(([sop, bg, ig, 11] if al_num_eq(disp, 0) else [sop, bg, ig, 11, disp]), __th_2)
                            )(xa_be_x64_load_op_gpr(op_val, 11, loc_map, vmap, fr, None, data_map, __th_1))
                    )(st)
                )
    else:
        return None

# Emit one widening 64x64->128-bit `mul` (63) or `imul` (64) using commutativity to avoid copies into rax/r11,
# storing the low 64 bits (rax) to `d-lo-xloc` when non-nil and the high 64 bits (rdx) to `d-hi-xloc`.
def xa_be_x64_emit_mul_wide(mul_op, op_a, op_b, d_lo_xloc, d_hi_xloc, loc_map, vmap, fr, data_map, st):
    ag = xa_be_x64_sel_op_gpr(op_a, loc_map, vmap, fr)
    bg = xa_be_x64_sel_op_gpr(op_b, loc_map, vmap, fr)
    st1 = (xa_be_x64_emit([mul_op, bg], st) if (al_num_eq(ag, 0) and (bg >= 0)) else (xa_be_x64_emit([mul_op, ag], st) if (al_num_eq(bg, 0) and (ag >= 0)) else ((
        lambda __th_1:
            (
                lambda __th_2:
                    xa_be_x64_emit([mul_op, bg], __th_2)
            )(xa_be_x64_load_op_gpr(op_a, 0, loc_map, vmap, fr, None, data_map, __th_1))
    )(st) if ((bg >= 0) and (not al_num_eq(bg, 0))) else ((
        lambda __th_1:
            (
                lambda __th_2:
                    xa_be_x64_emit([mul_op, ag], __th_2)
            )(xa_be_x64_load_op_gpr(op_b, 0, loc_map, vmap, fr, None, data_map, __th_1))
    )(st) if ((ag >= 0) and (not al_num_eq(ag, 0))) else (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            xa_be_x64_emit([mul_op, 11], __th_3)
                    )(xa_be_x64_load_op_gpr(op_a, 0, loc_map, vmap, fr, None, data_map, __th_2))
            )(xa_be_x64_load_op_gpr(op_b, 11, loc_map, vmap, fr, None, data_map, __th_1))
    )(st)))))
    if (d_lo_xloc is None):
        return xa_be_x64_store_gpr(d_hi_xloc, 2, st1)
    else:
        lg = xa_be_x64_op_gpr_id(d_lo_xloc)
        hg = xa_be_x64_op_gpr_id(d_hi_xloc)
        if (al_num_eq(lg, 2) and al_num_eq(hg, 0)):
            __th_1 = st1
            __th_2 = xa_be_x64_emit([1, 11, 0], __th_1)
            __th_3 = xa_be_x64_emit([1, 0, 2], __th_2)
            return xa_be_x64_emit([1, 2, 11], __th_3)
        elif al_num_eq(lg, 2):
            __th_1 = st1
            __th_2 = xa_be_x64_store_gpr(d_hi_xloc, 2, __th_1)
            return xa_be_x64_store_gpr(d_lo_xloc, 0, __th_2)
        else:
            __th_1 = st1
            __th_2 = xa_be_x64_store_gpr(d_lo_xloc, 0, __th_1)
            return xa_be_x64_store_gpr(d_hi_xloc, 2, __th_2)

# Fuse adjacent `(l.mul a b)` and `(l.umulh|l.mulh a b)` (in either instruction or operand order) into one widening
# `mul`/`imul` instruction producing both low (rax) and high (rdx) 64-bit products; returns updated state or nil.
def xa_be_x64_try_mul_mulh(ins0, ins1, ctx, st):
    op0_raw = xa_air_inst_op(ins0)
    op0 = (op0_raw if stringp(op0_raw) else str(op0_raw))
    op1_raw = xa_air_inst_op(ins1)
    op1 = (op1_raw if stringp(op1_raw) else str(op1_raw))
    fwd_p = (al_equal(op0, "l.mul") and (al_equal(op1, "l.umulh") or al_equal(op1, "l.mulh")))
    rev_p = (
        al_bool((not al_truthy(fwd_p))) and
        (al_equal(op1, "l.mul") and (al_equal(op0, "l.umulh") or al_equal(op0, "l.mulh")))
    )
    if (not (al_truthy(fwd_p) or al_truthy(rev_p))):
        return None
    else:
        d0s = xa_air_inst_dsts(ins0)
        d1s = xa_air_inst_dsts(ins1)
        if (not (pairp(d0s) and
            (tail(d0s) is None) and
            pairp(d1s) and
            (tail(d1s) is None) and
            al_truthy(xa_be_x64_w64_p(str(xa_air_v_dst_type(head(d0s))))) and
            al_truthy(xa_be_x64_w64_p(str(xa_air_v_dst_type(head(d1s))))))):
            return None
        else:
            a0s = xa_air_inst_args(ins0)
            a1s = xa_air_inst_args(ins1)
            x0 = nth(0, a0s)
            y0 = nth(1, a0s)
            x1 = nth(0, a1s)
            y1 = nth(1, a1s)
            same_args = ((al_equal(x0, x1) and al_equal(y0, y1)) or (al_equal(x0, y1) and al_equal(y0, x1)))
            if (not al_truthy(same_args)):
                return None
            else:
                data_map = al_at(ctx, 1)
                loc_map = al_at(ctx, 2)
                vmap = al_at(ctx, 3)
                fr = al_at(ctx, 4)
                lo_d = (head(d0s) if al_truthy(fwd_p) else head(d1s))
                hi_d = (head(d1s) if al_truthy(fwd_p) else head(d0s))
                lo_xloc = xa_be_x64_vreg_loc(xa_air_v_dst_name(lo_d), loc_map, vmap, fr)
                hi_xloc = xa_be_x64_vreg_loc(xa_air_v_dst_name(hi_d), loc_map, vmap, fr)
                if al_equal(lo_xloc, hi_xloc):
                    raise RuntimeError("xa-be-x64-try-mul-mulh: fused lo/hi share location")
                else:
                    mul_op = (63 if al_equal((op1 if al_truthy(fwd_p) else op0), "l.umulh") else 64)
                    return xa_be_x64_emit_mul_wide(mul_op, x0, y0, lo_xloc, hi_xloc, loc_map, vmap, fr, data_map, st)

# Fuse `(= (t T) (l.trunc (type T) src))` + `(l.store (type T) base off (var t))` (non-volatile only) when `t` has
# 1 use, `T` is `i8`/`i16`/`i32`, and `src` lives in a GPR (never clobbered by `emit-store` address materialization).
# local
def xa_be_x64_try_trunc_store(ins, ins1, ctx, st):
    op0 = str(xa_air_inst_op(ins))
    op1 = str(xa_air_inst_op(ins1))
    if (not (al_equal(op0, "l.trunc") and al_equal(op1, "l.store"))):
        return None
    else:
        d0s = xa_air_inst_dsts(ins)
        a0 = xa_air_inst_args(ins)
        a1 = xa_air_inst_args(ins1)
        if (not (pairp(d0s) and
            (tail(d0s) is None) and
            pairp(a0) and
            pairp(tail(a0)) and
            al_eq(xa_air_v_op_tag(head(a0)), sym("imm-type")) and
            pairp(a1) and
            pairp(tail(a1)) and
            pairp(tail(tail(a1))) and
            pairp(tail(tail(tail(a1)))) and
            al_eq(xa_air_v_op_tag(head(a1)), sym("imm-type")))):
            return None
        else:
            tn = xa_air_v_dst_name(head(d0s))
            tty = str(xa_air_v_op_arg1(head(a0)))
            src = nth(1, a0)
            sty = str(xa_air_v_op_arg1(head(a1)))
            base = nth(1, a1)
            off = nth(2, a1)
            val = nth(3, a1)
            uc = xa_be_x64_use_cnt(al_at(ctx, 8), tn)
            sg = (
                xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(src), al_at(ctx, 2), al_at(ctx, 3), al_at(ctx, 4)))
                if al_eq(xa_air_v_op_tag(src), sym("var"))
                else -1
            )
            if (al_equal(tty, sty) and
                (al_equal(tty, "i8") or al_equal(tty, "i16") or al_equal(tty, "i32")) and
                (sg >= 0) and
                (not al_num_eq(sg, 11)) and
                al_num_eq(uc, 1) and
                al_eq(xa_air_v_op_tag(val), sym("var")) and
                al_equal(xa_air_v_op_arg1(val), tn) and
                (not (al_eq(xa_air_v_op_tag(base), sym("var")) and al_equal(xa_air_v_op_arg1(base), tn))) and
                (not (al_eq(xa_air_v_op_tag(off), sym("var")) and al_equal(xa_air_v_op_arg1(off), tn)))):
                return xa_be_x64_emit_store(
                    [head(a1), base, off, src],
                    None,
                    al_at(ctx, 2),
                    al_at(ctx, 3),
                    al_at(ctx, 4),
                    al_at(ctx, 1),
                    st
                )
            else:
                return None

# Sequentially lower a block's non-fused instructions, threading RA instruction positions for arena scrubbing.
# Fast-paths multi-instruction fusion checks by opcode prefix byte so ordinary instructions pay O(1) dispatch.
def xa_be_x64_lower_blk_insts(insts, i, n, bstart, air_fn, ctx, st0):
    if (i >= n):
        return xa_dws_x64_ckpt_end(insts, n, st0)
    else:
        st = xa_dws_x64_ckpt_at(insts, i, st0)
        ins = xa_air_v_inst_at(insts, i)
        op0_raw = xa_air_inst_op(ins)
        opstr = (op0_raw if stringp(op0_raw) else str(op0_raw))
        oplen = al_len(opstr)
        c0 = (al_at(opstr, 0) if (oplen > 0) else 0)
        c2 = (al_at(opstr, 2) if (oplen > 2) else 0)
        rmw = xa_be_x64_rmw_entry(ctx, ins)
        has_next = (
            al_bool((al_wrap((i + 1)) < n)) and
            al_bool((not al_truthy(xa_be_x64_rmw_near_p(ctx, insts, al_wrap((i + 1)), al_wrap((i + 4)), n))))
        )
        ins1 = (xa_air_v_inst_at(insts, al_wrap((i + 1))) if al_truthy(has_next) else None)
        vfused = (
            xa_be_x64_try_vload_widen(ins, ins1, ctx, st)
            if (al_truthy(has_next) and al_num_eq(c0, 118))
            else None
        )
        rot = (
            xa_be_x64_try_rotate(insts, i, n, air_fn, ctx, st)
            if (al_truthy(has_next) and al_num_eq(c0, 108) and al_num_eq(c2, 115))
            else None
        )
        adc = (
            xa_be_x64_try_addc_adc(insts, i, n, ctx, st)
            if (al_truthy(has_next) and
                al_num_eq(c0, 108) and
                al_num_eq(c2, 97) and
                al_equal(opstr, "l.add.c"))
            else None
        )
        lek = (
            xa_be_x64_fusible_load_ext_kind(ins, ins1, al_at(ctx, 8))
            if (al_truthy(has_next) and al_num_eq(c0, 108) and al_num_eq(c2, 108))
            else None
        )
        ts_st = (
            xa_be_x64_try_trunc_store(ins, ins1, ctx, st)
            if (al_truthy(has_next) and al_num_eq(c0, 108) and al_num_eq(c2, 116))
            else None
        )
        if al_eq(rmw, sym("skip")):
            return xa_be_x64_lower_blk_insts(insts, al_wrap((i + 1)), n, bstart, air_fn, ctx, st)
        elif (not (rmw is None)):
            return xa_be_x64_lower_blk_insts(insts, al_wrap((i + 1)), n, bstart, air_fn, ctx, xa_be_x64_emit_rmw(rmw, ctx, st))
        elif (not (rot is None)):
            return xa_be_x64_lower_blk_insts(insts, al_wrap((i + 3)), n, bstart, air_fn, ctx, rot)
        elif (not (adc is None)):
            return xa_be_x64_lower_blk_insts(insts, al_wrap((i + 4)), n, bstart, air_fn, ctx, adc)
        elif (not (vfused is None)):
            return xa_be_x64_lower_blk_insts(insts, al_wrap((i + 2)), n, bstart, air_fn, ctx, vfused)
        elif (not (ts_st is None)):
            return xa_be_x64_lower_blk_insts(insts, al_wrap((i + 2)), n, bstart, air_fn, ctx, ts_st)
        elif (not (lek is None)):
            zd0 = head(xa_air_inst_dsts(ins1))
            zext_p = al_eq(lek, sym("zext"))
            zd0_xloc = xa_be_x64_vreg_loc(xa_air_v_dst_name(zd0), al_at(ctx, 2), al_at(ctx, 3), al_at(ctx, 4))
            dty0 = xa_air_v_dst_type(head(xa_air_inst_dsts(ins)))
            st1 = (
                xa_be_x64_emit_loadx_ex(
                    zd0_xloc,
                    xa_air_inst_args(ins),
                    dty0,
                    zext_p,
                    al_at(ctx, 2),
                    al_at(ctx, 3),
                    al_at(ctx, 4),
                    al_at(ctx, 1),
                    st
                )
                if al_equal(opstr, "l.loadx")
                else xa_be_x64_emit_load_ex(
                    zd0_xloc,
                    xa_air_inst_args(ins),
                    dty0,
                    (al_equal(opstr, "l.load.acq") or al_equal(opstr, "l.load.sc")),
                    zext_p,
                    al_at(ctx, 2),
                    al_at(ctx, 3),
                    al_at(ctx, 4),
                    al_at(ctx, 1),
                    st
                )
            )
            return xa_be_x64_lower_blk_insts(insts, al_wrap((i + 2)), n, bstart, air_fn, ctx, st1)
        else:
            mm_st = (
                xa_be_x64_try_mul_mulh(ins, xa_air_v_inst_at(insts, al_wrap((i + 1))), ctx, st)
                if ((al_wrap((i + 1)) < n) and al_num_eq(c0, 108) and (al_num_eq(c2, 109) or al_num_eq(c2, 117)))
                else None
            )
            if (not (mm_st is None)):
                return xa_be_x64_lower_blk_insts(insts, al_wrap((i + 2)), n, bstart, air_fn, ctx, mm_st)
            else:
                cs_st = (
                    xa_be_x64_try_cmp_select(ins, ins1, ctx, st)
                    if (al_truthy(has_next) and
                        al_num_eq(c0, 108) and
                        (al_num_eq(c2, 101) or
                            al_num_eq(c2, 110) or
                            al_num_eq(c2, 108) or
                            al_num_eq(c2, 103) or
                            al_num_eq(c2, 117)))
                    else None
                )
                if (not (cs_st is None)):
                    return xa_be_x64_lower_blk_insts(insts, al_wrap((i + 2)), n, bstart, air_fn, ctx, cs_st)
                else:
                    shl_p = (al_bool(al_num_eq(c2, 115)) and al_equal(opstr, "l.shl"))
                    sam = (
                        xa_be_x64_try_shl_add_mem(insts, i, n, air_fn, ctx, st, ins, shl_p)
                        if (al_truthy(has_next) and
                            al_num_eq(c0, 108) and
                            (al_truthy(shl_p) or
                                (al_num_eq(c2, 97) and al_equal(opstr, "l.add")) or
                                (al_num_eq(c2, 112) and al_equal(opstr, "l.ptr.add"))))
                        else None
                    )
                    if (not (sam is None)):
                        return xa_be_x64_lower_blk_insts(insts, al_wrap((i + head(sam))), n, bstart, air_fn, ctx, tail(sam))
                    else:
                        ipos = al_wrap((bstart + al_wrap((2 * al_wrap((i + 1))))))
                        st1 = (
                            xa_be_x64_lower_fma_op(ins, opstr, ctx, st)
                            if (al_num_eq(c0, 108) and
                                al_num_eq(c2, 102) and
                                (al_equal(opstr, "l.fma") or al_equal(opstr, "l.fmsub")))
                            else xa_be_x64_lower_inst_op(ins, ipos, air_fn, ctx, st, opstr, c0, c2)
                        )
                        return xa_be_x64_lower_blk_insts(insts, al_wrap((i + 1)), n, bstart, air_fn, ctx, st1)

# Lower the 64-bit rotate idiom at index i (`xa-air-rotl-match`, both shift halves used only by the combine) as
# one `ror r64, 64-k` in the destination's register (r11 when it is spilled). Returns the new state, or nil. The
# rotate writes d two instructions early, which is safe: only x and the dead halves end their lives in the window.
def xa_be_x64_try_rotate(insts, i, n, air_fn, ctx, st):
    m = xa_air_rotl_match(insts, i, n, xa_air_fn_valtbl(air_fn))
    if ((m is None) or
        (not al_equal(xa_be_x64_use_cnt(al_at(ctx, 8), nth(3, m)), 1)) or
        (not al_equal(xa_be_x64_use_cnt(al_at(ctx, 8), nth(4, m)), 1))):
        return None
    else:
        d_xloc = xa_be_x64_vreg_loc(nth(2, m), al_at(ctx, 2), al_at(ctx, 3), al_at(ctx, 4))
        dg = xa_be_x64_op_gpr_id(d_xloc)
        rd = (dg if (dg >= 0) else 11)
        __th_1 = st
        __th_2 = xa_be_x64_load_op_gpr(
            [sym("var"), head(m)],
            rd,
            al_at(ctx, 2),
            al_at(ctx, 3),
            al_at(ctx, 4),
            None,
            al_at(ctx, 1),
            __th_1
        )
        __th_3 = xa_be_x64_emit([183, rd, al_wrap((64 - nth(1, m)))], __th_2)
        return xa_be_x64_store_gpr(d_xloc, rd, __th_3)

# Fuse `t = v.load (vec f32 4)|(vec i32 4) base off` with a following `v.widen` to 32 bytes of t (t's only use)
# into one widening load (vcvtps2pd / vpmovsxdq ymm, m128). Returns the new codegen state,
# or nil when the pair does not match or an operand is not register-resident (both are then lowered separately).
def xa_be_x64_try_vload_widen(ins0, ins1, ctx, st):
    if (not (al_equal(str(xa_air_inst_op(ins0)), "v.load") and
        al_equal(str(xa_air_inst_op(ins1)), "v.widen"))):
        return None
    else:
        d0s = xa_air_inst_dsts(ins0)
        d1s = xa_air_inst_dsts(ins1)
        a0 = xa_air_inst_args(ins0)
        a1 = xa_air_inst_args(ins1)
        rem0 = (tail(a0) if (pairp(a0) and al_eq(xa_air_v_op_tag(head(a0)), sym("imm-type"))) else a0)
        src1 = (nth(1, a1) if (pairp(a1) and al_eq(xa_air_v_op_tag(head(a1)), sym("imm-type"))) else head(a1))
        if (not (pairp(d0s) and
            (tail(d0s) is None) and
            pairp(d1s) and
            (tail(d1s) is None) and
            pairp(src1) and
            al_eq(xa_air_v_op_tag(src1), sym("var")) and
            al_equal(xa_air_v_op_arg1(src1), xa_air_v_dst_name(head(d0s))) and
            al_equal(xa_be_x64_use_cnt(al_at(ctx, 8), xa_air_v_dst_name(head(d0s))), 1) and
            al_num_eq(xa_be_x64_v_bytes(xa_air_v_dst_type(head(d0s))), 16) and
            al_num_eq(xa_be_x64_v_bytes(xa_air_v_dst_type(head(d1s))), 32))):
            return None
        else:
            loc_map = al_at(ctx, 2)
            vmap = al_at(ctx, 3)
            fr = al_at(ctx, 4)
            opc = (134 if al_equal(nth(0, xa_be_x64_vec_info(xa_air_v_dst_type(head(d1s)))), "f64") else 171)
            dx = xa_be_x64_op_xmm_id(xa_be_x64_vreg_loc(xa_air_v_dst_name(head(d1s)), loc_map, vmap, fr))
            ad = (
                None
                if (dx < 0)
                else xa_be_x64_v_addr(nth(0, rem0), nth(1, rem0), tail(tail(rem0)), loc_map, vmap, fr, st)
            )
            if (ad is None):
                return None
            else:
                return xa_be_x64_emit([opc, dx, nth(0, ad), nth(1, ad)], nth(2, ad))

# Detect pure boolean-join trampoline blocks J(p) -> (br p T F) [with optional 1-insn b1-normalize/eq0/ne0]
# Soundness: p (and optional q) have total function use-cnt == 1, so neither T nor F nor any block reads p/q.
def xa_be_x64_bool_join_info(blk, bid, use_cnt_m):
    if al_num_eq(bid, 0):
        return None
    else:
        battrs = xa_air_blk_attrs(blk)
        if (pairp(battrs) and
            (al_truthy(xa_air_v_has_attr_p(battrs, "handler")) or
                al_truthy(xa_air_v_has_attr_p(battrs, "loop-header")))):
            return None
        else:
            params = xa_air_blk_params(blk)
            tm = xa_air_blk_term(blk)
            if ((params is None) or
                pairp(tail(params)) or
                (tm is None) or
                (not al_equal(str(xa_air_term_op(tm)), "br"))):
                return None
            else:
                p0 = head(params)
                pname = xa_air_v_param_name(p0)
                pty = xa_air_v_param_type(p0)
                bname = xa_air_blk_name(blk)
                targs = xa_air_term_args(tm)
                tc = head(targs)
                tbref = nth(1, targs)
                fbref = nth(2, targs)
                insts = xa_air_blk_insts(blk)
                ni = xa_air_v_ninsts(insts)
                if (al_truthy(xa_air_v_type_is_p(pty, "val")) or
                    (not al_eq(xa_air_v_op_tag(tc), sym("var"))) or
                    (not al_equal(xa_be_x64_use_cnt(use_cnt_m, pname), 1)) or
                    al_equal(xa_air_v_op_arg1(tbref), bname) or
                    al_equal(xa_air_v_op_arg1(fbref), bname)):
                    return None
                else:
                    cname = xa_air_v_op_arg1(tc)
                    if (al_num_eq(ni, 0) and al_equal(cname, pname)):
                        return [tbref, fbref]
                    elif al_num_eq(ni, 1):
                        ins0 = xa_air_v_inst_at(insts, 0)
                        op0_raw = xa_air_inst_op(ins0)
                        op0 = (op0_raw if stringp(op0_raw) else str(op0_raw))
                        d0s = xa_air_inst_dsts(ins0)
                        a0s = xa_air_inst_args(ins0)
                        if (not (pairp(d0s) and
                            (tail(d0s) is None) and
                            al_equal(xa_air_v_dst_name(head(d0s)), cname) and
                            al_equal(xa_be_x64_use_cnt(use_cnt_m, cname), 1))):
                            return None
                        elif ((al_equal(op0, "l.ne") or al_equal(op0, "l.eq")) and
                            al_truthy((
                                lambda x0, x1:
                                    (
                                        (
                                            al_eq(xa_air_v_op_tag(x0), sym("var")) and
                                            (
                                                al_equal(xa_air_v_op_arg1(x0), pname) and
                                                (al_eq(xa_air_v_op_tag(x1), sym("imm-i")) and al_equal(xa_air_v_op_arg1(x1), 0))
                                            )
                                        ) or
                                        (
                                            al_eq(xa_air_v_op_tag(x1), sym("var")) and
                                            (
                                                al_equal(xa_air_v_op_arg1(x1), pname) and
                                                (al_eq(xa_air_v_op_tag(x0), sym("imm-i")) and al_equal(xa_air_v_op_arg1(x0), 0))
                                            )
                                        )
                                    )
                            )(nth(0, a0s), nth(1, a0s)))):
                            if al_equal(op0, "l.eq"):
                                return [fbref, tbref]
                            else:
                                return [tbref, fbref]
                        elif (al_truthy(xa_air_v_type_is_p(pty, "b1")) and
                            al_equal(op0, "l.and") and
                            al_truthy((
                                lambda x0, x1:
                                    (
                                        (
                                            al_eq(xa_air_v_op_tag(x0), sym("var")) and
                                            (
                                                al_equal(xa_air_v_op_arg1(x0), pname) and
                                                (al_eq(xa_air_v_op_tag(x1), sym("imm-i")) and al_equal(xa_air_v_op_arg1(x1), 1))
                                            )
                                        ) or
                                        (
                                            al_eq(xa_air_v_op_tag(x1), sym("var")) and
                                            (
                                                al_equal(xa_air_v_op_arg1(x1), pname) and
                                                (al_eq(xa_air_v_op_tag(x0), sym("imm-i")) and al_equal(xa_air_v_op_arg1(x0), 1))
                                            )
                                        )
                                    )
                            )(nth(0, a0s), nth(1, a0s)))):
                            return [tbref, fbref]
                        elif (al_truthy(xa_air_v_type_is_p(pty, "b1")) and al_equal(op0, "l.zext")):
                            has_ty = (pairp(a0s) and al_eq(xa_air_v_op_tag(head(a0s)), sym("imm-type")))
                            s0 = (nth(1, a0s) if al_truthy(has_ty) else head(a0s))
                            if (al_eq(xa_air_v_op_tag(s0), sym("var")) and al_equal(xa_air_v_op_arg1(s0), pname)):
                                return [tbref, fbref]
                            else:
                                return None
                        else:
                            return None
                    else:
                        return None

# Build a map of single-parameter boolean-join blocks that branch directly on their parameter for jump threading.
def xa_be_x64_build_bool_joins(blks, i, n, use_cnt_m, m):
    if (i >= n):
        return m
    else:
        blk = xa_air_v_blk_at(blks, i)
        info = xa_be_x64_bool_join_info(blk, i, use_cnt_m)
        return xa_be_x64_build_bool_joins(blks, al_wrap((i + 1)), n, use_cnt_m, (m if (info is None) else map_put(m, xa_air_blk_name(blk), info)))

# Thread a block reference with a constant integer argument through boolean-join blocks up to `hops` steps.
def xa_be_x64_resolve_bref(bref, bjoin_m, hops):
    if ((hops <= 0) or (bjoin_m is None)):
        return bref
    else:
        bname = xa_air_v_op_arg1(bref)
        bargs = xa_air_v_op_arg2(bref)
        ent = (bjoin_m.get(bname) if (pairp(bargs) and (tail(bargs) is None)) else None)
        if ((not (ent is None)) and al_eq(xa_air_v_op_tag(head(bargs)), sym("imm-i"))):
            nxt = (nth(1, ent) if al_equal(xa_air_v_op_arg1(head(bargs)), 0) else nth(0, ent))
            return xa_be_x64_resolve_bref(nxt, bjoin_m, al_wrap((hops - 1)))
        else:
            return bref

# Rewrite a `jump` into a boolean-join block into a direct `br` (for var arg) or threaded `jump` (for const arg).
def xa_be_x64_norm_term_bjoin(term, bjoin_m):
    if ((term is None) or
        (bjoin_m is None) or
        al_truthy((
            lambda top:
                al_bool((not al_equal((top if stringp(top) else str(top)), "jump")))
        )(xa_air_term_op(term)))):
        return term
    else:
        bref = head(xa_air_term_args(term))
        bname = xa_air_v_op_arg1(bref)
        bargs = xa_air_v_op_arg2(bref)
        ent = (bjoin_m.get(bname) if (pairp(bargs) and (tail(bargs) is None)) else None)
        if (ent is None):
            return term
        else:
            a0 = head(bargs)
            if al_eq(xa_air_v_op_tag(a0), sym("var")):
                return xa_air_mk_term(
                    sym("br"),
                    [
                        a0,
                        xa_be_x64_resolve_bref(nth(0, ent), bjoin_m, 5),
                        xa_be_x64_resolve_bref(nth(1, ent), bjoin_m, 5)
                    ],
                    None,
                    None
                )
            elif al_eq(xa_air_v_op_tag(a0), sym("imm-i")):
                return xa_air_mk_term(sym("jump"), [xa_be_x64_resolve_bref(bref, bjoin_m, 6)], None, None)
            else:
                return term

# Emit all blocks in hot-before-cold order with 16B loop-header alignment, sandbox loop-header fuel ticks, handler
# entries, and cmp+br fusion.
def xa_be_x64_lower_blks_loop(ord, air_fn, ctx, st):
    if (ord is None):
        return st
    else:
        bid = head(ord)
        next_bid = (head(tail(ord)) if pairp(tail(ord)) else None)
        blk = xa_air_v_blk_at(xa_air_fn_blocks(air_fn), bid)
        blbl = xa_be_x64_block_label(al_at(ctx, 6), bid)
        ivinfo = xa_air_ra_res_ivinfo(al_at(ctx, 5))
        bsh = xa_air_ra_ivinfo_blk_spans(ivinfo).get(bid)
        bstart = (0 if (bsh is None) else head(bsh))
        battrs = xa_air_blk_attrs(blk)
        align_m = al_at(ctx, 10)
        align_record = (None if (align_m is None) else align_m.get(bid))
        lh_align_p = (
            True
            if al_eq(align_record, sym("body"))
            else (
                (
                    (xa_air_v_has_attr_p(battrs, "loop-header") if pairp(battrs) else None)
                    if (not al_num_eq(bid, 0))
                    else None
                )
                if (align_record is None)
                else None
            )
        )
        st_al = (
            xa_be_x64_emit([(191 if al_truthy(xa_air_v_has_attr_p(battrs, "lv-bce-fh")) else 51)], st)
            if (al_truthy(lh_align_p) and
                (al_truthy(xa_cmod_o2_p(nth(2, st))) or
                    (not (xa_be_leaf_ctx_of(al_at(ctx, 1)) is None)) or
                    al_truthy((
                        lambda nm:
                            (string_eq_at(nm, 0, "rt_") if (al_len(nm) >= 3) else None)
                    )(str(xa_air_fn_name(air_fn))))))
            else st
        )
        st0a = xa_be_x64_emit([0, blbl], st_al)
        jbl = ((al_at(ctx, 12)).get(bid) if ((al_len(ctx) > 12) and (not (al_at(ctx, 12) is None))) else None)
        st0 = (st0a if (jbl is None) else xa_be_x64_emit([0, jbl], st0a))
        lh_tick_p = (
            (
                (
                    al_bool((not al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(air_fn), "noguard"))))
                    if al_truthy(xa_air_v_has_attr_p(battrs, "loop-header"))
                    else None
                )
                if pairp(battrs)
                else None
            )
            if al_truthy(xa_cmod_sandbox_p(nth(2, st0)))
            else None
        )
        st0b = (
            xa_be_x64_emit_sb_fuel_loop(xa_be_x64_fr_frameless_p(al_at(ctx, 4)), st0)
            if al_truthy(lh_tick_p)
            else st0
        )
        handler_p = (xa_air_v_has_attr_p(battrs, "handler") if pairp(battrs) else None)
        st1 = (xa_be_x64_emit_handler_entry(blk, ctx, st0b) if al_truthy(handler_p) else st0b)
        insts = xa_air_blk_insts(blk)
        ni = xa_air_v_ninsts(insts)
        orig_term = xa_air_blk_term(blk)
        term = xa_be_x64_norm_term_bjoin(orig_term, al_at(ctx, 9))
        from_bjoin_p = al_bool((not al_eq(term, orig_term)))
        fkind = xa_be_x64_fusible_br_kind(insts, ni, term, al_at(ctx, 8), air_fn, ctx, from_bjoin_p)
        emit_n = (al_wrap((ni - 2)) if (al_num_eq(fkind, 2) or al_num_eq(fkind, 3)) else (al_wrap((ni - 1)) if al_num_eq(fkind, 1) else ni))
        st2 = xa_be_x64_lower_blk_insts(insts, 0, emit_n, bstart, air_fn, ctx, st1)
        st3 = (xa_be_x64_lower_fused_wr_br(bid, xa_air_v_inst_at(insts, al_wrap((ni - 2))), xa_air_v_inst_at(insts, al_wrap((ni - 1))), term, next_bid, air_fn, ctx, st2) if al_num_eq(fkind, 3) else (xa_be_x64_lower_fused_and_br(bid, xa_air_v_inst_at(insts, al_wrap((ni - 2))), xa_air_v_inst_at(insts, al_wrap((ni - 1))), term, next_bid, air_fn, ctx, st2) if al_num_eq(fkind, 2) else (xa_be_x64_lower_fused_br(bid, xa_air_v_inst_at(insts, al_wrap((ni - 1))), term, next_bid, air_fn, ctx, st2) if al_num_eq(fkind, 1) else xa_be_x64_lower_term(bid, term, next_bid, air_fn, ctx, st2))))
        return xa_be_x64_lower_blks_loop(tail(ord), air_fn, ctx, st3)

# True when `blk` is a pure negative-error-code stub (`ret -k` or `jump target(-k)` with `k < 0`, either direct
# or via a single constant-form `l.add -k 0`), which should be deferred after hot blocks so happy paths fall through.
# local
def xa_be_x64_neg_err_stub_p(blk):
    attrs = xa_air_blk_attrs(blk)
    tm = xa_air_blk_term(blk)
    insts = xa_air_blk_insts(blk)
    ni = xa_air_v_ninsts(insts)
    if ((tm is None) or
        pairp(xa_air_blk_params(blk)) or
        (ni > 1) or
        (pairp(attrs) and
            (al_truthy(xa_air_v_has_attr_p(attrs, "handler")) or
                al_truthy(xa_air_v_has_attr_p(attrs, "loop-header"))))):
        return None
    else:
        cvar = (
            None
            if al_num_eq(ni, 0)
            else (
                lambda ins:
                    (
                        lambda ds:
                            (
                                lambda ia:
                                    (
                                        xa_air_v_dst_name(head(ds))
                                        if (al_equal(str(xa_air_inst_op(ins)), "l.add") and
                                            pairp(ds) and
                                            (tail(ds) is None) and
                                            pairp(ia) and
                                            pairp(tail(ia)) and
                                            (tail(tail(ia)) is None) and
                                            al_eq(xa_air_v_op_tag(head(ia)), sym("imm-i")) and
                                            al_equal(nth(1, ia), [sym("imm-i"), 0]) and
                                            numberp(xa_air_v_op_arg1(head(ia))) and
                                            (not f64p(xa_air_v_op_arg1(head(ia)))) and
                                            (xa_air_v_op_arg1(head(ia)) < 0))
                                        else sym("bad")
                                    )
                            )(xa_air_inst_args(ins))
                    )(xa_air_inst_dsts(ins))
            )(xa_air_v_inst_at(insts, 0))
        )
        top = str(xa_air_term_op(tm))
        args = xa_air_term_args(tm)
        if al_eq(cvar, sym("bad")):
            return None
        else:
            opnd = (head(args) if (al_equal(top, "ret") and pairp(args) and (tail(args) is None)) else (head(xa_air_v_op_arg2(head(args))) if (al_equal(top, "jump") and
                pairp(args) and
                (tail(args) is None) and
                al_eq(xa_air_v_op_tag(head(args)), sym("blk-ref")) and
                pairp(xa_air_v_op_arg2(head(args))) and
                (tail(xa_air_v_op_arg2(head(args))) is None)) else None))
            if (opnd is None):
                return None
            elif al_num_eq(ni, 0):
                return (
                    (
                        lambda k:
                            (numberp(k) and (al_bool((not f64p(k))) and al_bool((k < 0))))
                    )(xa_air_v_op_arg1(opnd))
                    if al_eq(xa_air_v_op_tag(opnd), sym("imm-i"))
                    else None
                )
            else:
                return (al_eq(xa_air_v_op_tag(opnd), sym("var")) and al_equal(xa_air_v_op_arg1(opnd), cvar))

# True when `blk` is explicitly `cold`, a `bjoin-m` block, or a pure negative-error stub.
# local
def xa_be_x64_base_cold_p(bid, blk, bjoin_m):
    return (
        al_or(
            (
                al_or(
                    xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold"),
                    lambda: xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "pwf-cold")
                )
                if pairp(xa_air_blk_attrs(blk))
                else None
            ),
            lambda: (
                True
                if ((not (bjoin_m is None)) and (xa_air_blk_name(blk) in bjoin_m))
                else xa_be_x64_neg_err_stub_p(blk)
            )
        )
        if (not al_num_eq(bid, 0))
        else None
    )

# Builds a `blk-name -> t` set of cold blocks: base cold blocks plus small non-loop blocks whose every outgoing
# edge targets an already-cold block (2-step fixpoint catches collapsed `len < 0` trap/error-only slow paths).
# local
def xa_be_x64_cold_ord_set(blks, n: int, bjoin_m):
    m0 = xa_be_x64_cold_ord_seed(blks, 0, n, bjoin_m, {})
    m1 = xa_be_x64_cold_ord_grow(blks, 0, n, m0, m0)
    return xa_be_x64_cold_ord_grow(blks, 0, n, m1, m1)

# Seeds base cold block names into map `m`.
# local
def xa_be_x64_cold_ord_seed(blks, i: int, n: int, bjoin_m, m):
    if (i >= n):
        return m
    else:
        blk = xa_air_v_blk_at(blks, i)
        return xa_be_x64_cold_ord_seed(blks, al_wrap((i + 1)), n, bjoin_m, (
            map_put(m, xa_air_blk_name(blk), True)
            if al_truthy(xa_be_x64_base_cold_p(i, blk, bjoin_m))
            else m
        ))

# True when every `blk-ref` target of terminator `tm` (`jump` or `br`) is already in cold map `cm`.
# local
def xa_be_x64_term_all_cold_p(tm, cm):
    if (tm is None):
        return None
    else:
        top = str(xa_air_term_op(tm))
        args = xa_air_term_args(tm)
        if (al_equal(top, "jump") and pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("blk-ref"))):
            return al_bool((xa_air_v_op_arg1(head(args)) in cm))
        elif (al_equal(top, "br") and
            pairp(args) and
            pairp(tail(args)) and
            pairp(tail(tail(args))) and
            al_eq(xa_air_v_op_tag(nth(1, args)), sym("blk-ref")) and
            al_eq(xa_air_v_op_tag(nth(2, args)), sym("blk-ref"))):
            return (
                al_bool((xa_air_v_op_arg1(nth(1, args)) in cm)) and
                al_bool((xa_air_v_op_arg1(nth(2, args)) in cm))
            )
        else:
            return None

# Propagates coldness backward by one step to small non-loop blocks (`<= 4` insts) whose successors are all cold.
# local
def xa_be_x64_cold_ord_grow(blks, i: int, n: int, cm, out):
    if (i >= n):
        return out
    else:
        blk = xa_air_v_blk_at(blks, i)
        bn = xa_air_blk_name(blk)
        attrs = xa_air_blk_attrs(blk)
        add = (
            (
                (
                    (
                        (
                            xa_be_x64_term_all_cold_p(xa_air_blk_term(blk), cm)
                            if (not (pairp(attrs) and
                                (al_truthy(xa_air_v_has_attr_p(attrs, "handler")) or
                                    al_truthy(xa_air_v_has_attr_p(attrs, "loop-header")))))
                            else None
                        )
                        if (xa_air_v_ninsts(xa_air_blk_insts(blk)) <= 4)
                        else None
                    )
                    if (xa_air_blk_params(blk) is None)
                    else None
                )
                if (not (bn in out))
                else None
            )
            if (i > 0)
            else None
        )
        return xa_be_x64_cold_ord_grow(blks, al_wrap((i + 1)), n, cm, (map_put(out, bn, True) if al_truthy(add) else out))

# Partition the RA block order so non-entry `cold` blocks (and pure error/trap-only stubs) are deferred after hot blocks.
def xa_be_x64_partition_cold_order_ex(ord, blks, bjoin_m, hot_acc, cold_acc):
    return xa_be_x64_partition_cold_loop(ord, blks, xa_be_x64_cold_ord_set(blks, xa_air_v_nblks(blks), bjoin_m), hot_acc, cold_acc)

# Linear split of `ord` against precomputed cold block-name set `cm`.
# local
def xa_be_x64_partition_cold_loop(ord, blks, cm, hot_acc, cold_acc):
    if (ord is None):
        return xa_append_fast(reverse(hot_acc), reverse(cold_acc))
    else:
        bid = head(ord)
        blk = xa_air_v_blk_at(blks, bid)
        if (xa_air_blk_name(blk) in cm):
            return xa_be_x64_partition_cold_loop(tail(ord), blks, cm, hot_acc, cons(bid, cold_acc))
        else:
            return xa_be_x64_partition_cold_loop(tail(ord), blks, cm, cons(bid, hot_acc), cold_acc)

# Partition RA block order with cold blocks deferred and no boolean-join cold overrides.
def xa_be_x64_partition_cold_order(ord, blks, hot_acc, cold_acc):
    return xa_be_x64_partition_cold_order_ex(ord, blks, None, hot_acc, cold_acc)

# Reserve one contiguous label range in block order, exactly as advancing xa-cmod-label once per block.
def xa_be_x64_reserve_blk_lbls(n, cmod):
    rest = tail(cmod)
    ids = tail(rest)
    base = head(ids)
    return cons(base, cons(head(cmod), cons(head(rest), cons(al_wrap((base + n)), tail(ids)))))

# Resolve a block id by addition on the native path; direct emitter fixtures may pass a label map.
def xa_be_x64_block_label(labels, bid):
    if numberp(labels):
        if (bid is None):
            return None
        else:
            return al_wrap((labels + bid))
    else:
        return labels.get(bid)

# Validate that an IR register operand is an integer hardware register index in 0..15.
def xa_be_x64_chk_reg_p(r):
    return (numberp(r) and (al_bool((r >= 0)) and al_bool((r <= 15))))

# Validate that a condition code string is a legal x86-64 jcc/setcc/cmovcc mnemonic.
def xa_be_x64_chk_cc_p(cc):
    return (
        stringp(cc) and
        (
            al_equal(cc, "o") or
            (
                al_equal(cc, "no") or
                (
                    al_equal(cc, "b") or
                    (
                        al_equal(cc, "ae") or
                        (
                            al_equal(cc, "e") or
                            (
                                al_equal(cc, "ne") or
                                (
                                    al_equal(cc, "be") or
                                    (
                                        al_equal(cc, "a") or
                                        (
                                            al_equal(cc, "s") or
                                            (
                                                al_equal(cc, "ns") or
                                                (al_equal(cc, "l") or (al_equal(cc, "ge") or (al_equal(cc, "le") or al_equal(cc, "g"))))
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

# Validate one emitted x86-64 IR instruction's opcode range, register indices, imm32 bounds,
# shift counts, and SIB index legality (rejecting rsp as SIB index).
def xa_be_x64_chk_one_inst(ins, idx, errs):
    if (not pairp(ins)):
        return cons(("non-pair IR instruction at #" + str(idx)), errs)
    else:
        op = head(ins)
        if (not numberp(op)):
            return cons(("non-integer opcode at #" + str(idx)), errs)
        elif ((op < 0) or
            (op > 265) or
            al_num_eq(op, 146) or
            al_num_eq(op, 147) or
            al_num_eq(op, 149) or
            al_num_eq(op, 182)):
            return cons(("opcode out of range 0..265 at #" + str(idx)), errs)
        elif al_num_eq(op, 191):
            if ((tail(ins) is None) or
                ((tail(tail(ins)) is None) and
                    numberp(nth(1, ins)) and
                    (not f64p(nth(1, ins))) and
                    (nth(1, ins) >= 0) and
                    (nth(1, ins) <= 31))):
                return errs
            else:
                return cons(("invalid align32 padding at #" + str(idx)), errs)
        elif al_num_eq(op, 186):
            kind = nth(1, ins)
            if (pairp(tail(ins)) and
                (tail(tail(ins)) is None) and
                numberp(kind) and
                (not f64p(kind)) and
                (kind >= 0) and
                (kind <= 2)):
                return errs
            else:
                return cons(("invalid fence kind (0..2) at #" + str(idx)), errs)
        elif (al_num_eq(op, 177) or al_num_eq(op, 178)):
            if al_truthy(xa_be_x64_chk_reg_p(nth(1, ins))):
                return errs
            else:
                return cons(("invalid rdgsbase/wrgsbase reg at #" + str(idx)), errs)
        elif al_num_eq(op, 0):
            if (nth(1, ins) is None):
                return cons(("missing label name at #" + str(idx)), errs)
            else:
                return errs
        elif (al_num_eq(op, 7) or al_num_eq(op, 8) or al_num_eq(op, 9)):
            if (nth(1, ins) is None):
                return cons(("missing jump/call target at #" + str(idx)), errs)
            else:
                return errs
        elif (al_num_eq(op, 5) or al_num_eq(op, 6)):
            if (al_truthy(xa_be_x64_chk_cc_p(nth(1, ins))) and (not (nth(2, ins) is None))):
                return errs
            else:
                return cons(("invalid jcc operand at #" + str(idx)), errs)
        elif al_num_eq(op, 4):
            if (al_truthy(xa_be_x64_chk_reg_p(nth(1, ins))) and numberp(nth(2, ins))):
                return errs
            else:
                return cons(("invalid mov-ri operand at #" + str(idx)), errs)
        elif (al_num_eq(op, 10) or
            al_num_eq(op, 11) or
            al_num_eq(op, 12) or
            al_num_eq(op, 13) or
            al_num_eq(op, 31) or
            al_num_eq(op, 32) or
            al_num_eq(op, 33)):
            if (al_truthy(xa_be_x64_chk_reg_p(nth(1, ins))) and
                numberp(nth(2, ins)) and
                al_truthy(xa_be_x64_i32_fits(nth(2, ins)))):
                return errs
            else:
                return cons(("invalid reg-imm32 operand at #" + str(idx)), errs)
        elif (al_num_eq(op, 34) or
            al_num_eq(op, 35) or
            al_num_eq(op, 36) or
            al_num_eq(op, 137) or
            al_num_eq(op, 183)):
            if (al_truthy(xa_be_x64_chk_reg_p(nth(1, ins))) and
                numberp(nth(2, ins)) and
                (nth(2, ins) >= 0) and
                (nth(2, ins) <= 63)):
                return errs
            else:
                return cons(("invalid shift/rot imm operand at #" + str(idx)), errs)
        elif (al_num_eq(op, 15) or al_num_eq(op, 16) or al_num_eq(op, 180)):
            if (al_truthy(xa_be_x64_chk_reg_p(nth(1, ins))) and (not (nth(2, ins) is None))):
                return errs
            else:
                return cons(("invalid rip load operand at #" + str(idx)), errs)
        elif al_num_eq(op, 17):
            if ((not (nth(1, ins) is None)) and al_truthy(xa_be_x64_chk_reg_p(nth(2, ins)))):
                return errs
            else:
                return cons(("invalid rip store operand at #" + str(idx)), errs)
        elif (al_num_eq(op, 18) or
            al_num_eq(op, 19) or
            al_num_eq(op, 57) or
            al_num_eq(op, 58) or
            al_num_eq(op, 59) or
            al_num_eq(op, 60) or
            al_num_eq(op, 61) or
            al_num_eq(op, 62) or
            al_num_eq(op, 63) or
            al_num_eq(op, 64) or
            al_num_eq(op, 65) or
            al_num_eq(op, 66) or
            al_num_eq(op, 67) or
            al_num_eq(op, 138) or
            al_num_eq(op, 207) or
            al_num_eq(op, 238)):
            if al_truthy(xa_be_x64_chk_reg_p(nth(1, ins))):
                return errs
            else:
                return cons(("invalid unary/shift reg operand at #" + str(idx)), errs)
        elif al_num_eq(op, 20):
            if (numberp(nth(1, ins)) and al_truthy(xa_be_x64_i32_fits(nth(1, ins)))):
                return errs
            else:
                return cons(("invalid push-i operand at #" + str(idx)), errs)
        elif al_num_eq(op, 70):
            if (al_truthy(xa_be_x64_chk_reg_p(nth(1, ins))) and
                numberp(nth(2, ins)) and
                al_truthy(xa_be_x64_i32_fits(nth(2, ins)))):
                return errs
            else:
                return cons(("invalid mov-rgs operand at #" + str(idx)), errs)
        elif al_num_eq(op, 71):
            if (numberp(nth(1, ins)) and
                al_truthy(xa_be_x64_i32_fits(nth(1, ins))) and
                al_truthy(xa_be_x64_chk_reg_p(nth(2, ins)))):
                return errs
            else:
                return cons(("invalid mov-gsr operand at #" + str(idx)), errs)
        elif al_num_eq(op, 77):
            if (al_truthy(xa_be_x64_chk_reg_p(nth(1, ins))) and
                al_truthy(xa_be_x64_chk_reg_p(nth(2, ins))) and
                numberp(nth(3, ins)) and
                al_truthy(xa_be_x64_i32_fits(nth(3, ins)))):
                return errs
            else:
                return cons(("invalid imul-rri operand at #" + str(idx)), errs)
        else:
            return xa_be_x64_chk_one_inst_ext(ins, op, idx, errs)

# Second-tier opcode validation for `xa-be-x64-chk-one-inst` (reg-reg, mem-load/store, setcc, SIB, AVX, cmovcc).
def xa_be_x64_chk_one_inst_ext(ins, op, idx, errs):
    __xar_case_k = op
    if al_equal(__xar_case_k, 1) or al_equal(__xar_case_k, 22) or al_equal(__xar_case_k, 23) or al_equal(__xar_case_k, 24) or al_equal(__xar_case_k, 25) or al_equal(__xar_case_k, 26) or al_equal(__xar_case_k, 27) or al_equal(__xar_case_k, 28) or al_equal(__xar_case_k, 263) or al_equal(__xar_case_k, 29) or al_equal(__xar_case_k, 30) or al_equal(__xar_case_k, 37) or al_equal(__xar_case_k, 56) or al_equal(__xar_case_k, 69) or al_equal(__xar_case_k, 78) or al_equal(__xar_case_k, 189) or al_equal(__xar_case_k, 79) or al_equal(__xar_case_k, 80) or al_equal(__xar_case_k, 82) or al_equal(__xar_case_k, 83) or al_equal(__xar_case_k, 84) or al_equal(__xar_case_k, 85) or al_equal(__xar_case_k, 86) or al_equal(__xar_case_k, 87) or al_equal(__xar_case_k, 88) or al_equal(__xar_case_k, 89) or al_equal(__xar_case_k, 90) or al_equal(__xar_case_k, 91) or al_equal(__xar_case_k, 92) or al_equal(__xar_case_k, 93) or al_equal(__xar_case_k, 94) or al_equal(__xar_case_k, 99) or al_equal(__xar_case_k, 100) or al_equal(__xar_case_k, 101) or al_equal(__xar_case_k, 102) or al_equal(__xar_case_k, 116) or al_equal(__xar_case_k, 117) or al_equal(__xar_case_k, 118) or al_equal(__xar_case_k, 119) or al_equal(__xar_case_k, 132) or al_equal(__xar_case_k, 133) or al_equal(__xar_case_k, 139) or al_equal(__xar_case_k, 163) or al_equal(__xar_case_k, 152) or al_equal(__xar_case_k, 153) or al_equal(__xar_case_k, 154) or al_equal(__xar_case_k, 156) or al_equal(__xar_case_k, 158) or al_equal(__xar_case_k, 159) or al_equal(__xar_case_k, 160) or al_equal(__xar_case_k, 240) or al_equal(__xar_case_k, 241) or al_equal(__xar_case_k, 242) or al_equal(__xar_case_k, 164) or al_equal(__xar_case_k, 165) or al_equal(__xar_case_k, 166) or al_equal(__xar_case_k, 167) or al_equal(__xar_case_k, 168) or al_equal(__xar_case_k, 169) or al_equal(__xar_case_k, 170) or al_equal(__xar_case_k, 173) or al_equal(__xar_case_k, 179) or al_equal(__xar_case_k, 181) or al_equal(__xar_case_k, 184) or al_equal(__xar_case_k, 185) or al_equal(__xar_case_k, 192) or al_equal(__xar_case_k, 193) or al_equal(__xar_case_k, 194) or al_equal(__xar_case_k, 195) or al_equal(__xar_case_k, 198) or al_equal(__xar_case_k, 199) or al_equal(__xar_case_k, 200) or al_equal(__xar_case_k, 201) or al_equal(__xar_case_k, 202) or al_equal(__xar_case_k, 203) or al_equal(__xar_case_k, 204) or al_equal(__xar_case_k, 205) or al_equal(__xar_case_k, 206) or al_equal(__xar_case_k, 208) or al_equal(__xar_case_k, 209) or al_equal(__xar_case_k, 214):
        if (al_truthy(xa_be_x64_chk_reg_p(nth(1, ins))) and al_truthy(xa_be_x64_chk_reg_p(nth(2, ins)))):
            return errs
        else:
            return cons(("invalid reg operand at #" + str(idx)), errs)
    elif al_equal(__xar_case_k, 235) or al_equal(__xar_case_k, 236):
        if (al_truthy(xa_proper_list_p(ins)) and
            al_num_eq(xa_list_len(ins), 2) and
            al_truthy(xa_be_x64_chk_reg_p(nth(1, ins)))):
            return errs
        else:
            return cons(("invalid rdrand/rdseed operand at #" + str(idx)), errs)
    elif al_equal(__xar_case_k, 227) or al_equal(__xar_case_k, 228) or al_equal(__xar_case_k, 229) or al_equal(__xar_case_k, 230) or al_equal(__xar_case_k, 231) or al_equal(__xar_case_k, 232) or al_equal(__xar_case_k, 233) or al_equal(__xar_case_k, 234) or al_equal(__xar_case_k, 237) or al_equal(__xar_case_k, 243) or al_equal(__xar_case_k, 244):
        if (al_truthy(xa_proper_list_p(ins)) and al_num_eq(xa_list_len(ins), 1)):
            return errs
        else:
            return cons(("unexpected operand on 0-arg ISA op at #" + str(idx)), errs)
    elif al_equal(__xar_case_k, 215) or al_equal(__xar_case_k, 216) or al_equal(__xar_case_k, 217) or al_equal(__xar_case_k, 218) or al_equal(__xar_case_k, 219) or al_equal(__xar_case_k, 220) or al_equal(__xar_case_k, 221) or al_equal(__xar_case_k, 222) or al_equal(__xar_case_k, 223) or al_equal(__xar_case_k, 224) or al_equal(__xar_case_k, 225) or al_equal(__xar_case_k, 226):
        if (al_truthy(xa_proper_list_p(ins)) and
            al_num_eq(xa_list_len(ins), (lambda __xar_k: (4 if al_equal(__xar_k, 215) or al_equal(__xar_k, 216) or al_equal(__xar_k, 221) or al_equal(__xar_k, 223) or al_equal(__xar_k, 226) else 3))(op)) and
            (not f64p(nth(1, ins))) and
            al_truthy(xa_be_x64_chk_reg_p(nth(1, ins))) and
            (al_num_eq(op, 220) or
                ((not f64p(nth(2, ins))) and al_truthy(xa_be_x64_chk_reg_p(nth(2, ins))))) and
            al_truthy((lambda __xar_k: ((xa_be_x64_chk_reg_p(nth(3, ins)) if (not f64p(nth(3, ins))) else None) if al_equal(__xar_k, 215) or al_equal(__xar_k, 216) else ((
                lambda imm:
                    (
                        numberp(imm) and
                        (al_bool((not f64p(imm))) and (al_bool((imm >= 0)) and al_bool((imm <= 255))))
                    )
            )(nth((2 if al_num_eq(op, 220) else 3), ins)) if al_equal(__xar_k, 220) or al_equal(__xar_k, 221) or al_equal(__xar_k, 223) else (al_equal(nth(3, ins), 0) if al_equal(__xar_k, 226) else True))))(op))):
            return errs
        else:
            return cons(("invalid FMA/dot/FP16 operand at #" + str(idx)), errs)
    elif al_equal(__xar_case_k, 155) or al_equal(__xar_case_k, 157) or al_equal(__xar_case_k, 239) or al_equal(__xar_case_k, 262):
        if (al_truthy(xa_be_x64_chk_reg_p(nth(1, ins))) and
            al_truthy(xa_be_x64_chk_reg_p(nth(2, ins))) and
            numberp(nth(3, ins)) and
            (not f64p(nth(3, ins))) and
            (nth(3, ins) >= 0) and
            (nth(3, ins) <= 255)):
            return errs
        else:
            return cons(("invalid xxi imm8 operand at #" + str(idx)), errs)
    elif al_equal(__xar_case_k, 261):
        if (al_truthy(xa_proper_list_p(ins)) and
            al_num_eq(xa_list_len(ins), 4) and
            (not f64p(nth(1, ins))) and
            al_truthy(xa_be_x64_chk_reg_p(nth(1, ins))) and
            (not f64p(nth(2, ins))) and
            al_truthy(xa_be_x64_chk_reg_p(nth(2, ins))) and
            numberp(nth(3, ins)) and
            (not f64p(nth(3, ins))) and
            al_truthy(xa_be_x64_i32_fits(nth(3, ins)))):
            return errs
        else:
            return cons(("invalid movsxd-rm32 operand at #" + str(idx)), errs)
    elif al_equal(__xar_case_k, 2) or al_equal(__xar_case_k, 14) or al_equal(__xar_case_k, 38) or al_equal(__xar_case_k, 81) or al_equal(__xar_case_k, 95) or al_equal(__xar_case_k, 97) or al_equal(__xar_case_k, 114) or al_equal(__xar_case_k, 135) or al_equal(__xar_case_k, 143) or al_equal(__xar_case_k, 245) or al_equal(__xar_case_k, 106) or al_equal(__xar_case_k, 111) or al_equal(__xar_case_k, 121) or al_equal(__xar_case_k, 126) or al_equal(__xar_case_k, 127) or al_equal(__xar_case_k, 134) or al_equal(__xar_case_k, 171):
        if (al_truthy(xa_be_x64_chk_reg_p(nth(1, ins))) and
            al_truthy(xa_be_x64_chk_reg_p(nth(2, ins))) and
            numberp(nth(3, ins))):
            return errs
        else:
            return cons(("invalid mem load operand at #" + str(idx)), errs)
    elif al_equal(__xar_case_k, 3) or al_equal(__xar_case_k, 39) or al_equal(__xar_case_k, 72) or al_equal(__xar_case_k, 73) or al_equal(__xar_case_k, 74) or al_equal(__xar_case_k, 96) or al_equal(__xar_case_k, 98) or al_equal(__xar_case_k, 115) or al_equal(__xar_case_k, 136) or al_equal(__xar_case_k, 144) or al_equal(__xar_case_k, 107) or al_equal(__xar_case_k, 122) or al_equal(__xar_case_k, 128) or al_equal(__xar_case_k, 151):
        if (al_truthy(xa_be_x64_chk_reg_p(nth(1, ins))) and
            numberp(nth(2, ins)) and
            al_truthy(xa_be_x64_chk_reg_p(nth(3, ins)))):
            return errs
        else:
            return cons(("invalid mem store operand at #" + str(idx)), errs)
    elif al_equal(__xar_case_k, 140):
        if (al_truthy(xa_be_x64_chk_cc_p(nth(1, ins))) and al_truthy(xa_be_x64_chk_reg_p(nth(2, ins)))):
            return errs
        else:
            return cons(("invalid setcc operand at #" + str(idx)), errs)
    elif al_equal(__xar_case_k, 141):
        if al_truthy(xa_be_x64_chk_reg_p(nth(1, ins))):
            return errs
        else:
            return cons(("invalid movzx-rb operand at #" + str(idx)), errs)
    elif al_equal(__xar_case_k, 142):
        if (al_truthy(xa_be_x64_chk_reg_p(nth(1, ins))) and
            numberp(nth(2, ins)) and
            al_truthy(xa_be_x64_i32_fits(nth(2, ins))) and
            numberp(nth(3, ins)) and
            al_truthy(xa_be_x64_i32_fits(nth(3, ins)))):
            return errs
        else:
            return cons(("invalid mov-mi64 operand at #" + str(idx)), errs)
    elif al_equal(__xar_case_k, 145):
        wty = nth(1, ins)
        if (numberp(wty) and
            (al_num_eq(wty, 8) or al_num_eq(wty, 16) or al_num_eq(wty, 32)) and
            al_truthy(xa_be_x64_chk_reg_p(nth(2, ins))) and
            al_truthy(xa_be_x64_chk_reg_p(nth(3, ins)))):
            return errs
        else:
            return cons(("invalid movsx-rr operand at #" + str(idx)), errs)
    elif al_equal(__xar_case_k, 148):
        sc = nth(4, ins)
        dp = nth(5, ins)
        if (not (al_truthy(xa_be_x64_chk_reg_p(nth(1, ins))) and
            al_truthy(xa_be_x64_chk_reg_p(nth(2, ins))) and
            al_truthy(xa_be_x64_chk_reg_p(nth(3, ins))))):
            return cons(("invalid lea-sib reg at #" + str(idx)), errs)
        elif al_num_eq(nth(3, ins), 4):
            return cons(("illegal rsp lea-sib index at #" + str(idx)), errs)
        elif (not (numberp(sc) and (sc >= 0) and (sc <= 3) and numberp(dp) and al_truthy(xa_be_x64_i32_fits(dp)))):
            return cons(("invalid lea-sib scale/disp at #" + str(idx)), errs)
        else:
            return errs
    elif al_equal(__xar_case_k, 150):
        if (numberp(nth(1, ins)) and
            al_truthy(xa_be_x64_i32_fits(nth(1, ins))) and
            numberp(nth(2, ins)) and
            al_truthy(xa_be_x64_i32_fits(nth(2, ins)))):
            return errs
        else:
            return cons(("invalid mov-gsi64 operand at #" + str(idx)), errs)
    elif al_equal(__xar_case_k, 40) or al_equal(__xar_case_k, 41) or al_equal(__xar_case_k, 42) or al_equal(__xar_case_k, 43) or al_equal(__xar_case_k, 44) or al_equal(__xar_case_k, 187) or al_equal(__xar_case_k, 45) or al_equal(__xar_case_k, 188) or al_equal(__xar_case_k, 120) or al_equal(__xar_case_k, 246) or al_equal(__xar_case_k, 247) or al_equal(__xar_case_k, 248):
        idx_r = (
            nth(2, ins)
            if (al_num_eq(op, 41) or
                al_num_eq(op, 43) or
                al_num_eq(op, 45) or
                al_num_eq(op, 188) or
                al_num_eq(op, 248))
            else nth(3, ins)
        )
        t4 = tail(tail(tail(tail(ins))))
        if (not (al_truthy(xa_be_x64_chk_reg_p(nth(1, ins))) and
            al_truthy(xa_be_x64_chk_reg_p(nth(2, ins))) and
            al_truthy(xa_be_x64_chk_reg_p(nth(3, ins))))):
            return cons(("invalid SIB reg at #" + str(idx)), errs)
        elif al_num_eq(idx_r, 4):
            return cons(("illegal rsp SIB index at #" + str(idx)), errs)
        elif (pairp(t4) and (not (numberp(head(t4)) and al_truthy(xa_be_x64_i32_fits(head(t4)))))):
            return cons(("invalid SIB disp at #" + str(idx)), errs)
        else:
            return errs
    elif al_equal(__xar_case_k, 196) or al_equal(__xar_case_k, 197):
        if (not (al_num_eq(xa_list_len(ins), 6) and
            al_truthy(xa_be_x64_chk_reg_p(nth(1, ins))) and
            al_truthy(xa_be_x64_chk_reg_p(nth(2, ins))) and
            al_truthy(xa_be_x64_chk_reg_p(nth(3, ins))) and
            numberp(nth(4, ins)) and
            al_truthy(xa_be_x64_i32_fits(nth(4, ins))) and
            numberp(nth(5, ins)) and
            (not f64p(nth(5, ins))) and
            (nth(5, ins) >= 0) and
            (nth(5, ins) <= 3))):
            return cons(("invalid SSE SIB load operand at #" + str(idx)), errs)
        elif al_num_eq(nth(3, ins), 4):
            return cons(("illegal rsp SIB index at #" + str(idx)), errs)
        else:
            return errs
    elif al_equal(__xar_case_k, 210) or al_equal(__xar_case_k, 211):
        if (not (al_num_eq(xa_list_len(ins), 7) and
            al_truthy(xa_be_x64_chk_reg_p(nth(1, ins))) and
            al_truthy(xa_be_x64_chk_reg_p(nth(2, ins))) and
            al_truthy(xa_be_x64_chk_reg_p(nth(3, ins))) and
            numberp(nth(4, ins)) and
            al_truthy(xa_be_x64_i32_fits(nth(4, ins))) and
            numberp(nth(5, ins)) and
            (not f64p(nth(5, ins))) and
            (nth(5, ins) >= 0) and
            (nth(5, ins) <= 3) and
            numberp(nth(6, ins)) and
            (not f64p(nth(6, ins))) and
            (nth(6, ins) >= 0) and
            (nth(6, ins) <= 3))):
            return cons(("invalid SIB vector move operand at #" + str(idx)), errs)
        elif al_num_eq(nth((2 if al_num_eq(op, 211) else 3), ins), 4):
            return cons(("illegal rsp SIB index at #" + str(idx)), errs)
        else:
            return errs
    elif al_equal(__xar_case_k, 190):
        if (not (al_num_eq(xa_list_len(ins), 6) and
            al_truthy(xa_be_x64_chk_reg_p(nth(1, ins))) and
            al_truthy(xa_be_x64_chk_reg_p(nth(2, ins))) and
            al_truthy(xa_be_x64_chk_reg_p(nth(3, ins))) and
            numberp(nth(4, ins)) and
            al_truthy(xa_be_x64_i32_fits(nth(4, ins))) and
            al_truthy(xa_be_x64_rmw_alu_p(nth(5, ins))))):
            return cons(("invalid SIB read-modify-write operand at #" + str(idx)), errs)
        elif al_num_eq(nth(2, ins), 4):
            return cons(("illegal rsp SIB index at #" + str(idx)), errs)
        else:
            return errs
    elif al_equal(__xar_case_k, 108) or al_equal(__xar_case_k, 109) or al_equal(__xar_case_k, 110) or al_equal(__xar_case_k, 113) or al_equal(__xar_case_k, 123) or al_equal(__xar_case_k, 124) or al_equal(__xar_case_k, 125) or al_equal(__xar_case_k, 129) or al_equal(__xar_case_k, 130) or al_equal(__xar_case_k, 131) or al_equal(__xar_case_k, 161) or al_equal(__xar_case_k, 162) or al_equal(__xar_case_k, 172) or al_equal(__xar_case_k, 174) or al_equal(__xar_case_k, 175) or al_equal(__xar_case_k, 176) or al_equal(__xar_case_k, 212) or al_equal(__xar_case_k, 213):
        if (al_truthy(xa_be_x64_chk_reg_p(nth(1, ins))) and
            al_truthy(xa_be_x64_chk_reg_p(nth(2, ins))) and
            al_truthy(xa_be_x64_chk_reg_p(nth(3, ins)))):
            return errs
        else:
            return cons(("invalid 3-reg AVX operand at #" + str(idx)), errs)
    elif al_equal(__xar_case_k, 249) or al_equal(__xar_case_k, 250) or al_equal(__xar_case_k, 251) or al_equal(__xar_case_k, 252) or al_equal(__xar_case_k, 253) or al_equal(__xar_case_k, 254) or al_equal(__xar_case_k, 255) or al_equal(__xar_case_k, 256) or al_equal(__xar_case_k, 257) or al_equal(__xar_case_k, 258) or al_equal(__xar_case_k, 259) or al_equal(__xar_case_k, 260) or al_equal(__xar_case_k, 264) or al_equal(__xar_case_k, 265):
        if al_truthy(xa_be_x64_chk_avx2_int_ok(op, ins)):
            return errs
        else:
            return cons(("invalid AVX2 int operand at #" + str(idx)), errs)
    elif al_equal(__xar_case_k, 112):
        if (al_truthy(xa_be_x64_chk_reg_p(nth(1, ins))) and
            al_truthy(xa_be_x64_chk_reg_p(nth(2, ins))) and
            numberp(nth(3, ins))):
            return errs
        else:
            return cons(("invalid vextractf128 operand at #" + str(idx)), errs)
    elif al_equal(__xar_case_k, 76):
        if (al_truthy(xa_be_x64_chk_cc_p(nth(1, ins))) and
            al_truthy(xa_be_x64_chk_reg_p(nth(2, ins))) and
            al_truthy(xa_be_x64_chk_reg_p(nth(3, ins)))):
            return errs
        else:
            return cons(("invalid cmovcc at #" + str(idx)), errs)
    else:
        return errs

# Detect an instruction addressing `[rbp - k]` (k > 0); used for frameless retry and post-emission frame checks, so
# its store list must stay in sync with `xa-be-x64-ins-rbp-below-p` (incl. SHA-NI `movdqu-mx`, opcode 151).
def xa_be_x64_chk_neg_rbp_p(ins):
    if (not pairp(ins)):
        return None
    else:
        __xar_case_k = head(ins)
        if al_equal(__xar_case_k, 2) or al_equal(__xar_case_k, 14) or al_equal(__xar_case_k, 38) or al_equal(__xar_case_k, 81) or al_equal(__xar_case_k, 95) or al_equal(__xar_case_k, 97) or al_equal(__xar_case_k, 106) or al_equal(__xar_case_k, 111) or al_equal(__xar_case_k, 114) or al_equal(__xar_case_k, 121) or al_equal(__xar_case_k, 126) or al_equal(__xar_case_k, 127) or al_equal(__xar_case_k, 134) or al_equal(__xar_case_k, 135) or al_equal(__xar_case_k, 143) or al_equal(__xar_case_k, 245) or al_equal(__xar_case_k, 261) or al_equal(__xar_case_k, 171):
            return (al_equal(nth(2, ins), 5) and (numberp(nth(3, ins)) and al_bool((nth(3, ins) < 0))))
        elif al_equal(__xar_case_k, 3) or al_equal(__xar_case_k, 39) or al_equal(__xar_case_k, 72) or al_equal(__xar_case_k, 73) or al_equal(__xar_case_k, 74) or al_equal(__xar_case_k, 96) or al_equal(__xar_case_k, 98) or al_equal(__xar_case_k, 107) or al_equal(__xar_case_k, 115) or al_equal(__xar_case_k, 122) or al_equal(__xar_case_k, 128) or al_equal(__xar_case_k, 136) or al_equal(__xar_case_k, 142) or al_equal(__xar_case_k, 144) or al_equal(__xar_case_k, 151):
            return (al_equal(nth(1, ins), 5) and (numberp(nth(2, ins)) and al_bool((nth(2, ins) < 0))))
        elif al_equal(__xar_case_k, 148):
            return (al_equal(nth(2, ins), 5) and (numberp(nth(5, ins)) and al_bool((nth(5, ins) < 0))))
        elif al_equal(__xar_case_k, 40) or al_equal(__xar_case_k, 42) or al_equal(__xar_case_k, 44) or al_equal(__xar_case_k, 187) or al_equal(__xar_case_k, 196) or al_equal(__xar_case_k, 197) or al_equal(__xar_case_k, 210) or al_equal(__xar_case_k, 120) or al_equal(__xar_case_k, 246) or al_equal(__xar_case_k, 247):
            t4 = tail(tail(tail(tail(ins))))
            return (al_equal(nth(2, ins), 5) and (pairp(t4) and (numberp(head(t4)) and al_bool((head(t4) < 0)))))
        elif al_equal(__xar_case_k, 41) or al_equal(__xar_case_k, 43) or al_equal(__xar_case_k, 45) or al_equal(__xar_case_k, 188) or al_equal(__xar_case_k, 190) or al_equal(__xar_case_k, 211) or al_equal(__xar_case_k, 248):
            t4 = tail(tail(tail(tail(ins))))
            return (al_equal(nth(1, ins), 5) and (pairp(t4) and (numberp(head(t4)) and al_bool((head(t4) < 0)))))
        else:
            return None

# Scan an emitted IR list for any negative `[rbp - k]` access to trigger 2-pass frameless fallback.
def xa_be_x64_ir_uses_neg_rbp_p(ir):
    if (ir is None):
        return None
    elif al_truthy(xa_be_x64_chk_neg_rbp_p(head(ir))):
        return True
    else:
        return xa_be_x64_ir_uses_neg_rbp_p(tail(ir))

# Check whether `xs` begins with a valid `gs:[504]` stack guard covering `min-frame` bytes (fast 3-inst guard
# only for frames <= 4096 B; frame-sized guard with verified size and matching skip target otherwise).
def xa_be_x64_chk_guard_at_p(xs, min_frame):
    return (
        (
            (
                (
                    (
                        True
                        if ((min_frame <= 4096) and
                            al_equal(nth(1, xs), [22, 4, 11]) and
                            al_equal(nth(2, xs), [5, "be", "rt_sb_stack_err"]))
                        else (
                            (
                                (
                                    (
                                        (
                                            (
                                                lambda lok, r3:
                                                    (
                                                        True
                                                        if (al_equal(head(r3), [7, "rt_sb_stack_err"]) and
                                                            pairp(tail(r3)) and
                                                            al_equal(nth(1, r3), [0, lok]))
                                                        else (
                                                            (
                                                                (
                                                                    (
                                                                        (
                                                                            (
                                                                                (
                                                                                    (
                                                                                        (
                                                                                            al_equal(nth(1, r3), [5, "b", "rt_sb_stack_err"]) and
                                                                                            (
                                                                                                al_equal(nth(2, r3), [22, 4, 11]) and
                                                                                                (al_equal(nth(3, r3), [5, "be", "rt_sb_stack_err"]) and al_equal(nth(4, r3), [0, lok]))
                                                                                            )
                                                                                        )
                                                                                        if al_truthy((
                                                                                            lambda imm:
                                                                                                (
                                                                                                    numberp(imm) and
                                                                                                    (al_bool((not f64p(imm))) and (al_bool((imm > 4096)) and al_bool((imm >= min_frame))))
                                                                                                )
                                                                                        )(nth(2, head(r3))))
                                                                                        else None
                                                                                    )
                                                                                    if al_equal(nth(1, head(r3)), 11)
                                                                                    else None
                                                                                )
                                                                                if al_num_eq(head(head(r3)), 11)
                                                                                else None
                                                                            )
                                                                            if pairp(head(r3))
                                                                            else None
                                                                        )
                                                                        if pairp(tail(tail(tail(tail(r3)))))
                                                                        else None
                                                                    )
                                                                    if pairp(tail(tail(tail(r3))))
                                                                    else None
                                                                )
                                                                if pairp(tail(tail(r3)))
                                                                else None
                                                            )
                                                            if pairp(tail(r3))
                                                            else None
                                                        )
                                                    )
                                            )(nth(2, nth(2, xs)), tail(tail(tail(xs))))
                                            if pairp(tail(tail(tail(xs))))
                                            else None
                                        )
                                        if al_equal(nth(1, nth(2, xs)), "e")
                                        else None
                                    )
                                    if al_num_eq(head(nth(2, xs)), 5)
                                    else None
                                )
                                if pairp(nth(2, xs))
                                else None
                            )
                            if al_equal(nth(1, xs), [28, 11, 11])
                            else None
                        )
                    )
                    if al_equal(head(xs), [70, 11, 504])
                    else None
                )
                if pairp(tail(tail(xs)))
                else None
            )
            if pairp(tail(xs))
            else None
        )
        if pairp(xs)
        else None
    )

# Single-pass IR scanner verifying per-instruction syntax, stack guard presence, frame prologue,
# push-i GC header, negative rbp usage, and local label definitions/references.
def xa_be_x64_chk_scan_loop(xs, idx, has_guard, has_push_rbp, has_mov_rbp, push_i_val, uses_neg_rbp, defined_lbls, ref_lbls, errs, min_frame):
    if (xs is None):
        return [has_guard, has_push_rbp, has_mov_rbp, push_i_val, defined_lbls, ref_lbls, errs, uses_neg_rbp]
    else:
        ins = head(xs)
        op = (head(ins) if pairp(ins) else -1)
        e1 = xa_be_x64_chk_one_inst(ins, idx, errs)
        hg1 = (has_guard if al_truthy(has_guard) else xa_be_x64_chk_guard_at_p(xs, min_frame))
        hpr = (has_push_rbp if al_truthy(has_push_rbp) else al_equal(ins, [18, 5]))
        hmr = (has_mov_rbp if al_truthy(has_mov_rbp) else al_equal(ins, [1, 5, 4]))
        unr = (uses_neg_rbp if al_truthy(uses_neg_rbp) else xa_be_x64_chk_neg_rbp_p(ins))
        piv = (
            nth(1, ins)
            if ((push_i_val is None) and al_num_eq(op, 20) and pairp(tail(ins)))
            else push_i_val
        )
        dl1 = (map_put(defined_lbls, nth(1, ins), True) if al_num_eq(op, 0) else defined_lbls)
        rl1 = (cons(nth(1, ins), ref_lbls) if (al_num_eq(op, 7) or al_num_eq(op, 8)) else (cons(nth(2, ins), ref_lbls) if (al_num_eq(op, 5) or al_num_eq(op, 6)) else ref_lbls))
        return xa_be_x64_chk_scan_loop(tail(xs), al_wrap((idx + 1)), hg1, hpr, hmr, piv, unr, dl1, rl1, e1, min_frame)

# Verify that every numeric local branch target referenced in the IR has a matching label definition.
def xa_be_x64_chk_local_refs(refs, defined_lbls, errs):
    if (refs is None):
        return errs
    else:
        lbl = head(refs)
        if (numberp(lbl) and (not (lbl in defined_lbls))):
            return xa_be_x64_chk_local_refs(tail(refs), defined_lbls, cons(("undefined local numeric label: " + str(lbl)), errs))
        else:
            return xa_be_x64_chk_local_refs(tail(refs), defined_lbls, errs)

# Run post-emission structural verification on a compiled x86-64 IR function with an explicit minimum guard size.
def xa_be_x64_check_ir_full(x86_ir_list, counted_p, n_gc_slots, noguard_p, min_frame):
    body = (
        tail(x86_ir_list)
        if (pairp(x86_ir_list) and
            pairp(head(x86_ir_list)) and
            (al_equal(head(head(x86_ir_list)), 51) or al_equal(head(head(x86_ir_list)), 191)))
        else x86_ir_list
    )
    if ((body is None) or (not pairp(head(body))) or (not al_equal(head(head(body)), 0))):
        return cons(None, ["x86-ir-list must start with (0 fn-lbl)"])
    else:
        sr = xa_be_x64_chk_scan_loop(body, 0, None, None, None, None, None, {}, None, None, min_frame)
        has_guard = nth(0, sr)
        has_push = nth(1, sr)
        has_mov = nth(2, sr)
        push_i_val = nth(3, sr)
        def_lbls = nth(4, sr)
        ref_lbls = nth(5, sr)
        e0 = nth(6, sr)
        uses_neg_rbp = nth(7, sr)
        e1 = (
            e0
            if (al_truthy(noguard_p) or al_truthy(has_guard))
            else cons("missing entry stack guard (gs:[504])", e0)
        )
        e1b = (
            cons("frameless function accesses negative [rbp-k] frame offset", e1)
            if (al_truthy(uses_neg_rbp) and (not (al_truthy(has_push) and al_truthy(has_mov))))
            else e1
        )
        e2 = (
            (cons("counted frame missing push rbp; mov rbp, rsp", e1b) if (not (al_truthy(has_push) and al_truthy(has_mov))) else (cons("counted frame push-i header smaller than n-gc-slots", e1b) if ((push_i_val is None) or (push_i_val < n_gc_slots)) else e1b))
            if al_truthy(counted_p)
            else e1b
        )
        e3 = xa_be_x64_chk_local_refs(ref_lbls, def_lbls, e2)
        final_errs = reverse(e3)
        return cons(al_bool((final_errs is None)), final_errs)

# Run post-emission structural verification on a compiled x86-64 IR function (entry label,
# stack guard, frameless safety, counted frame header >= n-gc-slots, and resolved local labels).
def xa_be_x64_check_ir_opts(x86_ir_list, counted_p, n_gc_slots, noguard_p):
    return xa_be_x64_check_ir_full(x86_ir_list, counted_p, n_gc_slots, noguard_p, 0)

# Value of the first push-i of a function's IR (its counted-frame header), or nil. At -O2 a header below n-gc-slots
# is the xa-gcd-run prologue (running or floor count); the checker then only requires it to cover the saved roots.
def xa_be_x64_ir_first_pushi(xs):
    if (xs is None):
        return None
    elif al_num_eq(head(head(xs)), 20):
        return nth(1, head(xs))
    else:
        return xa_be_x64_ir_first_pushi(tail(xs))

# Run post-emission x86-64 IR verification with stack guard enforcement enabled.
def xa_be_x64_check_ir(x86_ir_list, counted_p, n_gc_slots):
    return xa_be_x64_check_ir_opts(x86_ir_list, counted_p, n_gc_slots, None)

# True when a 64-bit `[rbp+off]` store is overwritten in straight-line safe code before any read, call, or branch.
# local
def xa_be_x64_up_dead_rbp_st_p(off, xs, fuel: int):
    if ((xs is None) or (fuel <= 0)):
        return None
    else:
        x = head(xs)
        op = head(x)
        if (al_num_eq(op, 0) or al_num_eq(op, 51) or al_num_eq(op, 191)):
            return xa_be_x64_up_dead_rbp_st_p(off, tail(xs), al_wrap((fuel - 1)))
        elif ((al_num_eq(op, 3) or al_num_eq(op, 142)) and al_num_eq(nth(1, x), 5)):
            d = nth(2, x)
            if al_num_eq(d, off):
                return True
            elif ((d >= al_wrap((off - 7))) and (d <= al_wrap((off + 7)))):
                return None
            else:
                return xa_be_x64_up_dead_rbp_st_p(off, tail(xs), al_wrap((fuel - 1)))
        elif (al_num_eq(op, 2) or
            al_num_eq(op, 38) or
            al_num_eq(op, 135) or
            al_num_eq(op, 143) or
            al_num_eq(op, 245) or
            al_num_eq(op, 261)):
            rd = nth(1, x)
            b = nth(2, x)
            d = nth(3, x)
            if (al_num_eq(rd, 4) or
                al_num_eq(rd, 5) or
                al_num_eq(b, 4) or
                (al_num_eq(b, 5) and (d >= al_wrap((off - 7))) and (d <= al_wrap((off + 7))))):
                return None
            else:
                return xa_be_x64_up_dead_rbp_st_p(off, tail(xs), al_wrap((fuel - 1)))
        elif (al_num_eq(op, 14) and
            (not al_num_eq(nth(1, x), 4)) and
            (not al_num_eq(nth(1, x), 5)) and
            (not al_num_eq(nth(2, x), 5)) and
            (not al_num_eq(nth(2, x), 4))):
            return xa_be_x64_up_dead_rbp_st_p(off, tail(xs), al_wrap((fuel - 1)))
        elif al_truthy((lambda __xar_k: ((al_bool((not al_num_eq(nth(1, x), 4))) and al_bool((not al_num_eq(nth(1, x), 5)))) if al_equal(__xar_k, 1) or al_equal(__xar_k, 4) or al_equal(__xar_k, 15) or al_equal(__xar_k, 16) or al_equal(__xar_k, 56) or al_equal(__xar_k, 70) or al_equal(__xar_k, 163) or al_equal(__xar_k, 11) or al_equal(__xar_k, 12) or al_equal(__xar_k, 23) or al_equal(__xar_k, 24) or al_equal(__xar_k, 25) or al_equal(__xar_k, 26) or al_equal(__xar_k, 27) or al_equal(__xar_k, 31) or al_equal(__xar_k, 32) or al_equal(__xar_k, 33) or al_equal(__xar_k, 34) or al_equal(__xar_k, 35) or al_equal(__xar_k, 36) or al_equal(__xar_k, 37) or al_equal(__xar_k, 61) or al_equal(__xar_k, 62) or al_equal(__xar_k, 69) or al_equal(__xar_k, 77) or al_equal(__xar_k, 78) or al_equal(__xar_k, 137) or al_equal(__xar_k, 138) or al_equal(__xar_k, 139) or al_equal(__xar_k, 141) or al_equal(__xar_k, 183) or al_equal(__xar_k, 189) or al_equal(__xar_k, 207) else ((
            al_bool((not al_num_eq(nth(1, x), 4))) and
            (
                al_bool((not al_num_eq(nth(1, x), 5))) and
                (
                    al_bool((not al_num_eq(nth(2, x), 4))) and
                    (
                        al_bool((not al_num_eq(nth(2, x), 5))) and
                        (al_bool((not al_num_eq(nth(3, x), 4))) and al_bool((not al_num_eq(nth(3, x), 5))))
                    )
                )
            )
        ) if al_equal(__xar_k, 40) or al_equal(__xar_k, 42) or al_equal(__xar_k, 44) or al_equal(__xar_k, 120) or al_equal(__xar_k, 148) or al_equal(__xar_k, 187) else ((al_bool((not al_num_eq(nth(2, x), 4))) and al_bool((not al_num_eq(nth(2, x), 5)))) if al_equal(__xar_k, 76) or al_equal(__xar_k, 140) or al_equal(__xar_k, 145) else (True if al_equal(__xar_k, 10) or al_equal(__xar_k, 13) or al_equal(__xar_k, 22) or al_equal(__xar_k, 28) or al_equal(__xar_k, 263) else None)))))(op)):
            return xa_be_x64_up_dead_rbp_st_p(off, tail(xs), al_wrap((fuel - 1)))
        else:
            return None

# Filter `kslot-m` across a direct call, keeping only `[rbp-8]` frame counts and nil (`7`) GC-slot constants.
# local
def xa_be_x64_up_keep_call_ks(ks, acc):
    if (ks is None):
        return acc
    elif (al_num_eq(head(head(ks)), -8) or al_equal(tail(head(ks)), 7)):
        return xa_be_x64_up_keep_call_ks(tail(ks), cons(head(ks), acc))
    else:
        return xa_be_x64_up_keep_call_ks(tail(ks), acc)

# True when flag-preserving `ins1` (`mov-rr`/`mov-ri`/`lea-rm`) is independent of `cmp`/`test` `ins` inputs.
# local
def xa_be_x64_up_cmp_indep_p(ins, ins1):
    op = head(ins)
    op1 = head(ins1)
    return (
        (
            (
                lambda d:
                    (
                        al_bool((not al_num_eq(d, 4))) and
                        (
                            al_bool((not al_num_eq(d, 5))) and
                            (
                                al_bool((not al_num_eq(d, nth(1, ins)))) and
                                (
                                    al_bool(al_num_eq(op, 10)) or
                                    (al_bool(al_num_eq(op, 13)) or al_bool((not al_num_eq(d, nth(2, ins)))))
                                )
                            )
                        )
                    )
            )(nth(1, ins1))
            if (al_num_eq(op1, 1) or al_num_eq(op1, 4) or al_num_eq(op1, 14))
            else None
        )
        if (al_num_eq(op, 10) or
            al_num_eq(op, 13) or
            al_num_eq(op, 22) or
            al_num_eq(op, 28) or
            al_num_eq(op, 263))
        else None
    )

# Single GPR destination of a frame-preserving op (not writing `rbp` or frame memory), -1 if pure/no-GPR-write, -2 else.
# local
def xa_be_x64_up_safe_def(ins, op):
    __xar_case_k = op
    if al_equal(__xar_case_k, 5) or al_equal(__xar_case_k, 6) or al_equal(__xar_case_k, 10) or al_equal(__xar_case_k, 13) or al_equal(__xar_case_k, 22) or al_equal(__xar_case_k, 28) or al_equal(__xar_case_k, 263) or al_equal(__xar_case_k, 50) or al_equal(__xar_case_k, 51) or al_equal(__xar_case_k, 191) or al_equal(__xar_case_k, 150):
        return -1
    elif al_equal(__xar_case_k, 1) or al_equal(__xar_case_k, 2) or al_equal(__xar_case_k, 4) or al_equal(__xar_case_k, 11) or al_equal(__xar_case_k, 12) or al_equal(__xar_case_k, 15) or al_equal(__xar_case_k, 16) or al_equal(__xar_case_k, 23) or al_equal(__xar_case_k, 24) or al_equal(__xar_case_k, 25) or al_equal(__xar_case_k, 26) or al_equal(__xar_case_k, 27) or al_equal(__xar_case_k, 31) or al_equal(__xar_case_k, 32) or al_equal(__xar_case_k, 33) or al_equal(__xar_case_k, 34) or al_equal(__xar_case_k, 35) or al_equal(__xar_case_k, 36) or al_equal(__xar_case_k, 37) or al_equal(__xar_case_k, 38) or al_equal(__xar_case_k, 56) or al_equal(__xar_case_k, 61) or al_equal(__xar_case_k, 62) or al_equal(__xar_case_k, 69) or al_equal(__xar_case_k, 70) or al_equal(__xar_case_k, 77) or al_equal(__xar_case_k, 78) or al_equal(__xar_case_k, 135) or al_equal(__xar_case_k, 137) or al_equal(__xar_case_k, 138) or al_equal(__xar_case_k, 139) or al_equal(__xar_case_k, 141) or al_equal(__xar_case_k, 143) or al_equal(__xar_case_k, 163) or al_equal(__xar_case_k, 183) or al_equal(__xar_case_k, 189) or al_equal(__xar_case_k, 207) or al_equal(__xar_case_k, 245) or al_equal(__xar_case_k, 261):
        d = nth(1, ins)
        if al_num_eq(d, 5):
            return -2
        else:
            return d
    elif al_equal(__xar_case_k, 14):
        d = nth(1, ins)
        if (al_num_eq(d, 5) or al_num_eq(nth(2, ins), 5)):
            return -2
        else:
            return d
    elif al_equal(__xar_case_k, 40) or al_equal(__xar_case_k, 42) or al_equal(__xar_case_k, 44) or al_equal(__xar_case_k, 120) or al_equal(__xar_case_k, 148) or al_equal(__xar_case_k, 187):
        d = nth(1, ins)
        if (al_num_eq(d, 5) or al_num_eq(nth(2, ins), 5) or al_num_eq(nth(3, ins), 5)):
            return -2
        else:
            return d
    elif al_equal(__xar_case_k, 76) or al_equal(__xar_case_k, 140) or al_equal(__xar_case_k, 145):
        d = nth(2, ins)
        if al_num_eq(d, 5):
            return -2
        else:
            return d
    else:
        return -2

# Update straight-line constant-slot map `ks` after emitting `ins`, invalidating conservatively on writes to rbp/frame.
# local
def xa_be_x64_up_next_ks(ins, op, smin, ks, acc):
    if al_num_eq(smin, 0):
        return None
    elif (al_num_eq(op, 0) or
        al_num_eq(op, 7) or
        al_num_eq(op, 8) or
        al_num_eq(op, 21) or
        al_num_eq(op, 59) or
        al_num_eq(op, 60)):
        return None
    elif al_num_eq(op, 9):
        if (ks is None):
            return None
        else:
            return xa_be_x64_up_keep_call_ks(ks, None)
    elif (al_num_eq(op, 20) and pairp(acc) and al_equal(head(acc), [1, 5, 4])):
        return [cons(-8, nth(1, ins))]
    elif (al_num_eq(op, 3) and al_num_eq(nth(1, ins), 5)):
        if (ks is None):
            return None
        else:
            return xa_be_x64_peep_al_del_slot_overlap(nth(2, ins), 8, ks, None)
    elif (al_num_eq(op, 142) and al_num_eq(nth(1, ins), 5)):
        off = nth(2, ins)
        if (al_num_eq(off, -8) or ((off < -8) and (off >= smin))):
            return cons(
                cons(off, nth(3, ins)),
                (None if (ks is None) else xa_be_x64_peep_al_del_slot_overlap(off, 8, ks, None))
            )
        else:
            return None
    elif (xa_be_x64_up_safe_def(ins, op) >= -1):
        return ks
    else:
        return None

# Update straight-line `[rbp+off] -> reg` cache `sm` after emitting `ins`.
# local
def xa_be_x64_up_next_sm(ins, op, smin, sm):
    if al_num_eq(smin, 0):
        return None
    elif (al_num_eq(op, 3) and al_num_eq(nth(1, ins), 5)):
        off = nth(2, ins)
        r = nth(3, ins)
        sm0 = (None if (sm is None) else xa_be_x64_peep_al_del_slot_overlap(off, 8, sm, None))
        if ((off < -8) and (off >= smin) and (not al_num_eq(r, 4)) and (not al_num_eq(r, 5))):
            return cons(cons(off, r), sm0)
        else:
            return sm0
    elif (al_num_eq(op, 142) and al_num_eq(nth(1, ins), 5)):
        if (sm is None):
            return None
        else:
            return xa_be_x64_peep_al_del_slot_overlap(nth(2, ins), 8, sm, None)
    elif (al_num_eq(op, 2) and
        al_num_eq(nth(2, ins), 5) and
        (nth(3, ins) < -8) and
        (nth(3, ins) >= smin) and
        (not al_num_eq(nth(1, ins), 4)) and
        (not al_num_eq(nth(1, ins), 5))):
        d = nth(1, ins)
        off = nth(3, ins)
        sm0 = (
            None
            if (sm is None)
            else xa_be_x64_peep_al_del_slot_reg(d, xa_be_x64_peep_al_del_slot_overlap(off, 8, sm, None), None)
        )
        return cons(cons(off, d), sm0)
    else:
        sd = xa_be_x64_up_safe_def(ins, op)
        if al_num_eq(sd, -1):
            return sm
        elif (sd >= 0):
            if (sm is None):
                return None
            else:
                return xa_be_x64_peep_al_del_slot_reg(sd, sm, None)
        else:
            return None

# True when any instruction in `xs` escapes a frame address at or above `esc-lim` (0 rejects any `rbp`/`rsp` escape).
# local
def xa_be_x64_up_esc_rbp_p(xs, esc_lim):
    if (xs is None):
        return None
    else:
        x = head(xs)
        op = head(x)
        if ((al_num_eq(op, 14) and
                (al_num_eq(nth(2, x), 4) or
                    (al_num_eq(nth(2, x), 5) and
                        ((esc_lim >= 0) or (not numberp(nth(3, x))) or (nth(3, x) >= esc_lim))))) or
            (al_num_eq(op, 148) and
                (al_num_eq(nth(2, x), 5) or al_num_eq(nth(3, x), 5) or al_num_eq(nth(2, x), 4))) or
            (al_num_eq(op, 1) and
                ((al_num_eq(nth(2, x), 5) and (not al_num_eq(nth(1, x), 4))) or
                    (al_num_eq(nth(2, x), 4) and (not al_num_eq(nth(1, x), 5)))))):
            return True
        else:
            return xa_be_x64_up_esc_rbp_p(tail(xs), esc_lim)

# Final single-pass microarch cleanup: dead `[rbp+off]` stores, dup const slots, slot->reg reload forward, copy-chain
# break, branch-over-jmp inversion, fallthrough jmp deletion, and `cmp`/`test`+`jcc` macro-fusion adjacency.
# local
def xa_be_x64_up_walk(xs, smin, ks, sm, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        op = head(ins)
        r1 = tail(xs)
        if ((smin < 0) and
            (al_num_eq(op, 142) or al_num_eq(op, 3)) and
            al_num_eq(nth(1, ins), 5) and
            al_truthy((
                lambda off:
                    (
                        (
                            (xa_be_x64_up_dead_rbp_st_p(off, r1, 16) if al_num_eq((off & 7), 0) else None)
                            if (off >= smin)
                            else None
                        )
                        if (off < -8)
                        else None
                    )
            )(nth(2, ins)))):
            return xa_be_x64_up_walk(r1, smin, (None if (ks is None) else xa_be_x64_peep_al_del_slot_overlap(nth(2, ins), 8, ks, None)), (None if (sm is None) else xa_be_x64_peep_al_del_slot_overlap(nth(2, ins), 8, sm, None)), acc)
        elif ((smin < 0) and
            al_num_eq(op, 142) and
            al_num_eq(nth(1, ins), 5) and
            (not (ks is None)) and
            al_truthy((
                lambda off:
                    (
                        (al_bool(al_num_eq(off, -8)) or (al_bool((off < -8)) and al_bool((off >= smin)))) and
                        al_equal(xa_be_x64_peep_al_get(off, ks), nth(3, ins))
                    )
            )(nth(2, ins)))):
            return xa_be_x64_up_walk(r1, smin, ks, sm, acc)
        elif ((smin < 0) and
            al_num_eq(op, 2) and
            al_num_eq(nth(2, ins), 5) and
            (nth(3, ins) < -8) and
            (nth(3, ins) >= smin) and
            (not al_num_eq(nth(1, ins), 4)) and
            (not al_num_eq(nth(1, ins), 5)) and
            (((not (ks is None)) and numberp(xa_be_x64_peep_al_get(nth(3, ins), ks))) or
                ((not (sm is None)) and (not (xa_be_x64_peep_al_get(nth(3, ins), sm) is None))))):
            d = nth(1, ins)
            off = nth(3, ins)
            kv = (None if (ks is None) else xa_be_x64_peep_al_get(off, ks))
            sr = (None if numberp(kv) else xa_be_x64_peep_al_get(off, sm))
            if numberp(kv):
                return xa_be_x64_up_walk(r1, smin, ks, (None if (sm is None) else xa_be_x64_peep_al_del_slot_reg(d, sm, None)), cons([4, d, kv], acc))
            elif al_num_eq(sr, d):
                return xa_be_x64_up_walk(r1, smin, ks, sm, acc)
            else:
                return xa_be_x64_up_walk(r1, smin, ks, (None if (sm is None) else xa_be_x64_peep_al_del_slot_reg(d, sm, None)), cons([1, d, sr], acc))
        elif (al_num_eq(op, 1) and
            (not al_num_eq(nth(1, ins), 4)) and
            (not al_num_eq(nth(1, ins), 5)) and
            (not al_num_eq(nth(2, ins), 4)) and
            (not al_num_eq(nth(2, ins), 5)) and
            (not al_num_eq(nth(1, ins), nth(2, ins))) and
            pairp(r1) and
            al_num_eq(head(head(r1)), 1) and
            al_num_eq(nth(2, head(r1)), nth(1, ins)) and
            (not al_num_eq(nth(1, head(r1)), 4)) and
            (not al_num_eq(nth(1, head(r1)), 5)) and
            (not al_num_eq(nth(1, head(r1)), nth(2, ins)))):
            m2 = [1, nth(1, head(r1)), nth(2, ins)]
            sm1 = xa_be_x64_up_next_sm(m2, 1, smin, xa_be_x64_up_next_sm(ins, 1, smin, sm))
            return xa_be_x64_up_walk(tail(r1), smin, ks, sm1, cons(m2, cons(ins, acc)))
        elif ((al_num_eq(op, 5) or al_num_eq(op, 6)) and
            al_truthy(xa_be_x64_invertible_cc_p(nth(1, ins))) and
            pairp(r1) and
            al_num_eq(head(head(r1)), 7) and
            al_truthy(xa_be_x64_peep_local_lbl_p(nth(1, head(r1)))) and
            pairp(tail(r1)) and
            al_num_eq(head(head(tail(r1))), 0) and
            al_equal(nth(1, head(tail(r1))), nth(2, ins))):
            return xa_be_x64_up_walk(tail(r1), smin, ks, sm, cons([5, xa_be_x64_invert_cc(nth(1, ins)), nth(1, head(r1))], acc))
        elif (al_num_eq(op, 7) and
            pairp(r1) and
            al_num_eq(head(head(r1)), 0) and
            al_equal(nth(1, head(r1)), nth(1, ins))):
            return xa_be_x64_up_walk(r1, smin, ks, sm, acc)
        elif (pairp(r1) and
            pairp(tail(r1)) and
            (al_num_eq(head(head(tail(r1))), 5) or al_num_eq(head(head(tail(r1))), 6)) and
            al_truthy(xa_be_x64_up_cmp_indep_p(ins, head(r1)))):
            ks1 = xa_be_x64_up_next_ks(head(r1), head(head(r1)), smin, ks, acc)
            sm1 = xa_be_x64_up_next_sm(head(r1), head(head(r1)), smin, sm)
            return xa_be_x64_up_walk(tail(tail(r1)), smin, ks1, sm1, cons(head(tail(r1)), cons(ins, cons(head(r1), acc))))
        else:
            return xa_be_x64_up_walk(r1, smin, xa_be_x64_up_next_ks(ins, op, smin, ks, acc), xa_be_x64_up_next_sm(ins, op, smin, sm), cons(ins, acc))

# True when `xs` contains a `(23/24 r _); (5/6 "o" _); (1 _ r)` overflow-copy candidate (0-alloc prescan).
# local
def xa_be_x64_ovf_has_jo_p(xs):
    if ((xs is None) or (tail(xs) is None) or (tail(tail(xs)) is None)):
        return None
    elif al_truthy((
        lambda x, y, z:
            (
                (al_bool(al_num_eq(head(x), 23)) or al_bool(al_num_eq(head(x), 24))) and
                (
                    (al_bool(al_num_eq(head(y), 5)) or al_bool(al_num_eq(head(y), 6))) and
                    (
                        al_equal(nth(1, y), "o") and
                        (al_bool(al_num_eq(head(z), 1)) and al_bool(al_num_eq(nth(2, z), nth(1, x))))
                    )
                )
            )
    )(head(xs), head(tail(xs)), nth(2, xs))):
        return True
    else:
        return xa_be_x64_ovf_has_jo_p(tail(xs))

# True when caller-saved GPR `r` is proven dead along straight-line `xs` (clobbered, overwritten, or dead in `ret-mask` at `ret`).
# local
def xa_be_x64_ovf_dead_p(r, xs, lt_m, call_arity_m, ret_mask, fuel: int):
    if ((xs is None) or (fuel <= 0)):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        rb = al_wrap((1 << (r & 63)))
        if (al_num_eq(op, 0) or al_num_eq(op, 51) or al_num_eq(op, 191)):
            return xa_be_x64_ovf_dead_p(r, tail(xs), lt_m, call_arity_m, ret_mask, al_wrap((fuel - 1)))
        elif al_num_eq(op, 21):
            return al_bool(al_num_eq((ret_mask & rb), 0))
        elif al_num_eq(op, 9):
            return al_bool(al_num_eq((xa_be_x64_lv_call_use_mask(nth(1, ins), call_arity_m) & rb), 0))
        elif ((al_num_eq(op, 7) or al_num_eq(op, 8)) and (nth(1, ins) in lt_m)):
            return xa_be_x64_ovf_dead_p(r, lt_m.get(nth(1, ins)), lt_m, call_arity_m, ret_mask, al_wrap((fuel - 1)))
        elif (((al_num_eq(op, 4) or al_num_eq(op, 15) or al_num_eq(op, 16) or al_num_eq(op, 70)) and
                al_num_eq(nth(1, ins), r)) or
            ((al_num_eq(op, 27) or al_num_eq(op, 163)) and
                al_num_eq(nth(1, ins), r) and
                al_num_eq(nth(2, ins), r)) or
            ((al_num_eq(op, 1) or
                    al_num_eq(op, 2) or
                    al_num_eq(op, 14) or
                    al_num_eq(op, 38) or
                    al_num_eq(op, 135) or
                    al_num_eq(op, 143) or
                    al_num_eq(op, 245) or
                    al_num_eq(op, 261)) and
                al_num_eq(nth(1, ins), r) and
                (not al_num_eq(nth(2, ins), r)))):
            return True
        elif (al_equal(ins, [1, 4, 5]) or
            al_equal(ins, [19, 5]) or
            al_equal(ins, [150, 224, 0]) or
            al_truthy((
                lambda mw:
                    (al_bool((mw >= 0)) and al_bool(al_num_eq((mw & rb), 0)))
            )(xa_be_x64_lv_straight_rw_mask(ins)))):
            return xa_be_x64_ovf_dead_p(r, tail(xs), lt_m, call_arity_m, ret_mask, al_wrap((fuel - 1)))
        else:
            return None

# Match `(1 r a); mid[0..6]; (23/24 r b); (5/6 "o" L_slow); (1 dst r)` where `dst` is `a` (or `b` for `add`) and `r` is
# dead on all exits, returning `(list rev-mid new-alu undo-alu L_slow rest)` or nil.
# local
def xa_be_x64_ovf_match(r, a, xs, lt_m, call_arity_m, ret_mask, fuel: int, mid):
    if (xs is None):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        r1 = tail(xs)
        if ((al_num_eq(op, 23) or al_num_eq(op, 24)) and
            al_num_eq(nth(1, ins), r) and
            pairp(r1) and
            pairp(tail(r1)) and
            al_truthy((
                lambda b, jo, mv:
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
                                                            lambda dst, lslow:
                                                                (
                                                                    (
                                                                        (
                                                                            xa_be_x64_ovf_dead_p(r, tail(tail(r1)), lt_m, call_arity_m, ret_mask, 16)
                                                                            if al_truthy(xa_be_x64_pp_flags_dead_p(lt_m.get(lslow), 16))
                                                                            else None
                                                                        )
                                                                        if al_truthy(xa_be_x64_ovf_dead_p(r, lt_m.get(lslow), lt_m, call_arity_m, ret_mask, 16))
                                                                        else None
                                                                    )
                                                                    if (al_num_eq(dst, a) or (al_num_eq(op, 23) and al_num_eq(dst, b)))
                                                                    else None
                                                                )
                                                        )(nth(1, mv), nth(2, jo))
                                                        if al_num_eq(nth(2, mv), r)
                                                        else None
                                                    )
                                                    if al_num_eq(head(mv), 1)
                                                    else None
                                                )
                                                if (nth(2, jo) in lt_m)
                                                else None
                                            )
                                            if al_equal(nth(1, jo), "o")
                                            else None
                                        )
                                        if (al_num_eq(head(jo), 5) or al_num_eq(head(jo), 6))
                                        else None
                                    )
                                    if (not al_num_eq(b, 5))
                                    else None
                                )
                                if (not al_num_eq(b, 4))
                                else None
                            )
                            if (not al_num_eq(b, a))
                            else None
                        )
                        if (not al_num_eq(b, r))
                        else None
                    )
            )(nth(2, ins), head(r1), head(tail(r1))))):
            b = nth(2, ins)
            jo = head(r1)
            dst = nth(1, head(tail(r1)))
            oth = (b if al_num_eq(dst, a) else a)
            return [mid, [op, dst, oth], [(24 if al_num_eq(op, 23) else 23), dst, oth], nth(2, jo), tail(tail(r1))]
        elif (fuel <= 0):
            return None
        elif ((al_num_eq(op, 5) or al_num_eq(op, 6)) and
            (nth(2, ins) in lt_m) and
            al_truthy(xa_be_x64_ovf_dead_p(r, lt_m.get(nth(2, ins)), lt_m, call_arity_m, ret_mask, 16))):
            return xa_be_x64_ovf_match(r, a, r1, lt_m, call_arity_m, ret_mask, al_wrap((fuel - 1)), cons(ins, mid))
        elif (((al_num_eq(op, 1) or
                    al_num_eq(op, 4) or
                    al_num_eq(op, 14) or
                    al_num_eq(op, 25) or
                    al_num_eq(op, 26) or
                    al_num_eq(op, 27) or
                    al_num_eq(op, 31) or
                    al_num_eq(op, 32) or
                    al_num_eq(op, 33)) and
                (not al_num_eq(nth(1, ins), r)) and
                (not al_num_eq(nth(1, ins), a)) and
                (al_num_eq(op, 4) or
                    al_num_eq(op, 31) or
                    al_num_eq(op, 32) or
                    al_num_eq(op, 33) or
                    (not al_num_eq(nth(2, ins), r)))) or
            ((al_num_eq(op, 10) or al_num_eq(op, 13)) and (not al_num_eq(nth(1, ins), r))) or
            ((al_num_eq(op, 22) or al_num_eq(op, 28) or al_num_eq(op, 263)) and
                (not al_num_eq(nth(1, ins), r)) and
                (not al_num_eq(nth(2, ins), r)))):
            return xa_be_x64_ovf_match(r, a, r1, lt_m, call_arity_m, ret_mask, al_wrap((fuel - 1)), cons(ins, mid))
        else:
            return None

# Walk `xs` rewriting checked `add`/`sub`+`jo`+`mov` sequences in place with cold 2-insn undo stubs appended at the tail.
# local
def xa_be_x64_ovf_walk(xs, lt_m, call_arity_m, ret_mask, pfx, nx, acc, stubs):
    if (xs is None):
        if (stubs is None):
            return reverse(acc)
        else:
            return xa_rev_prepend(acc, reverse(stubs))
    else:
        ins = head(xs)
        op = head(ins)
        if (al_num_eq(op, 1) and
            al_truthy((
                lambda r, a:
                    (
                        al_bool((not al_num_eq(r, a))) and
                        (
                            al_bool(al_num_eq((61496 & al_wrap((1 << (r & 63)))), 0)) and
                            (al_bool((not al_num_eq(a, 4))) and al_bool((not al_num_eq(a, 5))))
                        )
                    )
            )(nth(1, ins), nth(2, ins)))):
            m = xa_be_x64_ovf_match(nth(1, ins), nth(2, ins), tail(xs), lt_m, call_arity_m, ret_mask, 6, None)
            if (m is None):
                return xa_be_x64_ovf_walk(tail(xs), lt_m, call_arity_m, ret_mask, pfx, nx, cons(ins, acc), stubs)
            else:
                ulbl = (pfx + str(nx))
                return xa_be_x64_ovf_walk(nth(4, m), lt_m, call_arity_m, ret_mask, pfx, al_wrap((nx + 1)), cons([5, "o", ulbl], cons(nth(1, m), xa_append_fast(nth(0, m), acc))), cons([7, nth(3, m)], cons(nth(2, m), cons([0, ulbl], stubs))))
        else:
            return xa_be_x64_ovf_walk(tail(xs), lt_m, call_arity_m, ret_mask, pfx, nx, cons(ins, acc), stubs)

# True when IR `xs` writes or reads TC MV lanes (`gs:[216]`/`gs:[224]`), matching `xa-be-x64-lv-split`.
# local
def xa_be_x64_ovf_has_mv_p(xs):
    if (xs is None):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        if ((al_num_eq(op, 71) and (al_num_eq(nth(1, ins), 216) or al_num_eq(nth(1, ins), 224))) or
            (al_num_eq(op, 70) and al_num_eq(nth(2, ins), 224))):
            return True
        else:
            return xa_be_x64_ovf_has_mv_p(tail(xs))

# Collapse checked fixnum `add`/`sub` copy-around-overflow (`mov t,a; ...; add/sub t,b; jo L; mov dst,t`) into
# in-place `add/sub dst,other; jo L_undo` with a cold 2-insn exact modular undo stub `(sub/add dst,other; jmp L)`.
def xa_be_x64_ovf_undo(ir, call_arity_m, mv_ret_p):
    if ((ir is None) or
        (not al_num_eq(head(head(ir)), 0)) or
        (not stringp(nth(1, head(ir)))) or
        (not al_truthy(xa_be_x64_ovf_has_jo_p(ir)))):
        return ir
    else:
        rm = (61759 if (al_truthy(mv_ret_p) or al_truthy(xa_be_x64_ovf_has_mv_p(ir))) else 61497)
        return xa_be_x64_ovf_walk(ir, xa_be_x64_pp_lbl_tails(ir, {}), call_arity_m, rm, (".Lovf_" + nth(1, head(ir)) + "_"), 0, None, None)

# Run final microarchitectural polish over a compiled x86-64 function IR (guarded or raw).
def xa_be_x64_uarch_post(ir, fr, has_fp_get_p):
    if (ir is None):
        return ir
    else:
        ct = (
            al_bool((not (xa_be_x64_fr_counted_p(fr) is None))) and
            al_bool((not al_equal(xa_be_x64_fr_counted_p(fr), 0)))
        )
        al_p = al_bool((xa_be_x64_fr_alloca_base(fr) < 0))
        st_top = (al_wrap((-8 - al_wrap((8 * xa_be_x64_fr_stage_start(fr))))) if al_truthy(ct) else 0)
        esc_lim = (0 if al_truthy(has_fp_get_p) else ((xa_air_ra_max2(st_top, xa_be_x64_fr_tmp3(fr)) if al_truthy(al_p) else st_top) if al_truthy(ct) else (xa_be_x64_fr_tmp3(fr) if al_truthy(al_p) else 0)))
        smin = (0 if al_truthy(has_fp_get_p) else ((xa_be_x64_fr_tmp3(fr) if al_truthy(al_p) else -1000000000) if (not al_truthy(xa_be_x64_up_esc_rbp_p(ir, 0))) else (esc_lim if ((esc_lim < 0) and (not al_truthy(xa_be_x64_up_esc_rbp_p(ir, esc_lim)))) else 0)))
        return xa_be_x64_up_walk(ir, smin, None, None, None)

