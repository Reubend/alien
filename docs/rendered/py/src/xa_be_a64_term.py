# [Alien pure view (python) | 117 fns, 0 structs | 0 effectful]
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
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Collect `(dst-param-loc . src-arg-loc)` parallel-copy pairs for variable arguments on a CFG edge.
def xa_be_a64_bref_var_pairs(bparams, arg_ops, vmap, loc_map, vrep_m, acc):
    if ((bparams is None) or (arg_ops is None)):
        return reverse(acc)
    else:
        p = head(bparams)
        aop = head(arg_ops)
        if (not al_eq(xa_air_v_op_tag(aop), sym("var"))):
            return xa_be_a64_bref_var_pairs(tail(bparams), tail(arg_ops), vmap, loc_map, vrep_m, acc)
        else:
            dvid = xa_air_ra_vmap_get(vmap, xa_air_v_param_name(p))
            svid = xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(aop))
            if ((dvid is None) or (svid is None)):
                return xa_be_a64_bref_var_pairs(tail(bparams), tail(arg_ops), vmap, loc_map, vrep_m, acc)
            else:
                dl = xa_be_a64_ra_loc(loc_map, dvid)
                sl = xa_be_a64_ra_loc(loc_map, svid)
                if ((dl is None) or (sl is None)):
                    return xa_be_a64_bref_var_pairs(tail(bparams), tail(arg_ops), vmap, loc_map, vrep_m, acc)
                else:
                    return xa_be_a64_bref_var_pairs(tail(bparams), tail(arg_ops), vmap, loc_map, vrep_m, cons(
                        cons(xa_air_ra_parcopy_tag_loc(dvid, dl, vrep_m), xa_air_ra_parcopy_tag_loc(svid, sl, vrep_m)),
                        acc
                    ))

# Resolve variable SSA block-argument transfers on a CFG edge into cycle-free moves using `x16` as cycle temp.
def xa_be_a64_bref_edge_movs(bref, air_fn, ctx):
    bname = xa_air_v_op_arg1(bref)
    bargs = xa_air_v_op_arg2(bref)
    if (bargs is None):
        return None
    else:
        dst_bid = (al_at(ctx, 7)).get(bname)
        dblk = xa_air_v_blk_at(xa_air_fn_blocks(air_fn), dst_bid)
        loc_map = al_at(ctx, 2)
        vmap = al_at(ctx, 3)
        vrep_m = xa_be_a64_fr_vrep_m(al_at(ctx, 4))
        pairs = xa_be_a64_bref_var_pairs(xa_air_blk_params(dblk), bargs, vmap, loc_map, vrep_m, None)
        if (pairs is None):
            return None
        else:
            movs = xa_be_a64_resolve_parcopy_fast(pairs)
            if (pairp(movs) and al_eq(head(movs), sym("err"))):
                raise RuntimeError(("A64 edge parcopy error: " + nth(1, movs)))
            else:
                return movs

# Materialize constant block arguments into target block-parameter locations on an outgoing edge.
def xa_be_a64_const_edge_args(bparams, arg_ops, loc_map, vmap, fr, data_map, st):
    if ((bparams is None) or (arg_ops is None)):
        return st
    else:
        p = head(bparams)
        op = head(arg_ops)
        return xa_be_a64_const_edge_args(tail(bparams), tail(arg_ops), loc_map, vmap, fr, data_map, (
            st
            if al_eq(xa_air_v_op_tag(op), sym("var"))
            else (
                lambda d_xloc, box_p:
                    xa_be_a64_move_op_to_xloc(d_xloc, op, loc_map, vmap, fr, box_p, data_map, st)
            )(xa_be_a64_vreg_loc(xa_air_v_param_name(p), loc_map, vmap, fr), al_equal(str(xa_air_v_param_type(p)), "val"))
        ))

# Return true if a block reference carries any non-variable (constant) edge argument.
def xa_be_a64_edge_has_const_p(arg_ops):
    if (arg_ops is None):
        return None
    elif (not al_eq(xa_air_v_op_tag(head(arg_ops)), sym("var"))):
        return True
    else:
        return xa_be_a64_edge_has_const_p(tail(arg_ops))

# Emit pre-resolved variable parcopies followed by constant edge argument materializations.
def xa_be_a64_emit_edge_copies_movs(movs, bref, air_fn, ctx, st):
    fr = al_at(ctx, 4)
    loc_map = al_at(ctx, 2)
    vmap = al_at(ctx, 3)
    data_map = al_at(ctx, 1)
    bmap = al_at(ctx, 7)
    bname = xa_air_v_op_arg1(bref)
    dst_bid = bmap.get(bname)
    bparams = xa_air_blk_params(xa_air_v_blk_at(xa_air_fn_blocks(air_fn), dst_bid))
    __th_1 = st
    __th_2 = xa_be_a64_emit_parcopy_movs(movs, fr, __th_1)
    return xa_be_a64_const_edge_args(bparams, xa_air_v_op_arg2(bref), loc_map, vmap, fr, data_map, __th_2)

# Resolve and emit all SSA block-argument transfers for one outgoing CFG edge.
def xa_be_a64_emit_edge_copies(src_bid, bref, air_fn, ctx, st):
    return xa_be_a64_emit_edge_copies_movs(xa_be_a64_bref_edge_movs(bref, air_fn, ctx), bref, air_fn, ctx, st)

# Emit edge copies for a block reference and branch to it unless it falls through to `next-bid`.
def xa_be_a64_emit_jump_to_bref(src_bid, bref0, next_bid, air_fn, ctx, st):
    bjoin_m = al_at(ctx, 9)
    bref = (bref0 if (bjoin_m is None) else xa_be_a64_resolve_bref(bref0, bjoin_m, 6))
    bmap = al_at(ctx, 7)
    blk_lbl_map = al_at(ctx, 6)
    dst_bid = bmap.get(xa_air_v_op_arg1(bref))
    dst_lbl = xa_be_a64_block_label(blk_lbl_map, dst_bid)
    st1 = xa_be_a64_emit_edge_copies(src_bid, bref, air_fn, ctx, st)
    if ((not (next_bid is None)) and al_num_eq(dst_bid, next_bid)):
        return st1
    else:
        return xa_be_a64_emit([sym("b"), dst_lbl], st1)

# Materialize typed immediate operands (GPR with optional boxing, or f32/f64 FPR) into target registers.
def xa_be_a64_load_imm_typed_args(items, loc_map, vmap, fr, data_map, st):
    if (items is None):
        return st
    else:
        it = head(items)
        rname = nth(0, it)
        op = nth(1, it)
        box_p = nth(2, it)
        rk = nth(3, it)
        gid = xa_be_a64_gpr_id(rname)
        if (gid >= 0):
            return xa_be_a64_load_imm_typed_args(tail(items), loc_map, vmap, fr, data_map, xa_be_a64_load_op_gpr(op, gid, loc_map, vmap, fr, box_p, data_map, st))
        else:
            fid = xa_be_a64_fpr_id(rname)
            return xa_be_a64_load_imm_typed_args(tail(items), loc_map, vmap, fr, data_map, xa_be_a64_load_op_fpr_typed(op, str(rk), fid, loc_map, vmap, fr, data_map, st))

# Split `ret` operands into GPR return items and FP/SIMD return items while preserving vector types.
def xa_be_a64_partition_ret_args(args, rets, valtbl, gacc, facc):
    if (args is None):
        return cons(reverse(gacc), reverse(facc))
    else:
        op = head(args)
        rty = (head(rets) if pairp(rets) else xa_air_v_op_type(op, valtbl))
        nrets = (tail(rets) if pairp(rets) else None)
        rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep(("val" if (rty is None) else rty)))
        if (al_eq(rk, sym("fp")) or al_eq(rk, sym("simd"))):
            return xa_be_a64_partition_ret_args(tail(args), nrets, valtbl, gacc, cons(cons(op, rty), facc))
        else:
            return xa_be_a64_partition_ret_args(tail(args), nrets, valtbl, cons(cons(op, rty), gacc), facc)

# Separate typed operands into register parcopy pairs (for vregs) and immediate load descriptors.
def xa_be_a64_typed_reg_pairs(items, regs, rk_simd_p, vmap, loc_map, reg_acc, imm_acc):
    if ((items is None) or (regs is None)):
        return cons(reverse(reg_acc), reverse(imm_acc))
    else:
        it = head(items)
        op = head(it)
        ty = tail(it)
        box_p = al_equal(str(ty), "val")
        rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep(("val" if (ty is None) else ty)))
        item_simd_p = (al_eq(rk, sym("simd")) if al_truthy(rk_simd_p) else None)
        rname = head(regs)
        if al_eq(xa_air_v_op_tag(op), sym("var")):
            loc0 = xa_be_a64_ra_loc(loc_map, xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(op)))
            loc = (
                [sym("simd-slot"), nth(1, loc0)]
                if (al_truthy(item_simd_p) and al_truthy(xa_air_ra_raw_slot_p(loc0)))
                else loc0
            )
            return xa_be_a64_typed_reg_pairs(tail(items), tail(regs), rk_simd_p, vmap, loc_map, cons(cons(rname, loc), reg_acc), imm_acc)
        else:
            return xa_be_a64_typed_reg_pairs(tail(items), tail(regs), rk_simd_p, vmap, loc_map, reg_acc, cons([rname, op, box_p, ty], imm_acc))

# Store multi-value GPR return values at indices 8..11 into thread-context mv-roots (`[x28 + 232..256]`).
def xa_be_a64_store_mv_extra_typed(items, idx, loc_map, vmap, fr, data_map, st):
    if (items is None):
        return st
    elif (idx < 8):
        return xa_be_a64_store_mv_extra_typed(tail(items), al_wrap((idx + 1)), loc_map, vmap, fr, data_map, st)
    elif (not al_truthy(xa_be_a64_mv_off_ok_p(idx))):
        raise RuntimeError(("A64 MV return overflow: mv-roots max 4 qwords (TC 232..263), got idx " + str(idx)))
    else:
        it = head(items)
        op = head(it)
        box_p = al_equal(str(tail(it)), "val")
        tc_off = al_wrap((232 + al_wrap((8 * al_wrap((idx - 8))))))
        return xa_be_a64_store_mv_extra_typed(tail(items), al_wrap((idx + 1)), loc_map, vmap, fr, data_map, (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_a64_emit_store_off(sym("x"), 16, 28, tc_off, 17, __th_2)
                )(xa_be_a64_load_op_gpr(op, 16, loc_map, vmap, fr, box_p, data_map, __th_1))
        )(st))

# Lower `ret`: populate `d0..d7` and `x0..x7` (setting `[x28+216]`/`[x28+224]` for MV returns
# or sharing a single framed epilogue when multiple single-GPR 0-FP returns exist), run profiler exit + epilogue, and emit `ret`.
def xa_be_a64_emit_ret(bid, args, air_fn, ctx, st):
    fr = al_at(ctx, 4)
    loc_map = al_at(ctx, 2)
    vmap = al_at(ctx, 3)
    data_map = al_at(ctx, 1)
    valtbl = xa_air_fn_valtbl(air_fn)
    part = xa_be_a64_partition_ret_args(args, xa_air_fn_rets(air_fn), valtbl, None, None)
    gpr_items = head(part)
    fp_items = tail(part)
    _fp_chk = (
        None
        if al_truthy(xa_be_a64_fp_ret_count_ok_p(xa_list_len(fp_items)))
        else raise_err(("A64 ret FP overflow: max 8 FP/SIMD return regs, got " + str(xa_list_len(fp_items))))
    )
    tfp = ["d0", "d1", "d2", "d3", "d4", "d5", "d6", "d7"]
    fp_sp = (
        cons(None, None)
        if (fp_items is None)
        else xa_be_a64_typed_reg_pairs(fp_items, tfp, True, vmap, loc_map, None, None)
    )
    fp_movs = (None if (head(fp_sp) is None) else xa_air_ra_resolve_parcopy(head(fp_sp), "x16"))
    st_fp = (
        raise_err(("A64 ret FP parcopy error: " + nth(1, fp_movs)))
        if (pairp(fp_movs) and al_eq(head(fp_movs), sym("err")))
        else (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_a64_load_imm_typed_args(tail(fp_sp), loc_map, vmap, fr, data_map, __th_2)
                )(xa_be_a64_emit_parcopy_movs(fp_movs, fr, __th_1))
        )(st)
    )
    ng = xa_list_len(gpr_items)
    no_tc_p = (al_at(ctx, 14) if (al_len(ctx) > 14) else None)
    raw_mv_p = xa_air_int_fn_raw_mv_p(air_fn)
    _rmv_chk = (
        raise_err(("A64 raw-mv ret overflow: ng=" + str(ng)))
        if (al_truthy(raw_mv_p) and ((ng > 8) or (al_wrap((ng + xa_list_len(fp_items))) > 8)))
        else None
    )
    epi_info = (
        al_at(ctx, 12)
        if ((not al_truthy(raw_mv_p)) and (fp_items is None) and (ng <= 1) and (al_len(ctx) > 12))
        else None
    )
    if al_num_eq(ng, 0):
        s0 = xa_be_a64_emit([sym("movz"), 0, 7, 0], st_fp)
        if ((not (epi_info is None)) and
            (not al_num_eq(bid, nth(0, epi_info))) and
            (bid in nth(2, epi_info))):
            return xa_be_a64_emit([sym("b"), nth(1, epi_info)], s0)
        else:
            s1 = (
                xa_be_a64_emit([sym("lbl"), nth(1, epi_info)], s0)
                if ((not (epi_info is None)) and al_num_eq(bid, nth(0, epi_info)))
                else s0
            )
            s2 = (
                s1
                if (al_truthy(no_tc_p) or al_truthy(raw_mv_p))
                else xa_be_a64_emit([sym("str-x"), 31, 28, 224], s1)
            )
            __th_1 = s2
            __th_2 = xa_be_a64_emit_prof_exit(fr, __th_1)
            __th_3 = xa_be_a64_emit_epilogue(fr, __th_2)
            return xa_be_a64_emit([sym("ret")], __th_3)
    elif al_num_eq(ng, 1):
        it0 = head(gpr_items)
        a0 = head(it0)
        box0 = al_equal(str(tail(it0)), "val")
        s0 = xa_be_a64_load_op_gpr(a0, 0, loc_map, vmap, fr, box0, data_map, st_fp)
        if ((not (epi_info is None)) and
            (not al_num_eq(bid, nth(0, epi_info))) and
            (bid in nth(2, epi_info))):
            return xa_be_a64_emit([sym("b"), nth(1, epi_info)], s0)
        else:
            s1 = (
                xa_be_a64_emit([sym("lbl"), nth(1, epi_info)], s0)
                if ((not (epi_info is None)) and al_num_eq(bid, nth(0, epi_info)))
                else s0
            )
            s2 = (
                s1
                if (al_truthy(no_tc_p) or al_truthy(raw_mv_p))
                else xa_be_a64_emit([sym("str-x"), 31, 28, 224], s1)
            )
            __th_1 = s2
            __th_2 = xa_be_a64_emit_prof_exit(fr, __th_1)
            __th_3 = xa_be_a64_emit_epilogue(fr, __th_2)
            return xa_be_a64_emit([sym("ret")], __th_3)
    else:
        st1 = (
            st_fp
            if al_truthy(raw_mv_p)
            else xa_be_a64_store_mv_extra_typed(gpr_items, 0, loc_map, vmap, fr, data_map, st_fp)
        )
        tret = ["x0", "x1", "x2", "x3", "x4", "x5", "x6", "x7"]
        mv_pairs = xa_be_a64_typed_reg_pairs(gpr_items, tret, None, vmap, loc_map, None, None)
        reg_pairs = head(mv_pairs)
        imm_items = tail(mv_pairs)
        movs = (None if (reg_pairs is None) else xa_air_ra_resolve_parcopy(reg_pairs, "x16"))
        st2 = (
            raise_err(("A64 ret MV parcopy error: " + nth(1, movs)))
            if (pairp(movs) and al_eq(head(movs), sym("err")))
            else xa_be_a64_emit_parcopy_movs(movs, fr, st1)
        )
        st3 = xa_be_a64_load_imm_typed_args(imm_items, loc_map, vmap, fr, data_map, st2)
        frameless_p = xa_be_a64_fr_frameless_p(fr)
        st4 = (st3 if (al_truthy(no_tc_p) or al_truthy(raw_mv_p)) else ((
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                xa_be_a64_emit([sym("str-x"), 29, 28, 224], __th_3)
                        )(xa_be_a64_emit([sym("str-x"), 16, 28, 216], __th_2))
                )(xa_be_a64_emit_imm64(16, ng, __th_1))
        )(st3) if al_truthy(frameless_p) else (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (
                                    lambda __th_4:
                                        xa_be_a64_emit([sym("str-x"), 16, 28, 224], __th_4)
                                )(xa_be_a64_emit([sym("ldr-x"), 16, 29, 0], __th_3))
                        )(xa_be_a64_emit([sym("str-x"), 16, 28, 216], __th_2))
                )(xa_be_a64_emit_imm64(16, ng, __th_1))
        )(st3)))
        __th_1 = st4
        __th_2 = xa_be_a64_emit_prof_exit(fr, __th_1)
        __th_3 = xa_be_a64_emit_epilogue(fr, __th_2)
        return xa_be_a64_emit([sym("ret")], __th_3)

# Store extra multi-value `h.catch-ret` operands (indices 8..11) into `[x28 + 232..256]`.
def xa_be_a64_store_mv_extra(args, idx, box_p, loc_map, vmap, fr, data_map, st):
    if (args is None):
        return st
    elif (idx < 8):
        return xa_be_a64_store_mv_extra(tail(args), al_wrap((idx + 1)), box_p, loc_map, vmap, fr, data_map, st)
    elif (not al_truthy(xa_be_a64_mv_off_ok_p(idx))):
        raise RuntimeError(("A64 MV catch-ret overflow: mv-roots max 4 qwords (TC 232..263), got idx " + str(idx)))
    else:
        tc_off = al_wrap((232 + al_wrap((8 * al_wrap((idx - 8))))))
        return xa_be_a64_store_mv_extra(tail(args), al_wrap((idx + 1)), box_p, loc_map, vmap, fr, data_map, (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_a64_emit_store_off(sym("x"), 16, 28, tc_off, 17, __th_2)
                )(xa_be_a64_load_op_gpr(head(args), 16, loc_map, vmap, fr, box_p, data_map, __th_1))
        )(st))

# Split operands for MV `h.catch-ret` or `l.sys` into fixed-register parcopy pairs and immediate items.
def xa_be_a64_mv_reg_pairs_typed(args, regs, box_p, loc_map, vmap, reg_acc, imm_acc):
    if ((args is None) or (regs is None)):
        return cons(reverse(reg_acc), reverse(imm_acc))
    else:
        op = head(args)
        rname = head(regs)
        if al_eq(xa_air_v_op_tag(op), sym("var")):
            loc = xa_be_a64_ra_loc(loc_map, xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(op)))
            return xa_be_a64_mv_reg_pairs_typed(tail(args), tail(regs), box_p, loc_map, vmap, cons(cons(rname, loc), reg_acc), imm_acc)
        else:
            return xa_be_a64_mv_reg_pairs_typed(tail(args), tail(regs), box_p, loc_map, vmap, reg_acc, cons([rname, op, box_p, "val"], imm_acc))

# Forward an active multi-value return across a frame-retaining tailcall by updating `[x28+224]`
# from `x29` to caller's saved `fp` (`[x29]`) before running epilogue and `ret`.
def xa_be_a64_emit_mv_fwd_epilogue(fr, st):
    lskip_r = xa_be_a64_new_lbl(".Lmvfw_", st)
    lskip = head(lskip_r)
    __th_1 = tail(lskip_r)
    __th_2 = xa_be_a64_emit([sym("ldr-x"), 16, 28, 224], __th_1)
    __th_3 = xa_be_a64_emit([sym("cmp-r"), 16, 29], __th_2)
    __th_4 = xa_be_a64_emit([sym("bcond"), "ne", lskip], __th_3)
    __th_5 = xa_be_a64_emit([sym("ldr-x"), 16, 29, 0], __th_4)
    __th_6 = xa_be_a64_emit([sym("str-x"), 16, 28, 224], __th_5)
    __th_7 = xa_be_a64_emit([sym("lbl"), lskip], __th_6)
    __th_8 = xa_be_a64_emit_prof_exit(fr, __th_7)
    __th_9 = xa_be_a64_emit_epilogue(fr, __th_8)
    return xa_be_a64_emit([sym("ret")], __th_9)

# Map an AIR tailcall `(attr ret-guard <kind>)` attribute to its AArch64 `rt_tail_guard` descriptor code (0..21), or nil.
def xa_be_a64_retguard_code(attrs):
    a = xa_air_v_get_attr(attrs, "ret-guard")
    if (a is None):
        return None
    else:
        k = tail(a)
        if al_equal(k, "any"):
            return 0
        elif al_equal(k, "fix"):
            return 1
        elif al_equal(k, "f64"):
            return 2
        elif (al_equal(k, "string") or al_equal(k, "str")):
            return 3
        elif (al_equal(k, "symbol") or al_equal(k, "sym")):
            return 4
        elif al_equal(k, "pair"):
            return 5
        elif al_equal(k, "list"):
            return 6
        elif al_equal(k, "vec"):
            return 7
        elif al_equal(k, "map"):
            return 8
        elif (al_equal(k, "closure") or al_equal(k, "clo") or al_equal(k, "fn")):
            return 9
        elif al_equal(k, "slice"):
            return 10
        elif al_equal(k, "pid"):
            return 11
        elif al_equal(k, "i64-vec"):
            return 12
        elif al_equal(k, "f64-vec"):
            return 13
        elif al_equal(k, "f32-vec"):
            return 14
        elif al_equal(k, "i32-vec"):
            return 15
        elif al_equal(k, "u8-vec"):
            return 16
        elif al_equal(k, "number"):
            return 17
        elif al_equal(k, "bigint"):
            return 18
        elif al_equal(k, "future"):
            return 19
        elif al_equal(k, "raw-f64-struct"):
            return 20
        elif al_equal(k, "raw-i64-struct"):
            return 21
        elif al_equal(k, "ext-bytes"):
            return 22
        elif al_equal(k, "mut-bytes"):
            return 23
        else:
            return None

# Lower `tailcall.clo`: inline tag-4/arity check + true tail `br x16` (or `rt_tail_guard`) for matching closures,
# falling back to GC-staged `rt_call_clo` + MV-forwarding or ret-guard epilogue for variadic or mismatched calls.
def xa_be_a64_emit_tailcall_clo(args, attrs, air_fn, ctx, st):
    op_clo = head(args)
    cargs = tail(args)
    argc = xa_list_len(cargs)
    fr = al_at(ctx, 4)
    loc_map = al_at(ctx, 2)
    vmap = al_at(ctx, 3)
    data_map = al_at(ctx, 1)
    valtbl = xa_air_fn_valtbl(air_fn)
    tg = xa_be_a64_retguard_code(attrs)
    lslow_r = xa_be_a64_new_lbl(".Ltcslw_", st)
    lslow = head(lslow_r)
    st1a = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            xa_be_a64_emit([sym("ldur-x"), 17, 16, 12], __th_5)
                                    )(xa_be_a64_emit([sym("bcond"), "ne", lslow], __th_4))
                            )(xa_be_a64_emit([sym("cmp-i"), 17, 4], __th_3))
                    )(xa_be_a64_emit([sym("and-bm"), 17, 16, 0, 2], __th_2))
            )(xa_be_a64_load_op_gpr(op_clo, 16, loc_map, vmap, fr, None, data_map, __th_1))
    )(tail(lslow_r))
    st1 = (xa_be_a64_emit([sym("cbnz"), 17, lslow], st1a) if al_num_eq(argc, 0) else ((
        lambda __th_1:
            (
                lambda __th_2:
                    xa_be_a64_emit([sym("bcond"), "ne", lslow], __th_2)
            )(xa_be_a64_emit([sym("cmp-i"), 17, argc], __th_1))
    )(st1a) if (argc <= 4095) else (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            xa_be_a64_emit([sym("bcond"), "ne", lslow], __th_3)
                    )(xa_be_a64_emit([sym("cmp-r"), 17, 16], __th_2))
            )(xa_be_a64_emit_imm64(16, argc, __th_1))
    )(st1a)))
    clo_pair = (
        [cons("x9", xa_be_a64_ra_loc(loc_map, xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(op_clo))))]
        if al_eq(xa_air_v_op_tag(op_clo), sym("var"))
        else None
    )
    st2 = xa_be_a64_emit_fixed_args_setup(cargs, clo_pair, valtbl, loc_map, vmap, fr, data_map, st1)
    st3 = (
        st2
        if al_eq(xa_air_v_op_tag(op_clo), sym("var"))
        else xa_be_a64_load_op_gpr(op_clo, 9, loc_map, vmap, fr, None, data_map, st2)
    )
    st4a = (
        lambda __th_1:
            (lambda __th_2: xa_be_a64_emit_epilogue(fr, __th_2))(xa_be_a64_emit_prof_exit(fr, __th_1))
    )(st3)
    st4 = (
        (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_a64_emit([sym("br"), 16], __th_2)
                )(xa_be_a64_emit([sym("ldur-x"), 16, 9, 4], __th_1))
        )(st4a)
        if (tg is None)
        else (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                xa_be_a64_emit([sym("b"), "rt_tail_guard"], __th_3)
                        )(xa_be_a64_emit([sym("movz"), 11, tg, 0], __th_2))
                )(xa_be_a64_emit([sym("ldur-x"), 10, 9, 4], __th_1))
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
                                                                    xa_be_a64_scrub_stage_slots(argc, fr, __th_8)
                                                            )(xa_be_a64_emit([sym("bl"), "rt_call_clo"], __th_7))
                                                    )(xa_be_a64_emit([sym("str-x"), 31, 28, 224], __th_6))
                                            )(xa_be_a64_emit_argv_ptr(2, argc, fr, __th_5))
                                    )(xa_be_a64_emit_imm64(1, argc, __th_4))
                            )(xa_be_a64_load_op_gpr(op_clo, 0, loc_map, vmap, fr, None, data_map, __th_3))
                    )(xa_be_a64_stage_argv_loop(cargs, 0, argc, fr, loc_map, vmap, data_map, __th_2))
            )(xa_be_a64_emit([sym("lbl"), lslow], __th_1))
    )(st4)
    if (tg is None):
        return xa_be_a64_emit_mv_fwd_epilogue(fr, st5)
    else:
        __th_1 = st5
        __th_2 = xa_be_a64_emit([sym("movz"), 11, tg, 0], __th_1)
        __th_3 = xa_be_a64_emit([sym("bl"), "rt_tail_guard_chk"], __th_2)
        __th_4 = xa_be_a64_emit_prof_exit(fr, __th_3)
        __th_5 = xa_be_a64_emit_epilogue(fr, __th_4)
        return xa_be_a64_emit([sym("ret")], __th_5)

