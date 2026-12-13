# [Alien pure view (python) | 105 fns, 0 structs | 2 effectful]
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
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Materialize `sp + off` into GPR rd (using `add rd, sp, #0` for off 0 since `mov` from sp needs the add form).
def xa_be_a64_emit_sp_addr(rd, off, st):
    if al_num_eq(off, 0):
        return xa_be_a64_emit([sym("add-i"), rd, 31, 0], st)
    else:
        return xa_be_a64_emit_add_off(rd, 31, off, 17, st)

# Normalize an FFI type token (symbol/string/c-fn AST) to a lowercase string or the c-fn AST itself.
def xa_be_a64_ffi_norm_ty(ty):
    if symbolp(ty):
        return string_downcase(str(ty))
    elif stringp(ty):
        return string_downcase(ty)
    else:
        return ty

# Extract the FFI type from a `(name . ty)` (extern/export) or `(name ty)` (callback descriptor) parameter entry.
def xa_be_a64_ffi_param_ty(p):
    if (not pairp(p)):
        return xa_be_a64_ffi_norm_ty(p)
    elif al_truthy(xa_ffi_c_fn_ty_p(p)):
        return p
    elif al_truthy(xa_ffi_c_fn_ty_p(tail(p))):
        return tail(p)
    elif pairp(tail(p)):
        return xa_be_a64_ffi_norm_ty(head(tail(p)))
    else:
        return xa_be_a64_ffi_norm_ty(tail(p))

# Convert FFI parameter entries of either shape to canonical `(name . ty)` pairs for `xa-ffi-classify-args`.
def xa_be_a64_ffi_canon_params_loop(ps, idx, acc):
    if (ps is None):
        return reverse(acc)
    else:
        p = head(ps)
        nm = (str(head(p)) if pairp(p) else ("a" + str(idx)))
        return xa_be_a64_ffi_canon_params_loop(tail(ps), al_wrap((idx + 1)), cons(cons(nm, xa_be_a64_ffi_param_ty(p)), acc))

# Look up an `extern-c` declaration matching `c-name` inside `exts`, returning its param list or nil.
def xa_be_a64_find_extern_params(c_name, exts):
    if (exts is None):
        return None
    elif al_equal(xa_ffi_ext_c_sym(head(exts)), c_name):
        return xa_ffi_ext_params(head(exts))
    else:
        return xa_be_a64_find_extern_params(c_name, tail(exts))

# Build a list of FFI type descriptors for `cargs` from `extern-c` metadata or AIR operand types.
def xa_be_a64_ext_arg_tys_loop(cargs, ext_ps, valtbl, acc):
    if (cargs is None):
        return reverse(acc)
    else:
        op = head(cargs)
        ty = (
            xa_be_a64_ffi_param_ty(head(ext_ps))
            if pairp(ext_ps)
            else (lambda oty: ("i64" if (oty is None) else oty))(xa_air_v_op_type(op, valtbl))
        )
        next_ps = (tail(ext_ps) if pairp(ext_ps) else None)
        return xa_be_a64_ext_arg_tys_loop(tail(cargs), next_ps, valtbl, cons(ty, acc))

# Classify AArch64 FFI arguments via `xa-ffi-classify-args`, failing closed on unexpected shapes.
def xa_be_a64_classify_args(params, tgt_desc, nfixed):
    if (params is None):
        return None
    else:
        td = (xa_tgt_lookup("aarch64-linux") if (tgt_desc is None) else tgt_desc)
        res = xa_ffi_classify_args(xa_be_a64_ffi_canon_params_loop(params, 0, None), td, nfixed)
        if (pairp(res) and al_num_eq(xa_list_len(res), xa_list_len(params))):
            return res
        else:
            raise RuntimeError("xa-be-a64-classify-args: xa-ffi-classify-args returned invalid classification")

# Compute the maximum byte offset + slot size across all stack-classified AArch64 C-ABI arguments.
def xa_be_a64_stack_arg_bytes_loop(cls_list, apple_p, mx):
    if (cls_list is None):
        return mx
    else:
        e = head(cls_list)
        if al_equal(nth(1, e), "stack"):
            end = al_wrap((nth(2, e) + (nth(3, e) if al_truthy(apple_p) else 8)))
            return xa_be_a64_stack_arg_bytes_loop(tail(cls_list), apple_p, (end if (end > mx) else mx))
        else:
            return xa_be_a64_stack_arg_bytes_loop(tail(cls_list), apple_p, mx)

# Store all stack-spilled `call.ext`/`call.ext.raw` arguments at `[sp + slot]` using scratch x16/x17/d30.
def xa_be_a64_emit_ext_stack_args_loop(cls_list, cargs, arg_tys, apple_p, nfixed, loc_map, vmap, fr, data_map, st):
    if (cls_list is None):
        return st
    else:
        e = head(cls_list)
        idx = nth(0, e)
        cls = nth(1, e)
        off = nth(2, e)
        sz = nth(3, e)
        if (not al_equal(cls, "stack")):
            return xa_be_a64_emit_ext_stack_args_loop(tail(cls_list), cargs, arg_tys, apple_p, nfixed, loc_map, vmap, fr, data_map, st)
        else:
            op = nth(idx, cargs)
            fty = nth(idx, arg_tys)
            var_p = ((al_bool((nfixed > 0)) and al_bool((idx >= nfixed))) if al_truthy(apple_p) else None)
            st1 = ((
                lambda __th_1:
                    (
                        lambda __th_2:
                            xa_be_a64_emit_store_off(sym("d"), 30, 31, off, 17, __th_2)
                    )(xa_be_a64_load_op_fpr(op, 30, loc_map, vmap, fr, data_map, __th_1))
            )(st) if al_equal(fty, "f64") else ((
                (
                    lambda __th_1:
                        (
                            lambda __th_2:
                                (
                                    lambda __th_3:
                                        xa_be_a64_emit_store_off(sym("d"), 30, 31, off, 17, __th_3)
                                )(xa_be_a64_emit([sym("fcvt-ds"), 30, 30], __th_2))
                        )(xa_be_a64_load_op_fpr_typed(op, "f32", 30, loc_map, vmap, fr, data_map, __th_1))
                )(st)
                if al_truthy(var_p)
                else (
                    lambda __th_1:
                        (
                            lambda __th_2:
                                xa_be_a64_emit_store_off(sym("s"), 30, 31, off, 17, __th_2)
                        )(xa_be_a64_load_op_fpr_typed(op, "f32", 30, loc_map, vmap, fr, data_map, __th_1))
                )(st)
            ) if al_equal(fty, "f32") else (
                lambda wk:
                    (
                        lambda __th_1:
                            (
                                lambda __th_2:
                                    xa_be_a64_emit_store_off(wk, 16, 31, off, 17, __th_2)
                            )(xa_be_a64_load_op_gpr(op, 16, loc_map, vmap, fr, None, data_map, __th_1))
                    )(st)
            )((sym("x") if (not al_truthy(apple_p)) else (sym("b") if al_num_eq(sz, 1) else (sym("w") if al_num_eq(sz, 4) else sym("x")))))))
            return xa_be_a64_emit_ext_stack_args_loop(tail(cls_list), cargs, arg_tys, apple_p, nfixed, loc_map, vmap, fr, data_map, st1)

# Partition register-classified C-ABI arguments into parcopy register pairs and immediate loads.
def xa_be_a64_ext_reg_pairs_loop(cls_list, cargs, vmap, loc_map, reg_pairs, imm_regs):
    if (cls_list is None):
        return cons(reverse(reg_pairs), reverse(imm_regs))
    else:
        e = head(cls_list)
        idx = nth(0, e)
        cls = nth(1, e)
        slot = nth(2, e)
        if (al_equal(cls, "gpr") or al_equal(cls, "fpr")):
            op = nth(idx, cargs)
            tag = xa_air_v_op_tag(op)
            dst_reg = (
                nth(slot, ["d0", "d1", "d2", "d3", "d4", "d5", "d6", "d7"])
                if al_equal(cls, "fpr")
                else nth(slot, ["x0", "x1", "x2", "x3", "x4", "x5", "x6", "x7"])
            )
            if al_eq(tag, sym("var")):
                loc0 = xa_be_a64_ra_loc(loc_map, xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(op)))
                return xa_be_a64_ext_reg_pairs_loop(tail(cls_list), cargs, vmap, loc_map, cons(cons(dst_reg, loc0), reg_pairs), imm_regs)
            else:
                return xa_be_a64_ext_reg_pairs_loop(tail(cls_list), cargs, vmap, loc_map, reg_pairs, cons(cons(dst_reg, op), imm_regs))
        else:
            return xa_be_a64_ext_reg_pairs_loop(tail(cls_list), cargs, vmap, loc_map, reg_pairs, imm_regs)

# Load register-classified C-ABI arguments into `x0..x7` / `d0..d7` via parallel copy.
def xa_be_a64_emit_ext_reg_args(cls_list, cargs, loc_map, vmap, fr, data_map, st):
    pr = xa_be_a64_ext_reg_pairs_loop(cls_list, cargs, vmap, loc_map, None, None)
    reg_pairs = head(pr)
    imm_regs = tail(pr)
    movs = xa_be_a64_resolve_parcopy_fast(reg_pairs)
    if (pairp(movs) and al_eq(head(movs), sym("err"))):
        raise RuntimeError(("A64 call.ext parcopy error: " + nth(1, movs)))
    else:
        __th_1 = st
        __th_2 = xa_be_a64_emit_parcopy_movs(movs, fr, __th_1)
        return xa_be_a64_load_imm_call_args(imm_regs, loc_map, vmap, fr, data_map, __th_2)

# Lower `call.ext` (raw-p=nil) or `call.ext.raw` (raw-p=t) with 0..16 Linux/Apple stack args and one combined 16B-aligned frame.
# Never touches x18; `call.ext.raw` performs zero x28/x27/x26/TC[70056] access.
def xa_be_a64_emit_call_ext(raw_p, dsts, args, loc_map, vmap, fr, valtbl, data_map, cmod_c, tgt_desc, st):
    c_name = xa_air_v_callee_name(args)
    nfixed = xa_air_v_op_arg1(nth(1, args))
    cargs = tail(tail(args))
    argc = xa_list_len(cargs)
    apple_p = (xa_tgt_apple_p(tgt_desc) if (not (tgt_desc is None)) else None)
    ffi = (None if (cmod_c is None) else xa_cmod_ffi(cmod_c))
    exts = (head(ffi) if pairp(ffi) else None)
    ext_ps0 = (None if al_truthy(raw_p) else xa_be_a64_find_extern_params(c_name, exts))
    ext_ps = (ext_ps0 if ((not (ext_ps0 is None)) and al_num_eq(xa_list_len(ext_ps0), argc)) else None)
    arg_tys = xa_be_a64_ext_arg_tys_loop(cargs, ext_ps, valtbl, None)
    cls_list = xa_be_a64_classify_args(arg_tys, tgt_desc, nfixed)
    raw_spill = xa_be_a64_stack_arg_bytes_loop(cls_list, apple_p, 0)
    spill_bytes = (xa_be_a64_align_up(raw_spill, 16) if (raw_spill > 0) else 0)
    fp_seg_bytes = (0 if al_truthy(raw_p) else 16)
    total_frame = al_wrap((spill_bytes + fp_seg_bytes))
    st1 = (
        xa_be_a64_emit_add_off(31, 31, al_wrap((0 - total_frame)), 17, st)
        if (total_frame > 0)
        else st
    )
    st2 = (st1 if al_truthy(raw_p) else ((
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
                                                    xa_be_a64_emit([sym("stp-off"), 27, 26, 17, 48], __th_6)
                                            )(xa_be_a64_emit([sym("str-x"), 16, 17, 424], __th_5))
                                    )(xa_be_a64_emit_sp_addr(16, spill_bytes, __th_4))
                            )(xa_be_a64_emit([sym("stp-off"), 16, 29, 31, al_div(spill_bytes, 8)], __th_3))
                    )(xa_be_a64_emit([sym("ldr-x"), 16, 17, 424], __th_2))
            )(xa_be_a64_emit([sym("add-i12"), 17, 28, 17], __th_1))
    )(st1) if (spill_bytes <= 504) else (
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
                                                            xa_be_a64_emit([sym("stp-off"), 27, 26, 17, 48], __th_7)
                                                    )(xa_be_a64_emit([sym("str-x"), 16, 17, 424], __th_6))
                                            )(xa_be_a64_emit([sym("add-i12"), 17, 28, 17], __th_5))
                                    )(xa_be_a64_emit_sp_addr(16, spill_bytes, __th_4))
                            )(xa_be_a64_emit_store_off(sym("x"), 29, 31, al_wrap((spill_bytes + 8)), 17, __th_3))
                    )(xa_be_a64_emit_store_off(sym("x"), 16, 31, spill_bytes, 17, __th_2))
            )(xa_be_a64_emit_load_off(sym("x"), 16, 28, 70056, 17, __th_1))
    )(st1)))
    st3 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            xa_be_a64_emit([sym("bl"), c_name], __th_3)
                    )(xa_be_a64_emit_ext_reg_args(cls_list, cargs, loc_map, vmap, fr, data_map, __th_2))
            )(xa_be_a64_emit_ext_stack_args_loop(cls_list, cargs, arg_tys, apple_p, nfixed, loc_map, vmap, fr, data_map, __th_1))
    )(st2)
    st4 = (st3 if al_truthy(raw_p) else ((
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    xa_be_a64_emit([sym("str-x"), 16, 17, 424], __th_4)
                            )(xa_be_a64_emit([sym("ldr-x"), 16, 31, spill_bytes], __th_3))
                    )(xa_be_a64_emit([sym("ldp-off"), 27, 26, 17, 48], __th_2))
            )(xa_be_a64_emit([sym("add-i12"), 17, 28, 17], __th_1))
    )(st3) if (spill_bytes <= 32760) else (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    xa_be_a64_emit_store_off(sym("x"), 16, 28, 70056, 17, __th_4)
                            )(xa_be_a64_emit_load_off(sym("x"), 16, 31, spill_bytes, 17, __th_3))
                    )(xa_be_a64_emit([sym("ldp-off"), 27, 26, 17, 48], __th_2))
            )(xa_be_a64_emit([sym("add-i12"), 17, 28, 17], __th_1))
    )(st3)))
    st5 = (xa_be_a64_emit_add_off(31, 31, total_frame, 17, st4) if (total_frame > 0) else st4)
    if (dsts is None):
        return st5
    else:
        d0 = head(dsts)
        dty = xa_air_v_dst_type(d0)
        xloc = xa_be_a64_vreg_loc(xa_air_v_dst_name(d0), loc_map, vmap, fr)
        if (al_equal(dty, "f64") or al_equal(dty, "f32")):
            return xa_be_a64_store_fpr(xloc, 0, fr, st5)
        else:
            return xa_be_a64_store_gpr(xloc, 0, st5)

# Write tagged nil into RA-scheduled dead GC slots before arena exit to avoid evacuating dead arena objects.
def xa_be_a64_emit_scrub_list(locs, fr, st):
    if (locs is None):
        return st
    else:
        xloc = xa_be_a64_resolve_loc(head(locs), fr)
        return xa_be_a64_emit_scrub_list(tail(locs), fr, xa_be_a64_store_const_xloc(xloc, [sym("imm-nil")], None, None, st))

# Look up the GC locations scheduled for scrubbing at an arena-exit instruction position.
def xa_be_a64_find_scrub_locs(ae_pos, plan):
    if (plan is None):
        return None
    elif al_num_eq(nth(0, head(plan)), ae_pos):
        return nth(1, head(plan))
    else:
        return xa_be_a64_find_scrub_locs(ae_pos, tail(plan))

# Copy evacuated multi-value results from GC staging slots into `h.arena.exit` destinations.
def xa_be_a64_move_stage_to_dsts(dsts, idx, argc, fr, loc_map, vmap, st):
    if (dsts is None):
        return st
    else:
        d = head(dsts)
        xloc = xa_be_a64_vreg_loc(xa_air_v_dst_name(d), loc_map, vmap, fr)
        st1 = (
            xa_be_a64_mov_xloc(xloc, cons(sym("mem"), xa_be_a64_stage_slot_off(fr, idx)), fr, st)
            if (idx < argc)
            else xa_be_a64_store_const_xloc(xloc, [sym("imm-nil")], None, None, st)
        )
        return xa_be_a64_move_stage_to_dsts(tail(dsts), al_wrap((idx + 1)), argc, fr, loc_map, vmap, st1)

# Lower `h.arena.exit`: scrub dead arena slots and call `rt_arena_exit` (single) or stage + `rt_arena_exit_mv` (multi).
def xa_be_a64_emit_arena_exit(dsts, args, ipos, ra_res, loc_map, vmap, fr, data_map, st):
    nd = xa_list_len(dsts)
    slocs = xa_be_a64_find_scrub_locs(ipos, xa_air_ra_res_scrub_plan(ra_res))
    if (nd <= 1):
        st1 = (
            xa_be_a64_load_op_gpr(head(args), 0, loc_map, vmap, fr, None, data_map, st)
            if pairp(args)
            else xa_be_a64_emit([sym("movz"), 0, 7, 0], st)
        )
        st2 = xa_be_a64_emit_scrub_list(slocs, fr, st1)
        st3 = xa_be_a64_emit([sym("bl"), "rt_arena_exit"], st2)
        if al_num_eq(nd, 1):
            return xa_be_a64_store_gpr(xa_be_a64_vreg_loc(xa_air_v_dst_name(head(dsts)), loc_map, vmap, fr), 0, st3)
        else:
            return st3
    else:
        argc = xa_list_len(args)
        __th_1 = st
        __th_2 = xa_be_a64_stage_args_loop(
            args,
            0,
            xa_be_a64_fr_stage_start(fr),
            loc_map,
            vmap,
            fr,
            data_map,
            __th_1
        )
        __th_3 = xa_be_a64_emit_scrub_list(slocs, fr, __th_2)
        __th_4 = xa_be_a64_emit([sym("bl"), "rt_arena_exit_mv"], __th_3)
        __th_5 = xa_be_a64_move_stage_to_dsts(dsts, 0, argc, fr, loc_map, vmap, __th_4)
        return xa_be_a64_scrub_stage_slots(argc, fr, __th_5)

# Lower `h.catch.enter`: push a 32-byte catch frame (prev, x29, sp, handler-pc) onto the
# thread-context catch stack (`[x28 + 208]`) with overflow trap to `rt_err_catch_depth`.
def xa_be_a64_emit_catch_enter(args, blk_lbl_map, bmap, st):
    bref = head(args)
    hbid = bmap.get(xa_air_v_op_arg1(bref))
    hlbl = xa_be_a64_block_label(blk_lbl_map, hbid)
    lz_r = xa_be_a64_new_lbl(".Lctz_", st)
    lzer = head(lz_r)
    lp_r = xa_be_a64_new_lbl(".Lctp_", tail(lz_r))
    lpush = head(lp_r)
    le_r = xa_be_a64_new_lbl(".Lcte_", tail(lp_r))
    lerr = head(le_r)
    __th_1 = tail(le_r)
    __th_2 = xa_be_a64_emit([sym("ldr-x"), 1, 28, 208], __th_1)
    __th_3 = xa_be_a64_emit([sym("cbz"), 1, lzer], __th_2)
    __th_4 = xa_be_a64_emit([sym("add-i"), 2, 1, 32], __th_3)
    __th_5 = xa_be_a64_emit_add_off(0, 28, 63392, 17, __th_4)
    __th_6 = xa_be_a64_emit([sym("cmp-r"), 2, 0], __th_5)
    __th_7 = xa_be_a64_emit([sym("bcond"), "cs", lerr], __th_6)
    __th_8 = xa_be_a64_emit_cold([sym("lbl"), lerr], __th_7)
    __th_9 = xa_be_a64_emit_cold([sym("bl"), "rt_err_catch_depth"], __th_8)
    __th_10 = xa_be_a64_emit_cold([sym("brk"), 0], __th_9)
    __th_11 = xa_be_a64_emit([sym("b"), lpush], __th_10)
    __th_12 = xa_be_a64_emit([sym("lbl"), lzer], __th_11)
    __th_13 = xa_be_a64_emit_add_off(2, 28, 8704, 17, __th_12)
    __th_14 = xa_be_a64_emit([sym("lbl"), lpush], __th_13)
    __th_15 = xa_be_a64_emit([sym("stp-off"), 1, 29, 2, 0], __th_14)
    __th_16 = xa_be_a64_emit([sym("mov-rr"), 0, 31], __th_15)
    __th_17 = xa_be_a64_emit([sym("adr-lbl"), 16, hlbl], __th_16)
    __th_18 = xa_be_a64_emit([sym("stp-off"), 0, 16, 2, 2], __th_17)
    return xa_be_a64_emit([sym("str-x"), 2, 28, 208], __th_18)

# Scalar FP & Conversions
# Lower 3-address scalar FP binary ops (`l.fadd/fsub/fmul/fdiv`), promoting f32 through f64 to match x64 semantics.
def xa_be_a64_emit_fpr_binop(ff_op, dst_xloc, op_a, op_b, loc_map, vmap, fr, data_map, st, ety, f32_p):
    dx = xa_be_a64_op_fpr_id(dst_xloc)
    a_xloc = (
        xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_a), loc_map, vmap, fr)
        if al_eq(xa_air_v_op_tag(op_a), sym("var"))
        else None
    )
    b_xloc = (
        xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_b), loc_map, vmap, fr)
        if al_eq(xa_air_v_op_tag(op_b), sym("var"))
        else None
    )
    ax = (-1 if (a_xloc is None) else xa_be_a64_op_fpr_id(a_xloc))
    bx = (-1 if (b_xloc is None) else xa_be_a64_op_fpr_id(b_xloc))
    r_d = (dx if (dx >= 0) else 30)
    same_ab = (
        al_bool((ax >= 0)) and
        (
            al_bool((bx >= 0)) and
            (al_bool(al_num_eq(ax, bx)) and al_eq(xa_air_v_op_tag(op_a), sym("var")))
        )
    )
    ra = (ax if ((ax >= 0) and (not al_truthy(f32_p))) else (31 if al_num_eq(r_d, 30) else 30))
    s0 = (
        st
        if ((ax >= 0) and (not al_truthy(f32_p)))
        else xa_be_a64_load_op_fpr_typed(op_a, ety, ra, loc_map, vmap, fr, data_map, st)
    )
    rb = (ra if al_truthy(same_ab) else (bx if ((bx >= 0) and (not al_truthy(f32_p))) else (30 if al_num_eq(ra, 31) else 31)))
    s1 = (
        s0
        if (al_truthy(same_ab) or ((bx >= 0) and (not al_truthy(f32_p))))
        else xa_be_a64_load_op_fpr_typed(op_b, ety, rb, loc_map, vmap, fr, data_map, s0)
    )
    s2 = (
        (
            lambda s1a:
                (
                    lambda s1b:
                        (
                            lambda __th_1:
                                (
                                    lambda __th_2:
                                        xa_be_a64_emit([sym("fcvt-sd"), r_d, r_d], __th_2)
                                )(xa_be_a64_emit([ff_op, r_d, ra, rb], __th_1))
                        )(s1b)
                )((s1a if al_truthy(same_ab) else xa_be_a64_emit([sym("fcvt-ds"), rb, rb], s1a)))
        )(xa_be_a64_emit([sym("fcvt-ds"), ra, ra], s1))
        if al_truthy(f32_p)
        else xa_be_a64_emit([ff_op, r_d, ra, rb], s1)
    )
    return xa_be_a64_store_fpr(dst_xloc, r_d, fr, s2)

# Find the allocated FPR of an AIR operand, or report that it needs materialization.
def xa_be_a64_op_fpr_reg(op, loc_map, vmap, fr):
    if al_eq(xa_air_v_op_tag(op), sym("var")):
        return xa_be_a64_op_fpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op), loc_map, vmap, fr))
    else:
        return -1

# Feed allocated operands directly to FMADD or FMSUB (`sub-p` selects `fmsub-*`). Use d30/d31 for
# missing inputs and borrow a third register only when all inputs and the result lack registers.
def xa_be_a64_emit_fma_op(sub_p, dst_xloc, d0_ty, op_a, op_b, op_c, loc_map, vmap, fr, data_map, st):
    f32_p = al_equal(str(d0_ty), "f32")
    ety = ("f32" if al_truthy(f32_p) else "f64")
    opc = (sym("fmsub-s") if (al_truthy(sub_p) and al_truthy(f32_p)) else (sym("fmsub-d") if al_truthy(sub_p) else (sym("fmadd-s") if al_truthy(f32_p) else sym("fmadd-d"))))
    dx = xa_be_a64_op_fpr_id(dst_xloc)
    ax = xa_be_a64_op_fpr_reg(op_a, loc_map, vmap, fr)
    bx = xa_be_a64_op_fpr_reg(op_b, loc_map, vmap, fr)
    cx = xa_be_a64_op_fpr_reg(op_c, loc_map, vmap, fr)
    r_d = (dx if (dx >= 0) else 30)
    ra = (ax if (ax >= 0) else 30)
    rb = (bx if (bx >= 0) else (31 if (ax < 0) else 30))
    borrow_p = (al_bool((cx < 0)) and (al_bool((ax < 0)) and (al_bool((bx < 0)) and al_bool((dx < 0)))))
    rc = (cx if (cx >= 0) else (30 if ((ax >= 0) and (bx >= 0)) else (31 if ((ax >= 0) or (bx >= 0)) else (xa_be_a64_pick_fpr_temp([30, 31]) if al_truthy(borrow_p) else dx))))
    tmp1 = xa_be_a64_fr_tmp1(fr)
    s0 = (xa_be_a64_fpr_save_st(fr, 29, tmp1, rc, st) if al_truthy(borrow_p) else st)
    s1 = (
        xa_be_a64_load_op_fpr_typed(op_a, ety, ra, loc_map, vmap, fr, data_map, s0)
        if (ax < 0)
        else s0
    )
    s2 = (
        xa_be_a64_load_op_fpr_typed(op_b, ety, rb, loc_map, vmap, fr, data_map, s1)
        if (bx < 0)
        else s1
    )
    s3 = (
        xa_be_a64_load_op_fpr_typed(op_c, ety, rc, loc_map, vmap, fr, data_map, s2)
        if (cx < 0)
        else s2
    )
    s4 = xa_be_a64_emit([opc, r_d, ra, rb, rc], s3)
    s5 = (xa_be_a64_fpr_rest_st(fr, rc, 29, tmp1, s4) if al_truthy(borrow_p) else s4)
    return xa_be_a64_store_fpr(dst_xloc, r_d, fr, s5)

# Feed allocated operands directly to FMADD (`a * b + c`).
def xa_be_a64_emit_fma(dst_xloc, d0_ty, op_a, op_b, op_c, loc_map, vmap, fr, data_map, st):
    return xa_be_a64_emit_fma_op(None, dst_xloc, d0_ty, op_a, op_b, op_c, loc_map, vmap, fr, data_map, st)

# Convert directly from an allocated FP source, materializing only spilled or immediate operands.
def xa_be_a64_emit_fcvt(opc, ety, dst, op, loc_map, vmap, fr, data_map, st):
    dx = xa_be_a64_op_fpr_id(dst)
    rd = (dx if (dx >= 0) else 30)
    sx = xa_be_a64_op_fpr_reg(op, loc_map, vmap, fr)
    rs = (sx if (sx >= 0) else rd)
    s0 = (st if (sx >= 0) else xa_be_a64_load_op_fpr_typed(op, ety, rs, loc_map, vmap, fr, data_map, st))
    return xa_be_a64_store_fpr(dst, rd, fr, xa_be_a64_emit([opc, rd, rs], s0))

# Widen the low 16 input bits with baseline FCVT, which preserves a NaN's sign and quieted payload.
# local
def xa_be_a64_emit_f16_widen(dst, op, loc_map, vmap, fr, data_map, st):
    dx = xa_be_a64_op_fpr_id(dst)
    rd = (dx if (dx >= 0) else 30)
    sx = xa_be_a64_op_gpr_reg(op, loc_map, vmap, fr)
    rs = (sx if (sx >= 0) else 16)
    s0 = (st if (sx >= 0) else xa_be_a64_load_op_gpr(op, rs, loc_map, vmap, fr, None, data_map, st))
    __th_1 = s0
    __th_2 = xa_be_a64_emit([sym("fmov-sx"), rd, rs], __th_1)
    __th_3 = xa_be_a64_emit([sym("fcvt-sh"), rd, rd], __th_2)
    return xa_be_a64_store_fpr(dst, rd, fr, __th_3)

