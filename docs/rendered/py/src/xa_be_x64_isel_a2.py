# [Alien pure view (python) | 76 fns, 0 structs | 0 effectful]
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
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Lower indexed `l.loadx` without forced zero-extension via `xa-be-x64-emit-loadx-ex`.
def xa_be_x64_emit_loadx(dst_xloc, args, dty, loc_map, vmap, fr, data_map, st):
    return xa_be_x64_emit_loadx_ex(dst_xloc, args, dty, None, loc_map, vmap, fr, data_map, st)

# Lower indexed l.storex using direct x86-64 SIB stores (scales 1/4/8) when legal, else clean address calc.
def xa_be_x64_emit_storex(args, valtbl, loc_map, vmap, fr, data_map, st):
    has_ty = (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")))
    rem = (tail(args) if al_truthy(has_ty) else args)
    op_base = nth(0, rem)
    op_idx = nth(1, rem)
    nrem = xa_list_len(rem)
    op_val = head(reverse(rem))
    vty = xa_air_v_op_type(op_val, valtbl)
    mty = str((xa_air_v_op_arg1(head(args)) if al_truthy(has_ty) else (vty if (not (vty is None)) else "i64")))
    op_sc = (nth(2, rem) if (nrem >= 4) else None)
    op_disp = (nth(3, rem) if (nrem >= 5) else None)
    v_var_p = al_eq(xa_air_v_op_tag(op_val), sym("var"))
    v_xloc = (
        xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_val), loc_map, vmap, fr)
        if al_truthy(v_var_p)
        else None
    )
    vg = (xa_be_x64_op_gpr_id(v_xloc) if al_truthy(v_var_p) else -1)
    bg = (
        xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_base), loc_map, vmap, fr))
        if al_eq(xa_air_v_op_tag(op_base), sym("var"))
        else -1
    )
    ig = (
        xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_idx), loc_map, vmap, fr))
        if al_eq(xa_air_v_op_tag(op_idx), sym("var"))
        else -1
    )
    sc_val = xa_be_x64_imm_scale(op_sc)
    disp_val = xa_be_x64_sib_disp_val(op_disp)
    sib_both = xa_be_x64_sib_regs_ok_p(bg, ig)
    sib_load_idx = (
        al_bool((not al_truthy(sib_both))) and
        (
            al_bool((bg >= 0)) and
            (
                al_bool((not al_num_eq(bg, 11))) and
                (al_bool((ig < 0)) and (al_bool((vg >= 0)) and al_bool((not al_num_eq(vg, 11)))))
            )
        )
    )
    sib_load_base = (
        al_bool((not al_truthy(sib_both))) and
        (
            al_bool((bg < 0)) and
            (
                al_bool((ig >= 0)) and
                (
                    al_bool((not al_num_eq(ig, 11))) and
                    (
                        al_bool((not al_num_eq((ig & 7), 4))) and
                        (al_bool((vg >= 0)) and al_bool((not al_num_eq(vg, 11))))
                    )
                )
            )
        )
    )
    sib_ok = (
        (
            sib_both
            if al_truthy(sib_both)
            else (sib_load_idx if al_truthy(sib_load_idx) else sib_load_base)
        )
        if (not (disp_val is None))
        else None
    )
    sib_op = (45 if (al_truthy(sib_ok) and
        al_num_eq(sc_val, 8) and
        (al_equal(mty, "i64") or al_equal(mty, "val") or al_equal(mty, "ptr"))) else (188 if (al_truthy(sib_ok) and al_num_eq(sc_val, 1) and al_truthy(xa_be_x64_w64_p(mty))) else (43 if (al_truthy(sib_ok) and al_num_eq(sc_val, 4) and al_equal(mty, "i32")) else (248 if (al_truthy(sib_ok) and al_num_eq(sc_val, 1) and al_equal(mty, "i32")) else (41 if (al_truthy(sib_ok) and al_num_eq(sc_val, 1) and al_equal(mty, "i8")) else 0)))))
    if (sib_op > 0):
        if al_truthy(sib_load_idx):
            __th_1 = st
            __th_2 = xa_be_x64_load_op_gpr(op_idx, 11, loc_map, vmap, fr, None, data_map, __th_1)
            return xa_be_x64_emit(
                ([sib_op, bg, 11, vg] if al_num_eq(disp_val, 0) else [sib_op, bg, 11, vg, disp_val]),
                __th_2
            )
        elif al_truthy(sib_load_base):
            __th_1 = st
            __th_2 = xa_be_x64_load_op_gpr(op_base, 11, loc_map, vmap, fr, None, data_map, __th_1)
            return xa_be_x64_emit(
                ([sib_op, 11, ig, vg] if al_num_eq(disp_val, 0) else [sib_op, 11, ig, vg, disp_val]),
                __th_2
            )
        elif (vg >= 0):
            return xa_be_x64_emit(
                ([sib_op, bg, ig, vg] if al_num_eq(disp_val, 0) else [sib_op, bg, ig, vg, disp_val]),
                st
            )
        else:
            __th_1 = st
            __th_2 = xa_be_x64_load_op_gpr(op_val, 11, loc_map, vmap, fr, None, data_map, __th_1)
            return xa_be_x64_emit(
                ([sib_op, bg, ig, 11] if al_num_eq(disp_val, 0) else [sib_op, bg, ig, 11, disp_val]),
                __th_2
            )
    elif ((al_equal(mty, "f64") or al_equal(mty, "f32")) and
        al_truthy(v_var_p) and
        (vg < 0) and
        al_truthy(sib_both) and
        (not (disp_val is None)) and
        al_truthy(xa_be_x64_lea_scale_p(sc_val))):
        return xa_be_x64_store_to_mem(
            mty,
            11,
            disp_val,
            op_val,
            None,
            loc_map,
            vmap,
            fr,
            data_map,
            xa_be_x64_emit_lea_scaled(bg, ig, sc_val, st)
        )
    elif ((al_equal(mty, "f64") or al_equal(mty, "f32")) and al_truthy(v_var_p) and (vg < 0)):
        __th_1 = st
        __th_2 = xa_be_x64_emit_idx_addr_clean(
            11,
            op_base,
            op_idx,
            op_sc,
            op_disp,
            loc_map,
            vmap,
            fr,
            data_map,
            __th_1
        )
        return xa_be_x64_store_to_mem(mty, 11, 0, op_val, None, loc_map, vmap, fr, data_map, __th_2)
    elif ((vg >= 0) and
        (not al_num_eq(vg, 11)) and
        al_truthy(sib_both) and
        (not (disp_val is None)) and
        al_truthy(xa_be_x64_lea_scale_p(sc_val)) and
        (al_equal(mty, "i64") or
            al_equal(mty, "val") or
            al_equal(mty, "ptr") or
            al_equal(mty, "i32") or
            al_equal(mty, "i16"))):
        return xa_be_x64_store_to_mem(
            mty,
            11,
            disp_val,
            op_val,
            None,
            loc_map,
            vmap,
            fr,
            data_map,
            xa_be_x64_emit_lea_scaled(bg, ig, sc_val, st)
        )
    else:
        areg = xa_be_x64_pick_gpr_temp(([vg] if (vg >= 0) else None))
        tmp0 = xa_be_x64_fr_tmp0(fr)
        __th_1 = st
        __th_2 = xa_be_x64_emit([3, 5, tmp0, areg], __th_1)
        __th_3 = xa_be_x64_emit_idx_addr_clean(
            areg,
            op_base,
            op_idx,
            op_sc,
            op_disp,
            loc_map,
            vmap,
            fr,
            data_map,
            __th_2
        )
        __th_4 = xa_be_x64_store_to_mem(mty, areg, 0, op_val, None, loc_map, vmap, fr, data_map, __th_3)
        return xa_be_x64_emit([2, areg, 5, tmp0], __th_4)

# Lower l.store.wb: store the value, fast-skip fixnums/nil and nursery-only writes with no
# active arena, and call rt_rem_slot only for old-gen or arena-active heap pointer writes.
def xa_be_x64_emit_store_wb(args, loc_map, vmap, fr, data_map, st):
    has_ty = (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")))
    rem = (tail(args) if al_truthy(has_ty) else args)
    op_base = nth(0, rem)
    op_off = nth(1, rem)
    op_val = nth(2, rem)
    v_var_p = al_eq(xa_air_v_op_tag(op_val), sym("var"))
    vg = (
        xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_val), loc_map, vmap, fr))
        if al_truthy(v_var_p)
        else -1
    )
    tmp0 = xa_be_x64_fr_tmp0(fr)
    lskip_r = xa_be_x64_new_lbl(".Lwbs_", st)
    lskip = head(lskip_r)
    lcall_r = xa_be_x64_new_lbl(".Lwbc_", tail(lskip_r))
    lcall = head(lcall_r)
    st0 = tail(lcall_r)
    st1 = (
        (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                xa_be_x64_emit([2, 6, 5, tmp0], __th_3)
                        )(xa_be_x64_emit_addr_add(7, op_base, op_off, loc_map, vmap, fr, data_map, __th_2))
                )(xa_be_x64_emit([3, 5, tmp0, 7], __th_1))
        )(st0)
        if al_num_eq(vg, 7)
        else (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_x64_load_op_gpr(op_val, 6, loc_map, vmap, fr, None, data_map, __th_2)
                )(xa_be_x64_emit_addr_add(7, op_base, op_off, loc_map, vmap, fr, data_map, __th_1))
        )(st0)
    )
    __th_1 = st1
    __th_2 = xa_be_x64_emit([3, 7, 0, 6], __th_1)
    __th_3 = xa_be_x64_emit([1, 0, 6], __th_2)
    __th_4 = xa_be_x64_emit([31, 0, 7], __th_3)
    __th_5 = xa_be_x64_emit([5, "e", lskip], __th_4)
    __th_6 = xa_be_x64_emit([10, 0, 7], __th_5)
    __th_7 = xa_be_x64_emit([5, "e", lskip], __th_6)
    __th_8 = xa_be_x64_emit([70, 10, 16], __th_7)
    __th_9 = xa_be_x64_emit([1, 11, 7], __th_8)
    __th_10 = xa_be_x64_emit([24, 11, 10], __th_9)
    __th_11 = xa_be_x64_emit([70, 10, 32], __th_10)
    __th_12 = xa_be_x64_emit([22, 11, 10], __th_11)
    __th_13 = xa_be_x64_emit([5, "ae", lcall], __th_12)
    __th_14 = xa_be_x64_emit([70, 10, 65496], __th_13)
    __th_15 = xa_be_x64_emit([28, 10, 10], __th_14)
    __th_16 = xa_be_x64_emit([5, "ne", lcall], __th_15)
    __th_17 = xa_be_x64_emit([0, lskip], __th_16)
    __th_18 = xa_be_x64_emit_cold([0, lcall], __th_17)
    __th_19 = xa_be_x64_emit_cold([9, "rt_rem_slot"], __th_18)
    return xa_be_x64_emit_cold([7, lskip], __th_19)

# Indexes the RA cold-safepoint save plan by linear instruction position.
def xa_be_x64_save_plan_map(plan, m):
    if (plan is None):
        return m
    else:
        return xa_be_x64_save_plan_map(tail(plan), map_put(m, head(head(plan)), tail(head(plan))))

# Save pairs `((reg save-loc rk) ...)` the RA planned for the cold safepoint at linear position `ipos`, or nil.
def xa_be_x64_csp_saves(ctx, ipos):
    if (al_len(ctx) > 11):
        return (al_at(ctx, 11)).get(ipos)
    else:
        return None

# Highest raw save slot index in the pairs of one save-plan position, at least `mx`.
def xa_be_x64_pairs_max_raw(pairs, mx):
    if (pairs is None):
        return mx
    elif al_truthy(xa_air_ra_raw_slot_p(nth(1, head(pairs)))):
        return xa_be_x64_pairs_max_raw(tail(pairs), xa_be_x64_max2(mx, nth(1, nth(1, head(pairs)))))
    else:
        return xa_be_x64_pairs_max_raw(tail(pairs), mx)

# Highest raw save slot index of a cold-safepoint save plan, at least `mx` (the frame must lay those slots out).
def xa_be_x64_plan_max_raw(plan, mx):
    if (plan is None):
        return mx
    else:
        return xa_be_x64_plan_max_raw(tail(plan), xa_be_x64_pairs_max_raw(tail(head(plan)), mx))

# Emit, on the cold path before the slow call's argument setup, the stores of every register a cold safepoint must
# preserve into its save slot (GPRs by mov, FP values by movsd).
def xa_be_x64_emit_csp_saves_cold(saves, fr, st):
    return xa_be_x64_emit_csp_saves_in(True, saves, fr, st)

# Emit, on the cold path right after the slow call, the reloads of the saved registers; each GC save slot is then
# reset to nil so no stale root outlives the call.
def xa_be_x64_emit_csp_restores_cold(saves, fr, st):
    return xa_be_x64_emit_csp_restores_in(True, saves, fr, st)

# Emit `ins` onto the out-of-line cold stream when `cold-p`, else inline.
def xa_be_x64_emit_in(cold_p, ins, st):
    if al_truthy(cold_p):
        return xa_be_x64_emit_cold(ins, st)
    else:
        return xa_be_x64_emit(ins, st)

# Emit the save-slot stores of a cold safepoint's live caller-saved registers (GPRs by mov, FP values by movsd), on
# the cold stream when `cold-p` (an `l.alloc` slow path) or inline (a call that is itself in a cold block).
def xa_be_x64_emit_csp_saves_in(cold_p, saves, fr, st):
    if (saves is None):
        return st
    else:
        sv = head(saves)
        rx = xa_be_x64_resolve_loc(nth(0, sv), fr)
        sx = xa_be_x64_resolve_loc(nth(1, sv), fr)
        return xa_be_x64_emit_csp_saves_in(cold_p, tail(saves), fr, xa_be_x64_emit_in(cold_p, ([96, 5, tail(sx), tail(rx)] if al_eq(head(rx), sym("xmm")) else [3, 5, tail(sx), tail(rx)]), st))

# Emit the reloads of a cold safepoint's saved registers after its call, resetting each GC save slot to nil so no
# stale root outlives the call; cold stream or inline as in `xa-be-x64-emit-csp-saves-in`.
def xa_be_x64_emit_csp_restores_in(cold_p, saves, fr, st):
    if (saves is None):
        return st
    else:
        sv = head(saves)
        rx = xa_be_x64_resolve_loc(nth(0, sv), fr)
        sx = xa_be_x64_resolve_loc(nth(1, sv), fr)
        st1 = xa_be_x64_emit_in(cold_p, ([95, tail(rx), 5, tail(sx)] if al_eq(head(rx), sym("xmm")) else [2, tail(rx), 5, tail(sx)]), st)
        return xa_be_x64_emit_csp_restores_in(cold_p, tail(saves), fr, (
            xa_be_x64_emit_in(cold_p, [142, 5, tail(sx), 7], st1)
            if al_truthy(xa_air_ra_gc_slot_p(nth(1, sv)))
            else st1
        ))

# Lower a `c` op (`call*`). A call in a cold block is a cold safepoint: the caller-saved registers live across it
# (the RA save plan at `ipos`) are stored before its argument setup and reloaded after its results are received.
def xa_be_x64_lower_inst_op_c(ins, ipos, air_fn, ctx, st, opstr, c0, c2, args, dsts, data_map, loc_map, vmap, fr, valtbl, has_d0, d0, d0_ty, d0_xloc):
    saves = xa_be_x64_csp_saves(ctx, ipos)
    st0 = xa_be_x64_emit_csp_saves_in(None, saves, fr, st)
    return xa_be_x64_emit_csp_restores_in(None, saves, fr, (
        xa_be_x64_lower_abi_call(ins, ctx, st0, args, dsts, data_map, loc_map, vmap, fr, valtbl)
        if ((al_equal(opstr, "call") or al_equal(opstr, "call.u")) and
            (not (xa_air_int_abi_attr(ins) is None)))
        else xa_be_x64_lower_call_op(ins, ctx, st0, opstr, args, dsts, data_map, loc_map, vmap, fr, valtbl)
    ))

