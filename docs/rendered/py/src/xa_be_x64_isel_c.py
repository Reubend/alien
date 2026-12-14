# [Alien pure view (python) | 46 fns, 0 structs | 0 effectful]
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

# Whether an AIR type is a vector wider than 16 bytes (a 256-bit AVX value).
def xa_be_x64_wide_ty_p(ty):
    return al_bool((xa_be_x64_v_bytes(ty) > 16))

# Whether any operand is a 256-bit vector: an `imm-type` payload, or a variable whose declared type is one.
def xa_be_x64_wide_ops_p(ops, valtbl):
    if (not pairp(ops)):
        return None
    elif al_truthy((
        lambda op:
            (
                al_or(
                    (
                        xa_be_x64_wide_ty_p(xa_air_v_op_arg1(op))
                        if al_eq(xa_air_v_op_tag(op), sym("imm-type"))
                        else None
                    ),
                    lambda: (
                        xa_be_x64_wide_ty_p(xa_air_v_op_type(op, valtbl))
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
        return xa_be_x64_wide_ops_p(tail(ops), valtbl)

# Whether any parameter entry has a 256-bit vector type.
def xa_be_x64_wide_params_p(ps):
    if (not pairp(ps)):
        return None
    elif al_truthy(xa_be_x64_wide_ty_p(xa_air_v_param_type(head(ps)))):
        return True
    else:
        return xa_be_x64_wide_params_p(tail(ps))

# Whether any type of a list is a 256-bit vector.
def xa_be_x64_wide_tys_p(ts):
    if (not pairp(ts)):
        return None
    elif al_truthy(xa_be_x64_wide_ty_p(head(ts))):
        return True
    else:
        return xa_be_x64_wide_tys_p(tail(ts))

# Whether any (name type) destination has a 256-bit vector type.
def xa_be_x64_wide_dsts_p(ds):
    if (not pairp(ds)):
        return None
    elif al_truthy(xa_be_x64_wide_ty_p(xa_air_v_dst_type(head(ds)))):
        return True
    else:
        return xa_be_x64_wide_dsts_p(tail(ds))

# Whether an AIR-L instruction op transfers values through the call ABI (arguments in registers or gs:[512..]).
def xa_be_x64_call_op_p(opstr):
    return (
        al_equal(opstr, "call") or
        (
            al_equal(opstr, "call.u") or
            (
                al_equal(opstr, "call.rt") or
                (
                    al_equal(opstr, "call.clo") or
                    (
                        al_equal(opstr, "call.ext") or
                        (al_equal(opstr, "call.ext.raw") or al_equal(opstr, "h.mv.call"))
                    )
                )
            )
        )
    )

# Names the first place where air-fn would pass a 256-bit vector across a function boundary (a parameter, a return
# type, a call argument or result, a tail-call or return operand), or returns nil. The SysV parameter, return and
# overflow-slot lowering moves at most 128 bits per SIMD value, so such code fails closed (256-bit values are
# leaf-local: register-resident inside one function, crossing only block edges).
def xa_be_x64_wide_abi_site(air_fn):
    valtbl = xa_air_fn_valtbl(air_fn)
    blks = xa_air_fn_blocks(air_fn)
    if al_truthy(xa_be_x64_wide_params_p(xa_air_fn_params(air_fn))):
        return "a parameter"
    elif al_truthy(xa_be_x64_wide_tys_p(xa_air_fn_rets(air_fn))):
        return "a return value"
    else:
        return xa_be_x64_wide_abi_blks(blks, 0, xa_air_v_nblks(blks), valtbl)

# Scans blocks b..nb-1 for a call, tail-call or return that would carry a 256-bit vector; returns its description.
def xa_be_x64_wide_abi_blks(blks, b, nb, valtbl):
    if (b >= nb):
        return None
    else:
        blk = xa_air_v_blk_at(blks, b)
        insts = xa_air_blk_insts(blk)
        hit = xa_be_x64_wide_abi_insts(insts, 0, xa_air_v_ninsts(insts), valtbl)
        tm = xa_air_blk_term(blk)
        top = (str(xa_air_term_op(tm)) if (not (tm is None)) else "")
        if (not (hit is None)):
            return hit
        elif ((al_equal(top, "ret") or al_truthy(xa_air_v_tailcall_op_p(top))) and
            al_truthy(xa_be_x64_wide_ops_p(xa_air_term_args(tm), valtbl))):
            return ("a " + (top + " operand"))
        else:
            return xa_be_x64_wide_abi_blks(blks, al_wrap((b + 1)), nb, valtbl)

# Scans instructions i..n-1 for a call whose argument or result is a 256-bit vector; returns its description.
def xa_be_x64_wide_abi_insts(insts, i, n, valtbl):
    if (i >= n):
        return None
    else:
        ins = xa_air_v_inst_at(insts, i)
        opstr = str(xa_air_inst_op(ins))
        if (al_truthy(xa_be_x64_call_op_p(opstr)) and
            (al_truthy(xa_be_x64_wide_dsts_p(xa_air_inst_dsts(ins))) or
                al_truthy(xa_be_x64_wide_ops_p(xa_air_inst_args(ins), valtbl)))):
            return ("a " + (opstr + " argument or result"))
        else:
            return xa_be_x64_wide_abi_insts(insts, al_wrap((i + 1)), n, valtbl)

# Check whether an `l.cas` AIR-L instruction operates on a full 64-bit word (not sub-64-bit).
def xa_be_x64_cas64_p(ins):
    args = xa_air_inst_args(ins)
    dsts = xa_air_inst_dsts(ins)
    has_ty = (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")))
    mty = (str(xa_air_v_op_arg1(head(args))) if al_truthy(has_ty) else (str(xa_air_v_dst_type(head(dsts))) if pairp(dsts) else "i64"))
    return al_bool((not (al_equal(mty, "b1") or
        al_equal(mty, "i8") or
        al_equal(mty, "i16") or
        al_equal(mty, "i32") or
        al_equal(mty, "f32"))))

# Emit a 64-bit `lock cmpxchg` and store the previous value to `d0-xloc`, leaving ZF=1 on success.
# Uses direct `[base+off]` addressing and avoids `tmp0` temp-save spills when `base`/`new` are in non-RAX GPRs.
def xa_be_x64_emit_cas64_core(d0_xloc, op_base, op_off, op_old, op_new, loc_map, vmap, fr, data_map, st):
    bg = (
        xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_base), loc_map, vmap, fr))
        if al_eq(xa_air_v_op_tag(op_base), sym("var"))
        else -1
    )
    off_imm = (
        xa_air_v_op_arg1(op_off)
        if (al_eq(xa_air_v_op_tag(op_off), sym("imm-i")) and
            al_truthy(xa_be_x64_i32_fits(xa_air_v_op_arg1(op_off))))
        else None
    )
    ng = (
        xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_new), loc_map, vmap, fr))
        if al_eq(xa_air_v_op_tag(op_new), sym("var"))
        else -1
    )
    direct_base_p = (
        al_bool((bg >= 0)) and
        (
            al_bool((not al_num_eq(bg, 0))) and
            (
                al_bool((not al_num_eq(bg, 4))) and
                (
                    al_bool((not al_num_eq(bg, 5))) and
                    (
                        al_bool((not al_num_eq(bg, 11))) and
                        (
                            al_bool((not al_num_eq(bg, 12))) and
                            (al_bool((not al_num_eq(bg, 13))) and al_bool((not (off_imm is None))))
                        )
                    )
                )
            )
        )
    )
    direct_new_p = (al_bool((ng >= 0)) and (al_bool((not al_num_eq(ng, 0))) and al_bool((not al_num_eq(ng, 11)))))
    if (al_truthy(direct_base_p) and al_truthy(direct_new_p)):
        __th_1 = st
        __th_2 = xa_be_x64_load_op_gpr(op_old, 0, loc_map, vmap, fr, None, data_map, __th_1)
        __th_3 = xa_be_x64_emit([74, bg, off_imm, ng], __th_2)
        return xa_be_x64_store_gpr(d0_xloc, 0, __th_3)
    elif al_truthy(direct_base_p):
        __th_1 = st
        __th_2 = xa_be_x64_load_op_gpr(op_new, 11, loc_map, vmap, fr, None, data_map, __th_1)
        __th_3 = xa_be_x64_load_op_gpr(op_old, 0, loc_map, vmap, fr, None, data_map, __th_2)
        __th_4 = xa_be_x64_emit([74, bg, off_imm, 11], __th_3)
        return xa_be_x64_store_gpr(d0_xloc, 0, __th_4)
    elif al_truthy(direct_new_p):
        __th_1 = st
        __th_2 = xa_be_x64_emit_addr_add(11, op_base, op_off, loc_map, vmap, fr, data_map, __th_1)
        __th_3 = xa_be_x64_load_op_gpr(op_old, 0, loc_map, vmap, fr, None, data_map, __th_2)
        __th_4 = xa_be_x64_emit([74, 11, 0, ng], __th_3)
        return xa_be_x64_store_gpr(d0_xloc, 0, __th_4)
    else:
        og = (
            xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_old), loc_map, vmap, fr))
            if al_eq(xa_air_v_op_tag(op_old), sym("var"))
            else -1
        )
        t0 = xa_be_x64_pick_gpr_temp(([0, og] if (og >= 0) else [0]))
        tmp0 = xa_be_x64_fr_tmp0(fr)
        __th_1 = st
        __th_2 = xa_be_x64_emit([3, 5, tmp0, t0], __th_1)
        __th_3 = xa_be_x64_emit_addr_add(11, op_base, op_off, loc_map, vmap, fr, data_map, __th_2)
        __th_4 = xa_be_x64_load_op_gpr(op_new, t0, loc_map, vmap, fr, None, data_map, __th_3)
        __th_5 = xa_be_x64_load_op_gpr(op_old, 0, loc_map, vmap, fr, None, data_map, __th_4)
        __th_6 = xa_be_x64_emit([74, 11, 0, t0], __th_5)
        __th_7 = xa_be_x64_emit([2, t0, 5, tmp0], __th_6)
        return xa_be_x64_store_gpr(d0_xloc, 0, __th_7)

# Lower a single instruction for callers that do not already have its decoded opcode.
def xa_be_x64_lower_inst(ins, ipos, air_fn, ctx, st):
    op0 = xa_air_inst_op(ins)
    opstr = (op0 if stringp(op0) else str(op0))
    n = al_len(opstr)
    c0 = (al_at(opstr, 0) if (n > 0) else 0)
    c2 = (al_at(opstr, 2) if (n > 2) else 0)
    return xa_be_x64_lower_inst_op(ins, ipos, air_fn, ctx, st, opstr, c0, c2)

