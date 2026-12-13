# [Alien pure view (python) | 138 fns, 0 structs | 3 effectful]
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

# Push a pure unary op expression onto the Wasm stack; returns `(list acc mc valtype)`.
# local
def xa_be_wasm_push_unary(ins, op, fx, mc, acc):
    args = xa_air_inst_args(ins)
    ty = xa_be_wasm_imm_type(args)
    src = (head(args) if (ty is None) else nth(1, args))
    d = head(xa_air_inst_dsts(ins))
    dt = xa_be_wasm_tyname(xa_air_v_dst_type(d))
    sty = xa_be_wasm_opty(src, fx)
    return xa_be_wasm_str_case(
        op,
        "l.zext"(
            (
                (lambda r: [cons(173, head(r)), tail(r), 126])(xa_be_wasm_op(src, 127, None, fx, mc, acc))
                if al_equal(sty, "b1")
                else (
                    lambda r:
                        (
                            lambda zm:
                                [
                                    (head(r) if (zm is None) else (cons(173, cons(167, head(r))) if al_num_eq(zm, 4294967295) else cons(131, xa_obj_wasm_i64_const(zm, head(r))))),
                                    tail(r),
                                    126
                                ]
                        )(xa_be_wasm_zmask(sty))
                )(xa_be_wasm_op(src, 126, None, fx, mc, acc))
            )
        ),
        "l.sext"(
            (
                (
                    lambda r:
                        [cons(125, cons(173, head(r))), tail(r), 126]
                )(xa_be_wasm_op(src, 127, None, fx, mc, xa_obj_wasm_i64_const(0, acc)))
                if al_equal(sty, "b1")
                else (
                    lambda r:
                        [xa_be_wasm_wrap(dt, xa_be_wasm_wrap(sty, head(r))), tail(r), 126]
                )(xa_be_wasm_op(src, 126, None, fx, mc, acc))
            )
        ),
        "l.trunc"(
            (
                (
                    lambda r:
                        [cons(113, xa_obj_wasm_i32_const(1, cons(167, head(r)))), tail(r), 127]
                )(xa_be_wasm_op(src, 126, None, fx, mc, acc))
                if al_equal(dt, "b1")
                else (
                    lambda r:
                        [xa_be_wasm_wrap(dt, head(r)), tail(r), 126]
                )(xa_be_wasm_op(src, 126, None, fx, mc, acc))
            )
        ),
        "l.bitcast"(
            (
                lambda svt:
                    (
                        lambda dvt:
                            ([xa_obj_wasm_f64_const_bits(xa_air_v_op_arg1(src), acc), mc, 124] if (al_eq(xa_air_v_op_tag(src), sym("imm-i")) and al_num_eq(dvt, 124)) else ([xa_obj_wasm_f32_const_bits(xa_air_v_op_arg1(src), acc), mc, 125] if (al_eq(xa_air_v_op_tag(src), sym("imm-i")) and al_num_eq(dvt, 125)) else (
                                lambda r:
                                    (
                                        lambda a1:
                                            (
                                                lambda a2:
                                                    [a2, tail(r), dvt]
                                            )((
                                                    cons(196, a1)
                                                    if (al_num_eq(dvt, 126) and al_equal(dt, "i32") and (not al_num_eq(svt, 125)))
                                                    else a1
                                                ))
                                    )((cons(172, cons(188, head(r))) if (al_num_eq(svt, 125) and al_num_eq(dvt, 126)) else (cons(190, cons(167, head(r))) if (al_num_eq(svt, 126) and al_num_eq(dvt, 125)) else xa_be_wasm_conv(svt, dvt, head(r)))))
                            )(xa_be_wasm_op(src, svt, None, fx, mc, acc))))
                    )(xa_be_wasm_vt(dt))
            )(xa_be_wasm_vt(sty))
        ),
        "l.not"(
            (
                (lambda r: [cons(69, head(r)), tail(r), 127])(xa_be_wasm_op(src, 127, None, fx, mc, acc))
                if al_equal(dt, "b1")
                else (
                    lambda r:
                        [xa_be_wasm_wrap(dt, cons(133, xa_obj_wasm_i64_const(-1, head(r)))), tail(r), 126]
                )(xa_be_wasm_op(src, 126, None, fx, mc, acc))
            )
        ),
        "l.neg"(
            (
                lambda r:
                    [xa_be_wasm_wrap(dt, cons(125, head(r))), tail(r), 126]
            )(xa_be_wasm_op(src, 126, None, fx, mc, xa_obj_wasm_i64_const(0, acc)))
        ),
        "l.clz"((lambda r: [cons(121, head(r)), tail(r), 126])(xa_be_wasm_op(src, 126, None, fx, mc, acc))),
        "l.ctz"((lambda r: [cons(122, head(r)), tail(r), 126])(xa_be_wasm_op(src, 126, None, fx, mc, acc))),
        "l.popcnt"(
            (
                lambda r:
                    (
                        lambda zm:
                            (
                                lambda a1:
                                    [cons(123, a1), tail(r), 126]
                            )((head(r) if (zm is None) else cons(131, xa_obj_wasm_i64_const(zm, head(r)))))
                    )(xa_be_wasm_zmask(dt))
            )(xa_be_wasm_op(src, 126, None, fx, mc, acc))
        ),
        "l.fsqrt"(
            (
                lambda f32p:
                    (
                        lambda r:
                            [cons((145 if al_truthy(f32p) else 159), head(r)), tail(r), (125 if al_truthy(f32p) else 124)]
                    )(xa_be_wasm_op(src, (125 if al_truthy(f32p) else 124), None, fx, mc, acc))
            )(al_equal(dt, "f32"))
        ),
        ("l.ffloor"("l.fceil", "l.ftrunc"))(
            (
                lambda r:
                    (
                        lambda wop:
                            [cons(wop, head(r)), tail(r), 124]
                    )((155 if al_equal(op, "l.fceil") else (156 if al_equal(op, "l.ffloor") else 157)))
            )(xa_be_wasm_op(src, 124, None, fx, mc, acc))
        ),
        "l.cvt.f64.i64"(
            (
                lambda f32p:
                    (
                        lambda r:
                            [cons((180 if al_truthy(f32p) else 185), head(r)), tail(r), (125 if al_truthy(f32p) else 124)]
                    )(xa_be_wasm_op(src, 126, None, fx, mc, acc))
            )(al_equal(dt, "f32"))
        ),
        "l.cvt.f32.f64"((lambda r: [cons(182, head(r)), tail(r), 125])(xa_be_wasm_op(src, 124, None, fx, mc, acc))),
        "l.cvt.f64.f32"((lambda r: [cons(187, head(r)), tail(r), 124])(xa_be_wasm_op(src, 125, None, fx, mc, acc))),
        else_(raise_err(("xa-be-wasm-push-unary: unexpected op " + op)))
    )

# Push an integer comparison (`l.eq`..`l.uge`, optionally inverted for `br`), emitting 1-byte `i64.eqz`/`i32.eqz` for `== 0`.
def xa_be_wasm_push_cmp(op, args, invert_p, fx, mc, acc):
    eff = (
        op
        if (not al_truthy(invert_p))
        else xa_be_wasm_str_case(
            op,
            "l.eq"("l.ne"),
            "l.ne"("l.eq"),
            "l.lt"("l.ge"),
            "l.ge"("l.lt"),
            "l.le"("l.gt"),
            "l.gt"("l.le"),
            "l.ult"("l.uge"),
            "l.uge"("l.ult"),
            "l.ule"("l.ugt"),
            "l.ugt"("l.ule"),
            else_(op)
        )
    )
    vt = xa_be_wasm_cmp_vt(args, fx)
    a0 = nth(0, args)
    a1 = nth(1, args)
    if (al_equal(eff, "l.eq") and
        al_eq(xa_air_v_op_tag(a1), sym("imm-i")) and
        al_num_eq(xa_air_v_op_arg1(a1), 0)):
        r = xa_be_wasm_op(a0, vt, None, fx, mc, acc)
        return cons(cons((69 if al_num_eq(vt, 127) else 80), head(r)), tail(r))
    elif (al_equal(eff, "l.eq") and
        al_eq(xa_air_v_op_tag(a0), sym("imm-i")) and
        al_num_eq(xa_air_v_op_arg1(a0), 0)):
        r = xa_be_wasm_op(a1, vt, None, fx, mc, acc)
        return cons(cons((69 if al_num_eq(vt, 127) else 80), head(r)), tail(r))
    else:
        r = xa_be_wasm_op2(args, vt, fx, mc, acc)
        o64 = xa_be_wasm_str_case(
            eff,
            "l.eq"(81),
            "l.ne"(82),
            "l.lt"(83),
            "l.le"(87),
            "l.gt"(85),
            "l.ge"(89),
            "l.ult"(84),
            "l.ule"(88),
            "l.ugt"(86),
            else_(90)
        )
        o32 = xa_be_wasm_str_case(
            eff,
            "l.eq"(70),
            "l.ne"(71),
            "l.lt"(72),
            "l.le"(76),
            "l.gt"(74),
            "l.ge"(78),
            "l.ult"(73),
            "l.ule"(77),
            "l.ugt"(75),
            else_(79)
        )
        return cons(cons((o32 if al_num_eq(vt, 127) else o64), head(r)), tail(r))

# Push a branch condition (optionally inverted), folding negated treed comparisons and `l.not` directly.
def xa_be_wasm_push_br_cond(cond_op, invert_p, fx, mc, acc):
    tr = (
        xa_be_wasm_tree_of(xa_air_v_op_arg1(cond_op), fx)
        if al_eq(xa_air_v_op_tag(cond_op), sym("var"))
        else None
    )
    top = ("" if (tr is None) else str(xa_air_inst_op(tr)))
    if (al_equal(top, "l.not") and
        al_equal(xa_be_wasm_tyname(xa_air_v_dst_type(head(xa_air_inst_dsts(tr)))), "b1")):
        return xa_be_wasm_push_br_cond(head(xa_air_inst_args(tr)), al_bool((not al_truthy(invert_p))), fx, mc, acc)
    elif (al_equal(top, "l.eq") or
        al_equal(top, "l.ne") or
        al_equal(top, "l.lt") or
        al_equal(top, "l.le") or
        al_equal(top, "l.gt") or
        al_equal(top, "l.ge") or
        al_equal(top, "l.ult") or
        al_equal(top, "l.ule") or
        al_equal(top, "l.ugt") or
        al_equal(top, "l.uge")):
        return xa_be_wasm_push_cmp(top, xa_air_inst_args(tr), invert_p, fx, mc, acc)
    else:
        r = xa_be_wasm_op(cond_op, 127, None, fx, mc, acc)
        return cons((cons(69, head(r)) if al_truthy(invert_p) else head(r)), tail(r))

# Emit a treed single-use pure instruction inline onto the Wasm stack, converted to valtype `want`.
def xa_be_wasm_emit_tree(ins, want, fx, mc, acc):
    op = str(xa_air_inst_op(ins))
    args = xa_air_inst_args(ins)
    d = head(xa_air_inst_dsts(ins))
    dn = xa_air_v_dst_name(d)
    dt = xa_be_wasm_tyname(xa_air_v_dst_type(d))
    res = xa_be_wasm_str_case(
        op,
        "l.add"(xa_be_wasm_push_alu(ins, 124, 106, fx, mc, acc)),
        "l.sub"(xa_be_wasm_push_alu(ins, 125, 107, fx, mc, acc)),
        "l.mul"(xa_be_wasm_push_alu(ins, 126, 108, fx, mc, acc)),
        "l.and"(xa_be_wasm_push_alu(ins, 131, 113, fx, mc, acc)),
        "l.or"(xa_be_wasm_push_alu(ins, 132, 114, fx, mc, acc)),
        "l.xor"(xa_be_wasm_push_alu(ins, 133, 115, fx, mc, acc)),
        ("l.eq"("l.ne", "l.lt", "l.le", "l.gt", "l.ge", "l.ult", "l.ule", "l.ugt", "l.uge"))((lambda r: [head(r), tail(r), 127])(xa_be_wasm_push_cmp(op, args, None, fx, mc, acc))),
        ("l.shl"("l.shr", "l.sar"))(
            (
                lambda r0:
                    (
                        lambda zm:
                            (
                                lambda a1:
                                    (
                                        lambda r1:
                                            (
                                                lambda opc:
                                                    [xa_be_wasm_wrap(dt, cons(opc, head(r1))), tail(r1), 126]
                                            )((134 if al_equal(op, "l.shl") else (136 if al_equal(op, "l.shr") else 135)))
                                    )(xa_be_wasm_op(nth(1, args), 126, None, fx, tail(r0), a1))
                            )(((
                                    cons(173, cons(167, head(r0)))
                                    if al_num_eq(zm, 4294967295)
                                    else cons(131, xa_obj_wasm_i64_const(zm, head(r0)))
                                ) if (al_equal(op, "l.shr") and (not (zm is None))) else (xa_be_wasm_wrap(dt, head(r0)) if (al_equal(op, "l.sar") and (not (zm is None))) else head(r0))))
                    )(xa_be_wasm_zmask(dt))
            )(xa_be_wasm_op(nth(0, args), 126, None, fx, mc, acc))
        ),
        ("l.fadd"("l.fsub", "l.fmul", "l.fdiv"))(
            (
                lambda f32p:
                    (
                        lambda vt:
                            (
                                lambda r:
                                    (
                                        lambda opc:
                                            [cons(opc, head(r)), tail(r), vt]
                                    )(xa_be_wasm_str_case(
                                            op,
                                            "l.fadd"((146 if al_truthy(f32p) else 160)),
                                            "l.fsub"((147 if al_truthy(f32p) else 161)),
                                            "l.fmul"((148 if al_truthy(f32p) else 162)),
                                            else_((149 if al_truthy(f32p) else 163))
                                        ))
                            )(xa_be_wasm_op2(args, vt, fx, mc, acc))
                    )((125 if al_truthy(f32p) else 124))
            )(al_equal(dt, "f32"))
        ),
        ("l.val.bits"("l.ptr.to.i64", "l.i64.to.ptr", "l.val.from.i64", "h.refine"))(
            (
                lambda vt:
                    (lambda r: [head(r), tail(r), vt])(xa_be_wasm_op(head(args), vt, None, fx, mc, acc))
            )(xa_be_wasm_vt(dt))
        ),
        "l.fix.word"(
            (
                lambda r:
                    [
                        (
                            head(r)
                            if (not (xa_air_v_get_attr(xa_air_inst_attrs(ins), "tag0") is None))
                            else cons(131, xa_obj_wasm_i64_const(-8, head(r)))
                        ),
                        tail(r),
                        126
                    ]
            )(xa_be_wasm_op(head(args), 126, None, fx, mc, acc))
        ),
        "l.tag"(
            (
                lambda r:
                    [cons(124, xa_obj_wasm_i64_const(xa_air_v_op_arg1(nth(1, args)), head(r))), tail(r), 126]
            )(xa_be_wasm_op(head(args), 126, None, fx, mc, acc))
        ),
        "l.addr"(
            (
                lambda r:
                    [cons(131, xa_obj_wasm_i64_const(-8, head(r))), tail(r), 126]
            )(xa_be_wasm_op(head(args), 126, None, fx, mc, acc))
        ),
        "l.select"(
            (
                lambda vt:
                    (
                        lambda r0:
                            (
                                lambda r1:
                                    (
                                        lambda r2:
                                            [xa_obj_wasm_select(head(r2)), tail(r2), vt]
                                    )(xa_be_wasm_op(nth(0, args), 127, None, fx, tail(r1), head(r1)))
                            )(xa_be_wasm_op(nth(2, args), vt, None, fx, tail(r0), head(r0)))
                    )(xa_be_wasm_op(nth(1, args), vt, None, fx, mc, acc))
            )(xa_be_wasm_vt(dt))
        ),
        "l.rotr32"(
            (
                lambda r0:
                    (
                        lambda r1:
                            [cons((172 if al_equal(dt, "i32") else 173), cons(120, head(r1))), tail(r1), 126]
                    )(xa_be_wasm_op(nth(1, args), 127, None, fx, tail(r0), head(r0)))
            )(xa_be_wasm_op(nth(0, args), 127, None, fx, mc, acc))
        ),
        "l.alloca"(
            (
                lambda off:
                    [
                        (
                            xa_be_wasm_asm(acc, lget(fx.get("tlow")), op(173))
                            if al_num_eq(off, 0)
                            else xa_be_wasm_asm(acc, lget(fx.get("tlow")), op(173), i64(off), op(124))
                        ),
                        mc,
                        126
                    ]
            )(fx.get("alloca").get(dn))
        ),
        "l.sym.addr"(
            (
                lambda lbl:
                    (
                        lambda fnm:
                            [(xa_be_wasm_addr64(lbl, 0, acc) if (fnm is None) else cons([sym("tslot"), fnm], acc)), mc, 126]
                    )(xa_be_wasm_code_lbl_name(lbl, mc))
            )(str(xa_air_v_op_arg1(head(args))))
        ),
        ("v.add"("v.sub", "v.mul", "v.div", "v.min", "v.max", "v.and", "v.or", "v.xor", "v.cmpeq", "v.cmpgt"))((lambda r: [head(r), tail(r), 123])(xa_be_wasm_push_vbin(ins, op, fx, mc, acc))),
        "v.sqrt"((lambda r: [head(r), tail(r), 123])(xa_be_wasm_push_vsqrt(ins, fx, mc, acc))),
        else_(xa_be_wasm_push_unary(ins, op, fx, mc, acc))
    )
    return cons(xa_be_wasm_conv(nth(2, res), want, nth(0, res)), nth(1, res))

# Count `local.get` (32), `local.set` (33), and `local.tee` (34) occurrences per local in a resolved body.
# local
def xa_be_wasm_peep_count(xs, gc, sc, tc):
    if (xs is None):
        return [gc, sc, tc]
    elif pairp(head(xs)):
        return xa_be_wasm_peep_count(tail(xs), gc, sc, tc)
    elif al_num_eq(head(xs), 32):
        r = xa_obj_wasm_pp_uleb(tail(xs), 0, 1)
        idx = head(r)
        c = gc.get(idx)
        return xa_be_wasm_peep_count(tail(r), map_put(gc, idx, (1 if (c is None) else al_wrap((c + 1)))), sc, tc)
    elif al_num_eq(head(xs), 33):
        r = xa_obj_wasm_pp_uleb(tail(xs), 0, 1)
        idx = head(r)
        c = sc.get(idx)
        return xa_be_wasm_peep_count(tail(r), gc, map_put(sc, idx, (1 if (c is None) else al_wrap((c + 1)))), tc)
    elif al_num_eq(head(xs), 34):
        r = xa_obj_wasm_pp_uleb(tail(xs), 0, 1)
        idx = head(r)
        c = tc.get(idx)
        return xa_be_wasm_peep_count(tail(r), gc, sc, map_put(tc, idx, (1 if (c is None) else al_wrap((c + 1)))))
    else:
        return xa_be_wasm_peep_count(head(xa_obj_wasm_pp_copy_imm(head(xs), tail(xs), None)), gc, sc, tc)

# Wave 2 outlined compact helper stub specs (registered at low indices < 128 for 2-byte calls).
def xa_be_wasm_diet_stub_specs():
    return [
        ["__wasm_pro_nat", ["i32"], None, [127], None],
        ["__wasm_pro_nat_ng", ["i32"], None, [127], None],
        ["__wasm_epi_ssp", ["i32"], None, [127], None],
        ["__wasm_pro_ssp384", None, None, None, None],
        ["__wasm_pro_ssp384_ng", None, None, None, None],
        ["__wasm_epi_ssp384", None, None, None, None],
        ["__wasm_ld32", ["i64"], ["i64"], [126], [126]],
        ["__wasm_ld32_o", ["i64", "i64"], ["i64"], [126, 126], [126]],
        ["__wasm_st32", ["i64", "i64"], None, [126, 126], None],
        ["__wasm_st32_o", ["i64", "i64", "i64"], None, [126, 126, 126], None],
        ["__wasm_ld64_x8", ["i64", "i64", "i64"], ["i64"], [126, 126, 126], [126]],
        ["__wasm_st64_x8", ["i64", "i64", "i64", "i64"], None, [126, 126, 126, 126], None],
        ["__wasm_ld64_x8_11", ["i64", "i64"], ["i64"], [126, 126], [126]],
        ["__wasm_st64_x8_11", ["i64", "i64", "i64"], None, [126, 126, 126], None],
        ["__wasm_ld32_x4", ["i64", "i64", "i64"], ["i64"], [126, 126, 126], [126]],
        ["__wasm_st32_x4", ["i64", "i64", "i64", "i64"], None, [126, 126, 126, 126], None],
        ["__wasm_ld32_x4_11", ["i64", "i64"], ["i64"], [126, 126], [126]],
        ["__wasm_st32_x4_11", ["i64", "i64", "i64"], None, [126, 126, 126], None],
        ["__wasm_ld8u", ["i64"], ["i64"], [126], [126]],
        ["__wasm_ld8u_o", ["i64", "i64"], ["i64"], [126, 126], [126]],
        ["__wasm_ld8_x1_14", ["i64", "i64"], ["i64"], [126, 126], [126]],
        ["__wasm_ld8u_x1_14", ["i64", "i64"], ["i64"], [126, 126], [126]],
        ["__wasm_ld8_x1_11", ["i64", "i64"], ["i64"], [126, 126], [126]],
        ["__wasm_ld8u_x1_11", ["i64", "i64"], ["i64"], [126, 126], [126]],
        ["__wasm_st8_x1_11", ["i64", "i64", "i64"], None, [126, 126, 126], None],
        ["__wasm_st8_x1_19", ["i64", "i64", "i64"], None, [126, 126, 126], None],
        ["__wasm_tag1_ne", ["i64"], ["i32"], [126], [127]],
        ["__wasm_tag1_eq", ["i64"], ["i32"], [126], [127]],
        ["__wasm_tag5_ne", ["i64"], ["i32"], [126], [127]],
        ["__wasm_tag5_eq", ["i64"], ["i32"], [126], [127]],
        ["__wasm_tag2_ne", ["i64"], ["i32"], [126], [127]],
        ["__wasm_tag2_eq", ["i64"], ["i32"], [126], [127]],
        ["__wasm_vec_wr", ["i64"], ["i64"], [126], [126]],
        ["__wasm_shl3_ovf", ["i64"], ["i32", "i64"], [126], [127, 126]],
        ["__wasm_shl3_ok", ["i64"], ["i32", "i64"], [126], [127, 126]],
        ["__wasm_sdiv", ["i64", "i64"], ["i64"], [126, 126], [126]],
        ["__wasm_udiv", ["i64", "i64"], ["i64"], [126, 126], [126]],
        ["__wasm_srem", ["i64", "i64"], ["i64"], [126, 126], [126]],
        ["__wasm_urem", ["i64", "i64"], ["i64"], [126, 126], [126]],
        ["__wasm_f64_to_i64", ["f64"], ["i64"], [124], [126]],
        ["__wasm_memcpy", ["i64", "i64", "i64"], None, [126, 126, 126], None],
        ["__wasm_memset", ["i64", "i32", "i64"], None, [126, 127, 126], None],
        ["__wasm_chk32", ["i64"], ["i32"], [126], [127]],
        ["__wasm_chk32_off", ["i64", "i64"], ["i32"], [126, 126], [127]],
        [
            "rt_wasm_qs_unpack",
            ["i32", "i32", "i32", "i32", "i32", "i32"],
            None,
            [127, 127, 127, 127, 127, 127],
            None
        ],
        ["__wasm_r0", None, ["i64"], None, [126]],
        ["__wasm_r1", None, ["i64"], None, [126]],
        ["__wasm_r2", None, ["i64"], None, [126]],
        ["__wasm_r3", None, ["i64"], None, [126]],
        ["__wasm_r4", None, ["i64"], None, [126]],
        ["__wasm_r5", None, ["i64"], None, [126]],
        ["__wasm_r6", None, ["i64"], None, [126]],
        ["__wasm_r7", None, ["i64"], None, [126]],
        ["__wasm_r8", None, ["i64"], None, [126]],
        ["__wasm_r9", None, ["i64"], None, [126]],
        ["__wasm_r10", None, ["i64"], None, [126]],
        ["__wasm_r11", None, ["i64"], None, [126]],
        ["__wasm_r12", None, ["i64"], None, [126]],
        ["__wasm_r13", None, ["i64"], None, [126]],
        ["__wasm_r14", None, ["i64"], None, [126]],
        ["__wasm_r15", None, ["i64"], None, [126]],
        ["__wasm_w0", ["i64"], None, [126], None],
        ["__wasm_w1", ["i64"], None, [126], None],
        ["__wasm_w2", ["i64"], None, [126], None],
        ["__wasm_w3", ["i64"], None, [126], None],
        ["__wasm_w4", ["i64"], None, [126], None],
        ["__wasm_w5", ["i64"], None, [126], None],
        ["__wasm_w6", ["i64"], None, [126], None],
        ["__wasm_w7", ["i64"], None, [126], None],
        ["__wasm_w8", ["i64"], None, [126], None],
        ["__wasm_w9", ["i64"], None, [126], None],
        ["__wasm_w10", ["i64"], None, [126], None],
        ["__wasm_w11", ["i64"], None, [126], None],
        ["__wasm_w12", ["i64"], None, [126], None],
        ["__wasm_w13", ["i64"], None, [126], None],
        ["__wasm_w14", ["i64"], None, [126], None],
        ["__wasm_w15", ["i64"], None, [126], None],
        ["__wasm_r01", None, ["i64", "i64"], None, [126, 126]],
        ["__wasm_r012", None, ["i64", "i64", "i64"], None, [126, 126, 126]],
        ["__wasm_r23", None, ["i64", "i64"], None, [126, 126]],
        ["__wasm_w01", ["i64", "i64"], None, [126, 126], None],
        ["__wasm_w012", ["i64", "i64", "i64"], None, [126, 126, 126], None],
        ["__wasm_w23", ["i64", "i64"], None, [126, 126], None]
    ]

# Body of outlined shadow-stack root load `__wasm_r<k>` `() -> (i64)`: loads `[$g_tsb + 8*k]`.
# local
def xa_be_wasm_rslot_body(k):
    return [None, xa_be_wasm_asm(None, gget(xa_be_wasm_g_tsb()), mem(41, 3, al_wrap((8 * k))))]

# Body of outlined shadow-stack root store `__wasm_w<k>` `(i64) -> ()`: stores `arg0` to `[$g_tsb + 8*k]`.
# local
def xa_be_wasm_wslot_body(k):
    return [None, xa_be_wasm_asm(None, gget(xa_be_wasm_g_tsb()), lget(0), mem(55, 3, al_wrap((8 * k))))]

# Build map `k -> fidx` for outlined shadow-stack load/store helpers (`__wasm_r0..15` / `__wasm_w0..11`).
def xa_be_wasm_slot_fidx_map(pfx, k, lim, mc, m):
    if (k >= lim):
        return m
    else:
        info = xa_be_wasm_fn_info((pfx + str(k)), mc)
        return xa_be_wasm_slot_fidx_map(pfx, al_wrap((k + 1)), lim, mc, (m if (info is None) else map_put(m, k, nth(0, info))))

# Body of `__wasm_pro_nat` / `__wasm_pro_nat_ng`: `$ssp`-only stack reserve for `N=0, alloca=0, !fp.get` fns.
# local
def xa_be_wasm_pro_nat_body(ng, mc):
    lim = (xa_be_wasm_shadow_lo_mc(mc) if al_truthy(ng) else xa_be_wasm_shadow_soft_mc(mc))
    err = (
        "rt_wasm_stack_trap"
        if (al_truthy(ng) or (xa_be_wasm_fn_info("rt_sb_stack_err", mc) is None))
        else "rt_sb_stack_err"
    )
    return [
        [126],
        xa_be_wasm_asm(
            None,
            gget(xa_be_wasm_g_ssp()),
            lget(0),
            op(173),
            op(125),
            ltee(1),
            i64(lim),
            op(83),
            trap_if(err, mc),
            lget(1),
            gset(xa_be_wasm_g_ssp())
        )
    ]

# Body of 0-arg `__wasm_pro_ssp384` / `__wasm_pro_ssp384_ng`: fixed 384-byte `$ssp` reserve for small `N=0` fns.
# local
def xa_be_wasm_pro_ssp384_body(ng, mc):
    lim = (xa_be_wasm_shadow_lo_mc(mc) if al_truthy(ng) else xa_be_wasm_shadow_soft_mc(mc))
    err = (
        "rt_wasm_stack_trap"
        if (al_truthy(ng) or (xa_be_wasm_fn_info("rt_sb_stack_err", mc) is None))
        else "rt_sb_stack_err"
    )
    return [
        [126],
        xa_be_wasm_asm(
            None,
            gget(xa_be_wasm_g_ssp()),
            i64(384),
            op(125),
            ltee(0),
            i64(lim),
            op(83),
            trap_if(err, mc),
            lget(0),
            gset(xa_be_wasm_g_ssp())
        )
    ]