# True when `nm` is one of the x86-64 software vector-scratch helpers returning its caller-supplied frame pointer in rax.
# local
def xa_be_x64_fpx_vec_scratch_rt_p(nm):
    return (
        al_equal(nm, "rt_fma_soft_v2f64") or
        (
            al_equal(nm, "rt_fma_soft_v4f32") or
            (al_equal(nm, "rt_f16_narrow_v") or al_equal(nm, "rt_f16_widen_v"))
        )
    )

# Emit a direct vector load of width `tb <= 16` from `[r11 + 0]` into `d-xloc` (XMM reg or SIMD spill slot).
# local
def xa_be_x64_fpx_emit_vload_r11(d_xloc, tb, fr, st):
    dx = xa_be_x64_op_xmm_id(d_xloc)
    tx = (dx if (dx >= 0) else xa_be_x64_pick_xmm_temp(fr, None))
    tmp0 = xa_be_x64_fr_tmp0(fr)
    s0 = (xa_be_x64_emit_xmm_tmp_save_op(fr, 98, tmp0, tx, st) if (dx < 0) else st)
    s1 = (
        lambda __th_1:
            (
                lambda __th_2:
                    xa_be_x64_store_xmm(d_xloc, tx, fr, __th_2)
            )(xa_be_x64_emit(
                    ([114, tx, 11, 0] if (tb <= 4) else ([95, tx, 11, 0] if (tb <= 8) else [97, tx, 11, 0])),
                    __th_1
                ))
    )(s0)
    if (dx < 0):
        return xa_be_x64_emit_xmm_tmp_rest_op(fr, 97, tx, tmp0, s1)
    else:
        return s1

# Scan 1..3 consecutive `(v.store (imm-type sty) (var p-nm) (imm-i off) arg)` instructions starting at `k`,
# returning `(cons next-idx (reverse entries))` where each entry is `(list sty off arg)`, or nil.
# local
def xa_be_x64_fpx_scan_vstores(insts, k, n, p_nm, eff_off, acc):
    if ((k >= n) or (xa_list_len(acc) >= 3)):
        if pairp(acc):
            return cons(k, reverse(acc))
        else:
            return None
    else:
        ins = xa_air_v_inst_at(insts, k)
        as_ = xa_air_inst_args(ins)
        if (al_equal(str(xa_air_inst_op(ins)), "v.store") and
            al_num_eq(xa_list_len(as_), 4) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(1, as_)), p_nm) and
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) and
            al_truthy(xa_be_x64_i32_fits(al_wrap((eff_off + xa_air_v_op_arg1(nth(2, as_))))))):
            return xa_be_x64_fpx_scan_vstores(insts, al_wrap((k + 1)), n, p_nm, eff_off, cons([xa_air_v_op_arg1(nth(0, as_)), xa_air_v_op_arg1(nth(2, as_)), nth(3, as_)], acc))
        elif pairp(acc):
            return cons(k, reverse(acc))
        else:
            return None

# Emit direct `[rbp + eff-off + off]` vector stores for `entries` from `xa-be-x64-fpx-scan-vstores` without materializing `p`.
# local
def xa_be_x64_fpx_emit_vstores(entries, eff_off, loc_map, vmap, fr, data_map, st):
    if (entries is None):
        return st
    else:
        e = head(entries)
        tb = nth(3, xa_be_x64_vec_info(nth(0, e)))
        disp = al_wrap((eff_off + nth(1, e)))
        arg = nth(2, e)
        sop = (115 if (tb <= 4) else (96 if (tb <= 8) else 98))
        sx = (
            xa_be_x64_op_xmm_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(arg), loc_map, vmap, fr))
            if al_eq(xa_air_v_op_tag(arg), sym("var"))
            else -1
        )
        st1 = (
            xa_be_x64_emit([sop, 5, disp, sx], st)
            if (sx >= 0)
            else (
                lambda tx, tmp0:
                    (
                        lambda __th_1:
                            (
                                lambda __th_2:
                                    (
                                        lambda __th_3:
                                            (
                                                lambda __th_4:
                                                    xa_be_x64_emit_xmm_tmp_rest_op(fr, 97, tx, tmp0, __th_4)
                                            )(xa_be_x64_emit([sop, 5, disp, tx], __th_3))
                                    )(xa_be_x64_load_op_xmm(arg, tx, loc_map, vmap, fr, data_map, __th_2))
                            )(xa_be_x64_emit_xmm_tmp_save_op(fr, 98, tmp0, tx, __th_1))
                    )(st)
            )(xa_be_x64_pick_xmm_temp(fr, None), xa_be_x64_fr_tmp0(fr))
        )
        return xa_be_x64_fpx_emit_vstores(tail(entries), eff_off, loc_map, vmap, fr, data_map, st1)

# Fuse the whole `xa-be-x64-fpx-scratch` sequence (`l.alloca -> 1..3 v.store -> l.ptr.to.i64 -> call.rt -> l.i64.to.ptr -> v.load`)
# directly against `[rbp + eff-off]` and scratch `r11`, so no frame-derived address is ever spilled under GPR pressure.
def xa_be_x64_try_fpx_alloca_call(insts, i, n, bstart, air_fn, ctx, st):
    if (al_wrap((i + 5)) >= n):
        return None
    else:
        fr = al_at(ctx, 4)
        uses = al_at(ctx, 8)
        ins0 = xa_air_v_inst_at(insts, i)
        d0 = xa_air_inst_dsts(ins0)
        p_nm = (xa_air_v_dst_name(head(d0)) if (pairp(d0) and (tail(d0) is None)) else None)
        aoff = (None if (p_nm is None) else xa_be_x64_fr_alloca_map(fr).get(str(p_nm)))
        eff_off = (None if (aoff is None) else (xa_be_x64_fr_alloca_base(fr) + aoff))
        if (not ((not (eff_off is None)) and al_truthy(xa_be_x64_i32_fits(eff_off)))):
            return None
        else:
            vs = xa_be_x64_fpx_scan_vstores(insts, al_wrap((i + 1)), n, p_nm, eff_off, None)
            if ((vs is None) or
                (al_wrap((head(vs) + 3)) >= n) or
                (not al_equal(xa_be_x64_use_cnt(uses, p_nm), al_wrap((1 + xa_list_len(tail(vs))))))):
                return None
            else:
                pi = head(vs)
                ci = al_wrap((pi + 1))
                i2i = xa_air_v_inst_at(insts, pi)
                d1 = xa_air_inst_dsts(i2i)
                a1 = xa_air_inst_args(i2i)
                ic = xa_air_v_inst_at(insts, ci)
                ip = xa_air_v_inst_at(insts, al_wrap((ci + 1)))
                il = xa_air_v_inst_at(insts, al_wrap((ci + 2)))
                ac = xa_air_inst_args(ic)
                dc = xa_air_inst_dsts(ic)
                ap = xa_air_inst_args(ip)
                dp = xa_air_inst_dsts(ip)
                al = xa_air_inst_args(il)
                dl = xa_air_inst_dsts(il)
                rt_name = (
                    xa_air_v_callee_name(ac)
                    if (al_equal(str(xa_air_inst_op(ic)), "call.rt") and pairp(ac))
                    else None
                )
                cargs = (tail(ac) if pairp(ac) else None)
                if (not (al_equal(str(xa_air_inst_op(i2i)), "l.ptr.to.i64") and
                    pairp(d1) and
                    (tail(d1) is None) and
                    pairp(a1) and
                    (tail(a1) is None) and
                    al_eq(xa_air_v_op_tag(head(a1)), sym("var")) and
                    al_equal(xa_air_v_op_arg1(head(a1)), p_nm) and
                    al_equal(xa_be_x64_use_cnt(uses, xa_air_v_dst_name(head(d1))), 1) and
                    al_truthy(xa_be_x64_fpx_vec_scratch_rt_p(rt_name)) and
                    pairp(cargs) and
                    (xa_list_len(cargs) <= 2) and
                    al_eq(xa_air_v_op_tag(head(cargs)), sym("var")) and
                    al_equal(xa_air_v_op_arg1(head(cargs)), xa_air_v_dst_name(head(d1))) and
                    pairp(dc) and
                    (tail(dc) is None) and
                    al_equal(str(xa_air_inst_op(ip)), "l.i64.to.ptr") and
                    pairp(dp) and
                    (tail(dp) is None) and
                    pairp(ap) and
                    (tail(ap) is None) and
                    al_eq(xa_air_v_op_tag(head(ap)), sym("var")) and
                    al_equal(xa_air_v_op_arg1(head(ap)), xa_air_v_dst_name(head(dc))) and
                    al_equal(str(xa_air_inst_op(il)), "v.load") and
                    pairp(dl) and
                    (tail(dl) is None) and
                    al_num_eq(xa_list_len(al), 3) and
                    al_eq(xa_air_v_op_tag(nth(1, al)), sym("var")) and
                    al_equal(xa_air_v_op_arg1(nth(1, al)), xa_air_v_dst_name(head(dp))) and
                    al_eq(xa_air_v_op_tag(nth(2, al)), sym("imm-i")) and
                    al_equal(xa_air_v_op_arg1(nth(2, al)), 0) and
                    al_equal(xa_be_x64_use_cnt(uses, xa_air_v_dst_name(head(dc))), 1) and
                    al_equal(xa_be_x64_use_cnt(uses, xa_air_v_dst_name(head(dp))), 1))):
                    return None
                else:
                    dl_ty = xa_air_v_dst_type(head(dl))
                    tb = nth(3, xa_be_x64_vec_info(dl_ty))
                    if (tb > 16):
                        return None
                    else:
                        data_map = al_at(ctx, 1)
                        loc_map = al_at(ctx, 2)
                        vmap = al_at(ctx, 3)
                        ipos = al_wrap((bstart + al_wrap((2 * al_wrap((ci + 1))))))
                        saves = xa_be_x64_csp_saves(ctx, ipos)
                        dl_xloc = xa_be_x64_vreg_loc(xa_air_v_dst_name(head(dl)), loc_map, vmap, fr)
                        st1 = (
                            lambda __th_1:
                                (
                                    lambda __th_2:
                                        xa_be_x64_emit_csp_saves_in(None, saves, fr, __th_2)
                                )(xa_be_x64_fpx_emit_vstores(tail(vs), eff_off, loc_map, vmap, fr, data_map, __th_1))
                        )(st)
                        st2 = (
                            xa_be_x64_load_op_gpr(nth(1, cargs), 6, loc_map, vmap, fr, None, data_map, st1)
                            if pairp(tail(cargs))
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
                                                                xa_be_x64_fpx_emit_vload_r11(dl_xloc, tb, fr, __th_5)
                                                        )(xa_be_x64_emit_csp_restores_in(None, saves, fr, __th_4))
                                                )(xa_be_x64_emit([1, 11, 0], __th_3))
                                        )(xa_be_x64_emit([9, rt_name], __th_2))
                                )(xa_be_x64_emit([14, 7, 5, eff_off], __th_1))
                        )(st2)
                        return cons(al_wrap((al_wrap((ci + 3)) - i)), st3)

# Fuse `call.rt <vec-scratch> -> q; l.i64.to.ptr q -> qp; v.load vty qp 0 -> dst` so the returned frame buffer address
# stays in scratch `r11` across cold-safepoint restores instead of spilling a frame-derived address into a stack slot.
def xa_be_x64_try_fpx_scratch_call(insts, i, n, bstart, air_fn, ctx, st):
    if (al_wrap((i + 2)) >= n):
        return None
    else:
        ins0 = xa_air_v_inst_at(insts, i)
        ins1 = xa_air_v_inst_at(insts, al_wrap((i + 1)))
        ins2 = xa_air_v_inst_at(insts, al_wrap((i + 2)))
        a0 = xa_air_inst_args(ins0)
        d0 = xa_air_inst_dsts(ins0)
        a1 = xa_air_inst_args(ins1)
        d1 = xa_air_inst_dsts(ins1)
        a2 = xa_air_inst_args(ins2)
        d2 = xa_air_inst_dsts(ins2)
        rt_name = (xa_air_v_callee_name(a0) if pairp(a0) else None)
        if (not (al_truthy(xa_be_x64_fpx_vec_scratch_rt_p(rt_name)) and
            pairp(d0) and
            (tail(d0) is None) and
            al_equal(str(xa_air_inst_op(ins1)), "l.i64.to.ptr") and
            pairp(d1) and
            (tail(d1) is None) and
            pairp(a1) and
            (tail(a1) is None) and
            al_eq(xa_air_v_op_tag(head(a1)), sym("var")) and
            al_equal(xa_air_v_op_arg1(head(a1)), xa_air_v_dst_name(head(d0))) and
            al_equal(str(xa_air_inst_op(ins2)), "v.load") and
            pairp(d2) and
            (tail(d2) is None) and
            al_num_eq(xa_list_len(a2), 3) and
            al_eq(xa_air_v_op_tag(nth(1, a2)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(1, a2)), xa_air_v_dst_name(head(d1))) and
            al_eq(xa_air_v_op_tag(nth(2, a2)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(2, a2)), 0) and
            al_equal(xa_be_x64_use_cnt(al_at(ctx, 8), xa_air_v_dst_name(head(d0))), 1) and
            al_equal(xa_be_x64_use_cnt(al_at(ctx, 8), xa_air_v_dst_name(head(d1))), 1))):
            return None
        else:
            d2_ty = xa_air_v_dst_type(head(d2))
            tb = nth(3, xa_be_x64_vec_info(d2_ty))
            if (tb > 16):
                return None
            else:
                data_map = al_at(ctx, 1)
                loc_map = al_at(ctx, 2)
                vmap = al_at(ctx, 3)
                fr = al_at(ctx, 4)
                valtbl = xa_air_fn_valtbl(air_fn)
                ipos = al_wrap((bstart + al_wrap((2 * al_wrap((i + 1))))))
                saves = xa_be_x64_csp_saves(ctx, ipos)
                d2_xloc = xa_be_x64_vreg_loc(xa_air_v_dst_name(head(d2)), loc_map, vmap, fr)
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
                                                                xa_be_x64_fpx_emit_vload_r11(d2_xloc, tb, fr, __th_6)
                                                        )(xa_be_x64_emit_csp_restores_in(None, saves, fr, __th_5))
                                                )(xa_be_x64_emit([1, 11, 0], __th_4))
                                        )(xa_be_x64_emit([9, rt_name], __th_3))
                                )(xa_be_x64_emit_fixed_args_setup(tail(a0), None, valtbl, loc_map, vmap, fr, data_map, __th_2))
                        )(xa_be_x64_emit_csp_saves_in(None, saves, fr, __th_1))
                )(st)
                return cons(3, st1)

# Store a newly allocated object's 64-bit header word at `[r-dst + 0]`, using an immediate store when it fits in i32.
def xa_be_x64_emit_alloc_hdr(r_dst, hdr, st):
    if al_truthy(xa_be_x64_i32_fits(hdr)):
        return xa_be_x64_emit([142, r_dst, 0, hdr], st)
    else:
        __th_1 = st
        __th_2 = xa_be_x64_emit([4, 11, hdr], __th_1)
        return xa_be_x64_emit([3, r_dst, 0, 11], __th_2)