# Narrow with one IEEE rounding, replacing every unordered input with the positive canonical half NaN.
# local
def xa_be_a64_emit_f16_narrow(dst, op, loc_map, vmap, fr, data_map, st):
    dx = xa_be_a64_op_gpr_id(dst)
    rd = (dx if (dx >= 0) else 16)
    rc = (16 if al_num_eq(rd, 17) else 17)
    sx = xa_be_a64_op_fpr_reg(op, loc_map, vmap, fr)
    rs = (sx if (sx >= 0) else 30)
    s0 = (
        st
        if (sx >= 0)
        else xa_be_a64_load_op_fpr_typed(op, "f32", rs, loc_map, vmap, fr, data_map, st)
    )
    __th_1 = s0
    __th_2 = xa_be_a64_emit([sym("fcmp-s"), rs, rs], __th_1)
    __th_3 = xa_be_a64_emit([sym("fcvt-hs"), 30, rs], __th_2)
    __th_4 = xa_be_a64_emit([sym("v-umov-h"), rd, 30, 0], __th_3)
    __th_5 = xa_be_a64_emit([sym("movz"), rc, 32256, 0], __th_4)
    __th_6 = xa_be_a64_emit([sym("csel"), rd, rc, rd, "vs"], __th_5)
    return xa_be_a64_store_gpr(dst, rd, __th_6)

# Emit `fcmp-d` (promoting f32 operands via `fcvt-ds`) into NZCV flags and return the normalized predicate.
def xa_be_a64_emit_fcmp_flags(args, valtbl, loc_map, vmap, fr, data_map, st):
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
    ax = (
        xa_be_a64_op_fpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_a), loc_map, vmap, fr))
        if al_eq(xa_air_v_op_tag(op_a), sym("var"))
        else -1
    )
    bx = (
        xa_be_a64_op_fpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_b), loc_map, vmap, fr))
        if al_eq(xa_air_v_op_tag(op_b), sym("var"))
        else -1
    )
    la = (ax if ((ax >= 0) and (not al_truthy(f32_p))) else 30)
    rb = (bx if ((bx >= 0) and (not al_truthy(f32_p))) else 31)
    s0 = (
        xa_be_a64_load_op_fpr_typed(
            op_a,
            ("f32" if al_truthy(f32_p) else "f64"),
            30,
            loc_map,
            vmap,
            fr,
            data_map,
            st
        )
        if al_num_eq(la, 30)
        else st
    )
    s0b = (xa_be_a64_emit([sym("fcvt-ds"), 30, 30], s0) if al_truthy(f32_p) else s0)
    s1 = (
        xa_be_a64_load_op_fpr_typed(
            op_b,
            ("f32" if al_truthy(f32_p) else "f64"),
            31,
            loc_map,
            vmap,
            fr,
            data_map,
            s0b
        )
        if al_num_eq(rb, 31)
        else s0b
    )
    __th_1 = (xa_be_a64_emit([sym("fcvt-ds"), 31, 31], s1) if al_truthy(f32_p) else s1)
    __th_2 = xa_be_a64_emit([sym("fcmp-d"), la, rb], __th_1)
    return cons(pred, __th_2)

# Map IEEE-754 float predicates representable by a single ARMv8 condition code after `fcmp-d` (all except `ueq`/`one`).
def xa_be_a64_fcmp_single_cc(pred):
    if (al_equal(pred, "oeq") or al_equal(pred, "eq")):
        return "eq"
    elif (al_equal(pred, "une") or al_equal(pred, "ne")):
        return "ne"
    elif (al_equal(pred, "olt") or al_equal(pred, "lt")):
        return "mi"
    elif (al_equal(pred, "ole") or al_equal(pred, "le")):
        return "ls"
    elif (al_equal(pred, "ogt") or al_equal(pred, "gt")):
        return "gt"
    elif (al_equal(pred, "oge") or al_equal(pred, "ge")):
        return "ge"
    elif al_equal(pred, "ult"):
        return "lt"
    elif al_equal(pred, "ule"):
        return "le"
    elif al_equal(pred, "ugt"):
        return "hi"
    elif al_equal(pred, "uge"):
        return "pl"
    elif al_equal(pred, "ord"):
        return "vc"
    elif al_equal(pred, "uno"):
        return "vs"
    else:
        return None

# Materialize an IEEE-754 floating-point comparison to 0/1 via `cset` (combining two `cset`s for `ueq`/`one`).
def xa_be_a64_emit_fcmp(dst_xloc, args, valtbl, loc_map, vmap, fr, data_map, st):
    res = xa_be_a64_emit_fcmp_flags(args, valtbl, loc_map, vmap, fr, data_map, st)
    pred = head(res)
    s0 = tail(res)
    dg = xa_be_a64_op_gpr_id(dst_xloc)
    r_d = (dg if (dg >= 0) else 16)
    cc1 = xa_be_a64_fcmp_single_cc(pred)
    s1 = (xa_be_a64_emit([sym("cset"), r_d, cc1], s0) if (not (cc1 is None)) else ((
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            xa_be_a64_emit([sym("orr-r"), r_d, r_d, 17], __th_3)
                    )(xa_be_a64_emit([sym("cset"), r_d, "vs"], __th_2))
            )(xa_be_a64_emit([sym("cset"), 17, "eq"], __th_1))
    )(s0) if al_equal(pred, "ueq") else (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            xa_be_a64_emit([sym("orr-r"), r_d, r_d, 17], __th_3)
                    )(xa_be_a64_emit([sym("cset"), r_d, "gt"], __th_2))
            )(xa_be_a64_emit([sym("cset"), 17, "mi"], __th_1))
    )(s0)))
    return xa_be_a64_store_gpr(dst_xloc, r_d, s1)

# Parse leading decimal digits from `s` starting at `i` until `.` or end of string.
# local
def xa_be_a64_parse_major_loop(s, i, n, acc):
    if (i >= n):
        return acc
    else:
        c = al_at(s, i)
        if ((c >= 48) and (c <= 57)):
            return xa_be_a64_parse_major_loop(s, al_wrap((i + 1)), n, al_wrap((al_wrap((acc * 10)) + al_wrap((c - 48)))))
        else:
            return acc

# Extract the major version integer from a packed `major<<16|...` minos int or `"major.minor..."` string (default 17).
def xa_be_a64_minos_major(v):
    if (v is None):
        return 17
    elif numberp(v):
        if (v > 0):
            return (v >> 16)
        else:
            return 17
    elif (stringp(v) and (al_len(v) > 0)):
        return xa_be_a64_parse_major_loop(v, 0, al_len(v), 0)
    else:
        return 17

# Return `mt-opts` with slot 6 (`a64-lse-mode`: `'on` or `'off`) set when `lse-mode` is non-nil; else `mo` unchanged.
def xa_be_a64_mt_opts_with_lse(mo, lse_mode):
    if (lse_mode is None):
        return mo
    else:
        strict_c = (xa_nth_safe(7, mo) if pairp(mo) else None)
        dp_mode = (xa_nth_safe(8, mo) if pairp(mo) else None)
        base = [
            (xa_nth_safe(0, mo) if pairp(mo) else None),
            (xa_nth_safe(1, mo) if pairp(mo) else None),
            (xa_nth_safe(2, mo) if pairp(mo) else None),
            (xa_nth_safe(3, mo) if pairp(mo) else ""),
            (xa_nth_safe(4, mo) if pairp(mo) else 0),
            (xa_nth_safe(5, mo) if pairp(mo) else 0),
            (sym("off") if al_eq(lse_mode, sym("off")) else sym("on"))
        ]
        if (not (dp_mode is None)):
            return xa_append_fast(base, [strict_c, dp_mode])
        elif (strict_c is None):
            return base
        else:
            return xa_append_fast(base, [strict_c])

# Return `mt-opts` with slot 8 (`a64-dotprod-mode`: `'on` or `'off`) set when `dp-mode` is non-nil; else `mo`.
def xa_be_a64_mt_opts_with_dotprod(mo, dp_mode):
    if (dp_mode is None):
        return mo
    else:
        return [
            (xa_nth_safe(0, mo) if pairp(mo) else None),
            (xa_nth_safe(1, mo) if pairp(mo) else None),
            (xa_nth_safe(2, mo) if pairp(mo) else None),
            (xa_nth_safe(3, mo) if pairp(mo) else ""),
            (xa_nth_safe(4, mo) if pairp(mo) else 0),
            (xa_nth_safe(5, mo) if pairp(mo) else 0),
            (xa_nth_safe(6, mo) if pairp(mo) else None),
            (xa_nth_safe(7, mo) if pairp(mo) else None),
            (sym("off") if al_eq(dp_mode, sym("off")) else sym("on"))
        ]

# Return `cmod` with ARMv8.2-A `+dotprod` override (`'on`/`'off`) stored in `mt-opts` slot 8 when `dp-mode` is non-nil.
def xa_be_a64_cmod_with_dotprod(cmod, dp_mode):
    if ((dp_mode is None) or (cmod is None)):
        return cmod
    else:
        cf = xa_cmod_cflags(cmod)
        mo1 = xa_be_a64_mt_opts_with_dotprod(xa_cmod_mt_opts(cmod), dp_mode)
        return xa_cmod_set_cflags(cmod, xa_cflags_with_mt(cf, mo1))

# Return `cmod` with ARMv8.1-A LSE override (`'on`/`'off`) stored in `mt-opts` slot 6 when `lse-mode` is non-nil.
def xa_be_a64_cmod_with_lse(cmod, lse_mode):
    if ((lse_mode is None) or (cmod is None)):
        return cmod
    else:
        cf = xa_cmod_cflags(cmod)
        mo1 = xa_be_a64_mt_opts_with_lse(xa_cmod_mt_opts(cmod), lse_mode)
        return xa_cmod_set_cflags(cmod, xa_cflags_with_mt(cf, mo1))

# Return true when `cmod` should emit ARMv8.1-A LSE atomics (explicit `--a64-lse`/`--no-a64-lse`, else auto on
# Darwin, iOS-sim, and iOS with `minos >= 16`; iOS `< 16` and Linux/Android default to ARMv8.0 LL/SC).
def xa_be_a64_use_lse_p(cmod):
    if (cmod is None):
        return None
    else:
        mo = xa_cmod_mt_opts(cmod)
        mode = (xa_nth_safe(6, mo) if pairp(mo) else None)
        if al_eq(mode, sym("off")):
            return None
        elif (not (mode is None)):
            return True
        else:
            td = xa_cmod_target_desc(cmod)
            if (td is None):
                return None
            else:
                os = xa_tgt_os(td)
                if (al_equal(os, "darwin") or al_equal(os, "ios-sim")):
                    return True
                elif al_equal(os, "ios"):
                    return al_bool((xa_be_a64_minos_major((xa_nth_safe(4, mo) if pairp(mo) else None)) >= 16))
                else:
                    return None

# Scan argv tail after `--` for `--a64-lse` (`'on`) / `--no-a64-lse` (`'off`), skipping value-taking object flags;
# last flag wins, else `nil`.
def xa_be_a64_cli_lse_after_dd_p(argv, seen_dd, mode):
    if (not pairp(argv)):
        return mode
    else:
        a = head(argv)
        rest = tail(argv)
        if (not al_truthy(seen_dd)):
            return xa_be_a64_cli_lse_after_dd_p(rest, al_equal(a, "--"), mode)
        elif al_equal(a, "--a64-lse"):
            return xa_be_a64_cli_lse_after_dd_p(rest, True, sym("on"))
        elif al_equal(a, "--no-a64-lse"):
            return xa_be_a64_cli_lse_after_dd_p(rest, True, sym("off"))
        elif al_truthy(xa_ffi_cli_obj_val_flag_p(a)):
            if pairp(rest):
                return xa_be_a64_cli_lse_after_dd_p(tail(rest), True, mode)
            else:
                return mode
        else:
            return xa_be_a64_cli_lse_after_dd_p(rest, True, mode)

# Return `'on`, `'off`, or `nil` based on `--a64-lse` / `--no-a64-lse` after `--` in compiler process argv.
# !caps: (!io !try)
def xa_be_a64_cli_lse_p():
    r = xa_try((lambda : sys_argv()))
    if (al_eq(r[0], sym("ok")) and pairp(r[1])):
        return xa_be_a64_cli_lse_after_dd_p(tail(r[1]), None, None)
    else:
        return None

# Scan argv tail after `--` for `--a64-dotprod` (`'on`) / `--no-a64-dotprod` (`'off`), skipping value flags.
# local
def xa_be_a64_cli_dp_after_dd_p(argv, seen_dd, mode):
    if (not pairp(argv)):
        return mode
    else:
        a = head(argv)
        rest = tail(argv)
        if (not al_truthy(seen_dd)):
            return xa_be_a64_cli_dp_after_dd_p(rest, al_equal(a, "--"), mode)
        elif al_equal(a, "--a64-dotprod"):
            return xa_be_a64_cli_dp_after_dd_p(rest, True, sym("on"))
        elif al_equal(a, "--no-a64-dotprod"):
            return xa_be_a64_cli_dp_after_dd_p(rest, True, sym("off"))
        elif al_truthy(xa_ffi_cli_obj_val_flag_p(a)):
            if pairp(rest):
                return xa_be_a64_cli_dp_after_dd_p(tail(rest), True, mode)
            else:
                return mode
        else:
            return xa_be_a64_cli_dp_after_dd_p(rest, True, mode)

# Return `'on`, `'off`, or `nil` based on `--a64-dotprod` / `--no-a64-dotprod` after `--` in compiler process argv.
# !caps: (!io !try)
def xa_be_a64_cli_dotprod_p():
    r = xa_try((lambda : sys_argv()))
    if (al_eq(r[0], sym("ok")) and pairp(r[1])):
        return xa_be_a64_cli_dp_after_dd_p(tail(r[1]), None, None)
    else:
        return None

# Return true when AArch64 ARMv8.2-A `+dotprod` `sdot` should be emitted (pure: OFF by default on every AArch64
# target, including Apple iOS/macOS, enabled only when explicit `--a64-dotprod` sets `mt-opts` slot 8).
def xa_be_a64_use_dotprod_p(cmod):
    if (cmod is None):
        return None
    else:
        mo = xa_cmod_mt_opts(cmod)
        mode = (xa_nth_safe(8, mo) if pairp(mo) else None)
        return (al_bool((not (mode is None))) and al_bool((not al_eq(mode, sym("off")))))

# Select the width-specific ARMv8.1-A LSE opcode for `kind` (`"cas"`, `"xadd"`, or `"xchg"`) and `mty`.
# local
def xa_be_a64_lse_op(kind, mty):
    if al_equal(kind, "cas"):
        if (al_equal(mty, "b1") or al_equal(mty, "i8")):
            return sym("casal-b")
        elif al_equal(mty, "i16"):
            return sym("casal-h")
        elif (al_equal(mty, "i32") or al_equal(mty, "f32")):
            return sym("casal-w")
        else:
            return sym("casal-x")
    elif al_equal(kind, "xadd"):
        if (al_equal(mty, "b1") or al_equal(mty, "i8")):
            return sym("ldaddal-b")
        elif al_equal(mty, "i16"):
            return sym("ldaddal-h")
        elif (al_equal(mty, "i32") or al_equal(mty, "f32")):
            return sym("ldaddal-w")
        else:
            return sym("ldaddal-x")
    else:
        if (al_equal(mty, "b1") or al_equal(mty, "i8")):
            return sym("swpal-b")
        elif al_equal(mty, "i16"):
            return sym("swpal-h")
        elif (al_equal(mty, "i32") or al_equal(mty, "f32")):
            return sym("swpal-w")
        else:
            return sym("swpal-x")

# Lower atomic `cas`, `xadd`, or `xchg` via single-instruction ARMv8.1-A LSE (`casal`/`ldaddal`/`swpal`).
# local
def xa_be_a64_emit_atomic_lse(kind, mty, dsts, args, loc_map, vmap, fr, data_map, st):
    op_base = nth(0, args)
    op_off = nth(1, args)
    is_cas = al_equal(kind, "cas")
    op_old = (nth(2, args) if al_truthy(is_cas) else None)
    op_val = (nth(3, args) if al_truthy(is_cas) else nth(2, args))
    d0_xloc = (
        xa_be_a64_vreg_loc(xa_air_v_dst_name(nth(0, dsts)), loc_map, vmap, fr)
        if pairp(dsts)
        else None
    )
    d1_xloc = (
        xa_be_a64_vreg_loc(xa_air_v_dst_name(nth(1, dsts)), loc_map, vmap, fr)
        if (al_truthy(is_cas) and (xa_list_len(dsts) >= 2))
        else None
    )
    bg = (
        xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_base), loc_map, vmap, fr))
        if al_eq(xa_air_v_op_tag(op_base), sym("var"))
        else -1
    )
    og = (
        xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_off), loc_map, vmap, fr))
        if al_eq(xa_air_v_op_tag(op_off), sym("var"))
        else -1
    )
    oldg = (
        xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_old), loc_map, vmap, fr))
        if (al_truthy(is_cas) and al_eq(xa_air_v_op_tag(op_old), sym("var")))
        else -1
    )
    vg = (
        xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_val), loc_map, vmap, fr))
        if al_eq(xa_air_v_op_tag(op_val), sym("var"))
        else -1
    )
    f0 = ([bg] if (bg >= 0) else None)
    f1 = (cons(og, f0) if (og >= 0) else f0)
    f2 = (cons(oldg, f1) if (oldg >= 0) else f1)
    forb_in = (cons(vg, f2) if (vg >= 0) else f2)
    t0 = xa_be_a64_pick_gpr_temp(forb_in)
    t1 = xa_be_a64_pick_gpr_temp(cons(t0, forb_in))
    t2 = xa_be_a64_pick_gpr_temp(cons(t1, cons(t0, forb_in)))
    tmp0 = xa_be_a64_fr_tmp0(fr)
    tmp1 = xa_be_a64_fr_tmp1(fr)
    tmp2 = xa_be_a64_fr_tmp2(fr)
    tmp3 = xa_be_a64_fr_tmp3(fr)
    lse_op = xa_be_a64_lse_op(kind, mty)
    s0 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            xa_be_a64_emit_store_off(sym("x"), t2, 29, tmp2, 17, __th_3)
                    )(xa_be_a64_emit_store_off(sym("x"), t1, 29, tmp1, 17, __th_2))
            )(xa_be_a64_emit_store_off(sym("x"), t0, 29, tmp0, 17, __th_1))
    )(st)
    s1 = ((
        lambda __th_1:
            (
                lambda __th_2:
                    xa_be_a64_emit([sym("fmov-xs"), t0, 30], __th_2)
            )(xa_be_a64_load_op_fpr_typed(op_val, "f32", 30, loc_map, vmap, fr, data_map, __th_1))
    )(s0) if al_equal(mty, "f32") else ((
        lambda __th_1:
            (
                lambda __th_2:
                    xa_be_a64_emit([sym("fmov-xd"), t0, 30], __th_2)
            )(xa_be_a64_load_op_fpr(op_val, 30, loc_map, vmap, fr, data_map, __th_1))
    )(s0) if al_equal(mty, "f64") else xa_be_a64_load_op_gpr(op_val, t0, loc_map, vmap, fr, None, data_map, s0)))
    s1b = (
        (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_a64_emit([sym("cset"), t0, "ne"], __th_2)
                )(xa_be_a64_emit([sym("cmp-i"), t0, 0], __th_1))
        )(s1)
        if al_equal(mty, "b1")
        else s1
    )
    s2 = (
        (
            lambda st_o:
                ((
                    lambda __th_1:
                        (
                            lambda __th_2:
                                xa_be_a64_emit([sym("cset"), t1, "ne"], __th_2)
                        )(xa_be_a64_emit([sym("cmp-i"), t1, 0], __th_1))
                )(st_o) if al_equal(mty, "b1") else (xa_be_a64_emit([sym("and-bm"), t1, t1, 0, 7], st_o) if al_equal(mty, "i8") else (xa_be_a64_emit([sym("and-bm"), t1, t1, 0, 15], st_o) if al_equal(mty, "i16") else (xa_be_a64_emit([sym("and-bm"), t1, t1, 0, 31], st_o) if (al_equal(mty, "i32") or al_equal(mty, "f32")) else st_o))))
        )(((
                lambda __th_1:
                    (
                        lambda __th_2:
                            xa_be_a64_emit([sym("fmov-xs"), t1, 30], __th_2)
                    )(xa_be_a64_load_op_fpr_typed(op_old, "f32", 30, loc_map, vmap, fr, data_map, __th_1))
            )(s1b) if al_equal(mty, "f32") else ((
                lambda __th_1:
                    (
                        lambda __th_2:
                            xa_be_a64_emit([sym("fmov-xd"), t1, 30], __th_2)
                    )(xa_be_a64_load_op_fpr(op_old, 30, loc_map, vmap, fr, data_map, __th_1))
            )(s1b) if al_equal(mty, "f64") else xa_be_a64_load_op_gpr(op_old, t1, loc_map, vmap, fr, None, data_map, s1b))))
        if al_truthy(is_cas)
        else s1b
    )
    s3 = xa_be_a64_emit_addr_add(t2, op_base, op_off, loc_map, vmap, fr, data_map, s2)
    s4 = (
        (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (
                                    lambda __th_4:
                                        xa_be_a64_emit([sym("cset"), 17, "eq"], __th_4)
                                )(xa_be_a64_emit([sym("cmp-r"), 16, t1], __th_3))
                        )(xa_be_a64_emit([lse_op, 16, t0, t2], __th_2))
                )(xa_be_a64_emit([sym("mov-rr"), 16, t1], __th_1))
        )(s3)
        if al_truthy(is_cas)
        else xa_be_a64_emit([lse_op, t0, 16, t2], s3)
    )
    s5a = (
        lambda __th_1:
            (
                lambda __th_2:
                    xa_be_a64_emit_store_off(sym("x"), t2, 29, tmp3, 16, __th_2)
            )(xa_be_a64_emit([sym("mov-rr"), t2, 16], __th_1))
    )(s4)
    s5b = (
        (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                xa_be_a64_emit_store_off(sym("x"), t2, 29, tmp0, 17, __th_3)
                        )(xa_be_a64_emit_load_off(sym("x"), t0, 29, tmp0, 17, __th_2))
                )(xa_be_a64_emit([sym("mov-rr"), t2, 17], __th_1))
        )(s5a)
        if al_truthy(is_cas)
        else xa_be_a64_emit_load_off(sym("x"), t0, 29, tmp0, 17, s5a)
    )
    s5 = (
        lambda __th_1:
            (
                lambda __th_2:
                    xa_be_a64_emit_load_off(sym("x"), t2, 29, tmp2, 17, __th_2)
            )(xa_be_a64_emit_load_off(sym("x"), t1, 29, tmp1, 17, __th_1))
    )(s5b)
    s6 = (
        s5
        if (d0_xloc is None)
        else (
            lambda sr:
                ((
                    lambda __th_1:
                        (
                            lambda __th_2:
                                xa_be_a64_store_fpr(d0_xloc, 30, fr, __th_2)
                        )(xa_be_a64_emit([sym("fmov-sx"), 30, 16], __th_1))
                )(sr) if al_equal(mty, "f32") else ((
                    lambda __th_1:
                        (
                            lambda __th_2:
                                xa_be_a64_store_fpr(d0_xloc, 30, fr, __th_2)
                        )(xa_be_a64_emit([sym("fmov-dx"), 30, 16], __th_1))
                )(sr) if al_equal(mty, "f64") else (
                    lambda __th_1:
                        (
                            lambda __th_2:
                                xa_be_a64_store_gpr(d0_xloc, 16, __th_2)
                        )(xa_be_a64_wrap_reg_width(16, mty, al_bool((not al_equal(mty, "b1"))), __th_1))
                )(sr)))
        )(xa_be_a64_emit_load_off(sym("x"), 16, 29, tmp3, 17, s5))
    )
    if (d1_xloc is None):
        return s6
    else:
        __th_1 = s6
        __th_2 = xa_be_a64_emit_load_off(sym("x"), 16, 29, tmp0, 17, __th_1)
        return xa_be_a64_store_gpr(d1_xloc, 16, __th_2)

