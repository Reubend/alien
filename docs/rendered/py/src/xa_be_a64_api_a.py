# [Alien pure view (python) | 163 fns, 0 structs | 0 effectful]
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

# Emit prologue, entry parameter setup, and lowered hot+cold blocks into one AArch64 IR list.
def xa_be_a64_blk_has_fp_get_p(insts, i, n):
    if (i >= n):
        return None
    elif al_truthy((
        lambda op:
            (al_eq(op, sym("l.fp.get")) or al_equal(op, "l.fp.get"))
    )(xa_air_inst_op(xa_air_v_inst_at(insts, i)))):
        return True
    else:
        return xa_be_a64_blk_has_fp_get_p(insts, al_wrap((i + 1)), n)

# Scan all blocks of a function to report `(has-switch-p . has-fp-get-p)`.
def xa_be_a64_fn_has_jtbl_or_fp_p(blks, i, n, has_sw, has_fp):
    if (i >= n):
        return cons(has_sw, has_fp)
    else:
        blk = xa_air_v_blk_at(blks, i)
        tm = xa_air_blk_term(blk)
        sw1 = (
            has_sw
            if al_truthy(has_sw)
            else (al_bool((not (tm is None))) and al_equal(xa_be_a64_op_str(xa_air_term_op(tm)), "switch"))
        )
        insts = xa_air_blk_insts(blk)
        fp1 = (has_fp if al_truthy(has_fp) else xa_be_a64_blk_has_fp_get_p(insts, 0, xa_air_v_ninsts(insts)))
        return xa_be_a64_fn_has_jtbl_or_fp_p(blks, al_wrap((i + 1)), n, sw1, fp1)

# Check whether an AArch64 IR instruction accesses frame-pointer (`x29`) offsets below `limit` (or computes dynamic `x29` offsets).
def xa_be_a64_ins_fp_below_p(ins, limit):
    if (not pairp(ins)):
        return None
    else:
        op = head(ins)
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
            al_eq(op, sym("stur-q"))):
            return (
                (al_bool((nth(3, ins) < limit)) if al_truthy(xa_be_a64_chk_fx_p(nth(3, ins))) else None)
                if al_equal(nth(2, ins), 29)
                else None
            )
        elif (al_eq(op, sym("stp-off")) or
            al_eq(op, sym("ldp-off")) or
            al_eq(op, sym("stp-d-off")) or
            al_eq(op, sym("ldp-d-off"))):
            return (
                (
                    al_bool((al_wrap((nth(4, ins) * 8)) < limit))
                    if al_truthy(xa_be_a64_chk_fx_p(nth(4, ins)))
                    else None
                )
                if al_equal(nth(3, ins), 29)
                else None
            )
        elif (al_eq(op, sym("stp-q-off")) or al_eq(op, sym("ldp-q-off"))):
            return (
                (
                    al_bool((al_wrap((nth(4, ins) * 16)) < limit))
                    if al_truthy(xa_be_a64_chk_fx_p(nth(4, ins)))
                    else None
                )
                if al_equal(nth(3, ins), 29)
                else None
            )
        elif al_eq(op, sym("sub-i")):
            return (
                (
                    al_bool((al_wrap((0 - nth(3, ins))) < limit))
                    if al_truthy(xa_be_a64_chk_fx_p(nth(3, ins)))
                    else None
                )
                if al_equal(nth(2, ins), 29)
                else None
            )
        elif al_eq(op, sym("sub-i12")):
            return al_equal(nth(2, ins), 29)
        elif (al_eq(op, sym("sub-r")) or
            al_eq(op, sym("add-r")) or
            al_eq(op, sym("add-r-lsl")) or
            al_eq(op, sym("add-r-lsr")) or
            al_eq(op, sym("add-r-asr")) or
            al_eq(op, sym("sub-r-lsl")) or
            al_eq(op, sym("sub-r-lsr")) or
            al_eq(op, sym("sub-r-asr")) or
            al_eq(op, sym("ldr-rx")) or
            al_eq(op, sym("ldr-rw")) or
            al_eq(op, sym("ldrsw-rx")) or
            al_eq(op, sym("ldr-rh")) or
            al_eq(op, sym("ldrsh-rx")) or
            al_eq(op, sym("ldr-rb")) or
            al_eq(op, sym("ldrsb-rx")) or
            al_eq(op, sym("str-rx")) or
            al_eq(op, sym("str-rw")) or
            al_eq(op, sym("str-rh")) or
            al_eq(op, sym("str-rb")) or
            al_eq(op, sym("ldr-rd")) or
            al_eq(op, sym("ldr-rs")) or
            al_eq(op, sym("ldr-rq")) or
            al_eq(op, sym("str-rd")) or
            al_eq(op, sym("str-rs")) or
            al_eq(op, sym("str-rq"))):
            return (al_equal(nth(2, ins), 29) or al_equal(nth(3, ins), 29))
        else:
            return None

# Return true if any instruction in an AArch64 IR list accesses frame-pointer (`x29`) offsets below `limit`.
def xa_be_a64_ir_uses_fp_below_p(ir, limit):
    if (ir is None):
        return None
    elif al_truthy(xa_be_a64_ins_fp_below_p(head(ir), limit)):
        return True
    else:
        return xa_be_a64_ir_uses_fp_below_p(tail(ir), limit)