# Emit fast bump-pointer allocation (r12/r13) for constant 8B-aligned sizes, supporting
# batched nursery checks (alloc-batch-total / alloc-batch-member) and cold rt_alloc fallback.
def xa_be_x64_emit_alloc_const_fast(dst_xloc, n, ntot, hdr, batch_member_p, saves, fr, st):
    dg = xa_be_x64_op_gpr_id(dst_xloc)
    r_dst = (dg if (dg >= 0) else 0)
    if al_truthy(batch_member_p):
        __th_1 = st
        __th_2 = xa_be_x64_emit([1, r_dst, 12], __th_1)
        __th_3 = xa_be_x64_emit([11, 12, n], __th_2)
        __th_4 = xa_be_x64_emit_alloc_hdr(r_dst, hdr, __th_3)
        return xa_be_x64_store_gpr(dst_xloc, r_dst, __th_4)
    else:
        lslow_r = xa_be_x64_new_lbl(".Lalslow_", st)
        lslow = head(lslow_r)
        ldone_r = xa_be_x64_new_lbl(".Laldon_", tail(lslow_r))
        ldone = head(ldone_r)
        st0 = tail(ldone_r)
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
                                                xa_be_x64_emit(([1, 12, 11] if al_num_eq(ntot, n) else [11, 12, n]), __th_5)
                                        )(xa_be_x64_emit([1, r_dst, 12], __th_4))
                                )(xa_be_x64_emit([5, "a", lslow], __th_3))
                        )(xa_be_x64_emit([22, 11, 13], __th_2))
                )(xa_be_x64_emit([14, 11, 12, ntot], __th_1))
        )(st0)
        st2 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (
                                    lambda __th_4:
                                        (
                                            lambda __th_5:
                                                xa_be_x64_emit_csp_restores_cold(saves, fr, __th_5)
                                        )(xa_be_x64_emit_cold([9, "rt_alloc"], __th_4))
                                )(xa_be_x64_emit_cold([4, 7, ntot], __th_3))
                        )(xa_be_x64_emit_csp_saves_cold(saves, fr, __th_2))
                )(xa_be_x64_emit_cold([0, lslow], __th_1))
        )(st1)
        st3 = (xa_be_x64_emit_cold([14, 12, 0, n], st2) if (ntot > n) else st2)
        st4 = (st3 if al_num_eq(r_dst, 0) else xa_be_x64_emit_cold([1, r_dst, 0], st3))
        st5 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                xa_be_x64_emit_alloc_hdr(r_dst, hdr, __th_3)
                        )(xa_be_x64_emit([0, ldone], __th_2))
                )(xa_be_x64_emit_cold([7, ldone], __th_1))
        )(st4)
        return xa_be_x64_store_gpr(dst_xloc, r_dst, st5)

# Lower l.alloc and l.alloc.fill: fast const bump path or dynamic size validation/alignment,
# cold rt_alloc slow path, fill loop, and conditional old-gen/arena write-barrier recording.
def xa_be_x64_emit_alloc(dst_xloc, args, attrs, fill_p, valtbl, loc_map, vmap, fr, data_map, saves, st):
    op_sz = nth(0, args)
    op_hdr = nth(1, args)
    sz_imm_p = (
        xa_be_x64_i32_fits(xa_air_v_op_arg1(op_sz))
        if al_eq(xa_air_v_op_tag(op_sz), sym("imm-i"))
        else None
    )
    imm_raw_sz = (xa_air_v_op_arg1(op_sz) if al_truthy(sz_imm_p) else 0)
    imm_oob = (
        (al_bool((imm_raw_sz < 0)) or al_bool((imm_raw_sz > 536870912)))
        if al_truthy(sz_imm_p)
        else None
    )
    imm_eff_sz = (
        (lambda a: (8 if (a < 8) else a))(xa_be_x64_align_up(imm_raw_sz, 8))
        if (al_truthy(sz_imm_p) and (not al_truthy(imm_oob)))
        else 0
    )
    const_fast_p = (
        (
            (
                al_bool((not al_truthy(imm_oob))) and
                (
                    al_bool((imm_raw_sz > 0)) and
                    (al_bool(al_num_eq((imm_raw_sz % 8), 0)) and al_eq(xa_air_v_op_tag(op_hdr), sym("imm-i")))
                )
            )
            if al_truthy(sz_imm_p)
            else None
        )
        if (not al_truthy(fill_p))
        else None
    )
    if al_truthy(const_fast_p):
        batch_member_p = xa_be_x64_attr_flag_p(attrs, "alloc-batch-member")
        bt_h = xa_air_v_get_attr(attrs, "alloc-batch-total")
        ntot = (
            tail(bt_h)
            if ((not (bt_h is None)) and
                numberp(tail(bt_h)) and
                (tail(bt_h) >= imm_eff_sz) and
                (tail(bt_h) <= 32768))
            else imm_eff_sz
        )
        return xa_be_x64_emit_alloc_const_fast(dst_xloc, imm_eff_sz, ntot, xa_air_v_op_arg1(op_hdr), batch_member_p, saves, fr, st)
    else:
        op_fill = (nth(2, args) if al_truthy(fill_p) else None)
        val_fill_p = (
            (
                lambda ft:
                    (
                        (
                            lambda fty:
                                (al_bool((fty is None)) or al_equal(str(fty), "val"))
                        )(xa_air_v_op_type(op_fill, valtbl))
                        if al_eq(ft, sym("var"))
                        else (
                            al_eq(ft, sym("imm-nil")) or
                            (
                                al_eq(ft, sym("imm-t")) or
                                (
                                    al_eq(ft, sym("imm-sym")) or
                                    (al_eq(ft, sym("imm-str")) or (al_eq(ft, sym("imm-data")) or al_eq(ft, sym("imm-quote"))))
                                )
                            )
                        )
                    )
            )(xa_air_v_op_tag(op_fill))
            if al_truthy(fill_p)
            else None
        )
        lslow_r = xa_be_x64_new_lbl(".Lalslow_", st)
        lslow = head(lslow_r)
        ldone_r = xa_be_x64_new_lbl(".Laldon_", tail(lslow_r))
        ldone = head(ldone_r)
        st0 = tail(ldone_r)
        tmp0 = xa_be_x64_fr_tmp0(fr)
        tmp1 = xa_be_x64_fr_tmp1(fr)
        tmp2 = xa_be_x64_fr_tmp2(fr)
        tmp3 = xa_be_x64_fr_tmp3(fr)
        fill_stage_off = xa_be_x64_stage_slot_off(fr, 0)
        fill_slot = (fill_stage_off if al_truthy(val_fill_p) else tmp2)
        st1 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (
                                    lambda __th_4:
                                        xa_be_x64_emit([3, 5, tmp1, 11], __th_4)
                                )(xa_be_x64_load_op_gpr(op_hdr, 11, loc_map, vmap, fr, None, data_map, __th_3))
                        )(xa_be_x64_emit([3, 5, tmp0, 11], __th_2))
                )(xa_be_x64_load_op_gpr(op_sz, 11, loc_map, vmap, fr, None, data_map, __th_1))
        )(st0)
        st2a = (
            (
                lambda __th_1:
                    (
                        lambda __th_2:
                            xa_be_x64_emit([3, 5, fill_slot, 11], __th_2)
                    )(xa_be_x64_load_op_gpr(op_fill, 11, loc_map, vmap, fr, val_fill_p, data_map, __th_1))
            )(st1)
            if al_truthy(fill_p)
            else st1
        )
        st2 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_x64_emit([2, 1, 5, tmp1], __th_2)
                )(xa_be_x64_emit([2, 0, 5, tmp0], __th_1))
        )(st2a)
        st3 = (xa_be_x64_emit([7, lslow], st2) if al_truthy(imm_oob) else ((
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                xa_be_x64_emit([14, 11, 12, imm_eff_sz], __th_3)
                        )(xa_be_x64_emit([3, 5, tmp0, 11], __th_2))
                )(xa_be_x64_emit([4, 11, imm_eff_sz], __th_1))
        )(st2) if al_truthy(sz_imm_p) else (
            lambda lnz_r:
                (
                    lambda lnz:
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
                                                                                                        (lambda __th_11: xa_be_x64_emit([23, 11, 0], __th_11))(xa_be_x64_emit([1, 11, 12], __th_10))
                                                                                                )(xa_be_x64_emit([3, 5, tmp0, 0], __th_9))
                                                                                        )(xa_be_x64_emit([31, 0, -8], __th_8))
                                                                                )(xa_be_x64_emit([11, 0, 7], __th_7))
                                                                        )(xa_be_x64_emit([0, lnz], __th_6))
                                                                )(xa_be_x64_emit([4, 0, 8], __th_5))
                                                        )(xa_be_x64_emit([5, "g", lnz], __th_4))
                                                )(xa_be_x64_emit([10, 0, 0], __th_3))
                                        )(xa_be_x64_emit([5, "a", lslow], __th_2))
                                )(xa_be_x64_emit([10, 0, 536870912], __th_1))
                        )(tail(lnz_r))
                )(head(lnz_r))
        )(xa_be_x64_new_lbl(".Laln0_", st2))))
        st4 = (
            st3
            if al_truthy(imm_oob)
            else (
                lambda __th_1:
                    (
                        lambda __th_2:
                            (
                                lambda __th_3:
                                    (
                                        lambda __th_4:
                                            (lambda __th_5: xa_be_x64_emit([3, 0, 0, 1], __th_5))(xa_be_x64_emit([1, 12, 11], __th_4))
                                    )(xa_be_x64_emit([1, 0, 12], __th_3))
                            )(xa_be_x64_emit([5, "a", lslow], __th_2))
                    )(xa_be_x64_emit([22, 11, 13], __th_1))
            )(st3)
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
                                                                        xa_be_x64_emit_cold([7, ldone], __th_8)
                                                                )(xa_be_x64_emit_cold([3, 0, 0, 1], __th_7))
                                                        )(xa_be_x64_emit_cold([2, 1, 5, tmp1], __th_6))
                                                )(xa_be_x64_emit_csp_restores_cold(saves, fr, __th_5))
                                        )(xa_be_x64_emit_cold([9, "rt_alloc"], __th_4))
                                )(xa_be_x64_emit_cold([2, 7, 5, tmp0], __th_3))
                        )(xa_be_x64_emit_csp_saves_cold(saves, fr, __th_2))
                )(xa_be_x64_emit_cold([0, lslow], __th_1))
        )(st4)
        st6 = xa_be_x64_emit([0, ldone], st5)
        if (not al_truthy(fill_p)):
            return xa_be_x64_store_gpr(dst_xloc, 0, st6)
        else:
            return xa_be_x64_emit_alloc_fill_post(dst_xloc, op_hdr, val_fill_p, tmp0, tmp1, tmp2, tmp3, fill_slot, fill_stage_off, st6)

# Fill the freshly-bumped object's body [rax+8 .. rax+size-8] from `fill-slot`, then (when fill is a heap val)
# emit an rt_rem_slot write-barrier loop so an old-gen or arena-rooted allocation remains sound.
def xa_be_x64_emit_alloc_fill_post(dst_xloc, op_hdr, val_fill_p, tmp0, tmp1, tmp2, tmp3, fill_slot, fill_stage_off, st6):
    lloop_r = xa_be_x64_new_lbl(".Lalfill_", st6)
    lloop = head(lloop_r)
    lfend_r = xa_be_x64_new_lbl(".Lalfdn_", tail(lloop_r))
    lfend = head(lfend_r)
    st7 = (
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
                                                                                            (lambda __th_12: xa_be_x64_emit([0, lfend], __th_12))(xa_be_x64_emit([7, lloop], __th_11))
                                                                                    )(xa_be_x64_emit([11, 8, 8], __th_10))
                                                                            )(xa_be_x64_emit([3, 8, 0, 2], __th_9))
                                                                    )(xa_be_x64_emit([5, "ae", lfend], __th_8))
                                                            )(xa_be_x64_emit([22, 8, 9], __th_7))
                                                    )(xa_be_x64_emit([0, lloop], __th_6))
                                            )(xa_be_x64_emit([23, 9, 1], __th_5))
                                    )(xa_be_x64_emit([1, 9, 0], __th_4))
                            )(xa_be_x64_emit([14, 8, 0, 8], __th_3))
                    )(xa_be_x64_emit([2, 2, 5, fill_slot], __th_2))
            )(xa_be_x64_emit([2, 1, 5, tmp0], __th_1))
    )(tail(lfend_r))
    if ((not al_truthy(val_fill_p)) or
        (al_eq(xa_air_v_op_tag(op_hdr), sym("imm-i")) and
            (not al_truthy(xa_air_v_hdr_kind_has_val_p((xa_air_v_op_arg1(op_hdr) % 256)))))):
        return xa_be_x64_store_gpr(dst_xloc, 0, st7)
    else:
        return xa_be_x64_emit_alloc_fill_wb(dst_xloc, op_hdr, tmp1, tmp2, tmp3, fill_stage_off, st7)

# When the fill value is a heap val and the allocation is old-gen (rt_alloc_large) or arena-rooted,
# walk the filled slots emitting rt_rem_slot write barriers to keep remembered sets sound.
def xa_be_x64_emit_alloc_fill_wb(dst_xloc, op_hdr, tmp1, tmp2, tmp3, fill_stage_off, st7):
    lwb_r = xa_be_x64_new_lbl(".Lalwb_", st7)
    lwb = head(lwb_r)
    lwbn_r = xa_be_x64_new_lbl(".Lalwbn_", tail(lwb_r))
    lwbn = head(lwbn_r)
    lwbdn_r = xa_be_x64_new_lbl(".Lalwbdn_", tail(lwbn_r))
    lwbdn = head(lwbdn_r)
    lskip_r = xa_be_x64_new_lbl(".Lalwbsk_", tail(lwbdn_r))
    lskip = head(lskip_r)
    wb_start = (
        16
        if (al_eq(xa_air_v_op_tag(op_hdr), sym("imm-i")) and
            al_num_eq((xa_air_v_op_arg1(op_hdr) % 256), 104))
        else 8
    )
    st8 = (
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
                                                                                                                                            (
                                                                                                                                                lambda __th_18:
                                                                                                                                                    (
                                                                                                                                                        lambda __th_19:
                                                                                                                                                            (
                                                                                                                                                                lambda __th_20:
                                                                                                                                                                    (
                                                                                                                                                                        lambda __th_21:
                                                                                                                                                                            (
                                                                                                                                                                                lambda __th_22:
                                                                                                                                                                                    (
                                                                                                                                                                                        lambda __th_23:
                                                                                                                                                                                            (
                                                                                                                                                                                                lambda __th_24:
                                                                                                                                                                                                    (
                                                                                                                                                                                                        lambda __th_25:
                                                                                                                                                                                                            (
                                                                                                                                                                                                                lambda __th_26:
                                                                                                                                                                                                                    (
                                                                                                                                                                                                                        lambda __th_27:
                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                lambda __th_28:
                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                        lambda __th_29:
                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                lambda __th_30:
                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                        lambda __th_31:
                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                lambda __th_32:
                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                        lambda __th_33:
                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                lambda __th_34:
                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                        lambda __th_35:
                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                lambda __th_36:
                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                        lambda __th_37:
                                                                                                                                                                                                                                                                                                            xa_be_x64_emit([3, 5, fill_stage_off, 11], __th_37)
                                                                                                                                                                                                                                                                                                    )(xa_be_x64_emit([4, 11, 7], __th_36))
                                                                                                                                                                                                                                                                                            )(xa_be_x64_emit([0, lskip], __th_35))
                                                                                                                                                                                                                                                                                    )(xa_be_x64_emit([2, 0, 5, tmp1], __th_34))
                                                                                                                                                                                                                                                                            )(xa_be_x64_emit([0, lwbdn], __th_33))
                                                                                                                                                                                                                                                                    )(xa_be_x64_emit([7, lwbn], __th_32))
                                                                                                                                                                                                                                                            )(xa_be_x64_emit([3, 5, tmp2, 8], __th_31))
                                                                                                                                                                                                                                                    )(xa_be_x64_emit([11, 8, 8], __th_30))
                                                                                                                                                                                                                                            )(xa_be_x64_emit([2, 8, 5, tmp2], __th_29))
                                                                                                                                                                                                                                    )(xa_be_x64_emit([9, "rt_rem_slot"], __th_28))
                                                                                                                                                                                                                            )(xa_be_x64_emit([2, 6, 5, fill_stage_off], __th_27))
                                                                                                                                                                                                                    )(xa_be_x64_emit([1, 7, 8], __th_26))
                                                                                                                                                                                                            )(xa_be_x64_emit([5, "ae", lwbdn], __th_25))
                                                                                                                                                                                                    )(xa_be_x64_emit([22, 8, 9], __th_24))
                                                                                                                                                                                            )(xa_be_x64_emit([2, 9, 5, tmp3], __th_23))
                                                                                                                                                                                    )(xa_be_x64_emit([2, 8, 5, tmp2], __th_22))
                                                                                                                                                                            )(xa_be_x64_emit([0, lwbn], __th_21))
                                                                                                                                                                    )(xa_be_x64_emit([3, 5, tmp3, 9], __th_20))
                                                                                                                                                            )(xa_be_x64_emit([3, 5, tmp2, 8], __th_19))
                                                                                                                                                    )(xa_be_x64_emit([14, 8, 0, wb_start], __th_18))
                                                                                                                                            )(xa_be_x64_emit([3, 5, tmp1, 0], __th_17))
                                                                                                                                    )(xa_be_x64_emit([0, lwb], __th_16))
                                                                                                                            )(xa_be_x64_emit([7, lskip], __th_15))
                                                                                                                    )(xa_be_x64_emit([5, "ne", lwb], __th_14))
                                                                                                            )(xa_be_x64_emit([28, 11, 11], __th_13))
                                                                                                    )(xa_be_x64_emit([70, 11, 65496], __th_12))
                                                                                            )(xa_be_x64_emit([5, "ae", lwb], __th_11))
                                                                                    )(xa_be_x64_emit([22, 11, 8], __th_10))
                                                                            )(xa_be_x64_emit([70, 8, 32], __th_9))
                                                                    )(xa_be_x64_emit([24, 11, 8], __th_8))
                                                            )(xa_be_x64_emit([1, 11, 0], __th_7))
                                                    )(xa_be_x64_emit([70, 8, 16], __th_6))
                                            )(xa_be_x64_emit([5, "e", lskip], __th_5))
                                    )(xa_be_x64_emit([10, 11, 7], __th_4))
                            )(xa_be_x64_emit([5, "e", lskip], __th_3))
                    )(xa_be_x64_emit([31, 11, 7], __th_2))
            )(xa_be_x64_emit([1, 11, 2], __th_1))
    )(tail(lskip_r))
    return xa_be_x64_store_gpr(dst_xloc, 0, st8)