# Dispatch on the first opcode byte without re-reading the AIR instruction in the block hot loop.
def xa_be_x64_lower_inst_op(ins, ipos, air_fn, ctx: list[Any], st, opstr, c0, c2):
    args = xa_air_inst_args(ins)
    dsts = xa_air_inst_dsts(ins)
    data_map = ctx[1]
    loc_map = ctx[2]
    vmap = ctx[3]
    fr = ctx[4]
    valtbl = xa_air_fn_valtbl(air_fn)
    has_d0 = pairp(dsts)
    d0 = (head(dsts) if al_truthy(has_d0) else None)
    d0_ty = (xa_air_v_dst_type(d0) if al_truthy(has_d0) else "val")
    d0_xloc = (xa_be_x64_vreg_loc(xa_air_v_dst_name(d0), loc_map, vmap, fr) if al_truthy(has_d0) else None)
    if al_num_eq(c0, 99):
        return xa_be_x64_lower_inst_op_c(
            ins,
            ipos,
            air_fn,
            ctx,
            st,
            opstr,
            c0,
            c2,
            args,
            dsts,
            data_map,
            loc_map,
            vmap,
            fr,
            valtbl,
            has_d0,
            d0,
            d0_ty,
            d0_xloc
        )
    elif al_num_eq(c0, 104):
        return xa_be_x64_lower_inst_op_h(ins, ipos, air_fn, ctx, st, opstr, c0, c2, args, dsts, data_map, loc_map, vmap, fr, valtbl, has_d0, d0, d0_ty, d0_xloc)
    elif al_num_eq(c0, 118):
        return xa_be_x64_lower_inst_op_v(ins, ipos, air_fn, ctx, st, opstr, c0, c2, args, dsts, data_map, loc_map, vmap, fr, valtbl, has_d0, d0, d0_ty, d0_xloc)
    elif al_num_eq(c0, 108):
        __xar_case_k = c2
        if al_equal(__xar_case_k, 108):
            return xa_be_x64_lower_inst_op_ll(ins, ipos, air_fn, ctx, st, opstr, c0, c2, args, dsts, data_map, loc_map, vmap, fr, valtbl, has_d0, d0, d0_ty, d0_xloc)
        elif al_equal(__xar_case_k, 97):
            return xa_be_x64_lower_inst_op_la(ins, ipos, air_fn, ctx, st, opstr, c0, c2, args, dsts, data_map, loc_map, vmap, fr, valtbl, has_d0, d0, d0_ty, d0_xloc)
        elif al_equal(__xar_case_k, 115):
            return xa_be_x64_lower_inst_op_ls(ins, ipos, air_fn, ctx, st, opstr, c0, c2, args, dsts, data_map, loc_map, vmap, fr, valtbl, has_d0, d0, d0_ty, d0_xloc)
        elif al_equal(__xar_case_k, 118):
            if (al_equal(opstr, "l.val.bits") or al_equal(opstr, "l.val.from.i64")):
                return xa_be_x64_move_op_to_xloc(d0_xloc, head(args), loc_map, vmap, fr, None, data_map, st)
            else:
                raise RuntimeError(("Unsupported AIR-L instruction in xa_be_x64: " + opstr))
        elif al_equal(__xar_case_k, 116):
            return xa_be_x64_lower_inst_op_lt(ins, ipos, air_fn, ctx, st, opstr, c0, c2, args, dsts, data_map, loc_map, vmap, fr, valtbl, has_d0, d0, d0_ty, d0_xloc)
        elif al_equal(__xar_case_k, 101):
            if al_equal(opstr, "l.eq"):
                return xa_be_x64_emit_cmp_b1("e", d0_xloc, nth(0, args), nth(1, args), loc_map, vmap, fr, data_map, st)
            else:
                raise RuntimeError(("Unsupported AIR-L instruction in xa_be_x64: " + opstr))
        elif al_equal(__xar_case_k, 110):
            return xa_be_x64_lower_inst_op_ln(ins, ipos, air_fn, ctx, st, opstr, c0, c2, args, dsts, data_map, loc_map, vmap, fr, valtbl, has_d0, d0, d0_ty, d0_xloc)
        elif al_equal(__xar_case_k, 112):
            return xa_be_x64_lower_inst_op_lp(ins, ipos, air_fn, ctx, st, opstr, c0, c2, args, dsts, data_map, loc_map, vmap, fr, valtbl, has_d0, d0, d0_ty, d0_xloc)
        elif al_equal(__xar_case_k, 103):
            if al_equal(opstr, "l.gt"):
                return xa_be_x64_emit_cmp_b1("g", d0_xloc, nth(0, args), nth(1, args), loc_map, vmap, fr, data_map, st)
            elif al_equal(opstr, "l.ge"):
                return xa_be_x64_emit_cmp_b1("ge", d0_xloc, nth(0, args), nth(1, args), loc_map, vmap, fr, data_map, st)
            else:
                raise RuntimeError(("Unsupported AIR-L instruction in xa_be_x64: " + opstr))
        elif al_equal(__xar_case_k, 117):
            return xa_be_x64_lower_inst_op_lu(ins, ipos, air_fn, ctx, st, opstr, c0, c2, args, dsts, data_map, loc_map, vmap, fr, valtbl, has_d0, d0, d0_ty, d0_xloc)
        elif al_equal(__xar_case_k, 122):
            return xa_be_x64_lower_inst_op_lz(ins, ipos, air_fn, ctx, st, opstr, c0, c2, args, dsts, data_map, loc_map, vmap, fr, valtbl, has_d0, d0, d0_ty, d0_xloc)
        elif al_equal(__xar_case_k, 111):
            if al_equal(opstr, "l.or"):
                return xa_be_x64_emit_alu_gpr(
                    25,
                    32,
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
                raise RuntimeError(("Unsupported AIR-L instruction in xa_be_x64: " + opstr))
        elif al_equal(__xar_case_k, 120):
            return xa_be_x64_lower_inst_op_lx(ins, ipos, air_fn, ctx, st, opstr, c0, c2, args, dsts, data_map, loc_map, vmap, fr, valtbl, has_d0, d0, d0_ty, d0_xloc)
        elif al_equal(__xar_case_k, 109):
            return xa_be_x64_lower_inst_op_lm(ins, ipos, air_fn, ctx, st, opstr, c0, c2, args, dsts, data_map, loc_map, vmap, fr, valtbl, has_d0, d0, d0_ty, d0_xloc)
        elif al_equal(__xar_case_k, 102):
            return xa_be_x64_lower_inst_op_lf(ins, ipos, air_fn, ctx, st, opstr, c0, c2, args, dsts, data_map, loc_map, vmap, fr, valtbl, has_d0, d0, d0_ty, d0_xloc)
        elif al_equal(__xar_case_k, 99):
            return xa_be_x64_lower_inst_op_lc(ins, ipos, air_fn, ctx, st, opstr, c0, c2, args, dsts, data_map, loc_map, vmap, fr, valtbl, has_d0, d0, d0_ty, d0_xloc)
        elif al_equal(__xar_case_k, 104):
            if al_equal(opstr, "l.hp.get"):
                return xa_be_x64_store_gpr(d0_xloc, 12, st)
            elif al_equal(opstr, "l.hp.set"):
                return xa_be_x64_load_op_gpr(head(args), 12, loc_map, vmap, fr, None, data_map, st)
            elif al_equal(opstr, "l.hl.get"):
                return xa_be_x64_store_gpr(d0_xloc, 13, st)
            elif al_equal(opstr, "l.hl.set"):
                return xa_be_x64_load_op_gpr(head(args), 13, loc_map, vmap, fr, None, data_map, st)
            else:
                raise RuntimeError(("Unsupported AIR-L instruction in xa_be_x64: " + opstr))
        elif al_equal(__xar_case_k, 105):
            if al_equal(opstr, "l.i64.to.ptr"):
                return xa_be_x64_move_op_to_xloc(d0_xloc, head(args), loc_map, vmap, fr, None, data_map, st)
            elif al_equal(opstr, "l.icache.flush"):
                return st
            elif al_equal(opstr, "l.isa"):
                return xa_be_x64_lower_isa(ins, dsts, args, loc_map, vmap, fr, data_map, st)
            else:
                raise RuntimeError(("Unsupported AIR-L instruction in xa_be_x64: " + opstr))
        elif al_equal(__xar_case_k, 98):
            return xa_be_x64_lower_inst_op_lb(ins, ipos, air_fn, ctx, st, opstr, c0, c2, args, dsts, data_map, loc_map, vmap, fr, valtbl, has_d0, d0, d0_ty, d0_xloc)
        elif al_equal(__xar_case_k, 114):
            return xa_be_x64_lower_inst_op_lr(ins, ipos, air_fn, ctx, st, opstr, c0, c2, args, dsts, data_map, loc_map, vmap, fr, valtbl, has_d0, d0, d0_ty, d0_xloc)
        else:
            raise RuntimeError(("Unsupported AIR-L instruction in xa_be_x64: " + opstr))
    else:
        raise RuntimeError(("Unsupported AIR-L instruction in xa_be_x64: " + opstr))

# Map a symbolic Linux x86-64 syscall name (read, mmap, statx, close_range, etc.) to its ABI syscall number.
def xa_be_x64_sys_num(sname):
    if al_equal(sname, "read"):
        return 0
    elif al_equal(sname, "write"):
        return 1
    elif al_equal(sname, "open"):
        return 2
    elif al_equal(sname, "close"):
        return 3
    elif al_equal(sname, "stat"):
        return 4
    elif al_equal(sname, "fstat"):
        return 5
    elif al_equal(sname, "lstat"):
        return 6
    elif al_equal(sname, "poll"):
        return 7
    elif al_equal(sname, "lseek"):
        return 8
    elif al_equal(sname, "mmap"):
        return 9
    elif al_equal(sname, "mprotect"):
        return 10
    elif al_equal(sname, "munmap"):
        return 11
    elif al_equal(sname, "madvise"):
        return 28
    elif al_equal(sname, "mlock"):
        return 149
    elif al_equal(sname, "brk"):
        return 12
    elif al_equal(sname, "rt_sigaction"):
        return 13
    elif al_equal(sname, "ioctl"):
        return 16
    elif al_equal(sname, "pread64"):
        return 17
    elif al_equal(sname, "pwrite64"):
        return 18
    elif al_equal(sname, "pipe"):
        return 22
    elif al_equal(sname, "sched_yield"):
        return 24
    elif al_equal(sname, "dup"):
        return 32
    elif al_equal(sname, "dup2"):
        return 33
    elif al_equal(sname, "nanosleep"):
        return 35
    elif al_equal(sname, "getpid"):
        return 39
    elif al_equal(sname, "socket"):
        return 41
    elif al_equal(sname, "connect"):
        return 42
    elif al_equal(sname, "accept"):
        return 43
    elif al_equal(sname, "sendto"):
        return 44
    elif al_equal(sname, "recvfrom"):
        return 45
    elif al_equal(sname, "shutdown"):
        return 48
    elif al_equal(sname, "bind"):
        return 49
    elif al_equal(sname, "listen"):
        return 50
    elif al_equal(sname, "setsockopt"):
        return 54
    elif al_equal(sname, "getsockopt"):
        return 55
    elif al_equal(sname, "clone"):
        return 56
    elif al_equal(sname, "fork"):
        return 57
    elif al_equal(sname, "execve"):
        return 59
    elif al_equal(sname, "exit"):
        return 60
    elif al_equal(sname, "wait4"):
        return 61
    elif al_equal(sname, "kill"):
        return 62
    elif al_equal(sname, "fcntl"):
        return 72
    elif al_equal(sname, "flock"):
        return 73
    elif al_equal(sname, "fsync"):
        return 74
    elif al_equal(sname, "fdatasync"):
        return 75
    elif al_equal(sname, "io_uring_setup"):
        return 425
    elif al_equal(sname, "io_uring_enter"):
        return 426
    elif al_equal(sname, "ftruncate"):
        return 77
    elif al_equal(sname, "fallocate"):
        return 285
    elif al_equal(sname, "getcwd"):
        return 79
    elif al_equal(sname, "chdir"):
        return 80
    elif al_equal(sname, "rename"):
        return 82
    elif al_equal(sname, "mkdir"):
        return 83
    elif al_equal(sname, "rmdir"):
        return 84
    elif al_equal(sname, "unlink"):
        return 87
    elif al_equal(sname, "readlink"):
        return 89
    elif al_equal(sname, "chmod"):
        return 90
    elif al_equal(sname, "fchmod"):
        return 91
    elif al_equal(sname, "umask"):
        return 95
    elif al_equal(sname, "getrlimit"):
        return 97
    elif al_equal(sname, "getuid"):
        return 102
    elif al_equal(sname, "getgid"):
        return 104
    elif al_equal(sname, "geteuid"):
        return 107
    elif al_equal(sname, "getegid"):
        return 108
    elif al_equal(sname, "setpgid"):
        return 109
    elif al_equal(sname, "waitid"):
        return 247
    elif al_equal(sname, "getppid"):
        return 110
    elif al_equal(sname, "prctl"):
        return 157
    elif al_equal(sname, "arch_prctl"):
        return 158
    elif al_equal(sname, "gettid"):
        return 186
    elif al_equal(sname, "futex"):
        return 202
    elif al_equal(sname, "getdents64"):
        return 217
    elif al_equal(sname, "clock_gettime"):
        return 228
    elif al_equal(sname, "exit_group"):
        return 231
    elif al_equal(sname, "openat"):
        return 257
    elif al_equal(sname, "mkdirat"):
        return 258
    elif al_equal(sname, "newfstatat"):
        return 262
    elif al_equal(sname, "unlinkat"):
        return 263
    elif al_equal(sname, "renameat"):
        return 264
    elif al_equal(sname, "readlinkat"):
        return 267
    elif al_equal(sname, "fchmodat"):
        return 268
    elif al_equal(sname, "ppoll"):
        return 271
    elif al_equal(sname, "accept4"):
        return 288
    elif al_equal(sname, "dup3"):
        return 292
    elif al_equal(sname, "pipe2"):
        return 293
    elif al_equal(sname, "prlimit64"):
        return 302
    elif al_equal(sname, "renameat2"):
        return 316
    elif al_equal(sname, "seccomp"):
        return 317
    elif al_equal(sname, "getrandom"):
        return 318
    elif al_equal(sname, "statx"):
        return 332
    elif al_equal(sname, "close_range"):
        return 436
    else:
        return None

# `l.r*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap.
def xa_be_x64_lower_inst_op_lr(ins, ipos, air_fn, ctx, st, opstr, c0, c2, args, dsts, data_map, loc_map, vmap, fr, valtbl, has_d0, d0, d0_ty, d0_xloc):
    if al_equal(opstr, "l.rotr32"):
        dg = xa_be_x64_op_gpr_id(d0_xloc)
        r_d = (dg if ((dg >= 0) and (not al_num_eq(dg, 1))) else 11)
        dty = str(d0_ty)
        wrap_ty = ("i32" if al_equal(dty, "i32") else "i64")
        if al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i")):
            ri = (dg if (dg >= 0) else 11)
            __th_1 = st
            __th_2 = xa_be_x64_load_op_gpr(nth(0, args), ri, loc_map, vmap, fr, None, data_map, __th_1)
            __th_3 = xa_be_x64_emit([137, ri, (xa_air_v_op_arg1(nth(1, args)) % 32)], __th_2)
            __th_4 = xa_be_x64_wrap_reg_width(ri, wrap_ty, True, __th_3)
            return xa_be_x64_store_gpr(d0_xloc, ri, __th_4)
        else:
            a_xloc = (
                xa_be_x64_vreg_loc(xa_air_v_op_arg1(nth(0, args)), loc_map, vmap, fr)
                if al_eq(xa_air_v_op_tag(nth(0, args)), sym("var"))
                else None
            )
            b_xloc = (
                xa_be_x64_vreg_loc(xa_air_v_op_arg1(nth(1, args)), loc_map, vmap, fr)
                if al_eq(xa_air_v_op_tag(nth(1, args)), sym("var"))
                else None
            )
            ag = (-1 if (a_xloc is None) else xa_be_x64_op_gpr_id(a_xloc))
            bg = (-1 if (b_xloc is None) else xa_be_x64_op_gpr_id(b_xloc))
            f0 = ([r_d, 1, bg] if (bg >= 0) else [r_d, 1])
            forb = (cons(ag, f0) if (ag >= 0) else f0)
            t0 = xa_be_x64_pick_gpr_temp(forb)
            tmp0 = xa_be_x64_fr_tmp0(fr)
            tmp1 = xa_be_x64_fr_tmp1(fr)
            need_save_rcx = al_bool((not al_num_eq(dg, 1)))
            s0 = xa_be_x64_emit([3, 5, tmp0, t0], st)
            s1 = (xa_be_x64_emit([3, 5, tmp1, 1], s0) if al_truthy(need_save_rcx) else s0)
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
                                                                                                    (
                                                                                                        lambda __th_12:
                                                                                                            (
                                                                                                                lambda __th_13:
                                                                                                                    xa_be_x64_wrap_reg_width(r_d, wrap_ty, True, __th_13)
                                                                                                            )(xa_be_x64_emit([25, r_d, t0], __th_12))
                                                                                                    )(xa_be_x64_emit([56, t0, t0], __th_11))
                                                                                            )(xa_be_x64_emit([57, t0], __th_10))
                                                                                    )(xa_be_x64_emit([31, 1, 31], __th_9))
                                                                            )(xa_be_x64_emit([11, 1, 32], __th_8))
                                                                    )(xa_be_x64_emit([61, 1], __th_7))
                                                            )(xa_be_x64_emit([58, r_d], __th_6))
                                                    )(xa_be_x64_emit([1, r_d, t0], __th_5))
                                            )(xa_be_x64_emit([31, 1, 31], __th_4))
                                    )(xa_be_x64_load_op_gpr(nth(1, args), 1, loc_map, vmap, fr, None, data_map, __th_3))
                            )(xa_be_x64_emit([56, t0, t0], __th_2))
                    )(xa_be_x64_load_op_gpr(nth(0, args), t0, loc_map, vmap, fr, None, data_map, __th_1))
            )(s1)
            s3 = (xa_be_x64_emit([2, 1, 5, tmp1], s2) if al_truthy(need_save_rcx) else s2)
            __th_1 = s3
            __th_2 = xa_be_x64_emit([2, t0, 5, tmp0], __th_1)
            return xa_be_x64_store_gpr(d0_xloc, r_d, __th_2)
    else:
        raise RuntimeError(("Unsupported AIR-L instruction in xa_be_x64: " + opstr))