# Rewrite (or drop when 0) the prologue `sub sp, sp, old-tot` instruction before the first body block label.
def xa_be_a64_patch_prologue_sub_sp(xs, old_tot, new_tot, seen_fp, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        op = head(ins)
        if (al_truthy(seen_fp) and
            al_eq(op, sym("sub-i")) and
            al_equal(nth(1, ins), 31) and
            al_equal(nth(2, ins), 31) and
            al_equal(nth(3, ins), old_tot)):
            if (new_tot > 0):
                return xa_rev_prepend(acc, cons([sym("sub-i"), 31, 31, new_tot], tail(xs)))
            else:
                return xa_rev_prepend(acc, tail(xs))
        elif (al_truthy(seen_fp) and al_eq(op, sym("lbl"))):
            return xa_rev_prepend(acc, xs)
        else:
            return xa_be_a64_patch_prologue_sub_sp(tail(xs), old_tot, new_tot, (
                seen_fp
                if al_truthy(seen_fp)
                else (al_eq(op, sym("mov-rr")) and (al_equal(nth(1, ins), 29) and al_equal(nth(2, ins), 31)))
            ), cons(ins, acc))

# Shrink a framed function's prologue `sub sp` when scratch slots below `pos-after-prof` were never referenced.
def xa_be_a64_trim_frame(ir_list, fr):
    pos_prof = xa_be_a64_fr_pos_after_prof(fr)
    old_tot = xa_be_a64_fr_tot_below(fr)
    if (al_truthy(xa_be_a64_fr_frameless_p(fr)) or
        (xa_be_a64_fr_alloca_base(fr) < 0) or
        (xa_be_a64_fr_tier2_out_bytes(fr) > 0) or
        (pos_prof is None) or
        (old_tot > 4095)):
        return ir_list
    else:
        new_tot = xa_be_a64_align_up(pos_prof, 16)
        if ((new_tot >= 16) and
            (new_tot < old_tot) and
            (not al_truthy(xa_be_a64_ir_uses_fp_below_p(ir_list, al_wrap((0 - pos_prof)))))):
            return xa_be_a64_patch_prologue_sub_sp(ir_list, old_tot, new_tot, None, None)
        else:
            return ir_list

# Merge a callee's 8-bit GPR argument mask into `call-use-m` via bitwise OR.
def xa_be_a64_call_use_put(cm, lbl, mask):
    old = cm.get(lbl)
    return map_put(cm, lbl, (mask if (old is None) else (old | mask)))

# Fast GPR argument counter avoiding `norm-rep`/`rep-kind` on common `"val"`/`"i64"`/`"ptr"` operands.
def xa_be_a64_count_gpr_args_fast(args, g, valtbl):
    if ((args is None) or (g >= 8)):
        return g
    else:
        oty = xa_air_v_op_type(head(args), valtbl)
        if ((oty is None) or
            al_equal(oty, "val") or
            al_equal(oty, "i64") or
            al_equal(oty, "ptr") or
            (not al_truthy(xa_be_a64_rep_fp_simd_p(xa_air_ra_norm_rep(oty))))):
            return xa_be_a64_count_gpr_args_fast(tail(args), al_wrap((g + 1)), valtbl)
        else:
            return xa_be_a64_count_gpr_args_fast(tail(args), g, valtbl)

# Compute the 8-bit GPR argument register mask `((1 << min(g, 8)) - 1)` for a call's argument operands.
def xa_be_a64_args_gpr_mask(args, valtbl):
    return al_wrap((al_wrap((1 << (xa_be_a64_count_gpr_args_fast(args, 0, valtbl) & 63))) - 1))

# Single-pass per-block scanner collecting vreg use counts, frame staging/call/fp flags, and exact callee GPR masks.
def xa_be_a64_scan_blk_all(insts, i, n, valtbl, fn_lbl_map, mx, hc, hfp, umap, cmap):
    if (i >= n):
        return [mx, hc, hfp, umap, cmap]
    else:
        ins = xa_air_v_inst_at(insts, i)
        args = xa_air_inst_args(ins)
        umap1 = xa_be_a64_count_ops_wl(args, umap)
        op = xa_be_a64_op_str(xa_air_inst_op(ins))
        c0 = (al_at(op, 0) if (al_len(op) > 0) else 0)
        if al_num_eq(c0, 108):
            c2 = (al_at(op, 2) if (al_len(op) > 2) else 0)
            if (al_num_eq(c2, 97) and al_equal(op, "l.alloc")):
                return xa_be_a64_scan_blk_all(insts, al_wrap((i + 1)), n, valtbl, fn_lbl_map, mx, True, hfp, umap1, xa_be_a64_call_use_put(cmap, "rt_alloc", 1))
            elif (al_num_eq(c2, 97) and al_equal(op, "l.alloc.fill")):
                cm1 = xa_be_a64_call_use_put(xa_be_a64_call_use_put(cmap, "rt_alloc", 1), "rt_rem_slot", 3)
                return xa_be_a64_scan_blk_all(insts, al_wrap((i + 1)), n, valtbl, fn_lbl_map, xa_be_a64_max2(mx, 1), True, hfp, umap1, cm1)
            elif (al_num_eq(c2, 115) and al_equal(op, "l.store.wb")):
                return xa_be_a64_scan_blk_all(insts, al_wrap((i + 1)), n, valtbl, fn_lbl_map, mx, True, hfp, umap1, xa_be_a64_call_use_put(cmap, "rt_rem_slot", 3))
            elif (al_num_eq(c2, 109) and al_equal(op, "l.memset")):
                return xa_be_a64_scan_blk_all(insts, al_wrap((i + 1)), n, valtbl, fn_lbl_map, mx, True, hfp, umap1, cmap)
            elif (al_num_eq(c2, 102) and al_equal(op, "l.fp.get")):
                return xa_be_a64_scan_blk_all(insts, al_wrap((i + 1)), n, valtbl, fn_lbl_map, mx, hc, True, umap1, cmap)
            else:
                return xa_be_a64_scan_blk_all(insts, al_wrap((i + 1)), n, valtbl, fn_lbl_map, mx, hc, hfp, umap1, cmap)
        elif al_num_eq(c0, 99):
            if (al_equal(op, "call") or al_equal(op, "call.u")):
                flbl = xa_be_a64_fn_lbl(xa_air_v_callee_name(args), fn_lbl_map)
                cm1 = xa_be_a64_call_use_put(cmap, flbl, xa_be_a64_args_gpr_mask(tail(args), valtbl))
                return xa_be_a64_scan_blk_all(insts, al_wrap((i + 1)), n, valtbl, fn_lbl_map, mx, True, hfp, umap1, cm1)
            elif (al_equal(op, "call.ext") or al_equal(op, "call.ext.raw")):
                return xa_be_a64_scan_blk_all(insts, al_wrap((i + 1)), n, valtbl, fn_lbl_map, mx, True, hfp, umap1, cmap)
            elif al_equal(op, "call.rt"):
                rt_name = xa_air_v_callee_name(args)
                var_p = (xa_be_a64_rt_variadic_p(rt_name) if stringp(rt_name) else None)
                need = (xa_be_a64_max2(0, al_wrap((xa_list_len(args) - 1))) if al_truthy(var_p) else 0)
                cm1 = (
                    xa_be_a64_call_use_put(cmap, rt_name, (3 if al_truthy(var_p) else xa_be_a64_args_gpr_mask(tail(args), valtbl)))
                    if stringp(rt_name)
                    else cmap
                )
                return xa_be_a64_scan_blk_all(insts, al_wrap((i + 1)), n, valtbl, fn_lbl_map, xa_be_a64_max2(mx, need), True, hfp, umap1, cm1)
            elif al_equal(op, "call.clo"):
                need = xa_be_a64_max2(0, al_wrap((xa_list_len(args) - 1)))
                cm1 = xa_be_a64_call_use_put(cmap, "rt_call_clo", 7)
                return xa_be_a64_scan_blk_all(insts, al_wrap((i + 1)), n, valtbl, fn_lbl_map, xa_be_a64_max2(mx, need), True, hfp, umap1, cm1)
            else:
                return xa_be_a64_scan_blk_all(insts, al_wrap((i + 1)), n, valtbl, fn_lbl_map, mx, hc, hfp, umap1, cmap)
        elif al_num_eq(c0, 104):
            if al_equal(op, "h.mv.call"):
                need = xa_be_a64_max2(0, al_wrap((xa_list_len(args) - 1)))
                cm1 = xa_be_a64_call_use_put(cmap, "rt_call_clo", 7)
                return xa_be_a64_scan_blk_all(insts, al_wrap((i + 1)), n, valtbl, fn_lbl_map, xa_be_a64_max2(mx, need), True, hfp, umap1, cm1)
            elif al_equal(op, "h.arena.enter"):
                return xa_be_a64_scan_blk_all(insts, al_wrap((i + 1)), n, valtbl, fn_lbl_map, mx, True, hfp, umap1, xa_be_a64_call_use_put(cmap, "rt_arena_enter", 0))
            elif al_equal(op, "h.arena.exit"):
                mv_p = al_bool((xa_list_len(xa_air_inst_dsts(ins)) > 1))
                need = (xa_list_len(args) if al_truthy(mv_p) else 0)
                cm1 = xa_be_a64_call_use_put(cmap, ("rt_arena_exit_mv" if al_truthy(mv_p) else "rt_arena_exit"), (0 if al_truthy(mv_p) else 1))
                return xa_be_a64_scan_blk_all(insts, al_wrap((i + 1)), n, valtbl, fn_lbl_map, xa_be_a64_max2(mx, need), True, hfp, umap1, cm1)
            elif al_equal(op, "h.clo.new"):
                na = xa_list_len(args)
                if (na > 1):
                    cm1 = xa_be_a64_call_use_put(xa_be_a64_call_use_put(cmap, "rt_alloc_clo", 15), "rt_rem_slot", 3)
                    return xa_be_a64_scan_blk_all(insts, al_wrap((i + 1)), n, valtbl, fn_lbl_map, xa_be_a64_max2(mx, na), True, hfp, umap1, cm1)
                else:
                    return xa_be_a64_scan_blk_all(insts, al_wrap((i + 1)), n, valtbl, fn_lbl_map, mx, hc, hfp, umap1, cmap)
            elif al_equal(op, "h.catch.enter"):
                return xa_be_a64_scan_blk_all(insts, al_wrap((i + 1)), n, valtbl, fn_lbl_map, mx, True, hfp, umap1, cmap)
            else:
                return xa_be_a64_scan_blk_all(insts, al_wrap((i + 1)), n, valtbl, fn_lbl_map, mx, hc, hfp, umap1, cmap)
        else:
            return xa_be_a64_scan_blk_all(insts, al_wrap((i + 1)), n, valtbl, fn_lbl_map, mx, hc, hfp, umap1, cmap)

# Single-pass function scanner returning `(list (list max-stage has-call has-sw has-fp) use-cnt-m call-use-m)`.
def xa_be_a64_scan_fn_all(blks, i, n, valtbl, fn_lbl_map, mx, hc, hsw, hfp, umap, cmap):
    if (i >= n):
        return [[mx, hc, hsw, hfp], umap, cmap]
    else:
        blk = xa_air_v_blk_at(blks, i)
        insts = xa_air_blk_insts(blk)
        r1 = xa_be_a64_scan_blk_all(insts, 0, xa_air_v_ninsts(insts), valtbl, fn_lbl_map, mx, hc, hfp, umap, cmap)
        mx1 = nth(0, r1)
        hc1 = nth(1, r1)
        hfp1 = nth(2, r1)
        um1 = nth(3, r1)
        cm1 = nth(4, r1)
        term = xa_air_blk_term(blk)
        if (term is None):
            return xa_be_a64_scan_fn_all(blks, al_wrap((i + 1)), n, valtbl, fn_lbl_map, mx1, hc1, hsw, hfp1, um1, cm1)
        else:
            targs = xa_air_term_args(term)
            um2 = xa_be_a64_count_ops_wl(targs, um1)
            tm_op = xa_be_a64_op_str(xa_air_term_op(term))
            tc0 = (al_at(tm_op, 0) if (al_len(tm_op) > 0) else 0)
            if al_num_eq(tc0, 116):
                if (al_equal(tm_op, "tailcall") or al_equal(tm_op, "tailcall.u")):
                    flbl = xa_be_a64_fn_lbl(xa_air_v_callee_name(targs), fn_lbl_map)
                    cm2 = xa_be_a64_call_use_put(cm1, flbl, xa_be_a64_args_gpr_mask(tail(targs), valtbl))
                    return xa_be_a64_scan_fn_all(blks, al_wrap((i + 1)), n, valtbl, fn_lbl_map, mx1, hc1, hsw, hfp1, um2, cm2)
                elif al_equal(tm_op, "tailcall.clo"):
                    tneed = xa_be_a64_max2(0, al_wrap((xa_list_len(targs) - 1)))
                    cm2 = xa_be_a64_call_use_put(cm1, "rt_call_clo", 7)
                    return xa_be_a64_scan_fn_all(blks, al_wrap((i + 1)), n, valtbl, fn_lbl_map, xa_be_a64_max2(mx1, tneed), True, hsw, hfp1, um2, cm2)
                elif al_equal(tm_op, "tailcall.rt"):
                    rt_name = xa_air_v_callee_name(targs)
                    var_p = (xa_be_a64_rt_variadic_p(rt_name) if stringp(rt_name) else None)
                    tneed = (xa_be_a64_max2(0, al_wrap((xa_list_len(targs) - 1))) if al_truthy(var_p) else 0)
                    cm2 = (
                        xa_be_a64_call_use_put(cm1, rt_name, (3 if al_truthy(var_p) else xa_be_a64_args_gpr_mask(tail(targs), valtbl)))
                        if stringp(rt_name)
                        else cm1
                    )
                    return xa_be_a64_scan_fn_all(blks, al_wrap((i + 1)), n, valtbl, fn_lbl_map, xa_be_a64_max2(mx1, tneed), True, hsw, hfp1, um2, cm2)
                elif al_equal(tm_op, "trap"):
                    user_p = (pairp(targs) and al_equal(xa_be_a64_op_str(xa_air_v_op_arg1(head(targs))), "user"))
                    tneed = (xa_be_a64_max2(0, al_wrap((xa_list_len(targs) - 1))) if al_truthy(user_p) else 0)
                    cm2 = (xa_be_a64_call_use_put(cm1, "rt_b_error", 3) if al_truthy(user_p) else cm1)
                    return xa_be_a64_scan_fn_all(blks, al_wrap((i + 1)), n, valtbl, fn_lbl_map, xa_be_a64_max2(mx1, tneed), (hc1 if al_truthy(hc1) else user_p), hsw, hfp1, um2, cm2)
                else:
                    return xa_be_a64_scan_fn_all(blks, al_wrap((i + 1)), n, valtbl, fn_lbl_map, mx1, hc1, hsw, hfp1, um2, cm1)
            elif (al_num_eq(tc0, 115) and al_equal(tm_op, "switch")):
                return xa_be_a64_scan_fn_all(blks, al_wrap((i + 1)), n, valtbl, fn_lbl_map, mx1, hc1, True, hfp1, um2, cm1)
            elif (al_num_eq(tc0, 104) and al_equal(tm_op, "h.catch-ret")):
                return xa_be_a64_scan_fn_all(blks, al_wrap((i + 1)), n, valtbl, fn_lbl_map, mx1, True, hsw, hfp1, um2, xa_be_a64_call_use_put(cm1, "rt_arena_unwind_to", 3))
            else:
                return xa_be_a64_scan_fn_all(blks, al_wrap((i + 1)), n, valtbl, fn_lbl_map, mx1, hc1, hsw, hfp1, um2, cm1)

# Scan `ir` for every `[x29, #off]` stack slot read and candidate non-GC store offsets; returns `'bail` if `x29` escapes.
def xa_be_a64_dss_scan(xs, gc_floor, safe_slot_min, used_m, cands):
    if (xs is None):
        return cons(used_m, cands)
    else:
        ins = head(xs)
        op = head(ins)
        __xar_case_k = op
        if al_equal(__xar_case_k, sym("ldur-x")) or al_equal(__xar_case_k, sym("ldur-w")) or al_equal(__xar_case_k, sym("ldursw-x")) or al_equal(__xar_case_k, sym("ldur-h")) or al_equal(__xar_case_k, sym("ldursh-x")) or al_equal(__xar_case_k, sym("ldur-b")) or al_equal(__xar_case_k, sym("ldursb-x")) or al_equal(__xar_case_k, sym("ldur-d")) or al_equal(__xar_case_k, sym("ldur-s")):
            if al_equal(nth(2, ins), 29):
                off = nth(3, ins)
                return xa_be_a64_dss_scan(tail(xs), gc_floor, safe_slot_min, map_put(map_put(used_m, off, True), (off & -8), True), cands)
            else:
                return xa_be_a64_dss_scan(tail(xs), gc_floor, safe_slot_min, used_m, cands)
        elif al_equal(__xar_case_k, sym("ldur-q")):
            if al_equal(nth(2, ins), 29):
                off = nth(3, ins)
                return xa_be_a64_dss_scan(tail(xs), gc_floor, safe_slot_min, map_put(map_put(used_m, off, True), al_wrap((off + 8)), True), cands)
            else:
                return xa_be_a64_dss_scan(tail(xs), gc_floor, safe_slot_min, used_m, cands)
        elif al_equal(__xar_case_k, sym("ldp-off")) or al_equal(__xar_case_k, sym("ldp-d-off")):
            if al_equal(nth(3, ins), 29):
                off = al_wrap((nth(4, ins) * 8))
                return xa_be_a64_dss_scan(tail(xs), gc_floor, safe_slot_min, map_put(map_put(used_m, off, True), al_wrap((off + 8)), True), cands)
            else:
                return xa_be_a64_dss_scan(tail(xs), gc_floor, safe_slot_min, used_m, cands)
        elif al_equal(__xar_case_k, sym("ldp-q-off")):
            if al_equal(nth(3, ins), 29):
                off = al_wrap((nth(4, ins) * 16))
                return xa_be_a64_dss_scan(tail(xs), gc_floor, safe_slot_min, map_put(map_put(map_put(map_put(used_m, off, True), al_wrap((off + 8)), True), al_wrap((off + 16)), True), al_wrap((off + 24)), True), cands)
            else:
                return xa_be_a64_dss_scan(tail(xs), gc_floor, safe_slot_min, used_m, cands)
        elif al_equal(__xar_case_k, sym("stur-x")) or al_equal(__xar_case_k, sym("stur-w")) or al_equal(__xar_case_k, sym("stur-h")) or al_equal(__xar_case_k, sym("stur-b")) or al_equal(__xar_case_k, sym("stur-d")) or al_equal(__xar_case_k, sym("stur-s")):
            if (al_equal(nth(2, ins), 29) and (nth(3, ins) < gc_floor) and (nth(3, ins) >= safe_slot_min)):
                return xa_be_a64_dss_scan(tail(xs), gc_floor, safe_slot_min, used_m, cons(nth(3, ins), cands))
            else:
                return xa_be_a64_dss_scan(tail(xs), gc_floor, safe_slot_min, used_m, cands)
        elif al_equal(__xar_case_k, sym("stur-q")):
            if (al_equal(nth(2, ins), 29) and
                (al_wrap((nth(3, ins) + 8)) < gc_floor) and
                (nth(3, ins) >= safe_slot_min)):
                return xa_be_a64_dss_scan(tail(xs), gc_floor, safe_slot_min, used_m, cons(cons(sym("q"), nth(3, ins)), cands))
            else:
                return xa_be_a64_dss_scan(tail(xs), gc_floor, safe_slot_min, used_m, cands)
        elif al_equal(__xar_case_k, sym("add-i")) or al_equal(__xar_case_k, sym("sub-i")) or al_equal(__xar_case_k, sym("add-i12")) or al_equal(__xar_case_k, sym("sub-i12")) or al_equal(__xar_case_k, sym("adds-i")) or al_equal(__xar_case_k, sym("subs-i")) or al_equal(__xar_case_k, sym("adds-i12")) or al_equal(__xar_case_k, sym("subs-i12")):
            if al_equal(nth(2, ins), 29):
                return sym("bail")
            else:
                return xa_be_a64_dss_scan(tail(xs), gc_floor, safe_slot_min, used_m, cands)
        elif al_equal(__xar_case_k, sym("add-r")) or al_equal(__xar_case_k, sym("sub-r")) or al_equal(__xar_case_k, sym("adds-r")) or al_equal(__xar_case_k, sym("subs-r")) or al_equal(__xar_case_k, sym("add-ext")) or al_equal(__xar_case_k, sym("sub-ext")) or al_equal(__xar_case_k, sym("add-r-lsl")) or al_equal(__xar_case_k, sym("add-r-lsr")) or al_equal(__xar_case_k, sym("add-r-asr")) or al_equal(__xar_case_k, sym("sub-r-lsl")) or al_equal(__xar_case_k, sym("sub-r-lsr")) or al_equal(__xar_case_k, sym("sub-r-asr")) or al_equal(__xar_case_k, sym("ldr-rx")) or al_equal(__xar_case_k, sym("ldr-rw")) or al_equal(__xar_case_k, sym("ldrsw-rx")) or al_equal(__xar_case_k, sym("ldr-rh")) or al_equal(__xar_case_k, sym("ldrsh-rx")) or al_equal(__xar_case_k, sym("ldr-rb")) or al_equal(__xar_case_k, sym("ldrsb-rx")) or al_equal(__xar_case_k, sym("ldr-rd")) or al_equal(__xar_case_k, sym("ldr-rs")) or al_equal(__xar_case_k, sym("ldr-rq")) or al_equal(__xar_case_k, sym("str-rx")) or al_equal(__xar_case_k, sym("str-rw")) or al_equal(__xar_case_k, sym("str-rh")) or al_equal(__xar_case_k, sym("str-rb")) or al_equal(__xar_case_k, sym("str-rd")) or al_equal(__xar_case_k, sym("str-rs")) or al_equal(__xar_case_k, sym("str-rq")):
            if (al_equal(nth(2, ins), 29) or al_equal(nth(3, ins), 29)):
                return sym("bail")
            else:
                return xa_be_a64_dss_scan(tail(xs), gc_floor, safe_slot_min, used_m, cands)
        elif al_equal(__xar_case_k, sym("mov-rr")):
            if (al_equal(nth(2, ins), 29) and (not al_equal(nth(1, ins), 31))):
                return sym("bail")
            else:
                return xa_be_a64_dss_scan(tail(xs), gc_floor, safe_slot_min, used_m, cands)
        else:
            return xa_be_a64_dss_scan(tail(xs), gc_floor, safe_slot_min, used_m, cands)

# Check whether any candidate non-GC store offset recorded by `dss-scan` is absent from `used-m`.
def xa_be_a64_dss_any_dead_p(cands, used_m):
    if (cands is None):
        return None
    else:
        c = head(cands)
        if pairp(c):
            off = tail(c)
            if ((not (off in used_m)) and (not (al_wrap((off + 8)) in used_m))):
                return True
            else:
                return xa_be_a64_dss_any_dead_p(tail(cands), used_m)
        elif ((not (c in used_m)) and (not ((c & -8) in used_m))):
            return True
        else:
            return xa_be_a64_dss_any_dead_p(tail(cands), used_m)

# Filter out single-slot stores to non-GC raw/scratch stack slots (`off < gc-floor`, `off >= safe-slot-min`) with zero reads.
def xa_be_a64_dss_filter(xs, gc_floor, safe_slot_min, used_m, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        op = head(ins)
        if ((al_eq(op, sym("stur-x")) or
                al_eq(op, sym("stur-w")) or
                al_eq(op, sym("stur-h")) or
                al_eq(op, sym("stur-b")) or
                al_eq(op, sym("stur-d")) or
                al_eq(op, sym("stur-s"))) and
            al_equal(nth(2, ins), 29)):
            off = nth(3, ins)
            if ((off < gc_floor) and
                (off >= safe_slot_min) and
                (not (off in used_m)) and
                (not ((off & -8) in used_m))):
                return xa_be_a64_dss_filter(tail(xs), gc_floor, safe_slot_min, used_m, acc)
            else:
                return xa_be_a64_dss_filter(tail(xs), gc_floor, safe_slot_min, used_m, cons(ins, acc))
        elif (al_eq(op, sym("stur-q")) and al_equal(nth(2, ins), 29)):
            off = nth(3, ins)
            if ((off < gc_floor) and
                (al_wrap((off + 8)) < gc_floor) and
                (off >= safe_slot_min) and
                (not (off in used_m)) and
                (not (al_wrap((off + 8)) in used_m))):
                return xa_be_a64_dss_filter(tail(xs), gc_floor, safe_slot_min, used_m, acc)
            else:
                return xa_be_a64_dss_filter(tail(xs), gc_floor, safe_slot_min, used_m, cons(ins, acc))
        else:
            return xa_be_a64_dss_filter(tail(xs), gc_floor, safe_slot_min, used_m, cons(ins, acc))

# Eliminate dead writes to unread non-GC raw/scratch stack slots below `gc-floor` (zero IR allocation when none exist).
def xa_be_a64_dead_slot_stores(ir, fr, safe_slot_min, has_fp_get_p):
    gc_floor = (
        al_wrap((-8 - al_wrap((8 * xa_be_a64_fr_n_tot(fr)))))
        if al_truthy(xa_be_a64_fr_counted_p(fr))
        else -8
    )
    if ((ir is None) or
        al_truthy(has_fp_get_p) or
        al_truthy(xa_be_a64_fr_frameless_p(fr)) or
        (safe_slot_min >= gc_floor) or
        (al_wrap((0 - xa_be_a64_fr_tot_below(fr))) >= gc_floor)):
        return ir
    else:
        sc = xa_be_a64_dss_scan(ir, gc_floor, safe_slot_min, {}, None)
        if (al_eq(sc, sym("bail")) or
            (tail(sc) is None) or
            (not al_truthy(xa_be_a64_dss_any_dead_p(tail(sc), head(sc))))):
            return ir
        else:
            return xa_be_a64_dss_filter(ir, gc_floor, safe_slot_min, head(sc), None)

# Build `(list cs-pairs cs-off-m cs-mask)` for callee-saved GPRs in `x19..x25` with canonical offsets in `[-248, -8]`.
def xa_be_a64_rcs_build_saved(raw_offs, pairs, off_m, mask):
    if (raw_offs is None):
        return [reverse(pairs), off_m, mask]
    else:
        p = head(raw_offs)
        gid = xa_be_a64_gpr_id(head(p))
        off = tail(p)
        if ((gid >= 19) and (gid <= 25) and (off >= -248) and (off <= -8) and al_num_eq((off & 7), 0)):
            return xa_be_a64_rcs_build_saved(tail(raw_offs), cons(cons(gid, off), pairs), map_put(off_m, off, gid), (mask | al_wrap((1 << (gid & 63)))))
        else:
            return xa_be_a64_rcs_build_saved(tail(raw_offs), pairs, off_m, mask)

# Verify `op` is handled by `xa-be-a64-rcs-subst-ins` so remapping never misses a GPR operand.
def xa_be_a64_rcs_known_op_p(op):
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("lbl")) or al_equal(__xar_case_k, sym("b")) or al_equal(__xar_case_k, sym("b-far")) or al_equal(__xar_case_k, sym("bcond")) or al_equal(__xar_case_k, sym("bcond-far")) or al_equal(__xar_case_k, sym("bl")) or al_equal(__xar_case_k, sym("blr")) or al_equal(__xar_case_k, sym("br")) or al_equal(__xar_case_k, sym("ret")) or al_equal(__xar_case_k, sym("nop")) or al_equal(__xar_case_k, sym("brk")) or al_equal(__xar_case_k, sym("dmb-oshld")) or al_equal(__xar_case_k, sym("dmb-osh")) or al_equal(__xar_case_k, sym("dmb-ishld")) or al_equal(__xar_case_k, sym("dmb-ish")) or al_equal(__xar_case_k, sym("dsb-ish")) or al_equal(__xar_case_k, sym("dsb-ishst")) or al_equal(__xar_case_k, sym("dsb-sy")) or al_equal(__xar_case_k, sym("isb")) or al_equal(__xar_case_k, sym("wfi")) or al_equal(__xar_case_k, sym("yield")) or al_equal(__xar_case_k, sym("clrex")) or al_equal(__xar_case_k, sym("movz")) or al_equal(__xar_case_k, sym("movk")) or al_equal(__xar_case_k, sym("movn")) or al_equal(__xar_case_k, sym("mov-rr")) or al_equal(__xar_case_k, sym("mvn-r")) or al_equal(__xar_case_k, sym("neg-r")) or al_equal(__xar_case_k, sym("clz")) or al_equal(__xar_case_k, sym("rbit")) or al_equal(__xar_case_k, sym("rev")) or al_equal(__xar_case_k, sym("rev32")) or al_equal(__xar_case_k, sym("ror-i32")) or al_equal(__xar_case_k, sym("ror-i64")) or al_equal(__xar_case_k, sym("add-i")) or al_equal(__xar_case_k, sym("sub-i")) or al_equal(__xar_case_k, sym("add-i12")) or al_equal(__xar_case_k, sym("sub-i12")) or al_equal(__xar_case_k, sym("adds-i")) or al_equal(__xar_case_k, sym("subs-i")) or al_equal(__xar_case_k, sym("adds-i12")) or al_equal(__xar_case_k, sym("subs-i12")) or al_equal(__xar_case_k, sym("add-r")) or al_equal(__xar_case_k, sym("sub-r")) or al_equal(__xar_case_k, sym("adds-r")) or al_equal(__xar_case_k, sym("subs-r")) or al_equal(__xar_case_k, sym("add-ext")) or al_equal(__xar_case_k, sym("sub-ext")) or al_equal(__xar_case_k, sym("add-r-lsl")) or al_equal(__xar_case_k, sym("add-r-lsr")) or al_equal(__xar_case_k, sym("add-r-asr")) or al_equal(__xar_case_k, sym("sub-r-lsl")) or al_equal(__xar_case_k, sym("sub-r-lsr")) or al_equal(__xar_case_k, sym("sub-r-asr")) or al_equal(__xar_case_k, sym("and-r")) or al_equal(__xar_case_k, sym("bic-r")) or al_equal(__xar_case_k, sym("orr-r")) or al_equal(__xar_case_k, sym("eor-r")) or al_equal(__xar_case_k, sym("orn-r")) or al_equal(__xar_case_k, sym("and-r-lsl")) or al_equal(__xar_case_k, sym("and-r-lsr")) or al_equal(__xar_case_k, sym("and-r-asr")) or al_equal(__xar_case_k, sym("orr-r-lsl")) or al_equal(__xar_case_k, sym("orr-r-lsr")) or al_equal(__xar_case_k, sym("orr-r-asr")) or al_equal(__xar_case_k, sym("eor-r-lsl")) or al_equal(__xar_case_k, sym("eor-r-lsr")) or al_equal(__xar_case_k, sym("eor-r-asr")) or al_equal(__xar_case_k, sym("and-bm")) or al_equal(__xar_case_k, sym("and-bm0")) or al_equal(__xar_case_k, sym("orr-bm")) or al_equal(__xar_case_k, sym("orr-bm0")) or al_equal(__xar_case_k, sym("eor-bm")) or al_equal(__xar_case_k, sym("eor-bm0")) or al_equal(__xar_case_k, sym("ubfm")) or al_equal(__xar_case_k, sym("sbfm")) or al_equal(__xar_case_k, sym("mul")) or al_equal(__xar_case_k, sym("smulh")) or al_equal(__xar_case_k, sym("umulh")) or al_equal(__xar_case_k, sym("sdiv")) or al_equal(__xar_case_k, sym("udiv")) or al_equal(__xar_case_k, sym("udiv32")) or al_equal(__xar_case_k, sym("madd")) or al_equal(__xar_case_k, sym("msub")) or al_equal(__xar_case_k, sym("lslv")) or al_equal(__xar_case_k, sym("lsrv")) or al_equal(__xar_case_k, sym("asrv")) or al_equal(__xar_case_k, sym("rorv")) or al_equal(__xar_case_k, sym("rorv32")) or al_equal(__xar_case_k, sym("cmp-i")) or al_equal(__xar_case_k, sym("cmn-i")) or al_equal(__xar_case_k, sym("cmp-i12")) or al_equal(__xar_case_k, sym("cmn-i12")) or al_equal(__xar_case_k, sym("ccmp-i")) or al_equal(__xar_case_k, sym("cmp-r")) or al_equal(__xar_case_k, sym("cmp-sp")) or al_equal(__xar_case_k, sym("cmp-r-asr63")) or al_equal(__xar_case_k, sym("cmp-r-lsl")) or al_equal(__xar_case_k, sym("cmp-r-lsr")) or al_equal(__xar_case_k, sym("cmp-r-asr")) or al_equal(__xar_case_k, sym("tst-bm")) or al_equal(__xar_case_k, sym("tst-bm0")) or al_equal(__xar_case_k, sym("tst-r")) or al_equal(__xar_case_k, sym("tst-r-lsl")) or al_equal(__xar_case_k, sym("tst-r-lsr")) or al_equal(__xar_case_k, sym("tst-r-asr")) or al_equal(__xar_case_k, sym("cbz")) or al_equal(__xar_case_k, sym("cbnz")) or al_equal(__xar_case_k, sym("cbz-far")) or al_equal(__xar_case_k, sym("cbnz-far")) or al_equal(__xar_case_k, sym("tbz")) or al_equal(__xar_case_k, sym("tbnz")) or al_equal(__xar_case_k, sym("tbz-far")) or al_equal(__xar_case_k, sym("tbnz-far")) or al_equal(__xar_case_k, sym("cset")) or al_equal(__xar_case_k, sym("csel")) or al_equal(__xar_case_k, sym("csinc")) or al_equal(__xar_case_k, sym("csinv")) or al_equal(__xar_case_k, sym("csneg")) or al_equal(__xar_case_k, sym("adr-lbl")) or al_equal(__xar_case_k, sym("adr-lbl-add")) or al_equal(__xar_case_k, sym("adr-ldr-x")) or al_equal(__xar_case_k, sym("adr-str-x")) or al_equal(__xar_case_k, sym("ldr-x")) or al_equal(__xar_case_k, sym("ldur-x")) or al_equal(__xar_case_k, sym("ldr-w")) or al_equal(__xar_case_k, sym("ldur-w")) or al_equal(__xar_case_k, sym("ldrsw-x")) or al_equal(__xar_case_k, sym("ldursw-x")) or al_equal(__xar_case_k, sym("ldr-h")) or al_equal(__xar_case_k, sym("ldur-h")) or al_equal(__xar_case_k, sym("ldrsh-x")) or al_equal(__xar_case_k, sym("ldursh-x")) or al_equal(__xar_case_k, sym("ldr-b")) or al_equal(__xar_case_k, sym("ldur-b")) or al_equal(__xar_case_k, sym("ldrsb-x")) or al_equal(__xar_case_k, sym("ldursb-x")) or al_equal(__xar_case_k, sym("str-x")) or al_equal(__xar_case_k, sym("stur-x")) or al_equal(__xar_case_k, sym("str-w")) or al_equal(__xar_case_k, sym("stur-w")) or al_equal(__xar_case_k, sym("str-h")) or al_equal(__xar_case_k, sym("stur-h")) or al_equal(__xar_case_k, sym("str-b")) or al_equal(__xar_case_k, sym("stur-b")) or al_equal(__xar_case_k, sym("ldr-rx")) or al_equal(__xar_case_k, sym("ldr-rw")) or al_equal(__xar_case_k, sym("ldrsw-rx")) or al_equal(__xar_case_k, sym("ldr-rh")) or al_equal(__xar_case_k, sym("ldrsh-rx")) or al_equal(__xar_case_k, sym("ldr-rb")) or al_equal(__xar_case_k, sym("ldrsb-rx")) or al_equal(__xar_case_k, sym("str-rx")) or al_equal(__xar_case_k, sym("str-rw")) or al_equal(__xar_case_k, sym("str-rh")) or al_equal(__xar_case_k, sym("str-rb")) or al_equal(__xar_case_k, sym("ldr-d")) or al_equal(__xar_case_k, sym("ldur-d")) or al_equal(__xar_case_k, sym("ldr-s")) or al_equal(__xar_case_k, sym("ldur-s")) or al_equal(__xar_case_k, sym("ldr-q")) or al_equal(__xar_case_k, sym("ldur-q")) or al_equal(__xar_case_k, sym("str-d")) or al_equal(__xar_case_k, sym("stur-d")) or al_equal(__xar_case_k, sym("str-s")) or al_equal(__xar_case_k, sym("stur-s")) or al_equal(__xar_case_k, sym("str-q")) or al_equal(__xar_case_k, sym("stur-q")) or al_equal(__xar_case_k, sym("ldr-rd")) or al_equal(__xar_case_k, sym("ldr-rs")) or al_equal(__xar_case_k, sym("ldr-rq")) or al_equal(__xar_case_k, sym("str-rd")) or al_equal(__xar_case_k, sym("str-rs")) or al_equal(__xar_case_k, sym("str-rq")) or al_equal(__xar_case_k, sym("stp-pre")) or al_equal(__xar_case_k, sym("ldp-post")) or al_equal(__xar_case_k, sym("stp-off")) or al_equal(__xar_case_k, sym("ldp-off")) or al_equal(__xar_case_k, sym("stp-d-off")) or al_equal(__xar_case_k, sym("ldp-d-off")) or al_equal(__xar_case_k, sym("stp-q-off")) or al_equal(__xar_case_k, sym("ldp-q-off")) or al_equal(__xar_case_k, sym("ldar-x")) or al_equal(__xar_case_k, sym("stlr-x")) or al_equal(__xar_case_k, sym("ldar-w")) or al_equal(__xar_case_k, sym("stlr-w")) or al_equal(__xar_case_k, sym("ldar-h")) or al_equal(__xar_case_k, sym("stlr-h")) or al_equal(__xar_case_k, sym("ldar-b")) or al_equal(__xar_case_k, sym("stlr-b")) or al_equal(__xar_case_k, sym("ldaxr-x")) or al_equal(__xar_case_k, sym("stlxr-x")) or al_equal(__xar_case_k, sym("ldaxr-w")) or al_equal(__xar_case_k, sym("stlxr-w")) or al_equal(__xar_case_k, sym("ldaxr-h")) or al_equal(__xar_case_k, sym("stlxr-h")) or al_equal(__xar_case_k, sym("ldaxr-b")) or al_equal(__xar_case_k, sym("stlxr-b")) or al_equal(__xar_case_k, sym("casal-x")) or al_equal(__xar_case_k, sym("casal-w")) or al_equal(__xar_case_k, sym("casal-h")) or al_equal(__xar_case_k, sym("casal-b")) or al_equal(__xar_case_k, sym("ldaddal-x")) or al_equal(__xar_case_k, sym("ldaddal-w")) or al_equal(__xar_case_k, sym("ldaddal-h")) or al_equal(__xar_case_k, sym("ldaddal-b")) or al_equal(__xar_case_k, sym("swpal-x")) or al_equal(__xar_case_k, sym("swpal-w")) or al_equal(__xar_case_k, sym("swpal-h")) or al_equal(__xar_case_k, sym("swpal-b")) or al_equal(__xar_case_k, sym("ldsetal-x")) or al_equal(__xar_case_k, sym("ldsetal-w")) or al_equal(__xar_case_k, sym("ldclral-x")) or al_equal(__xar_case_k, sym("ldclral-w")) or al_equal(__xar_case_k, sym("fadd-d")) or al_equal(__xar_case_k, sym("fsub-d")) or al_equal(__xar_case_k, sym("fmul-d")) or al_equal(__xar_case_k, sym("fdiv-d")) or al_equal(__xar_case_k, sym("fsqrt-d")) or al_equal(__xar_case_k, sym("frintm-d")) or al_equal(__xar_case_k, sym("frintp-d")) or al_equal(__xar_case_k, sym("frintz-d")) or al_equal(__xar_case_k, sym("fmadd-d")) or al_equal(__xar_case_k, sym("fmsub-d")) or al_equal(__xar_case_k, sym("fcmp-d")) or al_equal(__xar_case_k, sym("fcsel-d")) or al_equal(__xar_case_k, sym("fmov-dd")) or al_equal(__xar_case_k, sym("fmov-dx")) or al_equal(__xar_case_k, sym("fmov-xd")) or al_equal(__xar_case_k, sym("scvtf-dx")) or al_equal(__xar_case_k, sym("fcvtzs-xd")) or al_equal(__xar_case_k, sym("fadd-s")) or al_equal(__xar_case_k, sym("fsub-s")) or al_equal(__xar_case_k, sym("fmul-s")) or al_equal(__xar_case_k, sym("fdiv-s")) or al_equal(__xar_case_k, sym("fsqrt-s")) or al_equal(__xar_case_k, sym("fmadd-s")) or al_equal(__xar_case_k, sym("fmsub-s")) or al_equal(__xar_case_k, sym("fcmp-s")) or al_equal(__xar_case_k, sym("fmov-ss")) or al_equal(__xar_case_k, sym("fmov-sx")) or al_equal(__xar_case_k, sym("fmov-xs")) or al_equal(__xar_case_k, sym("fcvt-ds")) or al_equal(__xar_case_k, sym("fcvt-sd")) or al_equal(__xar_case_k, sym("fcvt-sh")) or al_equal(__xar_case_k, sym("fcvt-hs")) or al_equal(__xar_case_k, sym("v-fcvtl-h")) or al_equal(__xar_case_k, sym("v-fcvtl2-h")) or al_equal(__xar_case_k, sym("v-fcvtn-h")) or al_equal(__xar_case_k, sym("v-fcvtn2-h")) or al_equal(__xar_case_k, sym("cnt-8b")) or al_equal(__xar_case_k, sym("addv-8b")) or al_equal(__xar_case_k, sym("v-mov")) or al_equal(__xar_case_k, sym("v-fcvtl")) or al_equal(__xar_case_k, sym("v-fcvtl2")) or al_equal(__xar_case_k, sym("v-sxtl")) or al_equal(__xar_case_k, sym("v-addp-d")) or al_equal(__xar_case_k, sym("v-faddp-d")) or al_equal(__xar_case_k, sym("v-dup-s")) or al_equal(__xar_case_k, sym("v-dup-d")) or al_equal(__xar_case_k, sym("v-movi0")) or al_equal(__xar_case_k, sym("fmov-di")) or al_equal(__xar_case_k, sym("v-add")) or al_equal(__xar_case_k, sym("v-sub")) or al_equal(__xar_case_k, sym("v-mul")) or al_equal(__xar_case_k, sym("v-mla")) or al_equal(__xar_case_k, sym("v-smin")) or al_equal(__xar_case_k, sym("v-smax")) or al_equal(__xar_case_k, sym("v-cmeq")) or al_equal(__xar_case_k, sym("v-cmgt")) or al_equal(__xar_case_k, sym("v-fadd")) or al_equal(__xar_case_k, sym("v-fsub")) or al_equal(__xar_case_k, sym("v-fmul")) or al_equal(__xar_case_k, sym("v-fdiv")) or al_equal(__xar_case_k, sym("v-fsqrt")) or al_equal(__xar_case_k, sym("v-fmla")) or al_equal(__xar_case_k, sym("v-fmls")) or al_equal(__xar_case_k, sym("v-fcmeq")) or al_equal(__xar_case_k, sym("v-fcmgt")) or al_equal(__xar_case_k, sym("v-orr")) or al_equal(__xar_case_k, sym("v-and")) or al_equal(__xar_case_k, sym("v-eor")) or al_equal(__xar_case_k, sym("v-bsl")) or al_equal(__xar_case_k, sym("v-rev32")) or al_equal(__xar_case_k, sym("v-sha1c")) or al_equal(__xar_case_k, sym("v-sha1p")) or al_equal(__xar_case_k, sym("v-sha1m")) or al_equal(__xar_case_k, sym("v-sha1su0")) or al_equal(__xar_case_k, sym("v-sha1h")) or al_equal(__xar_case_k, sym("v-sha1su1")) or al_equal(__xar_case_k, sym("v-sha256h")) or al_equal(__xar_case_k, sym("v-sha256h2")) or al_equal(__xar_case_k, sym("v-sha256su0")) or al_equal(__xar_case_k, sym("v-sha256su1")) or al_equal(__xar_case_k, sym("crc32cb")) or al_equal(__xar_case_k, sym("crc32ch")) or al_equal(__xar_case_k, sym("crc32cw")) or al_equal(__xar_case_k, sym("crc32cx")) or al_equal(__xar_case_k, sym("v-smull-h8")) or al_equal(__xar_case_k, sym("v-smull2-h8")) or al_equal(__xar_case_k, sym("v-smull-s4")) or al_equal(__xar_case_k, sym("v-smull2-s4")) or al_equal(__xar_case_k, sym("v-addp-s4")) or al_equal(__xar_case_k, sym("v-saddlp-s4")) or al_equal(__xar_case_k, sym("v-sdot-s4")) or al_equal(__xar_case_k, sym("v-ushr")) or al_equal(__xar_case_k, sym("v-usra")) or al_equal(__xar_case_k, sym("v-addv")) or al_equal(__xar_case_k, sym("v-sminv")) or al_equal(__xar_case_k, sym("v-smaxv")) or al_equal(__xar_case_k, sym("v-dup-gpr")) or al_equal(__xar_case_k, sym("v-dup-elt")) or al_equal(__xar_case_k, sym("v-umov-b")) or al_equal(__xar_case_k, sym("v-umov-h")) or al_equal(__xar_case_k, sym("v-umov-s")) or al_equal(__xar_case_k, sym("v-umov-d")) or al_equal(__xar_case_k, sym("v-smov-b")) or al_equal(__xar_case_k, sym("v-smov-h")) or al_equal(__xar_case_k, sym("v-smov-s")):
        return True
    else:
        return None

# Verify every reference to a candidate callee-saved slot is strictly its canonical save/restore and check for
# catch-handler `adr-lbl`, escaping `x29`, syscalls, or unknown ops; returns `(cons ok-p has-real-call-p)`.
def xa_be_a64_rcs_check(xs, cs_off_m, has_call):
    if (xs is None):
        return cons(True, has_call)
    else:
        ins = head(xs)
        op = head(ins)
        if (not al_truthy(xa_be_a64_rcs_known_op_p(op))):
            return cons(None, None)
        else:
            __xar_case_k = op
            if al_equal(__xar_case_k, sym("adr-lbl")):
                if al_truthy(xa_be_a64_peep_local_lbl_p(nth(2, ins))):
                    return cons(None, None)
                else:
                    return xa_be_a64_rcs_check(tail(xs), cs_off_m, has_call)
            elif al_equal(__xar_case_k, sym("blr")):
                return xa_be_a64_rcs_check(tail(xs), cs_off_m, True)
            elif al_equal(__xar_case_k, sym("bl")):
                is_trap = (
                    (pairp(tail(xs)) and al_eq(head(head(tail(xs))), sym("brk")))
                    if al_truthy(xa_be_a64_peep_noreturn_trap_p(nth(1, ins)))
                    else None
                )
                return xa_be_a64_rcs_check(tail(xs), cs_off_m, (has_call if al_truthy(has_call) else al_bool((not al_truthy(is_trap)))))
            elif al_equal(__xar_case_k, sym("stp-pre")):
                if al_equal(ins, [sym("stp-pre"), 29, 30, 31, -2]):
                    return xa_be_a64_rcs_check(tail(xs), cs_off_m, has_call)
                else:
                    return cons(None, None)
            elif al_equal(__xar_case_k, sym("ldp-post")):
                if al_equal(ins, [sym("ldp-post"), 29, 30, 31, 2]):
                    return xa_be_a64_rcs_check(tail(xs), cs_off_m, has_call)
                else:
                    return cons(None, None)
            elif al_equal(__xar_case_k, sym("stur-x")) or al_equal(__xar_case_k, sym("ldur-x")):
                if (al_equal(nth(2, ins), 29) and (nth(3, ins) in cs_off_m)):
                    if al_equal(nth(1, ins), cs_off_m.get(nth(3, ins))):
                        return xa_be_a64_rcs_check(tail(xs), cs_off_m, has_call)
                    else:
                        return cons(None, None)
                else:
                    return xa_be_a64_rcs_check(tail(xs), cs_off_m, has_call)
            elif al_equal(__xar_case_k, sym("stp-off")) or al_equal(__xar_case_k, sym("ldp-off")):
                if al_equal(nth(3, ins), 29):
                    o1 = al_wrap((nth(4, ins) * 8))
                    o2 = al_wrap((o1 + 8))
                    ok1 = (al_bool((not (o1 in cs_off_m))) or al_equal(nth(1, ins), cs_off_m.get(o1)))
                    ok2 = (al_bool((not (o2 in cs_off_m))) or al_equal(nth(2, ins), cs_off_m.get(o2)))
                    if (al_truthy(ok1) and al_truthy(ok2)):
                        return xa_be_a64_rcs_check(tail(xs), cs_off_m, has_call)
                    else:
                        return cons(None, None)
                else:
                    return xa_be_a64_rcs_check(tail(xs), cs_off_m, has_call)
            elif al_equal(__xar_case_k, sym("ldur-w")) or al_equal(__xar_case_k, sym("ldursw-x")) or al_equal(__xar_case_k, sym("ldur-h")) or al_equal(__xar_case_k, sym("ldursh-x")) or al_equal(__xar_case_k, sym("ldur-b")) or al_equal(__xar_case_k, sym("ldursb-x")) or al_equal(__xar_case_k, sym("ldur-d")) or al_equal(__xar_case_k, sym("ldur-s")) or al_equal(__xar_case_k, sym("stur-w")) or al_equal(__xar_case_k, sym("stur-h")) or al_equal(__xar_case_k, sym("stur-b")) or al_equal(__xar_case_k, sym("stur-d")) or al_equal(__xar_case_k, sym("stur-s")):
                if (al_equal(nth(2, ins), 29) and ((nth(3, ins) & -8) in cs_off_m)):
                    return cons(None, None)
                else:
                    return xa_be_a64_rcs_check(tail(xs), cs_off_m, has_call)
            elif al_equal(__xar_case_k, sym("ldur-q")) or al_equal(__xar_case_k, sym("stur-q")):
                if (al_equal(nth(2, ins), 29) and
                    ((nth(3, ins) in cs_off_m) or (al_wrap((nth(3, ins) + 8)) in cs_off_m))):
                    return cons(None, None)
                else:
                    return xa_be_a64_rcs_check(tail(xs), cs_off_m, has_call)
            elif al_equal(__xar_case_k, sym("stp-d-off")) or al_equal(__xar_case_k, sym("ldp-d-off")):
                if (al_equal(nth(3, ins), 29) and
                    al_truthy((
                        lambda o1:
                            (al_bool((o1 in cs_off_m)) or al_bool((al_wrap((o1 + 8)) in cs_off_m)))
                    )(al_wrap((nth(4, ins) * 8))))):
                    return cons(None, None)
                else:
                    return xa_be_a64_rcs_check(tail(xs), cs_off_m, has_call)
            elif al_equal(__xar_case_k, sym("stp-q-off")) or al_equal(__xar_case_k, sym("ldp-q-off")):
                if (al_equal(nth(3, ins), 29) and
                    al_truthy((
                        lambda o1:
                            (
                                al_bool((o1 in cs_off_m)) or
                                (
                                    al_bool((al_wrap((o1 + 8)) in cs_off_m)) or
                                    (al_bool((al_wrap((o1 + 16)) in cs_off_m)) or al_bool((al_wrap((o1 + 24)) in cs_off_m)))
                                )
                            )
                    )(al_wrap((nth(4, ins) * 16))))):
                    return cons(None, None)
                else:
                    return xa_be_a64_rcs_check(tail(xs), cs_off_m, has_call)
            elif al_equal(__xar_case_k, sym("add-i")) or al_equal(__xar_case_k, sym("sub-i")) or al_equal(__xar_case_k, sym("add-i12")) or al_equal(__xar_case_k, sym("sub-i12")) or al_equal(__xar_case_k, sym("adds-i")) or al_equal(__xar_case_k, sym("subs-i")) or al_equal(__xar_case_k, sym("adds-i12")) or al_equal(__xar_case_k, sym("subs-i12")):
                if al_equal(nth(2, ins), 29):
                    return cons(None, None)
                else:
                    return xa_be_a64_rcs_check(tail(xs), cs_off_m, has_call)
            elif al_equal(__xar_case_k, sym("add-r")) or al_equal(__xar_case_k, sym("sub-r")) or al_equal(__xar_case_k, sym("adds-r")) or al_equal(__xar_case_k, sym("subs-r")) or al_equal(__xar_case_k, sym("add-ext")) or al_equal(__xar_case_k, sym("sub-ext")) or al_equal(__xar_case_k, sym("add-r-lsl")) or al_equal(__xar_case_k, sym("add-r-lsr")) or al_equal(__xar_case_k, sym("add-r-asr")) or al_equal(__xar_case_k, sym("sub-r-lsl")) or al_equal(__xar_case_k, sym("sub-r-lsr")) or al_equal(__xar_case_k, sym("sub-r-asr")) or al_equal(__xar_case_k, sym("ldr-rx")) or al_equal(__xar_case_k, sym("ldr-rw")) or al_equal(__xar_case_k, sym("ldrsw-rx")) or al_equal(__xar_case_k, sym("ldr-rh")) or al_equal(__xar_case_k, sym("ldrsh-rx")) or al_equal(__xar_case_k, sym("ldr-rb")) or al_equal(__xar_case_k, sym("ldrsb-rx")) or al_equal(__xar_case_k, sym("ldr-rd")) or al_equal(__xar_case_k, sym("ldr-rs")) or al_equal(__xar_case_k, sym("ldr-rq")) or al_equal(__xar_case_k, sym("str-rx")) or al_equal(__xar_case_k, sym("str-rw")) or al_equal(__xar_case_k, sym("str-rh")) or al_equal(__xar_case_k, sym("str-rb")) or al_equal(__xar_case_k, sym("str-rd")) or al_equal(__xar_case_k, sym("str-rs")) or al_equal(__xar_case_k, sym("str-rq")):
                if (al_equal(nth(2, ins), 29) or al_equal(nth(3, ins), 29)):
                    return cons(None, None)
                else:
                    return xa_be_a64_rcs_check(tail(xs), cs_off_m, has_call)
            elif al_equal(__xar_case_k, sym("mov-rr")):
                if (al_equal(nth(2, ins), 29) and (not al_equal(nth(1, ins), 31))):
                    return cons(None, None)
                else:
                    return xa_be_a64_rcs_check(tail(xs), cs_off_m, has_call)
            else:
                return xa_be_a64_rcs_check(tail(xs), cs_off_m, has_call)

# Strip canonical saves/restores for candidate slots in `off-m`, splitting mixed `stp-off`/`ldp-off` pairs.
def xa_be_a64_rcs_mask_sr(xs, off_m, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        op = head(ins)
        if ((al_eq(op, sym("stur-x")) or al_eq(op, sym("ldur-x"))) and
            al_equal(nth(2, ins), 29) and
            (nth(3, ins) in off_m)):
            return xa_be_a64_rcs_mask_sr(tail(xs), off_m, acc)
        elif ((al_eq(op, sym("stp-off")) or al_eq(op, sym("ldp-off"))) and al_equal(nth(3, ins), 29)):
            o1 = al_wrap((nth(4, ins) * 8))
            o2 = al_wrap((o1 + 8))
            h1 = al_bool((o1 in off_m))
            h2 = al_bool((o2 in off_m))
            sop = (sym("stur-x") if al_eq(op, sym("stp-off")) else sym("ldur-x"))
            if (al_truthy(h1) and al_truthy(h2)):
                return xa_be_a64_rcs_mask_sr(tail(xs), off_m, acc)
            elif al_truthy(h1):
                return xa_be_a64_rcs_mask_sr(tail(xs), off_m, cons([sop, nth(2, ins), 29, o2], acc))
            elif al_truthy(h2):
                return xa_be_a64_rcs_mask_sr(tail(xs), off_m, cons([sop, nth(1, ins), 29, o1], acc))
            else:
                return xa_be_a64_rcs_mask_sr(tail(xs), off_m, cons(ins, acc))
        else:
            return xa_be_a64_rcs_mask_sr(tail(xs), off_m, cons(ins, acc))

# Partition masked IR into basic blocks for callee-saved interference liveness (excluding `cs-mask` from `ret` exits).
# When `raw-mv-p` is true, `(ret)` keeps `x1..x7` live even after `(str-x 31 28 224)`.
def xa_be_a64_rcs_split_blks_ex(xs, bid, cur_rev, cur_nonlbl, seen_clr, buse, bdef, cs_mask, call_use_m, raw_mv_p, lbl_m, acc):
    if (xs is None):
        acc1 = (acc if (cur_rev is None) else cons([bid, cur_rev, buse, bdef, None, 536870911, None], acc))
        return cons(acc1, lbl_m)
    else:
        ins = head(xs)
        r1 = tail(xs)
        op = head(ins)
        __xar_case_k = op
        if al_equal(__xar_case_k, sym("lbl")):
            l = nth(1, ins)
            if al_truthy(cur_nonlbl):
                nbid = al_wrap((bid + 1))
                return xa_be_a64_rcs_split_blks_ex(r1, nbid, [ins], None, None, 0, 0, cs_mask, call_use_m, raw_mv_p, map_put(lbl_m, l, nbid), cons([bid, cur_rev, buse, bdef, None, 0, True], acc))
            else:
                return xa_be_a64_rcs_split_blks_ex(r1, bid, cons(ins, cur_rev), None, seen_clr, buse, bdef, cs_mask, call_use_m, raw_mv_p, map_put(lbl_m, l, bid), acc)
        elif al_equal(__xar_case_k, sym("b")) or al_equal(__xar_case_k, sym("b-far")):
            return xa_be_a64_rcs_split_blks_ex(r1, al_wrap((bid + 1)), None, None, None, 0, 0, cs_mask, call_use_m, raw_mv_p, lbl_m, cons([bid, cons(ins, cur_rev), buse, bdef, [nth(1, ins)], 0, None], acc))
        elif al_equal(__xar_case_k, sym("bcond")) or al_equal(__xar_case_k, sym("bcond-far")) or al_equal(__xar_case_k, sym("cbz")) or al_equal(__xar_case_k, sym("cbz-far")) or al_equal(__xar_case_k, sym("cbnz")) or al_equal(__xar_case_k, sym("cbnz-far")) or al_equal(__xar_case_k, sym("tbz")) or al_equal(__xar_case_k, sym("tbz-far")) or al_equal(__xar_case_k, sym("tbnz")) or al_equal(__xar_case_k, sym("tbnz-far")):
            ud = xa_be_a64_peep_live_ud(ins, 469766143, 469762049, call_use_m)
            buse1 = (buse | ((ud & 536870911) & (536870911 ^ bdef)))
            tgt = (
                nth(3, ins)
                if (al_eq(op, sym("tbz")) or
                    al_eq(op, sym("tbz-far")) or
                    al_eq(op, sym("tbnz")) or
                    al_eq(op, sym("tbnz-far")))
                else nth(2, ins)
            )
            return xa_be_a64_rcs_split_blks_ex(r1, al_wrap((bid + 1)), None, None, None, 0, 0, cs_mask, call_use_m, raw_mv_p, lbl_m, cons([bid, cons(ins, cur_rev), buse1, bdef, [tgt], 0, True], acc))
        elif al_equal(__xar_case_k, sym("ret")):
            ex = ((536346625 if (al_truthy(seen_clr) and (not al_truthy(raw_mv_p))) else 536346879) & (536870911 ^ cs_mask))
            return xa_be_a64_rcs_split_blks_ex(r1, al_wrap((bid + 1)), None, None, None, 0, 0, cs_mask, call_use_m, raw_mv_p, lbl_m, cons([bid, cons(ins, cur_rev), buse, bdef, None, ex, None], acc))
        elif al_equal(__xar_case_k, sym("brk")):
            return xa_be_a64_rcs_split_blks_ex(r1, al_wrap((bid + 1)), None, None, None, 0, 0, cs_mask, call_use_m, raw_mv_p, lbl_m, cons([bid, cons(ins, cur_rev), buse, bdef, None, 0, None], acc))
        elif al_equal(__xar_case_k, sym("br")):
            u = xa_be_a64_peep_gbit(nth(1, ins))
            buse1 = (buse | (u & (536870911 ^ bdef)))
            return xa_be_a64_rcs_split_blks_ex(r1, al_wrap((bid + 1)), None, None, None, 0, 0, cs_mask, call_use_m, raw_mv_p, lbl_m, cons([bid, cons(ins, cur_rev), buse1, bdef, None, 536870911, None], acc))
        else:
            ud = xa_be_a64_peep_live_ud(ins, 469766143, 469762049, call_use_m)
            u = (ud & 536870911)
            d = (ud >> 29)
            buse1 = (buse | (u & (536870911 ^ bdef)))
            bdef1 = (bdef | d)
            sc1 = (al_equal(nth(1, ins), 31) if (al_eq(op, sym("str-x")) and al_equal(nth(2, ins), 28) and al_equal(nth(3, ins), 224)) else (None if (al_eq(op, sym("bl")) or al_eq(op, sym("blr"))) else seen_clr))
            return xa_be_a64_rcs_split_blks_ex(r1, bid, cons(ins, cur_rev), True, sc1, buse1, bdef1, cs_mask, call_use_m, raw_mv_p, lbl_m, acc)

# Legacy wrapper for `xa-be-a64-rcs-split-blks-ex` (`raw-mv-p = nil`).
def xa_be_a64_rcs_split_blks(xs, bid, cur_rev, cur_nonlbl, seen_clr, buse, bdef, cs_mask, call_use_m, lbl_m, acc):
    return xa_be_a64_rcs_split_blks_ex(xs, bid, cur_rev, cur_nonlbl, seen_clr, buse, bdef, cs_mask, call_use_m, None, lbl_m, acc)

# Compute block `live-out` for callee-saved interference (masking out `cs-mask` on external tailcall exits).
def xa_be_a64_rcs_blk_live_out(succ_lbls, exit_live, ft_p, next_bid, lbl_m, lin_m, cs_mask, call_use_m):
    m0 = (
        (lambda v: (exit_live | (0 if (v is None) else v)))(lin_m.get(next_bid))
        if al_truthy(ft_p)
        else exit_live
    )
    if (succ_lbls is None):
        return m0
    else:
        l = head(succ_lbls)
        tbid = lbl_m.get(l)
        if (not (tbid is None)):
            v = lin_m.get(tbid)
            return (m0 | (0 if (v is None) else v))
        elif al_truthy(xa_be_a64_peep_noreturn_trap_p(l)):
            return (m0 | 469762049)
        elif ((not (call_use_m is None)) and (l in call_use_m)):
            v = call_use_m.get(l)
            return (m0 | ((536346624 | (head(v) if pairp(v) else v)) & (536870911 ^ cs_mask)))
        else:
            return (m0 | (536870911 & (536870911 ^ cs_mask)))

# Perform one backward sweep updating `lin-m` for callee-saved interference liveness.
def xa_be_a64_rcs_live_sweep(rev_blks, lbl_m, lin_m, cs_mask, call_use_m, changed):
    if (rev_blks is None):
        return cons(changed, lin_m)
    else:
        blk = head(rev_blks)
        bid = nth(0, blk)
        bu = nth(2, blk)
        bd = nth(3, blk)
        lout = xa_be_a64_rcs_blk_live_out(nth(4, blk), nth(5, blk), nth(6, blk), al_wrap((bid + 1)), lbl_m, lin_m, cs_mask, call_use_m)
        nlin = ((lout & (536870911 ^ bd)) | bu)
        old = lin_m.get(bid)
        if ((not (old is None)) and al_num_eq(old, nlin)):
            return xa_be_a64_rcs_live_sweep(tail(rev_blks), lbl_m, lin_m, cs_mask, call_use_m, changed)
        else:
            return xa_be_a64_rcs_live_sweep(tail(rev_blks), lbl_m, map_put(lin_m, bid, nlin), cs_mask, call_use_m, True)

# Solve exact 29-bit liveness for callee-saved remapping; returns nil if fixed point exceeds `iters`.
def xa_be_a64_rcs_live_solve(rev_blks, lbl_m, lin_m, cs_mask, call_use_m, iters):
    if (iters <= 0):
        return None
    else:
        r = xa_be_a64_rcs_live_sweep(rev_blks, lbl_m, lin_m, cs_mask, call_use_m, None)
        if (not al_truthy(head(r))):
            return tail(r)
        else:
            return xa_be_a64_rcs_live_solve(rev_blks, lbl_m, tail(r), cs_mask, call_use_m, al_wrap((iters - 1)))

# Mark any callee-saved GPR unexpectedly live at function entry as non-remappable (`536870911`).
def xa_be_a64_rcs_ban_entry_live(cs_list, entry_in, interf):
    if (cs_list is None):
        return interf
    else:
        cs = head(head(cs_list))
        return xa_be_a64_rcs_ban_entry_live(tail(cs_list), entry_in, (
            map_put(interf, cs, 536870911)
            if (not al_num_eq((entry_in & al_wrap((1 << (cs & 63)))), 0))
            else interf
        ))

# Update 29-bit GPR interference masks for each candidate `cs` at one instruction (allowing clean `mov-rr` coalescing).
def xa_be_a64_rcs_upd_interf(cs_list, ins, def_m, use_m, live, nlive, interf):
    if (cs_list is None):
        return interf
    else:
        cs = head(head(cs_list))
        csb = al_wrap((1 << (cs & 63)))
        coal_p = (
            al_eq(head(ins), sym("mov-rr")) and
            (
                al_equal(nth(1, ins), cs) and
                (
                    al_bool((not al_equal(nth(2, ins), cs))) and
                    al_bool(al_num_eq((live & xa_be_a64_peep_gbit(nth(2, ins))), 0))
                )
            )
        )
        add_m = ((def_m | live) if al_truthy(coal_p) else ((def_m | (use_m | (live | nlive))) if (not al_num_eq(((def_m | (live | nlive)) & csb), 0)) else 0))
        return xa_be_a64_rcs_upd_interf(tail(cs_list), ins, def_m, use_m, live, nlive, (
            interf
            if al_num_eq(add_m, 0)
            else (lambda cur: map_put(interf, cs, ((0 if (cur is None) else cur) | add_m)))(interf.get(cs))
        ))

# Walk one block's reversed instructions backward accumulating exact 29-bit GPR interference for `cs-list`.
def xa_be_a64_rcs_interf_blk(rev_insns, live, cs_list, call_use_m, interf):
    if (rev_insns is None):
        return interf
    else:
        ins = head(rev_insns)
        ud = xa_be_a64_peep_live_ud(ins, 469766143, 469762049, call_use_m)
        use_m = (ud & 536870911)
        def_m0 = (ud >> 29)
        def_m = ((def_m0 | xa_be_a64_peep_gbit(nth(1, ins))) if al_eq(head(ins), sym("movk")) else def_m0)
        nlive = ((live & (536870911 ^ def_m0)) | use_m)
        i1 = xa_be_a64_rcs_upd_interf(cs_list, ins, def_m, use_m, live, nlive, interf)
        return xa_be_a64_rcs_interf_blk(tail(rev_insns), nlive, cs_list, call_use_m, i1)

# Accumulate exact 29-bit GPR interference across all blocks in `rev-blks`.
def xa_be_a64_rcs_interf_blks(rev_blks, lbl_m, lin_m, cs_list, cs_mask, call_use_m, interf):
    if (rev_blks is None):
        return interf
    else:
        blk = head(rev_blks)
        bid = nth(0, blk)
        lout = xa_be_a64_rcs_blk_live_out(nth(4, blk), nth(5, blk), nth(6, blk), al_wrap((bid + 1)), lbl_m, lin_m, cs_mask, call_use_m)
        i1 = xa_be_a64_rcs_interf_blk(nth(1, blk), lout, cs_list, call_use_m, interf)
        return xa_be_a64_rcs_interf_blks(tail(rev_blks), lbl_m, lin_m, cs_list, cs_mask, call_use_m, i1)

# Pick the first candidate caller-saved GPR whose bit is clear in interference mask `im`, or -1.
def xa_be_a64_rcs_pick_free(im, cands):
    if (cands is None):
        return -1
    elif al_num_eq((im & al_wrap((1 << (head(cands) & 63)))), 0):
        return head(cands)
    else:
        return xa_be_a64_rcs_pick_free(im, tail(cands))

# Greedily assign distinct free caller-saved GPRs from `x9..x15, x8..x0` to non-interfering callee-saved GPRs.
def xa_be_a64_rcs_assign(cs_list, interf, used_t, remap_m, drop_off_m):
    if (cs_list is None):
        return cons(remap_m, drop_off_m)
    else:
        p = head(cs_list)
        cs = head(p)
        off = tail(p)
        im0 = interf.get(cs)
        im = ((0 if (im0 is None) else im0) | used_t)
        t_reg = xa_be_a64_rcs_pick_free(im, [9, 10, 11, 12, 13, 14, 15, 8, 7, 6, 5, 4, 3, 2, 1, 0])
        if (t_reg < 0):
            return xa_be_a64_rcs_assign(tail(cs_list), interf, used_t, remap_m, drop_off_m)
        else:
            return xa_be_a64_rcs_assign(tail(cs_list), interf, (used_t | al_wrap((1 << (t_reg & 63)))), map_put(remap_m, cs, t_reg), map_put(drop_off_m, off, cs))

# Lookup remapped GPR id for `r` in `remap-m`, returning `r` unchanged when unmapped.
def xa_be_a64_rcs_r(r, remap_m):
    h = remap_m.get(r)
    if (h is None):
        return r
    else:
        return h

# Substitute every GPR operand of `ins` according to `remap-m` (returns `'drop` on self-move `(mov-rr r r)`).
def xa_be_a64_rcs_subst_ins(ins, remap_m):
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("lbl")) or al_equal(__xar_case_k, sym("b")) or al_equal(__xar_case_k, sym("b-far")) or al_equal(__xar_case_k, sym("bcond")) or al_equal(__xar_case_k, sym("bcond-far")) or al_equal(__xar_case_k, sym("bl")) or al_equal(__xar_case_k, sym("ret")) or al_equal(__xar_case_k, sym("nop")) or al_equal(__xar_case_k, sym("brk")) or al_equal(__xar_case_k, sym("dmb-oshld")) or al_equal(__xar_case_k, sym("dmb-osh")) or al_equal(__xar_case_k, sym("dmb-ishld")) or al_equal(__xar_case_k, sym("dmb-ish")) or al_equal(__xar_case_k, sym("dsb-ish")) or al_equal(__xar_case_k, sym("dsb-sy")) or al_equal(__xar_case_k, sym("isb")) or al_equal(__xar_case_k, sym("yield")) or al_equal(__xar_case_k, sym("clrex")) or al_equal(__xar_case_k, sym("fadd-d")) or al_equal(__xar_case_k, sym("fsub-d")) or al_equal(__xar_case_k, sym("fmul-d")) or al_equal(__xar_case_k, sym("fdiv-d")) or al_equal(__xar_case_k, sym("fsqrt-d")) or al_equal(__xar_case_k, sym("frintm-d")) or al_equal(__xar_case_k, sym("frintp-d")) or al_equal(__xar_case_k, sym("frintz-d")) or al_equal(__xar_case_k, sym("fmadd-d")) or al_equal(__xar_case_k, sym("fmsub-d")) or al_equal(__xar_case_k, sym("fcmp-d")) or al_equal(__xar_case_k, sym("fcsel-d")) or al_equal(__xar_case_k, sym("fmov-dd")) or al_equal(__xar_case_k, sym("fadd-s")) or al_equal(__xar_case_k, sym("fsub-s")) or al_equal(__xar_case_k, sym("fmul-s")) or al_equal(__xar_case_k, sym("fdiv-s")) or al_equal(__xar_case_k, sym("fsqrt-s")) or al_equal(__xar_case_k, sym("fmadd-s")) or al_equal(__xar_case_k, sym("fmsub-s")) or al_equal(__xar_case_k, sym("fcmp-s")) or al_equal(__xar_case_k, sym("fmov-ss")) or al_equal(__xar_case_k, sym("fcvt-ds")) or al_equal(__xar_case_k, sym("fcvt-sd")) or al_equal(__xar_case_k, sym("fcvt-sh")) or al_equal(__xar_case_k, sym("fcvt-hs")) or al_equal(__xar_case_k, sym("v-fcvtl-h")) or al_equal(__xar_case_k, sym("v-fcvtl2-h")) or al_equal(__xar_case_k, sym("v-fcvtn-h")) or al_equal(__xar_case_k, sym("v-fcvtn2-h")) or al_equal(__xar_case_k, sym("cnt-8b")) or al_equal(__xar_case_k, sym("addv-8b")) or al_equal(__xar_case_k, sym("v-mov")) or al_equal(__xar_case_k, sym("v-fcvtl")) or al_equal(__xar_case_k, sym("v-fcvtl2")) or al_equal(__xar_case_k, sym("v-sxtl")) or al_equal(__xar_case_k, sym("v-addp-d")) or al_equal(__xar_case_k, sym("v-faddp-d")) or al_equal(__xar_case_k, sym("v-dup-s")) or al_equal(__xar_case_k, sym("v-dup-d")) or al_equal(__xar_case_k, sym("v-movi0")) or al_equal(__xar_case_k, sym("fmov-di")) or al_equal(__xar_case_k, sym("v-add")) or al_equal(__xar_case_k, sym("v-sub")) or al_equal(__xar_case_k, sym("v-mul")) or al_equal(__xar_case_k, sym("v-mla")) or al_equal(__xar_case_k, sym("v-smin")) or al_equal(__xar_case_k, sym("v-smax")) or al_equal(__xar_case_k, sym("v-cmeq")) or al_equal(__xar_case_k, sym("v-cmgt")) or al_equal(__xar_case_k, sym("v-fadd")) or al_equal(__xar_case_k, sym("v-fsub")) or al_equal(__xar_case_k, sym("v-fmul")) or al_equal(__xar_case_k, sym("v-fdiv")) or al_equal(__xar_case_k, sym("v-fsqrt")) or al_equal(__xar_case_k, sym("v-fmla")) or al_equal(__xar_case_k, sym("v-fmls")) or al_equal(__xar_case_k, sym("v-fcmeq")) or al_equal(__xar_case_k, sym("v-fcmgt")) or al_equal(__xar_case_k, sym("v-orr")) or al_equal(__xar_case_k, sym("v-and")) or al_equal(__xar_case_k, sym("v-eor")) or al_equal(__xar_case_k, sym("v-bsl")) or al_equal(__xar_case_k, sym("v-rev32")) or al_equal(__xar_case_k, sym("v-sha1c")) or al_equal(__xar_case_k, sym("v-sha1p")) or al_equal(__xar_case_k, sym("v-sha1m")) or al_equal(__xar_case_k, sym("v-sha1su0")) or al_equal(__xar_case_k, sym("v-sha1h")) or al_equal(__xar_case_k, sym("v-sha1su1")) or al_equal(__xar_case_k, sym("v-sha256h")) or al_equal(__xar_case_k, sym("v-sha256h2")) or al_equal(__xar_case_k, sym("v-sha256su0")) or al_equal(__xar_case_k, sym("v-sha256su1")) or al_equal(__xar_case_k, sym("v-smull-h8")) or al_equal(__xar_case_k, sym("v-smull2-h8")) or al_equal(__xar_case_k, sym("v-smull-s4")) or al_equal(__xar_case_k, sym("v-smull2-s4")) or al_equal(__xar_case_k, sym("v-addp-s4")) or al_equal(__xar_case_k, sym("v-saddlp-s4")) or al_equal(__xar_case_k, sym("v-sdot-s4")) or al_equal(__xar_case_k, sym("v-ushr")) or al_equal(__xar_case_k, sym("v-usra")) or al_equal(__xar_case_k, sym("v-addv")) or al_equal(__xar_case_k, sym("v-sminv")) or al_equal(__xar_case_k, sym("v-smaxv")) or al_equal(__xar_case_k, sym("v-dup-elt")):
        return ins
    elif al_equal(__xar_case_k, sym("mov-rr")):
        d = xa_be_a64_rcs_r(nth(1, ins), remap_m)
        s = xa_be_a64_rcs_r(nth(2, ins), remap_m)
        if al_num_eq(d, s):
            return sym("drop")
        else:
            return [sym("mov-rr"), d, s]
    elif al_equal(__xar_case_k, sym("blr")) or al_equal(__xar_case_k, sym("br")):
        return [op, xa_be_a64_rcs_r(nth(1, ins), remap_m)]
    elif al_equal(__xar_case_k, sym("cmp-i")) or al_equal(__xar_case_k, sym("cmn-i")) or al_equal(__xar_case_k, sym("cmp-i12")) or al_equal(__xar_case_k, sym("cmn-i12")) or al_equal(__xar_case_k, sym("cbz")) or al_equal(__xar_case_k, sym("cbnz")) or al_equal(__xar_case_k, sym("cbz-far")) or al_equal(__xar_case_k, sym("cbnz-far")) or al_equal(__xar_case_k, sym("cset")) or al_equal(__xar_case_k, sym("adr-lbl")) or al_equal(__xar_case_k, sym("fmov-xd")) or al_equal(__xar_case_k, sym("fmov-xs")) or al_equal(__xar_case_k, sym("fcvtzs-xd")):
        return [op, xa_be_a64_rcs_r(nth(1, ins), remap_m), nth(2, ins)]
    elif al_equal(__xar_case_k, sym("ccmp-i")):
        return [sym("ccmp-i"), xa_be_a64_rcs_r(nth(1, ins), remap_m), nth(2, ins), nth(3, ins), nth(4, ins)]
    elif al_equal(__xar_case_k, sym("movz")) or al_equal(__xar_case_k, sym("movk")) or al_equal(__xar_case_k, sym("movn")) or al_equal(__xar_case_k, sym("tst-bm")) or al_equal(__xar_case_k, sym("tst-bm0")) or al_equal(__xar_case_k, sym("tbz")) or al_equal(__xar_case_k, sym("tbnz")) or al_equal(__xar_case_k, sym("tbz-far")) or al_equal(__xar_case_k, sym("tbnz-far")) or al_equal(__xar_case_k, sym("adr-lbl-add")) or al_equal(__xar_case_k, sym("v-umov-b")) or al_equal(__xar_case_k, sym("v-umov-h")) or al_equal(__xar_case_k, sym("v-umov-s")) or al_equal(__xar_case_k, sym("v-umov-d")) or al_equal(__xar_case_k, sym("v-smov-b")) or al_equal(__xar_case_k, sym("v-smov-h")) or al_equal(__xar_case_k, sym("v-smov-s")):
        return [op, xa_be_a64_rcs_r(nth(1, ins), remap_m), nth(2, ins), nth(3, ins)]
    elif al_equal(__xar_case_k, sym("adr-ldr-x")):
        return [sym("adr-ldr-x"), xa_be_a64_rcs_r(nth(1, ins), remap_m), nth(2, ins)]
    elif al_equal(__xar_case_k, sym("adr-str-x")):
        return [
            sym("adr-str-x"),
            xa_be_a64_rcs_r(nth(1, ins), remap_m),
            xa_be_a64_rcs_r(nth(2, ins), remap_m),
            nth(3, ins)
        ]
    elif al_equal(__xar_case_k, sym("mvn-r")) or al_equal(__xar_case_k, sym("neg-r")) or al_equal(__xar_case_k, sym("clz")) or al_equal(__xar_case_k, sym("rbit")) or al_equal(__xar_case_k, sym("rev")) or al_equal(__xar_case_k, sym("rev32")) or al_equal(__xar_case_k, sym("cmp-r")) or al_equal(__xar_case_k, sym("cmp-sp")) or al_equal(__xar_case_k, sym("cmp-r-asr63")) or al_equal(__xar_case_k, sym("tst-r")) or al_equal(__xar_case_k, sym("ldar-x")) or al_equal(__xar_case_k, sym("stlr-x")) or al_equal(__xar_case_k, sym("ldar-w")) or al_equal(__xar_case_k, sym("stlr-w")) or al_equal(__xar_case_k, sym("ldar-h")) or al_equal(__xar_case_k, sym("stlr-h")) or al_equal(__xar_case_k, sym("ldar-b")) or al_equal(__xar_case_k, sym("stlr-b")) or al_equal(__xar_case_k, sym("ldaxr-x")) or al_equal(__xar_case_k, sym("ldaxr-w")) or al_equal(__xar_case_k, sym("ldaxr-h")) or al_equal(__xar_case_k, sym("ldaxr-b")):
        return [op, xa_be_a64_rcs_r(nth(1, ins), remap_m), xa_be_a64_rcs_r(nth(2, ins), remap_m)]
    elif al_equal(__xar_case_k, sym("fmov-dx")) or al_equal(__xar_case_k, sym("fmov-sx")) or al_equal(__xar_case_k, sym("scvtf-dx")):
        return [op, nth(1, ins), xa_be_a64_rcs_r(nth(2, ins), remap_m)]
    elif al_equal(__xar_case_k, sym("add-i")) or al_equal(__xar_case_k, sym("sub-i")) or al_equal(__xar_case_k, sym("add-i12")) or al_equal(__xar_case_k, sym("sub-i12")) or al_equal(__xar_case_k, sym("adds-i")) or al_equal(__xar_case_k, sym("subs-i")) or al_equal(__xar_case_k, sym("adds-i12")) or al_equal(__xar_case_k, sym("subs-i12")) or al_equal(__xar_case_k, sym("ror-i32")) or al_equal(__xar_case_k, sym("ror-i64")) or al_equal(__xar_case_k, sym("cmp-r-lsl")) or al_equal(__xar_case_k, sym("cmp-r-lsr")) or al_equal(__xar_case_k, sym("cmp-r-asr")) or al_equal(__xar_case_k, sym("tst-r-lsl")) or al_equal(__xar_case_k, sym("tst-r-lsr")) or al_equal(__xar_case_k, sym("tst-r-asr")) or al_equal(__xar_case_k, sym("ldr-x")) or al_equal(__xar_case_k, sym("ldur-x")) or al_equal(__xar_case_k, sym("ldr-w")) or al_equal(__xar_case_k, sym("ldur-w")) or al_equal(__xar_case_k, sym("ldrsw-x")) or al_equal(__xar_case_k, sym("ldursw-x")) or al_equal(__xar_case_k, sym("ldr-h")) or al_equal(__xar_case_k, sym("ldur-h")) or al_equal(__xar_case_k, sym("ldrsh-x")) or al_equal(__xar_case_k, sym("ldursh-x")) or al_equal(__xar_case_k, sym("ldr-b")) or al_equal(__xar_case_k, sym("ldur-b")) or al_equal(__xar_case_k, sym("ldrsb-x")) or al_equal(__xar_case_k, sym("ldursb-x")) or al_equal(__xar_case_k, sym("str-x")) or al_equal(__xar_case_k, sym("stur-x")) or al_equal(__xar_case_k, sym("str-w")) or al_equal(__xar_case_k, sym("stur-w")) or al_equal(__xar_case_k, sym("str-h")) or al_equal(__xar_case_k, sym("stur-h")) or al_equal(__xar_case_k, sym("str-b")) or al_equal(__xar_case_k, sym("stur-b")):
        return [op, xa_be_a64_rcs_r(nth(1, ins), remap_m), xa_be_a64_rcs_r(nth(2, ins), remap_m), nth(3, ins)]
    elif al_equal(__xar_case_k, sym("ldr-d")) or al_equal(__xar_case_k, sym("ldur-d")) or al_equal(__xar_case_k, sym("ldr-s")) or al_equal(__xar_case_k, sym("ldur-s")) or al_equal(__xar_case_k, sym("ldr-q")) or al_equal(__xar_case_k, sym("ldur-q")) or al_equal(__xar_case_k, sym("str-d")) or al_equal(__xar_case_k, sym("stur-d")) or al_equal(__xar_case_k, sym("str-s")) or al_equal(__xar_case_k, sym("stur-s")) or al_equal(__xar_case_k, sym("str-q")) or al_equal(__xar_case_k, sym("stur-q")):
        return [op, nth(1, ins), xa_be_a64_rcs_r(nth(2, ins), remap_m), nth(3, ins)]
    elif al_equal(__xar_case_k, sym("and-bm")) or al_equal(__xar_case_k, sym("and-bm0")) or al_equal(__xar_case_k, sym("orr-bm")) or al_equal(__xar_case_k, sym("orr-bm0")) or al_equal(__xar_case_k, sym("eor-bm")) or al_equal(__xar_case_k, sym("eor-bm0")) or al_equal(__xar_case_k, sym("ubfm")) or al_equal(__xar_case_k, sym("sbfm")):
        return [
            op,
            xa_be_a64_rcs_r(nth(1, ins), remap_m),
            xa_be_a64_rcs_r(nth(2, ins), remap_m),
            nth(3, ins),
            nth(4, ins)
        ]
    elif al_equal(__xar_case_k, sym("add-r")) or al_equal(__xar_case_k, sym("sub-r")) or al_equal(__xar_case_k, sym("adds-r")) or al_equal(__xar_case_k, sym("subs-r")) or al_equal(__xar_case_k, sym("add-ext")) or al_equal(__xar_case_k, sym("sub-ext")) or al_equal(__xar_case_k, sym("and-r")) or al_equal(__xar_case_k, sym("bic-r")) or al_equal(__xar_case_k, sym("orr-r")) or al_equal(__xar_case_k, sym("eor-r")) or al_equal(__xar_case_k, sym("orn-r")) or al_equal(__xar_case_k, sym("mul")) or al_equal(__xar_case_k, sym("smulh")) or al_equal(__xar_case_k, sym("umulh")) or al_equal(__xar_case_k, sym("sdiv")) or al_equal(__xar_case_k, sym("udiv")) or al_equal(__xar_case_k, sym("udiv32")) or al_equal(__xar_case_k, sym("lslv")) or al_equal(__xar_case_k, sym("lsrv")) or al_equal(__xar_case_k, sym("asrv")) or al_equal(__xar_case_k, sym("rorv")) or al_equal(__xar_case_k, sym("rorv32")) or al_equal(__xar_case_k, sym("crc32cb")) or al_equal(__xar_case_k, sym("crc32ch")) or al_equal(__xar_case_k, sym("crc32cw")) or al_equal(__xar_case_k, sym("crc32cx")) or al_equal(__xar_case_k, sym("stlxr-x")) or al_equal(__xar_case_k, sym("stlxr-w")) or al_equal(__xar_case_k, sym("stlxr-h")) or al_equal(__xar_case_k, sym("stlxr-b")) or al_equal(__xar_case_k, sym("casal-x")) or al_equal(__xar_case_k, sym("casal-w")) or al_equal(__xar_case_k, sym("casal-h")) or al_equal(__xar_case_k, sym("casal-b")) or al_equal(__xar_case_k, sym("ldaddal-x")) or al_equal(__xar_case_k, sym("ldaddal-w")) or al_equal(__xar_case_k, sym("ldaddal-h")) or al_equal(__xar_case_k, sym("ldaddal-b")) or al_equal(__xar_case_k, sym("swpal-x")) or al_equal(__xar_case_k, sym("swpal-w")) or al_equal(__xar_case_k, sym("swpal-h")) or al_equal(__xar_case_k, sym("swpal-b")) or al_equal(__xar_case_k, sym("ldsetal-x")) or al_equal(__xar_case_k, sym("ldsetal-w")) or al_equal(__xar_case_k, sym("ldclral-x")) or al_equal(__xar_case_k, sym("ldclral-w")):
        return [
            op,
            xa_be_a64_rcs_r(nth(1, ins), remap_m),
            xa_be_a64_rcs_r(nth(2, ins), remap_m),
            xa_be_a64_rcs_r(nth(3, ins), remap_m)
        ]
    elif al_equal(__xar_case_k, sym("add-r-lsl")) or al_equal(__xar_case_k, sym("add-r-lsr")) or al_equal(__xar_case_k, sym("add-r-asr")) or al_equal(__xar_case_k, sym("sub-r-lsl")) or al_equal(__xar_case_k, sym("sub-r-lsr")) or al_equal(__xar_case_k, sym("sub-r-asr")) or al_equal(__xar_case_k, sym("and-r-lsl")) or al_equal(__xar_case_k, sym("and-r-lsr")) or al_equal(__xar_case_k, sym("and-r-asr")) or al_equal(__xar_case_k, sym("orr-r-lsl")) or al_equal(__xar_case_k, sym("orr-r-lsr")) or al_equal(__xar_case_k, sym("orr-r-asr")) or al_equal(__xar_case_k, sym("eor-r-lsl")) or al_equal(__xar_case_k, sym("eor-r-lsr")) or al_equal(__xar_case_k, sym("eor-r-asr")) or al_equal(__xar_case_k, sym("csel")) or al_equal(__xar_case_k, sym("csinc")) or al_equal(__xar_case_k, sym("csinv")) or al_equal(__xar_case_k, sym("csneg")) or al_equal(__xar_case_k, sym("ldr-rx")) or al_equal(__xar_case_k, sym("ldr-rw")) or al_equal(__xar_case_k, sym("ldrsw-rx")) or al_equal(__xar_case_k, sym("ldr-rh")) or al_equal(__xar_case_k, sym("ldrsh-rx")) or al_equal(__xar_case_k, sym("ldr-rb")) or al_equal(__xar_case_k, sym("ldrsb-rx")) or al_equal(__xar_case_k, sym("str-rx")) or al_equal(__xar_case_k, sym("str-rw")) or al_equal(__xar_case_k, sym("str-rh")) or al_equal(__xar_case_k, sym("str-rb")) or al_equal(__xar_case_k, sym("stp-pre")) or al_equal(__xar_case_k, sym("ldp-post")) or al_equal(__xar_case_k, sym("stp-off")) or al_equal(__xar_case_k, sym("ldp-off")):
        return [
            op,
            xa_be_a64_rcs_r(nth(1, ins), remap_m),
            xa_be_a64_rcs_r(nth(2, ins), remap_m),
            xa_be_a64_rcs_r(nth(3, ins), remap_m),
            nth(4, ins)
        ]
    elif al_equal(__xar_case_k, sym("ldr-rd")) or al_equal(__xar_case_k, sym("ldr-rs")) or al_equal(__xar_case_k, sym("ldr-rq")) or al_equal(__xar_case_k, sym("str-rd")) or al_equal(__xar_case_k, sym("str-rs")) or al_equal(__xar_case_k, sym("str-rq")):
        return [
            op,
            nth(1, ins),
            xa_be_a64_rcs_r(nth(2, ins), remap_m),
            xa_be_a64_rcs_r(nth(3, ins), remap_m),
            nth(4, ins)
        ]
    elif al_equal(__xar_case_k, sym("stp-d-off")) or al_equal(__xar_case_k, sym("ldp-d-off")) or al_equal(__xar_case_k, sym("stp-q-off")) or al_equal(__xar_case_k, sym("ldp-q-off")):
        return [op, nth(1, ins), nth(2, ins), xa_be_a64_rcs_r(nth(3, ins), remap_m), nth(4, ins)]
    elif al_equal(__xar_case_k, sym("v-dup-gpr")):
        return [sym("v-dup-gpr"), nth(1, ins), nth(2, ins), xa_be_a64_rcs_r(nth(3, ins), remap_m)]
    elif al_equal(__xar_case_k, sym("madd")) or al_equal(__xar_case_k, sym("msub")):
        return [
            op,
            xa_be_a64_rcs_r(nth(1, ins), remap_m),
            xa_be_a64_rcs_r(nth(2, ins), remap_m),
            xa_be_a64_rcs_r(nth(3, ins), remap_m),
            xa_be_a64_rcs_r(nth(4, ins), remap_m)
        ]
    else:
        return ins

# Rewrite IR applying `remap-m`, dropping saves/restores in `drop-off-m`, and splitting mixed `stp-off`/`ldp-off` pairs.
def xa_be_a64_rcs_rewrite(xs, remap_m, drop_off_m, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        op = head(ins)
        if ((al_eq(op, sym("stur-x")) or al_eq(op, sym("ldur-x"))) and
            al_equal(nth(2, ins), 29) and
            (nth(3, ins) in drop_off_m)):
            return xa_be_a64_rcs_rewrite(tail(xs), remap_m, drop_off_m, acc)
        elif ((al_eq(op, sym("stp-off")) or al_eq(op, sym("ldp-off"))) and al_equal(nth(3, ins), 29)):
            o1 = al_wrap((nth(4, ins) * 8))
            o2 = al_wrap((o1 + 8))
            h1 = al_bool((o1 in drop_off_m))
            h2 = al_bool((o2 in drop_off_m))
            sop = (sym("stur-x") if al_eq(op, sym("stp-off")) else sym("ldur-x"))
            if (al_truthy(h1) and al_truthy(h2)):
                return xa_be_a64_rcs_rewrite(tail(xs), remap_m, drop_off_m, acc)
            elif al_truthy(h1):
                return xa_be_a64_rcs_rewrite(tail(xs), remap_m, drop_off_m, cons(xa_be_a64_rcs_subst_ins([sop, nth(2, ins), 29, o2], remap_m), acc))
            elif al_truthy(h2):
                return xa_be_a64_rcs_rewrite(tail(xs), remap_m, drop_off_m, cons(xa_be_a64_rcs_subst_ins([sop, nth(1, ins), 29, o1], remap_m), acc))
            else:
                return xa_be_a64_rcs_rewrite(tail(xs), remap_m, drop_off_m, cons(xa_be_a64_rcs_subst_ins(ins, remap_m), acc))
        else:
            rw = xa_be_a64_rcs_subst_ins(ins, remap_m)
            return xa_be_a64_rcs_rewrite(tail(xs), remap_m, drop_off_m, (acc if al_eq(rw, sym("drop")) else cons(rw, acc)))

# Return true if `ins` touches `x29`, `x30`, or `sp` (31 in a stack-pointer slot, allowing `xzr` in value slots).
def xa_be_a64_rcs_uses_fp_sp_lr_p(ins):
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("lbl")) or al_equal(__xar_case_k, sym("b")) or al_equal(__xar_case_k, sym("b-far")) or al_equal(__xar_case_k, sym("bcond")) or al_equal(__xar_case_k, sym("bcond-far")) or al_equal(__xar_case_k, sym("bl")) or al_equal(__xar_case_k, sym("ret")) or al_equal(__xar_case_k, sym("nop")) or al_equal(__xar_case_k, sym("brk")) or al_equal(__xar_case_k, sym("dmb-oshld")) or al_equal(__xar_case_k, sym("dmb-osh")) or al_equal(__xar_case_k, sym("dmb-ishld")) or al_equal(__xar_case_k, sym("dmb-ish")) or al_equal(__xar_case_k, sym("dsb-ish")) or al_equal(__xar_case_k, sym("dsb-sy")) or al_equal(__xar_case_k, sym("isb")) or al_equal(__xar_case_k, sym("yield")) or al_equal(__xar_case_k, sym("clrex")) or al_equal(__xar_case_k, sym("fadd-d")) or al_equal(__xar_case_k, sym("fsub-d")) or al_equal(__xar_case_k, sym("fmul-d")) or al_equal(__xar_case_k, sym("fdiv-d")) or al_equal(__xar_case_k, sym("fsqrt-d")) or al_equal(__xar_case_k, sym("frintm-d")) or al_equal(__xar_case_k, sym("frintp-d")) or al_equal(__xar_case_k, sym("frintz-d")) or al_equal(__xar_case_k, sym("fmadd-d")) or al_equal(__xar_case_k, sym("fmsub-d")) or al_equal(__xar_case_k, sym("fcmp-d")) or al_equal(__xar_case_k, sym("fcsel-d")) or al_equal(__xar_case_k, sym("fmov-dd")) or al_equal(__xar_case_k, sym("fadd-s")) or al_equal(__xar_case_k, sym("fsub-s")) or al_equal(__xar_case_k, sym("fmul-s")) or al_equal(__xar_case_k, sym("fdiv-s")) or al_equal(__xar_case_k, sym("fsqrt-s")) or al_equal(__xar_case_k, sym("fmadd-s")) or al_equal(__xar_case_k, sym("fmsub-s")) or al_equal(__xar_case_k, sym("fcmp-s")) or al_equal(__xar_case_k, sym("fmov-ss")) or al_equal(__xar_case_k, sym("fcvt-ds")) or al_equal(__xar_case_k, sym("fcvt-sd")) or al_equal(__xar_case_k, sym("fcvt-sh")) or al_equal(__xar_case_k, sym("fcvt-hs")) or al_equal(__xar_case_k, sym("v-fcvtl-h")) or al_equal(__xar_case_k, sym("v-fcvtl2-h")) or al_equal(__xar_case_k, sym("v-fcvtn-h")) or al_equal(__xar_case_k, sym("v-fcvtn2-h")) or al_equal(__xar_case_k, sym("cnt-8b")) or al_equal(__xar_case_k, sym("addv-8b")) or al_equal(__xar_case_k, sym("v-mov")) or al_equal(__xar_case_k, sym("v-fcvtl")) or al_equal(__xar_case_k, sym("v-fcvtl2")) or al_equal(__xar_case_k, sym("v-sxtl")) or al_equal(__xar_case_k, sym("v-addp-d")) or al_equal(__xar_case_k, sym("v-faddp-d")) or al_equal(__xar_case_k, sym("v-dup-s")) or al_equal(__xar_case_k, sym("v-dup-d")) or al_equal(__xar_case_k, sym("v-movi0")) or al_equal(__xar_case_k, sym("fmov-di")) or al_equal(__xar_case_k, sym("v-add")) or al_equal(__xar_case_k, sym("v-sub")) or al_equal(__xar_case_k, sym("v-mul")) or al_equal(__xar_case_k, sym("v-mla")) or al_equal(__xar_case_k, sym("v-smin")) or al_equal(__xar_case_k, sym("v-smax")) or al_equal(__xar_case_k, sym("v-cmeq")) or al_equal(__xar_case_k, sym("v-cmgt")) or al_equal(__xar_case_k, sym("v-fadd")) or al_equal(__xar_case_k, sym("v-fsub")) or al_equal(__xar_case_k, sym("v-fmul")) or al_equal(__xar_case_k, sym("v-fdiv")) or al_equal(__xar_case_k, sym("v-fsqrt")) or al_equal(__xar_case_k, sym("v-fmla")) or al_equal(__xar_case_k, sym("v-fmls")) or al_equal(__xar_case_k, sym("v-fcmeq")) or al_equal(__xar_case_k, sym("v-fcmgt")) or al_equal(__xar_case_k, sym("v-orr")) or al_equal(__xar_case_k, sym("v-and")) or al_equal(__xar_case_k, sym("v-eor")) or al_equal(__xar_case_k, sym("v-bsl")) or al_equal(__xar_case_k, sym("v-rev32")) or al_equal(__xar_case_k, sym("v-sha1c")) or al_equal(__xar_case_k, sym("v-sha1p")) or al_equal(__xar_case_k, sym("v-sha1m")) or al_equal(__xar_case_k, sym("v-sha1su0")) or al_equal(__xar_case_k, sym("v-sha1h")) or al_equal(__xar_case_k, sym("v-sha1su1")) or al_equal(__xar_case_k, sym("v-sha256h")) or al_equal(__xar_case_k, sym("v-sha256h2")) or al_equal(__xar_case_k, sym("v-sha256su0")) or al_equal(__xar_case_k, sym("v-sha256su1")) or al_equal(__xar_case_k, sym("v-smull-h8")) or al_equal(__xar_case_k, sym("v-smull2-h8")) or al_equal(__xar_case_k, sym("v-smull-s4")) or al_equal(__xar_case_k, sym("v-smull2-s4")) or al_equal(__xar_case_k, sym("v-addp-s4")) or al_equal(__xar_case_k, sym("v-saddlp-s4")) or al_equal(__xar_case_k, sym("v-sdot-s4")) or al_equal(__xar_case_k, sym("v-ushr")) or al_equal(__xar_case_k, sym("v-usra")) or al_equal(__xar_case_k, sym("v-addv")) or al_equal(__xar_case_k, sym("v-sminv")) or al_equal(__xar_case_k, sym("v-smaxv")) or al_equal(__xar_case_k, sym("v-dup-elt")):
        return None
    elif al_equal(__xar_case_k, sym("mov-rr")) or al_equal(__xar_case_k, sym("add-i")) or al_equal(__xar_case_k, sym("sub-i")) or al_equal(__xar_case_k, sym("add-i12")) or al_equal(__xar_case_k, sym("sub-i12")) or al_equal(__xar_case_k, sym("adds-i")) or al_equal(__xar_case_k, sym("subs-i")) or al_equal(__xar_case_k, sym("adds-i12")) or al_equal(__xar_case_k, sym("subs-i12")):
        return (al_bool((nth(1, ins) >= 29)) or al_bool((nth(2, ins) >= 29)))
    elif al_equal(__xar_case_k, sym("add-ext")) or al_equal(__xar_case_k, sym("sub-ext")):
        return (
            al_bool((nth(1, ins) >= 29)) or
            (
                al_bool((nth(2, ins) >= 29)) or
                (al_bool(al_num_eq(nth(3, ins), 29)) or al_bool(al_num_eq(nth(3, ins), 30)))
            )
        )
    elif al_equal(__xar_case_k, sym("cmp-sp")) or al_equal(__xar_case_k, sym("stp-pre")) or al_equal(__xar_case_k, sym("ldp-post")):
        return True
    elif al_equal(__xar_case_k, sym("ldr-x")) or al_equal(__xar_case_k, sym("ldur-x")) or al_equal(__xar_case_k, sym("ldr-w")) or al_equal(__xar_case_k, sym("ldur-w")) or al_equal(__xar_case_k, sym("ldrsw-x")) or al_equal(__xar_case_k, sym("ldursw-x")) or al_equal(__xar_case_k, sym("ldr-h")) or al_equal(__xar_case_k, sym("ldur-h")) or al_equal(__xar_case_k, sym("ldrsh-x")) or al_equal(__xar_case_k, sym("ldursh-x")) or al_equal(__xar_case_k, sym("ldr-b")) or al_equal(__xar_case_k, sym("ldur-b")) or al_equal(__xar_case_k, sym("ldrsb-x")) or al_equal(__xar_case_k, sym("ldursb-x")) or al_equal(__xar_case_k, sym("str-x")) or al_equal(__xar_case_k, sym("stur-x")) or al_equal(__xar_case_k, sym("str-w")) or al_equal(__xar_case_k, sym("stur-w")) or al_equal(__xar_case_k, sym("str-h")) or al_equal(__xar_case_k, sym("stur-h")) or al_equal(__xar_case_k, sym("str-b")) or al_equal(__xar_case_k, sym("stur-b")) or al_equal(__xar_case_k, sym("ldar-x")) or al_equal(__xar_case_k, sym("stlr-x")) or al_equal(__xar_case_k, sym("ldar-w")) or al_equal(__xar_case_k, sym("stlr-w")) or al_equal(__xar_case_k, sym("ldar-h")) or al_equal(__xar_case_k, sym("stlr-h")) or al_equal(__xar_case_k, sym("ldar-b")) or al_equal(__xar_case_k, sym("stlr-b")) or al_equal(__xar_case_k, sym("ldaxr-x")) or al_equal(__xar_case_k, sym("ldaxr-w")) or al_equal(__xar_case_k, sym("ldaxr-h")) or al_equal(__xar_case_k, sym("ldaxr-b")):
        return (
            al_bool(al_num_eq(nth(1, ins), 29)) or
            (al_bool(al_num_eq(nth(1, ins), 30)) or al_bool((nth(2, ins) >= 29)))
        )
    elif al_equal(__xar_case_k, sym("ldr-d")) or al_equal(__xar_case_k, sym("ldur-d")) or al_equal(__xar_case_k, sym("ldr-s")) or al_equal(__xar_case_k, sym("ldur-s")) or al_equal(__xar_case_k, sym("ldr-q")) or al_equal(__xar_case_k, sym("ldur-q")) or al_equal(__xar_case_k, sym("str-d")) or al_equal(__xar_case_k, sym("stur-d")) or al_equal(__xar_case_k, sym("str-s")) or al_equal(__xar_case_k, sym("stur-s")) or al_equal(__xar_case_k, sym("str-q")) or al_equal(__xar_case_k, sym("stur-q")):
        return al_bool((nth(2, ins) >= 29))
    elif al_equal(__xar_case_k, sym("ldr-rx")) or al_equal(__xar_case_k, sym("ldr-rw")) or al_equal(__xar_case_k, sym("ldrsw-rx")) or al_equal(__xar_case_k, sym("ldr-rh")) or al_equal(__xar_case_k, sym("ldrsh-rx")) or al_equal(__xar_case_k, sym("ldr-rb")) or al_equal(__xar_case_k, sym("ldrsb-rx")) or al_equal(__xar_case_k, sym("str-rx")) or al_equal(__xar_case_k, sym("str-rw")) or al_equal(__xar_case_k, sym("str-rh")) or al_equal(__xar_case_k, sym("str-rb")):
        return (
            al_bool(al_num_eq(nth(1, ins), 29)) or
            (
                al_bool(al_num_eq(nth(1, ins), 30)) or
                (al_bool((nth(2, ins) >= 29)) or al_bool((nth(3, ins) >= 29)))
            )
        )
    elif al_equal(__xar_case_k, sym("ldr-rd")) or al_equal(__xar_case_k, sym("ldr-rs")) or al_equal(__xar_case_k, sym("ldr-rq")) or al_equal(__xar_case_k, sym("str-rd")) or al_equal(__xar_case_k, sym("str-rs")) or al_equal(__xar_case_k, sym("str-rq")):
        return (al_bool((nth(2, ins) >= 29)) or al_bool((nth(3, ins) >= 29)))
    elif al_equal(__xar_case_k, sym("stp-off")) or al_equal(__xar_case_k, sym("ldp-off")) or al_equal(__xar_case_k, sym("casal-x")) or al_equal(__xar_case_k, sym("casal-w")) or al_equal(__xar_case_k, sym("casal-h")) or al_equal(__xar_case_k, sym("casal-b")) or al_equal(__xar_case_k, sym("ldaddal-x")) or al_equal(__xar_case_k, sym("ldaddal-w")) or al_equal(__xar_case_k, sym("ldaddal-h")) or al_equal(__xar_case_k, sym("ldaddal-b")) or al_equal(__xar_case_k, sym("swpal-x")) or al_equal(__xar_case_k, sym("swpal-w")) or al_equal(__xar_case_k, sym("swpal-h")) or al_equal(__xar_case_k, sym("swpal-b")) or al_equal(__xar_case_k, sym("ldsetal-x")) or al_equal(__xar_case_k, sym("ldsetal-w")) or al_equal(__xar_case_k, sym("ldclral-x")) or al_equal(__xar_case_k, sym("ldclral-w")):
        return (
            al_bool(al_num_eq(nth(1, ins), 29)) or
            (
                al_bool(al_num_eq(nth(1, ins), 30)) or
                (
                    al_bool(al_num_eq(nth(2, ins), 29)) or
                    (al_bool(al_num_eq(nth(2, ins), 30)) or al_bool((nth(3, ins) >= 29)))
                )
            )
        )
    elif al_equal(__xar_case_k, sym("stp-d-off")) or al_equal(__xar_case_k, sym("ldp-d-off")) or al_equal(__xar_case_k, sym("stp-q-off")) or al_equal(__xar_case_k, sym("ldp-q-off")):
        return al_bool((nth(3, ins) >= 29))
    elif al_equal(__xar_case_k, sym("movz")) or al_equal(__xar_case_k, sym("movk")) or al_equal(__xar_case_k, sym("movn")) or al_equal(__xar_case_k, sym("adr-lbl")) or al_equal(__xar_case_k, sym("adr-lbl-add")) or al_equal(__xar_case_k, sym("adr-ldr-x")) or al_equal(__xar_case_k, sym("cset")) or al_equal(__xar_case_k, sym("cbz")) or al_equal(__xar_case_k, sym("cbnz")) or al_equal(__xar_case_k, sym("cbz-far")) or al_equal(__xar_case_k, sym("cbnz-far")) or al_equal(__xar_case_k, sym("tbz")) or al_equal(__xar_case_k, sym("tbnz")) or al_equal(__xar_case_k, sym("tbz-far")) or al_equal(__xar_case_k, sym("tbnz-far")) or al_equal(__xar_case_k, sym("cmp-i")) or al_equal(__xar_case_k, sym("cmn-i")) or al_equal(__xar_case_k, sym("cmp-i12")) or al_equal(__xar_case_k, sym("cmn-i12")) or al_equal(__xar_case_k, sym("ccmp-i")) or al_equal(__xar_case_k, sym("tst-bm")) or al_equal(__xar_case_k, sym("tst-bm0")) or al_equal(__xar_case_k, sym("br")) or al_equal(__xar_case_k, sym("fmov-xd")) or al_equal(__xar_case_k, sym("fmov-xs")) or al_equal(__xar_case_k, sym("fcvtzs-xd")) or al_equal(__xar_case_k, sym("v-umov-b")) or al_equal(__xar_case_k, sym("v-umov-h")) or al_equal(__xar_case_k, sym("v-umov-s")) or al_equal(__xar_case_k, sym("v-umov-d")) or al_equal(__xar_case_k, sym("v-smov-b")) or al_equal(__xar_case_k, sym("v-smov-h")) or al_equal(__xar_case_k, sym("v-smov-s")):
        return (al_bool(al_num_eq(nth(1, ins), 29)) or al_bool(al_num_eq(nth(1, ins), 30)))
    elif al_equal(__xar_case_k, sym("blr")):
        return True
    elif al_equal(__xar_case_k, sym("mvn-r")) or al_equal(__xar_case_k, sym("neg-r")) or al_equal(__xar_case_k, sym("clz")) or al_equal(__xar_case_k, sym("rbit")) or al_equal(__xar_case_k, sym("rev")) or al_equal(__xar_case_k, sym("rev32")) or al_equal(__xar_case_k, sym("ror-i32")) or al_equal(__xar_case_k, sym("ror-i64")) or al_equal(__xar_case_k, sym("and-bm")) or al_equal(__xar_case_k, sym("and-bm0")) or al_equal(__xar_case_k, sym("orr-bm")) or al_equal(__xar_case_k, sym("orr-bm0")) or al_equal(__xar_case_k, sym("eor-bm")) or al_equal(__xar_case_k, sym("eor-bm0")) or al_equal(__xar_case_k, sym("ubfm")) or al_equal(__xar_case_k, sym("sbfm")) or al_equal(__xar_case_k, sym("cmp-r")) or al_equal(__xar_case_k, sym("cmp-r-asr63")) or al_equal(__xar_case_k, sym("cmp-r-lsl")) or al_equal(__xar_case_k, sym("cmp-r-lsr")) or al_equal(__xar_case_k, sym("cmp-r-asr")) or al_equal(__xar_case_k, sym("tst-r")) or al_equal(__xar_case_k, sym("tst-r-lsl")) or al_equal(__xar_case_k, sym("tst-r-lsr")) or al_equal(__xar_case_k, sym("tst-r-asr")) or al_equal(__xar_case_k, sym("adr-str-x")):
        return (
            al_bool(al_num_eq(nth(1, ins), 29)) or
            (
                al_bool(al_num_eq(nth(1, ins), 30)) or
                (al_bool(al_num_eq(nth(2, ins), 29)) or al_bool(al_num_eq(nth(2, ins), 30)))
            )
        )
    elif al_equal(__xar_case_k, sym("fmov-dx")) or al_equal(__xar_case_k, sym("fmov-sx")) or al_equal(__xar_case_k, sym("scvtf-dx")):
        return (al_bool(al_num_eq(nth(2, ins), 29)) or al_bool(al_num_eq(nth(2, ins), 30)))
    elif al_equal(__xar_case_k, sym("v-dup-gpr")):
        return (al_bool(al_num_eq(nth(3, ins), 29)) or al_bool(al_num_eq(nth(3, ins), 30)))
    elif al_equal(__xar_case_k, sym("add-r")) or al_equal(__xar_case_k, sym("sub-r")) or al_equal(__xar_case_k, sym("adds-r")) or al_equal(__xar_case_k, sym("subs-r")) or al_equal(__xar_case_k, sym("add-r-lsl")) or al_equal(__xar_case_k, sym("add-r-lsr")) or al_equal(__xar_case_k, sym("add-r-asr")) or al_equal(__xar_case_k, sym("sub-r-lsl")) or al_equal(__xar_case_k, sym("sub-r-lsr")) or al_equal(__xar_case_k, sym("sub-r-asr")) or al_equal(__xar_case_k, sym("and-r")) or al_equal(__xar_case_k, sym("bic-r")) or al_equal(__xar_case_k, sym("orr-r")) or al_equal(__xar_case_k, sym("eor-r")) or al_equal(__xar_case_k, sym("orn-r")) or al_equal(__xar_case_k, sym("and-r-lsl")) or al_equal(__xar_case_k, sym("and-r-lsr")) or al_equal(__xar_case_k, sym("and-r-asr")) or al_equal(__xar_case_k, sym("orr-r-lsl")) or al_equal(__xar_case_k, sym("orr-r-lsr")) or al_equal(__xar_case_k, sym("orr-r-asr")) or al_equal(__xar_case_k, sym("eor-r-lsl")) or al_equal(__xar_case_k, sym("eor-r-lsr")) or al_equal(__xar_case_k, sym("eor-r-asr")) or al_equal(__xar_case_k, sym("mul")) or al_equal(__xar_case_k, sym("smulh")) or al_equal(__xar_case_k, sym("umulh")) or al_equal(__xar_case_k, sym("sdiv")) or al_equal(__xar_case_k, sym("udiv")) or al_equal(__xar_case_k, sym("udiv32")) or al_equal(__xar_case_k, sym("lslv")) or al_equal(__xar_case_k, sym("lsrv")) or al_equal(__xar_case_k, sym("asrv")) or al_equal(__xar_case_k, sym("rorv")) or al_equal(__xar_case_k, sym("rorv32")) or al_equal(__xar_case_k, sym("csel")) or al_equal(__xar_case_k, sym("csinc")) or al_equal(__xar_case_k, sym("csinv")) or al_equal(__xar_case_k, sym("csneg")) or al_equal(__xar_case_k, sym("stlxr-x")) or al_equal(__xar_case_k, sym("stlxr-w")) or al_equal(__xar_case_k, sym("stlxr-h")) or al_equal(__xar_case_k, sym("stlxr-b")):
        return (
            al_bool(al_num_eq(nth(1, ins), 29)) or
            (
                al_bool(al_num_eq(nth(1, ins), 30)) or
                (
                    al_bool(al_num_eq(nth(2, ins), 29)) or
                    (
                        al_bool(al_num_eq(nth(2, ins), 30)) or
                        (al_bool(al_num_eq(nth(3, ins), 29)) or al_bool(al_num_eq(nth(3, ins), 30)))
                    )
                )
            )
        )
    elif al_equal(__xar_case_k, sym("madd")) or al_equal(__xar_case_k, sym("msub")):
        return (
            al_bool(al_num_eq(nth(1, ins), 29)) or
            (
                al_bool(al_num_eq(nth(1, ins), 30)) or
                (
                    al_bool(al_num_eq(nth(2, ins), 29)) or
                    (
                        al_bool(al_num_eq(nth(2, ins), 30)) or
                        (
                            al_bool(al_num_eq(nth(3, ins), 29)) or
                            (
                                al_bool(al_num_eq(nth(3, ins), 30)) or
                                (al_bool(al_num_eq(nth(4, ins), 29)) or al_bool(al_num_eq(nth(4, ins), 30)))
                            )
                        )
                    )
                )
            )
        )
    else:
        return True

# Advance past optional canonical `sub sp` instructions `(sub-i|sub-i12 31 31 _)` right after `(mov-rr 29 31)`.
def xa_be_a64_rcs_skip_subsp(xs):
    if (pairp(xs) and
        al_eq(head(head(xs)), sym("sub-i12")) and
        al_equal(nth(1, head(xs)), 31) and
        al_equal(nth(2, head(xs)), 31)):
        r1 = tail(xs)
        if (pairp(r1) and
            al_eq(head(head(r1)), sym("sub-i")) and
            al_equal(nth(1, head(r1)), 31) and
            al_equal(nth(2, head(r1)), 31)):
            return tail(r1)
        else:
            return r1
    elif (pairp(xs) and
        al_eq(head(head(xs)), sym("sub-i")) and
        al_equal(nth(1, head(xs)), 31) and
        al_equal(nth(2, head(xs)), 31)):
        return tail(xs)
    else:
        return xs

# Check whether an uncounted leaf IR list uses `x29`/`x30`/`sp` ONLY in canonical prologue/epilogue and entry stack guard.
def xa_be_a64_rcs_can_strip_frame_p(xs, seen_pro):
    if (xs is None):
        return seen_pro
    else:
        ins = head(xs)
        if ((not al_truthy(seen_pro)) and al_truthy(xa_be_a64_tier2_in_p(xs))):
            return None
        elif al_equal(ins, [sym("cmp-sp"), 31, 16]):
            return xa_be_a64_rcs_can_strip_frame_p(tail(xs), seen_pro)
        elif ((not al_truthy(seen_pro)) and
            al_equal(ins, [sym("stp-pre"), 29, 30, 31, -2]) and
            pairp(tail(xs)) and
            al_equal(nth(1, xs), [sym("mov-rr"), 29, 31])):
            after_sp = xa_be_a64_rcs_skip_subsp(tail(tail(xs)))
            if (pairp(after_sp) and al_equal(head(after_sp), [sym("stur-x"), 31, 29, -8])):
                return xa_be_a64_rcs_can_strip_frame_p(tail(after_sp), True)
            else:
                return None
        elif (al_truthy(seen_pro) and
            al_equal(ins, [sym("mov-rr"), 31, 29]) and
            pairp(tail(xs)) and
            al_equal(nth(1, xs), [sym("ldp-post"), 29, 30, 31, 2])):
            return xa_be_a64_rcs_can_strip_frame_p(tail(tail(xs)), True)
        elif al_eq(head(ins), sym("bl")):
            if (al_truthy(xa_be_a64_peep_noreturn_trap_p(nth(1, ins))) and
                pairp(tail(xs)) and
                al_eq(head(head(tail(xs))), sym("brk"))):
                return xa_be_a64_rcs_can_strip_frame_p(tail(xs), seen_pro)
            else:
                return None
        elif al_truthy(xa_be_a64_rcs_uses_fp_sp_lr_p(ins)):
            return None
        else:
            return xa_be_a64_rcs_can_strip_frame_p(tail(xs), seen_pro)

# Strip canonical uncounted prologue/epilogues, adding minimal `(stp-pre 29 30 31 -2) (mov-rr 29 31)` before any cold trap `bl`.
def xa_be_a64_rcs_strip_frame(xs, seen_pro, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        if ((not al_truthy(seen_pro)) and
            al_equal(ins, [sym("stp-pre"), 29, 30, 31, -2]) and
            pairp(tail(xs)) and
            al_equal(nth(1, xs), [sym("mov-rr"), 29, 31])):
            after_sp = xa_be_a64_rcs_skip_subsp(tail(tail(xs)))
            return xa_be_a64_rcs_strip_frame(tail(after_sp), True, acc)
        elif (al_truthy(seen_pro) and
            al_equal(ins, [sym("mov-rr"), 31, 29]) and
            pairp(tail(xs)) and
            al_equal(nth(1, xs), [sym("ldp-post"), 29, 30, 31, 2])):
            return xa_be_a64_rcs_strip_frame(tail(tail(xs)), True, acc)
        elif al_eq(head(ins), sym("bl")):
            return xa_be_a64_rcs_strip_frame(tail(xs), seen_pro, cons(ins, cons([sym("mov-rr"), 29, 31], cons([sym("stp-pre"), 29, 30, 31, -2], acc))))
        else:
            return xa_be_a64_rcs_strip_frame(tail(xs), seen_pro, cons(ins, acc))

# True when `lbl` is a known noreturn runtime error/trap target that never returns to clobber `[x28 + 512..]`.
# local
def xa_be_a64_tc_ovf_noreturn_p(lbl):
    return (
        stringp(lbl) and
        (
            al_bool((not al_equal(lbl, "rt_err_i64_msg"))) and
            (
                (al_bool((al_len(lbl) > 7)) and al_equal(al_sub(lbl, 0, 7), "rt_err_")) or
                (
                    al_equal(lbl, "rt_prim_oob") or
                    (
                        al_equal(lbl, "rt_prim_oob_val") or
                        (
                            al_equal(lbl, "rt_div_zero") or
                            (
                                al_equal(lbl, "rt_fx_ovf") or
                                (
                                    al_equal(lbl, "rt_sb_cap_err") or
                                    (
                                        al_equal(lbl, "rt_sb_stack_err") or
                                        (
                                            al_equal(lbl, "rt_sandbox_fuel_err") or
                                            (al_equal(lbl, "rt_gc_oom") or (al_equal(lbl, "rt_fatal_str") or al_equal(lbl, "rt_b_error")))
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

# True when `ins` touches `x28` (reg 28) outside safe `[x28 + off]` loads, `[x28 + off<512]` stores, or noreturn `bl`.
# local
def xa_be_a64_tc_ovf_bad_x28_p(op, ins):
    if al_eq(op, sym("bl")):
        return None
    elif al_eq(op, sym("ldr-x")):
        return al_equal(nth(1, ins), 28)
    elif al_eq(op, sym("str-x")):
        return (al_equal(nth(1, ins), 28) or (al_equal(nth(2, ins), 28) and al_bool((nth(3, ins) >= 512))))
    else:
        ud = xa_be_a64_peep_live_ud(ins, 469766143, 469762049, None)
        u = (ud & 536870911)
        d = (ud >> 29)
        return (al_bool((not al_num_eq((u & 268435456), 0))) or al_bool((not al_num_eq((d & 268435456), 0))))

# Build local CFG adjacency map `lbl -> succ-lbls` for AArch64 IR acyclicity checking.
# local
def xa_be_a64_tc_ovf_cfg_build(xs, cur_lbl, defs, succs_m):
    if (xs is None):
        return succs_m
    else:
        ins = head(xs)
        op = head(ins)
        r1 = tail(xs)
        __xar_case_k = op
        if al_equal(__xar_case_k, sym("lbl")):
            nlbl = nth(1, ins)
            sm1 = (succs_m if (cur_lbl is None) else map_put(succs_m, cur_lbl, cons(nlbl, succs_m.get(cur_lbl))))
            return xa_be_a64_tc_ovf_cfg_build(r1, nlbl, defs, sm1)
        elif al_equal(__xar_case_k, sym("b")) or al_equal(__xar_case_k, sym("b-far")):
            tgt = nth(1, ins)
            sm1 = (
                map_put(succs_m, cur_lbl, cons(tgt, succs_m.get(cur_lbl)))
                if ((not (cur_lbl is None)) and (tgt in defs))
                else succs_m
            )
            return xa_be_a64_tc_ovf_cfg_build(r1, None, defs, sm1)
        elif al_equal(__xar_case_k, sym("bcond")) or al_equal(__xar_case_k, sym("bcond-far")) or al_equal(__xar_case_k, sym("cbz")) or al_equal(__xar_case_k, sym("cbz-far")) or al_equal(__xar_case_k, sym("cbnz")) or al_equal(__xar_case_k, sym("cbnz-far")) or al_equal(__xar_case_k, sym("tbz")) or al_equal(__xar_case_k, sym("tbz-far")) or al_equal(__xar_case_k, sym("tbnz")) or al_equal(__xar_case_k, sym("tbnz-far")):
            tgt = (
                nth(3, ins)
                if (al_eq(op, sym("tbz")) or
                    al_eq(op, sym("tbz-far")) or
                    al_eq(op, sym("tbnz")) or
                    al_eq(op, sym("tbnz-far")))
                else nth(2, ins)
            )
            sm1 = (
                map_put(succs_m, cur_lbl, cons(tgt, succs_m.get(cur_lbl)))
                if ((not (cur_lbl is None)) and (tgt in defs))
                else succs_m
            )
            return xa_be_a64_tc_ovf_cfg_build(r1, cur_lbl, defs, sm1)
        elif al_equal(__xar_case_k, sym("ret")) or al_equal(__xar_case_k, sym("brk")) or al_equal(__xar_case_k, sym("bl")):
            return xa_be_a64_tc_ovf_cfg_build(r1, None, defs, succs_m)
        else:
            return xa_be_a64_tc_ovf_cfg_build(r1, cur_lbl, defs, succs_m)

# Whole-function fail-closed safety scan for AArch64 acyclic call-free direct-TC overflow-arg reads.
# local
def xa_be_a64_tc_ovf_scan(xs, defs, ref_lbls, wr_cnt, bad_slot, has_ovf):
    if (xs is None):
        if al_truthy(has_ovf):
            return [defs, ref_lbls, wr_cnt, bad_slot]
        else:
            return None
    else:
        ins = head(xs)
        op = head(ins)
        r1 = tail(xs)
        if (al_eq(op, sym("blr")) or al_eq(op, sym("br")) or al_eq(op, sym("svc"))):
            return None
        elif (al_eq(op, sym("bl")) and (not al_truthy(xa_be_a64_tc_ovf_noreturn_p(nth(1, ins))))):
            return None
        elif al_truthy(xa_be_a64_tc_ovf_bad_x28_p(op, ins)):
            return None
        elif al_eq(op, sym("lbl")):
            return xa_be_a64_tc_ovf_scan(r1, map_put(defs, nth(1, ins), True), ref_lbls, wr_cnt, bad_slot, has_ovf)
        elif (al_eq(op, sym("b")) or al_eq(op, sym("b-far"))):
            tgt = nth(1, ins)
            if ((not stringp(tgt)) or
                al_truthy(xa_be_a64_tc_ovf_noreturn_p(tgt)) or
                ((al_len(tgt) > 0) and al_equal(al_sub(tgt, 0, 1), "."))):
                return xa_be_a64_tc_ovf_scan(r1, defs, map_put(ref_lbls, tgt, True), wr_cnt, bad_slot, has_ovf)
            else:
                return None
        elif (al_eq(op, sym("bcond")) or
            al_eq(op, sym("bcond-far")) or
            al_eq(op, sym("cbz")) or
            al_eq(op, sym("cbz-far")) or
            al_eq(op, sym("cbnz")) or
            al_eq(op, sym("cbnz-far")) or
            al_eq(op, sym("tbz")) or
            al_eq(op, sym("tbz-far")) or
            al_eq(op, sym("tbnz")) or
            al_eq(op, sym("tbnz-far"))):
            tgt = (
                nth(3, ins)
                if (al_eq(op, sym("tbz")) or
                    al_eq(op, sym("tbz-far")) or
                    al_eq(op, sym("tbnz")) or
                    al_eq(op, sym("tbnz-far")))
                else nth(2, ins)
            )
            return xa_be_a64_tc_ovf_scan(r1, defs, map_put(ref_lbls, tgt, True), wr_cnt, bad_slot, has_ovf)
        elif (al_eq(op, sym("ldr-x")) and al_equal(nth(2, ins), 28) and (nth(3, ins) >= 512)):
            return xa_be_a64_tc_ovf_scan(r1, defs, ref_lbls, wr_cnt, bad_slot, True)
        elif (al_equal(ins, [sym("stp-pre"), 29, 30, 31, -2]) or
            al_equal(ins, [sym("mov-rr"), 29, 31]) or
            al_equal(ins, [sym("mov-rr"), 31, 29]) or
            al_equal(ins, [sym("ldp-post"), 29, 30, 31, 2]) or
            al_equal(ins, [sym("cmp-sp"), 31, 16]) or
            ((al_eq(op, sym("sub-i")) or al_eq(op, sym("sub-i12"))) and
                al_equal(nth(1, ins), 31) and
                al_equal(nth(2, ins), 31))):
            return xa_be_a64_tc_ovf_scan(r1, defs, ref_lbls, wr_cnt, bad_slot, has_ovf)
        elif ((al_eq(op, sym("stp-off")) or al_eq(op, sym("ldp-off"))) and
            al_equal(nth(3, ins), 29) and
            (nth(4, ins) < 0)):
            d0 = al_wrap((nth(4, ins) * 8))
            bs1 = map_put(map_put(bad_slot, d0, True), al_wrap((d0 + 8)), True)
            return xa_be_a64_tc_ovf_scan(r1, defs, ref_lbls, wr_cnt, bs1, has_ovf)
        elif (al_eq(op, sym("stur-x")) and al_equal(nth(2, ins), 29) and (nth(3, ins) < 0)):
            disp = nth(3, ins)
            if (al_equal(nth(1, ins), 29) or (not al_num_eq((disp & 7), 0))):
                return None
            else:
                prev = wr_cnt.get(disp)
                return xa_be_a64_tc_ovf_scan(r1, defs, ref_lbls, map_put(wr_cnt, disp, (1 if (prev is None) else al_wrap((prev + 1)))), bad_slot, has_ovf)
        elif (al_eq(op, sym("ldur-x")) and al_equal(nth(2, ins), 29) and (nth(3, ins) < 0)):
            if (al_equal(nth(1, ins), 29) or (not al_num_eq((nth(3, ins) & 7), 0))):
                return None
            else:
                return xa_be_a64_tc_ovf_scan(r1, defs, ref_lbls, wr_cnt, bad_slot, has_ovf)
        elif (al_eq(op, sym("sub-i")) and
            al_equal(nth(2, ins), 29) and
            (nth(3, ins) > 256) and
            (nth(3, ins) <= 4095) and
            al_num_eq((nth(3, ins) & 7), 0) and
            (not al_equal(nth(1, ins), 29)) and
            pairp(r1)):
            areg = nth(1, ins)
            disp = al_wrap((0 - nth(3, ins)))
            nx = head(r1)
            nop = head(nx)
            if (al_eq(nop, sym("str-x")) and
                al_equal(areg, 17) and
                al_equal(nth(2, nx), 17) and
                al_equal(nth(3, nx), 0) and
                (not al_equal(nth(1, nx), 17)) and
                (not al_equal(nth(1, nx), 29)) and
                (not al_equal(nth(1, nx), 28))):
                prev = wr_cnt.get(disp)
                return xa_be_a64_tc_ovf_scan(tail(r1), defs, ref_lbls, map_put(wr_cnt, disp, (1 if (prev is None) else al_wrap((prev + 1)))), bad_slot, has_ovf)
            elif (al_eq(nop, sym("ldr-x")) and
                al_equal(nth(2, nx), areg) and
                al_equal(nth(3, nx), 0) and
                (al_equal(areg, 17) or al_equal(areg, nth(1, nx))) and
                (not al_equal(nth(1, nx), 29)) and
                (not al_equal(nth(1, nx), 28))):
                return xa_be_a64_tc_ovf_scan(tail(r1), defs, ref_lbls, wr_cnt, bad_slot, has_ovf)
            else:
                return None
        elif al_truthy(xa_be_a64_rcs_uses_fp_sp_lr_p(ins)):
            return None
        else:
            return xa_be_a64_tc_ovf_scan(r1, defs, ref_lbls, wr_cnt, bad_slot, has_ovf)

# Walk the straight-line entry dominator prefix to map single-write `[x29+disp]` overflow spill slots to `[x28+off]`.
# local
def xa_be_a64_tc_ovf_find_slots(xs, ref_lbls, wr_cnt, bad_slot, reg_m, slot_m):
    if (xs is None):
        return slot_m
    else:
        ins = head(xs)
        op = head(ins)
        r1 = tail(xs)
        if (al_eq(op, sym("b")) or
            al_eq(op, sym("b-far")) or
            al_eq(op, sym("bl")) or
            al_eq(op, sym("ret")) or
            al_eq(op, sym("brk"))):
            return slot_m
        elif (al_eq(op, sym("lbl")) and (nth(1, ins) in ref_lbls)):
            return slot_m
        elif (al_eq(op, sym("ldr-x")) and al_equal(nth(2, ins), 28) and (nth(3, ins) >= 512)):
            return xa_be_a64_tc_ovf_find_slots(r1, ref_lbls, wr_cnt, bad_slot, map_put(reg_m, nth(1, ins), nth(3, ins)), slot_m)
        elif (al_eq(op, sym("ldur-x")) and al_equal(nth(2, ins), 29) and (nth(3, ins) in slot_m)):
            return xa_be_a64_tc_ovf_find_slots(r1, ref_lbls, wr_cnt, bad_slot, map_put(reg_m, nth(1, ins), slot_m.get(nth(3, ins))), slot_m)
        elif al_eq(op, sym("mov-rr")):
            dst = nth(1, ins)
            src = nth(2, ins)
            rm1 = (map_put(reg_m, dst, reg_m.get(src)) if (src in reg_m) else map_del(reg_m, dst))
            return xa_be_a64_tc_ovf_find_slots(r1, ref_lbls, wr_cnt, bad_slot, rm1, slot_m)
        elif (al_eq(op, sym("stur-x")) and al_equal(nth(2, ins), 29) and (nth(3, ins) < 0)):
            disp = nth(3, ins)
            src = nth(1, ins)
            sm1 = (
                map_put(slot_m, disp, reg_m.get(src))
                if ((not (disp in bad_slot)) and al_equal(wr_cnt.get(disp), 1) and (src in reg_m))
                else slot_m
            )
            return xa_be_a64_tc_ovf_find_slots(r1, ref_lbls, wr_cnt, bad_slot, reg_m, sm1)
        elif (al_eq(op, sym("sub-i")) and
            al_equal(nth(1, ins), 17) and
            al_equal(nth(2, ins), 29) and
            (nth(3, ins) > 256) and
            pairp(r1) and
            al_eq(head(head(r1)), sym("str-x")) and
            al_equal(nth(2, head(r1)), 17) and
            al_equal(nth(3, head(r1)), 0)):
            disp = al_wrap((0 - nth(3, ins)))
            src = nth(1, head(r1))
            sm1 = (
                map_put(slot_m, disp, reg_m.get(src))
                if ((not (disp in bad_slot)) and al_equal(wr_cnt.get(disp), 1) and (src in reg_m))
                else slot_m
            )
            return xa_be_a64_tc_ovf_find_slots(tail(r1), ref_lbls, wr_cnt, bad_slot, map_del(reg_m, 17), sm1)
        else:
            ud = xa_be_a64_peep_live_ud(ins, 469766143, 469762049, None)
            d = (ud >> 29)
            if al_num_eq(d, 0):
                return xa_be_a64_tc_ovf_find_slots(r1, ref_lbls, wr_cnt, bad_slot, reg_m, slot_m)
            else:
                rm1 = (
                    map_del(reg_m, nth(1, ins))
                    if (numberp(nth(1, ins)) and
                        (nth(1, ins) >= 0) and
                        (nth(1, ins) <= 30) and
                        al_num_eq(d, al_wrap((1 << (nth(1, ins) & 63)))))
                    else {}
                )
                return xa_be_a64_tc_ovf_find_slots(r1, ref_lbls, wr_cnt, bad_slot, rm1, slot_m)

# True when scratch `x16` is overwritten or dead before any read in `xs` (straight-line check).
# local
def xa_be_a64_x16_dead_at_p(xs):
    if (xs is None):
        return True
    else:
        ins = head(xs)
        op = head(ins)
        if (al_eq(op, sym("ret")) or
            al_eq(op, sym("brk")) or
            al_eq(op, sym("b")) or
            al_eq(op, sym("b-far"))):
            return True
        elif (al_eq(op, sym("ldr-x")) and al_equal(nth(1, ins), 16) and (not al_equal(nth(2, ins), 16))):
            return True
        elif (al_eq(op, sym("str-x")) and al_equal(nth(1, ins), 31) and al_equal(nth(2, ins), 28)):
            return xa_be_a64_x16_dead_at_p(tail(xs))
        elif (al_eq(op, sym("lbl")) or
            al_eq(op, sym("bcond")) or
            al_eq(op, sym("bcond-far")) or
            al_eq(op, sym("cbz")) or
            al_eq(op, sym("cbz-far")) or
            al_eq(op, sym("cbnz")) or
            al_eq(op, sym("cbnz-far")) or
            al_eq(op, sym("tbz")) or
            al_eq(op, sym("tbz-far")) or
            al_eq(op, sym("tbnz")) or
            al_eq(op, sym("tbnz-far")) or
            al_eq(op, sym("bl"))):
            return None
        else:
            ud = xa_be_a64_peep_live_ud(ins, 469766143, 469762049, None)
            u = (ud & 536870911)
            d = (ud >> 29)
            if (not al_num_eq((u & 65536), 0)):
                return None
            elif (not al_num_eq((d & 65536), 0)):
                return True
            else:
                return xa_be_a64_x16_dead_at_p(tail(xs))

# Drop single-write `[x28+512..] -> [x29+disp]` entry copies and rewrite every `[x29+disp]` read directly to `ldr-x rd, [x28, #off]`.
# local
def xa_be_a64_tc_ovf_rewrite(xs, slot_m, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        op = head(ins)
        r1 = tail(xs)
        if (al_eq(op, sym("ldr-x")) and
            al_equal(nth(1, ins), 16) and
            al_equal(nth(2, ins), 28) and
            (nth(3, ins) >= 512) and
            pairp(r1) and
            al_truthy((
                lambda n1:
                    (
                        al_eq(head(n1), sym("stur-x")) and
                        (al_equal(nth(1, n1), 16) and (al_equal(nth(2, n1), 29) and al_bool((nth(3, n1) in slot_m))))
                    )
            )(head(r1))) and
            al_truthy(xa_be_a64_x16_dead_at_p(tail(r1)))):
            return xa_be_a64_tc_ovf_rewrite(tail(r1), slot_m, acc)
        elif (al_eq(op, sym("ldr-x")) and
            al_equal(nth(1, ins), 16) and
            al_equal(nth(2, ins), 28) and
            (nth(3, ins) >= 512) and
            pairp(r1) and
            pairp(tail(r1)) and
            al_truthy((
                lambda n1, n2:
                    (
                        al_eq(head(n1), sym("sub-i")) and
                        (
                            al_equal(nth(1, n1), 17) and
                            (
                                al_equal(nth(2, n1), 29) and
                                (
                                    al_bool((al_wrap((0 - nth(3, n1))) in slot_m)) and
                                    (
                                        al_eq(head(n2), sym("str-x")) and
                                        (al_equal(nth(1, n2), 16) and (al_equal(nth(2, n2), 17) and al_equal(nth(3, n2), 0)))
                                    )
                                )
                            )
                        )
                    )
            )(head(r1), head(tail(r1)))) and
            al_truthy(xa_be_a64_x16_dead_at_p(tail(tail(r1))))):
            return xa_be_a64_tc_ovf_rewrite(tail(tail(r1)), slot_m, acc)
        elif (al_eq(op, sym("stur-x")) and al_equal(nth(2, ins), 29) and (nth(3, ins) in slot_m)):
            return xa_be_a64_tc_ovf_rewrite(r1, slot_m, acc)
        elif (al_eq(op, sym("sub-i")) and
            al_equal(nth(1, ins), 17) and
            al_equal(nth(2, ins), 29) and
            (al_wrap((0 - nth(3, ins))) in slot_m) and
            pairp(r1) and
            al_eq(head(head(r1)), sym("str-x")) and
            al_equal(nth(2, head(r1)), 17) and
            al_equal(nth(3, head(r1)), 0)):
            return xa_be_a64_tc_ovf_rewrite(tail(r1), slot_m, acc)
        elif (al_eq(op, sym("ldur-x")) and al_equal(nth(2, ins), 29) and (nth(3, ins) in slot_m)):
            return xa_be_a64_tc_ovf_rewrite(r1, slot_m, cons([sym("ldr-x"), nth(1, ins), 28, slot_m.get(nth(3, ins))], acc))
        elif (al_eq(op, sym("sub-i")) and
            al_equal(nth(2, ins), 29) and
            (al_wrap((0 - nth(3, ins))) in slot_m) and
            pairp(r1) and
            al_eq(head(head(r1)), sym("ldr-x")) and
            al_equal(nth(2, head(r1)), nth(1, ins)) and
            al_equal(nth(3, head(r1)), 0)):
            return xa_be_a64_tc_ovf_rewrite(tail(r1), slot_m, cons([sym("ldr-x"), nth(1, head(r1)), 28, slot_m.get(al_wrap((0 - nth(3, ins))))], acc))
        else:
            return xa_be_a64_tc_ovf_rewrite(r1, slot_m, cons(ins, acc))

# Eliminate eager `[x28+512..] -> [x29-k]` prologue copies in acyclic call-free uncounted AArch64 leaves.
def xa_be_a64_tc_ovf_leaf_fwd(ir):
    if (ir is None):
        return ir
    else:
        sc = xa_be_a64_tc_ovf_scan(ir, {}, {}, {}, {}, None)
        if (sc is None):
            return ir
        else:
            defs = nth(0, sc)
            succs_m = xa_be_a64_tc_ovf_cfg_build(ir, None, defs, {})
            if (not al_truthy(xa_be_x64_tc_ovf_acyclic_p(map_keys(defs), {}, succs_m))):
                return ir
            else:
                slot_m = xa_be_a64_tc_ovf_find_slots(ir, nth(1, sc), nth(2, sc), nth(3, sc), {}, {})
                if al_num_eq(al_len(slot_m), 0):
                    return ir
                else:
                    return xa_be_a64_tc_ovf_rewrite(ir, slot_m, None)

# True when AArch64 IR `xs` has no `[x28+224]` loads or non-xzr stores, so `sv-nomv` stripping is 100% safe.
# local
def xa_be_a64_sv_nomv_safe_p(xs):
    if (xs is None):
        return True
    else:
        ins = head(xs)
        op = head(ins)
        if ((al_eq(op, sym("ldr-x")) or al_eq(op, sym("ldur-x"))) and
            al_equal(nth(2, ins), 28) and
            al_equal(nth(3, ins), 224)):
            return None
        elif ((al_eq(op, sym("ldp-off")) or al_eq(op, sym("stp-off"))) and
            al_equal(nth(3, ins), 28) and
            (al_equal(nth(4, ins), 27) or al_equal(nth(4, ins), 28))):
            return None
        elif ((al_eq(op, sym("str-x")) or al_eq(op, sym("stur-x"))) and
            al_equal(nth(2, ins), 28) and
            al_equal(nth(3, ins), 224) and
            (not al_equal(nth(1, ins), 31))):
            return None
        else:
            return xa_be_a64_sv_nomv_safe_p(tail(xs))

# Drop `(str-x 31 28 224)` clears from a verified `"sv-nomv"` AArch64 function.
# local
def xa_be_a64_sv_nomv_drop(xs, acc):
    if (xs is None):
        return reverse(acc)
    elif al_equal(head(xs), [sym("str-x"), 31, 28, 224]):
        return xa_be_a64_sv_nomv_drop(tail(xs), acc)
    else:
        return xa_be_a64_sv_nomv_drop(tail(xs), cons(head(xs), acc))

# Fail-closed elision of `(str-x 31 28 224)` on AArch64 functions tagged `"sv-nomv"` or `"sv-nomv-a64"`.
def xa_be_a64_strip_sv_nomv(ir, air_fn):
    attrs = xa_air_fn_attrs(air_fn)
    if (pairp(ir) and
        (al_truthy(xa_air_v_has_attr_p(attrs, "sv-nomv")) or
            al_truthy(xa_air_v_has_attr_p(attrs, "sv-nomv-a64"))) and
        al_truthy(xa_be_a64_sv_nomv_safe_p(ir))):
        return xa_be_a64_sv_nomv_drop(ir, None)
    else:
        return ir

# True when `fn` omits return `mv_count = 0` clears (`raw-mv`, `sv-nomv`, or `sv-nomv-a64`), so it must not enter `sv-m`.
def xa_air_fn_no_sv_clear_p(fn):
    attrs = xa_air_fn_attrs(fn)
    return al_or(
        xa_air_int_fn_raw_mv_p(fn),
        lambda: al_or(xa_air_v_has_attr_p(attrs, "sv-nomv"), lambda: xa_air_v_has_attr_p(attrs, "sv-nomv-a64"))
    )

# True when x86-64 IR `xs` has no `gs:[224]` reads/writes, `h.catch.enter`, or raw TC-base loads.
# local
def xa_be_x64_sv_nomv_safe_p(xs):
    if (xs is None):
        return True
    else:
        ins = head(xs)
        op = head(ins)
        if (al_num_eq(op, 70) and (al_num_eq(nth(2, ins), 224) or al_num_eq(nth(2, ins), 0))):
            return None
        elif (al_num_eq(op, 71) and (al_num_eq(nth(1, ins), 224) or al_num_eq(nth(1, ins), 208))):
            return None
        else:
            return xa_be_x64_sv_nomv_safe_p(tail(xs))

# Drop `(150 224 0)` clears from a verified `"sv-nomv"` x86-64 function.
# local
def xa_be_x64_sv_nomv_drop(xs, acc):
    if (xs is None):
        return reverse(acc)
    elif al_equal(head(xs), [150, 224, 0]):
        return xa_be_x64_sv_nomv_drop(tail(xs), acc)
    else:
        return xa_be_x64_sv_nomv_drop(tail(xs), cons(head(xs), acc))

# Fail-closed elision of `(150 224 0)` on x86-64 functions tagged `"sv-nomv"`.
def xa_be_x64_strip_sv_nomv(ir, air_fn):
    if (pairp(ir) and
        al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(air_fn), "sv-nomv")) and
        al_truthy(xa_be_x64_sv_nomv_safe_p(ir))):
        return xa_be_x64_sv_nomv_drop(ir, None)
    else:
        return ir

# Mark every `'imm-sym` operand inside `ops` (recursing into `blk-ref`/`sw-arm`) as escaped in `bad-m`.
# local
def xa_air_ipa_svnm_esc_ops(ops, bad_m):
    if (ops is None):
        return bad_m
    else:
        op = head(ops)
        tag = (head(op) if pairp(op) else None)
        if al_eq(tag, sym("imm-sym")):
            return xa_air_ipa_svnm_esc_ops(tail(ops), map_put(bad_m, str(nth(1, op)), True))
        elif al_eq(tag, sym("blk-ref")):
            return xa_air_ipa_svnm_esc_ops(xa_append_fast(nth(2, op), tail(ops)), bad_m)
        elif al_eq(tag, sym("sw-arm")):
            return xa_air_ipa_svnm_esc_ops(cons(nth(2, op), tail(ops)), bad_m)
        else:
            return xa_air_ipa_svnm_esc_ops(tail(ops), bad_m)

# True when `blks[i..n)` contains zero `h.catch.enter` ops and only single-value `ret` / direct `tailcall` exits.
# local
def xa_air_ipa_svnm_body_ok_p(blks, i: int, n: int):
    if (i >= n):
        return True
    else:
        blk = al_vec_ref(blks, i)
        insts = xa_air_blk_insts(blk)
        tm = xa_air_blk_term(blk)
        if (not al_truthy(xa_air_ipa_svnm_insts_ok_p(insts, 0, al_len(insts)))):
            return None
        else:
            top = ("" if (tm is None) else str(xa_air_term_op(tm)))
            if (al_equal(top, "tailcall.clo") or al_equal(top, "tailcall.rt") or al_equal(top, "h.catch-ret")):
                return None
            elif (al_equal(top, "ret") and (xa_list_len(xa_air_term_args(tm)) > 1)):
                return None
            else:
                return xa_air_ipa_svnm_body_ok_p(blks, al_wrap((i + 1)), n)

# True when `insts[i..n)` contains no `h.catch.enter` instruction.
# local
def xa_air_ipa_svnm_insts_ok_p(insts, i: int, n: int):
    if (i >= n):
        return True
    elif al_equal(str(xa_air_inst_op(al_vec_ref(insts, i))), "h.catch.enter"):
        return None
    else:
        return xa_air_ipa_svnm_insts_ok_p(insts, al_wrap((i + 1)), n)

# True when `fn` is a strictly module-private single-value candidate for `"sv-nomv"` elision.
# local
def xa_air_ipa_svnm_cand_p(fn):
    attrs = xa_air_fn_attrs(fn)
    blks = xa_air_fn_blocks(fn)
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
                                                xa_air_ipa_svnm_body_ok_p(blks, 0, al_len(blks))
                                                if (xa_list_len(xa_air_fn_rets(fn)) <= 1)
                                                else None
                                            )
                                            if (not al_truthy(xa_air_v_has_attr_p(attrs, "sv-nomv-a64")))
                                            else None
                                        )
                                        if (not al_truthy(xa_air_v_has_attr_p(attrs, "sv-nomv")))
                                        else None
                                    )
                                    if (not al_truthy(xa_air_v_has_attr_p(attrs, "noguard")))
                                    else None
                                )
                                if (not al_truthy(xa_air_v_has_attr_p(attrs, "isr")))
                                else None
                            )
                            if (not al_truthy(xa_air_v_has_attr_p(attrs, "var-results")))
                            else None
                        )
                        if (not al_truthy(xa_air_v_has_attr_p(attrs, "raw-mv")))
                        else None
                    )
                    if (not al_truthy(xa_air_v_has_attr_p(attrs, "no-tc")))
                    else None
                )
                if (not al_truthy(xa_air_v_has_attr_p(attrs, "ffi-export")))
                else None
            )
            if (not al_truthy(xa_air_v_has_attr_p(attrs, "entry")))
            else None
        )
        if al_truthy(al_or(
            xa_air_v_has_attr_p(attrs, "mod-local"),
            lambda: al_bool((not (xa_air_v_get_attr(attrs, "ipa-owner") is None)))
        ))
        else None
    )