# Populate a newly allocated closure's captured environment slots via rt_rem_slot write barriers.
def xa_be_x64_emit_fill_clo_env(envs, idx, fr, st):
    if (envs is None):
        return st
    else:
        clo_off = xa_be_x64_stage_slot_off(fr, 0)
        env_off = xa_be_x64_stage_slot_off(fr, al_wrap((idx + 1)))
        slot_off = al_wrap((36 + al_wrap((8 * idx))))
        return xa_be_x64_emit_fill_clo_env(tail(envs), al_wrap((idx + 1)), fr, (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (
                                    lambda __th_4:
                                        xa_be_x64_emit([9, "rt_rem_slot"], __th_4)
                                )(xa_be_x64_emit([2, 6, 5, env_off], __th_3))
                        )(xa_be_x64_emit([14, 7, 7, slot_off], __th_2))
                )(xa_be_x64_emit([2, 7, 5, clo_off], __th_1))
        )(st))

# Store argument operands sequentially into GC-rooted staging slots before a safepoint call.
def xa_be_x64_stage_args_loop(args, idx, base_slot, loc_map, vmap, fr, data_map, st):
    if (args is None):
        return st
    else:
        off = xa_be_x64_gc_slot_off(al_wrap((base_slot + idx)))
        return xa_be_x64_stage_args_loop(tail(args), al_wrap((idx + 1)), base_slot, loc_map, vmap, fr, data_map, xa_be_x64_move_op_to_xloc(cons(sym("mem"), off), head(args), loc_map, vmap, fr, None, data_map, st))

# Stage arguments `a0..a{k-1}` in reverse GC-slot order so [argv_ptr + 8*j] is ascending!
def xa_be_x64_stage_argv_loop(args, j, argc, fr, loc_map, vmap, data_map, st):
    if (args is None):
        return st
    else:
        off = xa_be_x64_gc_slot_off(al_wrap((xa_be_x64_fr_stage_start(fr) + al_wrap((al_wrap((argc - 1)) - j)))))
        return xa_be_x64_stage_argv_loop(tail(args), al_wrap((j + 1)), argc, fr, loc_map, vmap, data_map, xa_be_x64_move_op_to_xloc(cons(sym("mem"), off), head(args), loc_map, vmap, fr, None, data_map, st))

# Overwrite used GC staging slots with tagged nil (7) after a call so dead pointers are not retained.
def xa_be_x64_scrub_stage_slots(cnt, fr, st):
    if (cnt <= 0):
        return st
    elif al_num_eq(cnt, 1):
        return xa_be_x64_emit([142, 5, xa_be_x64_stage_slot_off(fr, 0), 7], st)
    else:
        st1 = xa_be_x64_emit([4, 11, 7], st)
        return xa_be_x64_scrub_stage_slots_loop(0, cnt, fr, st1)

# Tail-recursive loop storing tagged nil (r11=7) into each staged GC slot.
def xa_be_x64_scrub_stage_slots_loop(idx, cnt, fr, st):
    if (idx >= cnt):
        return st
    else:
        off = xa_be_x64_stage_slot_off(fr, idx)
        return xa_be_x64_scrub_stage_slots_loop(al_wrap((idx + 1)), cnt, fr, xa_be_x64_emit([3, 5, off, 11], st))

# Lower h.clo.new: load static closure pointer (tag 4) when 0 captures, else stage captures,
# allocate via rt_alloc_clo, fill env slots with write barriers, and scrub staging slots.
def xa_be_x64_emit_clo_new(dst_xloc, args, fn_lbl_map, loc_map, vmap, fr, data_map, st):
    fname = xa_air_v_callee_name(args)
    envs = tail(args)
    nenv = xa_list_len(envs)
    if al_num_eq(nenv, 0):
        clbl = xa_be_x64_clo_lbl(fname, fn_lbl_map)
        if (clbl is None):
            raise RuntimeError(("Unknown builtin closure: " + fname))
        else:
            r_d = (xa_be_x64_op_gpr_id(dst_xloc) if (xa_be_x64_op_gpr_id(dst_xloc) >= 0) else 11)
            __th_1 = st
            __th_2 = xa_be_x64_emit([15, r_d, clbl], __th_1)
            __th_3 = xa_be_x64_emit([11, r_d, 4], __th_2)
            return xa_be_x64_store_gpr(dst_xloc, r_d, __th_3)
    else:
        flbl = xa_be_x64_fn_lbl(fname, fn_lbl_map)
        fh = (None if (fn_lbl_map is None) else fn_lbl_map.get(fname))
        arity = (0 if (fh is None) else nth(2, fh))
        clo_off = xa_be_x64_stage_slot_off(fr, 0)
        st1 = xa_be_x64_stage_args_loop(envs, 1, xa_be_x64_fr_stage_start(fr), loc_map, vmap, fr, data_map, st)
        __th_1 = (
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
                                                        xa_be_x64_emit([3, 5, clo_off, 0], __th_6)
                                                )(xa_be_x64_emit([9, "rt_alloc_clo"], __th_5))
                                        )(xa_be_x64_emit([4, 1, 7], __th_4))
                                )(xa_be_x64_emit([4, 2, nenv], __th_3))
                        )(xa_be_x64_emit([4, 6, arity], __th_2))
                )(xa_be_x64_emit([15, 7, flbl], __th_1))
        )(st1)
        __th_2 = xa_be_x64_emit_fill_clo_env(envs, 0, fr, __th_1)
        __th_3 = xa_be_x64_load_gpr(cons(sym("mem"), clo_off), 0, __th_2)
        __th_4 = xa_be_x64_scrub_stage_slots(al_wrap((1 + nenv)), fr, __th_3)
        return xa_be_x64_store_gpr(dst_xloc, 0, __th_4)

# Direct fixed-arg call setup (a0..a5 -> rdi..r9, xmm0..xmm7, overflow -> gs:[512..])
def xa_be_x64_split_call_args(args, gidx, fidx, eidx, vmap, valtbl, loc_map, reg_pairs, imm_regs, extras):
    if (args is None):
        if (eidx > 1024):
            raise RuntimeError(("x64 call extra-args overflow: max 1024 qwords, got " + str(eidx)))
        else:
            return [reverse(reg_pairs), reverse(imm_regs), reverse(extras), eidx]
    else:
        op = head(args)
        tag = xa_air_v_op_tag(op)
        oty = xa_air_v_op_type(op, valtbl)
        rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep(("val" if (oty is None) else oty)))
        fp_or_simd = (al_eq(rk, sym("fp")) or al_eq(rk, sym("simd")))
        simd_p = al_eq(rk, sym("simd"))
        targs = ["rdi", "rsi", "rdx", "rcx", "r8", "r9"]
        tfp = ["xmm0", "xmm1", "xmm2", "xmm3", "xmm4", "xmm5", "xmm6", "xmm7"]
        if al_truthy(fp_or_simd):
            if al_truthy(xa_air_int_fp_arg_reg_p(None, fidx)):
                dst_reg = nth(fidx, tfp)
                if al_eq(tag, sym("var")):
                    loc0 = loc_map.get(xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(op)))
                    loc = (
                        [sym("simd-slot"), nth(1, loc0)]
                        if (al_truthy(simd_p) and al_truthy(xa_air_ra_raw_slot_p(loc0)))
                        else loc0
                    )
                    return xa_be_x64_split_call_args(tail(args), gidx, al_wrap((fidx + 1)), eidx, vmap, valtbl, loc_map, cons(cons(dst_reg, loc), reg_pairs), imm_regs, extras)
                else:
                    return xa_be_x64_split_call_args(tail(args), gidx, al_wrap((fidx + 1)), eidx, vmap, valtbl, loc_map, reg_pairs, cons(cons(dst_reg, op), imm_regs), extras)
            elif (not al_truthy(xa_be_x64_extra_arg_slot_ok_p(eidx, rk))):
                raise RuntimeError(("x64 call extra-args overflow at slot " + str(eidx)))
            else:
                return xa_be_x64_split_call_args(tail(args), gidx, al_wrap((fidx + 1)), al_wrap((eidx + (2 if al_truthy(simd_p) else 1))), vmap, valtbl, loc_map, reg_pairs, imm_regs, cons([eidx, rk, op], extras))
        elif (gidx < 6):
            dst_reg = nth(gidx, targs)
            if al_eq(tag, sym("var")):
                loc = loc_map.get(xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(op)))
                return xa_be_x64_split_call_args(tail(args), al_wrap((gidx + 1)), fidx, eidx, vmap, valtbl, loc_map, cons(cons(dst_reg, loc), reg_pairs), imm_regs, extras)
            else:
                return xa_be_x64_split_call_args(tail(args), al_wrap((gidx + 1)), fidx, eidx, vmap, valtbl, loc_map, reg_pairs, cons(cons(dst_reg, op), imm_regs), extras)
        else:
            if (not al_truthy(xa_be_x64_extra_arg_slot_ok_p(eidx, sym("gpr")))):
                raise RuntimeError(("x64 call extra-args overflow at slot " + str(eidx)))
            else:
                return xa_be_x64_split_call_args(tail(args), al_wrap((gidx + 1)), fidx, al_wrap((eidx + 1)), vmap, valtbl, loc_map, reg_pairs, imm_regs, cons([eidx, sym("gpr"), op], extras))

# Spill >6 GPR / >8 XMM call arguments into gs:[512..] and publish the qword count in gs:[200].
def xa_be_x64_store_extra_call_args(extras, n_qwords, loc_map, vmap, fr, data_map, st):
    if (extras is None):
        return st
    else:
        __th_1 = st
        __th_2 = xa_be_x64_store_extra_call_args_loop(extras, 0, 0, loc_map, vmap, fr, data_map, __th_1)
        return xa_be_x64_emit([150, 200, n_qwords], __th_2)

# Store each overflow call argument into its gs:[512 + 8*idx] slot without clobbering saved t0.
def xa_be_x64_store_extra_call_args_loop(extras, t0, tmp0, loc_map, vmap, fr, data_map, st):
    if (extras is None):
        return st
    else:
        it = head(extras)
        eidx = nth(0, it)
        rk = nth(1, it)
        _chk = (
            None
            if al_truthy(xa_be_x64_extra_arg_slot_ok_p(eidx, rk))
            else raise_err(("x64 call extra-args overflow at slot " + str(eidx)))
        )
        op = nth(2, it)
        off = al_wrap((512 + al_wrap((8 * eidx))))
        st1 = ((
            lambda tx, tmp1:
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
                                                        xa_be_x64_emit([97, tx, 5, tmp1], __th_5)
                                                )(xa_be_x64_emit([98, 11, off, tx], __th_4))
                                        )(xa_be_x64_emit([70, 11, 0], __th_3))
                                )(xa_be_x64_load_op_xmm(op, tx, loc_map, vmap, fr, data_map, __th_2))
                        )(xa_be_x64_emit([98, 5, tmp1, tx], __th_1))
                )(st)
        )(xa_be_x64_pick_xmm_temp(fr, None), xa_be_x64_fr_tmp1(fr)) if al_eq(rk, sym("simd")) else ((
            lambda v_var_p:
                (
                    lambda vxloc:
                        (
                            lambda vx:
                                (
                                    (
                                        lambda __th_1:
                                            (lambda __th_2: xa_be_x64_emit([71, off, 11], __th_2))(xa_be_x64_emit([80, 11, vx], __th_1))
                                    )(st)
                                    if (vx >= 0)
                                    else (
                                        lambda __th_1:
                                            (
                                                lambda __th_2:
                                                    xa_be_x64_emit([71, off, 11], __th_2)
                                            )(xa_be_x64_load_op_gpr(op, 11, loc_map, vmap, fr, None, data_map, __th_1))
                                    )(st)
                                )
                        )((xa_be_x64_op_xmm_id(vxloc) if al_truthy(v_var_p) else -1))
                )((xa_be_x64_vreg_loc(xa_air_v_op_arg1(op), loc_map, vmap, fr) if al_truthy(v_var_p) else None))
        )(al_eq(xa_air_v_op_tag(op), sym("var"))) if al_eq(rk, sym("fp")) else (
            lambda v_var_p:
                (
                    lambda vg:
                        (
                            xa_be_x64_emit([71, off, vg], st)
                            if (vg >= 0)
                            else (
                                lambda imm32:
                                    (
                                        xa_be_x64_emit([150, off, imm32], st)
                                        if (not (imm32 is None))
                                        else (
                                            lambda __th_1:
                                                (
                                                    lambda __th_2:
                                                        xa_be_x64_emit([71, off, 11], __th_2)
                                                )(xa_be_x64_load_op_gpr(op, 11, loc_map, vmap, fr, None, data_map, __th_1))
                                        )(st)
                                    )
                            )(xa_be_x64_const_i32_if_ok(op, None, data_map))
                        )
                )((
                        xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op), loc_map, vmap, fr))
                        if al_truthy(v_var_p)
                        else -1
                    ))
        )(al_eq(xa_air_v_op_tag(op), sym("var")))))
        return xa_be_x64_store_extra_call_args_loop(tail(extras), t0, tmp0, loc_map, vmap, fr, data_map, st1)