# Bodies of Wave 2 outlined compact helper stubs (`pro_nat`, `ld32`/`st32`, `x8`/`x4`, `div`/`rem`, `f64_to_i64`, `memcpy`/`memset`).
def xa_be_wasm_diet_stub_body(nm, mc):
    return xa_be_wasm_str_case(
        nm,
        "rt_wasm_qs_unpack"(xa_be_wasm_qs_unpack_body()),
        "__wasm_r0"(xa_be_wasm_rslot_body(0)),
        "__wasm_r1"(xa_be_wasm_rslot_body(1)),
        "__wasm_r2"(xa_be_wasm_rslot_body(2)),
        "__wasm_r3"(xa_be_wasm_rslot_body(3)),
        "__wasm_r4"(xa_be_wasm_rslot_body(4)),
        "__wasm_r5"(xa_be_wasm_rslot_body(5)),
        "__wasm_r6"(xa_be_wasm_rslot_body(6)),
        "__wasm_r7"(xa_be_wasm_rslot_body(7)),
        "__wasm_r8"(xa_be_wasm_rslot_body(8)),
        "__wasm_r9"(xa_be_wasm_rslot_body(9)),
        "__wasm_r10"(xa_be_wasm_rslot_body(10)),
        "__wasm_r11"(xa_be_wasm_rslot_body(11)),
        "__wasm_r12"(xa_be_wasm_rslot_body(12)),
        "__wasm_r13"(xa_be_wasm_rslot_body(13)),
        "__wasm_r14"(xa_be_wasm_rslot_body(14)),
        "__wasm_r15"(xa_be_wasm_rslot_body(15)),
        "__wasm_w0"(xa_be_wasm_wslot_body(0)),
        "__wasm_w1"(xa_be_wasm_wslot_body(1)),
        "__wasm_w2"(xa_be_wasm_wslot_body(2)),
        "__wasm_w3"(xa_be_wasm_wslot_body(3)),
        "__wasm_w4"(xa_be_wasm_wslot_body(4)),
        "__wasm_w5"(xa_be_wasm_wslot_body(5)),
        "__wasm_w6"(xa_be_wasm_wslot_body(6)),
        "__wasm_w7"(xa_be_wasm_wslot_body(7)),
        "__wasm_w8"(xa_be_wasm_wslot_body(8)),
        "__wasm_w9"(xa_be_wasm_wslot_body(9)),
        "__wasm_w10"(xa_be_wasm_wslot_body(10)),
        "__wasm_w11"(xa_be_wasm_wslot_body(11)),
        "__wasm_w12"(xa_be_wasm_wslot_body(12)),
        "__wasm_w13"(xa_be_wasm_wslot_body(13)),
        "__wasm_w14"(xa_be_wasm_wslot_body(14)),
        "__wasm_w15"(xa_be_wasm_wslot_body(15)),
        "__wasm_r01"(xa_be_wasm_rslot2_body(0, 1)),
        "__wasm_r012"(xa_be_wasm_rslot3_body(0, 1, 2)),
        "__wasm_r23"(xa_be_wasm_rslot2_body(2, 3)),
        "__wasm_w01"(xa_be_wasm_wslot2_body(0, 1)),
        "__wasm_w012"(xa_be_wasm_wslot3_body(0, 1, 2)),
        "__wasm_w23"(xa_be_wasm_wslot2_body(2, 3)),
        "__wasm_pro_nat"(xa_be_wasm_pro_nat_body(None, mc)),
        "__wasm_pro_nat_ng"(xa_be_wasm_pro_nat_body(True, mc)),
        "__wasm_epi_ssp"(
            [
                None,
                xa_be_wasm_asm(None, gget(xa_be_wasm_g_ssp()), lget(0), op(173), op(124), gset(xa_be_wasm_g_ssp()))
            ]
        ),
        "__wasm_pro_ssp384"(xa_be_wasm_pro_ssp384_body(None, mc)),
        "__wasm_pro_ssp384_ng"(xa_be_wasm_pro_ssp384_body(True, mc)),
        "__wasm_epi_ssp384"([None, xa_be_wasm_asm(None, gget(xa_be_wasm_g_ssp()), i64(384), op(124), gset(xa_be_wasm_g_ssp()))]),
        "__wasm_ld32"(xa_be_wasm_ld_k_body(0, 4, 52, 2, mc)),
        "__wasm_ld32_o"(xa_be_wasm_ld_o_body(4, 52, 2, mc)),
        "__wasm_st32"(xa_be_wasm_st_k_body(0, 4, 62, 2, mc)),
        "__wasm_st32_o"(xa_be_wasm_st_o_body(4, 62, 2, mc)),
        "__wasm_ld64_x8"(xa_be_wasm_ldx_o_body(3, 8, 41, 3, mc)),
        "__wasm_st64_x8"(xa_be_wasm_stx_o_body(3, 8, 55, 3, mc)),
        "__wasm_ld64_x8_11"(xa_be_wasm_ldx_k_body(3, 11, 8, 41, 3, mc)),
        "__wasm_st64_x8_11"(xa_be_wasm_stx_k_body(3, 11, 8, 55, 3, mc)),
        "__wasm_ld32_x4"(xa_be_wasm_ldx_o_body(2, 4, 52, 2, mc)),
        "__wasm_st32_x4"(xa_be_wasm_stx_o_body(2, 4, 62, 2, mc)),
        "__wasm_ld32_x4_11"(xa_be_wasm_ldx_k_body(2, 11, 4, 52, 2, mc)),
        "__wasm_st32_x4_11"(xa_be_wasm_stx_k_body(2, 11, 4, 62, 2, mc)),
        "__wasm_ld8u"(xa_be_wasm_ld_k_body(0, 1, 49, 0, mc)),
        "__wasm_ld8u_o"(xa_be_wasm_ld_o_body(1, 49, 0, mc)),
        "__wasm_ld8_x1_14"(xa_be_wasm_ldx_k_body(0, 14, 1, 48, 0, mc)),
        "__wasm_ld8u_x1_14"(xa_be_wasm_ldx_k_body(0, 14, 1, 49, 0, mc)),
        "__wasm_ld8_x1_11"(xa_be_wasm_ldx_k_body(0, 11, 1, 48, 0, mc)),
        "__wasm_ld8u_x1_11"(xa_be_wasm_ldx_k_body(0, 11, 1, 49, 0, mc)),
        "__wasm_st8_x1_11"(xa_be_wasm_stx_k_body(0, 11, 1, 60, 0, mc)),
        "__wasm_st8_x1_19"(xa_be_wasm_stx_k_body(0, 19, 1, 60, 0, mc)),
        "__wasm_tag1_ne"(xa_be_wasm_tag_chk_body(1, 82)),
        "__wasm_tag1_eq"(xa_be_wasm_tag_chk_body(1, 81)),
        "__wasm_tag5_ne"(xa_be_wasm_tag_chk_body(5, 82)),
        "__wasm_tag5_eq"(xa_be_wasm_tag_chk_body(5, 81)),
        "__wasm_tag2_ne"(xa_be_wasm_tag_chk_body(2, 82)),
        "__wasm_tag2_eq"(xa_be_wasm_tag_chk_body(2, 81)),
        "__wasm_vec_wr"(xa_be_wasm_vec_wr_body(mc)),
        "__wasm_shl3_ovf"(xa_be_wasm_shl3_chk_body(82)),
        "__wasm_shl3_ok"(xa_be_wasm_shl3_chk_body(81)),
        "__wasm_udiv"([None, xa_be_wasm_asm(None, lget(1), op(80), trap_if("rt_div_zero", mc), lget(0), lget(1), op(128))]),
        "__wasm_urem"([None, xa_be_wasm_asm(None, lget(1), op(80), trap_if("rt_div_zero", mc), lget(0), lget(1), op(130))]),
        "__wasm_sdiv"(
            [
                None,
                xa_be_wasm_asm(
                    None,
                    lget(1),
                    op(80),
                    trap_if("rt_div_zero", mc),
                    lget(1),
                    i64(-1),
                    op(81),
                    if_(126),
                    i64(0),
                    lget(0),
                    op(125),
                    else_(),
                    lget(0),
                    lget(1),
                    op(127),
                    end()
                )
            ]
        ),
        "__wasm_srem"(
            [
                None,
                xa_be_wasm_asm(
                    None,
                    lget(1),
                    op(80),
                    trap_if("rt_div_zero", mc),
                    lget(1),
                    i64(-1),
                    op(81),
                    if_(126),
                    i64(0),
                    else_(),
                    lget(0),
                    lget(1),
                    op(129),
                    end()
                )
            ]
        ),
        "__wasm_f64_to_i64"(
            [
                None,
                xa_be_wasm_asm(
                    None,
                    lget(0),
                    lget(0),
                    op(97),
                    lget(0),
                    f64b(-4332462841530417152),
                    op(102),
                    op(113),
                    lget(0),
                    f64b(4890909195324358656),
                    op(99),
                    op(113),
                    if_(126),
                    lget(0),
                    op(176),
                    else_(),
                    i64(-9223372036854775808),
                    end()
                )
            ]
        ),
        "__wasm_memcpy"(
            [
                [126],
                xa_be_wasm_asm(
                    None,
                    lget(2),
                    i64(0),
                    op(85),
                    if_(64),
                    lget(2),
                    gget(xa_be_wasm_g_memlim()),
                    op(86),
                    trap_if("rt_wasm_oob_trap", mc),
                    gget(xa_be_wasm_g_memlim()),
                    lget(2),
                    op(125),
                    ltee(3),
                    lget(0),
                    i64(4096),
                    op(125),
                    op(84),
                    trap_if("rt_wasm_oob_trap", mc),
                    lget(1),
                    i64(4096),
                    op(125),
                    lget(3),
                    op(86),
                    trap_if("rt_wasm_oob_trap", mc),
                    lget(0),
                    op(167),
                    lget(1),
                    op(167),
                    lget(2),
                    op(167),
                    mcopy(),
                    end()
                )
            ]
        ),
        "__wasm_memset"(
            [
                None,
                xa_be_wasm_asm(
                    None,
                    lget(2),
                    i64(0),
                    op(85),
                    if_(64),
                    lget(2),
                    gget(xa_be_wasm_g_memlim()),
                    op(86),
                    trap_if("rt_wasm_oob_trap", mc),
                    lget(0),
                    i64(4096),
                    op(125),
                    gget(xa_be_wasm_g_memlim()),
                    lget(2),
                    op(125),
                    op(86),
                    trap_if("rt_wasm_oob_trap", mc),
                    lget(0),
                    op(167),
                    lget(1),
                    lget(2),
                    op(167),
                    mfill(),
                    end()
                )
            ]
        ),
        "__wasm_chk32"(
            [
                None,
                xa_be_wasm_asm(
                    None,
                    lget(0),
                    i64(4096),
                    op(125),
                    gget(xa_be_wasm_g_lim(16)),
                    i64(16),
                    op(125),
                    op(86),
                    trap_if("rt_wasm_oob_trap", mc),
                    lget(0),
                    op(167)
                )
            ]
        ),
        "__wasm_chk32_off"(
            [
                None,
                xa_be_wasm_asm(
                    None,
                    lget(0),
                    lget(1),
                    op(125),
                    gget(xa_be_wasm_g_lim(16)),
                    i64(16),
                    op(125),
                    op(86),
                    trap_if("rt_wasm_oob_trap", mc),
                    lget(0),
                    op(167)
                )
            ]
        ),
        else_(raise_err(("xa-be-wasm: no stub body for " + nm)))
    )

# Normalize a division/remainder operand on the Wasm stack to the signed or unsigned width of `dt`.
def xa_be_wasm_divrem_norm(unsigned, dt, zm, acc):
    if (al_truthy(unsigned) and al_truthy(zm)):
        if al_num_eq(zm, 4294967295):
            return cons(173, cons(167, acc))
        else:
            return cons(131, xa_obj_wasm_i64_const(zm, acc))
    elif ((not al_truthy(unsigned)) and al_truthy(zm)):
        return xa_be_wasm_wrap(dt, acc)
    else:
        return acc

# Compact division/remainder lowering: inline constant non-zero divisors (3B), else call 2-byte outlined stub.
def xa_be_wasm_divrem_diet(ins, kind, fx, mc, acc):
    args = xa_air_inst_args(ins)
    d = head(xa_air_inst_dsts(ins))
    dt = xa_be_wasm_tyname(xa_air_v_dst_type(d))
    zm = xa_be_wasm_zmask(dt)
    unsigned = (al_equal(kind, "udiv") or al_equal(kind, "urem"))
    bop = nth(1, args)
    imm_k0 = (xa_air_v_op_arg1(bop) if al_eq(xa_air_v_op_tag(bop), sym("imm-i")) else None)
    imm_k = (None if (not numberp(imm_k0)) else ((imm_k0 % (zm + 1)) if (al_truthy(unsigned) and al_truthy(zm)) else ((imm_k0 % 18446744073709551616) if al_truthy(unsigned) else xa_be_wasm_pconst_wrap(imm_k0, dt))))
    safe_imm = (
        (
            (unsigned if al_truthy(unsigned) else al_bool((not al_num_eq(imm_k, -1))))
            if (not al_num_eq(imm_k, 0))
            else None
        )
        if numberp(imm_k)
        else None
    )
    stub_nm = ("__wasm_" + kind)
    stub_info = xa_be_wasm_fn_info(stub_nm, mc)
    r0 = xa_be_wasm_op(nth(0, args), 126, None, fx, mc, acc)
    a0 = xa_be_wasm_divrem_norm(unsigned, dt, zm, head(r0))
    if al_truthy(safe_imm):
        opc = xa_be_wasm_str_case(kind, "sdiv"(127), "udiv"(128), "srem"(129), else_(130))
        return cons(
            xa_be_wasm_set(
                xa_air_v_dst_name(d),
                126,
                fx,
                xa_be_wasm_wrap(dt, cons(opc, xa_obj_wasm_i64_const(imm_k, a0)))
            ),
            tail(r0)
        )
    elif (not (stub_info is None)):
        r1 = xa_be_wasm_op(bop, 126, None, fx, tail(r0), a0)
        a1 = xa_be_wasm_divrem_norm(unsigned, dt, zm, head(r1))
        return cons(
            xa_be_wasm_set(
                xa_air_v_dst_name(d),
                126,
                fx,
                xa_be_wasm_wrap(dt, xa_obj_wasm_call(nth(0, stub_info), a1))
            ),
            tail(r1)
        )
    else:
        return xa_be_wasm_divrem_fallback(ins, kind, fx, mc, acc)

# Compact `l.loadx` lowering using outlined single-level indexed stubs (`_11`/`_14` fixed-offset and general).
def xa_be_wasm_emit_loadx_diet(ins, fx, mc, acc):
    args = xa_air_inst_args(ins)
    ty = xa_be_wasm_imm_type(args)
    rest = (args if (ty is None) else tail(args))
    d = head(xa_air_inst_dsts(ins))
    dn = xa_air_v_dst_name(d)
    dsk = xa_be_wasm_slot_of(dn, fx)
    a0 = xa_be_wasm_slot_pre(dsk, fx, acc)
    mty = (xa_be_wasm_tyname(xa_air_v_dst_type(d)) if (ty is None) else ty)
    scale = nth(2, rest)
    off = (nth(3, rest) if (xa_list_len(rest) >= 4) else [sym("imm-i"), 0])
    sk = (xa_air_v_op_arg1(scale) if al_eq(xa_air_v_op_tag(scale), sym("imm-i")) else 0)
    ok = (xa_air_v_op_arg1(off) if al_eq(xa_air_v_op_tag(off), sym("imm-i")) else None)
    spec = xa_be_wasm_ldx_spec_stub(mty, sk, ok, mc)
    stub = (None if (not (spec is None)) else xa_be_wasm_ldx_gen_stub(mty, sk, mc))
    if (not (spec is None)):
        r0 = xa_be_wasm_op(nth(0, rest), 126, None, fx, mc, a0)
        r1 = xa_be_wasm_op(nth(1, rest), 126, None, fx, tail(r0), head(r0))
        return cons(xa_be_wasm_set_pre(dn, dsk, 126, fx, xa_obj_wasm_call(nth(0, spec), head(r1))), tail(r1))
    elif (not (stub is None)):
        r0 = xa_be_wasm_op(nth(0, rest), 126, None, fx, mc, a0)
        r1 = xa_be_wasm_op(nth(1, rest), 126, None, fx, tail(r0), head(r0))
        r2 = xa_be_wasm_op(off, 126, None, fx, tail(r1), head(r1))
        return cons(xa_be_wasm_set_pre(dn, dsk, 126, fx, xa_obj_wasm_call(nth(0, stub), head(r2))), tail(r2))
    elif (not (xa_be_wasm_fn_info("__wasm_chk8", mc) is None)):
        r = xa_be_wasm_addrx(nth(0, rest), nth(1, rest), scale, off, xa_be_wasm_mem_width(mty), fx, mc, a0)
        return cons(
            xa_be_wasm_set_pre(dn, dsk, xa_be_wasm_mem_vt(mty), fx, xa_be_wasm_load_ty(mty, head(r))),
            tail(r)
        )
    else:
        r = xa_be_wasm_addrx_b(nth(0, rest), nth(1, rest), scale, off, xa_be_wasm_mem_width(mty), fx, mc, a0)
        return cons(
            xa_be_wasm_set_pre(
                dn,
                dsk,
                xa_be_wasm_mem_vt(mty),
                fx,
                xa_be_wasm_load_ty_o(mty, xa_be_wasm_moff(off), head(r))
            ),
            tail(r)
        )

# Lower l.fcmp (pred a b) producing b1, directly on the stack for simple IEEE predicates and `ord x x`.
def xa_be_wasm_fcmp_diet(ins, fx, mc, acc):
    args = xa_air_inst_args(ins)
    has_pred = (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")))
    p0 = (string_downcase(xa_air_v_op_arg1(head(args))) if al_truthy(has_pred) else "eq")
    pred = xa_be_wasm_str_case(
        p0,
        "=="("eq"),
        "!="("une"),
        "<"("olt"),
        "<="("ole"),
        ">"("ogt"),
        ">="("oge"),
        else_(p0)
    )
    rem = (tail(args) if al_truthy(has_pred) else args)
    f32p = (
        al_equal(xa_be_wasm_opty(nth(0, rem), fx), "f32") or
        al_equal(xa_be_wasm_opty(nth(1, rem), fx), "f32")
    )
    vt = (125 if al_truthy(f32p) else 124)
    o = (-6 if al_truthy(f32p) else 0)
    dn = xa_air_v_dst_name(head(xa_air_inst_dsts(ins)))
    if (al_equal(pred, "eq") or
        al_equal(pred, "oeq") or
        al_equal(pred, "ne") or
        al_equal(pred, "une") or
        al_equal(pred, "lt") or
        al_equal(pred, "olt") or
        al_equal(pred, "gt") or
        al_equal(pred, "ogt") or
        al_equal(pred, "le") or
        al_equal(pred, "ole") or
        al_equal(pred, "ge") or
        al_equal(pred, "oge") or
        al_equal(pred, "ult") or
        al_equal(pred, "ule") or
        al_equal(pred, "ugt") or
        al_equal(pred, "uge")):
        r = xa_be_wasm_op2(rem, vt, fx, mc, acc)
        a2 = xa_be_wasm_str_case(
            pred,
            "eq"("oeq")(cons((97 + o), head(r))),
            "ne"("une")(cons((98 + o), head(r))),
            "lt"("olt")(cons((99 + o), head(r))),
            "gt"("ogt")(cons((100 + o), head(r))),
            "le"("ole")(cons((101 + o), head(r))),
            "ge"("oge")(cons((102 + o), head(r))),
            "ult"(cons(69, cons((102 + o), head(r)))),
            "ule"(cons(69, cons((100 + o), head(r)))),
            "ugt"(cons(69, cons((101 + o), head(r)))),
            else_(cons(69, cons((99 + o), head(r))))
        )
        return cons(xa_be_wasm_set(dn, 127, fx, a2), tail(r))
    elif ((al_equal(pred, "ord") or al_equal(pred, "uno")) and al_equal(nth(0, rem), nth(1, rem))):
        tf = (fx.get("tg") if al_truthy(f32p) else fx.get("tf"))
        r0 = xa_be_wasm_op(nth(0, rem), vt, None, fx, mc, acc)
        a1 = xa_be_wasm_asm(head(r0), ltee(tf), lget(tf), cons(((97 if al_equal(pred, "ord") else 98) + o)))
        return cons(xa_be_wasm_set(dn, 127, fx, a1), tail(r0))
    else:
        tf = (fx.get("tg") if al_truthy(f32p) else fx.get("tf"))
        tf2 = (fx.get("tg2") if al_truthy(f32p) else fx.get("tf2"))
        r0 = xa_be_wasm_op(nth(0, rem), vt, None, fx, mc, acc)
        a0 = xa_obj_wasm_local_set(tf, head(r0))
        r1 = xa_be_wasm_op(nth(1, rem), vt, None, fx, tail(r0), a0)
        a1 = xa_obj_wasm_local_set(tf2, head(r1))
        ord = xa_be_wasm_asm(
            None,
            lget(tf),
            lget(tf),
            cons((97 + o)),
            lget(tf2),
            lget(tf2),
            cons((97 + o)),
            cons(113)
        )
        one = xa_be_wasm_asm(
            None,
            lget(tf),
            lget(tf2),
            cons((99 + o)),
            lget(tf),
            lget(tf2),
            cons((100 + o)),
            cons(114)
        )
        a2 = xa_be_wasm_str_case(
            pred,
            "ord"(xa_be_wasm_acc_append(ord, a1)),
            "uno"(xa_be_wasm_acc_append(cons(69, ord), a1)),
            "one"(xa_be_wasm_acc_append(one, a1)),
            "ueq"(xa_be_wasm_acc_append(cons(69, one), a1)),
            else_(raise_err(("unsupported on wasm32: fcmp predicate " + pred)))
        )
        return cons(xa_be_wasm_set(dn, 127, fx, a2), tail(r1))

# Compact `l.storex` lowering using outlined single-level indexed stubs (`_11`/`_19` fixed-offset and general).
def xa_be_wasm_emit_storex_diet(ins, fx, mc, acc):
    args = xa_air_inst_args(ins)
    ty = xa_be_wasm_imm_type(args)
    rest = (args if (ty is None) else tail(args))
    n = xa_list_len(rest)
    vop = nth(al_wrap((n - 1)), rest)
    scale = nth(2, rest)
    off = (nth(3, rest) if (n >= 5) else [sym("imm-i"), 0])
    mty = (xa_be_wasm_opty(vop, fx) if (ty is None) else ty)
    sk = (xa_air_v_op_arg1(scale) if al_eq(xa_air_v_op_tag(scale), sym("imm-i")) else 0)
    ok = (xa_air_v_op_arg1(off) if al_eq(xa_air_v_op_tag(off), sym("imm-i")) else None)
    spec = xa_be_wasm_stx_spec_stub(mty, sk, ok, mc)
    stub = (None if (not (spec is None)) else xa_be_wasm_stx_gen_stub(mty, sk, mc))
    if (not (spec is None)):
        r0 = xa_be_wasm_op(nth(0, rest), 126, None, fx, mc, acc)
        r1 = xa_be_wasm_op(nth(1, rest), 126, None, fx, tail(r0), head(r0))
        r2 = xa_be_wasm_op(vop, 126, None, fx, tail(r1), head(r1))
        return cons(xa_obj_wasm_call(nth(0, spec), head(r2)), tail(r2))
    elif (not (stub is None)):
        r0 = xa_be_wasm_op(nth(0, rest), 126, None, fx, mc, acc)
        r1 = xa_be_wasm_op(nth(1, rest), 126, None, fx, tail(r0), head(r0))
        r2 = xa_be_wasm_op(off, 126, None, fx, tail(r1), head(r1))
        r3 = xa_be_wasm_op(vop, 126, None, fx, tail(r2), head(r2))
        return cons(xa_obj_wasm_call(nth(0, stub), head(r3)), tail(r3))
    elif (not (xa_be_wasm_fn_info("__wasm_chk8", mc) is None)):
        r0 = xa_be_wasm_addrx(nth(0, rest), nth(1, rest), scale, off, xa_be_wasm_mem_width(mty), fx, mc, acc)
        r1 = xa_be_wasm_op(vop, xa_be_wasm_mem_vt(mty), None, fx, tail(r0), head(r0))
        return cons(xa_be_wasm_store_ty(mty, head(r1)), tail(r1))
    else:
        r0 = xa_be_wasm_addrx_b(nth(0, rest), nth(1, rest), scale, off, xa_be_wasm_mem_width(mty), fx, mc, acc)
        r1 = xa_be_wasm_op(vop, xa_be_wasm_mem_vt(mty), None, fx, tail(r0), head(r0))
        return cons(xa_be_wasm_store_ty_o(mty, xa_be_wasm_moff(off), head(r1)), tail(r1))

# True when a wide vector instruction `ins` uses only ops Wasm32 SIMD128 can lower after 2x128-bit splitting.
# local
def xa_be_wasm_w256_inst_ok_p(ins, valtbl, mc):
    op = str(xa_air_inst_op(ins))
    ds = xa_air_inst_dsts(ins)
    d0 = (head(ds) if pairp(ds) else None)
    dty = (None if (d0 is None) else xa_air_v_dst_type(d0))
    has_w = al_or(xa_be_a64_v_wide_ty_p(dty), lambda: xa_be_a64_v_wide_ops_p(xa_air_inst_args(ins), valtbl))
    if (not al_truthy(has_w)):
        return True
    elif (al_equal(op, "v.div") or al_equal(op, "v.sqrt")):
        return (xa_be_wasm_vfl_p(str(nth(1, dty))) if pairp(dty) else None)
    elif al_equal(op, "v.fma"):
        if (pairp(dty) and al_truthy(xa_be_wasm_vfl_p(str(nth(1, dty))))):
            return al_bool((not (xa_be_wasm_fn_info(xa_be_wasm_fma_helper(al_equal(str(nth(1, dty)), "f32"), None), mc) is None)))
        else:
            return True
    else:
        return True

# Check Wasm32 SIMD128 lowering support across instructions `i..n-1` of one block.
# local
def xa_be_wasm_w256_insts_ok_p(insts, i, n, valtbl, mc):
    if (i >= n):
        return True
    elif al_truthy(xa_be_wasm_w256_inst_ok_p(xa_air_v_inst_at(insts, i), valtbl, mc)):
        return xa_be_wasm_w256_insts_ok_p(insts, al_wrap((i + 1)), n, valtbl, mc)
    else:
        return None

# Check Wasm32 SIMD128 lowering support across all blocks `b..nb-1` before 2x128-bit legalization.
# local
def xa_be_wasm_w256_blks_ok_p(blks, b, nb, valtbl, mc):
    if (b >= nb):
        return True
    else:
        insts = xa_air_blk_insts(xa_air_v_blk_at(blks, b))
        if al_truthy(xa_be_wasm_w256_insts_ok_p(insts, 0, xa_air_v_ninsts(insts), valtbl, mc)):
            return xa_be_wasm_w256_blks_ok_p(blks, al_wrap((b + 1)), nb, valtbl, mc)
        else:
            return None

# Legalize dual-width `lv-avx2` 256-bit arms into 2x128-bit Wasm32 SIMD128 loops via `xa-be-a64-neon-w256-fn`,
# failing closed to `xa-air-opt-lv-avx2-strip-fn` on any unsupported op or malformed select.
def xa_be_wasm_w256_fn(fn, mc):
    if (not al_truthy(xa_air_opt_lv_avx2_p(fn))):
        return fn
    else:
        blks = xa_air_fn_blocks(fn)
        if al_truthy(xa_be_wasm_w256_blks_ok_p(blks, 0, xa_air_v_nblks(blks), xa_air_fn_valtbl(fn), mc)):
            return xa_be_a64_neon_w256_fn(fn)
        else:
            return xa_air_opt_lv_avx2_strip_fn(fn)

# True when operand `op` has an i64-backed Wasm representation suitable for offset+16 matching.
# local
def xa_be_wasm_vpair_i64_op_p(op, lvt):
    tg = xa_air_v_op_tag(op)
    return (
        True
        if al_eq(tg, sym("imm-i"))
        else (
            (lambda v: (al_bool((v is None)) or al_bool(al_num_eq(v, 126))))(lvt.get(xa_air_v_op_arg1(op)))
            if al_eq(tg, sym("var"))
            else None
        )
    )

# Collect same-block `v = l.add off0 (imm-i 16)` definitions of i64 type into `m` (`v -> off0`).
# local
def xa_be_wasm_vpair_blk_add16(insts, i, n, lvt, m):
    if (i >= n):
        return m
    else:
        ins = xa_air_v_inst_at(insts, i)
        op = str(xa_air_inst_op(ins))
        ds = xa_air_inst_dsts(ins)
        args = xa_air_inst_args(ins)
        m1 = (
            (
                lambda a0, a1, dn:
                    (map_put(m, dn, a0) if (al_eq(xa_air_v_op_tag(a1), sym("imm-i")) and
                        al_num_eq(xa_air_v_op_arg1(a1), 16) and
                        al_truthy(xa_be_wasm_vpair_i64_op_p(a0, lvt))) else (map_put(m, dn, a1) if (al_eq(xa_air_v_op_tag(a0), sym("imm-i")) and
                        al_num_eq(xa_air_v_op_arg1(a0), 16) and
                        al_truthy(xa_be_wasm_vpair_i64_op_p(a1, lvt))) else m))
            )(nth(0, args), nth(1, args), xa_air_v_dst_name(head(ds)))
            if (al_equal(op, "l.add") and
                pairp(ds) and
                (tail(ds) is None) and
                al_equal(xa_be_wasm_tyname(xa_air_v_dst_type(head(ds))), "i64") and
                pairp(args) and
                pairp(tail(args)))
            else m
        )
        return xa_be_wasm_vpair_blk_add16(insts, al_wrap((i + 1)), n, lvt, m1)

# True when offset `off1` equals `off0 + 16` via immediate arithmetic or a same-block `add16` definition.
# local
def xa_be_wasm_vpair_off16_p(off0, off1, add16):
    if (al_eq(xa_air_v_op_tag(off0), sym("imm-i")) and al_eq(xa_air_v_op_tag(off1), sym("imm-i"))):
        k0 = xa_air_v_op_arg1(off0)
        k1 = xa_air_v_op_arg1(off1)
        return (
            al_bool((k0 >= -9223372036854775808)) and
            (al_bool((k0 <= 9223372036854775791)) and al_bool(al_num_eq(k1, (k0 + 16))))
        )
    elif al_eq(xa_air_v_op_tag(off1), sym("var")):
        src = add16.get(xa_air_v_op_arg1(off1))
        return (al_bool((not (src is None))) and al_equal(src, off0))
    else:
        return None

# True when consecutive instructions `ins0` and `ins1` form a fusible 2x128-bit `v.load` or `v.store` pair.
# local
def xa_be_wasm_vpair_match_p(ins0, ins1, add16, valtbl):
    op0 = str(xa_air_inst_op(ins0))
    op1 = str(xa_air_inst_op(ins1))
    a0 = xa_air_inst_args(ins0)
    a1 = xa_air_inst_args(ins1)
    if (al_equal(op0, "v.load") and al_equal(op1, "v.load")):
        d0 = head(xa_air_inst_dsts(ins0))
        d1 = head(xa_air_inst_dsts(ins1))
        return (
            (
                (
                    (
                        al_bool((not al_equal(xa_air_v_dst_name(d0), xa_air_v_dst_name(d1))))
                        if al_truthy(xa_be_wasm_v128_ty_p(xa_air_v_dst_type(d1)))
                        else None
                    )
                    if al_truthy(xa_be_wasm_v128_ty_p(xa_air_v_dst_type(d0)))
                    else None
                )
                if al_truthy(xa_be_wasm_vpair_off16_p(nth(2, a0), nth(2, a1), add16))
                else None
            )
            if al_equal(nth(1, a0), nth(1, a1))
            else None
        )
    elif (al_equal(op0, "v.store") and al_equal(op1, "v.store")):
        return (
            (
                (
                    xa_be_wasm_v128_ty_p(xa_air_v_op_type(nth(3, a1), valtbl))
                    if al_truthy(xa_be_wasm_v128_ty_p(xa_air_v_op_type(nth(3, a0), valtbl)))
                    else None
                )
                if al_truthy(xa_be_wasm_vpair_off16_p(nth(2, a0), nth(2, a1), add16))
                else None
            )
            if al_equal(nth(1, a0), nth(1, a1))
            else None
        )
    else:
        return None

# Greedily match adjacent 2x128-bit load/store pairs in block `bi`, recording pair positions and fused `add16` uses.
# local
def xa_be_wasm_vpair_scan_insts(insts, i, n, bi, add16, valtbl, ppos, fused):
    if (i >= n):
        return cons(ppos, fused)
    elif ((al_wrap((i + 1)) < n) and
        al_truthy(xa_be_wasm_vpair_match_p(xa_air_v_inst_at(insts, i), xa_air_v_inst_at(insts, al_wrap((i + 1))), add16, valtbl))):
        off1 = nth(2, xa_air_inst_args(xa_air_v_inst_at(insts, al_wrap((i + 1)))))
        v1 = (xa_air_v_op_arg1(off1) if al_eq(xa_air_v_op_tag(off1), sym("var")) else None)
        fused1 = (
            (lambda c: map_put(fused, v1, (1 if (c is None) else al_wrap((c + 1)))))(fused.get(v1))
            if ((not (v1 is None)) and (not (add16.get(v1) is None)))
            else fused
        )
        return xa_be_wasm_vpair_scan_insts(insts, al_wrap((i + 2)), n, bi, add16, valtbl, map_put(ppos, al_wrap((al_wrap((bi * 4294967296)) + i)), True), fused1)
    else:
        return xa_be_wasm_vpair_scan_insts(insts, al_wrap((i + 1)), n, bi, add16, valtbl, ppos, fused)

# Scan all blocks `bi..nb-1` for paired 2x128-bit accesses, accumulating `(ppos . fused)`.
# local
def xa_be_wasm_vpair_scan_blks(blks, bi, nb, lvt, valtbl, ppos, fused):
    if (bi >= nb):
        return cons(ppos, fused)
    else:
        insts = xa_air_blk_insts(xa_air_v_blk_at(blks, bi))
        n = xa_air_v_ninsts(insts)
        add16 = xa_be_wasm_vpair_blk_add16(insts, 0, n, lvt, {})
        r = xa_be_wasm_vpair_scan_insts(insts, 0, n, bi, add16, valtbl, ppos, fused)
        return xa_be_wasm_vpair_scan_blks(blks, al_wrap((bi + 1)), nb, lvt, valtbl, head(r), tail(r))

# Select `add16` variables whose every use across the function was absorbed into paired `offset=16` accesses.
# local
def xa_be_wasm_vpair_dead(ks, fused, uses, srm, slots, dead):
    if (ks is None):
        return dead
    else:
        k = head(ks)
        ok = (
            al_equal(fused.get(k), uses.get(k)) and
            (al_bool((srm.get(k) is None)) and al_bool((slots.get(k) is None)))
        )
        return xa_be_wasm_vpair_dead(tail(ks), fused, uses, srm, slots, (map_put(dead, k, True) if al_truthy(ok) else dead))

# Plan paired 2x128-bit `v.load`/`v.store` fusion for a function: returns `(cons pair-positions dead-add16-set)`.
def xa_be_wasm_vpair_plan(blks, nb, lvt, valtbl, uses, srm, slots):
    r = xa_be_wasm_vpair_scan_blks(blks, 0, nb, lvt, valtbl, {}, {})
    fused = tail(r)
    return cons(head(r), xa_be_wasm_vpair_dead(map_keys(fused), fused, uses, srm, slots, {}))

# Check a 32-byte vector access span `[base + off, base + off + 32)` once, folding `1..4080` into memarg offsets.
# local
def xa_be_wasm_vmem_addr32(base, off, fx, mc, acc):
    k = (xa_air_v_op_arg1(off) if al_eq(xa_air_v_op_tag(off), sym("imm-i")) else 0)
    ioff = xa_be_wasm_fn_info("__wasm_chk32_off", mc)
    ichk = xa_be_wasm_fn_info("__wasm_chk32", mc)
    if ((not (ioff is None)) and (1 <= k) and (k <= 4080)):
        r = xa_be_wasm_op(base, 126, None, fx, mc, acc)
        return [xa_obj_wasm_call(nth(0, ioff), xa_obj_wasm_i64_const((4096 - k), head(r))), tail(r), k]
    else:
        r0 = xa_be_wasm_op(base, 126, None, fx, mc, acc)
        r1 = (
            r0
            if (al_eq(xa_air_v_op_tag(off), sym("imm-i")) and al_num_eq(xa_air_v_op_arg1(off), 0))
            else (
                lambda r:
                    cons(cons(124, head(r)), tail(r))
            )(xa_be_wasm_op(off, 126, None, fx, tail(r0), head(r0)))
        )
        a = (
            xa_obj_wasm_call(nth(0, ichk), head(r1))
            if (not (ichk is None))
            else xa_be_wasm_chk_addr(32, fx, tail(r1), head(r1))
        )
        return [a, tail(r1), 0]

# True when the 32-byte `vpair` access at instruction key `k0` is proven in-bounds by a hoisted loop preheader.
# local
def xa_be_wasm_vpair_skip_p(k0, fx):
    vp1 = fx.get("vp-skip")
    sp = fx.get("mchk-span")
    vp2 = (None if (sp is None) else sp.get("vp-skip"))
    return (
        (al_bool((not (vp1 is None))) and al_bool((not (vp1.get(k0) is None)))) or
        (al_bool((not (vp2 is None))) and al_bool((not (vp2.get(k0) is None))))
    )

# Emit a fused 2x128-bit `v.load` or `v.store` pair sharing one checked (or preheader-proven) i32 pointer.
def xa_be_wasm_emit_vpair(ins0, ins1, bi, ii, fx, mc, acc):
    op = str(xa_air_inst_op(ins0))
    a0 = xa_air_inst_args(ins0)
    a1 = xa_air_inst_args(ins1)
    ti = fx.get("ti")
    bop = nth(1, a0)
    oop = nth(2, a0)
    skip = fx.get("mchk-skip")
    k0 = al_wrap((al_wrap((bi * 4294967296)) + ii))
    unck = (
        al_bool((not (skip is None))) and
        (al_bool((not (skip.get(k0) is None))) and al_bool((not (skip.get(al_wrap((k0 + 1))) is None))))
    )
    r0 = ((
        lambda rb:
            (
                lambda ro:
                    [xa_obj_wasm_op(106, xa_obj_wasm_op(167, head(ro))), tail(ro), 0]
            )(xa_be_wasm_op(oop, 126, None, fx, tail(rb), xa_obj_wasm_op(167, head(rb))))
    )(xa_be_wasm_op(bop, 126, None, fx, mc, acc)) if al_truthy(xa_be_wasm_vpair_skip_p(k0, fx)) else (xa_be_wasm_vmem_addr_unck(bop, oop, 4080, fx, mc, acc) if al_truthy(unck) else xa_be_wasm_vmem_addr32(bop, oop, fx, mc, acc)))
    mo = nth(2, r0)
    if al_equal(op, "v.load"):
        d0 = xa_air_v_dst_name(head(xa_air_inst_dsts(ins0)))
        d1 = xa_air_v_dst_name(head(xa_air_inst_dsts(ins1)))
        a = (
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
                                                        xa_be_wasm_set(d1, 123, fx, __th_6)
                                                )(xa_be_wasm_load_ty_o("vec", al_wrap((mo + 16)), __th_5))
                                        )(xa_obj_wasm_local_get(ti, __th_4))
                                )(xa_be_wasm_set(d0, 123, fx, __th_3))
                        )(xa_be_wasm_load_ty_o("vec", mo, __th_2))
                )(xa_obj_wasm_local_tee(ti, __th_1))
        )(nth(0, r0))
        return cons(a, nth(1, r0))
    else:
        r1 = xa_be_wasm_op(nth(3, a0), 123, None, fx, nth(1, r0), xa_obj_wasm_local_tee(ti, nth(0, r0)))
        a_st0 = xa_obj_wasm_local_get(ti, xa_be_wasm_store_ty_o("vec", mo, head(r1)))
        r2 = xa_be_wasm_op(nth(3, a1), 123, None, fx, tail(r1), a_st0)
        return cons(xa_be_wasm_store_ty_o("vec", al_wrap((mo + 16)), head(r2)), tail(r2))