# Scan instructions of one block for direct calls, MV call sites, and non-callee symbol escapes.
# local
def xa_air_ipa_svnm_scan_insts(insts, i: int, n: int, cnm, bad_m, all_c):
    if (i >= n):
        return cons(bad_m, all_c)
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        args = xa_air_inst_args(ins)
        attrs = xa_air_inst_attrs(ins)
        if ((al_equal(op, "call") or al_equal(op, "call.u")) and
            pairp(args) and
            al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym"))):
            tgt = str(xa_air_v_op_arg1(head(args)))
            mv_p = (
                True
                if (xa_list_len(xa_air_inst_dsts(ins)) > 1)
                else al_or(xa_air_v_has_attr_p(attrs, "ret-guard"), lambda: xa_air_v_has_attr_p(attrs, "abi"))
            )
            bm1 = xa_air_ipa_svnm_esc_ops(tail(args), (map_put(bad_m, tgt, True) if al_truthy(mv_p) else bad_m))
            ac1 = map_put(all_c, tgt, cons(cnm, all_c.get(tgt)))
            return xa_air_ipa_svnm_scan_insts(insts, al_wrap((i + 1)), n, cnm, bm1, ac1)
        else:
            return xa_air_ipa_svnm_scan_insts(insts, al_wrap((i + 1)), n, cnm, xa_air_ipa_svnm_esc_ops(args, bad_m), all_c)

# Scan all blocks of `caller` recording escapes/MV sites in `bad-m`, all callers in `all-c`, and tail-callers in `tc-c`.
# local
def xa_air_ipa_svnm_scan_blks(blks, i: int, n: int, cnm, bad_m, all_c, tc_c):
    if (i >= n):
        return [bad_m, all_c, tc_c]
    else:
        blk = al_vec_ref(blks, i)
        insts = xa_air_blk_insts(blk)
        ir = xa_air_ipa_svnm_scan_insts(insts, 0, al_len(insts), cnm, bad_m, all_c)
        bm1 = head(ir)
        ac1 = tail(ir)
        tm = xa_air_blk_term(blk)
        if (tm is None):
            return xa_air_ipa_svnm_scan_blks(blks, al_wrap((i + 1)), n, cnm, bm1, ac1, tc_c)
        else:
            top = str(xa_air_term_op(tm))
            targs = xa_air_term_args(tm)
            tattrs = xa_air_term_attrs(tm)
            if ((al_equal(top, "tailcall") or al_equal(top, "tailcall.u")) and
                pairp(targs) and
                al_eq(xa_air_v_op_tag(head(targs)), sym("imm-sym"))):
                tgt = str(xa_air_v_op_arg1(head(targs)))
                bad_tc = al_or(xa_air_v_has_attr_p(tattrs, "ret-guard"), lambda: xa_air_v_has_attr_p(tattrs, "abi"))
                bm2 = xa_air_ipa_svnm_esc_ops(tail(targs), (map_put(bm1, tgt, True) if al_truthy(bad_tc) else bm1))
                ac2 = map_put(ac1, tgt, cons(cnm, ac1.get(tgt)))
                tc2 = map_put(tc_c, tgt, cons(cnm, tc_c.get(tgt)))
                return xa_air_ipa_svnm_scan_blks(blks, al_wrap((i + 1)), n, cnm, bm2, ac2, tc2)
            else:
                return xa_air_ipa_svnm_scan_blks(blks, al_wrap((i + 1)), n, cnm, xa_air_ipa_svnm_esc_ops(targs, bm1), ac1, tc_c)

# Scan all module functions to collect `(bad-m all-c tc-c)` for `"sv-nomv"` analysis.
# local
def xa_air_ipa_svnm_scan_fns(fns, bad_m, all_c, tc_c):
    if (fns is None):
        return [bad_m, all_c, tc_c]
    else:
        fn = head(fns)
        blks = xa_air_fn_blocks(fn)
        r = xa_air_ipa_svnm_scan_blks(blks, 0, al_len(blks), xa_air_fn_name(fn), bad_m, all_c, tc_c)
        return xa_air_ipa_svnm_scan_fns(tail(fns), nth(0, r), nth(1, r), nth(2, r))

# True when every caller name in `cs` is present in `ok-m`.
# local
def xa_air_ipa_svnm_all_in_p(cs, ok_m):
    if (cs is None):
        return True
    elif (not (head(cs) in ok_m)):
        return None
    else:
        return xa_air_ipa_svnm_all_in_p(tail(cs), ok_m)

# One greatest-fixpoint pruning sweep over candidate names `ks` (`x64-p` enforces caller closure for non-IPA fns).
# local
def xa_air_ipa_svnm_prune_pass(ks, ok_m, ipa_m, all_c, tc_c, x64_p, keep, chg):
    if (ks is None):
        return [ok_m, keep, chg]
    else:
        nm = head(ks)
        if (al_truthy(xa_air_ipa_svnm_all_in_p(tc_c.get(nm), ok_m)) and
            ((not al_truthy(x64_p)) or
                (nm in ipa_m) or
                al_truthy(xa_air_ipa_svnm_all_in_p(all_c.get(nm), ok_m)))):
            return xa_air_ipa_svnm_prune_pass(tail(ks), ok_m, ipa_m, all_c, tc_c, x64_p, cons(nm, keep), chg)
        else:
            return xa_air_ipa_svnm_prune_pass(tail(ks), map_del(ok_m, nm), ipa_m, all_c, tc_c, x64_p, keep, True)

# Iterate greatest-fixpoint pruning until `ok-m` stabilizes.
# local
def xa_air_ipa_svnm_fixpoint(ks, ok_m, ipa_m, all_c, tc_c, x64_p):
    r = xa_air_ipa_svnm_prune_pass(ks, ok_m, ipa_m, all_c, tc_c, x64_p, None, None)
    if al_truthy(nth(2, r)):
        return xa_air_ipa_svnm_fixpoint(nth(1, r), nth(0, r), ipa_m, all_c, tc_c, x64_p)
    else:
        return nth(0, r)

# Seed initial `(ok-m ipa-m ks)` from candidate functions not in `bad-m`.
# local
def xa_air_ipa_svnm_seed(fns, bad_m, ok_m, ipa_m, ks):
    if (fns is None):
        return [ok_m, ipa_m, ks]
    else:
        fn = head(fns)
        nm = xa_air_fn_name(fn)
        if ((not (nm in bad_m)) and al_truthy(xa_air_ipa_svnm_cand_p(fn))):
            is_ipa = al_bool((not (xa_air_v_get_attr(xa_air_fn_attrs(fn), "ipa-owner") is None)))
            return xa_air_ipa_svnm_seed(tail(fns), bad_m, map_put(ok_m, nm, True), (map_put(ipa_m, nm, True) if al_truthy(is_ipa) else ipa_m), cons(nm, ks))
        else:
            return xa_air_ipa_svnm_seed(tail(fns), bad_m, ok_m, ipa_m, ks)

# Attach `"sv-nomv"` (both backends) or `"sv-nomv-a64"` (AArch64 only) to functions surviving in `ok-m` / `a64-m`.
# local
def xa_air_ipa_svnm_apply(fns, ok_m, a64_m, acc):
    if (fns is None):
        return reverse(acc)
    else:
        fn = head(fns)
        nm = xa_air_fn_name(fn)
        tag = ("sv-nomv" if (nm in ok_m) else ("sv-nomv-a64" if (nm in a64_m) else None))
        if (not (tag is None)):
            return xa_air_ipa_svnm_apply(tail(fns), ok_m, a64_m, cons(
                xa_air_mk_fn(
                    nm,
                    xa_air_fn_params(fn),
                    xa_air_fn_rets(fn),
                    xa_air_fn_effects(fn),
                    xa_air_fn_caps(fn),
                    xa_air_fn_blocks(fn),
                    xa_air_fn_valtbl(fn),
                    xa_air_fn_valord(fn),
                    xa_air_fn_blkidx(fn),
                    cons(tag, xa_air_fn_attrs(fn))
                ),
                acc
            ))
        else:
            return xa_air_ipa_svnm_apply(tail(fns), ok_m, a64_m, cons(fn, acc))

# Whole-program conservative `"sv-nomv"` tagging: marks module-private non-escaping single-value functions
# provably never observed by any multi-value call site so backends may elide return `mv_count = 0` clears.
def xa_air_ipa_mark_sv_nomv(funcs):
    sc = xa_air_ipa_svnm_scan_fns(funcs, {}, {}, {})
    sd = xa_air_ipa_svnm_seed(funcs, nth(0, sc), {}, {}, None)
    if (nth(2, sd) is None):
        return funcs
    else:
        a64_m = xa_air_ipa_svnm_fixpoint(nth(2, sd), nth(0, sd), nth(1, sd), nth(1, sc), nth(2, sc), None)
        ok0 = xa_air_ipa_svnm_fixpoint(nth(2, sd), nth(0, sd), nth(1, sd), nth(1, sc), nth(2, sc), True)
        ok_m = xa_air_ipa_svnm_x64_clean(funcs, a64_m, ok0)
        if (al_num_eq(al_len(ok_m), 0) and al_num_eq(al_len(a64_m), 0)):
            return funcs
        else:
            return xa_air_ipa_svnm_apply(funcs, ok_m, a64_m, None)

# Post-liveness AArch64 callee-saved GPR remapper (`x19..x25` in uncounted frames, `x23..x25` raw saves in counted frames):
# remaps non-interfering callee-saved GPRs into free caller-saved `x9..x15`/`x8..x0`, drops their saves/restores,
# and recovers a 100% frameless leaf when all callee saves, calls, and frame accesses are eliminated.
# When `raw-mv-p` is true, keeps `x1..x7` interfering with `(ret)` even after `(str-x 31 28 224)`.
def xa_be_a64_remap_callee_saved_ex(ir0, fr, clo_self_vids, has_fp_get_p, call_use_m, raw_mv_p):
    if ((ir0 is None) or
        al_truthy(xa_be_a64_fr_frameless_p(fr)) or
        (not (xa_be_a64_fr_prof_fid(fr) is None)) or
        al_truthy(xa_be_a64_fr_has_simd(fr)) or
        (xa_be_a64_fr_alloca_base(fr) < 0) or
        al_truthy(has_fp_get_p)):
        return ir0
    else:
        counted_p = xa_be_a64_fr_counted_p(fr)
        ir = (ir0 if al_truthy(counted_p) else xa_be_a64_tc_ovf_leaf_fwd(ir0))
        cands = (
            xa_be_a64_fr_saved_rawsave(fr)
            if al_truthy(counted_p)
            else xa_append_fast(xa_be_a64_fr_saved_raw_offs(fr), xa_be_a64_fr_saved_rawsave(fr))
        )
        if (cands is None):
            if ((not al_truthy(counted_p)) and
                (xa_be_a64_fr_saved_fpsave(fr) is None) and
                al_truthy(xa_be_a64_rcs_can_strip_frame_p(ir, None))):
                return xa_be_a64_rcs_strip_frame(ir, None, None)
            else:
                return ir
        else:
            sb = xa_be_a64_rcs_build_saved(cands, None, {}, 0)
            cs_list = nth(0, sb)
            cs_off_m = nth(1, sb)
            cs_mask = nth(2, sb)
            if (cs_list is None):
                return ir
            else:
                chk = xa_be_a64_rcs_check(ir, cs_off_m, None)
                if (not al_truthy(head(chk))):
                    return ir
                else:
                    has_call = tail(chk)
                    ir_m = xa_be_a64_rcs_mask_sr(ir, cs_off_m, None)
                    sp = xa_be_a64_rcs_split_blks_ex(ir_m, 0, None, None, None, 0, 0, cs_mask, call_use_m, raw_mv_p, {}, None)
                    rev_blks = head(sp)
                    lbl_m = tail(sp)
                    if (rev_blks is None):
                        return ir
                    else:
                        lin_m = xa_be_a64_rcs_live_solve(rev_blks, lbl_m, {}, cs_mask, call_use_m, 12)
                        if (lin_m is None):
                            return ir
                        else:
                            entry_in0 = lin_m.get(0)
                            entry_in = ((0 if (entry_in0 is None) else entry_in0) | (512 if pairp(clo_self_vids) else 0))
                            init_i = xa_be_a64_rcs_ban_entry_live(cs_list, entry_in, {})
                            i0 = xa_be_a64_rcs_interf_blks(rev_blks, lbl_m, lin_m, cs_list, cs_mask, call_use_m, init_i)
                            asgn = xa_be_a64_rcs_assign(cs_list, i0, (512 if pairp(clo_self_vids) else 0), {}, {})
                            remap_m = head(asgn)
                            drop_off_m = tail(asgn)
                            if al_num_eq(al_len(remap_m), 0):
                                return ir
                            else:
                                ir_rw = xa_be_a64_rcs_rewrite(ir, remap_m, drop_off_m, None)
                                if ((not al_truthy(counted_p)) and
                                    (xa_be_a64_fr_saved_fpsave(fr) is None) and
                                    (not al_truthy(has_call)) and
                                    al_num_eq(al_len(drop_off_m), xa_list_len(cs_list)) and
                                    al_truthy(xa_be_a64_rcs_can_strip_frame_p(ir_rw, None))):
                                    return xa_be_a64_rcs_strip_frame(ir_rw, None, None)
                                else:
                                    return ir_rw

# Legacy wrapper for `xa-be-a64-remap-callee-saved-ex` (`raw-mv-p = nil`).
def xa_be_a64_remap_callee_saved(ir, fr, clo_self_vids, has_fp_get_p, call_use_m):
    return xa_be_a64_remap_callee_saved_ex(ir, fr, clo_self_vids, has_fp_get_p, call_use_m, None)

# Recognize a v31 pair store used only immediately after the canonical prologue's nil broadcast.
def xa_be_a64_sw_nil_quad_p(ins):
    return (
        al_eq(head(ins), sym("stp-q-off")) and
        (
            al_equal(nth(1, ins), 31) and
            (al_equal(nth(2, ins), 31) and (al_equal(nth(3, ins), 29) and al_bool((nth(4, ins) < 0))))
        )
    )

# Verify a contiguous `(movk 16 ...)` tail terminates in a prologue `[x29, #-off]` store of `x16`.
# Verify that a prologue `movz`/`movk x16` (or `movz x17, #7`) feeds an immediate frame store or vector nil broadcast.
def xa_be_a64_sw_x16_pro_store_p(xs):
    if (xs is None):
        return None
    else:
        nx = head(xs)
        nop = head(nx)
        if (al_eq(nop, sym("movk")) and al_equal(nth(1, nx), 16)):
            return xa_be_a64_sw_x16_pro_store_p(tail(xs))
        elif (al_eq(nop, sym("movz")) and
            al_equal(nth(1, nx), 17) and
            al_equal(nth(2, nx), 7) and
            al_equal(nth(3, nx), 0)):
            return xa_be_a64_sw_x16_pro_store_p(tail(xs))
        elif (al_eq(nop, sym("stur-x")) and
            (al_equal(nth(1, nx), 16) or al_equal(nth(1, nx), 17)) and
            al_equal(nth(2, nx), 29) and
            (nth(3, nx) < 0)):
            return True
        elif (al_eq(nop, sym("stp-off")) and
            al_equal(nth(3, nx), 29) and
            (nth(4, nx) < 0) and
            (al_equal(nth(1, nx), 16) or
                al_equal(nth(2, nx), 16) or
                al_equal(nth(1, nx), 17) or
                al_equal(nth(2, nx), 17))):
            return True
        elif ((al_equal(nx, [sym("v-dup-gpr"), sym("d2"), 31, 16]) or
                al_equal(nx, [sym("v-dup-gpr"), sym("d2"), 31, 17])) and
            pairp(tail(xs)) and
            al_truthy(xa_be_a64_sw_nil_quad_p(nth(1, xs)))):
            return True
        else:
            return None

# Absorb a contiguous run of vector nil stores into the same prologue as its broadcast.
def xa_be_a64_sw_take_nil_quads(xs, acc):
    if (pairp(xs) and al_truthy(xa_be_a64_sw_nil_quad_p(head(xs)))):
        return xa_be_a64_sw_take_nil_quads(tail(xs), cons(head(xs), acc))
    else:
        return cons(acc, xs)

# Split a framed AArch64 function into `(list pre-pro pro rest spill-m)` for early-exit prologue shrink-wrapping,
# absorbing canonical `stp/mov x29, sp/sub sp/header/callee saves/nil inits` and up to 4 initial entry-param spills.
def xa_be_a64_sw_split_pro(xs, phase, pre_acc, pro_acc, seen_hdr, pro_has_16, nsp, spill_m):
    if (xs is None):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        __xar_case_k = phase
        if al_equal(__xar_case_k, 0):
            if (al_eq(op, sym("lbl")) or
                al_equal(ins, [sym("ldr-x"), 16, 28, 504]) or
                al_equal(ins, [sym("cmp-sp"), 31, 16]) or
                al_equal(ins, [sym("bcond"), "ls", "rt_sb_stack_err"])):
                return xa_be_a64_sw_split_pro(tail(xs), 0, cons(ins, pre_acc), pro_acc, seen_hdr, None, nsp, spill_m)
            elif al_equal(ins, [sym("stp-pre"), 29, 30, 31, -2]):
                return xa_be_a64_sw_split_pro(tail(xs), 1, pre_acc, cons(ins, pro_acc), seen_hdr, None, nsp, spill_m)
            else:
                return None
        elif al_equal(__xar_case_k, 1):
            if al_equal(ins, [sym("mov-rr"), 29, 31]):
                return xa_be_a64_sw_split_pro(tail(xs), 2, pre_acc, cons(ins, pro_acc), seen_hdr, None, nsp, spill_m)
            else:
                return None
        elif al_equal(__xar_case_k, 2):
            if (al_eq(op, sym("sub-i")) and al_equal(nth(1, ins), 31) and al_equal(nth(2, ins), 31)):
                return xa_be_a64_sw_split_pro(tail(xs), 3, pre_acc, cons(ins, pro_acc), seen_hdr, None, nsp, spill_m)
            elif (al_eq(op, sym("sub-i12")) and al_equal(nth(1, ins), 31) and al_equal(nth(2, ins), 31)):
                r1 = tail(xs)
                if (pairp(r1) and
                    al_eq(head(head(r1)), sym("sub-i")) and
                    al_equal(nth(1, head(r1)), 31) and
                    al_equal(nth(2, head(r1)), 31)):
                    return xa_be_a64_sw_split_pro(tail(r1), 3, pre_acc, cons(head(r1), cons(ins, pro_acc)), seen_hdr, None, nsp, spill_m)
                else:
                    return xa_be_a64_sw_split_pro(r1, 3, pre_acc, cons(ins, pro_acc), seen_hdr, None, nsp, spill_m)
            elif (al_eq(op, sym("movz")) and
                al_equal(nth(1, ins), 16) and
                pairp(tail(xs)) and
                al_equal(head(tail(xs)), [sym("sub-ext"), 31, 31, 16])):
                return xa_be_a64_sw_split_pro(tail(tail(xs)), 3, pre_acc, cons(head(tail(xs)), cons(ins, pro_acc)), seen_hdr, True, nsp, spill_m)
            else:
                return xa_be_a64_sw_split_pro(xs, 3, pre_acc, pro_acc, seen_hdr, None, nsp, spill_m)
        elif al_equal(__xar_case_k, 3):
            if (al_eq(op, sym("stur-x")) and
                al_equal(nth(2, ins), 29) and
                (nth(3, ins) < 0) and
                al_truthy((
                    lambda r:
                        (
                            True
                            if al_num_eq(r, 31)
                            else al_or(
                                ((al_bool(al_num_eq(r, 16)) or al_bool(al_num_eq(r, 17))) if al_truthy(pro_has_16) else None),
                                lambda: (al_bool((r >= 19)) and al_bool((r <= 25)))
                            )
                        )
                )(nth(1, ins)))):
                return xa_be_a64_sw_split_pro(tail(xs), 3, pre_acc, cons(ins, pro_acc), (seen_hdr if al_truthy(seen_hdr) else al_equal(nth(3, ins), -8)), pro_has_16, nsp, spill_m)
            elif (al_eq(op, sym("stp-off")) and
                al_equal(nth(3, ins), 29) and
                (nth(4, ins) < 0) and
                al_truthy((
                    lambda r1, r2:
                        (
                            (
                                True
                                if al_num_eq(r2, 31)
                                else al_or(
                                    ((al_bool(al_num_eq(r2, 16)) or al_bool(al_num_eq(r2, 17))) if al_truthy(pro_has_16) else None),
                                    lambda: (al_bool((r2 >= 19)) and al_bool((r2 <= 25)))
                                )
                            )
                            if al_truthy((
                                True
                                if al_num_eq(r1, 31)
                                else al_or(
                                    ((al_bool(al_num_eq(r1, 16)) or al_bool(al_num_eq(r1, 17))) if al_truthy(pro_has_16) else None),
                                    lambda: (al_bool((r1 >= 19)) and al_bool((r1 <= 25)))
                                )
                            ))
                            else None
                        )
                )(nth(1, ins), nth(2, ins)))):
                return xa_be_a64_sw_split_pro(tail(xs), 3, pre_acc, cons(ins, pro_acc), (seen_hdr if al_truthy(seen_hdr) else al_equal(nth(4, ins), -2)), pro_has_16, nsp, spill_m)
            elif (al_eq(op, sym("stur-d")) and
                al_equal(nth(2, ins), 29) and
                (nth(3, ins) < 0) and
                (nth(1, ins) >= 8) and
                (nth(1, ins) <= 15)):
                return xa_be_a64_sw_split_pro(tail(xs), 3, pre_acc, cons(ins, pro_acc), seen_hdr, pro_has_16, nsp, spill_m)
            elif (al_eq(op, sym("stp-d-off")) and
                al_equal(nth(3, ins), 29) and
                (nth(4, ins) < 0) and
                (nth(1, ins) >= 8) and
                (nth(1, ins) <= 15) and
                (nth(2, ins) >= 8) and
                (nth(2, ins) <= 15)):
                return xa_be_a64_sw_split_pro(tail(xs), 3, pre_acc, cons(ins, pro_acc), seen_hdr, pro_has_16, nsp, spill_m)
            elif (al_truthy(seen_hdr) and
                al_truthy(pro_has_16) and
                (al_equal(ins, [sym("v-dup-gpr"), sym("d2"), 31, 16]) or
                    al_equal(ins, [sym("v-dup-gpr"), sym("d2"), 31, 17])) and
                pairp(tail(xs)) and
                al_truthy(xa_be_a64_sw_nil_quad_p(nth(1, xs)))):
                run = xa_be_a64_sw_take_nil_quads(tail(xs), cons(ins, pro_acc))
                return xa_be_a64_sw_split_pro(tail(run), 3, pre_acc, head(run), seen_hdr, pro_has_16, nsp, spill_m)
            elif (((al_equal(nth(1, ins), 16) and
                        (al_eq(op, sym("movz")) or
                            (al_eq(op, sym("movk")) and
                                pairp(pro_acc) and
                                (al_eq(head(head(pro_acc)), sym("movz")) or al_eq(head(head(pro_acc)), sym("movk"))) and
                                al_equal(nth(1, head(pro_acc)), 16)))) or
                    ((not al_truthy(seen_hdr)) and
                        al_truthy(pro_has_16) and
                        al_eq(op, sym("movz")) and
                        al_equal(nth(1, ins), 17) and
                        al_equal(nth(2, ins), 7) and
                        al_equal(nth(3, ins), 0))) and
                al_truthy(xa_be_a64_sw_x16_pro_store_p(tail(xs)))):
                return xa_be_a64_sw_split_pro(tail(xs), 3, pre_acc, cons(ins, pro_acc), seen_hdr, True, nsp, spill_m)
            elif al_truthy(seen_hdr):
                return xa_be_a64_sw_split_pro(xs, 4, pre_acc, pro_acc, seen_hdr, pro_has_16, nsp, spill_m)
            else:
                return None
        elif al_equal(__xar_case_k, 4):
            if ((nsp < 4) and
                al_eq(op, sym("stur-x")) and
                al_equal(nth(2, ins), 29) and
                (nth(3, ins) < -8) and
                (nth(1, ins) >= 0) and
                (nth(1, ins) <= 8)):
                return xa_be_a64_sw_split_pro(tail(xs), 4, pre_acc, cons(ins, pro_acc), seen_hdr, pro_has_16, al_wrap((nsp + 1)), (spill_m | al_wrap((1 << (nth(1, ins) & 63)))))
            else:
                return [reverse(pre_acc), reverse(pro_acc), xs, spill_m]
        else:
            return None

# Return `(cons rmask wmask)` for a pure GPR/load/cmp instruction safe to hoist before prologue or run in an exit stub,
# else nil (rejecting calls, stores, branches, labels, FP ops, and any `x29`/`x30`/`sp` use).
def xa_be_a64_sw_pure_info(ins):
    if al_truthy(xa_be_a64_rcs_uses_fp_sp_lr_p(ins)):
        return None
    else:
        op = head(ins)
        __xar_case_k = op
        if al_equal(__xar_case_k, sym("movz")) or al_equal(__xar_case_k, sym("movn")) or al_equal(__xar_case_k, sym("cset")) or al_equal(__xar_case_k, sym("adr-ldr-x")):
            return cons(0, xa_be_a64_peep_gbit(nth(1, ins)))
        elif al_equal(__xar_case_k, sym("adr-lbl")) or al_equal(__xar_case_k, sym("adr-lbl-add")):
            if al_truthy(xa_be_a64_peep_local_lbl_p(nth(2, ins))):
                return None
            else:
                return cons(0, xa_be_a64_peep_gbit(nth(1, ins)))
        elif al_equal(__xar_case_k, sym("movk")):
            b = xa_be_a64_peep_gbit(nth(1, ins))
            return cons(b, b)
        elif al_equal(__xar_case_k, sym("mov-rr")) or al_equal(__xar_case_k, sym("mvn-r")) or al_equal(__xar_case_k, sym("neg-r")) or al_equal(__xar_case_k, sym("clz")) or al_equal(__xar_case_k, sym("rbit")) or al_equal(__xar_case_k, sym("rev")) or al_equal(__xar_case_k, sym("rev32")) or al_equal(__xar_case_k, sym("ror-i32")) or al_equal(__xar_case_k, sym("ror-i64")) or al_equal(__xar_case_k, sym("add-i")) or al_equal(__xar_case_k, sym("sub-i")) or al_equal(__xar_case_k, sym("add-i12")) or al_equal(__xar_case_k, sym("sub-i12")) or al_equal(__xar_case_k, sym("adds-i")) or al_equal(__xar_case_k, sym("subs-i")) or al_equal(__xar_case_k, sym("adds-i12")) or al_equal(__xar_case_k, sym("subs-i12")) or al_equal(__xar_case_k, sym("and-bm")) or al_equal(__xar_case_k, sym("and-bm0")) or al_equal(__xar_case_k, sym("orr-bm")) or al_equal(__xar_case_k, sym("orr-bm0")) or al_equal(__xar_case_k, sym("eor-bm")) or al_equal(__xar_case_k, sym("eor-bm0")) or al_equal(__xar_case_k, sym("ubfm")) or al_equal(__xar_case_k, sym("sbfm")) or al_equal(__xar_case_k, sym("ldr-x")) or al_equal(__xar_case_k, sym("ldur-x")) or al_equal(__xar_case_k, sym("ldr-w")) or al_equal(__xar_case_k, sym("ldur-w")) or al_equal(__xar_case_k, sym("ldrsw-x")) or al_equal(__xar_case_k, sym("ldursw-x")) or al_equal(__xar_case_k, sym("ldr-h")) or al_equal(__xar_case_k, sym("ldur-h")) or al_equal(__xar_case_k, sym("ldrsh-x")) or al_equal(__xar_case_k, sym("ldursh-x")) or al_equal(__xar_case_k, sym("ldr-b")) or al_equal(__xar_case_k, sym("ldur-b")) or al_equal(__xar_case_k, sym("ldrsb-x")) or al_equal(__xar_case_k, sym("ldursb-x")):
            return cons(xa_be_a64_peep_gbit(nth(2, ins)), xa_be_a64_peep_gbit(nth(1, ins)))
        elif al_equal(__xar_case_k, sym("add-r")) or al_equal(__xar_case_k, sym("sub-r")) or al_equal(__xar_case_k, sym("adds-r")) or al_equal(__xar_case_k, sym("subs-r")) or al_equal(__xar_case_k, sym("add-r-lsl")) or al_equal(__xar_case_k, sym("add-r-lsr")) or al_equal(__xar_case_k, sym("add-r-asr")) or al_equal(__xar_case_k, sym("sub-r-lsl")) or al_equal(__xar_case_k, sym("sub-r-lsr")) or al_equal(__xar_case_k, sym("sub-r-asr")) or al_equal(__xar_case_k, sym("and-r")) or al_equal(__xar_case_k, sym("bic-r")) or al_equal(__xar_case_k, sym("orr-r")) or al_equal(__xar_case_k, sym("eor-r")) or al_equal(__xar_case_k, sym("orn-r")) or al_equal(__xar_case_k, sym("and-r-lsl")) or al_equal(__xar_case_k, sym("and-r-lsr")) or al_equal(__xar_case_k, sym("and-r-asr")) or al_equal(__xar_case_k, sym("orr-r-lsl")) or al_equal(__xar_case_k, sym("orr-r-lsr")) or al_equal(__xar_case_k, sym("orr-r-asr")) or al_equal(__xar_case_k, sym("eor-r-lsl")) or al_equal(__xar_case_k, sym("eor-r-lsr")) or al_equal(__xar_case_k, sym("eor-r-asr")) or al_equal(__xar_case_k, sym("mul")) or al_equal(__xar_case_k, sym("smulh")) or al_equal(__xar_case_k, sym("umulh")) or al_equal(__xar_case_k, sym("lslv")) or al_equal(__xar_case_k, sym("lsrv")) or al_equal(__xar_case_k, sym("asrv")) or al_equal(__xar_case_k, sym("rorv")) or al_equal(__xar_case_k, sym("rorv32")) or al_equal(__xar_case_k, sym("csel")) or al_equal(__xar_case_k, sym("csinc")) or al_equal(__xar_case_k, sym("csinv")) or al_equal(__xar_case_k, sym("csneg")) or al_equal(__xar_case_k, sym("ldr-rx")) or al_equal(__xar_case_k, sym("ldr-rw")) or al_equal(__xar_case_k, sym("ldrsw-rx")) or al_equal(__xar_case_k, sym("ldr-rh")) or al_equal(__xar_case_k, sym("ldrsh-rx")) or al_equal(__xar_case_k, sym("ldr-rb")) or al_equal(__xar_case_k, sym("ldrsb-rx")):
            return cons(
                (xa_be_a64_peep_gbit(nth(2, ins)) | xa_be_a64_peep_gbit(nth(3, ins))),
                xa_be_a64_peep_gbit(nth(1, ins))
            )
        elif al_equal(__xar_case_k, sym("madd")) or al_equal(__xar_case_k, sym("msub")):
            return cons(
                (xa_be_a64_peep_gbit(nth(2, ins)) | (xa_be_a64_peep_gbit(nth(3, ins)) | xa_be_a64_peep_gbit(nth(4, ins)))),
                xa_be_a64_peep_gbit(nth(1, ins))
            )
        elif al_equal(__xar_case_k, sym("cmp-i")) or al_equal(__xar_case_k, sym("cmn-i")) or al_equal(__xar_case_k, sym("cmp-i12")) or al_equal(__xar_case_k, sym("cmn-i12")) or al_equal(__xar_case_k, sym("ccmp-i")) or al_equal(__xar_case_k, sym("tst-bm")) or al_equal(__xar_case_k, sym("tst-bm0")):
            return cons(xa_be_a64_peep_gbit(nth(1, ins)), 0)
        elif al_equal(__xar_case_k, sym("cmp-r")) or al_equal(__xar_case_k, sym("cmp-r-asr63")) or al_equal(__xar_case_k, sym("cmp-r-lsl")) or al_equal(__xar_case_k, sym("cmp-r-lsr")) or al_equal(__xar_case_k, sym("cmp-r-asr")) or al_equal(__xar_case_k, sym("tst-r")) or al_equal(__xar_case_k, sym("tst-r-lsl")) or al_equal(__xar_case_k, sym("tst-r-lsr")) or al_equal(__xar_case_k, sym("tst-r-asr")):
            return cons((xa_be_a64_peep_gbit(nth(1, ins)) | xa_be_a64_peep_gbit(nth(2, ins))), 0)
        elif al_equal(__xar_case_k, sym("ldp-off")):
            return cons(
                xa_be_a64_peep_gbit(nth(3, ins)),
                (xa_be_a64_peep_gbit(nth(1, ins)) | xa_be_a64_peep_gbit(nth(2, ins)))
            )
        else:
            return None

# Return true for integer local labels or in-function jump-table target labels (`xjtb_*`).
def xa_be_a64_sw_in_fn_lbl_p(l):
    return al_or(
        xa_be_a64_peep_local_lbl_p(l),
        lambda: (stringp(l) and (al_bool((al_len(l) >= 5)) and al_equal(al_sub(l, 0, 5), "xjtb_")))
    )

# Extract `(list op read-reg tgt)` for an in-function conditional branch (`bcond`/`cbz`/`cbnz`/`tbz`/`tbnz`), else nil.
def xa_be_a64_sw_br_info(ins):
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("bcond")):
        t1 = nth(2, ins)
        if al_truthy(xa_be_a64_sw_in_fn_lbl_p(t1)):
            return [op, -1, t1]
        else:
            return None
    elif al_equal(__xar_case_k, sym("cbz")) or al_equal(__xar_case_k, sym("cbnz")):
        r = nth(1, ins)
        t1 = nth(2, ins)
        if ((r >= 0) and (r < 29) and al_truthy(xa_be_a64_sw_in_fn_lbl_p(t1))):
            return [op, r, t1]
        else:
            return None
    elif al_equal(__xar_case_k, sym("tbz")) or al_equal(__xar_case_k, sym("tbnz")):
        r = nth(1, ins)
        t1 = nth(3, ins)
        if ((r >= 0) and (r < 29) and al_truthy(xa_be_a64_sw_in_fn_lbl_p(t1))):
            return [op, r, t1]
        else:
            return None
    else:
        return None