# Materialize immediate GPR and XMM call arguments after register-to-register parcopies complete.
def xa_be_x64_load_imm_call_args(imm_regs, loc_map, vmap, fr, data_map, st):
    if (imm_regs is None):
        return st
    else:
        it = head(imm_regs)
        rname = head(it)
        op = tail(it)
        gid = xa_be_x64_gpr_id(rname)
        if (gid >= 0):
            return xa_be_x64_load_imm_call_args(tail(imm_regs), loc_map, vmap, fr, data_map, xa_be_x64_load_const_reg(op, gid, None, data_map, st))
        else:
            xid = xa_be_x64_xmm_id(rname)
            return xa_be_x64_load_imm_call_args(tail(imm_regs), loc_map, vmap, fr, data_map, xa_be_x64_load_op_xmm(op, xid, loc_map, vmap, fr, data_map, st))

# Set up all arguments for a fixed-arity direct call: overflow args to gs:[512..],
# cycle-free register parcopy into rdi..r9 / xmm0..xmm7, then immediate loads.
def xa_be_x64_emit_fixed_args_setup(args, extra_pairs, valtbl, loc_map, vmap, fr, data_map, st):
    sp = xa_be_x64_split_call_args(args, 0, 0, 0, vmap, valtbl, loc_map, None, None, None)
    reg_pairs = xa_append_fast(nth(0, sp), extra_pairs)
    imm_regs = nth(1, sp)
    extras = nth(2, sp)
    n_qwords = nth(3, sp)
    st1 = xa_be_x64_store_extra_call_args(extras, n_qwords, loc_map, vmap, fr, data_map, st)
    movs = (None if (reg_pairs is None) else xa_be_x64_resolve_parcopy_fr(reg_pairs, fr))
    if (pairp(movs) and al_eq(head(movs), sym("err"))):
        raise RuntimeError(("Call parcopy error: " + nth(1, movs)))
    else:
        __th_1 = st1
        __th_2 = xa_be_x64_emit_parcopy_movs(movs, fr, __th_1)
        return xa_be_x64_load_imm_call_args(imm_regs, loc_map, vmap, fr, data_map, __th_2)

# Receive 1 or multiple return values into dsts
# Map multi-value return index 0..3 to its x86-64 return GPR (rax, rdx, rcx, r8).
def xa_be_x64_mv_reg_for_idx(i):
    __xar_case_k = i
    if al_equal(__xar_case_k, 0):
        return "rax"
    elif al_equal(__xar_case_k, 1):
        return "rdx"
    elif al_equal(__xar_case_k, 2):
        return "rcx"
    elif al_equal(__xar_case_k, 3):
        return "r8"
    else:
        return None

# Fill live excess multi-value destination slots with tagged nil when a callee returned a single value.
def xa_be_x64_emit_recv_fill_nil_xlocs(xlocs, lives, st):
    if ((xlocs is None) or (lives is None)):
        return st
    else:
        return xa_be_x64_emit_recv_fill_nil_xlocs(tail(xlocs), tail(lives), (
            xa_be_x64_store_const_xloc(head(xlocs), [sym("imm-nil")], None, None, st)
            if al_truthy(head(lives))
            else st
        ))

# Build parallel-copy pairs moving secondary return values (rdx, rcx, r8) into live destinations.
def xa_be_x64_mv_build_parcopy_123(raw_locs, lives, idx, acc):
    if ((raw_locs is None) or (lives is None) or (idx >= 4)):
        return reverse(acc)
    elif al_truthy(head(lives)):
        return xa_be_x64_mv_build_parcopy_123(tail(raw_locs), tail(lives), al_wrap((idx + 1)), cons(cons(head(raw_locs), xa_be_x64_mv_reg_for_idx(idx)), acc))
    else:
        return xa_be_x64_mv_build_parcopy_123(tail(raw_locs), tail(lives), al_wrap((idx + 1)), acc)

# Bounds-check multi-value return index >=4 against the 4-qword thread-context mv-roots area (TC 232..263).
def xa_be_x64_mv_off_ok_p(idx):
    return al_bool((al_wrap((232 + al_wrap((8 * al_wrap((idx - 4)))))) < 264))

# Verify FP/SIMD return count fits within the 8 XMM return registers (xmm0..xmm7).
def xa_be_x64_fp_ret_count_ok_p(n):
    return al_bool((n <= 8))

# Receive multi-value return slots 4..7 from gs:[232..256], clamping missing values to nil via mv-count.
def xa_be_x64_emit_recv_mv_extra_4plus(xlocs, lives, idx, fr, st):
    if ((xlocs is None) or (lives is None)):
        return st
    elif (not al_truthy(xa_be_x64_mv_off_ok_p(idx))):
        raise RuntimeError(("x64 MV recv overflow: mv-roots max 4 qwords (TC 232..263), got idx " + str(idx)))
    elif (not al_truthy(head(lives))):
        return xa_be_x64_emit_recv_mv_extra_4plus(tail(xlocs), tail(lives), al_wrap((idx + 1)), fr, st)
    else:
        xloc = head(xlocs)
        tmp1 = xa_be_x64_fr_tmp1(fr)
        gs_off = al_wrap((232 + al_wrap((8 * al_wrap((idx - 4))))))
        lnil_r = xa_be_x64_new_lbl(".Lmv4n_", st)
        lnil = head(lnil_r)
        ldone_r = xa_be_x64_new_lbl(".Lmv4d_", tail(lnil_r))
        ldone = head(ldone_r)
        st1 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (lambda __th_3: xa_be_x64_emit([5, "le", lnil], __th_3))(xa_be_x64_emit([10, 11, idx], __th_2))
                )(xa_be_x64_emit([2, 11, 5, tmp1], __th_1))
        )(tail(ldone_r))
        st2 = (
            xa_be_x64_emit([70, tail(xloc), gs_off], st1)
            if al_eq(head(xloc), sym("gpr"))
            else (
                lambda __th_1:
                    (lambda __th_2: xa_be_x64_store_gpr(xloc, 11, __th_2))(xa_be_x64_emit([70, 11, gs_off], __th_1))
            )(st1)
        )
        st3 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (
                                    lambda __th_4:
                                        xa_be_x64_emit([0, ldone], __th_4)
                                )(xa_be_x64_store_const_xloc(xloc, [sym("imm-nil")], None, None, __th_3))
                        )(xa_be_x64_emit([0, lnil], __th_2))
                )(xa_be_x64_emit([7, ldone], __th_1))
        )(st2)
        return xa_be_x64_emit_recv_mv_extra_4plus(tail(xlocs), tail(lives), al_wrap((idx + 1)), fr, st3)

# Advance past the first n elements of a list (used to slice return destinations 4+).
def xa_be_x64_drop_first_n(xs, n):
    if ((xs is None) or (n <= 0)):
        return xs
    else:
        return xa_be_x64_drop_first_n(tail(xs), al_wrap((n - 1)))

# Cycle-free multi-value GPR receiver (shared by call return & catch handler entry!):
# Expects raw RA locations (`ra-locs`), resolved x64 locations (`xlocs`), and `live-flags` (len >= 2).
def xa_be_x64_emit_mv_gpr_recv_core(ra_locs, xlocs, live_flags, fr, skip_clear_marker_p, st):
    n = xa_list_len(xlocs)
    lsng_r = xa_be_x64_new_lbl(".Lmvsng_", st)
    lsng = head(lsng_r)
    ldone_r = xa_be_x64_new_lbl(".Lmvdon_", tail(lsng_r))
    ldone = head(ldone_r)
    xloc0 = head(xlocs)
    live0 = head(live_flags)
    tmp0 = xa_be_x64_fr_tmp0(fr)
    tmp1 = xa_be_x64_fr_tmp1(fr)
    pairs123 = xa_be_x64_mv_build_parcopy_123(tail(ra_locs), tail(live_flags), 1, None)
    movs123 = (None if (pairs123 is None) else xa_air_ra_resolve_parcopy(pairs123, "r11"))
    st0 = tail(ldone_r)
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
                                                                    (lambda __th_9: xa_be_x64_emit([76, "le", 2, 0], __th_9))(xa_be_x64_emit([10, 11, 1], __th_8))
                                                            )(xa_be_x64_emit([4, 0, 7], __th_7))
                                                    )(xa_be_x64_emit([3, 5, tmp1, 11], __th_6))
                                            )(xa_be_x64_emit([70, 11, 216], __th_5))
                                    )(xa_be_x64_emit([3, 5, tmp0, 0], __th_4))
                            )(xa_be_x64_emit([5, "ne", lsng], __th_3))
                    )(xa_be_x64_emit([22, 11, 4], __th_2))
            )(xa_be_x64_emit([70, 11, 224], __th_1))
    )(st0)
    st2 = (
        (
            lambda __th_1:
                (lambda __th_2: xa_be_x64_emit([76, "le", 1, 0], __th_2))(xa_be_x64_emit([10, 11, 2], __th_1))
        )(st1)
        if (n >= 3)
        else st1
    )
    st3 = (
        (
            lambda __th_1:
                (lambda __th_2: xa_be_x64_emit([76, "le", 8, 0], __th_2))(xa_be_x64_emit([10, 11, 3], __th_1))
        )(st2)
        if (n >= 4)
        else st2
    )
    st4 = (
        raise_err(("MV recv parcopy error: " + nth(1, movs123)))
        if (pairp(movs123) and al_eq(head(movs123), sym("err")))
        else xa_be_x64_emit_parcopy_movs(movs123, fr, st3)
    )
    rest4 = xa_be_x64_drop_first_n(xlocs, 4)
    rest4_l = xa_be_x64_drop_first_n(live_flags, 4)
    st4b = xa_be_x64_emit_recv_mv_extra_4plus(rest4, rest4_l, 4, fr, st4)
    st4c = (
        (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_x64_store_gpr(xloc0, 11, __th_2)
                )(xa_be_x64_emit([2, 11, 5, tmp0], __th_1))
        )(st4b)
        if al_truthy(live0)
        else st4b
    )
    st4d = (
        lambda __th_1:
            (lambda __th_2: xa_be_x64_emit([0, lsng], __th_2))(xa_be_x64_emit([7, ldone], __th_1))
    )(st4c)
    st4e = (xa_be_x64_store_gpr(xloc0, 0, st4d) if al_truthy(live0) else st4d)
    st5 = (
        lambda __th_1:
            (
                lambda __th_2:
                    xa_be_x64_emit([0, ldone], __th_2)
            )(xa_be_x64_emit_recv_fill_nil_xlocs(tail(xlocs), tail(live_flags), __th_1))
    )(st4e)
    if al_truthy(skip_clear_marker_p):
        return st5
    else:
        __th_1 = st5
        __th_2 = xa_be_x64_emit([4, 11, 0], __th_1)
        return xa_be_x64_emit([71, 224, 11], __th_2)

# Check whether a named AIR vreg has a live RA interval (used to skip storing dead results).
def xa_be_x64_vname_live_p(vname, vmap, live_m):
    vid = xa_air_ra_vmap_get(vmap, vname)
    return (xa_be_x64_live_vid_p(live_m, vid) if (not (vid is None)) else None)

# Partition call return destinations into GPR return lanes and xmm0..xmm7 FP/SIMD parcopy pairs.
def xa_be_x64_split_recv_dsts(dsts, loc_map, vmap, fr, fidx, gpr_ra, gpr_xl, gpr_live, fp_pairs):
    if (dsts is None):
        return [reverse(gpr_ra), reverse(gpr_xl), reverse(gpr_live), reverse(fp_pairs)]
    else:
        d = head(dsts)
        dname = xa_air_v_dst_name(d)
        dty = xa_air_v_dst_type(d)
        rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep(dty))
        fp_or_simd = (al_eq(rk, sym("fp")) or al_eq(rk, sym("simd")))
        vid = xa_air_ra_vmap_get(vmap, dname)
        live_p = xa_be_x64_live_vid_p(xa_be_x64_fr_live_m(fr), vid)
        loc0 = loc_map.get(vid)
        loc = (
            [sym("simd-slot"), nth(1, loc0)]
            if (al_eq(rk, sym("simd")) and al_truthy(xa_air_ra_raw_slot_p(loc0)))
            else loc0
        )
        tfp = ["xmm0", "xmm1", "xmm2", "xmm3", "xmm4", "xmm5", "xmm6", "xmm7"]
        if al_truthy(fp_or_simd):
            if (not al_truthy(xa_be_x64_fp_ret_count_ok_p(al_wrap((fidx + 1))))):
                raise RuntimeError(("x64 recv FP overflow: max 8 FP/SIMD return regs, got idx " + str(fidx)))
            else:
                np = (cons(cons(loc, nth(fidx, tfp)), fp_pairs) if al_truthy(live_p) else fp_pairs)
                return xa_be_x64_split_recv_dsts(tail(dsts), loc_map, vmap, fr, al_wrap((fidx + 1)), gpr_ra, gpr_xl, gpr_live, np)
        else:
            return xa_be_x64_split_recv_dsts(tail(dsts), loc_map, vmap, fr, fidx, cons(loc, gpr_ra), cons(xa_be_x64_resolve_loc(loc, fr), gpr_xl), cons(live_p, gpr_live), fp_pairs)

# Lower single- or multi-value call return reception across both XMM and GPR/TC return lanes.
def xa_be_x64_emit_recv_results(dsts, loc_map, vmap, fr, st):
    if (dsts is None):
        return st
    else:
        sp = xa_be_x64_split_recv_dsts(dsts, loc_map, vmap, fr, 0, None, None, None, None)
        gpr_ra = nth(0, sp)
        gpr_xl = nth(1, sp)
        gpr_live = nth(2, sp)
        fp_pairs = nth(3, sp)
        fp_movs = (None if (fp_pairs is None) else xa_be_x64_resolve_parcopy_fr(fp_pairs, fr))
        st1 = (
            raise_err(("Recv FP parcopy error: " + nth(1, fp_movs)))
            if (pairp(fp_movs) and al_eq(head(fp_movs), sym("err")))
            else xa_be_x64_emit_parcopy_movs(fp_movs, fr, st)
        )
        ng = xa_list_len(gpr_xl)
        if al_num_eq(ng, 0):
            return st1
        elif al_num_eq(ng, 1):
            if al_truthy(head(gpr_live)):
                return xa_be_x64_store_gpr(head(gpr_xl), 0, st1)
            else:
                return st1
        else:
            return xa_be_x64_emit_mv_gpr_recv_core(gpr_ra, gpr_xl, gpr_live, fr, None, st1)

# True when no destination in `dsts` has a use (operand of any instruction, terminator or edge copy).
def xa_be_x64_dsts_unused_p(dsts, use_cnt_m):
    if (dsts is None):
        return True
    elif (not (xa_be_x64_use_cnt(use_cnt_m, xa_air_v_dst_name(head(dsts))) is None)):
        return None
    else:
        return xa_be_x64_dsts_unused_p(tail(dsts), use_cnt_m)

# Destinations a call must receive: a multi-result call whose results after the first are never used receives only
# its first result (no MV-marker pre-clear, check or nil fill); `xa-be-x64-mv-post-clear` then clears the marker.
def xa_be_x64_mv_live_dsts(dsts, use_cnt_m):
    if (pairp(dsts) and
        pairp(tail(dsts)) and
        al_truthy(xa_be_x64_dsts_unused_p(tail(dsts), use_cnt_m))):
        return [head(dsts)]
    else:
        return dsts

# After a call whose unused extra results were dropped, clear gs:[224] so no MV marker the callee published
# outlives the call site (the same final marker state as the full MV receive sequence).
def xa_be_x64_mv_post_clear(dsts, rdsts, st):
    if (xa_list_len(dsts) > xa_list_len(rdsts)):
        return xa_be_x64_emit([150, 224, 0], st)
    else:
        return st