# True when every predecessor `p` of loop header `h` is either a forward entry `< h` or the loop body `b`.
# local
def xa_be_wasm_nloop_preds_ok_p(ps, h, b):
    if (ps is None):
        return True
    elif ((head(ps) < h) or al_num_eq(head(ps), b)):
        return xa_be_wasm_nloop_preds_ok_p(tail(ps), h, b)
    else:
        return None

# Detect consecutive 2-block natural loops `(h, h+1)` eligible for a native reducible Wasm `loop ... br 0 ... end`.
# local
def xa_be_wasm_nloops_scan(blks, bidx, preds, h, nb, hdrs, bodies):
    if (al_wrap((h + 1)) >= nb):
        return cons(hdrs, bodies)
    else:
        b = al_wrap((h + 1))
        bh = xa_air_v_blk_at(blks, h)
        bb = xa_air_v_blk_at(blks, b)
        th = xa_air_blk_term(bh)
        tb = xa_air_blk_term(bb)
        ok_t = (
            (
                (
                    (
                        (
                            (
                                (xa_be_wasm_nloop_preds_ok_p(preds.get(h), h, b) if al_equal(preds.get(b), [h]) else None)
                                if al_num_eq(bidx.get(xa_air_v_op_arg1(head(xa_air_term_args(tb)))), h)
                                else None
                            )
                            if al_equal(str(xa_air_term_op(tb)), "jump")
                            else None
                        )
                        if (not (tb is None))
                        else None
                    )
                    if (xa_air_blk_params(bb) is None)
                    else None
                )
                if al_equal(str(xa_air_term_op(th)), "br")
                else None
            )
            if (not (th is None))
            else None
        )
        if (not al_truthy(ok_t)):
            return xa_be_wasm_nloops_scan(blks, bidx, preds, al_wrap((h + 1)), nb, hdrs, bodies)
        else:
            targs = xa_air_term_args(th)
            bt = nth(1, targs)
            bf = nth(2, targs)
            ti = bidx.get(xa_air_v_op_arg1(bt))
            fi = bidx.get(xa_air_v_op_arg1(bf))
            is_t = (
                al_bool(al_num_eq(ti, b)) and
                (al_bool((xa_air_v_op_arg2(bt) is None)) and (al_bool((fi < h)) or al_bool((fi > b))))
            )
            is_f = (
                al_bool(al_num_eq(fi, b)) and
                (al_bool((xa_air_v_op_arg2(bf) is None)) and (al_bool((ti < h)) or al_bool((ti > b))))
            )
            if (al_truthy(is_t) or al_truthy(is_f)):
                return xa_be_wasm_nloops_scan(blks, bidx, preds, al_wrap((h + 2)), nb, map_put(hdrs, h, cons(b, is_t)), map_put(bodies, b, h))
            else:
                return xa_be_wasm_nloops_scan(blks, bidx, preds, al_wrap((h + 1)), nb, hdrs, bodies)

# Plan native reducible 2-block Wasm loops for a function: returns `(cons hdr-map body-map)`.
def xa_be_wasm_nloops(blks, infos, bidx, nb):
    return xa_be_wasm_nloops_scan(blks, bidx, xa_be_wasm_ssync_preds(infos, 0, nb, {}), 0, nb, {}, {})

# Emit the header branch of a native 2-block loop, exiting out of `loop` (depth +1/+2) and falling through to body `h+1`.
def xa_be_wasm_emit_nloop_br(tm, bi, fx, mc, acc):
    args = xa_air_term_args(tm)
    c0 = nth(0, args)
    bt = nth(1, args)
    bf = nth(2, args)
    body_is_t = tail(fx.get("nloop-hdr").get(bi))
    ex = (bf if al_truthy(body_is_t) else bt)
    j = xa_be_wasm_edge_idx(ex, fx)
    if ((j > bi) and (xa_air_v_op_arg2(ex) is None)):
        r0 = xa_be_wasm_push_br_cond(c0, body_is_t, fx, mc, acc)
        return cons(xa_be_wasm_brif(ex, bi, 1, fx, head(r0)), tail(r0))
    else:
        r0 = xa_be_wasm_push_br_cond(c0, body_is_t, fx, mc, acc)
        r1 = xa_be_wasm_edge(ex, bi, 2, fx, tail(r0), xa_obj_wasm_if(64, head(r0)))
        return cons(xa_obj_wasm_end(head(r1)), tail(r1))

# Emit the back-edge jump of a native 2-block loop body directly to its enclosing `loop` (`br 0`).
def xa_be_wasm_emit_nloop_back(tm, h, fx, mc, acc):
    r = xa_be_wasm_edge_copy(head(xa_air_term_args(tm)), h, fx, mc, acc)
    return cons(xa_obj_wasm_br(0, head(r)), tail(r))

# True when forward Wasm byte list `bs` contains contiguous 4-byte sequence `(b0 b1 b2 b3)`.
# local
def xa_be_wasm_bytes_has4_p(bs, b0, b1, b2, b3):
    if ((bs is None) or
        (tail(bs) is None) or
        (tail(tail(bs)) is None) or
        (tail(tail(tail(bs))) is None)):
        return None
    elif (al_equal(nth(0, bs), b0) and
        al_equal(nth(1, bs), b1) and
        al_equal(nth(2, bs), b2) and
        al_equal(nth(3, bs), b3)):
        return True
    else:
        return xa_be_wasm_bytes_has4_p(tail(bs), b0, b1, b2, b3)

# True when forward Wasm byte list `bs` contains contiguous 3-byte sequence `(b0 b1 b2)`.
# local
def xa_be_wasm_bytes_has3_p(bs, b0, b1, b2):
    if ((bs is None) or (tail(bs) is None) or (tail(tail(bs)) is None)):
        return None
    elif (al_equal(nth(0, bs), b0) and al_equal(nth(1, bs), b1) and al_equal(nth(2, bs), b2)):
        return True
    else:
        return xa_be_wasm_bytes_has3_p(tail(bs), b0, b1, b2)

# Minimal `f32` `v.div` + `v.sqrt` AIR-L module verifying `f32x4.div` (231) and `f32x4.sqrt` (227) emission.
# local
def xa_be_wasm_f32_divsqrt_src():
    return ("(air-module wasm_f32_ds\n" + "  (func f32_ds ((d val ((kind f32-vec))) (a val ((kind f32-vec))) (b val ((kind f32-vec)))) -> (val)\n" + "    (attrs (effects read write) loop-opt)\n" + "    (block entry ((d val ((kind f32-vec))) (a val ((kind f32-vec))) (b val ((kind f32-vec))))\n" + "      (= (va (vec f32 4)) (v.load (type (vec f32 4)) a (i 11)))\n" + "      (= (vb (vec f32 4)) (v.load (type (vec f32 4)) b (i 11)))\n" + "      (= (vs (vec f32 4)) (v.sqrt va))\n" + "      (= (vr (vec f32 4)) (v.div vs vb))\n" + "      (v.store (type (vec f32 4)) d (i 11) vr)\n" + "      (ret d))))\n")

# Minimal dual-width `lv-avx2` f64 add map fixture for `xa-be-wasm-w256-selftest`.
# local
def xa_be_wasm_w256_st_src():
    return ("(air-module wasm_w256\n" + "  (func w256_add ((d val ((kind f64-vec))) (a val ((kind f64-vec))) (b val ((kind f64-vec))) (n i64)) -> (val)\n" + "    (attrs (effects read write div sync) loop-opt)\n" + "    (block entry ((d val ((kind f64-vec))) (a val ((kind f64-vec))) (b val ((kind f64-vec))) (n i64))\n" + "      (= (l4 i64) (l.sub n (i 4))) (= (l2 i64) (l.sub n (i 2))) (jump sel))\n" + "    (block sel () (attrs lv-avx2) (= (hx b1) (l.cpu.has (sym avx2-fma))) (br hx (h4 (i 0)) (h2 (i 0))))\n" + "    (block h4 ((i4 i64)) (attrs loop-header) (= (c4 b1) (l.le i4 l4)) (br c4 b4 vz))\n" + "    (block b4 () (= (s4 i64) (l.shl i4 (i 3))) (= (o4 i64) (l.add s4 (i 11)))\n" + "      (= (va (vec f64 4)) (v.load (type (vec f64 4)) a o4)) (= (vb (vec f64 4)) (v.load (type (vec f64 4)) b o4))\n" + "      (= (vr (vec f64 4)) (v.add va vb)) (v.store (type (vec f64 4)) d o4 vr) (= (n4 i64) (l.add i4 (i 4))) (jump h4 n4))\n" + "    (block vz () (v.zeroupper) (jump done i4))\n" + "    (block h2 ((i2 i64)) (attrs loop-header) (= (c2 b1) (l.le i2 l2)) (br c2 b2 (done i2)))\n" + "    (block b2 () (= (s2 i64) (l.shl i2 (i 3))) (= (o2 i64) (l.add s2 (i 11)))\n" + "      (= (va2 (vec f64 2)) (v.load (type (vec f64 2)) a o2)) (= (vb2 (vec f64 2)) (v.load (type (vec f64 2)) b o2))\n" + "      (= (vr2 (vec f64 2)) (v.add va2 vb2)) (v.store (type (vec f64 2)) d o2 vr2) (= (n2 i64) (l.add i2 (i 2))) (jump h2 n2))\n" + "    (block done ((ix i64)) (ret d))))\n")

# Mismatched-exit `lv-avx2` fixture (`vz` exits to `done`, `h2` exits to `done2`): must fail closed to 128-bit strip.
# local
def xa_be_wasm_w256_bad_src():
    return ("(air-module wasm_w256_bad\n" + "  (func w256_bad ((d val ((kind f64-vec))) (a val ((kind f64-vec))) (n i64)) -> (val)\n" + "    (attrs (effects read write div sync) loop-opt)\n" + "    (block entry ((d val ((kind f64-vec))) (a val ((kind f64-vec))) (n i64))\n" + "      (= (l4 i64) (l.sub n (i 4))) (= (l2 i64) (l.sub n (i 2))) (jump sel))\n" + "    (block sel () (attrs lv-avx2) (= (hx b1) (l.cpu.has (sym avx2-fma))) (br hx (h4 (i 0)) (h2 (i 0))))\n" + "    (block h4 ((i4 i64)) (attrs loop-header) (= (c4 b1) (l.le i4 l4)) (br c4 b4 vz))\n" + "    (block b4 () (= (s4 i64) (l.shl i4 (i 3))) (= (o4 i64) (l.add s4 (i 11)))\n" + "      (= (va (vec f64 4)) (v.load (type (vec f64 4)) a o4)) (v.store (type (vec f64 4)) d o4 va) (= (n4 i64) (l.add i4 (i 4))) (jump h4 n4))\n" + "    (block vz () (v.zeroupper) (jump done i4))\n" + "    (block h2 ((i2 i64)) (attrs loop-header) (= (c2 b1) (l.le i2 l2)) (br c2 b2 (done2 i2)))\n" + "    (block b2 () (= (s2 i64) (l.shl i2 (i 3))) (= (o2 i64) (l.add s2 (i 11)))\n" + "      (= (va2 (vec f64 2)) (v.load (type (vec f64 2)) a o2)) (v.store (type (vec f64 2)) d o2 va2) (= (n2 i64) (l.add i2 (i 2))) (jump h2 n2))\n" + "    (block done ((ix i64)) (ret d))\n" + "    (block done2 ((iy i64)) (ret a))))\n")

# Unit self-test for Wasm32 2x128-bit SIMD128 legalization, `offset=16` fusion, fail-closed bad-exit, and f32 div/sqrt.
def xa_be_wasm_w256_selftest():
    infos = map_put(map_put(map_put(map_put({}, "rt_wasm_oob_trap", [0]), "__wasm_chk16", [1]), "__wasm_chk32", [2]), "__wasm_chk32_off", [3])
    mc = map_put(map_put({}, "nogc", {}), "fns", infos)
    pr = xa_air_parse_str(xa_be_wasm_w256_st_src())
    fn0 = (head(xa_air_mod_funcs(tail(pr))) if al_truthy(head(pr)) else None)
    fn1 = (None if (fn0 is None) else xa_be_wasm_w256_fn(fn0, mc))
    rec = (None if (fn1 is None) else head(xa_be_wasm_compile_fn(fn0, None, None, None, mc)))
    body = (None if (rec is None) else reverse(nth(4, rec)))
    has_ld16 = xa_be_wasm_bytes_has4_p(body, 253, 0, 4, 16)
    has_st16 = xa_be_wasm_bytes_has4_p(body, 253, 11, 4, 16)
    has_nloop = xa_be_wasm_bytes_has3_p(body, 12, 0, 11)
    bpr = xa_air_parse_str(xa_be_wasm_w256_bad_src())
    bfn0 = (head(xa_air_mod_funcs(tail(bpr))) if al_truthy(head(bpr)) else None)
    bfn1 = (None if (bfn0 is None) else xa_be_wasm_w256_fn(bfn0, mc))
    bad_ok = (
        al_bool((not (bfn1 is None))) and
        (
            al_bool((not al_truthy(xa_air_opt_lv_avx2_p(bfn1)))) and
            al_bool((xa_air_fn_blkidx(bfn1).get("h4") is None))
        )
    )
    dpr = xa_air_parse_str(xa_be_wasm_f32_divsqrt_src())
    dfn0 = (head(xa_air_mod_funcs(tail(dpr))) if al_truthy(head(dpr)) else None)
    drec = (None if (dfn0 is None) else head(xa_be_wasm_compile_fn(dfn0, None, None, None, mc)))
    dbody = (None if (drec is None) else reverse(nth(4, drec)))
    has_f32_sqrt = xa_be_wasm_bytes_has3_p(dbody, 253, 227, 1)
    has_f32_div = xa_be_wasm_bytes_has3_p(dbody, 253, 231, 1)
    ok = (
        (
            (
                (
                    (
                        ((has_f32_div if al_truthy(has_f32_sqrt) else None) if al_truthy(bad_ok) else None)
                        if al_truthy(has_nloop)
                        else None
                    )
                    if al_truthy(has_st16)
                    else None
                )
                if al_truthy(has_ld16)
                else None
            )
            if (not al_truthy(xa_air_opt_lv_avx2_p(fn1)))
            else None
        )
        if (not (fn1 is None))
        else None
    )
    if al_truthy(ok):
        return True
    else:
        raise RuntimeError(("wasm-w256 selftest: " + format_sexp(
    [
        sym("ld16"),
        has_ld16,
        sym("st16"),
        has_st16,
        sym("nloop"),
        has_nloop,
        sym("bad"),
        bad_ok,
        sym("f32-sqrt"),
        has_f32_sqrt,
        sym("f32-div"),
        has_f32_div
    ]
)))

# CLI entry point for `xa-be-wasm-w256-selftest` (`--call xa-be-wasm-w256-selftest-cli`).
# !caps: !io
def xa_be_wasm_w256_selftest_cli():
    xa_be_wasm_w256_selftest()
    print("[PASS] wasm32 2x128 SIMD128 legalization, offset=16 fusion, native loop, bad-exit & f32 div/sqrt")
    return 0

# Count SSA var uses in operand worklist `stk` into map `uc` (100% tail-recursive).
# local
def xa_be_wasm_gd_use_ops(stk, uc):
    if (not pairp(stk)):
        return uc
    else:
        x = head(stk)
        rem = tail(stk)
        if (not pairp(x)):
            return xa_be_wasm_gd_use_ops(rem, uc)
        elif al_eq(head(x), sym("var")):
            vn = nth(1, x)
            c = uc.get(vn)
            return xa_be_wasm_gd_use_ops(rem, map_put(uc, vn, (1 if (c is None) else al_wrap((c + 1)))))
        elif al_eq(head(x), sym("blk-ref")):
            return xa_be_wasm_gd_use_ops(cons(nth(2, x), rem), uc)
        elif symbolp(head(x)):
            return xa_be_wasm_gd_use_ops(cons(tail(x), rem), uc)
        else:
            return xa_be_wasm_gd_use_ops(cons(head(x), cons(tail(x), rem)), uc)

# Count SSA var uses across instructions `i..n-1` into map `uc`.
# local
def xa_be_wasm_gd_use_insts(insts, i, n, uc):
    if (i >= n):
        return uc
    else:
        return xa_be_wasm_gd_use_insts(insts, al_wrap((i + 1)), n, xa_be_wasm_gd_use_ops(xa_air_inst_args(xa_air_v_inst_at(insts, i)), uc))

# Count SSA var uses and build `bmap` (`blk-name -> blk`) across `blks[bi..nb-1]`.
def xa_be_wasm_gd_scan_blks(blks, bi, nb, bmap, uc):
    if (bi >= nb):
        return cons(bmap, uc)
    else:
        b = xa_air_v_blk_at(blks, bi)
        insts = xa_air_blk_insts(b)
        uc1 = xa_be_wasm_gd_use_insts(insts, 0, xa_air_v_ninsts(insts), uc)
        tm = xa_air_blk_term(b)
        uc2 = (uc1 if (tm is None) else xa_be_wasm_gd_use_ops(xa_air_term_args(tm), uc1))
        return xa_be_wasm_gd_scan_blks(blks, al_wrap((bi + 1)), nb, map_put(bmap, xa_air_blk_name(b), b), uc2)

# Return single destination var name of instruction `ins`, or nil.
def xa_be_wasm_gd_dst(ins):
    ds = xa_air_inst_dsts(ins)
    if (pairp(ds) and (tail(ds) is None)):
        return xa_air_v_dst_name(head(ds))
    else:
        return None

# True when `dm[dlbl]` is the canonical `"Runtime type error\n"` string.
# local
def xa_be_wasm_gd_is_rtype_err_p(dlbl, dm):
    e = (None if (dm is None) else dm.get(dlbl))
    return (pairp(e) and (al_equal(nth(0, e), "string") and al_equal(nth(1, e), "Runtime type error\n")))

# Return `(list v bv av cv K)` if `insts[ni-3..ni-1]` is `(l.val.bits v) / (l.and bv 7) / (l.eq av K)`, else nil.
def xa_be_wasm_gd_tag_tail(insts, ni):
    if (ni < 3):
        return None
    else:
        i0 = xa_air_v_inst_at(insts, al_wrap((ni - 3)))
        i1 = xa_air_v_inst_at(insts, al_wrap((ni - 2)))
        i2 = xa_air_v_inst_at(insts, al_wrap((ni - 1)))
        bv = xa_be_wasm_gd_dst(i0)
        av = xa_be_wasm_gd_dst(i1)
        cv = xa_be_wasm_gd_dst(i2)
        a0 = xa_air_inst_args(i0)
        a1 = xa_air_inst_args(i1)
        a2 = xa_air_inst_args(i2)
        if (al_truthy(bv) and
            al_truthy(av) and
            al_truthy(cv) and
            al_equal(str(xa_air_inst_op(i0)), "l.val.bits") and
            pairp(a0) and
            al_eq(xa_air_v_op_tag(head(a0)), sym("var")) and
            al_equal(str(xa_air_inst_op(i1)), "l.and") and
            al_num_eq(xa_list_len(a1), 2) and
            al_eq(xa_air_v_op_tag(nth(0, a1)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(0, a1)), bv) and
            al_eq(xa_air_v_op_tag(nth(1, a1)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(1, a1)), 7) and
            al_equal(str(xa_air_inst_op(i2)), "l.eq") and
            al_num_eq(xa_list_len(a2), 2) and
            al_eq(xa_air_v_op_tag(nth(0, a2)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(0, a2)), av) and
            al_eq(xa_air_v_op_tag(nth(1, a2)), sym("imm-i"))):
            return [xa_air_v_op_arg1(head(a0)), bv, av, cv, xa_air_v_op_arg1(nth(1, a2))]
        else:
            return None

# Return `imm-data` label if `eb` is a 0-param non-handler block doing `h.const (imm-data K)` + `trap user_str`, else nil.
def xa_be_wasm_gd_err_str(eb):
    if ((eb is None) or
        pairp(xa_air_blk_params(eb)) or
        al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(eb), "handler"))):
        return None
    else:
        is_ = xa_air_blk_insts(eb)
        tm = xa_air_blk_term(eb)
        if (al_num_eq(xa_air_v_ninsts(is_), 1) and
            (not (tm is None)) and
            al_equal(str(xa_air_term_op(tm)), "trap")):
            i0 = xa_air_v_inst_at(is_, 0)
            dn = xa_be_wasm_gd_dst(i0)
            a0 = xa_air_inst_args(i0)
            ta = xa_air_term_args(tm)
            if (al_truthy(dn) and
                al_equal(str(xa_air_inst_op(i0)), "h.const") and
                pairp(a0) and
                al_eq(xa_air_v_op_tag(head(a0)), sym("imm-data")) and
                al_num_eq(xa_list_len(ta), 2) and
                al_equal(str(xa_air_v_op_arg1(nth(0, ta))), "user_str") and
                al_eq(xa_air_v_op_tag(nth(1, ta)), sym("var")) and
                al_equal(xa_air_v_op_arg1(nth(1, ta)), dn)):
                return xa_air_v_op_arg1(head(a0))
            else:
                return None
        else:
            return None

# True when `blk` is a 0-param non-handler block with 0 instructions whose terminator is `(jump (blk-ref tgt nil))`.
# local
def xa_be_wasm_gd_jump_only_p(blk, tgt):
    return (
        (
            (
                (
                    (
                        lambda tm:
                            (
                                lambda ta:
                                    (
                                        al_bool(al_num_eq(xa_list_len(ta), 1)) and
                                        (
                                            al_eq(head(head(ta)), sym("blk-ref")) and
                                            (al_equal(nth(1, head(ta)), tgt) and al_bool((nth(2, head(ta)) is None)))
                                        )
                                    )
                            )((
                                    xa_air_term_args(tm)
                                    if ((not (tm is None)) and al_equal(str(xa_air_term_op(tm)), "jump"))
                                    else None
                                ))
                    )(xa_air_blk_term(blk))
                    if al_num_eq(xa_air_v_ninsts(xa_air_blk_insts(blk)), 0)
                    else None
                )
                if (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")))
                else None
            )
            if (xa_air_blk_params(blk) is None)
            else None
        )
        if (not (blk is None))
        else None
    )

# Return `b_len_name` if `b_sub` is the exact `sub == 104` guard for `v` -> `err` (accepting `-O2` direct collapse,
# `-O1` post-CFG-collapse `b_s152 -> (jump err)`, or legacy `b_s120 -> b_s152` chains), else nil.
# local
def xa_be_wasm_gd_match_sub104(b_sub, v, err, bmap, uc):
    if ((b_sub is None) or
        pairp(xa_air_blk_params(b_sub)) or
        al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(b_sub), "handler")) or
        (not al_num_eq(xa_air_v_ninsts(xa_air_blk_insts(b_sub)), 3))):
        return None
    else:
        is_ = xa_air_blk_insts(b_sub)
        tm = xa_air_blk_term(b_sub)
        i0 = xa_air_v_inst_at(is_, 0)
        i1 = xa_air_v_inst_at(is_, 1)
        i2 = xa_air_v_inst_at(is_, 2)
        hv = xa_be_wasm_gd_dst(i0)
        sv = xa_be_wasm_gd_dst(i1)
        c1 = xa_be_wasm_gd_dst(i2)
        a0 = xa_air_inst_args(i0)
        a1 = xa_air_inst_args(i1)
        a2 = xa_air_inst_args(i2)
        ta = (
            xa_air_term_args(tm)
            if ((not (tm is None)) and al_equal(str(xa_air_term_op(tm)), "br"))
            else None
        )
        svu = (0 if (sv is None) else uc.get(sv))
        if (al_truthy(hv) and
            al_truthy(sv) and
            al_truthy(c1) and
            al_equal(uc.get(hv), 1) and
            al_equal(uc.get(c1), 1) and
            al_equal(str(xa_air_inst_op(i0)), "l.load") and
            al_num_eq(xa_list_len(a0), 3) and
            al_equal(xa_air_v_op_arg1(nth(0, a0)), "i64") and
            al_eq(xa_air_v_op_tag(nth(1, a0)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(1, a0)), v) and
            al_eq(xa_air_v_op_tag(nth(2, a0)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(2, a0)), -5) and
            al_equal(str(xa_air_inst_op(i1)), "l.and") and
            al_num_eq(xa_list_len(a1), 2) and
            al_eq(xa_air_v_op_tag(nth(0, a1)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(0, a1)), hv) and
            al_eq(xa_air_v_op_tag(nth(1, a1)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(1, a1)), 248) and
            al_equal(str(xa_air_inst_op(i2)), "l.eq") and
            al_num_eq(xa_list_len(a2), 2) and
            al_eq(xa_air_v_op_tag(nth(0, a2)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(0, a2)), sv) and
            al_eq(xa_air_v_op_tag(nth(1, a2)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(1, a2)), 104) and
            al_num_eq(xa_list_len(ta), 3) and
            al_eq(xa_air_v_op_tag(nth(0, ta)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(0, ta)), c1) and
            (nth(2, nth(1, ta)) is None) and
            (nth(2, nth(2, ta)) is None)):
            ok_nm = nth(1, nth(1, ta))
            f1 = nth(1, nth(2, ta))
            if (al_equal(svu, 1) and
                (al_equal(f1, err) or al_truthy(xa_be_wasm_gd_jump_only_p(bmap.get(f1), err)))):
                return ok_nm
            elif (al_equal(svu, 2) or al_equal(svu, 3)):
                b120 = bmap.get(f1)
                if ((not (b120 is None)) and
                    (xa_air_blk_params(b120) is None) and
                    (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(b120), "handler"))) and
                    al_num_eq(xa_air_v_ninsts(xa_air_blk_insts(b120)), 1) and
                    (not (xa_air_blk_term(b120) is None))):
                    j0 = xa_air_v_inst_at(xa_air_blk_insts(b120), 0)
                    c2 = xa_be_wasm_gd_dst(j0)
                    ja = xa_air_inst_args(j0)
                    jtm = xa_air_blk_term(b120)
                    jop = str(xa_air_term_op(jtm))
                    jta = xa_air_term_args(jtm)
                    eq120 = (
                        (
                            al_equal(str(xa_air_inst_op(j0)), "l.eq") and
                            (
                                al_bool(al_num_eq(xa_list_len(ja), 2)) and
                                (
                                    al_eq(xa_air_v_op_tag(nth(0, ja)), sym("var")) and
                                    (
                                        al_equal(xa_air_v_op_arg1(nth(0, ja)), sv) and
                                        (
                                            al_eq(xa_air_v_op_tag(nth(1, ja)), sym("imm-i")) and
                                            al_equal(xa_air_v_op_arg1(nth(1, ja)), 120)
                                        )
                                    )
                                )
                            )
                        )
                        if al_truthy(c2)
                        else None
                    )
                    jmp_err = (
                        (
                            al_equal(svu, 2) and
                            (
                                al_bool((uc.get(c2) is None)) and
                                (
                                    al_equal(jop, "jump") and
                                    (
                                        al_bool(al_num_eq(xa_list_len(jta), 1)) and
                                        (
                                            al_eq(head(head(jta)), sym("blk-ref")) and
                                            (al_equal(nth(1, head(jta)), err) and al_bool((nth(2, head(jta)) is None)))
                                        )
                                    )
                                )
                            )
                        )
                        if al_truthy(eq120)
                        else None
                    )
                    f2 = (
                        nth(1, nth(2, jta))
                        if (al_truthy(eq120) and
                            al_equal(uc.get(c2), 1) and
                            al_equal(jop, "br") and
                            al_num_eq(xa_list_len(jta), 3) and
                            al_eq(xa_air_v_op_tag(nth(0, jta)), sym("var")) and
                            al_equal(xa_air_v_op_arg1(nth(0, jta)), c2) and
                            al_equal(nth(1, nth(1, jta)), err) and
                            (nth(2, nth(1, jta)) is None) and
                            (nth(2, nth(2, jta)) is None))
                        else None
                    )
                    if al_truthy(jmp_err):
                        return ok_nm
                    elif (f2 is None):
                        return None
                    elif al_equal(svu, 2):
                        if (al_equal(f2, err) or al_truthy(xa_be_wasm_gd_jump_only_p(bmap.get(f2), err))):
                            return ok_nm
                        else:
                            return None
                    else:
                        b152 = bmap.get(f2)
                        if ((not (b152 is None)) and
                            (xa_air_blk_params(b152) is None) and
                            (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(b152), "handler"))) and
                            al_num_eq(xa_air_v_ninsts(xa_air_blk_insts(b152)), 1) and
                            al_equal(str(xa_air_term_op(xa_air_blk_term(b152))), "br")):
                            k0 = xa_air_v_inst_at(xa_air_blk_insts(b152), 0)
                            c3 = xa_be_wasm_gd_dst(k0)
                            ka = xa_air_inst_args(k0)
                            kta = xa_air_term_args(xa_air_blk_term(b152))
                            if (al_truthy(c3) and
                                al_equal(uc.get(c3), 1) and
                                al_equal(str(xa_air_inst_op(k0)), "l.eq") and
                                al_num_eq(xa_list_len(ka), 2) and
                                al_eq(xa_air_v_op_tag(nth(0, ka)), sym("var")) and
                                al_equal(xa_air_v_op_arg1(nth(0, ka)), sv) and
                                al_eq(xa_air_v_op_tag(nth(1, ka)), sym("imm-i")) and
                                al_equal(xa_air_v_op_arg1(nth(1, ka)), 152) and
                                al_num_eq(xa_list_len(kta), 3) and
                                al_eq(xa_air_v_op_tag(nth(0, kta)), sym("var")) and
                                al_equal(xa_air_v_op_arg1(nth(0, kta)), c3) and
                                al_equal(nth(1, nth(1, kta)), err) and
                                (nth(2, nth(1, kta)) is None) and
                                al_equal(nth(1, nth(2, kta)), err) and
                                (nth(2, nth(2, kta)) is None)):
                                return ok_nm
                            else:
                                return None
                        else:
                            return None
                else:
                    return None
            else:
                return None
        else:
            return None