# Map source GPR `r` through active shrink-wrap rename map `ren-m`, falling back to `cs-copy-m`, else unchanged.
def xa_be_a64_sw_map_src(r, cs_copy_m, ren_m):
    if ((not (ren_m is None)) and (r in ren_m)):
        return ren_m.get(r)
    elif ((not (cs_copy_m is None)) and (r in cs_copy_m)):
        return cs_copy_m.get(r)
    else:
        return r

# Substitute source GPRs in a pure or conditional-branch instruction via `(cs-copy-m, ren-m)` and optionally override
# its destination GPR with `dst-ov` (`>= 0`). Returns `'drop` for a no-op `mov-rr d d`.
def xa_be_a64_sw_subst_r6(ins, cs_copy_m, ren_m, dst_ov):
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("movz")) or al_equal(__xar_case_k, sym("movn")) or al_equal(__xar_case_k, sym("cset")) or al_equal(__xar_case_k, sym("adr-ldr-x")) or al_equal(__xar_case_k, sym("adr-lbl")) or al_equal(__xar_case_k, sym("adr-lbl-add")):
        if (dst_ov >= 0):
            return cons(op, cons(dst_ov, tail(tail(ins))))
        else:
            return ins
    elif al_equal(__xar_case_k, sym("mov-rr")):
        d = (dst_ov if (dst_ov >= 0) else nth(1, ins))
        s = xa_be_a64_sw_map_src(nth(2, ins), cs_copy_m, ren_m)
        if al_num_eq(d, s):
            return sym("drop")
        else:
            return [sym("mov-rr"), d, s]
    elif al_equal(__xar_case_k, sym("mvn-r")) or al_equal(__xar_case_k, sym("neg-r")) or al_equal(__xar_case_k, sym("clz")) or al_equal(__xar_case_k, sym("rbit")) or al_equal(__xar_case_k, sym("rev")) or al_equal(__xar_case_k, sym("rev32")) or al_equal(__xar_case_k, sym("ror-i32")) or al_equal(__xar_case_k, sym("ror-i64")) or al_equal(__xar_case_k, sym("add-i")) or al_equal(__xar_case_k, sym("sub-i")) or al_equal(__xar_case_k, sym("add-i12")) or al_equal(__xar_case_k, sym("sub-i12")) or al_equal(__xar_case_k, sym("adds-i")) or al_equal(__xar_case_k, sym("subs-i")) or al_equal(__xar_case_k, sym("adds-i12")) or al_equal(__xar_case_k, sym("subs-i12")) or al_equal(__xar_case_k, sym("and-bm")) or al_equal(__xar_case_k, sym("and-bm0")) or al_equal(__xar_case_k, sym("orr-bm")) or al_equal(__xar_case_k, sym("orr-bm0")) or al_equal(__xar_case_k, sym("eor-bm")) or al_equal(__xar_case_k, sym("eor-bm0")) or al_equal(__xar_case_k, sym("ubfm")) or al_equal(__xar_case_k, sym("sbfm")) or al_equal(__xar_case_k, sym("ldr-x")) or al_equal(__xar_case_k, sym("ldur-x")) or al_equal(__xar_case_k, sym("ldr-w")) or al_equal(__xar_case_k, sym("ldur-w")) or al_equal(__xar_case_k, sym("ldrsw-x")) or al_equal(__xar_case_k, sym("ldursw-x")) or al_equal(__xar_case_k, sym("ldr-h")) or al_equal(__xar_case_k, sym("ldur-h")) or al_equal(__xar_case_k, sym("ldrsh-x")) or al_equal(__xar_case_k, sym("ldursh-x")) or al_equal(__xar_case_k, sym("ldr-b")) or al_equal(__xar_case_k, sym("ldur-b")) or al_equal(__xar_case_k, sym("ldrsb-x")) or al_equal(__xar_case_k, sym("ldursb-x")):
        return cons(
            op,
            cons(
                (dst_ov if (dst_ov >= 0) else nth(1, ins)),
                cons(xa_be_a64_sw_map_src(nth(2, ins), cs_copy_m, ren_m), tail(tail(tail(ins))))
            )
        )
    elif al_equal(__xar_case_k, sym("add-r")) or al_equal(__xar_case_k, sym("sub-r")) or al_equal(__xar_case_k, sym("adds-r")) or al_equal(__xar_case_k, sym("subs-r")) or al_equal(__xar_case_k, sym("add-r-lsl")) or al_equal(__xar_case_k, sym("add-r-lsr")) or al_equal(__xar_case_k, sym("add-r-asr")) or al_equal(__xar_case_k, sym("sub-r-lsl")) or al_equal(__xar_case_k, sym("sub-r-lsr")) or al_equal(__xar_case_k, sym("sub-r-asr")) or al_equal(__xar_case_k, sym("and-r")) or al_equal(__xar_case_k, sym("bic-r")) or al_equal(__xar_case_k, sym("orr-r")) or al_equal(__xar_case_k, sym("eor-r")) or al_equal(__xar_case_k, sym("orn-r")) or al_equal(__xar_case_k, sym("and-r-lsl")) or al_equal(__xar_case_k, sym("and-r-lsr")) or al_equal(__xar_case_k, sym("and-r-asr")) or al_equal(__xar_case_k, sym("orr-r-lsl")) or al_equal(__xar_case_k, sym("orr-r-lsr")) or al_equal(__xar_case_k, sym("orr-r-asr")) or al_equal(__xar_case_k, sym("eor-r-lsl")) or al_equal(__xar_case_k, sym("eor-r-lsr")) or al_equal(__xar_case_k, sym("eor-r-asr")) or al_equal(__xar_case_k, sym("mul")) or al_equal(__xar_case_k, sym("smulh")) or al_equal(__xar_case_k, sym("umulh")) or al_equal(__xar_case_k, sym("lslv")) or al_equal(__xar_case_k, sym("lsrv")) or al_equal(__xar_case_k, sym("asrv")) or al_equal(__xar_case_k, sym("rorv")) or al_equal(__xar_case_k, sym("rorv32")) or al_equal(__xar_case_k, sym("csel")) or al_equal(__xar_case_k, sym("csinc")) or al_equal(__xar_case_k, sym("csinv")) or al_equal(__xar_case_k, sym("csneg")) or al_equal(__xar_case_k, sym("ldr-rx")) or al_equal(__xar_case_k, sym("ldr-rw")) or al_equal(__xar_case_k, sym("ldrsw-rx")) or al_equal(__xar_case_k, sym("ldr-rh")) or al_equal(__xar_case_k, sym("ldrsh-rx")) or al_equal(__xar_case_k, sym("ldr-rb")) or al_equal(__xar_case_k, sym("ldrsb-rx")):
        return cons(
            op,
            cons(
                (dst_ov if (dst_ov >= 0) else nth(1, ins)),
                cons(
                    xa_be_a64_sw_map_src(nth(2, ins), cs_copy_m, ren_m),
                    cons(xa_be_a64_sw_map_src(nth(3, ins), cs_copy_m, ren_m), tail(tail(tail(tail(ins)))))
                )
            )
        )
    elif al_equal(__xar_case_k, sym("madd")) or al_equal(__xar_case_k, sym("msub")):
        return [
            op,
            (dst_ov if (dst_ov >= 0) else nth(1, ins)),
            xa_be_a64_sw_map_src(nth(2, ins), cs_copy_m, ren_m),
            xa_be_a64_sw_map_src(nth(3, ins), cs_copy_m, ren_m),
            xa_be_a64_sw_map_src(nth(4, ins), cs_copy_m, ren_m)
        ]
    elif al_equal(__xar_case_k, sym("cmp-i")) or al_equal(__xar_case_k, sym("cmn-i")) or al_equal(__xar_case_k, sym("cmp-i12")) or al_equal(__xar_case_k, sym("cmn-i12")) or al_equal(__xar_case_k, sym("ccmp-i")) or al_equal(__xar_case_k, sym("tst-bm")) or al_equal(__xar_case_k, sym("tst-bm0")) or al_equal(__xar_case_k, sym("cbz")) or al_equal(__xar_case_k, sym("cbnz")) or al_equal(__xar_case_k, sym("tbz")) or al_equal(__xar_case_k, sym("tbnz")):
        return cons(op, cons(xa_be_a64_sw_map_src(nth(1, ins), cs_copy_m, ren_m), tail(tail(ins))))
    elif al_equal(__xar_case_k, sym("cmp-r")) or al_equal(__xar_case_k, sym("cmp-r-asr63")) or al_equal(__xar_case_k, sym("cmp-r-lsl")) or al_equal(__xar_case_k, sym("cmp-r-lsr")) or al_equal(__xar_case_k, sym("cmp-r-asr")) or al_equal(__xar_case_k, sym("tst-r")) or al_equal(__xar_case_k, sym("tst-r-lsl")) or al_equal(__xar_case_k, sym("tst-r-lsr")) or al_equal(__xar_case_k, sym("tst-r-asr")):
        return cons(
            op,
            cons(
                xa_be_a64_sw_map_src(nth(1, ins), cs_copy_m, ren_m),
                cons(xa_be_a64_sw_map_src(nth(2, ins), cs_copy_m, ren_m), tail(tail(tail(ins))))
            )
        )
    elif al_equal(__xar_case_k, sym("ldp-off")):
        return [
            sym("ldp-off"),
            nth(1, ins),
            nth(2, ins),
            xa_be_a64_sw_map_src(nth(3, ins), cs_copy_m, ren_m),
            nth(4, ins)
        ]
    else:
        return ins