# Atomic ops (<64b or 64b via ARMv8.1-A LSE when active, else baseline ARMv8.0 ldaxr/stlxr).
def xa_be_a64_emit_atomic(kind, mty, dsts, args, loc_map, vmap, fr, data_map, st):
    if al_truthy(xa_be_a64_use_lse_p(nth(2, st))):
        return xa_be_a64_emit_atomic_lse(kind, mty, dsts, args, loc_map, vmap, fr, data_map, st)
    else:
        op_base = nth(0, args)
        op_off = nth(1, args)
        is_cas = al_equal(kind, "cas")
        is_xadd = al_equal(kind, "xadd")
        op_old = (nth(2, args) if al_truthy(is_cas) else None)
        op_val = (nth(3, args) if al_truthy(is_cas) else nth(2, args))
        d0_xloc = (
            xa_be_a64_vreg_loc(xa_air_v_dst_name(nth(0, dsts)), loc_map, vmap, fr)
            if pairp(dsts)
            else None
        )
        d1_xloc = (
            xa_be_a64_vreg_loc(xa_air_v_dst_name(nth(1, dsts)), loc_map, vmap, fr)
            if (al_truthy(is_cas) and (xa_list_len(dsts) >= 2))
            else None
        )
        bg = (
            xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_base), loc_map, vmap, fr))
            if al_eq(xa_air_v_op_tag(op_base), sym("var"))
            else -1
        )
        og = (
            xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_off), loc_map, vmap, fr))
            if al_eq(xa_air_v_op_tag(op_off), sym("var"))
            else -1
        )
        oldg = (
            xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_old), loc_map, vmap, fr))
            if (al_truthy(is_cas) and al_eq(xa_air_v_op_tag(op_old), sym("var")))
            else -1
        )
        vg = (
            xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_val), loc_map, vmap, fr))
            if al_eq(xa_air_v_op_tag(op_val), sym("var"))
            else -1
        )
        f0 = ([bg] if (bg >= 0) else None)
        f1 = (cons(og, f0) if (og >= 0) else f0)
        f2 = (cons(oldg, f1) if (oldg >= 0) else f1)
        forb_in = (cons(vg, f2) if (vg >= 0) else f2)
        t0 = xa_be_a64_pick_gpr_temp(forb_in)
        t1 = xa_be_a64_pick_gpr_temp(cons(t0, forb_in))
        t2 = xa_be_a64_pick_gpr_temp(cons(t1, cons(t0, forb_in)))
        t3 = xa_be_a64_pick_gpr_temp(cons(t2, cons(t1, cons(t0, forb_in))))
        tmp0 = xa_be_a64_fr_tmp0(fr)
        tmp1 = xa_be_a64_fr_tmp1(fr)
        tmp2 = xa_be_a64_fr_tmp2(fr)
        tmp3 = xa_be_a64_fr_tmp3(fr)
        ldaxr_op = (sym("ldaxr-b") if (al_equal(mty, "b1") or al_equal(mty, "i8")) else (sym("ldaxr-h") if al_equal(mty, "i16") else (sym("ldaxr-w") if (al_equal(mty, "i32") or al_equal(mty, "f32")) else sym("ldaxr-x"))))
        stlxr_op = (sym("stlxr-b") if (al_equal(mty, "b1") or al_equal(mty, "i8")) else (sym("stlxr-h") if al_equal(mty, "i16") else (sym("stlxr-w") if (al_equal(mty, "i32") or al_equal(mty, "f32")) else sym("stlxr-x"))))
        lloop_r = xa_be_a64_new_lbl(".Latlp_", st)
        lloop = head(lloop_r)
        lfail_r = xa_be_a64_new_lbl(".Latfl_", tail(lloop_r))
        lfail = head(lfail_r)
        ldone_r = xa_be_a64_new_lbl(".Latdn_", tail(lfail_r))
        ldone = head(ldone_r)
        s0 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                xa_be_a64_emit_store_off(sym("x"), t1, 29, tmp1, 17, __th_3)
                        )(xa_be_a64_emit_store_off(sym("x"), t0, 29, tmp0, 17, __th_2))
                )(xa_be_a64_emit([sym("stp-pre"), t2, t3, 31, -2], __th_1))
        )(tail(ldone_r))
        s1 = ((
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_a64_emit([sym("fmov-xs"), t0, 30], __th_2)
                )(xa_be_a64_load_op_fpr_typed(op_val, "f32", 30, loc_map, vmap, fr, data_map, __th_1))
        )(s0) if al_equal(mty, "f32") else ((
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_a64_emit([sym("fmov-xd"), t0, 30], __th_2)
                )(xa_be_a64_load_op_fpr(op_val, 30, loc_map, vmap, fr, data_map, __th_1))
        )(s0) if al_equal(mty, "f64") else xa_be_a64_load_op_gpr(op_val, t0, loc_map, vmap, fr, None, data_map, s0)))
        s1b = (
            (
                lambda __th_1:
                    (
                        lambda __th_2:
                            xa_be_a64_emit([sym("cset"), t0, "ne"], __th_2)
                    )(xa_be_a64_emit([sym("cmp-i"), t0, 0], __th_1))
            )(s1)
            if al_equal(mty, "b1")
            else s1
        )
        s2 = (
            (
                lambda st_o:
                    ((
                        lambda __th_1:
                            (
                                lambda __th_2:
                                    xa_be_a64_emit([sym("cset"), t1, "ne"], __th_2)
                            )(xa_be_a64_emit([sym("cmp-i"), t1, 0], __th_1))
                    )(st_o) if al_equal(mty, "b1") else (xa_be_a64_emit([sym("and-bm"), t1, t1, 0, 7], st_o) if al_equal(mty, "i8") else (xa_be_a64_emit([sym("and-bm"), t1, t1, 0, 15], st_o) if al_equal(mty, "i16") else (xa_be_a64_emit([sym("and-bm"), t1, t1, 0, 31], st_o) if (al_equal(mty, "i32") or al_equal(mty, "f32")) else st_o))))
            )(((
                    lambda __th_1:
                        (
                            lambda __th_2:
                                xa_be_a64_emit([sym("fmov-xs"), t1, 30], __th_2)
                        )(xa_be_a64_load_op_fpr_typed(op_old, "f32", 30, loc_map, vmap, fr, data_map, __th_1))
                )(s1b) if al_equal(mty, "f32") else ((
                    lambda __th_1:
                        (
                            lambda __th_2:
                                xa_be_a64_emit([sym("fmov-xd"), t1, 30], __th_2)
                        )(xa_be_a64_load_op_fpr(op_old, 30, loc_map, vmap, fr, data_map, __th_1))
                )(s1b) if al_equal(mty, "f64") else xa_be_a64_load_op_gpr(op_old, t1, loc_map, vmap, fr, None, data_map, s1b))))
            if al_truthy(is_cas)
            else s1b
        )
        s3 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                xa_be_a64_emit([ldaxr_op, 16, t2], __th_3)
                        )(xa_be_a64_emit([sym("lbl"), lloop], __th_2))
                )(xa_be_a64_emit_addr_add(t2, op_base, op_off, loc_map, vmap, fr, data_map, __th_1))
        )(s2)
        s4 = ((
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                xa_be_a64_emit([sym("mov-rr"), 17, t0], __th_3)
                        )(xa_be_a64_emit([sym("bcond"), "ne", lfail], __th_2))
                )(xa_be_a64_emit([sym("cmp-r"), 16, t1], __th_1))
        )(s3) if al_truthy(is_cas) else (xa_be_a64_emit([sym("add-r"), 17, 16, t0], s3) if al_truthy(is_xadd) else xa_be_a64_emit([sym("mov-rr"), 17, t0], s3)))
        s5 = (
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
                                                                                                                                        xa_be_a64_emit_load_off(sym("x"), t1, 29, tmp1, 17, __th_16)
                                                                                                                                )(xa_be_a64_emit_store_off(sym("x"), t1, 29, tmp0, 17, __th_15))
                                                                                                                        )(xa_be_a64_emit_load_off(sym("x"), t0, 29, tmp0, 17, __th_14))
                                                                                                                )(xa_be_a64_emit_store_off(sym("x"), t0, 29, tmp3, 17, __th_13))
                                                                                                        )(xa_be_a64_emit([sym("mov-rr"), t1, 17], __th_12))
                                                                                                )(xa_be_a64_emit([sym("mov-rr"), t0, 16], __th_11))
                                                                                        )(xa_be_a64_emit([sym("ldp-post"), t2, t3, 31, 2], __th_10))
                                                                                )(xa_be_a64_emit([sym("dmb-ish")], __th_9))
                                                                        )(xa_be_a64_emit([sym("lbl"), ldone], __th_8))
                                                                )(xa_be_a64_emit([sym("movz"), 17, 0, 0], __th_7))
                                                        )(xa_be_a64_emit([sym("clrex")], __th_6))
                                                )(xa_be_a64_emit([sym("lbl"), lfail], __th_5))
                                        )(xa_be_a64_emit([sym("b"), ldone], __th_4))
                                )(xa_be_a64_emit([sym("movz"), 17, 1, 0], __th_3))
                        )(xa_be_a64_emit([sym("cbnz"), t3, lloop], __th_2))
                )(xa_be_a64_emit([stlxr_op, t3, 17, t2], __th_1))
        )(s4)
        s6 = (
            s5
            if (d0_xloc is None)
            else (
                lambda sr:
                    ((
                        lambda __th_1:
                            (
                                lambda __th_2:
                                    xa_be_a64_store_fpr(d0_xloc, 30, fr, __th_2)
                            )(xa_be_a64_emit([sym("fmov-sx"), 30, 16], __th_1))
                    )(sr) if al_equal(mty, "f32") else ((
                        lambda __th_1:
                            (
                                lambda __th_2:
                                    xa_be_a64_store_fpr(d0_xloc, 30, fr, __th_2)
                            )(xa_be_a64_emit([sym("fmov-dx"), 30, 16], __th_1))
                    )(sr) if al_equal(mty, "f64") else (
                        lambda __th_1:
                            (
                                lambda __th_2:
                                    xa_be_a64_store_gpr(d0_xloc, 16, __th_2)
                            )(xa_be_a64_wrap_reg_width(16, mty, al_bool((not al_equal(mty, "b1"))), __th_1))
                    )(sr)))
            )((lambda __th_1: xa_be_a64_emit_load_off(sym("x"), 16, 29, tmp3, 17, __th_1))(s5))
        )
        if (d1_xloc is None):
            return s6
        else:
            __th_1 = s6
            __th_2 = xa_be_a64_emit_load_off(sym("x"), 16, 29, tmp0, 17, __th_1)
            return xa_be_a64_store_gpr(d1_xloc, 16, __th_2)

# SIMD: AIR-L `v.*` ops lower to AArch64 AdvSIMD (NEON). Vector operands stay in their allocated V registers;
# v30/v31 (never allocated) stage spilled operands and results, x16/x17 are the GPR scratch. Every vector is at
# most 16 bytes (wider ones fail closed in xa-be-a64-v-chk-inst). 4- and 8-byte vectors use the 64-bit
# arrangement (i64/f64 lanes always 2D) and lanes past a vector's own are don't-care. Forms without a NEON
# instruction (i64 multiply, most horizontal reductions) keep the lane-by-lane emulation on [x29+tmp0..tmp2].
# Decode an AIR `(vec elem lanes)` type into `(elem-type lanes elem-bytes total-bytes)`.
def xa_be_a64_vec_info(vty):
    if (pairp(vty) and al_eq(head(vty), sym("vec"))):
        ety = str(nth(1, vty))
        lanes = nth(2, vty)
        eb = xa_air_scalar_type_bytes(ety)
        return [ety, lanes, eb, al_wrap((lanes * eb))]
    else:
        return ["f64", 2, 8, 16]

# NEON arrangement of an AIR vector type: the Q form for vectors over 8 bytes, the 64-bit form otherwise (i64/f64
# lanes are always 2D, whose second lane a narrower vector ignores).
def xa_be_a64_v_arr_of(vty):
    vi = xa_be_a64_vec_info(vty)
    eb = nth(2, vi)
    q = al_bool((nth(3, vi) > 8))
    if al_num_eq(eb, 1):
        if al_truthy(q):
            return sym("b16")
        else:
            return sym("b8")
    elif al_num_eq(eb, 2):
        if al_truthy(q):
            return sym("h8")
        else:
            return sym("h4")
    elif al_num_eq(eb, 4):
        if al_truthy(q):
            return sym("s4")
        else:
            return sym("s2")
    else:
        return sym("d2")

# Load/store width kind for a vector's bytes (4 -> S, 8 -> D, else Q: the 4/8/16-byte forms the backends share).
def xa_be_a64_v_mem_wk(vty):
    tb = nth(3, xa_be_a64_vec_info(vty))
    if (tb <= 4):
        return sym("s")
    elif (tb <= 8):
        return sym("d")
    else:
        return sym("q")

# V register holding a vector operand: its allocated register, else `scratch` after loading it. Returns (reg . st).
def xa_be_a64_v_src(op, scratch, loc_map, vmap, fr, data_map, st):
    r = xa_be_a64_op_fpr_reg(op, loc_map, vmap, fr)
    if (r >= 0):
        return cons(r, st)
    else:
        return cons(scratch, xa_be_a64_load_op_fpr(op, scratch, loc_map, vmap, fr, data_map, st))

# Register a vector result is computed into: its allocated V register, else `scratch` (see xa-be-a64-v-put).
def xa_be_a64_v_dst_reg(d0_xloc, scratch):
    dx = xa_be_a64_op_fpr_id(d0_xloc)
    if (dx >= 0):
        return dx
    else:
        return scratch

# Move a result computed in V register `reg` to its destination unless it already is that register.
def xa_be_a64_v_put(d0_xloc, reg, fr, st):
    if al_num_eq(xa_be_a64_op_fpr_id(d0_xloc), reg):
        return st
    else:
        return xa_be_a64_store_fpr(d0_xloc, reg, fr, st)

# GPR id of an AIR operand when it is a GPR-resident variable, else -1.
def xa_be_a64_op_gpr_reg(op, loc_map, vmap, fr):
    if al_eq(xa_air_v_op_tag(op), sym("var")):
        return xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op), loc_map, vmap, fr))
    else:
        return -1

# Resolve a `v.load`/`v.store` address: `(base disp nil)` for a GPR base plus an immediate offset, `(base nil off)`
# for a GPR base and GPR offset, else the sum computed into x16 as `(16 0 nil)`. Returns (form . st).
def xa_be_a64_v_addr(op_base, op_off, loc_map, vmap, fr, data_map, st):
    bg = xa_be_a64_op_gpr_reg(op_base, loc_map, vmap, fr)
    og = xa_be_a64_op_gpr_reg(op_off, loc_map, vmap, fr)
    if ((bg >= 0) and al_eq(xa_air_v_op_tag(op_off), sym("imm-i"))):
        return cons([bg, xa_air_v_op_arg1(op_off), None], st)
    elif ((bg >= 0) and (og >= 0)):
        return cons([bg, None, og], st)
    else:
        return cons([16, 0, None], xa_be_a64_emit_addr_add(16, op_base, op_off, loc_map, vmap, fr, data_map, st))

# Lower `v.load` of a 4/8/16-byte vector: one LDR S/D/Q from `[base, #disp]` or `[base, off]` into the result
# register (or v30 for a spilled result).
def xa_be_a64_emit_v_load(d0_xloc, d0_ty, rem, loc_map, vmap, fr, data_map, st):
    wk = xa_be_a64_v_mem_wk(d0_ty)
    rd = xa_be_a64_v_dst_reg(d0_xloc, 30)
    pa = xa_be_a64_v_addr(nth(0, rem), nth(1, rem), loc_map, vmap, fr, data_map, st)
    ad = head(pa)
    return xa_be_a64_v_put(d0_xloc, rd, fr, (
        xa_be_a64_emit_load_off(wk, rd, nth(0, ad), nth(1, ad), 17, tail(pa))
        if (nth(2, ad) is None)
        else xa_be_a64_emit(
            [
                (lambda __xar_k: (sym("ldr-rs") if al_equal(__xar_k, sym("s")) else (sym("ldr-rd") if al_equal(__xar_k, sym("d")) else sym("ldr-rq"))))(wk),
                rd,
                nth(0, ad),
                nth(2, ad),
                0
            ],
            tail(pa)
        )
    ))

# Lower `v.store` of a 4/8/16-byte vector: one STR S/D/Q of the value's V register (or v30 when spilled).
def xa_be_a64_emit_v_store(vty, rem, loc_map, vmap, fr, data_map, st):
    wk = xa_be_a64_v_mem_wk(vty)
    pv = xa_be_a64_v_src(nth(2, rem), 30, loc_map, vmap, fr, data_map, st)
    pa = xa_be_a64_v_addr(nth(0, rem), nth(1, rem), loc_map, vmap, fr, data_map, tail(pv))
    ad = head(pa)
    if (nth(2, ad) is None):
        return xa_be_a64_emit_store_off(wk, head(pv), nth(0, ad), nth(1, ad), 17, tail(pa))
    else:
        return xa_be_a64_emit(
            [
                (lambda __xar_k: (sym("str-rs") if al_equal(__xar_k, sym("s")) else (sym("str-rd") if al_equal(__xar_k, sym("d")) else sym("str-rq"))))(wk),
                head(pv),
                nth(0, ad),
                nth(2, ad),
                0
            ],
            tail(pa)
        )

# Lower `v.broadcast`: MOVI for a zero literal, DUP from the scalar's V register (float lanes) or GPR (integer
# lanes, truncated to the lane width), staging other sources in v31 (f32 literals narrowed) or x16.
# Lower `v.pack` / `v.packh`: pack low (`hi-p=nil`) or high (`hi-p=t`) `f64` lanes into `(vec f64 2)` via NEON `zip1.2d`.
# Stages spilled scalar `f64` operands with 8-byte `ldr d` (never 16-byte over-reading an 8-byte scalar slot!).
def xa_be_a64_emit_v_pack(d0_xloc, a_op, b_op, hi_p, valtbl, loc_map, vmap, fr, data_map, st):
    rd = xa_be_a64_v_dst_reg(d0_xloc, 30)
    ax = xa_be_a64_op_fpr_reg(a_op, loc_map, vmap, fr)
    bx = xa_be_a64_op_fpr_reg(b_op, loc_map, vmap, fr)
    vec_p = (hi_p if al_truthy(hi_p) else xa_air_v_vec_type_p(xa_air_v_op_type(a_op, valtbl)))
    ra = (ax if (ax >= 0) else 30)
    rb = (bx if (bx >= 0) else 31)
    s0 = (st if (ax >= 0) else (tail(xa_be_a64_v_src(a_op, 30, loc_map, vmap, fr, data_map, st)) if al_truthy(vec_p) else xa_be_a64_load_op_fpr_typed(a_op, "f64", 30, loc_map, vmap, fr, data_map, st)))
    s1 = (s0 if (bx >= 0) else (tail(xa_be_a64_v_src(b_op, 31, loc_map, vmap, fr, data_map, s0)) if al_truthy(vec_p) else xa_be_a64_load_op_fpr_typed(b_op, "f64", 31, loc_map, vmap, fr, data_map, s0)))
    s2 = (
        (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                xa_be_a64_emit([sym("v-zip1-d"), rd, 30, 31], __th_3)
                        )(xa_be_a64_emit([sym("v-dup-d"), 31, rb, 1], __th_2))
                )(xa_be_a64_emit([sym("v-dup-d"), 30, ra, 1], __th_1))
        )(s1)
        if al_truthy(hi_p)
        else xa_be_a64_emit([sym("v-zip1-d"), rd, ra, rb], s1)
    )
    return xa_be_a64_v_put(d0_xloc, rd, fr, s2)

# Lower `v.broadcast`: splat a scalar (zero, float, or integer) across every lane of `d0-ty`.
def xa_be_a64_emit_v_broadcast(d0_xloc, d0_ty, src_op, loc_map, vmap, fr, data_map, st):
    ety = nth(0, xa_be_a64_vec_info(d0_ty))
    arr = xa_be_a64_v_arr_of(d0_ty)
    tag = xa_air_v_op_tag(src_op)
    zero_p = (
        (al_eq(tag, sym("imm-i")) and al_equal(xa_air_v_op_arg1(src_op), 0)) or
        (al_eq(tag, sym("imm-f")) and al_equal(xa_air_v_op_arg1(src_op), "0.0"))
    )
    rd = xa_be_a64_v_dst_reg(d0_xloc, 30)
    return xa_be_a64_v_put(d0_xloc, rd, fr, (xa_be_a64_emit([sym("v-movi0"), rd], st) if al_truthy(zero_p) else ((
        lambda sx:
            (
                lambda rs:
                    (
                        lambda s0:
                            xa_be_a64_emit([sym("v-dup-elt"), arr, rd, rs, 0], s0)
                    )((
                            st
                            if (sx >= 0)
                            else xa_be_a64_load_op_fpr_typed(src_op, ety, 31, loc_map, vmap, fr, data_map, st)
                        ))
            )((sx if (sx >= 0) else 31))
    )(xa_be_a64_op_fpr_reg(src_op, loc_map, vmap, fr)) if (al_equal(ety, "f64") or al_equal(ety, "f32")) else (
        lambda sg:
            (
                lambda rs:
                    (
                        lambda s0:
                            xa_be_a64_emit([sym("v-dup-gpr"), arr, rd, rs], s0)
                    )((st if (sg >= 0) else xa_be_a64_load_op_gpr(src_op, 16, loc_map, vmap, fr, None, data_map, st)))
            )((sg if (sg >= 0) else 16))
    )(xa_be_a64_op_gpr_reg(src_op, loc_map, vmap, fr)))))

# Emit the scalar emulation of one i64 lane of `v.mul` / `v.fma` (a*b, or a*b + c, wrapping) in `tmp0..tmp2`.
def xa_be_a64_simd_lane_step(opstr, off, tmp0, tmp1, tmp2, t0, st):
    d_a = al_wrap((tmp0 + off))
    s1 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            xa_be_a64_emit([sym("mul"), 16, 16, t0], __th_3)
                    )(xa_be_a64_emit_load_off(sym("x"), t0, 29, al_wrap((tmp1 + off)), 17, __th_2))
            )(xa_be_a64_emit_load_off(sym("x"), 16, 29, d_a, 17, __th_1))
    )(st)
    s2 = (
        (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_a64_emit([sym("add-r"), 16, 16, t0], __th_2)
                )(xa_be_a64_emit_load_off(sym("x"), t0, 29, al_wrap((tmp2 + off)), 17, __th_1))
        )(s1)
        if al_equal(opstr, "v.fma")
        else s1
    )
    return xa_be_a64_emit_store_off(sym("x"), 16, 29, d_a, 17, s2)

# Unroll the i64 lane emulation across lanes `0..lanes-1`.
def xa_be_a64_simd_lane_loop(opstr, idx, lanes, tmp0, tmp1, tmp2, t0, st):
    if (idx >= lanes):
        return st
    else:
        return xa_be_a64_simd_lane_loop(opstr, al_wrap((idx + 1)), lanes, tmp0, tmp1, tmp2, t0, xa_be_a64_simd_lane_step(opstr, al_wrap((idx * 8)), tmp0, tmp1, tmp2, t0, st))

# Lower `v.mul`/`v.fma` on i64 lanes via staged scalar emulation in `tmp0..tmp2` (NEON lacks 64x64->64 `mul.2d`),
# keeping every emitted instruction inside the post-emission A64 mnemonic whitelist.
def xa_be_a64_emit_v_lane_op(opstr, d0_xloc, vty, op_a, op_b, op_c, loc_map, vmap, fr, data_map, st):
    vi = xa_be_a64_vec_info(vty)
    ety = nth(0, vi)
    chk = (
        True
        if al_equal(ety, "i64")
        else raise_err(("xa_be_a64: no lane emulation for " + opstr + " on " + ety))
    )
    tmp0 = xa_be_a64_fr_tmp0(fr)
    tmp1 = xa_be_a64_fr_tmp1(fr)
    tmp2 = xa_be_a64_fr_tmp2(fr)
    tmp3 = xa_be_a64_fr_tmp3(fr)
    t0 = xa_be_a64_pick_gpr_temp(None)
    s0 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    xa_be_a64_emit_store_off(sym("q"), 30, 29, tmp1, 17, __th_4)
                            )(xa_be_a64_load_op_fpr(op_b, 30, loc_map, vmap, fr, data_map, __th_3))
                    )(xa_be_a64_emit_store_off(sym("q"), 30, 29, tmp0, 17, __th_2))
            )(xa_be_a64_load_op_fpr(op_a, 30, loc_map, vmap, fr, data_map, __th_1))
    )(st)
    s1 = (
        s0
        if (op_c is None)
        else (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_a64_emit_store_off(sym("q"), 30, 29, tmp2, 17, __th_2)
                )(xa_be_a64_load_op_fpr(op_c, 30, loc_map, vmap, fr, data_map, __th_1))
        )(s0)
    )
    s2a = xa_be_a64_emit_store_off(sym("x"), t0, 29, tmp3, 17, s1)
    s2b = xa_be_a64_simd_lane_loop(opstr, 0, nth(1, vi), tmp0, tmp1, tmp2, t0, s2a)
    s2 = xa_be_a64_emit_load_off(sym("x"), t0, 29, tmp3, 17, s2b)
    dx = xa_be_a64_op_fpr_id(d0_xloc)
    if (dx >= 0):
        return xa_be_a64_emit_load_off(sym("q"), dx, 29, tmp0, 17, s2)
    else:
        return xa_be_a64_mov_xloc(d0_xloc, cons(sym("mem-simd"), tmp0), fr, s2)

# Fails closed (raises) when a `v.*` instruction's result or any operand (variable or `imm-type`) is a vector wider
# than 128 bits: the AArch64 lowering stages vectors through 16-byte temps. Returns t otherwise.
def xa_be_a64_v_chk_inst(opstr, args, d0_ty, valtbl):
    if (al_truthy(xa_be_a64_v_wide_ty_p(d0_ty)) or al_truthy(xa_be_a64_v_wide_ops_p(args, valtbl))):
        raise RuntimeError(("xa_be_a64: " + (opstr + " of a vector wider than 128 bits is x86-64 AVX only")))
    else:
        return True

# Whether an AIR type is a vector wider than 16 bytes.
def xa_be_a64_v_wide_ty_p(ty):
    return (pairp(ty) and (al_eq(head(ty), sym("vec")) and al_bool((nth(3, xa_be_a64_vec_info(ty)) > 16))))

# Whether any operand is a vector wider than 16 bytes (an `imm-type` payload or a variable's declared type).
def xa_be_a64_v_wide_ops_p(ops, valtbl):
    if (not pairp(ops)):
        return None
    elif al_truthy((
        lambda op:
            (
                al_or(
                    (
                        xa_be_a64_v_wide_ty_p(xa_air_v_op_arg1(op))
                        if al_eq(xa_air_v_op_tag(op), sym("imm-type"))
                        else None
                    ),
                    lambda: (
                        xa_be_a64_v_wide_ty_p(xa_air_v_op_type(op, valtbl))
                        if al_eq(xa_air_v_op_tag(op), sym("var"))
                        else None
                    )
                )
                if pairp(op)
                else None
            )
    )(head(ops))):
        return True
    else:
        return xa_be_a64_v_wide_ops_p(tail(ops), valtbl)

# NEON mnemonic for a lane-wise `v.add`/`v.mul`/`v.div`/`v.cmpeq`/`v.fma`/`v.or` on element type `ety`, or nil
# where NEON has no instruction (64-bit integer multiply), which keeps the lane emulation.
def xa_be_a64_v_neon_mn(opstr, ety):
    fl = (al_equal(ety, "f64") or al_equal(ety, "f32"))
    if al_equal(opstr, "v.add"):
        if al_truthy(fl):
            return sym("v-fadd")
        else:
            return sym("v-add")
    elif al_equal(opstr, "v.sub"):
        if al_truthy(fl):
            return sym("v-fsub")
        else:
            return sym("v-sub")
    elif al_equal(opstr, "v.mul"):
        if al_truthy(fl):
            return sym("v-fmul")
        elif al_equal(ety, "i64"):
            return None
        else:
            return sym("v-mul")
    elif al_equal(opstr, "v.div"):
        if al_truthy(fl):
            return sym("v-fdiv")
        else:
            return None
    elif al_equal(opstr, "v.min"):
        if (al_truthy(fl) or al_equal(ety, "i64")):
            return None
        else:
            return sym("v-smin")
    elif al_equal(opstr, "v.max"):
        if (al_truthy(fl) or al_equal(ety, "i64")):
            return None
        else:
            return sym("v-smax")
    elif al_equal(opstr, "v.cmpeq"):
        if al_truthy(fl):
            return sym("v-fcmeq")
        else:
            return sym("v-cmeq")
    elif al_equal(opstr, "v.cmpgt"):
        if al_truthy(fl):
            return sym("v-fcmgt")
        else:
            return sym("v-cmgt")
    elif al_equal(opstr, "v.fma"):
        if al_truthy(fl):
            return sym("v-fmla")
        elif al_equal(ety, "i64"):
            return None
        else:
            return sym("v-mla")
    elif al_equal(opstr, "v.or"):
        return sym("v-orr")
    elif al_equal(opstr, "v.and"):
        return sym("v-and")
    elif al_equal(opstr, "v.xor"):
        return sym("v-eor")
    else:
        return None

# Arrangement operand of a lane-wise NEON op: bytes (b8/b16) for the bitwise ORR, else the vector's lanes.
def xa_be_a64_v_op_arr(opstr, vty):
    if (al_equal(opstr, "v.or") or al_equal(opstr, "v.and") or al_equal(opstr, "v.xor")):
        if (nth(3, xa_be_a64_vec_info(vty)) > 8):
            return sym("b16")
        else:
            return sym("b8")
    else:
        return xa_be_a64_v_arr_of(vty)

# Lower `v.min`/`v.max` on f32/f64/i64 lanes via NEON `fcmgt`/`cmgt` + `bsl` so float NaN and -0.0/+0.0 match
# scalar `(if (< a b) a b)` / `(if (> a b) a b)` and x86-64 SSE `minps`/`minpd`/`maxps`/`maxpd` bit-for-bit.
def xa_be_a64_emit_v_neon_minmax(min_p, vty, d0_xloc, op_a, op_b, loc_map, vmap, fr, data_map, st):
    vi = xa_be_a64_vec_info(vty)
    ety = nth(0, vi)
    fl = (al_equal(ety, "f64") or al_equal(ety, "f32"))
    cmp_mn = (sym("v-fcmgt") if al_truthy(fl) else sym("v-cmgt"))
    arr = xa_be_a64_v_arr_of(vty)
    barr = (sym("b16") if (nth(3, vi) > 8) else sym("b8"))
    pa = xa_be_a64_v_src(op_a, 30, loc_map, vmap, fr, data_map, st)
    pb = xa_be_a64_v_src(op_b, 31, loc_map, vmap, fr, data_map, tail(pa))
    ra = head(pa)
    rb = head(pb)
    dx = xa_be_a64_op_fpr_id(d0_xloc)
    borrow = (
        (al_bool((dx < 0)) or (al_bool(al_num_eq(dx, ra)) or al_bool(al_num_eq(dx, rb)))) and
        (
            (al_bool(al_num_eq(ra, 30)) or al_bool(al_num_eq(rb, 30))) and
            (al_bool(al_num_eq(ra, 31)) or al_bool(al_num_eq(rb, 31)))
        )
    )
    rm = (dx if ((dx >= 0) and (not al_num_eq(dx, ra)) and (not al_num_eq(dx, rb))) else (30 if ((not al_num_eq(ra, 30)) and (not al_num_eq(rb, 30))) else (31 if ((not al_num_eq(ra, 31)) and (not al_num_eq(rb, 31))) else xa_be_a64_pick_fpr_temp([dx, 30, 31]))))
    s0 = (
        (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_a64_emit([sym("str-q"), rm, 31, 0], __th_2)
                )(xa_be_a64_emit([sym("sub-i"), 31, 31, 16], __th_1))
        )(tail(pb))
        if al_truthy(borrow)
        else tail(pb)
    )
    s1 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            xa_be_a64_v_put(d0_xloc, rm, fr, __th_3)
                    )(xa_be_a64_emit([sym("v-bsl"), barr, rm, ra, rb], __th_2))
            )(xa_be_a64_emit(
                    ([cmp_mn, arr, rm, rb, ra] if al_truthy(min_p) else [cmp_mn, arr, rm, ra, rb]),
                    __th_1
                ))
    )(s0)
    if al_truthy(borrow):
        __th_1 = s1
        __th_2 = xa_be_a64_emit([sym("ldr-q"), rm, 31, 0], __th_1)
        return xa_be_a64_emit([sym("add-i"), 31, 31, 16], __th_2)
    else:
        return s1