# Match struct guard tail `(b_len -> b_tag -> ok)` for `v` and `err` (supporting both `l.shl 3 + l.eq` and `-O2`
# strength-reduced unshifted `l.eq`); return `(list len_fx sym ok)` or nil.
# local
def xa_be_wasm_gd_match_struct(b_len, v, err, bmap, uc):
    ni = (
        -1
        if ((b_len is None) or
            pairp(xa_air_blk_params(b_len)) or
            al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(b_len), "handler")))
        else xa_air_v_ninsts(xa_air_blk_insts(b_len))
    )
    if ((not al_num_eq(ni, 3)) and (not al_num_eq(ni, 2))):
        return None
    else:
        is_ = xa_air_blk_insts(b_len)
        tm = xa_air_blk_term(b_len)
        i0 = xa_air_v_inst_at(is_, 0)
        a0 = xa_air_inst_args(i0)
        lv = xa_be_wasm_gd_dst(i0)
        ta = (
            xa_air_term_args(tm)
            if ((not (tm is None)) and al_equal(str(xa_air_term_op(tm)), "br"))
            else None
        )
        len_fx = (
            (
                (
                    lambda i1:
                        (
                            lambda i2:
                                (
                                    lambda lfx:
                                        (
                                            lambda cl:
                                                (
                                                    lambda a1:
                                                        (
                                                            lambda a2:
                                                                (
                                                                    (lambda c: (c if (numberp(c) and (not f64p(c))) else None))(xa_air_v_op_arg1(nth(1, a2)))
                                                                    if (al_truthy(lfx) and
                                                                        al_truthy(cl) and
                                                                        al_equal(uc.get(lfx), 1) and
                                                                        al_equal(uc.get(cl), 1) and
                                                                        al_equal(str(xa_air_inst_op(i1)), "l.shl") and
                                                                        al_num_eq(xa_list_len(a1), 2) and
                                                                        al_eq(xa_air_v_op_tag(nth(0, a1)), sym("var")) and
                                                                        al_equal(xa_air_v_op_arg1(nth(0, a1)), lv) and
                                                                        al_eq(xa_air_v_op_tag(nth(1, a1)), sym("imm-i")) and
                                                                        al_equal(xa_air_v_op_arg1(nth(1, a1)), 3) and
                                                                        al_equal(str(xa_air_inst_op(i2)), "l.eq") and
                                                                        al_num_eq(xa_list_len(a2), 2) and
                                                                        al_eq(xa_air_v_op_tag(nth(0, a2)), sym("var")) and
                                                                        al_equal(xa_air_v_op_arg1(nth(0, a2)), lfx) and
                                                                        al_eq(xa_air_v_op_tag(nth(1, a2)), sym("imm-i")) and
                                                                        al_equal(xa_air_v_op_arg1(nth(0, ta)), cl))
                                                                    else None
                                                                )
                                                        )(xa_air_inst_args(i2))
                                                )(xa_air_inst_args(i1))
                                        )(xa_be_wasm_gd_dst(i2))
                                )(xa_be_wasm_gd_dst(i1))
                        )(xa_air_v_inst_at(is_, 2))
                )(xa_air_v_inst_at(is_, 1))
                if al_num_eq(ni, 3)
                else (
                    lambda i1:
                        (
                            lambda cl:
                                (
                                    lambda a1:
                                        (
                                            lambda rl:
                                                (
                                                    al_wrap((rl << 3))
                                                    if (al_truthy(cl) and
                                                        al_equal(uc.get(cl), 1) and
                                                        al_equal(str(xa_air_inst_op(i1)), "l.eq") and
                                                        al_num_eq(xa_list_len(a1), 2) and
                                                        al_eq(xa_air_v_op_tag(nth(0, a1)), sym("var")) and
                                                        al_equal(xa_air_v_op_arg1(nth(0, a1)), lv) and
                                                        al_eq(xa_air_v_op_tag(nth(1, a1)), sym("imm-i")) and
                                                        numberp(rl) and
                                                        (not f64p(rl)) and
                                                        (rl >= 0) and
                                                        (rl <= 144115188075855871) and
                                                        al_equal(xa_air_v_op_arg1(nth(0, ta)), cl))
                                                    else None
                                                )
                                        )((xa_air_v_op_arg1(nth(1, a1)) if al_num_eq(xa_list_len(a1), 2) else None))
                                )(xa_air_inst_args(i1))
                        )(xa_be_wasm_gd_dst(i1))
                )(xa_air_v_inst_at(is_, 1))
            )
            if (al_truthy(lv) and
                al_equal(uc.get(lv), 1) and
                al_equal(str(xa_air_inst_op(i0)), "l.load") and
                al_num_eq(xa_list_len(a0), 3) and
                al_equal(xa_air_v_op_arg1(nth(0, a0)), "i64") and
                al_eq(xa_air_v_op_tag(nth(1, a0)), sym("var")) and
                al_equal(xa_air_v_op_arg1(nth(1, a0)), v) and
                al_eq(xa_air_v_op_tag(nth(2, a0)), sym("imm-i")) and
                al_equal(xa_air_v_op_arg1(nth(2, a0)), 3) and
                al_num_eq(xa_list_len(ta), 3) and
                al_eq(xa_air_v_op_tag(nth(0, ta)), sym("var")) and
                (nth(2, nth(1, ta)) is None) and
                al_equal(nth(1, nth(2, ta)), err) and
                (nth(2, nth(2, ta)) is None))
            else None
        )
        if (not (len_fx is None)):
            bt = bmap.get(nth(1, nth(1, ta)))
            if ((not (bt is None)) and
                (xa_air_blk_params(bt) is None) and
                (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(bt), "handler"))) and
                al_num_eq(xa_air_v_ninsts(xa_air_blk_insts(bt)), 5) and
                al_equal(str(xa_air_term_op(xa_air_blk_term(bt))), "br")):
                tis = xa_air_blk_insts(bt)
                tta = xa_air_term_args(xa_air_blk_term(bt))
                t0 = xa_air_v_inst_at(tis, 0)
                t1 = xa_air_v_inst_at(tis, 1)
                t2 = xa_air_v_inst_at(tis, 2)
                t3 = xa_air_v_inst_at(tis, 3)
                t4 = xa_air_v_inst_at(tis, 4)
                tv = xa_be_wasm_gd_dst(t0)
                sv = xa_be_wasm_gd_dst(t1)
                tb = xa_be_wasm_gd_dst(t2)
                sb = xa_be_wasm_gd_dst(t3)
                ct = xa_be_wasm_gd_dst(t4)
                if (al_truthy(tv) and
                    al_truthy(sv) and
                    al_truthy(tb) and
                    al_truthy(sb) and
                    al_truthy(ct) and
                    al_equal(uc.get(tv), 1) and
                    al_equal(uc.get(sv), 1) and
                    al_equal(uc.get(tb), 1) and
                    al_equal(uc.get(sb), 1) and
                    al_equal(uc.get(ct), 1) and
                    al_equal(str(xa_air_inst_op(t0)), "l.load") and
                    al_equal(xa_air_v_op_arg1(nth(0, xa_air_inst_args(t0))), "val") and
                    al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(t0))), sym("var")) and
                    al_equal(xa_air_v_op_arg1(nth(1, xa_air_inst_args(t0))), v) and
                    al_eq(xa_air_v_op_tag(nth(2, xa_air_inst_args(t0))), sym("imm-i")) and
                    al_equal(xa_air_v_op_arg1(nth(2, xa_air_inst_args(t0))), 11) and
                    al_equal(str(xa_air_inst_op(t1)), "h.const") and
                    al_eq(xa_air_v_op_tag(head(xa_air_inst_args(t1))), sym("imm-sym")) and
                    al_equal(str(xa_air_inst_op(t2)), "l.val.bits") and
                    al_equal(xa_air_v_op_arg1(head(xa_air_inst_args(t2))), tv) and
                    al_equal(str(xa_air_inst_op(t3)), "l.val.bits") and
                    al_equal(xa_air_v_op_arg1(head(xa_air_inst_args(t3))), sv) and
                    al_equal(str(xa_air_inst_op(t4)), "l.eq") and
                    al_equal(xa_air_v_op_arg1(nth(0, xa_air_inst_args(t4))), tb) and
                    al_equal(xa_air_v_op_arg1(nth(1, xa_air_inst_args(t4))), sb) and
                    al_num_eq(xa_list_len(tta), 3) and
                    al_eq(xa_air_v_op_tag(nth(0, tta)), sym("var")) and
                    al_equal(xa_air_v_op_arg1(nth(0, tta)), ct) and
                    (nth(2, nth(1, tta)) is None) and
                    al_equal(nth(1, nth(2, tta)), err) and
                    (nth(2, nth(2, tta)) is None)):
                    return [len_fx, xa_air_v_op_arg1(head(xa_air_inst_args(t1))), nth(1, nth(1, tta))]
                else:
                    return None
            else:
                return None
        else:
            return None

# Match ADT guard tail `(b_len -> b_t0 -> b_lo -> b_hi -> ok)` for `v` and `err` (supporting `-O1` `l.ge lfx 8`
# and `-O2` strength-reduced `l.ge lv 1` with or without live `lfx`/`lv`); return `(list lfx-or-nil lo_w hi_w ok lv-or-nil)` or nil.
# local
def xa_be_wasm_gd_match_adt(b_len, v, err, bmap, uc):
    ni = (
        -1
        if ((b_len is None) or
            pairp(xa_air_blk_params(b_len)) or
            al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(b_len), "handler")))
        else xa_air_v_ninsts(xa_air_blk_insts(b_len))
    )
    if ((not al_num_eq(ni, 3)) and (not al_num_eq(ni, 2))):
        return None
    else:
        is_ = xa_air_blk_insts(b_len)
        tm = xa_air_blk_term(b_len)
        i0 = xa_air_v_inst_at(is_, 0)
        a0 = xa_air_inst_args(i0)
        lv = xa_be_wasm_gd_dst(i0)
        ta = (
            xa_air_term_args(tm)
            if ((not (tm is None)) and al_equal(str(xa_air_term_op(tm)), "br"))
            else None
        )
        len_ok = (
            (
                al_equal(str(xa_air_inst_op(i0)), "l.load") and
                (
                    al_bool(al_num_eq(xa_list_len(a0), 3)) and
                    (
                        al_equal(xa_air_v_op_arg1(nth(0, a0)), "i64") and
                        (
                            al_eq(xa_air_v_op_tag(nth(1, a0)), sym("var")) and
                            (
                                al_equal(xa_air_v_op_arg1(nth(1, a0)), v) and
                                (
                                    al_eq(xa_air_v_op_tag(nth(2, a0)), sym("imm-i")) and
                                    (
                                        al_equal(xa_air_v_op_arg1(nth(2, a0)), 3) and
                                        (
                                            al_bool(al_num_eq(xa_list_len(ta), 3)) and
                                            (
                                                al_eq(xa_air_v_op_tag(nth(0, ta)), sym("var")) and
                                                (
                                                    al_bool((nth(2, nth(1, ta)) is None)) and
                                                    (al_equal(nth(1, nth(2, ta)), err) and al_bool((nth(2, nth(2, ta)) is None)))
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
            if al_truthy(lv)
            else None
        )
        lv_u = (uc.get(lv) if al_truthy(lv) else 0)
        lfx_res = (None if (not al_truthy(len_ok)) else ((
            lambda i1:
                (
                    lambda i2:
                        (
                            lambda lfx:
                                (
                                    lambda cl:
                                        (
                                            lambda a1:
                                                (
                                                    lambda a2:
                                                        (
                                                            (cons(lfx, (lv if (lv_u > 1) else None)) if (al_equal(xa_air_v_op_arg1(nth(0, a2)), lfx) and
                                                                al_equal(xa_air_v_op_arg1(nth(1, a2)), 8) and
                                                                (lv_u >= 1)) else (cons(lfx, (lv if (lv_u > 2) else None)) if (al_equal(xa_air_v_op_arg1(nth(0, a2)), lv) and
                                                                al_equal(xa_air_v_op_arg1(nth(1, a2)), 1) and
                                                                (lv_u >= 2)) else None))
                                                            if (al_truthy(lfx) and
                                                                al_truthy(cl) and
                                                                al_equal(uc.get(cl), 1) and
                                                                al_equal(str(xa_air_inst_op(i1)), "l.shl") and
                                                                al_num_eq(xa_list_len(a1), 2) and
                                                                al_eq(xa_air_v_op_tag(nth(0, a1)), sym("var")) and
                                                                al_equal(xa_air_v_op_arg1(nth(0, a1)), lv) and
                                                                al_eq(xa_air_v_op_tag(nth(1, a1)), sym("imm-i")) and
                                                                al_equal(xa_air_v_op_arg1(nth(1, a1)), 3) and
                                                                al_equal(str(xa_air_inst_op(i2)), "l.ge") and
                                                                al_num_eq(xa_list_len(a2), 2) and
                                                                al_eq(xa_air_v_op_tag(nth(0, a2)), sym("var")) and
                                                                al_eq(xa_air_v_op_tag(nth(1, a2)), sym("imm-i")) and
                                                                al_equal(xa_air_v_op_arg1(nth(0, ta)), cl))
                                                            else None
                                                        )
                                                )(xa_air_inst_args(i2))
                                        )(xa_air_inst_args(i1))
                                )(xa_be_wasm_gd_dst(i2))
                        )(xa_be_wasm_gd_dst(i1))
                )(xa_air_v_inst_at(is_, 2))
        )(xa_air_v_inst_at(is_, 1)) if al_num_eq(ni, 3) else (
            lambda i1:
                (
                    lambda cl:
                        (
                            lambda a1:
                                (
                                    cons(None, (lv if (lv_u > 1) else None))
                                    if (al_truthy(cl) and
                                        (lv_u >= 1) and
                                        al_equal(uc.get(cl), 1) and
                                        al_equal(str(xa_air_inst_op(i1)), "l.ge") and
                                        al_num_eq(xa_list_len(a1), 2) and
                                        al_eq(xa_air_v_op_tag(nth(0, a1)), sym("var")) and
                                        al_equal(xa_air_v_op_arg1(nth(0, a1)), lv) and
                                        al_eq(xa_air_v_op_tag(nth(1, a1)), sym("imm-i")) and
                                        al_equal(xa_air_v_op_arg1(nth(1, a1)), 1) and
                                        al_equal(xa_air_v_op_arg1(nth(0, ta)), cl))
                                    else None
                                )
                        )(xa_air_inst_args(i1))
                )(xa_be_wasm_gd_dst(i1))
        )(xa_air_v_inst_at(is_, 1))))
        if (not (lfx_res is None)):
            lfx = head(lfx_res)
            live_lv = tail(lfx_res)
            bt0 = bmap.get(nth(1, nth(1, ta)))
            if ((not (bt0 is None)) and
                (xa_air_blk_params(bt0) is None) and
                (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(bt0), "handler"))) and
                al_num_eq(xa_air_v_ninsts(xa_air_blk_insts(bt0)), 4) and
                al_equal(str(xa_air_term_op(xa_air_blk_term(bt0))), "br")):
                tis = xa_air_blk_insts(bt0)
                tta = xa_air_term_args(xa_air_blk_term(bt0))
                t0 = xa_air_v_inst_at(tis, 0)
                t1 = xa_air_v_inst_at(tis, 1)
                t2 = xa_air_v_inst_at(tis, 2)
                t3 = xa_air_v_inst_at(tis, 3)
                tv = xa_be_wasm_gd_dst(t0)
                tb = xa_be_wasm_gd_dst(t1)
                ta_v = xa_be_wasm_gd_dst(t2)
                ct0 = xa_be_wasm_gd_dst(t3)
                cse_ct = (al_equal(uc.get(ct0), 4) if al_truthy(ct0) else None)
                lb1_ct = (al_equal(uc.get(ct0), 1) if al_truthy(ct0) else None)
                blo = (
                    bmap.get(nth(1, nth(1, tta)))
                    if (al_truthy(tv) and
                        al_truthy(tb) and
                        al_truthy(ta_v) and
                        al_truthy(ct0) and
                        al_equal(uc.get(tv), 4) and
                        al_equal(uc.get(tb), 4) and
                        ((al_truthy(cse_ct) and al_equal(uc.get(ta_v), 2)) or
                            (al_truthy(lb1_ct) and (al_equal(uc.get(ta_v), 3) or al_equal(uc.get(ta_v), 4)))) and
                        al_equal(str(xa_air_inst_op(t0)), "l.load") and
                        al_equal(xa_air_v_op_arg1(nth(0, xa_air_inst_args(t0))), "val") and
                        al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(t0))), sym("var")) and
                        al_equal(xa_air_v_op_arg1(nth(1, xa_air_inst_args(t0))), v) and
                        al_eq(xa_air_v_op_tag(nth(2, xa_air_inst_args(t0))), sym("imm-i")) and
                        al_equal(xa_air_v_op_arg1(nth(2, xa_air_inst_args(t0))), 11) and
                        al_equal(str(xa_air_inst_op(t1)), "l.val.bits") and
                        al_equal(xa_air_v_op_arg1(head(xa_air_inst_args(t1))), tv) and
                        al_equal(str(xa_air_inst_op(t2)), "l.and") and
                        al_equal(xa_air_v_op_arg1(nth(0, xa_air_inst_args(t2))), tb) and
                        al_equal(xa_air_v_op_arg1(nth(1, xa_air_inst_args(t2))), 7) and
                        al_equal(str(xa_air_inst_op(t3)), "l.eq") and
                        al_equal(xa_air_v_op_arg1(nth(0, xa_air_inst_args(t3))), ta_v) and
                        al_equal(xa_air_v_op_arg1(nth(1, xa_air_inst_args(t3))), 0) and
                        al_num_eq(xa_list_len(tta), 3) and
                        al_eq(xa_air_v_op_tag(nth(0, tta)), sym("var")) and
                        al_equal(xa_air_v_op_arg1(nth(0, tta)), ct0) and
                        (nth(2, nth(1, tta)) is None) and
                        (nth(2, nth(2, tta)) is None))
                    else None
                )
                if ((not (blo is None)) and
                    (xa_air_blk_params(blo) is None) and
                    (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blo), "handler"))) and
                    al_num_eq(xa_air_v_ninsts(xa_air_blk_insts(blo)), 1) and
                    al_equal(str(xa_air_term_op(xa_air_blk_term(blo))), "br")):
                    lo0 = xa_air_v_inst_at(xa_air_blk_insts(blo), 0)
                    clo = xa_be_wasm_gd_dst(lo0)
                    lota = xa_air_term_args(xa_air_blk_term(blo))
                    lo_w = xa_air_v_op_arg1(nth(1, xa_air_inst_args(lo0)))
                    lo_fa = (nth(2, nth(2, lota)) if al_num_eq(xa_list_len(lota), 3) else None)
                    bhi = (
                        bmap.get(nth(1, nth(1, lota)))
                        if (al_truthy(clo) and
                            al_equal(uc.get(clo), 1) and
                            al_equal(str(xa_air_inst_op(lo0)), "l.ge") and
                            al_equal(xa_air_v_op_arg1(nth(0, xa_air_inst_args(lo0))), tb) and
                            al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(lo0))), sym("imm-i")) and
                            numberp(lo_w) and
                            (not f64p(lo_w)) and
                            (lo_w >= 0) and
                            (lo_w <= 1152921504606846975) and
                            al_num_eq((lo_w & 7), 0) and
                            al_num_eq(xa_list_len(lota), 3) and
                            al_equal(xa_air_v_op_arg1(nth(0, lota)), clo) and
                            (nth(2, nth(1, lota)) is None) and
                            al_truthy((
                                (
                                    al_bool(al_num_eq(xa_list_len(lo_fa), 1)) and
                                    (
                                        al_eq(xa_air_v_op_tag(head(lo_fa)), sym("var")) and
                                        al_equal(xa_air_v_op_arg1(head(lo_fa)), ct0)
                                    )
                                )
                                if al_truthy(cse_ct)
                                else al_bool((lo_fa is None))
                            )))
                        else None
                    )
                    if ((not (bhi is None)) and
                        (xa_air_blk_params(bhi) is None) and
                        (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(bhi), "handler"))) and
                        al_num_eq(xa_air_v_ninsts(xa_air_blk_insts(bhi)), 1) and
                        al_equal(str(xa_air_term_op(xa_air_blk_term(bhi))), "br")):
                        hi0 = xa_air_v_inst_at(xa_air_blk_insts(bhi), 0)
                        chi = xa_be_wasm_gd_dst(hi0)
                        hita = xa_air_term_args(xa_air_blk_term(bhi))
                        hi_w = xa_air_v_op_arg1(nth(1, xa_air_inst_args(hi0)))
                        hi_fa = (nth(2, nth(2, hita)) if al_num_eq(xa_list_len(hita), 3) else None)
                        ok = (nth(1, nth(1, hita)) if al_num_eq(xa_list_len(hita), 3) else None)
                        bj_nm = (nth(1, nth(2, hita)) if al_num_eq(xa_list_len(hita), 3) else None)
                        if (al_truthy(chi) and
                            al_equal(uc.get(chi), 1) and
                            al_equal(str(xa_air_inst_op(hi0)), "l.lt") and
                            al_equal(xa_air_v_op_arg1(nth(0, xa_air_inst_args(hi0))), tb) and
                            al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(hi0))), sym("imm-i")) and
                            numberp(hi_w) and
                            (not f64p(hi_w)) and
                            (hi_w >= lo_w) and
                            (hi_w <= 1152921504606846975) and
                            al_num_eq((hi_w & 7), 0) and
                            al_num_eq(xa_list_len(hita), 3) and
                            al_equal(xa_air_v_op_arg1(nth(0, hita)), chi) and
                            (nth(2, nth(1, hita)) is None) and
                            al_equal(bj_nm, nth(1, nth(2, lota))) and
                            al_truthy((
                                (
                                    al_bool(al_num_eq(xa_list_len(hi_fa), 1)) and
                                    (
                                        al_eq(xa_air_v_op_tag(head(hi_fa)), sym("var")) and
                                        al_equal(xa_air_v_op_arg1(head(hi_fa)), ct0)
                                    )
                                )
                                if al_truthy(cse_ct)
                                else al_bool((hi_fa is None))
                            )) and
                            al_truthy(xa_be_wasm_gd_adt_slow_ok_p(
                                bmap.get(nth(1, nth(2, tta))),
                                bmap.get(bj_nm),
                                bj_nm,
                                tv,
                                tb,
                                ta_v,
                                ct0,
                                lo_w,
                                hi_w,
                                ok,
                                err,
                                bmap,
                                uc
                            ))):
                            return [lfx, lo_w, hi_w, ok, live_lv]
                        else:
                            return None
                    else:
                        return None
                else:
                    return None
            else:
                return None
        else:
            return None

# Copy `insts[0..end-1]` into a reversed list `acc`.
def xa_be_wasm_gd_prefix_rev(insts, i, end, acc):
    if (i >= end):
        return acc
    else:
        return xa_be_wasm_gd_prefix_rev(insts, al_wrap((i + 1)), end, cons(xa_air_v_inst_at(insts, i), acc))

# Keep any of the last 3 tag-tail instructions (`bv`, `av`, `cv`) whose SSA def has external uses, preserving backward dependency closure.
def xa_be_wasm_gd_keep_tail(insts, ni, bv, av, cv, uc, acc):
    kcv = al_bool(((lambda c: (0 if (c is None) else c))(uc.get(cv)) > 1))
    kav = (kcv if al_truthy(kcv) else al_bool(((lambda c: (0 if (c is None) else c))(uc.get(av)) > 1)))
    kbv = (kav if al_truthy(kav) else al_bool(((lambda c: (0 if (c is None) else c))(uc.get(bv)) > 1)))
    a0 = (cons(xa_air_v_inst_at(insts, al_wrap((ni - 3))), acc) if al_truthy(kbv) else acc)
    a1 = (cons(xa_air_v_inst_at(insts, al_wrap((ni - 2))), a0) if al_truthy(kav) else a0)
    if al_truthy(kcv):
        return cons(xa_air_v_inst_at(insts, al_wrap((ni - 1))), a1)
    else:
        return a1

# Match `k` consecutive `(l.store (type val) p (off) (var v_j))` starting at `insts[idx]` with offsets `off, off+8, ...`.
# Returns `(cons vals-list t)` on match, else nil.
# local
def xa_be_wasm_gd_match_vstores(insts, idx, k, p, off, acc):
    if (k <= 0):
        return reverse(acc)
    else:
        ins = xa_air_v_inst_at(insts, idx)
        args = xa_air_inst_args(ins)
        if (al_equal(str(xa_air_inst_op(ins)), "l.store") and
            al_num_eq(xa_list_len(args), 4) and
            al_equal(xa_air_v_op_arg1(nth(0, args)), "val") and
            al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(1, args)), p) and
            al_eq(xa_air_v_op_tag(nth(2, args)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(2, args)), off) and
            al_eq(xa_air_v_op_tag(nth(3, args)), sym("var"))):
            return xa_be_wasm_gd_match_vstores(insts, al_wrap((idx + 1)), al_wrap((k - 1)), p, al_wrap((off + 8)), cons(nth(3, args), acc))
        else:
            return None

# Return runtime helper name for fixed-size plain vector allocation `k` (`1..8`).
# local
def xa_be_wasm_gd_vec_rt_name(k):
    if al_num_eq(k, 1):
        return "rt_alloc_vec1_wasm"
    elif al_num_eq(k, 2):
        return "rt_alloc_vec2_wasm"
    elif al_num_eq(k, 3):
        return "rt_alloc_vec3_wasm"
    elif al_num_eq(k, 4):
        return "rt_alloc_vec4_wasm"
    elif al_num_eq(k, 5):
        return "rt_alloc_vec5_wasm"
    elif al_num_eq(k, 6):
        return "rt_alloc_vec6_wasm"
    elif al_num_eq(k, 7):
        return "rt_alloc_vec7_wasm"
    else:
        return "rt_alloc_vec8_wasm"

# Outline inline `cons` and 1..8-slot `vec` allocations in `insts[i..n-1]` into `rt_b_cons` / `rt_alloc_vec{1..8}_wasm`.
# local
def xa_be_wasm_gd_alloc_insts(insts, i, n, uc, acc):
    if (i >= n):
        return xa_air_list_to_vec(reverse(acc))
    else:
        i0 = xa_air_v_inst_at(insts, i)
        op0 = str(xa_air_inst_op(i0))
        p = (xa_be_wasm_gd_dst(i0) if al_equal(op0, "l.alloc") else None)
        a0 = (None if (p is None) else xa_air_inst_args(i0))
        sz = (
            xa_air_v_op_arg1(nth(0, a0))
            if (al_num_eq(xa_list_len(a0), 2) and
                al_eq(xa_air_v_op_tag(nth(0, a0)), sym("imm-i")) and
                al_eq(xa_air_v_op_tag(nth(1, a0)), sym("imm-i")))
            else -1
        )
        hdr = (xa_air_v_op_arg1(nth(1, a0)) if (sz >= 0) else -1)
        if (al_num_eq(sz, 24) and
            al_num_eq(hdr, 6152) and
            (al_wrap((i + 4)) <= n) and
            al_equal(uc.get(p), 3)):
            vs = xa_be_wasm_gd_match_vstores(insts, al_wrap((i + 1)), 2, p, 8, None)
            it = xa_air_v_inst_at(insts, al_wrap((i + 3)))
            ta = xa_air_inst_args(it)
            if ((not (vs is None)) and
                al_equal(str(xa_air_inst_op(it)), "l.tag") and
                al_num_eq(xa_list_len(ta), 2) and
                al_equal(xa_air_v_op_arg1(nth(0, ta)), p) and
                al_equal(xa_air_v_op_arg1(nth(1, ta)), 1)):
                return xa_be_wasm_gd_alloc_insts(insts, al_wrap((i + 4)), n, uc, cons(
                    xa_air_mk_inst(
                        xa_air_inst_dsts(it),
                        "call.rt",
                        cons([sym("imm-sym"), "rt_b_cons"], vs),
                        xa_air_inst_facts(it),
                        xa_air_inst_src(it),
                        xa_air_inst_attrs(it)
                    ),
                    acc
                ))
            else:
                return xa_be_wasm_gd_alloc_insts(insts, al_wrap((i + 1)), n, uc, cons(i0, acc))
        elif ((sz >= 24) and
            (sz <= 80) and
            al_num_eq((sz & 7), 0) and
            al_num_eq(hdr, (al_wrap((sz << 8)) | 104))):
            k = (al_wrap((sz - 16)) >> 3)
            end = al_wrap((i + al_wrap((k + 3))))
            if ((end <= n) and al_equal(uc.get(p), al_wrap((k + 2)))):
                i1 = xa_air_v_inst_at(insts, al_wrap((i + 1)))
                a1 = xa_air_inst_args(i1)
                vs = (
                    xa_be_wasm_gd_match_vstores(insts, al_wrap((i + 2)), k, p, 16, None)
                    if (al_equal(str(xa_air_inst_op(i1)), "l.store") and
                        al_num_eq(xa_list_len(a1), 4) and
                        al_equal(xa_air_v_op_arg1(nth(0, a1)), "i64") and
                        al_equal(xa_air_v_op_arg1(nth(1, a1)), p) and
                        al_equal(xa_air_v_op_arg1(nth(2, a1)), 8) and
                        al_eq(xa_air_v_op_tag(nth(3, a1)), sym("imm-i")) and
                        al_equal(xa_air_v_op_arg1(nth(3, a1)), k))
                    else None
                )
                it = xa_air_v_inst_at(insts, al_wrap((end - 1)))
                ta = xa_air_inst_args(it)
                if ((not (vs is None)) and
                    al_equal(str(xa_air_inst_op(it)), "l.tag") and
                    al_num_eq(xa_list_len(ta), 2) and
                    al_equal(xa_air_v_op_arg1(nth(0, ta)), p) and
                    al_equal(xa_air_v_op_arg1(nth(1, ta)), 5)):
                    return xa_be_wasm_gd_alloc_insts(insts, end, n, uc, cons(
                        xa_air_mk_inst(
                            xa_air_inst_dsts(it),
                            "call.rt",
                            cons([sym("imm-sym"), xa_be_wasm_gd_vec_rt_name(k)], vs),
                            xa_air_inst_facts(it),
                            xa_air_inst_src(it),
                            xa_air_inst_attrs(it)
                        ),
                        acc
                    ))
                else:
                    return xa_be_wasm_gd_alloc_insts(insts, al_wrap((i + 1)), n, uc, cons(i0, acc))
            else:
                return xa_be_wasm_gd_alloc_insts(insts, al_wrap((i + 1)), n, uc, cons(i0, acc))
        else:
            return xa_be_wasm_gd_alloc_insts(insts, al_wrap((i + 1)), n, uc, cons(i0, acc))

# First `<pfx><n>` (n >= nid) that no valtbl entry or SSA use already names (user params keep source names), as `(name . n+1)`.
def xa_be_wasm_gd_fresh(pfx, vt, uc, nid):
    nm = (pfx + str(nid))
    if ((not (vt.get(nm) is None)) or (not (uc.get(nm) is None))):
        return xa_be_wasm_gd_fresh(pfx, vt, uc, al_wrap((nid + 1)))
    else:
        return cons(nm, al_wrap((nid + 1)))