# Receive an `mv-exact` call's results (xa-air-l-exact-mv-loop): rax/rdx/rcx/r8 by one parallel copy, 4..7 from
# gs:[232..256], no marker/count check or nil fill; then clear the marker as after any MV receive.
def xa_be_x64_emit_recv_exact(dsts, loc_map, vmap, fr, st):
    sp = xa_be_x64_split_recv_dsts(dsts, loc_map, vmap, fr, 0, None, None, None, None)
    gpr_ra = nth(0, sp)
    gpr_xl = nth(1, sp)
    gpr_live = nth(2, sp)
    fp_pairs = nth(3, sp)
    fp_movs = (None if (fp_pairs is None) else xa_be_x64_resolve_parcopy_fr(fp_pairs, fr))
    st1 = (
        raise_err(("Recv FP parcopy error: " + nth(1, fp_movs)))
        if (pairp(fp_movs) and al_eq(head(fp_movs), sym("err")))
        else xa_be_x64_emit_parcopy_movs(fp_movs, fr, st)
    )
    pairs = xa_be_x64_mv_build_parcopy_123(gpr_ra, gpr_live, 0, None)
    movs = (None if (pairs is None) else xa_air_ra_resolve_parcopy(pairs, "r11"))
    __th_1 = (
        raise_err(("MV exact recv parcopy error: " + nth(1, movs)))
        if (pairp(movs) and al_eq(head(movs), sym("err")))
        else xa_be_x64_emit_parcopy_movs(movs, fr, st1)
    )
    __th_2 = xa_be_x64_emit_recv_exact_4plus(xa_be_x64_drop_first_n(gpr_xl, 4), xa_be_x64_drop_first_n(gpr_live, 4), 4, __th_1)
    return xa_be_x64_emit([150, 224, 0], __th_2)

# Load exact-MV results 4..7 from the thread-context mv-roots area gs:[232..256] into their live destinations.
def xa_be_x64_emit_recv_exact_4plus(xlocs, lives, idx, st):
    if ((xlocs is None) or (lives is None)):
        return st
    elif (not al_truthy(xa_be_x64_mv_off_ok_p(idx))):
        raise RuntimeError(("x64 MV recv overflow: mv-roots max 4 qwords (TC 232..263), got idx " + str(idx)))
    elif (not al_truthy(head(lives))):
        return xa_be_x64_emit_recv_exact_4plus(tail(xlocs), tail(lives), al_wrap((idx + 1)), st)
    else:
        xloc = head(xlocs)
        gs_off = al_wrap((232 + al_wrap((8 * al_wrap((idx - 4))))))
        st1 = (
            xa_be_x64_emit([70, tail(xloc), gs_off], st)
            if al_eq(head(xloc), sym("gpr"))
            else (
                lambda __th_1:
                    (lambda __th_2: xa_be_x64_store_gpr(xloc, 11, __th_2))(xa_be_x64_emit([70, 11, gs_off], __th_1))
            )(st)
        )
        return xa_be_x64_emit_recv_exact_4plus(tail(xlocs), tail(lives), al_wrap((idx + 1)), st1)

# Return true when all closure-call arguments are GPR/val (eligible for the inline direct-call fast path).
def xa_be_x64_args_all_gpr_p(args, valtbl):
    if (args is None):
        return True
    else:
        oty = xa_air_v_op_type(head(args), valtbl)
        rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep(("val" if (oty is None) else oty)))
        if (al_eq(rk, sym("fp")) or al_eq(rk, sym("simd"))):
            return None
        else:
            return xa_be_x64_args_all_gpr_p(tail(args), valtbl)

# Lower call.clo / h.mv.call: inline tag-4 + arity check with direct indirect call for <=6 GPR args,
# falling back to GC-staged argv + rt_call_clo for variadic, mismatched, or multi-value calls.
def xa_be_x64_emit_call_clo(dsts, args, loc_map, vmap, fr, valtbl, data_map, st):
    op_clo = head(args)
    cargs = tail(args)
    argc = xa_list_len(cargs)
    if ((argc <= 6) and
        (xa_list_len(dsts) <= 1) and
        al_truthy(xa_be_x64_args_all_gpr_p(cargs, valtbl))):
        lslow_r = xa_be_x64_new_lbl(".Lccslw_", st)
        lslow = head(lslow_r)
        ldone_r = xa_be_x64_new_lbl(".Lccdn_", tail(lslow_r))
        ldone = head(ldone_r)
        st0 = tail(ldone_r)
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
        st4 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (lambda __th_3: xa_be_x64_emit([0, ldone], __th_3))(xa_be_x64_emit([59, 11], __th_2))
                )(xa_be_x64_emit([2, 11, 10, 4], __th_1))
        )(st3)
        st5a = xa_be_x64_stage_argv_loop(cargs, 0, argc, fr, loc_map, vmap, data_map, [cons([0, lslow], nth(1, st4)), nth(0, st4), nth(2, st4)])
        st5b = (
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
                                                        xa_be_x64_emit([7, ldone], __th_6)
                                                )(xa_be_x64_scrub_stage_slots(argc, fr, __th_5))
                                        )(xa_be_x64_emit([9, "rt_call_clo"], __th_4))
                                )(xa_be_x64_emit(
                                        ([4, 2, 0] if al_num_eq(argc, 0) else [14, 2, 5, xa_be_x64_stage_argv_off(fr, argc)]),
                                        __th_3
                                    ))
                        )(xa_be_x64_emit([4, 6, argc], __th_2))
                )(xa_be_x64_load_op_gpr(op_clo, 7, loc_map, vmap, fr, None, data_map, __th_1))
        )(st5a)
        st5 = [nth(1, st5b), nth(0, st5b), nth(2, st5b)]
        return xa_be_x64_emit_recv_results(dsts, loc_map, vmap, fr, st5)
    else:
        st0 = (xa_be_x64_emit([150, 224, 0], st) if (xa_list_len(dsts) > 1) else st)
        st1 = xa_be_x64_stage_argv_loop(cargs, 0, argc, fr, loc_map, vmap, data_map, st0)
        st2 = xa_be_x64_load_op_gpr(op_clo, 7, loc_map, vmap, fr, None, data_map, st1)
        __th_1 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                xa_be_x64_emit([9, "rt_call_clo"], __th_3)
                        )(xa_be_x64_emit(
                                ([4, 2, 0] if al_num_eq(argc, 0) else [14, 2, 5, xa_be_x64_stage_argv_off(fr, argc)]),
                                __th_2
                            ))
                )(xa_be_x64_emit([4, 6, argc], __th_1))
        )(st2)
        __th_2 = xa_be_x64_scrub_stage_slots(argc, fr, __th_1)
        return xa_be_x64_emit_recv_results(dsts, loc_map, vmap, fr, __th_2)

# Nursery-window half of the inline TC-window probes: `ro >=u gs:[16]` (nursery-start) and `ro >=u gs:[65488]`
# (arena-base) else jump to `lmiss`, then `cmp ro, r13` (the pinned nursery end) taking `j<last-cc> last-lbl`. Reads
# only clean TC slots and clobbers r10 and RFLAGS.
# local
def xa_be_x64_emit_nursery_win(ro, lmiss, last_cc, last_lbl, st):
    __th_1 = st
    __th_2 = xa_be_x64_emit([70, 10, 16], __th_1)
    __th_3 = xa_be_x64_emit([22, ro, 10], __th_2)
    __th_4 = xa_be_x64_emit([5, "b", lmiss], __th_3)
    __th_5 = xa_be_x64_emit([70, 10, 65488], __th_4)
    __th_6 = xa_be_x64_emit([22, ro, 10], __th_5)
    __th_7 = xa_be_x64_emit([5, "b", lmiss], __th_6)
    __th_8 = xa_be_x64_emit([22, ro, 13], __th_7)
    return xa_be_x64_emit([5, last_cc, last_lbl], __th_8)

# Out-of-line slow half of x86-64 `rt_w1d_vec_writable`: calls shared leaf `rt_x64_wr_slow(r10=obj) -> r10=0|1`
# (checks no-arena, sandbox 0|3, writable old space, or exclusive non-frozen leaf slab; clobbers r10/r11/RFLAGS).
# local
def xa_be_x64_emit_old_win(ro, lno, st):
    __th_1 = st
    __th_2 = xa_be_x64_emit([1, 10, ro], __th_1)
    __th_3 = xa_be_x64_emit([9, "rt_x64_wr_slow"], __th_2)
    __th_4 = xa_be_x64_emit([28, 10, 10], __th_3)
    return xa_be_x64_emit([5, "e", lno], __th_4)

# Lower call.rt using either GC-staged (argc, argv) for variadic runtime entries or fixed SysV setup.
# Inline x86-64 fast path for `call.rt rt_w1d_in_nursery(obj) -> i64`: tests
# `obj >=u gs:[16]` (nursery-start), `obj >=u gs:[65488]` (arena-base), and
# `obj <u r13` (pinned heap limit == nursery-end) using only clean TC slots
# (`xav-tc-clean-p`) and scratch regs r10/r11 (zero call, zero XMM/GPR spills).
# local
def xa_be_x64_emit_in_nursery(d0, op_obj, loc_map, vmap, fr, data_map, st):
    dloc = xa_be_x64_vreg_loc(xa_air_v_dst_name(d0), loc_map, vmap, fr)
    dg = xa_be_x64_op_gpr_id(dloc)
    rd = (dg if (dg >= 0) else 11)
    lno_r = xa_be_x64_new_lbl(".Linn_", st)
    lno = head(lno_r)
    ldn_r = xa_be_x64_new_lbl(".Lind_", tail(lno_r))
    ldn = head(ldn_r)
    __th_1 = tail(ldn_r)
    __th_2 = xa_be_x64_load_op_gpr(op_obj, 11, loc_map, vmap, fr, None, data_map, __th_1)
    __th_3 = xa_be_x64_emit_nursery_win(11, lno, "ae", lno, __th_2)
    __th_4 = xa_be_x64_emit([4, rd, 1], __th_3)
    __th_5 = xa_be_x64_emit([7, ldn], __th_4)
    __th_6 = xa_be_x64_emit([0, lno], __th_5)
    __th_7 = xa_be_x64_emit([4, rd, 0], __th_6)
    __th_8 = xa_be_x64_emit([0, ldn], __th_7)
    return xa_be_x64_store_gpr(dloc, rd, __th_8)

# Inline x86-64 fast path for `call.rt rt_w1d_vec_writable(obj) -> i64`: accepts nursery
# (`obj >=u gs:[16] && obj >=u gs:[65488] && obj <u r13`) OR thread-local old space
# (`gs:[65488] == 0 && gs:[65496] == 0 && gs:[320] == 0 && gs:[40] <=u obj <u gs:[56]`).
# local
def xa_be_x64_emit_vec_writable(d0, op_obj, loc_map, vmap, fr, data_map, st):
    dloc = xa_be_x64_vreg_loc(xa_air_v_dst_name(d0), loc_map, vmap, fr)
    dg = xa_be_x64_op_gpr_id(dloc)
    rd = (dg if (dg >= 0) else 11)
    lold_r = xa_be_x64_new_lbl(".Lvw_o_", st)
    lold = head(lold_r)
    lno_r = xa_be_x64_new_lbl(".Lvw_n_", tail(lold_r))
    lno = head(lno_r)
    ldn_r = xa_be_x64_new_lbl(".Lvw_d_", tail(lno_r))
    ldn = head(ldn_r)
    __th_1 = tail(ldn_r)
    __th_2 = xa_be_x64_load_op_gpr(op_obj, 11, loc_map, vmap, fr, None, data_map, __th_1)
    __th_3 = xa_be_x64_emit_nursery_win(11, lold, "ae", lold, __th_2)
    __th_4 = xa_be_x64_emit([4, rd, 1], __th_3)
    __th_5 = xa_be_x64_emit([7, ldn], __th_4)
    __th_6 = xa_be_x64_emit([0, lold], __th_5)
    __th_7 = xa_be_x64_emit_old_win(11, lno, __th_6)
    __th_8 = xa_be_x64_emit([4, rd, 1], __th_7)
    __th_9 = xa_be_x64_emit([7, ldn], __th_8)
    __th_10 = xa_be_x64_emit([0, lno], __th_9)
    __th_11 = xa_be_x64_emit([4, rd, 0], __th_10)
    __th_12 = xa_be_x64_emit([0, ldn], __th_11)
    return xa_be_x64_store_gpr(dloc, rd, __th_12)

# Branch-fused form of the two probes above (`vw-p`: `rt_w1d_vec_writable`, else `rt_w1d_in_nursery`) for a
# `br` on `w != 0`: jumps straight to the writable edge `wlbl` and the miss edge `nlbl` with no 0/1 result, `test` or
# `jz`. A nursery hit takes one forward `jb wlbl` over the inline old-space half (which falls through to the writable
# edge when `w-fall-p`); the in-nursery probe falls through on a hit instead. Kept inline so a frameless leaf never
# needs a cold-section frame bridge. The object address is read from its own GPR when it has one (else loaded into
# r11); only r10, r11 and RFLAGS are clobbered.
def xa_be_x64_emit_wr_probe_br(vw_p, op_obj, wlbl, nlbl, w_fall_p, loc_map, vmap, fr, data_map, st):
    g = (
        xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_obj), loc_map, vmap, fr))
        if al_eq(xa_air_v_op_tag(op_obj), sym("var"))
        else -1
    )
    ro = (g if ((g >= 0) and (not al_num_eq(g, 4)) and (not al_num_eq(g, 10))) else 11)
    st0 = (
        xa_be_x64_load_op_gpr(op_obj, 11, loc_map, vmap, fr, None, data_map, st)
        if al_num_eq(ro, 11)
        else st
    )
    lold_r = (xa_be_x64_new_lbl(".Lvwo_", st0) if al_truthy(vw_p) else cons(nlbl, st0))
    lold = head(lold_r)
    st1 = (
        (
            lambda __th_1:
                (
                    lambda __th_2:
                        (lambda __th_3: xa_be_x64_emit_old_win(ro, nlbl, __th_3))(xa_be_x64_emit([0, lold], __th_2))
                )(xa_be_x64_emit_nursery_win(ro, lold, "b", wlbl, __th_1))
        )(tail(lold_r))
        if al_truthy(vw_p)
        else xa_be_x64_emit_nursery_win(ro, nlbl, "ae", nlbl, tail(lold_r))
    )
    if al_truthy(w_fall_p):
        return st1
    else:
        return xa_be_x64_emit([7, wlbl], st1)

