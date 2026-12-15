# [Alien pure view (python) | 254 fns, 0 structs | 0 effectful]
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

# Container kind of an inline FBIP slow-path routine (the cold callee of a fused update site), else nil.
def xa_air_pwf_rt_kind(rtn):
    if (not stringp(rtn)):
        return None
    elif al_equal(rtn, "rt_fbip_i64_vec_set"):
        return sym("i64")
    elif al_equal(rtn, "rt_fbip_f64_vec_set"):
        return sym("f64")
    elif al_equal(rtn, "rt_fbip_i32_vec_set"):
        return sym("i32")
    elif al_equal(rtn, "rt_fbip_f32_vec_set"):
        return sym("f32")
    elif (al_equal(rtn, "rt_fbip_u8_vec_set") or
        al_equal(rtn, "rt_fbip_u8_vec_set_u16") or
        al_equal(rtn, "rt_fbip_u8_vec_set_u32") or
        al_equal(rtn, "rt_fbip_u8_vec_set_u56")):
        return sym("u8")
    elif al_truthy(string_eq_at(rtn, 0, "rt_fbip_strbuf_push_")):
        return sym("strbuf")
    else:
        return None

# Header subtag (`header & 248`) of a container kind.
def xa_air_pwf_subtag(k):
    if al_eq(k, sym("f64")):
        return 56
    elif al_eq(k, sym("f32")):
        return 88
    elif al_eq(k, sym("i64")):
        return 136
    elif al_eq(k, sym("i32")):
        return 184
    elif al_eq(k, sym("u8")):
        return 248
    elif al_eq(k, sym("strbuf")):
        return 208
    else:
        return -1

# Opcode string of an instruction (ops may be strings or symbols).
def xa_air_pwf_op(ins):
    o = xa_air_inst_op(ins)
    if stringp(o):
        return o
    else:
        return str(o)

# Single destination name of an instruction, else nil.
def xa_air_pwf_dst(ins):
    ds = xa_air_inst_dsts(ins)
    if (pairp(ds) and (tail(ds) is None)):
        return xa_air_v_dst_name(head(ds))
    else:
        return None

# SSA name of a `var` operand, else nil.
def xa_air_pwf_var(op):
    if al_eq(xa_air_v_op_tag(op), sym("var")):
        return xa_air_v_op_arg1(op)
    else:
        return None