# `l.b*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap.
def xa_be_x64_lower_inst_op_lb(ins, ipos, air_fn, ctx, st, opstr, c0, c2, args, dsts, data_map, loc_map, vmap, fr, valtbl, has_d0, d0, d0_ty, d0_xloc):
    if al_equal(opstr, "l.bitcast"):
        has_ty = (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")))
        src_op = (nth(1, args) if al_truthy(has_ty) else head(args))
        dty = str(d0_ty)
        if (al_equal(dty, "f64") and
            (xa_be_x64_op_xmm_id(d0_xloc) >= 0) and
            (al_eq(xa_air_v_op_tag(src_op), sym("imm-i")) or al_eq(xa_air_v_op_tag(src_op), sym("imm-f")))):
            a1 = xa_air_v_op_arg1(src_op)
            bits = (xa_be_a64_imm_f_bits(a1) if al_eq(xa_air_v_op_tag(src_op), sym("imm-f")) else a1)
            return xa_be_x64_emit_f64_bits_xmm(bits, xa_be_x64_op_xmm_id(d0_xloc), st)
        elif (al_equal(dty, "f32") and al_eq(xa_air_v_op_tag(src_op), sym("imm-f"))):
            dx = xa_be_x64_op_xmm_id(d0_xloc)
            tx = (dx if (dx >= 0) else xa_be_x64_pick_xmm_temp(fr, None))
            tmp0 = xa_be_x64_fr_tmp0(fr)
            s0 = (xa_be_x64_emit_xmm_tmp_save(fr, 5, tmp0, tx, st) if (dx < 0) else st)
            s1 = (
                lambda __th_1:
                    (
                        lambda __th_2:
                            xa_be_x64_store_xmm(d0_xloc, tx, fr, __th_2)
                    )(xa_be_x64_load_op_xmm_typed(src_op, "f32", tx, loc_map, vmap, fr, data_map, __th_1))
            )(s0)
            if (dx < 0):
                return xa_be_x64_emit_xmm_tmp_rest(fr, tx, 5, tmp0, s1)
            else:
                return s1
        elif al_equal(dty, "i32"):
            s1 = xa_be_x64_move_op_to_xloc(d0_xloc, src_op, loc_map, vmap, fr, None, data_map, st)
            dg = xa_be_x64_op_gpr_id(d0_xloc)
            if (dg >= 0):
                return xa_be_x64_wrap_reg_width(dg, "i32", True, s1)
            else:
                __th_1 = s1
                __th_2 = xa_be_x64_load_gpr(d0_xloc, 11, __th_1)
                __th_3 = xa_be_x64_wrap_reg_width(11, "i32", True, __th_2)
                return xa_be_x64_store_gpr(d0_xloc, 11, __th_3)
        else:
            return xa_be_x64_move_op_to_xloc(d0_xloc, src_op, loc_map, vmap, fr, None, data_map, st)
    elif al_equal(opstr, "l.bswap"):
        r_d = (xa_be_x64_op_gpr_id(d0_xloc) if (xa_be_x64_op_gpr_id(d0_xloc) >= 0) else 11)
        dty = str(d0_ty)
        if al_equal(dty, "i8"):
            __th_1 = st
            __th_2 = xa_be_x64_load_op_gpr(head(args), r_d, loc_map, vmap, fr, None, data_map, __th_1)
            __th_3 = xa_be_x64_wrap_reg_width(r_d, "i8", True, __th_2)
            return xa_be_x64_store_gpr(d0_xloc, r_d, __th_3)
        elif al_equal(dty, "i16"):
            __th_1 = st
            __th_2 = xa_be_x64_load_op_gpr(head(args), r_d, loc_map, vmap, fr, None, data_map, __th_1)
            __th_3 = xa_be_x64_emit([138, r_d], __th_2)
            __th_4 = xa_be_x64_emit([35, r_d, 16], __th_3)
            __th_5 = xa_be_x64_wrap_reg_width(r_d, "i16", True, __th_4)
            return xa_be_x64_store_gpr(d0_xloc, r_d, __th_5)
        elif al_equal(dty, "i32"):
            __th_1 = st
            __th_2 = xa_be_x64_load_op_gpr(head(args), r_d, loc_map, vmap, fr, None, data_map, __th_1)
            __th_3 = xa_be_x64_emit([138, r_d], __th_2)
            __th_4 = xa_be_x64_wrap_reg_width(r_d, "i32", True, __th_3)
            return xa_be_x64_store_gpr(d0_xloc, r_d, __th_4)
        else:
            __th_1 = st
            __th_2 = xa_be_x64_load_op_gpr(head(args), r_d, loc_map, vmap, fr, None, data_map, __th_1)
            __th_3 = xa_be_x64_emit([207, r_d], __th_2)
            return xa_be_x64_store_gpr(d0_xloc, r_d, __th_3)
    else:
        raise RuntimeError(("Unsupported AIR-L instruction in xa_be_x64: " + opstr))

# `l.c*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap.
def xa_be_x64_lower_inst_op_lc(ins, ipos, air_fn, ctx, st, opstr, c0, c2, args, dsts, data_map, loc_map, vmap, fr, valtbl, has_d0, d0, d0_ty, d0_xloc):
    if al_equal(opstr, "l.clo.self"):
        return st
    elif al_equal(opstr, "l.ctz"):
        r_d = (xa_be_x64_op_gpr_id(d0_xloc) if (xa_be_x64_op_gpr_id(d0_xloc) >= 0) else 11)
        op_a = head(args)
        ag = (
            xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_a), loc_map, vmap, fr))
            if al_eq(xa_air_v_op_tag(op_a), sym("var"))
            else -1
        )
        src_r = (ag if (ag >= 0) else 11)
        lzero_r = xa_be_x64_new_lbl(".Lctz0_", st)
        lzero = head(lzero_r)
        ldn_r = xa_be_x64_new_lbl(".Lctzd_", tail(lzero_r))
        ldn = head(ldn_r)
        st0 = (
            tail(ldn_r)
            if al_num_eq(src_r, ag)
            else xa_be_x64_load_op_gpr(op_a, 11, loc_map, vmap, fr, None, data_map, tail(ldn_r))
        )
        if al_truthy(xa_be_x64_nz_ctz_p(ctx, d0)):
            __th_1 = (st0 if al_num_eq(r_d, src_r) else xa_be_x64_emit([163, r_d, r_d], st0))
            __th_2 = xa_be_x64_emit([189, r_d, src_r], __th_1)
            return xa_be_x64_store_gpr(d0_xloc, r_d, __th_2)
        elif ((not al_num_eq(r_d, 11)) and (not al_num_eq(src_r, 11))):
            __th_1 = st0
            __th_2 = xa_be_x64_emit([4, 11, 64], __th_1)
            __th_3 = xa_be_x64_emit([78, r_d, src_r], __th_2)
            __th_4 = xa_be_x64_emit([76, "e", r_d, 11], __th_3)
            return xa_be_x64_store_gpr(d0_xloc, r_d, __th_4)
        elif (not al_num_eq(r_d, 11)):
            __th_1 = st0
            __th_2 = xa_be_x64_emit([4, r_d, 64], __th_1)
            __th_3 = xa_be_x64_emit([78, 11, 11], __th_2)
            __th_4 = xa_be_x64_emit([76, "ne", r_d, 11], __th_3)
            return xa_be_x64_store_gpr(d0_xloc, r_d, __th_4)
        else:
            __th_1 = st0
            __th_2 = xa_be_x64_emit([28, src_r, src_r], __th_1)
            __th_3 = xa_be_x64_emit([5, "e", lzero], __th_2)
            __th_4 = xa_be_x64_emit([78, r_d, src_r], __th_3)
            __th_5 = xa_be_x64_emit([7, ldn], __th_4)
            __th_6 = xa_be_x64_emit([0, lzero], __th_5)
            __th_7 = xa_be_x64_emit([4, r_d, 64], __th_6)
            __th_8 = xa_be_x64_emit([0, ldn], __th_7)
            return xa_be_x64_store_gpr(d0_xloc, r_d, __th_8)
    elif al_equal(opstr, "l.clz"):
        return xa_be_x64_emit_clz_clean(d0_xloc, head(args), loc_map, vmap, fr, data_map, st)
    elif al_equal(opstr, "l.cvt.i64.f64"):
        dx = xa_be_x64_op_gpr_id(d0_xloc)
        r_d = (dx if (dx >= 0) else 11)
        sx = xa_be_x64_v_op_xid(head(args), loc_map, vmap, fr)
        tx = xa_be_x64_pick_xmm_temp(fr, None)
        tmp0 = xa_be_x64_fr_tmp0(fr)
        s0 = (
            xa_be_x64_emit([93, r_d, sx], st)
            if (sx >= 0)
            else (
                lambda __th_1:
                    (
                        lambda __th_2:
                            (
                                lambda __th_3:
                                    (
                                        lambda __th_4:
                                            xa_be_x64_emit_xmm_tmp_rest(fr, tx, 5, tmp0, __th_4)
                                    )(xa_be_x64_emit([93, r_d, tx], __th_3))
                            )(xa_be_x64_load_op_xmm(head(args), tx, loc_map, vmap, fr, data_map, __th_2))
                    )(xa_be_x64_emit_xmm_tmp_save(fr, 5, tmp0, tx, __th_1))
            )(st)
        )
        return xa_be_x64_store_gpr(d0_xloc, r_d, s0)
    elif al_equal(opstr, "l.cvt.f64.i64"):
        dx = xa_be_x64_op_xmm_id(d0_xloc)
        tx = (dx if (dx >= 0) else xa_be_x64_pick_xmm_temp(fr, None))
        tmp0 = xa_be_x64_fr_tmp0(fr)
        s0 = (xa_be_x64_emit_xmm_tmp_save(fr, 5, tmp0, tx, st) if (dx < 0) else st)
        s1 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                xa_be_x64_store_xmm(d0_xloc, tx, fr, __th_3)
                        )(xa_be_x64_emit([92, tx, 11], __th_2))
                )(xa_be_x64_load_op_gpr(head(args), 11, loc_map, vmap, fr, None, data_map, __th_1))
        )(s0)
        if (dx < 0):
            return xa_be_x64_emit_xmm_tmp_rest(fr, tx, 5, tmp0, s1)
        else:
            return s1
    elif al_equal(opstr, "l.cvt.f32.f64"):
        dx = xa_be_x64_op_xmm_id(d0_xloc)
        tx = (dx if (dx >= 0) else xa_be_x64_pick_xmm_temp(fr, None))
        tmp0 = xa_be_x64_fr_tmp0(fr)
        s0 = (xa_be_x64_emit_xmm_tmp_save(fr, 5, tmp0, tx, st) if (dx < 0) else st)
        s1 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                xa_be_x64_store_xmm(d0_xloc, tx, fr, __th_3)
                        )(xa_be_x64_emit([117, tx, tx], __th_2))
                )(xa_be_x64_load_op_xmm(head(args), tx, loc_map, vmap, fr, data_map, __th_1))
        )(s0)
        if (dx < 0):
            return xa_be_x64_emit_xmm_tmp_rest(fr, tx, 5, tmp0, s1)
        else:
            return s1
    elif al_equal(opstr, "l.cvt.f64.f32"):
        dx = xa_be_x64_op_xmm_id(d0_xloc)
        tx = (dx if (dx >= 0) else xa_be_x64_pick_xmm_temp(fr, None))
        tmp0 = xa_be_x64_fr_tmp0(fr)
        s0 = (xa_be_x64_emit_xmm_tmp_save(fr, 5, tmp0, tx, st) if (dx < 0) else st)
        s1 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                xa_be_x64_store_xmm(d0_xloc, tx, fr, __th_3)
                        )(xa_be_x64_emit([116, tx, tx], __th_2))
                )(xa_be_x64_load_op_xmm(head(args), tx, loc_map, vmap, fr, data_map, __th_1))
        )(s0)
        if (dx < 0):
            return xa_be_x64_emit_xmm_tmp_rest(fr, tx, 5, tmp0, s1)
        else:
            return s1
    elif al_equal(opstr, "l.cas"):
        has_ty = (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")))
        mty = (str(xa_air_v_op_arg1(head(args))) if al_truthy(has_ty) else str(d0_ty))
        rem = (tail(args) if al_truthy(has_ty) else args)
        if (al_equal(mty, "b1") or
            al_equal(mty, "i8") or
            al_equal(mty, "i16") or
            al_equal(mty, "i32") or
            al_equal(mty, "f32")):
            return xa_be_x64_emit_sub64_atomic("cas", mty, dsts, rem, loc_map, vmap, fr, data_map, st)
        else:
            s1 = xa_be_x64_emit_cas64_core(d0_xloc, nth(0, rem), nth(1, rem), nth(2, rem), nth(3, rem), loc_map, vmap, fr, data_map, st)
            if (xa_list_len(dsts) >= 2):
                d1_xloc = xa_be_x64_vreg_loc(xa_air_v_dst_name(nth(1, dsts)), loc_map, vmap, fr)
                d1g = xa_be_x64_op_gpr_id(d1_xloc)
                if (d1g >= 0):
                    __th_1 = s1
                    __th_2 = xa_be_x64_emit([140, "e", d1g], __th_1)
                    return xa_be_x64_emit([141, d1g], __th_2)
                else:
                    t0 = xa_be_x64_pick_gpr_temp([0])
                    tmp0 = xa_be_x64_fr_tmp0(fr)
                    __th_1 = s1
                    __th_2 = xa_be_x64_emit([3, 5, tmp0, t0], __th_1)
                    __th_3 = xa_be_x64_emit([140, "e", t0], __th_2)
                    __th_4 = xa_be_x64_emit([141, t0], __th_3)
                    __th_5 = xa_be_x64_store_gpr(d1_xloc, t0, __th_4)
                    return xa_be_x64_emit([2, t0, 5, tmp0], __th_5)
            else:
                return s1
    elif al_equal(opstr, "l.cycles"):
        __th_1 = st
        __th_2 = xa_be_x64_emit([68], __th_1)
        __th_3 = xa_be_x64_emit([34, 2, 32], __th_2)
        __th_4 = xa_be_x64_emit([25, 0, 2], __th_3)
        return xa_be_x64_store_gpr(d0_xloc, 0, __th_4)
    elif al_equal(opstr, "l.cpu.has"):
        return xa_be_x64_emit_cpu_has(d0_xloc, args, fr, st)
    else:
        raise RuntimeError(("Unsupported AIR-L instruction in xa_be_x64: " + opstr))

# `l.f*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap.
def xa_be_x64_lower_inst_op_lf(ins, ipos, air_fn, ctx, st, opstr, c0, c2, args, dsts, data_map, loc_map, vmap, fr, valtbl, has_d0, d0, d0_ty, d0_xloc):
    if al_equal(opstr, "l.fix.word"):
        if (al_truthy(xa_be_x64_attr_flag_p(xa_air_inst_attrs(ins), "tag0")) or
            al_truthy(xa_be_x64_op_shl3_p(head(args), air_fn))):
            return xa_be_x64_move_op_to_xloc(d0_xloc, head(args), loc_map, vmap, fr, None, data_map, st)
        else:
            r_d = (xa_be_x64_op_gpr_id(d0_xloc) if (xa_be_x64_op_gpr_id(d0_xloc) >= 0) else 11)
            __th_1 = st
            __th_2 = xa_be_x64_load_op_gpr(head(args), r_d, loc_map, vmap, fr, None, data_map, __th_1)
            __th_3 = xa_be_x64_emit([31, r_d, -8], __th_2)
            return xa_be_x64_store_gpr(d0_xloc, r_d, __th_3)
    elif al_equal(opstr, "l.fp.get"):
        return xa_be_x64_store_gpr(d0_xloc, 5, st)
    elif al_equal(opstr, "l.fadd"):
        f32_p = al_equal(str(d0_ty), "f32")
        return xa_be_x64_emit_xmm_binop_ex(
            (118 if al_truthy(f32_p) else 86),
            d0_xloc,
            nth(0, args),
            nth(1, args),
            loc_map,
            vmap,
            fr,
            data_map,
            st,
            ("f32" if al_truthy(f32_p) else "f64"),
            None,
            None
        )
    elif al_equal(opstr, "l.fsub"):
        f32_p = al_equal(str(d0_ty), "f32")
        return xa_be_x64_emit_xmm_binop_ex(
            87,
            d0_xloc,
            nth(0, args),
            nth(1, args),
            loc_map,
            vmap,
            fr,
            data_map,
            st,
            ("f32" if al_truthy(f32_p) else "f64"),
            f32_p,
            None
        )
    elif al_equal(opstr, "l.fmul"):
        f32_p = al_equal(str(d0_ty), "f32")
        return xa_be_x64_emit_xmm_binop_ex(
            (119 if al_truthy(f32_p) else 88),
            d0_xloc,
            nth(0, args),
            nth(1, args),
            loc_map,
            vmap,
            fr,
            data_map,
            st,
            ("f32" if al_truthy(f32_p) else "f64"),
            None,
            None
        )
    elif al_equal(opstr, "l.fdiv"):
        f32_p = al_equal(str(d0_ty), "f32")
        return xa_be_x64_emit_xmm_binop_ex(
            89,
            d0_xloc,
            nth(0, args),
            nth(1, args),
            loc_map,
            vmap,
            fr,
            data_map,
            st,
            ("f32" if al_truthy(f32_p) else "f64"),
            f32_p,
            None
        )
    elif al_equal(opstr, "l.fsqrt"):
        f32_p = al_equal(str(d0_ty), "f32")
        ety = ("f32" if al_truthy(f32_p) else "f64")
        dx = xa_be_x64_op_xmm_id(d0_xloc)
        tx = (dx if (dx >= 0) else xa_be_x64_pick_xmm_temp(fr, None))
        tmp0 = xa_be_x64_fr_tmp0(fr)
        s0 = (xa_be_x64_emit_xmm_tmp_save(fr, 5, tmp0, tx, st) if (dx < 0) else st)
        s1 = xa_be_x64_load_op_xmm_typed(head(args), ety, tx, loc_map, vmap, fr, data_map, s0)
        s2 = (xa_be_x64_emit([116, tx, tx], s1) if al_truthy(f32_p) else s1)
        s3 = xa_be_x64_emit([90, tx, tx], s2)
        s4 = (xa_be_x64_emit([117, tx, tx], s3) if al_truthy(f32_p) else s3)
        s5 = xa_be_x64_store_xmm(d0_xloc, tx, fr, s4)
        if (dx < 0):
            return xa_be_x64_emit_xmm_tmp_rest(fr, tx, 5, tmp0, s5)
        else:
            return s5
    elif (al_equal(opstr, "l.ffloor") or al_equal(opstr, "l.fceil") or al_equal(opstr, "l.ftrunc")):
        _req = xa_be_x64_fpx_require(ins, "sse41")
        imm = (9 if al_equal(opstr, "l.ffloor") else (10 if al_equal(opstr, "l.fceil") else 11))
        dx = xa_be_x64_op_xmm_id(d0_xloc)
        tx = (dx if (dx >= 0) else xa_be_x64_pick_xmm_temp(fr, None))
        tmp0 = xa_be_x64_fr_tmp0(fr)
        s0 = (xa_be_x64_emit_xmm_tmp_save(fr, 5, tmp0, tx, st) if (dx < 0) else st)
        s1 = xa_be_x64_load_op_xmm_typed(head(args), "f64", tx, loc_map, vmap, fr, data_map, s0)
        s2 = xa_be_x64_emit([262, tx, tx, imm], s1)
        s3 = xa_be_x64_store_xmm(d0_xloc, tx, fr, s2)
        if (dx < 0):
            return xa_be_x64_emit_xmm_tmp_rest(fr, tx, 5, tmp0, s3)
        else:
            return s3
    elif (al_equal(opstr, "l.fma") or al_equal(opstr, "l.fmsub")):
        return xa_be_x64_lower_fma_op(ins, opstr, ctx, st)
    elif (al_equal(opstr, "l.f16.widen") or al_equal(opstr, "l.f16.narrow")):
        return xa_be_x64_emit_f16(ins, d0_xloc, loc_map, vmap, fr, data_map, st)
    elif al_equal(opstr, "l.fcmp"):
        return xa_be_x64_emit_fcmp(d0_xloc, args, valtbl, loc_map, vmap, fr, data_map, st)
    elif (al_equal(opstr, "l.fmin") or al_equal(opstr, "l.fmax")):
        return xa_be_x64_emit_fminmax(opstr, d0_xloc, args, loc_map, vmap, fr, data_map, st)
    elif al_equal(opstr, "l.fence"):
        return xa_be_x64_emit_fence(ins, args, fr, st)
    else:
        raise RuntimeError(("Unsupported AIR-L instruction in xa_be_x64: " + opstr))

# `l.m*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap.
def xa_be_x64_lower_inst_op_lm(ins, ipos, air_fn, ctx, st, opstr, c0, c2, args, dsts, data_map, loc_map, vmap, fr, valtbl, has_d0, d0, d0_ty, d0_xloc):
    if al_equal(opstr, "l.mul"):
        return xa_be_x64_emit_alu_gpr(
            37,
            77,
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
        d1_xloc = xa_be_x64_vreg_loc(xa_air_v_dst_name(nth(1, dsts)), loc_map, vmap, fr)
        return xa_be_x64_emit_alu_ovf(
            37,
            "o",
            d0_xloc,
            d1_xloc,
            nth(0, args),
            nth(1, args),
            loc_map,
            vmap,
            fr,
            data_map,
            st
        )
    elif al_equal(opstr, "l.mulh"):
        return xa_be_x64_emit_mul_wide(
            64,
            nth(0, args),
            nth(1, args),
            None,
            d0_xloc,
            loc_map,
            vmap,
            fr,
            data_map,
            st
        )
    elif al_equal(opstr, "l.memcpy"):
        len_op = nth(2, args)
        imm_len_p = al_eq(xa_air_v_op_tag(len_op), sym("imm-i"))
        imm_n = (xa_air_v_op_arg1(len_op) if al_truthy(imm_len_p) else 0)
        if (al_truthy(imm_len_p) and (imm_n <= 0)):
            return st
        elif (al_truthy(imm_len_p) and (imm_n <= 64)):
            __th_1 = st
            __th_2 = xa_be_x64_emit_fixed_args_setup(
                [nth(0, args), nth(1, args)],
                None,
                valtbl,
                loc_map,
                vmap,
                fr,
                data_map,
                __th_1
            )
            return xa_be_x64_emit_memcpy_imm(0, imm_n, __th_2)
        else:
            lq_r = xa_be_x64_new_lbl(".Lmcpq_", st)
            lq = head(lq_r)
            lb_r = xa_be_x64_new_lbl(".Lmcpb_", tail(lq_r))
            lb = head(lb_r)
            lbt_r = xa_be_x64_new_lbl(".Lmcpt_", tail(lb_r))
            lbt = head(lbt_r)
            lrep_r = xa_be_x64_new_lbl(".Lmcpr_", tail(lbt_r))
            lrep = head(lrep_r)
            ldn_r = xa_be_x64_new_lbl(".Lmcdn_", tail(lrep_r))
            ldn = head(ldn_r)
            __th_1 = tail(ldn_r)
            __th_2 = xa_be_x64_emit_fixed_args_setup(args, None, valtbl, loc_map, vmap, fr, data_map, __th_1)
            __th_3 = xa_be_x64_emit([28, 2, 2], __th_2)
            __th_4 = xa_be_x64_emit([5, "le", ldn], __th_3)
            __th_5 = xa_be_x64_emit([1, 1, 2], __th_4)
            __th_6 = xa_be_x64_emit([10, 1, 64], __th_5)
            __th_7 = xa_be_x64_emit([5, "ae", lrep], __th_6)
            __th_8 = xa_be_x64_emit([35, 1, 3], __th_7)
            __th_9 = xa_be_x64_emit([5, "e", lbt], __th_8)
            __th_10 = xa_be_x64_emit([0, lq], __th_9)
            __th_11 = xa_be_x64_emit([2, 11, 6, 0], __th_10)
            __th_12 = xa_be_x64_emit([3, 7, 0, 11], __th_11)
            __th_13 = xa_be_x64_emit([11, 6, 8], __th_12)
            __th_14 = xa_be_x64_emit([11, 7, 8], __th_13)
            __th_15 = xa_be_x64_emit([12, 1, 1], __th_14)
            __th_16 = xa_be_x64_emit([5, "ne", lq], __th_15)
            __th_17 = xa_be_x64_emit([0, lbt], __th_16)
            __th_18 = xa_be_x64_emit([31, 2, 7], __th_17)
            __th_19 = xa_be_x64_emit([5, "e", ldn], __th_18)
            __th_20 = xa_be_x64_emit([0, lb], __th_19)
            __th_21 = xa_be_x64_emit([38, 11, 6, 0], __th_20)
            __th_22 = xa_be_x64_emit([39, 7, 0, 11], __th_21)
            __th_23 = xa_be_x64_emit([11, 6, 1], __th_22)
            __th_24 = xa_be_x64_emit([11, 7, 1], __th_23)
            __th_25 = xa_be_x64_emit([12, 2, 1], __th_24)
            __th_26 = xa_be_x64_emit([5, "ne", lb], __th_25)
            __th_27 = xa_be_x64_emit([7, ldn], __th_26)
            __th_28 = xa_be_x64_emit([0, lrep], __th_27)
            __th_29 = xa_be_x64_emit([35, 1, 3], __th_28)
            __th_30 = xa_be_x64_emit([55], __th_29)
            __th_31 = xa_be_x64_emit([31, 2, 7], __th_30)
            __th_32 = xa_be_x64_emit([5, "e", ldn], __th_31)
            __th_33 = xa_be_x64_emit([1, 1, 2], __th_32)
            __th_34 = xa_be_x64_emit([54], __th_33)
            return xa_be_x64_emit([0, ldn], __th_34)
    elif al_equal(opstr, "l.memset"):
        lqw_r = xa_be_x64_new_lbl(".Lmsqw_", st)
        lqw = head(lqw_r)
        ltl_r = xa_be_x64_new_lbl(".Lmstl_", tail(lqw_r))
        ltl = head(ltl_r)
        lb_r = xa_be_x64_new_lbl(".Lmset_", tail(ltl_r))
        lb = head(lb_r)
        lrep_r = xa_be_x64_new_lbl(".Lmsr_", tail(lb_r))
        lrep = head(lrep_r)
        ldn_r = xa_be_x64_new_lbl(".Lmsdn_", tail(lrep_r))
        ldn = head(ldn_r)
        __th_1 = tail(ldn_r)
        __th_2 = xa_be_x64_emit_fixed_args_setup(args, None, valtbl, loc_map, vmap, fr, data_map, __th_1)
        __th_3 = xa_be_x64_emit([28, 2, 2], __th_2)
        __th_4 = xa_be_x64_emit([5, "le", ldn], __th_3)
        __th_5 = xa_be_x64_emit([10, 2, 8], __th_4)
        __th_6 = xa_be_x64_emit([5, "l", ltl], __th_5)
        __th_7 = xa_be_x64_emit([31, 6, 255], __th_6)
        __th_8 = xa_be_x64_emit([4, 0, 72340172838076673], __th_7)
        __th_9 = xa_be_x64_emit([37, 0, 6], __th_8)
        __th_10 = xa_be_x64_emit([10, 2, 64], __th_9)
        __th_11 = xa_be_x64_emit([5, "ae", lrep], __th_10)
        __th_12 = xa_be_x64_emit([0, lqw], __th_11)
        __th_13 = xa_be_x64_emit([3, 7, 0, 0], __th_12)
        __th_14 = xa_be_x64_emit([11, 7, 8], __th_13)
        __th_15 = xa_be_x64_emit([12, 2, 8], __th_14)
        __th_16 = xa_be_x64_emit([10, 2, 8], __th_15)
        __th_17 = xa_be_x64_emit([5, "ge", lqw], __th_16)
        __th_18 = xa_be_x64_emit([0, ltl], __th_17)
        __th_19 = xa_be_x64_emit([28, 2, 2], __th_18)
        __th_20 = xa_be_x64_emit([5, "e", ldn], __th_19)
        __th_21 = xa_be_x64_emit([0, lb], __th_20)
        __th_22 = xa_be_x64_emit([39, 7, 0, 6], __th_21)
        __th_23 = xa_be_x64_emit([11, 7, 1], __th_22)
        __th_24 = xa_be_x64_emit([12, 2, 1], __th_23)
        __th_25 = xa_be_x64_emit([5, "ne", lb], __th_24)
        __th_26 = xa_be_x64_emit([7, ldn], __th_25)
        __th_27 = xa_be_x64_emit([0, lrep], __th_26)
        __th_28 = xa_be_x64_emit([1, 1, 2], __th_27)
        __th_29 = xa_be_x64_emit([35, 1, 3], __th_28)
        __th_30 = xa_be_x64_emit([244], __th_29)
        __th_31 = xa_be_x64_emit([31, 2, 7], __th_30)
        __th_32 = xa_be_x64_emit([5, "e", ldn], __th_31)
        __th_33 = xa_be_x64_emit([1, 1, 2], __th_32)
        __th_34 = xa_be_x64_emit([243], __th_33)
        return xa_be_x64_emit([0, ldn], __th_34)
    else:
        raise RuntimeError(("Unsupported AIR-L instruction in xa_be_x64: " + opstr))

# `l.x*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap.
def xa_be_x64_lower_inst_op_lx(ins, ipos, air_fn, ctx, st, opstr, c0, c2, args, dsts, data_map, loc_map, vmap, fr, valtbl, has_d0, d0, d0_ty, d0_xloc):
    if al_equal(opstr, "l.xor"):
        return xa_be_x64_emit_alu_gpr(
            27,
            33,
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
        if (al_equal(mty, "b1") or
            al_equal(mty, "i8") or
            al_equal(mty, "i16") or
            al_equal(mty, "i32") or
            al_equal(mty, "f32")):
            return xa_be_x64_emit_sub64_atomic(
                ("xchg" if al_equal(opstr, "l.xchg") else "xadd"),
                mty,
                dsts,
                rem,
                loc_map,
                vmap,
                fr,
                data_map,
                st
            )
        else:
            op_base = nth(0, rem)
            op_off = nth(1, rem)
            op_val = nth(2, rem)
            dg = xa_be_x64_op_gpr_id(d0_xloc)
            t0 = (dg if (dg >= 0) else xa_be_x64_pick_gpr_temp(None))
            tmp0 = xa_be_x64_fr_tmp0(fr)
            lck_op = (73 if al_equal(opstr, "l.xchg") else 72)
            s0 = (xa_be_x64_emit([3, 5, tmp0, t0], st) if (dg < 0) else st)
            s1 = (
                lambda __th_1:
                    (
                        lambda __th_2:
                            (
                                lambda __th_3:
                                    (
                                        lambda __th_4:
                                            xa_be_x64_store_gpr(d0_xloc, t0, __th_4)
                                    )(xa_be_x64_emit([lck_op, 11, 0, t0], __th_3))
                            )(xa_be_x64_load_op_gpr(op_val, t0, loc_map, vmap, fr, None, data_map, __th_2))
                    )(xa_be_x64_emit_addr_add(11, op_base, op_off, loc_map, vmap, fr, data_map, __th_1))
            )(s0)
            if (dg < 0):
                return xa_be_x64_emit([2, t0, 5, tmp0], s1)
            else:
                return s1
    else:
        raise RuntimeError(("Unsupported AIR-L instruction in xa_be_x64: " + opstr))

# `l.z*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap.
def xa_be_x64_lower_inst_op_lz(ins, ipos, air_fn, ctx, st, opstr, c0, c2, args, dsts, data_map, loc_map, vmap, fr, valtbl, has_d0, d0, d0_ty, d0_xloc):
    if al_equal(opstr, "l.zext"):
        has_ty = (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")))
        src_op = (nth(1, args) if al_truthy(has_ty) else head(args))
        sty = str(xa_air_v_op_type(src_op, valtbl))
        r_d = (xa_be_x64_op_gpr_id(d0_xloc) if (xa_be_x64_op_gpr_id(d0_xloc) >= 0) else 11)
        st1 = xa_be_x64_load_op_gpr(src_op, r_d, loc_map, vmap, fr, None, data_map, st)
        __th_1 = (xa_be_x64_wrap_reg_width(r_d, sty, None, st1) if (not al_equal(sty, "b1")) else (st1 if al_truthy(xa_air_opt_l_cmp_result_p(src_op, valtbl)) else xa_be_x64_emit([31, r_d, 1], st1)))
        __th_2 = xa_be_x64_wrap_reg_width(r_d, str(d0_ty), True, __th_1)
        return xa_be_x64_store_gpr(d0_xloc, r_d, __th_2)
    else:
        raise RuntimeError(("Unsupported AIR-L instruction in xa_be_x64: " + opstr))

# `l.u*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap.
def xa_be_x64_lower_inst_op_lu(ins, ipos, air_fn, ctx, st, opstr, c0, c2, args, dsts, data_map, loc_map, vmap, fr, valtbl, has_d0, d0, d0_ty, d0_xloc):
    if al_equal(opstr, "l.ult"):
        return xa_be_x64_emit_cmp_b1("b", d0_xloc, nth(0, args), nth(1, args), loc_map, vmap, fr, data_map, st)
    elif al_equal(opstr, "l.ule"):
        return xa_be_x64_emit_cmp_b1("be", d0_xloc, nth(0, args), nth(1, args), loc_map, vmap, fr, data_map, st)
    elif al_equal(opstr, "l.ugt"):
        return xa_be_x64_emit_cmp_b1("a", d0_xloc, nth(0, args), nth(1, args), loc_map, vmap, fr, data_map, st)
    elif al_equal(opstr, "l.uge"):
        return xa_be_x64_emit_cmp_b1("ae", d0_xloc, nth(0, args), nth(1, args), loc_map, vmap, fr, data_map, st)
    elif (al_equal(opstr, "l.udiv") or al_equal(opstr, "l.urem")):
        return xa_be_x64_leaf_tag_div(
            data_map,
            d0,
            nth(0, args),
            nth(1, args),
            loc_map,
            vmap,
            fr,
            st,
            xa_be_x64_emit_divrem(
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
        return xa_be_x64_emit_mul_wide(
            63,
            nth(0, args),
            nth(1, args),
            None,
            d0_xloc,
            loc_map,
            vmap,
            fr,
            data_map,
            st
        )
    else:
        raise RuntimeError(("Unsupported AIR-L instruction in xa_be_x64: " + opstr))

# Signed x86-64 idiv body with INT64_MIN/-1 guard (skipped only for i64 with a non-INT64_MIN normalized immediate).
def xa_be_x64_emit_divrem_signed(rem_p, wty, dst_xloc, op_a, st1):
    res_r = (2 if al_truthy(rem_p) else 0)
    no_min_ovf = (
        al_equal(wty, "i64") and
        (
            al_eq(xa_air_v_op_tag(op_a), sym("imm-i")) and
            (
                numberp(xa_air_v_op_arg1(op_a)) and
                (
                    al_bool((not f64p(xa_air_v_op_arg1(op_a)))) and
                    al_bool((not al_num_eq(xa_air_opt_kb_wrap(xa_air_v_op_arg1(op_a)), -9223372036854775808)))
                )
            )
        )
    )
    st2 = (
        (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                xa_be_x64_wrap_reg_width(res_r, wty, True, __th_3)
                        )(xa_be_x64_emit([66, 11], __th_2))
                )(xa_be_x64_emit([52], __th_1))
        )(st1)
        if al_truthy(no_min_ovf)
        else (
            lambda l1:
                (
                    lambda lok:
                        (
                            lambda l2:
                                (
                                    lambda ldn:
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
                                                                                                                        (
                                                                                                                            lambda __th_11:
                                                                                                                                (
                                                                                                                                    lambda __th_12:
                                                                                                                                        xa_be_x64_wrap_reg_width(res_r, wty, True, __th_12)
                                                                                                                                )(xa_be_x64_emit([0, ldn], __th_11))
                                                                                                                        )(xa_be_x64_emit([66, 11], __th_10))
                                                                                                                )(xa_be_x64_emit([52], __th_9))
                                                                                                        )(xa_be_x64_emit([0, lok], __th_8))
                                                                                                )(xa_be_x64_emit([7, ldn], __th_7))
                                                                                        )(xa_be_x64_emit([4, res_r, (0 if al_truthy(rem_p) else -9223372036854775808)], __th_6))
                                                                                )(xa_be_x64_emit([5, "ne", lok], __th_5))
                                                                        )(xa_be_x64_emit([22, 0, 2], __th_4))
                                                                )(xa_be_x64_emit([4, 2, -9223372036854775808], __th_3))
                                                        )(xa_be_x64_emit([5, "ne", lok], __th_2))
                                                )(xa_be_x64_emit([10, 11, -1], __th_1))
                                        )(tail(l2))
                                )(head(l2))
                        )(xa_be_x64_new_lbl(".Ldivdn_", tail(l1)))
                )(head(l1))
        )(xa_be_x64_new_lbl(".Ldivok_", st1))
    )
    return xa_be_x64_store_gpr(dst_xloc, res_r, st2)