# Lower a sparse `switch` terminator as a linear chain of `cmp` + `b.eq` arm checks.
def xa_be_a64_emit_switch_arms(src_bid, op_scrut, scrut_val_p, arms, def_bref, next_bid, air_fn, ctx, st):
    if (arms is None):
        return xa_be_a64_emit_jump_to_bref(src_bid, def_bref, next_bid, air_fn, ctx, st)
    else:
        arm = head(arms)
        key = xa_air_v_op_arg1(arm)
        bref = xa_air_v_op_arg2(arm)
        bname = xa_air_v_op_arg1(bref)
        dst_bid = (al_at(ctx, 7)).get(bname)
        dst_lbl = xa_be_a64_block_label(al_at(ctx, 6), dst_bid)
        fr = al_at(ctx, 4)
        loc_map = al_at(ctx, 2)
        vmap = al_at(ctx, 3)
        data_map = al_at(ctx, 1)
        key_op = ([sym("imm-sym"), key] if stringp(key) else [sym("imm-i"), key])
        sg = (
            xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_scrut), loc_map, vmap, fr))
            if al_eq(xa_air_v_op_tag(op_scrut), sym("var"))
            else -1
        )
        movs = xa_be_a64_bref_edge_movs(bref, air_fn, ctx)
        has_ec = al_or(xa_be_a64_edge_has_const_p(xa_air_v_op_arg2(bref)), lambda: pairp(movs))
        st_cmp = (xa_be_a64_emit([sym("cmp-i"), sg, ((key * 8) if al_truthy(scrut_val_p) else key)], st) if ((sg >= 0) and
            numberp(key) and
            al_truthy((
                lambda kval:
                    (al_bool((not (kval is None))) and (al_bool((kval >= 0)) and al_bool((kval <= 4095))))
            )((
                    ((key * 8) if al_truthy(xa_be_a64_fixnum_fits(key)) else None)
                    if al_truthy(scrut_val_p)
                    else key
                )))) else ((
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_a64_emit([sym("cmp-r"), sg, 16], __th_2)
                )(xa_be_a64_load_const_reg(key_op, 16, scrut_val_p, data_map, __th_1))
        )(st) if (sg >= 0) else (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                xa_be_a64_emit([sym("cmp-r"), 17, 16], __th_3)
                        )(xa_be_a64_load_const_reg(key_op, 16, scrut_val_p, data_map, __th_2))
                )(xa_be_a64_load_op_gpr(op_scrut, 17, loc_map, vmap, fr, None, data_map, __th_1))
        )(st)))
        if (not al_truthy(has_ec)):
            return xa_be_a64_emit_switch_arms(src_bid, op_scrut, scrut_val_p, tail(arms), def_bref, next_bid, air_fn, ctx, xa_be_a64_emit([sym("bcond"), "eq", dst_lbl], st_cmp))
        else:
            lnxt_r = xa_be_a64_new_lbl(".Lswn_", st_cmp)
            lnxt = head(lnxt_r)
            st2 = (
                lambda __th_1:
                    (
                        lambda __th_2:
                            (
                                lambda __th_3:
                                    (
                                        lambda __th_4:
                                            xa_be_a64_emit([sym("lbl"), lnxt], __th_4)
                                    )(xa_be_a64_emit([sym("b"), dst_lbl], __th_3))
                            )(xa_be_a64_emit_edge_copies_movs(movs, bref, air_fn, ctx, __th_2))
                    )(xa_be_a64_emit([sym("bcond"), "ne", lnxt], __th_1))
            )(tail(lnxt_r))
            return xa_be_a64_emit_switch_arms(src_bid, op_scrut, scrut_val_p, tail(arms), def_bref, next_bid, air_fn, ctx, st2)

# True when switch scrutinee `nm` is defined in block `bid` by `l.and` with a constant sign-safe mask in [0, span),
# so the jump-table index is always in range and its bounds check is redundant.
def xa_be_a64_switch_masked_p(air_fn, bid, nm, span):
    insts = xa_air_blk_insts(xa_air_v_blk_at(xa_air_fn_blocks(air_fn), bid))
    return xa_be_a64_switch_masked_loop(insts, al_wrap((xa_air_v_ninsts(insts) - 1)), nm, span)

# Scans a block backwards for the definition of `nm` (see xa-be-a64-switch-masked-p). Narrow results stay
# sign-extended in their 64-bit register, so i8 masks must clear bit 7 (< 128); other integer types need < span.
def xa_be_a64_switch_masked_loop(insts, i, nm, span):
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
            return xa_be_a64_switch_masked_loop(insts, al_wrap((i - 1)), nm, span)

# Assign direct block labels (when edge-copy-free) or trampoline labels for each distinct jump-table switch key.
def xa_be_a64_jtbl_prep_arms(src_bid, arms, kmap, tramps, air_fn, ctx, st):
    if (arms is None):
        return [kmap, reverse(tramps), st]
    else:
        arm = head(arms)
        key = xa_air_v_op_arg1(arm)
        bref0 = xa_air_v_op_arg2(arm)
        bjoin_m = al_at(ctx, 9)
        bref = (bref0 if (bjoin_m is None) else xa_be_a64_resolve_bref(bref0, bjoin_m, 6))
        if (key in kmap):
            return xa_be_a64_jtbl_prep_arms(src_bid, tail(arms), kmap, tramps, air_fn, ctx, st)
        else:
            bname = xa_air_v_op_arg1(bref)
            dst_bid = (al_at(ctx, 7)).get(bname)
            dst_lbl = xa_be_a64_block_label(al_at(ctx, 6), dst_bid)
            movs = xa_be_a64_bref_edge_movs(bref, air_fn, ctx)
            has_ec = al_or(xa_be_a64_edge_has_const_p(xa_air_v_op_arg2(bref)), lambda: pairp(movs))
            direct_lbl = (
                (al_at(ctx, 11)).get(dst_bid)
                if ((not al_truthy(has_ec)) and (al_len(ctx) > 11) and (not (al_at(ctx, 11) is None)))
                else None
            )
            if (not (direct_lbl is None)):
                return xa_be_a64_jtbl_prep_arms(src_bid, tail(arms), map_put(kmap, key, direct_lbl), tramps, air_fn, ctx, st)
            else:
                lp = xa_be_a64_new_data_lbl("xjta_", st)
                tlbl = head(lp)
                return xa_be_a64_jtbl_prep_arms(src_bid, tail(arms), map_put(kmap, key, tlbl), cons([tlbl, bref, dst_lbl], tramps), air_fn, ctx, tail(lp))

# Emit contiguous 8-byte label address entries in `.data` for a dense switch jump table.
def xa_be_a64_emit_jtbl_data(cur, lim, kmap, def_target, cm):
    if (cur >= lim):
        return cm
    else:
        hit = kmap.get(cur)
        return xa_be_a64_emit_jtbl_data((cur + 1), lim, kmap, def_target, xa_cmod_emit_data([47, (def_target if (hit is None) else hit)], cm))

# Emit per-arm jump-table landing pads that run SSA edge copies before branching to the target block.
def xa_be_a64_emit_jtbl_tramps(src_bid, tramps, air_fn, ctx, st):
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
                                xa_be_a64_emit([sym("b"), dst_lbl], __th_3)
                        )(xa_be_a64_emit_edge_copies(src_bid, bref, air_fn, ctx, __th_2))
                )(xa_be_a64_emit([sym("lbl"), tlbl], __th_1))
        )(st)
        return xa_be_a64_emit_jtbl_tramps(src_bid, tail(tramps), air_fn, ctx, st1)

# Lower a dense integer `switch` into an O(1) jump table (`adr-lbl`, `ldr-rx [x16, idx, lsl #3]`, `br x16`)
# using direct register indexing, masked bounds elision, and zero-trampoline direct block labels where possible.
def xa_be_a64_emit_switch_jtbl(src_bid, info, next_bid, air_fn, ctx, st):
    op_scrut = nth(0, info)
    scrut_val_p = nth(1, info)
    mn = nth(2, info)
    span = nth(3, info)
    arms = nth(4, info)
    bjoin_m = al_at(ctx, 9)
    def_bref = (nth(5, info) if (bjoin_m is None) else xa_be_a64_resolve_bref(nth(5, info), bjoin_m, 6))
    fr = al_at(ctx, 4)
    loc_map = al_at(ctx, 2)
    vmap = al_at(ctx, 3)
    data_map = al_at(ctx, 1)
    def_bid = (al_at(ctx, 7)).get(xa_air_v_op_arg1(def_bref))
    def_local_lbl = xa_be_a64_block_label(al_at(ctx, 6), def_bid)
    def_movs = xa_be_a64_bref_edge_movs(def_bref, air_fn, ctx)
    def_has_ec = al_or(xa_be_a64_edge_has_const_p(xa_air_v_op_arg2(def_bref)), lambda: pairp(def_movs))
    direct_def_lbl = (
        (al_at(ctx, 11)).get(def_bid)
        if ((not al_truthy(def_has_ec)) and (al_len(ctx) > 11) and (not (al_at(ctx, 11) is None)))
        else None
    )
    dt_r = (
        cons(direct_def_lbl, st)
        if (not (direct_def_lbl is None))
        else xa_be_a64_new_data_lbl("xjtd_", st)
    )
    def_target = head(dt_r)
    def_br_lbl = (def_local_lbl if (not (direct_def_lbl is None)) else def_target)
    pr = xa_be_a64_jtbl_prep_arms(src_bid, arms, {}, None, air_fn, ctx, tail(dt_r))
    kmap = nth(0, pr)
    tramps = nth(1, pr)
    st1 = nth(2, pr)
    jlp = xa_be_a64_new_data_lbl("xjtbl_", st1)
    jtbl_lbl = head(jlp)
    st2 = tail(jlp)
    cm1 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            xa_be_a64_emit_jtbl_data(mn, (mn + span), kmap, def_target, __th_3)
                    )(xa_cmod_emit_data([0, jtbl_lbl], __th_2))
            )(xa_cmod_emit_data([50], __th_1))
    )(nth(2, st2))
    st3 = [nth(0, st2), nth(1, st2), cm1]
    sg = (
        xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_scrut), loc_map, vmap, fr))
        if al_eq(xa_air_v_op_tag(op_scrut), sym("var"))
        else -1
    )
    st4 = (
        (
            lambda s_chk:
                (
                    lambda __th_1:
                        (
                            lambda __th_2:
                                (
                                    lambda __th_3:
                                        xa_be_a64_emit([sym("br"), 16], __th_3)
                                )(xa_be_a64_emit([sym("ldr-rx"), 16, 16, sg, 1], __th_2))
                        )(xa_be_a64_emit([sym("adr-lbl"), 16, jtbl_lbl], __th_1))
                )(s_chk)
        )((
                st3
                if al_truthy(xa_be_a64_switch_masked_p(air_fn, src_bid, xa_air_v_op_arg1(op_scrut), span))
                else (
                    lambda __th_1:
                        (
                            lambda __th_2:
                                xa_be_a64_emit([sym("bcond"), "cs", def_br_lbl], __th_2)
                        )(xa_be_a64_emit([sym("cmp-i"), sg, span], __th_1))
                )(st3)
            ))
        if (al_num_eq(mn, 0) and
            (not al_truthy(scrut_val_p)) and
            (sg >= 0) and
            (sg < 31) and
            (not al_num_eq(sg, 16)) and
            (not al_num_eq(sg, 17)))
        else (
            lambda s_ld:
                (
                    lambda s_un:
                        (
                            lambda s_rb:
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
                                                                        xa_be_a64_emit([sym("br"), 16], __th_5)
                                                                )(xa_be_a64_emit([sym("ldr-rx"), 16, 16, 17, 1], __th_4))
                                                        )(xa_be_a64_emit([sym("adr-lbl"), 16, jtbl_lbl], __th_3))
                                                )(xa_be_a64_emit([sym("bcond"), "cs", def_br_lbl], __th_2))
                                        )(xa_be_a64_emit([sym("cmp-i"), 17, span], __th_1))
                                )(s_rb)
                        )((s_un if al_equal(mn, 0) else xa_be_a64_emit_add_off(17, 17, (0 - mn), 16, s_un)))
                )((
                        (
                            lambda __th_1:
                                (
                                    lambda __th_2:
                                        (
                                            lambda __th_3:
                                                xa_be_a64_emit([sym("sbfm"), 17, 17, 3, 63], __th_3)
                                        )(xa_be_a64_emit([sym("bcond"), "ne", def_br_lbl], __th_2))
                                )(xa_be_a64_emit([sym("tst-bm"), 17, 0, 2], __th_1))
                        )(s_ld)
                        if al_truthy(scrut_val_p)
                        else s_ld
                    ))
        )(xa_be_a64_load_op_gpr(op_scrut, 17, loc_map, vmap, fr, None, data_map, st3))
    )
    st5 = xa_be_a64_emit_jtbl_tramps(src_bid, tramps, air_fn, ctx, st4)
    if (not (direct_def_lbl is None)):
        return st5
    else:
        __th_1 = st5
        __th_2 = xa_be_a64_emit([sym("lbl"), def_target], __th_1)
        return xa_be_a64_emit_jump_to_bref(src_bid, def_bref, next_bid, air_fn, ctx, __th_2)

# Construct a `bcond`, `cbz`/`cbnz`, or `tbz`/`tbnz` branch instruction depending on `zreg`.
def xa_be_a64_mk_cond_br(cc, zreg, lbl):
    if (zreg is None):
        return [sym("bcond"), cc, lbl]
    elif pairp(zreg):
        return [(sym("tbz") if al_equal(cc, "eq") else sym("tbnz")), head(zreg), tail(zreg), lbl]
    else:
        return [(sym("cbz") if al_equal(cc, "eq") else sym("cbnz")), zreg, lbl]

# Emit a conditional branch (`bcond`/`cbz`/`tbz`) with fallthrough optimization and minimal edge-copy blocks.
def xa_be_a64_emit_cond_br_core(cc, zreg, bid, tbref0, fbref0, next_bid, air_fn, ctx, st):
    blk_lbl_map = al_at(ctx, 6)
    bmap = al_at(ctx, 7)
    bjoin_m = al_at(ctx, 9)
    tbref = (tbref0 if (bjoin_m is None) else xa_be_a64_resolve_bref(tbref0, bjoin_m, 6))
    fbref = (fbref0 if (bjoin_m is None) else xa_be_a64_resolve_bref(fbref0, bjoin_m, 6))
    tbid = bmap.get(xa_air_v_op_arg1(tbref))
    fbid = bmap.get(xa_air_v_op_arg1(fbref))
    tlbl = xa_be_a64_block_label(blk_lbl_map, tbid)
    flbl = xa_be_a64_block_label(blk_lbl_map, fbid)
    tmovs = xa_be_a64_bref_edge_movs(tbref, air_fn, ctx)
    fmovs = xa_be_a64_bref_edge_movs(fbref, air_fn, ctx)
    tec_p = al_or(xa_be_a64_edge_has_const_p(xa_air_v_op_arg2(tbref)), lambda: pairp(tmovs))
    fec_p = al_or(xa_be_a64_edge_has_const_p(xa_air_v_op_arg2(fbref)), lambda: pairp(fmovs))
    inv_cc = xa_be_a64_invert_cc(cc)
    if ((not al_truthy(tec_p)) and (not al_truthy(fec_p))):
        if ((not (next_bid is None)) and al_num_eq(fbid, next_bid)):
            return xa_be_a64_emit(xa_be_a64_mk_cond_br(cc, zreg, tlbl), st)
        elif ((not (next_bid is None)) and al_num_eq(tbid, next_bid)):
            return xa_be_a64_emit(xa_be_a64_mk_cond_br(inv_cc, zreg, flbl), st)
        else:
            __th_1 = st
            __th_2 = xa_be_a64_emit(xa_be_a64_mk_cond_br(cc, zreg, tlbl), __th_1)
            return xa_be_a64_emit([sym("b"), flbl], __th_2)
    elif (al_truthy(tec_p) and (not al_truthy(fec_p))):
        st1 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_a64_emit_edge_copies_movs(tmovs, tbref, air_fn, ctx, __th_2)
                )(xa_be_a64_emit(xa_be_a64_mk_cond_br(inv_cc, zreg, flbl), __th_1))
        )(st)
        if ((not (next_bid is None)) and al_num_eq(tbid, next_bid)):
            return st1
        else:
            return xa_be_a64_emit([sym("b"), tlbl], st1)
    elif ((not al_truthy(tec_p)) and al_truthy(fec_p)):
        st1 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_a64_emit_edge_copies_movs(fmovs, fbref, air_fn, ctx, __th_2)
                )(xa_be_a64_emit(xa_be_a64_mk_cond_br(cc, zreg, tlbl), __th_1))
        )(st)
        if ((not (next_bid is None)) and al_num_eq(fbid, next_bid)):
            return st1
        else:
            return xa_be_a64_emit([sym("b"), flbl], st1)
    else:
        lf_r = xa_be_a64_new_lbl(".Lbrf_", st)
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
                                                xa_be_a64_emit_edge_copies_movs(fmovs, fbref, air_fn, ctx, __th_5)
                                        )(xa_be_a64_emit([sym("lbl"), lf], __th_4))
                                )(xa_be_a64_emit([sym("b"), tlbl], __th_3))
                        )(xa_be_a64_emit_edge_copies_movs(tmovs, tbref, air_fn, ctx, __th_2))
                )(xa_be_a64_emit(xa_be_a64_mk_cond_br(inv_cc, zreg, lf), __th_1))
        )(tail(lf_r))
        if ((not (next_bid is None)) and al_num_eq(fbid, next_bid)):
            return st1
        else:
            return xa_be_a64_emit([sym("b"), flbl], st1)

# Emit a flag-based conditional branch (`bcond`) with edge copies and fallthrough handling.
def xa_be_a64_emit_cc_br(cc, bid, tbref, fbref, next_bid, air_fn, ctx, st):
    return xa_be_a64_emit_cond_br_core(cc, None, bid, tbref, fbref, next_bid, air_fn, ctx, st)

# Emit a zero-test (`cbz`/`cbnz`) or bit-test (`tbz`/`tbnz`) conditional branch with edge copies.
def xa_be_a64_emit_z_br(cc, zreg, bid, tbref, fbref, next_bid, air_fn, ctx, st):
    return xa_be_a64_emit_cond_br_core(cc, zreg, bid, tbref, fbref, next_bid, air_fn, ctx, st)

# Emit the 2-branch NZCV sequence required for compound AArch64 float predicates (`ueq`, `one`) after `fcmp-d`.
def xa_be_a64_emit_fcmp2_br(pred, bid, tbref0, fbref0, next_bid, air_fn, ctx, st):
    blk_lbl_map = al_at(ctx, 6)
    bmap = al_at(ctx, 7)
    bjoin_m = al_at(ctx, 9)
    tbref = (tbref0 if (bjoin_m is None) else xa_be_a64_resolve_bref(tbref0, bjoin_m, 6))
    fbref = (fbref0 if (bjoin_m is None) else xa_be_a64_resolve_bref(fbref0, bjoin_m, 6))
    tbid = bmap.get(xa_air_v_op_arg1(tbref))
    fbid = bmap.get(xa_air_v_op_arg1(fbref))
    tlbl = xa_be_a64_block_label(blk_lbl_map, tbid)
    flbl = xa_be_a64_block_label(blk_lbl_map, fbid)
    tmovs = xa_be_a64_bref_edge_movs(tbref, air_fn, ctx)
    fmovs = xa_be_a64_bref_edge_movs(fbref, air_fn, ctx)
    tec_p = al_or(xa_be_a64_edge_has_const_p(xa_air_v_op_arg2(tbref)), lambda: pairp(tmovs))
    fec_p = al_or(xa_be_a64_edge_has_const_p(xa_air_v_op_arg2(fbref)), lambda: pairp(fmovs))
    tr_r = (xa_be_a64_new_lbl(".Lft_", st) if al_truthy(tec_p) else cons(tlbl, st))
    t_edge = head(tr_r)
    fr_r = (xa_be_a64_new_lbl(".Lff_", tail(tr_r)) if al_truthy(fec_p) else cons(flbl, tail(tr_r)))
    f_edge = head(fr_r)
    s0 = tail(fr_r)
    s1 = (
        (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                xa_be_a64_emit([sym("b"), f_edge], __th_3)
                        )(xa_be_a64_emit([sym("bcond"), "vs", t_edge], __th_2))
                )(xa_be_a64_emit([sym("bcond"), "eq", t_edge], __th_1))
        )(s0)
        if al_equal(pred, "ueq")
        else (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                xa_be_a64_emit([sym("b"), f_edge], __th_3)
                        )(xa_be_a64_emit([sym("bcond"), "gt", t_edge], __th_2))
                )(xa_be_a64_emit([sym("bcond"), "mi", t_edge], __th_1))
        )(s0)
    )
    s2 = (
        (
            lambda st1:
                (
                    st1
                    if ((not (next_bid is None)) and al_num_eq(tbid, next_bid) and (not al_truthy(fec_p)))
                    else xa_be_a64_emit([sym("b"), tlbl], st1)
                )
        )((
                lambda __th_1:
                    (
                        lambda __th_2:
                            xa_be_a64_emit_edge_copies_movs(tmovs, tbref, air_fn, ctx, __th_2)
                    )(xa_be_a64_emit([sym("lbl"), t_edge], __th_1))
            )(s1))
        if al_truthy(tec_p)
        else s1
    )
    if al_truthy(fec_p):
        st2 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_a64_emit_edge_copies_movs(fmovs, fbref, air_fn, ctx, __th_2)
                )(xa_be_a64_emit([sym("lbl"), f_edge], __th_1))
        )(s2)
        if ((not (next_bid is None)) and al_num_eq(fbid, next_bid)):
            return st2
        else:
            return xa_be_a64_emit([sym("b"), flbl], st2)
    else:
        return s2

# Count vreg uses inside a `blk-ref` or `sw-arm` argument list without worklist consing.
# local
def xa_be_a64_count_bargs(ops, m):
    if (ops is None):
        return m
    else:
        op = head(ops)
        if al_eq(xa_air_v_op_tag(op), sym("var")):
            vn = xa_air_v_op_arg1(op)
            cnt = m.get(vn)
            return xa_be_a64_count_bargs(tail(ops), map_put(m, vn, (1 if (cnt is None) else al_wrap((cnt + 1)))))
        else:
            return xa_be_a64_count_bargs(tail(ops), m)

# Direct traversal counting vreg uses across operands, block refs, and switch arms.
def xa_be_a64_count_ops_wl(wl, m):
    if (wl is None):
        return m
    else:
        op = head(wl)
        rest = tail(wl)
        tag = xa_air_v_op_tag(op)
        if al_eq(tag, sym("var")):
            vn = xa_air_v_op_arg1(op)
            cnt = m.get(vn)
            return xa_be_a64_count_ops_wl(rest, map_put(m, vn, (1 if (cnt is None) else al_wrap((cnt + 1)))))
        elif al_eq(tag, sym("blk-ref")):
            return xa_be_a64_count_ops_wl(rest, xa_be_a64_count_bargs(xa_air_v_op_arg2(op), m))
        elif al_eq(tag, sym("sw-arm")):
            return xa_be_a64_count_ops_wl(rest, xa_be_a64_count_bargs(xa_air_v_op_arg2(xa_air_v_op_arg2(op)), m))
        else:
            return xa_be_a64_count_ops_wl(rest, m)

# Accumulate vreg use counts across all instructions in a block.
def xa_be_a64_count_insts_uses(insts, i, n, m):
    if (i >= n):
        return m
    else:
        ins = xa_air_v_inst_at(insts, i)
        return xa_be_a64_count_insts_uses(insts, al_wrap((i + 1)), n, xa_be_a64_count_ops_wl(xa_air_inst_args(ins), m))

# Compute per-vreg use counts across a function to enable `tbz`/`tst`/`cbz`/compare+branch fusion.
def xa_be_a64_count_fn_uses_blks(blks, i, n, m):
    if (i >= n):
        return m
    else:
        blk = xa_air_v_blk_at(blks, i)
        insts = xa_air_blk_insts(blk)
        m1 = xa_be_a64_count_insts_uses(insts, 0, xa_air_v_ninsts(insts), m)
        tm = xa_air_blk_term(blk)
        m2 = (m1 if (tm is None) else xa_be_a64_count_ops_wl(xa_air_term_args(tm), m1))
        return xa_be_a64_count_fn_uses_blks(blks, al_wrap((i + 1)), n, m2)

# Find the bit index `k` of a power-of-two unsigned integer, or nil if not a single set bit.
def xa_be_a64_pow2_bit_loop(u, k):
    if (k >= 64):
        return None
    elif al_equal(u, 1):
        return k
    elif al_num_eq((u % 2), 1):
        return None
    else:
        return xa_be_a64_pow2_bit_loop(al_div(u, 2), al_wrap((k + 1)))

# Return the bit position `0..63` if an integer constant is a single power of two (eligible for `tbz`/`tbnz`), else nil.
def xa_be_a64_pow2_bit(val):
    if ((not numberp(val)) or f64p(val)):
        return None
    else:
        u = (val % 18446744073709551616)
        if (u <= 0):
            return None
        else:
            return xa_be_a64_pow2_bit_loop(u, 0)

# Map an AIR integer type (`i8`/`i16`/`i32`/`i64`) to its bit width for masking and bit-test fusion guards.
def xa_be_a64_type_bit_width(ty):
    s = str(ty)
    if al_equal(s, "i8"):
        return 8
    elif al_equal(s, "i16"):
        return 16
    elif al_equal(s, "i32"):
        return 32
    else:
        return 64

# Pattern-match `m = l.and x, (1<<k); c = l.eq/ne m, (0|1<<k); br c` for 3-op fusion into a single `tbz`/`tbnz`.
def xa_be_a64_bref_var_count_loop(cname, ops, acc):
    if (ops is None):
        return acc
    else:
        op = head(ops)
        return xa_be_a64_bref_var_count_loop(cname, tail(ops), (
            al_wrap((acc + 1))
            if (al_eq(xa_air_v_op_tag(op), sym("var")) and al_equal(xa_air_v_op_arg1(op), cname))
            else acc
        ))

# Check that substituting an integer constant for `cname` in edge arguments never feeds a `val`-typed block parameter.
def xa_be_a64_bref_subst_safe_loop(cname, bparams, ops):
    if ((bparams is None) or (ops is None)):
        return True
    elif (al_eq(xa_air_v_op_tag(head(ops)), sym("var")) and
        al_equal(xa_air_v_op_arg1(head(ops)), cname) and
        al_truthy(xa_air_v_type_is_p(xa_air_v_param_type(head(bparams)), "val"))):
        return None
    else:
        return xa_be_a64_bref_subst_safe_loop(cname, tail(bparams), tail(ops))

# Check whether replacing condition variable `cname` with a boolean immediate in `bref` is type-safe for its target block.
def xa_be_a64_bref_subst_safe_p(cname, bref, air_fn, bmap):
    bname = xa_air_v_op_arg1(bref)
    bargs = xa_air_v_op_arg2(bref)
    if (bargs is None):
        return True
    else:
        dst_bid = bmap.get(bname)
        dblk = xa_air_v_blk_at(xa_air_fn_blocks(air_fn), dst_bid)
        return xa_be_a64_bref_subst_safe_loop(cname, xa_air_blk_params(dblk), bargs)

# Replace every variable reference to `cname` in an edge argument list with `(imm-i imm-val)`.
def xa_be_a64_bref_subst_args(cname, imm_val, ops, acc):
    if (ops is None):
        return reverse(acc)
    else:
        op = head(ops)
        return xa_be_a64_bref_subst_args(cname, imm_val, tail(ops), cons(
            (
                [sym("imm-i"), imm_val]
                if (al_eq(xa_air_v_op_tag(op), sym("var")) and al_equal(xa_air_v_op_arg1(op), cname))
                else op
            ),
            acc
        ))

# Check whether `cname` appears anywhere in a block reference's argument list without allocating.
# local
def xa_be_a64_bref_has_var_p(cname, ops):
    if (ops is None):
        return None
    elif (al_eq(xa_air_v_op_tag(head(ops)), sym("var")) and al_equal(xa_air_v_op_arg1(head(ops)), cname)):
        return True
    else:
        return xa_be_a64_bref_has_var_p(cname, tail(ops))

# Substitute known branch condition value `imm-val` for `cname` inside a block reference's arguments.
def xa_be_a64_bref_subst(cname, imm_val, bref):
    bargs = xa_air_v_op_arg2(bref)
    if ((bargs is None) or (not al_truthy(xa_be_a64_bref_has_var_p(cname, bargs)))):
        return bref
    else:
        return [sym("blk-ref"), xa_air_v_op_arg1(bref), xa_be_a64_bref_subst_args(cname, imm_val, bargs, None)]