# Lower `v.add`/`v.mul`/`v.cmpeq`/`v.or` as one NEON instruction vD = vA op vB (float lanes keep the a op b order,
# so NaN-payload selection matches the scalar FADD/FMUL path); spilled operands stage in v30/v31.
def xa_be_a64_emit_v_neon_bin(mn, arr, d0_xloc, op_a, op_b, loc_map, vmap, fr, data_map, st):
    pa = xa_be_a64_v_src(op_a, 30, loc_map, vmap, fr, data_map, st)
    pb = xa_be_a64_v_src(op_b, 31, loc_map, vmap, fr, data_map, tail(pa))
    rd = xa_be_a64_v_dst_reg(d0_xloc, 30)
    return xa_be_a64_v_put(d0_xloc, rd, fr, xa_be_a64_emit([mn, arr, rd, head(pa), head(pb)], tail(pb)))

# Lower `v.sqrt` as one NEON FSQRT vD = sqrt(vA) (the result register is write-only, so any aliasing is exact); a
# spilled operand stages in v30.
def xa_be_a64_emit_v_neon_un(mn, arr, d0_xloc, op_a, loc_map, vmap, fr, data_map, st):
    pa = xa_be_a64_v_src(op_a, 30, loc_map, vmap, fr, data_map, st)
    rd = xa_be_a64_v_dst_reg(d0_xloc, 30)
    return xa_be_a64_v_put(d0_xloc, rd, fr, xa_be_a64_emit([mn, arr, rd, head(pa)], tail(pa)))

# Widen the products and reduce adjacent lanes without overflowing an i16 intermediate.
# local
def xa_be_a64_vsdot_partials(byte_p, r0, r1, ra, rb, st):
    s0 = xa_be_a64_emit([(sym("v-smull-h8") if al_truthy(byte_p) else sym("v-smull-s4")), r0, ra, rb], st)
    s1 = xa_be_a64_emit([(sym("v-smull2-h8") if al_truthy(byte_p) else sym("v-smull2-s4")), r1, ra, rb], s0)
    s2 = (
        (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_a64_emit([sym("v-saddlp-s4"), r1, r1], __th_2)
                )(xa_be_a64_emit([sym("v-saddlp-s4"), r0, r0], __th_1))
        )(s1)
        if al_truthy(byte_p)
        else s1
    )
    return xa_be_a64_emit([sym("v-addp-s4"), r0, r0, r1], s2)

# Lower signed byte dot using ARMv8.2-A `+dotprod` `sdot vD.4s, vA.16b, vB.16b` in place when possible.
# local
def xa_be_a64_emit_vsdot_dp(dst, acc, a, b, loc_map, vmap, fr, data_map, st):
    pa = xa_be_a64_v_src(a, 30, loc_map, vmap, fr, data_map, st)
    pb = xa_be_a64_v_src(b, 31, loc_map, vmap, fr, data_map, tail(pa))
    ra = head(pa)
    rb = head(pb)
    dx = xa_be_a64_op_fpr_id(dst)
    cx = xa_be_a64_op_fpr_reg(acc, loc_map, vmap, fr)
    in_dst = (
        al_bool((dx >= 0)) and
        (
            al_bool(al_num_eq(dx, cx)) or
            (al_bool((not al_num_eq(dx, ra))) and al_bool((not al_num_eq(dx, rb))))
        )
    )
    free_sc = (30 if ((not al_num_eq(ra, 30)) and (not al_num_eq(rb, 30))) else (31 if ((not al_num_eq(ra, 31)) and (not al_num_eq(rb, 31))) else -1))
    borrow = (al_bool((not al_truthy(in_dst))) and al_bool((free_sc < 0)))
    rc = (dx if al_truthy(in_dst) else (free_sc if (free_sc >= 0) else xa_be_a64_pick_fpr_temp([dx, cx, ra, rb, 30, 31])))
    s0 = (
        (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_a64_emit([sym("str-q"), rc, 31, 0], __th_2)
                )(xa_be_a64_emit([sym("sub-i"), 31, 31, 16], __th_1))
        )(tail(pb))
        if al_truthy(borrow)
        else tail(pb)
    )
    s1 = (s0 if al_num_eq(cx, rc) else (xa_be_a64_emit([sym("v-mov"), rc, cx], s0) if (cx >= 0) else xa_be_a64_load_op_fpr(acc, rc, loc_map, vmap, fr, data_map, s0)))
    s2 = xa_be_a64_emit([sym("v-sdot-s4"), rc, ra, rb], s1)
    s3 = (s2 if al_truthy(in_dst) else xa_be_a64_v_put(dst, rc, fr, s2))
    if al_truthy(borrow):
        __th_1 = s3
        __th_2 = xa_be_a64_emit([sym("ldr-q"), rc, 31, 0], __th_1)
        return xa_be_a64_emit([sym("add-i"), 31, 31, 16], __th_2)
    else:
        return s3

# Lower signed byte or halfword dots: uses ARMv8.2-A `sdot` when `+dotprod` is enabled, else baseline NEON.
# local
def xa_be_a64_emit_vsdot(dst, args, valtbl, loc_map, vmap, fr, data_map, st):
    acc = head(args)
    a = nth(1, args)
    b = nth(2, args)
    byte_p = al_equal(nth(0, xa_be_a64_vec_info(xa_air_v_op_type(a, valtbl))), "i8")
    if (al_truthy(byte_p) and al_truthy(xa_be_a64_use_dotprod_p(nth(2, st)))):
        return xa_be_a64_emit_vsdot_dp(dst, acc, a, b, loc_map, vmap, fr, data_map, st)
    else:
        pa = xa_be_a64_v_src(a, 30, loc_map, vmap, fr, data_map, st)
        pb = xa_be_a64_v_src(b, 31, loc_map, vmap, fr, data_map, tail(pa))
        rd = xa_be_a64_v_dst_reg(dst, 30)
        avoid = [rd, head(pa), head(pb), xa_be_a64_op_fpr_reg(acc, loc_map, vmap, fr)]
        r0 = xa_be_a64_pick_fpr_temp(avoid)
        r1 = xa_be_a64_pick_fpr_temp(cons(r0, avoid))
        s0 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_a64_emit([sym("stp-q-off"), r0, r1, 31, 0], __th_2)
                )(xa_be_a64_emit([sym("sub-i"), 31, 31, 32], __th_1))
        )(tail(pb))
        s1 = xa_be_a64_vsdot_partials(byte_p, r0, r1, head(pa), head(pb), s0)
        pc = xa_be_a64_v_src(acc, 31, loc_map, vmap, fr, data_map, s1)
        __th_1 = tail(pc)
        __th_2 = xa_be_a64_emit([sym("v-add"), sym("s4"), rd, r0, head(pc)], __th_1)
        __th_3 = xa_be_a64_emit([sym("ldp-q-off"), r0, r1, 31, 0], __th_2)
        __th_4 = xa_be_a64_emit([sym("add-i"), 31, 31, 32], __th_3)
        return xa_be_a64_v_put(dst, rd, fr, __th_4)

# Lower `v.fma` (a*b + c: FMLA single-rounding for float lanes, MLA wrapping for integer lanes) accumulating into
# c's value: in place when the result shares c's register, else in the result register when it aliases neither
# multiplicand, else in v31. A spilled multiplicand loads into v30; when both are spilled the second borrows a
# caller-saved V register saved below sp.
def xa_be_a64_emit_v_neon_fma(mn, arr, d0_xloc, op_a, op_b, op_c, loc_map, vmap, fr, data_map, st):
    dx = xa_be_a64_op_fpr_id(d0_xloc)
    ax = xa_be_a64_op_fpr_reg(op_a, loc_map, vmap, fr)
    bx = xa_be_a64_op_fpr_reg(op_b, loc_map, vmap, fr)
    cx = xa_be_a64_op_fpr_reg(op_c, loc_map, vmap, fr)
    acc = (
        dx
        if ((dx >= 0) and (al_num_eq(dx, cx) or ((not al_num_eq(dx, ax)) and (not al_num_eq(dx, bx)))))
        else 31
    )
    s0 = (st if al_num_eq(cx, acc) else (xa_be_a64_emit([sym("v-mov"), acc, cx], st) if (cx >= 0) else xa_be_a64_load_op_fpr(op_c, acc, loc_map, vmap, fr, data_map, st)))
    ra = (ax if (ax >= 0) else 30)
    s1 = (s0 if (ax >= 0) else xa_be_a64_load_op_fpr(op_a, 30, loc_map, vmap, fr, data_map, s0))
    same_ab = (al_bool((ax < 0)) and (al_bool((bx < 0)) and al_equal(op_a, op_b)))
    borrow = (al_bool((ax < 0)) and (al_bool((bx < 0)) and al_bool((not al_truthy(same_ab)))))
    tf = (xa_be_a64_pick_fpr_temp([cx, dx, acc, 30, 31]) if al_truthy(borrow) else -1)
    rb = (bx if (bx >= 0) else ((30 if al_truthy(same_ab) else tf) if (ax < 0) else 30))
    s2 = (s1 if ((bx >= 0) or al_truthy(same_ab)) else ((
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            xa_be_a64_load_op_fpr(op_b, tf, loc_map, vmap, fr, data_map, __th_3)
                    )(xa_be_a64_emit([sym("str-q"), tf, 31, 0], __th_2))
            )(xa_be_a64_emit([sym("sub-i"), 31, 31, 16], __th_1))
    )(s1) if al_truthy(borrow) else xa_be_a64_load_op_fpr(op_b, 30, loc_map, vmap, fr, data_map, s1)))
    s3 = xa_be_a64_emit([mn, arr, acc, ra, rb], s2)
    s4 = (
        (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_a64_emit([sym("add-i"), 31, 31, 16], __th_2)
                )(xa_be_a64_emit([sym("ldr-q"), tf, 31, 0], __th_1))
        )(s3)
        if al_truthy(borrow)
        else s3
    )
    return xa_be_a64_v_put(d0_xloc, acc, fr, s4)

# Widen the selected half with baseline NEON, including exact subnormals and quieted NaN payloads.
# local
def xa_be_a64_emit_vf16_widen(dst, args, loc_map, vmap, fr, data_map, st):
    hi_p = al_bool(al_num_eq(xa_air_v_op_arg1(nth(1, args)), 1))
    ps = xa_be_a64_v_src(head(args), 30, loc_map, vmap, fr, data_map, st)
    rd = xa_be_a64_v_dst_reg(dst, 30)
    return xa_be_a64_v_put(dst, rd, fr, xa_be_a64_emit(
        [(sym("v-fcvtl2-h") if al_truthy(hi_p) else sym("v-fcvtl-h")), rd, head(ps)],
        tail(ps)
    ))

# After IEEE half conversion, a lane is NaN iff its sign-cleared bits exceed +infinity.
# Classifying the packed result handles both halves with one mask and preserves signed zero and infinity.
# local
def xa_be_a64_vf16_narrow_nan(rc, st):
    __th_1 = st
    __th_2 = xa_be_a64_emit([sym("movz"), 16, 32767, 0], __th_1)
    __th_3 = xa_be_a64_emit([sym("v-dup-gpr"), sym("h8"), 31, 16], __th_2)
    __th_4 = xa_be_a64_emit([sym("v-and"), sym("b16"), 31, 30, 31], __th_3)
    __th_5 = xa_be_a64_emit([sym("movz"), 16, 31744, 0], __th_4)
    __th_6 = xa_be_a64_emit([sym("v-dup-gpr"), sym("h8"), rc, 16], __th_5)
    __th_7 = xa_be_a64_emit([sym("v-cmgt"), sym("h8"), 31, 31, rc], __th_6)
    __th_8 = xa_be_a64_emit([sym("movz"), 16, 32256, 0], __th_7)
    __th_9 = xa_be_a64_emit([sym("v-dup-gpr"), sym("h8"), rc, 16], __th_8)
    return xa_be_a64_emit([sym("v-bsl"), sym("b16"), 31, rc, 30], __th_9)

# Pack into v30 before touching the allocated destination (which may alias either input).
# For a spilled destination borrow and restore one full V register for the NaN mask constants.
# local
def xa_be_a64_emit_vf16_narrow(dst, args, loc_map, vmap, fr, data_map, st):
    lo = xa_be_a64_v_src(head(args), 30, loc_map, vmap, fr, data_map, st)
    hi = xa_be_a64_v_src(nth(1, args), 31, loc_map, vmap, fr, data_map, tail(lo))
    dx = xa_be_a64_op_fpr_id(dst)
    spill_p = al_bool((dx < 0))
    rc = (xa_be_a64_pick_fpr_temp([30, 31]) if al_truthy(spill_p) else dx)
    s0 = (
        lambda __th_1:
            (
                lambda __th_2:
                    xa_be_a64_emit([sym("v-fcvtn2-h"), 30, head(hi)], __th_2)
            )(xa_be_a64_emit([sym("v-fcvtn-h"), 30, head(lo)], __th_1))
    )(tail(hi))
    s1 = (
        (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_a64_emit([sym("str-q"), rc, 31, 0], __th_2)
                )(xa_be_a64_emit([sym("sub-i"), 31, 31, 16], __th_1))
        )(s0)
        if al_truthy(spill_p)
        else s0
    )
    s2 = xa_be_a64_vf16_narrow_nan(rc, s1)
    s3 = (
        (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_a64_emit([sym("add-i"), 31, 31, 16], __th_2)
                )(xa_be_a64_emit([sym("ldr-q"), rc, 31, 0], __th_1))
        )(s2)
        if al_truthy(spill_p)
        else s2
    )
    return xa_be_a64_v_put(dst, 31, fr, s3)

# Lower `v.widen` of the low lanes: f32 -> f64 exactly with FCVTL, i32 -> i64 sign-extended with SXTL.
def xa_be_a64_emit_v_widen(d0_xloc, d0_ty, src_op, loc_map, vmap, fr, data_map, st):
    fl = al_equal(nth(0, xa_be_a64_vec_info(d0_ty)), "f64")
    ps = xa_be_a64_v_src(src_op, 30, loc_map, vmap, fr, data_map, st)
    rd = xa_be_a64_v_dst_reg(d0_xloc, 30)
    return xa_be_a64_v_put(d0_xloc, rd, fr, xa_be_a64_emit([(sym("v-fcvtl") if al_truthy(fl) else sym("v-sxtl")), rd, head(ps)], tail(ps)))

# Lower `v.extract` of lane k (scalar) or of the k-th 4/8/16-byte part (vector): from a V register by SMOV/UMOV
# (integer lanes sign-extended like the scalar loads) or a scalar DUP / register copy; from a spill slot by one load.
def xa_be_a64_emit_v_extract(d0_xloc, d0_ty, src_op, k, valtbl, loc_map, vmap, fr, data_map, st):
    sty = xa_air_v_op_type(src_op, valtbl)
    svi = xa_be_a64_vec_info(sty)
    ety = nth(0, svi)
    eb = nth(2, svi)
    vec_p = (pairp(d0_ty) and al_eq(head(d0_ty), sym("vec")))
    db = (nth(3, xa_be_a64_vec_info(d0_ty)) if al_truthy(vec_p) else eb)
    fp_p = (vec_p if al_truthy(vec_p) else (al_equal(ety, "f64") or al_equal(ety, "f32")))
    chk = (
        True
        if ((not al_truthy(fp_p)) or al_num_eq(db, 4) or al_num_eq(db, 8) or al_num_eq(db, 16))
        else raise_err(("xa_be_a64: v.extract of a " + (str(db) + "-byte part is unsupported")))
    )
    sx = xa_be_a64_op_fpr_reg(src_op, loc_map, vmap, fr)
    sxl = (
        xa_be_a64_vreg_loc(xa_air_v_op_arg1(src_op), loc_map, vmap, fr)
        if al_eq(xa_air_v_op_tag(src_op), sym("var"))
        else None
    )
    moff = (
        tail(sxl)
        if ((sx < 0) and
            pairp(sxl) and
            (al_eq(head(sxl), sym("mem-simd")) or al_eq(head(sxl), sym("mem-16tmp"))))
        else None
    )
    if ((not (moff is None)) and al_truthy(fp_p)):
        rd = xa_be_a64_v_dst_reg(d0_xloc, 30)
        return xa_be_a64_v_put(d0_xloc, rd, fr, xa_be_a64_emit_load_off(
            (sym("q") if al_num_eq(db, 16) else (sym("d") if al_num_eq(db, 8) else sym("s"))),
            rd,
            29,
            al_wrap((moff + al_wrap((k * db)))),
            17,
            st
        ))
    elif (not (moff is None)):
        dg = xa_be_a64_op_gpr_id(d0_xloc)
        rd = (dg if (dg >= 0) else 16)
        __th_1 = st
        __th_2 = xa_be_a64_emit_load_off(
            (sym("sb") if al_num_eq(eb, 1) else (sym("sh") if al_num_eq(eb, 2) else (sym("sw") if al_num_eq(eb, 4) else sym("x")))),
            rd,
            29,
            al_wrap((moff + al_wrap((k * eb)))),
            17,
            __th_1
        )
        return xa_be_a64_store_gpr(d0_xloc, rd, __th_2)
    elif al_truthy(fp_p):
        ps = xa_be_a64_v_src(src_op, 30, loc_map, vmap, fr, data_map, st)
        rs = head(ps)
        rd = xa_be_a64_v_dst_reg(d0_xloc, 31)
        return xa_be_a64_v_put(d0_xloc, rd, fr, ((tail(ps) if al_num_eq(rd, rs) else xa_be_a64_emit([sym("v-mov"), rd, rs], tail(ps))) if al_num_eq(db, 16) else (xa_be_a64_emit([sym("v-dup-d"), rd, rs, k], tail(ps)) if al_num_eq(db, 8) else xa_be_a64_emit([sym("v-dup-s"), rd, rs, k], tail(ps)))))
    else:
        ps = xa_be_a64_v_src(src_op, 30, loc_map, vmap, fr, data_map, st)
        dg = xa_be_a64_op_gpr_id(d0_xloc)
        rd = (dg if (dg >= 0) else 16)
        mn = (sym("v-smov-b") if al_num_eq(eb, 1) else (sym("v-smov-h") if al_num_eq(eb, 2) else (sym("v-smov-s") if al_num_eq(eb, 4) else sym("v-umov-d"))))
        __th_1 = tail(ps)
        __th_2 = xa_be_a64_emit([mn, rd, head(ps), k], __th_1)
        return xa_be_a64_store_gpr(d0_xloc, rd, __th_2)

# Fold movemask bits in v31: each step merges adjacent s-byte lanes (each holding s/eb mask bits in its low bits)
# into 2s-byte lanes with USRA by 8s - s/eb, until each 64-bit lane holds its lanes' bits in its low byte.
def xa_be_a64_v_mask_fold_loop(s, eb, q, st):
    if (s >= 8):
        return st
    else:
        s2 = al_wrap((s * 2))
        arr = (sym("d2") if al_num_eq(s2, 8) else ((sym("s4") if al_truthy(q) else sym("s2")) if al_num_eq(s2, 4) else (sym("h8") if al_truthy(q) else sym("h4"))))
        return xa_be_a64_v_mask_fold_loop(s2, eb, q, xa_be_a64_emit([sym("v-usra"), arr, 31, 31, al_wrap((al_wrap((8 * s)) - al_div(s, eb)))], st))

# Lower `v.movemask` (lane sign bits packed into the low bits of a GPR): USHR isolates each sign bit, USRA folds
# lane pairs, then the low bytes of the two 64-bit halves are joined (masked to the vector's lane count).
def xa_be_a64_emit_v_movemask(d0_xloc, src_op, valtbl, loc_map, vmap, fr, data_map, st):
    vty = xa_air_v_op_type(src_op, valtbl)
    vi = xa_be_a64_vec_info(vty)
    lanes = nth(1, vi)
    eb = nth(2, vi)
    q = al_bool((nth(3, vi) > 8))
    half = al_div(8, eb)
    all = (al_wrap((2 * half)) if al_truthy(q) else half)
    ps = xa_be_a64_v_src(src_op, 30, loc_map, vmap, fr, data_map, st)
    dg = xa_be_a64_op_gpr_id(d0_xloc)
    rd = (dg if (dg >= 0) else 16)
    s0 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            xa_be_a64_emit([sym("v-umov-b"), rd, 31, 0], __th_3)
                    )(xa_be_a64_v_mask_fold_loop(eb, eb, q, __th_2))
            )(xa_be_a64_emit(
                    [sym("v-ushr"), xa_be_a64_v_arr_of(vty), 31, head(ps), al_wrap((al_wrap((8 * eb)) - 1))],
                    __th_1
                ))
    )(tail(ps))
    s1 = (
        (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_a64_emit([sym("add-r-lsl"), rd, rd, 17, half], __th_2)
                )(xa_be_a64_emit([sym("v-umov-b"), 17, 31, 8], __th_1))
        )(s0)
        if al_truthy(q)
        else s0
    )
    s2 = (
        xa_be_a64_emit_bitm(
            sym("and-bm"),
            sym("and-r"),
            rd,
            rd,
            al_wrap((al_wrap((1 << (lanes & 63))) - 1)),
            17,
            s1
        )
        if (lanes < all)
        else s1
    )
    return xa_be_a64_store_gpr(d0_xloc, rd, s2)

# Lower `v.reduce` with an across-lanes NEON form where it computes the lane fold's exact value: integer add
# (ADDV; ADDP for i64x2) and signed min/max (SMINV/SMAXV), sign-extended by SMOV; f64x2 add (FADDP); f32x4 add in
# f64 (FCVTL halves, sequential lane order, one final rounding). Returns nil for every other form.
def xa_be_a64_emit_v_neon_reduce(d0_xloc, args, valtbl, loc_map, vmap, fr, data_map, st):
    a0 = head(args)
    has_rop = (pairp(args) and al_eq(xa_air_v_op_tag(a0), sym("imm-sym")))
    rop = (string_downcase(xa_air_v_op_arg1(a0)) if al_truthy(has_rop) else "add")
    rem = (tail(args) if al_truthy(has_rop) else args)
    has_ty = (pairp(rem) and al_eq(xa_air_v_op_tag(head(rem)), sym("imm-type")))
    src_op = (nth(1, rem) if al_truthy(has_ty) else head(rem))
    vty = xa_air_v_op_type(src_op, valtbl)
    vi = xa_be_a64_vec_info(vty)
    ety = nth(0, vi)
    eb = nth(2, vi)
    tb = nth(3, vi)
    int_p = al_bool((not (al_equal(ety, "f64") or al_equal(ety, "f32"))))
    across = (
        (
            al_bool((eb < 8)) and
            (al_bool(al_num_eq(tb, 16)) or (al_bool(al_num_eq(tb, 8)) and al_bool((eb < 4))))
        )
        if al_truthy(int_p)
        else None
    )
    kind = (sym("v-addv") if (al_truthy(across) and al_equal(rop, "add")) else (sym("v-sminv") if (al_truthy(across) and al_equal(rop, "min")) else (sym("v-smaxv") if (al_truthy(across) and al_equal(rop, "max")) else (sym("i64-add") if (al_equal(ety, "i64") and al_num_eq(tb, 16) and al_equal(rop, "add")) else (sym("i64-lane2") if (al_equal(ety, "i64") and
        al_num_eq(tb, 16) and
        (al_equal(rop, "mul") or
            al_equal(rop, "and") or
            al_equal(rop, "or") or
            al_equal(rop, "xor") or
            al_equal(rop, "min") or
            al_equal(rop, "max"))) else (sym("f64-add") if (al_equal(ety, "f64") and al_num_eq(tb, 16) and al_equal(rop, "add")) else (sym("f64-mul") if (al_equal(ety, "f64") and al_num_eq(tb, 16) and al_equal(rop, "mul")) else (sym("f32-add") if (al_equal(ety, "f32") and al_num_eq(tb, 16) and al_equal(rop, "add")) else None))))))))
    if (kind is None):
        return None
    else:
        ps = xa_be_a64_v_src(src_op, 30, loc_map, vmap, fr, data_map, st)
        rs = head(ps)
        s0 = tail(ps)
        if (al_eq(kind, sym("v-addv")) or
            al_eq(kind, sym("v-sminv")) or
            al_eq(kind, sym("v-smaxv")) or
            al_eq(kind, sym("i64-add"))):
            dg = xa_be_a64_op_gpr_id(d0_xloc)
            rd = (dg if (dg >= 0) else 16)
            s1 = (
                (
                    lambda __th_1:
                        (
                            lambda __th_2:
                                xa_be_a64_emit([sym("v-umov-d"), rd, 31, 0], __th_2)
                        )(xa_be_a64_emit([sym("v-addp-d"), 31, rs], __th_1))
                )(s0)
                if al_eq(kind, sym("i64-add"))
                else (
                    lambda __th_1:
                        (
                            lambda __th_2:
                                xa_be_a64_emit(
                                    [
                                        (sym("v-smov-b") if al_num_eq(eb, 1) else (sym("v-smov-h") if al_num_eq(eb, 2) else sym("v-smov-s"))),
                                        rd,
                                        31,
                                        0
                                    ],
                                    __th_2
                                )
                        )(xa_be_a64_emit([kind, xa_be_a64_v_arr_of(vty), 31, rs], __th_1))
                )(s0)
            )
            return xa_be_a64_store_gpr(d0_xloc, rd, s1)
        elif al_eq(kind, sym("i64-lane2")):
            dg = xa_be_a64_op_gpr_id(d0_xloc)
            rd = (dg if (dg >= 0) else 16)
            r1 = (17 if al_num_eq(rd, 16) else 16)
            s1 = (
                lambda __th_1:
                    (
                        lambda __th_2:
                            xa_be_a64_emit([sym("v-umov-d"), r1, rs, 1], __th_2)
                    )(xa_be_a64_emit([sym("v-umov-d"), rd, rs, 0], __th_1))
            )(s0)
            s2 = (xa_be_a64_emit([sym("mul"), rd, rd, r1], s1) if al_equal(rop, "mul") else (xa_be_a64_emit([sym("and-r"), rd, rd, r1], s1) if al_equal(rop, "and") else (xa_be_a64_emit([sym("orr-r"), rd, rd, r1], s1) if al_equal(rop, "or") else (xa_be_a64_emit([sym("eor-r"), rd, rd, r1], s1) if al_equal(rop, "xor") else ((
                lambda __th_1:
                    (
                        lambda __th_2:
                            xa_be_a64_emit([sym("csel"), rd, r1, rd, "lt"], __th_2)
                    )(xa_be_a64_emit([sym("cmp-r"), r1, rd], __th_1))
            )(s1) if al_equal(rop, "min") else (
                lambda __th_1:
                    (
                        lambda __th_2:
                            xa_be_a64_emit([sym("csel"), rd, r1, rd, "gt"], __th_2)
                    )(xa_be_a64_emit([sym("cmp-r"), r1, rd], __th_1))
            )(s1))))))
            return xa_be_a64_store_gpr(d0_xloc, rd, s2)
        elif al_eq(kind, sym("f64-add")):
            rd = xa_be_a64_v_dst_reg(d0_xloc, 31)
            return xa_be_a64_v_put(d0_xloc, rd, fr, xa_be_a64_emit([sym("v-faddp-d"), rd, rs], s0))
        elif al_eq(kind, sym("f64-mul")):
            rd = xa_be_a64_v_dst_reg(d0_xloc, 31)
            return xa_be_a64_v_put(d0_xloc, rd, fr, (
                lambda __th_1:
                    (
                        lambda __th_2:
                            xa_be_a64_emit([sym("fmul-d"), rd, rs, 31], __th_2)
                    )(xa_be_a64_emit([sym("v-dup-d"), 31, rs, 1], __th_1))
            )(s0))
        else:
            rd = xa_be_a64_v_dst_reg(d0_xloc, 31)
            return xa_be_a64_v_put(d0_xloc, rd, fr, (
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
                                                                    xa_be_a64_emit([sym("fcvt-sd"), rd, 31], __th_7)
                                                            )(xa_be_a64_emit([sym("fadd-d"), 31, 31, 30], __th_6))
                                                    )(xa_be_a64_emit([sym("v-dup-d"), 30, 30, 1], __th_5))
                                            )(xa_be_a64_emit([sym("fadd-d"), 31, 31, 30], __th_4))
                                    )(xa_be_a64_emit([sym("v-fcvtl2"), 30, rs], __th_3))
                            )(xa_be_a64_emit([sym("v-faddp-d"), 31, 31], __th_2))
                    )(xa_be_a64_emit([sym("v-fcvtl"), 31, rs], __th_1))
            )(s0))