# `l.p*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap.
def xa_be_x64_lower_inst_op_lp(ins, ipos, air_fn, ctx, st, opstr, c0, c2, args, dsts, data_map, loc_map, vmap, fr, valtbl, has_d0, d0, d0_ty, d0_xloc):
    if al_equal(opstr, "l.ptr.add"):
        return xa_be_x64_emit_alu_gpr(
            23,
            11,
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
        return xa_be_x64_move_op_to_xloc(d0_xloc, head(args), loc_map, vmap, fr, None, data_map, st)
    elif al_equal(opstr, "l.popcnt"):
        r_d = (xa_be_x64_op_gpr_id(d0_xloc) if (xa_be_x64_op_gpr_id(d0_xloc) >= 0) else 11)
        dty = str(d0_ty)
        op_a = head(args)
        ag = (
            xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_a), loc_map, vmap, fr))
            if (al_truthy(xa_be_x64_w64_p(dty)) and al_eq(xa_air_v_op_tag(op_a), sym("var")))
            else -1
        )
        if (ag >= 0):
            __th_1 = st
            __th_2 = xa_be_x64_emit([69, r_d, ag], __th_1)
            return xa_be_x64_store_gpr(d0_xloc, r_d, __th_2)
        else:
            s0 = xa_be_x64_load_op_gpr(op_a, 11, loc_map, vmap, fr, None, data_map, st)
            s1 = (xa_be_x64_emit([31, 11, 255], s0) if al_equal(dty, "i8") else (xa_be_x64_emit([31, 11, 65535], s0) if al_equal(dty, "i16") else (xa_be_x64_emit([56, 11, 11], s0) if al_equal(dty, "i32") else s0)))
            __th_1 = s1
            __th_2 = xa_be_x64_emit([69, r_d, 11], __th_1)
            return xa_be_x64_store_gpr(d0_xloc, r_d, __th_2)
    else:
        raise RuntimeError(("Unsupported AIR-L instruction in xa_be_x64: " + opstr))