# Verify that condition variable `cname` is consumed only by this `br` (plus type-safe edge-arg uses that can be substituted).
def xa_be_a64_br_cond_only_in_term_p(cname, targs, use_cnt_m, air_fn, bmap, from_bjoin_p):
    uc = xa_be_a64_use_cnt_get(use_cnt_m, cname)
    tbref = nth(1, targs)
    fbref = nth(2, targs)
    nt = (
        0
        if al_truthy(from_bjoin_p)
        else xa_be_a64_bref_var_count_loop(cname, xa_air_v_op_arg2(tbref), 0)
    )
    nf = (
        0
        if al_truthy(from_bjoin_p)
        else xa_be_a64_bref_var_count_loop(cname, xa_air_v_op_arg2(fbref), 0)
    )
    ne = al_wrap((nt + nf))
    return (
        (
            (
                True
                if al_num_eq(ne, 0)
                else (
                    (
                        xa_be_a64_bref_subst_safe_p(cname, fbref, air_fn, bmap)
                        if al_truthy(xa_be_a64_bref_subst_safe_p(cname, tbref, air_fn, bmap))
                        else None
                    )
                    if (not (air_fn is None))
                    else None
                )
            )
            if al_num_eq(uc, al_wrap((1 + ne)))
            else None
        )
        if (not (uc is None))
        else None
    )

# Pattern-match `l.and x, (1 << bit)` + `l.eq`/`l.ne 0|mask` + `br` for fusion into AArch64 `tbz`/`tbnz`, or nil.
def xa_be_a64_match_tbz_br_ex(insts, ni, term, use_cnt_m, air_fn, bmap, from_bjoin_p):
    if ((ni < 2) or (term is None) or (not al_equal(xa_be_a64_op_str(xa_air_term_op(term)), "br"))):
        return None
    else:
        targs = xa_air_term_args(term)
        if ((targs is None) or (not al_eq(xa_air_v_op_tag(head(targs)), sym("var")))):
            return None
        else:
            cname = xa_air_v_op_arg1(head(targs))
            last_ins = xa_air_v_inst_at(insts, al_wrap((ni - 1)))
            lop = xa_be_a64_op_str(xa_air_inst_op(last_ins))
            ldsts = xa_air_inst_dsts(last_ins)
            if ((not (al_equal(lop, "l.eq") or al_equal(lop, "l.ne"))) or
                (not pairp(ldsts)) or
                (not (tail(ldsts) is None)) or
                (not al_equal(xa_air_v_dst_name(head(ldsts)), cname)) or
                (not al_truthy(xa_be_a64_br_cond_only_in_term_p(cname, targs, use_cnt_m, air_fn, bmap, from_bjoin_p)))):
                return None
            else:
                prev_ins = xa_air_v_inst_at(insts, al_wrap((ni - 2)))
                pop = xa_be_a64_op_str(xa_air_inst_op(prev_ins))
                pdsts = xa_air_inst_dsts(prev_ins)
                if ((not al_equal(pop, "l.and")) or (not pairp(pdsts)) or (not (tail(pdsts) is None))):
                    return None
                else:
                    mname = xa_air_v_dst_name(head(pdsts))
                    muc = xa_be_a64_use_cnt_get(use_cnt_m, mname)
                    largs = xa_air_inst_args(last_ins)
                    la0 = nth(0, largs)
                    la1 = nth(1, largs)
                    cmp_val = (xa_air_v_op_arg1(la1) if (al_eq(xa_air_v_op_tag(la0), sym("var")) and
                        al_equal(xa_air_v_op_arg1(la0), mname) and
                        al_eq(xa_air_v_op_tag(la1), sym("imm-i"))) else (xa_air_v_op_arg1(la0) if (al_eq(xa_air_v_op_tag(la1), sym("var")) and
                        al_equal(xa_air_v_op_arg1(la1), mname) and
                        al_eq(xa_air_v_op_tag(la0), sym("imm-i"))) else None))
                    if ((muc is None) or
                        (not al_num_eq(muc, 1)) or
                        (cmp_val is None) or
                        (not numberp(cmp_val)) or
                        f64p(cmp_val)):
                        return None
                    else:
                        pargs = xa_air_inst_args(prev_ins)
                        pa0 = nth(0, pargs)
                        pa1 = nth(1, pargs)
                        b0 = (
                            xa_be_a64_pow2_bit(xa_air_v_op_arg1(pa1))
                            if al_eq(xa_air_v_op_tag(pa1), sym("imm-i"))
                            else None
                        )
                        b1 = (
                            xa_be_a64_pow2_bit(xa_air_v_op_arg1(pa0))
                            if ((b0 is None) and al_eq(xa_air_v_op_tag(pa0), sym("imm-i")))
                            else None
                        )
                        bit = (b0 if (not (b0 is None)) else b1)
                        mask_val = (xa_air_v_op_arg1(pa1) if (not (b0 is None)) else (xa_air_v_op_arg1(pa0) if (not (b1 is None)) else None))
                        src_op = (pa0 if (not (b0 is None)) else pa1)
                        bw = xa_be_a64_type_bit_width(xa_air_v_dst_type(head(pdsts)))
                        if ((bit is None) or (bit >= bw)):
                            return None
                        else:
                            wmod = (lambda __xar_k: (256 if al_equal(__xar_k, 8) else (65536 if al_equal(__xar_k, 16) else (4294967296 if al_equal(__xar_k, 32) else 18446744073709551616))))(bw)
                            ucmp = (cmp_val % wmod)
                            umsk = (mask_val % wmod)
                            if al_equal(ucmp, 0):
                                return [("eq" if al_equal(lop, "l.eq") else "ne"), src_op, bit]
                            elif al_equal(ucmp, umsk):
                                return [("ne" if al_equal(lop, "l.eq") else "eq"), src_op, bit]
                            else:
                                return None

# Match a `tbz`/`tbnz`-fusible bit test and branch without edge-argument substitution context.
def xa_be_a64_match_tbz_br(insts, ni, term, use_cnt_m):
    return xa_be_a64_match_tbz_br_ex(insts, ni, term, use_cnt_m, None, None, None)

# Lower a matched single-bit mask+compare+branch directly into `tbz`/`tbnz`.
def xa_be_a64_lower_tbz_br(cc, src_op, bit, bid, term, next_bid, air_fn, ctx, st):
    targs = xa_air_term_args(term)
    cname = xa_air_v_op_arg1(head(targs))
    tbref = xa_be_a64_bref_subst(cname, 1, nth(1, targs))
    fbref = xa_be_a64_bref_subst(cname, 0, nth(2, targs))
    data_map = al_at(ctx, 1)
    loc_map = al_at(ctx, 2)
    vmap = al_at(ctx, 3)
    fr = al_at(ctx, 4)
    sg = (
        xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(src_op), loc_map, vmap, fr))
        if al_eq(xa_air_v_op_tag(src_op), sym("var"))
        else -1
    )
    treg = (sg if (sg >= 0) else 16)
    st1 = (st if (sg >= 0) else xa_be_a64_load_op_gpr(src_op, 16, loc_map, vmap, fr, None, data_map, st))
    return xa_be_a64_emit_z_br(cc, cons(treg, bit), bid, tbref, fbref, next_bid, air_fn, ctx, st1)

# Pattern-match `m = l.and x, mask; c = l.eq/ne m, 0; br c` for fusion into `tst-bm`/`tst-r` + `bcond`.
def xa_be_a64_match_tst_br_ex(insts, ni, term, use_cnt_m, ctx, air_fn, from_bjoin_p):
    if ((ni < 2) or (term is None) or (not al_equal(xa_be_a64_op_str(xa_air_term_op(term)), "br"))):
        return None
    else:
        targs = xa_air_term_args(term)
        if ((targs is None) or (not al_eq(xa_air_v_op_tag(head(targs)), sym("var")))):
            return None
        else:
            cname = xa_air_v_op_arg1(head(targs))
            last_ins = xa_air_v_inst_at(insts, al_wrap((ni - 1)))
            lop = xa_be_a64_op_str(xa_air_inst_op(last_ins))
            ldsts = xa_air_inst_dsts(last_ins)
            if ((not (al_equal(lop, "l.eq") or al_equal(lop, "l.ne"))) or
                (not pairp(ldsts)) or
                (not (tail(ldsts) is None)) or
                (not al_equal(xa_air_v_dst_name(head(ldsts)), cname)) or
                (not al_truthy(xa_be_a64_br_cond_only_in_term_p(cname, targs, use_cnt_m, air_fn, al_at(ctx, 7), from_bjoin_p)))):
                return None
            else:
                prev_ins = xa_air_v_inst_at(insts, al_wrap((ni - 2)))
                pop = xa_be_a64_op_str(xa_air_inst_op(prev_ins))
                pdsts = xa_air_inst_dsts(prev_ins)
                if ((not al_equal(pop, "l.and")) or (not pairp(pdsts)) or (not (tail(pdsts) is None))):
                    return None
                else:
                    mname = xa_air_v_dst_name(head(pdsts))
                    muc = xa_be_a64_use_cnt_get(use_cnt_m, mname)
                    largs = xa_air_inst_args(last_ins)
                    la0 = nth(0, largs)
                    la1 = nth(1, largs)
                    z_p = (
                        (
                            al_eq(xa_air_v_op_tag(la0), sym("var")) and
                            (
                                al_equal(xa_air_v_op_arg1(la0), mname) and
                                (al_eq(xa_air_v_op_tag(la1), sym("imm-i")) and al_equal(xa_air_v_op_arg1(la1), 0))
                            )
                        ) or
                        (
                            al_eq(xa_air_v_op_tag(la1), sym("var")) and
                            (
                                al_equal(xa_air_v_op_arg1(la1), mname) and
                                (al_eq(xa_air_v_op_tag(la0), sym("imm-i")) and al_equal(xa_air_v_op_arg1(la0), 0))
                            )
                        )
                    )
                    if ((muc is None) or (not al_num_eq(muc, 1)) or (not al_truthy(z_p))):
                        return None
                    else:
                        pargs = xa_air_inst_args(prev_ins)
                        pa0 = nth(0, pargs)
                        pa1 = nth(1, pargs)
                        cc = ("eq" if al_equal(lop, "l.eq") else "ne")
                        bw = xa_be_a64_type_bit_width(xa_air_v_dst_type(head(pdsts)))
                        wmod = (lambda __xar_k: (256 if al_equal(__xar_k, 8) else (65536 if al_equal(__xar_k, 16) else (4294967296 if al_equal(__xar_k, 32) else 18446744073709551616))))(bw)
                        i1_p = (
                            al_eq(xa_air_v_op_tag(pa1), sym("imm-i")) and
                            (numberp(xa_air_v_op_arg1(pa1)) and al_bool((not f64p(xa_air_v_op_arg1(pa1)))))
                        )
                        i0_p = (
                            al_bool((not al_truthy(i1_p))) and
                            (
                                al_eq(xa_air_v_op_tag(pa0), sym("imm-i")) and
                                (numberp(xa_air_v_op_arg1(pa0)) and al_bool((not f64p(xa_air_v_op_arg1(pa0)))))
                            )
                        )
                        src_op = (pa0 if al_truthy(i1_p) else (pa1 if al_truthy(i0_p) else None))
                        raw_mask = (xa_air_v_op_arg1(pa1) if al_truthy(i1_p) else (xa_air_v_op_arg1(pa0) if al_truthy(i0_p) else None))
                        umsk = (None if (raw_mask is None) else (raw_mask % wmod))
                        bm = (None if ((umsk is None) or al_equal(umsk, 0)) else xa_be_a64_encode_bitmask(umsk))
                        if (not (bm is None)):
                            return [sym("bm"), cc, src_op, bm]
                        elif al_num_eq(bw, 64):
                            loc_map = al_at(ctx, 2)
                            vmap = al_at(ctx, 3)
                            fr = al_at(ctx, 4)
                            g0 = (
                                xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(pa0), loc_map, vmap, fr))
                                if al_eq(xa_air_v_op_tag(pa0), sym("var"))
                                else -1
                            )
                            g1 = (
                                xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(pa1), loc_map, vmap, fr))
                                if al_eq(xa_air_v_op_tag(pa1), sym("var"))
                                else -1
                            )
                            if ((g0 >= 0) or (g1 >= 0) or al_truthy(i0_p) or al_truthy(i1_p)):
                                return [sym("rr"), cc, pa0, pa1, g0, g1]
                            else:
                                return None
                        else:
                            return None

# Match a `tst-bm`/`tst-r`-fusible mask test and branch without edge-argument substitution context.
def xa_be_a64_match_tst_br(insts, ni, term, use_cnt_m, ctx):
    return xa_be_a64_match_tst_br_ex(insts, ni, term, use_cnt_m, ctx, None, None)

# Lower a matched bitmask-test+branch into `tst-bm`/`tst-bm0`/`tst-r` followed by conditional branch.
def xa_be_a64_lower_tst_br(m, bid, term, next_bid, air_fn, ctx, st):
    kind = nth(0, m)
    cc = nth(1, m)
    targs = xa_air_term_args(term)
    cname = xa_air_v_op_arg1(head(targs))
    tbref = xa_be_a64_bref_subst(cname, 1, nth(1, targs))
    fbref = xa_be_a64_bref_subst(cname, 0, nth(2, targs))
    data_map = al_at(ctx, 1)
    loc_map = al_at(ctx, 2)
    vmap = al_at(ctx, 3)
    fr = al_at(ctx, 4)
    if al_eq(kind, sym("bm")):
        src_op = nth(2, m)
        bm = nth(3, m)
        sg = (
            xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(src_op), loc_map, vmap, fr))
            if al_eq(xa_air_v_op_tag(src_op), sym("var"))
            else -1
        )
        r0 = (sg if (sg >= 0) else 16)
        st1 = (st if (sg >= 0) else xa_be_a64_load_op_gpr(src_op, 16, loc_map, vmap, fr, None, data_map, st))
        top = (sym("tst-bm") if al_num_eq(nth(0, bm), 1) else sym("tst-bm0"))
        st2 = xa_be_a64_emit([top, r0, nth(1, bm), nth(2, bm)], st1)
        return xa_be_a64_emit_cc_br(cc, bid, tbref, fbref, next_bid, air_fn, ctx, st2)
    else:
        pa0 = nth(2, m)
        pa1 = nth(3, m)
        g0 = nth(4, m)
        g1 = nth(5, m)
        if (g0 >= 0):
            r1 = (g1 if (g1 >= 0) else 17)
            __th_1 = (st if (g1 >= 0) else xa_be_a64_load_op_gpr(pa1, 17, loc_map, vmap, fr, None, data_map, st))
            __th_2 = xa_be_a64_emit([sym("tst-r"), g0, r1], __th_1)
            return xa_be_a64_emit_cc_br(cc, bid, tbref, fbref, next_bid, air_fn, ctx, __th_2)
        elif (g1 >= 0):
            __th_1 = st
            __th_2 = xa_be_a64_load_op_gpr(pa0, 16, loc_map, vmap, fr, None, data_map, __th_1)
            __th_3 = xa_be_a64_emit([sym("tst-r"), 16, g1], __th_2)
            return xa_be_a64_emit_cc_br(cc, bid, tbref, fbref, next_bid, air_fn, ctx, __th_3)
        elif al_eq(xa_air_v_op_tag(pa1), sym("imm-i")):
            __th_1 = st
            __th_2 = xa_be_a64_load_op_gpr(pa0, 16, loc_map, vmap, fr, None, data_map, __th_1)
            __th_3 = xa_be_a64_load_op_gpr(pa1, 17, loc_map, vmap, fr, None, data_map, __th_2)
            __th_4 = xa_be_a64_emit([sym("tst-r"), 16, 17], __th_3)
            return xa_be_a64_emit_cc_br(cc, bid, tbref, fbref, next_bid, air_fn, ctx, __th_4)
        else:
            __th_1 = st
            __th_2 = xa_be_a64_load_op_gpr(pa1, 16, loc_map, vmap, fr, None, data_map, __th_1)
            __th_3 = xa_be_a64_load_op_gpr(pa0, 17, loc_map, vmap, fr, None, data_map, __th_2)
            __th_4 = xa_be_a64_emit([sym("tst-r"), 16, 17], __th_3)
            return xa_be_a64_emit_cc_br(cc, bid, tbref, fbref, next_bid, air_fn, ctx, __th_4)

# Check if a block's `br` consumes a single-use flag from the immediately preceding cmp/fcmp/ovf instruction.
def xa_be_a64_fusible_br_p_ex(insts, ni, term, use_cnt_m, air_fn, bmap, from_bjoin_p):
    if ((ni <= 0) or (term is None) or (not al_equal(xa_be_a64_op_str(xa_air_term_op(term)), "br"))):
        return None
    else:
        targs = xa_air_term_args(term)
        if ((targs is None) or (not al_eq(xa_air_v_op_tag(head(targs)), sym("var")))):
            return None
        else:
            cname = xa_air_v_op_arg1(head(targs))
            last_ins = xa_air_v_inst_at(insts, al_wrap((ni - 1)))
            lop = xa_be_a64_op_str(xa_air_inst_op(last_ins))
            ldsts = xa_air_inst_dsts(last_ins)
            if (al_truthy(xa_be_a64_cmp_op_p(lop)) or al_equal(lop, "l.fcmp")):
                return (
                    (
                        (
                            xa_be_a64_br_cond_only_in_term_p(cname, targs, use_cnt_m, air_fn, bmap, from_bjoin_p)
                            if al_equal(xa_air_v_dst_name(head(ldsts)), cname)
                            else None
                        )
                        if (tail(ldsts) is None)
                        else None
                    )
                    if pairp(ldsts)
                    else None
                )
            elif (al_equal(lop, "l.add.ovf") or
                al_equal(lop, "l.sub.ovf") or
                al_equal(lop, "l.mul.ovf") or
                al_equal(lop, "l.add.c") or
                al_equal(lop, "l.sub.c")):
                return (
                    (
                        (
                            xa_be_a64_br_cond_only_in_term_p(cname, targs, use_cnt_m, air_fn, bmap, from_bjoin_p)
                            if al_equal(xa_air_v_dst_name(nth(1, ldsts)), cname)
                            else None
                        )
                        if pairp(tail(ldsts))
                        else None
                    )
                    if pairp(ldsts)
                    else None
                )
            else:
                return None

# Check whether a block's `br` is fusible with the preceding compare/ovf instruction without edge-arg substitution.
def xa_be_a64_fusible_br_p(insts, ni, term, use_cnt_m):
    return xa_be_a64_fusible_br_p_ex(insts, ni, term, use_cnt_m, None, None, None)

# Return the non-zero operand when a comparison tests against immediate 0 (eligible for `cbz`/`cbnz` fusion).
def xa_be_a64_cmp_zero_arg(op_a, op_b):
    if (al_eq(xa_air_v_op_tag(op_b), sym("imm-i")) and al_equal(xa_air_v_op_arg1(op_b), 0)):
        return op_a
    elif (al_eq(xa_air_v_op_tag(op_a), sym("imm-i")) and al_equal(xa_air_v_op_arg1(op_a), 0)):
        return op_b
    else:
        return None

# Match 3-op `s = l.shl/l.shr/l.sar x, k; c = l.<cmp> y, s (or s, y); br c` for 1-insn shifted `cmp-r-<sh>` + `bcond`.
def xa_be_a64_match_shift_cmp_br_ex(insts, ni, term, use_cnt_m, ctx, air_fn, from_bjoin_p):
    if ((ni < 2) or (term is None) or (not al_equal(xa_be_a64_op_str(xa_air_term_op(term)), "br"))):
        return None
    else:
        targs = xa_air_term_args(term)
        if ((targs is None) or (not al_eq(xa_air_v_op_tag(head(targs)), sym("var")))):
            return None
        else:
            cname = xa_air_v_op_arg1(head(targs))
            last_ins = xa_air_v_inst_at(insts, al_wrap((ni - 1)))
            lop = xa_be_a64_op_str(xa_air_inst_op(last_ins))
            ldsts = xa_air_inst_dsts(last_ins)
            if ((not al_truthy(xa_be_a64_cmp_op_p(lop))) or
                (not pairp(ldsts)) or
                (not (tail(ldsts) is None)) or
                (not al_equal(xa_air_v_dst_name(head(ldsts)), cname)) or
                (not al_truthy(xa_be_a64_br_cond_only_in_term_p(cname, targs, use_cnt_m, air_fn, al_at(ctx, 7), from_bjoin_p)))):
                return None
            else:
                prev_ins = xa_air_v_inst_at(insts, al_wrap((ni - 2)))
                pop = xa_be_a64_op_str(xa_air_inst_op(prev_ins))
                pdsts = xa_air_inst_dsts(prev_ins)
                if ((not (al_equal(pop, "l.shl") or al_equal(pop, "l.shr") or al_equal(pop, "l.sar"))) or
                    (not pairp(pdsts)) or
                    (not (tail(pdsts) is None)) or
                    (not al_truthy(xa_be_a64_ty64_p(xa_air_v_dst_type(head(pdsts)))))):
                    return None
                else:
                    sname = xa_air_v_dst_name(head(pdsts))
                    suc = xa_be_a64_use_cnt_get(use_cnt_m, sname)
                    pargs = xa_air_inst_args(prev_ins)
                    sh_op = nth(1, pargs)
                    if ((suc is None) or
                        (not al_num_eq(suc, 1)) or
                        (not al_eq(xa_air_v_op_tag(sh_op), sym("imm-i"))) or
                        (not numberp(xa_air_v_op_arg1(sh_op))) or
                        f64p(xa_air_v_op_arg1(sh_op))):
                        return None
                    else:
                        cnt = (xa_air_v_op_arg1(sh_op) % 64)
                        largs = xa_air_inst_args(last_ins)
                        la0 = nth(0, largs)
                        la1 = nth(1, largs)
                        rhs_m = (al_eq(xa_air_v_op_tag(la1), sym("var")) and al_equal(xa_air_v_op_arg1(la1), sname))
                        lhs_m = (
                            al_bool((not al_truthy(rhs_m))) and
                            (al_eq(xa_air_v_op_tag(la0), sym("var")) and al_equal(xa_air_v_op_arg1(la0), sname))
                        )
                        if (al_num_eq(cnt, 0) or (not (al_truthy(rhs_m) or al_truthy(lhs_m)))):
                            return None
                        else:
                            other_op = (la0 if al_truthy(rhs_m) else la1)
                            src_op = nth(0, pargs)
                            cc0 = xa_be_a64_cmp_op_cc(lop)
                            cc = (xa_be_a64_swap_cc(cc0) if al_truthy(lhs_m) else cc0)
                            if ((cc is None) or (not al_eq(xa_air_v_op_tag(other_op), sym("var")))):
                                return None
                            else:
                                loc_map = al_at(ctx, 2)
                                vmap = al_at(ctx, 3)
                                fr = al_at(ctx, 4)
                                og = xa_be_a64_op_gpr_reg(other_op, loc_map, vmap, fr)
                                sg = xa_be_a64_op_gpr_reg(src_op, loc_map, vmap, fr)
                                if ((og < 0) and (sg < 0)):
                                    return None
                                else:
                                    cop = (sym("cmp-r-lsl") if al_equal(pop, "l.shl") else (sym("cmp-r-lsr") if al_equal(pop, "l.shr") else sym("cmp-r-asr")))
                                    return [cop, cc, other_op, og, src_op, sg, cnt]

# Lower a matched shift + compare + branch into one shifted `cmp-r-lsl`/`lsr`/`asr` followed by `bcond`.
def xa_be_a64_lower_shift_cmp_br(m, bid, term, next_bid, air_fn, ctx, st):
    cop = nth(0, m)
    cc = nth(1, m)
    other_op = nth(2, m)
    og = nth(3, m)
    src_op = nth(4, m)
    sg = nth(5, m)
    cnt = nth(6, m)
    targs = xa_air_term_args(term)
    cname = xa_air_v_op_arg1(head(targs))
    tbref = xa_be_a64_bref_subst(cname, 1, nth(1, targs))
    fbref = xa_be_a64_bref_subst(cname, 0, nth(2, targs))
    data_map = al_at(ctx, 1)
    loc_map = al_at(ctx, 2)
    vmap = al_at(ctx, 3)
    fr = al_at(ctx, 4)
    rn = (og if (og >= 0) else 16)
    rm = (sg if (sg >= 0) else 16)
    __th_1 = (xa_be_a64_load_op_gpr(other_op, 16, loc_map, vmap, fr, None, data_map, st) if (og < 0) else (xa_be_a64_load_op_gpr(src_op, 16, loc_map, vmap, fr, None, data_map, st) if (sg < 0) else st))
    __th_2 = xa_be_a64_emit([cop, rn, rm, cnt], __th_1)
    return xa_be_a64_emit_cc_br(cc, bid, tbref, fbref, next_bid, air_fn, ctx, __th_2)