# Emit one horizontal float reduction step (add, mul, or NaN-propagating min/max) on FPR accumulators.
def xa_be_a64_simd_red_float_step(rop, ety, d_x, tf, st):
    f32_p = al_equal(ety, "f32")
    s0 = (
        (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_a64_emit([sym("fcvt-ds"), 31, 31], __th_2)
                )(xa_be_a64_emit_load_off(sym("s"), 31, 29, d_x, 17, __th_1))
        )(st)
        if al_truthy(f32_p)
        else xa_be_a64_emit_load_off(sym("d"), 31, 29, d_x, 17, st)
    )
    if al_equal(rop, "mul"):
        return xa_be_a64_emit([sym("fmul-d"), tf, tf, 31], s0)
    elif (al_equal(rop, "min") or al_equal(rop, "max")):
        lsk_r = xa_be_a64_new_lbl(".Lvrfs_", s0)
        lsk = head(lsk_r)
        lcp_r = xa_be_a64_new_lbl(".Lvrfc_", tail(lsk_r))
        lcp = head(lcp_r)
        cc = ("le" if al_equal(rop, "min") else "ge")
        __th_1 = tail(lcp_r)
        __th_2 = xa_be_a64_emit([sym("fcmp-d"), tf, tf], __th_1)
        __th_3 = xa_be_a64_emit([sym("bcond"), "vs", lsk], __th_2)
        __th_4 = xa_be_a64_emit([sym("fcmp-d"), 31, 31], __th_3)
        __th_5 = xa_be_a64_emit([sym("bcond"), "vs", lcp], __th_4)
        __th_6 = xa_be_a64_emit([sym("fcmp-d"), tf, 31], __th_5)
        __th_7 = xa_be_a64_emit([sym("bcond"), cc, lsk], __th_6)
        __th_8 = xa_be_a64_emit([sym("lbl"), lcp], __th_7)
        __th_9 = xa_be_a64_emit([sym("fmov-dd"), tf, 31], __th_8)
        return xa_be_a64_emit([sym("lbl"), lsk], __th_9)
    else:
        return xa_be_a64_emit([sym("fadd-d"), tf, tf, 31], s0)

# Unroll horizontal floating-point vector reduction across lanes `1..lanes-1`.
def xa_be_a64_simd_red_float_loop(rop, ety, idx, lanes, eb, tmp0, tf, st):
    if (idx >= lanes):
        return st
    else:
        return xa_be_a64_simd_red_float_loop(rop, ety, al_wrap((idx + 1)), lanes, eb, tmp0, tf, xa_be_a64_simd_red_float_step(rop, ety, al_wrap((tmp0 + al_wrap((idx * eb)))), tf, st))

# Unroll horizontal integer vector reduction (add/mul/and/or/xor/signed min/max) across lanes `1..lanes-1`.
def xa_be_a64_simd_red_int_loop(rop, ety, idx, lanes, eb, tmp0, r_acc, st):
    if (idx >= lanes):
        return st
    else:
        d_x = al_wrap((tmp0 + al_wrap((idx * eb))))
        signed_p = (al_equal(rop, "min") or al_equal(rop, "max"))
        wk = ((sym("sb") if al_truthy(signed_p) else sym("b")) if al_equal(ety, "i8") else ((sym("sh") if al_truthy(signed_p) else sym("h")) if al_equal(ety, "i16") else ((sym("sw") if al_truthy(signed_p) else sym("w")) if al_equal(ety, "i32") else sym("x"))))
        s1 = xa_be_a64_emit_load_off(wk, 16, 29, d_x, 17, st)
        s2 = (xa_be_a64_emit([sym("mul"), r_acc, r_acc, 16], s1) if al_equal(rop, "mul") else (xa_be_a64_emit([sym("and-r"), r_acc, r_acc, 16], s1) if al_equal(rop, "and") else (xa_be_a64_emit([sym("orr-r"), r_acc, r_acc, 16], s1) if al_equal(rop, "or") else (xa_be_a64_emit([sym("eor-r"), r_acc, r_acc, 16], s1) if al_equal(rop, "xor") else ((
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_a64_emit([sym("csel"), r_acc, 16, r_acc, "lt"], __th_2)
                )(xa_be_a64_emit([sym("cmp-r"), 16, r_acc], __th_1))
        )(s1) if al_equal(rop, "min") else ((
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_a64_emit([sym("csel"), r_acc, 16, r_acc, "gt"], __th_2)
                )(xa_be_a64_emit([sym("cmp-r"), 16, r_acc], __th_1))
        )(s1) if al_equal(rop, "max") else xa_be_a64_emit([sym("add-r"), r_acc, r_acc, 16], s1)))))))
        return xa_be_a64_simd_red_int_loop(rop, ety, al_wrap((idx + 1)), lanes, eb, tmp0, r_acc, s2)

# Lower `v.reduce` by spilling the vector to `tmp0` and folding all lanes into a scalar GPR or FPR.
def xa_be_a64_emit_v_reduce(d0_xloc, args, valtbl, loc_map, vmap, fr, data_map, st):
    a0 = head(args)
    has_rop = (pairp(args) and al_eq(xa_air_v_op_tag(a0), sym("imm-sym")))
    rop = (string_downcase(xa_air_v_op_arg1(a0)) if al_truthy(has_rop) else "add")
    rem = (tail(args) if al_truthy(has_rop) else args)
    has_ty = (pairp(rem) and al_eq(xa_air_v_op_tag(head(rem)), sym("imm-type")))
    src_op = (nth(1, rem) if al_truthy(has_ty) else head(rem))
    vty = xa_air_v_op_type(src_op, valtbl)
    vi = xa_be_a64_vec_info(vty)
    ety = nth(0, vi)
    lanes = nth(1, vi)
    eb = nth(2, vi)
    is_fl = (al_equal(ety, "f64") or al_equal(ety, "f32"))
    tmp0 = xa_be_a64_fr_tmp0(fr)
    tmp1 = xa_be_a64_fr_tmp1(fr)
    if al_truthy(is_fl):
        dx = xa_be_a64_op_fpr_id(d0_xloc)
        tf = (dx if (dx >= 0) else 30)
        s0 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                xa_be_a64_emit_load_off((sym("s") if al_equal(ety, "f32") else sym("d")), tf, 29, tmp0, 17, __th_3)
                        )(xa_be_a64_emit_store_off(sym("q"), 30, 29, tmp0, 17, __th_2))
                )(xa_be_a64_load_op_fpr(src_op, 30, loc_map, vmap, fr, data_map, __th_1))
        )(st)
        s1 = (xa_be_a64_emit([sym("fcvt-ds"), tf, tf], s0) if al_equal(ety, "f32") else s0)
        s2 = xa_be_a64_simd_red_float_loop(rop, ety, 1, lanes, eb, tmp0, tf, s1)
        s3 = (xa_be_a64_emit([sym("fcvt-sd"), tf, tf], s2) if al_equal(ety, "f32") else s2)
        return xa_be_a64_store_fpr(d0_xloc, tf, fr, s3)
    else:
        dg = xa_be_a64_op_gpr_id(d0_xloc)
        r_d = (dg if (dg >= 0) else xa_be_a64_pick_gpr_temp(None))
        signed_p = (al_equal(rop, "min") or al_equal(rop, "max"))
        wk = ((sym("sb") if al_truthy(signed_p) else sym("b")) if al_equal(ety, "i8") else ((sym("sh") if al_truthy(signed_p) else sym("h")) if al_equal(ety, "i16") else ((sym("sw") if al_truthy(signed_p) else sym("w")) if al_equal(ety, "i32") else sym("x"))))
        s0 = (xa_be_a64_emit_store_off(sym("x"), r_d, 29, tmp1, 17, st) if (dg < 0) else st)
        s1 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                xa_be_a64_emit_load_off(wk, r_d, 29, tmp0, 17, __th_3)
                        )(xa_be_a64_emit_store_off(sym("q"), 30, 29, tmp0, 17, __th_2))
                )(xa_be_a64_load_op_fpr(src_op, 30, loc_map, vmap, fr, data_map, __th_1))
        )(s0)
        s2 = xa_be_a64_simd_red_int_loop(rop, ety, 1, lanes, eb, tmp0, r_d, s1)
        s3 = xa_be_a64_wrap_reg_width(r_d, ety, True, s2)
        s4 = xa_be_a64_store_gpr(d0_xloc, r_d, s3)
        if (dg < 0):
            return xa_be_a64_emit_load_off(sym("x"), r_d, 29, tmp1, 17, s4)
        else:
            return s4

# Linux AArch64 (asm-generic/unistd.h) syscall table
def xa_be_a64_sys_num(sname):
    if al_equal(sname, "getcwd"):
        return 17
    elif al_equal(sname, "dup"):
        return 23
    elif al_equal(sname, "dup3"):
        return 24
    elif al_equal(sname, "fcntl"):
        return 25
    elif al_equal(sname, "ioctl"):
        return 29
    elif al_equal(sname, "flock"):
        return 32
    elif al_equal(sname, "mkdirat"):
        return 34
    elif al_equal(sname, "unlinkat"):
        return 35
    elif al_equal(sname, "renameat"):
        return 38
    elif al_equal(sname, "ftruncate"):
        return 46
    elif al_equal(sname, "fallocate"):
        return 47
    elif al_equal(sname, "chdir"):
        return 49
    elif al_equal(sname, "fchmod"):
        return 52
    elif al_equal(sname, "fchmodat"):
        return 53
    elif al_equal(sname, "openat"):
        return 56
    elif al_equal(sname, "close"):
        return 57
    elif al_equal(sname, "pipe2"):
        return 59
    elif al_equal(sname, "getdents64"):
        return 61
    elif al_equal(sname, "lseek"):
        return 62
    elif al_equal(sname, "read"):
        return 63
    elif al_equal(sname, "write"):
        return 64
    elif al_equal(sname, "readv"):
        return 65
    elif al_equal(sname, "writev"):
        return 66
    elif al_equal(sname, "pread64"):
        return 67
    elif al_equal(sname, "pwrite64"):
        return 68
    elif al_equal(sname, "ppoll"):
        return 73
    elif al_equal(sname, "readlinkat"):
        return 78
    elif al_equal(sname, "newfstatat"):
        return 79
    elif al_equal(sname, "fstat"):
        return 80
    elif al_equal(sname, "fsync"):
        return 82
    elif al_equal(sname, "fdatasync"):
        return 83
    elif al_equal(sname, "io_uring_setup"):
        return 425
    elif al_equal(sname, "io_uring_enter"):
        return 426
    elif al_equal(sname, "exit"):
        return 93
    elif al_equal(sname, "exit_group"):
        return 94
    elif al_equal(sname, "futex"):
        return 98
    elif al_equal(sname, "nanosleep"):
        return 101
    elif al_equal(sname, "clock_gettime"):
        return 113
    elif al_equal(sname, "sched_yield"):
        return 124
    elif al_equal(sname, "kill"):
        return 129
    elif al_equal(sname, "rt_sigaction"):
        return 134
    elif al_equal(sname, "setpgid"):
        return 154
    elif al_equal(sname, "waitid"):
        return 95
    elif al_equal(sname, "getrlimit"):
        return 163
    elif al_equal(sname, "umask"):
        return 166
    elif al_equal(sname, "prctl"):
        return 167
    elif al_equal(sname, "getpid"):
        return 172
    elif al_equal(sname, "getppid"):
        return 173
    elif al_equal(sname, "getuid"):
        return 174
    elif al_equal(sname, "geteuid"):
        return 175
    elif al_equal(sname, "getgid"):
        return 176
    elif al_equal(sname, "getegid"):
        return 177
    elif al_equal(sname, "gettid"):
        return 178
    elif al_equal(sname, "socket"):
        return 198
    elif al_equal(sname, "bind"):
        return 200
    elif al_equal(sname, "listen"):
        return 201
    elif al_equal(sname, "accept"):
        return 202
    elif al_equal(sname, "connect"):
        return 203
    elif al_equal(sname, "sendto"):
        return 206
    elif al_equal(sname, "recvfrom"):
        return 207
    elif al_equal(sname, "setsockopt"):
        return 208
    elif al_equal(sname, "getsockopt"):
        return 209
    elif al_equal(sname, "shutdown"):
        return 210
    elif al_equal(sname, "brk"):
        return 214
    elif al_equal(sname, "munmap"):
        return 215
    elif al_equal(sname, "madvise"):
        return 233
    elif al_equal(sname, "mlock"):
        return 228
    elif al_equal(sname, "clone"):
        return 220
    elif al_equal(sname, "execve"):
        return 221
    elif al_equal(sname, "mmap"):
        return 222
    elif al_equal(sname, "mprotect"):
        return 226
    elif al_equal(sname, "accept4"):
        return 242
    elif al_equal(sname, "wait4"):
        return 260
    elif al_equal(sname, "prlimit64"):
        return 261
    elif al_equal(sname, "renameat2"):
        return 276
    elif al_equal(sname, "seccomp"):
        return 277
    elif al_equal(sname, "getrandom"):
        return 278
    elif al_equal(sname, "statx"):
        return 291
    elif al_equal(sname, "close_range"):
        return 436
    else:
        return None

# Test whether an AIR opcode name is one of the 10 integer comparison ops (`l.eq`..`l.uge`).
def xa_be_a64_cmp_op_p(opstr):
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

# Map an AIR integer comparison opcode to its ARMv8 condition code (`eq/ne/lt/le/gt/ge/cc/ls/hi/cs`).
def xa_be_a64_cmp_op_cc(opstr):
    if al_equal(opstr, "l.eq"):
        return "eq"
    elif al_equal(opstr, "l.ne"):
        return "ne"
    elif al_equal(opstr, "l.lt"):
        return "lt"
    elif al_equal(opstr, "l.le"):
        return "le"
    elif al_equal(opstr, "l.gt"):
        return "gt"
    elif al_equal(opstr, "l.ge"):
        return "ge"
    elif al_equal(opstr, "l.ult"):
        return "cc"
    elif al_equal(opstr, "l.ule"):
        return "ls"
    elif al_equal(opstr, "l.ugt"):
        return "hi"
    else:
        return "cs"

# Emit 2-insn `movz/movn` + `csinc`/`csneg`/`csinv` for related 1-insn constant select arms (`c` vs `c+1`, `-c`, `~c`), or nil.
# local
def xa_be_a64_try_select_imm_pair(dg, cc, t_imm, f_imm, st):
    if ((t_imm is None) or (f_imm is None) or (dg >= 29) or (xa_be_a64_cc_code(cc) >= 14)):
        return None
    else:
        t_ok = (al_bool((t_imm >= -65536)) and al_bool((t_imm <= 65535)))
        f_ok = (al_bool((f_imm >= -65536)) and al_bool((f_imm <= 65535)))
        if (al_truthy(t_ok) and al_equal(f_imm, (t_imm + 1))):
            __th_1 = st
            __th_2 = xa_be_a64_emit_imm64(dg, t_imm, __th_1)
            return xa_be_a64_emit([sym("csinc"), dg, dg, dg, cc], __th_2)
        elif (al_truthy(f_ok) and al_equal(t_imm, (f_imm + 1))):
            __th_1 = st
            __th_2 = xa_be_a64_emit_imm64(dg, f_imm, __th_1)
            return xa_be_a64_emit([sym("csinc"), dg, dg, dg, xa_be_a64_invert_cc(cc)], __th_2)
        elif (al_truthy(t_ok) and al_equal(f_imm, (0 - t_imm))):
            __th_1 = st
            __th_2 = xa_be_a64_emit_imm64(dg, t_imm, __th_1)
            return xa_be_a64_emit([sym("csneg"), dg, dg, dg, cc], __th_2)
        elif (al_truthy(t_ok) and al_equal(f_imm, (-1 - t_imm))):
            __th_1 = st
            __th_2 = xa_be_a64_emit_imm64(dg, t_imm, __th_1)
            return xa_be_a64_emit([sym("csinv"), dg, dg, dg, cc], __th_2)
        else:
            return None

# Emit branchless conditional select (`cset`, `csinc`, `csinv`, `csneg`, or `csel`) into GPR `dg` after NZCV flags are set.
def xa_be_a64_emit_select_csel(dg, cc, kt, kf, op_t, op_f, loc_map, vmap, fr, data_map, st):
    t_imm = (
        xa_air_v_op_arg1(op_t)
        if (al_eq(xa_air_v_op_tag(op_t), sym("imm-i")) and
            numberp(xa_air_v_op_arg1(op_t)) and
            (not f64p(xa_air_v_op_arg1(op_t))))
        else None
    )
    f_imm = (
        xa_air_v_op_arg1(op_f)
        if (al_eq(xa_air_v_op_tag(op_f), sym("imm-i")) and
            numberp(xa_air_v_op_arg1(op_f)) and
            (not f64p(xa_air_v_op_arg1(op_f))))
        else None
    )
    if al_equal(op_t, op_f):
        return xa_be_a64_load_op_gpr(op_t, dg, loc_map, vmap, fr, None, data_map, st)
    elif (al_equal(t_imm, 1) and al_equal(f_imm, 0)):
        return xa_be_a64_emit([sym("cset"), dg, cc], st)
    elif (al_equal(t_imm, 0) and al_equal(f_imm, 1)):
        return xa_be_a64_emit([sym("cset"), dg, xa_be_a64_invert_cc(cc)], st)
    elif (al_equal(t_imm, -1) and al_equal(f_imm, 0)):
        return xa_be_a64_emit([sym("csinv"), dg, 31, 31, xa_be_a64_invert_cc(cc)], st)
    elif (al_equal(t_imm, 0) and al_equal(f_imm, -1)):
        return xa_be_a64_emit([sym("csinv"), dg, 31, 31, cc], st)
    elif (al_equal(t_imm, 1) and al_eq(head(kf), sym("gpr"))):
        return xa_be_a64_emit([sym("csinc"), dg, tail(kf), 31, xa_be_a64_invert_cc(cc)], st)
    elif (al_equal(f_imm, 1) and al_eq(head(kt), sym("gpr"))):
        return xa_be_a64_emit([sym("csinc"), dg, tail(kt), 31, cc], st)
    elif (al_equal(t_imm, -1) and al_eq(head(kf), sym("gpr"))):
        return xa_be_a64_emit([sym("csinv"), dg, tail(kf), 31, xa_be_a64_invert_cc(cc)], st)
    elif (al_equal(f_imm, -1) and al_eq(head(kt), sym("gpr"))):
        return xa_be_a64_emit([sym("csinv"), dg, tail(kt), 31, cc], st)
    else:
        ip = xa_be_a64_try_select_imm_pair(dg, cc, t_imm, f_imm, st)
        if (not (ip is None)):
            return ip
        else:
            rt = (tail(kt) if al_eq(head(kt), sym("gpr")) else (31 if al_eq(head(kt), sym("zero")) else 16))
            rf = (tail(kf) if al_eq(head(kf), sym("gpr")) else (31 if al_eq(head(kf), sym("zero")) else 17))
            st2 = (
                (
                    lambda s_f:
                        (
                            xa_be_a64_load_op_gpr(op_t, 16, loc_map, vmap, fr, None, data_map, s_f)
                            if al_num_eq(rt, 16)
                            else s_f
                        )
                )(xa_be_a64_load_op_gpr(op_f, 17, loc_map, vmap, fr, None, data_map, st))
                if al_eq(head(kf), sym("mem"))
                else (
                    lambda s_t:
                        (
                            xa_be_a64_load_op_gpr(op_f, 17, loc_map, vmap, fr, None, data_map, s_t)
                            if al_num_eq(rf, 17)
                            else s_t
                        )
                )((
                        xa_be_a64_load_op_gpr(op_t, 16, loc_map, vmap, fr, None, data_map, st)
                        if al_num_eq(rt, 16)
                        else st
                    ))
            )
            if al_num_eq(rt, rf):
                if al_num_eq(rt, 31):
                    return xa_be_a64_emit([sym("movz"), dg, 0, 0], st2)
                elif al_num_eq(dg, rt):
                    return st2
                else:
                    return xa_be_a64_emit([sym("mov-rr"), dg, rt], st2)
            else:
                return xa_be_a64_emit([sym("csel"), dg, rt, rf, cc], st2)

# Emit branchless `fcsel-d` selecting between two f64 operands into FPR `dx` after NZCV flags are set (flag-preserving loads).
def xa_be_a64_emit_select_fcsel(dx, cc, op_t, op_f, loc_map, vmap, fr, data_map, st):
    if al_equal(op_t, op_f):
        return xa_be_a64_load_op_fpr(op_t, dx, loc_map, vmap, fr, data_map, st)
    else:
        tx = (
            xa_be_a64_op_fpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_t), loc_map, vmap, fr))
            if al_eq(xa_air_v_op_tag(op_t), sym("var"))
            else -1
        )
        fx = (
            xa_be_a64_op_fpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_f), loc_map, vmap, fr))
            if al_eq(xa_air_v_op_tag(op_f), sym("var"))
            else -1
        )
        rt = (tx if (tx >= 0) else 30)
        rf = (fx if (fx >= 0) else 31)
        st1 = (st if (tx >= 0) else xa_be_a64_load_op_fpr(op_t, 30, loc_map, vmap, fr, data_map, st))
        st2 = (st1 if (fx >= 0) else xa_be_a64_load_op_fpr(op_f, 31, loc_map, vmap, fr, data_map, st1))
        if al_num_eq(rt, rf):
            if al_num_eq(dx, rt):
                return st2
            else:
                return xa_be_a64_emit([sym("fmov-dd"), dx, rt], st2)
        else:
            return xa_be_a64_emit([sym("fcsel-d"), dx, rt, rf, cc], st2)

# Main per-instruction lowering dispatcher
# Classify a `l.select` arm (`gpr`, `zero` for XZR, `dmem`, `mem`, or `imm`) to choose branchless `csel` vs branch.
def xa_be_a64_sel_arm_kind(op, loc_map, vmap, fr):
    if al_eq(xa_air_v_op_tag(op), sym("var")):
        xloc = xa_be_a64_vreg_loc(xa_air_v_op_arg1(op), loc_map, vmap, fr)
        if al_eq(head(xloc), sym("gpr")):
            return cons(sym("gpr"), tail(xloc))
        elif (al_eq(head(xloc), sym("mem")) and al_truthy(xa_be_a64_off_direct_p(tail(xloc), 8))):
            return cons(sym("dmem"), None)
        else:
            return cons(sym("mem"), None)
    elif (al_eq(xa_air_v_op_tag(op), sym("imm-i")) and al_equal(xa_air_v_op_arg1(op), 0)):
        return cons(sym("zero"), 31)
    else:
        return cons(sym("imm"), None)

# Emit a load-all-before-store copy for constant `l.memcpy` <= 32B (using only x0..x3/x16/x17 already clobbered by
# `l.memcpy` for cross-target overlap consistency), and unrolled 16B/8B/4B/2B/1B chunks for 33..64B.
def xa_be_a64_emit_memcpy_unroll(off, rem, st):
    if (rem <= 0):
        return st
    elif al_num_eq(rem, 1):
        __th_1 = st
        __th_2 = xa_be_a64_emit([sym("ldr-b"), 16, 1, off], __th_1)
        return xa_be_a64_emit([sym("str-b"), 16, 0, off], __th_2)
    elif al_num_eq(rem, 2):
        __th_1 = st
        __th_2 = xa_be_a64_emit([sym("ldur-h"), 16, 1, off], __th_1)
        return xa_be_a64_emit([sym("stur-h"), 16, 0, off], __th_2)
    elif al_num_eq(rem, 3):
        __th_1 = st
        __th_2 = xa_be_a64_emit([sym("ldur-h"), 16, 1, off], __th_1)
        __th_3 = xa_be_a64_emit([sym("ldur-b"), 17, 1, al_wrap((off + 2))], __th_2)
        __th_4 = xa_be_a64_emit([sym("stur-h"), 16, 0, off], __th_3)
        return xa_be_a64_emit([sym("stur-b"), 17, 0, al_wrap((off + 2))], __th_4)
    elif al_num_eq(rem, 4):
        __th_1 = st
        __th_2 = xa_be_a64_emit([sym("ldur-w"), 16, 1, off], __th_1)
        return xa_be_a64_emit([sym("stur-w"), 16, 0, off], __th_2)
    elif (rem <= 7):
        t4 = al_wrap((off + al_wrap((rem - 4))))
        __th_1 = st
        __th_2 = xa_be_a64_emit([sym("ldur-w"), 16, 1, off], __th_1)
        __th_3 = xa_be_a64_emit([sym("ldur-w"), 17, 1, t4], __th_2)
        __th_4 = xa_be_a64_emit([sym("stur-w"), 16, 0, off], __th_3)
        return xa_be_a64_emit([sym("stur-w"), 17, 0, t4], __th_4)
    elif al_num_eq(rem, 8):
        __th_1 = st
        __th_2 = xa_be_a64_emit([sym("ldr-x"), 16, 1, off], __th_1)
        return xa_be_a64_emit([sym("str-x"), 16, 0, off], __th_2)
    elif (rem <= 15):
        t8 = al_wrap((off + al_wrap((rem - 8))))
        __th_1 = st
        __th_2 = xa_be_a64_emit([sym("ldur-x"), 16, 1, off], __th_1)
        __th_3 = xa_be_a64_emit([sym("ldur-x"), 17, 1, t8], __th_2)
        __th_4 = xa_be_a64_emit([sym("stur-x"), 16, 0, off], __th_3)
        return xa_be_a64_emit([sym("stur-x"), 17, 0, t8], __th_4)
    elif al_num_eq(rem, 16):
        q = al_div(off, 8)
        __th_1 = st
        __th_2 = xa_be_a64_emit([sym("ldp-off"), 16, 17, 1, q], __th_1)
        return xa_be_a64_emit([sym("stp-off"), 16, 17, 0, q], __th_2)
    elif (rem <= 24):
        q = al_div(off, 8)
        t8 = al_wrap((off + al_wrap((rem - 8))))
        __th_1 = st
        __th_2 = xa_be_a64_emit([sym("ldp-off"), 16, 17, 1, q], __th_1)
        __th_3 = xa_be_a64_emit(
            ([sym("ldr-x"), 2, 1, t8] if al_num_eq(rem, 24) else [sym("ldur-x"), 2, 1, t8]),
            __th_2
        )
        __th_4 = xa_be_a64_emit([sym("stp-off"), 16, 17, 0, q], __th_3)
        return xa_be_a64_emit(
            ([sym("str-x"), 2, 0, t8] if al_num_eq(rem, 24) else [sym("stur-x"), 2, 0, t8]),
            __th_4
        )
    elif al_num_eq(rem, 32):
        q = al_div(off, 8)
        __th_1 = st
        __th_2 = xa_be_a64_emit([sym("ldp-off"), 16, 17, 1, q], __th_1)
        __th_3 = xa_be_a64_emit([sym("ldp-off"), 2, 3, 1, al_wrap((q + 2))], __th_2)
        __th_4 = xa_be_a64_emit([sym("stp-off"), 16, 17, 0, q], __th_3)
        return xa_be_a64_emit([sym("stp-off"), 2, 3, 0, al_wrap((q + 2))], __th_4)
    elif (rem <= 31):
        q = al_div(off, 8)
        t8 = al_wrap((off + al_wrap((rem - 8))))
        __th_1 = st
        __th_2 = xa_be_a64_emit([sym("ldp-off"), 16, 17, 1, q], __th_1)
        __th_3 = xa_be_a64_emit([sym("ldr-x"), 2, 1, al_wrap((off + 16))], __th_2)
        __th_4 = xa_be_a64_emit([sym("ldur-x"), 3, 1, t8], __th_3)
        __th_5 = xa_be_a64_emit([sym("stp-off"), 16, 17, 0, q], __th_4)
        __th_6 = xa_be_a64_emit([sym("str-x"), 2, 0, al_wrap((off + 16))], __th_5)
        return xa_be_a64_emit([sym("stur-x"), 3, 0, t8], __th_6)
    else:
        q = al_div(off, 8)
        __th_1 = st
        __th_2 = xa_be_a64_emit([sym("ldp-off"), 16, 17, 1, q], __th_1)
        __th_3 = xa_be_a64_emit([sym("stp-off"), 16, 17, 0, q], __th_2)
        return xa_be_a64_emit_memcpy_unroll(al_wrap((off + 16)), al_wrap((rem - 16)), __th_3)