# `l.n*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap.
def xa_be_x64_lower_inst_op_ln(ins, ipos, air_fn, ctx, st, opstr, c0, c2, args, dsts, data_map, loc_map, vmap, fr, valtbl, has_d0, d0, d0_ty, d0_xloc):
    if al_equal(opstr, "l.ne"):
        return xa_be_x64_emit_cmp_b1("ne", d0_xloc, nth(0, args), nth(1, args), loc_map, vmap, fr, data_map, st)
    elif al_equal(opstr, "l.not"):
        r_d = (xa_be_x64_op_gpr_id(d0_xloc) if (xa_be_x64_op_gpr_id(d0_xloc) >= 0) else 11)
        __th_1 = st
        __th_2 = xa_be_x64_load_op_gpr(head(args), r_d, loc_map, vmap, fr, None, data_map, __th_1)
        __th_3 = xa_be_x64_emit([62, r_d], __th_2)
        __th_4 = xa_be_x64_wrap_reg_width(r_d, str(d0_ty), True, __th_3)
        return xa_be_x64_store_gpr(d0_xloc, r_d, __th_4)
    elif al_equal(opstr, "l.neg"):
        r_d = (xa_be_x64_op_gpr_id(d0_xloc) if (xa_be_x64_op_gpr_id(d0_xloc) >= 0) else 11)
        __th_1 = st
        __th_2 = xa_be_x64_load_op_gpr(head(args), r_d, loc_map, vmap, fr, None, data_map, __th_1)
        __th_3 = xa_be_x64_emit([61, r_d], __th_2)
        __th_4 = xa_be_x64_wrap_reg_width(r_d, str(d0_ty), True, __th_3)
        return xa_be_x64_store_gpr(d0_xloc, r_d, __th_4)
    else:
        raise RuntimeError(("Unsupported AIR-L instruction in xa_be_x64: " + opstr))