# Outline struct, ADT, scalar tag guards, and inline cons/vec1..8 allocations across `blks[bi..nb-1]`.
# local
def xa_be_wasm_gd_outline_blks(blks, bi, nb, bmap, uc, dm, vt, nid, acc):
    if (bi >= nb):
        return [xa_air_list_to_vec(reverse(acc)), vt, nid]
    else:
        b = xa_air_v_blk_at(blks, bi)
        bn = xa_air_blk_name(b)
        insts0 = xa_air_blk_insts(b)
        insts = xa_be_wasm_gd_alloc_insts(insts0, 0, xa_air_v_ninsts(insts0), uc, None)
        ni = xa_air_v_ninsts(insts)
        tm = xa_air_blk_term(b)
        top = ("" if (tm is None) else str(xa_air_term_op(tm)))
        ta = (None if (tm is None) else xa_air_term_args(tm))
        tsrc = (None if (tm is None) else xa_air_term_src(tm))
        tt = (
            xa_be_wasm_gd_tag_tail(insts, ni)
            if (al_equal(top, "br") and
                al_num_eq(xa_list_len(ta), 3) and
                (nth(2, nth(1, ta)) is None) and
                (nth(2, nth(2, ta)) is None))
            else None
        )
        if (al_equal(top, "br") and al_num_eq(xa_list_len(ta), 3) and al_equal(nth(1, ta), nth(2, ta))):
            return xa_be_wasm_gd_outline_blks(blks, al_wrap((bi + 1)), nb, bmap, uc, dm, vt, nid, cons(
                xa_air_mk_blk(
                    xa_air_blk_id(b),
                    bn,
                    xa_air_blk_params(b),
                    insts,
                    xa_air_mk_term("jump", [nth(1, ta)], tsrc, xa_air_term_attrs(tm)),
                    xa_air_blk_attrs(b)
                ),
                acc
            ))
        elif ((not (tt is None)) and
            al_eq(xa_air_v_op_tag(nth(0, ta)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(0, ta)), nth(3, tt))):
            v = nth(0, tt)
            bv = nth(1, tt)
            av = nth(2, tt)
            cv = nth(3, tt)
            k = nth(4, tt)
            ok = nth(1, nth(1, ta))
            err = nth(1, nth(2, ta))
            eb = bmap.get(err)
            estr = xa_be_wasm_gd_err_str(eb)
            rtype_p = (xa_be_wasm_gd_is_rtype_err_p(estr, dm) if (not (estr is None)) else None)
            sub_len = (
                xa_be_wasm_gd_match_sub104(bmap.get(ok), v, err, bmap, uc)
                if (al_num_eq(k, 5) and al_truthy(rtype_p))
                else None
            )
            st_m = (None if (sub_len is None) else xa_be_wasm_gd_match_struct(bmap.get(sub_len), v, err, bmap, uc))
            adt_m = (
                None
                if ((sub_len is None) or (not (st_m is None)))
                else xa_be_wasm_gd_match_adt(bmap.get(sub_len), v, err, bmap, uc)
            )
            etrap = (
                xa_air_term_args(xa_air_blk_term(eb))
                if ((not (eb is None)) and
                    (xa_air_blk_params(eb) is None) and
                    (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(eb), "handler"))) and
                    al_num_eq(xa_air_v_ninsts(xa_air_blk_insts(eb)), 0) and
                    (not (xa_air_blk_term(eb) is None)) and
                    al_equal(str(xa_air_term_op(xa_air_blk_term(eb))), "trap"))
                else None
            )
            ekind = (str(xa_air_v_op_arg1(head(etrap))) if pairp(etrap) else "")
            if (not (st_m is None)):
                fr = xa_be_wasm_gd_fresh("__wgd_", vt, uc, nid)
                svar = head(fr)
                p0 = xa_be_wasm_gd_keep_tail(insts, ni, bv, av, cv, uc, xa_be_wasm_gd_prefix_rev(insts, 0, al_wrap((ni - 3)), None))
                p1 = cons(
                    xa_air_mk_inst(
                        None,
                        "call.rt",
                        [
                            [sym("imm-sym"), "rt_wasm_chk_struct"],
                            [sym("var"), v],
                            [sym("imm-i"), nth(0, st_m)],
                            [sym("var"), svar]
                        ],
                        None,
                        tsrc,
                        None
                    ),
                    cons(
                        xa_air_mk_inst([[svar, "val"]], "h.const", [[sym("imm-sym"), nth(1, st_m)]], None, tsrc, None),
                        p0
                    )
                )
                return xa_be_wasm_gd_outline_blks(blks, al_wrap((bi + 1)), nb, bmap, uc, dm, map_put(vt, svar, [svar, "val", None]), tail(fr), cons(
                    xa_air_mk_blk(
                        xa_air_blk_id(b),
                        bn,
                        xa_air_blk_params(b),
                        xa_air_list_to_vec(reverse(p1)),
                        xa_air_mk_term("jump", [[sym("blk-ref"), nth(2, st_m), None]], tsrc, None),
                        xa_air_blk_attrs(b)
                    ),
                    acc
                ))
            elif (not (adt_m is None)):
                lfx0 = nth(0, adt_m)
                live_lv = nth(4, adt_m)
                fr = (xa_be_wasm_gd_fresh("__wgd_", vt, uc, nid) if (lfx0 is None) else cons(lfx0, nid))
                dvar = head(fr)
                vt1 = (map_put(vt, dvar, [dvar, "i64", None]) if (lfx0 is None) else vt)
                nid1 = tail(fr)
                p0 = xa_be_wasm_gd_keep_tail(insts, ni, bv, av, cv, uc, xa_be_wasm_gd_prefix_rev(insts, 0, al_wrap((ni - 3)), None))
                p1 = cons(
                    xa_air_mk_inst(
                        [[dvar, "i64"]],
                        "call.rt",
                        [
                            [sym("imm-sym"), "rt_wasm_chk_adt"],
                            [sym("var"), v],
                            [sym("imm-i"), nth(1, adt_m)],
                            [sym("imm-i"), nth(2, adt_m)]
                        ],
                        None,
                        tsrc,
                        None
                    ),
                    p0
                )
                p2 = (
                    p1
                    if (live_lv is None)
                    else cons(
                        xa_air_mk_inst(
                            [[live_lv, "i64"]],
                            "l.load",
                            [[sym("imm-type"), "i64"], [sym("var"), v], [sym("imm-i"), 3]],
                            None,
                            tsrc,
                            None
                        ),
                        p1
                    )
                )
                return xa_be_wasm_gd_outline_blks(blks, al_wrap((bi + 1)), nb, bmap, uc, dm, vt1, nid1, cons(
                    xa_air_mk_blk(
                        xa_air_blk_id(b),
                        bn,
                        xa_air_blk_params(b),
                        xa_air_list_to_vec(reverse(p2)),
                        xa_air_mk_term("jump", [[sym("blk-ref"), nth(3, adt_m), None]], tsrc, None),
                        xa_air_blk_attrs(b)
                    ),
                    acc
                ))
            elif ((al_num_eq(k, 2) and al_equal(ekind, "type") and al_num_eq(xa_list_len(etrap), 1)) or
                (al_num_eq(k, 1) and al_equal(ekind, "pair") and al_num_eq(xa_list_len(etrap), 1)) or
                (al_num_eq(k, 0) and al_equal(ekind, "int") and al_num_eq(xa_list_len(etrap), 1)) or
                (al_num_eq(k, 0) and
                    al_equal(ekind, "i64") and
                    al_num_eq(xa_list_len(etrap), 2) and
                    al_eq(xa_air_v_op_tag(nth(1, etrap)), sym("var")) and
                    al_equal(xa_air_v_op_arg1(nth(1, etrap)), v))):
                rnm = ("rt_wasm_chk_tag2" if al_num_eq(k, 2) else ("rt_wasm_chk_pair" if al_num_eq(k, 1) else ("rt_wasm_chk_i64" if al_equal(ekind, "i64") else "rt_wasm_chk_int")))
                p0 = xa_be_wasm_gd_keep_tail(insts, ni, bv, av, cv, uc, xa_be_wasm_gd_prefix_rev(insts, 0, al_wrap((ni - 3)), None))
                p1 = cons(
                    xa_air_mk_inst(None, "call.rt", [[sym("imm-sym"), rnm], [sym("var"), v]], None, tsrc, None),
                    p0
                )
                return xa_be_wasm_gd_outline_blks(blks, al_wrap((bi + 1)), nb, bmap, uc, dm, vt, nid, cons(
                    xa_air_mk_blk(
                        xa_air_blk_id(b),
                        bn,
                        xa_air_blk_params(b),
                        xa_air_list_to_vec(reverse(p1)),
                        xa_air_mk_term("jump", [[sym("blk-ref"), ok, None]], tsrc, None),
                        xa_air_blk_attrs(b)
                    ),
                    acc
                ))
            elif (al_num_eq(k, 5) and
                al_equal(ekind, "type") and
                al_num_eq(xa_list_len(etrap), 1) and
                (not (xa_be_wasm_gd_match_chk_sub(bmap.get(ok), v, err, uc) is None))):
                sm = xa_be_wasm_gd_match_chk_sub(bmap.get(ok), v, err, uc)
                p0 = xa_be_wasm_gd_keep_tail(insts, ni, bv, av, cv, uc, xa_be_wasm_gd_prefix_rev(insts, 0, al_wrap((ni - 3)), None))
                p1 = cons(
                    xa_air_mk_inst(
                        None,
                        "call.rt",
                        [[sym("imm-sym"), "rt_wasm_chk_sub"], [sym("var"), v], [sym("imm-i"), head(sm)]],
                        None,
                        tsrc,
                        None
                    ),
                    p0
                )
                return xa_be_wasm_gd_outline_blks(blks, al_wrap((bi + 1)), nb, bmap, uc, dm, vt, nid, cons(
                    xa_air_mk_blk(
                        xa_air_blk_id(b),
                        bn,
                        xa_air_blk_params(b),
                        xa_air_list_to_vec(reverse(p1)),
                        xa_air_mk_term("jump", [[sym("blk-ref"), tail(sm), None]], tsrc, None),
                        xa_air_blk_attrs(b)
                    ),
                    acc
                ))
            elif ((not (estr is None)) and (not al_num_eq(k, 5))):
                fr = xa_be_wasm_gd_fresh("__wgd_", vt, uc, nid)
                mvar = head(fr)
                p0 = xa_be_wasm_gd_keep_tail(insts, ni, bv, av, cv, uc, xa_be_wasm_gd_prefix_rev(insts, 0, al_wrap((ni - 3)), None))
                p1 = cons(
                    xa_air_mk_inst(
                        None,
                        "call.rt",
                        [[sym("imm-sym"), "rt_wasm_chk_tag_msg"], [sym("var"), v], [sym("imm-i"), k], [sym("var"), mvar]],
                        None,
                        tsrc,
                        None
                    ),
                    cons(xa_air_mk_inst([[mvar, "val"]], "h.const", [[sym("imm-data"), estr]], None, tsrc, None), p0)
                )
                return xa_be_wasm_gd_outline_blks(blks, al_wrap((bi + 1)), nb, bmap, uc, dm, map_put(vt, mvar, [mvar, "val", None]), tail(fr), cons(
                    xa_air_mk_blk(
                        xa_air_blk_id(b),
                        bn,
                        xa_air_blk_params(b),
                        xa_air_list_to_vec(reverse(p1)),
                        xa_air_mk_term("jump", [[sym("blk-ref"), ok, None]], tsrc, None),
                        xa_air_blk_attrs(b)
                    ),
                    acc
                ))
            else:
                return xa_be_wasm_gd_outline_blks(blks, al_wrap((bi + 1)), nb, bmap, uc, dm, vt, nid, cons(xa_air_mk_blk(xa_air_blk_id(b), bn, xa_air_blk_params(b), insts, tm, xa_air_blk_attrs(b)), acc))
        else:
            mg = xa_be_wasm_gd_match_map_raw(insts, ni, tm, bmap, uc, blks, nb)
            if (not (mg is None)):
                p0 = xa_be_wasm_gd_prefix_rev(insts, 0, al_wrap((ni - 3)), None)
                p1 = cons(nth(0, mg), p0)
                return xa_be_wasm_gd_outline_blks(blks, al_wrap((bi + 1)), nb, bmap, uc, dm, vt, nid, cons(
                    xa_air_mk_blk(
                        xa_air_blk_id(b),
                        bn,
                        xa_air_blk_params(b),
                        xa_air_list_to_vec(reverse(p1)),
                        xa_air_mk_term("jump", [[sym("blk-ref"), nth(1, mg), [[sym("var"), nth(2, mg)]]]], tsrc, None),
                        xa_air_blk_attrs(b)
                    ),
                    acc
                ))
            else:
                return xa_be_wasm_gd_outline_blks(blks, al_wrap((bi + 1)), nb, bmap, uc, dm, vt, nid, cons(xa_air_mk_blk(xa_air_blk_id(b), bn, xa_air_blk_params(b), insts, tm, xa_air_blk_attrs(b)), acc))

# Match `tag == 5` subtype guard `b_sub` (`[h.refine v] + l.load -5 + l.and 248 + l.eq sub -> br ok err`); return `(cons sub ok)` or nil.
# local
def xa_be_wasm_gd_match_chk_sub(b_sub, v, err, uc):
    ni = (
        -1
        if ((b_sub is None) or
            pairp(xa_air_blk_params(b_sub)) or
            al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(b_sub), "handler")))
        else xa_air_v_ninsts(xa_air_blk_insts(b_sub))
    )
    if ((not al_num_eq(ni, 3)) and (not al_num_eq(ni, 4))):
        return None
    else:
        is_ = xa_air_blk_insts(b_sub)
        tm = xa_air_blk_term(b_sub)
        o = al_wrap((ni - 3))
        rf = (xa_air_v_inst_at(is_, 0) if al_num_eq(ni, 4) else None)
        rfd = (v if (rf is None) else xa_be_wasm_gd_dst(rf))
        rf_ok = (
            True
            if (rf is None)
            else (
                (
                    al_equal(uc.get(rfd), 1) and
                    (
                        al_equal(str(xa_air_inst_op(rf)), "h.refine") and
                        (
                            pairp(xa_air_inst_args(rf)) and
                            (
                                al_eq(xa_air_v_op_tag(head(xa_air_inst_args(rf))), sym("var")) and
                                al_equal(xa_air_v_op_arg1(head(xa_air_inst_args(rf))), v)
                            )
                        )
                    )
                )
                if al_truthy(rfd)
                else None
            )
        )
        i0 = xa_air_v_inst_at(is_, o)
        i1 = xa_air_v_inst_at(is_, al_wrap((o + 1)))
        i2 = xa_air_v_inst_at(is_, al_wrap((o + 2)))
        hv = xa_be_wasm_gd_dst(i0)
        sv = xa_be_wasm_gd_dst(i1)
        c1 = xa_be_wasm_gd_dst(i2)
        a0 = xa_air_inst_args(i0)
        a1 = xa_air_inst_args(i1)
        a2 = xa_air_inst_args(i2)
        ta = (
            xa_air_term_args(tm)
            if ((not (tm is None)) and al_equal(str(xa_air_term_op(tm)), "br"))
            else None
        )
        if (al_truthy(rf_ok) and
            al_truthy(hv) and
            al_truthy(sv) and
            al_truthy(c1) and
            al_equal(uc.get(hv), 1) and
            al_equal(uc.get(sv), 1) and
            al_equal(uc.get(c1), 1) and
            al_equal(str(xa_air_inst_op(i0)), "l.load") and
            al_num_eq(xa_list_len(a0), 3) and
            al_equal(xa_air_v_op_arg1(nth(0, a0)), "i64") and
            al_eq(xa_air_v_op_tag(nth(1, a0)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(1, a0)), rfd) and
            al_eq(xa_air_v_op_tag(nth(2, a0)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(2, a0)), -5) and
            al_equal(str(xa_air_inst_op(i1)), "l.and") and
            al_num_eq(xa_list_len(a1), 2) and
            al_eq(xa_air_v_op_tag(nth(0, a1)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(0, a1)), hv) and
            al_eq(xa_air_v_op_tag(nth(1, a1)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(1, a1)), 248) and
            al_equal(str(xa_air_inst_op(i2)), "l.eq") and
            al_num_eq(xa_list_len(a2), 2) and
            al_eq(xa_air_v_op_tag(nth(0, a2)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(0, a2)), sv) and
            al_eq(xa_air_v_op_tag(nth(1, a2)), sym("imm-i")) and
            al_num_eq(xa_list_len(ta), 3) and
            al_eq(xa_air_v_op_tag(nth(0, ta)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(0, ta)), c1) and
            (nth(2, nth(1, ta)) is None) and
            al_equal(nth(1, nth(2, ta)), err) and
            (nth(2, nth(2, ta)) is None)):
            return cons(xa_air_v_op_arg1(nth(1, a2)), nth(1, nth(1, ta)))
        else:
            return None

# Encode `(tag, payload)` as length-prefixed `<tag>:<byte-len>:<payload>;` so distinct operand tuples never collide.
# local
def xa_be_wasm_gd_lp_field(tag, payload):
    s = str(payload)
    return (tag + (":" + (str(al_len(s)) + (":" + (s + ";")))))

# Return injective length-prefixed key for a non-float `h.const` operand, or nil if unsupported.
# local
def xa_be_wasm_gd_const_op_key(op):
    tg = xa_air_v_op_tag(op)
    if al_eq(tg, sym("imm-i")):
        return xa_be_wasm_gd_lp_field("i", xa_air_v_op_arg1(op))
    elif al_eq(tg, sym("imm-data")):
        return xa_be_wasm_gd_lp_field("d", xa_air_v_op_arg1(op))
    elif al_eq(tg, sym("imm-sym")):
        return xa_be_wasm_gd_lp_field("s", xa_air_v_op_arg1(op))
    elif al_eq(tg, sym("imm-nil")):
        return "nil:0:;"
    elif al_eq(tg, sym("imm-t")):
        return "t:0:;"
    else:
        return None

# Collect `h.const` keys across `insts[i..end-1]` into map `cm`; return `cm` or nil if any inst is non-const.
# local
def xa_be_wasm_gd_collect_hconsts(insts, i, end, cm):
    if (i >= end):
        return cm
    else:
        ins = xa_air_v_inst_at(insts, i)
        dn = xa_be_wasm_gd_dst(ins)
        a = xa_air_inst_args(ins)
        k = (
            xa_be_wasm_gd_const_op_key(head(a))
            if (al_truthy(dn) and
                al_equal(str(xa_air_inst_op(ins)), "h.const") and
                al_num_eq(xa_list_len(a), 1))
            else None
        )
        if (k is None):
            return None
        else:
            return xa_be_wasm_gd_collect_hconsts(insts, al_wrap((i + 1)), end, map_put(cm, dn, k))

# Concatenate length-prefixed const-map keys for every `(var d)` operand in `ops`, or return nil if any operand is non-const.
# local
def xa_be_wasm_gd_join_const_args(ops, cm, acc):
    if (ops is None):
        return acc
    else:
        op = head(ops)
        k = (cm.get(xa_air_v_op_arg1(op)) if al_eq(xa_air_v_op_tag(op), sym("var")) else None)
        if (k is None):
            return None
        else:
            return xa_be_wasm_gd_join_const_args(tail(ops), cm, (acc + k))

# Return injective canonical key for a 0-param pure-constant `(ret (var rv))` block (direct const or `rt_b_cons`/`rt_alloc_vec*`), else nil.
# local
def xa_be_wasm_gd_const_ret_key(b):
    tm = xa_air_blk_term(b)
    is_ = xa_air_blk_insts(b)
    ni = xa_air_v_ninsts(is_)
    ta = (
        xa_air_term_args(tm)
        if ((not (tm is None)) and al_equal(str(xa_air_term_op(tm)), "ret"))
        else None
    )
    rv = (
        xa_air_v_op_arg1(head(ta))
        if (al_num_eq(xa_list_len(ta), 1) and al_eq(xa_air_v_op_tag(head(ta)), sym("var")))
        else None
    )
    if ((rv is None) or (ni <= 0) or (ni > 9)):
        return None
    elif al_num_eq(ni, 1):
        cm = xa_be_wasm_gd_collect_hconsts(is_, 0, 1, {})
        if ((not (cm is None)) and (not (cm.get(rv) is None))):
            return ("cret:" + cm.get(rv))
        else:
            return None
    else:
        cm = xa_be_wasm_gd_collect_hconsts(is_, 0, al_wrap((ni - 1)), {})
        last = (None if (cm is None) else xa_air_v_inst_at(is_, al_wrap((ni - 1))))
        la = (None if (last is None) else xa_air_inst_args(last))
        rnm = (
            str(xa_air_v_op_arg1(head(la)))
            if ((not (last is None)) and
                al_equal(xa_be_wasm_gd_dst(last), rv) and
                al_equal(str(xa_air_inst_op(last)), "call.rt") and
                pairp(la) and
                al_eq(xa_air_v_op_tag(head(la)), sym("imm-sym")))
            else None
        )
        if ((rnm is None) or
            ((not al_equal(rnm, "rt_b_cons")) and (not al_truthy(string_eq_at(rnm, 0, "rt_alloc_vec"))))):
            return None
        else:
            ak = xa_be_wasm_gd_join_const_args(tail(la), cm, "")
            if (ak is None):
                return None
            else:
                return (xa_be_wasm_gd_lp_field("calret", rnm) + ak)

# Return canonical signature key for a 0-param cold trap or pure-constant return block `b`, or nil if not deduplicable.
# Skips constant-return merging when `dbg-p` (`-g`) is enabled so DWARF line attribution is never shifted.
# local
def xa_be_wasm_gd_trap_key(b, dbg_p):
    if (pairp(xa_air_blk_params(b)) or al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(b), "handler"))):
        return None
    else:
        es = xa_be_wasm_gd_err_str(b)
        if (not (es is None)):
            return xa_be_wasm_gd_lp_field("ustr", es)
        else:
            tm = xa_air_blk_term(b)
            if (al_num_eq(xa_air_v_ninsts(xa_air_blk_insts(b)), 0) and
                (not (tm is None)) and
                al_equal(str(xa_air_term_op(tm)), "trap") and
                al_num_eq(xa_list_len(xa_air_term_args(tm)), 1)):
                return xa_be_wasm_gd_lp_field("trap", xa_air_v_op_arg1(head(xa_air_term_args(tm))))
            elif al_truthy(dbg_p):
                return None
            else:
                return xa_be_wasm_gd_const_ret_key(b)

# Build redirect map `redir` scanning from `bi` down to 0 so the canonical trap block is always the highest-index copy.
# local
def xa_be_wasm_gd_trap_redir(blks, bi, entry, dbg_p, seen, redir):
    if (bi < 0):
        return redir
    else:
        b = xa_air_v_blk_at(blks, bi)
        bn = xa_air_blk_name(b)
        k = (None if al_equal(bn, entry) else xa_be_wasm_gd_trap_key(b, dbg_p))
        if (k is None):
            return xa_be_wasm_gd_trap_redir(blks, al_wrap((bi - 1)), entry, dbg_p, seen, redir)
        else:
            c = seen.get(k)
            if (c is None):
                return xa_be_wasm_gd_trap_redir(blks, al_wrap((bi - 1)), entry, dbg_p, map_put(seen, k, bn), redir)
            else:
                return xa_be_wasm_gd_trap_redir(blks, al_wrap((bi - 1)), entry, dbg_p, seen, map_put(redir, bn, c))

# Rewrite `(blk-ref tgt args)` targets in operand list `ops` using redirect map `redir`.
# local
def xa_be_wasm_gd_rew_ops(ops, redir, acc):
    if (ops is None):
        return reverse(acc)
    else:
        x = head(ops)
        return xa_be_wasm_gd_rew_ops(tail(ops), redir, cons(
            (
                (lambda r: (x if (r is None) else [sym("blk-ref"), r, nth(2, x)]))(redir.get(nth(1, x)))
                if (pairp(x) and al_eq(head(x), sym("blk-ref")))
                else x
            ),
            acc
        ))

# Apply trap-block redirect map `redir` to terminators of `blks[bi..nb-1]`.
# local
def xa_be_wasm_gd_apply_redir(blks, bi, nb, redir, acc):
    if (bi >= nb):
        return xa_air_list_to_vec(reverse(acc))
    else:
        b = xa_air_v_blk_at(blks, bi)
        tm = xa_air_blk_term(b)
        return xa_be_wasm_gd_apply_redir(blks, al_wrap((bi + 1)), nb, redir, cons(
            (
                b
                if (tm is None)
                else xa_air_mk_blk(
                    xa_air_blk_id(b),
                    xa_air_blk_name(b),
                    xa_air_blk_params(b),
                    xa_air_blk_insts(b),
                    xa_air_mk_term(
                        xa_air_term_op(tm),
                        xa_be_wasm_gd_rew_ops(xa_air_term_args(tm), redir, None),
                        xa_air_term_src(tm),
                        xa_air_term_attrs(tm)
                    ),
                    xa_air_blk_attrs(b)
                )
            ),
            acc
        ))

# Count incoming terminator edges across `blks[i..nb-1]` targeting block name `tgt` (capped at 2).
# local
def xa_be_wasm_gd_pred_of_ops(args, tgt, c: int):
    if ((not pairp(args)) or (c >= 2)):
        return c
    elif (pairp(head(args)) and
        al_eq(head(head(args)), sym("blk-ref")) and
        al_equal(nth(1, head(args)), tgt)):
        return xa_be_wasm_gd_pred_of_ops(tail(args), tgt, al_wrap((c + 1)))
    elif (pairp(head(args)) and
        al_eq(head(head(args)), sym("sw-arm")) and
        pairp(nth(2, head(args))) and
        al_equal(nth(1, nth(2, head(args))), tgt)):
        return xa_be_wasm_gd_pred_of_ops(tail(args), tgt, al_wrap((c + 1)))
    else:
        return xa_be_wasm_gd_pred_of_ops(tail(args), tgt, c)

# Count incoming edges to block name `tgt` across `blks[i..nb-1]` (capped at 2).
# local
def xa_be_wasm_gd_pred_of(blks, i: int, nb: int, tgt, c: int):
    if ((i >= nb) or (c >= 2)):
        return c
    else:
        tm = xa_air_blk_term(xa_air_v_blk_at(blks, i))
        c1 = (c if (tm is None) else xa_be_wasm_gd_pred_of_ops(xa_air_term_args(tm), tgt, c))
        return xa_be_wasm_gd_pred_of(blks, al_wrap((i + 1)), nb, tgt, c1)

# Collapse empty-root diamond around `rt_b_map_get_raw` / `rt_b_map_has_raw` (which already return `nil` on empty root),
# strictly requiring both arms to have a single incoming edge so hoisting never creates duplicate SSA defs.
# Returns `(list call-inst join-blk res-var)` or nil.
# local
def xa_be_wasm_gd_match_map_raw(insts, ni, tm, bmap, uc, blks, nb):
    if ((ni < 3) or (tm is None) or (not al_equal(str(xa_air_term_op(tm)), "br"))):
        return None
    else:
        ta = xa_air_term_args(tm)
        i0 = xa_air_v_inst_at(insts, al_wrap((ni - 3)))
        i1 = xa_air_v_inst_at(insts, al_wrap((ni - 2)))
        i2 = xa_air_v_inst_at(insts, al_wrap((ni - 1)))
        r0 = xa_be_wasm_gd_dst(i0)
        r1 = xa_be_wasm_gd_dst(i1)
        r2 = xa_be_wasm_gd_dst(i2)
        a0 = xa_air_inst_args(i0)
        a1 = xa_air_inst_args(i1)
        a2 = xa_air_inst_args(i2)
        if (al_truthy(r0) and
            al_truthy(r1) and
            al_truthy(r2) and
            al_num_eq(xa_list_len(ta), 3) and
            al_eq(xa_air_v_op_tag(nth(0, ta)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(0, ta)), r2) and
            (nth(2, nth(1, ta)) is None) and
            (nth(2, nth(2, ta)) is None) and
            al_equal(uc.get(r0), 1) and
            al_equal(uc.get(r1), 1) and
            al_equal(uc.get(r2), 1) and
            al_equal(str(xa_air_inst_op(i0)), "l.load") and
            al_num_eq(xa_list_len(a0), 3) and
            al_equal(xa_air_v_op_arg1(nth(0, a0)), "val") and
            al_equal(xa_air_v_op_arg1(nth(2, a0)), 11) and
            al_equal(str(xa_air_inst_op(i1)), "l.val.bits") and
            al_num_eq(xa_list_len(a1), 1) and
            al_eq(xa_air_v_op_tag(nth(0, a1)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(0, a1)), r0) and
            al_equal(str(xa_air_inst_op(i2)), "l.eq") and
            al_num_eq(xa_list_len(a2), 2) and
            al_eq(xa_air_v_op_tag(nth(0, a2)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(0, a2)), r1) and
            al_eq(xa_air_v_op_tag(nth(1, a2)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(1, a2)), 7)):
            eb_nm = nth(1, nth(1, ta))
            sb_nm = nth(1, nth(2, ta))
            eb = bmap.get(eb_nm)
            sb = bmap.get(sb_nm)
            if ((not (eb is None)) and
                (not (sb is None)) and
                (not al_equal(eb_nm, sb_nm)) and
                al_num_eq(xa_be_wasm_gd_pred_of(blks, 0, nb, eb_nm, 0), 1) and
                al_num_eq(xa_be_wasm_gd_pred_of(blks, 0, nb, sb_nm, 0), 1) and
                (xa_air_blk_params(eb) is None) and
                (xa_air_blk_params(sb) is None) and
                (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(eb), "handler"))) and
                (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(sb), "handler"))) and
                al_num_eq(xa_air_v_ninsts(xa_air_blk_insts(sb)), 1) and
                (not (xa_air_blk_term(eb) is None)) and
                al_equal(str(xa_air_term_op(xa_air_blk_term(eb))), "jump") and
                (not (xa_air_blk_term(sb) is None)) and
                al_equal(str(xa_air_term_op(xa_air_blk_term(sb))), "jump")):
                ea = xa_air_term_args(xa_air_blk_term(eb))
                sa = xa_air_term_args(xa_air_blk_term(sb))
                ej = nth(1, head(ea))
                sj = nth(1, head(sa))
                eops = nth(2, head(ea))
                sops = nth(2, head(sa))
                sc = xa_air_v_inst_at(xa_air_blk_insts(sb), 0)
                scn = (
                    xa_air_v_callee_name(xa_air_inst_args(sc))
                    if al_equal(str(xa_air_inst_op(sc)), "call.rt")
                    else None
                )
                sdst = xa_be_wasm_gd_dst(sc)
                eni = xa_air_v_ninsts(xa_air_blk_insts(eb))
                e_nil_p = (True if (al_num_eq(eni, 0) and
                    al_num_eq(xa_list_len(eops), 1) and
                    al_eq(xa_air_v_op_tag(head(eops)), sym("imm-nil"))) else ((
                    lambda ei0:
                        (
                            al_equal(str(xa_air_inst_op(ei0)), "h.const") and
                            (
                                al_equal(xa_be_wasm_gd_dst(ei0), xa_air_v_op_arg1(head(eops))) and
                                al_eq(xa_air_v_op_tag(head(xa_air_inst_args(ei0))), sym("imm-nil"))
                            )
                        )
                )(xa_air_v_inst_at(xa_air_blk_insts(eb), 0)) if (al_num_eq(eni, 1) and
                    al_num_eq(xa_list_len(eops), 1) and
                    al_eq(xa_air_v_op_tag(head(eops)), sym("var"))) else None))
                if (al_truthy(e_nil_p) and
                    al_equal(ej, sj) and
                    al_truthy(sdst) and
                    (al_equal(scn, "rt_b_map_get_raw") or al_equal(scn, "rt_b_map_has_raw")) and
                    al_num_eq(xa_list_len(xa_air_inst_args(sc)), 3) and
                    al_equal(nth(1, xa_air_inst_args(sc)), nth(1, a0)) and
                    al_num_eq(xa_list_len(sops), 1) and
                    al_eq(xa_air_v_op_tag(head(sops)), sym("var")) and
                    al_equal(xa_air_v_op_arg1(head(sops)), sdst)):
                    return [sc, sj, sdst]
                else:
                    return None
            else:
                return None
        else:
            return None