# Fold an immediate integer truncation to Alien's canonical signed sub-64-bit / b1 representation.
def xa_be_a64_fold_trunc_imm(v, wty):
    if al_equal(wty, "i8"):
        b = (v & 255)
        if (b >= 128):
            return al_wrap((b - 256))
        else:
            return b
    elif al_equal(wty, "i16"):
        h = (v & 65535)
        if (h >= 32768):
            return al_wrap((h - 65536))
        else:
            return h
    elif al_equal(wty, "i32"):
        w = (v & 4294967295)
        if (w >= 2147483648):
            return al_wrap((w - 4294967296))
        else:
            return w
    elif al_equal(wty, "b1"):
        return (v & 1)
    else:
        return v

# Main per-instruction AArch64 lowering dispatcher for callers without a pre-decoded opcode.
def xa_be_a64_lower_inst(ins, ipos, air_fn, ctx, st):
    opstr = xa_be_a64_op_str(xa_air_inst_op(ins))
    c0 = (al_at(opstr, 0) if (al_len(opstr) > 0) else 0)
    return xa_be_a64_lower_inst_op(ins, ipos, air_fn, ctx, st, opstr, c0)

# Select the private pre-RA packed negative product, preserving the scalar operand and NaN order.
# local
def xa_be_a64_lower_fmls(ins, ctx, st):
    d = head(xa_air_inst_dsts(ins))
    args = xa_air_inst_args(ins)
    lm = al_at(ctx, 2)
    vm = al_at(ctx, 3)
    fr = al_at(ctx, 4)
    dst = xa_be_a64_vreg_loc(xa_air_v_dst_name(d), lm, vm, fr)
    return xa_be_a64_emit_v_neon_fma(sym("v-fmls"), xa_be_a64_v_arr_of(xa_air_v_dst_type(d)), dst, head(args), nth(1, args), nth(2, args), lm, vm, fr, al_at(ctx, 1), st)

# Dispatch private packed subtraction separately from portable AIR-L operations.
def xa_be_a64_lower_inst_op(ins, ipos, air_fn, ctx, st, opstr, c0):
    if al_equal(opstr, "v.a64.fmls"):
        return xa_be_a64_lower_fmls(ins, ctx, st)
    else:
        return xa_be_a64_lower_inst_portable(ins, ipos, air_fn, ctx, st, opstr, c0)

# Dispatch one portable AIR-L instruction on its pre-decoded opcode and leading byte.
# local
def xa_be_a64_lower_inst_portable(ins, ipos, air_fn, ctx, st, opstr, c0):
    args = xa_air_inst_args(ins)
    dsts = xa_air_inst_dsts(ins)
    fn_lbl_map = al_at(ctx, 0)
    data_map = al_at(ctx, 1)
    loc_map = al_at(ctx, 2)
    vmap = al_at(ctx, 3)
    fr = al_at(ctx, 4)
    ra_res = al_at(ctx, 5)
    blk_lbl_map = al_at(ctx, 6)
    bmap = al_at(ctx, 7)
    valtbl = xa_air_fn_valtbl(air_fn)
    has_d0 = pairp(dsts)
    d0 = (head(dsts) if al_truthy(has_d0) else None)
    d0_ty = (xa_air_v_dst_type(d0) if al_truthy(has_d0) else "val")
    d0_xloc = (xa_be_a64_vreg_loc(xa_air_v_dst_name(d0), loc_map, vmap, fr) if al_truthy(has_d0) else None)
    if al_num_eq(c0, 108):
        return xa_be_a64_lower_inst_op_low(ins, ipos, ctx, st, opstr, args, dsts, data_map, loc_map, vmap, fr, valtbl, d0, d0_ty, d0_xloc)
    elif al_num_eq(c0, 99):
        return xa_be_a64_lower_inst_op_c(ins, ctx, st, opstr, args, dsts, valtbl)
    elif al_num_eq(c0, 104):
        if al_equal(opstr, "h.const"):
            return xa_be_a64_store_const_xloc(d0_xloc, head(args), True, data_map, st)
        elif al_equal(opstr, "h.refine"):
            return xa_be_a64_move_op_to_xloc(d0_xloc, head(args), loc_map, vmap, fr, None, data_map, st)
        elif al_equal(opstr, "h.mv.call"):
            return xa_be_a64_emit_call_clo_ex(dsts, args, loc_map, vmap, fr, valtbl, data_map, al_at(ctx, 8), st)
        elif al_equal(opstr, "h.clo.new"):
            return xa_be_a64_emit_clo_new(d0_xloc, args, fn_lbl_map, loc_map, vmap, fr, data_map, st)
        elif al_equal(opstr, "h.arena.enter"):
            return xa_be_a64_emit([sym("bl"), "rt_arena_enter"], st)
        elif al_equal(opstr, "h.arena.exit"):
            return xa_be_a64_emit_arena_exit(dsts, args, ipos, ra_res, loc_map, vmap, fr, data_map, st)
        elif al_equal(opstr, "h.catch.enter"):
            return xa_be_a64_emit_catch_enter(args, blk_lbl_map, bmap, st)
        elif al_equal(opstr, "h.catch.exit"):
            __th_1 = st
            __th_2 = xa_be_a64_emit([sym("ldr-x"), 16, 28, 208], __th_1)
            __th_3 = xa_be_a64_emit([sym("ldr-x"), 16, 16, 0], __th_2)
            return xa_be_a64_emit([sym("str-x"), 16, 28, 208], __th_3)
        else:
            raise RuntimeError(("Unsupported AIR-L instruction in xa_be_a64: " + opstr))
    elif al_num_eq(c0, 118):
        if (not al_truthy(xa_be_a64_v_chk_inst(opstr, args, d0_ty, valtbl))):
            return st
        elif al_equal(opstr, "v.load"):
            has_ty = (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")))
            rem = (tail(args) if al_truthy(has_ty) else args)
            return xa_be_a64_emit_v_load(d0_xloc, d0_ty, rem, loc_map, vmap, fr, data_map, st)
        elif al_equal(opstr, "v.store"):
            has_ty = (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")))
            rem = (tail(args) if al_truthy(has_ty) else args)
            vty = (xa_air_v_op_arg1(head(args)) if al_truthy(has_ty) else xa_air_v_op_type(nth(2, rem), valtbl))
            return xa_be_a64_emit_v_store(vty, rem, loc_map, vmap, fr, data_map, st)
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
            op_a = nth(0, args)
            op_b = nth(1, args)
            vty = xa_air_v_op_type(op_a, valtbl)
            mn = xa_be_a64_v_neon_mn(opstr, nth(0, xa_be_a64_vec_info(vty)))
            if (not (mn is None)):
                return xa_be_a64_emit_v_neon_bin(mn, xa_be_a64_v_op_arr(opstr, vty), d0_xloc, op_a, op_b, loc_map, vmap, fr, data_map, st)
            elif (al_equal(opstr, "v.min") or al_equal(opstr, "v.max")):
                return xa_be_a64_emit_v_neon_minmax(al_equal(opstr, "v.min"), vty, d0_xloc, op_a, op_b, loc_map, vmap, fr, data_map, st)
            else:
                return xa_be_a64_emit_v_lane_op(opstr, d0_xloc, vty, op_a, op_b, None, loc_map, vmap, fr, data_map, st)
        elif al_equal(opstr, "v.sqrt"):
            return xa_be_a64_emit_v_neon_un(sym("v-fsqrt"), xa_be_a64_v_arr_of(d0_ty), d0_xloc, head(args), loc_map, vmap, fr, data_map, st)
        elif al_equal(opstr, "v.sdot"):
            return xa_be_a64_emit_vsdot(d0_xloc, args, valtbl, loc_map, vmap, fr, data_map, st)
        elif al_equal(opstr, "v.f16.widen"):
            return xa_be_a64_emit_vf16_widen(d0_xloc, args, loc_map, vmap, fr, data_map, st)
        elif al_equal(opstr, "v.f16.narrow"):
            return xa_be_a64_emit_vf16_narrow(d0_xloc, args, loc_map, vmap, fr, data_map, st)
        elif al_equal(opstr, "v.fma"):
            op_a = nth(0, args)
            op_b = nth(1, args)
            op_c = nth(2, args)
            vty = xa_air_v_op_type(op_a, valtbl)
            mn = xa_be_a64_v_neon_mn(opstr, nth(0, xa_be_a64_vec_info(vty)))
            if (mn is None):
                return xa_be_a64_emit_v_lane_op(opstr, d0_xloc, vty, op_a, op_b, op_c, loc_map, vmap, fr, data_map, st)
            else:
                return xa_be_a64_emit_v_neon_fma(mn, xa_be_a64_v_arr_of(vty), d0_xloc, op_a, op_b, op_c, loc_map, vmap, fr, data_map, st)
        elif al_equal(opstr, "v.movemask"):
            has_ty = (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")))
            src_op = (nth(1, args) if al_truthy(has_ty) else head(args))
            return xa_be_a64_emit_v_movemask(d0_xloc, src_op, valtbl, loc_map, vmap, fr, data_map, st)
        elif (al_equal(opstr, "v.pack") or al_equal(opstr, "v.packh")):
            rem = (tail(args) if (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type"))) else args)
            return xa_be_a64_emit_v_pack(d0_xloc, nth(0, rem), nth(1, rem), al_equal(opstr, "v.packh"), valtbl, loc_map, vmap, fr, data_map, st)
        elif al_equal(opstr, "v.broadcast"):
            has_ty = (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")))
            src_op = (nth(1, args) if al_truthy(has_ty) else head(args))
            return xa_be_a64_emit_v_broadcast(d0_xloc, d0_ty, src_op, loc_map, vmap, fr, data_map, st)
        elif al_equal(opstr, "v.reduce"):
            r = xa_be_a64_emit_v_neon_reduce(d0_xloc, args, valtbl, loc_map, vmap, fr, data_map, st)
            if (r is None):
                return xa_be_a64_emit_v_reduce(d0_xloc, args, valtbl, loc_map, vmap, fr, data_map, st)
            else:
                return r
        elif al_equal(opstr, "v.widen"):
            has_ty = (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")))
            src_op = (nth(1, args) if al_truthy(has_ty) else head(args))
            return xa_be_a64_emit_v_widen(d0_xloc, d0_ty, src_op, loc_map, vmap, fr, data_map, st)
        elif al_equal(opstr, "v.extract"):
            has_ty = (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")))
            rem = (tail(args) if al_truthy(has_ty) else args)
            return xa_be_a64_emit_v_extract(d0_xloc, d0_ty, nth(0, rem), xa_air_v_op_arg1(nth(1, rem)), valtbl, loc_map, vmap, fr, data_map, st)
        elif al_equal(opstr, "v.zeroupper"):
            return st
        else:
            raise RuntimeError(("Unsupported AIR-L instruction in xa_be_a64: " + opstr))
    else:
        raise RuntimeError(("Unsupported AIR-L instruction in xa_be_a64: " + opstr))

# Lower the `l.*` low-level AIR-L opcodes, dispatching on the opcode's third byte (groups chain through `-g2`..`-g6`).
# local
def xa_be_a64_lower_inst_op_low(ins, ipos, ctx, st, opstr, args, dsts, data_map, loc_map, vmap, fr, valtbl, d0, d0_ty, d0_xloc):
    __xar_case_k = (al_at(opstr, 2) if (al_len(opstr) > 2) else 0)
    if al_equal(__xar_case_k, 108):
        if al_equal(opstr, "l.load"):
            return xa_be_a64_emit_load(d0_xloc, args, d0_ty, None, loc_map, vmap, fr, data_map, st)
        elif (al_equal(opstr, "l.load.imm") or
            al_equal(opstr, "l.load.vol") or
            al_equal(opstr, "l.load.acq") or
            al_equal(opstr, "l.load.sc")):
            return xa_be_a64_emit_load(
                d0_xloc,
                args,
                d0_ty,
                (al_equal(opstr, "l.load.acq") or al_equal(opstr, "l.load.sc")),
                loc_map,
                vmap,
                fr,
                data_map,
                st
            )
        elif al_equal(opstr, "l.loadx"):
            return xa_be_a64_emit_loadx(d0_xloc, args, d0_ty, loc_map, vmap, fr, data_map, st)
        elif al_equal(opstr, "l.lt"):
            return xa_be_a64_emit_cmp_b1("lt", d0_xloc, nth(0, args), nth(1, args), loc_map, vmap, fr, data_map, st)
        elif al_equal(opstr, "l.le"):
            return xa_be_a64_emit_cmp_b1("le", d0_xloc, nth(0, args), nth(1, args), loc_map, vmap, fr, data_map, st)
        else:
            raise RuntimeError(("Unsupported AIR-L instruction in xa_be_a64: " + opstr))
    elif al_equal(__xar_case_k, 115):
        if (al_equal(opstr, "l.store") or al_equal(opstr, "l.store.vol")):
            return xa_be_a64_emit_store(args, None, loc_map, vmap, fr, data_map, st)
        elif al_equal(opstr, "l.sub"):
            return xa_be_a64_emit_alu_gpr(
                sym("sub-r"),
                sym("sub"),
                d0_xloc,
                nth(0, args),
                nth(1, args),
                d0_ty,
                loc_map,
                vmap,
                fr,
                data_map,
                st
            )
        elif (al_equal(opstr, "l.store.rel") or al_equal(opstr, "l.store.sc")):
            return xa_be_a64_emit_store(args, True, loc_map, vmap, fr, data_map, st)
        elif al_equal(opstr, "l.storex"):
            return xa_be_a64_emit_storex(args, valtbl, loc_map, vmap, fr, data_map, st)
        elif al_equal(opstr, "l.store.wb"):
            return xa_be_a64_emit_store_wb(args, loc_map, vmap, fr, data_map, st)
        elif al_equal(opstr, "l.shl"):
            return xa_be_a64_emit_shift(
                "shl",
                str(d0_ty),
                d0_xloc,
                nth(0, args),
                nth(1, args),
                loc_map,
                vmap,
                fr,
                data_map,
                st
            )
        elif al_equal(opstr, "l.shr"):
            return xa_be_a64_emit_shift(
                "shr",
                str(d0_ty),
                d0_xloc,
                nth(0, args),
                nth(1, args),
                loc_map,
                vmap,
                fr,
                data_map,
                st
            )
        elif al_equal(opstr, "l.sar"):
            return xa_be_a64_emit_shift(
                "sar",
                str(d0_ty),
                d0_xloc,
                nth(0, args),
                nth(1, args),
                loc_map,
                vmap,
                fr,
                data_map,
                st
            )
        elif (al_equal(opstr, "l.sdiv") or al_equal(opstr, "l.srem")):
            return xa_be_a64_leaf_tag_div(
                data_map,
                d0,
                nth(0, args),
                nth(1, args),
                loc_map,
                vmap,
                fr,
                st,
                xa_be_a64_emit_divrem(
                    opstr,
                    d0_ty,
                    d0_xloc,
                    nth(0, args),
                    nth(1, args),
                    xa_air_inst_attrs(ins),
                    loc_map,
                    vmap,
                    fr,
                    data_map,
                    st
                )
            )
        elif al_equal(opstr, "l.sext"):
            has_ty = (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")))
            src_op = (nth(1, args) if al_truthy(has_ty) else head(args))
            sty = str(xa_air_v_op_type(src_op, valtbl))
            r_d = (xa_be_a64_op_gpr_id(d0_xloc) if (xa_be_a64_op_gpr_id(d0_xloc) >= 0) else 16)
            __th_1 = st
            __th_2 = xa_be_a64_load_op_gpr(src_op, r_d, loc_map, vmap, fr, None, data_map, __th_1)
            __th_3 = xa_be_a64_wrap_reg_width(r_d, sty, True, __th_2)
            return xa_be_a64_store_gpr(d0_xloc, r_d, __th_3)
        elif (al_equal(opstr, "l.sub.ovf") or al_equal(opstr, "l.sub.c")):
            d1_xloc = xa_be_a64_vreg_loc(xa_air_v_dst_name(nth(1, dsts)), loc_map, vmap, fr)
            return tail(xa_be_a64_emit_alu_ovf_core(
                (sym("sub-ovf") if al_equal(opstr, "l.sub.ovf") else sym("sub-c")),
                d0_xloc,
                d1_xloc,
                True,
                nth(0, args),
                nth(1, args),
                loc_map,
                vmap,
                fr,
                data_map,
                st
            ))
        elif al_equal(opstr, "l.select"):
            op_c = nth(0, args)
            op_t = nth(1, args)
            op_f = nth(2, args)
            dg = xa_be_a64_op_gpr_id(d0_xloc)
            dx = xa_be_a64_op_fpr_id(d0_xloc)
            gpr_ok = al_bool((not al_truthy(xa_be_a64_rep_fp_simd_p(xa_air_ra_norm_rep(d0_ty)))))
            kt = (xa_be_a64_sel_arm_kind(op_t, loc_map, vmap, fr) if al_truthy(gpr_ok) else None)
            kf = (xa_be_a64_sel_arm_kind(op_f, loc_map, vmap, fr) if al_truthy(gpr_ok) else None)
            if al_equal(op_t, op_f):
                return xa_be_a64_move_op_to_xloc(d0_xloc, op_t, loc_map, vmap, fr, None, data_map, st)
            elif (al_truthy(gpr_ok) and (not (al_eq(head(kt), sym("mem")) and al_eq(head(kf), sym("mem"))))):
                cg = (
                    xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_c), loc_map, vmap, fr))
                    if al_eq(xa_air_v_op_tag(op_c), sym("var"))
                    else -1
                )
                st1 = (
                    xa_be_a64_emit([sym("cmp-i"), cg, 0], st)
                    if (cg >= 0)
                    else (
                        lambda __th_1:
                            (
                                lambda __th_2:
                                    xa_be_a64_emit([sym("cmp-i"), 16, 0], __th_2)
                            )(xa_be_a64_load_op_gpr(op_c, 16, loc_map, vmap, fr, None, data_map, __th_1))
                    )(st)
                )
                r_d = (dg if (dg >= 0) else 16)
                st2 = xa_be_a64_emit_select_csel(r_d, "ne", kt, kf, op_t, op_f, loc_map, vmap, fr, data_map, st1)
                if (dg >= 0):
                    return st2
                else:
                    return xa_be_a64_store_gpr(d0_xloc, 16, st2)
            elif ((dx >= 0) and al_equal(str(d0_ty), "f64")):
                cg = (
                    xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_c), loc_map, vmap, fr))
                    if al_eq(xa_air_v_op_tag(op_c), sym("var"))
                    else -1
                )
                st1 = (
                    xa_be_a64_emit([sym("cmp-i"), cg, 0], st)
                    if (cg >= 0)
                    else (
                        lambda __th_1:
                            (
                                lambda __th_2:
                                    xa_be_a64_emit([sym("cmp-i"), 16, 0], __th_2)
                            )(xa_be_a64_load_op_gpr(op_c, 16, loc_map, vmap, fr, None, data_map, __th_1))
                    )(st)
                )
                return xa_be_a64_emit_select_fcsel(dx, "ne", op_t, op_f, loc_map, vmap, fr, data_map, st1)
            else:
                lf_r = xa_be_a64_new_lbl(".Lself_", st)
                lf = head(lf_r)
                ldn_r = xa_be_a64_new_lbl(".Lseldn_", tail(lf_r))
                ldn = head(ldn_r)
                __th_1 = tail(ldn_r)
                __th_2 = xa_be_a64_load_op_gpr(op_c, 16, loc_map, vmap, fr, None, data_map, __th_1)
                __th_3 = xa_be_a64_emit([sym("cbz"), 16, lf], __th_2)
                __th_4 = xa_be_a64_move_op_to_xloc(d0_xloc, op_t, loc_map, vmap, fr, None, data_map, __th_3)
                __th_5 = xa_be_a64_emit([sym("b"), ldn], __th_4)
                __th_6 = xa_be_a64_emit([sym("lbl"), lf], __th_5)
                __th_7 = xa_be_a64_move_op_to_xloc(d0_xloc, op_f, loc_map, vmap, fr, None, data_map, __th_6)
                return xa_be_a64_emit([sym("lbl"), ldn], __th_7)
        elif al_equal(opstr, "l.sym.addr"):
            lbl = str(xa_air_v_op_arg1(nth(0, args)))
            dg = xa_be_a64_op_gpr_id(d0_xloc)
            r_d = (dg if (dg >= 0) else 16)
            __th_1 = st
            __th_2 = xa_be_a64_emit([sym("adr-lbl"), r_d, lbl], __th_1)
            return xa_be_a64_store_gpr(d0_xloc, r_d, __th_2)
        elif al_equal(opstr, "l.sys"):
            cmod_c = (al_at(ctx, 13) if (al_len(ctx) > 13) else None)
            td = (None if (cmod_c is None) else xa_cmod_target_desc(cmod_c))
            if ((not (td is None)) and al_truthy(xa_tgt_apple_p(td))):
                raise RuntimeError("Apple targets forbid raw Linux l.sys/svc instruction")
            else:
                sys_regs = ["x8", "x0", "x1", "x2", "x3", "x4", "x5"]
                a0 = head(args)
                sys_args = (
                    (
                        lambda sname:
                            (
                                lambda snum:
                                    (
                                        raise_err(("Unknown Linux AArch64 syscall name in l.sys: " + sname))
                                        if (snum is None)
                                        else cons([sym("imm-i"), snum], tail(args))
                                    )
                            )(xa_be_a64_sys_num(sname))
                    )(string_downcase(xa_air_v_op_arg1(a0)))
                    if al_eq(xa_air_v_op_tag(a0), sym("imm-sym"))
                    else args
                )
                sp = xa_be_a64_mv_reg_pairs_typed(sys_args, sys_regs, None, loc_map, vmap, None, None)
                movs = (None if (head(sp) is None) else xa_air_ra_resolve_parcopy(head(sp), "x16"))
                __th_1 = (
                    raise_err(("A64 syscall parcopy error: " + nth(1, movs)))
                    if (pairp(movs) and al_eq(head(movs), sym("err")))
                    else xa_be_a64_emit_parcopy_movs(movs, fr, st)
                )
                __th_2 = xa_be_a64_load_imm_typed_args(tail(sp), loc_map, vmap, fr, data_map, __th_1)
                __th_3 = xa_be_a64_emit([sym("svc"), 0], __th_2)
                return xa_be_a64_store_gpr(d0_xloc, 0, __th_3)
        elif al_equal(opstr, "l.spin-hint"):
            return xa_be_a64_emit([sym("yield")], st)
        else:
            raise RuntimeError(("Unsupported AIR-L instruction in xa_be_a64: " + opstr))
    else:
        return xa_be_a64_lower_inst_op_g2(ins, ipos, ctx, st, opstr, args, dsts, data_map, loc_map, vmap, fr, valtbl, d0, d0_ty, d0_xloc)

# Dispatch group 2 of `xa-be-a64-lower-inst-op-low` covering the `97` through `112` arms, split out to
# respect the function size cap; unmatched keys fall through to `xa-be-a64-lower-inst-op-g3`.
# local
def xa_be_a64_lower_inst_op_g2(ins, ipos, ctx, st, opstr, args, dsts, data_map, loc_map, vmap, fr, valtbl, d0, d0_ty, d0_xloc):
    __xar_case_k = (al_at(opstr, 2) if (al_len(opstr) > 2) else 0)
    if al_equal(__xar_case_k, 97):
        if al_equal(opstr, "l.add"):
            return xa_be_a64_emit_alu_gpr(
                sym("add-r"),
                sym("add"),
                d0_xloc,
                nth(0, args),
                nth(1, args),
                d0_ty,
                loc_map,
                vmap,
                fr,
                data_map,
                st
            )
        elif al_equal(opstr, "l.and"):
            return xa_be_a64_emit_alu_gpr(
                sym("and-r"),
                sym("and"),
                d0_xloc,
                nth(0, args),
                nth(1, args),
                d0_ty,
                loc_map,
                vmap,
                fr,
                data_map,
                st
            )
        elif al_equal(opstr, "l.alloc"):
            return xa_be_a64_emit_alloc(
                d0_xloc,
                args,
                xa_air_inst_attrs(ins),
                None,
                valtbl,
                loc_map,
                vmap,
                fr,
                data_map,
                xa_be_a64_csp_saves(ctx, ipos),
                st
            )
        elif al_equal(opstr, "l.alloc.fill"):
            return xa_be_a64_emit_alloc(
                d0_xloc,
                args,
                xa_air_inst_attrs(ins),
                True,
                valtbl,
                loc_map,
                vmap,
                fr,
                data_map,
                None,
                st
            )
        elif al_equal(opstr, "l.addr"):
            r_d = (xa_be_a64_op_gpr_id(d0_xloc) if (xa_be_a64_op_gpr_id(d0_xloc) >= 0) else 16)
            __th_1 = st
            __th_2 = xa_be_a64_load_op_gpr(nth(0, args), r_d, loc_map, vmap, fr, None, data_map, __th_1)
            __th_3 = xa_be_a64_emit_bitm(sym("and-bm"), sym("and-r"), r_d, r_d, -8, 17, __th_2)
            return xa_be_a64_store_gpr(d0_xloc, r_d, __th_3)
        elif al_equal(opstr, "l.alloca"):
            dname = str(xa_air_v_dst_name(d0))
            aoff = xa_be_a64_fr_alloca_map(fr).get(dname)
            if (aoff is None):
                raise RuntimeError(("Missing A64 alloca frame slot for: " + dname))
            else:
                eff_off = (xa_be_a64_fr_alloca_base(fr) + aoff)
                dg = xa_be_a64_op_gpr_id(d0_xloc)
                r_d = (dg if (dg >= 0) else 16)
                st1 = xa_be_a64_emit_add_off(r_d, 29, eff_off, 17, st)
                return xa_be_a64_store_gpr(d0_xloc, r_d, st1)
        elif (al_equal(opstr, "l.add.ovf") or al_equal(opstr, "l.add.c")):
            d1_xloc = xa_be_a64_vreg_loc(xa_air_v_dst_name(nth(1, dsts)), loc_map, vmap, fr)
            return tail(xa_be_a64_emit_alu_ovf_core(
                (sym("add-ovf") if al_equal(opstr, "l.add.ovf") else sym("add-c")),
                d0_xloc,
                d1_xloc,
                True,
                nth(0, args),
                nth(1, args),
                loc_map,
                vmap,
                fr,
                data_map,
                st
            ))
        else:
            raise RuntimeError(("Unsupported AIR-L instruction in xa_be_a64: " + opstr))
    elif al_equal(__xar_case_k, 101):
        if al_equal(opstr, "l.eq"):
            return xa_be_a64_emit_cmp_b1("eq", d0_xloc, nth(0, args), nth(1, args), loc_map, vmap, fr, data_map, st)
        else:
            raise RuntimeError(("Unsupported AIR-L instruction in xa_be_a64: " + opstr))
    elif al_equal(__xar_case_k, 110):
        if al_equal(opstr, "l.ne"):
            return xa_be_a64_emit_cmp_b1("ne", d0_xloc, nth(0, args), nth(1, args), loc_map, vmap, fr, data_map, st)
        elif al_equal(opstr, "l.not"):
            r_d = (xa_be_a64_op_gpr_id(d0_xloc) if (xa_be_a64_op_gpr_id(d0_xloc) >= 0) else 16)
            __th_1 = st
            __th_2 = xa_be_a64_load_op_gpr(head(args), r_d, loc_map, vmap, fr, None, data_map, __th_1)
            __th_3 = xa_be_a64_emit([sym("mvn-r"), r_d, r_d], __th_2)
            __th_4 = xa_be_a64_wrap_reg_width(r_d, str(d0_ty), True, __th_3)
            return xa_be_a64_store_gpr(d0_xloc, r_d, __th_4)
        elif al_equal(opstr, "l.neg"):
            r_d = (xa_be_a64_op_gpr_id(d0_xloc) if (xa_be_a64_op_gpr_id(d0_xloc) >= 0) else 16)
            __th_1 = st
            __th_2 = xa_be_a64_load_op_gpr(head(args), r_d, loc_map, vmap, fr, None, data_map, __th_1)
            __th_3 = xa_be_a64_emit([sym("neg-r"), r_d, r_d], __th_2)
            __th_4 = xa_be_a64_wrap_reg_width(r_d, str(d0_ty), True, __th_3)
            return xa_be_a64_store_gpr(d0_xloc, r_d, __th_4)
        else:
            raise RuntimeError(("Unsupported AIR-L instruction in xa_be_a64: " + opstr))
    elif al_equal(__xar_case_k, 103):
        if al_equal(opstr, "l.gt"):
            return xa_be_a64_emit_cmp_b1("gt", d0_xloc, nth(0, args), nth(1, args), loc_map, vmap, fr, data_map, st)
        elif al_equal(opstr, "l.ge"):
            return xa_be_a64_emit_cmp_b1("ge", d0_xloc, nth(0, args), nth(1, args), loc_map, vmap, fr, data_map, st)
        else:
            raise RuntimeError(("Unsupported AIR-L instruction in xa_be_a64: " + opstr))
    elif al_equal(__xar_case_k, 117):
        if al_equal(opstr, "l.ult"):
            return xa_be_a64_emit_cmp_b1("cc", d0_xloc, nth(0, args), nth(1, args), loc_map, vmap, fr, data_map, st)
        elif al_equal(opstr, "l.ule"):
            return xa_be_a64_emit_cmp_b1("ls", d0_xloc, nth(0, args), nth(1, args), loc_map, vmap, fr, data_map, st)
        elif al_equal(opstr, "l.ugt"):
            return xa_be_a64_emit_cmp_b1("hi", d0_xloc, nth(0, args), nth(1, args), loc_map, vmap, fr, data_map, st)
        elif al_equal(opstr, "l.uge"):
            return xa_be_a64_emit_cmp_b1("cs", d0_xloc, nth(0, args), nth(1, args), loc_map, vmap, fr, data_map, st)
        elif (al_equal(opstr, "l.udiv") or al_equal(opstr, "l.urem")):
            return xa_be_a64_leaf_tag_div(
                data_map,
                d0,
                nth(0, args),
                nth(1, args),
                loc_map,
                vmap,
                fr,
                st,
                xa_be_a64_emit_divrem(
                    opstr,
                    d0_ty,
                    d0_xloc,
                    nth(0, args),
                    nth(1, args),
                    xa_air_inst_attrs(ins),
                    loc_map,
                    vmap,
                    fr,
                    data_map,
                    st
                )
            )
        elif al_equal(opstr, "l.umulh"):
            op_a = nth(0, args)
            op_b = nth(1, args)
            dg = xa_be_a64_op_gpr_id(d0_xloc)
            ag = (
                xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_a), loc_map, vmap, fr))
                if al_eq(xa_air_v_op_tag(op_a), sym("var"))
                else -1
            )
            bg = (
                xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_b), loc_map, vmap, fr))
                if al_eq(xa_air_v_op_tag(op_b), sym("var"))
                else -1
            )
            r_d = (dg if (dg >= 0) else 16)
            ra = (ag if (ag >= 0) else 16)
            rb = (bg if (bg >= 0) else 17)
            st1 = (st if (ag >= 0) else xa_be_a64_load_op_gpr(op_a, 16, loc_map, vmap, fr, None, data_map, st))
            st2 = (st1 if (bg >= 0) else xa_be_a64_load_op_gpr(op_b, 17, loc_map, vmap, fr, None, data_map, st1))
            __th_1 = st2
            __th_2 = xa_be_a64_emit([sym("umulh"), r_d, ra, rb], __th_1)
            return xa_be_a64_store_gpr(d0_xloc, r_d, __th_2)
        else:
            raise RuntimeError(("Unsupported AIR-L instruction in xa_be_a64: " + opstr))
    elif al_equal(__xar_case_k, 118):
        if (al_equal(opstr, "l.val.bits") or al_equal(opstr, "l.val.from.i64")):
            return xa_be_a64_move_op_to_xloc(d0_xloc, head(args), loc_map, vmap, fr, None, data_map, st)
        else:
            raise RuntimeError(("Unsupported AIR-L instruction in xa_be_a64: " + opstr))
    elif al_equal(__xar_case_k, 112):
        if al_equal(opstr, "l.ptr.add"):
            return xa_be_a64_emit_alu_gpr(
                sym("add-r"),
                sym("add"),
                d0_xloc,
                nth(0, args),
                nth(1, args),
                "i64",
                loc_map,
                vmap,
                fr,
                data_map,
                st
            )
        elif al_equal(opstr, "l.ptr.to.i64"):
            return xa_be_a64_move_op_to_xloc(d0_xloc, head(args), loc_map, vmap, fr, None, data_map, st)
        elif al_equal(opstr, "l.popcnt"):
            r_d = (xa_be_a64_op_gpr_id(d0_xloc) if (xa_be_a64_op_gpr_id(d0_xloc) >= 0) else 16)
            dty = str(d0_ty)
            s0 = xa_be_a64_load_op_gpr(head(args), 16, loc_map, vmap, fr, None, data_map, st)
            s1 = (xa_be_a64_emit([sym("and-bm"), 16, 16, 0, 7], s0) if al_equal(dty, "i8") else (xa_be_a64_emit([sym("and-bm"), 16, 16, 0, 15], s0) if al_equal(dty, "i16") else (xa_be_a64_emit([sym("and-bm"), 16, 16, 0, 31], s0) if al_equal(dty, "i32") else s0)))
            __th_1 = s1
            __th_2 = xa_be_a64_emit([sym("fmov-dx"), 31, 16], __th_1)
            __th_3 = xa_be_a64_emit([sym("cnt-8b"), 31, 31], __th_2)
            __th_4 = xa_be_a64_emit([sym("addv-8b"), 31, 31], __th_3)
            __th_5 = xa_be_a64_emit([sym("fmov-xd"), r_d, 31], __th_4)
            return xa_be_a64_store_gpr(d0_xloc, r_d, __th_5)
        else:
            raise RuntimeError(("Unsupported AIR-L instruction in xa_be_a64: " + opstr))
    else:
        return xa_be_a64_lower_inst_op_g3(ins, st, opstr, args, dsts, data_map, loc_map, vmap, fr, valtbl, d0_ty, d0_xloc)