# `l.t*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap.
def xa_be_x64_lower_inst_op_lt(ins, ipos, air_fn, ctx, st, opstr, c0, c2, args, dsts, data_map, loc_map, vmap, fr, valtbl, has_d0, d0, d0_ty, d0_xloc):
    if al_equal(opstr, "l.tag"):
        op_a = nth(0, args)
        tg = xa_air_v_op_arg1(nth(1, args))
        dg = xa_be_x64_op_gpr_id(d0_xloc)
        r_d = (dg if (dg >= 0) else 11)
        ag = (
            xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_a), loc_map, vmap, fr))
            if al_eq(xa_air_v_op_tag(op_a), sym("var"))
            else -1
        )
        if al_num_eq(tg, 0):
            return xa_be_x64_move_op_to_xloc(d0_xloc, op_a, loc_map, vmap, fr, None, data_map, st)
        elif ((ag >= 0) and (not al_num_eq(r_d, ag)) and al_truthy(xa_be_x64_i32_fits(tg))):
            __th_1 = st
            __th_2 = xa_be_x64_emit([14, r_d, ag, tg], __th_1)
            return xa_be_x64_store_gpr(d0_xloc, r_d, __th_2)
        else:
            __th_1 = st
            __th_2 = xa_be_x64_load_op_gpr(op_a, r_d, loc_map, vmap, fr, None, data_map, __th_1)
            __th_3 = xa_be_x64_emit([11, r_d, tg], __th_2)
            return xa_be_x64_store_gpr(d0_xloc, r_d, __th_3)
    elif al_equal(opstr, "l.tc.load"):
        return xa_be_x64_emit_tc_load(d0_xloc, args, d0_ty, loc_map, vmap, fr, data_map, st)
    elif al_equal(opstr, "l.tc.store"):
        return xa_be_x64_emit_tc_store(args, loc_map, vmap, fr, data_map, st)
    elif al_equal(opstr, "l.trunc"):
        has_ty = (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")))
        src_op = (nth(1, args) if al_truthy(has_ty) else head(args))
        r_d = (xa_be_x64_op_gpr_id(d0_xloc) if (xa_be_x64_op_gpr_id(d0_xloc) >= 0) else 11)
        if al_eq(xa_air_v_op_tag(src_op), sym("imm-i")):
            __th_1 = st
            __th_2 = xa_be_x64_emit([4, r_d, xa_be_x64_fold_trunc_imm(xa_air_v_op_arg1(src_op), str(d0_ty))], __th_1)
            return xa_be_x64_store_gpr(d0_xloc, r_d, __th_2)
        else:
            __th_1 = st
            __th_2 = xa_be_x64_load_op_gpr(src_op, r_d, loc_map, vmap, fr, None, data_map, __th_1)
            __th_3 = xa_be_x64_wrap_reg_width(r_d, str(d0_ty), True, __th_2)
            return xa_be_x64_store_gpr(d0_xloc, r_d, __th_3)
    else:
        raise RuntimeError(("Unsupported AIR-L instruction in xa_be_x64: " + opstr))

# `l.s*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap.
def xa_be_x64_lower_inst_op_ls(ins, ipos, air_fn, ctx, st, opstr, c0, c2, args, dsts, data_map, loc_map, vmap, fr, valtbl, has_d0, d0, d0_ty, d0_xloc):
    if (al_equal(opstr, "l.store") or al_equal(opstr, "l.store.vol")):
        return xa_be_x64_emit_store(args, None, loc_map, vmap, fr, data_map, st)
    elif al_equal(opstr, "l.sub"):
        return xa_be_x64_emit_alu_gpr(
            24,
            12,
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
    elif al_equal(opstr, "l.shl"):
        return xa_be_x64_emit_shift(
            34,
            57,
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
        return xa_be_x64_emit_shift(
            35,
            58,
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
        return xa_be_x64_emit_shift(
            36,
            67,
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
    elif al_equal(opstr, "l.storex"):
        return xa_be_x64_emit_storex(args, valtbl, loc_map, vmap, fr, data_map, st)
    elif al_equal(opstr, "l.store.wb"):
        return xa_be_x64_emit_store_wb(args, loc_map, vmap, fr, data_map, st)
    elif al_equal(opstr, "l.select"):
        return xa_be_x64_emit_select(
            d0_xloc,
            nth(0, args),
            nth(1, args),
            nth(2, args),
            loc_map,
            vmap,
            fr,
            data_map,
            st
        )
    elif al_equal(opstr, "l.sym.addr"):
        lbl = str(xa_air_v_op_arg1(nth(0, args)))
        dg = xa_be_x64_op_gpr_id(d0_xloc)
        r_d = (dg if (dg >= 0) else 11)
        __th_1 = st
        __th_2 = xa_be_x64_emit([15, r_d, lbl], __th_1)
        return xa_be_x64_store_gpr(d0_xloc, r_d, __th_2)
    elif al_equal(opstr, "l.sext"):
        has_ty = (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")))
        src_op = (nth(1, args) if al_truthy(has_ty) else head(args))
        sty = str(xa_air_v_op_type(src_op, valtbl))
        w = (8 if al_equal(sty, "i8") else (16 if al_equal(sty, "i16") else (32 if al_equal(sty, "i32") else 0)))
        dg = xa_be_x64_op_gpr_id(d0_xloc)
        r_d = (dg if (dg >= 0) else 11)
        sg = (
            xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(src_op), loc_map, vmap, fr))
            if al_eq(xa_air_v_op_tag(src_op), sym("var"))
            else -1
        )
        if (w > 0):
            if (sg >= 0):
                __th_1 = st
                __th_2 = xa_be_x64_emit([145, w, r_d, sg], __th_1)
                return xa_be_x64_store_gpr(d0_xloc, r_d, __th_2)
            else:
                __th_1 = st
                __th_2 = xa_be_x64_load_op_gpr(src_op, r_d, loc_map, vmap, fr, None, data_map, __th_1)
                __th_3 = xa_be_x64_emit([145, w, r_d, r_d], __th_2)
                return xa_be_x64_store_gpr(d0_xloc, r_d, __th_3)
        else:
            return xa_be_x64_move_op_to_xloc(d0_xloc, src_op, loc_map, vmap, fr, None, data_map, st)
    elif (al_equal(opstr, "l.sub.ovf") or al_equal(opstr, "l.sub.c")):
        d1_xloc = xa_be_x64_vreg_loc(xa_air_v_dst_name(nth(1, dsts)), loc_map, vmap, fr)
        return xa_be_x64_emit_alu_ovf(
            24,
            ("b" if al_equal(opstr, "l.sub.c") else "o"),
            d0_xloc,
            d1_xloc,
            nth(0, args),
            nth(1, args),
            loc_map,
            vmap,
            fr,
            data_map,
            st
        )
    elif (al_equal(opstr, "l.sdiv") or al_equal(opstr, "l.srem")):
        return xa_be_x64_leaf_tag_div(
            data_map,
            d0,
            nth(0, args),
            nth(1, args),
            loc_map,
            vmap,
            fr,
            st,
            xa_be_x64_emit_divrem(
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
    elif (al_equal(opstr, "l.store.rel") or al_equal(opstr, "l.store.sc")):
        has_ty = (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")))
        mty = (str(xa_air_v_op_arg1(head(args))) if al_truthy(has_ty) else "i64")
        rem = (tail(args) if al_truthy(has_ty) else args)
        if al_equal(mty, "i16"):
            return xa_be_x64_emit_sub64_atomic("store", "i16", None, rem, loc_map, vmap, fr, data_map, st)
        else:
            return xa_be_x64_emit_store(args, al_equal(opstr, "l.store.sc"), loc_map, vmap, fr, data_map, st)
    elif al_equal(opstr, "l.sys"):
        sys_regs = ["rax", "rdi", "rsi", "rdx", "r10", "r8", "r9"]
        a0 = head(args)
        sys_args = (
            (
                lambda sname:
                    (
                        lambda snum:
                            (
                                raise_err(("Unknown Linux x86-64 syscall name in l.sys: " + sname))
                                if (snum is None)
                                else cons([sym("imm-i"), snum], tail(args))
                            )
                    )(xa_be_x64_sys_num(sname))
            )(string_downcase(xa_air_v_op_arg1(a0)))
            if al_eq(xa_air_v_op_tag(a0), sym("imm-sym"))
            else args
        )
        sp = xa_be_x64_mv_reg_pairs_typed(sys_args, sys_regs, None, loc_map, vmap, None, None)
        movs = (None if (head(sp) is None) else xa_air_ra_resolve_parcopy(head(sp), "r11"))
        __th_1 = (
            raise_err(("Syscall parcopy error: " + nth(1, movs)))
            if (pairp(movs) and al_eq(head(movs), sym("err")))
            else xa_be_x64_emit_parcopy_movs(movs, fr, st)
        )
        __th_2 = xa_be_x64_load_imm_typed_args(tail(sp), loc_map, vmap, fr, data_map, __th_1)
        __th_3 = xa_be_x64_emit([53], __th_2)
        return xa_be_x64_store_gpr(d0_xloc, 0, __th_3)
    elif al_equal(opstr, "l.spin-hint"):
        return xa_be_x64_emit([75], st)
    else:
        raise RuntimeError(("Unsupported AIR-L instruction in xa_be_x64: " + opstr))

# `l.a*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap.
def xa_be_x64_lower_inst_op_la(ins, ipos, air_fn, ctx, st, opstr, c0, c2, args, dsts, data_map, loc_map, vmap, fr, valtbl, has_d0, d0, d0_ty, d0_xloc):
    if al_equal(opstr, "l.add"):
        return xa_be_x64_emit_alu_gpr(
            23,
            11,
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
    elif al_equal(opstr, "l.and"):
        return xa_be_x64_emit_alu_gpr(
            26,
            31,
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
    elif al_equal(opstr, "l.alloc"):
        return xa_be_x64_emit_alloc(
            d0_xloc,
            args,
            xa_air_inst_attrs(ins),
            None,
            valtbl,
            loc_map,
            vmap,
            fr,
            data_map,
            xa_be_x64_csp_saves(ctx, ipos),
            st
        )
    elif al_equal(opstr, "l.addr"):
        r_d = (xa_be_x64_op_gpr_id(d0_xloc) if (xa_be_x64_op_gpr_id(d0_xloc) >= 0) else 11)
        __th_1 = st
        __th_2 = xa_be_x64_load_op_gpr(nth(0, args), r_d, loc_map, vmap, fr, None, data_map, __th_1)
        __th_3 = xa_be_x64_emit([31, r_d, -8], __th_2)
        return xa_be_x64_store_gpr(d0_xloc, r_d, __th_3)
    elif (al_equal(opstr, "l.add.ovf") or al_equal(opstr, "l.add.c")):
        d1_xloc = xa_be_x64_vreg_loc(xa_air_v_dst_name(nth(1, dsts)), loc_map, vmap, fr)
        return xa_be_x64_emit_alu_ovf(
            23,
            ("b" if al_equal(opstr, "l.add.c") else "o"),
            d0_xloc,
            d1_xloc,
            nth(0, args),
            nth(1, args),
            loc_map,
            vmap,
            fr,
            data_map,
            st
        )
    elif al_equal(opstr, "l.alloc.fill"):
        return xa_be_x64_emit_alloc(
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
    elif al_equal(opstr, "l.alloca"):
        dname = str(xa_air_v_dst_name(d0))
        aoff = xa_be_x64_fr_alloca_map(fr).get(dname)
        if (aoff is None):
            raise RuntimeError(("Missing alloca frame slot for: " + dname))
        else:
            eff_off = (xa_be_x64_fr_alloca_base(fr) + aoff)
            dg = xa_be_x64_op_gpr_id(d0_xloc)
            r_d = (dg if (dg >= 0) else 11)
            st1 = (
                xa_be_x64_emit([14, r_d, 5, eff_off], st)
                if al_truthy(xa_be_x64_i32_fits(eff_off))
                else (
                    lambda __th_1:
                        (lambda __th_2: xa_be_x64_emit([23, r_d, 5], __th_2))(xa_be_x64_emit([4, r_d, eff_off], __th_1))
                )(st)
            )
            return xa_be_x64_store_gpr(d0_xloc, r_d, st1)
    else:
        raise RuntimeError(("Unsupported AIR-L instruction in xa_be_x64: " + opstr))

# `l.l*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap.
def xa_be_x64_lower_inst_op_ll(ins, ipos, air_fn, ctx, st, opstr, c0, c2, args, dsts, data_map, loc_map, vmap, fr, valtbl, has_d0, d0, d0_ty, d0_xloc):
    if (al_equal(opstr, "l.load") or al_equal(opstr, "l.load.imm")):
        return xa_be_x64_emit_load(d0_xloc, args, d0_ty, None, loc_map, vmap, fr, data_map, st)
    elif al_equal(opstr, "l.loadx"):
        return xa_be_x64_emit_loadx(d0_xloc, args, d0_ty, loc_map, vmap, fr, data_map, st)
    elif al_equal(opstr, "l.lt"):
        return xa_be_x64_emit_cmp_b1("l", d0_xloc, nth(0, args), nth(1, args), loc_map, vmap, fr, data_map, st)
    elif al_equal(opstr, "l.le"):
        return xa_be_x64_emit_cmp_b1("le", d0_xloc, nth(0, args), nth(1, args), loc_map, vmap, fr, data_map, st)
    elif (al_equal(opstr, "l.load.vol") or al_equal(opstr, "l.load.acq") or al_equal(opstr, "l.load.sc")):
        return xa_be_x64_emit_load(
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
    else:
        raise RuntimeError(("Unsupported AIR-L instruction in xa_be_x64: " + opstr))

# `v` dispatch arm extracted from `xa-be-x64-lower-inst-op` to keep the main dispatcher under the 150-LOC fn cap.
def xa_be_x64_lower_inst_op_v(ins, ipos, air_fn, ctx, st, opstr, c0, c2, args, dsts, data_map, loc_map, vmap, fr, valtbl, has_d0, d0, d0_ty, d0_xloc):
    fast = xa_be_x64_emit_v_fast(opstr, args, d0_xloc, d0_ty, valtbl, loc_map, vmap, fr, st)
    if (not (fast is None)):
        return fast
    elif (al_equal(opstr, "v.pack") and al_truthy(xa_be_x64_wide_ty_p(d0_ty))):
        rem = (tail(args) if (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type"))) else args)
        dx = xa_be_x64_op_xmm_id(d0_xloc)
        ax = (xa_be_x64_v_op_xid(nth(0, rem), loc_map, vmap, fr) if pairp(rem) else -1)
        bx = (
            xa_be_x64_v_op_xid(nth(1, rem), loc_map, vmap, fr)
            if (pairp(rem) and pairp(tail(rem)))
            else -1
        )
        if ((dx >= 0) and (ax >= 0) and (bx >= 0)):
            return xa_be_x64_emit([257, dx, ax, bx, 1], st)
        else:
            raise RuntimeError(("x64 SIMD: 256-bit v.pack requires register-resident vectors: dst " + format_sexp(d0_xloc)))
    elif (al_equal(opstr, "v.extract") and
        al_truthy(xa_be_x64_v_wide_inst_p(opstr, args, d0_ty, valtbl)) and
        pairp(d0_ty) and
        al_eq(head(d0_ty), sym("vec")) and
        al_num_eq(xa_be_x64_v_bytes(d0_ty), 16) and
        al_truthy((
            lambda rem:
                (
                    lambda sx:
                        (
                            lambda k:
                                (al_bool((sx >= 0)) and (al_bool(al_num_eq(k, 0)) or al_bool(al_num_eq(k, 1))))
                        )((xa_air_v_op_arg1(nth(1, rem)) if (pairp(rem) and pairp(tail(rem))) else -1))
                )((xa_be_x64_v_op_xid(nth(0, rem), loc_map, vmap, fr) if pairp(rem) else -1))
        )((tail(args) if (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type"))) else args)))):
        rem = (tail(args) if (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type"))) else args)
        sx = xa_be_x64_v_op_xid(nth(0, rem), loc_map, vmap, fr)
        k = xa_air_v_op_arg1(nth(1, rem))
        if al_num_eq(k, 0):
            return xa_be_x64_store_xmm(d0_xloc, sx, fr, st)
        else:
            tx = xa_be_x64_pick_xmm_temp(fr, [sx])
            tmp0 = xa_be_x64_fr_tmp0(fr)
            __th_1 = st
            __th_2 = xa_be_x64_emit_xmm_tmp_save(fr, 5, tmp0, tx, __th_1)
            __th_3 = xa_be_x64_emit([112, tx, sx, 1], __th_2)
            __th_4 = xa_be_x64_store_xmm(d0_xloc, tx, fr, __th_3)
            return xa_be_x64_emit_xmm_tmp_rest(fr, tx, 5, tmp0, __th_4)
    elif al_truthy(xa_be_x64_v_wide_inst_p(opstr, args, d0_ty, valtbl)):
        raise RuntimeError(("x64 SIMD: 256-bit " + (opstr + (" has no lowering for these operands (it needs register-resident vectors and a supported op and lane type): dst " + (format_sexp(d0_xloc) + (" args " + format_sexp(args)))))))
    elif al_equal(opstr, "v.load"):
        has_ty = (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")))
        rem = (tail(args) if al_truthy(has_ty) else args)
        return xa_be_x64_emit_v_load(d0_xloc, d0_ty, rem, loc_map, vmap, fr, data_map, st)
    elif al_equal(opstr, "v.store"):
        has_ty = (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")))
        rem = (tail(args) if al_truthy(has_ty) else args)
        vty = (xa_air_v_op_arg1(head(args)) if al_truthy(has_ty) else xa_air_v_op_type(nth(2, rem), valtbl))
        return xa_be_x64_emit_v_store(vty, rem, loc_map, vmap, fr, data_map, st)
    elif (al_equal(opstr, "v.add") or
        al_equal(opstr, "v.sub") or
        al_equal(opstr, "v.mul") or
        al_equal(opstr, "v.min") or
        al_equal(opstr, "v.max") or
        al_equal(opstr, "v.cmpeq") or
        al_equal(opstr, "v.cmpgt") or
        al_equal(opstr, "v.div")):
        return xa_be_x64_emit_v_binop(opstr, d0_xloc, args, valtbl, loc_map, vmap, fr, data_map, st)
    elif al_equal(opstr, "v.sqrt"):
        return xa_be_x64_emit_v_sqrt_mem(d0_xloc, head(args), loc_map, vmap, fr, data_map, st)
    elif al_equal(opstr, "v.sdot"):
        return xa_be_x64_emit_vsdot(d0_xloc, args, valtbl, loc_map, vmap, fr, data_map, st)
    elif (al_equal(opstr, "v.f16.widen") or al_equal(opstr, "v.f16.narrow")):
        return xa_be_x64_emit_f16(ins, d0_xloc, loc_map, vmap, fr, data_map, st)
    elif al_equal(opstr, "v.fma"):
        return xa_be_x64_emit_v_fma(ins, d0_xloc, args, valtbl, loc_map, vmap, fr, data_map, st)
    elif al_equal(opstr, "v.movemask"):
        has_ty = (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")))
        src_op = (nth(1, args) if al_truthy(has_ty) else head(args))
        return xa_be_x64_emit_v_movemask(d0_xloc, src_op, valtbl, loc_map, vmap, fr, data_map, st)
    elif (al_equal(opstr, "v.pack") or al_equal(opstr, "v.packh")):
        rem = (tail(args) if (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type"))) else args)
        return xa_be_x64_emit_xmm_binop_ex(
            (102 if al_equal(opstr, "v.packh") else 101),
            d0_xloc,
            nth(0, rem),
            nth(1, rem),
            loc_map,
            vmap,
            fr,
            data_map,
            st,
            "f64",
            None,
            True
        )
    elif al_equal(opstr, "v.broadcast"):
        has_ty = (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")))
        src_op = (nth(1, args) if al_truthy(has_ty) else head(args))
        return xa_be_x64_emit_v_broadcast(d0_xloc, d0_ty, src_op, loc_map, vmap, fr, data_map, st)
    elif al_equal(opstr, "v.reduce"):
        return xa_be_x64_emit_v_reduce(d0_xloc, args, valtbl, loc_map, vmap, fr, data_map, st)
    elif (al_equal(opstr, "v.or") or al_equal(opstr, "v.and") or al_equal(opstr, "v.xor")):
        return xa_be_x64_emit_xmm_binop_ex(
            (83 if al_equal(opstr, "v.or") else (195 if al_equal(opstr, "v.and") else 168)),
            d0_xloc,
            nth(0, args),
            nth(1, args),
            loc_map,
            vmap,
            fr,
            data_map,
            st,
            "i64",
            None,
            True
        )
    elif al_equal(opstr, "v.widen"):
        has_ty = (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")))
        src_op = (nth(1, args) if al_truthy(has_ty) else head(args))
        return xa_be_x64_emit_v_widen_mem(src_op, d0_xloc, d0_ty, loc_map, vmap, fr, data_map, st)
    elif al_equal(opstr, "v.extract"):
        has_ty = (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")))
        rem = (tail(args) if al_truthy(has_ty) else args)
        src_op = nth(0, rem)
        k = xa_air_v_op_arg1(nth(1, rem))
        s_xloc = (
            xa_be_x64_vreg_loc(xa_air_v_op_arg1(src_op), loc_map, vmap, fr)
            if al_eq(xa_air_v_op_tag(src_op), sym("var"))
            else None
        )
        sx = (-1 if (s_xloc is None) else xa_be_x64_op_xmm_id(s_xloc))
        dx = xa_be_x64_op_xmm_id(d0_xloc)
        f64_p = (al_equal(str(d0_ty), "f64") and (al_bool(al_num_eq(k, 0)) or al_bool(al_num_eq(k, 1))))
        if (al_truthy(f64_p) and al_num_eq(k, 0) and (sx >= 0)):
            return xa_be_x64_store_xmm(d0_xloc, sx, fr, st)
        elif (al_truthy(f64_p) and
            pairp(s_xloc) and
            (al_eq(head(s_xloc), sym("mem")) or al_eq(head(s_xloc), sym("mem-simd"))) and
            numberp(tail(s_xloc)) and
            (dx >= 0)):
            return xa_be_x64_emit([95, dx, 5, al_wrap((tail(s_xloc) + al_wrap((k * 8))))], st)
        elif (al_truthy(f64_p) and
            pairp(s_xloc) and
            (al_eq(head(s_xloc), sym("mem")) or al_eq(head(s_xloc), sym("mem-simd"))) and
            numberp(tail(s_xloc)) and
            al_truthy(xa_be_x64_xmm_free_p(fr, 15))):
            __th_1 = st
            __th_2 = xa_be_x64_emit([95, 15, 5, al_wrap((tail(s_xloc) + al_wrap((k * 8))))], __th_1)
            return xa_be_x64_store_xmm(d0_xloc, 15, fr, __th_2)
        elif (al_truthy(f64_p) and
            al_num_eq(k, 1) and
            (sx >= 0) and
            (dx < 0) and
            al_truthy(xa_be_x64_xmm_free_p(fr, 15))):
            __th_1 = st
            __th_2 = xa_be_x64_emit([152, 15, sx], __th_1)
            __th_3 = xa_be_x64_emit([102, 15, 15], __th_2)
            return xa_be_x64_store_xmm(d0_xloc, 15, fr, __th_3)
        else:
            return xa_be_x64_emit_v_extract_mem(src_op, k, d0_xloc, d0_ty, valtbl, loc_map, vmap, fr, data_map, st)
    else:
        raise RuntimeError(("Unsupported AIR-L instruction in xa_be_x64: " + opstr))

# `h` dispatch arm extracted from `xa-be-x64-lower-inst-op` to keep the main dispatcher under the 150-LOC fn cap.
def xa_be_x64_lower_inst_op_h(ins, ipos, air_fn, ctx, st, opstr, c0, c2, args, dsts, data_map, loc_map, vmap, fr, valtbl, has_d0, d0, d0_ty, d0_xloc):
    if al_equal(opstr, "h.const"):
        return xa_be_x64_store_const_xloc(d0_xloc, head(args), True, data_map, st)
    elif al_equal(opstr, "h.refine"):
        return xa_be_x64_move_op_to_xloc(d0_xloc, head(args), loc_map, vmap, fr, None, data_map, st)
    elif al_equal(opstr, "h.clo.new"):
        return xa_be_x64_emit_clo_new(d0_xloc, args, ctx[0], loc_map, vmap, fr, data_map, st)
    elif al_equal(opstr, "h.mv.call"):
        return xa_be_x64_emit_call_clo(dsts, args, loc_map, vmap, fr, valtbl, data_map, st)
    elif al_equal(opstr, "h.arena.enter"):
        return xa_be_x64_emit([9, "rt_arena_enter"], st)
    elif al_equal(opstr, "h.arena.exit"):
        return xa_be_x64_emit_arena_exit(dsts, args, ipos, ctx[5], loc_map, vmap, fr, data_map, st)
    elif al_equal(opstr, "h.catch.enter"):
        return xa_be_x64_emit_catch_enter(args, ctx[6], ctx[7], st)
    elif al_equal(opstr, "h.catch.exit"):
        __th_1 = st
        __th_2 = xa_be_x64_emit([70, 11, 208], __th_1)
        __th_3 = xa_be_x64_emit([2, 11, 11, 0], __th_2)
        __th_4 = xa_be_x64_emit([71, 208, 11], __th_3)
        return xa_be_x64_emit([163, 11, 11], __th_4)
    else:
        raise RuntimeError(("Unsupported AIR-L instruction in xa_be_x64: " + opstr))

# Emit zero-scrubs for caller-saved MV regs rcx(1)/rdx(2)/r8(8) not holding any live handler param in `xlocs`.
def xa_be_x64_scrub_unused_mv_regs(xlocs, lives, mask, st):
    if (xlocs is None):
        st1 = (xa_be_x64_emit([163, 1, 1], st) if al_num_eq((mask & 2), 0) else st)
        st2 = (xa_be_x64_emit([163, 2, 2], st1) if al_num_eq((mask & 4), 0) else st1)
        if al_num_eq((mask & 256), 0):
            return xa_be_x64_emit([163, 8, 8], st2)
        else:
            return st2
    else:
        g = (xa_be_x64_op_gpr_id(head(xlocs)) if al_truthy(head(lives)) else -1)
        return xa_be_x64_scrub_unused_mv_regs(tail(xlocs), tail(lives), ((mask | al_wrap((1 << (g & 63)))) if (g >= 0) else mask), st)

# `c` dispatch arm extracted from `xa-be-x64-lower-inst-op` (argument setup, call, results; see
# `xa-be-x64-lower-inst-op-c` for the cold-block save plan around it).
def xa_be_x64_lower_call_op(ins, ctx, st, opstr, args, dsts, data_map, loc_map, vmap, fr, valtbl):
    rdsts = xa_be_x64_mv_live_dsts(dsts, ctx[8])
    if (al_equal(opstr, "call") or al_equal(opstr, "call.u")):
        cname = xa_air_v_callee_name(args)
        flbl = xa_be_x64_fn_lbl(cname, ctx[0])
        exact_p = (
            al_bool((xa_list_len(rdsts) > 1)) and
            al_bool((not (xa_air_v_get_attr(xa_air_inst_attrs(ins), "mv-exact") is None)))
        )
        st0 = (
            xa_be_x64_emit([150, 224, 0], st)
            if ((xa_list_len(rdsts) > 1) and (not al_truthy(exact_p)))
            else st
        )
        st1 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_x64_emit([9, flbl], __th_2)
                )(xa_be_x64_emit_fixed_args_setup(tail(args), None, valtbl, loc_map, vmap, fr, data_map, __th_1))
        )(st0)
        if al_truthy(exact_p):
            return xa_be_x64_emit_recv_exact(rdsts, loc_map, vmap, fr, st1)
        else:
            return xa_be_x64_mv_post_clear(dsts, rdsts, xa_be_x64_emit_recv_results(rdsts, loc_map, vmap, fr, st1))
    elif al_equal(opstr, "call.rt"):
        return xa_be_x64_mv_post_clear(
            dsts,
            rdsts,
            xa_be_x64_emit_call_rt(rdsts, args, loc_map, vmap, fr, valtbl, data_map, st)
        )
    elif al_equal(opstr, "call.ext"):
        td = (ctx[13] if (al_len(ctx) > 13) else None)
        return xa_be_x64_emit_call_ext_td(dsts, args, loc_map, vmap, fr, valtbl, data_map, td, st)
    elif al_equal(opstr, "call.ext.raw"):
        td = (ctx[13] if (al_len(ctx) > 13) else None)
        return xa_be_x64_emit_call_ext_raw_td(dsts, args, loc_map, vmap, fr, valtbl, data_map, td, st)
    elif al_equal(opstr, "call.clo"):
        return xa_be_x64_mv_post_clear(
            dsts,
            rdsts,
            xa_be_x64_emit_call_clo(rdsts, args, loc_map, vmap, fr, valtbl, data_map, st)
        )
    else:
        raise RuntimeError(("Unsupported AIR-L instruction in xa_be_x64: " + opstr))

# Count 64-bit integer multiply nodes in Mode-4 prep DAG `tdag` (`0..n-1`).
def xa_be_x64_lf_prep_mul_cnt(tdag, i: int, n: int, acc: int) -> int:
    if (i >= n):
        return acc
    else:
        nd = al_vec_ref(tdag, i)
        return xa_be_x64_lf_prep_mul_cnt(tdag, al_wrap((i + 1)), n, (al_wrap((acc + 1)) if (al_eq(head(nd), sym("bin")) and al_eq(nth(1, nd), sym("mul"))) else acc))

# Prepend 4 forward scalar lanes loading `[base + u-idx + disp + 8*j]` followed by `lane0` onto reversed `acc`.
# local
def xa_be_x64_lf_sc32_lanes(dst, base, u_idx, disp, lane0, j: int, acc):
    if (j >= 4):
        return acc
    else:
        return xa_be_x64_lf_sc32_lanes(dst, base, u_idx, disp, lane0, al_wrap((j + 1)), xa_rev_prepend(lane0, cons([187, dst, base, u_idx, (disp + al_wrap((8 * j)))], acc)))

# Build a 4x-unrolled scalar untagged byte-index IV loop for Mode-4 serial-mul folds whose prep DAG has <= 2 muls.
# Runs at the exact serial fold latency floor without 256-bit cross-domain extract or per-lane `sar` overhead.
def xa_be_x64_lf_build_sc32(lh, lf, u_idx, exit_live, orig_rev, cmod):
    kind = nth(0, lf)
    cnt = nth(1, lf)
    lim = nth(2, lf)
    idx_r = nth(3, lf)
    step = nth(4, lf)
    base = nth(5, lf)
    disp = nth(6, lf)
    dst = nth(15, lf)
    lane0 = nth(16, lf)
    jlr_p = al_eq(kind, sym("jl-r"))
    al = xa_be_x64_avx_alloc_lbls((3 if al_truthy(jlr_p) else 1), cmod, None)
    ls = head(al)
    cm1 = tail(al)
    l_lp = nth(0, ls)
    l_orig = (nth(1, ls) if al_truthy(jlr_p) else None)
    l_done = (nth(2, ls) if al_truthy(jlr_p) else None)
    p0 = [[0, lh]]
    p1 = (
        cons([5, "o", l_orig], cons([11, u_idx, step], cons([1, u_idx, lim], p0)))
        if al_truthy(jlr_p)
        else p0
    )
    p2 = (
        cons([36, u_idx, 3], cons([1, u_idx, cnt], p1))
        if al_num_eq(step, 256)
        else cons([1, u_idx, cnt], p1)
    )
    b0 = cons([0, l_lp], cons([191], p2))
    b1 = xa_be_x64_lf_sc32_lanes(dst, base, u_idx, disp, lane0, 0, b0)
    b2 = cons(
        [5, "l", l_lp],
        cons(
            ([22, cnt, lim] if al_truthy(jlr_p) else [10, cnt, lim]),
            cons([11, cnt, step], cons([11, u_idx, 32], b1))
        )
    )
    e1 = (
        cons([36, idx_r, 3], cons([1, idx_r, cnt], b2))
        if ((idx_r >= 0) and
            al_num_eq(step, 256) and
            (not al_num_eq((exit_live & al_wrap((1 << (idx_r & 63)))), 0)))
        else b2
    )
    if (not al_truthy(jlr_p)):
        return cons(reverse(e1), cm1)
    else:
        sc = cons([0, l_orig], xa_append_fast(xa_be_x64_avx_retarget_sc(orig_rev, l_orig), [[0, l_done]]))
        return cons(xa_rev_prepend(cons([7, l_done], e1), sc), cm1)

# Collect extra invariant operands and mask flags (`oy` for `not`, `zy` for `neg`) needed by Mode-5 `fops`.
# Returns `(list extra-invs need-oy need-zy)` or nil if any op in `fops` is unsupported by 256-bit AVX-512VL+DQ.
# local
def xa_be_x64_st_512_scan_fops(fops, ex, oy, zy):
    if (fops is None):
        return [reverse(ex), oy, zy]
    else:
        f = head(fops)
        op = nth(0, f)
        arg = nth(1, f)
        if al_eq(op, sym("not")):
            return xa_be_x64_st_512_scan_fops(tail(fops), ex, True, zy)
        elif al_eq(op, sym("neg")):
            return xa_be_x64_st_512_scan_fops(tail(fops), ex, oy, True)
        elif (al_eq(op, sym("shl")) or al_eq(op, sym("shr")) or al_eq(op, sym("ror"))):
            if (numberp(arg) and (not f64p(arg)) and (arg >= 0) and (arg <= 63)):
                return xa_be_x64_st_512_scan_fops(tail(fops), ex, oy, zy)
            else:
                return None
        elif (al_eq(op, sym("add")) or
            al_eq(op, sym("sub")) or
            al_eq(op, sym("xor")) or
            al_eq(op, sym("and")) or
            al_eq(op, sym("or")) or
            al_eq(op, sym("mul"))):
            if al_eq(arg, sym("k")):
                return xa_be_x64_st_512_scan_fops(tail(fops), ex, oy, zy)
            elif (pairp(arg) and (al_eq(head(arg), sym("reg")) or al_eq(head(arg), sym("imm")))):
                return xa_be_x64_st_512_scan_fops(tail(fops), (ex if al_truthy(member(arg, ex)) else cons(arg, ex)), oy, zy)
            else:
                return None
        else:
            return None

# Emit a single 256-bit AVX-512VL+DQ binary op (`add/sub/xor/and/or` or `mul` via `op 264 vpmullq`).
# local
def xa_be_x64_st_512_bin(op, d, s1, s2):
    if al_eq(op, sym("mul")):
        return [264, d, s1, s2]
    else:
        return xa_be_x64_avx_v256_bin(op, d, s1, s2)

# Decrement remaining use count of `cid` in Mode-5 AVX-512VL+DQ DAG emission, returning `(cons rem1 free1)`.
# local
def xa_be_x64_st_512_dec(cid, keep_y, tdag, rem, loc, free):
    r1 = al_wrap((al_vec_ref(rem, cid) - 1))
    rem1 = i64_vec_set(rem, cid, r1)
    tag = head(al_vec_ref(tdag, cid))
    if ((not al_eq(tag, sym("inv"))) and
        (not al_eq(tag, sym("iv"))) and
        (not al_eq(tag, sym("acc"))) and
        al_num_eq(r1, 0) and
        (not al_num_eq(al_vec_ref(loc, cid), keep_y))):
        return cons(rem1, cons(al_vec_ref(loc, cid), free))
    else:
        return cons(rem1, free)

# True when DAG node `cid` is a non-pinned temp whose last remaining use is the current op.
# local
def xa_be_x64_st_512_dies_p(cid, tdag, rem):
    tag = head(al_vec_ref(tdag, cid))
    return (
        al_bool((not al_eq(tag, sym("inv")))) and
        (
            al_bool((not al_eq(tag, sym("iv")))) and
            (al_bool((not al_eq(tag, sym("acc")))) and al_bool(al_num_eq(al_vec_ref(rem, cid), 1)))
        )
    )

# Emit 256-bit AVX-512VL+DQ prep DAG nodes `i..n-1` (`vpmullq` for `mul`, `vprolq` for `ror`), or nil on exhaustion.
# local
def xa_be_x64_st_512_dag(i: int, n: int, tdag, rem, loc, inv_ys, oy: int, zy: int, free, acc):
    if (i >= n):
        return [loc, free, acc]
    else:
        nd = al_vec_ref(tdag, i)
        tag = head(nd)
        if al_eq(tag, sym("inv")):
            return xa_be_x64_st_512_dag(al_wrap((i + 1)), n, tdag, rem, i64_vec_set(loc, i, al_vec_ref(inv_ys, nth(1, nd))), inv_ys, oy, zy, free, acc)
        elif al_eq(tag, sym("un")):
            op = nth(1, nd)
            a = nth(2, nd)
            ra = al_vec_ref(loc, a)
            ru = xa_be_x64_st_512_dies_p(a, tdag, rem)
            if ((not al_truthy(ru)) and (free is None)):
                return None
            else:
                d = (ra if al_truthy(ru) else head(free))
                f1 = (free if al_truthy(ru) else tail(free))
                ins = ([113, d, ra, oy] if al_eq(op, sym("not")) else [249, d, zy, ra])
                dr = xa_be_x64_st_512_dec(a, d, tdag, rem, loc, f1)
                return xa_be_x64_st_512_dag(al_wrap((i + 1)), n, tdag, head(dr), i64_vec_set(loc, i, d), inv_ys, oy, zy, tail(dr), cons(ins, acc))
        elif al_eq(tag, sym("sh")):
            op = nth(1, nd)
            a = nth(2, nd)
            k = nth(3, nd)
            ra = al_vec_ref(loc, a)
            ru = xa_be_x64_st_512_dies_p(a, tdag, rem)
            if ((k < 0) or (k > 63) or ((not al_truthy(ru)) and (free is None))):
                return None
            else:
                d = (ra if al_truthy(ru) else head(free))
                f1 = (free if al_truthy(ru) else tail(free))
                a1 = ((acc if al_num_eq(d, ra) else cons([174, d, ra, ra], acc)) if (al_eq(op, sym("ror")) and al_num_eq(k, 0)) else (cons([265, d, ra, al_wrap((64 - k))], acc) if al_eq(op, sym("ror")) else (cons([253, d, ra, k], acc) if al_eq(op, sym("shr")) else cons([254, d, ra, k], acc))))
                dr = xa_be_x64_st_512_dec(a, d, tdag, rem, loc, f1)
                return xa_be_x64_st_512_dag(al_wrap((i + 1)), n, tdag, head(dr), i64_vec_set(loc, i, d), inv_ys, oy, zy, tail(dr), a1)
        elif al_eq(tag, sym("bin")):
            op = nth(1, nd)
            a = nth(2, nd)
            b = nth(3, nd)
            ra = al_vec_ref(loc, a)
            rb = al_vec_ref(loc, b)
            ra_ok = xa_be_x64_st_512_dies_p(a, tdag, rem)
            rb_ok = (xa_be_x64_st_512_dies_p(b, tdag, rem) if (not al_truthy(ra_ok)) else None)
            ru = (ra_ok if al_truthy(ra_ok) else rb_ok)
            if ((not al_truthy(ru)) and (free is None)):
                return None
            else:
                d = (ra if al_truthy(ra_ok) else (rb if al_truthy(rb_ok) else head(free)))
                f1 = (free if al_truthy(ru) else tail(free))
                a1 = cons(xa_be_x64_st_512_bin(op, d, ra, rb), acc)
                d1 = xa_be_x64_st_512_dec(a, d, tdag, rem, loc, f1)
                d2 = xa_be_x64_st_512_dec(b, d, tdag, head(d1), loc, tail(d1))
                return xa_be_x64_st_512_dag(al_wrap((i + 1)), n, tdag, head(d2), i64_vec_set(loc, i, d), inv_ys, oy, zy, tail(d2), a1)
        else:
            return None

# Emit 256-bit AVX-512VL+DQ fold ops `fops` updating 4-lane accumulator `ymm-v` from `res-y`, onto reversed `acc`.
# local
def xa_be_x64_st_512_fops(fops, ymm_v: int, res_y: int, oy: int, zy: int, fm, acc):
    if (fops is None):
        return acc
    else:
        f = head(fops)
        op = nth(0, f)
        arg = nth(1, f)
        a1 = (cons([113, ymm_v, ymm_v, oy], acc) if al_eq(op, sym("not")) else (cons([249, ymm_v, zy, ymm_v], acc) if al_eq(op, sym("neg")) else (cons([254, ymm_v, ymm_v, arg], acc) if al_eq(op, sym("shl")) else (cons([253, ymm_v, ymm_v, arg], acc) if al_eq(op, sym("shr")) else ((acc if al_num_eq(arg, 0) else cons([265, ymm_v, ymm_v, al_wrap((64 - arg))], acc)) if al_eq(op, sym("ror")) else (cons(xa_be_x64_st_512_bin(op, ymm_v, ymm_v, res_y), acc) if al_eq(arg, sym("k")) else cons(xa_be_x64_st_512_bin(op, ymm_v, ymm_v, fm.get(arg)), acc)))))))
        return xa_be_x64_st_512_fops(tail(fops), ymm_v, res_y, oy, zy, fm, a1)

# Assign sequential YMM registers starting at `y` to `ex` invariants, returning `(list fm-map emit-acc next-y)`.
# local
def xa_be_x64_st_512_bcast_ex(ex, y: int, tmp, fm, acc):
    if (ex is None):
        return [fm, acc, y]
    else:
        ic = head(ex)
        a1 = (
            cons([256, y, y], cons([259, y, tail(ic)], acc))
            if al_eq(head(ic), sym("reg"))
            else cons([256, y, y], cons([259, y, tmp], cons([4, tmp, tail(ic)], acc)))
        )
        return xa_be_x64_st_512_bcast_ex(tail(ex), al_wrap((y + 1)), tmp, map_put(fm, ic, y), a1)

# Emit `ns` 32-byte stripes of pure 256-bit AVX-512VL+DQ prep + fold onto reversed `acc`.
# local
def xa_be_x64_st_512_stripes(base, u_idx, disp, ns: int, dag_rev, ymm_v: int, res_y: int, oy: int, zy: int, fm, fops, acc):
    a0 = xa_append_fast(dag_rev, cons([210, 0, base, u_idx, disp, 0, 3], acc))
    a1 = xa_be_x64_st_512_fops(fops, ymm_v, res_y, oy, zy, fm, a0)
    if (ns <= 1):
        return a1
    else:
        return xa_be_x64_st_512_stripes(base, u_idx, (disp + 32), al_wrap((ns - 1)), dag_rev, ymm_v, res_y, oy, zy, fm, fops, a1)

# Wrap an AVX2 Mode-5H result `pp` with an outer `rt_has_avx512vl_dq`-guarded pure 256-bit EVEX 4-lane stripe arm
# using `op 264` (`vpmullq`) and `op 265` (`vprolq`), keeping `pp` intact as the AVX2/scalar fallback.
def xa_be_x64_st_try_avx512(lh, st, exit_live, pp, g_tmp, u_idx, tdag, invs, rtid, u1, need_oy0, need_zy0, fops):
    sf = xa_be_x64_st_512_scan_fops(fops, None, need_oy0, need_zy0)
    if ((sf is None) or (pp is None)):
        return pp
    else:
        ex = nth(0, sf)
        need_oy = nth(1, sf)
        need_zy = nth(2, sf)
        kind = nth(0, st)
        cnt = nth(1, st)
        lim = nth(2, st)
        idx_r = nth(3, st)
        copy_r = nth(4, st)
        step = nth(5, st)
        tgd = nth(6, st)
        ns = nth(7, st)
        base = nth(8, st)
        disp = nth(9, st)
        vs = nth(10, st)
        lim_r = (lim if al_eq(kind, sym("jl-r")) else (tail(lim) if al_eq(kind, sym("jl-m")) else -1))
        ninv = xa_list_len(invs)
        nex = xa_list_len(ex)
        y_ex = al_wrap((2 + ninv))
        y_oy = al_wrap((y_ex + nex))
        oy = (y_oy if al_truthy(need_oy) else -1)
        y_zy = (al_wrap((y_oy + 1)) if al_truthy(need_oy) else y_oy)
        zy = (y_zy if al_truthy(need_zy) else -1)
        ymm_v = (al_wrap((y_zy + 1)) if al_truthy(need_zy) else y_zy)
        if ((ymm_v > 13) or
            (not al_truthy(xa_be_x64_i32_fits((disp + al_wrap((32 * al_wrap((ns - 1))))))))):
            return pp
        else:
            inv_ys = xa_air_list_to_vec(xa_be_x64_st_512_seq(2, ninv, None))
            fys = tail(xa_be_x64_avx_free_list(al_wrap((ymm_v + 1)), None))
            loc0 = i64_vec_set(([-1] * al_len(tdag)), 0, 0)
            dr = xa_be_x64_st_512_dag(1, al_len(tdag), tdag, u1, loc0, inv_ys, oy, zy, fys, None)
            if (dr is None):
                return pp
            else:
                res_y = al_vec_ref(nth(0, dr), rtid)
                dag_rev = nth(2, dr)
                al = xa_be_x64_avx_alloc_lbls(3, tail(pp), None)
                ls = head(al)
                cm1 = tail(al)
                l_512 = nth(0, ls)
                l_avx2 = nth(1, ls)
                l_done = nth(2, ls)
                a0 = [[0, lh]]
                a1 = (cons(
                    [5, "o", l_avx2],
                    cons(
                        [11, g_tmp, step],
                        cons([5, "ge", l_avx2], cons([22, cnt, g_tmp], cons([2, g_tmp, 5, head(lim)], a0)))
                    )
                ) if al_eq(kind, sym("jl-m")) else (cons(
                    [5, "o", l_avx2],
                    cons([11, g_tmp, step], cons([1, g_tmp, lim], cons([5, "ge", l_avx2], cons([22, cnt, lim], a0))))
                ) if al_eq(kind, sym("jl-r")) else cons([5, "ge", l_avx2], cons([10, cnt, lim], a0))))
                a2 = cons(
                    [5, "l", l_avx2],
                    cons(
                        [10, g_tmp, al_wrap((4 * step))],
                        cons(
                            [5, "o", l_avx2],
                            cons(
                                [24, g_tmp, cnt],
                                cons(
                                    ([2, g_tmp, 5, head(lim)] if al_eq(kind, sym("jl-m")) else ([1, g_tmp, lim] if al_eq(kind, sym("jl-r")) else [4, g_tmp, lim])),
                                    a1
                                )
                            )
                        )
                    )
                )
                p0 = cons([5, "e", l_avx2], cons([28, g_tmp, g_tmp], cons([16, g_tmp, "rt_has_avx512vl_dq"], a2)))
                p1 = xa_be_x64_avx_emit_consts(invs, 0, inv_ys, {}, u_idx, p0)
                exr = xa_be_x64_st_512_bcast_ex(ex, y_ex, u_idx, {}, p1)
                fm = nth(0, exr)
                p2 = xa_be_x64_avx_emit_v256_masks([None, None, oy, zy, None, None, None, None, None, None], nth(1, exr))
                p3 = cons(
                    [257, ymm_v, ymm_v, 0, 1],
                    cons(
                        [252, 0, 0, 1],
                        cons(
                            [259, 1, nth(3, vs)],
                            cons(
                                [259, 0, nth(2, vs)],
                                cons([252, ymm_v, ymm_v, 0], cons([259, 0, nth(1, vs)], cons([259, ymm_v, nth(0, vs)], p2)))
                            )
                        )
                    )
                )
                p4 = (cons([2, lim_r, 5, head(lim)], p3) if al_eq(kind, sym("jl-m")) else p3)
                p5 = (
                    cons([36, u_idx, 3], cons([1, u_idx, cnt], p4))
                    if al_truthy(tgd)
                    else cons([1, u_idx, cnt], p4)
                )
                b0 = cons([0, l_512], cons([191], p5))
                b1 = xa_be_x64_st_512_stripes(base, u_idx, disp, ns, dag_rev, ymm_v, res_y, oy, zy, fm, fops, b0)
                b2 = cons(
                    [5, "l", l_512],
                    cons(
                        ([10, cnt, lim] if al_eq(kind, sym("jl-i")) else [22, cnt, lim_r]),
                        cons([11, cnt, step], cons([11, u_idx, al_wrap((32 * ns))], b1))
                    )
                )
                e0 = cons(
                    [260, nth(3, vs), 1],
                    cons(
                        [255, 1, 0, 238],
                        cons(
                            [260, nth(2, vs), 0],
                            cons(
                                [260, nth(1, vs), 1],
                                cons([255, 1, ymm_v, 238], cons([260, nth(0, vs), ymm_v], cons([258, 0, ymm_v, 1], b2)))
                            )
                        )
                    )
                )
                e1 = cons([105], e0)
                e2 = (
                    cons([1, copy_r, cnt], e1)
                    if ((copy_r >= 0) and (not al_num_eq((exit_live & al_wrap((1 << (copy_r & 63)))), 0)))
                    else e1
                )
                e3 = (
                    cons([36, idx_r, 3], cons([1, idx_r, cnt], e2))
                    if ((idx_r >= 0) and (not al_num_eq((exit_live & al_wrap((1 << (idx_r & 63)))), 0)))
                    else e2
                )
                fb = cons([0, l_avx2], xa_append_fast(tail(head(pp)), [[0, l_done]]))
                return cons(xa_rev_prepend(cons([7, l_done], e3), fb), cm1)

# Build sequential integer list `[start, start + cnt)` in forward order.
# local
def xa_be_x64_st_512_seq(start: int, cnt: int, acc):
    if (cnt <= 0):
        return reverse(acc)
    else:
        return xa_be_x64_st_512_seq(al_wrap((start + 1)), al_wrap((cnt - 1)), cons(start, acc))