# Check that every bit set in `rmask` within `x19..x25` (`66584576`) has a mapping in `cs-copy-m` or `ren-m`.
def xa_be_a64_sw_cs_reads_ok_r6(rmask, cs_copy_m, ren_m, r):
    if (r > 25):
        return True
    elif ((not al_num_eq((rmask & al_wrap((1 << (r & 63)))), 0)) and
        (not (r in cs_copy_m)) and
        ((ren_m is None) or (not (r in ren_m)))):
        return None
    else:
        return xa_be_a64_sw_cs_reads_ok_r6(rmask, cs_copy_m, ren_m, al_wrap((r + 1)))

# Check that every bit set in `rmask` within `x19..x25` (`66584576`) has a sunk copy in `cs-copy-m`.
def xa_be_a64_sw_cs_reads_ok_p(rmask, cs_copy_m, r):
    return xa_be_a64_sw_cs_reads_ok_r6(rmask, cs_copy_m, None, r)

# Pick the first free guaranteed-dead entry scratch GPR from `pool` (`10..15, 8`) not set in `used-m`.
def xa_be_a64_sw_pick_ren(pool, used_m):
    if (pool is None):
        return -1
    elif al_num_eq((used_m & al_wrap((1 << (head(pool) & 63)))), 0):
        return head(pool)
    else:
        return xa_be_a64_sw_pick_ren(tail(pool), used_m)