# Dispatch group 3 of `xa-be-a64-lower-inst-op-low` covering the `116` through `104` arms, split out to
# respect the function size cap; unmatched keys fall through to `xa-be-a64-lower-inst-op-g4`.
# local
def xa_be_a64_lower_inst_op_g3(ins, st, opstr, args, dsts, data_map, loc_map, vmap, fr, valtbl, d0_ty, d0_xloc):
    __xar_case_k = (al_at(opstr, 2) if (al_len(opstr) > 2) else 0)
    if al_equal(__xar_case_k, 116):
        if al_equal(opstr, "l.tag"):
            tg = xa_air_v_op_arg1(nth(1, args))
            r_d = (xa_be_a64_op_gpr_id(d0_xloc) if (xa_be_a64_op_gpr_id(d0_xloc) >= 0) else 16)
            __th_1 = st
            __th_2 = xa_be_a64_load_op_gpr(nth(0, args), r_d, loc_map, vmap, fr, None, data_map, __th_1)
            __th_3 = xa_be_a64_emit_add_off(r_d, r_d, tg, 17, __th_2)
            return xa_be_a64_store_gpr(d0_xloc, r_d, __th_3)
        elif al_equal(opstr, "l.trunc"):
            has_ty = (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")))
            src_op = (nth(1, args) if al_truthy(has_ty) else head(args))
            wty = str(d0_ty)
            if (al_eq(xa_air_v_op_tag(src_op), sym("imm-i")) and
                numberp(xa_air_v_op_arg1(src_op)) and
                (not f64p(xa_air_v_op_arg1(src_op))) and
                al_truthy(xa_be_a64_fixnum_fits(xa_air_v_op_arg1(src_op)))):
                return xa_be_a64_store_const_xloc(
                    d0_xloc,
                    [sym("imm-i"), xa_be_a64_fold_trunc_imm(xa_air_v_op_arg1(src_op), wty)],
                    None,
                    data_map,
                    st
                )
            else:
                r_d = (xa_be_a64_op_gpr_id(d0_xloc) if (xa_be_a64_op_gpr_id(d0_xloc) >= 0) else 16)
                __th_1 = st
                __th_2 = xa_be_a64_load_op_gpr(src_op, r_d, loc_map, vmap, fr, None, data_map, __th_1)
                __th_3 = xa_be_a64_wrap_reg_width(r_d, wty, True, __th_2)
                return xa_be_a64_store_gpr(d0_xloc, r_d, __th_3)
        elif al_equal(opstr, "l.tc.load"):
            has_ty = (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")))
            rem = (tail(args) if al_truthy(has_ty) else args)
            sname = xa_air_v_tc_slot_name(head(rem))
            sinfo = xa_air_tc_slot_info(sname)
            off = nth(0, sinfo)
            has_idx = al_bool((xa_list_len(rem) >= 2))
            op_idx = (nth(1, rem) if al_truthy(has_idx) else None)
            idx_imm = (al_eq(xa_air_v_op_tag(op_idx), sym("imm-i")) if al_truthy(has_idx) else None)
            eff_off = ((off + (8 * xa_air_v_op_arg1(op_idx))) if al_truthy(idx_imm) else off)
            mty = ("f64" if al_truthy(xa_air_v_float_type_p(d0_ty)) else "i64")
            if ((not al_truthy(has_idx)) or al_truthy(idx_imm)):
                return xa_be_a64_load_from_mem(d0_xloc, mty, 28, eff_off, fr, st)
            else:
                __th_1 = st
                __th_2 = xa_be_a64_load_op_gpr(op_idx, 16, loc_map, vmap, fr, None, data_map, __th_1)
                __th_3 = xa_be_a64_emit([sym("add-r-lsl"), 16, 28, 16, 3], __th_2)
                return xa_be_a64_load_from_mem(d0_xloc, mty, 16, off, fr, __th_3)
        elif al_equal(opstr, "l.tc.store"):
            has_ty = (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")))
            rem = (tail(args) if al_truthy(has_ty) else args)
            sname = xa_air_v_tc_slot_name(head(rem))
            sinfo = xa_air_tc_slot_info(sname)
            off = nth(0, sinfo)
            nrem = xa_list_len(rem)
            mty = (str(xa_air_v_op_arg1(head(args))) if al_truthy(has_ty) else "i64")
            if al_num_eq(nrem, 2):
                return xa_be_a64_store_to_mem(mty, 28, off, nth(1, rem), None, loc_map, vmap, fr, data_map, st)
            else:
                op_idx = nth(1, rem)
                op_v = nth(2, rem)
                if al_eq(xa_air_v_op_tag(op_idx), sym("imm-i")):
                    return xa_be_a64_store_to_mem(
                        mty,
                        28,
                        (off + (8 * xa_air_v_op_arg1(op_idx))),
                        op_v,
                        None,
                        loc_map,
                        vmap,
                        fr,
                        data_map,
                        st
                    )
                else:
                    __th_1 = st
                    __th_2 = xa_be_a64_load_op_gpr(op_idx, 16, loc_map, vmap, fr, None, data_map, __th_1)
                    __th_3 = xa_be_a64_emit([sym("add-r-lsl"), 16, 28, 16, 3], __th_2)
                    return xa_be_a64_store_to_mem(mty, 16, off, op_v, None, loc_map, vmap, fr, data_map, __th_3)
        else:
            raise RuntimeError(("Unsupported AIR-L instruction in xa_be_a64: " + opstr))
    elif al_equal(__xar_case_k, 105):
        if al_equal(opstr, "l.i64.to.ptr"):
            return xa_be_a64_move_op_to_xloc(d0_xloc, head(args), loc_map, vmap, fr, None, data_map, st)
        elif al_equal(opstr, "l.isa"):
            return xa_be_a64_lower_isa(ins, dsts, args, loc_map, vmap, fr, data_map, st)
        elif al_equal(opstr, "l.icache.flush"):
            ldc_r = xa_be_a64_new_lbl(".La_icdc_", st)
            ldc = head(ldc_r)
            ldcd_r = xa_be_a64_new_lbl(".La_icdcd_", tail(ldc_r))
            ldcd = head(ldcd_r)
            lic_r = xa_be_a64_new_lbl(".La_icic_", tail(ldcd_r))
            lic = head(lic_r)
            licd_r = xa_be_a64_new_lbl(".La_icicd_", tail(lic_r))
            licd = head(licd_r)
            ldn_r = xa_be_a64_new_lbl(".La_icdn_", tail(licd_r))
            ldn = head(ldn_r)
            __th_1 = tail(ldn_r)
            __th_2 = xa_be_a64_emit([sym("stp-pre"), 9, 10, 31, -4], __th_1)
            __th_3 = xa_be_a64_emit([sym("stp-off"), 11, 12, 31, 2], __th_2)
            __th_4 = xa_be_a64_load_op_gpr(nth(0, args), 16, loc_map, vmap, fr, None, data_map, __th_3)
            __th_5 = xa_be_a64_load_op_gpr(nth(1, args), 10, loc_map, vmap, fr, None, data_map, __th_4)
            __th_6 = xa_be_a64_emit([sym("mov-rr"), 9, 16], __th_5)
            __th_7 = xa_be_a64_emit([sym("cmp-i"), 10, 0], __th_6)
            __th_8 = xa_be_a64_emit([sym("bcond"), "le", ldn], __th_7)
            __th_9 = xa_be_a64_emit([sym("add-r"), 10, 9, 10], __th_8)
            __th_10 = xa_be_a64_emit([sym("mrs-ctr-el0"), 11], __th_9)
            __th_11 = xa_be_a64_emit([sym("ubfm"), 12, 11, 16, 19], __th_10)
            __th_12 = xa_be_a64_emit([sym("movz"), 16, 4, 0], __th_11)
            __th_13 = xa_be_a64_emit([sym("lslv"), 12, 16, 12], __th_12)
            __th_14 = xa_be_a64_emit([sym("sub-i"), 16, 12, 1], __th_13)
            __th_15 = xa_be_a64_emit([sym("mvn-r"), 16, 16], __th_14)
            __th_16 = xa_be_a64_emit([sym("and-r"), 16, 9, 16], __th_15)
            __th_17 = xa_be_a64_emit([sym("lbl"), ldc], __th_16)
            __th_18 = xa_be_a64_emit([sym("cmp-r"), 16, 10], __th_17)
            __th_19 = xa_be_a64_emit([sym("bcond"), "cs", ldcd], __th_18)
            __th_20 = xa_be_a64_emit([sym("dc-cvau"), 16], __th_19)
            __th_21 = xa_be_a64_emit([sym("add-r"), 16, 16, 12], __th_20)
            __th_22 = xa_be_a64_emit([sym("b"), ldc], __th_21)
            __th_23 = xa_be_a64_emit([sym("lbl"), ldcd], __th_22)
            __th_24 = xa_be_a64_emit([sym("dsb-ish")], __th_23)
            __th_25 = xa_be_a64_emit([sym("and-bm"), 12, 11, 0, 3], __th_24)
            __th_26 = xa_be_a64_emit([sym("movz"), 16, 4, 0], __th_25)
            __th_27 = xa_be_a64_emit([sym("lslv"), 12, 16, 12], __th_26)
            __th_28 = xa_be_a64_emit([sym("sub-i"), 16, 12, 1], __th_27)
            __th_29 = xa_be_a64_emit([sym("mvn-r"), 16, 16], __th_28)
            __th_30 = xa_be_a64_emit([sym("and-r"), 16, 9, 16], __th_29)
            __th_31 = xa_be_a64_emit([sym("lbl"), lic], __th_30)
            __th_32 = xa_be_a64_emit([sym("cmp-r"), 16, 10], __th_31)
            __th_33 = xa_be_a64_emit([sym("bcond"), "cs", licd], __th_32)
            __th_34 = xa_be_a64_emit([sym("ic-ivau"), 16], __th_33)
            __th_35 = xa_be_a64_emit([sym("add-r"), 16, 16, 12], __th_34)
            __th_36 = xa_be_a64_emit([sym("b"), lic], __th_35)
            __th_37 = xa_be_a64_emit([sym("lbl"), licd], __th_36)
            __th_38 = xa_be_a64_emit([sym("dsb-ish")], __th_37)
            __th_39 = xa_be_a64_emit([sym("isb")], __th_38)
            __th_40 = xa_be_a64_emit([sym("lbl"), ldn], __th_39)
            __th_41 = xa_be_a64_emit([sym("ldp-off"), 11, 12, 31, 2], __th_40)
            return xa_be_a64_emit([sym("ldp-post"), 9, 10, 31, 4], __th_41)
        else:
            raise RuntimeError(("Unsupported AIR-L instruction in xa_be_a64: " + opstr))
    elif al_equal(__xar_case_k, 104):
        if al_equal(opstr, "l.hp.get"):
            return xa_be_a64_store_gpr(d0_xloc, 27, st)
        elif al_equal(opstr, "l.hp.set"):
            return xa_be_a64_load_op_gpr(head(args), 27, loc_map, vmap, fr, None, data_map, st)
        elif al_equal(opstr, "l.hl.get"):
            return xa_be_a64_store_gpr(d0_xloc, 26, st)
        elif al_equal(opstr, "l.hl.set"):
            return xa_be_a64_load_op_gpr(head(args), 26, loc_map, vmap, fr, None, data_map, st)
        else:
            raise RuntimeError(("Unsupported AIR-L instruction in xa_be_a64: " + opstr))
    else:
        return xa_be_a64_lower_inst_op_g4(ins, st, opstr, args, dsts, data_map, loc_map, vmap, fr, valtbl, d0_ty, d0_xloc)

# Dispatch group 4 of `xa-be-a64-lower-inst-op-low` covering the `102` through `122` arms, split out to
# respect the function size cap; unmatched keys fall through to `xa-be-a64-lower-inst-op-g5`.
# local
def xa_be_a64_lower_inst_op_g4(ins, st, opstr, args, dsts, data_map, loc_map, vmap, fr, valtbl, d0_ty, d0_xloc):
    __xar_case_k = (al_at(opstr, 2) if (al_len(opstr) > 2) else 0)
    if al_equal(__xar_case_k, 102):
        if al_equal(opstr, "l.fix.word"):
            if al_truthy(xa_be_a64_attr_flag_p(xa_air_inst_attrs(ins), "tag0")):
                return xa_be_a64_move_op_to_xloc(d0_xloc, head(args), loc_map, vmap, fr, None, data_map, st)
            else:
                r_d = (xa_be_a64_op_gpr_id(d0_xloc) if (xa_be_a64_op_gpr_id(d0_xloc) >= 0) else 16)
                __th_1 = st
                __th_2 = xa_be_a64_load_op_gpr(head(args), r_d, loc_map, vmap, fr, None, data_map, __th_1)
                __th_3 = xa_be_a64_emit_bitm(sym("and-bm"), sym("and-r"), r_d, r_d, -8, 17, __th_2)
                return xa_be_a64_store_gpr(d0_xloc, r_d, __th_3)
        elif al_equal(opstr, "l.fp.get"):
            return xa_be_a64_store_gpr(d0_xloc, 29, st)
        elif (al_equal(opstr, "l.fadd") or
            al_equal(opstr, "l.fsub") or
            al_equal(opstr, "l.fmul") or
            al_equal(opstr, "l.fdiv")):
            f32_p = al_equal(str(d0_ty), "f32")
            fop = (sym("fadd-d") if al_equal(opstr, "l.fadd") else (sym("fsub-d") if al_equal(opstr, "l.fsub") else (sym("fmul-d") if al_equal(opstr, "l.fmul") else sym("fdiv-d"))))
            return xa_be_a64_emit_fpr_binop(fop, d0_xloc, nth(0, args), nth(1, args), loc_map, vmap, fr, data_map, st, ("f32" if al_truthy(f32_p) else "f64"), f32_p)
        elif al_equal(opstr, "l.fsqrt"):
            f32_p = al_equal(str(d0_ty), "f32")
            ety = ("f32" if al_truthy(f32_p) else "f64")
            dx = xa_be_a64_op_fpr_id(d0_xloc)
            tx = (dx if (dx >= 0) else 30)
            s0 = xa_be_a64_load_op_fpr_typed(head(args), ety, tx, loc_map, vmap, fr, data_map, st)
            s1 = (
                (
                    lambda __th_1:
                        (
                            lambda __th_2:
                                (
                                    lambda __th_3:
                                        xa_be_a64_emit([sym("fcvt-sd"), tx, tx], __th_3)
                                )(xa_be_a64_emit([sym("fsqrt-d"), tx, tx], __th_2))
                        )(xa_be_a64_emit([sym("fcvt-ds"), tx, tx], __th_1))
                )(s0)
                if al_truthy(f32_p)
                else xa_be_a64_emit([sym("fsqrt-d"), tx, tx], s0)
            )
            return xa_be_a64_store_fpr(d0_xloc, tx, fr, s1)
        elif (al_equal(opstr, "l.ffloor") or al_equal(opstr, "l.fceil") or al_equal(opstr, "l.ftrunc")):
            aop = (sym("frintm-d") if al_equal(opstr, "l.ffloor") else (sym("frintp-d") if al_equal(opstr, "l.fceil") else sym("frintz-d")))
            dx = xa_be_a64_op_fpr_id(d0_xloc)
            tx = (dx if (dx >= 0) else 30)
            s0 = xa_be_a64_load_op_fpr_typed(head(args), "f64", tx, loc_map, vmap, fr, data_map, st)
            s1 = xa_be_a64_emit([aop, tx, tx], s0)
            return xa_be_a64_store_fpr(d0_xloc, tx, fr, s1)
        elif al_equal(opstr, "l.fma"):
            return xa_be_a64_emit_fma(d0_xloc, d0_ty, nth(0, args), nth(1, args), nth(2, args), loc_map, vmap, fr, data_map, st)
        elif al_equal(opstr, "l.fmsub"):
            return xa_be_a64_emit_fma_op(True, d0_xloc, d0_ty, nth(0, args), nth(1, args), nth(2, args), loc_map, vmap, fr, data_map, st)
        elif al_equal(opstr, "l.f16.widen"):
            return xa_be_a64_emit_f16_widen(d0_xloc, head(args), loc_map, vmap, fr, data_map, st)
        elif al_equal(opstr, "l.f16.narrow"):
            return xa_be_a64_emit_f16_narrow(d0_xloc, head(args), loc_map, vmap, fr, data_map, st)
        elif al_equal(opstr, "l.fcmp"):
            return xa_be_a64_emit_fcmp(d0_xloc, args, valtbl, loc_map, vmap, fr, data_map, st)
        elif (al_equal(opstr, "l.fmin") or al_equal(opstr, "l.fmax")):
            return xa_be_a64_emit_fminmax(opstr, d0_xloc, nth(0, args), nth(1, args), loc_map, vmap, fr, data_map, st)
        elif al_equal(opstr, "l.fence"):
            io_ord = xa_air_v_io_fence_ord(args, xa_air_inst_attrs(ins))
            if al_equal(io_ord, "io-acq"):
                return xa_be_a64_emit([sym("dmb-oshld")], st)
            elif al_equal(io_ord, "io-rel"):
                return xa_be_a64_emit([sym("dmb-osh")], st)
            elif al_equal(io_ord, "io-seq"):
                return xa_be_a64_emit([sym("dsb-sy")], st)
            else:
                ord = (
                    lambda h:
                        ("sc" if (h is None) else str(tail(h)))
                )(xa_air_v_get_attr(xa_air_inst_attrs(ins), "ord"))
                if (al_equal(ord, "sc") or al_equal(ord, "acqrel")):
                    return xa_be_a64_emit([sym("dmb-ish")], st)
                else:
                    return st
        else:
            raise RuntimeError(("Unsupported AIR-L instruction in xa_be_a64: " + opstr))
    elif al_equal(__xar_case_k, 122):
        if al_equal(opstr, "l.zext"):
            has_ty = (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")))
            src_op = (nth(1, args) if al_truthy(has_ty) else head(args))
            sty = str(xa_air_v_op_type(src_op, valtbl))
            r_d = (xa_be_a64_op_gpr_id(d0_xloc) if (xa_be_a64_op_gpr_id(d0_xloc) >= 0) else 16)
            st1 = xa_be_a64_load_op_gpr(src_op, r_d, loc_map, vmap, fr, None, data_map, st)
            __th_1 = (xa_be_a64_wrap_reg_width(r_d, sty, None, st1) if (not al_equal(sty, "b1")) else (st1 if al_truthy(xa_air_opt_l_cmp_result_p(src_op, valtbl)) else xa_be_a64_emit([sym("and-bm"), r_d, r_d, 0, 0], st1)))
            __th_2 = xa_be_a64_wrap_reg_width(r_d, str(d0_ty), True, __th_1)
            return xa_be_a64_store_gpr(d0_xloc, r_d, __th_2)
        else:
            raise RuntimeError(("Unsupported AIR-L instruction in xa_be_a64: " + opstr))
    else:
        return xa_be_a64_lower_inst_op_g5(st, opstr, args, dsts, data_map, loc_map, vmap, fr, valtbl, d0_ty, d0_xloc)

# Dispatch group 5 of `xa-be-a64-lower-inst-op-low` covering the `109` through `120` arms, split out to
# respect the function size cap; unmatched keys fall through to `xa-be-a64-lower-inst-op-g6`.
# local
def xa_be_a64_lower_inst_op_g5(st, opstr, args, dsts, data_map, loc_map, vmap, fr, valtbl, d0_ty, d0_xloc):
    __xar_case_k = (al_at(opstr, 2) if (al_len(opstr) > 2) else 0)
    if al_equal(__xar_case_k, 109):
        if al_equal(opstr, "l.mul"):
            return xa_be_a64_emit_alu_gpr(
                sym("mul"),
                sym("mul"),
                d0_xloc,
                nth(0, args),
                nth(1, args),
                str(d0_ty),
                loc_map,
                vmap,
                fr,
                data_map,
                st
            )
        elif al_equal(opstr, "l.mul.ovf"):
            d1_xloc = xa_be_a64_vreg_loc(xa_air_v_dst_name(nth(1, dsts)), loc_map, vmap, fr)
            return tail(xa_be_a64_emit_alu_ovf_core(
                sym("mul-ovf"),
                d0_xloc,
                d1_xloc,
                True,
                nth(0, args),
                nth(1, args),
                loc_map,
                vmap,
                fr,
                data_map,
                st
            ))
        elif al_equal(opstr, "l.mulh"):
            op_a = nth(0, args)
            op_b = nth(1, args)
            dg = xa_be_a64_op_gpr_id(d0_xloc)
            ag = (
                xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_a), loc_map, vmap, fr))
                if al_eq(xa_air_v_op_tag(op_a), sym("var"))
                else -1
            )
            bg = (
                xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_b), loc_map, vmap, fr))
                if al_eq(xa_air_v_op_tag(op_b), sym("var"))
                else -1
            )
            r_d = (dg if (dg >= 0) else 16)
            ra = (ag if (ag >= 0) else 16)
            rb = (bg if (bg >= 0) else 17)
            st1 = (st if (ag >= 0) else xa_be_a64_load_op_gpr(op_a, 16, loc_map, vmap, fr, None, data_map, st))
            st2 = (st1 if (bg >= 0) else xa_be_a64_load_op_gpr(op_b, 17, loc_map, vmap, fr, None, data_map, st1))
            __th_1 = st2
            __th_2 = xa_be_a64_emit([sym("smulh"), r_d, ra, rb], __th_1)
            return xa_be_a64_store_gpr(d0_xloc, r_d, __th_2)
        elif al_equal(opstr, "l.memcpy"):
            op_len = nth(2, args)
            imm_p = (
                al_eq(xa_air_v_op_tag(op_len), sym("imm-i")) and
                (numberp(xa_air_v_op_arg1(op_len)) and al_bool((not f64p(xa_air_v_op_arg1(op_len)))))
            )
            imm_n = (xa_air_v_op_arg1(op_len) if al_truthy(imm_p) else -1)
            if (al_truthy(imm_p) and (imm_n <= 0)):
                return st
            elif (al_truthy(imm_p) and (imm_n <= 64)):
                __th_1 = st
                __th_2 = xa_be_a64_emit_fixed_args_setup(
                    [nth(0, args), nth(1, args)],
                    None,
                    valtbl,
                    loc_map,
                    vmap,
                    fr,
                    data_map,
                    __th_1
                )
                return xa_be_a64_emit_memcpy_unroll(0, imm_n, __th_2)
            else:
                l8_r = xa_be_a64_new_lbl(".Lmcp8_", st)
                l8 = head(l8_r)
                lt_r = xa_be_a64_new_lbl(".Lmcpt_", tail(l8_r))
                lt = head(lt_r)
                ltl_r = xa_be_a64_new_lbl(".Lmcptl_", tail(lt_r))
                ltl = head(ltl_r)
                ldn_r = xa_be_a64_new_lbl(".Lmcdn_", tail(ltl_r))
                ldn = head(ldn_r)
                __th_1 = tail(ldn_r)
                __th_2 = xa_be_a64_emit_fixed_args_setup(args, None, valtbl, loc_map, vmap, fr, data_map, __th_1)
                __th_3 = xa_be_a64_emit([sym("cmp-i"), 2, 0], __th_2)
                __th_4 = xa_be_a64_emit([sym("bcond"), "le", ldn], __th_3)
                __th_5 = xa_be_a64_emit([sym("cmp-i"), 2, 8], __th_4)
                __th_6 = xa_be_a64_emit([sym("bcond"), "lo", lt], __th_5)
                __th_7 = xa_be_a64_emit([sym("lbl"), l8], __th_6)
                __th_8 = xa_be_a64_emit([sym("ldr-x"), 16, 1, 0], __th_7)
                __th_9 = xa_be_a64_emit([sym("str-x"), 16, 0, 0], __th_8)
                __th_10 = xa_be_a64_emit([sym("add-i"), 1, 1, 8], __th_9)
                __th_11 = xa_be_a64_emit([sym("add-i"), 0, 0, 8], __th_10)
                __th_12 = xa_be_a64_emit([sym("sub-i"), 2, 2, 8], __th_11)
                __th_13 = xa_be_a64_emit([sym("cmp-i"), 2, 8], __th_12)
                __th_14 = xa_be_a64_emit([sym("bcond"), "cs", l8], __th_13)
                __th_15 = xa_be_a64_emit([sym("lbl"), lt], __th_14)
                __th_16 = xa_be_a64_emit([sym("cbz"), 2, ldn], __th_15)
                __th_17 = xa_be_a64_emit([sym("lbl"), ltl], __th_16)
                __th_18 = xa_be_a64_emit([sym("ldr-b"), 16, 1, 0], __th_17)
                __th_19 = xa_be_a64_emit([sym("str-b"), 16, 0, 0], __th_18)
                __th_20 = xa_be_a64_emit([sym("add-i"), 1, 1, 1], __th_19)
                __th_21 = xa_be_a64_emit([sym("add-i"), 0, 0, 1], __th_20)
                __th_22 = xa_be_a64_emit([sym("subs-i"), 2, 2, 1], __th_21)
                __th_23 = xa_be_a64_emit([sym("bcond"), "ne", ltl], __th_22)
                return xa_be_a64_emit([sym("lbl"), ldn], __th_23)
        elif al_equal(opstr, "l.memset"):
            l8_r = xa_be_a64_new_lbl(".Lmset8_", st)
            l8 = head(l8_r)
            lt_r = xa_be_a64_new_lbl(".Lmsett_", tail(l8_r))
            lt = head(lt_r)
            ltl_r = xa_be_a64_new_lbl(".Lmsettl_", tail(lt_r))
            ltl = head(ltl_r)
            ldn_r = xa_be_a64_new_lbl(".Lmsdn_", tail(ltl_r))
            ldn = head(ldn_r)
            __th_1 = tail(ldn_r)
            __th_2 = xa_be_a64_emit_fixed_args_setup(args, None, valtbl, loc_map, vmap, fr, data_map, __th_1)
            __th_3 = xa_be_a64_emit([sym("cmp-i"), 2, 0], __th_2)
            __th_4 = xa_be_a64_emit([sym("bcond"), "le", ldn], __th_3)
            __th_5 = xa_be_a64_emit([sym("cmp-i"), 2, 8], __th_4)
            __th_6 = xa_be_a64_emit([sym("bcond"), "lo", lt], __th_5)
            __th_7 = xa_be_a64_emit([sym("and-bm"), 1, 1, 0, 7], __th_6)
            __th_8 = xa_be_a64_emit_imm64(16, 72340172838076673, __th_7)
            __th_9 = xa_be_a64_emit([sym("mul"), 3, 1, 16], __th_8)
            __th_10 = xa_be_a64_emit([sym("lbl"), l8], __th_9)
            __th_11 = xa_be_a64_emit([sym("str-x"), 3, 0, 0], __th_10)
            __th_12 = xa_be_a64_emit([sym("add-i"), 0, 0, 8], __th_11)
            __th_13 = xa_be_a64_emit([sym("sub-i"), 2, 2, 8], __th_12)
            __th_14 = xa_be_a64_emit([sym("cmp-i"), 2, 8], __th_13)
            __th_15 = xa_be_a64_emit([sym("bcond"), "cs", l8], __th_14)
            __th_16 = xa_be_a64_emit([sym("lbl"), lt], __th_15)
            __th_17 = xa_be_a64_emit([sym("cbz"), 2, ldn], __th_16)
            __th_18 = xa_be_a64_emit([sym("lbl"), ltl], __th_17)
            __th_19 = xa_be_a64_emit([sym("str-b"), 1, 0, 0], __th_18)
            __th_20 = xa_be_a64_emit([sym("add-i"), 0, 0, 1], __th_19)
            __th_21 = xa_be_a64_emit([sym("subs-i"), 2, 2, 1], __th_20)
            __th_22 = xa_be_a64_emit([sym("bcond"), "ne", ltl], __th_21)
            return xa_be_a64_emit([sym("lbl"), ldn], __th_22)
        else:
            raise RuntimeError(("Unsupported AIR-L instruction in xa_be_a64: " + opstr))
    elif al_equal(__xar_case_k, 111):
        if al_equal(opstr, "l.or"):
            return xa_be_a64_emit_alu_gpr(
                sym("orr-r"),
                sym("or"),
                d0_xloc,
                nth(0, args),
                nth(1, args),
                str(d0_ty),
                loc_map,
                vmap,
                fr,
                data_map,
                st
            )
        else:
            raise RuntimeError(("Unsupported AIR-L instruction in xa_be_a64: " + opstr))
    elif al_equal(__xar_case_k, 120):
        if al_equal(opstr, "l.xor"):
            return xa_be_a64_emit_alu_gpr(
                sym("eor-r"),
                sym("xor"),
                d0_xloc,
                nth(0, args),
                nth(1, args),
                str(d0_ty),
                loc_map,
                vmap,
                fr,
                data_map,
                st
            )
        elif (al_equal(opstr, "l.xchg") or al_equal(opstr, "l.xadd")):
            has_ty = (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")))
            mty = (str(xa_air_v_op_arg1(head(args))) if al_truthy(has_ty) else str(d0_ty))
            rem = (tail(args) if al_truthy(has_ty) else args)
            return xa_be_a64_emit_atomic(("xadd" if al_equal(opstr, "l.xadd") else "xchg"), mty, dsts, rem, loc_map, vmap, fr, data_map, st)
        else:
            raise RuntimeError(("Unsupported AIR-L instruction in xa_be_a64: " + opstr))
    else:
        return xa_be_a64_lower_inst_op_g6(st, opstr, args, dsts, data_map, loc_map, vmap, fr, d0_ty, d0_xloc)

# Dispatch group 6 of `xa-be-a64-lower-inst-op-low` covering the `99` through `114` arms, split out to
# respect the function size cap; it also holds the original fallback.
# local
def xa_be_a64_lower_inst_op_g6(st, opstr, args, dsts, data_map, loc_map, vmap, fr, d0_ty, d0_xloc):
    __xar_case_k = (al_at(opstr, 2) if (al_len(opstr) > 2) else 0)
    if al_equal(__xar_case_k, 99):
        if al_equal(opstr, "l.clo.self"):
            return st
        elif al_equal(opstr, "l.cvt.i64.f64"):
            dg = xa_be_a64_op_gpr_id(d0_xloc)
            r_d = (dg if (dg >= 0) else 17)
            sx = xa_be_a64_op_fpr_reg(head(args), loc_map, vmap, fr)
            rs = (sx if (sx >= 0) else 30)
            __th_1 = (st if (sx >= 0) else xa_be_a64_load_op_fpr(head(args), 30, loc_map, vmap, fr, data_map, st))
            __th_2 = xa_be_a64_emit([sym("fcvtzs-xd"), r_d, rs], __th_1)
            __th_3 = xa_be_a64_emit([sym("movz"), 16, 32768, 3], __th_2)
            __th_4 = xa_be_a64_emit([sym("adds-i"), 31, r_d, 1], __th_3)
            __th_5 = xa_be_a64_emit([sym("csel"), r_d, 16, r_d, "vs"], __th_4)
            __th_6 = xa_be_a64_emit([sym("fcmp-d"), rs, rs], __th_5)
            __th_7 = xa_be_a64_emit([sym("csel"), r_d, 16, r_d, "vs"], __th_6)
            return xa_be_a64_store_gpr(d0_xloc, r_d, __th_7)
        elif al_equal(opstr, "l.cvt.f64.i64"):
            dx = xa_be_a64_op_fpr_id(d0_xloc)
            tx = (dx if (dx >= 0) else 30)
            ag = xa_be_a64_op_gpr_reg(head(args), loc_map, vmap, fr)
            ra = (ag if (ag >= 0) else 16)
            __th_1 = (
                st
                if (ag >= 0)
                else xa_be_a64_load_op_gpr(head(args), 16, loc_map, vmap, fr, None, data_map, st)
            )
            __th_2 = xa_be_a64_emit([sym("scvtf-dx"), tx, ra], __th_1)
            return xa_be_a64_store_fpr(d0_xloc, tx, fr, __th_2)
        elif al_equal(opstr, "l.cvt.f32.f64"):
            return xa_be_a64_emit_fcvt(sym("fcvt-sd"), "f64", d0_xloc, head(args), loc_map, vmap, fr, data_map, st)
        elif al_equal(opstr, "l.cvt.f64.f32"):
            return xa_be_a64_emit_fcvt(sym("fcvt-ds"), "f32", d0_xloc, head(args), loc_map, vmap, fr, data_map, st)
        elif al_equal(opstr, "l.ctz"):
            a0 = head(args)
            r_d = (xa_be_a64_op_gpr_id(d0_xloc) if (xa_be_a64_op_gpr_id(d0_xloc) >= 0) else 16)
            ag = (
                xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(a0), loc_map, vmap, fr))
                if al_eq(xa_air_v_op_tag(a0), sym("var"))
                else -1
            )
            if (ag >= 0):
                __th_1 = st
                __th_2 = xa_be_a64_emit([sym("rbit"), r_d, ag], __th_1)
                __th_3 = xa_be_a64_emit([sym("clz"), r_d, r_d], __th_2)
                return xa_be_a64_store_gpr(d0_xloc, r_d, __th_3)
            else:
                __th_1 = st
                __th_2 = xa_be_a64_load_op_gpr(a0, r_d, loc_map, vmap, fr, None, data_map, __th_1)
                __th_3 = xa_be_a64_emit([sym("rbit"), r_d, r_d], __th_2)
                __th_4 = xa_be_a64_emit([sym("clz"), r_d, r_d], __th_3)
                return xa_be_a64_store_gpr(d0_xloc, r_d, __th_4)
        elif al_equal(opstr, "l.clz"):
            a0 = head(args)
            r_d = (xa_be_a64_op_gpr_id(d0_xloc) if (xa_be_a64_op_gpr_id(d0_xloc) >= 0) else 16)
            ag = (
                xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(a0), loc_map, vmap, fr))
                if al_eq(xa_air_v_op_tag(a0), sym("var"))
                else -1
            )
            if (ag >= 0):
                __th_1 = st
                __th_2 = xa_be_a64_emit([sym("clz"), r_d, ag], __th_1)
                return xa_be_a64_store_gpr(d0_xloc, r_d, __th_2)
            else:
                __th_1 = st
                __th_2 = xa_be_a64_load_op_gpr(a0, r_d, loc_map, vmap, fr, None, data_map, __th_1)
                __th_3 = xa_be_a64_emit([sym("clz"), r_d, r_d], __th_2)
                return xa_be_a64_store_gpr(d0_xloc, r_d, __th_3)
        elif al_equal(opstr, "l.cycles"):
            r_d = (xa_be_a64_op_gpr_id(d0_xloc) if (xa_be_a64_op_gpr_id(d0_xloc) >= 0) else 16)
            __th_1 = st
            __th_2 = xa_be_a64_emit([sym("mrs-cntvct"), r_d], __th_1)
            return xa_be_a64_store_gpr(d0_xloc, r_d, __th_2)
        elif al_equal(opstr, "l.cpu.has"):
            a0 = (head(args) if pairp(args) else None)
            raw = (
                string_downcase(xa_air_v_op_arg1(a0))
                if ((not (a0 is None)) and stringp(xa_air_v_op_arg1(a0)))
                else ""
            )
            v = (1 if (al_equal(raw, "asimd") or al_equal(raw, "neon") or al_equal(raw, "fp")) else 0)
            return xa_be_a64_store_const_xloc(d0_xloc, [sym("imm-i"), v], None, None, st)
        elif al_equal(opstr, "l.cas"):
            has_ty = (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")))
            mty = (str(xa_air_v_op_arg1(head(args))) if al_truthy(has_ty) else str(d0_ty))
            rem = (tail(args) if al_truthy(has_ty) else args)
            return xa_be_a64_emit_atomic("cas", mty, dsts, rem, loc_map, vmap, fr, data_map, st)
        else:
            raise RuntimeError(("Unsupported AIR-L instruction in xa_be_a64: " + opstr))
    elif al_equal(__xar_case_k, 98):
        if al_equal(opstr, "l.bitcast"):
            has_ty = (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")))
            src_op = (nth(1, args) if al_truthy(has_ty) else head(args))
            dty = str(d0_ty)
            if (al_equal(dty, "f32") and al_eq(xa_air_v_op_tag(src_op), sym("imm-f"))):
                dx = xa_be_a64_op_fpr_id(d0_xloc)
                tx = (dx if (dx >= 0) else 30)
                __th_1 = st
                __th_2 = xa_be_a64_load_op_fpr_typed(src_op, "f32", tx, loc_map, vmap, fr, data_map, __th_1)
                return xa_be_a64_store_fpr(d0_xloc, tx, fr, __th_2)
            elif (al_equal(dty, "f64") and al_truthy(xa_be_a64_f64_imm_to_fpr_p(d0_xloc, src_op))):
                return xa_be_a64_emit_f64_imm_to_fpr(d0_xloc, src_op, st)
            elif al_equal(dty, "i32"):
                s1 = xa_be_a64_move_op_to_xloc(d0_xloc, src_op, loc_map, vmap, fr, None, data_map, st)
                dg = xa_be_a64_op_gpr_id(d0_xloc)
                if (dg >= 0):
                    return xa_be_a64_wrap_reg_width(dg, "i32", True, s1)
                else:
                    __th_1 = s1
                    __th_2 = xa_be_a64_load_gpr(d0_xloc, 16, __th_1)
                    __th_3 = xa_be_a64_wrap_reg_width(16, "i32", True, __th_2)
                    return xa_be_a64_store_gpr(d0_xloc, 16, __th_3)
            else:
                return xa_be_a64_move_op_to_xloc(d0_xloc, src_op, loc_map, vmap, fr, None, data_map, st)
        elif al_equal(opstr, "l.bswap"):
            r_d = (xa_be_a64_op_gpr_id(d0_xloc) if (xa_be_a64_op_gpr_id(d0_xloc) >= 0) else 16)
            dty = str(d0_ty)
            s0 = xa_be_a64_load_op_gpr(head(args), r_d, loc_map, vmap, fr, None, data_map, st)
            s1 = (xa_be_a64_wrap_reg_width(r_d, "i8", True, s0) if al_equal(dty, "i8") else ((
                lambda __th_1:
                    (
                        lambda __th_2:
                            (
                                lambda __th_3:
                                    xa_be_a64_wrap_reg_width(r_d, "i16", True, __th_3)
                            )(xa_be_a64_emit([sym("ubfm"), r_d, r_d, 48, 63], __th_2))
                    )(xa_be_a64_emit([sym("rev"), r_d, r_d], __th_1))
            )(s0) if al_equal(dty, "i16") else ((
                lambda __th_1:
                    (
                        lambda __th_2:
                            xa_be_a64_wrap_reg_width(r_d, "i32", True, __th_2)
                    )(xa_be_a64_emit([sym("rev32"), r_d, r_d], __th_1))
            )(s0) if al_equal(dty, "i32") else xa_be_a64_emit([sym("rev"), r_d, r_d], s0))))
            return xa_be_a64_store_gpr(d0_xloc, r_d, s1)
        else:
            raise RuntimeError(("Unsupported AIR-L instruction in xa_be_a64: " + opstr))
    elif al_equal(__xar_case_k, 114):
        if al_equal(opstr, "l.rotr32"):
            dg = xa_be_a64_op_gpr_id(d0_xloc)
            r_d = (dg if (dg >= 0) else 16)
            wrap_ty = ("i32" if al_equal(str(d0_ty), "i32") else "i64")
            if al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i")):
                __th_1 = st
                __th_2 = xa_be_a64_load_op_gpr(nth(0, args), r_d, loc_map, vmap, fr, None, data_map, __th_1)
                __th_3 = xa_be_a64_emit([sym("ror-i32"), r_d, r_d, (xa_air_v_op_arg1(nth(1, args)) % 32)], __th_2)
                __th_4 = xa_be_a64_wrap_reg_width(r_d, wrap_ty, True, __th_3)
                return xa_be_a64_store_gpr(d0_xloc, r_d, __th_4)
            else:
                ag = (
                    xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(nth(0, args)), loc_map, vmap, fr))
                    if al_eq(xa_air_v_op_tag(nth(0, args)), sym("var"))
                    else -1
                )
                bg = (
                    xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(nth(1, args)), loc_map, vmap, fr))
                    if al_eq(xa_air_v_op_tag(nth(1, args)), sym("var"))
                    else -1
                )
                ra = (ag if (ag >= 0) else 16)
                rb = (bg if (bg >= 0) else 17)
                s0 = (
                    xa_be_a64_load_op_gpr(nth(0, args), ra, loc_map, vmap, fr, None, data_map, st)
                    if (ag < 0)
                    else st
                )
                s1 = (
                    xa_be_a64_load_op_gpr(nth(1, args), rb, loc_map, vmap, fr, None, data_map, s0)
                    if (bg < 0)
                    else s0
                )
                __th_1 = s1
                __th_2 = xa_be_a64_emit([sym("rorv32"), r_d, ra, rb], __th_1)
                __th_3 = xa_be_a64_wrap_reg_width(r_d, wrap_ty, True, __th_2)
                return xa_be_a64_store_gpr(d0_xloc, r_d, __th_3)
        else:
            raise RuntimeError(("Unsupported AIR-L instruction in xa_be_a64: " + opstr))
    else:
        raise RuntimeError(("Unsupported AIR-L instruction in xa_be_a64: " + opstr))