# Strictly read-only pure/load op allowlist for `ro-fns` (zero stores, atomics, calls, allocs, or TC writes).
def xa_air_pwf_ro_op_p(op):
    return (
        True
        if al_equal(op, "h.const")
        else (
            True
            if al_equal(op, "h.refine")
            else (
                True
                if al_equal(op, "l.add")
                else (
                    True
                    if al_equal(op, "l.sub")
                    else (
                        True
                        if al_equal(op, "l.mul")
                        else (
                            True
                            if al_equal(op, "l.and")
                            else (
                                True
                                if al_equal(op, "l.or")
                                else (
                                    True
                                    if al_equal(op, "l.xor")
                                    else (
                                        True
                                        if al_equal(op, "l.shl")
                                        else (
                                            True
                                            if al_equal(op, "l.shr")
                                            else (
                                                True
                                                if al_equal(op, "l.sar")
                                                else (
                                                    True
                                                    if al_equal(op, "l.neg")
                                                    else (
                                                        True
                                                        if al_equal(op, "l.not")
                                                        else (
                                                            True
                                                            if al_equal(op, "l.add.ovf")
                                                            else (
                                                                True
                                                                if al_equal(op, "l.sub.ovf")
                                                                else (
                                                                    True
                                                                    if al_equal(op, "l.mul.ovf")
                                                                    else (
                                                                        True
                                                                        if al_equal(op, "l.add.c")
                                                                        else (
                                                                            True
                                                                            if al_equal(op, "l.sub.c")
                                                                            else (
                                                                                True
                                                                                if al_equal(op, "l.mulh")
                                                                                else (
                                                                                    True
                                                                                    if al_equal(op, "l.umulh")
                                                                                    else (
                                                                                        True
                                                                                        if al_equal(op, "l.sdiv")
                                                                                        else (
                                                                                            True
                                                                                            if al_equal(op, "l.srem")
                                                                                            else (
                                                                                                True
                                                                                                if al_equal(op, "l.udiv")
                                                                                                else (
                                                                                                    True
                                                                                                    if al_equal(op, "l.urem")
                                                                                                    else (
                                                                                                        True
                                                                                                        if al_equal(op, "l.eq")
                                                                                                        else (
                                                                                                            True
                                                                                                            if al_equal(op, "l.ne")
                                                                                                            else (
                                                                                                                True
                                                                                                                if al_equal(op, "l.lt")
                                                                                                                else (
                                                                                                                    True
                                                                                                                    if al_equal(op, "l.le")
                                                                                                                    else (
                                                                                                                        True
                                                                                                                        if al_equal(op, "l.gt")
                                                                                                                        else (
                                                                                                                            True
                                                                                                                            if al_equal(op, "l.ge")
                                                                                                                            else (
                                                                                                                                True
                                                                                                                                if al_equal(op, "l.ult")
                                                                                                                                else (
                                                                                                                                    True
                                                                                                                                    if al_equal(op, "l.ule")
                                                                                                                                    else (
                                                                                                                                        True
                                                                                                                                        if al_equal(op, "l.ugt")
                                                                                                                                        else (
                                                                                                                                            True
                                                                                                                                            if al_equal(op, "l.uge")
                                                                                                                                            else (
                                                                                                                                                True
                                                                                                                                                if al_equal(op, "l.select")
                                                                                                                                                else (
                                                                                                                                                    True
                                                                                                                                                    if al_equal(op, "l.copy")
                                                                                                                                                    else (
                                                                                                                                                        True
                                                                                                                                                        if al_equal(op, "l.load")
                                                                                                                                                        else (
                                                                                                                                                            True
                                                                                                                                                            if al_equal(op, "l.loadx")
                                                                                                                                                            else (
                                                                                                                                                                True
                                                                                                                                                                if al_equal(op, "l.load.imm")
                                                                                                                                                                else (
                                                                                                                                                                    True
                                                                                                                                                                    if al_equal(op, "l.tc.load")
                                                                                                                                                                    else (
                                                                                                                                                                        True
                                                                                                                                                                        if al_equal(op, "l.cpu.has")
                                                                                                                                                                        else (
                                                                                                                                                                            True
                                                                                                                                                                            if al_equal(op, "l.fix.word")
                                                                                                                                                                            else (
                                                                                                                                                                                True
                                                                                                                                                                                if al_equal(op, "l.val.bits")
                                                                                                                                                                                else (
                                                                                                                                                                                    True
                                                                                                                                                                                    if al_equal(op, "l.tag")
                                                                                                                                                                                    else (
                                                                                                                                                                                        True
                                                                                                                                                                                        if al_equal(op, "l.untag")
                                                                                                                                                                                        else (
                                                                                                                                                                                            True
                                                                                                                                                                                            if al_equal(op, "l.i64.to.ptr")
                                                                                                                                                                                            else (
                                                                                                                                                                                                True
                                                                                                                                                                                                if al_equal(op, "l.ptr.to.i64")
                                                                                                                                                                                                else (
                                                                                                                                                                                                    True
                                                                                                                                                                                                    if al_equal(op, "l.ptr.add")
                                                                                                                                                                                                    else (
                                                                                                                                                                                                        True
                                                                                                                                                                                                        if al_equal(op, "l.trunc")
                                                                                                                                                                                                        else (
                                                                                                                                                                                                            True
                                                                                                                                                                                                            if al_equal(op, "l.zext")
                                                                                                                                                                                                            else (
                                                                                                                                                                                                                True
                                                                                                                                                                                                                if al_equal(op, "l.sext")
                                                                                                                                                                                                                else (
                                                                                                                                                                                                                    True
                                                                                                                                                                                                                    if al_equal(op, "l.fadd")
                                                                                                                                                                                                                    else (
                                                                                                                                                                                                                        True
                                                                                                                                                                                                                        if al_equal(op, "l.fsub")
                                                                                                                                                                                                                        else (
                                                                                                                                                                                                                            True
                                                                                                                                                                                                                            if al_equal(op, "l.fmul")
                                                                                                                                                                                                                            else (
                                                                                                                                                                                                                                True
                                                                                                                                                                                                                                if al_equal(op, "l.fdiv")
                                                                                                                                                                                                                                else (
                                                                                                                                                                                                                                    True
                                                                                                                                                                                                                                    if al_equal(op, "l.fsqrt")
                                                                                                                                                                                                                                    else (
                                                                                                                                                                                                                                        True
                                                                                                                                                                                                                                        if al_equal(op, "l.ffloor")
                                                                                                                                                                                                                                        else (
                                                                                                                                                                                                                                            True
                                                                                                                                                                                                                                            if al_equal(op, "l.fceil")
                                                                                                                                                                                                                                            else (
                                                                                                                                                                                                                                                True
                                                                                                                                                                                                                                                if al_equal(op, "l.ftrunc")
                                                                                                                                                                                                                                                else (
                                                                                                                                                                                                                                                    True
                                                                                                                                                                                                                                                    if al_equal(op, "l.fma")
                                                                                                                                                                                                                                                    else (
                                                                                                                                                                                                                                                        True
                                                                                                                                                                                                                                                        if al_equal(op, "l.fmsub")
                                                                                                                                                                                                                                                        else (
                                                                                                                                                                                                                                                            True
                                                                                                                                                                                                                                                            if al_equal(op, "l.fmin")
                                                                                                                                                                                                                                                            else (
                                                                                                                                                                                                                                                                True
                                                                                                                                                                                                                                                                if al_equal(op, "l.fmax")
                                                                                                                                                                                                                                                                else (
                                                                                                                                                                                                                                                                    True
                                                                                                                                                                                                                                                                    if al_equal(op, "l.fcmp")
                                                                                                                                                                                                                                                                    else (
                                                                                                                                                                                                                                                                        True
                                                                                                                                                                                                                                                                        if al_equal(op, "l.cvt.i64.f64")
                                                                                                                                                                                                                                                                        else (
                                                                                                                                                                                                                                                                            True
                                                                                                                                                                                                                                                                            if al_equal(op, "l.cvt.f64.i64")
                                                                                                                                                                                                                                                                            else (
                                                                                                                                                                                                                                                                                True
                                                                                                                                                                                                                                                                                if al_equal(op, "l.cvt.f32.f64")
                                                                                                                                                                                                                                                                                else (
                                                                                                                                                                                                                                                                                    True
                                                                                                                                                                                                                                                                                    if al_equal(op, "l.cvt.f64.f32")
                                                                                                                                                                                                                                                                                    else (
                                                                                                                                                                                                                                                                                        True
                                                                                                                                                                                                                                                                                        if al_equal(op, "l.bitcast")
                                                                                                                                                                                                                                                                                        else (
                                                                                                                                                                                                                                                                                            True
                                                                                                                                                                                                                                                                                            if al_equal(op, "l.bits.f64")
                                                                                                                                                                                                                                                                                            else (
                                                                                                                                                                                                                                                                                                True
                                                                                                                                                                                                                                                                                                if al_equal(op, "l.f64.bits")
                                                                                                                                                                                                                                                                                                else (
                                                                                                                                                                                                                                                                                                    True
                                                                                                                                                                                                                                                                                                    if al_equal(op, "l.clz")
                                                                                                                                                                                                                                                                                                    else (
                                                                                                                                                                                                                                                                                                        True
                                                                                                                                                                                                                                                                                                        if al_equal(op, "l.ctz")
                                                                                                                                                                                                                                                                                                        else (
                                                                                                                                                                                                                                                                                                            True
                                                                                                                                                                                                                                                                                                            if al_equal(op, "l.popcnt")
                                                                                                                                                                                                                                                                                                            else (
                                                                                                                                                                                                                                                                                                                True
                                                                                                                                                                                                                                                                                                                if al_equal(op, "l.bswap")
                                                                                                                                                                                                                                                                                                                else (
                                                                                                                                                                                                                                                                                                                    True
                                                                                                                                                                                                                                                                                                                    if al_equal(op, "l.rotr32")
                                                                                                                                                                                                                                                                                                                    else (
                                                                                                                                                                                                                                                                                                                        True
                                                                                                                                                                                                                                                                                                                        if al_equal(op, "l.nop")
                                                                                                                                                                                                                                                                                                                        else (
                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                    al_equal(op, "v.load") or
                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                        al_equal(op, "v.add") or
                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                            al_equal(op, "v.sub") or
                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                al_equal(op, "v.mul") or
                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                    al_equal(op, "v.div") or
                                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                                        al_equal(op, "v.sqrt") or
                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                            al_equal(op, "v.min") or
                                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                                al_equal(op, "v.max") or
                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                    al_equal(op, "v.or") or
                                                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                                                        al_equal(op, "v.and") or
                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                            al_equal(op, "v.xor") or
                                                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                                                al_equal(op, "v.fma") or
                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                    al_equal(op, "v.sdot") or
                                                                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                                                                        al_equal(op, "v.f16.widen") or
                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                            al_equal(op, "v.f16.narrow") or
                                                                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                                                                al_equal(op, "v.broadcast") or
                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                    al_equal(op, "v.pack") or
                                                                                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                                                                                        al_equal(op, "v.packh") or
                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                            al_equal(op, "v.cmpeq") or
                                                                                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                                                                                al_equal(op, "v.cmpgt") or
                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                    al_equal(op, "v.movemask") or
                                                                                                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                                                                                                        al_equal(op, "v.reduce") or
                                                                                                                                                                                                                                                                                                                                                                                                                        (al_equal(op, "v.widen") or (al_equal(op, "v.extract") or al_equal(op, "v.zeroupper")))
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
                                                                                                                                                                                                                                                                                                                                if al_truthy(string_eq_at(op, 0, "v."))
                                                                                                                                                                                                                                                                                                                                else None
                                                                                                                                                                                                                                                                                                                            )
                                                                                                                                                                                                                                                                                                                            if (al_len(op) >= 2)
                                                                                                                                                                                                                                                                                                                            else None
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
            )
        )
    )

# Instructions that leave every proof intact: pure value computation, loads (including thread-context reads),
# plain stores and the inline ownership probes. Nothing here calls, allocates, reaches a GC safepoint, changes the
# thread context or an arena, or returns abnormally except by a noreturn trap.
def xa_air_pwf_safe_op_p(op):
    return al_or(
        xa_air_pwf_ro_op_p(op),
        lambda: (al_equal(op, "l.store") or (al_equal(op, "l.storex") or al_equal(op, "v.store")))
    )

# True when instruction `ins` keeps every proof: an allowlisted op, or one of the inline TC-window probes.
def xa_air_pwf_safe_inst_p(ins):
    op = xa_air_pwf_op(ins)
    if al_equal(op, "call.rt"):
        rtn = xa_air_v_callee_name(xa_air_inst_args(ins))
        na = xa_list_len(xa_air_inst_args(ins))
        return (
            (al_bool(al_num_eq(na, 1)) and al_equal(rtn, "rt_w1d_hash_seed")) or
            (
                (
                    al_bool(al_num_eq(na, 2)) and
                    (
                        al_equal(rtn, "rt_w1d_vec_writable") or
                        (
                            al_equal(rtn, "rt_w1d_in_nursery") or
                            (
                                al_equal(rtn, "rt_b_i64_vec_len") or
                                (
                                    al_equal(rtn, "rt_b_i32_vec_len") or
                                    (
                                        al_equal(rtn, "rt_b_f64_vec_len") or
                                        (al_equal(rtn, "rt_b_f32_vec_len") or al_equal(rtn, "rt_b_u8_vec_len"))
                                    )
                                )
                            )
                        )
                    )
                ) or
                (
                    al_bool(al_num_eq(na, 3)) and
                    (al_equal(rtn, "rt_b_i32_vec_ref") or al_equal(rtn, "rt_b_u8_vec_ref"))
                )
            )
        )
    else:
        return xa_air_pwf_safe_op_p(op)

# Count every `var` use in an operand worklist `stk` into map `m` (nested block-reference arguments, switch arms
# and any other list form included, so a count is never low).
def xa_air_pwf_use_stk(stk, m):
    if (stk is None):
        return m
    else:
        o = head(stk)
        if (not pairp(o)):
            return xa_air_pwf_use_stk(tail(stk), m)
        elif (al_eq(head(o), sym("var")) and pairp(tail(o))):
            return xa_air_pwf_use_stk(tail(stk), xa_obj_wasm_pp_inc(m, nth(1, o)))
        else:
            return xa_air_pwf_use_stk(xa_append_fast(o, tail(stk)), m)

# Use counts of the instructions `i..n-1` of one block into map `m`.
def xa_air_pwf_use_insts(insts, i, n, m):
    if (i >= n):
        return m
    else:
        return xa_air_pwf_use_insts(insts, al_wrap((i + 1)), n, xa_air_pwf_use_stk(xa_air_inst_args(xa_air_v_inst_at(insts, i)), m))

# Use counts (instruction and terminator operands) of the blocks `b..nb-1` into map `m`.
def xa_air_pwf_uses(blocks, b, nb, m):
    if (b >= nb):
        return m
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        m1 = xa_air_pwf_use_insts(insts, 0, xa_air_v_ninsts(insts), m)
        term = xa_air_blk_term(blk)
        return xa_air_pwf_uses(blocks, al_wrap((b + 1)), nb, (m1 if (term is None) else xa_air_pwf_use_stk(xa_air_term_args(term), m1)))

# Map every instruction destination of the blocks `b..nb-1` to `(block-index . instruction)`.
def xa_air_pwf_defs(blocks, b, nb, insts, i, m):
    if (i < xa_air_v_ninsts(insts)):
        ins = xa_air_v_inst_at(insts, i)
        d = xa_air_pwf_dst(ins)
        return xa_air_pwf_defs(blocks, b, nb, insts, al_wrap((i + 1)), (m if (d is None) else map_put(m, d, cons(al_wrap((b - 1)), ins))))
    elif (b >= nb):
        return m
    else:
        return xa_air_pwf_defs(blocks, al_wrap((b + 1)), nb, xa_air_blk_insts(al_vec_ref(blocks, b)), 0, m)

# Defining instruction of the SSA name in operand `op` when its opcode is `want`, else nil.
def xa_air_pwf_def_of(op, want, defs):
    n = xa_air_pwf_var(op)
    d = (None if (n is None) else defs.get(n))
    if (pairp(d) and al_equal(xa_air_pwf_op(tail(d)), want)):
        return tail(d)
    else:
        return None

# Record every `blk-ref` target named anywhere in operand worklist `stk` as irregular (reached by a transfer this
# pass does not model, so it never carries a proof).
def xa_air_pwf_irr_stk(stk, blkidx, m):
    if (stk is None):
        return m
    else:
        o = head(stk)
        if (not pairp(o)):
            return xa_air_pwf_irr_stk(tail(stk), blkidx, m)
        elif al_eq(head(o), sym("blk-ref")):
            t0 = blkidx.get(xa_air_v_op_arg1(o))
            return xa_air_pwf_irr_stk(cons(nth(2, o), tail(stk)), blkidx, (m if (t0 is None) else map_put(m, t0, True)))
        else:
            return xa_air_pwf_irr_stk(xa_append_fast(o, tail(stk)), blkidx, m)

# Regular `jump`/`br` edges of block `b` as `(target-index arm args)` (arm 0 = jump, 1/2 = br true/false), or nil.
def xa_air_pwf_edges(term, b, blkidx):
    top = ("" if (term is None) else str(xa_air_term_op(term)))
    targs = (None if (term is None) else xa_air_term_args(term))
    if (al_equal(top, "jump") and
        pairp(targs) and
        (tail(targs) is None) and
        al_eq(xa_air_v_op_tag(head(targs)), sym("blk-ref"))):
        return [[blkidx.get(xa_air_v_op_arg1(head(targs))), 0, xa_air_v_op_arg2(head(targs))]]
    elif (al_equal(top, "br") and
        al_num_eq(xa_list_len(targs), 3) and
        al_eq(xa_air_v_op_tag(nth(1, targs)), sym("blk-ref")) and
        al_eq(xa_air_v_op_tag(nth(2, targs)), sym("blk-ref"))):
        return [
            [blkidx.get(xa_air_v_op_arg1(nth(1, targs))), 1, xa_air_v_op_arg2(nth(1, targs))],
            [blkidx.get(xa_air_v_op_arg1(nth(2, targs))), 2, xa_air_v_op_arg2(nth(2, targs))]
        ]
    else:
        return None

# Add the regular in-edges of block `b` (`edges`) to predecessor map `pm` (target -> list of `(pred arm args)`).
def xa_air_pwf_add_preds(edges, b, pm):
    if (edges is None):
        return pm
    else:
        e = head(edges)
        tg = nth(0, e)
        old = pm.get(tg)
        return xa_air_pwf_add_preds(tail(edges), b, (
            pm
            if (tg is None)
            else map_put(pm, tg, cons([b, nth(1, e), nth(2, e)], (None if (old is None) else old)))
        ))

# Edges of a `switch` terminator `term` as `(target-index arm args)`, one per `sw-arm` and one for the default in
# operand order (arms 3, 4, ..., so a switch edge is never a site's in-place arm 1), or nil when an operand after the
# scrutinee is not a `sw-arm` or `blk-ref` of a known block.
def xa_air_pwf_sw_edges(term, blkidx):
    if ((not (term is None)) and
        al_equal(str(xa_air_term_op(term)), "switch") and
        pairp(xa_air_term_args(term))):
        return xa_air_pwf_sw_ops(tail(xa_air_term_args(term)), 3, blkidx, None)
    else:
        return None

# Switch edges of the target operands `ops`, numbered from arm `k` (see xa-air-pwf-sw-edges).
def xa_air_pwf_sw_ops(ops, k, blkidx, acc):
    if (ops is None):
        return reverse(acc)
    else:
        o = head(ops)
        r = (None if (not pairp(o)) else (o if al_eq(xa_air_v_op_tag(o), sym("blk-ref")) else (nth(2, o) if (al_eq(xa_air_v_op_tag(o), sym("sw-arm")) and
            pairp(tail(o)) and
            pairp(tail(tail(o))) and
            pairp(nth(2, o)) and
            al_eq(xa_air_v_op_tag(nth(2, o)), sym("blk-ref"))) else None)))
        tg = (None if (r is None) else blkidx.get(xa_air_v_op_arg1(r)))
        if (tg is None):
            return None
        else:
            return xa_air_pwf_sw_ops(tail(ops), al_wrap((k + 1)), blkidx, cons([tg, k, xa_air_v_op_arg2(r)], acc))

# True when some in-edge of `es` is a switch edge (arm 3 or more).
def xa_air_pwf_sw_in_p(es):
    if (es is None):
        return None
    elif (nth(1, head(es)) >= 3):
        return True
    else:
        return xa_air_pwf_sw_in_p(tail(es))

# True when every in-edge of `es` is a switch edge from block `s`.
def xa_air_pwf_one_sw_p(es, s):
    if (es is None):
        return True
    elif (al_num_eq(nth(0, head(es)), s) and (nth(1, head(es)) >= 3)):
        return xa_air_pwf_one_sw_p(tail(es), s)
    else:
        return None

# Irregular set `irr` with each block of `ks` (predecessor map `pm`) that a switch edge enters added, unless all its
# in-edges are switch edges of one block and it has no parameters. Such a target sees only that block's exit state on
# every in-edge, so its join never makes a flag and the rewrite never has to touch a `switch` terminator.
def xa_air_pwf_sw_irr(ks, pm, blocks, irr):
    if (ks is None):
        return irr
    else:
        es = pm.get(head(ks))
        return xa_air_pwf_sw_irr(tail(ks), pm, blocks, (
            map_put(irr, head(ks), True)
            if (al_truthy(xa_air_pwf_sw_in_p(es)) and
                (not ((xa_air_blk_params(al_vec_ref(blocks, head(ks))) is None) and
                    al_truthy(xa_air_pwf_one_sw_p(es, nth(0, head(es)))))))
            else irr
        ))

# Predecessor map and irregular-target set of the blocks `b..nb-1`: `(preds . irregular)`. Instruction operands that
# name blocks (case dispatch, catch entry) and terminators other than `jump`, `br` and `switch` make their targets
# irregular, and so does a switch edge into a block with parameters or another predecessor (xa-air-pwf-sw-irr).
def xa_air_pwf_cfg(blocks, b, nb, blkidx, pm, irr):
    if (b >= nb):
        return cons(pm, xa_air_pwf_sw_irr(map_keys(pm), pm, blocks, irr))
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        term = xa_air_blk_term(blk)
        edges = xa_air_pwf_edges(term, b, blkidx)
        sw = (None if ((term is None) or pairp(edges)) else xa_air_pwf_sw_edges(term, blkidx))
        irr1 = xa_air_pwf_irr_insts(insts, 0, xa_air_v_ninsts(insts), blkidx, irr)
        irr2 = (
            irr1
            if ((term is None) or pairp(edges) or pairp(sw))
            else xa_air_pwf_irr_stk(xa_air_term_args(term), blkidx, irr1)
        )
        return xa_air_pwf_cfg(blocks, al_wrap((b + 1)), nb, blkidx, xa_air_pwf_add_preds((edges if pairp(edges) else sw), b, pm), irr2)

# Irregular targets named by the instruction operands `i..n-1` of one block.
def xa_air_pwf_irr_insts(insts, i, n, blkidx, irr):
    if (i >= n):
        return irr
    else:
        return xa_air_pwf_irr_insts(insts, al_wrap((i + 1)), n, blkidx, xa_air_pwf_irr_stk(xa_air_inst_args(xa_air_v_inst_at(insts, i)), blkidx, irr))

# The only `(pred arm args)` in-edge of block `b`, else nil.
def xa_air_pwf_sole_pred(preds, b):
    ps = preds.get(b)
    if (pairp(ps) and (tail(ps) is None)):
        return head(ps)
    else:
        return None

# Condition SSA name of block `blk`'s `br` when its true arm and its false arm (to block `fname`) carry no
# arguments, else nil.
def xa_air_pwf_br_cond(blk, fname):
    term = xa_air_blk_term(blk)
    targs = (None if (term is None) else xa_air_term_args(term))
    if ((not (term is None)) and
        al_equal(str(xa_air_term_op(term)), "br") and
        al_num_eq(xa_list_len(targs), 3) and
        al_eq(xa_air_v_op_tag(nth(1, targs)), sym("blk-ref")) and
        al_eq(xa_air_v_op_tag(nth(2, targs)), sym("blk-ref")) and
        (xa_air_v_op_arg2(nth(1, targs)) is None) and
        (xa_air_v_op_arg2(nth(2, targs)) is None) and
        al_equal(xa_air_v_op_arg1(nth(2, targs)), fname)):
        return xa_air_pwf_var(nth(0, targs))
    else:
        return None

# True when block `blk` ends in the update's `sandbox != 2` check: `br (l.ne (l.tc.load sandbox) 2) _ FAIL`.
def xa_air_pwf_sb_check_p(blk, fname, defs):
    c = xa_air_pwf_br_cond(blk, fname)
    ne = (None if (c is None) else xa_air_pwf_def_of([sym("var"), c], "l.ne", defs))
    nargs = (None if (ne is None) else xa_air_inst_args(ne))
    ld = (
        xa_air_pwf_def_of(nth(0, nargs), "l.tc.load", defs)
        if (al_num_eq(xa_list_len(nargs), 2) and
            al_truthy(xa_air_opt_licm_sink_imm_is_p(nth(1, nargs), 2)))
        else None
    )
    largs = (None if (ld is None) else xa_air_inst_args(ld))
    return (
        al_bool(al_num_eq(xa_list_len(largs), 2)) and
        (
            al_eq(xa_air_v_op_tag(nth(0, largs)), sym("imm-type")) and
            (
                al_equal(str(xa_air_v_op_arg1(nth(0, largs))), "i64") and
                (
                    al_eq(xa_air_v_op_tag(nth(1, largs)), sym("imm-sym")) and
                    al_equal(str(xa_air_v_op_arg1(nth(1, largs))), "sandbox")
                )
            )
        )
    )

# True when block `blk` is one of the two subtag guards on `v` of `xa-air-h2l-emit-subtag-guard`, branching to FAIL
# otherwise: `which` 'tag is `((l.val.bits v) & 7) == 5`, 'sub is `((l.load i64 v -5) & 248) == want`.
def xa_air_pwf_guard_p(blk, fname, v, which, want, defs):
    c = xa_air_pwf_br_cond(blk, fname)
    eq_ins = (None if (c is None) else xa_air_pwf_def_of([sym("var"), c], "l.eq", defs))
    eargs = (None if (eq_ins is None) else xa_air_inst_args(eq_ins))
    and_ins = (
        xa_air_pwf_def_of(nth(0, eargs), "l.and", defs)
        if (al_num_eq(xa_list_len(eargs), 2) and
            al_truthy(xa_air_opt_licm_sink_imm_is_p(nth(1, eargs), want)))
        else None
    )
    aargs = (None if (and_ins is None) else xa_air_inst_args(and_ins))
    src = (
        xa_air_pwf_def_of(nth(0, aargs), ("l.val.bits" if al_eq(which, sym("tag")) else "l.load"), defs)
        if (al_num_eq(xa_list_len(aargs), 2) and
            al_truthy(xa_air_opt_licm_sink_imm_is_p(nth(1, aargs), (7 if al_eq(which, sym("tag")) else 248))))
        else None
    )
    sargs = (None if (src is None) else xa_air_inst_args(src))
    if (src is None):
        return None
    elif al_eq(which, sym("tag")):
        return al_equal(xa_air_pwf_var(nth(0, sargs)), v)
    else:
        return (
            (
                xa_air_opt_licm_sink_imm_is_p(nth(2, sargs), -5)
                if al_equal(xa_air_pwf_var(nth(1, sargs)), v)
                else None
            )
            if al_num_eq(xa_list_len(sargs), 3)
            else None
        )

# Container kind of the update whose cold block `blk` calls an inline FBIP routine on `v`, else nil.
def xa_air_pwf_fail_kind(insts, i, n, v):
    if (i >= n):
        return None
    else:
        ins = xa_air_v_inst_at(insts, i)
        args = xa_air_inst_args(ins)
        k = (
            xa_air_pwf_rt_kind(xa_air_v_callee_name(args))
            if al_equal(xa_air_pwf_op(ins), "call.rt")
            else None
        )
        if ((not (k is None)) and pairp(tail(args)) and al_equal(xa_air_pwf_var(nth(1, args)), v)):
            return k
        else:
            return xa_air_pwf_fail_kind(insts, al_wrap((i + 1)), n, v)

# Pure guard computations the rewrite may skip (it never skips a store, call or trapping op).
def xa_air_pwf_skip_op_p(ins):
    op = xa_air_pwf_op(ins)
    return (
        al_equal(op, "l.val.bits") or
        (
            al_equal(op, "l.and") or
            (
                al_equal(op, "l.eq") or
                (
                    al_equal(op, "l.ne") or
                    (
                        al_equal(op, "l.load") or
                        (
                            al_equal(op, "l.sub") or
                            (
                                al_equal(op, "h.const") or
                                (
                                    al_equal(op, "call.rt") and
                                    al_equal(xa_air_v_callee_name(xa_air_inst_args(ins)), "rt_w1d_vec_writable")
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# True when every instruction `i..n-1` of a skipped block is a pure guard computation whose value is used only
# inside the skipped blocks (`uses` counts the whole function, `lu` the skipped blocks).
def xa_air_pwf_skip_insts_ok_p(insts, i, n, uses, lu):
    if (i >= n):
        return True
    else:
        ins = xa_air_v_inst_at(insts, i)
        d = xa_air_pwf_dst(ins)
        return (
            (
                (
                    xa_air_pwf_skip_insts_ok_p(insts, al_wrap((i + 1)), n, uses, lu)
                    if al_equal(uses.get(d), lu.get(d))
                    else None
                )
                if (not (d is None))
                else None
            )
            if al_truthy(xa_air_pwf_skip_op_p(ins))
            else None
        )

# Use counts restricted to the blocks `bs` (instructions and terminators).
def xa_air_pwf_local_uses(blocks, bs, m):
    if (bs is None):
        return m
    else:
        blk = al_vec_ref(blocks, head(bs))
        insts = xa_air_blk_insts(blk)
        m1 = xa_air_pwf_use_insts(insts, 0, xa_air_v_ninsts(insts), m)
        return xa_air_pwf_local_uses(blocks, tail(bs), xa_air_pwf_use_stk(xa_air_term_args(xa_air_blk_term(blk)), m1))

# True when every block of `bs` passes `xa-air-pwf-skip-insts-ok-p`.
def xa_air_pwf_skip_ok_p(blocks, bs, uses, lu):
    if (bs is None):
        return True
    elif al_truthy((
        lambda insts:
            xa_air_pwf_skip_insts_ok_p(insts, 0, xa_air_v_ninsts(insts), uses, lu)
    )(xa_air_blk_insts(al_vec_ref(blocks, head(bs))))):
        return xa_air_pwf_skip_ok_p(blocks, tail(bs), uses, lu)
    else:
        return None

# Walk back from the probe block W through its subtag guards on `v` (when present) to the block H whose `br` checks
# `sandbox != 2`: every hop is a sole in-edge on a guard's true arm and every false arm reaches FAIL. Returns the
# site `(h w p f v kind guards)` when the skipped blocks are clean, else nil.
def xa_air_pwf_site_h(blocks, w, p, f, v, kind, preds, defs, uses):
    fname = xa_air_blk_name(al_vec_ref(blocks, f))
    e1 = xa_air_pwf_sole_pred(preds, w)
    x = (nth(0, e1) if (pairp(e1) and al_num_eq(nth(1, e1), 1)) else None)
    sub_p = (
        xa_air_pwf_guard_p(al_vec_ref(blocks, x), fname, v, sym("sub"), xa_air_pwf_subtag(kind), defs)
        if (not (x is None))
        else None
    )
    e2 = (xa_air_pwf_sole_pred(preds, x) if al_truthy(sub_p) else None)
    g1 = (
        nth(0, e2)
        if (pairp(e2) and
            al_num_eq(nth(1, e2), 1) and
            al_truthy(xa_air_pwf_guard_p(al_vec_ref(blocks, nth(0, e2)), fname, v, sym("tag"), 5, defs)))
        else None
    )
    e3 = (None if (g1 is None) else xa_air_pwf_sole_pred(preds, g1))
    h = (None if (x is None) else ((x if al_truthy(xa_air_pwf_sb_check_p(al_vec_ref(blocks, x), fname, defs)) else None) if (not al_truthy(sub_p)) else (nth(0, e3) if (pairp(e3) and
        al_num_eq(nth(1, e3), 1) and
        al_truthy(xa_air_pwf_sb_check_p(al_vec_ref(blocks, nth(0, e3)), fname, defs))) else None)))
    guards = ([g1, x] if al_truthy(sub_p) else None)
    skip = cons(w, guards)
    if ((not (h is None)) and
        (not al_num_eq(h, w)) and
        (not al_num_eq(h, p)) and
        al_truthy(xa_air_pwf_skip_ok_p(blocks, skip, uses, xa_air_pwf_local_uses(blocks, skip, {})))):
        return [h, w, p, f, v, kind, guards]
    else:
        return None

# Update site whose ownership probe ends block `w`: its last two instructions are `own = rt_w1d_vec_writable(obj)`,
# `c = own != 0` and its `br c P FAIL` reaches the in-place block P (W its sole predecessor) and the cold FAIL block
# that calls the update's FBIP routine on the same container. Returns the site record, else nil.
def xa_air_pwf_site(blocks, w, preds, defs, uses, blkidx):
    blk = al_vec_ref(blocks, w)
    insts = xa_air_blk_insts(blk)
    ni = xa_air_v_ninsts(insts)
    term = xa_air_blk_term(blk)
    targs = (None if (term is None) else xa_air_term_args(term))
    br_p = (
        al_bool((ni >= 2)) and
        (
            al_equal(str(xa_air_term_op(term)), "br") and
            (
                al_bool(al_num_eq(xa_list_len(targs), 3)) and
                (
                    al_eq(xa_air_v_op_tag(nth(1, targs)), sym("blk-ref")) and
                    al_eq(xa_air_v_op_tag(nth(2, targs)), sym("blk-ref"))
                )
            )
        )
    )
    own_ins = (xa_air_v_inst_at(insts, al_wrap((ni - 2))) if al_truthy(br_p) else None)
    tst_ins = (xa_air_v_inst_at(insts, al_wrap((ni - 1))) if al_truthy(br_p) else None)
    oargs = (xa_air_inst_args(own_ins) if al_truthy(br_p) else None)
    targs2 = (xa_air_inst_args(tst_ins) if al_truthy(br_p) else None)
    probe_p = (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    al_equal(xa_air_pwf_var(nth(0, targs)), xa_air_pwf_dst(tst_ins))
                                    if al_truthy(xa_air_opt_licm_sink_imm_is_p(nth(1, targs2), 0))
                                    else None
                                )
                                if al_equal(xa_air_pwf_var(nth(0, targs2)), xa_air_pwf_dst(own_ins))
                                else None
                            )
                            if al_num_eq(xa_list_len(targs2), 2)
                            else None
                        )
                        if al_equal(xa_air_pwf_op(tst_ins), "l.ne")
                        else None
                    )
                    if al_equal(xa_air_v_callee_name(oargs), "rt_w1d_vec_writable")
                    else None
                )
                if al_num_eq(xa_list_len(oargs), 2)
                else None
            )
            if al_equal(xa_air_pwf_op(own_ins), "call.rt")
            else None
        )
        if al_truthy(br_p)
        else None
    )
    sub_ins = (xa_air_pwf_def_of(nth(1, oargs), "l.sub", defs) if al_truthy(probe_p) else None)
    sargs = (None if (sub_ins is None) else xa_air_inst_args(sub_ins))
    vb_ins = (
        xa_air_pwf_def_of(nth(0, sargs), "l.val.bits", defs)
        if (al_num_eq(xa_list_len(sargs), 2) and
            al_truthy(xa_air_opt_licm_sink_imm_is_p(nth(1, sargs), 5)))
        else None
    )
    v = (None if (vb_ins is None) else xa_air_pwf_var(head(xa_air_inst_args(vb_ins))))
    p = (None if (v is None) else blkidx.get(xa_air_v_op_arg1(nth(1, targs))))
    f = (None if (v is None) else blkidx.get(xa_air_v_op_arg1(nth(2, targs))))
    fins = (None if (f is None) else xa_air_blk_insts(al_vec_ref(blocks, f)))
    kind = (None if (f is None) else xa_air_pwf_fail_kind(fins, 0, xa_air_v_ninsts(fins), v))
    pe = (None if (kind is None) else xa_air_pwf_sole_pred(preds, p))
    if (pairp(pe) and
        al_num_eq(nth(0, pe), w) and
        (not al_num_eq(p, f)) and
        (xa_air_v_op_arg2(nth(1, targs)) is None) and
        (xa_air_v_op_arg2(nth(2, targs)) is None) and
        (xa_air_blk_params(al_vec_ref(blocks, p)) is None)):
        return xa_air_pwf_site_h(blocks, w, p, f, v, kind, preds, defs, uses)
    else:
        return None

# Update sites of the blocks `b..nb-1` (see `xa-air-pwf-site`).
def xa_air_pwf_sites(blocks, b, nb, preds, defs, uses, blkidx, acc):
    if (b >= nb):
        return acc
    else:
        s = xa_air_pwf_site(blocks, b, preds, defs, uses, blkidx)
        return xa_air_pwf_sites(blocks, al_wrap((b + 1)), nb, preds, defs, uses, blkidx, (acc if (s is None) else cons(s, acc)))

# True when some block of `b..nb-1` ends with an ownership probe and its test (the cheap pre-screen).
def xa_air_pwf_any_probe_p(blocks, b, nb):
    if (b >= nb):
        return None
    else:
        insts = xa_air_blk_insts(al_vec_ref(blocks, b))
        n = xa_air_v_ninsts(insts)
        ins = (xa_air_v_inst_at(insts, al_wrap((n - 2))) if (n >= 2) else None)
        if ((not (ins is None)) and
            al_equal(xa_air_pwf_op(ins), "call.rt") and
            al_equal(xa_air_v_callee_name(xa_air_inst_args(ins)), "rt_w1d_vec_writable")):
            return True
        else:
            return xa_air_pwf_any_probe_p(blocks, al_wrap((b + 1)), nb)

# True when instruction `ins` keeps every proof: an allowlisted op, an inline TC-window probe, or a direct
# call to a strictly read-only zero-store zero-alloc leaf function in `ro-fns` (which cannot alter sandbox,
# arena depth, GC state, or any object header/address).
def xa_air_pwf_safe_inst_ro_p(ins, ro_fns):
    op = xa_air_pwf_op(ins)
    if (al_equal(op, "call") and (not (ro_fns is None))):
        args = xa_air_inst_args(ins)
        return (
            pairp(args) and
            (
                al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) and
                al_bool((str(xa_air_v_op_arg1(head(args))) in ro_fns))
            )
        )
    else:
        return xa_air_pwf_safe_inst_p(ins)

# Collect module functions that are transitively strictly read-only zero-store zero-alloc (`ro-fns`).
def xa_air_pwf_ro_fns(fns, acc):
    _ = acc
    return xa_air_pwf_ro_fns_gfp(fns)

# Exit proofs of a block from its entry proofs: any instruction outside the allowlist drops them all (proofs are only
# ever added on edges, so the walk can stop there), and an allowlisted one drops any proof of the name it defines.
def xa_air_pwf_xfer(insts, i, n, st, ro_fns):
    if (i >= n):
        return st
    elif al_truthy(xa_air_pwf_safe_inst_ro_p(xa_air_v_inst_at(insts, i), ro_fns)):
        return xa_air_pwf_xfer(insts, al_wrap((i + 1)), n, xa_air_pwf_kill(st, xa_air_pwf_dst(xa_air_v_inst_at(insts, i))), ro_fns)
    else:
        return {}

# Proofs `st` without any proof of the SSA name `k` (a name being bound anew).
def xa_air_pwf_kill(st, k):
    if ((not (k is None)) and (k in st)):
        return map_del(st, k)
    else:
        return st

# Proofs on the in-edge `(pred arm args)`: the predecessor's exit proofs, plus the site container proven of its kind
# on the in-place (true) arm of a site's probe block.
def xa_air_pwf_edge_st(e, exits, wsite):
    p = nth(0, e)
    st = exits.get(p)
    site = wsite.get(p)
    if (st is None):
        return {}
    elif (pairp(site) and al_num_eq(nth(1, e), 1)):
        return map_put(st, nth(4, site), cons(nth(5, site), True))
    else:
        return st

# Edge states of the in-edges `es`, in order.
def xa_air_pwf_edge_sts(es, exits, wsite, acc):
    if (es is None):
        return reverse(acc)
    else:
        return xa_air_pwf_edge_sts(tail(es), exits, wsite, cons(xa_air_pwf_edge_st(head(es), exits, wsite), acc))

# True when every edge state of `sts` maps key `k` to proof `pv`.
def xa_air_pwf_all_same_p(sts, k, pv):
    if (sts is None):
        return True
    elif al_equal(head(sts).get(k), pv):
        return xa_air_pwf_all_same_p(tail(sts), k, pv)
    else:
        return None

# Keys of `ks` whose proof in `st0` is identical in every other edge state `sts`, added to `acc`.
def xa_air_pwf_meet_keys(ks, st0, sts, acc):
    if (ks is None):
        return acc
    else:
        k = head(ks)
        return xa_air_pwf_meet_keys(tail(ks), st0, sts, (map_put(acc, k, st0.get(k)) if al_truthy(xa_air_pwf_all_same_p(sts, k, st0.get(k))) else acc))

# Proof on in-edge `e` (edge state `st`) of the join value `j`: argument `j` of the edge for a parameter index (only
# `var` arguments carry one), the value itself for an SSA name that flows into the join unchanged.
def xa_air_pwf_arg_proof(e, j, st):
    if stringp(j):
        return st.get(j)
    else:
        a = nth(j, nth(2, e))
        if al_eq(xa_air_v_op_tag(a), sym("var")):
            return st.get(xa_air_v_op_arg1(a))
        else:
            return None

# Mode of a join value (`xa-air-pwf-arg-proof`) from its per-edge proofs: `(yes kind)` when proven of one kind on every edge,
# `(flag kind)` when proven or flagged of one kind on some edges, else nil.
def xa_air_pwf_param_mode(es, sts, j, kind, all_yes, any):
    if (es is None):
        if (al_truthy(any) and al_truthy(all_yes)):
            return [sym("yes"), kind]
        elif al_truthy(any):
            return [sym("flag"), kind]
        else:
            return None
    else:
        pf = xa_air_pwf_arg_proof(head(es), j, head(sts))
        if (pf is None):
            return xa_air_pwf_param_mode(tail(es), tail(sts), j, kind, None, any)
        elif (al_truthy(any) and (not al_eq(head(pf), kind))):
            return None
        else:
            return xa_air_pwf_param_mode(tail(es), tail(sts), j, head(pf), (al_eq(tail(pf), True) if al_truthy(all_yes) else None), True)

# Edge arguments `((edge-key . operand) ...)` of a new flag for join value `j` of kind `kind`: 1 when the edge proves
# the container, the incoming flag when it flags it, else 0.
def xa_air_pwf_flag_args(es, sts, j, kind, acc):
    if (es is None):
        return acc
    else:
        e = head(es)
        pf = xa_air_pwf_arg_proof(e, j, head(sts))
        op = ([sym("imm-i"), 0] if ((pf is None) or (not al_eq(head(pf), kind))) else ([sym("imm-i"), 1] if al_eq(tail(pf), True) else [sym("var"), tail(pf)]))
        return xa_air_pwf_flag_args(tail(es), tail(sts), j, kind, cons(cons(xa_air_pwf_ekey(nth(0, e), nth(1, e)), op), acc))

# Edge key of arm `arm` (0 jump, 1/2 br true/false) of block `p`.
def xa_air_pwf_ekey(p, arm):
    return (str(p) + (":" + str(arm)))

# Fresh name `pfx<n>` unused by the function's value table and block index; `fl` is `(n flags valtbl blkidx memo)`.
# Returns `(name . fl)`.
def xa_air_pwf_fresh(pfx, fl):
    nm = (pfx + str(nth(0, fl)))
    fl1 = cons(al_wrap((nth(0, fl) + 1)), tail(fl))
    if ((not ((nth(2, fl)).get(nm) is None)) or (not ((nth(3, fl)).get(nm) is None))):
        return xa_air_pwf_fresh(pfx, fl1)
    else:
        return cons(nm, fl1)

# Mode `mode` of a join value at a cycle header (`hdr`), where every proof becomes a flag: `(yes kind)` turns into
# `(flag kind)`, so xa-air-pwf-uncarry-fn can always revoke it.
def xa_air_pwf_hdr_mode(mode, hdr):
    if (al_truthy(hdr) and pairp(mode) and al_eq(head(mode), sym("yes"))):
        return [sym("flag"), nth(1, mode)]
    else:
        return mode

# Proofs of the parameters `params` (from index `j`) of join `b` added to `st`, creating flags as needed: `(st . fl)`.
# A parameter without a proof on every edge loses any proof of its name (it is bound anew here).
def xa_air_pwf_join_params(b, params, j, es, sts, st, fl, hdr):
    if (params is None):
        return cons(st, fl)
    else:
        q = head(params)
        mode = (
            xa_air_pwf_hdr_mode(xa_air_pwf_param_mode(es, sts, j, None, True, None), hdr)
            if al_equal(str(xa_air_v_param_type(q)), "val")
            else None
        )
        if (mode is None):
            return xa_air_pwf_join_params(b, tail(params), al_wrap((j + 1)), es, sts, xa_air_pwf_kill(st, xa_air_v_param_name(q)), fl, hdr)
        elif al_eq(head(mode), sym("yes")):
            return xa_air_pwf_join_params(b, tail(params), al_wrap((j + 1)), es, sts, map_put(st, xa_air_v_param_name(q), cons(nth(1, mode), True)), fl, hdr)
        else:
            nf = xa_air_pwf_new_flag(b, j, mode, es, sts, fl)
            return xa_air_pwf_join_params(b, tail(params), al_wrap((j + 1)), es, sts, map_put(st, xa_air_v_param_name(q), cons(nth(1, mode), head(nf))), tail(nf), hdr)

# New flag for join value `j` (parameter index or SSA name) of block `b` in mode `mode`: `(name . fl)`. The name is
# memoized by block and join value, so both walks name the flag of one join alike.
def xa_air_pwf_new_flag(b, j, mode, es, sts, fl):
    key = (str(b) + ((" v" + j) if stringp(j) else (" p" + str(j))))
    old = (nth(4, fl)).get(key)
    nr = (xa_air_pwf_fresh("pwf_", fl) if (old is None) else cons(old, fl))
    fl1 = tail(nr)
    rec = [head(nr), b, nth(1, mode), xa_air_pwf_flag_args(es, sts, j, nth(1, mode), None)]
    return cons(
        head(nr),
        [nth(0, fl1), cons(rec, nth(1, fl1)), nth(2, fl1), nth(3, fl1), map_put(nth(4, fl1), key, head(nr))]
    )

# Proofs of the values `ks` that reach join `b` unchanged but with differing proofs on its edges (any proof at a
# cycle header `hdr`), added to `st`: a value proven or flagged with one kind on some edges gets a fresh flag.
# Returns `(st . fl)`.
def xa_air_pwf_join_vals(b, ks, es, sts, st, fl, hdr):
    if (ks is None):
        return cons(st, fl)
    else:
        mode = xa_air_pwf_hdr_mode(xa_air_pwf_param_mode(es, sts, head(ks), None, True, None), hdr)
        if (pairp(mode) and al_eq(head(mode), sym("flag"))):
            nf = xa_air_pwf_new_flag(b, head(ks), mode, es, sts, fl)
            return xa_air_pwf_join_vals(b, tail(ks), es, sts, map_put(st, head(ks), cons(nth(1, mode), head(nf))), tail(nf), hdr)
        else:
            return xa_air_pwf_join_vals(b, tail(ks), es, sts, st, fl, hdr)

# Keys of the edge states `sts` missing from `base` (the values whose proofs differ between the edges).
def xa_air_pwf_cand_keys(sts, base, acc):
    if (sts is None):
        return acc
    else:
        return xa_air_pwf_cand_keys(tail(sts), base, xa_air_opt_licm_optional_loop(map_keys(head(sts)), base, acc))

# Entry proofs of the non-barrier join `b` (in-edges `es`) and the flags it creates: `(st . fl)`. A value proven
# identically on every edge keeps its proof; one proven or flagged on only some edges, and every container
# parameter with a proof on some edge, gets a flag instead. At a cycle header (`hdr`, the second walk's dominance
# data) every proof is a flag, since a back edge's state is the first walk's exit state of its source block, and only
# a value defined in a block that strictly dominates `b` keeps one: a parameter of `b` is bound anew by each edge and
# a value defined inside the cycle is defined anew on each trip, so their back-edge proofs describe stale values.
def xa_air_pwf_join(b, params, es, exits, wsite, fl, hdr):
    sts = xa_air_pwf_edge_sts(es, exits, wsite, None)
    st0 = head(sts)
    base = ({} if al_truthy(hdr) else xa_air_pwf_meet_keys(map_keys(st0), st0, tail(sts), {}))
    ks = map_keys(xa_air_pwf_cand_keys(sts, base, {}))
    vr = xa_air_pwf_join_vals(b, (xa_air_pwf_outer_keys(ks, b, hdr, None) if al_truthy(hdr) else ks), es, sts, base, fl, hdr)
    return xa_air_pwf_join_params(b, params, 0, es, sts, head(vr), tail(vr), hdr)

# The names of `ks` defined in a block that strictly dominates block `b` (`dom` = `(def-blocks . idom)`), consed onto
# `acc`.
def xa_air_pwf_outer_keys(ks, b, dom, acc):
    if (ks is None):
        return acc
    elif al_truthy((
        lambda db:
            (
                (xa_air_v_dom_p(db, b, tail(dom)) if (not al_num_eq(db, b)) else None)
                if (not (db is None))
                else None
            )
    )(head(dom).get(head(ks)))):
        return xa_air_pwf_outer_keys(tail(ks), b, dom, cons(head(ks), acc))
    else:
        return xa_air_pwf_outer_keys(tail(ks), b, dom, acc)

# Map from every SSA name of the blocks `b..nb-1` (block parameters and instruction destinations) to its block.
def xa_air_pwf_def_blks(blocks, b, nb, m):
    if (b >= nb):
        return m
    else:
        blk = al_vec_ref(blocks, b)
        return xa_air_pwf_def_blks(blocks, al_wrap((b + 1)), nb, xa_air_pwf_def_insts(xa_air_blk_insts(blk), 0, b, xa_air_opt_jt_params_put(xa_air_blk_params(blk), b, m)))

# Map `m` with the destination of each instruction of `insts` (from index `i`) mapped to block `b`.
def xa_air_pwf_def_insts(insts, i, b, m):
    if (i >= xa_air_v_ninsts(insts)):
        return m
    else:
        d = xa_air_pwf_dst(xa_air_v_inst_at(insts, i))
        return xa_air_pwf_def_insts(insts, al_wrap((i + 1)), b, (m if (d is None) else map_put(m, d, b)))

# Map from block index to the list of its predecessor blocks, from the in-edge map `preds` over the blocks `ks`.
def xa_air_pwf_pred_blks(ks, preds, m):
    if (ks is None):
        return m
    else:
        return xa_air_pwf_pred_blks(tail(ks), preds, map_put(m, head(ks), xa_ffi_cstr_uc_lbls(preds.get(head(ks)), None)))

# Dominance data of the second walk: `(def-blocks . idom)` over the reverse post-order `rr` (`(rpo . ranks)`).
def xa_air_pwf_dom_info(rr, blocks, nb, preds):
    return cons(
        xa_air_pwf_def_blks(blocks, 0, nb, {}),
        xa_air_v_compute_idom_loop(
            head(rr),
            xa_air_pwf_pred_blks(map_keys(preds), preds, {}),
            map_put({}, 0, 0),
            xa_air_opt_rn_map(head(rr), tail(rr))
        )
    )

# True when some in-edge of `es` comes from a block that is unreachable or not strictly earlier in reverse
# post-order than the block of rank `rb` (a retreating edge into a cycle header).
def xa_air_pwf_retreat_p(es, rb, rn):
    if (es is None):
        return None
    elif al_truthy((
        lambda rp:
            (al_bool((rp is None)) or (al_bool((rb is None)) or al_bool((rp >= rb))))
    )(xa_air_opt_rn_get(rn, nth(0, head(es))))):
        return True
    else:
        return xa_air_pwf_retreat_p(tail(es), rb, rn)

# True when some in-edge of `es` comes from a block with no reverse post-order rank (unreachable from the entry).
def xa_air_pwf_unreach_p(es, rn):
    if (es is None):
        return None
    elif (xa_air_opt_rn_get(rn, nth(0, head(es))) is None):
        return True
    else:
        return xa_air_pwf_unreach_p(tail(es), rn)

# Barrier blocks start with no proofs: the entry, exception handlers, targets of unmodelled transfers and blocks
# with an unreachable predecessor (cycle headers only in the first walk, see xa-air-pwf-walk).
def xa_air_pwf_barrier_p(b, blk, es, irr, rn):
    return (
        True
        if al_num_eq(b, 0)
        else (
            True
            if (es is None)
            else (
                True
                if (b in irr)
                else al_or(
                    xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"),
                    lambda: xa_air_pwf_unreach_p(es, rn)
                )
            )
        )
    )

# Count of GPR-class header parameters in `ps` (excluding FP/SIMD parameters `f64`/`f32`/`(vec ...)`).
# local
def xa_air_pwf_gp_cnt(ps, n: int) -> int:
    if (ps is None):
        return n
    else:
        ty = xa_air_v_param_type(head(ps))
        return xa_air_pwf_gp_cnt(tail(ps), (n if (pairp(ty) or al_equal(str(ty), "f64") or al_equal(str(ty), "f32")) else al_wrap((n + 1))))

# True when parameter list `ps` carries at least one packed-vector container (`u8/i32/i64/f64/f32-vec`).
# local
def xa_air_pwf_has_pvec_p(ps):
    if (ps is None):
        return None
    elif al_truthy((lambda p: (xa_air_opt_licm_pvec_kind_p(nth(2, p)) if pairp(tail(tail(p))) else None))(head(ps))):
        return True
    else:
        return xa_air_pwf_has_pvec_p(tail(ps))

# True when the second/third walks may carry proofs into cycle header `blk` (block `b`): up to 6 total params, or
# outside writable-versioned pairs up to 9 GPR params (up to 12 GPR params for packed-vector loops), or a header of
# `ev` (xa-air-pwf-every-hdrs: an update runs on every trip). Keeps 10+ GPR rare-flush strbuf encoders spill-free
# while hoisting writability checks out of wide packed-vector fill/encode loops even with non-writing back-edges.
def xa_air_pwf_carry_ok_p(blk, b, es, blocks, ev):
    ps = xa_air_blk_params(blk)
    np = xa_list_len(ps)
    if (np <= 6):
        return True
    elif (b in ev):
        return True
    elif al_truthy(xa_air_pwf_versioned_p(blk, es, blocks)):
        return None
    else:
        ngp = xa_air_pwf_gp_cnt(ps, 0)
        return (True if (ngp <= 9) else (xa_air_pwf_has_pvec_p(ps) if (ngp <= 12) else None))

# Source blocks of the retreating in-edges of `es` into the block of rank `rb` (its latches), consed onto `acc`.
def xa_air_pwf_latches(es, rb, rn, acc):
    if (es is None):
        return acc
    else:
        rp = xa_air_opt_rn_get(rn, nth(0, head(es)))
        return xa_air_pwf_latches(tail(es), rb, rn, (cons(nth(0, head(es)), acc) if ((rp is None) or (rb is None) or (rp >= rb)) else acc))

# Successor map (block -> list) of the modelled edges of the predecessor map `preds` over its target blocks `ks`.
def xa_air_pwf_succ_map(ks, preds, m):
    if (ks is None):
        return m
    else:
        return xa_air_pwf_succ_map(tail(ks), preds, xa_air_pwf_succ_add(preds.get(head(ks)), head(ks), m))

# Map `m` with block `tg` added to the successor list of the source of each in-edge of `es`.
def xa_air_pwf_succ_add(es, tg, m):
    if (es is None):
        return m
    else:
        old = m.get(nth(0, head(es)))
        return xa_air_pwf_succ_add(tail(es), tg, map_put(m, nth(0, head(es)), cons(tg, (None if (old is None) else old))))

# True when a walk over `succ` from the worklist `wl` reaches a latch of the set `ls` without passing a site check
# block of the set `hs` or the header `b`: some trip of `b`'s cycle then runs no update. `seen` holds visited blocks.
def xa_air_pwf_avoid_p(wl, b, hs, ls, succ, seen):
    if (wl is None):
        return None
    else:
        x = head(wl)
        if ((x in hs) or (x in seen)):
            return xa_air_pwf_avoid_p(tail(wl), b, hs, ls, succ, seen)
        elif (x in ls):
            return True
        elif al_num_eq(x, b):
            return xa_air_pwf_avoid_p(tail(wl), b, hs, ls, succ, seen)
        else:
            return xa_air_pwf_avoid_p(xa_rev_prepend(succ.get(x), tail(wl)), b, hs, ls, succ, map_put(seen, x, True))

# True when some in-edge of `es` comes from a writable-versioning dispatch block (`lv-wdisp`).
def xa_air_pwf_disp_in_p(es, blocks):
    if (es is None):
        return None
    elif al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, nth(0, head(es)))), "lv-wdisp")):
        return True
    else:
        return xa_air_pwf_disp_in_p(tail(es), blocks)

# True when cycle header `blk` (in-edges `es`) heads a loop of a writable-versioned pair (xa-air-opt-loop-bce-apply):
# the forced fast clone (`lv-wfh`) or the original loop its `lv-wdisp` dispatch falls back to. The clone runs without
# checks, and a flag carried by the rarely run original only adds register pressure to the function it shares.
def xa_air_pwf_versioned_p(blk, es, blocks):
    return al_or(
        xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "lv-wfh"),
        lambda: xa_air_pwf_disp_in_p(es, blocks)
    )

# Set of the cycle headers of `rpo` with more than six parameters, outside writable-versioned pairs, whose every trip
# runs an update site's checks (no path from the header to a latch avoids the check blocks `hs`, xa-air-pwf-avoid-p),
# added to `acc`.
def xa_air_pwf_every_hdrs(rpo, blocks, preds, rn, hs, succ, acc):
    if (rpo is None):
        return acc
    else:
        b = head(rpo)
        blk = al_vec_ref(blocks, b)
        es = preds.get(b)
        rb = xa_air_opt_rn_get(rn, b)
        return xa_air_pwf_every_hdrs(tail(rpo), blocks, preds, rn, hs, succ, (
            map_put(acc, b, True)
            if ((xa_list_len(xa_air_blk_params(blk)) > 6) and
                pairp(es) and
                al_truthy(xa_air_pwf_retreat_p(es, rb, rn)) and
                (not al_truthy(xa_air_pwf_versioned_p(blk, es, blocks))) and
                ((b in hs) or
                    (not al_truthy(xa_air_pwf_avoid_p(succ.get(b), b, hs, xa_obj_x64_str_set(xa_air_pwf_latches(es, rb, rn, None), {}), succ, {})))))
            else acc
        ))

# Forward proof walk over the blocks of `rpo` (reverse post-order): `(exits fl hdrs)`, `exits` mapping each walked
# block to the proofs at the end of its instructions and `hdrs` the cycle headers that may carry proofs. The first
# walk (`pass2` nil) starts every cycle header empty; the second (`pass2` its dominance data, see
# xa-air-pwf-dom-info) joins those of `hdrs` (xa-air-pwf-carry-ok-p over the wide headers `ev`), with the first walk's
# exits seeded into `exits` (every block's own entry is rewritten before a later block reads it, so only back edges see
# a seeded state).
def xa_air_pwf_walk(rpo, blocks, preds, irr, rn, wsite, exits, fl, pass2, hdrs, ev, ro_fns):
    if (rpo is None):
        return [exits, fl, hdrs]
    else:
        b = head(rpo)
        blk = al_vec_ref(blocks, b)
        es = preds.get(b)
        hard = xa_air_pwf_barrier_p(b, blk, es, irr, rn)
        cyc = (xa_air_pwf_retreat_p(es, xa_air_opt_rn_get(rn, b), rn) if (not al_truthy(hard)) else None)
        carry = (xa_air_pwf_carry_ok_p(blk, b, es, blocks, ev) if al_truthy(cyc) else None)
        jr = (
            cons({}, fl)
            if (al_truthy(hard) or (al_truthy(cyc) and (not (al_truthy(pass2) and al_truthy(carry)))))
            else xa_air_pwf_join(b, xa_air_blk_params(blk), es, exits, wsite, fl, (pass2 if al_truthy(cyc) else None))
        )
        insts = xa_air_blk_insts(blk)
        st = xa_air_pwf_xfer(insts, 0, xa_air_v_ninsts(insts), head(jr), ro_fns)
        return xa_air_pwf_walk(tail(rpo), blocks, preds, irr, rn, wsite, map_put(exits, b, st), tail(jr), pass2, (map_put(hdrs, b, True) if al_truthy(carry) else hdrs), ev, ro_fns)

# Rewrite decisions `(site . proof)` of the sites whose container is proven of the site's kind at the end of their
# check block H: proof t (H's checks are redundant) or the flag that proves it.
def xa_air_pwf_decide(sites, exits, acc):
    if (sites is None):
        return acc
    else:
        s = head(sites)
        st = exits.get(nth(0, s))
        pf = (None if (st is None) else st.get(nth(4, s)))
        return xa_air_pwf_decide(tail(sites), exits, (cons(cons(s, tail(pf)), acc) if (pairp(pf) and al_eq(head(pf), nth(5, s))) else acc))

# Map from probe block index to its site.
def xa_air_pwf_wsite(sites, m):
    if (sites is None):
        return m
    else:
        return xa_air_pwf_wsite(tail(sites), map_put(m, nth(1, head(sites)), head(sites)))

# Flag names the decisions test, consed onto `acc`.
def xa_air_pwf_dec_flags(decs, acc):
    if (decs is None):
        return acc
    elif stringp(tail(head(decs))):
        return xa_air_pwf_dec_flags(tail(decs), cons(tail(head(decs)), acc))
    else:
        return xa_air_pwf_dec_flags(tail(decs), acc)

# Incoming flags forwarded by the edge arguments `args`, consed onto `acc`.
def xa_air_pwf_arg_flags(args, acc):
    if (args is None):
        return acc
    else:
        o = tail(head(args))
        return xa_air_pwf_arg_flags(tail(args), (cons(xa_air_v_op_arg1(o), acc) if al_eq(xa_air_v_op_tag(o), sym("var")) else acc))

# Close the flags of `work` over the incoming flags their edge arguments forward: map name -> t.
def xa_air_pwf_need(work, fm, need):
    if (work is None):
        return need
    elif (head(work) in need):
        return xa_air_pwf_need(tail(work), fm, need)
    else:
        return xa_air_pwf_need(xa_air_pwf_arg_flags(nth(3, fm.get(head(work))), tail(work)), fm, map_put(need, head(work), True))

# Needed flag records grouped by their join block: map block -> records (one fixed order for params and arguments).
def xa_air_pwf_bflags(recs, need, m):
    if (recs is None):
        return m
    elif (nth(0, head(recs)) in need):
        r = head(recs)
        old = m.get(nth(1, r))
        return xa_air_pwf_bflags(tail(recs), need, map_put(m, nth(1, r), cons(r, (None if (old is None) else old))))
    else:
        return xa_air_pwf_bflags(tail(recs), need, m)

# Flag arguments of the records `recs` on the edge `key` (0 when the edge was not recorded).
def xa_air_pwf_rec_args(recs, key, acc):
    if (recs is None):
        return reverse(acc)
    else:
        a = xa_air_h2l_trap_find(key, nth(3, head(recs)))
        return xa_air_pwf_rec_args(tail(recs), key, cons(([sym("imm-i"), 0] if (a is None) else tail(a)), acc))

# Block reference `ref` (arm `arm` of block `p`) with the flag arguments of its target appended.
def xa_air_pwf_ref_args(ref, p, arm, blkidx, bflags):
    tg = blkidx.get(xa_air_v_op_arg1(ref))
    recs = (None if (tg is None) else bflags.get(tg))
    if (recs is None):
        return ref
    else:
        return [
            sym("blk-ref"),
            xa_air_v_op_arg1(ref),
            xa_append_fast(xa_air_v_op_arg2(ref), xa_air_pwf_rec_args(recs, xa_air_pwf_ekey(p, arm), None))
        ]

# Block `p` with flag arguments on its `jump`/`br` edges and flag parameters for its own needed flags. A cycle
# header of the second walk (`hdrs`) also names each of its flags in a `pwfc-<flag>` attribute for
# xa-air-pwf-uncarry-fn.
def xa_air_pwf_rw_block(blk, p, blkidx, bflags, hdrs):
    term = xa_air_blk_term(blk)
    targs = (None if (term is None) else xa_air_term_args(term))
    top = ("" if (term is None) else str(xa_air_term_op(term)))
    reg_p = pairp(xa_air_pwf_edges(term, p, blkidx))
    nargs = (targs if (not al_truthy(reg_p)) else ([xa_air_pwf_ref_args(head(targs), p, 0, blkidx, bflags)] if al_equal(top, "jump") else [
        head(targs),
        xa_air_pwf_ref_args(nth(1, targs), p, 1, blkidx, bflags),
        xa_air_pwf_ref_args(nth(2, targs), p, 2, blkidx, bflags)
    ]))
    recs = bflags.get(p)
    params = (
        xa_air_blk_params(blk)
        if (recs is None)
        else xa_append_fast(xa_air_blk_params(blk), xa_air_pwf_flag_params(recs, None))
    )
    if ((recs is None) and al_equal(nargs, targs)):
        return blk
    else:
        return xa_air_mk_blk(
            xa_air_blk_id(blk),
            xa_air_blk_name(blk),
            params,
            xa_air_blk_insts(blk),
            (
                xa_air_mk_term(xa_air_term_op(term), nargs, xa_air_term_src(term), xa_air_term_attrs(term))
                if al_truthy(reg_p)
                else term
            ),
            (xa_air_pwf_carry_attrs(recs, xa_air_blk_attrs(blk)) if (p in hdrs) else xa_air_blk_attrs(blk))
        )

# Block attributes `attrs` with a `pwfc-<flag>` entry for each flag record of `recs`.
def xa_air_pwf_carry_attrs(recs, attrs):
    if (recs is None):
        return attrs
    else:
        return xa_air_pwf_carry_attrs(tail(recs), cons(("pwfc-" + nth(0, head(recs))), attrs))

# i64 flag parameters of the records `recs`.
def xa_air_pwf_flag_params(recs, acc):
    if (recs is None):
        return reverse(acc)
    else:
        return xa_air_pwf_flag_params(tail(recs), cons([nth(0, head(recs)), "i64", None], acc))

# Rewrite the blocks `b..nb-1` (`xa-air-pwf-rw-block`) into a list.
def xa_air_pwf_rw_blocks(blocks, b, nb, blkidx, bflags, hdrs, acc):
    if (b >= nb):
        return reverse(acc)
    else:
        return xa_air_pwf_rw_blocks(blocks, al_wrap((b + 1)), nb, blkidx, bflags, hdrs, cons(xa_air_pwf_rw_block(al_vec_ref(blocks, b), b, blkidx, bflags, hdrs), acc))

# Instructions `i..n-1` of `insts` followed by the list `tail`, as a vector.
def xa_air_pwf_take(insts, i, n, tail_2, acc):
    if (i >= n):
        return xa_air_list_to_vec(xa_rev_prepend(acc, tail_2))
    else:
        return xa_air_pwf_take(insts, al_wrap((i + 1)), n, tail_2, cons(xa_air_v_inst_at(insts, i), acc))

# Number of trailing instructions of H that form its single-use sandbox check (`s = tc.load sandbox; c = s != 2`,
# or just `c`): those move into the check block H2 (or die with H's checks).
def xa_air_pwf_sb_tail(insts, c, uses):
    n = xa_air_v_ninsts(insts)
    last = (xa_air_v_inst_at(insts, al_wrap((n - 1))) if (n > 0) else None)
    c_p = (
        al_bool((not (last is None))) and
        (al_equal(xa_air_pwf_dst(last), c) and al_equal(uses.get(c), 1))
    )
    prev = (xa_air_v_inst_at(insts, al_wrap((n - 2))) if (al_truthy(c_p) and (n > 1)) else None)
    s = (None if (prev is None) else xa_air_pwf_dst(prev))
    if (not al_truthy(c_p)):
        return 0
    elif ((not (s is None)) and
        al_equal(xa_air_pwf_op(prev), "l.tc.load") and
        al_equal(uses.get(s), 1) and
        al_equal(xa_air_pwf_var(head(xa_air_inst_args(last))), s)):
        return 2
    else:
        return 1

# Block `blk` with `"pwf-cold"` prepended to its attributes when not already present (layout-only hint for RA; leaves
# AIR-L `"cold"` queries in `loop_slp` untouched).
def xa_air_pwf_mark_cold(blk):
    at = xa_air_blk_attrs(blk)
    if al_truthy(xa_air_v_has_attr_p(at, "pwf-cold")):
        return blk
    else:
        return xa_air_mk_blk(
            xa_air_blk_id(blk),
            xa_air_blk_name(blk),
            xa_air_blk_params(blk),
            xa_air_blk_insts(blk),
            xa_air_blk_term(blk),
            cons("pwf-cold", at)
        )

# Mark every block id in `bs` (a flagged site's private probe/guard chain) as `"pwf-cold"` in `hmap`.
def xa_air_pwf_cold_ids(bs, bv, hmap):
    if (bs is None):
        return hmap
    else:
        id = head(bs)
        cur = hmap.get(id)
        return xa_air_pwf_cold_ids(tail(bs), bv, map_put(hmap, id, xa_air_pwf_mark_cold((al_vec_ref(bv, id) if (cur is None) else cur))))

# Apply one decision to its check block H (read from the rewritten blocks `bv`): H's checks become
# `br (flag == 0) H2 P` (P on the false arm, so the proven path is the fall-through) with the new block H2 (block
# index `nid`, marked `"pwf-cold"` so RA sinks all rare check diamonds off the hot fall-through) holding H's sandbox
# check and original terminator, or a plain `jump P` for a proof t. Returns `(fl new-h h2-or-nil)`.
def xa_air_pwf_rw_site(dec, bv, uses, fl, nid):
    s = head(dec)
    h = nth(0, s)
    hb = al_vec_ref(bv, h)
    insts = xa_air_blk_insts(hb)
    n = xa_air_v_ninsts(insts)
    term = xa_air_blk_term(hb)
    k = xa_air_pwf_sb_tail(insts, xa_air_pwf_var(head(xa_air_term_args(term))), uses)
    pref = [sym("blk-ref"), xa_air_blk_name(al_vec_ref(bv, nth(2, s))), None]
    if al_eq(tail(dec), True):
        return [
            fl,
            xa_air_mk_blk(
                h,
                xa_air_blk_name(hb),
                xa_air_blk_params(hb),
                xa_air_pwf_take(insts, 0, al_wrap((n - k)), None, None),
                xa_air_mk_term("jump", [pref], xa_air_term_src(term), None),
                xa_air_blk_attrs(hb)
            ),
            None
        ]
    else:
        tr = xa_air_pwf_fresh("pwt_", fl)
        br = xa_air_pwf_fresh("pwfb_", tail(tr))
        tst = xa_air_mk_inst(
            [[head(tr), "b1"]],
            "l.eq",
            [[sym("var"), tail(dec)], [sym("imm-i"), 0]],
            None,
            None,
            None
        )
        return [
            tail(br),
            xa_air_mk_blk(
                h,
                xa_air_blk_name(hb),
                xa_air_blk_params(hb),
                xa_air_pwf_take(insts, 0, al_wrap((n - k)), [tst], None),
                xa_air_mk_term(
                    "br",
                    [[sym("var"), head(tr)], [sym("blk-ref"), head(br), None], pref],
                    xa_air_term_src(term),
                    None
                ),
                xa_air_blk_attrs(hb)
            ),
            xa_air_mk_blk(
                nid,
                head(br),
                None,
                xa_air_pwf_take(insts, al_wrap((n - k)), n, None, None),
                term,
                ["pwf-cold"]
            )
        ]

# Apply every decision: `(fl hmap extra)` with `hmap` mapping each check block index (and flagged sites' private
# probe/guard blocks, marked `"pwf-cold"`) to its new block and `extra` the new H2 blocks (reverse order, indices from `nid`).
def xa_air_pwf_rw_sites(decs, bv, uses, fl, hmap, extra, nid):
    if (decs is None):
        return [fl, hmap, extra]
    else:
        dec = head(decs)
        s = head(dec)
        r = xa_air_pwf_rw_site(dec, bv, uses, fl, nid)
        hm1 = map_put(hmap, nth(0, s), nth(1, r))
        hm2 = (hm1 if (nth(2, r) is None) else xa_air_pwf_cold_ids(cons(nth(1, s), nth(6, s)), bv, hm1))
        return xa_air_pwf_rw_sites(tail(decs), bv, uses, nth(0, r), hm2, (extra if (nth(2, r) is None) else cons(nth(2, r), extra)), (nid if (nth(2, r) is None) else al_wrap((nid + 1))))

# Final block list: each block of `bv` (or its rewritten check block from `hmap`) followed by the new H2 blocks.
def xa_air_pwf_assemble(bv, i, nb, hmap, extra, acc):
    if (i >= nb):
        return xa_air_list_to_vec(xa_rev_prepend(acc, reverse(extra)))
    else:
        nbk = hmap.get(i)
        return xa_air_pwf_assemble(bv, al_wrap((i + 1)), nb, hmap, extra, cons((al_vec_ref(bv, i) if (nbk is None) else nbk), acc))

# Three-walk proof pass: walk 1 treats cycle headers as barriers (discovering proofs established inside loops);
# walk 2 seeds walk 1's exits to create loop-carried header flags `pwf_H` and propagate them along safe non-writing
# paths; walk 3 seeds walk 2's exits with the same flag-name memo so safe non-writing back-edges preserve `pwf_H`
# instead of resetting it to 0 (any unsafe op still kills proofs to 0). Returns `(exits fl hdrs)`.
def xa_air_pwf_walks(rr, blocks, preds, irr, wsite, fl0, sites, ro_fns):
    ev = xa_air_pwf_every_hdrs(head(rr), blocks, preds, tail(rr), xa_air_sroa_defs_dsts(sites, {}), xa_air_pwf_succ_map(map_keys(preds), preds, {}), {})
    w1 = xa_air_pwf_walk(head(rr), blocks, preds, irr, tail(rr), wsite, {}, fl0, None, {}, ev, ro_fns)
    if al_num_eq(al_len(nth(2, w1)), 0):
        return w1
    else:
        dom = xa_air_pwf_dom_info(rr, blocks, al_len(blocks), preds)
        fl1 = nth(1, w1)
        w2 = xa_air_pwf_walk(head(rr), blocks, preds, irr, tail(rr), wsite, nth(0, w1), [nth(0, fl1), None, nth(2, fl1), nth(3, fl1), nth(4, fl1)], dom, {}, ev, ro_fns)
        fl2 = nth(1, w2)
        if (nth(1, fl2) is None):
            return w2
        else:
            return xa_air_pwf_walk(head(rr), blocks, preds, irr, tail(rr), wsite, nth(0, w2), [nth(0, fl2), None, nth(2, fl2), nth(3, fl2), nth(4, fl2)], dom, {}, ev, ro_fns)

# Flag records `recs` with every forwarded incoming flag that no record of `names` defines replaced by 0 (a
# first-walk flag that the second walk did not recreate; a 0 always runs the checks).
def xa_air_pwf_sanitize(recs, names, acc):
    if (recs is None):
        return reverse(acc)
    else:
        r = head(recs)
        return xa_air_pwf_sanitize(tail(recs), names, cons([nth(0, r), nth(1, r), nth(2, r), xa_air_pwf_sanitize_args(nth(3, r), names, None)], acc))

# Edge arguments `args` of one flag record with undefined incoming flags replaced by 0.
def xa_air_pwf_sanitize_args(args, names, acc):
    if (args is None):
        return reverse(acc)
    else:
        o = tail(head(args))
        return xa_air_pwf_sanitize_args(tail(args), names, cons(
            (
                cons(head(head(args)), [sym("imm-i"), 0])
                if (al_eq(xa_air_v_op_tag(o), sym("var")) and (not (xa_air_v_op_arg1(o) in names)))
                else head(args)
            ),
            acc
        ))

# Run the pass on a function that has at least one ownership probe: first fuse straight-line store chains, then
# run site discovery, proof walks, decisions, needed flags and the rewrite (followed by CFG cleanup when needed).
def xa_air_pwf_run(fn, blocks, nb, ro_fns):
    blkidx0 = xa_air_fn_blkidx(fn)
    cfg0 = xa_air_pwf_cfg(blocks, 0, nb, blkidx0, {}, {})
    preds0 = head(cfg0)
    defs0 = xa_air_pwf_defs(blocks, 0, nb, None, 0, {})
    uses0 = xa_air_pwf_uses(blocks, 0, nb, {})
    sites0 = xa_air_pwf_sites(blocks, 0, nb, preds0, defs0, uses0, blkidx0, None)
    fn_c = (
        xa_air_pwf_fuse_chains(fn, blocks, nb, blkidx0, preds0, tail(cfg0), uses0, sites0)
        if ((xa_list_len(sites0) >= 2) and
            (not al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "opt-size"))) and
            (not al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "wasm-compact"))))
        else fn
    )
    fused = al_bool((not al_eq(fn_c, fn)))
    fn_2 = fn_c
    blocks_2 = (xa_air_fn_blocks(fn_2) if al_truthy(fused) else blocks)
    nb_2 = (al_len(blocks_2) if al_truthy(fused) else nb)
    blkidx = (xa_air_fn_blkidx(fn_2) if al_truthy(fused) else blkidx0)
    cfg = (xa_air_pwf_cfg(blocks_2, 0, nb_2, blkidx, {}, {}) if al_truthy(fused) else cfg0)
    preds = head(cfg)
    defs = (xa_air_pwf_defs(blocks_2, 0, nb_2, None, 0, {}) if al_truthy(fused) else defs0)
    uses = (xa_air_pwf_uses(blocks_2, 0, nb_2, {}) if al_truthy(fused) else uses0)
    sites = (
        xa_air_pwf_sites(blocks_2, 0, nb_2, preds, defs, uses, blkidx, None)
        if al_truthy(fused)
        else sites0
    )
    rr = (None if (sites is None) else xa_air_opt_blks_rpo(blocks_2, blkidx))
    wr = (
        None
        if (sites is None)
        else xa_air_pwf_walks(rr, blocks_2, preds, tail(cfg), xa_air_pwf_wsite(sites, {}), [0, None, xa_air_fn_valtbl(fn_2), blkidx, {}], sites, ro_fns)
    )
    decs = (None if (wr is None) else xa_air_pwf_decide(sites, nth(0, wr), None))
    if (decs is None):
        return fn_2
    else:
        fl = nth(1, wr)
        fm = xa_obj_x64_sym_map(nth(1, fl), {})
        recs = xa_air_pwf_sanitize(nth(1, fl), fm, None)
        need = xa_air_pwf_need(xa_air_pwf_dec_flags(decs, None), xa_obj_x64_sym_map(recs, {}), {})
        bv = xa_air_list_to_vec(xa_air_pwf_rw_blocks(blocks_2, 0, nb_2, blkidx, xa_air_pwf_bflags(recs, need, {}), nth(2, wr), None))
        sr = xa_air_pwf_rw_sites(decs, bv, uses, fl, {}, None, nb_2)
        fn1 = xa_air_opt_rebuild_fn(fn_2, xa_air_pwf_assemble(bv, 0, nb_2, nth(1, sr), nth(2, sr), None))
        if al_truthy(xa_air_pwf_any_elim_p(decs)):
            return xa_air_opt_l_cfg_dce(fn1)
        else:
            return fn1

# True when some decision is a proof t (a site whose checks the rewrite bypasses entirely).
def xa_air_pwf_any_elim_p(decs):
    if (decs is None):
        return None
    elif al_eq(tail(head(decs)), True):
        return True
    else:
        return xa_air_pwf_any_elim_p(tail(decs))

# Thread writable-container proofs between the chained inline FBIP updates of AIR-L function `fn` (see the module
# header), preserving proofs across calls to read-only leaves. The module pipeline schedules loop passes afterward.
def xa_air_opt_pwf_fn_ro(fn, ro_fns):
    blocks = xa_air_fn_blocks(fn)
    nb = (al_len(blocks) if vecp(blocks) else 0)
    if ((nb < 4) or (not al_truthy(xa_air_pwf_any_probe_p(blocks, 0, nb)))):
        return fn
    elif (not al_truthy(xa_air_pwf_entry_loop_p(blocks, 0, nb, xa_air_blk_name(blocks[0])))):
        return xa_air_pwf_run(fn, blocks, nb, ro_fns)
    else:
        fn1 = xa_air_opt_rebuild_fn(
            fn,
            xa_air_list_to_vec(
                xa_air_opt_licm_entry_pre(
                    xa_air_opt_licm_vec_to_list(blocks, al_wrap((nb - 1)), None),
                    None,
                    xa_air_fn_blkidx(fn),
                    xa_air_fn_valtbl(fn)
                )
            )
        )
        b1 = xa_air_fn_blocks(fn1)
        fn2 = xa_air_pwf_run(fn1, b1, al_len(b1), ro_fns)
        if al_eq(fn2, fn1):
            return fn
        else:
            return fn2

# Apply writable-check elision without assuming any read-only callees.
def xa_air_opt_pwf_fn(fn):
    return xa_air_opt_pwf_fn_ro(fn, None)

# True when the terminator of some block of `b..nb-1` names the entry block `ename` (a loop through the entry).
def xa_air_pwf_entry_loop_p(blocks, b, nb, ename):
    if (b >= nb):
        return None
    elif al_truthy((
        lambda term:
            (xa_air_pwf_names_blk_p(xa_air_term_args(term), ename) if (not (term is None)) else None)
    )(xa_air_blk_term(al_vec_ref(blocks, b)))):
        return True
    else:
        return xa_air_pwf_entry_loop_p(blocks, al_wrap((b + 1)), nb, ename)

# True when some `blk-ref` operand of `ops` (including `sw-arm` targets) names `bname`.
def xa_air_pwf_names_blk_p(ops, bname):
    if (ops is None):
        return None
    elif (pairp(head(ops)) and
        al_eq(xa_air_v_op_tag(head(ops)), sym("blk-ref")) and
        al_equal(xa_air_v_op_arg1(head(ops)), bname)):
        return True
    elif (pairp(head(ops)) and
        al_eq(xa_air_v_op_tag(head(ops)), sym("sw-arm")) and
        pairp(tail(head(ops))) and
        pairp(tail(tail(head(ops)))) and
        pairp(nth(2, head(ops))) and
        al_eq(xa_air_v_op_tag(nth(2, head(ops))), sym("blk-ref")) and
        al_equal(xa_air_v_op_arg1(nth(2, head(ops))), bname)):
        return True
    else:
        return xa_air_pwf_names_blk_p(tail(ops), bname)

# `(cm . dead)` over the blocks `b..nb-1`: `cm` maps each block name with `pwfc-` flags to the set of their parameter
# indices, `dead` is the set of those flag names.
def xa_air_pwf_carry_map(blocks, b, nb, cm, dead):
    if (b >= nb):
        return cons(cm, dead)
    else:
        blk = al_vec_ref(blocks, b)
        names = xa_air_pwf_carry_names(xa_air_blk_attrs(blk), {})
        if al_num_eq(al_len(names), 0):
            return xa_air_pwf_carry_map(blocks, al_wrap((b + 1)), nb, cm, dead)
        else:
            return xa_air_pwf_carry_map(blocks, al_wrap((b + 1)), nb, map_put(cm, xa_air_blk_name(blk), xa_air_pwf_carry_idx(xa_air_blk_params(blk), 0, names, {})), xa_obj_x64_str_set(map_keys(names), dead))

# Set of the flag names that the `pwfc-` attributes of `attrs` name.
def xa_air_pwf_carry_names(attrs, acc):
    if (attrs is None):
        return acc
    elif (stringp(head(attrs)) and al_truthy(string_eq_at(head(attrs), 0, "pwfc-"))):
        return xa_air_pwf_carry_names(tail(attrs), map_put(acc, al_sub(head(attrs), 5, al_len(head(attrs))), True))
    else:
        return xa_air_pwf_carry_names(tail(attrs), acc)

# Set of the indices (from `j`) of the parameters of `params` named in `names`.
def xa_air_pwf_carry_idx(params, j, names, acc):
    if (params is None):
        return acc
    else:
        return xa_air_pwf_carry_idx(tail(params), al_wrap((j + 1)), names, (map_put(acc, j, True) if (xa_air_v_param_name(head(params)) in names) else acc))

# The elements of `xs` (from index `j`) whose indices are not in the set `ix`.
def xa_air_pwf_drop_idx(xs, j, ix, acc):
    if (xs is None):
        return reverse(acc)
    else:
        return xa_air_pwf_drop_idx(tail(xs), al_wrap((j + 1)), ix, (acc if (j in ix) else cons(head(xs), acc)))

# Terminator operands `targs` with the flag arguments of every edge into a flagged header (`cm`) dropped.
def xa_air_pwf_uncarry_targs(targs, cm, acc):
    if (targs is None):
        return reverse(acc)
    else:
        o = head(targs)
        ix = (
            cm.get(xa_air_v_op_arg1(o))
            if (pairp(o) and al_eq(xa_air_v_op_tag(o), sym("blk-ref")))
            else None
        )
        return xa_air_pwf_uncarry_targs(tail(targs), cm, cons(
            (
                o
                if (ix is None)
                else [sym("blk-ref"), xa_air_v_op_arg1(o), xa_air_pwf_drop_idx(xa_air_v_op_arg2(o), 0, ix, None)]
            ),
            acc
        ))

# Instructions of a block whose terminator `br c T F` tests `c = (l.eq 0 0)`, a revoked flag's site test: the
# test's definition dropped when it is `c`'s only use, else unchanged (`(insts . jump-p)`).
def xa_air_pwf_uncarry_test(insts, term, uses):
    n = xa_air_v_ninsts(insts)
    last = (xa_air_v_inst_at(insts, al_wrap((n - 1))) if (n > 0) else None)
    targs = (None if (term is None) else xa_air_term_args(term))
    c = (
        xa_air_pwf_var(head(targs))
        if ((not (term is None)) and
            al_equal(str(xa_air_term_op(term)), "br") and
            al_num_eq(xa_list_len(targs), 3))
        else None
    )
    largs = (None if (last is None) else xa_air_inst_args(last))
    if ((not (c is None)) and
        al_equal(xa_air_pwf_dst(last), c) and
        al_equal(xa_air_pwf_op(last), "l.eq") and
        al_equal(uses.get(c), 1) and
        al_num_eq(xa_list_len(largs), 2) and
        al_truthy(xa_air_opt_licm_sink_imm_is_p(nth(0, largs), 0)) and
        al_truthy(xa_air_opt_licm_sink_imm_is_p(nth(1, largs), 0))):
        return cons(xa_air_pwf_take(insts, 0, al_wrap((n - 1)), None, None), True)
    else:
        return cons(insts, None)

# The blocks `b..nb-1` of `bv` (flag substitution already applied) without the flag parameters of the headers in
# `cm`, without their in-edge flag arguments, and with each site test on a revoked flag folded to a jump to its
# check block, as a list.
def xa_air_pwf_uncarry_blocks(bv, b, nb, cm, uses, acc):
    if (b >= nb):
        return reverse(acc)
    else:
        blk = al_vec_ref(bv, b)
        term = xa_air_blk_term(blk)
        ix = cm.get(xa_air_blk_name(blk))
        tr = xa_air_pwf_uncarry_test(xa_air_blk_insts(blk), term, uses)
        nterm = (term if (term is None) else (xa_air_mk_term("jump", [nth(1, xa_air_term_args(term))], xa_air_term_src(term), None) if al_truthy(tail(tr)) else xa_air_mk_term(
            xa_air_term_op(term),
            xa_air_pwf_uncarry_targs(xa_air_term_args(term), cm, None),
            xa_air_term_src(term),
            xa_air_term_attrs(term)
        )))
        return xa_air_pwf_uncarry_blocks(bv, al_wrap((b + 1)), nb, cm, uses, cons(
            xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                (
                    xa_air_blk_params(blk)
                    if (ix is None)
                    else xa_air_pwf_drop_idx(xa_air_blk_params(blk), 0, ix, None)
                ),
                head(tr),
                nterm,
                xa_air_blk_attrs(blk)
            ),
            acc
        ))

# Substitution map that replaces each flag name of `ns` by the immediate 0.
def xa_air_pwf_zero_subst(ns, m):
    if (ns is None):
        return m
    else:
        return xa_air_pwf_zero_subst(tail(ns), map_put(m, head(ns), [sym("imm-i"), 0]))

# Revoke every loop-carried writable flag of AIR-L function `fn`: the `pwfc-` flag parameters of each cycle header
# are removed with their edge arguments, every use becomes 0 and each site test on one jumps to its full checks,
# which then run on every iteration. The ACR pass calls this before it puts a preemption poll, a GC safepoint that
# may move or retire a container, at every cycle header.
def xa_air_pwf_uncarry_fn(fn):
    blocks = xa_air_fn_blocks(fn)
    nb = (al_len(blocks) if vecp(blocks) else 0)
    cd = xa_air_pwf_carry_map(blocks, 0, nb, {}, {})
    if al_num_eq(al_len(head(cd)), 0):
        return fn
    else:
        bv = xa_air_opt_apply_subst_blks(blocks, 0, nb, xa_air_pwf_zero_subst(map_keys(tail(cd)), {}), None)
        uses = xa_air_pwf_uses(bv, 0, nb, {})
        return xa_air_opt_rebuild_fn(
            fn,
            xa_air_list_to_vec(xa_air_pwf_uncarry_blocks(bv, 0, nb, head(cd), uses, None))
        )

# True when AIR-H instruction `ins` is a freeze site (a call of `rt_fbip_strbuf_to_str` on one variable).
def xa_air_sbf_site_p(ins):
    args = xa_air_inst_args(ins)
    return (
        al_equal(xa_air_pwf_op(ins), "call.rt") and
        (
            al_bool(al_num_eq(xa_list_len(args), 2)) and
            (
                al_equal(xa_air_v_callee_name(args), "rt_fbip_strbuf_to_str") and
                al_eq(xa_air_v_op_tag(nth(1, args)), sym("var"))
            )
        )
    )

# True when some instruction of the blocks `b..nb-1` (from instruction `i` of block `b`) is a freeze site.
def xa_air_sbf_any_p(blocks, b, nb, i):
    if (b >= nb):
        return None
    elif (i >= xa_air_v_ninsts(xa_air_blk_insts(al_vec_ref(blocks, b)))):
        return xa_air_sbf_any_p(blocks, al_wrap((b + 1)), nb, 0)
    elif al_truthy(xa_air_sbf_site_p(xa_air_v_inst_at(xa_air_blk_insts(al_vec_ref(blocks, b)), i))):
        return True
    else:
        return xa_air_sbf_any_p(blocks, b, nb, al_wrap((i + 1)))

# Operands whose value instruction `ins` may return: the operand of a check, a refinement or a copy, both arms of a
# select, and the builder of a builder routine (an append or clear returns its builder when it reuses it in place;
# `strbuf-new` takes a capacity, not a builder, and always returns a fresh one).
def xa_air_sbf_alias_ops(ins):
    op = xa_air_pwf_op(ins)
    args = xa_air_inst_args(ins)
    rtn = (xa_air_v_callee_name(args) if (al_equal(op, "call.rt") and pairp(tail(args))) else None)
    if (al_equal(op, "h.check") or al_equal(op, "h.refine") or al_equal(op, "l.copy")):
        return args
    elif (al_equal(op, "h.select") or al_equal(op, "l.select")):
        return tail(args)
    elif ((not (rtn is None)) and
        (not al_equal(rtn, "rt_b_strbuf_new")) and
        al_truthy(xa_word_strbuf_rt_p(rtn))):
        return [nth(1, args)]
    else:
        return None

# True when the SSA name `m` is a variable operand of `ops` (at any depth).
def xa_air_sbf_names_p(m, ops):
    return xa_air_h2l_bce_mem_p(m, xa_air_sbf_vars(ops, None))

# Key of parameter `j` of block `b` in the incoming-argument map.
def xa_air_sbf_pkey(b, j):
    return (str(b) + (" " + str(j)))

# Map `m` with use record `u` added to the list of SSA name `n`.
def xa_air_sbf_add(m, n, u):
    old = m.get(n)
    return map_put(m, n, cons(u, (None if (old is None) else old)))

# True when operand worklist `stk` contains a block reference at any depth.
def xa_air_sbf_blkref_p(stk):
    if (stk is None):
        return None
    elif (not pairp(head(stk))):
        return xa_air_sbf_blkref_p(tail(stk))
    elif al_eq(head(head(stk)), sym("blk-ref")):
        return True
    else:
        return xa_air_sbf_blkref_p(xa_append_fast(head(stk), tail(stk)))

# Use records `(b pos kind x)` of every `var` (at any depth) of operand worklist `stk` into map `m`.
def xa_air_sbf_use_stk(stk, b, pos, kind, x, m):
    if (stk is None):
        return m
    else:
        o = head(stk)
        if (not pairp(o)):
            return xa_air_sbf_use_stk(tail(stk), b, pos, kind, x, m)
        elif (al_eq(head(o), sym("var")) and pairp(tail(o))):
            return xa_air_sbf_use_stk(tail(stk), b, pos, kind, x, xa_air_sbf_add(m, nth(1, o), [b, pos, kind, x]))
        else:
            return xa_air_sbf_use_stk(xa_append_fast(o, tail(stk)), b, pos, kind, x, m)

# Variable names (at any depth) of operand worklist `stk`, consed onto `acc`.
def xa_air_sbf_vars(stk, acc):
    if (stk is None):
        return acc
    else:
        o = head(stk)
        if (not pairp(o)):
            return xa_air_sbf_vars(tail(stk), acc)
        elif (al_eq(head(o), sym("var")) and pairp(tail(o))):
            return xa_air_sbf_vars(tail(stk), cons(nth(1, o), acc))
        else:
            return xa_air_sbf_vars(xa_append_fast(o, tail(stk)), acc)

# Scan state `(defs uses pin)` with the arguments `args` (from index `j`) of an edge into block index `tg`: each
# variable gets an 'arg use `(tg . j)` and joins the incoming list of that parameter.
def xa_air_sbf_arg_uses(args, j, tg, b, pos, sc):
    if (args is None):
        return sc
    else:
        a = head(args)
        return xa_air_sbf_arg_uses(tail(args), al_wrap((j + 1)), tg, b, pos, (
            [
                nth(0, sc),
                xa_air_sbf_add(nth(1, sc), xa_air_v_op_arg1(a), [b, pos, sym("arg"), cons(tg, j)]),
                xa_air_sbf_add(nth(2, sc), xa_air_sbf_pkey(tg, j), xa_air_v_op_arg1(a))
            ]
            if al_eq(xa_air_v_op_tag(a), sym("var"))
            else sc
        ))

# Scan state with the terminator operands `targs` of block `b`: jump and br targets bind arguments, and any other
# operand is an opaque use.
def xa_air_sbf_term_uses(targs, b, pos, blkidx, sc):
    if (targs is None):
        return sc
    else:
        o = head(targs)
        tg = (
            blkidx.get(xa_air_v_op_arg1(o))
            if (pairp(o) and al_eq(xa_air_v_op_tag(o), sym("blk-ref")))
            else None
        )
        return xa_air_sbf_term_uses(tail(targs), b, pos, blkidx, (
            [nth(0, sc), xa_air_sbf_use_stk([o], b, pos, sym("opaque"), None, nth(1, sc)), nth(2, sc)]
            if (tg is None)
            else xa_air_sbf_arg_uses(xa_air_v_op_arg2(o), 0, tg, b, pos, sc)
        ))

# Definition records `(b -1 nil j)` of the parameters `ps` (from index `j`) of block `b` into map `m`.
def xa_air_sbf_param_defs(ps, j, b, m):
    if (ps is None):
        return m
    else:
        return xa_air_sbf_param_defs(tail(ps), al_wrap((j + 1)), b, map_put(m, xa_air_v_param_name(head(ps)), [b, -1, None, j]))

# Scan state with the instructions `i..n-1` of block `b`: definitions `(b i ins)` and their operand uses ('inst,
# or 'opaque for an instruction that names a block).
def xa_air_sbf_scan_insts(insts, i, n, b, sc):
    if (i >= n):
        return sc
    else:
        ins = xa_air_v_inst_at(insts, i)
        args = xa_air_inst_args(ins)
        d = xa_air_pwf_dst(ins)
        return xa_air_sbf_scan_insts(insts, al_wrap((i + 1)), n, b, [
            (nth(0, sc) if (d is None) else map_put(nth(0, sc), d, [b, i, ins])),
            xa_air_sbf_use_stk(args, b, i, (sym("opaque") if al_truthy(xa_air_sbf_blkref_p(args)) else sym("inst")), ins, nth(1, sc)),
            nth(2, sc)
        ])

# Scan state `(defs uses pin)` of the blocks `b..nb-1`; terminator uses sit at position `ninsts`.
def xa_air_sbf_scan(blocks, b, nb, blkidx, sc):
    if (b >= nb):
        return sc
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        n = xa_air_v_ninsts(insts)
        sc1 = xa_air_sbf_scan_insts(insts, 0, n, b, [xa_air_sbf_param_defs(xa_air_blk_params(blk), 0, b, nth(0, sc)), nth(1, sc), nth(2, sc)])
        term = xa_air_blk_term(blk)
        return xa_air_sbf_scan(blocks, al_wrap((b + 1)), nb, blkidx, (sc1 if (term is None) else xa_air_sbf_term_uses(xa_air_term_args(term), b, n, blkidx, sc1)))

# Names the definition record `d` aliases: the alias operands of its instruction (xa-air-sbf-alias-ops), or every
# argument passed to a block parameter.
def xa_air_sbf_def_links(d, pin):
    if (d is None):
        return None
    elif al_num_eq(nth(1, d), -1):
        return pin.get(xa_air_sbf_pkey(nth(0, d), nth(3, d)))
    else:
        return xa_air_sbf_vars(xa_air_sbf_alias_ops(nth(2, d)), None)

# Names the use records `us` of the SSA name `m` alias (the destination of an instruction that may return `m`, the
# parameter a block argument binds), consed onto `acc`.
def xa_air_sbf_use_links(m, us, blocks, acc):
    if (us is None):
        return acc
    else:
        u = head(us)
        k = nth(2, u)
        p = (
            nth(tail(nth(3, u)), xa_air_blk_params(al_vec_ref(blocks, head(nth(3, u)))))
            if al_eq(k, sym("arg"))
            else None
        )
        nm = ((None if (p is None) else xa_air_v_param_name(p)) if al_eq(k, sym("arg")) else (xa_air_pwf_dst(nth(3, u)) if (al_eq(k, sym("inst")) and al_truthy(xa_air_sbf_names_p(m, xa_air_sbf_alias_ops(nth(3, u))))) else None))
        return xa_air_sbf_use_links(m, tail(us), blocks, (acc if (nm is None) else cons(nm, acc)))

# Class `cls` (name -> t) closed over the worklist `wl` (see xa-air-sbf-def-links and xa-air-sbf-use-links).
def xa_air_sbf_class(wl, cls, defs, uses, pin, blocks):
    if (wl is None):
        return cls
    elif (head(wl) in cls):
        return xa_air_sbf_class(tail(wl), cls, defs, uses, pin, blocks)
    else:
        m = head(wl)
        return xa_air_sbf_class(xa_append_fast(
            xa_air_sbf_def_links(defs.get(m), pin),
            xa_air_sbf_use_links(m, uses.get(m), blocks, tail(wl))
        ), map_put(cls, m, True), defs, uses, pin, blocks)

# True when every occurrence of SSA name `m` among call arguments `xs` (starting at 0-based index `j`) sits in a
# direct `(var m)` operand whose bit is set in borrow mask `bm` (guaranteed non-escaping by `xa_comp_borrow.aln`).
def xa_air_sbf_borrow_args_ok_p(m, xs, j, bm):
    if (xs is None):
        return True
    else:
        a = head(xs)
        if (pairp(a) and al_eq(head(a), sym("var")) and pairp(tail(a)) and (tail(tail(a)) is None)):
            if al_equal(nth(1, a), m):
                return (
                    (
                        xa_air_sbf_borrow_args_ok_p(m, tail(xs), al_wrap((j + 1)), bm)
                        if (not al_num_eq((bm & al_wrap((1 << (j & 63)))), 0))
                        else None
                    )
                    if (j < 60)
                    else None
                )
            else:
                return xa_air_sbf_borrow_args_ok_p(m, tail(xs), al_wrap((j + 1)), bm)
        elif al_truthy(xa_air_sbf_names_p(m, [a])):
            return None
        else:
            return xa_air_sbf_borrow_args_ok_p(m, tail(xs), al_wrap((j + 1)), bm)

# True when `ins` is a direct `call` carrying a verified `(attr bmask B)` and every occurrence of `m` in its
# operands is lent to a proven `&` borrow slot (never a non-borrowing sibling argument or callee).
def xa_air_sbf_borrow_call_p(m, ins):
    if (not al_equal(xa_air_pwf_op(ins), "call")):
        return None
    else:
        bh = xa_air_v_get_attr(xa_air_inst_attrs(ins), "bmask")
        args = xa_air_inst_args(ins)
        return (
            (
                (
                    (
                        (
                            xa_air_sbf_borrow_args_ok_p(m, tail(args), 0, tail(bh))
                            if (not al_truthy(xa_air_sbf_names_p(m, [head(args)])))
                            else None
                        )
                        if pairp(args)
                        else None
                    )
                    if (tail(bh) > 0)
                    else None
                )
                if numberp(tail(bh))
                else None
            )
            if pairp(bh)
            else None
        )

# True when the use record `u` of the class member `m` neither extends the class (a block argument, an alias
# operand) nor only reads its value (the builder length, predicate, both to-str calls, identity/nil tests, or a
# verified `&` borrow slot of a direct `call`).
def xa_air_sbf_escape_p(m, u):
    k = nth(2, u)
    if al_eq(k, sym("arg")):
        return None
    elif (not al_eq(k, sym("inst"))):
        return True
    else:
        ins = nth(3, u)
        op = xa_air_pwf_op(ins)
        rtn = (xa_air_v_callee_name(xa_air_inst_args(ins)) if al_equal(op, "call.rt") else None)
        return al_bool((not (al_truthy(xa_air_sbf_names_p(m, xa_air_sbf_alias_ops(ins))) or
            al_equal(op, "h.is") or
            al_equal(op, "h.eq") or
            al_equal(op, "h.null") or
            al_equal(rtn, "rt_b_strbuf_len") or
            al_equal(rtn, "rt_b_strbufp") or
            al_equal(rtn, "rt_b_strbuf_to_str") or
            al_equal(rtn, "rt_fbip_strbuf_to_str") or
            al_truthy(xa_air_sbf_borrow_call_p(m, ins)))))

# True when some use record of `us` (the uses of class member `m`) escapes.
def xa_air_sbf_any_escape_p(m, us):
    if (us is None):
        return None
    elif al_truthy(xa_air_sbf_escape_p(m, head(us))):
        return True
    else:
        return xa_air_sbf_any_escape_p(m, tail(us))

# True when some use record of `us` lies in block `x` after position `pos` (-2: anywhere in the block).
def xa_air_sbf_use_in_p(us, x, pos):
    if (us is None):
        return None
    elif (al_num_eq(nth(0, head(us)), x) and (nth(1, head(us)) > pos)):
        return True
    else:
        return xa_air_sbf_use_in_p(tail(us), x, pos)

# Block indices of `xs` not in the set `seen`, consed onto `acc`.
def xa_air_sbf_unseen(xs, seen, acc):
    if (xs is None):
        return acc
    elif (head(xs) in seen):
        return xa_air_sbf_unseen(tail(xs), seen, acc)
    else:
        return xa_air_sbf_unseen(tail(xs), map_put(seen, head(xs), True), cons(head(xs), acc))

# True when a use of `us` is reachable along the blocks of worklist `wl` before the path enters block `db` (the
# value's definition block, nil when unknown); `seen` holds the blocks already queued.
def xa_air_sbf_reach_p(wl, db, us, succ, seen):
    if (wl is None):
        return None
    else:
        x = head(wl)
        if ((not (db is None)) and al_num_eq(x, db)):
            return xa_air_sbf_reach_p(tail(wl), db, us, succ, seen)
        elif al_truthy(xa_air_sbf_use_in_p(us, x, -2)):
            return True
        else:
            nx = xa_air_sbf_unseen(succ.get(x), seen, None)
            return xa_air_sbf_reach_p(xa_append_fast(nx, tail(wl)), db, us, succ, xa_obj_x64_str_set(nx, seen))

# True when class member `m` may be used after the freeze site at instruction `si` of block `sb`: a later use in
# that block (unless `m` is only defined there after the site), or a use reachable from the block's successors.
def xa_air_sbf_live_after_p(m, sb, si, defs, uses, succ):
    d = defs.get(m)
    db = (None if (d is None) else nth(0, d))
    us = uses.get(m)
    if ((not (db is None)) and al_num_eq(db, sb) and (nth(1, d) > si)):
        return None
    elif al_truthy(xa_air_sbf_use_in_p(us, sb, si)):
        return True
    else:
        s0 = succ.get(sb)
        return xa_air_sbf_reach_p(s0, db, us, succ, xa_obj_x64_str_set(s0, {}))

# True when no member of `ms` escapes or is live after the freeze site at instruction `i` of block `b`.
def xa_air_sbf_members_ok_p(ms, b, i, defs, uses, succ):
    if (ms is None):
        return True
    elif al_truthy(xa_air_sbf_any_escape_p(head(ms), uses.get(head(ms)))):
        return None
    elif al_truthy(xa_air_sbf_live_after_p(head(ms), b, i, defs, uses, succ)):
        return None
    else:
        return xa_air_sbf_members_ok_p(tail(ms), b, i, defs, uses, succ)

# Successor map (block index -> list) of the blocks `b..nb-1`: every block an instruction or the terminator names,
# plus each handler block of `hl` (an exception may reach a handler from anywhere).
def xa_air_sbf_succ(blocks, b, nb, blkidx, hl, m):
    if (b >= nb):
        return m
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        term = xa_air_blk_term(blk)
        r0 = xa_air_pwf_irr_insts(insts, 0, xa_air_v_ninsts(insts), blkidx, {})
        r1 = (r0 if (term is None) else xa_air_pwf_irr_stk(xa_air_term_args(term), blkidx, r0))
        return xa_air_sbf_succ(blocks, al_wrap((b + 1)), nb, blkidx, hl, map_put(m, b, xa_append_fast(hl, map_keys(r1))))

# Indices of the handler blocks of `b..nb-1`, consed onto `acc`.
def xa_air_sbf_handlers(blocks, b, nb, acc):
    if (b >= nb):
        return acc
    elif al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, b)), "handler")):
        return xa_air_sbf_handlers(blocks, al_wrap((b + 1)), nb, cons(b, acc))
    else:
        return xa_air_sbf_handlers(blocks, al_wrap((b + 1)), nb, acc)

# Demoted site set ("b i" -> t) of the freeze sites among the instructions of the blocks `b..nb-1` (from
# instruction `i`) that fail xa-air-sbf-members-ok-p.
def xa_air_sbf_demote(blocks, b, nb, i, sc, succ, dem):
    if (b >= nb):
        return dem
    elif (i >= xa_air_v_ninsts(xa_air_blk_insts(al_vec_ref(blocks, b)))):
        return xa_air_sbf_demote(blocks, al_wrap((b + 1)), nb, 0, sc, succ, dem)
    else:
        ins = xa_air_v_inst_at(xa_air_blk_insts(al_vec_ref(blocks, b)), i)
        return xa_air_sbf_demote(blocks, b, nb, al_wrap((i + 1)), sc, succ, (
            map_put(dem, xa_air_sbf_pkey(b, i), True)
            if (al_truthy(xa_air_sbf_site_p(ins)) and
                (not al_truthy(xa_air_sbf_members_ok_p(map_keys(xa_air_sbf_class([xa_air_v_op_arg1(nth(1, xa_air_inst_args(ins)))], {}, nth(0, sc), nth(1, sc), nth(2, sc), blocks)), b, i, nth(0, sc), nth(1, sc), succ))))
            else dem
        ))

# The instructions `i..n-1` of block `b` (list `acc` reversed in front) with every demoted site calling the copying
# `rt_b_strbuf_to_str`, as a vector.
def xa_air_sbf_rw_insts(insts, i, n, b, dem, acc):
    if (i >= n):
        return xa_air_list_to_vec(reverse(acc))
    else:
        ins = xa_air_v_inst_at(insts, i)
        return xa_air_sbf_rw_insts(insts, al_wrap((i + 1)), n, b, dem, cons(
            (
                xa_air_mk_inst(
                    xa_air_inst_dsts(ins),
                    xa_air_inst_op(ins),
                    cons([sym("imm-sym"), "rt_b_strbuf_to_str"], tail(xa_air_inst_args(ins))),
                    xa_air_inst_facts(ins),
                    xa_air_inst_src(ins),
                    xa_air_inst_attrs(ins)
                )
                if (xa_air_sbf_pkey(b, i) in dem)
                else ins
            ),
            acc
        ))

# The blocks `b..nb-1` with their demoted sites rewritten (xa-air-sbf-rw-insts), as a list.
def xa_air_sbf_rw_blocks(blocks, b, nb, dem, acc):
    if (b >= nb):
        return reverse(acc)
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        return xa_air_sbf_rw_blocks(blocks, al_wrap((b + 1)), nb, dem, cons(
            xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                xa_air_sbf_rw_insts(insts, 0, xa_air_v_ninsts(insts), b, dem, None),
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            ),
            acc
        ))

# Check every freeze site of AIR-H function `fn` (see the section header): a site that fails calls the copying
# `rt_b_strbuf_to_str` instead. A function without a site is returned unchanged after one scan.
def xa_air_sbf_fn(fn):
    blocks = xa_air_fn_blocks(fn)
    nb = (al_len(blocks) if vecp(blocks) else 0)
    if (not al_truthy(xa_air_sbf_any_p(blocks, 0, nb, 0))):
        return fn
    else:
        blkidx = xa_air_fn_blkidx(fn)
        sc = xa_air_sbf_scan(blocks, 0, nb, blkidx, [{}, {}, {}])
        succ = xa_air_sbf_succ(blocks, 0, nb, blkidx, xa_air_sbf_handlers(blocks, 0, nb, None), {})
        dem = xa_air_sbf_demote(blocks, 0, nb, 0, sc, succ, {})
        if al_num_eq(al_len(dem), 0):
            return fn
        else:
            return xa_air_opt_rebuild_fn(fn, xa_air_list_to_vec(xa_air_sbf_rw_blocks(blocks, 0, nb, dem, None)))

# Occurrences of the names of want among the edge arguments args of block b into block tgt (from position k),
# prepended to acc as `(name b (tgt . position))`.
def xa_air_pwf_memo_occ_args(args, b: int, tgt, k: int, want, acc):
    if (args is None):
        return acc
    elif (pairp(head(args)) and al_eq(head(head(args)), sym("var")) and (nth(1, head(args)) in want)):
        return xa_air_pwf_memo_occ_args(tail(args), b, tgt, al_wrap((k + 1)), want, cons([nth(1, head(args)), b, cons(tgt, k)], acc))
    else:
        return xa_air_pwf_memo_occ_args(tail(args), b, tgt, al_wrap((k + 1)), want, acc)

# Occurrences of the names of want among operands ops of block b, prepended to acc as `(name b where)`: where is
# the instruction index, `(target . position)` for an edge argument, -1 for another terminator operand and -2 for a
# parameter fact.
def xa_air_pwf_memo_occ_ops(ops, b: int, where, want, acc):
    if (ops is None):
        return acc
    else:
        op = head(ops)
        if (not pairp(op)):
            return xa_air_pwf_memo_occ_ops(tail(ops), b, where, want, acc)
        elif al_eq(head(op), sym("var")):
            return xa_air_pwf_memo_occ_ops(tail(ops), b, where, want, (cons([nth(1, op), b, where], acc) if (nth(1, op) in want) else acc))
        elif al_eq(head(op), sym("blk-ref")):
            return xa_air_pwf_memo_occ_ops(tail(ops), b, where, want, xa_air_pwf_memo_occ_args(nth(2, op), b, nth(1, op), 0, want, acc))
        elif al_eq(head(op), sym("sw-arm")):
            return xa_air_pwf_memo_occ_ops(cons(nth(2, op), tail(ops)), b, where, want, acc)
        else:
            return xa_air_pwf_memo_occ_ops(tail(ops), b, where, want, acc)

# xa-air-pwf-memo-occ-ops over the operands and `len-of` facts of insts[i..n) of block b.
def xa_air_pwf_memo_occ_insts(insts: list[Any], i: int, n: int, b: int, want, acc):
    if (i >= n):
        return acc
    else:
        ins = al_vec_ref(insts, i)
        return xa_air_pwf_memo_occ_insts(insts, al_wrap((i + 1)), n, b, want, xa_air_pwf_memo_occ_ops(xa_air_opt_licm_sink_fact_ops(xa_air_inst_facts(ins), xa_air_inst_args(ins)), b, i, want, acc))

# Every occurrence (xa-air-pwf-memo-occ-ops) of the names of want in blocks[b..nb), as a name -> list map.
def xa_air_pwf_memo_occ(blocks: list[Any], b: int, nb: int, want, acc):
    if (b >= nb):
        return xa_air_pwf_memo_group(acc, {})
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        term = xa_air_blk_term(blk)
        a1 = xa_air_pwf_memo_occ_ops(xa_air_opt_licm_sink_pfact_ops(xa_air_blk_params(blk), None), b, -2, want, acc)
        a2 = xa_air_pwf_memo_occ_insts(insts, 0, al_len(insts), b, want, a1)
        return xa_air_pwf_memo_occ(blocks, al_wrap((b + 1)), nb, want, (a2 if (term is None) else xa_air_pwf_memo_occ_ops(xa_air_term_args(term), b, -1, want, a2)))

# Groups occurrence records by name.
def xa_air_pwf_memo_group(os, acc):
    if (os is None):
        return acc
    else:
        return xa_air_pwf_memo_group(tail(os), map_put(acc, head(head(os)), cons(head(os), acc.get(head(head(os))))))

# Position of the parameter named v in the parameter list ps (from k), or -1.
def xa_air_pwf_memo_ppos(ps, v, k: int) -> int:
    if (ps is None):
        return -1
    elif al_equal(xa_air_v_param_name(head(ps)), v):
        return k
    else:
        return xa_air_pwf_memo_ppos(tail(ps), v, al_wrap((k + 1)))

# True when instruction ins is `(l.val.bits m)`, with m its only operand.
def xa_air_pwf_memo_bits_of_p(ins, m):
    args = xa_air_inst_args(ins)
    return (
        (
            (xa_air_opt_licm_sink_var_is_p(head(args), m) if (tail(args) is None) else None)
            if pairp(args)
            else None
        )
        if al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "l.val.bits")
        else None
    )

# Classifies the occurrences os of memo parameter m (position k of the block named hn): `(x w keeps)` with x the block
# of its single nil test `(= (W i64) (l.val.bits m))` (w = its index) and keeps the occurrences outside the test and
# the self edges (into hn at k); nil when m has a second test or a parameter-fact read.
def xa_air_pwf_memo_classify(os, m, hn, k: int, blocks: list[Any], st):
    if (os is None):
        return st
    else:
        o = head(os)
        where = nth(2, o)
        if (pairp(where) and al_equal(head(where), hn) and al_num_eq(tail(where), k)):
            return xa_air_pwf_memo_classify(tail(os), m, hn, k, blocks, st)
        elif (numberp(where) and
            (where >= 0) and
            (nth(0, st) < 0) and
            al_truthy(xa_air_pwf_memo_bits_of_p(al_vec_ref(xa_air_blk_insts(al_vec_ref(blocks, nth(1, o))), where), m))):
            return xa_air_pwf_memo_classify(tail(os), m, hn, k, blocks, [nth(1, o), where, nth(2, st)])
        elif (numberp(where) and al_num_eq(where, -2)):
            return None
        else:
            return xa_air_pwf_memo_classify(tail(os), m, hn, k, blocks, [nth(0, st), nth(1, st), cons(o, nth(2, st))])

# Raw parameter position of the pure memo parameter at position k of header block h (see the section header), or -1.
# The memo m is pure when it has no parameter fact (nil must fit it), it is read only by one nil test (see
# xa-air-pwf-memo-test-pos) and by the not-nil arm of that test, and every edge passing it back into h passes the raw
# parameter unchanged too (xa-air-pwf-memo-pairs-ok-p).
def xa_air_pwf_memo_raw_pos(h: int, k: int, blocks: list[Any], blkidx, unsafe) -> int:
    hb = al_vec_ref(blocks, h)
    ps = xa_air_blk_params(hb)
    m = (
        xa_air_v_param_name(nth(k, ps))
        if ((k < xa_list_len(ps)) and (xa_air_v_param_facts(nth(k, ps)) is None))
        else None
    )
    cl = (
        None
        if (m is None)
        else xa_air_pwf_memo_classify((xa_air_pwf_memo_occ(blocks, 0, al_len(blocks), map_put({}, m, True), None)).get(m), m, xa_air_blk_name(hb), k, blocks, [-1, -1, None])
    )
    pr = (
        -1
        if ((cl is None) or (nth(0, cl) < 0) or (nth(2, cl) is None) or pairp(tail(nth(2, cl))))
        else xa_air_pwf_memo_test_pos(nth(0, cl), nth(1, cl), head(nth(2, cl)), m, ps, blocks, blkidx, unsafe)
    )
    if ((pr >= 0) and
        al_truthy(xa_air_pwf_memo_pairs_ok_p(blocks, 0, al_len(blocks), xa_air_blk_name(hb), k, pr, m, xa_air_v_param_name(nth(pr, ps))))):
        return pr
    else:
        return -1

# True when every edge into the block named hn that passes the memo m at position k also passes the raw parameter
# rn at position pr, checked over the terminators of blocks[b..nb): the memo then always boxes the current raw value,
# or is nil.
def xa_air_pwf_memo_pairs_ok_p(blocks: list[Any], b: int, nb: int, hn, k: int, pr: int, m, rn):
    if (b >= nb):
        return True
    elif al_truthy((
        lambda term:
            (
                al_bool((not (term is None))) and
                al_bool((not al_truthy(xa_air_pwf_memo_pairs_ops_p(xa_air_term_args(term), hn, k, pr, m, rn))))
            )
    )(xa_air_blk_term(al_vec_ref(blocks, b)))):
        return None
    else:
        return xa_air_pwf_memo_pairs_ok_p(blocks, al_wrap((b + 1)), nb, hn, k, pr, m, rn)

# xa-air-pwf-memo-pairs-ok-p over the terminator operands ops (`blk-ref` targets, alone or in a `sw-arm`).
def xa_air_pwf_memo_pairs_ops_p(ops, hn, k: int, pr: int, m, rn):
    if (ops is None):
        return True
    else:
        op = head(ops)
        br = (op if al_eq(xa_air_v_op_tag(op), sym("blk-ref")) else (nth(2, op) if (al_eq(xa_air_v_op_tag(op), sym("sw-arm")) and
            al_eq(xa_air_v_op_tag(nth(2, op)), sym("blk-ref"))) else None))
        args = (nth(2, br) if ((not (br is None)) and al_equal(nth(1, br), hn)) else None)
        return (
            xa_air_pwf_memo_pairs_ops_p(tail(ops), hn, k, pr, m, rn)
            if al_truthy((
                True
                if (args is None)
                else (
                    True
                    if (not al_truthy(xa_air_opt_licm_sink_var_is_p(nth(k, args), m)))
                    else xa_air_opt_licm_sink_var_is_p(nth(pr, args), rn)
                )
            ))
            else None
        )

# Raw parameter position for the nil test at index w of block x and the single other read kp of the memo m: the test
# is `(= (W i64) (l.val.bits m))`, `(= (C b1) (l.eq W (i 7)))` and the terminator `br C T F` of x (W and C read
# nowhere else), x lies off every cycle (it runs at most once per call), and the arms qualify
# (xa-air-pwf-memo-arms); else -1.
def xa_air_pwf_memo_test_pos(x: int, w: int, kp, m, ps, blocks: list[Any], blkidx, unsafe) -> int:
    xb = al_vec_ref(blocks, x)
    insts = xa_air_blk_insts(xb)
    wn = xa_air_v_dst_name(xa_air_opt_licm_sink_dst(al_vec_ref(insts, w)))
    term = xa_air_blk_term(xb)
    targs = (None if (term is None) else xa_air_term_args(term))
    cn = (
        nth(1, head(targs))
        if ((not (wn is None)) and
            al_num_eq(xa_list_len(targs), 3) and
            al_eq(xa_air_v_op_tag(head(targs)), sym("var")))
        else None
    )
    ow = (
        None
        if (cn is None)
        else xa_air_pwf_memo_occ(blocks, 0, al_len(blocks), map_put(map_put({}, wn, True), cn, True), None)
    )
    if ((cn is None) or (not al_equal(str(xa_air_term_op(term)), "br"))):
        return -1
    elif (not al_truthy(xa_air_pwf_memo_eq7_p(ow.get(wn), wn, cn, insts, x))):
        return -1
    elif (not (al_num_eq(xa_list_len(ow.get(cn)), 1) and al_equal(nth(2, head(ow.get(cn))), -1))):
        return -1
    elif al_truthy(xa_air_opt_licm_sink_cyc_p(xa_air_opt_blk_succs_opt(xb, blkidx, None), x, -1, {}, blocks, blkidx)):
        return -1
    else:
        return xa_air_pwf_memo_arms(nth(1, targs), nth(2, targs), kp, m, ps, x, blocks, blkidx, unsafe)

# True when the only read of wn (occurrences os) is `(= (C b1) (l.eq wn (i 7)))` in block x, C named cn.
def xa_air_pwf_memo_eq7_p(os, wn, cn, insts: list[Any], x: int):
    o = (head(os) if al_num_eq(xa_list_len(os), 1) else None)
    i = (nth(2, o) if ((not (o is None)) and al_num_eq(nth(1, o), x) and numberp(nth(2, o))) else -1)
    ins = (al_vec_ref(insts, i) if (i >= 0) else None)
    ds = (None if (ins is None) else xa_air_opt_licm_sink_dst(ins))
    args = (None if (ds is None) else xa_air_inst_args(ins))
    return (
        (
            (
                (
                    (
                        xa_air_opt_licm_sink_imm_is_p(nth(1, args), 7)
                        if al_truthy(xa_air_opt_licm_sink_var_is_p(head(args), wn))
                        else None
                    )
                    if al_num_eq(xa_list_len(args), 2)
                    else None
                )
                if al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "l.eq")
                else None
            )
            if al_equal(xa_air_v_dst_name(ds), cn)
            else None
        )
        if (not (ds is None))
        else None
    )

# Raw parameter position for the arms of the nil test in block x: the nil arm tr (a `blk-ref` without arguments)
# holds exactly the box triple of a raw `f64` parameter of the header (ps; its position is the result), runs its
# allocation where no raw pointer bits are live (it is not in the set unsafe) and joins the not-nil arm fr like m's
# other read kp does (xa-air-pwf-memo-join-p); else -1.
def xa_air_pwf_memo_arms(tr, fr, kp, m, ps, x: int, blocks: list[Any], blkidx, unsafe) -> int:
    t0 = (
        blkidx.get(nth(1, tr))
        if (al_eq(xa_air_v_op_tag(tr), sym("blk-ref")) and (nth(2, tr) is None))
        else None
    )
    ti = (None if ((t0 is None) or (t0 in unsafe)) else t0)
    fi = (blkidx.get(nth(1, fr)) if al_eq(xa_air_v_op_tag(fr), sym("blk-ref")) else None)
    tb = (None if (ti is None) else al_vec_ref(blocks, ti))
    tis = (None if (tb is None) else xa_air_blk_insts(tb))
    bx = (
        xa_air_opt_licm_sink_box_at(tis, 0, 3)
        if ((not (tis is None)) and al_num_eq(al_len(tis), 3))
        else None
    )
    xv = (None if (bx is None) else nth(3, xa_air_inst_args(tis[1])))
    pr = (xa_air_pwf_memo_ppos(ps, nth(1, xv), 0) if al_eq(xa_air_v_op_tag(xv), sym("var")) else -1)
    if ((pr >= 0) and
        (not (fi is None)) and
        al_equal(str(xa_air_v_param_type(nth(pr, ps))), "f64") and
        al_truthy(xa_air_pwf_memo_join_p(xa_air_blk_term(tb), head(bx), fr, fi, kp, m, x, blocks))):
        return pr
    else:
        return -1

# True when the nil arm's terminator tterm joins the not-nil arm fr (block fi) as m's other read kp does: either kp
# is m passed at position q of x's edge into fr and tterm jumps to fr with the same arguments but the box r at q, or
# kp is `ret m`, the whole of fr (entered from x without arguments), and tterm returns r.
def xa_air_pwf_memo_join_p(tterm, r, fr, fi: int, kp, m, x: int, blocks: list[Any]):
    where = nth(2, kp)
    top = ("" if (tterm is None) else str(xa_air_term_op(tterm)))
    targs = (None if (tterm is None) else xa_air_term_args(tterm))
    fb = al_vec_ref(blocks, fi)
    fterm = xa_air_blk_term(fb)
    fargs = (None if (fterm is None) else xa_air_term_args(fterm))
    if (pairp(where) and
        al_num_eq(nth(1, kp), x) and
        al_equal(head(where), nth(1, fr)) and
        al_equal(top, "jump") and
        al_num_eq(xa_list_len(targs), 1) and
        al_eq(xa_air_v_op_tag(head(targs)), sym("blk-ref")) and
        al_equal(nth(1, head(targs)), nth(1, fr))):
        return xa_air_pwf_memo_same_args(nth(2, fr), nth(2, head(targs)), tail(where), 0, m, r)
    elif (al_equal(where, -1) and
        al_num_eq(nth(1, kp), fi) and
        (nth(2, fr) is None) and
        al_equal(top, "ret") and
        al_num_eq(xa_list_len(targs), 1) and
        al_truthy(xa_air_opt_licm_sink_var_is_p(head(targs), r))):
        return (
            (
                (xa_air_opt_licm_sink_var_is_p(head(fargs), m) if al_num_eq(xa_list_len(fargs), 1) else None)
                if al_equal(str(xa_air_term_op(fterm)), "ret")
                else None
            )
            if al_num_eq(al_len(xa_air_blk_insts(fb)), 0)
            else None
        )
    else:
        return None

# True when the edge argument lists xs (of the test block) and ys (of the nil arm) agree everywhere but at position
# q (counting from k), where xs passes m and ys passes r.
def xa_air_pwf_memo_same_args(xs, ys, q: int, k: int, m, r):
    if ((xs is None) and (ys is None)):
        return True
    elif ((xs is None) or (ys is None)):
        return None
    elif al_num_eq(k, q):
        return (
            (
                xa_air_pwf_memo_same_args(tail(xs), tail(ys), q, al_wrap((k + 1)), m, r)
                if al_truthy(xa_air_opt_licm_sink_var_is_p(head(ys), r))
                else None
            )
            if al_truthy(xa_air_opt_licm_sink_var_is_p(head(xs), m))
            else None
        )
    else:
        return (
            xa_air_pwf_memo_same_args(tail(xs), tail(ys), q, al_wrap((k + 1)), m, r)
            if al_equal(head(xs), head(ys))
            else None
        )

# True when every occurrence among os that lies in block b or s is an edge argument into block hn at position k.
def xa_air_pwf_memo_only_p(os, b: int, s: int, hn, k: int):
    if (os is None):
        return True
    elif ((not al_num_eq(nth(1, head(os)), b)) and (not al_num_eq(nth(1, head(os)), s))):
        return xa_air_pwf_memo_only_p(tail(os), b, s, hn, k)
    elif al_truthy((
        lambda w:
            (pairp(w) and (al_equal(head(w), hn) and al_bool(al_num_eq(tail(w), k))))
    )(nth(2, head(os)))):
        return xa_air_pwf_memo_only_p(tail(os), b, s, hn, k)
    else:
        return None

# Set of the blocks of the occurrence records os.
def xa_air_pwf_memo_blks(os, acc):
    if (os is None):
        return acc
    else:
        return xa_air_pwf_memo_blks(tail(os), map_put(acc, nth(1, head(os)), True))

# True when a walk over successors from the blocks wl reaches a block of the set us without entering block b: the box
# defined in b (read in us) is then still live where the walk starts (the header), so a nil memo there could give
# one value two boxes. A path through b meets a fresh definition of the box instead.
def xa_air_pwf_memo_live_p(wl, b: int, us, seen, blocks: list[Any], blkidx):
    if (wl is None):
        return None
    elif (al_num_eq(head(wl), b) or (head(wl) in seen)):
        return xa_air_pwf_memo_live_p(tail(wl), b, us, seen, blocks, blkidx)
    elif (head(wl) in us):
        return True
    else:
        return xa_air_pwf_memo_live_p(xa_rev_prepend(xa_air_opt_blk_succs_opt(al_vec_ref(blocks, head(wl)), blkidx, None), tail(wl)), b, us, map_put(seen, head(wl), True), blocks, blkidx)

# True when block b is the only predecessor in the list ps.
def xa_air_pwf_memo_sole_pred_p(ps, b: int):
    if (ps is None):
        return True
    elif al_num_eq(head(ps), b):
        return xa_air_pwf_memo_sole_pred_p(tail(ps), b)
    else:
        return None

# Memo-nil edges of box candidate c among its occurrences os (all occurrences: oc): `(s hn k r xr pr)` for each edge
# argument r of block s at position k into block hn whose parameter there is a pure memo pairing the raw position pr
# (cache mc: "h:k" -> pr), when s is r's block or its single successor, r has no other read in either, and r is dead
# at hn (xa-air-pwf-memo-live-p). Prepended to acc; returns `(acc . mc)`.
def xa_air_pwf_memo_cand(c, os, oc, blocks: list[Any], blkidx, preds, mc, unsafe, acc):
    if (os is None):
        return cons(acc, mc)
    else:
        where = nth(2, head(os))
        s = nth(1, head(os))
        h = (blkidx.get(head(where)) if pairp(where) else None)
        key = ("" if (h is None) else (number_to_string(h) + (":" + number_to_string(tail(where)))))
        pr = (-1 if (h is None) else (mc.get(key) if (key in mc) else xa_air_pwf_memo_raw_pos(h, tail(where), blocks, blkidx, unsafe)))
        xop = nth(
            3,
            xa_air_inst_args(al_vec_ref(xa_air_blk_insts(al_vec_ref(blocks, nth(2, c))), al_wrap((nth(3, c) + 1))))
        )
        xr = (nth(1, xop) if al_eq(xa_air_v_op_tag(xop), sym("var")) else None)
        ok = (
            (
                (
                    (
                        al_bool((not al_truthy(xa_air_pwf_memo_live_p([h], nth(2, c), xa_air_pwf_memo_blks(oc.get(nth(0, c)), {}), {}, blocks, blkidx))))
                        if al_truthy(xa_air_pwf_memo_only_p(oc.get(nth(0, c)), nth(2, c), s, head(where), tail(where)))
                        else None
                    )
                    if al_truthy((
                        True
                        if al_num_eq(s, nth(2, c))
                        else (xa_air_pwf_memo_sole_pred_p(preds.get(s), nth(2, c)) if pairp(preds.get(s)) else None)
                    ))
                    else None
                )
                if (not (xr is None))
                else None
            )
            if (pr >= 0)
            else None
        )
        return xa_air_pwf_memo_cand(c, tail(os), oc, blocks, blkidx, preds, (mc if (h is None) else map_put(mc, key, pr)), unsafe, (cons([s, head(where), tail(where), nth(0, c), xr, pr], acc) if al_truthy(ok) else acc))

# Memo-nil plan over the candidates: block -> list of its edges `(s hn k r xr pr)` (xa-air-pwf-memo-cand).
def xa_air_pwf_memo_plan(cands, oc, blocks: list[Any], blkidx, preds, mc, unsafe, acc):
    if (cands is None):
        return acc
    else:
        r = xa_air_pwf_memo_cand(head(cands), oc.get(nth(0, head(cands))), oc, blocks, blkidx, preds, mc, unsafe, None)
        return xa_air_pwf_memo_plan(tail(cands), oc, blocks, blkidx, preds, tail(r), unsafe, xa_air_pwf_memo_group(head(r), acc))

# args with position k replaced by v (from position i).
def xa_air_pwf_memo_set_nth(args, k: int, v, i: int, acc):
    if (args is None):
        return reverse(acc)
    elif al_num_eq(i, k):
        return xa_air_pwf_memo_set_nth(tail(args), k, v, al_wrap((i + 1)), cons(v, acc))
    else:
        return xa_air_pwf_memo_set_nth(tail(args), k, v, al_wrap((i + 1)), cons(head(args), acc))

# Edge arguments args into block hn with each memo-nil edge of es that matches (its box at k, its raw value at pr)
# passing the nil constant nv at k.
def xa_air_pwf_memo_rw_args(hn, args, es, nv):
    if (es is None):
        return args
    elif al_truthy((
        lambda e:
            (
                (
                    xa_air_opt_licm_sink_var_is_p(nth(nth(5, e), args), nth(4, e))
                    if al_truthy(xa_air_opt_licm_sink_var_is_p(nth(nth(2, e), args), nth(3, e)))
                    else None
                )
                if al_equal(nth(1, e), hn)
                else None
            )
    )(head(es))):
        return xa_air_pwf_memo_rw_args(hn, xa_air_pwf_memo_set_nth(args, nth(2, head(es)), [sym("var"), nv], 0, None), tail(es), nv)
    else:
        return xa_air_pwf_memo_rw_args(hn, args, tail(es), nv)

# Terminator operand op with the memo-nil edges es applied: a `blk-ref` (alone or as a `sw-arm` target) gets its
# arguments rewritten (xa-air-pwf-memo-rw-args); any other operand is returned as is.
def xa_air_pwf_memo_rw_op(op, es, nv):
    if al_eq(xa_air_v_op_tag(op), sym("blk-ref")):
        return [sym("blk-ref"), nth(1, op), xa_air_pwf_memo_rw_args(nth(1, op), nth(2, op), es, nv)]
    elif (al_eq(xa_air_v_op_tag(op), sym("sw-arm")) and
        al_eq(xa_air_v_op_tag(nth(2, op)), sym("blk-ref"))):
        br = nth(2, op)
        return [
            sym("sw-arm"),
            nth(1, op),
            [sym("blk-ref"), nth(1, br), xa_air_pwf_memo_rw_args(nth(1, br), nth(2, br), es, nv)]
        ]
    else:
        return op

# Terminator operands ops with the memo-nil edges es applied (xa-air-pwf-memo-rw-op).
def xa_air_pwf_memo_rw_ops(ops, es, nv, acc):
    if (ops is None):
        return reverse(acc)
    else:
        return xa_air_pwf_memo_rw_ops(tail(ops), es, nv, cons(xa_air_pwf_memo_rw_op(head(ops), es, nv), acc))

# Applies the memo-nil plan to blocks[b..nb): each planned block ends with a fresh `(h.const nil)` that its edges pass
# (names from id, kept clear of valtbl). Returns the new block vector.
def xa_air_pwf_memo_apply(blocks: list[Any], b: int, nb: int, plan, valtbl, id: int, acc):
    if (b >= nb):
        return xa_air_list_to_vec(reverse(acc))
    else:
        blk = al_vec_ref(blocks, b)
        es = plan.get(b)
        if (es is None):
            return xa_air_pwf_memo_apply(blocks, al_wrap((b + 1)), nb, plan, valtbl, id, cons(blk, acc))
        else:
            fr = xa_air_opt_fresh_var("kn_", id, valtbl)
            insts = xa_air_blk_insts(blk)
            term = xa_air_blk_term(blk)
            nc = xa_air_mk_inst([[head(fr), "val"]], "h.const", [[sym("imm-nil")]], [["tag", 7]], None, None)
            ninsts = xa_air_list_to_vec(xa_append_fast(xa_air_opt_licm_vec_to_list(insts, al_wrap((al_len(insts) - 1)), None), [nc]))
            nterm = xa_air_mk_term(
                xa_air_term_op(term),
                xa_air_pwf_memo_rw_ops(xa_air_term_args(term), es, head(fr), None),
                xa_air_term_src(term),
                xa_air_term_attrs(term)
            )
            return xa_air_pwf_memo_apply(blocks, al_wrap((b + 1)), nb, plan, valtbl, tail(fr), cons(
                xa_air_mk_blk(
                    xa_air_blk_id(blk),
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    ninsts,
                    nterm,
                    xa_air_blk_attrs(blk)
                ),
                acc
            ))

# Blocks with the memo-nil edges of the candidates applied (see the section header), or blocks itself; no re-boxing
# site may sit in a block of the set unsafe (xa-air-pwf-gc-unsafe).
def xa_air_pwf_memo_run(blocks: list[Any], nb: int, cands, blkidx, valtbl, unsafe):
    oc = xa_air_pwf_memo_occ(blocks, 0, nb, xa_air_sroa_defs_dsts(cands, {}), None)
    plan = xa_air_pwf_memo_plan(cands, oc, blocks, blkidx, nth(0, xa_air_opt_blks_pri(blocks, blkidx)), {}, unsafe, {})
    if al_num_eq(al_len(plan), 0):
        return blocks
    else:
        return xa_air_pwf_memo_apply(blocks, 0, nb, plan, valtbl, 0, None)

# True when a value of type ty is raw bits that a moving GC does not update: anything but `val` (rooted), `b1` and
# `ptr` (which never crosses a block, rule P1).
def xa_air_pwf_gc_raw_ty_p(ty):
    s = str(ty)
    return al_bool((not (al_equal(s, "val") or al_equal(s, "b1") or al_equal(s, "ptr"))))

# True when an operand is an immediate within the low 3 tag bits (0..7).
def xa_air_pwf_gc_low_imm_p(op):
    return (
        al_eq(xa_air_v_op_tag(op), sym("imm-i")) and
        (
            numberp(xa_air_v_op_arg1(op)) and
            (al_bool((xa_air_v_op_arg1(op) >= 0)) and al_bool((xa_air_v_op_arg1(op) <= 7)))
        )
    )

# True when instruction ins (opcode opstr) yields pointer bits: `l.val.bits` of a `val` not proven a non-pointer (by
# its facts in valtbl or a definition in the set np), `l.ptr.to.i64`, the heap pointer or limit, or any other non-load
# instruction with a tainted operand (set tm), except `(l.and w m)` with 0 <= m <= 7: an object moves to another
# 8-aligned address, so its tag bits stay.
def xa_air_pwf_gc_taints_p(ins, opstr, tm, np, valtbl):
    args = xa_air_inst_args(ins)
    if al_equal(opstr, "l.val.bits"):
        a = (head(args) if pairp(args) else None)
        return (
            al_eq(xa_air_v_op_tag(a), sym("var")) and
            (
                al_bool((not (xa_air_v_op_arg1(a) in np))) and
                al_bool((not al_truthy(xa_air_opt_licm_nonptr_facts_p(xa_air_opt_licm_facts_of(xa_air_v_op_arg1(a), valtbl)))))
            )
        )
    elif (al_equal(opstr, "l.ptr.to.i64") or al_equal(opstr, "l.hp.get") or al_equal(opstr, "l.hl.get")):
        return True
    elif (al_truthy(string_eq_at(opstr, 0, "l.load")) or al_equal(opstr, "l.tc.load")):
        return None
    elif (al_equal(opstr, "l.and") and
        pairp(args) and
        pairp(tail(args)) and
        (al_truthy(xa_air_pwf_gc_low_imm_p(head(args))) or
            al_truthy(xa_air_pwf_gc_low_imm_p(nth(1, args))))):
        return None
    else:
        return xa_air_l_r1w_any_tainted_p(args, tm)

# tm with every raw-typed destination of ds added.
def xa_air_pwf_gc_taint_dsts(ds, tm):
    if (ds is None):
        return tm
    elif al_truthy(xa_air_pwf_gc_raw_ty_p(xa_air_v_param_type(head(ds)))):
        return xa_air_pwf_gc_taint_dsts(tail(ds), map_put(tm, xa_air_v_dst_name(head(ds)), True))
    else:
        return xa_air_pwf_gc_taint_dsts(tail(ds), tm)

# Taint of the instructions insts[i..n) (see xa-air-pwf-gc-taints-p), added to tm.
def xa_air_pwf_gc_taint_insts(insts: list[Any], i: int, n: int, tm, np, valtbl):
    if (i >= n):
        return tm
    else:
        ins = al_vec_ref(insts, i)
        ds = xa_air_inst_dsts(ins)
        return xa_air_pwf_gc_taint_insts(insts, al_wrap((i + 1)), n, (
            xa_air_pwf_gc_taint_dsts(ds, tm)
            if (pairp(ds) and
                al_truthy(xa_air_pwf_gc_taints_p(ins, xa_air_opt_licm_opstr(xa_air_inst_op(ins)), tm, np, valtbl)))
            else tm
        ), np, valtbl)

# tm with each raw-typed parameter of ps added whose edge argument (args, in order) is tainted.
def xa_air_pwf_gc_taint_params(ps, args, tm):
    if ((ps is None) or (args is None)):
        return tm
    elif (al_truthy(xa_air_pwf_gc_raw_ty_p(xa_air_v_param_type(head(ps)))) and
        al_truthy(xa_air_l_r1w_tainted_op_p(head(args), tm))):
        return xa_air_pwf_gc_taint_params(tail(ps), tail(args), map_put(tm, xa_air_v_param_name(head(ps)), True))
    else:
        return xa_air_pwf_gc_taint_params(tail(ps), tail(args), tm)

# Taint of the block parameters fed by the edges among terminator operands ops (`blk-ref` and `sw-arm` targets).
def xa_air_pwf_gc_taint_edges(ops, tm, blocks: list[Any], blkidx):
    if (ops is None):
        return tm
    else:
        op = head(ops)
        if al_eq(xa_air_v_op_tag(op), sym("blk-ref")):
            bi = blkidx.get(nth(1, op))
            return xa_air_pwf_gc_taint_edges(tail(ops), (
                tm
                if (bi is None)
                else xa_air_pwf_gc_taint_params(xa_air_blk_params(al_vec_ref(blocks, bi)), nth(2, op), tm)
            ), blocks, blkidx)
        elif al_eq(xa_air_v_op_tag(op), sym("sw-arm")):
            return xa_air_pwf_gc_taint_edges(cons(nth(2, op), tail(ops)), tm, blocks, blkidx)
        else:
            return xa_air_pwf_gc_taint_edges(tail(ops), tm, blocks, blkidx)

# Set of the `val`s that non-pointer instructions (xa-air-opt-licm-nonptr-def-p) define in insts[i..n), added to acc.
def xa_air_pwf_gc_np_insts(insts: list[Any], i: int, n: int, acc):
    if (i >= n):
        return acc
    else:
        ins = al_vec_ref(insts, i)
        ds = xa_air_opt_licm_sink_dst(ins)
        return xa_air_pwf_gc_np_insts(insts, al_wrap((i + 1)), n, (
            map_put(acc, xa_air_v_dst_name(ds), True)
            if ((not (ds is None)) and
                al_truthy(xa_air_opt_licm_nonptr_def_p(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), xa_air_inst_args(ins))))
            else acc
        ))

# xa-air-pwf-gc-np-insts over blocks[b..nb).
def xa_air_pwf_gc_np_blks(blocks: list[Any], b: int, nb: int, acc):
    if (b >= nb):
        return acc
    else:
        insts = xa_air_blk_insts(al_vec_ref(blocks, b))
        return xa_air_pwf_gc_np_blks(blocks, al_wrap((b + 1)), nb, xa_air_pwf_gc_np_insts(insts, 0, al_len(insts), acc))

# One taint round over blocks[b..nb): instructions in order, then the edges into block parameters.
def xa_air_pwf_gc_taint_blks(blocks: list[Any], b: int, nb: int, tm, np, valtbl, blkidx):
    if (b >= nb):
        return tm
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        tm1 = xa_air_pwf_gc_taint_insts(insts, 0, al_len(insts), tm, np, valtbl)
        term = xa_air_blk_term(blk)
        return xa_air_pwf_gc_taint_blks(blocks, al_wrap((b + 1)), nb, (
            tm1
            if (term is None)
            else xa_air_pwf_gc_taint_edges(xa_air_term_args(term), tm1, blocks, blkidx)
        ), np, valtbl, blkidx)

# Taint set of a function: the raw values that may hold moving-GC pointer bits, a fixpoint of
# xa-air-pwf-gc-taint-blks (the set only grows); np is xa-air-pwf-gc-np-blks of the whole function.
def xa_air_pwf_gc_taint(blocks: list[Any], nb: int, np, valtbl, blkidx, tm):
    tm1 = xa_air_pwf_gc_taint_blks(blocks, 0, nb, tm, np, valtbl, blkidx)
    if al_num_eq(al_len(tm1), al_len(tm)):
        return tm1
    else:
        return xa_air_pwf_gc_taint(blocks, nb, np, valtbl, blkidx, tm1)

# Tainted operands among ops (edge arguments included) that the set def does not hold, added to the set acc.
def xa_air_pwf_gc_exposed_ops(ops, tm, def_, acc):
    if (ops is None):
        return acc
    else:
        op = head(ops)
        if (not pairp(op)):
            return xa_air_pwf_gc_exposed_ops(tail(ops), tm, def_, acc)
        elif al_eq(head(op), sym("var")):
            return xa_air_pwf_gc_exposed_ops(tail(ops), tm, def_, (map_put(acc, nth(1, op), True) if ((nth(1, op) in tm) and (not (nth(1, op) in def_))) else acc))
        elif al_eq(head(op), sym("blk-ref")):
            return xa_air_pwf_gc_exposed_ops(xa_rev_prepend(nth(2, op), tail(ops)), tm, def_, acc)
        elif al_eq(head(op), sym("sw-arm")):
            return xa_air_pwf_gc_exposed_ops(cons(nth(2, op), tail(ops)), tm, def_, acc)
        else:
            return xa_air_pwf_gc_exposed_ops(tail(ops), tm, def_, acc)

# Set of the destination names of ds added to acc.
def xa_air_pwf_gc_def_dsts(ds, acc):
    if (ds is None):
        return acc
    else:
        return xa_air_pwf_gc_def_dsts(tail(ds), map_put(acc, xa_air_v_dst_name(head(ds)), True))

# `(ub . db)` of a block from insts[i..n) and its terminator term: ub the tainted values it reads before any
# definition in the block (its parameters count as read), db the names its instructions define.
def xa_air_pwf_gc_ubdb(insts: list[Any], i: int, n: int, term, tm, ub, db):
    if (i >= n):
        return cons((ub if (term is None) else xa_air_pwf_gc_exposed_ops(xa_air_term_args(term), tm, db, ub)), db)
    else:
        ins = al_vec_ref(insts, i)
        return xa_air_pwf_gc_ubdb(insts, al_wrap((i + 1)), n, term, tm, xa_air_pwf_gc_exposed_ops(xa_air_inst_args(ins), tm, db, ub), xa_air_pwf_gc_def_dsts(xa_air_inst_dsts(ins), db))

# Union of the live-in sets lin of the blocks of the successor list ss, added to acc.
def xa_air_pwf_gc_out(ss, lin, acc):
    if (ss is None):
        return acc
    else:
        s = lin.get(head(ss))
        return xa_air_pwf_gc_out(tail(ss), lin, (acc if (s is None) else xa_air_opt_licm_optional_loop(map_keys(s), {}, acc)))

# Tainted values live at the top of block b, after its parameters: ub(b) and the values live out of b that b does
# not define (ubdm: block -> `(ub . db)`, lin: block -> live-in set).
def xa_air_pwf_gc_top(b: int, blocks: list[Any], blkidx, ubdm, lin):
    ud = ubdm.get(b)
    return xa_air_opt_licm_optional_loop(
        map_keys(xa_air_pwf_gc_out(xa_air_opt_blk_succs_opt(al_vec_ref(blocks, b), blkidx, None), lin, {})),
        tail(ud),
        head(ud)
    )

# One backward liveness round over the block list ord; returns `(lin . changed)`. A block's live-in set is its top
# set (xa-air-pwf-gc-top) without its own parameters; the sets only grow.
def xa_air_pwf_gc_live_round(ord, blocks: list[Any], blkidx, ubdm, lin, changed):
    if (ord is None):
        return cons(lin, changed)
    else:
        b = head(ord)
        top = xa_air_pwf_gc_top(b, blocks, blkidx, ubdm, lin)
        in_ = xa_air_opt_licm_optional_loop(
            map_keys(top),
            xa_be_leaf_nnz_pmap(xa_air_blk_params(al_vec_ref(blocks, b)), {}),
            {}
        )
        old = lin.get(b)
        if (al_len(in_) > (0 if (old is None) else al_len(old))):
            return xa_air_pwf_gc_live_round(tail(ord), blocks, blkidx, ubdm, map_put(lin, b, in_), True)
        else:
            return xa_air_pwf_gc_live_round(tail(ord), blocks, blkidx, ubdm, lin, changed)

# Fixpoint of xa-air-pwf-gc-live-round.
def xa_air_pwf_gc_live_fix(ord, blocks: list[Any], blkidx, ubdm, lin):
    r = xa_air_pwf_gc_live_round(ord, blocks, blkidx, ubdm, lin, None)
    if al_truthy(tail(r)):
        return xa_air_pwf_gc_live_fix(ord, blocks, blkidx, ubdm, head(r))
    else:
        return head(r)

# Block -> `(ub . db)` map (xa-air-pwf-gc-ubdb) of the blocks of the list ord.
def xa_air_pwf_gc_ubdm(ord, blocks: list[Any], tm, acc):
    if (ord is None):
        return acc
    else:
        blk = al_vec_ref(blocks, head(ord))
        insts = xa_air_blk_insts(blk)
        return xa_air_pwf_gc_ubdm(tail(ord), blocks, tm, map_put(acc, head(ord), xa_air_pwf_gc_ubdb(insts, 0, al_len(insts), xa_air_blk_term(blk), tm, {}, {})))

# Set of the blocks of ord whose top (xa-air-pwf-gc-top) holds a live tainted value, added to acc.
def xa_air_pwf_gc_unsafe_set(ord, blocks: list[Any], blkidx, ubdm, lin, acc):
    if (ord is None):
        return acc
    else:
        return xa_air_pwf_gc_unsafe_set(tail(ord), blocks, blkidx, ubdm, lin, (
            map_put(acc, head(ord), True)
            if (al_len(xa_air_pwf_gc_top(head(ord), blocks, blkidx, ubdm, lin)) > 0)
            else acc
        ))

# Blocks where a new allocation at the top would be a safepoint crossed by raw pointer bits (taint set tm): after a
# moving GC there, such a value would still hold the object's old address. rpo is the reachable block order.
def xa_air_pwf_gc_unsafe(rpo, blocks: list[Any], blkidx, tm):
    ord = reverse(rpo)
    ubdm = xa_air_pwf_gc_ubdm(ord, blocks, tm, {})
    return xa_air_pwf_gc_unsafe_set(ord, blocks, blkidx, ubdm, xa_air_pwf_gc_live_fix(ord, blocks, blkidx, ubdm, {}), {})

# Wrapping-safe signed 64-bit interval addition or subtraction of two known intervals `(lo . hi)`, else nil.
# Pre-checks all bounds against `[-2^63, 2^63-1]` before adding/subtracting and enforces `lo <= hi`.
def xa_air_opt_l_dp_srng_binop(sub_p, ra, rb):
    if ((ra is None) or
        (rb is None) or
        (head(ra) is None) or
        (tail(ra) is None) or
        (head(rb) is None) or
        (tail(rb) is None)):
        return None
    else:
        alo = head(ra)
        ahi = tail(ra)
        blo = head(rb)
        bhi = tail(rb)
        if (not (al_truthy(xa_air_opt_kb_word_p(alo)) and
            al_truthy(xa_air_opt_kb_word_p(ahi)) and
            (alo <= ahi) and
            al_truthy(xa_air_opt_kb_word_p(blo)) and
            al_truthy(xa_air_opt_kb_word_p(bhi)) and
            (blo <= bhi))):
            return None
        elif al_truthy(sub_p):
            if (((bhi <= 0) or (alo >= (-9223372036854775808 + bhi))) and
                ((blo >= 0) or (ahi <= (9223372036854775807 + blo)))):
                lo = (alo - bhi)
                hi = (ahi - blo)
                if ((lo <= hi) and (lo >= -9223372036854775808) and (hi <= 9223372036854775807)):
                    return cons(lo, hi)
                else:
                    return None
            else:
                return None
        elif (((blo >= 0) or (alo >= (-9223372036854775808 - blo))) and
            ((bhi <= 0) or (ahi <= (9223372036854775807 - bhi)))):
            lo = (alo + blo)
            hi = (ahi + bhi)
            if ((lo <= hi) and (lo >= -9223372036854775808) and (hi <= 9223372036854775807)):
                return cons(lo, hi)
            else:
                return None
        else:
            return None

# Binds `i64` block parameter names in `params` to their edge argument intervals evaluated under `srng0`.
def xa_air_opt_l_dp_bind_params(params, eargs, srng0, srng):
    if ((params is None) or (eargs is None)):
        return srng
    else:
        p = head(params)
        pn = xa_air_v_param_name(p)
        ty = str(xa_air_v_param_type(p))
        r = (xa_air_opt_l_dp_op_srng(head(eargs), srng0) if al_equal(ty, "i64") else None)
        s1 = ((map_del(srng, pn) if (pn in srng) else srng) if (r is None) else map_put(srng, pn, r))
        return xa_air_opt_l_dp_bind_params(tail(params), tail(eargs), srng0, s1)

# Computes the interval hull of two `(lo . hi)` intervals (nil = unbounded endpoint or top).
# local
def xa_air_opt_l_dp_rng_hull(r1, r2):
    if ((r1 is None) or (r2 is None)):
        return None
    else:
        l1 = head(r1)
        h1 = tail(r1)
        l2 = head(r2)
        h2 = tail(r2)
        lo = (None if ((l1 is None) or (l2 is None)) else (l1 if (l1 < l2) else l2))
        hi = (None if ((h1 is None) or (h2 is None)) else (h1 if (h1 > h2) else h2))
        if ((lo is None) and (hi is None)):
            return None
        else:
            return cons(lo, hi)

# Tail-recursive key walk joining two `srng` interval maps into their sound intersection hull.
# local
def xa_air_opt_l_dp_srng_join_loop(ks, s1, s2, acc):
    if (ks is None):
        return acc
    else:
        k = head(ks)
        h = (xa_air_opt_l_dp_rng_hull(s1.get(k), s2.get(k)) if (k in s2) else None)
        return xa_air_opt_l_dp_srng_join_loop(tail(ks), s1, s2, (acc if (h is None) else map_put(acc, k, h)))

# Sound interval-map join across two predecessor CFG edges.
# local
def xa_air_opt_l_dp_srng_join(s1, s2):
    if al_eq(s1, s2):
        return s1
    elif (al_num_eq(al_len(s1), 0) or al_num_eq(al_len(s2), 0)):
        return {}
    elif (al_len(s1) <= al_len(s2)):
        return xa_air_opt_l_dp_srng_join_loop(map_keys(s1), s1, s2, {})
    else:
        return xa_air_opt_l_dp_srng_join_loop(map_keys(s2), s2, s1, {})

# Collects all backedge predecessors of `tid` (predecessors other than `from-b`).
def xa_air_opt_l_dp_back_preds(ps, from_b, acc):
    if (ps is None):
        return acc
    elif al_num_eq(head(ps), from_b):
        return xa_air_opt_l_dp_back_preds(tail(ps), from_b, acc)
    else:
        return xa_air_opt_l_dp_back_preds(tail(ps), from_b, cons(head(ps), acc))

# True when `blk` has only `jump`/`br`/`ret`/`trap`/`unreachable` terminators and zero `h.case`/`h.catch.enter` ops.
# local
def xa_air_opt_l_dp_loop_blk_ok_p(blk):
    tm = xa_air_blk_term(blk)
    top = ("" if (tm is None) else str(xa_air_term_op(tm)))
    return (
        xa_air_opt_su_no_abn_insts_p(xa_air_blk_insts(blk), 0, al_len(xa_air_blk_insts(blk)))
        if (al_equal(top, "jump") or
            al_equal(top, "br") or
            al_equal(top, "ret") or
            al_equal(top, "trap") or
            al_equal(top, "unreachable"))
        else None
    )

# Backward BFS from backedge predecessors `wl` to collect a bounded natural loop body (<= 32 blocks) dominated by `tid`.
# local
def xa_air_opt_l_dp_collect_bfs(wl, tid, preds_m, idom, blocks, rpo_pos, body):
    if (wl is None):
        return body
    else:
        b = head(wl)
        if (b in body):
            return xa_air_opt_l_dp_collect_bfs(tail(wl), tid, preds_m, idom, blocks, rpo_pos, body)
        elif ((al_len(body) >= 32) or
            (xa_air_opt_rn_get(rpo_pos, b) is None) or
            (not al_truthy(xa_air_v_dom_p(tid, b, idom))) or
            (not al_truthy(xa_air_opt_l_dp_loop_blk_ok_p(al_vec_ref(blocks, b))))):
            return None
        else:
            ps = (None if al_num_eq(b, tid) else preds_m.get(b))
            return xa_air_opt_l_dp_collect_bfs(append(ps, tail(wl)), tid, preds_m, idom, blocks, rpo_pos, map_put(body, b, True))

# Inserts block id `b` into ascending `rpo-pos`-sorted list `xs`.
# local
def xa_air_opt_l_dp_ins_rpo(b, xs, rpo_pos, acc):
    if (xs is None):
        return reverse(cons(b, acc))
    else:
        rb = xa_air_opt_rn_get(rpo_pos, b)
        rx = xa_air_opt_rn_get(rpo_pos, head(xs))
        if ((not (rb is None)) and (not (rx is None)) and (rb < rx)):
            return xa_rev_prepend(acc, cons(b, xs))
        else:
            return xa_air_opt_l_dp_ins_rpo(b, tail(xs), rpo_pos, cons(head(xs), acc))

# Sorts block IDs `ks` in ascending RPO rank order.
# local
def xa_air_opt_l_dp_sort_rpo(ks, rpo_pos, acc):
    if (ks is None):
        return acc
    else:
        return xa_air_opt_l_dp_sort_rpo(tail(ks), rpo_pos, xa_air_opt_l_dp_ins_rpo(head(ks), acc, rpo_pos, None))

# Returns the sole `blk-ref` to `tname` in block `bid`'s `jump`/`br` terminator, or nil if absent or ambiguous.
# local
def xa_air_opt_l_dp_sole_bref(bid, tname, blocks):
    tm = xa_air_blk_term(al_vec_ref(blocks, bid))
    op = ("" if (tm is None) else str(xa_air_term_op(tm)))
    args = (None if (tm is None) else xa_air_term_args(tm))
    if (al_equal(op, "jump") and
        pairp(args) and
        al_eq(xa_air_v_op_tag(head(args)), sym("blk-ref")) and
        al_equal(xa_air_v_op_arg1(head(args)), tname)):
        return head(args)
    elif (al_equal(op, "br") and pairp(args) and pairp(tail(args)) and pairp(tail(tail(args)))):
        t1 = nth(1, args)
        f1 = nth(2, args)
        mt = (al_eq(xa_air_v_op_tag(t1), sym("blk-ref")) and al_equal(xa_air_v_op_arg1(t1), tname))
        mf = (al_eq(xa_air_v_op_tag(f1), sym("blk-ref")) and al_equal(xa_air_v_op_arg1(f1), tname))
        if (al_truthy(mt) and (not al_truthy(mf))):
            return t1
        elif (al_truthy(mf) and (not al_truthy(mt))):
            return f1
        else:
            return None
    else:
        return None

# Finds the defining `(op a b)` comparison for SSA name `cname` in `blk` (or fallback `cmp-m`), else nil.
# local
def xa_air_opt_l_dp_find_cmp_loop(insts: list[Any], i: int, cname):
    if (i < 0):
        return None
    else:
        ins = al_vec_ref(insts, i)
        ds = xa_air_inst_dsts(ins)
        if (pairp(ds) and (tail(ds) is None) and al_equal(xa_air_v_dst_name(head(ds)), cname)):
            op = str(xa_air_inst_op(ins))
            as_ = xa_air_inst_args(ins)
            if (al_truthy(xa_air_opt_l_cmp_op_p(op)) and pairp(as_) and pairp(tail(as_))):
                return [op, head(as_), nth(1, as_)]
            else:
                return None
        else:
            return xa_air_opt_l_dp_find_cmp_loop(insts, al_wrap((i - 1)), cname)

# Returns constant step `K > 0` (<= 1048576) if `arg` is `(l.add p K)` defined in `blk`, else nil.
# local
def xa_air_opt_l_dp_find_step_loop(insts: list[Any], i: int, vn, pn):
    if (i < 0):
        return None
    else:
        ins = al_vec_ref(insts, i)
        ds = xa_air_inst_dsts(ins)
        if (pairp(ds) and (tail(ds) is None) and al_equal(xa_air_v_dst_name(head(ds)), vn)):
            op = str(xa_air_inst_op(ins))
            as_ = xa_air_inst_args(ins)
            if (al_equal(op, "l.add") and pairp(as_) and pairp(tail(as_))):
                a = head(as_)
                b = nth(1, as_)
                if (al_eq(xa_air_v_op_tag(a), sym("var")) and
                    al_equal(xa_air_v_op_arg1(a), pn) and
                    al_eq(xa_air_v_op_tag(b), sym("imm-i")) and
                    numberp(xa_air_v_op_arg1(b)) and
                    (not f64p(xa_air_v_op_arg1(b))) and
                    (xa_air_v_op_arg1(b) > 0) and
                    (xa_air_v_op_arg1(b) <= 1048576)):
                    return xa_air_v_op_arg1(b)
                elif (al_eq(xa_air_v_op_tag(b), sym("var")) and
                    al_equal(xa_air_v_op_arg1(b), pn) and
                    al_eq(xa_air_v_op_tag(a), sym("imm-i")) and
                    numberp(xa_air_v_op_arg1(a)) and
                    (not f64p(xa_air_v_op_arg1(a))) and
                    (xa_air_v_op_arg1(a) > 0) and
                    (xa_air_v_op_arg1(a) <= 1048576)):
                    return xa_air_v_op_arg1(a)
                else:
                    return None
            else:
                return None
        else:
            return xa_air_opt_l_dp_find_step_loop(insts, al_wrap((i - 1)), vn, pn)

# Derives a candidate upper bound for `pn` on backedge `bp -> tid` (from `bp`'s own branch guard or `tid`'s header guard).
# local
def xa_air_opt_l_dp_be_cand_hi(bp, tid, tname, pn, k, body_set, base_srng, cmp_m, blocks, blkidx, valtbl):
    bblk = al_vec_ref(blocks, bp)
    tm = xa_air_blk_term(bblk)
    top = ("" if (tm is None) else str(xa_air_term_op(tm)))
    targs = (None if (tm is None) else xa_air_term_args(tm))
    bref = xa_air_opt_l_dp_sole_bref(bp, tname, blocks)
    ea = (None if (bref is None) else xa_air_v_op_arg2(bref))
    ba = (nth(k, ea) if (pairp(ea) and (k < xa_list_len(ea))) else None)
    bav = (
        xa_air_v_op_arg1(ba)
        if ((not (ba is None)) and al_eq(xa_air_v_op_tag(ba), sym("var")))
        else None
    )
    bi = xa_air_blk_insts(bblk)
    if (bav is None):
        return None
    elif (al_equal(top, "br") and al_eq(xa_air_v_op_tag(head(targs)), sym("var"))):
        cn = xa_air_v_op_arg1(head(targs))
        ci0 = xa_air_opt_l_dp_find_cmp_loop(bi, al_wrap((al_len(bi) - 1)), cn)
        ci = (cmp_m.get(cn) if (ci0 is None) else ci0)
        pol = al_equal(xa_air_v_op_arg1(nth(1, targs)), tname)
        sr1 = (xa_air_opt_l_dp_srng_edge(ci, pol, valtbl, base_srng) if pairp(ci) else None)
        r = (None if (sr1 is None) else sr1.get(bav))
        if (pairp(r) and (not (tail(r) is None))):
            return tail(r)
        else:
            return None
    else:
        step = xa_air_opt_l_dp_find_step_loop(bi, al_wrap((al_len(bi) - 1)), bav, pn)
        hblk = al_vec_ref(blocks, tid)
        htm = xa_air_blk_term(hblk)
        htargs = (
            xa_air_term_args(htm)
            if ((not (htm is None)) and al_equal(str(xa_air_term_op(htm)), "br"))
            else None
        )
        if ((step is None) or (htargs is None) or (not al_eq(xa_air_v_op_tag(head(htargs)), sym("var")))):
            return None
        else:
            hcn = xa_air_v_op_arg1(head(htargs))
            hi = xa_air_blk_insts(hblk)
            hci0 = xa_air_opt_l_dp_find_cmp_loop(hi, al_wrap((al_len(hi) - 1)), hcn)
            hci = (cmp_m.get(hcn) if (hci0 is None) else hci0)
            tid1 = blkidx.get(xa_air_v_op_arg1(nth(1, htargs)))
            fid1 = blkidx.get(xa_air_v_op_arg1(nth(2, htargs)))
            in_t = (al_bool((not (tid1 is None))) and al_bool((tid1 in body_set)))
            in_f = (al_bool((not (fid1 is None))) and al_bool((fid1 in body_set)))
            if ((hci is None) or al_eq(in_t, in_f)):
                return None
            else:
                sr1 = xa_air_opt_l_dp_srng_edge(hci, in_t, valtbl, base_srng)
                r = sr1.get(pn)
                if (pairp(r) and (not (tail(r) is None)) and (tail(r) <= (4611686018427387903 - step))):
                    return (tail(r) + step)
                else:
                    return None

# Computes the max candidate upper bound across all backedges `bps` for param `pn` (nil if any backedge has none).
# local
def xa_air_opt_l_dp_all_be_hi(bps, tid, tname, pn, k, body_set, base_srng, cmp_m, blocks, blkidx, valtbl, cur):
    if (bps is None):
        return cur
    else:
        h = xa_air_opt_l_dp_be_cand_hi(head(bps), tid, tname, pn, k, body_set, base_srng, cmp_m, blocks, blkidx, valtbl)
        if ((h is None) or (h > 4611686018427387903)):
            return None
        else:
            return xa_air_opt_l_dp_all_be_hi(tail(bps), tid, tname, pn, k, body_set, base_srng, cmp_m, blocks, blkidx, valtbl, (h if (h > cur) else cur))

# Builds candidate `(elo . H)` intervals for `i64` loop params of `tid` with non-negative entry bounds.
# local
def xa_air_opt_l_dp_cand_params(params, eargs, k: int, tid, tname, bps, body_set, base_srng, cmp_m, blocks, blkidx, valtbl, acc):
    if ((params is None) or (eargs is None)):
        return acc
    else:
        p = head(params)
        pn = xa_air_v_param_name(p)
        ty = str(xa_air_v_param_type(p))
        er = (xa_air_opt_l_dp_op_srng(head(eargs), base_srng) if al_equal(ty, "i64") else None)
        h = (
            xa_air_opt_l_dp_all_be_hi(bps, tid, tname, pn, k, body_set, base_srng, cmp_m, blocks, blkidx, valtbl, tail(er))
            if (pairp(er) and
                (not (head(er) is None)) and
                (head(er) >= 0) and
                (not (tail(er) is None)) and
                (tail(er) <= 4611686018427387903))
            else None
        )
        return xa_air_opt_l_dp_cand_params(tail(params), tail(eargs), al_wrap((k + 1)), tid, tname, bps, body_set, base_srng, cmp_m, blocks, blkidx, valtbl, (acc if (h is None) else map_put(acc, pn, cons(head(er), h))))

# Steps `srng` and `cmp-m` across all instructions of one block inside loop-IV post-fixpoint verification.
# local
def xa_air_opt_l_dp_vfy_insts(insts: list[Any], i: int, n: int, srng, cmp_m, valtbl):
    if (i >= n):
        return cons(srng, cmp_m)
    else:
        ins = al_vec_ref(insts, i)
        ds = xa_air_inst_dsts(ins)
        attrs = xa_air_inst_attrs(ins)
        if (pairp(ds) and (tail(ds) is None) and (attrs is None)):
            d0 = xa_air_v_dst_name(head(ds))
            dty = str(xa_air_v_param_type(head(ds)))
            op = str(xa_air_inst_op(ins))
            as_ = xa_air_inst_args(ins)
            sr1 = (xa_air_opt_l_dp_srng_inst(d0, op, as_, valtbl, srng) if al_equal(dty, "i64") else srng)
            cm1 = (
                map_put(cmp_m, d0, [op, head(as_), nth(1, as_)])
                if (al_equal(dty, "b1") and
                    al_truthy(xa_air_opt_l_cmp_op_p(op)) and
                    pairp(as_) and
                    pairp(tail(as_)) and
                    al_truthy(xa_air_opt_l_dp_i64_op_p(head(as_), valtbl)) and
                    al_truthy(xa_air_opt_l_dp_i64_op_p(nth(1, as_), valtbl)))
                else cmp_m
            )
            return xa_air_opt_l_dp_vfy_insts(insts, al_wrap((i + 1)), n, sr1, cm1, valtbl)
        else:
            return xa_air_opt_l_dp_vfy_insts(insts, al_wrap((i + 1)), n, srng, cmp_m, valtbl)

# Checks every candidate param `(pn . (elo . H))` in `cand-m` against backedge args `ea` under `esrng`, updating `ok-m`.
# local
def xa_air_opt_l_dp_vfy_be(params, ea, cand_m, esrng, ok_m):
    if ((params is None) or (ea is None)):
        return ok_m
    else:
        pn = xa_air_v_param_name(head(params))
        want = cand_m.get(pn)
        ok1 = (
            ok_m
            if ((want is None) or (not al_truthy(ok_m.get(pn))))
            else (
                lambda got:
                    (
                        ok_m
                        if (pairp(got) and
                            (not (head(got) is None)) and
                            (not (tail(got) is None)) and
                            (head(got) >= head(want)) and
                            (tail(got) <= tail(want)))
                        else map_put(ok_m, pn, None)
                    )
            )(xa_air_opt_l_dp_op_srng(head(ea), esrng))
        )
        return xa_air_opt_l_dp_vfy_be(tail(params), tail(ea), cand_m, esrng, ok1)

# True when block `b` has a predecessor inside `body-set` with `rpo-pos[p] >= rpo-pos[b]` (nested loop header).
# local
def xa_air_opt_l_dp_nested_hdr_p(ps, b, body_set, rpo_pos):
    if (ps is None):
        return None
    elif ((head(ps) in body_set) and
        al_truthy((
            lambda rp, rb:
                (al_bool((not (rp is None))) and (al_bool((not (rb is None))) and al_bool((rp >= rb))))
        )(xa_air_opt_rn_get(rpo_pos, head(ps)), xa_air_opt_rn_get(rpo_pos, b)))):
        return True
    else:
        return xa_air_opt_l_dp_nested_hdr_p(tail(ps), b, body_set, rpo_pos)

# Finds the unique non-backedge entry pred of nested header `b` inside `body-set`, or nil.
# local
def xa_air_opt_l_dp_nested_entry(ps, b, body_set, rpo_pos, found):
    if (ps is None):
        return found
    else:
        p = head(ps)
        rp = xa_air_opt_rn_get(rpo_pos, p)
        rb = xa_air_opt_rn_get(rpo_pos, b)
        if ((not (rp is None)) and (not (rb is None)) and (rp < rb)):
            if ((found is None) and (p in body_set)):
                return xa_air_opt_l_dp_nested_entry(tail(ps), b, body_set, rpo_pos, p)
            else:
                return None
        else:
            return xa_air_opt_l_dp_nested_entry(tail(ps), b, body_set, rpo_pos, found)

# Pushes one active edge `(bref, esrng)` during loop-IV verification (checking backedges to `tid`, joining body targets).
# local
def xa_air_opt_l_dp_vfy_edge(bref, esrng, tid, params, cand_m, body_set, nest_m, cfg, in_m, ok_m):
    blocks = al_at(cfg, 0)
    blkidx = al_at(cfg, 1)
    s = (
        blkidx.get(xa_air_v_op_arg1(bref))
        if (pairp(bref) and al_eq(xa_air_v_op_tag(bref), sym("blk-ref")))
        else None
    )
    if (s is None):
        return cons(in_m, ok_m)
    elif al_num_eq(s, tid):
        return cons(in_m, xa_air_opt_l_dp_vfy_be(params, xa_air_v_op_arg2(bref), cand_m, esrng, ok_m))
    elif (not (s in body_set)):
        return cons(in_m, ok_m)
    else:
        sblk = al_vec_ref(blocks, s)
        es1 = (
            xa_air_opt_l_sbpos_del_params(xa_air_blk_params(sblk), esrng)
            if (s in nest_m)
            else xa_air_opt_l_dp_bind_params(xa_air_blk_params(sblk), xa_air_v_op_arg2(bref), esrng, esrng)
        )
        old = in_m.get(s)
        jn = (es1 if (old is None) else xa_air_opt_l_dp_srng_join(old, es1))
        return cons(map_put(in_m, s, jn), ok_m)

# Walks blocks `rpo` in RPO order to verify candidate invariants `cand-m` across all reachable loop backedges.
# local
def xa_air_opt_l_dp_vfy_walk(rpo, tid, params, cand_m, body_set, nest_m, cfg, in_m, cmp_m, ok_m, depth: int):
    if (rpo is None):
        return ok_m
    else:
        b = head(rpo)
        blocks = al_at(cfg, 0)
        preds_m = al_at(cfg, 3)
        idom = al_at(cfg, 4)
        valtbl = al_at(cfg, 5)
        rpo_pos = al_at(cfg, 6)
        sb0 = in_m.get(b)
        if (sb0 is None):
            return xa_air_opt_l_dp_vfy_walk(tail(rpo), tid, params, cand_m, body_set, nest_m, cfg, in_m, cmp_m, ok_m, depth)
        else:
            blk = al_vec_ref(blocks, b)
            sb = (
                (
                    lambda ep:
                        (
                            xa_air_opt_l_dp_loop_srng_rec(ep, b, cfg, sb0, cmp_m, al_wrap((depth - 1)))
                            if ((not (ep is None)) and al_truthy(xa_air_opt_l_dp_loop_entry_p(ep, b, preds_m, idom)))
                            else sb0
                        )
                )(xa_air_opt_l_dp_nested_entry(preds_m.get(b), b, body_set, rpo_pos, None))
                if ((not al_num_eq(b, tid)) and (b in nest_m) and (depth > 0))
                else sb0
            )
            ir = xa_air_opt_l_dp_vfy_insts(xa_air_blk_insts(blk), 0, al_len(xa_air_blk_insts(blk)), sb, cmp_m, valtbl)
            sb1 = head(ir)
            cm1 = tail(ir)
            tm = xa_air_blk_term(blk)
            top = ("" if (tm is None) else str(xa_air_term_op(tm)))
            targs = (None if (tm is None) else xa_air_term_args(tm))
            if (al_equal(top, "jump") and pairp(targs)):
                r = xa_air_opt_l_dp_vfy_edge(head(targs), sb1, tid, params, cand_m, body_set, nest_m, cfg, in_m, ok_m)
                return xa_air_opt_l_dp_vfy_walk(tail(rpo), tid, params, cand_m, body_set, nest_m, cfg, head(r), cm1, tail(r), depth)
            elif (al_equal(top, "br") and
                pairp(targs) and
                pairp(tail(targs)) and
                pairp(tail(tail(targs))) and
                al_eq(xa_air_v_op_tag(head(targs)), sym("var"))):
                ci = cm1.get(xa_air_v_op_arg1(head(targs)))
                ev = (xa_air_opt_l_dp_eval_srng_cmp(head(ci), nth(1, ci), nth(2, ci), sb1) if pairp(ci) else None)
                srt = (xa_air_opt_l_dp_srng_edge(ci, True, valtbl, sb1) if pairp(ci) else sb1)
                srf = (xa_air_opt_l_dp_srng_edge(ci, None, valtbl, sb1) if pairp(ci) else sb1)
                r1 = (
                    cons(in_m, ok_m)
                    if al_eq(ev, sym("false"))
                    else xa_air_opt_l_dp_vfy_edge(nth(1, targs), srt, tid, params, cand_m, body_set, nest_m, cfg, in_m, ok_m)
                )
                r2 = (
                    r1
                    if al_eq(ev, sym("true"))
                    else xa_air_opt_l_dp_vfy_edge(nth(2, targs), srf, tid, params, cand_m, body_set, nest_m, cfg, head(r1), tail(r1))
                )
                return xa_air_opt_l_dp_vfy_walk(tail(rpo), tid, params, cand_m, body_set, nest_m, cfg, head(r2), cm1, tail(r2), depth)
            else:
                return xa_air_opt_l_dp_vfy_walk(tail(rpo), tid, params, cand_m, body_set, nest_m, cfg, in_m, cm1, ok_m, depth)

# True when every backward/self edge `(p -> b)` in `body-set \ {tid}` satisfies `b dom p` (strictly reducible body).
# local
def xa_air_opt_l_dp_reducible_preds_p(ps, b, rb, body_set, rpo_pos, idom):
    if (ps is None):
        return True
    else:
        p = head(ps)
        rp = xa_air_opt_rn_get(rpo_pos, p)
        if ((rp is None) or
            (not (p in body_set)) or
            ((rp >= rb) and (not al_truthy(xa_air_v_dom_p(b, p, idom))))):
            return None
        else:
            return xa_air_opt_l_dp_reducible_preds_p(tail(ps), b, rb, body_set, rpo_pos, idom)

# Verifies strict reducibility across every non-header block in `loop-rpo` so one RPO pass is sound.
# local
def xa_air_opt_l_dp_reducible_p(rpo, tid, preds_m, body_set, rpo_pos, idom):
    if (rpo is None):
        return True
    elif al_num_eq(head(rpo), tid):
        return xa_air_opt_l_dp_reducible_p(tail(rpo), tid, preds_m, body_set, rpo_pos, idom)
    else:
        b = head(rpo)
        rb = xa_air_opt_rn_get(rpo_pos, b)
        if ((not (rb is None)) and
            al_truthy(xa_air_opt_l_dp_reducible_preds_p(preds_m.get(b), b, rb, body_set, rpo_pos, idom))):
            return xa_air_opt_l_dp_reducible_p(tail(rpo), tid, preds_m, body_set, rpo_pos, idom)
        else:
            return None

# Builds the set of nested loop headers inside `body-set` (excluding `tid` itself).
# local
def xa_air_opt_l_dp_nest_map(rpo, tid, preds_m, body_set, rpo_pos, acc):
    if (rpo is None):
        return acc
    else:
        b = head(rpo)
        return xa_air_opt_l_dp_nest_map(tail(rpo), tid, preds_m, body_set, rpo_pos, (
            map_put(acc, b, True)
            if ((not al_num_eq(b, tid)) and
                al_truthy(xa_air_opt_l_dp_nested_hdr_p(preds_m.get(b), b, body_set, rpo_pos)))
            else acc
        ))

# Installs all `(k . v)` entries of `cand-m` into `srng` and initializes `ok-m` to all `t`.
# local
def xa_air_opt_l_dp_seed_cand(ks, cand_m, srng, ok_m):
    if (ks is None):
        return cons(srng, ok_m)
    else:
        k = head(ks)
        return xa_air_opt_l_dp_seed_cand(tail(ks), cand_m, map_put(srng, k, cand_m.get(k)), map_put(ok_m, k, True))

# Filters `cand-m` to only the keys that stayed `t` in `ok-m`.
# local
def xa_air_opt_l_dp_keep_ok(ks, cand_m, ok_m, acc):
    if (ks is None):
        return acc
    else:
        k = head(ks)
        return xa_air_opt_l_dp_keep_ok(tail(ks), cand_m, ok_m, (map_put(acc, k, cand_m.get(k)) if al_truthy(ok_m.get(k)) else acc))

# Verifies candidate loop-IV invariants `cand-m` by Tarski post-fixpoint check (re-verifying on partial failure).
# local
def xa_air_opt_l_dp_vfy_fix(tid, params, loop_rpo, body_set, nest_m, base_srng, cand_m, cmp_m, cfg, depth: int):
    if al_num_eq(al_len(cand_m), 0):
        return base_srng
    else:
        seeded = xa_air_opt_l_dp_seed_cand(map_keys(cand_m), cand_m, base_srng, {})
        sr_hdr = head(seeded)
        ok0 = tail(seeded)
        ok1 = xa_air_opt_l_dp_vfy_walk(loop_rpo, tid, params, cand_m, body_set, nest_m, cfg, map_put({}, tid, sr_hdr), cmp_m, ok0, depth)
        kept = xa_air_opt_l_dp_keep_ok(map_keys(cand_m), cand_m, ok1, {})
        if al_num_eq(al_len(kept), al_len(cand_m)):
            return sr_hdr
        else:
            return xa_air_opt_l_dp_vfy_fix(tid, params, loop_rpo, body_set, nest_m, base_srng, kept, cmp_m, cfg, depth)

# Recursive bounded-depth prover for natural-loop header `tid` entered from `from-b`; returns updated `srng`.
# local
def xa_air_opt_l_dp_loop_srng_rec(from_b, tid, cfg, srng, cmp_m, depth: int):
    blocks = al_at(cfg, 0)
    blkidx = al_at(cfg, 1)
    pred_cnt = al_at(cfg, 2)
    preds_m = al_at(cfg, 3)
    idom = al_at(cfg, 4)
    valtbl = al_at(cfg, 5)
    rpo_pos = al_at(cfg, 6)
    hblk = al_vec_ref(blocks, tid)
    tname = xa_air_blk_name(hblk)
    params = xa_air_blk_params(hblk)
    base = xa_air_opt_l_sbpos_del_params(params, srng)
    all_ps = preds_m.get(tid)
    bps = xa_air_opt_l_dp_back_preds(all_ps, from_b, None)
    pc = pred_cnt.get(tid)
    ebref = (
        xa_air_opt_l_dp_sole_bref(from_b, tname, blocks)
        if (pairp(params) and pairp(bps) and (not (pc is None)) and al_num_eq(pc, xa_list_len(all_ps)))
        else None
    )
    if (ebref is None):
        return base
    else:
        body_set = xa_air_opt_l_dp_collect_bfs(bps, tid, preds_m, idom, blocks, rpo_pos, map_put({}, tid, True))
        if ((body_set is None) or (not al_truthy(xa_air_opt_l_dp_loop_blk_ok_p(hblk)))):
            return base
        else:
            cand_m = xa_air_opt_l_dp_cand_params(params, xa_air_v_op_arg2(ebref), 0, tid, tname, bps, body_set, base, cmp_m, blocks, blkidx, valtbl, {})
            if al_num_eq(al_len(cand_m), 0):
                return base
            else:
                loop_rpo = xa_air_opt_l_dp_sort_rpo(map_keys(body_set), rpo_pos, None)
                if (not al_truthy(xa_air_opt_l_dp_reducible_p(loop_rpo, tid, preds_m, body_set, rpo_pos, idom))):
                    return base
                else:
                    nest_m = xa_air_opt_l_dp_nest_map(loop_rpo, tid, preds_m, body_set, rpo_pos, {})
                    return xa_air_opt_l_dp_vfy_fix(tid, params, loop_rpo, body_set, nest_m, base, cand_m, cmp_m, cfg, depth)

# Entry point called by `xa-air-opt-l-dp-push-edge` to seed proven inductive `i64` IV intervals at natural loop `tid`.
def xa_air_opt_l_dp_loop_srng(from_b, tid, cfg, srng, cmp_m):
    return xa_air_opt_l_dp_loop_srng_rec(from_b, tid, cfg, srng, cmp_m, 2)

# Collect Alien function names targeted by `(export-c ...)` declarations into `acc` set.
# local
def xa_air_l_expc_fn_set(exps, acc):
    if (exps is None):
        return acc
    else:
        return xa_air_l_expc_fn_set(tail(exps), map_put(acc, string_downcase(str(xa_ffi_exp_alien_fn(head(exps)))), True))

# Build lowercased set of Alien function names targeted by static `ffi-callback` declarations.
# local
def xa_air_l_cb_fn_set(names, acc):
    if (names is None):
        return acc
    else:
        return xa_air_l_cb_fn_set(tail(names), map_put(acc, string_downcase(str(head(names))), True))

# Attach `"mod-local"` to strictly private `def-` AIR functions (not entry, not hook, not `(export ...)`,
# not `(export-c ...)`, not an `ffi-callback` target) so AIR-L may propagate closed-world call-site ranges.
# local
def xa_air_l_tag_mod_locals_loop(fns, locals, exports, expc_m, cb_set, tfn, acc):
    if (fns is None):
        return reverse(acc)
    else:
        fn = head(fns)
        nm = str(xa_air_fn_name(fn))
        dnm = string_downcase(nm)
        attrs = xa_air_fn_attrs(fn)
        ok = (
            (
                al_bool((not al_equal(nm, tfn))) and
                (
                    al_bool((not al_truthy(xa_air_l_cw_hook_name_p(nm)))) and
                    (
                        al_bool((not al_truthy(xa_sb_has_p(nm, exports)))) and
                        (
                            al_bool((not (dnm in expc_m))) and
                            (
                                al_bool((not (dnm in cb_set))) and
                                (
                                    al_bool((not al_truthy(xa_air_v_has_attr_p(attrs, "entry")))) and
                                    (
                                        al_bool((not al_truthy(xa_air_v_has_attr_p(attrs, "ffi-export")))) and
                                        al_bool((not al_truthy(xa_air_v_has_attr_p(attrs, "mod-local"))))
                                    )
                                )
                            )
                        )
                    )
                )
            )
            if al_truthy(xa_sb_get_val(nm, locals))
            else None
        )
        nfn = (
            xa_air_mk_fn(
                xa_air_fn_name(fn),
                xa_air_fn_params(fn),
                xa_air_fn_rets(fn),
                xa_air_fn_effects(fn),
                xa_air_fn_caps(fn),
                xa_air_fn_blocks(fn),
                xa_air_fn_valtbl(fn),
                xa_air_fn_valord(fn),
                xa_air_fn_blkidx(fn),
                cons("mod-local", attrs)
            )
            if al_truthy(ok)
            else fn
        )
        return xa_air_l_tag_mod_locals_loop(tail(fns), locals, exports, expc_m, cb_set, tfn, cons(nfn, acc))

# Tag strictly private `def-` AIR functions in `fns` with `"mod-local"` for closed-world seeding.
def xa_air_l_tag_mod_locals(fns, cmod, tfn, cb_map):
    locals = xa_cmod_xcmlocals(cmod)
    exports = xa_air_l_cw_export_set(xa_cmod_xcmexports(cmod), {})
    expc_m = xa_air_l_expc_fn_set(tail(xa_ffi_collect_decls(xa_cmod_xcmtops(cmod))), {})
    cb_set = xa_air_l_cb_fn_set(xa_obj_cb_fn_names(xa_ffi_collect_callbacks(cmod), None), {})
    return xa_air_l_tag_mod_locals_loop(fns, locals, exports, expc_m, cb_set, tfn, None)

# Mark any `imm-sym` (and its checked wproof partner, if a worker symbol) in operand worklist `stk` as escaped.
def xa_air_opt_kd_mark_esc_ops(stk, esc_m):
    if (stk is None):
        return esc_m
    else:
        a = head(stk)
        r = tail(stk)
        tg = xa_air_v_op_tag(a)
        if al_eq(tg, sym("imm-sym")):
            s = str(xa_air_v_op_arg1(a))
            pt = xa_air_wproof_partner(s)
            e1 = map_put(esc_m, s, True)
            return xa_air_opt_kd_mark_esc_ops(r, (e1 if (pt is None) else map_put(e1, pt, True)))
        elif al_eq(tg, sym("blk-ref")):
            return xa_air_opt_kd_mark_esc_ops(xa_append_fast(xa_air_v_op_arg2(a), r), esc_m)
        elif al_eq(tg, sym("sw-arm")):
            return xa_air_opt_kd_mark_esc_ops(cons(nth(2, a), r), esc_m)
        else:
            return xa_air_opt_kd_mark_esc_ops(r, esc_m)

# Collect constant integer values defined locally in a caller block (respecting destination width and l.fix.word tag masking).
def xa_air_opt_kd_caller_consts(insts: list[Any], i: int, n: int, cm):
    if (i >= n):
        return cm
    else:
        ins = al_vec_ref(insts, i)
        dsts = xa_air_inst_dsts(ins)
        dn = (xa_air_v_dst_name(head(dsts)) if (pairp(dsts) and (tail(dsts) is None)) else None)
        dty = ("" if (dn is None) else str(xa_air_v_param_type(head(dsts))))
        op = str(xa_air_inst_op(ins))
        args = xa_air_inst_args(ins)
        tag0_p = xa_air_opt_kd_attr_true_p(xa_air_inst_attrs(ins), "tag0")
        ncm = (cm if (dn is None) else ((lambda w: map_put(cm, dn, cons(w, w)))((8 * xa_air_v_op_arg1(head(args)))) if (al_equal(op, "h.const") and
            pairp(args) and
            al_eq(xa_air_v_op_tag(head(args)), sym("imm-i")) and
            al_truthy(xa_air_l_fixnum_fits(xa_air_v_op_arg1(head(args))))) else ((lambda w: map_put(cm, dn, cons(w, w)))(xa_air_opt_kb_wrap(xa_air_v_op_arg1(nth(0, args)))) if (al_equal(op, "l.add") and
            al_equal(dty, "i64") and
            pairp(args) and
            pairp(tail(args)) and
            al_eq(xa_air_v_op_tag(nth(0, args)), sym("imm-i")) and
            al_equal(nth(1, args), [sym("imm-i"), 0])) else ((
            lambda w0:
                (
                    lambda w:
                        map_put(cm, dn, cons(w, w))
                )((w0 if al_truthy(tag0_p) else xa_air_opt_kb_and(w0, -8)))
        )(xa_air_opt_kb_wrap(xa_air_v_op_arg1(head(args)))) if (al_equal(op, "l.fix.word") and
            pairp(args) and
            al_eq(xa_air_v_op_tag(head(args)), sym("imm-i"))) else ((
            lambda r:
                (map_put(cm, dn, r) if al_truthy(tag0_p) else ((lambda w: map_put(cm, dn, cons(w, w)))(xa_air_opt_kb_and(head(r), -8)) if (pairp(r) and al_num_eq(head(r), tail(r))) else cm))
        )(cm.get(xa_air_v_op_arg1(head(args)))) if (al_equal(op, "l.fix.word") and
            pairp(args) and
            al_eq(xa_air_v_op_tag(head(args)), sym("var")) and
            (xa_air_v_op_arg1(head(args)) in cm)) else (map_put(cm, dn, cm.get(xa_air_v_op_arg1(head(args)))) if ((al_equal(op, "l.val.bits") or al_equal(op, "h.refine")) and
            pairp(args) and
            al_eq(xa_air_v_op_tag(head(args)), sym("var")) and
            (xa_air_v_op_arg1(head(args)) in cm)) else (xa_word_kd_caller_u64_const(dn, args, cm) if al_equal(op, "call.rt") else cm)))))))
        return xa_air_opt_kd_caller_consts(insts, al_wrap((i + 1)), n, ncm)

# Resolve call argument operands under `cm` into a list of intervals (nil per unknown slot).
def xa_air_opt_kd_eval_cargs(args, cm, acc):
    if (args is None):
        return reverse(acc)
    else:
        a = head(args)
        tg = xa_air_v_op_tag(a)
        r = (cm.get(xa_air_v_op_arg1(a)) if al_eq(tg, sym("var")) else ((lambda w: cons(w, w))(xa_air_opt_kb_wrap(xa_air_v_op_arg1(a))) if al_eq(tg, sym("imm-i")) else None))
        return xa_air_opt_kd_eval_cargs(tail(args), cm, cons(r, acc))

# Join two equal-length interval lists elementwise.
def xa_air_opt_kd_join_tuples(a, b, acc):
    if ((a is None) or (b is None)):
        return reverse(acc)
    else:
        x = head(a)
        y = head(b)
        j = (
            None
            if ((x is None) or (y is None))
            else cons((head(x) if (head(x) < head(y)) else head(y)), (tail(x) if (tail(x) > tail(y)) else tail(y)))
        )
        return xa_air_opt_kd_join_tuples(tail(a), tail(b), cons(j, acc))

# Record one direct call's evaluated arg tuple `tup` into `seed-m` under `tgt`.
def xa_air_opt_kd_add_one(tgt, tup, seed_m):
    if (not (tgt in seed_m)):
        return map_put(seed_m, tgt, tup)
    else:
        old = seed_m.get(tgt)
        if ((not al_eq(old, sym("bad"))) and al_num_eq(xa_list_len(old), xa_list_len(tup))):
            return map_put(seed_m, tgt, xa_air_opt_kd_join_tuples(old, tup, None))
        else:
            return map_put(seed_m, tgt, sym("bad"))

# Record one external direct call to `tgt` (and its checked wproof fallback partner, if `tgt` is a worker symbol).
def xa_air_opt_kd_add_seed(tgt, tup, seed_m):
    sm1 = xa_air_opt_kd_add_one(tgt, tup, seed_m)
    pt = xa_air_wproof_partner(tgt)
    if (pt is None):
        return sm1
    else:
        return xa_air_opt_kd_add_one(pt, tup, sm1)

# Scan instructions of caller `self` for escapes and ALL direct calls (including self-calls, which are fresh activations).
# local
def xa_air_opt_kd_scan_call_insts(insts: list[Any], i: int, n: int, self, cm, esc_m, seed_m):
    if (i >= n):
        return cons(esc_m, seed_m)
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        args = xa_air_inst_args(ins)
        if (al_equal(op, "call") and pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym"))):
            return xa_air_opt_kd_scan_call_insts(insts, al_wrap((i + 1)), n, self, cm, xa_air_opt_kd_mark_esc_ops(tail(args), esc_m), xa_air_opt_kd_add_seed(str(xa_air_v_op_arg1(head(args))), xa_air_opt_kd_eval_cargs(tail(args), cm, None), seed_m))
        else:
            return xa_air_opt_kd_scan_call_insts(insts, al_wrap((i + 1)), n, self, cm, xa_air_opt_kd_mark_esc_ops(args, esc_m), seed_m)

# Scan blocks `b..nb-1` of caller `self` for escapes and direct calls/tailcalls into `mod-local` callees.
# local
def xa_air_opt_kd_scan_call_blks(blocks: list[Any], b: int, nb: int, self, cm, esc_m, seed_m):
    if (b >= nb):
        return cons(esc_m, seed_m)
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        cm1 = xa_air_opt_kd_caller_consts(insts, 0, al_len(insts), cm)
        ir = xa_air_opt_kd_scan_call_insts(insts, 0, al_len(insts), self, cm1, esc_m, seed_m)
        term = xa_air_blk_term(blk)
        top = ("" if (term is None) else str(xa_air_term_op(term)))
        targs = (None if (term is None) else xa_air_term_args(term))
        if (al_equal(top, "tailcall") and
            pairp(targs) and
            al_eq(xa_air_v_op_tag(head(targs)), sym("imm-sym"))):
            return xa_air_opt_kd_scan_call_blks(blocks, al_wrap((b + 1)), nb, self, cm1, xa_air_opt_kd_mark_esc_ops(tail(targs), head(ir)), xa_air_opt_kd_add_seed(str(xa_air_v_op_arg1(head(targs))), xa_air_opt_kd_eval_cargs(tail(targs), cm1, None), tail(ir)))
        else:
            return xa_air_opt_kd_scan_call_blks(blocks, al_wrap((b + 1)), nb, self, cm1, xa_air_opt_kd_mark_esc_ops(targs, head(ir)), tail(ir))

# Scan all module functions `fns` for escapes and call-site constant seeds.
# local
def xa_air_opt_kd_scan_fns(fns, esc_m, seed_m):
    if (fns is None):
        return cons(esc_m, seed_m)
    else:
        fn = head(fns)
        blks = xa_air_fn_blocks(fn)
        r = xa_air_opt_kd_scan_call_blks(blks, 0, al_len(blks), str(xa_air_fn_name(fn)), {}, esc_m, seed_m)
        return xa_air_opt_kd_scan_fns(tail(fns), head(r), tail(r))

# Tail-recursively mark any `(sym name)` or `(imm-sym name)` inside module `data` records as escaped.
def xa_air_opt_kd_scan_data_stk(stk, esc_m):
    if (stk is None):
        return esc_m
    else:
        x = head(stk)
        r = tail(stk)
        if (not pairp(x)):
            return xa_air_opt_kd_scan_data_stk(r, esc_m)
        elif ((al_eq(head(x), sym("sym")) or al_eq(head(x), sym("imm-sym"))) and pairp(tail(x))):
            return xa_air_opt_kd_scan_data_stk(r, map_put(esc_m, str(head(tail(x))), True))
        else:
            return xa_air_opt_kd_scan_data_stk(cons(head(x), cons(tail(x), r)), esc_m)

# True when `fn` is an eligible non-entry, non-FFI `mod-local` candidate for KD seeding.
def xa_air_opt_kd_mod_local_ok_p(fn):
    a = xa_air_fn_attrs(fn)
    return (
        (
            al_bool((not al_truthy(xa_air_v_has_attr_p(a, "entry")))) and
            al_bool((not al_truthy(xa_air_v_has_attr_p(a, "ffi-export"))))
        )
        if al_truthy(xa_air_v_has_attr_p(a, "mod-local"))
        else None
    )

# Apply `xa-air-opt-kd-apply-one` across a list of AIR-L functions `fns`.
# local
def xa_air_opt_kd_apply_mod_fns(fns, kd_ctx, acc):
    if (fns is None):
        return reverse(acc)
    else:
        return xa_air_opt_kd_apply_mod_fns(tail(fns), kd_ctx, cons(xa_air_opt_kd_apply_one(head(fns), kd_ctx), acc))

# Collect `(esc-m . seed-m)` for closed-world `mod-local` functions once across a module's functions + data,
# attaching AIR-H relational `(prng . lsub)` IPA seeds under `'__hrel_ipa__` in `esc-m` when `fns` are AIR-H.
def xa_air_opt_kd_collect_seeds(fns, data):
    sr = xa_air_opt_kd_scan_fns(fns, xa_air_opt_kd_scan_data_stk(data, {}), {})
    hr = xa_air_ipa_hrel_mod(fns, data)
    if (hr is None):
        return sr
    else:
        return cons(map_put(head(sr), sym("__hrel_ipa__"), hr), tail(sr))

# Return base function name only when `fn` is a compiler-generated `<base>__pwf` PTW twin (verified via `ipa-owner`), else `nm`.
# local
def xa_air_opt_kd_pwf_owner(fn, nm):
    n = al_len(nm)
    if ((n > 5) and al_truthy(string_eq_at(nm, al_wrap((n - 5)), "__pwf"))):
        base = al_sub(nm, 0, al_wrap((n - 5)))
        if al_equal(xa_air_v_get_attr(xa_air_fn_attrs(fn), "ipa-owner"), cons(True, base)):
            return base
        else:
            return nm
    else:
        return nm

# Apply `xa-air-opt-kd-fn-seeded` (plus singleton-fix stamp and AIR-H relational/range seeds if present) to one AIR-L function `fn`.
def xa_air_opt_kd_apply_one(fn, kd_ctx):
    if (kd_ctx is None):
        return fn
    else:
        nm = str(xa_air_fn_name(fn))
        bnm = xa_air_opt_kd_pwf_owner(fn, nm)
        ok_esc = (al_bool((not (nm in head(kd_ctx)))) and al_bool((not (bnm in head(kd_ctx)))))
        ok_ml = (xa_air_opt_kd_mod_local_ok_p(fn) if al_truthy(ok_esc) else None)
        fn1 = (
            fn
            if ((not al_truthy(ok_ml)) or al_num_eq(al_len(tail(kd_ctx)), 0) or (not (nm in tail(kd_ctx))))
            else (
                lambda tup:
                    (
                        (
                            lambda f0:
                                (fn if al_eq(f0, fn) else xa_air_opt_kd_stamp_fix_fn(f0, tup))
                        )(xa_air_opt_kd_fn_seeded(fn, tup))
                        if (pairp(tup) and
                            al_num_eq(xa_list_len(tup), xa_list_len(xa_air_fn_params(fn))) and
                            al_truthy(xa_air_l_has_nonnil_p(tup)))
                        else fn
                    )
            )(tail(kd_ctx).get(nm))
        )
        hr = (head(kd_ctx).get(sym("__hrel_ipa__")) if al_truthy(ok_ml) else None)
        if (hr is None):
            return fn1
        else:
            return xa_air_ipa_hrel_apply_one(fn1, bnm, hr)

# Module-level pass: propagate closed-world external call-site constant ranges into non-escaping `mod-local` functions.
def xa_air_opt_kd_mod_pass(fns, data):
    sr = xa_air_opt_kd_collect_seeds(fns, data)
    if al_num_eq(al_len(tail(sr)), 0):
        return fns
    else:
        return xa_air_opt_kd_apply_mod_fns(fns, sr, None)

# Meet two relational `len-sub` entries `(s_idx . K)` (`nil` = top, `'bot` = conflict).
# local
def xa_air_ipa_lsub_meet(old, new):
    if (old is None):
        return new
    elif (al_eq(old, sym("bot")) or al_eq(new, sym("bot"))):
        return sym("bot")
    elif (pairp(old) and pairp(new) and al_num_eq(head(old), head(new))):
        return cons(head(old), (tail(old) if (tail(old) < tail(new)) else tail(new)))
    else:
        return sym("bot")

# Find arg index `si` in `args` whose `ref:` root in `st` equals `rv`, or -1.
# local
def xa_air_ipa_lsub_find_ref(args, si: int, rv, st):
    if (args is None):
        return -1
    elif (al_eq(xa_air_v_op_tag(head(args)), sym("var")) and
        al_equal(xa_air_opt_dp_ref_get(xa_air_v_op_arg1(head(args)), st), rv)):
        return si
    else:
        return xa_air_ipa_lsub_find_ref(tail(args), al_wrap((si + 1)), rv, st)

# Merge one call/tailcall site's `lbv:` bounds into candidate `tgt` (and its wproof partner if any).
# local
def xa_air_ipa_lsub_merge_args(tgt, all_args, rem, j: int, st, nrel, chg):
    if (rem is None):
        return cons(nrel, chg)
    else:
        a = head(rem)
        k = (tgt + ":" + str(j))
        old = nrel.get(k)
        lbv = (st.get(("lbv:" + xa_air_v_op_arg1(a))) if al_eq(xa_air_v_op_tag(a), sym("var")) else None)
        si = (xa_air_ipa_lsub_find_ref(all_args, 0, head(lbv), st) if pairp(lbv) else -1)
        nv = (
            old
            if al_eq(lbv, sym("top"))
            else xa_air_ipa_lsub_meet(old, (cons(si, tail(lbv)) if (si >= 0) else sym("bot")))
        )
        c1 = al_bool((not al_equal(old, nv)))
        return xa_air_ipa_lsub_merge_args(tgt, all_args, tail(rem), al_wrap((j + 1)), st, (map_put(nrel, k, nv) if al_truthy(c1) else nrel), (chg if al_truthy(chg) else c1))

# Public site merger for relational `len-sub` IPA (`xa-air-ipa-lsub-mod` and `xa-air-ipa-hrel-mod`).
def xa_air_ipa_lsub_site(tgt, args, cands, st, nrel, chg):
    r1 = (
        xa_air_ipa_lsub_merge_args(tgt, args, args, 0, st, nrel, chg)
        if (tgt in cands)
        else cons(nrel, chg)
    )
    pt = xa_air_wproof_partner(tgt)
    if ((not (pt is None)) and (pt in cands)):
        return xa_air_ipa_lsub_merge_args(pt, args, args, 0, st, head(r1), tail(r1))
    else:
        return r1

# Seed block-0 `lbv:` entries for candidate `fn` from `rel-m` (`top-p` seeds unseen fixnum params as `'top` during fixpoint).
def xa_air_ipa_lsub_seed_ps(nm, ps, j: int, all_ps, rel_m, top_p, st):
    if (ps is None):
        return st
    else:
        p = head(ps)
        pn = xa_air_v_param_name(p)
        v = rel_m.get((nm + ":" + str(j)))
        fix_p = xa_air_v_has_fact_p(xa_air_v_param_facts(p), "fix")
        sp = (
            nth(head(v), all_ps)
            if (al_truthy(fix_p) and pairp(v) and (head(v) >= 0) and (head(v) < xa_list_len(all_ps)))
            else None
        )
        ok = (
            (
                lambda sfs:
                    al_or(xa_air_opt_licm_str_kind_p(sfs), lambda: xa_air_opt_licm_pvec_kind_p(sfs))
            )(xa_air_v_param_facts(sp))
            if (not (sp is None))
            else None
        )
        st1 = (map_put(st, ("lbv:" + pn), cons(xa_air_v_param_name(sp), tail(v))) if al_truthy(ok) else (map_put(st, ("lbv:" + pn), sym("top")) if (al_truthy(top_p) and al_truthy(fix_p) and (v is None)) else st))
        return xa_air_ipa_lsub_seed_ps(nm, tail(ps), al_wrap((j + 1)), all_ps, rel_m, top_p, st1)

# Transfer instructions of one block for relational `len-sub` IPA.
# local
def xa_air_ipa_lsub_insts(insts, i: int, n: int, valtbl, cands, st, nrel, chg):
    if (i >= n):
        return [st, nrel, chg]
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        args = xa_air_inst_args(ins)
        dsts = xa_air_inst_dsts(ins)
        one = (pairp(dsts) and al_bool((tail(dsts) is None)))
        d0 = (xa_air_v_dst_name(head(dsts)) if al_truthy(one) else None)
        dty = (str(xa_air_v_param_type(head(dsts))) if al_truthy(one) else "")
        st1 = (st if (not al_truthy(one)) else ((
            lambda av:
                (
                    lambda s1:
                        (lambda lb: (s1 if (lb is None) else map_put(s1, ("lbv:" + d0), lb)))(st.get(("lbv:" + av)))
                )(map_put(st, ("ref:" + d0), xa_air_opt_dp_ref_get(av, st)))
        )(xa_air_v_op_arg1(head(args))) if (al_equal(op, "h.refine") and pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("var"))) else xa_air_opt_dp_track_rel(d0, dty, op, args, valtbl, st)))
        mr = (
            xa_air_ipa_lsub_site(str(xa_air_v_op_arg1(head(args))), tail(args), cands, st1, nrel, chg)
            if ((al_equal(op, "call") or al_equal(op, "call.u")) and
                pairp(args) and
                al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")))
            else cons(nrel, chg)
        )
        return xa_air_ipa_lsub_insts(insts, al_wrap((i + 1)), n, valtbl, cands, st1, head(mr), tail(mr))

# Whole-module relational `len-sub` IPA fixpoint (`lim <= len(s) - K`, `0 <= K <= 64`) over non-escaping `cands`.
def xa_air_ipa_lsub_mod(fns, pris, cands):
    return xa_air_ipa_lsub_fp(fns, pris, cands, {}, 0)

# Iterates AIR-L inter-procedural `len(s) - K` relational fixpoint (fail-closed at 12 rounds).
# local
def xa_air_ipa_lsub_fp(fns, pris, cands, rel_m, rnd: int):
    if (rnd >= 12):
        return {}
    else:
        r = xa_air_ipa_lsub_round(fns, pris, cands, rel_m, rel_m, None)
        if al_truthy(tail(r)):
            return xa_air_ipa_lsub_fp(fns, pris, cands, head(r), al_wrap((rnd + 1)))
        else:
            return head(r)

# Runs one whole-module AIR-L `len(s) - K` propagation round across all functions.
# local
def xa_air_ipa_lsub_round(fns, pris, cands, rel_m, nrel, chg):
    if (fns is None):
        return cons(nrel, chg)
    else:
        fn = head(fns)
        pi = pris.get(str(xa_air_fn_name(fn)))
        blks = xa_air_fn_blocks(fn)
        pc = (
            None
            if (pi is None)
            else xa_air_opt_l_dp_pred_counts(blks, 0, al_len(blks), xa_air_fn_blkidx(fn), {})
        )
        r = (
            cons(nrel, chg)
            if (pi is None)
            else xa_air_ipa_lsub_rpo(fn, nth(0, pi), pi, pc, cands, rel_m, {}, nrel, chg)
        )
        return xa_air_ipa_lsub_round(tail(fns), pris, cands, rel_m, head(r), tail(r))

# Merges any terminator edges (`jump`/`br`/`switch`) targeting block 0 (`b0n`) into `rel-m` for candidate `nm`.
# local
def xa_air_ipa_lsub_b0_ops(ops, nm, b0n, cands, st, nrel, chg):
    if (ops is None):
        return cons(nrel, chg)
    else:
        op = head(ops)
        tg = xa_air_v_op_tag(op)
        if (al_eq(tg, sym("blk-ref")) and al_equal(str(xa_air_v_op_arg1(op)), b0n)):
            r = xa_air_ipa_lsub_site(nm, xa_air_v_op_arg2(op), cands, st, nrel, chg)
            return xa_air_ipa_lsub_b0_ops(tail(ops), nm, b0n, cands, st, head(r), tail(r))
        elif al_eq(tg, sym("sw-arm")):
            return xa_air_ipa_lsub_b0_ops(cons(nth(2, op), tail(ops)), nm, b0n, cands, st, nrel, chg)
        else:
            return xa_air_ipa_lsub_b0_ops(tail(ops), nm, b0n, cands, st, nrel, chg)

# Propagates `len(s) - K` relational facts across one function's RPO blocks, call sites, and block-0 back-edges.
# local
def xa_air_ipa_lsub_rpo(fn, rpo, pi, pred_cnt, cands, rel_m, ex_m, nrel, chg):
    if (rpo is None):
        return cons(nrel, chg)
    else:
        b = head(rpo)
        blks = xa_air_fn_blocks(fn)
        blk = al_vec_ref(blks, b)
        bn = str(xa_air_blk_name(blk))
        b0n = str(xa_air_blk_name(blks[0]))
        idom = nth(1, pi)
        be_m = nth(2, pi)
        it = nth(3, pi)
        nm = str(xa_air_fn_name(fn))
        bad = al_or(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"), lambda: al_bool((bn in it)))
        d = (idom.get(b) if ((b > 0) and (not al_truthy(bad))) else None)
        st0 = ({} if al_truthy(bad) else ((
            xa_air_ipa_lsub_seed_ps(nm, xa_air_blk_params(blk), 0, xa_air_blk_params(blk), rel_m, True, {})
            if (nm in cands)
            else {}
        ) if al_num_eq(b, 0) else ({} if (d is None) else (
            lambda dst:
                (
                    lambda bps:
                        (
                            lambda ea:
                                (
                                    lambda aps:
                                        (
                                            lambda pc_ok:
                                                (xa_air_opt_dp_bind_rel(bps, ea, 0, None, bn, blks, dst, dst) if (pairp(ea) and al_truthy(pc_ok) and (tail(aps) is None)) else (xa_air_opt_dp_bind_rel(bps, ea, 0, xa_air_opt_l_dp_back_preds(aps, d, None), bn, blks, dst, dst) if (pairp(ea) and
                                                    al_truthy(pc_ok) and
                                                    (b in be_m) and
                                                    al_truthy(xa_air_opt_l_dp_all_entry_or_be_p(aps, d, b, idom))) else dst))
                                        )((pairp(aps) and al_equal(pred_cnt.get(b), xa_list_len(aps))))
                                )((xa_air_ipa_lsub_preds(blks, 0, al_len(blks), bn, None) if pairp(ea) else None))
                        )((xa_air_opt_dp_pred_eargs(d, bn, blks) if pairp(bps) else None))
                )(xa_air_blk_params(blk))
        )((lambda v: ({} if (v is None) else v))(ex_m.get(d))))))
        ir = xa_air_ipa_lsub_insts(xa_air_blk_insts(blk), 0, al_len(xa_air_blk_insts(blk)), xa_air_fn_valtbl(fn), cands, st0, nrel, chg)
        tm = xa_air_blk_term(blk)
        top = ("" if (tm is None) else str(xa_air_term_op(tm)))
        tas = (None if (tm is None) else xa_air_term_args(tm))
        mr = (xa_air_ipa_lsub_site(str(xa_air_v_op_arg1(head(tas))), tail(tas), cands, nth(0, ir), nth(1, ir), nth(2, ir)) if ((al_equal(top, "tailcall") or al_equal(top, "tailcall.u")) and
            pairp(tas) and
            al_eq(xa_air_v_op_tag(head(tas)), sym("imm-sym"))) else (xa_air_ipa_lsub_b0_ops(tas, nm, b0n, cands, nth(0, ir), nth(1, ir), nth(2, ir)) if ((nm in cands) and (al_equal(top, "jump") or al_equal(top, "br") or al_equal(top, "switch"))) else cons(nth(1, ir), nth(2, ir))))
        return xa_air_ipa_lsub_rpo(fn, tail(rpo), pi, pred_cnt, cands, rel_m, map_put(ex_m, b, nth(0, ir)), head(mr), tail(mr))

# Builds block predecessor-count map for single-predecessor relational inheritance.
# local
def xa_air_ipa_lsub_preds(blks, b: int, nb: int, bn, acc):
    if (b >= nb):
        return acc
    else:
        return xa_air_ipa_lsub_preds(blks, al_wrap((b + 1)), nb, bn, (acc if (xa_air_opt_dp_pred_eargs(b, bn, blks) is None) else cons(b, acc)))