# Build `(mov-rr orig-d temp-r)` restore moves for every renamed entry in `ren-m` (for framed transitions after `sunk-movs`).
def xa_be_a64_sw_ren_restores(ks, ren_m, acc):
    if (ks is None):
        return reverse(acc)
    else:
        d = head(ks)
        return xa_be_a64_sw_ren_restores(tail(ks), ren_m, cons([sym("mov-rr"), d, ren_m.get(d)], acc))

# Normalize a shrink-wrap `def1617` state (`nil` -> 0, `t` -> 1, or 2-bit mask `0..3`: bit 0 = `x16`, bit 1 = `x17`).
# local
def xa_be_a64_sw_d1617(d):
    if numberp(d):
        return d
    elif (d is None):
        return 0
    else:
        return 1

# Check whether an instruction with read mask `rm` reads `x16` or `x17` before it has been defined in `d1617`.
# local
def xa_be_a64_sw_raw1617_p(rm, d1617):
    dm = xa_be_a64_sw_d1617(d1617)
    return (
        (al_bool(al_num_eq((dm & 1), 0)) and al_bool((not al_num_eq((rm & 65536), 0)))) or
        (al_bool(al_num_eq((dm & 2), 0)) and al_bool((not al_num_eq((rm & 131072), 0))))
    )

# Check whether branch read register `rr` reads `x16` or `x17` before it has been defined in `d1617`.
# local
def xa_be_a64_sw_br_raw1617_p(rr, d1617):
    dm = xa_be_a64_sw_d1617(d1617)
    return (
        (al_bool(al_num_eq((dm & 1), 0)) and al_bool(al_num_eq(rr, 16))) or
        (al_bool(al_num_eq((dm & 2), 0)) and al_bool(al_num_eq(rr, 17)))
    )

# Advance 2-bit `def1617` mask after a pure instruction reading `rm` and writing `wm`.
# local
def xa_be_a64_sw_next_d1617(d1617, rm, wm):
    dm = xa_be_a64_sw_d1617(d1617)
    b16 = (1 if (al_num_eq((rm & 65536), 0) and (not al_num_eq((wm & 65536), 0))) else 0)
    b17 = (2 if (al_num_eq((rm & 131072), 0) and (not al_num_eq((wm & 131072), 0))) else 0)
    return (dm | (b16 | b17))

# Fast O(1) prefix scan collecting candidate local early-exit branch targets (including across renamable pure ops
# and at most one post-branch join label), stopping on any `pro -> pfx` RAW read of `x16` or `x17`.
def xa_be_a64_sw_prefix_cands(xs, cs_copy_m, def_cs_m, forbid_wm, def1617, seen_br, seen_join, cand_m):
    if (xs is None):
        return cand_m
    else:
        ins = head(xs)
        op = head(ins)
        bi = xa_be_a64_sw_br_info(ins)
        if ((not al_truthy(seen_join)) and
            al_eq(op, sym("lbl")) and
            al_truthy(xa_be_a64_peep_local_lbl_p(nth(1, ins)))):
            return xa_be_a64_sw_prefix_cands(tail(xs), cs_copy_m, def_cs_m, forbid_wm, def1617, seen_br, True, cand_m)
        elif (not (bi is None)):
            rr = nth(1, bi)
            if (al_truthy(xa_be_a64_sw_br_raw1617_p(rr, def1617)) or
                ((rr >= 19) and (rr <= 25) and (not (rr in cs_copy_m)) and (not (rr in def_cs_m)))):
                return cand_m
            else:
                return xa_be_a64_sw_prefix_cands(tail(xs), cs_copy_m, def_cs_m, forbid_wm, def1617, True, seen_join, map_put(({} if (cand_m is None) else cand_m), nth(2, bi), True))
        elif ((not al_truthy(seen_br)) and
            (not al_truthy(seen_join)) and
            al_eq(op, sym("mov-rr")) and
            (nth(1, ins) >= 19) and
            (nth(1, ins) <= 25) and
            (nth(2, ins) >= 0) and
            (nth(2, ins) <= 7) and
            (not (nth(1, ins) in cs_copy_m))):
            return xa_be_a64_sw_prefix_cands(tail(xs), map_put(cs_copy_m, nth(1, ins), nth(2, ins)), def_cs_m, (forbid_wm | al_wrap((1 << (nth(2, ins) & 63)))), def1617, None, None, cand_m)
        else:
            pi = xa_be_a64_sw_pure_info(ins)
            if ((not (pi is None)) and
                (not al_truthy(xa_be_a64_sw_raw1617_p(head(pi), def1617))) and
                al_truthy(xa_be_a64_sw_cs_reads_ok_r6(head(pi), cs_copy_m, def_cs_m, 19))):
                wm = tail(pi)
                d1617 = xa_be_a64_sw_next_d1617(def1617, head(pi), wm)
                ok_w = (
                    al_bool(al_num_eq((wm & forbid_wm), 0)) or
                    (
                        al_bool((not al_eq(op, sym("movk")))) and
                        (
                            al_bool((not al_eq(op, sym("ldp-off")))) and
                            (
                                al_bool((nth(1, ins) >= 0)) and
                                (al_bool((nth(1, ins) <= 25)) and al_bool((not (nth(1, ins) in cs_copy_m))))
                            )
                        )
                    )
                )
                dcs1 = (
                    map_put(def_cs_m, nth(1, ins), True)
                    if (al_truthy(ok_w) and (not al_num_eq(wm, 0)) and (nth(1, ins) >= 19) and (nth(1, ins) <= 25))
                    else def_cs_m
                )
                if al_truthy(ok_w):
                    return xa_be_a64_sw_prefix_cands(tail(xs), cs_copy_m, dcs1, forbid_wm, d1617, seen_br, seen_join, cand_m)
                else:
                    return cand_m
            else:
                return cand_m

# Parse a clean framed epilogue tail (optional inner `lbl`, optional `str xzr, [x28,#224]`, 0..8 callee restores,
# `mov sp, x29; ldp x29, x30; ret | b ext`, or 1-hop `b L_epi`); returns `(list kind arg mvclr has-inner)` or nil.
def xa_be_a64_sw_parse_epi(xs, nrest, mvclr, has_inner, epi_lbl_m):
    if (xs is None):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        if al_eq(op, sym("lbl")):
            return xa_be_a64_sw_parse_epi(tail(xs), nrest, mvclr, True, epi_lbl_m)
        elif ((not al_truthy(mvclr)) and al_num_eq(nrest, 0) and al_equal(ins, [sym("str-x"), 31, 28, 224])):
            return xa_be_a64_sw_parse_epi(tail(xs), nrest, True, has_inner, epi_lbl_m)
        elif ((nrest < 8) and
            al_eq(op, sym("ldur-x")) and
            al_equal(nth(2, ins), 29) and
            (nth(3, ins) < 0) and
            (nth(1, ins) >= 19) and
            (nth(1, ins) <= 25)):
            return xa_be_a64_sw_parse_epi(tail(xs), al_wrap((nrest + 1)), mvclr, has_inner, epi_lbl_m)
        elif ((nrest < 8) and
            al_eq(op, sym("ldp-off")) and
            al_equal(nth(3, ins), 29) and
            (nth(4, ins) < 0) and
            (nth(1, ins) >= 19) and
            (nth(1, ins) <= 25) and
            (nth(2, ins) >= 19) and
            (nth(2, ins) <= 25)):
            return xa_be_a64_sw_parse_epi(tail(xs), al_wrap((nrest + 1)), mvclr, has_inner, epi_lbl_m)
        elif ((nrest < 8) and
            al_eq(op, sym("ldur-d")) and
            al_equal(nth(2, ins), 29) and
            (nth(3, ins) < 0) and
            (nth(1, ins) >= 8) and
            (nth(1, ins) <= 15)):
            return xa_be_a64_sw_parse_epi(tail(xs), al_wrap((nrest + 1)), mvclr, has_inner, epi_lbl_m)
        elif ((nrest < 8) and
            al_eq(op, sym("ldp-d-off")) and
            al_equal(nth(3, ins), 29) and
            (nth(4, ins) < 0) and
            (nth(1, ins) >= 8) and
            (nth(1, ins) <= 15) and
            (nth(2, ins) >= 8) and
            (nth(2, ins) <= 15)):
            return xa_be_a64_sw_parse_epi(tail(xs), al_wrap((nrest + 1)), mvclr, has_inner, epi_lbl_m)
        elif (al_equal(ins, [sym("mov-rr"), 31, 29]) and
            pairp(tail(xs)) and
            al_equal(nth(1, xs), [sym("ldp-post"), 29, 30, 31, 2]) and
            pairp(tail(tail(xs)))):
            tm = nth(2, xs)
            top = head(tm)
            if al_eq(top, sym("ret")):
                return [sym("ret"), None, mvclr, has_inner]
            elif (al_eq(top, sym("b")) and
                (not al_truthy(mvclr)) and
                (not al_truthy(xa_be_a64_peep_local_lbl_p(nth(1, tm))))):
                return [sym("tail"), nth(1, tm), None, has_inner]
            else:
                return None
        elif (al_num_eq(nrest, 0) and
            al_eq(op, sym("b")) and
            (not (epi_lbl_m is None)) and
            (nth(1, ins) in epi_lbl_m)):
            return [sym("ret"), None, (mvclr if al_truthy(mvclr) else epi_lbl_m.get(nth(1, ins))), has_inner]
        else:
            return None

# Collect local shared-epilogue labels (`L -> mvclr-p`) starting immediately with a canonical framed `ret` epilogue.
def xa_be_a64_sw_collect_epi_lbls(xs, m):
    if (xs is None):
        return m
    else:
        ins = head(xs)
        if (al_eq(head(ins), sym("lbl")) and al_truthy(xa_be_a64_peep_local_lbl_p(nth(1, ins)))):
            ep = xa_be_a64_sw_parse_epi(tail(xs), 0, None, None, None)
            return xa_be_a64_sw_collect_epi_lbls(tail(xs), (
                map_put(m, nth(1, ins), nth(2, ep))
                if ((not (ep is None)) and al_eq(nth(0, ep), sym("ret")))
                else m
            ))
        else:
            return xa_be_a64_sw_collect_epi_lbls(tail(xs), m)

# Parse a clean early-exit block body (0..6 pure ops + epilogue `ret`/`tail`, or 0..3 pure ops + noreturn trap `bl; brk`).
# Returns `(list kind body arg mvclr has-inner)` or nil.
def xa_be_a64_sw_parse_exit_body(xs, k, acc, epi_lbl_m):
    epi = xa_be_a64_sw_parse_epi(xs, 0, None, None, epi_lbl_m)
    if (not (epi is None)):
        return [nth(0, epi), reverse(acc), nth(1, epi), nth(2, epi), nth(3, epi)]
    elif (xs is None):
        return None
    elif ((k <= 3) and
        al_eq(head(head(xs)), sym("bl")) and
        al_truthy(xa_be_a64_peep_noreturn_trap_p(nth(1, head(xs)))) and
        pairp(tail(xs)) and
        al_eq(head(head(tail(xs))), sym("brk"))):
        return [sym("trap"), reverse(acc), nth(1, head(xs)), None, None]
    elif (k >= 6):
        return None
    else:
        ins = head(xs)
        pi = xa_be_a64_sw_pure_info(ins)
        if ((not (pi is None)) and al_num_eq((tail(pi) & 536608768), 0)):
            return xa_be_a64_sw_parse_exit_body(tail(xs), al_wrap((k + 1)), cons(ins, acc), epi_lbl_m)
        else:
            return None

# Strictly single-block proof that scratch `r` (`x16`/`x17`) is overwritten before being read in `xs` (direct `bl` never reads `x16`/`x17`).
def xa_be_a64_sw_scratch_dead_bl_p(xs, r, fuel):
    if ((xs is None) or (fuel <= 0)):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        if al_truthy(xa_be_a64_peep_kills_gpr_p(ins, r)):
            return True
        elif (al_eq(op, sym("ret")) or al_eq(op, sym("bl"))):
            return True
        elif (al_eq(op, sym("lbl")) or
            al_eq(op, sym("b")) or
            al_eq(op, sym("b-far")) or
            al_eq(op, sym("bcond")) or
            al_eq(op, sym("bcond-far")) or
            al_eq(op, sym("cbz")) or
            al_eq(op, sym("cbnz")) or
            al_eq(op, sym("tbz")) or
            al_eq(op, sym("tbnz")) or
            al_eq(op, sym("br")) or
            al_eq(op, sym("blr"))):
            return None
        elif al_truthy(xa_be_a64_peep_not_reads_gpr_p(ins, r)):
            return xa_be_a64_sw_scratch_dead_bl_p(tail(xs), r, al_wrap((fuel - 1)))
        else:
            return None

# Verify local label `tgt` appears in `xs` and scratch `r` (`x16`/`x17`) is dead immediately after `(lbl tgt)`.
def xa_be_a64_sw_lbl_scratch_dead_p(xs, tgt, r):
    if (xs is None):
        return None
    elif (al_eq(head(head(xs)), sym("lbl")) and al_equal(nth(1, head(xs)), tgt)):
        return xa_be_a64_sw_scratch_dead_bl_p(tail(xs), r, 12)
    else:
        return xa_be_a64_sw_lbl_scratch_dead_p(tail(xs), tgt, r)

# Parse a 1-hop split early-exit block (`0..3` pure ops + conditional branch to local `L_framed` where `x16`/`x17` are
# dead + clean `ret`/`tail` exit), returning `(list 'split chk-body br-ins lfrm eb)` or nil.
def xa_be_a64_sw_parse_split_exit(xs, k, acc, epi_lbl_m, full_rest):
    if (xs is None):
        return None
    else:
        ins = head(xs)
        bi = xa_be_a64_sw_br_info(ins)
        if (not (bi is None)):
            lfrm = nth(2, bi)
            if (al_truthy(xa_be_a64_peep_local_lbl_p(lfrm)) and
                al_truthy(xa_be_a64_sw_lbl_scratch_dead_p(full_rest, lfrm, 16)) and
                al_truthy(xa_be_a64_sw_lbl_scratch_dead_p(full_rest, lfrm, 17))):
                eb = xa_be_a64_sw_parse_exit_body(tail(xs), 0, None, epi_lbl_m)
                if ((not (eb is None)) and (al_eq(nth(0, eb), sym("ret")) or al_eq(nth(0, eb), sym("tail")))):
                    return [sym("split"), reverse(acc), ins, lfrm, eb]
                else:
                    return None
            else:
                return None
        elif (k >= 3):
            return None
        else:
            pi = xa_be_a64_sw_pure_info(ins)
            if ((not (pi is None)) and al_num_eq((tail(pi) & 536608768), 0)):
                return xa_be_a64_sw_parse_split_exit(tail(xs), al_wrap((k + 1)), cons(ins, acc), epi_lbl_m, full_rest)
            else:
                return None

# Collect all clean direct `'ret`/`'tail` exit blocks across `xs` into map `lbl -> eb` for 2-way/inverted split matching.
def xa_be_a64_sw_collect_all_exits(xs, epi_lbl_m, m):
    if (xs is None):
        return m
    else:
        ins = head(xs)
        if (al_eq(head(ins), sym("lbl")) and al_truthy(xa_be_a64_peep_local_lbl_p(nth(1, ins)))):
            eb = xa_be_a64_sw_parse_exit_body(tail(xs), 0, None, epi_lbl_m)
            return xa_be_a64_sw_collect_all_exits(tail(xs), epi_lbl_m, (
                map_put(m, nth(1, ins), eb)
                if ((not (eb is None)) and (al_eq(nth(0, eb), sym("ret")) or al_eq(nth(0, eb), sym("tail"))))
                else m
            ))
        else:
            return xa_be_a64_sw_collect_all_exits(tail(xs), epi_lbl_m, m)

# Parse a pure 2-way all-exit block (`1..2` pure guard-and-branch steps targeting clean `'ret`/`'tail` exits in
# `all-exit-m`, followed by a clean `'ret`/`'tail` fallthrough, tolerating a leading label before the fallthrough).
def xa_be_a64_sw_parse_exit2(xs, k, cur_acc, steps, nsteps, all_exit_m, epi_lbl_m):
    if (xs is None):
        return None
    else:
        xs_ft = (tail(xs) if ((nsteps > 0) and al_eq(head(head(xs)), sym("lbl"))) else xs)
        ft = (xa_be_a64_sw_parse_exit_body(xs_ft, 0, None, epi_lbl_m) if (nsteps > 0) else None)
        if ((not (ft is None)) and (al_eq(nth(0, ft), sym("ret")) or al_eq(nth(0, ft), sym("tail")))):
            return [sym("exit2"), reverse(steps), ft]
        else:
            ins = head(xs)
            bi = xa_be_a64_sw_br_info(ins)
            if ((not (bi is None)) and (nsteps < 2) and (nth(2, bi) in all_exit_m)):
                return xa_be_a64_sw_parse_exit2(tail(xs), 0, None, cons([reverse(cur_acc), ins, all_exit_m.get(nth(2, bi))], steps), al_wrap((nsteps + 1)), all_exit_m, epi_lbl_m)
            elif (k >= 2):
                return None
            else:
                pi = xa_be_a64_sw_pure_info(ins)
                if ((not (pi is None)) and al_num_eq(tail(pi), 0)):
                    return xa_be_a64_sw_parse_exit2(tail(xs), al_wrap((k + 1)), cons(ins, cur_acc), steps, nsteps, all_exit_m, epi_lbl_m)
                else:
                    return None

# Collect pure 2-way all-exit blocks into `all-exit-m` (second pass after direct exits).
def xa_be_a64_sw_collect_exit2s(xs, all_exit_m, epi_lbl_m, m):
    if (xs is None):
        return m
    else:
        ins = head(xs)
        if (al_eq(head(ins), sym("lbl")) and
            al_truthy(xa_be_a64_peep_local_lbl_p(nth(1, ins))) and
            (not (nth(1, ins) in all_exit_m))):
            e2 = xa_be_a64_sw_parse_exit2(tail(xs), 0, None, None, 0, all_exit_m, epi_lbl_m)
            return xa_be_a64_sw_collect_exit2s(tail(xs), all_exit_m, epi_lbl_m, (m if (e2 is None) else map_put(m, nth(1, ins), e2)))
        else:
            return xa_be_a64_sw_collect_exit2s(tail(xs), all_exit_m, epi_lbl_m, m)

# Parse an inverted split early-exit block at local `lbl` (where `x16`/`x17` and NZCV flags are dead at `lbl`):
# `1..3` flag-only (`wm == 0`) guard checks branching to clean exits in `ex2-m`, with fallthrough entering `<pro>; b lbl`.
def xa_be_a64_sw_parse_inv_split(lbl, xs, k, cur_acc, steps, nsteps, ex2_m):
    if (al_num_eq(nsteps, 0) and
        al_num_eq(k, 0) and
        (not al_truthy(xa_be_a64_peep_flags_dead_blk_p(xs, None, 8)))):
        return None
    elif (xs is None):
        if ((nsteps > 0) and (cur_acc is None)):
            return [sym("inv-split"), lbl, reverse(steps)]
        else:
            return None
    elif (nsteps >= 3):
        return [sym("inv-split"), lbl, reverse(steps)]
    else:
        ins = head(xs)
        bi = xa_be_a64_sw_br_info(ins)
        if ((not (bi is None)) and (nth(2, bi) in ex2_m)):
            return xa_be_a64_sw_parse_inv_split(lbl, tail(xs), 0, None, cons([reverse(cur_acc), ins, ex2_m.get(nth(2, bi))], steps), al_wrap((nsteps + 1)), ex2_m)
        elif ((k < 2) and
            al_truthy((
                lambda pi:
                    (al_bool((not (pi is None))) and al_bool(al_num_eq(tail(pi), 0)))
            )(xa_be_a64_sw_pure_info(ins)))):
            return xa_be_a64_sw_parse_inv_split(lbl, tail(xs), al_wrap((k + 1)), cons(ins, cur_acc), steps, nsteps, ex2_m)
        elif (nsteps > 0):
            return [sym("inv-split"), lbl, reverse(steps)]
        else:
            return None

# Single-pass scan over `rest` collecting clean direct, 1-hop split, 2-way, or inverted-split exit specs for `cand-m`.
def xa_be_a64_sw_scan_exits(xs, full_rest, cand_m, epi_lbl_m, ex2_m, allow_split_p, x16_ok, x17_ok, prev_term, clean_m, ref_m, fall_m):
    if (xs is None):
        return [clean_m, ref_m, fall_m]
    else:
        ins = head(xs)
        op = head(ins)
        ref_lbl = (lambda __xar_k: (nth(1, ins) if al_equal(__xar_k, sym("b")) or al_equal(__xar_k, sym("b-far")) or al_equal(__xar_k, sym("u64-lbl")) or al_equal(__xar_k, sym("addr")) else (nth(2, ins) if al_equal(__xar_k, sym("bcond")) or al_equal(__xar_k, sym("bcond-far")) or al_equal(__xar_k, sym("cbz")) or al_equal(__xar_k, sym("cbz-far")) or al_equal(__xar_k, sym("cbnz")) or al_equal(__xar_k, sym("cbnz-far")) or al_equal(__xar_k, sym("adr-lbl")) or al_equal(__xar_k, sym("adr-lbl-add")) or al_equal(__xar_k, sym("adr-ldr-x")) else (nth(3, ins) if al_equal(__xar_k, sym("tbz")) or al_equal(__xar_k, sym("tbz-far")) or al_equal(__xar_k, sym("tbnz")) or al_equal(__xar_k, sym("tbnz-far")) or al_equal(__xar_k, sym("adr-str-x")) else None))))(op)
        ref_m1 = (
            (
                lambda c:
                    map_put(ref_m, ref_lbl, (1 if (c is None) else al_wrap((c + 1))))
            )(ref_m.get(ref_lbl))
            if ((not (ref_lbl is None)) and (ref_lbl in cand_m))
            else ref_m
        )
        is_term = (
            al_eq(op, sym("b")) or
            (
                al_eq(op, sym("b-far")) or
                (al_eq(op, sym("ret")) or (al_eq(op, sym("brk")) or al_eq(op, sym("br"))))
            )
        )
        if (al_eq(op, sym("lbl")) and (nth(1, ins) in cand_m)):
            l = nth(1, ins)
            eb0 = xa_be_a64_sw_parse_exit_body(tail(xs), 0, None, epi_lbl_m)
            eb = (eb0 if (not (eb0 is None)) else (ex2_m.get(l) if (al_truthy(allow_split_p) and (l in ex2_m)) else ((
                lambda sp1:
                    (sp1 if (not (sp1 is None)) else (xa_be_a64_sw_parse_inv_split(l, tail(xs), 0, None, None, 0, ex2_m) if (al_truthy(xa_be_a64_peep_local_lbl_p(l)) and
                        (al_truthy(x16_ok) or al_truthy(xa_be_a64_sw_lbl_scratch_dead_p(full_rest, l, 16))) and
                        (al_truthy(x17_ok) or al_truthy(xa_be_a64_sw_lbl_scratch_dead_p(full_rest, l, 17)))) else None))
            )(xa_be_a64_sw_parse_split_exit(tail(xs), 0, None, epi_lbl_m, full_rest)) if al_truthy(allow_split_p) else None)))
            cm1 = (clean_m if (eb is None) else map_put(clean_m, l, eb))
            fm1 = (fall_m if al_truthy(prev_term) else map_put(fall_m, l, True))
            return xa_be_a64_sw_scan_exits(tail(xs), full_rest, cand_m, epi_lbl_m, ex2_m, allow_split_p, x16_ok, x17_ok, None, cm1, ref_m1, fm1)
        else:
            return xa_be_a64_sw_scan_exits(tail(xs), full_rest, cand_m, epi_lbl_m, ex2_m, allow_split_p, x16_ok, x17_ok, (None if al_eq(op, sym("lbl")) else is_term), clean_m, ref_m1, fall_m)

# Verify no register read by `rmask` maps through `(cs-copy-m, ren-m)` to a physical register already overwritten in `written`.
def xa_be_a64_sw_srcs_unclob_r6(rmask, cs_copy_m, ren_m, written, r):
    if (r > 25):
        return True
    elif (not al_num_eq((rmask & al_wrap((1 << (r & 63)))), 0)):
        pr = xa_be_a64_sw_map_src(r, cs_copy_m, ren_m)
        if ((not al_num_eq(pr, r)) and (not al_num_eq((written & al_wrap((1 << (pr & 63)))), 0))):
            return None
        else:
            return xa_be_a64_sw_srcs_unclob_r6(rmask, cs_copy_m, ren_m, written, al_wrap((r + 1)))
    else:
        return xa_be_a64_sw_srcs_unclob_r6(rmask, cs_copy_m, ren_m, written, al_wrap((r + 1)))

# Compute the 29-bit mask of all active physical scratch temp registers (`tr`) currently held in `ren-m`.
def xa_be_a64_sw_ren_tr_mask(ks, ren_m, mask):
    if (ks is None):
        return mask
    else:
        return xa_be_a64_sw_ren_tr_mask(tail(ks), ren_m, (mask | al_wrap((1 << (ren_m.get(head(ks)) & 63)))))

# Emit `(mov-rr d tr)` restores for every remaining renamed ABI arg/return reg (`x0` when `only-x0-p`, else `x0..x7`).
def xa_be_a64_sw_exit_ren_restores(ks, ren_m, only_x0_p, acc):
    if (ks is None):
        return reverse(acc)
    else:
        d = head(ks)
        if al_truthy((
            al_bool(al_num_eq(d, 0))
            if al_truthy(only_x0_p)
            else (al_bool((d >= 0)) and al_bool((d <= 7)))
        )):
            return xa_be_a64_sw_exit_ren_restores(tail(ks), ren_m, only_x0_p, cons([sym("mov-rr"), d, ren_m.get(d)], acc))
        else:
            return xa_be_a64_sw_exit_ren_restores(tail(ks), ren_m, only_x0_p, acc)

# Remove overwritten destination register(s) of `ins` from `ren-m` when `wm != 0`.
def xa_be_a64_sw_ren_del_dst(ins, wm, ren_m):
    if (al_num_eq(wm, 0) or (ren_m is None) or al_num_eq(al_len(ren_m), 0)):
        return ren_m
    elif al_eq(head(ins), sym("ldp-off")):
        r0 = (map_del(ren_m, nth(1, ins)) if (nth(1, ins) in ren_m) else ren_m)
        if (nth(2, ins) in r0):
            return map_del(r0, nth(2, ins))
        else:
            return r0
    elif (nth(1, ins) in ren_m):
        return map_del(ren_m, nth(1, ins))
    else:
        return ren_m

# Forward-substitute `(cs-copy-m, ren-m)` into a pure body while enforcing `forbid-wm` and `def1617`,
# returning `(list ok-p rewritten-body written-mask def1617-out ren-m-out)`.
def xa_be_a64_sw_subst_body_r6(body, cs_copy_m, ren_m, written, forbid_wm, def1617, acc):
    if (body is None):
        return [True, reverse(acc), written, xa_be_a64_sw_d1617(def1617), ren_m]
    else:
        ins = head(body)
        pi = xa_be_a64_sw_pure_info(ins)
        if (pi is None):
            return [None, None, 0, 0, ren_m]
        else:
            rm = head(pi)
            wm = tail(pi)
            if (not al_num_eq((wm & forbid_wm), 0)):
                return [None, None, 0, 0, ren_m]
            elif (al_eq(head(ins), sym("movk")) and (not (ren_m is None)) and (nth(1, ins) in ren_m)):
                return [None, None, 0, 0, ren_m]
            elif al_truthy(xa_be_a64_sw_raw1617_p(rm, def1617)):
                return [None, None, 0, 0, ren_m]
            elif (not al_truthy(xa_be_a64_sw_cs_reads_ok_r6(rm, cs_copy_m, ren_m, 19))):
                return [None, None, 0, 0, ren_m]
            elif (not al_truthy(xa_be_a64_sw_srcs_unclob_r6(rm, cs_copy_m, ren_m, written, 0))):
                return [None, None, 0, 0, ren_m]
            else:
                rw = xa_be_a64_sw_subst_r6(ins, cs_copy_m, ren_m, -1)
                rm1 = xa_be_a64_sw_ren_del_dst(ins, wm, ren_m)
                d1617 = xa_be_a64_sw_next_d1617(def1617, rm, wm)
                if al_eq(rw, sym("drop")):
                    return xa_be_a64_sw_subst_body_r6(tail(body), cs_copy_m, rm1, written, forbid_wm, d1617, acc)
                else:
                    return xa_be_a64_sw_subst_body_r6(tail(body), cs_copy_m, rm1, (written | wm), forbid_wm, d1617, cons(rw, acc))