# Return exact shift count `k` in `1..62` when integer `c` equals `2^k`, else `-1`.
def xa_be_a64_imm_pow2_k62(c) -> int:
    if ((not numberp(c)) or f64p(c) or (c < 2)):
        return -1
    elif (c <= 576460752303423488):
        return xa_be_a64_imm_pow2_k(c)
    elif al_equal(c, 1152921504606846976):
        return 60
    elif al_equal(c, 2305843009213693952):
        return 61
    elif al_equal(c, 4611686018427387904):
        return 62
    else:
        return -1

# Materialize optional overflow flag `d-flag` from NZCV condition `cc` and return `(cc . st)`.
# local
def xa_be_a64_mul_ovf_finish(cc, d_flag, mat_flag_p, fg, st):
    if (not al_truthy(mat_flag_p)):
        return cons(cc, st)
    else:
        r_flg = (fg if (fg >= 0) else 16)
        return cons(
            cc,
            (
                lambda __th_1:
                    (
                        lambda __th_2:
                            xa_be_a64_store_gpr(d_flag, r_flg, __th_2)
                    )(xa_be_a64_emit([sym("cset"), r_flg, cc], __th_1))
            )(st)
        )

# Emit zero-flag / constant-zero overflow result for `l.mul.ovf` by `0` or `1` without touching `smulh`/`x11`.
# Returns `("never" . st)` when `mat-flag-p` is nil so fused `br` jumps/falls through directly to the non-overflow block.
# local
def xa_be_a64_mul_ovf_noovf(d_flag, mat_flag_p, fg, st):
    if (not al_truthy(mat_flag_p)):
        return cons("never", st)
    else:
        r_flg = (fg if (fg >= 0) else 16)
        return cons(
            "ne",
            (
                lambda __th_1:
                    (
                        lambda __th_2:
                            xa_be_a64_store_gpr(d_flag, r_flg, __th_2)
                    )(xa_be_a64_emit([sym("movz"), r_flg, 0, 0], __th_1))
            )(st)
        )

# Strength-reduce `l.mul.ovf` by `0`, `1`, `-1` (`negs` + `vs`), or `2^k` (`ubfm` + `cmp-r-asr`), or return nil.
# local
def xa_be_a64_emit_mul_ovf_imm(d_res, d_flag, mat_flag_p, dg, fg, lhs, ag, c, loc_map, vmap, fr, data_map, st):
    if al_equal(c, 0):
        r_res = (dg if (dg >= 0) else 16)
        s1 = xa_be_a64_emit([sym("movz"), r_res, 0, 0], st)
        s2 = (xa_be_a64_store_gpr(d_res, r_res, s1) if (dg < 0) else s1)
        return xa_be_a64_mul_ovf_noovf(d_flag, mat_flag_p, fg, s2)
    elif al_equal(c, 1):
        s1 = (
            st
            if (head(d_res) is None)
            else xa_be_a64_move_op_to_xloc(d_res, lhs, loc_map, vmap, fr, None, data_map, st)
        )
        return xa_be_a64_mul_ovf_noovf(d_flag, mat_flag_p, fg, s1)
    elif al_equal(c, -1):
        ra = (ag if (ag >= 0) else 16)
        r_res = (dg if (dg >= 0) else 16)
        s0 = (st if (ag >= 0) else xa_be_a64_load_op_gpr(lhs, 16, loc_map, vmap, fr, None, data_map, st))
        s1 = xa_be_a64_emit([sym("subs-r"), r_res, 31, ra], s0)
        s2 = (xa_be_a64_store_gpr(d_res, r_res, s1) if (dg < 0) else s1)
        return xa_be_a64_mul_ovf_finish("vs", d_flag, mat_flag_p, fg, s2)
    else:
        k = xa_be_a64_imm_pow2_k62(c)
        if (k <= 0):
            return None
        elif ((ag >= 0) and (dg >= 0) and (not al_num_eq(dg, ag))):
            return xa_be_a64_mul_ovf_finish("ne", d_flag, mat_flag_p, fg, (
                lambda __th_1:
                    (
                        lambda __th_2:
                            xa_be_a64_emit([sym("cmp-r-asr"), ag, dg, k], __th_2)
                    )(xa_be_a64_emit([sym("ubfm"), dg, ag, al_wrap((64 - k)), al_wrap((63 - k))], __th_1))
            )(st))
        else:
            ra = (ag if (ag >= 0) else 17)
            s0 = (st if (ag >= 0) else xa_be_a64_load_op_gpr(lhs, 17, loc_map, vmap, fr, None, data_map, st))
            s1 = (
                lambda __th_1:
                    (
                        lambda __th_2:
                            (
                                lambda __th_3:
                                    xa_be_a64_store_gpr(d_res, 16, __th_3)
                            )(xa_be_a64_emit([sym("cmp-r-asr"), ra, 16, k], __th_2))
                    )(xa_be_a64_emit([sym("ubfm"), 16, ra, al_wrap((64 - k)), al_wrap((63 - k))], __th_1))
            )(s0)
            return xa_be_a64_mul_ovf_finish("ne", d_flag, mat_flag_p, fg, s1)

# Lower `l.mul.ovf` using power-of-2/`±1`/`0` strength reduction and zero-spill `x17`/`x16` scratch when any operand is in a GPR.
def xa_be_a64_emit_mul_ovf_core(d_res, d_flag, mat_flag_p, dg, fg, lhs, rhs, ag, bg, loc_map, vmap, fr, data_map, st):
    r_imm_p = al_eq(xa_air_v_op_tag(rhs), sym("imm-i"))
    imm_res = (
        xa_be_a64_emit_mul_ovf_imm(d_res, d_flag, mat_flag_p, dg, fg, lhs, ag, xa_air_v_op_arg1(rhs), loc_map, vmap, fr, data_map, st)
        if al_truthy(r_imm_p)
        else None
    )
    if (not (imm_res is None)):
        return imm_res
    else:
        r_res = (dg if (dg >= 0) else 17)
        s_core = ((
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                xa_be_a64_emit([sym("cmp-r-asr63"), 16, r_res], __th_3)
                        )(xa_be_a64_emit([sym("mul"), r_res, ag, bg], __th_2))
                )(xa_be_a64_emit([sym("smulh"), 16, ag, bg], __th_1))
        )(st) if ((ag >= 0) and (bg >= 0)) else ((
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (
                                    lambda __th_4:
                                        xa_be_a64_emit([sym("cmp-r-asr63"), 16, r_res], __th_4)
                                )(xa_be_a64_emit([sym("mul"), r_res, ag, 17], __th_3))
                        )(xa_be_a64_emit([sym("smulh"), 16, ag, 17], __th_2))
                )(xa_be_a64_load_op_gpr(rhs, 17, loc_map, vmap, fr, None, data_map, __th_1))
        )(st) if (ag >= 0) else ((
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (
                                    lambda __th_4:
                                        xa_be_a64_emit([sym("cmp-r-asr63"), 16, r_res], __th_4)
                                )(xa_be_a64_emit([sym("mul"), r_res, 17, bg], __th_3))
                        )(xa_be_a64_emit([sym("smulh"), 16, 17, bg], __th_2))
                )(xa_be_a64_load_op_gpr(lhs, 17, loc_map, vmap, fr, None, data_map, __th_1))
        )(st) if (bg >= 0) else ((
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (
                                    lambda __th_4:
                                        (
                                            lambda __th_5:
                                                xa_be_a64_emit([sym("cmp-r-asr63"), 16, dg], __th_5)
                                        )(xa_be_a64_emit([sym("smulh"), 16, 17, 16], __th_4))
                                )(xa_be_a64_emit([sym("mul"), dg, 17, 16], __th_3))
                        )(xa_be_a64_load_op_gpr(rhs, 16, loc_map, vmap, fr, None, data_map, __th_2))
                )(xa_be_a64_load_op_gpr(lhs, 17, loc_map, vmap, fr, None, data_map, __th_1))
        )(st) if (dg >= 0) else (
            lambda t0, tmp0:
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
                                                                        xa_be_a64_emit_load_off(sym("x"), t0, 29, tmp0, 17, __th_7)
                                                                )(xa_be_a64_emit([sym("cmp-r-asr63"), 16, 17], __th_6))
                                                        )(xa_be_a64_emit([sym("mul"), 17, t0, 17], __th_5))
                                                )(xa_be_a64_emit([sym("smulh"), 16, t0, 17], __th_4))
                                        )(xa_be_a64_load_op_gpr(rhs, 17, loc_map, vmap, fr, None, data_map, __th_3))
                                )(xa_be_a64_load_op_gpr(lhs, t0, loc_map, vmap, fr, None, data_map, __th_2))
                        )(xa_be_a64_emit_store_off(sym("x"), t0, 29, tmp0, 17, __th_1))
                )(st)
        )(xa_be_a64_pick_gpr_temp(None), xa_be_a64_fr_tmp0(fr))))))
        s_st = (
            (
                lambda __th_1:
                    (
                        lambda __th_2:
                            xa_be_a64_store_gpr(d_res, 16, __th_2)
                    )(xa_be_a64_emit([sym("mov-rr"), 16, 17], __th_1))
            )(s_core)
            if (dg < 0)
            else s_core
        )
        return xa_be_a64_mul_ovf_finish("ne", d_flag, mat_flag_p, fg, s_st)