def xa_be_x64_emit_call_rt(dsts, args, loc_map, vmap, fr, valtbl, data_map, st):
    rt_name = xa_air_v_callee_name(args)
    cargs = tail(args)
    var_p = xa_be_x64_rt_variadic_p(rt_name)
    st0 = (xa_be_x64_emit([150, 224, 0], st) if (xa_list_len(dsts) > 1) else st)
    if (al_equal(rt_name, "rt_w1d_in_nursery") and
        al_num_eq(xa_list_len(cargs), 1) and
        al_num_eq(xa_list_len(dsts), 1)):
        return xa_be_x64_emit_in_nursery(head(dsts), head(cargs), loc_map, vmap, fr, data_map, st0)
    elif (al_equal(rt_name, "rt_w1d_vec_writable") and
        al_num_eq(xa_list_len(cargs), 1) and
        al_num_eq(xa_list_len(dsts), 1)):
        return xa_be_x64_emit_vec_writable(head(dsts), head(cargs), loc_map, vmap, fr, data_map, st0)
    elif (al_equal(rt_name, "rt_w1d_hash_seed") and (cargs is None) and al_num_eq(xa_list_len(dsts), 1)):
        dloc = xa_be_x64_vreg_loc(xa_air_v_dst_name(head(dsts)), loc_map, vmap, fr)
        dg = xa_be_x64_op_gpr_id(dloc)
        if (dg >= 0):
            return xa_be_x64_emit([16, dg, "rt_hash_seed"], st0)
        else:
            __th_1 = st0
            __th_2 = xa_be_x64_emit([16, 11, "rt_hash_seed"], __th_1)
            return xa_be_x64_store_gpr(dloc, 11, __th_2)
    elif al_truthy(var_p):
        argc = xa_list_len(cargs)
        st1 = xa_be_x64_stage_argv_loop(cargs, 0, argc, fr, loc_map, vmap, data_map, st0)
        __th_1 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                xa_be_x64_emit([9, rt_name], __th_3)
                        )(xa_be_x64_emit(
                                ([4, 6, 0] if al_num_eq(argc, 0) else [14, 6, 5, xa_be_x64_stage_argv_off(fr, argc)]),
                                __th_2
                            ))
                )(xa_be_x64_emit([4, 7, argc], __th_1))
        )(st1)
        __th_2 = xa_be_x64_scrub_stage_slots(argc, fr, __th_1)
        return xa_be_x64_emit_recv_results(dsts, loc_map, vmap, fr, __th_2)
    else:
        st1 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_x64_emit([9, rt_name], __th_2)
                )(xa_be_x64_emit_fixed_args_setup(cargs, None, valtbl, loc_map, vmap, fr, data_map, __th_1))
        )(st0)
        return xa_be_x64_emit_recv_results(dsts, loc_map, vmap, fr, st1)

# Count GPR and FP arguments for C-ABI call.ext / call.ext.raw, returning (cons ngpr nfp).
def xa_be_x64_count_c_args(cargs, valtbl, ng, nf):
    if (cargs is None):
        return cons(ng, nf)
    else:
        oty = xa_air_v_op_type(head(cargs), valtbl)
        rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep(("i64" if (oty is None) else oty)))
        if al_eq(rk, sym("fp")):
            return xa_be_x64_count_c_args(tail(cargs), valtbl, ng, al_wrap((nf + 1)))
        else:
            return xa_be_x64_count_c_args(tail(cargs), valtbl, al_wrap((ng + 1)), nf)

# Store the single raw C-ABI return value (rax or xmm0) into optional destination without touching gs:.
def xa_be_x64_emit_recv_c_ret(dsts, loc_map, vmap, fr, st):
    if (dsts is None):
        return st
    else:
        d0 = head(dsts)
        dty = xa_air_v_dst_type(d0)
        xloc = xa_be_x64_vreg_loc(xa_air_v_dst_name(d0), loc_map, vmap, fr)
        if (al_equal(dty, "f64") or al_equal(dty, "f32")):
            return xa_be_x64_store_xmm(xloc, 0, fr, st)
        else:
            return xa_be_x64_store_gpr(xloc, 0, st)

# Classify outbound C-ABI arguments for x86-64 (SysV or Win64) into (idx class slot size) records.
def xa_be_x64_classify_c_args_loop(cargs, valtbl, win64_p, idx, gi, fi, so, acc):
    if (cargs is None):
        return cons(reverse(acc), [gi, fi, so])
    else:
        op = head(cargs)
        oty = xa_air_v_op_type(op, valtbl)
        rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep(("i64" if (oty is None) else oty)))
        is_fp = al_eq(rk, sym("fp"))
        if al_truthy(win64_p):
            if (idx < 4):
                return xa_be_x64_classify_c_args_loop(tail(cargs), valtbl, True, al_wrap((idx + 1)), (gi if al_truthy(is_fp) else al_wrap((gi + 1))), (al_wrap((fi + 1)) if al_truthy(is_fp) else fi), so, cons([idx, ("fpr" if al_truthy(is_fp) else "gpr"), idx, 8, op, is_fp], acc))
            else:
                return xa_be_x64_classify_c_args_loop(tail(cargs), valtbl, True, al_wrap((idx + 1)), gi, fi, al_wrap((so + 8)), cons([idx, "stack", so, 8, op, is_fp], acc))
        elif al_truthy(is_fp):
            if (fi < 8):
                return xa_be_x64_classify_c_args_loop(tail(cargs), valtbl, None, al_wrap((idx + 1)), gi, al_wrap((fi + 1)), so, cons([idx, "fpr", fi, 8, op, True], acc))
            else:
                return xa_be_x64_classify_c_args_loop(tail(cargs), valtbl, None, al_wrap((idx + 1)), gi, fi, al_wrap((so + 8)), cons([idx, "stack", so, 8, op, True], acc))
        elif (gi < 6):
            return xa_be_x64_classify_c_args_loop(tail(cargs), valtbl, None, al_wrap((idx + 1)), al_wrap((gi + 1)), fi, so, cons([idx, "gpr", gi, 8, op, None], acc))
        else:
            return xa_be_x64_classify_c_args_loop(tail(cargs), valtbl, None, al_wrap((idx + 1)), gi, fi, al_wrap((so + 8)), cons([idx, "stack", so, 8, op, None], acc))

# Map x86-64 C-ABI GPR slot index to register name for SysV (rdi..r9) or Win64 (rcx,rdx,r8,r9).
def xa_be_x64_c_gpr_name(slot, win64_p):
    if al_truthy(win64_p):
        __xar_case_k = slot
        if al_equal(__xar_case_k, 0):
            return "rcx"
        elif al_equal(__xar_case_k, 1):
            return "rdx"
        elif al_equal(__xar_case_k, 2):
            return "r8"
        else:
            return "r9"
    else:
        __xar_case_k = slot
        if al_equal(__xar_case_k, 0):
            return "rdi"
        elif al_equal(__xar_case_k, 1):
            return "rsi"
        elif al_equal(__xar_case_k, 2):
            return "rdx"
        elif al_equal(__xar_case_k, 3):
            return "rcx"
        elif al_equal(__xar_case_k, 4):
            return "r8"
        else:
            return "r9"

# Map Win64 GPR slot index 0..3 to hardware register number (rcx=1, rdx=2, r8=8, r9=9).
def xa_be_x64_win64_gpr_id(slot):
    __xar_case_k = slot
    if al_equal(__xar_case_k, 0):
        return 1
    elif al_equal(__xar_case_k, 1):
        return 2
    elif al_equal(__xar_case_k, 2):
        return 8
    else:
        return 9

# Map FPR slot index 0..7 to XMM register name ("xmm0".."xmm7").
def xa_be_x64_c_fpr_name(slot):
    __xar_case_k = slot
    if al_equal(__xar_case_k, 0):
        return "xmm0"
    elif al_equal(__xar_case_k, 1):
        return "xmm1"
    elif al_equal(__xar_case_k, 2):
        return "xmm2"
    elif al_equal(__xar_case_k, 3):
        return "xmm3"
    elif al_equal(__xar_case_k, 4):
        return "xmm4"
    elif al_equal(__xar_case_k, 5):
        return "xmm5"
    elif al_equal(__xar_case_k, 6):
        return "xmm6"
    else:
        return "xmm7"

# Store all stack-classified C-ABI arguments into [rsp + shadow-bytes + stack-off] before reg parcopy.
def xa_be_x64_store_c_stack_args(items, shadow_bytes, loc_map, vmap, fr, data_map, st):
    if (items is None):
        return st
    else:
        it = head(items)
        cls = nth(1, it)
        slot = nth(2, it)
        op = nth(4, it)
        is_fp = nth(5, it)
        if (not al_equal(cls, "stack")):
            return xa_be_x64_store_c_stack_args(tail(items), shadow_bytes, loc_map, vmap, fr, data_map, st)
        else:
            dst_off = al_wrap((shadow_bytes + slot))
            st2 = (
                (
                    (
                        lambda xloc:
                            (
                                xa_be_x64_emit([96, 4, dst_off, tail(xloc)], st)
                                if (pairp(xloc) and al_eq(head(xloc), sym("xmm")))
                                else (lambda s1: xa_be_x64_emit([3, 4, dst_off, 11], s1))(xa_be_x64_emit([2, 11, 5, tail(xloc)], st))
                            )
                    )(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op), loc_map, vmap, fr))
                    if al_eq(xa_air_v_op_tag(op), sym("var"))
                    else (
                        lambda s1:
                            xa_be_x64_emit([3, 4, dst_off, 11], s1)
                    )(xa_be_x64_load_op_gpr(op, 11, loc_map, vmap, fr, None, data_map, st))
                )
                if al_truthy(is_fp)
                else (
                    lambda s1:
                        xa_be_x64_emit([3, 4, dst_off, 11], s1)
                )(xa_be_x64_load_op_gpr(op, 11, loc_map, vmap, fr, None, data_map, st))
            )
            return xa_be_x64_store_c_stack_args(tail(items), shadow_bytes, loc_map, vmap, fr, data_map, st2)

# Split register-classified C-ABI args into parallel-copy pairs and immediate loads.
def xa_be_x64_split_c_reg_args(items, win64_p, vmap, loc_map, reg_pairs, imm_regs):
    if (items is None):
        return cons(reverse(reg_pairs), reverse(imm_regs))
    else:
        it = head(items)
        cls = nth(1, it)
        slot = nth(2, it)
        op = nth(4, it)
        if al_equal(cls, "stack"):
            return xa_be_x64_split_c_reg_args(tail(items), win64_p, vmap, loc_map, reg_pairs, imm_regs)
        else:
            dname = (xa_be_x64_c_fpr_name(slot) if al_equal(cls, "fpr") else xa_be_x64_c_gpr_name(slot, win64_p))
            if al_eq(xa_air_v_op_tag(op), sym("var")):
                src_loc = loc_map.get(xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(op)))
                return xa_be_x64_split_c_reg_args(tail(items), win64_p, vmap, loc_map, cons(cons(dname, src_loc), reg_pairs), imm_regs)
            else:
                return xa_be_x64_split_c_reg_args(tail(items), win64_p, vmap, loc_map, reg_pairs, cons(cons(dname, op), imm_regs))

# Duplicate Win64 variadic float arguments in slots 0..3 into their matching GPR (rcx/rdx/r8/r9).
def xa_be_x64_win64_dup_var_floats(items, nfixed, st):
    if (items is None):
        return st
    else:
        it = head(items)
        idx = nth(0, it)
        cls = nth(1, it)
        slot = nth(2, it)
        if ((nfixed > 0) and (idx >= nfixed) and al_equal(cls, "fpr") and (slot < 4)):
            return xa_be_x64_win64_dup_var_floats(tail(items), nfixed, xa_be_x64_emit([80, xa_be_x64_win64_gpr_id(slot), slot], st))
        else:
            return xa_be_x64_win64_dup_var_floats(tail(items), nfixed, st)

# Emit register C-ABI argument setup (parcopy + immediates + Win64 variadic float duplication).
def xa_be_x64_emit_c_reg_args(items, win64_p, nfixed, loc_map, vmap, fr, data_map, st):
    sp = xa_be_x64_split_c_reg_args(items, win64_p, vmap, loc_map, None, None)
    reg_pairs = head(sp)
    imm_regs = tail(sp)
    movs = (None if (reg_pairs is None) else xa_be_x64_resolve_parcopy_fr(reg_pairs, fr))
    if (pairp(movs) and al_eq(head(movs), sym("err"))):
        raise RuntimeError(("C-ABI call parcopy error: " + nth(1, movs)))
    else:
        __th_1 = st
        __th_2 = xa_be_x64_emit_parcopy_movs(movs, fr, __th_1)
        __th_3 = xa_be_x64_load_imm_call_args(imm_regs, loc_map, vmap, fr, data_map, __th_2)
        return xa_be_x64_win64_dup_var_floats(items, nfixed, __th_3)

# Lower call.ext.raw for target descriptor td (SysV 0..16 args or Win64 0..16 args with 32B shadow space).
def xa_be_x64_emit_call_ext_raw_td(dsts, args, loc_map, vmap, fr, valtbl, data_map, td, st):
    c_name = xa_air_v_callee_name(args)
    nfixed = xa_air_v_op_arg1(nth(1, args))
    cargs = tail(tail(args))
    win64_p = (xa_tgt_win64_abi_p(td) if (not (td is None)) else None)
    cls_r = xa_be_x64_classify_c_args_loop(cargs, valtbl, win64_p, 0, 0, 0, 0, None)
    items = head(cls_r)
    meta = tail(cls_r)
    ng = nth(0, meta)
    nf = nth(1, meta)
    spill_bytes = nth(2, meta)
    if (xa_list_len(cargs) > 16):
        raise RuntimeError(("x64 call.ext.raw exceeds 16-parameter FFI v2 limit: " + c_name))
    elif ((not al_truthy(win64_p)) and al_num_eq(spill_bytes, 0)):
        st1 = xa_be_x64_emit_fixed_args_setup(cargs, None, valtbl, loc_map, vmap, fr, data_map, st)
        __th_1 = (xa_be_x64_emit([4, 0, nf], st1) if (nfixed > 0) else st1)
        __th_2 = xa_be_x64_emit([9, c_name], __th_1)
        return xa_be_x64_emit_recv_c_ret(dsts, loc_map, vmap, fr, __th_2)
    else:
        shadow_bytes = (32 if al_truthy(win64_p) else 0)
        raw_tot = al_wrap((shadow_bytes + spill_bytes))
        tot = (raw_tot if al_num_eq((raw_tot & 15), 0) else al_wrap((raw_tot + 8)))
        st1 = (xa_be_x64_emit([12, 4, tot], st) if (tot > 0) else st)
        st2 = xa_be_x64_store_c_stack_args(items, shadow_bytes, loc_map, vmap, fr, data_map, st1)
        st3 = xa_be_x64_emit_c_reg_args(items, win64_p, nfixed, loc_map, vmap, fr, data_map, st2)
        st4 = (xa_be_x64_emit([4, 0, nf], st3) if ((not al_truthy(win64_p)) and (nfixed > 0)) else st3)
        st5 = xa_be_x64_emit([9, c_name], st4)
        st6 = (xa_be_x64_emit([11, 4, tot], st5) if (tot > 0) else st5)
        return xa_be_x64_emit_recv_c_ret(dsts, loc_map, vmap, fr, st6)

# Lower call.ext.raw: pure SysV C-ABI call with zero gs:, hp/hl, or TC[70056] access.
def xa_be_x64_emit_call_ext_raw(dsts, args, loc_map, vmap, fr, valtbl, data_map, st):
    return xa_be_x64_emit_call_ext_raw_td(dsts, args, loc_map, vmap, fr, valtbl, data_map, None, st)