# Forward-substitute `cs-copy-m` into a pure body while enforcing `forbid-wm` and `def1617` (compatibility wrapper).
def xa_be_a64_sw_subst_body_ex(body, cs_copy_m, written, forbid_wm, def1617, acc):
    r = xa_be_a64_sw_subst_body_r6(body, cs_copy_m, None, written, forbid_wm, def1617, acc)
    return [nth(0, r), nth(1, r), nth(2, r), nth(3, r)]

# Forward-substitute `(cs-copy-m, ren-m)` into a clean exit body.
def xa_be_a64_sw_subst_exit_body(body, cs_copy_m, written, def1617, acc):
    r = xa_be_a64_sw_subst_body_r6(body, cs_copy_m, None, written, 536608768, def1617, acc)
    return cons(nth(0, r), nth(1, r))

# Verify no `cs` register in `19..25` read by `rmask` maps to a source register already overwritten in `written`.
def xa_be_a64_sw_cs_srcs_unclob_p(rmask, cs_copy_m, written, r):
    return xa_be_a64_sw_srcs_unclob_r6(rmask, cs_copy_m, None, written, r)

# Build a flat direct exit stub instruction list for `'ret`/`'tail`/`'trap` under `(cs-copy-m, ren-m, written, def1617)`.
# Protects live renamed temp registers in `ren-m` and restores any remaining renamed `x0..x7` before exiting.
def xa_be_a64_sw_build_direct_stub(eb, cs_copy_m, ren_m, written, def1617):
    tr_mask = (
        0
        if ((ren_m is None) or al_num_eq(al_len(ren_m), 0))
        else xa_be_a64_sw_ren_tr_mask(map_keys(ren_m), ren_m, 0)
    )
    sb = xa_be_a64_sw_subst_body_r6(nth(1, eb), cs_copy_m, ren_m, written, (536608768 | tr_mask), def1617, None)
    if (not al_truthy(nth(0, sb))):
        return None
    else:
        kind = nth(0, eb)
        arg = nth(2, eb)
        mvclr = nth(3, eb)
        rm_after = nth(4, sb)
        ex_rest = (
            None
            if ((rm_after is None) or al_num_eq(al_len(rm_after), 0))
            else xa_be_a64_sw_exit_ren_restores(map_keys(rm_after), rm_after, (mvclr if al_eq(kind, sym("ret")) else None), None)
        )
        body = (nth(1, sb) if (ex_rest is None) else xa_append_fast(nth(1, sb), ex_rest))
        __xar_case_k = kind
        if al_equal(__xar_case_k, sym("ret")):
            return xa_append_fast(
                body,
                ([[sym("str-x"), 31, 28, 224], [sym("ret")]] if al_truthy(mvclr) else [[sym("ret")]])
            )
        elif al_equal(__xar_case_k, sym("tail")):
            return xa_append_fast(body, [[sym("b"), arg]])
        elif al_equal(__xar_case_k, sym("trap")):
            return xa_append_fast(
                body,
                [[sym("stp-pre"), 29, 30, 31, -2], [sym("mov-rr"), 29, 31], [sym("bl"), arg], [sym("brk"), 0]]
            )
        else:
            return None

# Validate and substitute flat `steps` (each targeting a direct exit) under `(cs-copy-m, ren-m, def1617)`.
def xa_be_a64_sw_build_flat_steps(steps, cs_copy_m, ren_m, def1617, acc):
    if (steps is None):
        return reverse(acc)
    else:
        st = head(steps)
        chk = nth(0, st)
        br_ins = nth(1, st)
        teb = nth(2, st)
        sb = xa_be_a64_sw_subst_body_r6(chk, cs_copy_m, ren_m, 0, 536870911, def1617, None)
        if (not al_truthy(nth(0, sb))):
            return None
        else:
            bi = xa_be_a64_sw_br_info(br_ins)
            rr = nth(1, bi)
            br_ok = (True if (rr < 0) else (None if al_truthy(xa_be_a64_sw_br_raw1617_p(rr, def1617)) else ((al_bool((rr in cs_copy_m)) or al_bool((rr in ren_m))) if ((rr >= 19) and (rr <= 25)) else True)))
            if (not al_truthy(br_ok)):
                return None
            else:
                br_rw = xa_be_a64_sw_subst_r6(br_ins, cs_copy_m, ren_m, -1)
                tstub = xa_be_a64_sw_build_direct_stub(teb, cs_copy_m, ren_m, 0, def1617)
                if (tstub is None):
                    return None
                else:
                    return xa_be_a64_sw_build_flat_steps(tail(steps), cs_copy_m, ren_m, def1617, cons([nth(1, sb), br_rw, tstub], acc))

# Validate and substitute `steps` of an `'inv-split` spec (targeting direct or `'exit2` exits) under `(cs-copy-m, ren-m, def1617)`.
def xa_be_a64_sw_build_steps(steps, cs_copy_m, ren_m, def1617, acc):
    if (steps is None):
        return reverse(acc)
    else:
        st = head(steps)
        chk = nth(0, st)
        br_ins = nth(1, st)
        teb = nth(2, st)
        sb = xa_be_a64_sw_subst_body_r6(chk, cs_copy_m, ren_m, 0, 536870911, def1617, None)
        if (not al_truthy(nth(0, sb))):
            return None
        else:
            bi = xa_be_a64_sw_br_info(br_ins)
            rr = nth(1, bi)
            br_ok = (True if (rr < 0) else (None if al_truthy(xa_be_a64_sw_br_raw1617_p(rr, def1617)) else ((al_bool((rr in cs_copy_m)) or al_bool((rr in ren_m))) if ((rr >= 19) and (rr <= 25)) else True)))
            if (not al_truthy(br_ok)):
                return None
            else:
                br_rw = xa_be_a64_sw_subst_r6(br_ins, cs_copy_m, ren_m, -1)
                tstub = (
                    (
                        lambda s2, f2:
                            (None if ((s2 is None) or (f2 is None)) else [sym("exit2"), s2, f2])
                    )(xa_be_a64_sw_build_flat_steps(nth(1, teb), cs_copy_m, ren_m, def1617, None), xa_be_a64_sw_build_direct_stub(nth(2, teb), cs_copy_m, ren_m, 0, def1617))
                    if al_eq(nth(0, teb), sym("exit2"))
                    else xa_be_a64_sw_build_direct_stub(teb, cs_copy_m, ren_m, 0, def1617)
                )
                if (tstub is None):
                    return None
                else:
                    return xa_be_a64_sw_build_steps(tail(steps), cs_copy_m, ren_m, def1617, cons([nth(1, sb), br_rw, tstub], acc))

# Materialize a frameless exit stub (flat list, `'split`, `'exit2`, or `'inv-split`) under `(cs-copy-m, ren-m, forbid-wm, restore-movs, def1617)`.
def xa_be_a64_sw_build_stub_r6(eb, cs_copy_m, ren_m, forbid_wm, restore_movs, def1617):
    kind = nth(0, eb)
    if al_eq(kind, sym("split")):
        chk_body = nth(1, eb)
        br_ins = nth(2, eb)
        lfrm = nth(3, eb)
        inner_eb = nth(4, eb)
        sb1 = xa_be_a64_sw_subst_body_r6(chk_body, cs_copy_m, ren_m, 0, forbid_wm, def1617, None)
        if (not al_truthy(nth(0, sb1))):
            return None
        else:
            chk_rw = nth(1, sb1)
            w1 = nth(2, sb1)
            d1617 = nth(3, sb1)
            rm1 = nth(4, sb1)
            bi = xa_be_a64_sw_br_info(br_ins)
            rr = nth(1, bi)
            br_ok = (True if (rr < 0) else (None if al_truthy(xa_be_a64_sw_br_raw1617_p(rr, d1617)) else ((
                (al_bool((rr in cs_copy_m)) or al_bool((rr in rm1))) and
                al_bool(al_num_eq((w1 & al_wrap((1 << (xa_be_a64_sw_map_src(rr, cs_copy_m, rm1) & 63)))), 0))
            ) if ((rr >= 19) and (rr <= 25)) else True)))
            if (not al_truthy(br_ok)):
                return None
            else:
                br_rw = xa_be_a64_sw_subst_r6(br_ins, cs_copy_m, rm1, -1)
                istub = xa_be_a64_sw_build_direct_stub(inner_eb, cs_copy_m, rm1, w1, d1617)
                if (istub is None):
                    return None
                else:
                    return [sym("split"), chk_rw, br_rw, lfrm, istub, restore_movs]
    elif al_eq(kind, sym("exit2")):
        sts = xa_be_a64_sw_build_flat_steps(nth(1, eb), cs_copy_m, ren_m, def1617, None)
        ft = xa_be_a64_sw_build_direct_stub(nth(2, eb), cs_copy_m, ren_m, 0, def1617)
        if ((sts is None) or (ft is None)):
            return None
        else:
            return [sym("exit2"), sts, ft]
    elif al_eq(kind, sym("inv-split")):
        sts = xa_be_a64_sw_build_steps(nth(2, eb), cs_copy_m, ren_m, def1617, None)
        if (sts is None):
            return None
        else:
            return [sym("inv-split"), nth(1, eb), sts, restore_movs]
    else:
        return xa_be_a64_sw_build_direct_stub(eb, cs_copy_m, ren_m, 0, def1617)

# Materialize a frameless exit stub (compatibility wrapper without rename map).
def xa_be_a64_sw_build_stub(eb, cs_copy_m, forbid_wm, sunk_movs, def1617):
    return xa_be_a64_sw_build_stub_r6(eb, cs_copy_m, None, forbid_wm, reverse(sunk_movs), def1617)

# Strictly single-block proof that scratch `r` (`x16`/`x17`) is overwritten before being read in `xs` (never crosses labels/branches).
def xa_be_a64_sw_scratch_dead_p(xs, r, fuel):
    if ((xs is None) or (fuel <= 0)):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        if al_truthy(xa_be_a64_peep_kills_gpr_p(ins, r)):
            return True
        elif al_eq(op, sym("ret")):
            return True
        elif (al_eq(op, sym("lbl")) or
            al_eq(op, sym("b")) or
            al_eq(op, sym("b-far")) or
            al_eq(op, sym("bcond")) or
            al_eq(op, sym("bcond-far")) or
            al_eq(op, sym("cbz")) or
            al_eq(op, sym("cbnz")) or
            al_eq(op, sym("tbz")) or
            al_eq(op, sym("tbnz")) or
            al_eq(op, sym("br")) or
            al_eq(op, sym("bl")) or
            al_eq(op, sym("blr"))):
            return None
        elif al_truthy(xa_be_a64_peep_not_reads_gpr_p(ins, r)):
            return xa_be_a64_sw_scratch_dead_p(tail(xs), r, al_wrap((fuel - 1)))
        else:
            return None

# Scan the entry prefix of `rest` for the longest hoistable cut with at least one `'ret`/`'tail`/`'split`/`'exit2`/`'inv-split`
# exit, supporting guaranteed-dead scratch temp renaming (`x10..x15, x8`), up to 2 framed-target prefix branches,
# and crossing at most one cold-branch join `(lbl L_join)` after `nfr >= 1` (keeping `(lbl L_join)` intact in framed body).
# `st` is `(vec full-rest clean-m allow-fr x16-ok x17-ok pro-len)`.
def xa_be_a64_sw_scan_prefix_r6(xs, st, cs_copy_m, ren_m, sunk_movs, forbid_wm, written, dirty1617, def1617, nfr, join_lbl, join_rev, pfx_acc, has_real, best):
    if (xs is None):
        return best
    else:
        full_rest = al_at(st, 0)
        clean_m = al_at(st, 1)
        allow_fr = al_at(st, 2)
        x16_ok = al_at(st, 3)
        x17_ok = al_at(st, 4)
        pro_len = al_at(st, 5)
        ins = head(xs)
        r1 = tail(xs)
        op = head(ins)
        bi = xa_be_a64_sw_br_info(ins)
        jrev1 = (None if (join_lbl is None) else cons(ins, join_rev))
        if (((nfr >= 1) or (al_truthy(allow_fr) and (pro_len >= 6))) and
            (join_lbl is None) and
            al_eq(op, sym("lbl")) and
            al_truthy(xa_be_a64_peep_local_lbl_p(nth(1, ins)))):
            return xa_be_a64_sw_scan_prefix_r6(r1, st, cs_copy_m, ren_m, sunk_movs, forbid_wm, written, dirty1617, def1617, nfr, nth(1, ins), [ins], pfx_acc, has_real, best)
        elif (not (bi is None)):
            rr = nth(1, bi)
            tgt = nth(2, bi)
            eb = clean_m.get(tgt)
            rr_ok = (
                al_bool((not al_truthy(xa_be_a64_sw_br_raw1617_p(rr, def1617)))) and
                (
                    al_bool((rr < 19)) or
                    (al_bool((rr > 25)) or (al_bool((rr in cs_copy_m)) or al_bool((rr in ren_m))))
                )
            )
            ren_movs = (
                None
                if al_num_eq(al_len(ren_m), 0)
                else xa_be_a64_sw_ren_restores(map_keys(ren_m), ren_m, None)
            )
            restores = xa_append_fast(reverse(sunk_movs), ren_movs)
            if (not al_truthy(rr_ok)):
                return best
            elif ((not (eb is None)) and ((pro_len >= 6) or (al_num_eq(nfr, 0) and al_num_eq(al_len(ren_m), 0)))):
                stub = xa_be_a64_sw_build_stub_r6(eb, cs_copy_m, ren_m, forbid_wm, restores, def1617)
                if (stub is None):
                    return best
                else:
                    br_rw = xa_be_a64_sw_subst_r6(ins, cs_copy_m, ren_m, -1)
                    pfx1 = cons([sym("sw-br"), br_rw, tgt, stub], pfx_acc)
                    hr1 = (has_real if al_truthy(has_real) else al_bool((not al_eq(nth(0, eb), sym("trap")))))
                    ok1617 = (
                        (True if al_num_eq((dirty1617 & 2), 0) else xa_be_a64_sw_scratch_dead_p(r1, 17, 10))
                        if al_truthy((
                            True
                            if al_num_eq((dirty1617 & 1), 0)
                            else al_or(
                                xa_be_a64_sw_scratch_dead_p(r1, 16, 10),
                                lambda: xa_be_a64_peep_x16_dead_tail_p(r1, x16_ok, 12)
                            )
                        ))
                        else None
                    )
                    nbest = (
                        [pfx1, restores, r1, join_lbl, (None if (join_lbl is None) else reverse(jrev1))]
                        if (al_truthy(hr1) and
                            al_truthy(ok1617) and
                            ((join_lbl is None) or (nfr >= 1) or (xa_list_len(jrev1) <= 12)))
                        else best
                    )
                    return xa_be_a64_sw_scan_prefix_r6(r1, st, cs_copy_m, ren_m, sunk_movs, forbid_wm, written, dirty1617, def1617, nfr, join_lbl, jrev1, pfx1, hr1, nbest)
            elif (al_truthy(allow_fr) and
                (pro_len >= 6) and
                (nfr < 2) and
                al_truthy(xa_be_a64_peep_local_lbl_p(tgt)) and
                (al_truthy(x16_ok) or al_truthy(xa_be_a64_sw_lbl_scratch_dead_p(full_rest, tgt, 16))) and
                (al_truthy(x17_ok) or al_truthy(xa_be_a64_sw_lbl_scratch_dead_p(full_rest, tgt, 17)))):
                br_rw = xa_be_a64_sw_subst_r6(ins, cs_copy_m, ren_m, -1)
                pfx1 = cons([sym("sw-br"), br_rw, tgt, [sym("framed"), tgt, restores]], pfx_acc)
                return xa_be_a64_sw_scan_prefix_r6(r1, st, cs_copy_m, ren_m, sunk_movs, forbid_wm, written, dirty1617, def1617, al_wrap((nfr + 1)), join_lbl, jrev1, pfx1, has_real, best)
            else:
                return best
        elif (al_num_eq(nfr, 0) and
            (join_lbl is None) and
            al_eq(op, sym("mov-rr")) and
            (nth(1, ins) >= 19) and
            (nth(1, ins) <= 25) and
            (nth(2, ins) >= 0) and
            (nth(2, ins) <= 7) and
            (not (nth(1, ins) in cs_copy_m)) and
            (not (nth(1, ins) in ren_m)) and
            (not (nth(2, ins) in ren_m)) and
            al_num_eq((written & al_wrap((1 << (nth(2, ins) & 63)))), 0)):
            return xa_be_a64_sw_scan_prefix_r6(r1, st, map_put(cs_copy_m, nth(1, ins), nth(2, ins)), ren_m, cons(ins, sunk_movs), (forbid_wm | al_wrap((1 << (nth(2, ins) & 63)))), written, dirty1617, def1617, nfr, join_lbl, jrev1, pfx_acc, has_real, best)
        else:
            pi = xa_be_a64_sw_pure_info(ins)
            if ((pi is None) or
                al_truthy(xa_be_a64_sw_raw1617_p(head(pi), def1617)) or
                (not al_num_eq((head(pi) & (64768 & (536870911 ^ written))), 0)) or
                (not al_truthy(xa_be_a64_sw_cs_reads_ok_r6(head(pi), cs_copy_m, ren_m, 19)))):
                return best
            else:
                rm = head(pi)
                wm = tail(pi)
                if al_num_eq((wm & forbid_wm), 0):
                    rw = xa_be_a64_sw_subst_r6(ins, cs_copy_m, ren_m, -1)
                    rm1 = xa_be_a64_sw_ren_del_dst(ins, wm, ren_m)
                    d16 = (1 if (not al_num_eq((wm & 65536), 0)) else 0)
                    d17 = (2 if (not al_num_eq((wm & 131072), 0)) else 0)
                    nd = (dirty1617 | (d16 | d17))
                    def1617n = xa_be_a64_sw_next_d1617(def1617, rm, wm)
                    return xa_be_a64_sw_scan_prefix_r6(r1, st, cs_copy_m, rm1, sunk_movs, forbid_wm, (written | wm), nd, def1617n, nfr, join_lbl, jrev1, (pfx_acc if al_eq(rw, sym("drop")) else cons(rw, pfx_acc)), has_real, best)
                elif ((pro_len >= 6) and
                    (not al_eq(op, sym("movk"))) and
                    (not al_eq(op, sym("ldp-off"))) and
                    al_truthy((
                        lambda d:
                            (
                                ((al_bool((d >= 0)) and al_bool((d <= 7))) or (al_bool((d >= 19)) and al_bool((d <= 25)))) and
                                al_bool((not (d in cs_copy_m)))
                            )
                    )(nth(1, ins)))):
                    d = nth(1, ins)
                    tr = (
                        ren_m.get(d)
                        if (d in ren_m)
                        else xa_be_a64_sw_pick_ren([10, 11, 12, 13, 14, 15, 8], (written | forbid_wm))
                    )
                    if (tr < 0):
                        return best
                    else:
                        rw = xa_be_a64_sw_subst_r6(ins, cs_copy_m, ren_m, tr)
                        tbit = al_wrap((1 << (tr & 63)))
                        return xa_be_a64_sw_scan_prefix_r6(r1, st, cs_copy_m, map_put(ren_m, d, tr), sunk_movs, (forbid_wm | tbit), (written | tbit), dirty1617, def1617, nfr, join_lbl, jrev1, (pfx_acc if al_eq(rw, sym("drop")) else cons(rw, pfx_acc)), has_real, best)
                else:
                    return best

# Emit flat guard-branch steps `(list chk-rw br-rw direct-stub)` for an `'exit2` block (strictly tail-recursive).
def xa_be_a64_sw_emit_flat_steps(steps, cmod, body_acc, stubs_acc):
    if (steps is None):
        return [body_acc, stubs_acc, cmod]
    else:
        st = head(steps)
        lp = xa_cmod_label(".Lsw_", cmod)
        tlbl = head(lp)
        sa1 = xa_rev_prepend(nth(2, st), cons([sym("lbl"), tlbl], stubs_acc))
        return xa_be_a64_sw_emit_flat_steps(tail(steps), tail(lp), cons(xa_be_a64_sw_retarget_br(nth(1, st), tlbl), xa_rev_prepend(nth(0, st), body_acc)), sa1)

# Emit guard-branch steps `(list chk-rw br-rw target-stub)` for `'exit2` / `'inv-split` with stub deduplication.
def xa_be_a64_sw_emit_steps(steps, pro, cmod, seen_m, body_acc, stubs_acc):
    if (steps is None):
        return [body_acc, stubs_acc, cmod]
    else:
        st = head(steps)
        chk = nth(0, st)
        br_ins = nth(1, st)
        tstub = nth(2, st)
        if (tstub in seen_m):
            return xa_be_a64_sw_emit_steps(tail(steps), pro, cmod, seen_m, cons(xa_be_a64_sw_retarget_br(br_ins, seen_m.get(tstub)), xa_rev_prepend(chk, body_acc)), stubs_acc)
        else:
            lp = xa_cmod_label(".Lsw_", cmod)
            tlbl = head(lp)
            cmod1 = tail(lp)
            seen1 = map_put(seen_m, tstub, tlbl)
            if (pairp(tstub) and al_eq(head(tstub), sym("exit2"))):
                sub = xa_be_a64_sw_emit_flat_steps(nth(1, tstub), cmod1, [[sym("lbl"), tlbl]], stubs_acc)
                st1 = xa_rev_prepend(nth(2, tstub), nth(0, sub))
                sa1 = xa_append_fast(st1, nth(1, sub))
                return xa_be_a64_sw_emit_steps(tail(steps), pro, nth(2, sub), seen1, cons(xa_be_a64_sw_retarget_br(br_ins, tlbl), xa_rev_prepend(chk, body_acc)), sa1)
            else:
                sa1 = xa_rev_prepend(tstub, cons([sym("lbl"), tlbl], stubs_acc))
                return xa_be_a64_sw_emit_steps(tail(steps), pro, cmod1, seen1, cons(xa_be_a64_sw_retarget_br(br_ins, tlbl), xa_rev_prepend(chk, body_acc)), sa1)

# Replace the branch target label in a conditional branch instruction (`bcond`/`cbz`/`cbnz`/`tbz`/`tbnz`).
def xa_be_a64_sw_retarget_br(br_ins, new_lbl):
    __xar_case_k = head(br_ins)
    if al_equal(__xar_case_k, sym("bcond")) or al_equal(__xar_case_k, sym("cbz")) or al_equal(__xar_case_k, sym("cbnz")):
        return [head(br_ins), nth(1, br_ins), new_lbl]
    elif al_equal(__xar_case_k, sym("tbz")) or al_equal(__xar_case_k, sym("tbnz")):
        return [head(br_ins), nth(1, br_ins), nth(2, br_ins), new_lbl]
    else:
        return br_ins

# Return the 128-bit half vector type for a 32-byte vector type `(vec E 2*N)`, or nil for any other type.
# local
def xa_be_a64_w256_half_ty(ty):
    if (pairp(ty) and al_eq(head(ty), sym("vec"))):
        vi = xa_be_a64_vec_info(ty)
        n = nth(1, vi)
        if (al_num_eq(nth(3, vi), 32) and (n >= 2) and al_num_eq((n & 1), 0)):
            return [sym("vec"), nth(0, vi), (n >> 1)]
        else:
            return None
    else:
        return None

# True when `op` is a binary vector opcode legalized lane-wise by splitting into two 128-bit NEON ops.
# local
def xa_be_a64_w256_bin_p(op):
    return (
        al_equal(op, "v.add") or
        (
            al_equal(op, "v.sub") or
            (
                al_equal(op, "v.mul") or
                (
                    al_equal(op, "v.div") or
                    (
                        al_equal(op, "v.xor") or
                        (
                            al_equal(op, "v.or") or
                            (al_equal(op, "v.and") or (al_equal(op, "v.min") or al_equal(op, "v.max")))
                        )
                    )
                )
            )
        )
    )

# True when no block parameter in `ps` carries a vector type wider than 16 bytes.
# local
def xa_be_a64_w256_params_ok_p(ps):
    if (ps is None):
        return True
    elif al_truthy(xa_be_a64_v_wide_ty_p(nth(1, head(ps)))):
        return None
    else:
        return xa_be_a64_w256_params_ok_p(tail(ps))

# True when all operands `ops` (flattened through `blk-ref` and `sw-arm`) are non-wide (`<= 16B` type).
# local
def xa_be_a64_w256_ops_narrow_p(ops, valtbl):
    if (not pairp(ops)):
        return True
    else:
        op = head(ops)
        tag = (xa_air_v_op_tag(op) if pairp(op) else None)
        if (al_eq(tag, sym("imm-type")) and al_truthy(xa_be_a64_v_wide_ty_p(xa_air_v_op_arg1(op)))):
            return None
        elif (al_eq(tag, sym("var")) and al_truthy(xa_be_a64_v_wide_ty_p(xa_air_v_op_type(op, valtbl)))):
            return None
        elif al_eq(tag, sym("blk-ref")):
            return xa_be_a64_w256_ops_narrow_p(append(nth(2, op), tail(ops)), valtbl)
        elif al_eq(tag, sym("sw-arm")):
            return xa_be_a64_w256_ops_narrow_p(cons(nth(2, op), tail(ops)), valtbl)
        else:
            return xa_be_a64_w256_ops_narrow_p(tail(ops), valtbl)

# True when operand `op` is a variable whose declared type in `valtbl` equals `ty`.
# local
def xa_be_a64_w256_var_ty_p(op, ty, valtbl):
    return (
        (
            xa_air_type_eq_p(xa_air_v_op_type(op, valtbl), ty)
            if al_eq(xa_air_v_op_tag(op), sym("var"))
            else None
        )
        if pairp(op)
        else None
    )

# True when instruction `ins` either uses no wide vector or is a legalizable 32-byte vector instruction.
# local
def xa_be_a64_w256_inst_ok_p(ins, valtbl):
    op = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
    ds = xa_air_inst_dsts(ins)
    args = xa_air_inst_args(ins)
    d0 = (head(ds) if (pairp(ds) and (tail(ds) is None)) else None)
    dty = (None if (d0 is None) else xa_air_v_dst_type(d0))
    has_w = al_or(xa_be_a64_v_wide_ty_p(dty), lambda: xa_be_a64_v_wide_ops_p(args, valtbl))
    if al_equal(op, "v.zeroupper"):
        return (al_bool((ds is None)) and al_bool((args is None)))
    elif (not al_truthy(has_w)):
        return True
    elif al_equal(op, "v.broadcast"):
        hty = xa_be_a64_w256_half_ty(dty)
        has_t = (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")))
        rem = (tail(args) if al_truthy(has_t) else args)
        return (
            al_bool((not (hty is None))) and
            (
                al_bool(al_num_eq(xa_list_len(rem), 1)) and
                al_bool((not al_truthy(xa_be_a64_v_wide_ops_p(rem, valtbl))))
            )
        )
    elif al_equal(op, "v.load"):
        hty = xa_be_a64_w256_half_ty(dty)
        has_t = (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")))
        rem = (tail(args) if al_truthy(has_t) else args)
        return (
            al_bool((not (hty is None))) and
            (
                al_bool(al_num_eq(xa_list_len(rem), 2)) and
                al_bool((not al_truthy(xa_be_a64_v_wide_ops_p(rem, valtbl))))
            )
        )
    elif al_equal(op, "v.store"):
        has_t = (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")))
        rem = (tail(args) if al_truthy(has_t) else args)
        vty = (xa_air_v_op_arg1(head(args)) if al_truthy(has_t) else (xa_air_v_op_type(nth(2, rem), valtbl) if (xa_list_len(rem) >= 3) else None))
        return (
            (
                (
                    (
                        al_bool((not al_truthy(xa_be_a64_v_wide_ops_p([nth(0, rem), nth(1, rem)], valtbl))))
                        if al_truthy(xa_be_a64_w256_var_ty_p(nth(2, rem), vty, valtbl))
                        else None
                    )
                    if al_num_eq(xa_list_len(rem), 3)
                    else None
                )
                if (not (xa_be_a64_w256_half_ty(vty) is None))
                else None
            )
            if (ds is None)
            else None
        )
    elif al_equal(op, "v.sqrt"):
        return (
            (
                xa_be_a64_w256_var_ty_p(nth(0, args), dty, valtbl)
                if al_num_eq(xa_list_len(args), 1)
                else None
            )
            if (not (xa_be_a64_w256_half_ty(dty) is None))
            else None
        )
    elif al_truthy(xa_be_a64_w256_bin_p(op)):
        return (
            (
                (
                    xa_be_a64_w256_var_ty_p(nth(1, args), dty, valtbl)
                    if al_truthy(xa_be_a64_w256_var_ty_p(nth(0, args), dty, valtbl))
                    else None
                )
                if al_num_eq(xa_list_len(args), 2)
                else None
            )
            if (not (xa_be_a64_w256_half_ty(dty) is None))
            else None
        )
    elif al_equal(op, "v.fma"):
        return (
            (
                (
                    (
                        xa_be_a64_w256_var_ty_p(nth(2, args), dty, valtbl)
                        if al_truthy(xa_be_a64_w256_var_ty_p(nth(1, args), dty, valtbl))
                        else None
                    )
                    if al_truthy(xa_be_a64_w256_var_ty_p(nth(0, args), dty, valtbl))
                    else None
                )
                if al_num_eq(xa_list_len(args), 3)
                else None
            )
            if (not (xa_be_a64_w256_half_ty(dty) is None))
            else None
        )
    else:
        return None

# Validate instructions `insts[i..n)` of one block for 256->2x128 legalization.
# local
def xa_be_a64_w256_insts_ok_p(insts, i: int, n: int, valtbl):
    if (i >= n):
        return True
    elif al_truthy(xa_be_a64_w256_inst_ok_p(al_vec_ref(insts, i), valtbl)):
        return xa_be_a64_w256_insts_ok_p(insts, al_wrap((i + 1)), n, valtbl)
    else:
        return None

# Validate all blocks `blocks[b..nb)` have narrow params/terminators and only legalizable 32-byte vector ops.
# local
def xa_be_a64_w256_blks_ok_p(blocks, b: int, nb: int, valtbl):
    if (b >= nb):
        return True
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        term = xa_air_blk_term(blk)
        if (al_truthy(xa_be_a64_w256_params_ok_p(xa_air_blk_params(blk))) and
            al_truthy(xa_be_a64_w256_insts_ok_p(insts, 0, al_len(insts), valtbl)) and
            ((term is None) or al_truthy(xa_be_a64_w256_ops_narrow_p(xa_air_term_args(term), valtbl)))):
            return xa_be_a64_w256_blks_ok_p(blocks, al_wrap((b + 1)), nb, valtbl)
        else:
            return None

# Return the upper-bound operand `lim` of the last `l.le` comparison in vector header `blk`, or nil.
# local
def xa_be_a64_w256_hdr_lim(insts, i: int, n: int, found):
    if (i >= n):
        return found
    else:
        ins = al_vec_ref(insts, i)
        op = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
        args = xa_air_inst_args(ins)
        return xa_be_a64_w256_hdr_lim(insts, al_wrap((i + 1)), n, (nth(1, args) if (al_equal(op, "l.le") and al_num_eq(xa_list_len(args), 2)) else found))

# True when two parameter lists have the exact same length and element-wise types.
# local
def xa_be_a64_w256_ptys_eq_p(p1, p2):
    if ((p1 is None) and (p2 is None)):
        return True
    elif ((p1 is None) or (p2 is None)):
        return None
    elif al_truthy(xa_air_type_eq_p(nth(1, head(p1)), nth(1, head(p2)))):
        return xa_be_a64_w256_ptys_eq_p(tail(p1), tail(p2))
    else:
        return None

# True when `vz` holds at most one `v.zeroupper` instruction and no other instruction.
# local
def xa_be_a64_w256_vz_insts_p(insts):
    n = al_len(insts)
    return (
        al_bool(al_num_eq(n, 0)) or
        (
            al_bool(al_num_eq(n, 1)) and
            al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(insts[0])), "v.zeroupper")
        )
    )

# Extract the single target `(name . args)` of a `jump` terminator, or nil.
# local
def xa_be_a64_w256_jmp_ref(blk):
    term = xa_air_blk_term(blk)
    args = (None if (term is None) else xa_air_term_args(term))
    if ((not (term is None)) and
        al_equal(xa_air_opt_licm_opstr(xa_air_term_op(term)), "jump") and
        al_num_eq(xa_list_len(args), 1) and
        al_truthy(xa_air_opt_loop_ref_p(head(args)))):
        return cons(nth(1, head(args)), nth(2, head(args)))
    else:
        return None

# True when `h2i`'s predecessors in `preds-m` are strictly `b` and at most `h2`'s single loop body `b2i`.
# local
def xa_be_a64_w256_h2_preds_ok_p(h2i: int, b: int, blocks, blkidx, preds_m):
    h2 = al_vec_ref(blocks, h2i)
    t2 = xa_air_blk_term(h2)
    a2 = (None if (t2 is None) else xa_air_term_args(t2))
    b2i = (
        blkidx.get(nth(1, nth(1, a2)))
        if ((not (t2 is None)) and
            al_equal(xa_air_opt_licm_opstr(xa_air_term_op(t2)), "br") and
            al_num_eq(xa_list_len(a2), 3) and
            al_truthy(xa_air_opt_loop_ref_p(nth(1, a2))))
        else None
    )
    ps = preds_m.get(h2i)
    return (al_equal(ps, [b]) or (numberp(b2i) and (al_equal(ps, [b, b2i]) or al_equal(ps, [b2i, b]))))

# Position index of operand `op` in header-parameter variable list `vars`, or -1 when absent.
# local
def xa_be_a64_w256_var_idx(op, vars, k: int):
    if (vars is None):
        return -1
    elif al_equal(op, head(vars)):
        return k
    else:
        return xa_be_a64_w256_var_idx(op, tail(vars), al_wrap((k + 1)))

# True when exit argument lists `as4` and `as2` pass the same header-parameter slots (position-by-position)
# or the same outside invariant operands to their shared remainder block.
# local
def xa_be_a64_w256_exits_match_p(as4, as2, h4vs, h2vs):
    if ((as4 is None) and (as2 is None)):
        return True
    elif ((as4 is None) or (as2 is None)):
        return None
    else:
        p4 = xa_be_a64_w256_var_idx(head(as4), h4vs, 0)
        p2 = xa_be_a64_w256_var_idx(head(as2), h2vs, 0)
        if al_truthy((al_bool(al_num_eq(p4, p2)) if ((p4 >= 0) or (p2 >= 0)) else al_equal(head(as4), head(as2)))):
            return xa_be_a64_w256_exits_match_p(tail(as4), tail(as2), h4vs, h2vs)
        else:
            return None

# Build renaming map `old-param-name -> (var new-param-name)` across parallel parameter lists `ps1` and `ps2`.
# local
def xa_be_a64_w256_param_vren(ps1, ps2, m):
    if ((ps1 is None) or (ps2 is None)):
        return m
    else:
        return xa_be_a64_w256_param_vren(tail(ps1), tail(ps2), map_put(m, xa_air_v_param_name(head(ps1)), [sym("var"), xa_air_v_param_name(head(ps2))]))

# True when `h4`'s parameter facts cover `h2`'s parameter facts (modulo `h2 -> h4` parameter renaming).
# local
def xa_be_a64_w256_pfacts_ok_p(p4s, p2s, vren):
    if ((p4s is None) and (p2s is None)):
        return True
    elif ((p4s is None) or (p2s is None)):
        return None
    else:
        f4 = xa_air_v_param_facts(head(p4s))
        f2 = xa_air_opt_bw_ren_facts(xa_air_v_param_facts(head(p2s)), vren, None)
        if al_truthy(xa_air_opt_licm_facts_sub_p(f2, f4)):
            return xa_be_a64_w256_pfacts_ok_p(tail(p4s), tail(p2s), vren)
        else:
            return None

# Remove `"lv-avx2"` from block attribute list `attrs`, preserving any other attributes.
# local
def xa_be_a64_w256_drop_avx2_attr(attrs, acc):
    if (attrs is None):
        return reverse(acc)
    elif al_equal(head(attrs), "lv-avx2"):
        return xa_be_a64_w256_drop_avx2_attr(tail(attrs), acc)
    else:
        return xa_be_a64_w256_drop_avx2_attr(tail(attrs), cons(head(attrs), acc))

# Validate one `lv-avx2` select block `b` (either preheader-based `p4`/`p2` or CFG-threaded directly to `h4`/`h2`):
# returns `(list b ent4 p2i h2i vzi h0nm hv h4vars mode)` (`mode`: `'direct`, `'pre2`, or `'hdr2`) or nil.
# local
def xa_be_a64_w256_one_sel(b: int, blocks, blkidx, preds_m):
    blk = al_vec_ref(blocks, b)
    term = xa_air_blk_term(blk)
    targs = (None if (term is None) else xa_air_term_args(term))
    ok0 = (
        (
            (
                (
                    xa_air_opt_loop_ref_p(nth(2, targs))
                    if al_truthy(xa_air_opt_loop_ref_p(nth(1, targs)))
                    else None
                )
                if al_num_eq(xa_list_len(targs), 3)
                else None
            )
            if al_equal(xa_air_opt_licm_opstr(xa_air_term_op(term)), "br")
            else None
        )
        if (not (term is None))
        else None
    )
    t1i = (blkidx.get(nth(1, nth(1, targs))) if al_truthy(ok0) else None)
    t2i = (blkidx.get(nth(1, nth(2, targs))) if al_truthy(ok0) else None)
    if (not (numberp(t1i) and numberp(t2i) and (not al_num_eq(t1i, t2i)))):
        return None
    else:
        a1 = nth(2, nth(1, targs))
        a2 = nth(2, nth(2, targs))
        b1 = al_vec_ref(blocks, t1i)
        b2 = al_vec_ref(blocks, t2i)
        pre_p = (
            al_bool((a1 is None)) and
            (
                al_bool((a2 is None)) and
                (
                    al_bool((xa_air_blk_params(b1) is None)) and
                    (al_bool((xa_air_blk_params(b2) is None)) and al_equal(preds_m.get(t2i), [b]))
                )
            )
        )
        j4 = (xa_be_a64_w256_jmp_ref(b1) if al_truthy(pre_p) else None)
        j2 = (xa_be_a64_w256_jmp_ref(b2) if al_truthy(pre_p) else None)
        thr_p = (
            (
                (
                    xa_be_a64_w256_h2_preds_ok_p(t2i, b, blocks, blkidx, preds_m)
                    if al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(b2), "loop-header"))
                    else None
                )
                if al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(b1), "loop-header"))
                else None
            )
            if (not al_truthy(pre_p))
            else None
        )
        h4i = (blkidx.get(head(j4)) if (not (j4 is None)) else (t1i if al_truthy(thr_p) else None))
        h2i = (blkidx.get(head(j2)) if (not (j2 is None)) else (t2i if al_truthy(thr_p) else None))
        e4 = (tail(j4) if (not (j4 is None)) else (a1 if al_truthy(thr_p) else None))
        e2 = (tail(j2) if (not (j2 is None)) else (a2 if al_truthy(thr_p) else None))
        h4 = (
            al_vec_ref(blocks, h4i)
            if (numberp(h4i) and numberp(h2i) and (not al_num_eq(h4i, h2i)))
            else None
        )
        h2 = (None if (h4 is None) else al_vec_ref(blocks, h2i))
        ht = (None if (h4 is None) else xa_air_blk_term(h4))
        ha = (None if (ht is None) else xa_air_term_args(ht))
        ht2 = (None if (h2 is None) else xa_air_blk_term(h2))
        ha2 = (None if (ht2 is None) else xa_air_term_args(ht2))
        ex2 = (
            nth(2, ha2)
            if ((not (ht2 is None)) and
                al_equal(xa_air_opt_licm_opstr(xa_air_term_op(ht2)), "br") and
                al_num_eq(xa_list_len(ha2), 3) and
                al_truthy(xa_air_opt_loop_ref_p(nth(2, ha2))))
            else None
        )
        vzi = (
            blkidx.get(nth(1, nth(2, ha)))
            if ((not (ht is None)) and
                al_equal(xa_air_opt_licm_opstr(xa_air_term_op(ht)), "br") and
                al_num_eq(xa_list_len(ha), 3) and
                al_truthy(xa_air_opt_loop_ref_p(nth(2, ha))) and
                (nth(2, nth(2, ha)) is None))
            else None
        )
        vz = (al_vec_ref(blocks, vzi) if (numberp(vzi) and al_equal(preds_m.get(vzi), [h4i])) else None)
        jvz = (
            xa_be_a64_w256_jmp_ref(vz)
            if ((not (vz is None)) and
                (xa_air_blk_params(vz) is None) and
                al_truthy(xa_be_a64_w256_vz_insts_p(xa_air_blk_insts(vz))))
            else None
        )
        if ((h2 is None) or (jvz is None)):
            return None
        else:
            lim4 = xa_be_a64_w256_hdr_lim(xa_air_blk_insts(h4), 0, al_len(xa_air_blk_insts(h4)), None)
            lim2 = xa_be_a64_w256_hdr_lim(xa_air_blk_insts(h2), 0, al_len(xa_air_blk_insts(h2)), None)
            same_lim = (al_bool((not (lim4 is None))) and al_equal(lim4, lim2))
            h4ps = xa_air_blk_params(h4)
            h2ps = xa_air_blk_params(h2)
            h4vs = xa_air_opt_loop_param_vars(h4ps, None)
            h2vs = xa_air_opt_loop_param_vars(h2ps, None)
            ex_ok = (
                (
                    xa_be_a64_w256_exits_match_p(tail(jvz), nth(2, ex2), h4vs, h2vs)
                    if al_equal(head(jvz), nth(1, ex2))
                    else None
                )
                if (not (ex2 is None))
                else None
            )
            chain_ok = (
                (
                    (
                        xa_be_a64_w256_pfacts_ok_p(h4ps, h2ps, xa_be_a64_w256_param_vren(h2ps, h4ps, {}))
                        if al_truthy(xa_be_a64_w256_ptys_eq_p(h4ps, h2ps))
                        else None
                    )
                    if al_equal(e4, e2)
                    else None
                )
                if al_truthy(ex_ok)
                else None
            )
            ent4 = nth(1, targs)
            if al_truthy(same_lim):
                return [b, ent4, (t2i if al_truthy(pre_p) else -1), h2i, vzi, head(jvz), tail(jvz), h4vs, sym("direct")]
            elif al_truthy(chain_ok):
                return [
                    b,
                    ent4,
                    (t2i if al_truthy(pre_p) else -1),
                    h2i,
                    vzi,
                    head(jvz),
                    tail(jvz),
                    h4vs,
                    (sym("pre2") if al_truthy(pre_p) else sym("hdr2"))
                ]
            else:
                return None