# Rewrite a 1-block struct field getter (`chk_struct` + `l.load` + optional `chk_*` + `ret`) to a frameless
# `tailcall.rt rt_wasm_sget_*`, eliminating `__wasm_pro_nat`, `__wasm_epi1`, and locals.
# local
def xa_be_wasm_gd_sget_blks(fn, blks):
    if ((not al_num_eq(xa_air_v_nblks(blks), 1)) or
        (not al_num_eq(xa_list_len(xa_air_fn_params(fn)), 1)) or
        (not al_num_eq(xa_list_len(xa_air_fn_rets(fn)), 1)) or
        (not al_equal(head(xa_air_fn_rets(fn)), "val"))):
        return blks
    else:
        b = xa_air_v_blk_at(blks, 0)
        insts = xa_air_blk_insts(b)
        ni = xa_air_v_ninsts(insts)
        tm = xa_air_blk_term(b)
        if (((not al_num_eq(ni, 3)) and (not al_num_eq(ni, 4))) or
            (tm is None) or
            (not al_equal(str(xa_air_term_op(tm)), "ret")) or
            (not al_num_eq(xa_list_len(xa_air_term_args(tm)), 1)) or
            (not al_eq(xa_air_v_op_tag(head(xa_air_term_args(tm))), sym("var")))):
            return blks
        else:
            p0 = xa_air_v_param_name(head(xa_air_fn_params(fn)))
            rv = xa_air_v_op_arg1(head(xa_air_term_args(tm)))
            i0 = xa_air_v_inst_at(insts, 0)
            i1 = xa_air_v_inst_at(insts, 1)
            i2 = xa_air_v_inst_at(insts, 2)
            svar = xa_be_wasm_gd_dst(i0)
            a1 = xa_air_inst_args(i1)
            a2 = xa_air_inst_args(i2)
            fv = xa_be_wasm_gd_dst(i2)
            ok0 = (
                (
                    (
                        al_equal(fv, rv) and
                        (
                            al_equal(str(xa_air_inst_op(i0)), "h.const") and
                            (
                                al_equal(str(xa_air_inst_op(i1)), "call.rt") and
                                (
                                    al_equal(xa_air_v_callee_name(a1), "rt_wasm_chk_struct") and
                                    (
                                        al_bool(al_num_eq(xa_list_len(a1), 4)) and
                                        (
                                            al_eq(xa_air_v_op_tag(nth(1, a1)), sym("var")) and
                                            (
                                                al_equal(xa_air_v_op_arg1(nth(1, a1)), p0) and
                                                (
                                                    al_eq(xa_air_v_op_tag(nth(2, a1)), sym("imm-i")) and
                                                    (
                                                        al_eq(xa_air_v_op_tag(nth(3, a1)), sym("var")) and
                                                        (
                                                            al_equal(xa_air_v_op_arg1(nth(3, a1)), svar) and
                                                            (
                                                                al_equal(str(xa_air_inst_op(i2)), "l.load") and
                                                                (
                                                                    al_bool(al_num_eq(xa_list_len(a2), 3)) and
                                                                    (
                                                                        al_equal(xa_air_v_op_arg1(nth(0, a2)), "val") and
                                                                        (
                                                                            al_eq(xa_air_v_op_tag(nth(1, a2)), sym("var")) and
                                                                            (
                                                                                al_equal(xa_air_v_op_arg1(nth(1, a2)), p0) and
                                                                                al_eq(xa_air_v_op_tag(nth(2, a2)), sym("imm-i"))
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
                    if al_truthy(fv)
                    else None
                )
                if al_truthy(svar)
                else None
            )
            if (not al_truthy(ok0)):
                return blks
            else:
                base_args = [[sym("var"), p0], nth(2, a1), [sym("var"), svar], nth(2, a2)]
                tcall = (
                    cons([sym("imm-sym"), "rt_wasm_sget_any"], base_args)
                    if al_num_eq(ni, 3)
                    else (
                        lambda i3:
                            (
                                lambda a3:
                                    (
                                        lambda c3:
                                            (cons([sym("imm-sym"), "rt_wasm_sget_i64"], base_args) if (al_equal(c3, "rt_wasm_chk_i64") and
                                                al_num_eq(xa_list_len(a3), 2) and
                                                al_eq(xa_air_v_op_tag(nth(1, a3)), sym("var")) and
                                                al_equal(xa_air_v_op_arg1(nth(1, a3)), fv)) else (cons([sym("imm-sym"), "rt_wasm_sget_int"], base_args) if (al_equal(c3, "rt_wasm_chk_int") and
                                                al_num_eq(xa_list_len(a3), 2) and
                                                al_eq(xa_air_v_op_tag(nth(1, a3)), sym("var")) and
                                                al_equal(xa_air_v_op_arg1(nth(1, a3)), fv)) else (cons([sym("imm-sym"), "rt_wasm_sget_tag2"], base_args) if (al_equal(c3, "rt_wasm_chk_tag2") and
                                                al_num_eq(xa_list_len(a3), 2) and
                                                al_eq(xa_air_v_op_tag(nth(1, a3)), sym("var")) and
                                                al_equal(xa_air_v_op_arg1(nth(1, a3)), fv)) else (cons([sym("imm-sym"), "rt_wasm_sget_pair"], base_args) if (al_equal(c3, "rt_wasm_chk_pair") and
                                                al_num_eq(xa_list_len(a3), 2) and
                                                al_eq(xa_air_v_op_tag(nth(1, a3)), sym("var")) and
                                                al_equal(xa_air_v_op_arg1(nth(1, a3)), fv)) else (cons([sym("imm-sym"), "rt_wasm_sget_sub"], xa_append_fast(base_args, [nth(2, a3)])) if (al_equal(c3, "rt_wasm_chk_sub") and
                                                al_num_eq(xa_list_len(a3), 3) and
                                                al_eq(xa_air_v_op_tag(nth(1, a3)), sym("var")) and
                                                al_equal(xa_air_v_op_arg1(nth(1, a3)), fv) and
                                                al_eq(xa_air_v_op_tag(nth(2, a3)), sym("imm-i"))) else None)))))
                                    )((xa_air_v_callee_name(a3) if al_equal(str(xa_air_inst_op(i3)), "call.rt") else None))
                            )(xa_air_inst_args(i3))
                    )(xa_air_v_inst_at(insts, 3))
                )
                if (tcall is None):
                    return blks
                else:
                    return xa_air_list_to_vec(
                        [
                            xa_air_mk_blk(
                                xa_air_blk_id(b),
                                xa_air_blk_name(b),
                                xa_air_blk_params(b),
                                xa_air_list_to_vec([i0]),
                                xa_air_mk_term("tailcall.rt", tcall, xa_air_term_src(tm), None),
                                xa_air_blk_attrs(b)
                            )
                        ]
                    )

# Run guard/alloc outlining, 2-arm ADT match outlining, cold-trap/const-ret dedup, and jump-chain merging on `fn`.
# local
def xa_be_wasm_diet_guards_fn(fn, dm, dbg_p):
    blks0 = xa_air_fn_blocks(fn)
    nb0 = xa_air_v_nblks(blks0)
    if (nb0 <= 0):
        return fn
    else:
        sc = xa_be_wasm_gd_scan_blks(blks0, 0, nb0, {}, {})
        vt0 = (lambda v: ({} if (v is None) else v))(xa_air_fn_valtbl(fn))
        ol = xa_be_wasm_gd_outline_blks(blks0, 0, nb0, head(sc), tail(sc), dm, vt0, 0, None)
        blks1 = nth(0, ol)
        vt1 = nth(1, ol)
        entry = xa_air_blk_name(xa_air_v_blk_at(blks1, 0))
        redir = xa_be_wasm_gd_trap_redir(blks1, al_wrap((nb0 - 1)), entry, dbg_p, {}, {})
        blks2 = (
            blks1
            if al_num_eq(al_len(redir), 0)
            else xa_be_wasm_gd_apply_redir(blks1, 0, nb0, redir, None)
        )
        st = xa_be_wasm_sf_blks(blks2, 0, nb0, None, {}, {}, {}, {})
        reach = xa_be_wasm_cfg_reach([entry], {}, nth(3, st))
        rcfg = xa_be_wasm_build_reach_cfg(blks2, 0, nb0, reach, nth(3, st), {}, {}, {})
        blks3 = xa_be_wasm_gd_prune_merge(blks2, 0, nb0, entry, reach, nth(2, st), nth(0, rcfg), {}, {}, None)
        nb3 = xa_air_v_nblks(blks3)
        sc3 = xa_be_wasm_gd_scan_blks(blks3, 0, nb3, {}, {})
        in3 = xa_be_wasm_gd_pred_counts(blks3, 0, nb3, {})
        m2r = xa_be_wasm_gd_match2_blks(blks3, 0, nb3, entry, head(sc3), tail(sc3), in3, vt1, 0, None)
        blks4 = nth(0, m2r)
        __th_1 = (
            blks4
            if al_num_eq(nth(2, m2r), 0)
            else (
                lambda st4:
                    (
                        lambda r4:
                            (
                                lambda rc4:
                                    xa_be_wasm_gd_prune_merge(blks4, 0, nb3, entry, r4, nth(2, st4), nth(0, rc4), {}, {}, None)
                            )(xa_be_wasm_build_reach_cfg(blks4, 0, nb3, r4, nth(3, st4), {}, {}, {}))
                    )(xa_be_wasm_cfg_reach([entry], {}, nth(3, st4)))
            )(xa_be_wasm_sf_blks(blks4, 0, nb3, None, {}, {}, {}, {}))
        )
        __th_2 = xa_be_wasm_gd_sget_blks(fn, __th_1)
        return xa_air_opt_rebuild_fn(fn, __th_2)

# Map `xa-be-wasm-diet-guards-fn` over function list `fns`.
# local
def xa_be_wasm_diet_guards_fns(fns, dm, dbg_p, acc):
    if (fns is None):
        return reverse(acc)
    else:
        return xa_be_wasm_diet_guards_fns(tail(fns), dm, dbg_p, cons(xa_be_wasm_diet_guards_fn(head(fns), dm, dbg_p), acc))

# Apply compact Wasm32 guard/alloc outlining, cold-trap dedup, jump-chain merging, and immediate non-rooting.
def xa_be_wasm_diet_guards_mod(lmod, dm, dbg_p):
    fns1 = xa_be_wasm_diet_guards_fns(xa_air_mod_funcs(lmod), dm, dbg_p, None)
    eng = {}
    if1 = xa_be_wasm_imm_ret_round(fns1, {}, {}, eng)
    if2 = xa_be_wasm_imm_ret_round(fns1, if1, if1, eng)
    fns2 = xa_be_wasm_stamp_imm_fns(fns1, if2, eng, None)
    return xa_air_mk_mod(xa_air_mod_name(lmod), xa_air_mod_data(lmod), fns2, xa_air_mod_attrs(lmod))

# Map Wasm section ID to its canonical Wasm spec order rank (0 for custom, -1 for unknown).
# local
def xa_be_wasm_v_sec_rank(id):
    if al_num_eq(id, 0):
        return 0
    elif ((id >= 1) and (id <= 5)):
        return id
    elif al_num_eq(id, 13):
        return 6
    elif ((id >= 6) and (id <= 9)):
        return al_wrap((id + 1))
    elif al_num_eq(id, 12):
        return 11
    elif al_num_eq(id, 10):
        return 12
    elif al_num_eq(id, 11):
        return 13
    else:
        return -1

# Read integer counter `k` from binary-verifier state map `st` (defaulting to 0).
# local
def xa_be_wasm_v_sget(st, k):
    v = st.get(k)
    if (v is None):
        return 0
    else:
        return v

# True when Wasm options map `wo` enables flag `k`.
# local
def xa_be_wasm_v_wo(wo, k):
    return (al_bool((not (wo is None))) and al_bool((not (wo.get(k) is None))))

# Decode an unsigned LEB128 integer (up to 5 bytes, <= 2^32-1) from byte vector `bv[pos..end)`; returns `(val . next-pos)` or error string.
# local
def xa_be_wasm_v_uleb(bv, pos, end, sh, acc):
    if (pos >= end):
        return "truncated ULEB128"
    elif (sh > 28):
        return "overlong ULEB128 (>5 bytes)"
    else:
        b = al_vec_ref(bv, pos)
        lo = (b & 127)
        v = (acc | al_wrap((lo << (sh & 63))))
        if (al_num_eq(sh, 28) and (lo >= 16)):
            return "ULEB128 exceeds u32"
        elif al_num_eq((b & 128), 0):
            return cons(v, al_wrap((pos + 1)))
        else:
            return xa_be_wasm_v_uleb(bv, al_wrap((pos + 1)), end, al_wrap((sh + 7)), v)

# Decode a signed LEB128 i32 immediate (up to 5 bytes, validating 5th-byte sign bits) from `bv[pos..end)`.
# local
def xa_be_wasm_v_sleb32(bv, pos, end, sh, acc):
    if (pos >= end):
        return "truncated SLEB128"
    elif (sh > 28):
        return "overlong SLEB128 (>5 bytes)"
    else:
        b = al_vec_ref(bv, pos)
        lo = (b & 127)
        v = (acc | al_wrap((lo << (sh & 63))))
        if (al_num_eq(sh, 28) and (not al_num_eq((b & 128), 0))):
            return "overlong SLEB128 (>5 bytes)"
        elif (al_num_eq(sh, 28) and (not (al_num_eq((b & 120), 0) or al_num_eq((b & 120), 120)))):
            return "SLEB128 5th byte has invalid sign extension bits"
        elif al_num_eq((b & 128), 0):
            ns = al_wrap((sh + 7))
            sv = ((lambda u32: ((u32 - 4294967296) if (not al_num_eq((b & 8), 0)) else u32))((v & 4294967295)) if al_num_eq(sh, 28) else (al_wrap((v - al_wrap((1 << (ns & 63))))) if ((ns < 32) and (not al_num_eq((b & 64), 0))) else v))
            return cons(sv, al_wrap((pos + 1)))
        else:
            return xa_be_wasm_v_sleb32(bv, al_wrap((pos + 1)), end, al_wrap((sh + 7)), v)

# Skip a signed LEB128 i64 immediate (up to 10 bytes, validating 10th-byte sign bits) from `bv[pos..end)`; returns next offset or error string.
# local
def xa_be_wasm_v_skip_sleb64(bv, pos, end, k):
    if (pos >= end):
        return "truncated SLEB64"
    elif (k >= 10):
        return "overlong SLEB64 (>10 bytes)"
    else:
        b = al_vec_ref(bv, pos)
        if (al_num_eq(k, 9) and (not al_num_eq((b & 128), 0))):
            return "overlong SLEB64 (>10 bytes)"
        elif (al_num_eq(k, 9) and (not (al_num_eq(b, 0) or al_num_eq(b, 127)))):
            return "SLEB64 10th byte has invalid sign extension bits"
        elif al_num_eq((b & 128), 0):
            return al_wrap((pos + 1))
        else:
            return xa_be_wasm_v_skip_sleb64(bv, al_wrap((pos + 1)), end, al_wrap((k + 1)))

# True when `vt` is a valid Wasm value type byte (i32/i64/f32/f64/v128/funcref/externref).
# local
def xa_be_wasm_v_valtype_p(vt):
    return (
        al_bool(al_num_eq(vt, 127)) or
        (
            al_bool(al_num_eq(vt, 126)) or
            (
                al_bool(al_num_eq(vt, 125)) or
                (
                    al_bool(al_num_eq(vt, 124)) or
                    (al_bool(al_num_eq(vt, 123)) or (al_bool(al_num_eq(vt, 112)) or al_bool(al_num_eq(vt, 111))))
                )
            )
        )
    )

# True when `vt` is a valid Wasm value type allowed under options `wo` (rejecting `v128` under `--wasm-no-simd`).
# local
def xa_be_wasm_v_valtype_ok_p(vt, wo):
    return (
        (al_bool((not al_num_eq(vt, 123))) or al_bool((not al_truthy(xa_be_wasm_v_wo(wo, "no-simd")))))
        if al_truthy(xa_be_wasm_v_valtype_p(vt))
        else None
    )

# True when `rt` is a valid Wasm reference type byte (`funcref` 0x70 or `externref` 0x6F).
# local
def xa_be_wasm_v_reftype_p(rt):
    return (al_bool(al_num_eq(rt, 112)) or al_bool(al_num_eq(rt, 111)))

# Skip `rem` value type bytes in `bv[pos..end)`, validating each against `wo`; returns next offset or error string.
# local
def xa_be_wasm_v_valtypes(bv, pos, end, rem, wo):
    if (rem <= 0):
        return pos
    elif (pos >= end):
        return "truncated valtype vector"
    elif (not al_truthy(xa_be_wasm_v_valtype_ok_p(al_vec_ref(bv, pos), wo))):
        return ("invalid or forbidden valtype byte " + str(al_vec_ref(bv, pos)))
    else:
        return xa_be_wasm_v_valtypes(bv, al_wrap((pos + 1)), end, al_wrap((rem - 1)), wo)

# Verify all `rem` function type entries in Wasm Type section (`id == 1`); returns nil or error string.
# local
def xa_be_wasm_v_types(bv, pos, end, rem, wo):
    if (rem <= 0):
        if al_num_eq(pos, end):
            return None
        else:
            return "trailing bytes in Type section"
    elif (pos >= end):
        return "truncated Type section entry"
    elif (not al_num_eq(al_vec_ref(bv, pos), 96)):
        return ("invalid Type section form byte " + str(al_vec_ref(bv, pos)))
    else:
        pr = xa_be_wasm_v_uleb(bv, al_wrap((pos + 1)), end, 0, 0)
        if stringp(pr):
            return ("Type params: " + pr)
        else:
            p1 = xa_be_wasm_v_valtypes(bv, tail(pr), end, head(pr), wo)
            if stringp(p1):
                return ("Type params: " + p1)
            else:
                rr = xa_be_wasm_v_uleb(bv, p1, end, 0, 0)
                if stringp(rr):
                    return ("Type results: " + rr)
                else:
                    p2 = xa_be_wasm_v_valtypes(bv, tail(rr), end, head(rr), wo)
                    if stringp(p2):
                        return ("Type results: " + p2)
                    else:
                        return xa_be_wasm_v_types(bv, p2, end, al_wrap((rem - 1)), wo)

# Skip `rem` local-declaration `(count, valtype)` entries inside a Wasm Code body; checks valtypes and u32 total cap.
# local
def xa_be_wasm_v_skip_locals(bv, pos, end, rem, tot, wo):
    if (rem <= 0):
        return pos
    else:
        cr = xa_be_wasm_v_uleb(bv, pos, end, 0, 0)
        if stringp(cr):
            return cr
        else:
            p1 = tail(cr)
            ntot = (tot + head(cr))
            if (ntot > 4294967295):
                return "local count sum exceeds u32 in Code body"
            elif (p1 >= end):
                return "truncated local valtype in Code body"
            elif (not al_truthy(xa_be_wasm_v_valtype_ok_p(al_vec_ref(bv, p1), wo))):
                return ("invalid or forbidden local valtype byte " + str(al_vec_ref(bv, p1)))
            else:
                return xa_be_wasm_v_skip_locals(bv, al_wrap((p1 + 1)), end, al_wrap((rem - 1)), ntot, wo)

# Verify `rem` ULEB128 type indices inside the Wasm Function section against `ntypes` and exact section boundary.
# local
def xa_be_wasm_v_func_sec(bv, pos, end, rem, ntypes):
    if (rem <= 0):
        if al_num_eq(pos, end):
            return None
        else:
            return "trailing bytes in Function section"
    else:
        tr = xa_be_wasm_v_uleb(bv, pos, end, 0, 0)
        if stringp(tr):
            return ("Function section type index: " + tr)
        elif (head(tr) >= ntypes):
            return ("Function section type index " + (str(head(tr)) + (" out of bounds (ntypes=" + (str(ntypes) + ")"))))
        else:
            return xa_be_wasm_v_func_sec(bv, tail(tr), end, al_wrap((rem - 1)), ntypes)

# Verify Wasm limits `(flag min [max])` at `bv[pos..end)` with upper bound `max-lim`; returns `(min . next-pos)` or error string.
# local
def xa_be_wasm_v_limits(bv, pos, end, allow_shared, max_lim):
    if (pos >= end):
        return "truncated limits flag"
    else:
        fl = al_vec_ref(bv, pos)
        has_max = (True if al_num_eq(fl, 1) else (al_bool(al_num_eq(fl, 3)) if al_truthy(allow_shared) else None))
        ok_fl = (
            True
            if al_num_eq(fl, 0)
            else (True if al_num_eq(fl, 1) else (al_bool(al_num_eq(fl, 3)) if al_truthy(allow_shared) else None))
        )
        if (not al_truthy(ok_fl)):
            return ("invalid limits flag " + str(fl))
        else:
            rmin = xa_be_wasm_v_uleb(bv, al_wrap((pos + 1)), end, 0, 0)
            if stringp(rmin):
                return ("limits min: " + rmin)
            elif (head(rmin) > max_lim):
                return ("limits min exceeds " + str(max_lim))
            elif (not al_truthy(has_max)):
                return cons(head(rmin), tail(rmin))
            else:
                rmax = xa_be_wasm_v_uleb(bv, tail(rmin), end, 0, 0)
                if stringp(rmax):
                    return ("limits max: " + rmax)
                elif (head(rmax) > max_lim):
                    return ("limits max exceeds " + str(max_lim))
                elif (head(rmin) > head(rmax)):
                    return "limits min exceeds max"
                else:
                    return cons(head(rmin), tail(rmax))

# Skip a UTF-8 length-prefixed name in `bv[pos..end)`; returns next offset or error string.
# local
def xa_be_wasm_v_skip_name(bv, pos, end):
    lr = xa_be_wasm_v_uleb(bv, pos, end, 0, 0)
    if stringp(lr):
        return ("name: " + lr)
    else:
        p1 = al_wrap((tail(lr) + head(lr)))
        if (p1 > end):
            return "name overruns section"
        else:
            return p1

# Collect bytes `bv[pos..end)` into a forward byte list for injective export-name deduplication.
# local
def xa_be_wasm_v_slice_bs(bv, pos, end, acc):
    if (pos >= end):
        return reverse(acc)
    else:
        return xa_be_wasm_v_slice_bs(bv, al_wrap((pos + 1)), end, cons(al_vec_ref(bv, pos), acc))

# Verify a Custom section (`id == 0`) name framing and `--wasm-strip` `"name"` omission.
# local
def xa_be_wasm_v_custom(bv, p0, p1, wo):
    lr = xa_be_wasm_v_uleb(bv, p0, p1, 0, 0)
    if stringp(lr):
        return ("Custom section name: " + lr)
    else:
        nlen = head(lr)
        ns = tail(lr)
        ne = al_wrap((ns + nlen))
        if (ne > p1):
            return "Custom section name overruns section"
        elif (al_truthy(xa_be_wasm_v_wo(wo, "strip")) and
            al_num_eq(nlen, 4) and
            al_num_eq(al_vec_ref(bv, ns), 110) and
            al_num_eq(al_vec_ref(bv, al_wrap((ns + 1))), 97) and
            al_num_eq(al_vec_ref(bv, al_wrap((ns + 2))), 109) and
            al_num_eq(al_vec_ref(bv, al_wrap((ns + 3))), 101)):
            return "Custom \"name\" section emitted under --wasm-strip"
        else:
            return None

# Parse `rem` Import section entries (`id == 2`), validating descriptors, type indices, and single-memory uniqueness.
# local
def xa_be_wasm_v_imports(bv, pos, end, rem, st, wo):
    if (rem <= 0):
        if al_num_eq(pos, end):
            return st
        else:
            return "trailing bytes in Import section"
    else:
        p1 = xa_be_wasm_v_skip_name(bv, pos, end)
        if stringp(p1):
            return ("import module " + p1)
        else:
            p2 = xa_be_wasm_v_skip_name(bv, p1, end)
            if stringp(p2):
                return ("import field " + p2)
            elif (p2 >= end):
                return "truncated import descriptor"
            else:
                kind = al_vec_ref(bv, p2)
                p3 = al_wrap((p2 + 1))
                ntypes = xa_be_wasm_v_sget(st, "ntypes")
                if al_num_eq(kind, 0):
                    tr = xa_be_wasm_v_uleb(bv, p3, end, 0, 0)
                    if stringp(tr):
                        return tr
                    elif (head(tr) >= ntypes):
                        return "function import type index out of bounds"
                    else:
                        return xa_be_wasm_v_imports(bv, tail(tr), end, al_wrap((rem - 1)), map_put(st, "nimp-fn", al_wrap((xa_be_wasm_v_sget(st, "nimp-fn") + 1))), wo)
                elif al_num_eq(kind, 1):
                    if (p3 >= end):
                        return "truncated table import"
                    elif (not al_truthy(xa_be_wasm_v_reftype_p(al_vec_ref(bv, p3)))):
                        return "invalid table import reftype"
                    else:
                        lr = xa_be_wasm_v_limits(bv, al_wrap((p3 + 1)), end, None, 4294967295)
                        if stringp(lr):
                            return lr
                        else:
                            return xa_be_wasm_v_imports(bv, tail(lr), end, al_wrap((rem - 1)), map_put(st, "nimp-tab", al_wrap((xa_be_wasm_v_sget(st, "nimp-tab") + 1))), wo)
                elif al_num_eq(kind, 2):
                    if (xa_be_wasm_v_sget(st, "nmem") > 0):
                        return "multiple linear memories declared/imported"
                    else:
                        lr = xa_be_wasm_v_limits(bv, p3, end, True, 65536)
                        if stringp(lr):
                            return lr
                        else:
                            return xa_be_wasm_v_imports(bv, tail(lr), end, al_wrap((rem - 1)), map_put(map_put(st, "nmem", 1), "min-pages", head(lr)), wo)
                elif al_num_eq(kind, 3):
                    if (al_wrap((p3 + 2)) > end):
                        return "truncated global import"
                    elif (not al_truthy(xa_be_wasm_v_valtype_ok_p(al_vec_ref(bv, p3), wo))):
                        return "invalid or forbidden global import valtype"
                    elif ((not al_num_eq(al_vec_ref(bv, al_wrap((p3 + 1))), 0)) and
                        (not al_num_eq(al_vec_ref(bv, al_wrap((p3 + 1))), 1))):
                        return "invalid global import mutability flag"
                    else:
                        return xa_be_wasm_v_imports(bv, al_wrap((p3 + 2)), end, al_wrap((rem - 1)), map_put(st, "nimp-glob", al_wrap((xa_be_wasm_v_sget(st, "nimp-glob") + 1))), wo)
                elif al_num_eq(kind, 4):
                    if al_truthy(xa_be_wasm_v_wo(wo, "no-eh")):
                        return "tag import emitted under --wasm-no-eh"
                    elif (p3 >= end):
                        return "truncated tag import"
                    elif (not al_num_eq(al_vec_ref(bv, p3), 0)):
                        return "invalid tag import attribute byte"
                    else:
                        tr = xa_be_wasm_v_uleb(bv, al_wrap((p3 + 1)), end, 0, 0)
                        if stringp(tr):
                            return tr
                        elif (head(tr) >= ntypes):
                            return "tag import type index out of bounds"
                        else:
                            return xa_be_wasm_v_imports(bv, tail(tr), end, al_wrap((rem - 1)), map_put(st, "ntag", al_wrap((xa_be_wasm_v_sget(st, "ntag") + 1))), wo)
                else:
                    return ("unknown import kind " + str(kind))

# Verify `rem` Table section (`id == 4`) entries; returns nil or error string.
# local
def xa_be_wasm_v_tables(bv, pos, end, rem):
    if (rem <= 0):
        if al_num_eq(pos, end):
            return None
        else:
            return "trailing bytes in Table section"
    elif (pos >= end):
        return "truncated Table entry"
    elif (not al_truthy(xa_be_wasm_v_reftype_p(al_vec_ref(bv, pos)))):
        return "invalid Table reftype byte"
    else:
        lr = xa_be_wasm_v_limits(bv, al_wrap((pos + 1)), end, None, 4294967295)
        if stringp(lr):
            return ("Table limits: " + lr)
        else:
            return xa_be_wasm_v_tables(bv, tail(lr), end, al_wrap((rem - 1)))

# Verify `rem` Tag section (`id == 13`) entries against `ntypes` and `--wasm-no-eh`; returns nil or error string.
# local
def xa_be_wasm_v_tags(bv, pos, end, rem, ntypes, wo):
    if al_truthy(xa_be_wasm_v_wo(wo, "no-eh")):
        return "Tag section emitted under --wasm-no-eh"
    elif (rem <= 0):
        if al_num_eq(pos, end):
            return None
        else:
            return "trailing bytes in Tag section"
    elif (pos >= end):
        return "truncated Tag entry"
    elif (not al_num_eq(al_vec_ref(bv, pos), 0)):
        return "invalid Tag attribute byte"
    else:
        tr = xa_be_wasm_v_uleb(bv, al_wrap((pos + 1)), end, 0, 0)
        if stringp(tr):
            return ("Tag type index: " + tr)
        elif (head(tr) >= ntypes):
            return "Tag type index out of bounds"
        else:
            return xa_be_wasm_v_tags(bv, tail(tr), end, al_wrap((rem - 1)), ntypes, wo)

# Verify one constant expression in `bv[pos..end)` ending in `0x0B`; returns next offset after `0x0B` or error string.
# local
def xa_be_wasm_v_const_expr(bv, pos, end, st, wo):
    if (pos >= end):
        return "truncated constant expression"
    else:
        op = al_vec_ref(bv, pos)
        p1 = al_wrap((pos + 1))
        if al_num_eq(op, 11):
            return p1
        elif al_num_eq(op, 65):
            r = xa_be_wasm_v_sleb32(bv, p1, end, 0, 0)
            if stringp(r):
                return r
            else:
                return xa_be_wasm_v_const_expr(bv, tail(r), end, st, wo)
        elif al_num_eq(op, 66):
            p2 = xa_be_wasm_v_skip_sleb64(bv, p1, end, 0)
            if stringp(p2):
                return p2
            else:
                return xa_be_wasm_v_const_expr(bv, p2, end, st, wo)
        elif al_num_eq(op, 67):
            if (al_wrap((p1 + 4)) > end):
                return "truncated f32.const"
            else:
                return xa_be_wasm_v_const_expr(bv, al_wrap((p1 + 4)), end, st, wo)
        elif al_num_eq(op, 68):
            if (al_wrap((p1 + 8)) > end):
                return "truncated f64.const"
            else:
                return xa_be_wasm_v_const_expr(bv, al_wrap((p1 + 8)), end, st, wo)
        elif al_num_eq(op, 35):
            r = xa_be_wasm_v_uleb(bv, p1, end, 0, 0)
            if stringp(r):
                return r
            elif (head(r) >= xa_be_wasm_v_sget(st, "nimp-glob")):
                return "const expr global.get out of imported-global bounds"
            else:
                return xa_be_wasm_v_const_expr(bv, tail(r), end, st, wo)
        elif al_num_eq(op, 208):
            if ((p1 >= end) or (not al_truthy(xa_be_wasm_v_reftype_p(al_vec_ref(bv, p1))))):
                return "invalid ref.null reftype in const expr"
            else:
                return xa_be_wasm_v_const_expr(bv, al_wrap((p1 + 1)), end, st, wo)
        elif al_num_eq(op, 210):
            r = xa_be_wasm_v_uleb(bv, p1, end, 0, 0)
            nf = al_wrap((xa_be_wasm_v_sget(st, "nimp-fn") + xa_be_wasm_v_sget(st, "nfunc")))
            if stringp(r):
                return r
            elif (head(r) >= nf):
                return "const expr ref.func index out of bounds"
            else:
                return xa_be_wasm_v_const_expr(bv, tail(r), end, st, wo)
        elif al_num_eq(op, 253):
            if al_truthy(xa_be_wasm_v_wo(wo, "no-simd")):
                return "SIMD v128.const emitted under --wasm-no-simd"
            elif ((p1 >= end) or (not al_num_eq(al_vec_ref(bv, p1), 12)) or (al_wrap((p1 + 17)) > end)):
                return "invalid or truncated SIMD const expr"
            else:
                return xa_be_wasm_v_const_expr(bv, al_wrap((p1 + 17)), end, st, wo)
        else:
            return ("invalid opcode " + (str(op) + " in constant expression"))

# Verify `rem` Global section (`id == 6`) entries; returns nil or error string.
# local
def xa_be_wasm_v_globals(bv, pos, end, rem, st, wo):
    if (rem <= 0):
        if al_num_eq(pos, end):
            return None
        else:
            return "trailing bytes in Global section"
    elif (al_wrap((pos + 2)) > end):
        return "truncated Global entry"
    elif (not al_truthy(xa_be_wasm_v_valtype_ok_p(al_vec_ref(bv, pos), wo))):
        return "invalid or forbidden Global valtype"
    elif ((not al_num_eq(al_vec_ref(bv, al_wrap((pos + 1))), 0)) and
        (not al_num_eq(al_vec_ref(bv, al_wrap((pos + 1))), 1))):
        return "invalid Global mutability flag"
    else:
        p2 = xa_be_wasm_v_const_expr(bv, al_wrap((pos + 2)), end, st, wo)
        if stringp(p2):
            return ("Global init: " + p2)
        else:
            return xa_be_wasm_v_globals(bv, p2, end, al_wrap((rem - 1)), st, wo)

# Verify `rem` Export section (`id == 7`) entries: unique names, valid kind, and in-bounds index.
# local
def xa_be_wasm_v_exports(bv, pos, end, rem, st, seen):
    if (rem <= 0):
        if al_num_eq(pos, end):
            return None
        else:
            return "trailing bytes in Export section"
    else:
        lr = xa_be_wasm_v_uleb(bv, pos, end, 0, 0)
        if stringp(lr):
            return ("Export name: " + lr)
        else:
            ns = tail(lr)
            ne = al_wrap((ns + head(lr)))
            if (ne > end):
                return "Export name overruns section"
            elif (ne >= end):
                return "truncated Export descriptor"
            else:
                nk = format_sexp(xa_be_wasm_v_slice_bs(bv, ns, ne, None))
                kind = al_vec_ref(bv, ne)
                ir = xa_be_wasm_v_uleb(bv, al_wrap((ne + 1)), end, 0, 0)
                if (not (seen.get(nk) is None)):
                    return "duplicate Export name"
                elif stringp(ir):
                    return ("Export index: " + ir)
                else:
                    idx = head(ir)
                    lim = (al_wrap((xa_be_wasm_v_sget(st, "nimp-fn") + xa_be_wasm_v_sget(st, "nfunc"))) if al_num_eq(kind, 0) else (al_wrap((xa_be_wasm_v_sget(st, "nimp-tab") + xa_be_wasm_v_sget(st, "ntab"))) if al_num_eq(kind, 1) else (xa_be_wasm_v_sget(st, "nmem") if al_num_eq(kind, 2) else (al_wrap((xa_be_wasm_v_sget(st, "nimp-glob") + xa_be_wasm_v_sget(st, "nglob"))) if al_num_eq(kind, 3) else (xa_be_wasm_v_sget(st, "ntag") if al_num_eq(kind, 4) else -1)))))
                    if (lim < 0):
                        return ("unknown Export kind " + str(kind))
                    elif (idx >= lim):
                        return ("Export index " + (str(idx) + (" out of bounds for kind " + str(kind))))
                    else:
                        return xa_be_wasm_v_exports(bv, tail(ir), end, al_wrap((rem - 1)), st, map_put(seen, nk, True))

# Verify `rem` function indices in an Element segment against total function count `nf`.
# local
def xa_be_wasm_v_elem_fidxs(bv, pos, end, rem, nf):
    if (rem <= 0):
        return pos
    else:
        fr = xa_be_wasm_v_uleb(bv, pos, end, 0, 0)
        if stringp(fr):
            return ("Element func index: " + fr)
        elif (head(fr) >= nf):
            return "Element func index out of bounds"
        else:
            return xa_be_wasm_v_elem_fidxs(bv, tail(fr), end, al_wrap((rem - 1)), nf)

# Verify `rem` active Element segments (`id == 9`); returns nil or error string.
# local
def xa_be_wasm_v_elems(bv, pos, end, rem, st):
    if (rem <= 0):
        if al_num_eq(pos, end):
            return None
        else:
            return "trailing bytes in Element section"
    elif (al_wrap((xa_be_wasm_v_sget(st, "nimp-tab") + xa_be_wasm_v_sget(st, "ntab"))) <= 0):
        return "Element segment present without table"
    else:
        fr = xa_be_wasm_v_uleb(bv, pos, end, 0, 0)
        if stringp(fr):
            return ("Element flag: " + fr)
        elif (not al_num_eq(head(fr), 0)):
            return "unsupported non-active Element segment flag"
        elif ((tail(fr) >= end) or (not al_num_eq(al_vec_ref(bv, tail(fr)), 65))):
            return "Element segment expected i32.const offset"
        else:
            or1 = xa_be_wasm_v_sleb32(bv, al_wrap((tail(fr) + 1)), end, 0, 0)
            if stringp(or1):
                return ("Element offset: " + or1)
            elif ((tail(or1) >= end) or (not al_num_eq(al_vec_ref(bv, tail(or1)), 11))):
                return "Element offset missing 0x0B end"
            else:
                nr = xa_be_wasm_v_uleb(bv, al_wrap((tail(or1) + 1)), end, 0, 0)
                if stringp(nr):
                    return ("Element func count: " + nr)
                else:
                    p2 = xa_be_wasm_v_elem_fidxs(bv, tail(nr), end, head(nr), al_wrap((xa_be_wasm_v_sget(st, "nimp-fn") + xa_be_wasm_v_sget(st, "nfunc"))))
                    if stringp(p2):
                        return p2
                    else:
                        return xa_be_wasm_v_elems(bv, p2, end, al_wrap((rem - 1)), st)

# Verify `rem` ULEB128 branch labels in `br_table` are each `< depth`; returns next offset or error string.
# local
def xa_be_wasm_v_br_tbl(bv, pos, end, rem, depth):
    if (rem <= 0):
        return pos
    else:
        lr = xa_be_wasm_v_uleb(bv, pos, end, 0, 0)
        if stringp(lr):
            return ("br_table label: " + lr)
        elif (head(lr) >= depth):
            return "br_table label exceeds block nesting depth"
        else:
            return xa_be_wasm_v_br_tbl(bv, tail(lr), end, al_wrap((rem - 1)), depth)

# Verify 16 `i8x16.shuffle` lane bytes in `bv[pos..pos+16)` are all `< 32`; returns `pos+16` or error string.
# local
def xa_be_wasm_v_shuf_lanes(bv, pos, end, k):
    if (k >= 16):
        return pos
    elif (pos >= end):
        return "truncated i8x16.shuffle lane mask"
    elif (al_vec_ref(bv, pos) >= 32):
        return "i8x16.shuffle lane index >= 32"
    else:
        return xa_be_wasm_v_shuf_lanes(bv, al_wrap((pos + 1)), end, al_wrap((k + 1)))

# Maximum valid lane index for a SIMD128 lane extract/replace/load/store sub-opcode, or 0 if not a lane op.
# local
def xa_be_wasm_v_simd_lane_max(sub):
    if (((sub >= 21) and (sub <= 23)) or al_num_eq(sub, 84) or al_num_eq(sub, 88)):
        return 16
    elif (((sub >= 24) and (sub <= 26)) or al_num_eq(sub, 85) or al_num_eq(sub, 89)):
        return 8
    elif (((sub >= 27) and (sub <= 28)) or
        ((sub >= 31) and (sub <= 32)) or
        al_num_eq(sub, 86) or
        al_num_eq(sub, 90)):
        return 4
    elif (((sub >= 29) and (sub <= 30)) or
        ((sub >= 33) and (sub <= 34)) or
        al_num_eq(sub, 87) or
        al_num_eq(sub, 91)):
        return 2
    else:
        return 0

# Verify immediates of a `0xFD` SIMD128 instruction starting after `0xFD`; returns next offset or error string.
# local
def xa_be_wasm_v_inst_simd(bv, pos, end, st, wo):
    if al_truthy(xa_be_wasm_v_wo(wo, "no-simd")):
        return "SIMD128 opcode emitted under --wasm-no-simd"
    else:
        sr = xa_be_wasm_v_uleb(bv, pos, end, 0, 0)
        if stringp(sr):
            return ("SIMD sub-opcode: " + sr)
        else:
            sub = head(sr)
            p = tail(sr)
            nmem = xa_be_wasm_v_sget(st, "nmem")
            if ((sub <= 11) or al_num_eq(sub, 92) or al_num_eq(sub, 93)):
                if (nmem <= 0):
                    return "SIMD memory op without linear memory"
                else:
                    r1 = xa_be_wasm_v_uleb(bv, p, end, 0, 0)
                    if stringp(r1):
                        return r1
                    else:
                        r2 = xa_be_wasm_v_uleb(bv, tail(r1), end, 0, 0)
                        if stringp(r2):
                            return r2
                        else:
                            return tail(r2)
            elif al_num_eq(sub, 12):
                if (al_wrap((p + 16)) > end):
                    return "truncated v128.const"
                else:
                    return al_wrap((p + 16))
            elif al_num_eq(sub, 13):
                return xa_be_wasm_v_shuf_lanes(bv, p, end, 0)
            elif ((sub >= 21) and (sub <= 34)):
                if (p >= end):
                    return "truncated SIMD lane immediate"
                elif (al_vec_ref(bv, p) >= xa_be_wasm_v_simd_lane_max(sub)):
                    return "SIMD lane index out of range"
                else:
                    return al_wrap((p + 1))
            elif ((sub >= 84) and (sub <= 91)):
                if (nmem <= 0):
                    return "SIMD lane memory op without linear memory"
                else:
                    r1 = xa_be_wasm_v_uleb(bv, p, end, 0, 0)
                    if stringp(r1):
                        return r1
                    else:
                        r2 = xa_be_wasm_v_uleb(bv, tail(r1), end, 0, 0)
                        if stringp(r2):
                            return r2
                        elif (tail(r2) >= end):
                            return "truncated SIMD memory lane byte"
                        elif (al_vec_ref(bv, tail(r2)) >= xa_be_wasm_v_simd_lane_max(sub)):
                            return "SIMD memory lane out of range"
                        else:
                            return al_wrap((tail(r2) + 1))
            elif (sub <= 255):
                return p
            else:
                return ("unknown SIMD128 sub-opcode " + str(sub))

# Verify immediates of a `0xFC` prefixed instruction starting after `0xFC`; returns next offset or error string.
# local
def xa_be_wasm_v_inst_fc(bv, pos, end, st):
    sr = xa_be_wasm_v_uleb(bv, pos, end, 0, 0)
    if stringp(sr):
        return ("0xFC sub-opcode: " + sr)
    else:
        sub = head(sr)
        p = tail(sr)
        nmem = xa_be_wasm_v_sget(st, "nmem")
        if (sub <= 7):
            return p
        elif al_num_eq(sub, 8):
            if (nmem <= 0):
                return "memory.init without linear memory"
            else:
                r1 = xa_be_wasm_v_uleb(bv, p, end, 0, 0)
                if stringp(r1):
                    return r1
                elif ((tail(r1) >= end) or (not al_num_eq(al_vec_ref(bv, tail(r1)), 0))):
                    return "bad memory.init memidx"
                else:
                    return al_wrap((tail(r1) + 1))
        elif al_num_eq(sub, 9):
            r1 = xa_be_wasm_v_uleb(bv, p, end, 0, 0)
            if stringp(r1):
                return r1
            else:
                return tail(r1)
        elif al_num_eq(sub, 10):
            if (nmem <= 0):
                return "memory.copy without linear memory"
            elif ((al_wrap((p + 2)) > end) or
                (not al_num_eq(al_vec_ref(bv, p), 0)) or
                (not al_num_eq(al_vec_ref(bv, al_wrap((p + 1))), 0))):
                return "bad memory.copy memidx"
            else:
                return al_wrap((p + 2))
        elif al_num_eq(sub, 11):
            if (nmem <= 0):
                return "memory.fill without linear memory"
            elif ((p >= end) or (not al_num_eq(al_vec_ref(bv, p), 0))):
                return "bad memory.fill memidx"
            else:
                return al_wrap((p + 1))
        else:
            return ("unknown 0xFC sub-opcode " + str(sub))

# Verify block-type immediate of `block`/`loop`/`if`/`try` at `bv[pos..end)`; returns next offset or error string.
# local
def xa_be_wasm_v_blocktype(bv, pos, end, st, wo):
    if (pos >= end):
        return "truncated blocktype"
    else:
        b = al_vec_ref(bv, pos)
        if (al_num_eq(b, 64) or al_truthy(xa_be_wasm_v_valtype_ok_p(b, wo))):
            return al_wrap((pos + 1))
        elif al_num_eq(b, 123):
            return "v128 blocktype emitted under --wasm-no-simd"
        else:
            sr = xa_be_wasm_v_sleb32(bv, pos, end, 0, 0)
            if stringp(sr):
                return ("blocktype: " + sr)
            elif ((head(sr) < 0) or (head(sr) >= xa_be_wasm_v_sget(st, "ntypes"))):
                return "blocktype type index out of bounds"
            else:
                return tail(sr)

# Decode and verify one non-structural Wasm instruction at `bv[pos..end)` with opcode `op`; returns next offset or error string.
# local
def xa_be_wasm_v_inst_step(op, bv, p1, end, depth, st, wo):
    nf = al_wrap((xa_be_wasm_v_sget(st, "nimp-fn") + xa_be_wasm_v_sget(st, "nfunc")))
    ntab = al_wrap((xa_be_wasm_v_sget(st, "nimp-tab") + xa_be_wasm_v_sget(st, "ntab")))
    nglob = al_wrap((xa_be_wasm_v_sget(st, "nimp-glob") + xa_be_wasm_v_sget(st, "nglob")))
    ntypes = xa_be_wasm_v_sget(st, "ntypes")
    ntag = xa_be_wasm_v_sget(st, "ntag")
    if ((op <= 1) or
        al_num_eq(op, 15) or
        al_num_eq(op, 26) or
        al_num_eq(op, 27) or
        al_num_eq(op, 209) or
        ((op >= 69) and (op <= 196))):
        return p1
    elif al_num_eq(op, 28):
        cr = xa_be_wasm_v_uleb(bv, p1, end, 0, 0)
        if stringp(cr):
            return cr
        else:
            return xa_be_wasm_v_valtypes(bv, tail(cr), end, head(cr), wo)
    elif (al_num_eq(op, 12) or al_num_eq(op, 13) or al_num_eq(op, 9)):
        if (al_num_eq(op, 9) and al_truthy(xa_be_wasm_v_wo(wo, "no-eh"))):
            return "rethrow emitted under --wasm-no-eh"
        else:
            r = xa_be_wasm_v_uleb(bv, p1, end, 0, 0)
            if stringp(r):
                return r
            elif (head(r) >= depth):
                return "branch label exceeds nesting depth"
            else:
                return tail(r)
    elif al_num_eq(op, 14):
        cr = xa_be_wasm_v_uleb(bv, p1, end, 0, 0)
        if stringp(cr):
            return cr
        else:
            return xa_be_wasm_v_br_tbl(bv, tail(cr), end, al_wrap((head(cr) + 1)), depth)
    elif al_num_eq(op, 8):
        if al_truthy(xa_be_wasm_v_wo(wo, "no-eh")):
            return "throw emitted under --wasm-no-eh"
        else:
            r = xa_be_wasm_v_uleb(bv, p1, end, 0, 0)
            if stringp(r):
                return r
            elif (head(r) >= ntag):
                return "throw tag index out of bounds"
            else:
                return tail(r)
    elif (al_num_eq(op, 16) or al_num_eq(op, 18) or al_num_eq(op, 210)):
        if (al_num_eq(op, 18) and al_truthy(xa_be_wasm_v_wo(wo, "no-tail-call"))):
            return "return_call emitted under --wasm-no-tail-call"
        else:
            r = xa_be_wasm_v_uleb(bv, p1, end, 0, 0)
            if stringp(r):
                return r
            elif (head(r) >= nf):
                return "call/ref.func function index out of bounds"
            else:
                return tail(r)
    elif (al_num_eq(op, 17) or al_num_eq(op, 19)):
        if (al_num_eq(op, 19) and al_truthy(xa_be_wasm_v_wo(wo, "no-tail-call"))):
            return "return_call_indirect emitted under --wasm-no-tail-call"
        else:
            r1 = xa_be_wasm_v_uleb(bv, p1, end, 0, 0)
            if stringp(r1):
                return r1
            elif (head(r1) >= ntypes):
                return "call_indirect type index out of bounds"
            else:
                r2 = xa_be_wasm_v_uleb(bv, tail(r1), end, 0, 0)
                if stringp(r2):
                    return r2
                elif (head(r2) >= ntab):
                    return "call_indirect table index out of bounds"
                else:
                    return tail(r2)
    elif ((op >= 32) and (op <= 34)):
        r = xa_be_wasm_v_uleb(bv, p1, end, 0, 0)
        if stringp(r):
            return r
        else:
            return tail(r)
    elif (al_num_eq(op, 35) or al_num_eq(op, 36)):
        r = xa_be_wasm_v_uleb(bv, p1, end, 0, 0)
        if stringp(r):
            return r
        elif (head(r) >= nglob):
            return "global.get/set index out of bounds"
        else:
            return tail(r)
    elif (al_num_eq(op, 37) or al_num_eq(op, 38)):
        r = xa_be_wasm_v_uleb(bv, p1, end, 0, 0)
        if stringp(r):
            return r
        elif (head(r) >= ntab):
            return "table.get/set index out of bounds"
        else:
            return tail(r)
    elif ((op >= 40) and (op <= 62)):
        if (xa_be_wasm_v_sget(st, "nmem") <= 0):
            return "memory load/store without linear memory"
        else:
            r1 = xa_be_wasm_v_uleb(bv, p1, end, 0, 0)
            if stringp(r1):
                return r1
            else:
                r2 = xa_be_wasm_v_uleb(bv, tail(r1), end, 0, 0)
                if stringp(r2):
                    return r2
                else:
                    return tail(r2)
    elif (al_num_eq(op, 63) or al_num_eq(op, 64)):
        if (xa_be_wasm_v_sget(st, "nmem") <= 0):
            return "memory.size/grow without linear memory"
        elif ((p1 >= end) or (not al_num_eq(al_vec_ref(bv, p1), 0))):
            return "invalid memory.size/grow index"
        else:
            return al_wrap((p1 + 1))
    elif al_num_eq(op, 65):
        r = xa_be_wasm_v_sleb32(bv, p1, end, 0, 0)
        if stringp(r):
            return r
        else:
            return tail(r)
    elif al_num_eq(op, 66):
        return xa_be_wasm_v_skip_sleb64(bv, p1, end, 0)
    elif al_num_eq(op, 67):
        if (al_wrap((p1 + 4)) > end):
            return "truncated f32.const"
        else:
            return al_wrap((p1 + 4))
    elif al_num_eq(op, 68):
        if (al_wrap((p1 + 8)) > end):
            return "truncated f64.const"
        else:
            return al_wrap((p1 + 8))
    elif al_num_eq(op, 208):
        if ((p1 >= end) or (not al_truthy(xa_be_wasm_v_reftype_p(al_vec_ref(bv, p1))))):
            return "invalid ref.null"
        else:
            return al_wrap((p1 + 1))
    elif al_num_eq(op, 252):
        return xa_be_wasm_v_inst_fc(bv, p1, end, st)
    elif al_num_eq(op, 253):
        return xa_be_wasm_v_inst_simd(bv, p1, end, st, wo)
    else:
        return ("unknown Wasm opcode " + str(op))

# Independently walk and verify a function body's instruction stream `bv[pos..end)` checking opcodes, immediates,
# control-flow block nesting, index bounds, and `--wasm-no-*` feature gates.
# local
def xa_be_wasm_v_code_insts(bv, pos, end, depth, st, wo):
    if (pos >= end):
        return "unterminated Wasm function body (missing end opcode)"
    else:
        op = al_vec_ref(bv, pos)
        p1 = al_wrap((pos + 1))
        if (al_num_eq(op, 2) or al_num_eq(op, 3) or al_num_eq(op, 4) or al_num_eq(op, 6)):
            if (al_num_eq(op, 6) and al_truthy(xa_be_wasm_v_wo(wo, "no-eh"))):
                return "try opcode emitted under --wasm-no-eh"
            else:
                p2 = xa_be_wasm_v_blocktype(bv, p1, end, st, wo)
                if stringp(p2):
                    return p2
                else:
                    return xa_be_wasm_v_code_insts(bv, p2, end, al_wrap((depth + 1)), st, wo)
        elif (al_num_eq(op, 5) or al_num_eq(op, 25)):
            if (al_num_eq(op, 25) and al_truthy(xa_be_wasm_v_wo(wo, "no-eh"))):
                return "catch_all emitted under --wasm-no-eh"
            elif (depth < 2):
                return "else/catch_all outside structured block"
            else:
                return xa_be_wasm_v_code_insts(bv, p1, end, depth, st, wo)
        elif al_num_eq(op, 7):
            if al_truthy(xa_be_wasm_v_wo(wo, "no-eh")):
                return "catch emitted under --wasm-no-eh"
            elif (depth < 2):
                return "catch outside try block"
            else:
                r = xa_be_wasm_v_uleb(bv, p1, end, 0, 0)
                if stringp(r):
                    return r
                elif (head(r) >= xa_be_wasm_v_sget(st, "ntag")):
                    return "catch tag index out of bounds"
                else:
                    return xa_be_wasm_v_code_insts(bv, tail(r), end, depth, st, wo)
        elif al_num_eq(op, 24):
            if al_truthy(xa_be_wasm_v_wo(wo, "no-eh")):
                return "delegate emitted under --wasm-no-eh"
            elif (depth < 2):
                return "delegate outside try block"
            else:
                r = xa_be_wasm_v_uleb(bv, p1, end, 0, 0)
                if stringp(r):
                    return r
                elif (head(r) >= al_wrap((depth - 1))):
                    return "delegate depth out of bounds"
                else:
                    return xa_be_wasm_v_code_insts(bv, tail(r), end, al_wrap((depth - 1)), st, wo)
        elif al_num_eq(op, 11):
            nd = al_wrap((depth - 1))
            if al_num_eq(nd, 0):
                if al_num_eq(p1, end):
                    return None
                else:
                    return "trailing bytes after function body end"
            else:
                return xa_be_wasm_v_code_insts(bv, p1, end, nd, st, wo)
        else:
            p2 = xa_be_wasm_v_inst_step(op, bv, p1, end, depth, st, wo)
            if stringp(p2):
                return p2
            else:
                return xa_be_wasm_v_code_insts(bv, p2, end, depth, st, wo)

# Verify all `rem` function bodies in Wasm Code section `bv[pos..end)`: framing, locals, and full instruction walk.
# local
def xa_be_wasm_v_code_bodies(bv, pos, end, rem, idx, st, wo):
    if (rem <= 0):
        if al_num_eq(pos, end):
            return None
        else:
            return "trailing bytes in Wasm Code section"
    else:
        sr = xa_be_wasm_v_uleb(bv, pos, end, 0, 0)
        if stringp(sr):
            return ("Code body " + (str(idx) + (": " + sr)))
        else:
            bsz = head(sr)
            bstart = tail(sr)
            bend = al_wrap((bstart + bsz))
            if ((bsz <= 0) or (bend > end)):
                return ("Code body " + (str(idx) + " size out of section bounds"))
            elif (not al_num_eq(al_vec_ref(bv, al_wrap((bend - 1))), 11)):
                return ("Code body " + (str(idx) + " missing trailing 0x0B end opcode"))
            else:
                lr = xa_be_wasm_v_uleb(bv, bstart, bend, 0, 0)
                if stringp(lr):
                    return ("Code body " + (str(idx) + (" locals: " + lr)))
                else:
                    pcode = xa_be_wasm_v_skip_locals(bv, tail(lr), bend, head(lr), 0, wo)
                    if stringp(pcode):
                        return ("Code body " + (str(idx) + (": " + pcode)))
                    elif (pcode >= bend):
                        return ("Code body " + (str(idx) + " has empty instruction stream"))
                    else:
                        ierr = xa_be_wasm_v_code_insts(bv, pcode, bend, 1, st, wo)
                        if (not (ierr is None)):
                            return ("Code body " + (str(idx) + (": " + ierr)))
                        else:
                            return xa_be_wasm_v_code_bodies(bv, bend, end, al_wrap((rem - 1)), al_wrap((idx + 1)), st, wo)

# Verify Wasm Memory section (`id == 5`) limits and single-memory / `--wasm-import-memory` invariants.
# local
def xa_be_wasm_v_memory(bv, pos, end, st, wo):
    if al_truthy(xa_be_wasm_v_wo(wo, "import-memory")):
        return "Memory section emitted under --wasm-import-memory"
    elif (xa_be_wasm_v_sget(st, "nmem") > 0):
        return "Memory section present alongside imported linear memory"
    else:
        cr = xa_be_wasm_v_uleb(bv, pos, end, 0, 0)
        if stringp(cr):
            return ("Memory section: " + cr)
        elif (not al_num_eq(head(cr), 1)):
            return "Memory section must declare exactly 1 memory"
        else:
            lr = xa_be_wasm_v_limits(bv, tail(cr), end, True, 65536)
            if stringp(lr):
                return ("Memory section: " + lr)
            elif (not al_num_eq(tail(lr), end)):
                return "trailing bytes in Memory section"
            else:
                return map_put(map_put(st, "nmem", 1), "min-pages", head(lr))

# Verify active Data segments (`id == 11`) stay within initial memory `min-bytes` (`min-pages * 65536`); returns nil or error string.
# local
def xa_be_wasm_v_datas(bv, pos, end, rem, min_bytes, idx):
    if (rem <= 0):
        if al_num_eq(pos, end):
            return None
        else:
            return "trailing bytes in Data section"
    else:
        fr = xa_be_wasm_v_uleb(bv, pos, end, 0, 0)
        if stringp(fr):
            return ("Data segment " + (str(idx) + (": " + fr)))
        elif (not al_num_eq(head(fr), 0)):
            return ("Data segment " + (str(idx) + " unsupported non-active flag"))
        elif (min_bytes < 0):
            return ("Data segment " + (str(idx) + " active segment without declared/imported memory"))
        elif ((tail(fr) >= end) or (not al_num_eq(al_vec_ref(bv, tail(fr)), 65))):
            return ("Data segment " + (str(idx) + " expected i32.const offset expression"))
        else:
            or1 = xa_be_wasm_v_sleb32(bv, al_wrap((tail(fr) + 1)), end, 0, 0)
            if stringp(or1):
                return ("Data segment " + (str(idx) + (" offset: " + or1)))
            elif ((tail(or1) >= end) or (not al_num_eq(al_vec_ref(bv, tail(or1)), 11))):
                return ("Data segment " + (str(idx) + " offset expr missing 0x0B end"))
            else:
                lr = xa_be_wasm_v_uleb(bv, al_wrap((tail(or1) + 1)), end, 0, 0)
                if stringp(lr):
                    return ("Data segment " + (str(idx) + (" len: " + lr)))
                else:
                    off = head(or1)
                    dlen = head(lr)
                    dend = al_wrap((tail(lr) + dlen))
                    if (off < 0):
                        return ("Data segment " + (str(idx) + " has negative i32 offset"))
                    elif (dend > end):
                        return ("Data segment " + (str(idx) + " payload out of section bounds"))
                    elif ((off + dlen) > min_bytes):
                        return ("Data segment " + (str(idx) + " exceeds initial memory min-pages limit"))
                    else:
                        return xa_be_wasm_v_datas(bv, dend, end, al_wrap((rem - 1)), min_bytes, al_wrap((idx + 1)))

# Verify one Wasm section payload `bv[p0..p1)` with section `id`; returns updated state map `st` or error string.
# local
def xa_be_wasm_v_sec_body(id, bv, p0, p1, st, wo):
    if al_num_eq(id, 0):
        e = xa_be_wasm_v_custom(bv, p0, p1, wo)
        if (e is None):
            return st
        else:
            return e
    elif al_num_eq(id, 1):
        r = xa_be_wasm_v_uleb(bv, p0, p1, 0, 0)
        if stringp(r):
            return ("Type section: " + r)
        else:
            e = xa_be_wasm_v_types(bv, tail(r), p1, head(r), wo)
            if (e is None):
                return map_put(st, "ntypes", head(r))
            else:
                return e
    elif al_num_eq(id, 2):
        r = xa_be_wasm_v_uleb(bv, p0, p1, 0, 0)
        if stringp(r):
            return ("Import section: " + r)
        else:
            return xa_be_wasm_v_imports(bv, tail(r), p1, head(r), st, wo)
    elif al_num_eq(id, 3):
        r = xa_be_wasm_v_uleb(bv, p0, p1, 0, 0)
        if stringp(r):
            return ("Function section: " + r)
        else:
            e = xa_be_wasm_v_func_sec(bv, tail(r), p1, head(r), xa_be_wasm_v_sget(st, "ntypes"))
            if (e is None):
                return map_put(st, "nfunc", head(r))
            else:
                return e
    elif al_num_eq(id, 4):
        r = xa_be_wasm_v_uleb(bv, p0, p1, 0, 0)
        if stringp(r):
            return ("Table section: " + r)
        else:
            e = xa_be_wasm_v_tables(bv, tail(r), p1, head(r))
            if (e is None):
                return map_put(st, "ntab", head(r))
            else:
                return e
    elif al_num_eq(id, 5):
        return xa_be_wasm_v_memory(bv, p0, p1, st, wo)
    elif al_num_eq(id, 13):
        r = xa_be_wasm_v_uleb(bv, p0, p1, 0, 0)
        if stringp(r):
            return ("Tag section: " + r)
        else:
            e = xa_be_wasm_v_tags(bv, tail(r), p1, head(r), xa_be_wasm_v_sget(st, "ntypes"), wo)
            if (e is None):
                return map_put(st, "ntag", al_wrap((xa_be_wasm_v_sget(st, "ntag") + head(r))))
            else:
                return e
    elif al_num_eq(id, 6):
        r = xa_be_wasm_v_uleb(bv, p0, p1, 0, 0)
        if stringp(r):
            return ("Global section: " + r)
        else:
            e = xa_be_wasm_v_globals(bv, tail(r), p1, head(r), st, wo)
            if (e is None):
                return map_put(st, "nglob", head(r))
            else:
                return e
    elif al_num_eq(id, 7):
        r = xa_be_wasm_v_uleb(bv, p0, p1, 0, 0)
        if stringp(r):
            return ("Export section: " + r)
        else:
            e = xa_be_wasm_v_exports(bv, tail(r), p1, head(r), st, {})
            if (e is None):
                return st
            else:
                return e
    elif al_num_eq(id, 8):
        r = xa_be_wasm_v_uleb(bv, p0, p1, 0, 0)
        nf = al_wrap((xa_be_wasm_v_sget(st, "nimp-fn") + xa_be_wasm_v_sget(st, "nfunc")))
        if stringp(r):
            return ("Start section: " + r)
        elif (not al_num_eq(tail(r), p1)):
            return "trailing bytes in Start section"
        elif (head(r) >= nf):
            return "Start section function index out of bounds"
        else:
            return st
    elif al_num_eq(id, 9):
        r = xa_be_wasm_v_uleb(bv, p0, p1, 0, 0)
        if stringp(r):
            return ("Element section: " + r)
        else:
            e = xa_be_wasm_v_elems(bv, tail(r), p1, head(r), st)
            if (e is None):
                return st
            else:
                return e
    elif al_num_eq(id, 12):
        r = xa_be_wasm_v_uleb(bv, p0, p1, 0, 0)
        if stringp(r):
            return ("DataCount section: " + r)
        elif (not al_num_eq(tail(r), p1)):
            return "trailing bytes in DataCount section"
        else:
            return map_put(st, "ndcnt", head(r))
    elif al_num_eq(id, 10):
        r = xa_be_wasm_v_uleb(bv, p0, p1, 0, 0)
        if stringp(r):
            return ("Code section: " + r)
        else:
            e = xa_be_wasm_v_code_bodies(bv, tail(r), p1, head(r), 0, st, wo)
            if (e is None):
                return map_put(st, "ncode", head(r))
            else:
                return e
    elif al_num_eq(id, 11):
        r = xa_be_wasm_v_uleb(bv, p0, p1, 0, 0)
        ndcnt = st.get("ndcnt")
        if stringp(r):
            return ("Data section: " + r)
        elif ((not (ndcnt is None)) and (not al_num_eq(head(r), ndcnt))):
            return "DataCount section count != Data section count"
        else:
            nmem = xa_be_wasm_v_sget(st, "nmem")
            mb = ((xa_be_wasm_v_sget(st, "min-pages") * 65536) if (nmem > 0) else -1)
            e = xa_be_wasm_v_datas(bv, tail(r), p1, head(r), mb, 0)
            if (e is None):
                return map_put(st, "ndata", head(r))
            else:
                return e
    else:
        return st

# Walk all Wasm sections in `bv[pos..n)` checking canonical order, section contents, cross-section counts, and options.
# local
def xa_be_wasm_v_secs(bv, pos, n, prev_rk, st, wo):
    if al_num_eq(pos, n):
        nfunc = xa_be_wasm_v_sget(st, "nfunc")
        ncode = xa_be_wasm_v_sget(st, "ncode")
        ndcnt = st.get("ndcnt")
        ndata = xa_be_wasm_v_sget(st, "ndata")
        if (not al_num_eq(nfunc, ncode)):
            return ("Function section count (" + (str(nfunc) + (") != Code section count (" + (str(ncode) + ")"))))
        elif ((not (ndcnt is None)) and (not al_num_eq(ndcnt, ndata))):
            return "DataCount section count != Data section count"
        elif (al_truthy(xa_be_wasm_v_wo(wo, "import-memory")) and (xa_be_wasm_v_sget(st, "nmem") <= 0)):
            return "--wasm-import-memory enabled but no imported linear memory found"
        else:
            return None
    else:
        id = al_vec_ref(bv, pos)
        rk = xa_be_wasm_v_sec_rank(id)
        sr = xa_be_wasm_v_uleb(bv, al_wrap((pos + 1)), n, 0, 0)
        if (rk < 0):
            return ("unknown Wasm section id " + str(id))
        elif ((rk > 0) and (rk <= prev_rk)):
            return ("Wasm section id " + (str(id) + " violates canonical section order"))
        elif stringp(sr):
            return ("section " + (str(id) + (" size: " + sr)))
        else:
            p0 = tail(sr)
            p1 = al_wrap((p0 + head(sr)))
            nrk = (rk if (rk > 0) else prev_rk)
            if (p1 > n):
                return ("section " + (str(id) + " overruns EOF"))
            else:
                st1 = xa_be_wasm_v_sec_body(id, bv, p0, p1, st, wo)
                if stringp(st1):
                    return st1
                else:
                    return xa_be_wasm_v_secs(bv, p1, n, nrk, st1, wo)

# Convert string bytes `s[i..n)` into a byte vector for `xa-be-wasm-verify-bin`.
# local
def xa_be_wasm_v_str_to_vec(s, i, n, acc):
    if (i >= n):
        return xa_air_list_to_vec(reverse(acc))
    else:
        return xa_be_wasm_v_str_to_vec(s, al_wrap((i + 1)), n, cons(al_at(s, i), acc))

# Independently verify a Wasm32 binary byte list or string under optional Wasm flags `wo`; returns nil on pass or error string.
def xa_be_wasm_verify_bin_opts(bytes, wo):
    bv = (
        (lambda n: xa_be_wasm_v_str_to_vec(bytes, 0, n, None))(al_len(bytes))
        if stringp(bytes)
        else xa_air_list_to_vec(bytes)
    )
    n = al_len(bv)
    if (n < 8):
        return "Wasm binary shorter than 8-byte header"
    elif (not (al_num_eq(bv[0], 0) and
        al_num_eq(bv[1], 97) and
        al_num_eq(bv[2], 115) and
        al_num_eq(bv[3], 109) and
        al_num_eq(bv[4], 1) and
        al_num_eq(bv[5], 0) and
        al_num_eq(bv[6], 0) and
        al_num_eq(bv[7], 0))):
        return "invalid Wasm magic/version header"
    else:
        return xa_be_wasm_v_secs(bv, 8, n, 0, {}, wo)

# Independently verify a Wasm32 binary byte list or string with default options; returns nil on pass or an error description string.
def xa_be_wasm_verify_bin(bytes):
    return xa_be_wasm_verify_bin_opts(bytes, None)

# Independently bound every lowered user AIR-L function's total `val` SSA defs against target shadow-stack `max-slots`.
# local
def xa_be_wasm_v_count_vals(ks, vt, n):
    if (ks is None):
        return n
    elif al_truthy(xa_be_wasm_val_p(head(ks), vt)):
        return xa_be_wasm_v_count_vals(tail(ks), vt, al_wrap((n + 1)))
    else:
        return xa_be_wasm_v_count_vals(tail(ks), vt, n)

# Verify one lowered AIR-L function `f` against `max-slots` and optional target total shadow-frame cap `avail-bytes`.
# local
def xa_be_wasm_v_shadow_one(f, max_slots, avail_bytes, mc):
    vt = xa_air_fn_valtbl(f)
    nv = xa_be_wasm_v_count_vals(map_keys(vt), vt, 0)
    blks = xa_air_fn_blocks(f)
    nb = xa_air_v_nblks(blks)
    nogc = ({} if (mc is None) else (lambda g: ({} if (g is None) else g))(mc.get("nogc")))
    fn_res = (
        lambda info:
            (xa_be_wasm_res_vts(xa_air_fn_rets(f)) if (info is None) else xa_be_wasm_info_rvts(info))
    )((
            None
            if ((mc is None) or (mc.get("fns") is None))
            else xa_be_wasm_fn_info(xa_air_fn_name(f), mc)
        ))
    scan = (
        None
        if (avail_bytes <= 0)
        else xa_be_wasm_scan_fn(blks, 0, nb, fn_res, mc, 0, 0, {}, None, None)
    )
    s = (0 if (scan is None) else nth(0, scan))
    r = (0 if (scan is None) else nth(1, scan))
    has_call = (None if (scan is None) else nth(4, scan))
    nat = (
        0
        if (not al_truthy(has_call))
        else (
            lambda fps:
                (
                    lambda np:
                        (
                            lambda eps:
                                (
                                    lambda sp:
                                        (
                                            lambda al:
                                                (
                                                    lambda ntemp:
                                                        xa_be_wasm_native_reserve(al_wrap((np + al_wrap((ntemp + xa_list_len(nth(3, al)))))))
                                                )((
                                                        21
                                                        if (al_truthy(xa_be_wasm_has_v128_local_p(nth(3, al))) or
                                                            al_truthy(xa_be_wasm_fn_has_sdot_p(blks, 0, nb)) or
                                                            al_truthy(xa_be_wasm_fn_has_f64_loadx_p(blks, 0, nb)))
                                                        else 17
                                                    ))
                                        )(xa_be_wasm_assign_locals(blks, 0, nb, head(sp), tail(sp), np, None))
                                )(xa_be_wasm_seed_params(fps, eps, 0, {}, {}))
                        )((xa_air_blk_params(xa_air_v_blk_at(blks, 0)) if (nb > 0) else None))
                )(xa_list_len(fps))
        )(xa_air_fn_params(f))
    )
    rb = al_wrap((xa_be_wasm_align(r, 16) + nat))
    worst_tot = al_wrap((al_wrap((8 * al_wrap((al_wrap((nv + s)) + 2)))) + rb))
    if ((nv <= max_slots) and ((avail_bytes <= 0) or (worst_tot <= avail_bytes))):
        return None
    else:
        cfg = xa_be_wasm_cfg_info(blks, vt)
        livein = xa_be_wasm_live_fix(nth(2, cfg), {}, nb)
        across = xa_be_wasm_across_all(blks, nth(2, cfg), livein, 0, nb, vt, nogc, {})
        k = tail(xa_be_wasm_assign_slots(map_keys(across), across, {}, 0))
        tot = al_wrap((al_wrap((8 * al_wrap((al_wrap((k + s)) + 2)))) + rb))
        if (k > max_slots):
            return ("function " + (str(xa_air_fn_name(f)) + (" requires " + (str(k) + (" shadow slots exceeding target cap " + str(max_slots))))))
        elif ((avail_bytes > 0) and (tot > avail_bytes)):
            return ("function " + (str(xa_air_fn_name(f)) + (" requires " + (str(tot) + (" shadow-frame bytes exceeding target cap " + str(avail_bytes))))))
        else:
            return None

# Verify every lowered user AIR-L function's shadow-root slots and total shadow-frame bytes fit within target limits.
# local
def xa_be_wasm_v_shadow_fns_mc(fns, max_slots, avail_bytes, mc):
    if (fns is None):
        return None
    else:
        err = xa_be_wasm_v_shadow_one(head(fns), max_slots, avail_bytes, mc)
        if (not (err is None)):
            return err
        else:
            return xa_be_wasm_v_shadow_fns_mc(tail(fns), max_slots, avail_bytes, mc)

# Verify every lowered user AIR-L function's worst-case shadow-stack slot demand fits within `max-slots`.
# local
def xa_be_wasm_v_shadow_fns(fns, max_slots):
    return xa_be_wasm_v_shadow_fns_mc(fns, max_slots, 0, None)

# Compute the target shadow-stack slot cap for Wasm options context `mc` (default 61,438; compact 8,190; MCU 1,534).
def xa_be_wasm_v_max_slots(mc):
    return al_wrap(((al_wrap((xa_be_wasm_shadow_hi(mc) - xa_be_wasm_shadow_soft_mc(mc))) >> 4) - 2))

# Compute the usable shadow-stack byte cap (leaving 16 KiB headroom above `shadow-soft`, matching `xa-be-wasm-q-check-cap`).
def xa_be_wasm_v_avail_bytes(mc):
    return al_wrap((al_wrap((xa_be_wasm_shadow_hi(mc) - xa_be_wasm_shadow_soft_mc(mc))) - 16384))

# Fail-closed `--verify-ir` post-lowering gate for Wasm32: bounds lowered functions' shadow frames (roots + staging +
# alloca + native reserve) against the target's actual shadow stack and independently verifies emitted `.wasm` binary
# sections, instruction streams, index bounds, and `--wasm-*` feature gates.
def xa_be_wasm_verify_ir_mod(ufns, wasm_bytes, mc):
    max_slots = xa_be_wasm_v_max_slots(mc)
    avail_bytes = xa_be_wasm_v_avail_bytes(mc)
    serr = xa_be_wasm_v_shadow_fns_mc(ufns, max_slots, avail_bytes, mc)
    berr = (xa_be_wasm_verify_bin_opts(wasm_bytes, mc.get("wo")) if (serr is None) else serr)
    if (not (berr is None)):
        raise RuntimeError(("Wasm --verify-ir failed: " + berr))
    else:
        return True

# Run the extra binary-mutant checks (sections, instruction stream, index bounds, and `--wasm-*` feature gates).
# local
def xa_be_wasm_v_selftest_extra():
    bad_dnomem = [0, 97, 115, 109, 1, 0, 0, 0, 11, 7, 1, 0, 65, 16, 11, 1, 42]
    bad_dupmem = [0, 97, 115, 109, 1, 0, 0, 0, 2, 10, 1, 3, 101, 110, 118, 1, 109, 2, 0, 1, 5, 3, 1, 0, 1]
    bad_tidx = [0, 97, 115, 109, 1, 0, 0, 0, 1, 4, 1, 96, 0, 0, 3, 2, 1, 5, 10, 4, 1, 2, 0, 11]
    bad_tform = [0, 97, 115, 109, 1, 0, 0, 0, 1, 4, 1, 97, 0, 0]
    bad_tval = [0, 97, 115, 109, 1, 0, 0, 0, 1, 5, 1, 96, 1, 153, 0]
    bad_opc = [0, 97, 115, 109, 1, 0, 0, 0, 1, 4, 1, 96, 0, 0, 3, 2, 1, 0, 10, 5, 1, 3, 0, 255, 11]
    bad_unbal = [0, 97, 115, 109, 1, 0, 0, 0, 1, 4, 1, 96, 0, 0, 3, 2, 1, 0, 10, 6, 1, 4, 0, 2, 64, 11]
    bad_dupexp = [
        0,
        97,
        115,
        109,
        1,
        0,
        0,
        0,
        1,
        4,
        1,
        96,
        0,
        0,
        3,
        2,
        1,
        0,
        7,
        9,
        2,
        1,
        102,
        0,
        0,
        1,
        102,
        0,
        0,
        10,
        4,
        1,
        2,
        0,
        11
    ]
    bad_oobexp = [
        0,
        97,
        115,
        109,
        1,
        0,
        0,
        0,
        1,
        4,
        1,
        96,
        0,
        0,
        3,
        2,
        1,
        0,
        7,
        5,
        1,
        1,
        102,
        0,
        99,
        10,
        4,
        1,
        2,
        0,
        11
    ]
    bad_cust = [0, 97, 115, 109, 1, 0, 0, 0, 0, 1, 10]
    bad_oobcall = [0, 97, 115, 109, 1, 0, 0, 0, 1, 4, 1, 96, 0, 0, 3, 2, 1, 0, 10, 6, 1, 4, 0, 16, 99, 11]
    bad_loovf = [
        0,
        97,
        115,
        109,
        1,
        0,
        0,
        0,
        1,
        4,
        1,
        96,
        0,
        0,
        3,
        2,
        1,
        0,
        10,
        12,
        1,
        10,
        2,
        255,
        255,
        255,
        255,
        15,
        127,
        1,
        127,
        11
    ]
    bad_dcnt = [0, 97, 115, 109, 1, 0, 0, 0, 5, 3, 1, 0, 1, 12, 1, 2, 11, 7, 1, 0, 65, 16, 11, 1, 42]
    has_rcall = [0, 97, 115, 109, 1, 0, 0, 0, 1, 4, 1, 96, 0, 0, 3, 2, 1, 0, 10, 6, 1, 4, 0, 18, 0, 11]
    has_simd = [
        0,
        97,
        115,
        109,
        1,
        0,
        0,
        0,
        1,
        4,
        1,
        96,
        0,
        0,
        3,
        2,
        1,
        0,
        10,
        23,
        1,
        21,
        0,
        253,
        12,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        26,
        11
    ]
    has_tag = [0, 97, 115, 109, 1, 0, 0, 0, 1, 4, 1, 96, 0, 0, 13, 3, 1, 0, 0]
    pr_alloca = xa_air_parse_mod(
        [
            sym("air-module"),
            sym("m"),
            [
                sym("func"),
                sym("big_a"),
                None,
                sym("->"),
                [sym("i64")],
                [sym("attrs"), [sym("effects")]],
                [
                    sym("block"),
                    sym("entry"),
                    None,
                    [sym("="), [sym("p"), sym("ptr")], [sym("l.alloca"), [sym("i"), 200000]]],
                    [sym("="), [sym("x"), sym("i64")], [sym("l.ptr.to.i64"), sym("p")]],
                    [sym("ret"), sym("x")]
                ]
            ]
        ]
    )
    fns_a = (None if al_truthy(xa_air_err_p(pr_alloca)) else xa_air_mod_funcs(tail(pr_alloca)))
    mc_cmp = map_put({}, "wo", map_put({}, "compact", True))
    alloca_rej = (
        None
        if (fns_a is None)
        else xa_be_wasm_v_shadow_fns_mc(fns_a, xa_be_wasm_v_max_slots(mc_cmp), xa_be_wasm_v_avail_bytes(mc_cmp), mc_cmp)
    )
    return (
        stringp(xa_be_wasm_verify_bin(bad_dnomem)) and
        (
            stringp(xa_be_wasm_verify_bin(bad_dupmem)) and
            (
                stringp(xa_be_wasm_verify_bin(bad_tidx)) and
                (
                    stringp(xa_be_wasm_verify_bin(bad_tform)) and
                    (
                        stringp(xa_be_wasm_verify_bin(bad_tval)) and
                        (
                            stringp(xa_be_wasm_verify_bin(bad_opc)) and
                            (
                                stringp(xa_be_wasm_verify_bin(bad_unbal)) and
                                (
                                    stringp(xa_be_wasm_verify_bin(bad_dupexp)) and
                                    (
                                        stringp(xa_be_wasm_verify_bin(bad_oobexp)) and
                                        (
                                            stringp(xa_be_wasm_verify_bin(bad_cust)) and
                                            (
                                                stringp(xa_be_wasm_verify_bin(bad_oobcall)) and
                                                (
                                                    stringp(xa_be_wasm_verify_bin(bad_loovf)) and
                                                    (
                                                        stringp(xa_be_wasm_verify_bin(bad_dcnt)) and
                                                        (
                                                            al_bool((xa_be_wasm_verify_bin_opts(has_rcall, None) is None)) and
                                                            (
                                                                stringp(xa_be_wasm_verify_bin_opts(has_rcall, map_put({}, "no-tail-call", True))) and
                                                                (
                                                                    al_bool((xa_be_wasm_verify_bin_opts(has_simd, None) is None)) and
                                                                    (
                                                                        stringp(xa_be_wasm_verify_bin_opts(has_simd, map_put({}, "no-simd", True))) and
                                                                        (
                                                                            al_bool((xa_be_wasm_verify_bin_opts(has_tag, None) is None)) and
                                                                            (
                                                                                stringp(xa_be_wasm_verify_bin_opts(has_tag, map_put({}, "no-eh", True))) and
                                                                                (
                                                                                    stringp(alloca_rej) and
                                                                                    al_bool((string_find(alloca_rej, "shadow-frame bytes exceeding target cap", 0) >= 0))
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

# CLI self-test (`--call xa-be-wasm-verify-bin-selftest-cli`) verifying valid Wasm, 26 binary/feature mutants, and shadow-frame cap enforcement.
# !caps: (!io !try)
def xa_be_wasm_verify_bin_selftest_cli():
    valid = [
        0,
        97,
        115,
        109,
        1,
        0,
        0,
        0,
        1,
        4,
        1,
        96,
        0,
        0,
        3,
        2,
        1,
        0,
        5,
        4,
        1,
        1,
        2,
        4,
        10,
        4,
        1,
        2,
        0,
        11,
        11,
        7,
        1,
        0,
        65,
        16,
        11,
        1,
        42
    ]
    bad_magic = [0, 97, 115, 108, 1, 0, 0, 0]
    bad_trunc = [0, 97, 115, 109, 1, 0, 0, 0, 1, 10, 1, 96]
    bad_order = [0, 97, 115, 109, 1, 0, 0, 0, 3, 2, 1, 0, 1, 4, 1, 96, 0, 0]
    bad_count = [0, 97, 115, 109, 1, 0, 0, 0, 1, 4, 1, 96, 0, 0, 3, 3, 2, 0, 0, 10, 4, 1, 2, 0, 11]
    bad_end = [0, 97, 115, 109, 1, 0, 0, 0, 1, 4, 1, 96, 0, 0, 3, 2, 1, 0, 10, 4, 1, 2, 0, 1]
    bad_mem = [0, 97, 115, 109, 1, 0, 0, 0, 5, 4, 1, 1, 8, 4]
    bad_sleb5 = [0, 97, 115, 109, 1, 0, 0, 0, 5, 4, 1, 1, 2, 4, 11, 11, 1, 0, 65, 255, 255, 255, 255, 64, 11, 1, 42]
    bad_dmin = [0, 97, 115, 109, 1, 0, 0, 0, 5, 4, 1, 1, 1, 4, 11, 9, 1, 0, 65, 128, 128, 4, 11, 1, 42]
    bad_ftrail = [0, 97, 115, 109, 1, 0, 0, 0, 1, 4, 1, 96, 0, 0, 3, 3, 1, 0, 99, 10, 4, 1, 2, 0, 11]
    bad_ltype = [0, 97, 115, 109, 1, 0, 0, 0, 1, 4, 1, 96, 0, 0, 3, 2, 1, 0, 10, 6, 1, 4, 1, 1, 99, 11]
    cap_def = xa_be_wasm_v_max_slots(map_put({}, "wo", {}))
    cap_cmp = xa_be_wasm_v_max_slots(map_put({}, "wo", map_put({}, "compact", True)))
    pr_sh = xa_air_parse_mod(
        [
            sym("air-module"),
            sym("m"),
            [
                sym("func"),
                sym("live4"),
                [[sym("a"), sym("val")], [sym("b"), sym("val")], [sym("c"), sym("val")], [sym("d"), sym("val")]],
                sym("->"),
                [sym("val")],
                [sym("attrs"), [sym("effects"), sym("alloc")]],
                [
                    sym("block"),
                    sym("entry"),
                    [[sym("a"), sym("val")], [sym("b"), sym("val")], [sym("c"), sym("val")], [sym("d"), sym("val")]],
                    [
                        sym("="),
                        [sym("r"), sym("val")],
                        [sym("call.rt"), [sym("sym"), sym("rt_b_cons")], sym("a"), sym("b")]
                    ],
                    [
                        sym("="),
                        [sym("r2"), sym("val")],
                        [sym("call.rt"), [sym("sym"), sym("rt_b_cons")], sym("r"), sym("c")]
                    ],
                    [
                        sym("="),
                        [sym("r3"), sym("val")],
                        [sym("call.rt"), [sym("sym"), sym("rt_b_cons")], sym("r2"), sym("d")]
                    ],
                    [sym("ret"), sym("r3")]
                ]
            ]
        ]
    )
    fns_sh = (None if al_truthy(xa_air_err_p(pr_sh)) else xa_air_mod_funcs(tail(pr_sh)))
    sh_rej = (None if (fns_sh is None) else xa_be_wasm_v_shadow_fns(fns_sh, 1))
    sh_ok = ("parse-err" if (fns_sh is None) else xa_be_wasm_v_shadow_fns(fns_sh, 2))
    irv_bad = xa_try((lambda : xa_be_wasm_verify_ir_mod(None, bad_end, map_put({}, "wo", {}))))
    extra_ok = xa_be_wasm_v_selftest_extra()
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
                                            (
                                                (
                                                    (
                                                        (
                                                            ((extra_ok if al_eq(al_at(irv_bad, 0), sym("err")) else None) if (sh_ok is None) else None)
                                                            if (string_find(sh_rej, "shadow slots exceeding target cap", 0) >= 0)
                                                            else None
                                                        )
                                                        if stringp(sh_rej)
                                                        else None
                                                    )
                                                    if (cap_cmp < cap_def)
                                                    else None
                                                )
                                                if stringp(xa_be_wasm_verify_bin(bad_ltype))
                                                else None
                                            )
                                            if stringp(xa_be_wasm_verify_bin(bad_ftrail))
                                            else None
                                        )
                                        if stringp(xa_be_wasm_verify_bin(bad_dmin))
                                        else None
                                    )
                                    if stringp(xa_be_wasm_verify_bin(bad_sleb5))
                                    else None
                                )
                                if stringp(xa_be_wasm_verify_bin(bad_mem))
                                else None
                            )
                            if stringp(xa_be_wasm_verify_bin(bad_end))
                            else None
                        )
                        if stringp(xa_be_wasm_verify_bin(bad_count))
                        else None
                    )
                    if stringp(xa_be_wasm_verify_bin(bad_order))
                    else None
                )
                if stringp(xa_be_wasm_verify_bin(bad_trunc))
                else None
            )
            if stringp(xa_be_wasm_verify_bin(bad_magic))
            else None
        )
        if (xa_be_wasm_verify_bin(valid) is None)
        else None
    )
    if al_truthy(ok):
        print("[PASS] xa-be-wasm-verify-bin positive + 26 binary/feature mutants + shadow-frame cap reject/fallback")
        return 0
    else:
        print(
            ("[FAIL] xa-be-wasm-verify-bin self-test failed: " + format_sexp(
                [
                    sym("v"),
                    xa_be_wasm_verify_bin(valid),
                    sym("dmin"),
                    xa_be_wasm_verify_bin(bad_dmin),
                    sym("sleb"),
                    xa_be_wasm_verify_bin(bad_sleb5),
                    sym("ft"),
                    xa_be_wasm_verify_bin(bad_ftrail),
                    sym("lt"),
                    xa_be_wasm_verify_bin(bad_ltype),
                    sym("pr"),
                    head(pr_sh),
                    sym("rej"),
                    sh_rej,
                    sym("ok"),
                    sh_ok,
                    sym("irv"),
                    irv_bad,
                    sym("extra"),
                    extra_ok
                ]
            ))
        )
        return 1

# Add all peers of `u` in `xs` (except `u` itself) to interference adjacency set `adj[u]`.
def xa_be_wasm_adj_peers(u, xs, s):
    if (xs is None):
        return s
    elif al_equal(head(xs), u):
        return xa_be_wasm_adj_peers(u, tail(xs), s)
    else:
        return xa_be_wasm_adj_peers(u, tail(xs), map_put(s, head(xs), True))

# Record pairwise interference among every `val` name in one safepoint `across` set `xs`.
def xa_be_wasm_adj_set(rem, xs, adj):
    if (rem is None):
        return adj
    else:
        u = head(rem)
        cur = (lambda v: ({} if (v is None) else v))(adj.get(u))
        return xa_be_wasm_adj_set(tail(rem), xs, map_put(adj, u, xa_be_wasm_adj_peers(u, xs, cur)))

# Build the complete safepoint interference graph `val-name -> neighbor-set` over all `across` sets.
def xa_be_wasm_build_adj(keys, across, adj):
    if (keys is None):
        return adj
    else:
        xs = across.get(head(keys))
        return xa_be_wasm_build_adj(tail(keys), across, xa_be_wasm_adj_set(xs, xs, adj))

# Collect the set of shadow slot indices already assigned to any interfering neighbor in `nbrs`.
def xa_be_wasm_used_colors(nbrs, m, used):
    if (nbrs is None):
        return used
    else:
        c = m.get(head(nbrs))
        return xa_be_wasm_used_colors(tail(nbrs), m, (used if (c is None) else map_put(used, c, True)))

# Find the smallest non-negative shadow slot index absent from `used`.
def xa_be_wasm_first_free_color(c, used):
    if (used.get(c) is None):
        return c
    else:
        return xa_be_wasm_first_free_color(al_wrap((c + 1)), used)

# Greedily color all unassigned `val` names in `names` using interference graph `adj` starting at `base`, preserving pre-assigned entries in `m`.
def xa_be_wasm_color_loop(names, adj, m, base, k):
    if (names is None):
        return cons(m, k)
    elif (not (m.get(head(names)) is None)):
        return xa_be_wasm_color_loop(tail(names), adj, m, base, k)
    else:
        u = head(names)
        nbrs = (lambda v: (None if (v is None) else map_keys(v)))(adj.get(u))
        used = xa_be_wasm_used_colors(nbrs, m, {})
        c = xa_be_wasm_first_free_color(base, used)
        k1 = (al_wrap((c + 1)) if (c >= k) else k)
        return xa_be_wasm_color_loop(tail(names), adj, map_put(m, u, c), base, k1)

# Build map `slot-idx -> owner-val-name` for all variables in safepoint `xs`.
def xa_be_wasm_ssync_owners(xs, slots, m):
    if (xs is None):
        return m
    else:
        sl = slots.get(head(xs))
        return xa_be_wasm_ssync_owners(tail(xs), slots, (m if (sl is None) else map_put(m, sl, head(xs))))

# Drop any variable `u` in `ks` whose shadow slot is overwritten by a different variable in `owners`.
def xa_be_wasm_ssync_kill_clob(ks, s, slots, owners):
    if (ks is None):
        return s
    else:
        u = head(ks)
        sl = slots.get(u)
        ow = (None if (sl is None) else owners.get(sl))
        return xa_be_wasm_ssync_kill_clob(tail(ks), (map_del(s, u) if ((not (ow is None)) and (not al_equal(ow, u))) else s), slots, owners)

# CLI self-test (`--call xa-be-wasm-slot-compact-selftest-cli`) verifying shadow-slot interference coloring,
# same-slot `ssync` invalidation, `--wasm-stack-size` bounds, and XIF1 `raw-f64-v2`/`raw-mv` `abi-entry` parity.
# !caps: !io
def xa_be_wasm_slot_compact_selftest_cli():
    seq_ac = (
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
                                                                            (lambda __th_10: xa_be_wasm_mput(10, ["v9"], __th_10))(xa_be_wasm_mput(9, ["v8"], __th_9))
                                                                    )(xa_be_wasm_mput(8, ["v7"], __th_8))
                                                            )(xa_be_wasm_mput(7, ["v6"], __th_7))
                                                    )(xa_be_wasm_mput(6, ["v5"], __th_6))
                                            )(xa_be_wasm_mput(5, ["v4"], __th_5))
                                    )(xa_be_wasm_mput(4, ["v3"], __th_4))
                            )(xa_be_wasm_mput(3, ["v2"], __th_3))
                    )(xa_be_wasm_mput(2, ["v1"], __th_2))
            )(xa_be_wasm_mput(1, ["v0"], __th_1))
    )({})
    r_seq = xa_be_wasm_assign_slots(map_keys(seq_ac), seq_ac, {}, 0)
    sim_ac = map_put(map_put({}, 1, ["a", "b", "c", "d"]), 2, ["b", "e"])
    r_sim = xa_be_wasm_assign_slots(map_keys(sim_ac), sim_ac, {}, 0)
    sl_sim = head(r_sim)
    sl_sh = map_put(map_put(map_put({}, "v0", 0), "v1", 0), "v2", 1)
    s_init = map_put(map_put({}, "v0", True), "v2", True)
    ac_sp = map_put({}, 5, ["v1"])
    fake_call = xa_air_mk_inst(None, "call.rt", [[sym("imm-sym"), "rt_b_cons"]], None, None, None)
    fake_alloc = xa_air_mk_inst(None, "l.alloc", [[sym("imm-i"), 16]], None, None, None)
    s_after_call = xa_be_wasm_ssync_step(fake_call, 5, s_init, ac_sp, sl_sh)
    s_after_alloc = xa_be_wasm_ssync_step(fake_alloc, 5, s_init, ac_sp, sl_sh)
    hi_512 = xa_be_wasm_shadow_hi(map_put({}, "wo", map_put({}, "stack-kib", 512)))
    hi_2048 = xa_be_wasm_shadow_hi(map_put({}, "wo", map_put({}, "stack-kib", 2048)))
    obj = "0000000000000000000000000000000000000000000000000000000000000000"
    e_v2 = xa_xif_abi_entry_mk(
        "k10",
        "m1",
        "raw-f64-v2",
        [
            sym("f64"),
            sym("f64"),
            sym("f64"),
            sym("f64"),
            sym("f64"),
            sym("f64"),
            sym("f64"),
            sym("f64"),
            sym("f64"),
            sym("f64")
        ],
        [sym("f64")],
        None,
        "x86_64-linux",
        "o2",
        obj
    )
    e_mv = xa_xif_abi_entry_mk(
        "pair2",
        "m1",
        "raw-mv",
        [sym("i64"), sym("i64")],
        [sym("i64"), sym("i64")],
        None,
        "aarch64-linux",
        "o2",
        obj
    )
    e_bad = xa_xif_abi_entry_mk(
        "badk",
        "m1",
        "bogus-abi",
        [sym("val")],
        [sym("val")],
        None,
        "x86_64-linux",
        "o2",
        obj
    )
    e_bad_mv = xa_xif_abi_entry_mk(
        "badmv",
        "m1",
        "raw-mv",
        [sym("i64")],
        [sym("i64")],
        None,
        "aarch64-linux",
        "o2",
        obj
    )
    e_bad_v2 = xa_xif_abi_entry_mk(
        "badv2",
        "m1",
        "raw-f64-v2",
        [sym("val"), sym("val")],
        [sym("val")],
        None,
        "x86_64-linux",
        "o2",
        obj
    )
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
                                            (
                                                (
                                                    (
                                                        (
                                                            (
                                                                al_bool((not al_truthy(xa_xif_abi_entry_valid_p(e_bad)))) and
                                                                (
                                                                    al_bool((not al_truthy(xa_xif_abi_entry_valid_p(e_bad_mv)))) and
                                                                    al_bool((not al_truthy(xa_xif_abi_entry_valid_p(e_bad_v2))))
                                                                )
                                                            )
                                                            if al_truthy(xa_xif_abi_entry_valid_p(e_mv))
                                                            else None
                                                        )
                                                        if al_truthy(xa_xif_abi_entry_valid_p(e_v2))
                                                        else None
                                                    )
                                                    if al_num_eq(hi_2048, al_wrap((xa_be_wasm_shadow_lo() + al_wrap((2048 * 1024)))))
                                                    else None
                                                )
                                                if al_num_eq(hi_512, al_wrap((xa_be_wasm_shadow_lo() + al_wrap((512 * 1024)))))
                                                else None
                                            )
                                            if (not (s_after_alloc.get("v2") is None))
                                            else None
                                        )
                                        if (s_after_alloc.get("v1") is None)
                                        else None
                                    )
                                    if (s_after_alloc.get("v0") is None)
                                    else None
                                )
                                if (not (s_after_call.get("v2") is None))
                                else None
                            )
                            if (not (s_after_call.get("v1") is None))
                            else None
                        )
                        if (s_after_call.get("v0") is None)
                        else None
                    )
                    if (not al_num_eq(sl_sim.get("b"), sl_sim.get("e")))
                    else None
                )
                if (not al_num_eq(sl_sim.get("a"), sl_sim.get("b")))
                else None
            )
            if al_num_eq(tail(r_sim), 4)
            else None
        )
        if al_num_eq(tail(r_seq), 1)
        else None
    )
    if al_truthy(ok):
        print("[PASS] Wasm32 slot compaction (10->1, 4->4), ssync kill, stack-kib & XIF1 raw-f64-v2/raw-mv")
        return 0
    else:
        print("[FAIL] xa-be-wasm-slot-compact-selftest-cli failed")
        return 1