# Emit pre-call host gs: swap for SysV call.ext (saving Alien TC at [rsp+fp-off+16] and skipping when host gs is 0
# under standalone --out-obj via [rsp+fp-off+24]); uses wrgsbase when available or clobber-safe arch_prctl otherwise.
# local
def xa_be_x64_emit_ext_gs_pre(fp_off, zero_skip_p, lpre, lcall, st):
    __th_1 = st
    __th_2 = xa_be_x64_emit([70, 11, 0], __th_1)
    __th_3 = xa_be_x64_emit([3, 4, al_wrap((fp_off + 16)), 11], __th_2)
    __th_4 = xa_be_x64_emit([70, 10, 70032], __th_3)
    __th_5 = xa_be_x64_emit_if(zero_skip_p, [3, 4, al_wrap((fp_off + 24)), 10], __th_4)
    __th_6 = xa_be_x64_emit_if(zero_skip_p, [28, 10, 10], __th_5)
    __th_7 = xa_be_x64_emit_if(zero_skip_p, [5, "e", lcall], __th_6)
    __th_8 = xa_be_x64_emit([16, 11, "rt_has_fsgsbase"], __th_7)
    __th_9 = xa_be_x64_emit([10, 11, 0], __th_8)
    __th_10 = xa_be_x64_emit([5, "e", lpre], __th_9)
    __th_11 = xa_be_x64_emit([178, 10], __th_10)
    __th_12 = xa_be_x64_emit([7, lcall], __th_11)
    __th_13 = xa_be_x64_emit([0, lpre], __th_12)
    __th_14 = xa_be_x64_emit([18, 7], __th_13)
    __th_15 = xa_be_x64_emit([18, 6], __th_14)
    __th_16 = xa_be_x64_emit([18, 1], __th_15)
    __th_17 = xa_be_x64_emit([18, 2], __th_16)
    __th_18 = xa_be_x64_emit([4, 0, 158], __th_17)
    __th_19 = xa_be_x64_emit([4, 7, 4097], __th_18)
    __th_20 = xa_be_x64_emit([1, 6, 10], __th_19)
    __th_21 = xa_be_x64_emit([53], __th_20)
    __th_22 = xa_be_x64_emit([19, 2], __th_21)
    __th_23 = xa_be_x64_emit([19, 1], __th_22)
    __th_24 = xa_be_x64_emit([19, 6], __th_23)
    __th_25 = xa_be_x64_emit([19, 7], __th_24)
    return xa_be_x64_emit([0, lcall], __th_25)

# Emit post-call Alien gs: restore from [rsp+fp-off+16] (skipping when [rsp+fp-off+24] is 0 under standalone --out-obj),
# preserving return rax and xmm0 across wrgsbase or arch_prctl.
# local
def xa_be_x64_emit_ext_gs_post(fp_off, zero_skip_p, lpost, ldone, st):
    __th_1 = st
    __th_2 = xa_be_x64_emit_if(zero_skip_p, [2, 10, 4, al_wrap((fp_off + 24))], __th_1)
    __th_3 = xa_be_x64_emit_if(zero_skip_p, [28, 10, 10], __th_2)
    __th_4 = xa_be_x64_emit_if(zero_skip_p, [5, "e", ldone], __th_3)
    __th_5 = xa_be_x64_emit([2, 10, 4, al_wrap((fp_off + 16))], __th_4)
    __th_6 = xa_be_x64_emit([16, 11, "rt_has_fsgsbase"], __th_5)
    __th_7 = xa_be_x64_emit([10, 11, 0], __th_6)
    __th_8 = xa_be_x64_emit([5, "e", lpost], __th_7)
    __th_9 = xa_be_x64_emit([178, 10], __th_8)
    __th_10 = xa_be_x64_emit([7, ldone], __th_9)
    __th_11 = xa_be_x64_emit([0, lpost], __th_10)
    __th_12 = xa_be_x64_emit([3, 4, al_wrap((fp_off + 24)), 0], __th_11)
    __th_13 = xa_be_x64_emit([4, 0, 158], __th_12)
    __th_14 = xa_be_x64_emit([4, 7, 4097], __th_13)
    __th_15 = xa_be_x64_emit([1, 6, 10], __th_14)
    __th_16 = xa_be_x64_emit([53], __th_15)
    __th_17 = xa_be_x64_emit([2, 0, 4, al_wrap((fp_off + 24))], __th_16)
    return xa_be_x64_emit([0, ldone], __th_17)

# Lower call.ext for target descriptor td: combined 16B frame (shadow + stack args + FP-segment node),
# bypassing gs: save/restore under tc-r15 (Win64 and Android x86-64). Standalone --out-obj SysV skips both swaps
# while the startup host gs: (TC[70032]) is 0 and swaps whenever it is non-zero, matching xa-be-x64-emit-call-ext.
def xa_be_x64_emit_call_ext_td(dsts, args, loc_map, vmap, fr, valtbl, data_map, td, st):
    c_name = xa_air_v_callee_name(args)
    nfixed = xa_air_v_op_arg1(nth(1, args))
    cargs = tail(tail(args))
    win64_p = (xa_tgt_win64_abi_p(td) if (not (td is None)) else None)
    tc_r15_p = (xa_tgt_tc_r15_p(td) if (not (td is None)) else None)
    cls_r = xa_be_x64_classify_c_args_loop(cargs, valtbl, win64_p, 0, 0, 0, 0, None)
    items = head(cls_r)
    meta = tail(cls_r)
    nf = nth(1, meta)
    spill_bytes = nth(2, meta)
    cmod = nth(2, st)
    lib_p = (xa_cmod_lib_mode_p(cmod) if (not (cmod is None)) else None)
    out_obj_p = (xa_cmod_out_obj_p(cmod) if (not (cmod is None)) else None)
    swap_gs_p = (
        al_bool((not al_truthy(tc_r15_p)))
        if al_truthy((lib_p if al_truthy(lib_p) else out_obj_p))
        else None
    )
    zero_skip_p = (al_bool((not al_truthy(lib_p))) if al_truthy(swap_gs_p) else None)
    if (xa_list_len(cargs) > 16):
        raise RuntimeError(("x64 call.ext exceeds 16-parameter FFI v2 limit: " + c_name))
    elif ((not al_truthy(win64_p)) and (not al_truthy(tc_r15_p)) and al_num_eq(spill_bytes, 0)):
        return xa_be_x64_emit_call_ext(dsts, args, loc_map, vmap, fr, valtbl, data_map, st)
    else:
        shadow_bytes = (32 if al_truthy(win64_p) else 0)
        fp_off = al_wrap((shadow_bytes + spill_bytes))
        fp_seg_bytes = (32 if al_truthy(swap_gs_p) else 16)
        raw_tot = al_wrap((fp_off + fp_seg_bytes))
        tot = (raw_tot if al_num_eq((raw_tot & 15), 0) else al_wrap((raw_tot + 8)))
        st1 = xa_be_x64_emit([12, 4, tot], st)
        st2 = xa_be_x64_store_c_stack_args(items, shadow_bytes, loc_map, vmap, fr, data_map, st1)
        st3 = xa_be_x64_emit_c_reg_args(items, win64_p, nfixed, loc_map, vmap, fr, data_map, st2)
        if al_truthy(swap_gs_p):
            lpre_r = xa_be_x64_new_lbl(".Lext_prctl_pre_", st3)
            lpre = head(lpre_r)
            lcall_r = xa_be_x64_new_lbl(".Lext_call_", tail(lpre_r))
            lcall = head(lcall_r)
            lpost_r = xa_be_x64_new_lbl(".Lext_prctl_post_", tail(lcall_r))
            lpost = head(lpost_r)
            ldone_r = xa_be_x64_new_lbl(".Lext_done_", tail(lpost_r))
            ldone = head(ldone_r)
            st4 = (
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
                                                                            xa_be_x64_emit_ext_gs_pre(fp_off, zero_skip_p, lpre, lcall, __th_8)
                                                                    )(xa_be_x64_emit([71, 70024, 13], __th_7))
                                                            )(xa_be_x64_emit([71, 70016, 12], __th_6))
                                                    )(xa_be_x64_emit([71, 70056, 11], __th_5))
                                            )(xa_be_x64_emit([14, 11, 4, fp_off], __th_4))
                                    )(xa_be_x64_emit([3, 4, al_wrap((fp_off + 8)), 5], __th_3))
                            )(xa_be_x64_emit([3, 4, fp_off, 11], __th_2))
                    )(xa_be_x64_emit([70, 11, 70056], __th_1))
            )(tail(ldone_r))
            st5 = (xa_be_x64_emit([4, 0, nf], st4) if (nfixed > 0) else st4)
            st6 = (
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
                                                            (lambda __th_7: xa_be_x64_emit([11, 4, tot], __th_7))(xa_be_x64_emit([71, 70056, 11], __th_6))
                                                    )(xa_be_x64_emit([2, 11, 4, fp_off], __th_5))
                                            )(xa_be_x64_emit([70, 13, 70024], __th_4))
                                    )(xa_be_x64_emit([70, 12, 70016], __th_3))
                            )(xa_be_x64_emit_ext_gs_post(fp_off, zero_skip_p, lpost, ldone, __th_2))
                    )(xa_be_x64_emit([9, c_name], __th_1))
            )(st5)
            return xa_be_x64_emit_recv_c_ret(dsts, loc_map, vmap, fr, st6)
        else:
            st4 = (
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
                                                                    xa_be_x64_emit([71, 70024, 13], __th_7)
                                                            )(xa_be_x64_emit([71, 70016, 12], __th_6))
                                                    )(xa_be_x64_emit([71, 70056, 11], __th_5))
                                            )(xa_be_x64_emit([14, 11, 4, fp_off], __th_4))
                                    )(xa_be_x64_emit([3, 4, al_wrap((fp_off + 8)), 5], __th_3))
                            )(xa_be_x64_emit([3, 4, fp_off, 11], __th_2))
                    )(xa_be_x64_emit([70, 11, 70056], __th_1))
            )(st3)
            st5 = (xa_be_x64_emit([4, 0, nf], st4) if ((not al_truthy(win64_p)) and (nfixed > 0)) else st4)
            st6 = (
                lambda __th_1:
                    (
                        lambda __th_2:
                            (
                                lambda __th_3:
                                    (
                                        lambda __th_4:
                                            (
                                                lambda __th_5:
                                                    (lambda __th_6: xa_be_x64_emit([11, 4, tot], __th_6))(xa_be_x64_emit([71, 70056, 11], __th_5))
                                            )(xa_be_x64_emit([2, 11, 4, fp_off], __th_4))
                                    )(xa_be_x64_emit([70, 13, 70024], __th_3))
                            )(xa_be_x64_emit([70, 12, 70016], __th_2))
                    )(xa_be_x64_emit([9, c_name], __th_1))
            )(st5)
            return xa_be_x64_emit_recv_c_ret(dsts, loc_map, vmap, fr, st6)

# Lower call.ext: flush hp/hl, chain FP-segment node on stack into TC[70056], swap host gs: in --out-obj/--lib mode,
# call external C symbol with SysV 16B alignment, then restore gs:, hp/hl, and TC[70056]. A standalone --out-obj
# skips both swaps while the host gs saved at startup (TC[70032]) is 0, the glibc default: C code that never set gs
# does not read it, and the two wrgsbase (or arch_prctl syscalls) would otherwise cost every call 35 to 500 ns.
def xa_be_x64_emit_call_ext(dsts, args, loc_map, vmap, fr, valtbl, data_map, st):
    c_name = xa_air_v_callee_name(args)
    nfixed = xa_air_v_op_arg1(nth(1, args))
    cargs = tail(tail(args))
    cnts = xa_be_x64_count_c_args(cargs, valtbl, 0, 0)
    ng = head(cnts)
    nf = tail(cnts)
    cmod = nth(2, st)
    lib_p = (xa_cmod_lib_mode_p(cmod) if (not (cmod is None)) else None)
    swap_gs_p = (lib_p if al_truthy(lib_p) else (xa_cmod_out_obj_p(cmod) if (not (cmod is None)) else None))
    zero_skip_p = (al_bool((not al_truthy(lib_p))) if al_truthy(swap_gs_p) else None)
    if ((ng > 6) or (nf > 8)):
        raise RuntimeError(("x64 call.ext exceeds v1 register-only C-ABI limit (max 6 GPR, 8 FPR): " + c_name))
    else:
        st1 = xa_be_x64_emit_fixed_args_setup(cargs, None, valtbl, loc_map, vmap, fr, data_map, st)
        if al_truthy(swap_gs_p):
            lpre_r = xa_be_x64_new_lbl(".Lext_prctl_pre_", st1)
            lpre = head(lpre_r)
            lcall_r = xa_be_x64_new_lbl(".Lext_call_", tail(lpre_r))
            lcall = head(lcall_r)
            lpost_r = xa_be_x64_new_lbl(".Lext_prctl_post_", tail(lcall_r))
            lpost = head(lpost_r)
            ldone_r = xa_be_x64_new_lbl(".Lext_done_", tail(lpost_r))
            ldone = head(ldone_r)
            st2 = (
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
                                                                            xa_be_x64_emit_ext_gs_pre(0, zero_skip_p, lpre, lcall, __th_8)
                                                                    )(xa_be_x64_emit([71, 70024, 13], __th_7))
                                                            )(xa_be_x64_emit([71, 70016, 12], __th_6))
                                                    )(xa_be_x64_emit([71, 70056, 4], __th_5))
                                            )(xa_be_x64_emit([3, 4, 8, 5], __th_4))
                                    )(xa_be_x64_emit([3, 4, 0, 11], __th_3))
                            )(xa_be_x64_emit([70, 11, 70056], __th_2))
                    )(xa_be_x64_emit([12, 4, 32], __th_1))
            )(tail(ldone_r))
            st3 = (xa_be_x64_emit([4, 0, nf], st2) if (nfixed > 0) else st2)
            st4 = (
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
                                                            (lambda __th_7: xa_be_x64_emit([11, 4, 32], __th_7))(xa_be_x64_emit([71, 70056, 11], __th_6))
                                                    )(xa_be_x64_emit([2, 11, 4, 0], __th_5))
                                            )(xa_be_x64_emit([70, 13, 70024], __th_4))
                                    )(xa_be_x64_emit([70, 12, 70016], __th_3))
                            )(xa_be_x64_emit_ext_gs_post(0, zero_skip_p, lpost, ldone, __th_2))
                    )(xa_be_x64_emit([9, c_name], __th_1))
            )(st3)
            return xa_be_x64_emit_recv_c_ret(dsts, loc_map, vmap, fr, st4)
        else:
            st2 = (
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
                                                                    xa_be_x64_emit([71, 70024, 13], __th_7)
                                                            )(xa_be_x64_emit([71, 70016, 12], __th_6))
                                                    )(xa_be_x64_emit([71, 70056, 4], __th_5))
                                            )(xa_be_x64_emit([3, 4, 8, 5], __th_4))
                                    )(xa_be_x64_emit([3, 4, 0, 11], __th_3))
                            )(xa_be_x64_emit([70, 11, 70056], __th_2))
                    )(xa_be_x64_emit([12, 4, 16], __th_1))
            )(st1)
            st3 = (xa_be_x64_emit([4, 0, nf], st2) if (nfixed > 0) else st2)
            st4 = (
                lambda __th_1:
                    (
                        lambda __th_2:
                            (
                                lambda __th_3:
                                    (
                                        lambda __th_4:
                                            (
                                                lambda __th_5:
                                                    (lambda __th_6: xa_be_x64_emit([11, 4, 16], __th_6))(xa_be_x64_emit([71, 70056, 11], __th_5))
                                            )(xa_be_x64_emit([2, 11, 4, 0], __th_4))
                                    )(xa_be_x64_emit([70, 13, 70024], __th_3))
                            )(xa_be_x64_emit([70, 12, 70016], __th_2))
                    )(xa_be_x64_emit([9, c_name], __th_1))
            )(st3)
            return xa_be_x64_emit_recv_c_ret(dsts, loc_map, vmap, fr, st4)

# `l.fmin` / `l.fmax` (exact `(a < b) ? a : b` / `(a > b) ? a : b`, the branchless f64 select the AIR-L pass
# xa-air-opt-l-fminmax-fn fuses) as scalar `minsd` / `maxsd` (MIR 184 / 185) with `a` in the destination: SSE2
# returns the second operand on NaN and on equal (signed-zero) operands, which is that select bit-for-bit. Not
# commutative, so a `b` living in the destination register goes through a temp (xa-be-x64-emit-xmm-binop-ex).
def xa_be_x64_emit_fminmax(opstr, d0_xloc, args, loc_map, vmap, fr, data_map, st):
    return xa_be_x64_emit_xmm_binop_ex(
        (184 if al_equal(opstr, "l.fmin") else 185),
        d0_xloc,
        nth(0, args),
        nth(1, args),
        loc_map,
        vmap,
        fr,
        data_map,
        st,
        "f64",
        None,
        None
    )