# Collect validated `lv-avx2` select plans across `blocks[b..nb)`, returning `'bad` on any malformed select.
# local
def xa_be_a64_w256_sels(blocks, blkidx, preds_m, b: int, nb: int, acc):
    if (b >= nb):
        return reverse(acc)
    elif al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_vec_ref(blocks, b)), "lv-avx2")):
        s = xa_be_a64_w256_one_sel(b, blocks, blkidx, preds_m)
        if (s is None):
            return sym("bad")
        else:
            return xa_be_a64_w256_sels(blocks, blkidx, preds_m, al_wrap((b + 1)), nb, cons(s, acc))
    else:
        return xa_be_a64_w256_sels(blocks, blkidx, preds_m, al_wrap((b + 1)), nb, acc)

# Apply the CFG updates for each validated select plan into `bmap` (id -> blk), returning `(bmap . taken)`.
# local
def xa_be_a64_w256_apply_cfg(sels, blocks, valtbl, bmap, taken):
    if (sels is None):
        return cons(bmap, taken)
    else:
        s = head(sels)
        b = nth(0, s)
        ent4 = nth(1, s)
        p2i = nth(2, s)
        h2i = nth(3, s)
        vzi = nth(4, s)
        h0nm = nth(5, s)
        hv = nth(6, s)
        h4vs = nth(7, s)
        mode = nth(8, s)
        sblk = al_vec_ref(blocks, b)
        h2blk = al_vec_ref(blocks, h2i)
        h2nm = xa_air_blk_name(h2blk)
        vzblk = al_vec_ref(blocks, vzi)
        nsblk = xa_air_mk_blk(
            xa_air_blk_id(sblk),
            xa_air_blk_name(sblk),
            xa_air_blk_params(sblk),
            xa_air_blk_insts(sblk),
            xa_air_opt_loop_jump(ent4),
            xa_be_a64_w256_drop_avx2_attr(xa_air_blk_attrs(sblk), None)
        )
        vref = ([sym("blk-ref"), xa_air_blk_name(al_vec_ref(blocks, p2i)), h4vs] if al_eq(mode, sym("pre2")) else ([sym("blk-ref"), h2nm, h4vs] if al_eq(mode, sym("hdr2")) else [sym("blk-ref"), h0nm, hv]))
        nvz = xa_air_mk_blk(
            xa_air_blk_id(vzblk),
            xa_air_blk_name(vzblk),
            None,
            [],
            xa_air_opt_loop_jump(vref),
            xa_air_blk_attrs(vzblk)
        )
        bm1 = map_put(map_put(bmap, b, nsblk), vzi, nvz)
        if (not al_eq(mode, sym("pre2"))):
            return xa_be_a64_w256_apply_cfg(tail(sels), blocks, valtbl, bm1, taken)
        else:
            p2blk = al_vec_ref(blocks, p2i)
            h2ps = xa_air_blk_params(h2blk)
            rn = xa_be_a64_w256_fresh_params(h2ps, valtbl, taken, None)
            p2ps = head(rn)
            p2vs = xa_air_opt_loop_param_vars(p2ps, None)
            np2 = xa_air_mk_blk(
                xa_air_blk_id(p2blk),
                xa_air_blk_name(p2blk),
                p2ps,
                xa_air_blk_insts(p2blk),
                xa_air_opt_loop_jump([sym("blk-ref"), h2nm, p2vs]),
                xa_air_blk_attrs(p2blk)
            )
            return xa_be_a64_w256_apply_cfg(tail(sels), blocks, valtbl, map_put(bm1, p2i, np2), tail(rn))

# Allocate fresh parameter names matching parameter list `ps`, renaming intra-list `len-of` facts: returns `(new-params . taken)`.
# local
def xa_be_a64_w256_fresh_params(ps, valtbl, taken, acc):
    r = xa_be_a64_w256_fresh_names(ps, valtbl, taken, {}, None)
    vren = nth(0, r)
    rps = xa_air_opt_bw_ren_defs(ps, vren, None)
    return cons(rps, nth(1, r))

# Allocate one fresh `a64w_p_*` name per param in `ps`, populating `vren` (`old -> (var new)`): returns `(vren taken)`.
# local
def xa_be_a64_w256_fresh_names(ps, valtbl, taken, vren, acc):
    if (ps is None):
        return [vren, taken]
    else:
        p = head(ps)
        nm = xa_air_opt_licm_fresh("a64w_p", "_", 0, valtbl, taken)
        return xa_be_a64_w256_fresh_names(tail(ps), valtbl, map_put(taken, nm, True), map_put(vren, xa_air_v_param_name(p), [sym("var"), nm]), cons(nm, acc))

# Emit or reuse `off + 16` for a paired 128-bit load/store: returns `(list off2 insts-rev offm taken)`.
# local
def xa_be_a64_w256_off16(off, valtbl, insts_rev, offm, taken):
    if (pairp(off) and al_eq(xa_air_v_op_tag(off), sym("imm-i"))):
        return [[sym("imm-i"), al_wrap((xa_air_v_op_arg1(off) + 16))], insts_rev, offm, taken]
    elif (str(off) in offm):
        return [offm.get(str(off)), insts_rev, offm, taken]
    else:
        nm = xa_air_opt_licm_fresh("a64w_o", "_", 0, valtbl, taken)
        op = [sym("var"), nm]
        ins = xa_air_mk_inst([[nm, "i64"]], "l.add", [off, [sym("imm-i"), 16]], None, None, None)
        return [op, cons(ins, insts_rev), map_put(offm, str(off), op), map_put(taken, nm, True)]

# Lookup wide variable pair `(lo . hi)` in `wmap` for operand `op`, or nil if missing.
# local
def xa_be_a64_w256_get(op, wmap):
    if (pairp(op) and al_eq(xa_air_v_op_tag(op), sym("var")) and (xa_air_v_op_arg1(op) in wmap)):
        return wmap.get(xa_air_v_op_arg1(op))
    else:
        return None

# Split one instruction `ins` into 128-bit NEON equivalents: returns `(list insts-rev wmap offm taken)` or nil.
# local
def xa_be_a64_w256_split_one(ins, valtbl, insts_rev, wmap, offm, taken):
    op = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
    ds = xa_air_inst_dsts(ins)
    args = xa_air_inst_args(ins)
    d0 = (head(ds) if pairp(ds) else None)
    dnm = ("" if (d0 is None) else xa_air_v_dst_name(d0))
    dty = (None if (d0 is None) else xa_air_v_dst_type(d0))
    has_w = al_or(xa_be_a64_v_wide_ty_p(dty), lambda: xa_be_a64_v_wide_ops_p(args, valtbl))
    if al_equal(op, "v.zeroupper"):
        return [insts_rev, wmap, offm, taken]
    elif (not al_truthy(has_w)):
        return [cons(ins, insts_rev), wmap, offm, taken]
    elif al_equal(op, "v.broadcast"):
        hty = xa_be_a64_w256_half_ty(dty)
        has_t = (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")))
        src = (nth(1, args) if al_truthy(has_t) else head(args))
        n0 = xa_air_opt_licm_fresh("a64w_b", "_", 0, valtbl, taken)
        i0 = xa_air_mk_inst([[n0, hty]], "v.broadcast", [[sym("imm-type"), hty], src], None, None, None)
        v0 = [sym("var"), n0]
        return [cons(i0, insts_rev), map_put(wmap, dnm, cons(v0, v0)), offm, map_put(taken, n0, True)]
    elif al_equal(op, "v.load"):
        hty = xa_be_a64_w256_half_ty(dty)
        has_t = (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")))
        rem = (tail(args) if al_truthy(has_t) else args)
        base = nth(0, rem)
        off = nth(1, rem)
        o16 = xa_be_a64_w256_off16(off, valtbl, insts_rev, offm, taken)
        n0 = xa_air_opt_licm_fresh("a64w_l", "_", 0, valtbl, nth(3, o16))
        t1 = map_put(nth(3, o16), n0, True)
        n1 = xa_air_opt_licm_fresh("a64w_h", "_", 0, valtbl, t1)
        i0 = xa_air_mk_inst([[n0, hty]], "v.load", [[sym("imm-type"), hty], base, off], None, None, None)
        i1 = xa_air_mk_inst([[n1, hty]], "v.load", [[sym("imm-type"), hty], base, nth(0, o16)], None, None, None)
        return [
            cons(i1, cons(i0, nth(1, o16))),
            map_put(wmap, dnm, cons([sym("var"), n0], [sym("var"), n1])),
            nth(2, o16),
            map_put(t1, n1, True)
        ]
    elif al_equal(op, "v.store"):
        has_t = (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")))
        rem = (tail(args) if al_truthy(has_t) else args)
        vty = (xa_air_v_op_arg1(head(args)) if al_truthy(has_t) else xa_air_v_op_type(nth(2, rem), valtbl))
        hty = xa_be_a64_w256_half_ty(vty)
        vh = xa_be_a64_w256_get(nth(2, rem), wmap)
        if (vh is None):
            return None
        else:
            base = nth(0, rem)
            off = nth(1, rem)
            o16 = xa_be_a64_w256_off16(off, valtbl, insts_rev, offm, taken)
            i0 = xa_air_mk_inst(None, "v.store", [[sym("imm-type"), hty], base, off, head(vh)], None, None, None)
            i1 = xa_air_mk_inst(
                None,
                "v.store",
                [[sym("imm-type"), hty], base, nth(0, o16), tail(vh)],
                None,
                None,
                None
            )
            return [cons(i1, cons(i0, nth(1, o16))), wmap, nth(2, o16), nth(3, o16)]
    else:
        return xa_be_a64_w256_split_alu(op, dnm, dty, args, valtbl, insts_rev, wmap, offm, taken)

# Split a wide unary (`v.sqrt`), binary (`v.add`..`v.max`), or ternary (`v.fma`) op into two 128-bit NEON ops.
# local
def xa_be_a64_w256_split_alu(op, dnm, dty, args, valtbl, insts_rev, wmap, offm, taken):
    hty = xa_be_a64_w256_half_ty(dty)
    a = xa_be_a64_w256_get(nth(0, args), wmap)
    b = (xa_be_a64_w256_get(nth(1, args), wmap) if (xa_list_len(args) >= 2) else None)
    c = (xa_be_a64_w256_get(nth(2, args), wmap) if (xa_list_len(args) >= 3) else None)
    ok = (al_bool((not (a is None))) if al_equal(op, "v.sqrt") else ((al_bool((not (a is None))) and (al_bool((not (b is None))) and al_bool((not (c is None))))) if al_equal(op, "v.fma") else (al_bool((not (a is None))) and al_bool((not (b is None))))))
    if ((hty is None) or (not al_truthy(ok))):
        return None
    else:
        n0 = xa_air_opt_licm_fresh("a64w_l", "_", 0, valtbl, taken)
        t1 = map_put(taken, n0, True)
        n1 = xa_air_opt_licm_fresh("a64w_h", "_", 0, valtbl, t1)
        a0 = ([head(a)] if al_equal(op, "v.sqrt") else ([head(a), head(b), head(c)] if al_equal(op, "v.fma") else [head(a), head(b)]))
        a1 = ([tail(a)] if al_equal(op, "v.sqrt") else ([tail(a), tail(b), tail(c)] if al_equal(op, "v.fma") else [tail(a), tail(b)]))
        i0 = xa_air_mk_inst([[n0, hty]], op, a0, None, None, None)
        i1 = xa_air_mk_inst([[n1, hty]], op, a1, None, None, None)
        return [
            cons(i1, cons(i0, insts_rev)),
            map_put(wmap, dnm, cons([sym("var"), n0], [sym("var"), n1])),
            offm,
            map_put(t1, n1, True)
        ]

# Split instructions `insts[i..n)` of one block: returns `(list new-insts-vec wmap taken)` or nil.
# local
def xa_be_a64_w256_split_insts(insts, i: int, n: int, valtbl, acc, wmap, offm, taken):
    if (i >= n):
        return [xa_air_list_to_vec(reverse(acc)), wmap, taken]
    else:
        r = xa_be_a64_w256_split_one(al_vec_ref(insts, i), valtbl, acc, wmap, offm, taken)
        if (r is None):
            return None
        else:
            return xa_be_a64_w256_split_insts(insts, al_wrap((i + 1)), n, valtbl, nth(0, r), nth(1, r), nth(2, r), nth(3, r))

# Walk RPO block ids `rpo`, splitting all 256-bit instructions in each block into `bmap`: returns `bmap` or nil.
# local
def xa_be_a64_w256_walk_rpo(rpo, blocks, valtbl, bmap, wmap, taken):
    if (rpo is None):
        return bmap
    else:
        bid = head(rpo)
        blk = (bmap.get(bid) if (bid in bmap) else al_vec_ref(blocks, bid))
        insts = xa_air_blk_insts(blk)
        sr = xa_be_a64_w256_split_insts(insts, 0, al_len(insts), valtbl, None, wmap, {}, taken)
        if (sr is None):
            return None
        else:
            nb = xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                nth(0, sr),
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            )
            return xa_be_a64_w256_walk_rpo(tail(rpo), blocks, valtbl, map_put(bmap, bid, nb), nth(1, sr), nth(2, sr))

# Materialize updated blocks `0..nb-1` from `bmap` (falling back to original `blocks`) as a list.
# local
def xa_be_a64_w256_out_blks(blocks, bmap, b: int, nb: int, acc):
    if (b >= nb):
        return reverse(acc)
    else:
        return xa_be_a64_w256_out_blks(blocks, bmap, al_wrap((b + 1)), nb, cons((bmap.get(b) if (b in bmap) else al_vec_ref(blocks, b)), acc))

# True when any block in `blocks[b..nb)` still defines or uses a vector type wider than 16 bytes.
# local
def xa_be_a64_w256_any_wide_p(blocks, b: int, nb: int, valtbl):
    if (b >= nb):
        return None
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        if ((not al_truthy(xa_be_a64_w256_params_ok_p(xa_air_blk_params(blk)))) or
            al_truthy(xa_be_a64_w256_insts_any_wide_p(insts, 0, al_len(insts), valtbl))):
            return True
        else:
            return xa_be_a64_w256_any_wide_p(blocks, al_wrap((b + 1)), nb, valtbl)

# True when any instruction in `insts[i..n)` still defines or uses a vector type wider than 16 bytes.
# local
def xa_be_a64_w256_insts_any_wide_p(insts, i: int, n: int, valtbl):
    if (i >= n):
        return None
    else:
        ins = al_vec_ref(insts, i)
        ds = xa_air_inst_dsts(ins)
        dty = (xa_air_v_dst_type(head(ds)) if pairp(ds) else None)
        if (al_truthy(xa_be_a64_v_wide_ty_p(dty)) or
            al_truthy(xa_be_a64_v_wide_ops_p(xa_air_inst_args(ins), valtbl))):
            return True
        else:
            return xa_be_a64_w256_insts_any_wide_p(insts, al_wrap((i + 1)), n, valtbl)

# Legalize dual-width `lv-avx2` 256-bit vector arms in `fn` into unconditional 2x128-bit NEON loops (chaining to the
# 128-bit tail arm when `lim4 < lim2`), or fall back to `xa-air-opt-lv-avx2-strip-fn` on any unsupported shape.
def xa_be_a64_neon_w256_fn(fn):
    if (not al_truthy(xa_air_opt_lv_avx2_p(fn))):
        return fn
    else:
        blocks = xa_air_fn_blocks(fn)
        nb = al_len(blocks)
        blkidx = xa_air_fn_blkidx(fn)
        valtbl = xa_air_fn_valtbl(fn)
        pri = (None if (blkidx is None) else xa_air_opt_blks_pri(blocks, blkidx))
        sels = (
            xa_be_a64_w256_sels(blocks, blkidx, nth(0, pri), 0, nb, None)
            if ((not (pri is None)) and al_truthy(xa_be_a64_w256_blks_ok_p(blocks, 0, nb, valtbl)))
            else sym("bad")
        )
        if (al_eq(sels, sym("bad")) or (sels is None)):
            return xa_air_opt_lv_avx2_strip_fn(fn)
        else:
            rw = xa_air_opt_lv_avx2_names(blocks, 0, nb, {})
            cfg = xa_be_a64_w256_apply_cfg(sels, blocks, valtbl, {}, {})
            bm2 = xa_be_a64_w256_walk_rpo(nth(1, pri), blocks, valtbl, head(cfg), {}, tail(cfg))
            if (bm2 is None):
                return xa_air_opt_lv_avx2_strip_fn(fn)
            else:
                f1 = xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn, xa_air_list_to_vec(xa_be_a64_w256_out_blks(blocks, bm2, 0, nb, None))))
                b1 = xa_air_fn_blocks(f1)
                n1 = al_len(b1)
                f2 = xa_air_opt_rebuild_fn(
                    f1,
                    xa_air_list_to_vec(xa_air_opt_loop_dce_blks(b1, 0, n1, rw, xa_air_pwf_uses(b1, 0, n1, {}), None))
                )
                b2 = xa_air_fn_blocks(f2)
                if (al_truthy(xa_air_opt_loop_attr_any_p(b2, 0, al_len(b2), "lv-avx2")) or
                    al_truthy(xa_be_a64_w256_any_wide_p(b2, 0, al_len(b2), xa_air_fn_valtbl(f2)))):
                    return xa_air_opt_lv_avx2_strip_fn(fn)
                else:
                    return f2

# True when `ty` is `(vec f32 4)`.
# local
def xa_be_a64_fq_vf32_p(ty):
    return (
        pairp(ty) and
        (al_eq(head(ty), sym("vec")) and (al_equal(str(nth(1, ty)), "f32") and al_equal(nth(2, ty), 4)))
    )

# True when `op` is a scalar `f32` producer whose result cannot be an unquieted sNaN.
# local
def xa_be_a64_fq_sf32_quiet_p(op):
    return (
        al_equal(op, "l.cvt.f32.f64") or
        (
            al_equal(op, "l.fadd") or
            (
                al_equal(op, "l.fsub") or
                (
                    al_equal(op, "l.fmul") or
                    (
                        al_equal(op, "l.fdiv") or
                        (
                            al_equal(op, "l.fsqrt") or
                            (
                                al_equal(op, "l.ffloor") or
                                (al_equal(op, "l.fceil") or (al_equal(op, "l.ftrunc") or al_equal(op, "l.fma")))
                            )
                        )
                    )
                )
            )
        )
    )

# True when `op` is a `(vec f32 4)` op whose result cannot hold an unquieted sNaN.
# local
def xa_be_a64_fq_vf32_quiet_p(op):
    return (
        al_equal(op, "v.add") or
        (
            al_equal(op, "v.sub") or
            (
                al_equal(op, "v.mul") or
                (al_equal(op, "v.div") or (al_equal(op, "v.sqrt") or al_equal(op, "v.fma")))
            )
        )
    )

# True when `op` is a `(vec f32 4)` binary op whose 2nd operand must be quieted for ARMv8 sNaN-priority parity.
# local
def xa_be_a64_fq_bin_p(op):
    return (
        al_equal(op, "v.add") or
        (
            al_equal(op, "v.sub") or
            (
                al_equal(op, "v.mul") or
                (al_equal(op, "v.div") or (al_equal(op, "v.min") or al_equal(op, "v.max")))
            )
        )
    )

# Scan `insts[i..n)` collecting quiet scalar `f32` names in `sqm` and quiet `(vec f32 4)` names in `vqm`.
# local
def xa_be_a64_fq_scan_insts(insts, i: int, n: int, sqm, vqm):
    if (i >= n):
        return cons(sqm, vqm)
    else:
        ins = al_vec_ref(insts, i)
        ds = xa_air_inst_dsts(ins)
        d0 = (head(ds) if (pairp(ds) and (tail(ds) is None)) else None)
        op = ("" if (d0 is None) else xa_air_opt_licm_opstr(xa_air_inst_op(ins)))
        dnm = ("" if (d0 is None) else nth(0, d0))
        dty = (None if (d0 is None) else xa_air_v_dst_type(d0))
        args = xa_air_inst_args(ins)
        s1 = (
            map_put(sqm, dnm, True)
            if (al_equal(dty, "f32") and al_truthy(xa_be_a64_fq_sf32_quiet_p(op)))
            else sqm
        )
        v1 = (vqm if (not al_truthy(xa_be_a64_fq_vf32_p(dty))) else (map_put(vqm, dnm, True) if al_truthy(xa_be_a64_fq_vf32_quiet_p(op)) else ((
            lambda src:
                (
                    map_put(vqm, dnm, True)
                    if (pairp(src) and
                        (al_eq(xa_air_v_op_tag(src), sym("imm-f")) or
                            (al_eq(xa_air_v_op_tag(src), sym("var")) and (nth(1, src) in s1))))
                    else vqm
                )
        )((nth(1, args) if al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")) else head(args))) if (al_equal(op, "v.broadcast") and pairp(args)) else vqm)))
        return xa_be_a64_fq_scan_insts(insts, al_wrap((i + 1)), n, s1, v1)

# Scan all blocks `blocks[b..nb)` in order to build `(sqm . vqm)` of guaranteed-quiet `f32`/`(vec f32 4)` defs.
# local
def xa_be_a64_fq_scan_blks(blocks, b: int, nb: int, sqm, vqm):
    if (b >= nb):
        return vqm
    else:
        insts = xa_air_blk_insts(al_vec_ref(blocks, b))
        r = xa_be_a64_fq_scan_insts(insts, 0, al_len(insts), sqm, vqm)
        return xa_be_a64_fq_scan_blks(blocks, al_wrap((b + 1)), nb, head(r), tail(r))

# True when operand `a` is already guaranteed quiet in `vqm`.
# local
def xa_be_a64_fq_op_quiet_p(a, vqm):
    return (pairp(a) and (al_eq(xa_air_v_op_tag(a), sym("var")) and al_bool((nth(1, a) in vqm))))

# True when any instruction in `insts[i..n)` needs an `f32` operand quieted under `vqm`.
# local
def xa_be_a64_fq_need_insts_p(insts, i: int, n: int, vqm):
    if (i >= n):
        return None
    else:
        ins = al_vec_ref(insts, i)
        ds = xa_air_inst_dsts(ins)
        dty = (xa_air_v_dst_type(head(ds)) if (pairp(ds) and (tail(ds) is None)) else None)
        op = (xa_air_opt_licm_opstr(xa_air_inst_op(ins)) if al_truthy(xa_be_a64_fq_vf32_p(dty)) else "")
        args = xa_air_inst_args(ins)
        hit = al_or(
            (
                (
                    al_bool(al_num_eq(xa_list_len(args), 2)) and
                    al_bool((not al_truthy(xa_be_a64_fq_op_quiet_p(nth(1, args), vqm))))
                )
                if al_truthy(xa_be_a64_fq_bin_p(op))
                else None
            ),
            lambda: (
                al_equal(op, "v.fma") and
                (
                    al_bool(al_num_eq(xa_list_len(args), 3)) and
                    (
                        al_bool((not al_truthy(xa_be_a64_fq_op_quiet_p(nth(1, args), vqm)))) or
                        al_bool((not al_truthy(xa_be_a64_fq_op_quiet_p(nth(2, args), vqm))))
                    )
                )
            )
        )
        if al_truthy(hit):
            return True
        else:
            return xa_be_a64_fq_need_insts_p(insts, al_wrap((i + 1)), n, vqm)

# Collect block ids in `blocks[b..nb)` that need `f32` operand quieting under `vqm`.
# local
def xa_be_a64_fq_need_blks(blocks, b: int, nb: int, vqm, acc):
    if (b >= nb):
        return reverse(acc)
    else:
        insts = xa_air_blk_insts(al_vec_ref(blocks, b))
        return xa_be_a64_fq_need_blks(blocks, al_wrap((b + 1)), nb, vqm, (cons(b, acc) if al_truthy(xa_be_a64_fq_need_insts_p(insts, 0, al_len(insts), vqm)) else acc))

# Filter predecessor id `drop` out of predecessor list `ps`.
# local
def xa_be_a64_fq_drop_pred(ps, drop: int, acc):
    if (ps is None):
        return reverse(acc)
    elif al_num_eq(head(ps), drop):
        return xa_be_a64_fq_drop_pred(tail(ps), drop, acc)
    else:
        return xa_be_a64_fq_drop_pred(tail(ps), drop, cons(head(ps), acc))

# Dominating call-free preheader id for loop body `b`, or `b` itself when `b` has no unique outside preheader.
# local
def xa_be_a64_fq_pre_id(b: int, preds_m):
    ps = preds_m.get(b)
    if (pairp(ps) and
        (tail(ps) is None) and
        (not al_num_eq(head(ps), b)) and
        (not al_num_eq(head(ps), 0))):
        out = xa_be_a64_fq_drop_pred(preds_m.get(head(ps)), b, None)
        if (pairp(out) and
            (tail(out) is None) and
            (not al_num_eq(head(out), b)) and
            (not al_num_eq(head(out), head(ps)))):
            return head(out)
        else:
            return b
    else:
        return b

# Build the 3 instructions materializing `(vec f32 4)` `-0.0f` broadcast: returns `(list var-op insts-list taken)`.
# local
def xa_be_a64_fq_mk_nz(valtbl, taken):
    n0 = xa_air_opt_licm_fresh("fq_nz", "_", 0, valtbl, taken)
    t0 = map_put(taken, n0, True)
    n1 = xa_air_opt_licm_fresh("fq_nf", "_", 0, valtbl, t0)
    t1 = map_put(t0, n1, True)
    n2 = xa_air_opt_licm_fresh("fq_vnz", "_", 0, valtbl, t1)
    t2 = map_put(t1, n2, True)
    vty = [sym("vec"), "f32", 4]
    i0 = xa_air_mk_inst(
        [[n0, "f64"]],
        "l.bitcast",
        [[sym("imm-type"), "f64"], [sym("imm-i"), -9223372036854775808]],
        None,
        None,
        None
    )
    i1 = xa_air_mk_inst([[n1, "f32"]], "l.cvt.f32.f64", [[sym("var"), n0]], None, None, None)
    i2 = xa_air_mk_inst(
        [[n2, vty]],
        "v.broadcast",
        [[sym("imm-type"), vty], [sym("var"), n1]],
        None,
        None,
        None
    )
    return [[sym("var"), n2], [i0, i1, i2], t2]

# Quiet one `(vec f32 4)` operand `a` via `(v.add a vnz)` memoized in `bqm`: returns `(list opnd insts-rev bqm taken)`.
# local
def xa_be_a64_fq_quiet_one(a, vnz, vqm, valtbl, acc, bqm, taken):
    if al_truthy(xa_be_a64_fq_op_quiet_p(a, vqm)):
        return [a, acc, bqm, taken]
    elif (pairp(a) and al_eq(xa_air_v_op_tag(a), sym("var")) and (nth(1, a) in bqm)):
        return [bqm.get(nth(1, a)), acc, bqm, taken]
    else:
        nm = xa_air_opt_licm_fresh("fq_v", "_", 0, valtbl, taken)
        vo = [sym("var"), nm]
        ins = xa_air_mk_inst([[nm, [sym("vec"), "f32", 4]]], "v.add", [a, vnz], None, None, None)
        bqm1 = (map_put(bqm, nth(1, a), vo) if (pairp(a) and al_eq(xa_air_v_op_tag(a), sym("var"))) else bqm)
        return [vo, cons(ins, acc), bqm1, map_put(taken, nm, True)]

# Rewrite instructions `insts[i..n)` of one block using `-0.0f` vector `vnz`: returns `(list new-insts-list taken)`.
# local
def xa_be_a64_fq_rw_insts(insts, i: int, n: int, vnz, vqm, valtbl, acc, bqm, taken):
    if (i >= n):
        return [reverse(acc), taken]
    else:
        ins = al_vec_ref(insts, i)
        ds = xa_air_inst_dsts(ins)
        dty = (xa_air_v_dst_type(head(ds)) if (pairp(ds) and (tail(ds) is None)) else None)
        op = (xa_air_opt_licm_opstr(xa_air_inst_op(ins)) if al_truthy(xa_be_a64_fq_vf32_p(dty)) else "")
        args = xa_air_inst_args(ins)
        if (al_truthy(xa_be_a64_fq_bin_p(op)) and
            al_num_eq(xa_list_len(args), 2) and
            (not al_truthy(xa_be_a64_fq_op_quiet_p(nth(1, args), vqm)))):
            q1 = xa_be_a64_fq_quiet_one(nth(1, args), vnz, vqm, valtbl, acc, bqm, taken)
            ni = xa_air_mk_inst(
                ds,
                op,
                [nth(0, args), nth(0, q1)],
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            )
            return xa_be_a64_fq_rw_insts(insts, al_wrap((i + 1)), n, vnz, vqm, valtbl, cons(ni, nth(1, q1)), nth(2, q1), nth(3, q1))
        elif (al_equal(op, "v.fma") and
            al_num_eq(xa_list_len(args), 3) and
            ((not al_truthy(xa_be_a64_fq_op_quiet_p(nth(1, args), vqm))) or
                (not al_truthy(xa_be_a64_fq_op_quiet_p(nth(2, args), vqm))))):
            q1 = xa_be_a64_fq_quiet_one(nth(1, args), vnz, vqm, valtbl, acc, bqm, taken)
            q2 = xa_be_a64_fq_quiet_one(nth(2, args), vnz, vqm, valtbl, nth(1, q1), nth(2, q1), nth(3, q1))
            ni = xa_air_mk_inst(
                ds,
                op,
                [nth(0, args), nth(0, q1), nth(0, q2)],
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            )
            return xa_be_a64_fq_rw_insts(insts, al_wrap((i + 1)), n, vnz, vqm, valtbl, cons(ni, nth(1, q2)), nth(2, q2), nth(3, q2))
        else:
            return xa_be_a64_fq_rw_insts(insts, al_wrap((i + 1)), n, vnz, vqm, valtbl, cons(ins, acc), bqm, taken)

# Apply `f32` operand quieting across all needed block ids `bids`, hoisting `-0.0f` into preheaders when possible.
# local
def xa_be_a64_fq_apply(bids, blocks, preds_m, vqm, valtbl, bmap, pnz, taken):
    if (bids is None):
        return bmap
    else:
        bid = head(bids)
        pid = xa_be_a64_fq_pre_id(bid, preds_m)
        have = al_bool((pid in pnz))
        mk = (None if al_truthy(have) else xa_be_a64_fq_mk_nz(valtbl, taken))
        vnz = (pnz.get(pid) if al_truthy(have) else nth(0, mk))
        t1 = (taken if al_truthy(have) else nth(2, mk))
        pnz1 = (pnz if al_truthy(have) else map_put(pnz, pid, vnz))
        bm1 = (
            bmap
            if (al_truthy(have) or al_num_eq(pid, bid))
            else (
                lambda pb:
                    (
                        lambda pis:
                            (
                                lambda npi:
                                    map_put(bmap, pid, xa_air_mk_blk(
                                        xa_air_blk_id(pb),
                                        xa_air_blk_name(pb),
                                        xa_air_blk_params(pb),
                                        npi,
                                        xa_air_blk_term(pb),
                                        xa_air_blk_attrs(pb)
                                    ))
                            )(xa_air_list_to_vec(append(reverse(pis), nth(1, mk))))
                    )(xa_air_opt_vec_to_rev_list(xa_air_blk_insts(pb), 0, al_len(xa_air_blk_insts(pb)), None))
            )((bmap.get(pid) if (pid in bmap) else al_vec_ref(blocks, pid)))
        )
        blk = (bm1.get(bid) if (bid in bm1) else al_vec_ref(blocks, bid))
        insts = xa_air_blk_insts(blk)
        rw = xa_be_a64_fq_rw_insts(insts, 0, al_len(insts), vnz, vqm, valtbl, None, {}, t1)
        out_l = (
            append(nth(1, mk), nth(0, rw))
            if ((not al_truthy(have)) and al_num_eq(pid, bid))
            else nth(0, rw)
        )
        nb = xa_air_mk_blk(
            xa_air_blk_id(blk),
            xa_air_blk_name(blk),
            xa_air_blk_params(blk),
            xa_air_list_to_vec(out_l),
            xa_air_blk_term(blk),
            xa_air_blk_attrs(blk)
        )
        return xa_be_a64_fq_apply(tail(bids), blocks, preds_m, vqm, valtbl, map_put(bm1, bid, nb), pnz1, nth(1, rw))

# AArch64-only pre-RA pass quieting non-quiet `(vec f32 4)` second/third operands (`v.add`/`v.sub`/`v.mul`/`v.min`/
# `v.max`/`v.fma`) so `(qNaN, sNaN)` matches scalar widened `fcvt d, s` NaN priority bit-for-bit.
def xa_be_a64_neon_f32_quiet_fn(fn):
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    vqm = xa_be_a64_fq_scan_blks(blocks, 0, nb, {}, {})
    bids = xa_be_a64_fq_need_blks(blocks, 0, nb, vqm, None)
    if (bids is None):
        return fn
    else:
        blkidx = xa_air_fn_blkidx(fn)
        pri = (None if (blkidx is None) else xa_air_opt_blks_pri(blocks, blkidx))
        preds_m = ({} if (pri is None) else nth(0, pri))
        bmap = xa_be_a64_fq_apply(bids, blocks, preds_m, vqm, xa_air_fn_valtbl(fn), {}, {}, {})
        return xa_air_opt_rebuild_fn(fn, xa_air_list_to_vec(xa_be_a64_w256_out_blks(blocks, bmap, 0, nb, None)))