# Lower a fused compare/fcmp/ovf + `br` pair using `cbz`/`cbnz`, sign-bit `tbz`/`tbnz #63`, or direct NZCV `bcond` without `cset`.
def xa_be_a64_lower_fused_br(bid, last_ins, term, next_bid, air_fn, ctx, st):
    lop = xa_be_a64_op_str(xa_air_inst_op(last_ins))
    largs = xa_air_inst_args(last_ins)
    ldsts = xa_air_inst_dsts(last_ins)
    targs = xa_air_term_args(term)
    cname = xa_air_v_op_arg1(head(targs))
    tbref = xa_be_a64_bref_subst(cname, 1, nth(1, targs))
    fbref = xa_be_a64_bref_subst(cname, 0, nth(2, targs))
    data_map = al_at(ctx, 1)
    loc_map = al_at(ctx, 2)
    vmap = al_at(ctx, 3)
    fr = al_at(ctx, 4)
    valtbl = xa_air_fn_valtbl(air_fn)
    if al_truthy(xa_be_a64_cmp_op_p(lop)):
        la0 = nth(0, largs)
        la1 = nth(1, largs)
        zarg = ((
            lambda za:
                (None if (za is None) else cons(xa_be_a64_cmp_op_cc(lop), za))
        )(xa_be_a64_cmp_zero_arg(la0, la1)) if (al_equal(lop, "l.eq") or al_equal(lop, "l.ne")) else (cons("eq", la0) if (al_equal(lop, "l.ule") and
            al_eq(xa_air_v_op_tag(la1), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(la1), 0)) else (cons("ne", la0) if (al_equal(lop, "l.ugt") and
            al_eq(xa_air_v_op_tag(la1), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(la1), 0)) else (cons("eq", la1) if (al_equal(lop, "l.uge") and
            al_eq(xa_air_v_op_tag(la0), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(la0), 0)) else (cons("ne", la1) if (al_equal(lop, "l.ult") and
            al_eq(xa_air_v_op_tag(la0), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(la0), 0)) else None)))))
        sinfo = (None if (not (zarg is None)) else (cons(("ne" if al_equal(lop, "l.lt") else "eq"), la0) if ((al_equal(lop, "l.lt") or al_equal(lop, "l.ge")) and
            al_eq(xa_air_v_op_tag(la1), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(la1), 0)) else (cons(("ne" if al_equal(lop, "l.gt") else "eq"), la1) if ((al_equal(lop, "l.gt") or al_equal(lop, "l.le")) and
            al_eq(xa_air_v_op_tag(la0), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(la0), 0)) else None)))
        uinfo = (None if ((not (zarg is None)) or (not (sinfo is None))) else ((
            lambda k:
                ([("ne" if al_equal(lop, "l.ugt") else "eq"), la0, 32] if al_equal(k, 4294967295) else ([("ne" if al_equal(lop, "l.ugt") else "eq"), la0, 16] if al_equal(k, 65535) else ([("ne" if al_equal(lop, "l.ugt") else "eq"), la0, 8] if al_equal(k, 255) else None)))
        )(xa_air_v_op_arg1(la1)) if ((al_equal(lop, "l.ugt") or al_equal(lop, "l.ule")) and
            al_eq(xa_air_v_op_tag(la1), sym("imm-i")) and
            al_equal(str(xa_air_v_op_type(la0, valtbl)), "i64")) else ((
            lambda k:
                ([("ne" if al_equal(lop, "l.ult") else "eq"), la1, 32] if al_equal(k, 4294967295) else ([("ne" if al_equal(lop, "l.ult") else "eq"), la1, 16] if al_equal(k, 65535) else ([("ne" if al_equal(lop, "l.ult") else "eq"), la1, 8] if al_equal(k, 255) else None)))
        )(xa_air_v_op_arg1(la0)) if ((al_equal(lop, "l.ult") or al_equal(lop, "l.uge")) and
            al_eq(xa_air_v_op_tag(la0), sym("imm-i")) and
            al_equal(str(xa_air_v_op_type(la1, valtbl)), "i64")) else None)))
        if (not (zarg is None)):
            zcc = head(zarg)
            zop = tail(zarg)
            zg = (
                xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(zop), loc_map, vmap, fr))
                if al_eq(xa_air_v_op_tag(zop), sym("var"))
                else -1
            )
            zreg = (zg if (zg >= 0) else 16)
            st1 = (st if (zg >= 0) else xa_be_a64_load_op_gpr(zop, 16, loc_map, vmap, fr, None, data_map, st))
            return xa_be_a64_emit_z_br(zcc, zreg, bid, tbref, fbref, next_bid, air_fn, ctx, st1)
        elif (not (sinfo is None)):
            sarg = tail(sinfo)
            sg = (
                xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(sarg), loc_map, vmap, fr))
                if al_eq(xa_air_v_op_tag(sarg), sym("var"))
                else -1
            )
            sreg = (sg if (sg >= 0) else 16)
            st1 = (st if (sg >= 0) else xa_be_a64_load_op_gpr(sarg, 16, loc_map, vmap, fr, None, data_map, st))
            return xa_be_a64_emit_z_br(head(sinfo), cons(sreg, 63), bid, tbref, fbref, next_bid, air_fn, ctx, st1)
        elif (not (uinfo is None)):
            ucc = nth(0, uinfo)
            uop = nth(1, uinfo)
            ush = nth(2, uinfo)
            ug = (
                xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(uop), loc_map, vmap, fr))
                if al_eq(xa_air_v_op_tag(uop), sym("var"))
                else -1
            )
            ureg = (ug if (ug >= 0) else 16)
            st1 = (
                lambda __th_1:
                    xa_be_a64_emit([sym("ubfm"), 16, ureg, ush, 63], __th_1)
            )((st if (ug >= 0) else xa_be_a64_load_op_gpr(uop, 16, loc_map, vmap, fr, None, data_map, st)))
            return xa_be_a64_emit_z_br(ucc, 16, bid, tbref, fbref, next_bid, air_fn, ctx, st1)
        else:
            cres = xa_be_a64_emit_cmp_flags_cc(
                xa_be_a64_cmp_op_cc(lop),
                None,
                la0,
                la1,
                loc_map,
                vmap,
                fr,
                data_map,
                st
            )
            return xa_be_a64_emit_cc_br(head(cres), bid, tbref, fbref, next_bid, air_fn, ctx, tail(cres))
    elif al_equal(lop, "l.fcmp"):
        fres = xa_be_a64_emit_fcmp_flags(largs, valtbl, loc_map, vmap, fr, data_map, st)
        pred = head(fres)
        st1 = tail(fres)
        cc1 = xa_be_a64_fcmp_single_cc(pred)
        if (not (cc1 is None)):
            return xa_be_a64_emit_cc_br(cc1, bid, tbref, fbref, next_bid, air_fn, ctx, st1)
        else:
            return xa_be_a64_emit_fcmp2_br(pred, bid, tbref, fbref, next_bid, air_fn, ctx, st1)
    else:
        d0_xloc = xa_be_a64_vreg_loc(xa_air_v_dst_name(head(ldsts)), loc_map, vmap, fr)
        kind = (sym("add-ovf") if al_equal(lop, "l.add.ovf") else (sym("sub-ovf") if al_equal(lop, "l.sub.ovf") else (sym("add-c") if al_equal(lop, "l.add.c") else (sym("sub-c") if al_equal(lop, "l.sub.c") else sym("mul-ovf")))))
        res = xa_be_a64_emit_alu_ovf_core(
            kind,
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
        if al_equal(head(res), "never"):
            return xa_be_a64_emit_jump_to_bref(bid, fbref, next_bid, air_fn, ctx, tail(res))
        else:
            return xa_be_a64_emit_cc_br(head(res), bid, tbref, fbref, next_bid, air_fn, ctx, tail(res))

# Emit an inline trap call on AArch64, setting up an x29/x30 frame first when the enclosing function is frameless.
def xa_be_a64_emit_trap_call(lbl, fr, st):
    st1 = (
        (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_a64_emit([sym("mov-rr"), 29, 31], __th_2)
                )(xa_be_a64_emit([sym("stp-pre"), 29, 30, 31, -2], __th_1))
        )(st)
        if al_truthy(xa_be_a64_fr_frameless_p(fr))
        else st
    )
    __th_1 = st1
    __th_2 = xa_be_a64_emit([sym("bl"), lbl], __th_1)
    return xa_be_a64_emit([sym("brk"), 0], __th_2)

# Emit a cold-path AArch64 trap call with a minimal frame when frameless so backtraces include the trapping leaf.
def xa_be_a64_emit_trap_call_cold(lbl, fr, st):
    st1 = (
        (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_a64_emit_cold([sym("mov-rr"), 29, 31], __th_2)
                )(xa_be_a64_emit_cold([sym("stp-pre"), 29, 30, 31, -2], __th_1))
        )(st)
        if al_truthy(xa_be_a64_fr_frameless_p(fr))
        else st
    )
    __th_1 = st1
    __th_2 = xa_be_a64_emit_cold([sym("bl"), lbl], __th_1)
    return xa_be_a64_emit_cold([sym("brk"), 0], __th_2)

# Map an AIR trap kind (`type`, `bounds`, `div0`, `arity`, `overflow`, `cap`, `stack`, `fuel`, `oom`, etc.) to its runtime label.
def xa_be_a64_trap_label(kind):
    if al_equal(kind, "type"):
        return "rt_err_type"
    elif al_equal(kind, "pair"):
        return "rt_err_pair"
    elif al_equal(kind, "int"):
        return "rt_err_not_num"
    elif al_equal(kind, "i64"):
        return "rt_err_i64_val"
    elif al_equal(kind, "bounds"):
        return "rt_prim_oob"
    elif al_equal(kind, "div0"):
        return "rt_div_zero"
    elif al_equal(kind, "arity"):
        return "rt_err_arity"
    elif al_equal(kind, "overflow"):
        return "rt_err_i64raw_ovf"
    elif al_equal(kind, "cap"):
        return "rt_sb_cap_err"
    elif al_equal(kind, "stack"):
        return "rt_sb_stack_err"
    elif al_equal(kind, "fuel"):
        return "rt_sandbox_fuel_err"
    elif al_equal(kind, "oom"):
        return "rt_gc_oom"
    else:
        return "rt_err_type"

# Lower all AIR block terminators (`jump`, `br` via `cbz`/`cbnz`, `switch`, `ret`, `tailcall/*`,
# `h.catch-ret` with arena unwind, `trap`, and `unreachable`).
def xa_be_a64_lower_term(bid, term, next_bid, air_fn, ctx, st):
    if (term is None):
        return st
    else:
        opstr = xa_be_a64_op_str(xa_air_term_op(term))
        args = xa_air_term_args(term)
        fn_lbl_map = al_at(ctx, 0)
        data_map = al_at(ctx, 1)
        loc_map = al_at(ctx, 2)
        vmap = al_at(ctx, 3)
        fr = al_at(ctx, 4)
        valtbl = xa_air_fn_valtbl(air_fn)
        if al_equal(opstr, "jump"):
            return xa_be_a64_emit_jump_to_bref(bid, head(args), next_bid, air_fn, ctx, st)
        elif al_equal(opstr, "br"):
            op_c = nth(0, args)
            tbref = nth(1, args)
            fbref = nth(2, args)
            cg = (
                xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_c), loc_map, vmap, fr))
                if al_eq(xa_air_v_op_tag(op_c), sym("var"))
                else -1
            )
            zreg = (cg if (cg >= 0) else 16)
            st_tst = (st if (cg >= 0) else xa_be_a64_load_op_gpr(op_c, 16, loc_map, vmap, fr, None, data_map, st))
            return xa_be_a64_emit_z_br("ne", zreg, bid, tbref, fbref, next_bid, air_fn, ctx, st_tst)
        elif al_equal(opstr, "ret"):
            return xa_be_a64_emit_ret(bid, args, air_fn, ctx, st)
        elif (al_equal(opstr, "tailcall") or al_equal(opstr, "tailcall.u")):
            cname = xa_air_v_callee_name(args)
            flbl = xa_be_a64_fn_lbl(cname, fn_lbl_map)
            tg = xa_be_a64_retguard_code(xa_air_term_attrs(term))
            lay = xa_air_int_call_layout(term, xa_air_ra_target_a64())
            st0 = (
                xa_be_a64_emit_fixed_args_setup(tail(args), None, valtbl, loc_map, vmap, fr, data_map, st)
                if (lay is None)
                else xa_be_a64_emit_abi_args_setup(lay, tail(args), None, valtbl, loc_map, vmap, fr, data_map, True, st)
            )
            st1 = (
                lambda __th_1:
                    (lambda __th_2: xa_be_a64_emit_epilogue(fr, __th_2))(xa_be_a64_emit_prof_exit(fr, __th_1))
            )(st0)
            if (tg is None):
                return xa_be_a64_emit([sym("b"), flbl], st1)
            else:
                __th_1 = st1
                __th_2 = xa_be_a64_emit([sym("adr-lbl"), 10, flbl], __th_1)
                __th_3 = xa_be_a64_emit([sym("movz"), 11, tg, 0], __th_2)
                return xa_be_a64_emit([sym("b"), "rt_tail_guard"], __th_3)
        elif al_equal(opstr, "switch"):
            jinfo = xa_be_a64_switch_jtbl_info_fn(air_fn, args, valtbl)
            if (not (jinfo is None)):
                return xa_be_a64_emit_switch_jtbl(bid, jinfo, next_bid, air_fn, ctx, st)
            else:
                op_scrut = head(args)
                sty = xa_air_v_op_type(op_scrut, valtbl)
                scrut_val_p = xa_air_v_type_is_p(sty, "val")
                rev_rest = reverse(tail(args))
                def_bref = head(rev_rest)
                arms = reverse(tail(rev_rest))
                return xa_be_a64_emit_switch_arms(bid, op_scrut, scrut_val_p, arms, def_bref, next_bid, air_fn, ctx, st)
        elif al_equal(opstr, "tailcall.clo"):
            return xa_be_a64_emit_tailcall_clo(args, xa_air_term_attrs(term), air_fn, ctx, st)
        elif al_equal(opstr, "tailcall.rt"):
            rt_name = xa_air_v_callee_name(args)
            cargs = tail(args)
            var_p = xa_be_a64_rt_variadic_p(rt_name)
            tg = xa_be_a64_retguard_code(xa_air_term_attrs(term))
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
                                                                xa_be_a64_scrub_stage_slots(argc, fr, __th_6)
                                                        )(xa_be_a64_emit([sym("bl"), rt_name], __th_5))
                                                )(xa_be_a64_emit([sym("str-x"), 31, 28, 224], __th_4))
                                        )(xa_be_a64_emit_argv_ptr(1, argc, fr, __th_3))
                                )(xa_be_a64_emit_imm64(0, argc, __th_2))
                        )(xa_be_a64_stage_argv_loop(cargs, 0, argc, fr, loc_map, vmap, data_map, __th_1))
                )(st)
                if (tg is None):
                    return xa_be_a64_emit_mv_fwd_epilogue(fr, st1)
                else:
                    __th_1 = st1
                    __th_2 = xa_be_a64_emit([sym("movz"), 11, tg, 0], __th_1)
                    __th_3 = xa_be_a64_emit([sym("bl"), "rt_tail_guard_chk"], __th_2)
                    __th_4 = xa_be_a64_emit_prof_exit(fr, __th_3)
                    __th_5 = xa_be_a64_emit_epilogue(fr, __th_4)
                    return xa_be_a64_emit([sym("ret")], __th_5)
            else:
                st1 = (
                    lambda __th_1:
                        (
                            lambda __th_2:
                                (lambda __th_3: xa_be_a64_emit_epilogue(fr, __th_3))(xa_be_a64_emit_prof_exit(fr, __th_2))
                        )(xa_be_a64_emit_fixed_args_setup(cargs, None, valtbl, loc_map, vmap, fr, data_map, __th_1))
                )(st)
                if (tg is None):
                    return xa_be_a64_emit([sym("b"), rt_name], st1)
                else:
                    __th_1 = st1
                    __th_2 = xa_be_a64_emit([sym("adr-lbl"), 10, rt_name], __th_1)
                    __th_3 = xa_be_a64_emit([sym("movz"), 11, tg, 0], __th_2)
                    return xa_be_a64_emit([sym("b"), "rt_tail_guard"], __th_3)
        else:
            return xa_be_a64_lower_term_g2(st, opstr, args, data_map, loc_map, vmap, fr)

# Dispatch group 2 of `xa-be-a64-lower-term` covering the `(equal opstr "h.catch-ret")` through `(equal opstr "unreachable")` arms, split out to
# respect the function size cap; it also holds the original fallback.
# local
def xa_be_a64_lower_term_g2(st, opstr, args, data_map, loc_map, vmap, fr):
    if al_equal(opstr, "h.catch-ret"):
        m = xa_list_len(args)
        if al_num_eq(m, 0):
            __th_1 = st
            __th_2 = xa_be_a64_emit([sym("str-x"), 31, 28, 224], __th_1)
            __th_3 = xa_be_a64_emit([sym("movz"), 0, 7, 0], __th_2)
            return xa_be_a64_emit([sym("b"), "rt_unwind_return"], __th_3)
        elif al_num_eq(m, 1):
            __th_1 = st
            __th_2 = xa_be_a64_emit([sym("str-x"), 31, 28, 224], __th_1)
            __th_3 = xa_be_a64_load_op_gpr(head(args), 0, loc_map, vmap, fr, True, data_map, __th_2)
            return xa_be_a64_emit([sym("b"), "rt_unwind_return"], __th_3)
        else:
            lnoa_r = xa_be_a64_new_lbl(".Lcrna_", st)
            lnoa = head(lnoa_r)
            st1 = xa_be_a64_store_mv_extra(args, 0, True, loc_map, vmap, fr, data_map, tail(lnoa_r))
            tret = ["x0", "x1", "x2", "x3", "x4", "x5", "x6", "x7"]
            mv_pairs = xa_be_a64_mv_reg_pairs_typed(args, tret, True, loc_map, vmap, None, None)
            movs = (None if (head(mv_pairs) is None) else xa_air_ra_resolve_parcopy(head(mv_pairs), "x16"))
            __th_1 = (
                raise_err(("A64 catch-ret parcopy err: " + nth(1, movs)))
                if (pairp(movs) and al_eq(head(movs), sym("err")))
                else xa_be_a64_emit_parcopy_movs(movs, fr, st1)
            )
            __th_2 = xa_be_a64_load_imm_typed_args(tail(mv_pairs), loc_map, vmap, fr, data_map, __th_1)
            __th_3 = xa_be_a64_emit([sym("ldr-x"), 9, 28, 208], __th_2)
            __th_4 = xa_be_a64_emit([sym("cbz"), 9, "rt_unwind_return"], __th_3)
            __th_5 = xa_be_a64_emit_load_off(sym("x"), 16, 28, 65496, 17, __th_4)
            __th_6 = xa_be_a64_emit([sym("cbz"), 16, lnoa], __th_5)
            __th_7 = xa_be_a64_emit([sym("stp-pre"), 0, 1, 31, -2], __th_6)
            __th_8 = xa_be_a64_emit([sym("stp-pre"), 2, 3, 31, -2], __th_7)
            __th_9 = xa_be_a64_emit([sym("stp-pre"), 4, 5, 31, -2], __th_8)
            __th_10 = xa_be_a64_emit([sym("stp-pre"), 6, 7, 31, -2], __th_9)
            __th_11 = xa_be_a64_emit([sym("stp-pre"), 9, 30, 31, -2], __th_10)
            __th_12 = xa_be_a64_emit([sym("ldr-x"), 0, 9, 8], __th_11)
            __th_13 = xa_be_a64_emit([sym("mov-rr"), 1, 9], __th_12)
            __th_14 = xa_be_a64_emit([sym("bl"), "rt_arena_unwind_to"], __th_13)
            __th_15 = xa_be_a64_emit([sym("ldp-post"), 9, 30, 31, 2], __th_14)
            __th_16 = xa_be_a64_emit([sym("ldp-post"), 6, 7, 31, 2], __th_15)
            __th_17 = xa_be_a64_emit([sym("ldp-post"), 4, 5, 31, 2], __th_16)
            __th_18 = xa_be_a64_emit([sym("ldp-post"), 2, 3, 31, 2], __th_17)
            __th_19 = xa_be_a64_emit([sym("ldp-post"), 0, 1, 31, 2], __th_18)
            __th_20 = xa_be_a64_emit([sym("lbl"), lnoa], __th_19)
            __th_21 = xa_be_a64_emit_imm64(16, m, __th_20)
            __th_22 = xa_be_a64_emit([sym("str-x"), 16, 28, 216], __th_21)
            __th_23 = xa_be_a64_emit([sym("ldr-x"), 16, 9, 8], __th_22)
            __th_24 = xa_be_a64_emit([sym("str-x"), 16, 28, 224], __th_23)
            __th_25 = xa_be_a64_emit([sym("ldr-x"), 16, 9, 0], __th_24)
            __th_26 = xa_be_a64_emit([sym("str-x"), 16, 28, 208], __th_25)
            __th_27 = xa_be_a64_emit([sym("ldr-x"), 29, 9, 8], __th_26)
            __th_28 = xa_be_a64_emit([sym("ldr-x"), 16, 9, 16], __th_27)
            __th_29 = xa_be_a64_emit([sym("mov-rr"), 31, 16], __th_28)
            __th_30 = xa_be_a64_emit([sym("ldr-x"), 16, 9, 24], __th_29)
            return xa_be_a64_emit([sym("br"), 16], __th_30)
    elif al_equal(opstr, "trap"):
        kind = xa_be_a64_op_str(xa_air_v_op_arg1(head(args)))
        if al_equal(kind, "leaf_bail"):
            return xa_be_a64_leaf_bail_lower(data_map, st)
        elif al_equal(kind, "user"):
            targs = tail(args)
            argc = xa_list_len(targs)
            __th_1 = st
            __th_2 = xa_be_a64_stage_argv_loop(targs, 0, argc, fr, loc_map, vmap, data_map, __th_1)
            __th_3 = xa_be_a64_emit_imm64(0, argc, __th_2)
            __th_4 = xa_be_a64_emit_argv_ptr(1, argc, fr, __th_3)
            return xa_be_a64_emit_trap_call("rt_b_error", fr, __th_4)
        elif (al_equal(kind, "i64") and pairp(tail(args))):
            __th_1 = st
            __th_2 = xa_be_a64_load_op_gpr(nth(1, args), 0, loc_map, vmap, fr, None, data_map, __th_1)
            return xa_be_a64_emit_trap_call(xa_be_a64_trap_label(kind), fr, __th_2)
        else:
            return xa_be_a64_emit_trap_call(xa_be_a64_trap_label(kind), fr, st)
    elif al_equal(opstr, "unreachable"):
        return xa_be_a64_emit_trap_call("rt_err_type", fr, st)
    else:
        raise RuntimeError(("Unknown AIR terminator in xa_be_a64: " + opstr))

# Gather RA locations, resolved AArch64 operands, and liveness flags for a catch handler block's parameters.
def xa_be_a64_collect_handler_params(params, loc_map, vmap, fr, ra_acc, xl_acc, live_acc):
    if (params is None):
        return [reverse(ra_acc), reverse(xl_acc), reverse(live_acc)]
    else:
        pname = xa_air_v_param_name(head(params))
        vid = xa_air_ra_vmap_get(vmap, pname)
        live_p = al_bool((vid in xa_be_a64_fr_live_m(fr)))
        raloc = xa_be_a64_ra_loc(loc_map, vid)
        xloc = xa_be_a64_resolve_loc(raloc, fr)
        return xa_be_a64_collect_handler_params(tail(params), loc_map, vmap, fr, cons(raloc, ra_acc), cons(xloc, xl_acc), cons(live_p, live_acc))

# Emit catch-handler landing-pad entry: restore all callee-saved GC/raw/FP registers and receive
# single- or multi-value caught payloads while clearing `[x28 + 224]`.
def xa_be_a64_emit_handler_entry(blk, ctx, st):
    fr = al_at(ctx, 4)
    loc_map = al_at(ctx, 2)
    vmap = al_at(ctx, 3)
    params = xa_air_blk_params(blk)
    np = xa_list_len(params)
    gpr_pairs = xa_append_fast(
        (
            xa_be_a64_root_reg_offs(xa_be_a64_fr_saved_roots(fr), 0, None)
            if al_truthy(xa_be_a64_fr_counted_p(fr))
            else xa_be_a64_fr_saved_raw_offs(fr)
        ),
        xa_be_a64_fr_saved_rawsave(fr)
    )
    st1 = (
        lambda __th_1:
            (
                lambda __th_2:
                    xa_be_a64_restore_raw_pairs(sym("d"), xa_be_a64_fr_saved_fpsave(fr), __th_2)
            )(xa_be_a64_restore_raw_pairs(sym("x"), gpr_pairs, __th_1))
    )(st)
    if al_num_eq(np, 0):
        return xa_be_a64_emit([sym("str-x"), 31, 28, 224], st1)
    elif al_num_eq(np, 1):
        p0 = head(params)
        pname = xa_air_v_param_name(p0)
        live0 = xa_be_a64_vname_live_p(pname, vmap, xa_be_a64_fr_live_m(fr))
        st2 = (
            xa_be_a64_store_gpr(xa_be_a64_vreg_loc(pname, loc_map, vmap, fr), 0, st1)
            if al_truthy(live0)
            else st1
        )
        return xa_be_a64_emit([sym("str-x"), 31, 28, 224], st2)
    else:
        hp = xa_be_a64_collect_handler_params(params, loc_map, vmap, fr, None, None, None)
        return xa_be_a64_emit_mv_gpr_recv_core(nth(0, hp), nth(1, hp), nth(2, hp), fr, None, st1)

# Detect a single-parameter boolean-join block that immediately branches on its parameter, returning `(tbref fbref)` or nil.
def xa_be_a64_bool_join_info(blk, bid, use_cnt_m):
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
                (not al_equal(xa_be_a64_op_str(xa_air_term_op(tm)), "br"))):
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
                    (not al_equal(xa_be_a64_use_cnt_get(use_cnt_m, pname), 1)) or
                    al_equal(xa_air_v_op_arg1(tbref), bname) or
                    al_equal(xa_air_v_op_arg1(fbref), bname)):
                    return None
                else:
                    cname = xa_air_v_op_arg1(tc)
                    if (al_num_eq(ni, 0) and al_equal(cname, pname)):
                        return [tbref, fbref]
                    elif al_num_eq(ni, 1):
                        ins0 = xa_air_v_inst_at(insts, 0)
                        op0 = xa_be_a64_op_str(xa_air_inst_op(ins0))
                        d0s = xa_air_inst_dsts(ins0)
                        a0s = xa_air_inst_args(ins0)
                        if (not (pairp(d0s) and
                            (tail(d0s) is None) and
                            al_equal(xa_air_v_dst_name(head(d0s)), cname) and
                            al_equal(xa_be_a64_use_cnt_get(use_cnt_m, cname), 1))):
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
def xa_be_a64_build_bool_joins(blks, i, n, use_cnt_m, m):
    if (i >= n):
        return m
    else:
        blk = xa_air_v_blk_at(blks, i)
        info = xa_be_a64_bool_join_info(blk, i, use_cnt_m)
        return xa_be_a64_build_bool_joins(blks, al_wrap((i + 1)), n, use_cnt_m, (m if (info is None) else map_put(m, xa_air_blk_name(blk), info)))

# Thread a block reference with a constant integer argument through boolean-join blocks up to `hops` steps.
def xa_be_a64_resolve_bref(bref, bjoin_m, hops):
    if ((hops <= 0) or (bjoin_m is None)):
        return bref
    else:
        bname = xa_air_v_op_arg1(bref)
        bargs = xa_air_v_op_arg2(bref)
        ent = (bjoin_m.get(bname) if (pairp(bargs) and (tail(bargs) is None)) else None)
        if ((not (ent is None)) and al_eq(xa_air_v_op_tag(head(bargs)), sym("imm-i"))):
            nxt = (nth(1, ent) if al_equal(xa_air_v_op_arg1(head(bargs)), 0) else nth(0, ent))
            return xa_be_a64_resolve_bref(nxt, bjoin_m, al_wrap((hops - 1)))
        else:
            return bref

# Rewrite a `jump` into a boolean-join block into a direct `br` (for var arg) or threaded `jump` (for const arg).
def xa_be_a64_norm_term_bjoin(term, bjoin_m):
    if ((term is None) or
        (bjoin_m is None) or
        al_num_eq(al_len(bjoin_m), 0) or
        (not al_equal(xa_be_a64_op_str(xa_air_term_op(term)), "jump"))):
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
                    "br",
                    [
                        a0,
                        xa_be_a64_resolve_bref(nth(0, ent), bjoin_m, 5),
                        xa_be_a64_resolve_bref(nth(1, ent), bjoin_m, 5)
                    ],
                    None,
                    None
                )
            elif al_eq(xa_air_v_op_tag(a0), sym("imm-i")):
                return xa_air_mk_term("jump", [xa_be_a64_resolve_bref(bref, bjoin_m, 6)], None, None)
            else:
                return term

# Classify a sub-word `l.load*`/`l.loadx` immediately followed by a single-use `l.zext`/`l.sext` as `'zext`
# (zero-extending load) or `'sext` (sign-extending `ldrsb`/`ldrsh`/`ldrsw` load), else nil.
def xa_be_a64_fusible_load_ext_kind(ins0, ins1, use_cnt_m):
    op1 = str(xa_air_inst_op(ins1))
    ek = (sym("zext") if al_equal(op1, "l.zext") else (sym("sext") if al_equal(op1, "l.sext") else None))
    if (ek is None):
        return None
    else:
        op0 = str(xa_air_inst_op(ins0))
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
                if (al_equal(xa_be_a64_use_cnt_get(use_cnt_m, vname), 1) and
                    al_eq(xa_air_v_op_tag(src1), sym("var")) and
                    al_equal(xa_air_v_op_arg1(src1), vname) and
                    al_truthy((
                        (
                            (
                                al_equal(mty0, "i8") and
                                (
                                    al_equal(dty0, "i8") and
                                    (al_equal(dty1, "i64") or (al_equal(dty1, "i32") or al_equal(dty1, "i16")))
                                )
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

# Check whether a sub-word `l.load*`/`l.loadx` immediately followed by a single-use `l.zext` can fuse into one zero-extending load.
def xa_be_a64_fusible_load_zext_p(ins0, ins1, use_cnt_m):
    return al_eq(xa_be_a64_fusible_load_ext_kind(ins0, ins1, use_cnt_m), sym("zext"))

# Check whether an AIR type string represents a full 64-bit GPR value (`i64`, `val`, or `ptr`).
def xa_be_a64_ty64_p(ty):
    s = str(ty)
    return (al_equal(s, "i64") or (al_equal(s, "val") or al_equal(s, "ptr")))

# Map a 64-bit ALU op and shift op to the corresponding AArch64 shifted-register mnemonic, or nil.
def xa_be_a64_shifted_alu_op(alu_op, sh_op):
    if (al_equal(alu_op, "l.add") or al_equal(alu_op, "l.ptr.add")):
        if al_equal(sh_op, "l.shl"):
            return sym("add-r-lsl")
        elif al_equal(sh_op, "l.shr"):
            return sym("add-r-lsr")
        else:
            return sym("add-r-asr")
    elif al_equal(alu_op, "l.sub"):
        if al_equal(sh_op, "l.shl"):
            return sym("sub-r-lsl")
        elif al_equal(sh_op, "l.shr"):
            return sym("sub-r-lsr")
        else:
            return sym("sub-r-asr")
    elif al_equal(alu_op, "l.and"):
        if al_equal(sh_op, "l.shl"):
            return sym("and-r-lsl")
        elif al_equal(sh_op, "l.shr"):
            return sym("and-r-lsr")
        else:
            return sym("and-r-asr")
    elif al_equal(alu_op, "l.or"):
        if al_equal(sh_op, "l.shl"):
            return sym("orr-r-lsl")
        elif al_equal(sh_op, "l.shr"):
            return sym("orr-r-lsr")
        else:
            return sym("orr-r-asr")
    elif al_equal(alu_op, "l.xor"):
        if al_equal(sh_op, "l.shl"):
            return sym("eor-r-lsl")
        elif al_equal(sh_op, "l.shr"):
            return sym("eor-r-lsr")
        else:
            return sym("eor-r-asr")
    else:
        return None

# Match `c = l.<cmp>/l.fcmp ...; d = l.select c t f` (single-use c, GPR dest, branchless csel eligible).
def xa_be_a64_match_cmp_select(ins0, ins1, use_cnt_m, loc_map, vmap, fr):
    if (not al_equal(str(xa_air_inst_op(ins1)), "l.select")):
        return None
    else:
        op0 = str(xa_air_inst_op(ins0))
        is_icmp = xa_be_a64_cmp_op_p(op0)
        is_fcmp = (al_bool((not al_truthy(is_icmp))) and al_equal(op0, "l.fcmp"))
        d0s = xa_air_inst_dsts(ins0)
        d1s = xa_air_inst_dsts(ins1)
        if (not ((al_truthy(is_icmp) or al_truthy(is_fcmp)) and
            pairp(d0s) and
            (tail(d0s) is None) and
            pairp(d1s) and
            (tail(d1s) is None))):
            return None
        else:
            cname = xa_air_v_dst_name(head(d0s))
            a1s = xa_air_inst_args(ins1)
            op_c = nth(0, a1s)
            op_t = nth(1, a1s)
            op_f = nth(2, a1s)
            d1 = head(d1s)
            d1_ty = xa_air_v_dst_type(d1)
            d1_xloc = xa_be_a64_vreg_loc(xa_air_v_dst_name(d1), loc_map, vmap, fr)
            dg = xa_be_a64_op_gpr_id(d1_xloc)
            dx = xa_be_a64_op_fpr_id(d1_xloc)
            f64_p = (al_bool((dx >= 0)) and al_equal(str(d1_ty), "f64"))
            gpr_p = (al_bool((dg >= 0)) and al_bool((not al_truthy(xa_air_v_float_type_p(d1_ty)))))
            if (not (al_equal(xa_be_a64_use_cnt_get(use_cnt_m, cname), 1) and
                al_eq(xa_air_v_op_tag(op_c), sym("var")) and
                al_equal(xa_air_v_op_arg1(op_c), cname) and
                (al_truthy(gpr_p) or al_truthy(f64_p)))):
                return None
            else:
                kt = (xa_be_a64_sel_arm_kind(op_t, loc_map, vmap, fr) if al_truthy(gpr_p) else sym("f64"))
                kf = (xa_be_a64_sel_arm_kind(op_f, loc_map, vmap, fr) if al_truthy(gpr_p) else sym("f64"))
                if (al_truthy(gpr_p) and al_eq(head(kt), sym("mem")) and al_eq(head(kf), sym("mem"))):
                    return None
                elif al_truthy(is_icmp):
                    return [sym("icmp"), op0, (dg if al_truthy(gpr_p) else dx), kt, kf, op_t, op_f]
                else:
                    fargs = xa_air_inst_args(ins0)
                    has_pred = (pairp(fargs) and al_eq(xa_air_v_op_tag(head(fargs)), sym("imm-sym")))
                    pred0 = (string_downcase(xa_air_v_op_arg1(head(fargs))) if al_truthy(has_pred) else "eq")
                    pred = ("eq" if al_equal(pred0, "==") else ("une" if al_equal(pred0, "!=") else ("olt" if al_equal(pred0, "<") else ("ole" if al_equal(pred0, "<=") else ("ogt" if al_equal(pred0, ">") else ("oge" if al_equal(pred0, ">=") else pred0))))))
                    cc1 = xa_be_a64_fcmp_single_cc(pred)
                    if (cc1 is None):
                        return None
                    else:
                        return [sym("fcmp"), cc1, (dg if al_truthy(gpr_p) else dx), kt, kf, op_t, op_f]

# Lower a fused compare + `l.select` directly into flag-setting compare + branchless `cset`/`csinc`/`csinv`/`csel`/`fcsel-d`.
def xa_be_a64_emit_fused_cmp_select(m, ins0, air_fn, ctx, st):
    kind = nth(0, m)
    dg = nth(2, m)
    kt = nth(3, m)
    kf = nth(4, m)
    op_t = nth(5, m)
    op_f = nth(6, m)
    data_map = al_at(ctx, 1)
    loc_map = al_at(ctx, 2)
    vmap = al_at(ctx, 3)
    fr = al_at(ctx, 4)
    valtbl = xa_air_fn_valtbl(air_fn)
    a0s = xa_air_inst_args(ins0)
    cres = (
        xa_be_a64_emit_cmp_flags_cc(
            xa_be_a64_cmp_op_cc(nth(1, m)),
            None,
            nth(0, a0s),
            nth(1, a0s),
            loc_map,
            vmap,
            fr,
            data_map,
            st
        )
        if al_eq(kind, sym("icmp"))
        else (
            lambda fr0:
                cons(nth(1, m), tail(fr0))
        )(xa_be_a64_emit_fcmp_flags(a0s, valtbl, loc_map, vmap, fr, data_map, st))
    )
    eff_cc = head(cres)
    st1 = tail(cres)
    if al_eq(kt, sym("f64")):
        return xa_be_a64_emit_select_fcsel(dg, eff_cc, op_t, op_f, loc_map, vmap, fr, data_map, st1)
    else:
        return xa_be_a64_emit_select_csel(dg, eff_cc, kt, kf, op_t, op_f, loc_map, vmap, fr, data_map, st1)

# Match 64-bit `l.shr`/`l.sar` by immediate `sh` feeding `l.and` with a low contiguous mask `((1 << w) - 1)` for 1-insn `ubfx`.
def xa_be_a64_match_ubfx(ins0, ins1, use_cnt_m, loc_map, vmap, fr):
    if (not (al_truthy((lambda o0: (al_equal(o0, "l.shr") or al_equal(o0, "l.sar")))(str(xa_air_inst_op(ins0)))) and
        al_equal(str(xa_air_inst_op(ins1)), "l.and"))):
        return None
    else:
        d0s = xa_air_inst_dsts(ins0)
        d1s = xa_air_inst_dsts(ins1)
        if (not (pairp(d0s) and (tail(d0s) is None) and pairp(d1s) and (tail(d1s) is None))):
            return None
        else:
            d0 = head(d0s)
            d1 = head(d1s)
            vname = xa_air_v_dst_name(d0)
            a0s = xa_air_inst_args(ins0)
            sh_op = nth(1, a0s)
            if (not (al_truthy(xa_be_a64_ty64_p(xa_air_v_dst_type(d0))) and
                al_truthy(xa_be_a64_ty64_p(xa_air_v_dst_type(d1))) and
                al_equal(xa_be_a64_use_cnt_get(use_cnt_m, vname), 1) and
                al_eq(xa_air_v_op_tag(sh_op), sym("imm-i")) and
                numberp(xa_air_v_op_arg1(sh_op)) and
                (not f64p(xa_air_v_op_arg1(sh_op))))):
                return None
            else:
                a1s = xa_air_inst_args(ins1)
                x0 = nth(0, a1s)
                x1 = nth(1, a1s)
                m_op = (x1 if (al_eq(xa_air_v_op_tag(x0), sym("var")) and
                    al_equal(xa_air_v_op_arg1(x0), vname) and
                    al_eq(xa_air_v_op_tag(x1), sym("imm-i"))) else (x0 if (al_eq(xa_air_v_op_tag(x1), sym("var")) and
                    al_equal(xa_air_v_op_arg1(x1), vname) and
                    al_eq(xa_air_v_op_tag(x0), sym("imm-i"))) else None))
                if ((m_op is None) or (not numberp(xa_air_v_op_arg1(m_op))) or f64p(xa_air_v_op_arg1(m_op))):
                    return None
                else:
                    bm = xa_be_a64_encode_bitmask(xa_air_v_op_arg1(m_op))
                    sh = (xa_air_v_op_arg1(sh_op) % 64)
                    if ((not (bm is None)) and
                        al_num_eq(nth(0, bm), 1) and
                        al_num_eq(nth(1, bm), 0) and
                        (al_wrap((sh + nth(2, bm))) <= 63)):
                        return [
                            xa_be_a64_vreg_loc(xa_air_v_dst_name(d1), loc_map, vmap, fr),
                            nth(0, a0s),
                            sh,
                            al_wrap((sh + nth(2, bm)))
                        ]
                    else:
                        return None

# Logical unsigned right shift of a non-negative 64-bit integer `u` by `k` bits (fast fixnum path when `u` fits).
def xa_be_a64_u64_shr(u, k):
    if (k <= 0):
        return u
    elif ((u >= 0) and (u <= 1152921504606846975)):
        return (u >> (k & 63))
    else:
        return xa_be_a64_u64_shr(al_div((u - (u % 2)), 2), al_wrap((k - 1)))

# Match 64-bit `l.and` with constant mask feeding `l.shr` by `sh` when `(mask >>> sh)` is a low contiguous bitmask (`ubfx`).
def xa_be_a64_match_and_shr_ubfx(ins0, ins1, use_cnt_m, loc_map, vmap, fr):
    d0s = xa_air_inst_dsts(ins0)
    d1s = xa_air_inst_dsts(ins1)
    if (not (pairp(d0s) and (tail(d0s) is None) and pairp(d1s) and (tail(d1s) is None))):
        return None
    else:
        d0 = head(d0s)
        d1 = head(d1s)
        vname = xa_air_v_dst_name(d0)
        a1s = xa_air_inst_args(ins1)
        s0 = nth(0, a1s)
        sh_op = nth(1, a1s)
        if (not (al_truthy(xa_be_a64_ty64_p(xa_air_v_dst_type(d0))) and
            al_truthy(xa_be_a64_ty64_p(xa_air_v_dst_type(d1))) and
            al_equal(xa_be_a64_use_cnt_get(use_cnt_m, vname), 1) and
            al_eq(xa_air_v_op_tag(s0), sym("var")) and
            al_equal(xa_air_v_op_arg1(s0), vname) and
            al_eq(xa_air_v_op_tag(sh_op), sym("imm-i")) and
            numberp(xa_air_v_op_arg1(sh_op)) and
            (not f64p(xa_air_v_op_arg1(sh_op))))):
            return None
        else:
            sh = (xa_air_v_op_arg1(sh_op) % 64)
            a0s = xa_air_inst_args(ins0)
            x0 = nth(0, a0s)
            x1 = nth(1, a0s)
            m1_p = (
                al_eq(xa_air_v_op_tag(x1), sym("imm-i")) and
                (numberp(xa_air_v_op_arg1(x1)) and al_bool((not f64p(xa_air_v_op_arg1(x1)))))
            )
            m0_p = (
                al_bool((not al_truthy(m1_p))) and
                (
                    al_eq(xa_air_v_op_tag(x0), sym("imm-i")) and
                    (numberp(xa_air_v_op_arg1(x0)) and al_bool((not f64p(xa_air_v_op_arg1(x0)))))
                )
            )
            if (al_num_eq(sh, 0) or (not (al_truthy(m1_p) or al_truthy(m0_p)))):
                return None
            else:
                src_op = (x0 if al_truthy(m1_p) else x1)
                raw_m = xa_air_v_op_arg1((x1 if al_truthy(m1_p) else x0))
                u = (raw_m % 18446744073709551616)
                ms = xa_be_a64_u64_shr(u, sh)
                bm = (None if al_equal(ms, 0) else xa_be_a64_encode_bitmask(ms))
                if ((not (bm is None)) and
                    al_num_eq(nth(0, bm), 1) and
                    al_num_eq(nth(1, bm), 0) and
                    (al_wrap((sh + nth(2, bm))) <= 63)):
                    return [
                        sym("ubfm"),
                        xa_be_a64_vreg_loc(xa_air_v_dst_name(d1), loc_map, vmap, fr),
                        src_op,
                        sh,
                        al_wrap((sh + nth(2, bm)))
                    ]
                else:
                    return None

# Match 64-bit `l.shl` by `k1` feeding `l.sar`/`l.shr` by `k2` (`1 <= k1 <= k2 <= 63`) for 1-insn `sbfx`/`ubfx`.
def xa_be_a64_match_shl_rsh_bfx(ins0, ins1, op1s, use_cnt_m, loc_map, vmap, fr):
    d0s = xa_air_inst_dsts(ins0)
    d1s = xa_air_inst_dsts(ins1)
    if (not (pairp(d0s) and (tail(d0s) is None) and pairp(d1s) and (tail(d1s) is None))):
        return None
    else:
        d0 = head(d0s)
        d1 = head(d1s)
        vname = xa_air_v_dst_name(d0)
        a0s = xa_air_inst_args(ins0)
        a1s = xa_air_inst_args(ins1)
        k1_op = nth(1, a0s)
        s0 = nth(0, a1s)
        k2_op = nth(1, a1s)
        if (not (al_truthy(xa_be_a64_ty64_p(xa_air_v_dst_type(d0))) and
            al_truthy(xa_be_a64_ty64_p(xa_air_v_dst_type(d1))) and
            al_equal(xa_be_a64_use_cnt_get(use_cnt_m, vname), 1) and
            al_eq(xa_air_v_op_tag(s0), sym("var")) and
            al_equal(xa_air_v_op_arg1(s0), vname) and
            al_eq(xa_air_v_op_tag(k1_op), sym("imm-i")) and
            numberp(xa_air_v_op_arg1(k1_op)) and
            (not f64p(xa_air_v_op_arg1(k1_op))) and
            al_eq(xa_air_v_op_tag(k2_op), sym("imm-i")) and
            numberp(xa_air_v_op_arg1(k2_op)) and
            (not f64p(xa_air_v_op_arg1(k2_op))))):
            return None
        else:
            k1 = (xa_air_v_op_arg1(k1_op) % 64)
            k2 = (xa_air_v_op_arg1(k2_op) % 64)
            if ((k1 >= 1) and (k2 >= k1)):
                return [
                    (sym("sbfm") if (al_eq(op1s, sym("l.sar")) or al_equal(op1s, "l.sar")) else sym("ubfm")),
                    xa_be_a64_vreg_loc(xa_air_v_dst_name(d1), loc_map, vmap, fr),
                    nth(0, a0s),
                    al_wrap((k2 - k1)),
                    al_wrap((63 - k1))
                ]
            else:
                return None

# Lower a fused bitfield extract (`sbfm`/`ubfm`) directly into one ARMv8 `sbfx`/`ubfx` instruction.
def xa_be_a64_emit_fused_bfx(m, ctx, st):
    op = nth(0, m)
    dst_xloc = nth(1, m)
    src_op = nth(2, m)
    immr = nth(3, m)
    imms = nth(4, m)
    data_map = al_at(ctx, 1)
    loc_map = al_at(ctx, 2)
    vmap = al_at(ctx, 3)
    fr = al_at(ctx, 4)
    dg = xa_be_a64_op_gpr_id(dst_xloc)
    rd = (dg if (dg >= 0) else 16)
    sg = xa_be_a64_op_gpr_reg(src_op, loc_map, vmap, fr)
    rs = (sg if (sg >= 0) else 16)
    st1 = (st if (sg >= 0) else xa_be_a64_load_op_gpr(src_op, 16, loc_map, vmap, fr, None, data_map, st))
    __th_1 = st1
    __th_2 = xa_be_a64_emit([op, rd, rs, immr, imms], __th_1)
    return xa_be_a64_store_gpr(dst_xloc, rd, __th_2)

# Lower a fused `l.shr` + low-bitmask `l.and` directly into a single ARMv8 `ubfx` (`ubfm`) instruction.
def xa_be_a64_emit_fused_ubfx(m, ctx, st):
    return xa_be_a64_emit_fused_bfx(cons(sym("ubfm"), m), ctx, st)

# Return true when immediate `op` already encodes directly in one instruction for 64-bit ALU op `op1`.
def xa_be_a64_alu_imm_1insn_p(op1, op):
    if (not (al_eq(xa_air_v_op_tag(op), sym("imm-i")) and
        numberp(xa_air_v_op_arg1(op)) and
        (not f64p(xa_air_v_op_arg1(op))))):
        return None
    else:
        v = xa_air_v_op_arg1(op)
        if (al_equal(op1, "l.add") or al_equal(op1, "l.ptr.add") or al_equal(op1, "l.sub")):
            return (
                (al_bool((v >= -4095)) and al_bool((v <= 4095))) or
                (
                    al_bool((v >= -16773120)) and
                    (al_bool((v <= 16773120)) and al_bool(al_num_eq((((0 - v) if (v < 0) else v) % 4096), 0)))
                )
            )
        elif (al_equal(op1, "l.and") or al_equal(op1, "l.or") or al_equal(op1, "l.xor")):
            return al_bool((not (xa_be_a64_encode_bitmask(v) is None)))
        else:
            return None

# Match 64-bit constant shift (`l.shl`/`l.shr`/`l.sar`) feeding 64-bit `l.add`/`l.sub`/`l.and`/`l.or`/`l.xor`/`l.ptr.add`
# whenever at least one operand is in a GPR and `other-op` is not already a 1-instruction immediate.
def xa_be_a64_match_shift_alu(ins0, ins1, use_cnt_m, loc_map, vmap, fr):
    op0 = str(xa_air_inst_op(ins0))
    if (not (al_equal(op0, "l.shl") or al_equal(op0, "l.shr") or al_equal(op0, "l.sar"))):
        return None
    else:
        op1 = str(xa_air_inst_op(ins1))
        mn = xa_be_a64_shifted_alu_op(op1, op0)
        d0s = xa_air_inst_dsts(ins0)
        d1s = xa_air_inst_dsts(ins1)
        if ((mn is None) or
            (not (pairp(d0s) and (tail(d0s) is None) and pairp(d1s) and (tail(d1s) is None)))):
            return None
        else:
            d0 = head(d0s)
            d1 = head(d1s)
            vname = xa_air_v_dst_name(d0)
            a0s = xa_air_inst_args(ins0)
            sh_op = nth(1, a0s)
            if (not (al_truthy(xa_be_a64_ty64_p(xa_air_v_dst_type(d0))) and
                al_truthy(xa_be_a64_ty64_p(xa_air_v_dst_type(d1))) and
                al_equal(xa_be_a64_use_cnt_get(use_cnt_m, vname), 1) and
                al_eq(xa_air_v_op_tag(sh_op), sym("imm-i")) and
                numberp(xa_air_v_op_arg1(sh_op)) and
                (not f64p(xa_air_v_op_arg1(sh_op))))):
                return None
            else:
                a1s = xa_air_inst_args(ins1)
                x0 = nth(0, a1s)
                x1 = nth(1, a1s)
                rhs_match = (al_eq(xa_air_v_op_tag(x1), sym("var")) and al_equal(xa_air_v_op_arg1(x1), vname))
                lhs_match = (
                    al_bool((not al_truthy(rhs_match))) and
                    (
                        al_bool((not al_equal(op1, "l.sub"))) and
                        (al_eq(xa_air_v_op_tag(x0), sym("var")) and al_equal(xa_air_v_op_arg1(x0), vname))
                    )
                )
                if (not (al_truthy(rhs_match) or al_truthy(lhs_match))):
                    return None
                else:
                    other_op = (x0 if al_truthy(rhs_match) else x1)
                    src_op = nth(0, a0s)
                    og = xa_be_a64_op_gpr_reg(other_op, loc_map, vmap, fr)
                    sg = xa_be_a64_op_gpr_reg(src_op, loc_map, vmap, fr)
                    if (((og < 0) and (sg < 0)) or al_truthy(xa_be_a64_alu_imm_1insn_p(op1, other_op))):
                        return None
                    else:
                        return [
                            mn,
                            xa_be_a64_vreg_loc(xa_air_v_dst_name(d1), loc_map, vmap, fr),
                            other_op,
                            og,
                            src_op,
                            sg,
                            (xa_air_v_op_arg1(sh_op) % 64)
                        ]

# Lower a fused shift + ALU/logical pair into one AArch64 shifted-register instruction.
def xa_be_a64_emit_fused_shift_alu(m, ctx, st):
    mn = nth(0, m)
    dst_xloc = nth(1, m)
    other_op = nth(2, m)
    og = nth(3, m)
    src_op = nth(4, m)
    sg = nth(5, m)
    cnt = nth(6, m)
    data_map = al_at(ctx, 1)
    loc_map = al_at(ctx, 2)
    vmap = al_at(ctx, 3)
    fr = al_at(ctx, 4)
    dg = xa_be_a64_op_gpr_id(dst_xloc)
    rd = (dg if (dg >= 0) else 16)
    rn = (og if (og >= 0) else 16)
    rm = (sg if (sg >= 0) else 16)
    st1 = (xa_be_a64_load_op_gpr(other_op, 16, loc_map, vmap, fr, None, data_map, st) if (og < 0) else (xa_be_a64_load_op_gpr(src_op, 16, loc_map, vmap, fr, None, data_map, st) if (sg < 0) else st))
    __th_1 = st1
    __th_2 = xa_be_a64_emit([mn, rd, rn, rm, cnt], __th_1)
    return xa_be_a64_store_gpr(dst_xloc, rd, __th_2)

# Match 64-bit `l.mul` feeding 64-bit `l.add` or `l.sub` (as subtrahend) for single-instruction `madd`/`msub`.
def xa_be_a64_match_mul_addsub(ins0, ins1, use_cnt_m, loc_map, vmap, fr):
    if (not al_equal(xa_be_a64_op_str(xa_air_inst_op(ins0)), "l.mul")):
        return None
    else:
        op1 = xa_be_a64_op_str(xa_air_inst_op(ins1))
        is_add = al_equal(op1, "l.add")
        is_sub = (al_bool((not al_truthy(is_add))) and al_equal(op1, "l.sub"))
        d0s = xa_air_inst_dsts(ins0)
        d1s = xa_air_inst_dsts(ins1)
        if (not ((al_truthy(is_add) or al_truthy(is_sub)) and
            pairp(d0s) and
            (tail(d0s) is None) and
            pairp(d1s) and
            (tail(d1s) is None))):
            return None
        else:
            d0 = head(d0s)
            d1 = head(d1s)
            pname = xa_air_v_dst_name(d0)
            if (not (al_equal(xa_be_a64_op_str(xa_air_v_dst_type(d0)), "i64") and
                al_equal(xa_be_a64_op_str(xa_air_v_dst_type(d1)), "i64") and
                al_equal(xa_be_a64_use_cnt_get(use_cnt_m, pname), 1))):
                return None
            else:
                a1s = xa_air_inst_args(ins1)
                x0 = nth(0, a1s)
                x1 = nth(1, a1s)
                rhs_match = (al_eq(xa_air_v_op_tag(x1), sym("var")) and al_equal(xa_air_v_op_arg1(x1), pname))
                lhs_match = (
                    (
                        al_bool((not al_truthy(rhs_match))) and
                        (al_eq(xa_air_v_op_tag(x0), sym("var")) and al_equal(xa_air_v_op_arg1(x0), pname))
                    )
                    if al_truthy(is_add)
                    else None
                )
                if (not (al_truthy(rhs_match) or al_truthy(lhs_match))):
                    return None
                else:
                    a0s = xa_air_inst_args(ins0)
                    op_a = nth(0, a0s)
                    op_b = nth(1, a0s)
                    op_c = (x0 if al_truthy(rhs_match) else x1)
                    ag = xa_be_a64_op_gpr_reg(op_a, loc_map, vmap, fr)
                    bg = xa_be_a64_op_gpr_reg(op_b, loc_map, vmap, fr)
                    cg = xa_be_a64_op_gpr_reg(op_c, loc_map, vmap, fr)
                    ng = al_wrap(((1 if (ag >= 0) else 0) + al_wrap(((1 if (bg >= 0) else 0) + (1 if (cg >= 0) else 0)))))
                    if (ng < 2):
                        return None
                    else:
                        return [
                            (sym("madd") if al_truthy(is_add) else sym("msub")),
                            xa_be_a64_vreg_loc(xa_air_v_dst_name(d1), loc_map, vmap, fr),
                            op_a,
                            ag,
                            op_b,
                            bg,
                            op_c,
                            cg
                        ]

# Lower a fused `l.mul` + `l.add`/`l.sub` pair into 1-insn `add-r-lsl`/`sub-r-lsl` (power-of-two factor) or `madd`/`msub`.
def xa_be_a64_emit_fused_mul_addsub(m, ctx, st):
    mop = nth(0, m)
    dst_xloc = nth(1, m)
    op_a = nth(2, m)
    ag = nth(3, m)
    op_b = nth(4, m)
    bg = nth(5, m)
    op_c = nth(6, m)
    cg = nth(7, m)
    data_map = al_at(ctx, 1)
    loc_map = al_at(ctx, 2)
    vmap = al_at(ctx, 3)
    fr = al_at(ctx, 4)
    dg = xa_be_a64_op_gpr_id(dst_xloc)
    rd = (dg if (dg >= 0) else 16)
    kb = (
        xa_be_a64_imm_pow2_k(xa_air_v_op_arg1(op_b))
        if ((ag >= 0) and (cg >= 0) and al_eq(xa_air_v_op_tag(op_b), sym("imm-i")))
        else -1
    )
    ka = (
        xa_be_a64_imm_pow2_k(xa_air_v_op_arg1(op_a))
        if ((kb < 0) and (bg >= 0) and (cg >= 0) and al_eq(xa_air_v_op_tag(op_a), sym("imm-i")))
        else -1
    )
    if (kb > 0):
        __th_1 = st
        __th_2 = xa_be_a64_emit(
            [(sym("add-r-lsl") if al_eq(mop, sym("madd")) else sym("sub-r-lsl")), rd, cg, ag, kb],
            __th_1
        )
        return xa_be_a64_store_gpr(dst_xloc, rd, __th_2)
    elif (ka > 0):
        __th_1 = st
        __th_2 = xa_be_a64_emit(
            [(sym("add-r-lsl") if al_eq(mop, sym("madd")) else sym("sub-r-lsl")), rd, cg, bg, ka],
            __th_1
        )
        return xa_be_a64_store_gpr(dst_xloc, rd, __th_2)
    else:
        ra = (ag if (ag >= 0) else 16)
        rb = (bg if (bg >= 0) else 16)
        rc = (cg if (cg >= 0) else 16)
        st1 = (xa_be_a64_load_op_gpr(op_a, 16, loc_map, vmap, fr, None, data_map, st) if (ag < 0) else (xa_be_a64_load_op_gpr(op_b, 16, loc_map, vmap, fr, None, data_map, st) if (bg < 0) else (xa_be_a64_load_op_gpr(op_c, 16, loc_map, vmap, fr, None, data_map, st) if (cg < 0) else st)))
        __th_1 = st1
        __th_2 = xa_be_a64_emit([mop, rd, ra, rb, rc], __th_1)
        return xa_be_a64_store_gpr(dst_xloc, rd, __th_2)

# Per-instruction entry of the block lowering loop: the 3-instruction 64-bit rotate idiom first
# (`xa-be-a64-try-rotate`), then the 2-instruction isel fusions of `xa-be-a64-lower-blk-insts-fuse`.
# local
def xa_be_a64_lower_blk_insts_op(insts, i, n, bstart, air_fn, ctx, st0, ins, op0, c0):
    st = xa_be_a64_ev_mark(ctx, i, xa_dws_x64_ckpt_at(insts, i, st0))
    rot = (
        xa_be_a64_try_rotate(insts, i, n, air_fn, ctx, st)
        if (al_num_eq(c0, 108) and (al_len(op0) > 2) and al_num_eq(al_at(op0, 2), 115))
        else None
    )
    if (rot is None):
        return xa_be_a64_lower_blk_insts_fuse(insts, i, n, bstart, air_fn, ctx, st, ins, op0, c0)
    else:
        return xa_be_a64_lower_blk_insts(insts, al_wrap((i + 3)), n, bstart, air_fn, ctx, rot)

# Sequentially lower a block's non-fused instructions, decoding each opcode string once and gating 2-op isel fusions on leading bytes.
# local
def xa_be_a64_lower_blk_insts_fuse(insts, i, n, bstart, air_fn, ctx, st, ins, op0, c0):
    if (i >= n):
        return st
    elif (al_wrap((i + 1)) < n):
        ins1 = xa_air_v_inst_at(insts, al_wrap((i + 1)))
        op1 = xa_be_a64_op_str(xa_air_inst_op(ins1))
        c01 = (al_at(op1, 0) if (al_len(op1) > 0) else 0)
        if (al_num_eq(c0, 108) and al_num_eq(c01, 108)):
            c20 = (al_at(op0, 2) if (al_len(op0) > 2) else 0)
            c21 = (al_at(op1, 2) if (al_len(op1) > 2) else 0)
            use_cnt_m = al_at(ctx, 8)
            loc_map = al_at(ctx, 2)
            vmap = al_at(ctx, 3)
            fr = al_at(ctx, 4)
            if (((al_num_eq(c21, 122) and al_equal(op1, "l.zext")) or
                    (al_num_eq(c21, 115) and al_equal(op1, "l.sext"))) and
                al_num_eq(c20, 108) and
                (al_equal(op0, "l.load") or
                    al_equal(op0, "l.load.imm") or
                    al_equal(op0, "l.load.vol") or
                    al_equal(op0, "l.load.acq") or
                    al_equal(op0, "l.load.sc") or
                    al_equal(op0, "l.loadx")) and
                (not (xa_be_a64_fusible_load_ext_kind(ins, ins1, use_cnt_m) is None))):
                zext_p = al_equal(op1, "l.zext")
                zd0 = head(xa_air_inst_dsts(ins1))
                zd0_xloc = xa_be_a64_vreg_loc(xa_air_v_dst_name(zd0), loc_map, vmap, fr)
                dty0 = xa_air_v_dst_type(head(xa_air_inst_dsts(ins)))
                st1 = (
                    xa_be_a64_emit_loadx_ex(
                        zd0_xloc,
                        xa_air_inst_args(ins),
                        dty0,
                        zext_p,
                        loc_map,
                        vmap,
                        fr,
                        al_at(ctx, 1),
                        st
                    )
                    if al_equal(op0, "l.loadx")
                    else xa_be_a64_emit_load_ex(
                        zd0_xloc,
                        xa_air_inst_args(ins),
                        dty0,
                        (al_equal(op0, "l.load.acq") or al_equal(op0, "l.load.sc")),
                        zext_p,
                        loc_map,
                        vmap,
                        fr,
                        al_at(ctx, 1),
                        st
                    )
                )
                return xa_be_a64_lower_blk_insts(insts, al_wrap((i + 2)), n, bstart, air_fn, ctx, st1)
            elif (al_num_eq(c21, 115) and al_equal(op1, "l.select")):
                cs_m = xa_be_a64_match_cmp_select(ins, ins1, use_cnt_m, loc_map, vmap, fr)
                if (not (cs_m is None)):
                    return xa_be_a64_lower_blk_insts(insts, al_wrap((i + 2)), n, bstart, air_fn, ctx, xa_be_a64_emit_fused_cmp_select(cs_m, ins, air_fn, ctx, st))
                else:
                    ipos = al_wrap((bstart + al_wrap((2 * al_wrap((i + 1))))))
                    st1 = xa_be_a64_lower_inst_op(ins, ipos, air_fn, ctx, st, op0, c0)
                    return xa_be_a64_lower_blk_insts_op(insts, al_wrap((i + 1)), n, bstart, air_fn, ctx, st1, ins1, op1, c01)
            elif (al_num_eq(c20, 97) and
                al_num_eq(c21, 115) and
                al_equal(op0, "l.and") and
                al_equal(op1, "l.shr")):
                bf_m = xa_be_a64_match_and_shr_ubfx(ins, ins1, use_cnt_m, loc_map, vmap, fr)
                if (not (bf_m is None)):
                    return xa_be_a64_lower_blk_insts(insts, al_wrap((i + 2)), n, bstart, air_fn, ctx, xa_be_a64_emit_fused_bfx(bf_m, ctx, st))
                else:
                    ipos = al_wrap((bstart + al_wrap((2 * al_wrap((i + 1))))))
                    st1 = xa_be_a64_lower_inst_op(ins, ipos, air_fn, ctx, st, op0, c0)
                    return xa_be_a64_lower_blk_insts_op(insts, al_wrap((i + 1)), n, bstart, air_fn, ctx, st1, ins1, op1, c01)
            elif (al_num_eq(c20, 115) and
                al_num_eq(c21, 115) and
                al_equal(op0, "l.shl") and
                (al_equal(op1, "l.sar") or al_equal(op1, "l.shr"))):
                bf_m = xa_be_a64_match_shl_rsh_bfx(ins, ins1, op1, use_cnt_m, loc_map, vmap, fr)
                if (not (bf_m is None)):
                    return xa_be_a64_lower_blk_insts(insts, al_wrap((i + 2)), n, bstart, air_fn, ctx, xa_be_a64_emit_fused_bfx(bf_m, ctx, st))
                else:
                    ipos = al_wrap((bstart + al_wrap((2 * al_wrap((i + 1))))))
                    st1 = xa_be_a64_lower_inst_op(ins, ipos, air_fn, ctx, st, op0, c0)
                    return xa_be_a64_lower_blk_insts_op(insts, al_wrap((i + 1)), n, bstart, air_fn, ctx, st1, ins1, op1, c01)
            elif (al_num_eq(c20, 115) and
                al_num_eq(c21, 97) and
                (al_equal(op0, "l.shr") or al_equal(op0, "l.sar")) and
                al_equal(op1, "l.and")):
                ub_m = xa_be_a64_match_ubfx(ins, ins1, use_cnt_m, loc_map, vmap, fr)
                if (not (ub_m is None)):
                    return xa_be_a64_lower_blk_insts(insts, al_wrap((i + 2)), n, bstart, air_fn, ctx, xa_be_a64_emit_fused_ubfx(ub_m, ctx, st))
                else:
                    sa_m = xa_be_a64_match_shift_alu(ins, ins1, use_cnt_m, loc_map, vmap, fr)
                    if (not (sa_m is None)):
                        return xa_be_a64_lower_blk_insts(insts, al_wrap((i + 2)), n, bstart, air_fn, ctx, xa_be_a64_emit_fused_shift_alu(sa_m, ctx, st))
                    else:
                        ipos = al_wrap((bstart + al_wrap((2 * al_wrap((i + 1))))))
                        st1 = xa_be_a64_lower_inst_op(ins, ipos, air_fn, ctx, st, op0, c0)
                        return xa_be_a64_lower_blk_insts_op(insts, al_wrap((i + 1)), n, bstart, air_fn, ctx, st1, ins1, op1, c01)
            elif (al_num_eq(c20, 115) and
                (al_equal(op0, "l.shl") or al_equal(op0, "l.shr") or al_equal(op0, "l.sar")) and
                (al_equal(op1, "l.add") or
                    al_equal(op1, "l.ptr.add") or
                    al_equal(op1, "l.sub") or
                    al_equal(op1, "l.and") or
                    al_equal(op1, "l.or") or
                    al_equal(op1, "l.xor"))):
                sa_m = xa_be_a64_match_shift_alu(ins, ins1, use_cnt_m, loc_map, vmap, fr)
                if (not (sa_m is None)):
                    return xa_be_a64_lower_blk_insts(insts, al_wrap((i + 2)), n, bstart, air_fn, ctx, xa_be_a64_emit_fused_shift_alu(sa_m, ctx, st))
                else:
                    ipos = al_wrap((bstart + al_wrap((2 * al_wrap((i + 1))))))
                    st1 = xa_be_a64_lower_inst_op(ins, ipos, air_fn, ctx, st, op0, c0)
                    return xa_be_a64_lower_blk_insts_op(insts, al_wrap((i + 1)), n, bstart, air_fn, ctx, st1, ins1, op1, c01)
            elif (al_num_eq(c20, 109) and
                al_equal(op0, "l.mul") and
                (al_equal(op1, "l.add") or al_equal(op1, "l.sub"))):
                ma_m = xa_be_a64_match_mul_addsub(ins, ins1, use_cnt_m, loc_map, vmap, fr)
                if (not (ma_m is None)):
                    return xa_be_a64_lower_blk_insts(insts, al_wrap((i + 2)), n, bstart, air_fn, ctx, xa_be_a64_emit_fused_mul_addsub(ma_m, ctx, st))
                else:
                    ipos = al_wrap((bstart + al_wrap((2 * al_wrap((i + 1))))))
                    st1 = xa_be_a64_lower_inst_op(ins, ipos, air_fn, ctx, st, op0, c0)
                    return xa_be_a64_lower_blk_insts_op(insts, al_wrap((i + 1)), n, bstart, air_fn, ctx, st1, ins1, op1, c01)
            else:
                ipos = al_wrap((bstart + al_wrap((2 * al_wrap((i + 1))))))
                st1 = xa_be_a64_lower_inst_op(ins, ipos, air_fn, ctx, st, op0, c0)
                return xa_be_a64_lower_blk_insts_op(insts, al_wrap((i + 1)), n, bstart, air_fn, ctx, st1, ins1, op1, c01)
        else:
            ipos = al_wrap((bstart + al_wrap((2 * al_wrap((i + 1))))))
            st1 = xa_be_a64_lower_inst_op(ins, ipos, air_fn, ctx, st, op0, c0)
            return xa_be_a64_lower_blk_insts_op(insts, al_wrap((i + 1)), n, bstart, air_fn, ctx, st1, ins1, op1, c01)
    else:
        ipos = al_wrap((bstart + al_wrap((2 * al_wrap((i + 1))))))
        return xa_be_a64_lower_inst_op(ins, ipos, air_fn, ctx, st, op0, c0)

# Sequentially lower a block's non-fused instructions, gating 2-op isel fusions in O(1) on opcode strings.
def xa_be_a64_lower_blk_insts(insts, i, n, bstart, air_fn, ctx, st):
    if (i >= n):
        return st
    else:
        ins = xa_air_v_inst_at(insts, i)
        op0 = xa_be_a64_op_str(xa_air_inst_op(ins))
        c0 = (al_at(op0, 0) if (al_len(op0) > 0) else 0)
        return xa_be_a64_lower_blk_insts_op(insts, i, n, bstart, air_fn, ctx, st, ins, op0, c0)

# Lower the 64-bit rotate idiom at index i (`xa-air-rotl-match`, both shift halves used only by the combine) as
# one `ror xd, xn, #(64-k)` (EXTR) from x's register into the destination's (x16 when spilled). Returns the new
# state, or nil. Writing d two instructions early is safe: only x and the dead halves end their lives in the window.
def xa_be_a64_try_rotate(insts, i, n, air_fn, ctx, st):
    m = xa_air_rotl_match(insts, i, n, xa_air_fn_valtbl(air_fn))
    if ((m is None) or
        (not al_equal(xa_be_a64_use_cnt_get(al_at(ctx, 8), nth(3, m)), 1)) or
        (not al_equal(xa_be_a64_use_cnt_get(al_at(ctx, 8), nth(4, m)), 1))):
        return None
    else:
        loc_map = al_at(ctx, 2)
        vmap = al_at(ctx, 3)
        fr = al_at(ctx, 4)
        d_xloc = xa_be_a64_vreg_loc(nth(2, m), loc_map, vmap, fr)
        dg = xa_be_a64_op_gpr_id(d_xloc)
        rd = (dg if (dg >= 0) else 16)
        xg = xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(head(m), loc_map, vmap, fr))
        rn = (xg if (xg >= 0) else rd)
        st1 = (
            st
            if (xg >= 0)
            else xa_be_a64_load_op_gpr([sym("var"), head(m)], rd, loc_map, vmap, fr, None, al_at(ctx, 1), st)
        )
        __th_1 = st1
        __th_2 = xa_be_a64_emit([sym("ror-i64"), rd, rn, al_wrap((64 - nth(1, m)))], __th_1)
        return xa_be_a64_store_gpr(d_xloc, rd, __th_2)

# Single-dispatch branch-fusion classifier checking `last-ins` and `br-cond-only-in-term-p` at most once per `br` block.
# Returns `(cons 'tbz m)`, `(cons 'tst m)`, `(cons 'shc m)`, `'fuse`, or `nil`.
# local
def xa_be_a64_match_br_fusion(insts, ni, term, use_cnt_m, air_fn, ctx, from_bjoin_p):
    targs = xa_air_term_args(term)
    if ((targs is None) or (not al_eq(xa_air_v_op_tag(head(targs)), sym("var")))):
        return None
    else:
        cname = xa_air_v_op_arg1(head(targs))
        last_ins = xa_air_v_inst_at(insts, al_wrap((ni - 1)))
        lop = xa_be_a64_op_str(xa_air_inst_op(last_ins))
        ldsts = xa_air_inst_dsts(last_ins)
        if (al_truthy(xa_be_a64_cmp_op_p(lop)) or al_equal(lop, "l.fcmp")):
            if (not (pairp(ldsts) and
                (tail(ldsts) is None) and
                al_equal(xa_air_v_dst_name(head(ldsts)), cname) and
                al_truthy(xa_be_a64_br_cond_only_in_term_p(cname, targs, use_cnt_m, air_fn, al_at(ctx, 7), from_bjoin_p)))):
                return None
            elif ((ni < 2) or al_equal(lop, "l.fcmp")):
                return sym("fuse")
            else:
                prev_ins = xa_air_v_inst_at(insts, al_wrap((ni - 2)))
                pop = xa_be_a64_op_str(xa_air_inst_op(prev_ins))
                if (al_equal(pop, "l.and") and (al_equal(lop, "l.eq") or al_equal(lop, "l.ne"))):
                    tbz_m = xa_be_a64_match_tbz_br_ex(insts, ni, term, use_cnt_m, air_fn, al_at(ctx, 7), from_bjoin_p)
                    if (not (tbz_m is None)):
                        return cons(sym("tbz"), tbz_m)
                    else:
                        tst_m = xa_be_a64_match_tst_br_ex(insts, ni, term, use_cnt_m, ctx, air_fn, from_bjoin_p)
                        if (not (tst_m is None)):
                            return cons(sym("tst"), tst_m)
                        else:
                            return sym("fuse")
                elif (al_equal(pop, "l.shl") or al_equal(pop, "l.shr") or al_equal(pop, "l.sar")):
                    shc_m = xa_be_a64_match_shift_cmp_br_ex(insts, ni, term, use_cnt_m, ctx, air_fn, from_bjoin_p)
                    if (not (shc_m is None)):
                        return cons(sym("shc"), shc_m)
                    else:
                        return sym("fuse")
                else:
                    return sym("fuse")
        elif (al_equal(lop, "l.add.ovf") or
            al_equal(lop, "l.sub.ovf") or
            al_equal(lop, "l.mul.ovf") or
            al_equal(lop, "l.add.c") or
            al_equal(lop, "l.sub.c")):
            if (pairp(ldsts) and
                pairp(tail(ldsts)) and
                al_equal(xa_air_v_dst_name(nth(1, ldsts)), cname) and
                al_truthy(xa_be_a64_br_cond_only_in_term_p(cname, targs, use_cnt_m, air_fn, al_at(ctx, 7), from_bjoin_p))):
                return sym("fuse")
            else:
                return None
        else:
            return None

# Emit all blocks in hot-before-cold order with sandbox loop-header fuel checks, handler entries, and branch fusion.
def xa_be_a64_lower_blks_loop(ord, air_fn, ctx, st):
    if (ord is None):
        return st
    else:
        bid = head(ord)
        next_bid = (head(tail(ord)) if pairp(tail(ord)) else None)
        blk = xa_air_v_blk_at(xa_air_fn_blocks(air_fn), bid)
        blbl = xa_be_a64_block_label(al_at(ctx, 6), bid)
        ivinfo = xa_air_ra_res_ivinfo(al_at(ctx, 5))
        bsh = xa_air_ra_ivinfo_blk_spans(ivinfo).get(bid)
        bstart = (0 if (bsh is None) else head(bsh))
        st0 = xa_be_a64_emit([sym("lbl"), blbl], xa_be_a64_ev_mark(ctx, al_wrap((-1 - bid)), st))
        jmap = (al_at(ctx, 11) if (al_len(ctx) > 11) else None)
        jlbl = (None if (jmap is None) else jmap.get(bid))
        st0a = (st0 if (jlbl is None) else xa_be_a64_emit([sym("lbl"), jlbl], st0))
        battrs = xa_air_blk_attrs(blk)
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
            if al_truthy(xa_cmod_sandbox_p(nth(2, st0a)))
            else None
        )
        st0b = (xa_be_a64_emit_sb_fuel(st0a) if al_truthy(lh_tick_p) else st0a)
        handler_p = (xa_air_v_has_attr_p(battrs, "handler") if pairp(battrs) else None)
        st1 = (xa_be_a64_emit_handler_entry(blk, ctx, st0b) if al_truthy(handler_p) else st0b)
        insts = xa_air_blk_insts(blk)
        ni = xa_air_v_ninsts(insts)
        orig_term = xa_air_blk_term(blk)
        bjoin_m = al_at(ctx, 9)
        term = (orig_term if (bjoin_m is None) else xa_be_a64_norm_term_bjoin(orig_term, bjoin_m))
        from_bjoin_p = al_bool((not al_eq(term, orig_term)))
        bfus = (
            xa_be_a64_match_br_fusion(insts, ni, term, al_at(ctx, 8), air_fn, ctx, from_bjoin_p)
            if ((ni > 0) and (not (term is None)) and al_equal(xa_be_a64_op_str(xa_air_term_op(term)), "br"))
            else None
        )
        emit_n = (al_wrap((ni - 2)) if pairp(bfus) else (al_wrap((ni - 1)) if al_eq(bfus, sym("fuse")) else ni))
        st2 = xa_be_a64_ev_mark(ctx, ni, xa_dws_a64_ckpt_end(
            insts,
            emit_n,
            term,
            xa_be_a64_lower_blk_insts(insts, 0, emit_n, bstart, air_fn, ctx, st1)
        ))
        st3 = ((
            lambda fk, fm:
                (xa_be_a64_lower_tbz_br(nth(0, fm), nth(1, fm), nth(2, fm), bid, term, next_bid, air_fn, ctx, st2) if al_eq(fk, sym("tbz")) else (xa_be_a64_lower_tst_br(fm, bid, term, next_bid, air_fn, ctx, st2) if al_eq(fk, sym("tst")) else xa_be_a64_lower_shift_cmp_br(fm, bid, term, next_bid, air_fn, ctx, st2)))
        )(head(bfus), tail(bfus)) if pairp(bfus) else (xa_be_a64_lower_fused_br(bid, xa_air_v_inst_at(insts, al_wrap((ni - 1))), term, next_bid, air_fn, ctx, st2) if al_eq(bfus, sym("fuse")) else xa_be_a64_lower_term(bid, term, next_bid, air_fn, ctx, st2)))
        return xa_be_a64_lower_blks_loop(tail(ord), air_fn, ctx, st3)

# `st` with the evidence marker `(air-mark k)` on both code streams when `ctx` records AIR emission ranges for the
# dump evidence (slot 15): `k >= 0` opens instruction `k` of the current block (the terminator is `k = ninsts`),
# `k < 0` opens block `-1 - k`. xa-be-a64-ev-strip removes every marker before the post-emission passes.
def xa_be_a64_ev_mark(ctx, k, st):
    if ((al_len(ctx) > 15) and (not (al_at(ctx, 15) is None))):
        m = [sym("air-mark"), k]
        return cons(cons(m, head(st)), cons(cons(m, head(tail(st))), tail(tail(st))))
    else:
        return st

# Defer non-entry `cold` blocks after hot blocks to improve I-cache locality and keep branches short.
def xa_be_a64_partition_cold_order_ex(ord, blks, bjoin_m, hot_acc, cold_acc):
    if (ord is None):
        return xa_append_fast(reverse(hot_acc), reverse(cold_acc))
    else:
        bid = head(ord)
        blk = xa_air_v_blk_at(blks, bid)
        top = xa_air_inst_op(xa_air_blk_term(blk))
        cold_p = (
            al_or(
                (xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold") if pairp(xa_air_blk_attrs(blk)) else None),
                lambda: (
                    al_eq(top, sym("trap")) or
                    (
                        al_equal(top, "trap") or
                        (
                            al_eq(top, sym("unreachable")) or
                            (
                                al_equal(top, "unreachable") or
                                (al_bool((not (bjoin_m is None))) and al_bool((xa_air_blk_name(blk) in bjoin_m)))
                            )
                        )
                    )
                )
            )
            if (not al_num_eq(bid, 0))
            else None
        )
        if al_truthy(cold_p):
            return xa_be_a64_partition_cold_order_ex(tail(ord), blks, bjoin_m, hot_acc, cons(bid, cold_acc))
        else:
            return xa_be_a64_partition_cold_order_ex(tail(ord), blks, bjoin_m, cons(bid, hot_acc), cold_acc)

# Partition RA block order with cold blocks deferred and no boolean-join cold overrides.
def xa_be_a64_partition_cold_order(ord, blks, hot_acc, cold_acc):
    return xa_be_a64_partition_cold_order_ex(ord, blks, None, hot_acc, cold_acc)

# Reserve one contiguous integer label range for `n` blocks, avoiding `n` HAMT insertions.
def xa_be_a64_reserve_blk_lbls(n, cmod):
    rest = tail(cmod)
    ids = tail(rest)
    base = head(ids)
    return cons(base, cons(head(cmod), cons(head(rest), cons(al_wrap((base + n)), tail(ids)))))

# Resolve a block id by addition on the contiguous native path, falling back to map lookup for direct fixtures.
def xa_be_a64_block_label(labels, bid):
    if numberp(labels):
        if (bid is None):
            return None
        else:
            return al_wrap((labels + bid))
    else:
        return labels.get(bid)

# Pre-allocate a unique local label for every block id in the function.
def xa_be_a64_alloc_blk_lbls(i, n, lbl_map, cmod):
    if (i >= n):
        return cons(lbl_map, cmod)
    else:
        lp = xa_cmod_label(".Lb_", cmod)
        return xa_be_a64_alloc_blk_lbls(al_wrap((i + 1)), n, map_put(lbl_map, i, head(lp)), tail(lp))

# Check that an IR immediate operand is an exact fixnum (rejecting floats and out-of-range BigInts).
def xa_be_a64_chk_fx_p(x):
    return ((xa_be_a64_fixnum_fits(x) if (not f64p(x)) else None) if numberp(x) else None)

# Validate that an IR register operand is an integer in 0..31.
def xa_be_a64_chk_reg31_p(r):
    return ((al_bool((r >= 0)) and al_bool((r <= 31))) if al_truthy(xa_be_a64_chk_fx_p(r)) else None)

# Validate that an IR GPR operand is in 0..30 (rejecting SP/XZR=31 where disallowed, e.g. `cbz`/`tbz`).
def xa_be_a64_chk_gpr30_p(r):
    return ((al_bool((r >= 0)) and al_bool((r <= 30))) if al_truthy(xa_be_a64_chk_fx_p(r)) else None)

# Validate that a condition code string is a legal ARMv8 condition mnemonic.
def xa_be_a64_chk_cc_p(cc):
    return (
        stringp(cc) and
        (
            al_equal(cc, "eq") or
            (
                al_equal(cc, "e") or
                (
                    al_equal(cc, "ne") or
                    (
                        al_equal(cc, "cs") or
                        (
                            al_equal(cc, "hs") or
                            (
                                al_equal(cc, "ae") or
                                (
                                    al_equal(cc, "cc") or
                                    (
                                        al_equal(cc, "lo") or
                                        (
                                            al_equal(cc, "b") or
                                            (
                                                al_equal(cc, "mi") or
                                                (
                                                    al_equal(cc, "s") or
                                                    (
                                                        al_equal(cc, "pl") or
                                                        (
                                                            al_equal(cc, "ns") or
                                                            (
                                                                al_equal(cc, "vs") or
                                                                (
                                                                    al_equal(cc, "o") or
                                                                    (
                                                                        al_equal(cc, "vc") or
                                                                        (
                                                                            al_equal(cc, "no") or
                                                                            (
                                                                                al_equal(cc, "hi") or
                                                                                (
                                                                                    al_equal(cc, "a") or
                                                                                    (
                                                                                        al_equal(cc, "ls") or
                                                                                        (
                                                                                            al_equal(cc, "be") or
                                                                                            (
                                                                                                al_equal(cc, "ge") or
                                                                                                (
                                                                                                    al_equal(cc, "lt") or
                                                                                                    (
                                                                                                        al_equal(cc, "l") or
                                                                                                        (al_equal(cc, "gt") or (al_equal(cc, "g") or (al_equal(cc, "le") or al_equal(cc, "al"))))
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

# Validate one emitted AArch64 IR instruction's mnemonic, register ranges, immediate widths,
# scaled alignment, and ARMv8 constraints (such as `stlxr` status reg != value/base reg).
def xa_be_a64_chk_one_inst(ins, idx, errs):
    if (not pairp(ins)):
        return cons(("non-pair A64 IR instruction at #" + str(idx)), errs)
    else:
        op = head(ins)
        __xar_case_k = op
        if al_equal(__xar_case_k, sym("lbl")):
            if (nth(1, ins) is None):
                return cons(("missing label name at #" + str(idx)), errs)
            else:
                return errs
        elif al_equal(__xar_case_k, sym("movz")) or al_equal(__xar_case_k, sym("movk")) or al_equal(__xar_case_k, sym("movn")):
            if (al_truthy(xa_be_a64_chk_reg31_p(nth(1, ins))) and
                al_truthy(xa_be_a64_chk_fx_p(nth(2, ins))) and
                (nth(2, ins) >= 0) and
                (nth(2, ins) <= 65535) and
                al_truthy(xa_be_a64_chk_fx_p(nth(3, ins))) and
                (nth(3, ins) >= 0) and
                (nth(3, ins) <= 3)):
                return errs
            else:
                return cons(("invalid movw operand at #" + str(idx)), errs)
        elif al_equal(__xar_case_k, sym("mov-rr")) or al_equal(__xar_case_k, sym("mvn-r")) or al_equal(__xar_case_k, sym("neg-r")) or al_equal(__xar_case_k, sym("clz")) or al_equal(__xar_case_k, sym("rbit")) or al_equal(__xar_case_k, sym("rev")) or al_equal(__xar_case_k, sym("rev32")) or al_equal(__xar_case_k, sym("fsqrt-d")) or al_equal(__xar_case_k, sym("frintm-d")) or al_equal(__xar_case_k, sym("frintp-d")) or al_equal(__xar_case_k, sym("frintz-d")) or al_equal(__xar_case_k, sym("fmov-dd")) or al_equal(__xar_case_k, sym("fmov-dx")) or al_equal(__xar_case_k, sym("fmov-xd")) or al_equal(__xar_case_k, sym("scvtf-dx")) or al_equal(__xar_case_k, sym("fcvtzs-xd")) or al_equal(__xar_case_k, sym("fsqrt-s")) or al_equal(__xar_case_k, sym("fmov-ss")) or al_equal(__xar_case_k, sym("fmov-sx")) or al_equal(__xar_case_k, sym("fmov-xs")) or al_equal(__xar_case_k, sym("fcvt-ds")) or al_equal(__xar_case_k, sym("fcvt-sd")) or al_equal(__xar_case_k, sym("fcvt-sh")) or al_equal(__xar_case_k, sym("fcvt-hs")) or al_equal(__xar_case_k, sym("cnt-8b")) or al_equal(__xar_case_k, sym("addv-8b")) or al_equal(__xar_case_k, sym("ldar-x")) or al_equal(__xar_case_k, sym("stlr-x")) or al_equal(__xar_case_k, sym("ldar-w")) or al_equal(__xar_case_k, sym("stlr-w")) or al_equal(__xar_case_k, sym("ldar-h")) or al_equal(__xar_case_k, sym("stlr-h")) or al_equal(__xar_case_k, sym("ldar-b")) or al_equal(__xar_case_k, sym("stlr-b")) or al_equal(__xar_case_k, sym("ldaxr-x")) or al_equal(__xar_case_k, sym("ldaxr-w")) or al_equal(__xar_case_k, sym("ldaxr-h")) or al_equal(__xar_case_k, sym("ldaxr-b")) or al_equal(__xar_case_k, sym("fcmp-d")) or al_equal(__xar_case_k, sym("fcmp-s")) or al_equal(__xar_case_k, sym("cmp-r")) or al_equal(__xar_case_k, sym("cmp-sp")) or al_equal(__xar_case_k, sym("cmp-r-asr63")) or al_equal(__xar_case_k, sym("tst-r")):
            if (al_truthy(xa_be_a64_chk_reg31_p(nth(1, ins))) and
                al_truthy(xa_be_a64_chk_reg31_p(nth(2, ins)))):
                return errs
            else:
                return cons(("invalid 2-reg operand at #" + str(idx)), errs)
        elif al_equal(__xar_case_k, sym("stlxr-x")) or al_equal(__xar_case_k, sym("stlxr-w")) or al_equal(__xar_case_k, sym("stlxr-h")) or al_equal(__xar_case_k, sym("stlxr-b")):
            if (al_truthy(xa_be_a64_chk_reg31_p(nth(1, ins))) and
                al_truthy(xa_be_a64_chk_reg31_p(nth(2, ins))) and
                al_truthy(xa_be_a64_chk_reg31_p(nth(3, ins))) and
                (not al_num_eq(nth(1, ins), nth(2, ins))) and
                (not al_num_eq(nth(1, ins), nth(3, ins)))):
                return errs
            else:
                return cons(("invalid stlxr operand at #" + str(idx)), errs)
        elif al_equal(__xar_case_k, sym("add-r")) or al_equal(__xar_case_k, sym("adds-r")) or al_equal(__xar_case_k, sym("sub-r")) or al_equal(__xar_case_k, sym("subs-r")) or al_equal(__xar_case_k, sym("add-ext")) or al_equal(__xar_case_k, sym("sub-ext")) or al_equal(__xar_case_k, sym("and-r")) or al_equal(__xar_case_k, sym("bic-r")) or al_equal(__xar_case_k, sym("orr-r")) or al_equal(__xar_case_k, sym("eor-r")) or al_equal(__xar_case_k, sym("orn-r")) or al_equal(__xar_case_k, sym("mul")) or al_equal(__xar_case_k, sym("smulh")) or al_equal(__xar_case_k, sym("umulh")) or al_equal(__xar_case_k, sym("sdiv")) or al_equal(__xar_case_k, sym("udiv")) or al_equal(__xar_case_k, sym("udiv32")) or al_equal(__xar_case_k, sym("lslv")) or al_equal(__xar_case_k, sym("lsrv")) or al_equal(__xar_case_k, sym("asrv")) or al_equal(__xar_case_k, sym("rorv")) or al_equal(__xar_case_k, sym("rorv32")) or al_equal(__xar_case_k, sym("fadd-d")) or al_equal(__xar_case_k, sym("fsub-d")) or al_equal(__xar_case_k, sym("fmul-d")) or al_equal(__xar_case_k, sym("fdiv-d")) or al_equal(__xar_case_k, sym("fadd-s")) or al_equal(__xar_case_k, sym("fsub-s")) or al_equal(__xar_case_k, sym("fmul-s")) or al_equal(__xar_case_k, sym("fdiv-s")) or al_equal(__xar_case_k, sym("crc32cb")) or al_equal(__xar_case_k, sym("crc32ch")) or al_equal(__xar_case_k, sym("crc32cw")) or al_equal(__xar_case_k, sym("crc32cx")) or al_equal(__xar_case_k, sym("v-sha1c")) or al_equal(__xar_case_k, sym("v-sha1p")) or al_equal(__xar_case_k, sym("v-sha1m")) or al_equal(__xar_case_k, sym("v-sha1su0")) or al_equal(__xar_case_k, sym("v-sha256h")) or al_equal(__xar_case_k, sym("v-sha256h2")) or al_equal(__xar_case_k, sym("v-sha256su1")) or al_equal(__xar_case_k, sym("casal-x")) or al_equal(__xar_case_k, sym("casal-w")) or al_equal(__xar_case_k, sym("casal-h")) or al_equal(__xar_case_k, sym("casal-b")) or al_equal(__xar_case_k, sym("ldaddal-x")) or al_equal(__xar_case_k, sym("ldaddal-w")) or al_equal(__xar_case_k, sym("ldaddal-h")) or al_equal(__xar_case_k, sym("ldaddal-b")) or al_equal(__xar_case_k, sym("swpal-x")) or al_equal(__xar_case_k, sym("swpal-w")) or al_equal(__xar_case_k, sym("swpal-h")) or al_equal(__xar_case_k, sym("swpal-b")) or al_equal(__xar_case_k, sym("ldsetal-x")) or al_equal(__xar_case_k, sym("ldsetal-w")) or al_equal(__xar_case_k, sym("ldclral-x")) or al_equal(__xar_case_k, sym("ldclral-w")):
            if (al_truthy(xa_be_a64_chk_reg31_p(nth(1, ins))) and
                al_truthy(xa_be_a64_chk_reg31_p(nth(2, ins))) and
                al_truthy(xa_be_a64_chk_reg31_p(nth(3, ins)))):
                return errs
            else:
                return cons(("invalid 3-reg operand at #" + str(idx)), errs)
        elif al_equal(__xar_case_k, sym("add-r-lsl")) or al_equal(__xar_case_k, sym("add-r-lsr")) or al_equal(__xar_case_k, sym("add-r-asr")) or al_equal(__xar_case_k, sym("sub-r-lsl")) or al_equal(__xar_case_k, sym("sub-r-lsr")) or al_equal(__xar_case_k, sym("sub-r-asr")) or al_equal(__xar_case_k, sym("and-r-lsl")) or al_equal(__xar_case_k, sym("and-r-lsr")) or al_equal(__xar_case_k, sym("and-r-asr")) or al_equal(__xar_case_k, sym("orr-r-lsl")) or al_equal(__xar_case_k, sym("orr-r-lsr")) or al_equal(__xar_case_k, sym("orr-r-asr")) or al_equal(__xar_case_k, sym("eor-r-lsl")) or al_equal(__xar_case_k, sym("eor-r-lsr")) or al_equal(__xar_case_k, sym("eor-r-asr")):
            if (al_truthy(xa_be_a64_chk_reg31_p(nth(1, ins))) and
                al_truthy(xa_be_a64_chk_reg31_p(nth(2, ins))) and
                al_truthy(xa_be_a64_chk_reg31_p(nth(3, ins))) and
                al_truthy(xa_be_a64_chk_fx_p(nth(4, ins))) and
                (nth(4, ins) >= 0) and
                (nth(4, ins) <= 63)):
                return errs
            else:
                return cons(("invalid shifted 3-reg operand at #" + str(idx)), errs)
        elif al_equal(__xar_case_k, sym("cmp-r-lsl")) or al_equal(__xar_case_k, sym("cmp-r-lsr")) or al_equal(__xar_case_k, sym("cmp-r-asr")) or al_equal(__xar_case_k, sym("tst-r-lsl")) or al_equal(__xar_case_k, sym("tst-r-lsr")) or al_equal(__xar_case_k, sym("tst-r-asr")):
            if (al_truthy(xa_be_a64_chk_reg31_p(nth(1, ins))) and
                al_truthy(xa_be_a64_chk_reg31_p(nth(2, ins))) and
                al_truthy(xa_be_a64_chk_fx_p(nth(3, ins))) and
                (nth(3, ins) >= 0) and
                (nth(3, ins) <= 63)):
                return errs
            else:
                return cons(("invalid shifted cmp/tst operand at #" + str(idx)), errs)
        elif al_equal(__xar_case_k, sym("msub")) or al_equal(__xar_case_k, sym("madd")) or al_equal(__xar_case_k, sym("fmadd-d")) or al_equal(__xar_case_k, sym("fmadd-s")) or al_equal(__xar_case_k, sym("fmsub-d")) or al_equal(__xar_case_k, sym("fmsub-s")):
            if (al_truthy(xa_be_a64_chk_reg31_p(nth(1, ins))) and
                al_truthy(xa_be_a64_chk_reg31_p(nth(2, ins))) and
                al_truthy(xa_be_a64_chk_reg31_p(nth(3, ins))) and
                al_truthy(xa_be_a64_chk_reg31_p(nth(4, ins)))):
                return errs
            else:
                return cons(("invalid 4-reg operand at #" + str(idx)), errs)
        elif al_equal(__xar_case_k, sym("add-i")) or al_equal(__xar_case_k, sym("add-i12")) or al_equal(__xar_case_k, sym("sub-i")) or al_equal(__xar_case_k, sym("sub-i12")) or al_equal(__xar_case_k, sym("adds-i")) or al_equal(__xar_case_k, sym("adds-i12")) or al_equal(__xar_case_k, sym("subs-i")) or al_equal(__xar_case_k, sym("subs-i12")):
            if (al_truthy(xa_be_a64_chk_reg31_p(nth(1, ins))) and
                al_truthy(xa_be_a64_chk_reg31_p(nth(2, ins))) and
                al_truthy(xa_be_a64_chk_fx_p(nth(3, ins))) and
                (nth(3, ins) >= 0) and
                (nth(3, ins) <= 4095)):
                return errs
            else:
                return cons(("invalid imm12 operand at #" + str(idx)), errs)
        elif al_equal(__xar_case_k, sym("cmp-i")) or al_equal(__xar_case_k, sym("cmp-i12")) or al_equal(__xar_case_k, sym("cmn-i")) or al_equal(__xar_case_k, sym("cmn-i12")):
            if (al_truthy(xa_be_a64_chk_reg31_p(nth(1, ins))) and
                al_truthy(xa_be_a64_chk_fx_p(nth(2, ins))) and
                (nth(2, ins) >= 0) and
                (nth(2, ins) <= 4095)):
                return errs
            else:
                return cons(("invalid cmp-i operand at #" + str(idx)), errs)
        elif al_equal(__xar_case_k, sym("ccmp-i")):
            if (al_truthy(xa_be_a64_chk_reg31_p(nth(1, ins))) and
                al_truthy(xa_be_a64_chk_fx_p(nth(2, ins))) and
                (nth(2, ins) >= 0) and
                (nth(2, ins) <= 31) and
                al_truthy(xa_be_a64_chk_fx_p(nth(3, ins))) and
                (nth(3, ins) >= 0) and
                (nth(3, ins) <= 15) and
                al_truthy(xa_be_a64_chk_cc_p(nth(4, ins)))):
                return errs
            else:
                return cons(("invalid ccmp-i operand at #" + str(idx)), errs)
        elif al_equal(__xar_case_k, sym("ror-i32")):
            if (al_truthy(xa_be_a64_chk_reg31_p(nth(1, ins))) and
                al_truthy(xa_be_a64_chk_reg31_p(nth(2, ins))) and
                al_truthy(xa_be_a64_chk_fx_p(nth(3, ins))) and
                (nth(3, ins) >= 0) and
                (nth(3, ins) <= 31)):
                return errs
            else:
                return cons(("invalid ror-i32 operand at #" + str(idx)), errs)
        elif al_equal(__xar_case_k, sym("ror-i64")):
            if (al_truthy(xa_be_a64_chk_reg31_p(nth(1, ins))) and
                al_truthy(xa_be_a64_chk_reg31_p(nth(2, ins))) and
                al_truthy(xa_be_a64_chk_fx_p(nth(3, ins))) and
                (nth(3, ins) >= 0) and
                (nth(3, ins) <= 63)):
                return errs
            else:
                return cons(("invalid ror-i64 operand at #" + str(idx)), errs)
        elif al_equal(__xar_case_k, sym("and-bm")) or al_equal(__xar_case_k, sym("orr-bm")) or al_equal(__xar_case_k, sym("eor-bm")) or al_equal(__xar_case_k, sym("and-bm0")) or al_equal(__xar_case_k, sym("orr-bm0")) or al_equal(__xar_case_k, sym("eor-bm0")) or al_equal(__xar_case_k, sym("ubfm")) or al_equal(__xar_case_k, sym("sbfm")):
            if (al_truthy(xa_be_a64_chk_reg31_p(nth(1, ins))) and
                al_truthy(xa_be_a64_chk_reg31_p(nth(2, ins))) and
                al_truthy(xa_be_a64_chk_fx_p(nth(3, ins))) and
                (nth(3, ins) >= 0) and
                (nth(3, ins) <= 63) and
                al_truthy(xa_be_a64_chk_fx_p(nth(4, ins))) and
                (nth(4, ins) >= 0) and
                (nth(4, ins) <= 63)):
                return errs
            else:
                return cons(("invalid bitfield operand at #" + str(idx)), errs)
        elif al_equal(__xar_case_k, sym("tst-bm")) or al_equal(__xar_case_k, sym("tst-bm0")):
            if (al_truthy(xa_be_a64_chk_reg31_p(nth(1, ins))) and
                al_truthy(xa_be_a64_chk_fx_p(nth(2, ins))) and
                (nth(2, ins) >= 0) and
                (nth(2, ins) <= 63) and
                al_truthy(xa_be_a64_chk_fx_p(nth(3, ins))) and
                (nth(3, ins) >= 0) and
                (nth(3, ins) <= 63)):
                return errs
            else:
                return cons(("invalid tst-bm operand at #" + str(idx)), errs)
        elif al_equal(__xar_case_k, sym("csel")) or al_equal(__xar_case_k, sym("csinc")) or al_equal(__xar_case_k, sym("csinv")) or al_equal(__xar_case_k, sym("csneg")) or al_equal(__xar_case_k, sym("fcsel-d")):
            if (al_truthy(xa_be_a64_chk_reg31_p(nth(1, ins))) and
                al_truthy(xa_be_a64_chk_reg31_p(nth(2, ins))) and
                al_truthy(xa_be_a64_chk_reg31_p(nth(3, ins))) and
                al_truthy(xa_be_a64_chk_cc_p(nth(4, ins)))):
                return errs
            else:
                return cons(("invalid csel operand at #" + str(idx)), errs)
        elif al_equal(__xar_case_k, sym("cset")):
            if (al_truthy(xa_be_a64_chk_reg31_p(nth(1, ins))) and al_truthy(xa_be_a64_chk_cc_p(nth(2, ins)))):
                return errs
            else:
                return cons(("invalid cset operand at #" + str(idx)), errs)
        elif al_equal(__xar_case_k, sym("ldur-x")) or al_equal(__xar_case_k, sym("stur-x")) or al_equal(__xar_case_k, sym("ldur-w")) or al_equal(__xar_case_k, sym("stur-w")) or al_equal(__xar_case_k, sym("ldursw-x")) or al_equal(__xar_case_k, sym("ldur-h")) or al_equal(__xar_case_k, sym("stur-h")) or al_equal(__xar_case_k, sym("ldursh-x")) or al_equal(__xar_case_k, sym("ldur-b")) or al_equal(__xar_case_k, sym("stur-b")) or al_equal(__xar_case_k, sym("ldursb-x")) or al_equal(__xar_case_k, sym("ldur-d")) or al_equal(__xar_case_k, sym("stur-d")) or al_equal(__xar_case_k, sym("ldur-s")) or al_equal(__xar_case_k, sym("stur-s")) or al_equal(__xar_case_k, sym("ldur-q")) or al_equal(__xar_case_k, sym("stur-q")):
            if (al_truthy(xa_be_a64_chk_reg31_p(nth(1, ins))) and
                al_truthy(xa_be_a64_chk_reg31_p(nth(2, ins))) and
                al_truthy(xa_be_a64_chk_fx_p(nth(3, ins))) and
                (nth(3, ins) >= -256) and
                (nth(3, ins) <= 255)):
                return errs
            else:
                return cons(("invalid unscaled mem simm9 operand at #" + str(idx)), errs)
        elif al_equal(__xar_case_k, sym("ldr-x")) or al_equal(__xar_case_k, sym("str-x")) or al_equal(__xar_case_k, sym("ldr-w")) or al_equal(__xar_case_k, sym("str-w")) or al_equal(__xar_case_k, sym("ldrsw-x")) or al_equal(__xar_case_k, sym("ldr-h")) or al_equal(__xar_case_k, sym("str-h")) or al_equal(__xar_case_k, sym("ldrsh-x")) or al_equal(__xar_case_k, sym("ldr-b")) or al_equal(__xar_case_k, sym("str-b")) or al_equal(__xar_case_k, sym("ldrsb-x")) or al_equal(__xar_case_k, sym("ldr-d")) or al_equal(__xar_case_k, sym("str-d")) or al_equal(__xar_case_k, sym("ldr-s")) or al_equal(__xar_case_k, sym("str-s")) or al_equal(__xar_case_k, sym("ldr-q")) or al_equal(__xar_case_k, sym("str-q")):
            sc = (8 if (al_eq(op, sym("ldr-x")) or
                al_eq(op, sym("str-x")) or
                al_eq(op, sym("ldr-d")) or
                al_eq(op, sym("str-d"))) else (4 if (al_eq(op, sym("ldr-w")) or
                al_eq(op, sym("str-w")) or
                al_eq(op, sym("ldrsw-x")) or
                al_eq(op, sym("ldr-s")) or
                al_eq(op, sym("str-s"))) else (2 if (al_eq(op, sym("ldr-h")) or al_eq(op, sym("str-h")) or al_eq(op, sym("ldrsh-x"))) else (16 if (al_eq(op, sym("ldr-q")) or al_eq(op, sym("str-q"))) else 1))))
            if (al_truthy(xa_be_a64_chk_reg31_p(nth(1, ins))) and
                al_truthy(xa_be_a64_chk_reg31_p(nth(2, ins))) and
                al_truthy(xa_be_a64_chk_fx_p(nth(3, ins))) and
                (nth(3, ins) >= 0) and
                (nth(3, ins) <= al_wrap((4095 * sc))) and
                al_num_eq((nth(3, ins) % sc), 0)):
                return errs
            else:
                return cons(("invalid scaled mem operand at #" + str(idx)), errs)
        elif al_equal(__xar_case_k, sym("ldr-rx")) or al_equal(__xar_case_k, sym("str-rx")) or al_equal(__xar_case_k, sym("ldr-rw")) or al_equal(__xar_case_k, sym("str-rw")) or al_equal(__xar_case_k, sym("ldrsw-rx")) or al_equal(__xar_case_k, sym("ldr-rh")) or al_equal(__xar_case_k, sym("str-rh")) or al_equal(__xar_case_k, sym("ldrsh-rx")) or al_equal(__xar_case_k, sym("ldr-rb")) or al_equal(__xar_case_k, sym("str-rb")) or al_equal(__xar_case_k, sym("ldrsb-rx")) or al_equal(__xar_case_k, sym("ldr-rd")) or al_equal(__xar_case_k, sym("str-rd")) or al_equal(__xar_case_k, sym("ldr-rs")) or al_equal(__xar_case_k, sym("str-rs")) or al_equal(__xar_case_k, sym("ldr-rq")) or al_equal(__xar_case_k, sym("str-rq")):
            if (al_truthy(xa_be_a64_chk_reg31_p(nth(1, ins))) and
                al_truthy(xa_be_a64_chk_reg31_p(nth(2, ins))) and
                al_truthy(xa_be_a64_chk_reg31_p(nth(3, ins))) and
                al_truthy(xa_be_a64_chk_fx_p(nth(4, ins))) and
                (al_num_eq(nth(4, ins), 0) or al_num_eq(nth(4, ins), 1))):
                return errs
            else:
                return cons(("invalid reg-offset mem operand at #" + str(idx)), errs)
        else:
            return xa_be_a64_chk_one_inst_g2(ins, idx, errs, op)

# Dispatch group 2 of `xa-be-a64-chk-one-inst` covering the `stp-pre stp-off stp-d-off stp-q-off` through `v-movi0` arms, split out to
# respect the function size cap; it also holds the original fallback.
# local
def xa_be_a64_chk_one_inst_g2(ins, idx, errs, op):
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("stp-pre")) or al_equal(__xar_case_k, sym("stp-off")) or al_equal(__xar_case_k, sym("stp-d-off")) or al_equal(__xar_case_k, sym("stp-q-off")):
        if (al_truthy(xa_be_a64_chk_reg31_p(nth(1, ins))) and
            al_truthy(xa_be_a64_chk_reg31_p(nth(2, ins))) and
            al_truthy(xa_be_a64_chk_reg31_p(nth(3, ins))) and
            al_truthy(xa_be_a64_chk_fx_p(nth(4, ins))) and
            (nth(4, ins) >= -64) and
            (nth(4, ins) <= 63)):
            return errs
        else:
            return cons(("invalid stp pair operand at #" + str(idx)), errs)
    elif al_equal(__xar_case_k, sym("ldp-post")) or al_equal(__xar_case_k, sym("ldp-off")) or al_equal(__xar_case_k, sym("ldp-d-off")) or al_equal(__xar_case_k, sym("ldp-q-off")):
        if (al_truthy(xa_be_a64_chk_reg31_p(nth(1, ins))) and
            al_truthy(xa_be_a64_chk_reg31_p(nth(2, ins))) and
            (not al_equal(nth(1, ins), nth(2, ins))) and
            al_truthy(xa_be_a64_chk_reg31_p(nth(3, ins))) and
            al_truthy(xa_be_a64_chk_fx_p(nth(4, ins))) and
            (nth(4, ins) >= -64) and
            (nth(4, ins) <= 63)):
            return errs
        else:
            return cons(("invalid ldp pair operand at #" + str(idx)), errs)
    elif al_equal(__xar_case_k, sym("b")) or al_equal(__xar_case_k, sym("bl")):
        if (nth(1, ins) is None):
            return cons(("missing branch target at #" + str(idx)), errs)
        else:
            return errs
    elif al_equal(__xar_case_k, sym("bcond")):
        if (al_truthy(xa_be_a64_chk_cc_p(nth(1, ins))) and (not (nth(2, ins) is None))):
            return errs
        else:
            return cons(("invalid bcond operand at #" + str(idx)), errs)
    elif al_equal(__xar_case_k, sym("cbz")) or al_equal(__xar_case_k, sym("cbnz")):
        if (al_truthy(xa_be_a64_chk_gpr30_p(nth(1, ins))) and (not (nth(2, ins) is None))):
            return errs
        else:
            return cons(("invalid cbz/cbnz operand at #" + str(idx)), errs)
    elif al_equal(__xar_case_k, sym("tbz")) or al_equal(__xar_case_k, sym("tbnz")):
        if (al_truthy(xa_be_a64_chk_gpr30_p(nth(1, ins))) and
            al_truthy(xa_be_a64_chk_fx_p(nth(2, ins))) and
            (nth(2, ins) >= 0) and
            (nth(2, ins) <= 63) and
            (not (nth(3, ins) is None))):
            return errs
        else:
            return cons(("invalid tbz/tbnz operand at #" + str(idx)), errs)
    elif al_equal(__xar_case_k, sym("adr-lbl")):
        if (al_truthy(xa_be_a64_chk_reg31_p(nth(1, ins))) and (not (nth(2, ins) is None))):
            return errs
        else:
            return cons(("invalid adr-lbl operand at #" + str(idx)), errs)
    elif al_equal(__xar_case_k, sym("adr-lbl-add")):
        if (al_truthy(xa_be_a64_chk_gpr30_p(nth(1, ins))) and
            (not (nth(2, ins) is None)) and
            al_truthy(xa_be_a64_chk_fx_p(nth(3, ins))) and
            (nth(3, ins) >= 0) and
            (nth(3, ins) <= 7)):
            return errs
        else:
            return cons(("invalid adr-lbl-add operand at #" + str(idx)), errs)
    elif al_equal(__xar_case_k, sym("adr-ldr-x")):
        if (al_truthy(xa_be_a64_chk_gpr30_p(nth(1, ins))) and (not (nth(2, ins) is None))):
            return errs
        else:
            return cons(("invalid adr-ldr-x operand at #" + str(idx)), errs)
    elif al_equal(__xar_case_k, sym("adr-str-x")):
        if (al_truthy(xa_be_a64_chk_reg31_p(nth(1, ins))) and
            al_truthy(xa_be_a64_chk_gpr30_p(nth(2, ins))) and
            (not al_equal(nth(1, ins), nth(2, ins))) and
            (not (nth(3, ins) is None))):
            return errs
        else:
            return cons(("invalid adr-str-x operand at #" + str(idx)), errs)
    elif al_equal(__xar_case_k, sym("br")) or al_equal(__xar_case_k, sym("blr")) or al_equal(__xar_case_k, sym("msr-tpidr")) or al_equal(__xar_case_k, sym("mrs-tpidr")) or al_equal(__xar_case_k, sym("mrs-cntvct")) or al_equal(__xar_case_k, sym("dc-cvau")) or al_equal(__xar_case_k, sym("dc-cvac")) or al_equal(__xar_case_k, sym("dc-civac")) or al_equal(__xar_case_k, sym("dc-ivac")) or al_equal(__xar_case_k, sym("ic-ivau")) or al_equal(__xar_case_k, sym("mrs-ctr-el0")):
        if al_truthy(xa_be_a64_chk_reg31_p(nth(1, ins))):
            return errs
        else:
            return cons(("invalid single-reg operand at #" + str(idx)), errs)
    elif al_equal(__xar_case_k, sym("mrs-sysreg")) or al_equal(__xar_case_k, sym("msr-sysreg")):
        if (al_truthy(xa_be_a64_chk_reg31_p(nth(1, ins))) and
            al_truthy(xa_be_a64_chk_fx_p(nth(2, ins))) and
            (nth(2, ins) >= 0) and
            (nth(2, ins) <= 32767)):
            return errs
        else:
            return cons(("invalid sysreg operand at #" + str(idx)), errs)
    elif al_equal(__xar_case_k, sym("ret")) or al_equal(__xar_case_k, sym("nop")) or al_equal(__xar_case_k, sym("align8")) or al_equal(__xar_case_k, sym("align16")) or al_equal(__xar_case_k, sym("align32")) or al_equal(__xar_case_k, sym("dmb-oshld")) or al_equal(__xar_case_k, sym("dmb-osh")) or al_equal(__xar_case_k, sym("dmb-ishld")) or al_equal(__xar_case_k, sym("dmb-ish")) or al_equal(__xar_case_k, sym("dsb-ish")) or al_equal(__xar_case_k, sym("dsb-ishst")) or al_equal(__xar_case_k, sym("dsb-sy")) or al_equal(__xar_case_k, sym("isb")) or al_equal(__xar_case_k, sym("wfi")) or al_equal(__xar_case_k, sym("yield")) or al_equal(__xar_case_k, sym("clrex")):
        return errs
    elif al_equal(__xar_case_k, sym("svc")) or al_equal(__xar_case_k, sym("hvc")) or al_equal(__xar_case_k, sym("smc")) or al_equal(__xar_case_k, sym("brk")):
        if (al_truthy(xa_be_a64_chk_fx_p(nth(1, ins))) and (nth(1, ins) >= 0) and (nth(1, ins) <= 65535)):
            return errs
        else:
            return cons(("invalid svc/brk imm at #" + str(idx)), errs)
    elif al_equal(__xar_case_k, sym("v-add")) or al_equal(__xar_case_k, sym("v-sub")) or al_equal(__xar_case_k, sym("v-mul")) or al_equal(__xar_case_k, sym("v-mla")) or al_equal(__xar_case_k, sym("v-smin")) or al_equal(__xar_case_k, sym("v-smax")) or al_equal(__xar_case_k, sym("v-cmeq")) or al_equal(__xar_case_k, sym("v-cmgt")) or al_equal(__xar_case_k, sym("v-fadd")) or al_equal(__xar_case_k, sym("v-fsub")) or al_equal(__xar_case_k, sym("v-fmul")) or al_equal(__xar_case_k, sym("v-fdiv")) or al_equal(__xar_case_k, sym("v-fmla")) or al_equal(__xar_case_k, sym("v-fmls")) or al_equal(__xar_case_k, sym("v-fcmeq")) or al_equal(__xar_case_k, sym("v-fcmgt")) or al_equal(__xar_case_k, sym("v-orr")) or al_equal(__xar_case_k, sym("v-and")) or al_equal(__xar_case_k, sym("v-eor")) or al_equal(__xar_case_k, sym("v-bsl")):
        if (al_truthy(xa_be_a64_chk_v_arr_p(op, nth(1, ins))) and
            al_truthy(xa_be_a64_chk_reg31_p(nth(2, ins))) and
            al_truthy(xa_be_a64_chk_reg31_p(nth(3, ins))) and
            al_truthy(xa_be_a64_chk_reg31_p(nth(4, ins)))):
            return errs
        else:
            return cons(("invalid NEON 3-reg operand at #" + str(idx)), errs)
    elif al_equal(__xar_case_k, sym("v-smull-h8")) or al_equal(__xar_case_k, sym("v-smull2-h8")) or al_equal(__xar_case_k, sym("v-smull-s4")) or al_equal(__xar_case_k, sym("v-smull2-s4")) or al_equal(__xar_case_k, sym("v-addp-s4")) or al_equal(__xar_case_k, sym("v-sdot-s4")) or al_equal(__xar_case_k, sym("v-zip1-d")):
        if (al_truthy(xa_be_a64_chk_reg31_p(nth(1, ins))) and
            al_truthy(xa_be_a64_chk_reg31_p(nth(2, ins))) and
            al_truthy(xa_be_a64_chk_reg31_p(nth(3, ins)))):
            return errs
        else:
            return cons(("invalid signed-dot 3-reg operand at #" + str(idx)), errs)
    elif al_equal(__xar_case_k, sym("v-mov")) or al_equal(__xar_case_k, sym("v-fcvtl")) or al_equal(__xar_case_k, sym("v-fcvtl2")) or al_equal(__xar_case_k, sym("v-fcvtl-h")) or al_equal(__xar_case_k, sym("v-fcvtl2-h")) or al_equal(__xar_case_k, sym("v-fcvtn-h")) or al_equal(__xar_case_k, sym("v-fcvtn2-h")) or al_equal(__xar_case_k, sym("v-sxtl")) or al_equal(__xar_case_k, sym("v-addp-d")) or al_equal(__xar_case_k, sym("v-faddp-d")) or al_equal(__xar_case_k, sym("v-rev32")) or al_equal(__xar_case_k, sym("v-sha1h")) or al_equal(__xar_case_k, sym("v-sha1su1")) or al_equal(__xar_case_k, sym("v-sha256su0")) or al_equal(__xar_case_k, sym("v-saddlp-s4")):
        if (al_truthy(xa_be_a64_chk_reg31_p(nth(1, ins))) and
            al_truthy(xa_be_a64_chk_reg31_p(nth(2, ins)))):
            return errs
        else:
            return cons(("invalid NEON 2-reg operand at #" + str(idx)), errs)
    elif al_equal(__xar_case_k, sym("v-addv")) or al_equal(__xar_case_k, sym("v-sminv")) or al_equal(__xar_case_k, sym("v-smaxv")) or al_equal(__xar_case_k, sym("v-dup-gpr")) or al_equal(__xar_case_k, sym("v-fsqrt")):
        if (al_truthy(xa_be_a64_chk_v_arr_p(op, nth(1, ins))) and
            al_truthy(xa_be_a64_chk_reg31_p(nth(2, ins))) and
            al_truthy(xa_be_a64_chk_reg31_p(nth(3, ins)))):
            return errs
        else:
            return cons(("invalid NEON arrangement/register operand at #" + str(idx)), errs)
    elif al_equal(__xar_case_k, sym("v-ushr")) or al_equal(__xar_case_k, sym("v-usra")):
        if (al_truthy(xa_be_a64_chk_v_arr_p(op, nth(1, ins))) and
            al_truthy(xa_be_a64_chk_reg31_p(nth(2, ins))) and
            al_truthy(xa_be_a64_chk_reg31_p(nth(3, ins))) and
            al_truthy(xa_be_a64_chk_fx_p(nth(4, ins))) and
            (nth(4, ins) >= 1) and
            (nth(4, ins) <= xa_be_a64_v_arr_ebits(nth(1, ins)))):
            return errs
        else:
            return cons(("invalid NEON shift operand at #" + str(idx)), errs)
    elif al_equal(__xar_case_k, sym("v-dup-elt")):
        if (al_truthy(xa_be_a64_chk_v_arr_p(op, nth(1, ins))) and
            al_truthy(xa_be_a64_chk_reg31_p(nth(2, ins))) and
            al_truthy(xa_be_a64_chk_reg31_p(nth(3, ins))) and
            al_truthy(xa_be_a64_chk_v_lane_p(xa_be_a64_v_arr_ebits(nth(1, ins)), nth(4, ins)))):
            return errs
        else:
            return cons(("invalid NEON dup-element operand at #" + str(idx)), errs)
    elif al_equal(__xar_case_k, sym("v-dup-s")) or al_equal(__xar_case_k, sym("v-dup-d")) or al_equal(__xar_case_k, sym("v-umov-b")) or al_equal(__xar_case_k, sym("v-umov-h")) or al_equal(__xar_case_k, sym("v-umov-s")) or al_equal(__xar_case_k, sym("v-umov-d")) or al_equal(__xar_case_k, sym("v-smov-b")) or al_equal(__xar_case_k, sym("v-smov-h")) or al_equal(__xar_case_k, sym("v-smov-s")):
        if (al_truthy(xa_be_a64_chk_reg31_p(nth(1, ins))) and
            al_truthy(xa_be_a64_chk_reg31_p(nth(2, ins))) and
            al_truthy(xa_be_a64_chk_v_lane_p((lambda __xar_k: (8 if al_equal(__xar_k, sym("v-umov-b")) or al_equal(__xar_k, sym("v-smov-b")) else (16 if al_equal(__xar_k, sym("v-umov-h")) or al_equal(__xar_k, sym("v-smov-h")) else (32 if al_equal(__xar_k, sym("v-dup-s")) or al_equal(__xar_k, sym("v-umov-s")) or al_equal(__xar_k, sym("v-smov-s")) else 64))))(op), nth(3, ins)))):
            return errs
        else:
            return cons(("invalid NEON lane-move operand at #" + str(idx)), errs)
    elif al_equal(__xar_case_k, sym("v-movi0")):
        if al_truthy(xa_be_a64_chk_reg31_p(nth(1, ins))):
            return errs
        else:
            return cons(("invalid NEON movi operand at #" + str(idx)), errs)
    elif al_equal(__xar_case_k, sym("fmov-di")):
        if (al_truthy(xa_be_a64_chk_reg31_p(nth(1, ins))) and
            al_truthy(xa_be_a64_chk_fx_p(nth(2, ins))) and
            (nth(2, ins) >= 0) and
            (nth(2, ins) <= 255)):
            return errs
        else:
            return cons(("invalid fmov immediate operand at #" + str(idx)), errs)
    else:
        return cons(("unknown A64 mnemonic at #" + str(idx) + ": " + str(op)), errs)

# Whether `arr` is a NEON arrangement symbol the vector mnemonic `op` accepts (the encodable forms of
# xa-be-a64-inst-word: FP ops s2/s4/d2, MUL/MLA no d2, across-lanes no s2/d2, ORR b8/b16).
def xa_be_a64_chk_v_arr_p(op, arr):
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("v-fmls")):
        return (al_eq(arr, sym("s4")) or al_eq(arr, sym("d2")))
    elif al_equal(__xar_case_k, sym("v-fadd")) or al_equal(__xar_case_k, sym("v-fsub")) or al_equal(__xar_case_k, sym("v-fmul")) or al_equal(__xar_case_k, sym("v-fdiv")) or al_equal(__xar_case_k, sym("v-fsqrt")) or al_equal(__xar_case_k, sym("v-fmla")) or al_equal(__xar_case_k, sym("v-fcmeq")) or al_equal(__xar_case_k, sym("v-fcmgt")):
        return (al_eq(arr, sym("s2")) or (al_eq(arr, sym("s4")) or al_eq(arr, sym("d2"))))
    elif al_equal(__xar_case_k, sym("v-mul")) or al_equal(__xar_case_k, sym("v-mla")) or al_equal(__xar_case_k, sym("v-smin")) or al_equal(__xar_case_k, sym("v-smax")):
        return (
            al_eq(arr, sym("b8")) or
            (
                al_eq(arr, sym("b16")) or
                (
                    al_eq(arr, sym("h4")) or
                    (al_eq(arr, sym("h8")) or (al_eq(arr, sym("s2")) or al_eq(arr, sym("s4"))))
                )
            )
        )
    elif al_equal(__xar_case_k, sym("v-addv")) or al_equal(__xar_case_k, sym("v-sminv")) or al_equal(__xar_case_k, sym("v-smaxv")):
        return (
            al_eq(arr, sym("b8")) or
            (
                al_eq(arr, sym("b16")) or
                (al_eq(arr, sym("h4")) or (al_eq(arr, sym("h8")) or al_eq(arr, sym("s4"))))
            )
        )
    elif al_equal(__xar_case_k, sym("v-orr")) or al_equal(__xar_case_k, sym("v-and")) or al_equal(__xar_case_k, sym("v-eor")) or al_equal(__xar_case_k, sym("v-bsl")):
        return (al_eq(arr, sym("b8")) or al_eq(arr, sym("b16")))
    else:
        return (
            al_eq(arr, sym("b8")) or
            (
                al_eq(arr, sym("b16")) or
                (
                    al_eq(arr, sym("h4")) or
                    (
                        al_eq(arr, sym("h8")) or
                        (al_eq(arr, sym("s2")) or (al_eq(arr, sym("s4")) or al_eq(arr, sym("d2"))))
                    )
                )
            )
        )

# Whether `idx` is a valid lane index of a 128-bit register for `ebits`-wide elements (compared directly against
# the last lane, so no product can wrap).
def xa_be_a64_chk_v_lane_p(ebits, idx):
    return (
        (
            al_bool((idx >= 0)) and
            al_bool((idx <= (lambda __xar_k: (15 if al_equal(__xar_k, 8) else (7 if al_equal(__xar_k, 16) else (3 if al_equal(__xar_k, 32) else (1 if al_equal(__xar_k, 64) else -1)))))(ebits)))
        )
        if al_truthy(xa_be_a64_chk_fx_p(idx))
        else None
    )

# Detect negative `[x29 - k]` frame accesses or `sub x29` instructions (illegal in frameless leaves).
def xa_be_a64_chk_neg_fp_p(ins):
    if (not pairp(ins)):
        return None
    else:
        op = head(ins)
        return al_or(
            (
                (
                    (al_bool((nth(3, ins) < 0)) if al_truthy(xa_be_a64_chk_fx_p(nth(3, ins))) else None)
                    if al_equal(nth(2, ins), 29)
                    else None
                )
                if (al_eq(op, sym("ldur-x")) or
                    al_eq(op, sym("stur-x")) or
                    al_eq(op, sym("ldur-w")) or
                    al_eq(op, sym("stur-w")) or
                    al_eq(op, sym("ldursw-x")) or
                    al_eq(op, sym("ldur-h")) or
                    al_eq(op, sym("stur-h")) or
                    al_eq(op, sym("ldursh-x")) or
                    al_eq(op, sym("ldur-b")) or
                    al_eq(op, sym("stur-b")) or
                    al_eq(op, sym("ldursb-x")) or
                    al_eq(op, sym("ldur-d")) or
                    al_eq(op, sym("stur-d")) or
                    al_eq(op, sym("ldur-s")) or
                    al_eq(op, sym("stur-s")) or
                    al_eq(op, sym("ldur-q")) or
                    al_eq(op, sym("stur-q")))
                else None
            ),
            lambda: al_or(
                (
                    (
                        (al_bool((nth(4, ins) < 0)) if al_truthy(xa_be_a64_chk_fx_p(nth(4, ins))) else None)
                        if al_equal(nth(3, ins), 29)
                        else None
                    )
                    if (al_eq(op, sym("stp-off")) or
                        al_eq(op, sym("ldp-off")) or
                        al_eq(op, sym("stp-d-off")) or
                        al_eq(op, sym("ldp-d-off")) or
                        al_eq(op, sym("stp-q-off")) or
                        al_eq(op, sym("ldp-q-off")))
                    else None
                ),
                lambda: ((al_eq(op, sym("sub-i")) or al_eq(op, sym("sub-i12"))) and al_equal(nth(2, ins), 29))
            )
        )

# Scan an emitted AArch64 IR list for negative `x29` frame accesses to trigger 2-pass frameless retry.
def xa_be_a64_ir_uses_neg_fp_p(ir):
    if (ir is None):
        return None
    elif al_truthy(xa_be_a64_chk_neg_fp_p(head(ir))):
        return True
    else:
        return xa_be_a64_ir_uses_neg_fp_p(tail(ir))

# Track constant `movz`/`movk` values loaded into `x16` so the checker can verify the `[x29 - 8]` GC slot count.
def xa_be_a64_chk_update_x16(ins, cur_x16):
    op = (head(ins) if pairp(ins) else None)
    if (al_eq(op, sym("movz")) and
        al_equal(nth(1, ins), 16) and
        numberp(nth(2, ins)) and
        (not f64p(nth(2, ins))) and
        numberp(nth(3, ins)) and
        (not f64p(nth(3, ins)))):
        return (nth(2, ins) * (lambda __xar_k: (1 if al_equal(__xar_k, 0) else (65536 if al_equal(__xar_k, 1) else (4294967296 if al_equal(__xar_k, 2) else 281474976710656))))(nth(3, ins)))
    elif (al_eq(op, sym("movk")) and
        al_equal(nth(1, ins), 16) and
        numberp(cur_x16) and
        (not f64p(cur_x16)) and
        numberp(nth(2, ins)) and
        (not f64p(nth(2, ins))) and
        numberp(nth(3, ins)) and
        (not f64p(nth(3, ins)))):
        return (cur_x16 + (nth(2, ins) * (lambda __xar_k: (1 if al_equal(__xar_k, 0) else (65536 if al_equal(__xar_k, 1) else (4294967296 if al_equal(__xar_k, 2) else 281474976710656))))(nth(3, ins))))
    elif (al_eq(op, sym("movn")) and al_equal(nth(1, ins), 16)):
        return -1
    elif ((al_eq(op, sym("mov-rr")) or
            al_eq(op, sym("ldr-x")) or
            al_eq(op, sym("ldur-x")) or
            al_eq(op, sym("add-i")) or
            al_eq(op, sym("sub-i")) or
            al_eq(op, sym("add-r")) or
            al_eq(op, sym("sub-r")) or
            al_eq(op, sym("adr-lbl")) or
            al_eq(op, sym("adr-lbl-add")) or
            al_eq(op, sym("adr-ldr-x"))) and
        al_equal(nth(1, ins), 16)):
        return None
    elif (al_eq(op, sym("adr-str-x")) and al_equal(nth(2, ins), 16)):
        return None
    else:
        return cur_x16

# Compute `acc * 2^k` tail-recursively using exact integer arithmetic for AArch64 immediate decoding.
def xa_be_a64_chk_pow2(k, acc):
    if (k <= 0):
        return acc
    else:
        return xa_be_a64_chk_pow2(al_wrap((k - 1)), (acc * 2))

# Replicate an `esize`-bit bitmask pattern across a 64-bit unsigned integer starting at bit offset `shift`.
def xa_be_a64_chk_rep_bm(pat, esize, shift, acc):
    if (shift >= 64):
        return acc
    else:
        return xa_be_a64_chk_rep_bm(pat, esize, al_wrap((shift + esize)), (acc + (pat * xa_be_a64_chk_pow2(shift, 1))))

# Decode an AArch64 logical bitmask immediate `(n-bit immr imms)` into its exact unsigned 64-bit value, or nil if invalid.
def xa_be_a64_chk_decode_bm(n_bit, immr, imms):
    if (not (numberp(immr) and
        (not f64p(immr)) and
        (immr >= 0) and
        (immr <= 63) and
        numberp(imms) and
        (not f64p(imms)) and
        (imms >= 0) and
        (imms <= 63))):
        return None
    else:
        esize = (64 if al_num_eq(n_bit, 1) else (32 if (imms < 32) else (16 if (imms < 48) else (8 if (imms < 56) else (4 if (imms < 60) else (2 if (imms < 62) else 0))))))
        mask = al_wrap((esize - 1))
        s = (imms & mask)
        r = (immr & mask)
        if (al_num_eq(esize, 0) or (s >= mask)):
            return None
        else:
            ones = (xa_be_a64_chk_pow2(al_wrap((s + 1)), 1) - 1)
            elem = (
                ones
                if al_num_eq(r, 0)
                else (
                    lambda pr:
                        (
                            lambda lo:
                                (lambda hi: ((lo * xa_be_a64_chk_pow2(al_wrap((esize - r)), 1)) + hi))(al_div((ones - lo), pr))
                        )((ones % pr))
                )(xa_be_a64_chk_pow2(r, 1))
            )
            if al_num_eq(esize, 64):
                return elem
            else:
                return xa_be_a64_chk_rep_bm(elem, esize, 0, 0)

# Track a constant materialized into `x17` by `movz`/`movk`/`movn`/`orr-bm`/`orr-bm0`, returning the updated unsigned value or nil.
def xa_be_a64_chk_update_x17(ins, cur):
    if (not pairp(ins)):
        return None
    else:
        op = head(ins)
        if (al_eq(op, sym("movz")) and
            al_equal(nth(1, ins), 17) and
            numberp(nth(2, ins)) and
            (not f64p(nth(2, ins))) and
            numberp(nth(3, ins)) and
            (not f64p(nth(3, ins)))):
            return (nth(2, ins) * (lambda __xar_k: (1 if al_equal(__xar_k, 0) else (65536 if al_equal(__xar_k, 1) else (4294967296 if al_equal(__xar_k, 2) else 281474976710656))))(nth(3, ins)))
        elif (al_eq(op, sym("movn")) and
            al_equal(nth(1, ins), 17) and
            numberp(nth(2, ins)) and
            (not f64p(nth(2, ins))) and
            numberp(nth(3, ins)) and
            (not f64p(nth(3, ins)))):
            return (18446744073709551615 - (nth(2, ins) * (lambda __xar_k: (1 if al_equal(__xar_k, 0) else (65536 if al_equal(__xar_k, 1) else (4294967296 if al_equal(__xar_k, 2) else 281474976710656))))(nth(3, ins))))
        elif (al_eq(op, sym("movk")) and
            al_equal(nth(1, ins), 17) and
            (not (cur is None)) and
            numberp(nth(2, ins)) and
            (not f64p(nth(2, ins))) and
            numberp(nth(3, ins)) and
            (not f64p(nth(3, ins)))):
            s = (lambda __xar_k: (1 if al_equal(__xar_k, 0) else (65536 if al_equal(__xar_k, 1) else (4294967296 if al_equal(__xar_k, 2) else 281474976710656))))(nth(3, ins))
            old_lane = (al_div((cur - (cur % s)), s) % 65536)
            return ((cur - (old_lane * s)) + (nth(2, ins) * s))
        elif (al_eq(op, sym("orr-bm")) and al_equal(nth(1, ins), 17) and al_equal(nth(2, ins), 31)):
            return xa_be_a64_chk_decode_bm(1, nth(3, ins), nth(4, ins))
        elif (al_eq(op, sym("orr-bm0")) and al_equal(nth(1, ins), 17) and al_equal(nth(2, ins), 31)):
            return xa_be_a64_chk_decode_bm(0, nth(3, ins), nth(4, ins))
        else:
            return None

# Match the tail of a frame-sized AArch64 entry stack guard (`adds-r 16 16 17; bcond "cs" "rt_sb_stack_err";
# cmp-sp 31 16; bcond "ls" "rt_sb_stack_err"; (lbl lok)`) with `x17 >= max(4097, min-frame)`.
def xa_be_a64_chk_guard_tail_p(xs, fuel, lok, min_frame, cur_x17):
    if ((xs is None) or (fuel <= 0)):
        return None
    elif (pairp(tail(xs)) and
        pairp(tail(tail(xs))) and
        pairp(tail(tail(tail(xs)))) and
        pairp(tail(tail(tail(tail(xs))))) and
        al_equal(head(xs), [sym("adds-r"), 16, 16, 17]) and
        al_equal(nth(1, xs), [sym("bcond"), "cs", "rt_sb_stack_err"]) and
        al_equal(nth(2, xs), [sym("cmp-sp"), 31, 16]) and
        al_equal(nth(3, xs), [sym("bcond"), "ls", "rt_sb_stack_err"]) and
        al_equal(nth(4, xs), [sym("lbl"), lok]) and
        (not (cur_x17 is None)) and
        (cur_x17 > 4096) and
        (cur_x17 >= min_frame)):
        return True
    else:
        nx17 = xa_be_a64_chk_update_x17(head(xs), cur_x17)
        if (nx17 is None):
            return None
        else:
            return xa_be_a64_chk_guard_tail_p(tail(xs), al_wrap((fuel - 1)), lok, min_frame, nx17)

# Check whether `xs` begins with a valid `[x28 + 504]` stack guard covering `min-frame` bytes (fast 3-inst guard
# only for frames <= 4096 B; frame-sized guard with verified size and matching skip target otherwise).
def xa_be_a64_chk_guard_at_p(xs, min_frame):
    return (
        (
            (
                (
                    (
                        True
                        if ((min_frame <= 4096) and
                            al_equal(nth(1, xs), [sym("cmp-sp"), 31, 16]) and
                            al_equal(nth(2, xs), [sym("bcond"), "ls", "rt_sb_stack_err"]))
                        else (
                            (
                                (
                                    xa_be_a64_chk_guard_tail_p(tail(tail(xs)), 5, nth(2, nth(1, xs)), min_frame, None)
                                    if al_equal(nth(1, nth(1, xs)), 16)
                                    else None
                                )
                                if al_eq(head(nth(1, xs)), sym("cbz"))
                                else None
                            )
                            if pairp(nth(1, xs))
                            else None
                        )
                    )
                    if al_equal(head(xs), [sym("ldr-x"), 16, 28, 504])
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

# Single-pass IR scanner verifying instruction legality, `[x28+504]` stack guard, `stp`/`mov x29, sp` order,
# counted `[x29-8]` header value, negative-fp accesses, and local label definitions/references.
def xa_be_a64_chk_scan_loop(xs, idx, has_guard, has_stp, has_movfp, x16_val, n_hdr, uses_neg_fp, defined_lbls, ref_lbls, errs, min_frame):
    if (xs is None):
        return [has_guard, has_stp, has_movfp, n_hdr, defined_lbls, ref_lbls, errs, uses_neg_fp]
    else:
        ins = head(xs)
        op = (head(ins) if pairp(ins) else None)
        e1 = xa_be_a64_chk_one_inst(ins, idx, errs)
        hg1 = (has_guard if al_truthy(has_guard) else xa_be_a64_chk_guard_at_p(xs, min_frame))
        hstp = (has_stp if al_truthy(has_stp) else al_equal(ins, [sym("stp-pre"), 29, 30, 31, -2]))
        hmfp = (
            has_movfp
            if al_truthy(has_movfp)
            else (al_equal(ins, [sym("mov-rr"), 29, 31]) if al_truthy(has_stp) else None)
        )
        unfp = (uses_neg_fp if al_truthy(uses_neg_fp) else xa_be_a64_chk_neg_fp_p(ins))
        nx16 = xa_be_a64_chk_update_x16(ins, x16_val)
        n1 = (n_hdr if (not (n_hdr is None)) else (0 if al_equal(ins, [sym("stur-x"), 31, 29, -8]) else (x16_val if (al_equal(ins, [sym("stur-x"), 16, 29, -8]) and numberp(x16_val)) else (0 if (al_eq(op, sym("stp-off")) and
            al_equal(nth(3, ins), 29) and
            al_equal(nth(4, ins), -2) and
            al_equal(nth(2, ins), 31)) else (x16_val if (al_eq(op, sym("stp-off")) and
            al_equal(nth(3, ins), 29) and
            al_equal(nth(4, ins), -2) and
            al_equal(nth(2, ins), 16) and
            numberp(x16_val)) else None)))))
        dl1 = (map_put(defined_lbls, nth(1, ins), True) if al_eq(op, sym("lbl")) else defined_lbls)
        rl1 = (cons(nth(1, ins), ref_lbls) if (al_eq(op, sym("b")) or al_eq(op, sym("bl"))) else (cons(nth(2, ins), ref_lbls) if (al_eq(op, sym("bcond")) or al_eq(op, sym("cbz")) or al_eq(op, sym("cbnz"))) else (cons(nth(3, ins), ref_lbls) if (al_eq(op, sym("tbz")) or al_eq(op, sym("tbnz"))) else ref_lbls)))
        return xa_be_a64_chk_scan_loop(tail(xs), al_wrap((idx + 1)), hg1, hstp, hmfp, nx16, n1, unfp, dl1, rl1, e1, min_frame)

# Verify that every numeric or `.La_*` local branch target referenced in the IR is defined.
def xa_be_a64_chk_local_refs(refs, defined_lbls, errs):
    if (refs is None):
        return errs
    else:
        lbl = head(refs)
        if ((numberp(lbl) or (stringp(lbl) and (al_len(lbl) >= 4) and al_equal(al_sub(lbl, 0, 4), ".La_"))) and
            (not (lbl in defined_lbls))):
            return xa_be_a64_chk_local_refs(tail(refs), defined_lbls, cons(("undefined local A64 label: " + str(lbl)), errs))
        else:
            return xa_be_a64_chk_local_refs(tail(refs), defined_lbls, errs)

# Run post-emission structural verification on a compiled AArch64 IR function with an explicit minimum guard size.
def xa_be_a64_check_ir_full(a64_ir_list, counted_p, n_gc_slots, noguard_p, min_frame):
    if ((a64_ir_list is None) or
        (not pairp(head(a64_ir_list))) or
        (not al_eq(head(head(a64_ir_list)), sym("lbl")))):
        return cons(None, ["a64-ir-list must start with (lbl fn-lbl)"])
    else:
        sr = xa_be_a64_chk_scan_loop(a64_ir_list, 0, None, None, None, None, None, None, {}, None, None, min_frame)
        has_guard = nth(0, sr)
        has_stp = nth(1, sr)
        has_movfp = nth(2, sr)
        n_hdr = nth(3, sr)
        def_lbls = nth(4, sr)
        ref_lbls = nth(5, sr)
        e0 = nth(6, sr)
        uses_neg_fp = nth(7, sr)
        e1 = (
            e0
            if (al_truthy(noguard_p) or al_truthy(has_guard))
            else cons("missing entry stack guard ([x28 + 504])", e0)
        )
        e1b = (
            cons("frameless function accesses negative [x29 - k] frame offset", e1)
            if (al_truthy(uses_neg_fp) and (not (al_truthy(has_stp) and al_truthy(has_movfp))))
            else e1
        )
        e2 = (
            (cons("counted frame missing stp x29,x30,[sp,#-16]!; mov x29,sp", e1b) if (not (al_truthy(has_stp) and al_truthy(has_movfp))) else (cons("counted frame [x29-8] header missing or smaller than n-gc-slots", e1b) if ((n_hdr is None) or (n_hdr < n_gc_slots)) else e1b))
            if al_truthy(counted_p)
            else e1b
        )
        e3 = xa_be_a64_chk_local_refs(ref_lbls, def_lbls, e2)
        final_errs = reverse(e3)
        return cons(al_bool((final_errs is None)), final_errs)

# Run post-emission structural verification on a compiled AArch64 IR function.
def xa_be_a64_check_ir_opts(a64_ir_list, counted_p, n_gc_slots, noguard_p):
    return xa_be_a64_check_ir_full(a64_ir_list, counted_p, n_gc_slots, noguard_p, 0)

# Run post-emission AArch64 IR verification with stack-guard checking enabled.
def xa_be_a64_check_ir(a64_ir_list, counted_p, n_gc_slots):
    return xa_be_a64_check_ir_opts(a64_ir_list, counted_p, n_gc_slots, None)

