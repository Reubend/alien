# [Alien pure view (python) | 66 fns, 0 structs | 0 effectful]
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

# Encode a 3-register ARMv8 instruction word `(base | rm<<16 | rn<<5 | rd)` as `(raw-u32 w)`.
# local
def xa_r4a_r3(base, rd, rn, rm):
    return [sym("raw-u32"), (base | (al_wrap((rm << 16)) | (al_wrap((rn << 5)) | rd)))]

# Encode a 2-register ARMv8 instruction word `(base | rn<<5 | rd)` as `(raw-u32 w)`.
# local
def xa_r4a_r2(base, rd, rn):
    return [sym("raw-u32"), (base | (al_wrap((rn << 5)) | rd))]

# Emit one NEON 16B/iter byte-op loop onto reversed accumulator `acc` (x1=dst, x2=a, x3=b, x4=cnt16).
# local
def xa_r4a_byte_op_arm(acc, lhead, ins, ldone):
    __th_1 = acc
    __th_2 = cons([sym("lbl"), lhead], __th_1)
    __th_3 = cons(xa_r4a_r2(1019282432, 0, 2), __th_2)
    __th_4 = cons(xa_r4a_r2(1019282432, 1, 3), __th_3)
    __th_5 = cons(ins, __th_4)
    __th_6 = cons(xa_r4a_r2(1015088128, 0, 1), __th_5)
    __th_7 = cons([sym("sub-i"), 4, 4, 16], __th_6)
    __th_8 = cons([sym("cbnz"), 4, lhead], __th_7)
    return cons([sym("b"), ldone], __th_8)

# Emit `rt_r4_byte_op_hw(x0=op, x1=dst, x2=a, x3=b, x4=cnt16, x5=mode) -> x0=0`.
# local
def xa_r4a_byte_op_ir(lbl):
    a0 = (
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
                                                                                            cons([sym("b"), ".Lr4b_5"], __th_11)
                                                                                    )(cons([sym("bcond"), "eq", ".Lr4b_4"], __th_10))
                                                                            )(cons([sym("cmp-i"), 0, 4], __th_9))
                                                                    )(cons([sym("bcond"), "eq", ".Lr4b_3"], __th_8))
                                                            )(cons([sym("cmp-i"), 0, 3], __th_7))
                                                    )(cons([sym("bcond"), "eq", ".Lr4b_2"], __th_6))
                                            )(cons([sym("cmp-i"), 0, 2], __th_5))
                                    )(cons([sym("bcond"), "eq", ".Lr4b_1"], __th_4))
                            )(cons([sym("cmp-i"), 0, 1], __th_3))
                    )(cons([sym("bcond"), "eq", ".Lr4b_0"], __th_2))
            )(cons([sym("cmp-i"), 0, 0], __th_1))
    )([[sym("lbl"), lbl]])
    a1 = xa_r4a_byte_op_arm(a0, ".Lr4b_0", [sym("v-add"), sym("b16"), 0, 0, 1], ".Lr4b_done")
    a2 = xa_r4a_byte_op_arm(a1, ".Lr4b_1", [sym("v-sub"), sym("b16"), 0, 0, 1], ".Lr4b_done")
    a3 = xa_r4a_byte_op_arm(a2, ".Lr4b_2", xa_r4a_r3(1847591936, 0, 0, 1), ".Lr4b_done")
    a4 = xa_r4a_byte_op_arm(a3, ".Lr4b_3", xa_r4a_r3(1847620608, 0, 0, 1), ".Lr4b_done")
    a5 = xa_r4a_byte_op_arm(a4, ".Lr4b_4", xa_r4a_r3(1847618560, 0, 0, 1), ".Lr4b_done")
    a6 = xa_r4a_byte_op_arm(a5, ".Lr4b_5", xa_r4a_r3(1847616512, 0, 0, 1), ".Lr4b_done")
    return reverse(
        (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (lambda __th_4: cons([sym("ret")], __th_4))(cons([sym("str-x"), 31, 28, 224], __th_3))
                        )(cons([sym("movz"), 0, 0, 0], __th_2))
                )(cons([sym("lbl"), ".Lr4b_done"], __th_1))
        )(a6)
    )

# Emit `rt_r4_swizzle4_hw(x0=dst, x1=src, x2=perm, x3=cnt_px4, x4=mode) -> x0=0`.
# Builds 16B TBL index mask (`[sp..sp+15]`) and OR-0xff mask (`[sp+16..sp+31]`), then runs NEON 4 px/iter.
# local
def xa_r4a_swizzle4_ir(lbl):
    return reverse(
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
                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                    lambda __th_38:
                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                            lambda __th_39:
                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                    lambda __th_40:
                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                            lambda __th_41:
                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                    lambda __th_42:
                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                            lambda __th_43:
                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                    lambda __th_44:
                                                                                                                                                                                                                                                                                                                                                                        (lambda __th_45: cons([sym("ret")], __th_45))(cons([sym("str-x"), 31, 28, 224], __th_44))
                                                                                                                                                                                                                                                                                                                                                                )(cons([sym("movz"), 0, 0, 0], __th_43))
                                                                                                                                                                                                                                                                                                                                                        )(cons([sym("add-i"), 31, 31, 32], __th_42))
                                                                                                                                                                                                                                                                                                                                                )(cons([sym("cbnz"), 3, ".Lr4sw_lp"], __th_41))
                                                                                                                                                                                                                                                                                                                                        )(cons([sym("sub-i"), 3, 3, 4], __th_40))
                                                                                                                                                                                                                                                                                                                                )(cons(xa_r4a_r2(1015088128, 0, 0), __th_39))
                                                                                                                                                                                                                                                                                                                        )(cons([sym("v-orr"), sym("b16"), 0, 0, 2], __th_38))
                                                                                                                                                                                                                                                                                                                )(cons(xa_r4a_r3(1308622848, 0, 0, 1), __th_37))
                                                                                                                                                                                                                                                                                                        )(cons(xa_r4a_r2(1019282432, 0, 1), __th_36))
                                                                                                                                                                                                                                                                                                )(cons([sym("lbl"), ".Lr4sw_lp"], __th_35))
                                                                                                                                                                                                                                                                                        )(cons([sym("ldr-q"), 2, 31, 16], __th_34))
                                                                                                                                                                                                                                                                                )(cons([sym("ldr-q"), 1, 31, 0], __th_33))
                                                                                                                                                                                                                                                                        )(cons([sym("bcond"), "lo", ".Lr4sw_m"], __th_32))
                                                                                                                                                                                                                                                                )(cons([sym("cmp-i"), 5, 16], __th_31))
                                                                                                                                                                                                                                                        )(cons([sym("add-i"), 5, 5, 1], __th_30))
                                                                                                                                                                                                                                                )(cons([sym("lbl"), ".Lr4sw_n"], __th_29))
                                                                                                                                                                                                                                        )(cons([sym("str-b"), 11, 10, 16], __th_28))
                                                                                                                                                                                                                                )(cons([sym("lbl"), ".Lr4sw_ff"], __th_27))
                                                                                                                                                                                                                        )(cons([sym("b"), ".Lr4sw_n"], __th_26))
                                                                                                                                                                                                                )(cons([sym("str-b"), 31, 10, 16], __th_25))
                                                                                                                                                                                                        )(cons([sym("bcond"), "eq", ".Lr4sw_ff"], __th_24))
                                                                                                                                                                                                )(cons([sym("cmp-i"), 8, 5], __th_23))
                                                                                                                                                                                        )(cons([sym("str-b"), 11, 10, 0], __th_22))
                                                                                                                                                                                )(cons([sym("add-r"), 10, 17, 5], __th_21))
                                                                                                                                                                        )(cons([sym("movz"), 11, 255, 0], __th_20))
                                                                                                                                                                )(cons([sym("lbl"), ".Lr4sw_c"], __th_19))
                                                                                                                                                        )(cons([sym("b"), ".Lr4sw_n"], __th_18))
                                                                                                                                                )(cons([sym("str-b"), 31, 10, 16], __th_17))
                                                                                                                                        )(cons([sym("str-b"), 8, 10, 0], __th_16))
                                                                                                                                )(cons([sym("add-r"), 10, 17, 5], __th_15))
                                                                                                                        )(cons([sym("add-r"), 8, 8, 9], __th_14))
                                                                                                                )(cons([sym("bcond"), "ge", ".Lr4sw_c"], __th_13))
                                                                                                        )(cons([sym("cmp-i"), 8, 4], __th_12))
                                                                                                )(cons([sym("ubfm"), 9, 9, 62, 61], __th_11))
                                                                                        )(cons([sym("ubfm"), 9, 5, 2, 63], __th_10))
                                                                                )(cons([sym("ubfm"), 8, 8, 0, 2], __th_9))
                                                                        )(cons([sym("lsrv"), 8, 2, 7], __th_8))
                                                                )(cons([sym("add-r"), 7, 7, 6], __th_7))
                                                        )(cons([sym("add-r"), 7, 6, 6], __th_6))
                                                )(cons([sym("ubfm"), 6, 5, 0, 1], __th_5))
                                        )(cons([sym("lbl"), ".Lr4sw_m"], __th_4))
                                )(cons([sym("movz"), 5, 0, 0], __th_3))
                        )(cons([sym("add-i"), 17, 31, 0], __th_2))
                )(cons([sym("sub-i"), 31, 31, 32], __th_1))
        )([[sym("lbl"), lbl]])
    )

# Emit `rt_r4_deinterleave_hw(x0=dst, x1=dstr, x2=src, x3=ch, x4=cnt16, x5=mode) -> x0=0`.
# Native ARMv8 NEON `ld2`/`ld3`/`ld4` 16 pixels/iter.
# local
def xa_r4a_deinterleave_ir(lbl):
    return reverse(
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
                                                                                                                                                                                                                                                                                (lambda __th_34: cons([sym("ret")], __th_34))(cons([sym("str-x"), 31, 28, 224], __th_33))
                                                                                                                                                                                                                                                                        )(cons([sym("movz"), 0, 0, 0], __th_32))
                                                                                                                                                                                                                                                                )(cons([sym("lbl"), ".Lr4d_ok"], __th_31))
                                                                                                                                                                                                                                                        )(cons([sym("cbnz"), 4, ".Lr4d_3"], __th_30))
                                                                                                                                                                                                                                                )(cons([sym("sub-i"), 4, 4, 16], __th_29))
                                                                                                                                                                                                                                        )(cons(xa_r4a_r2(1015088128, 2, 7), __th_28))
                                                                                                                                                                                                                                )(cons(xa_r4a_r2(1015088128, 1, 6), __th_27))
                                                                                                                                                                                                                        )(cons(xa_r4a_r2(1015088128, 0, 0), __th_26))
                                                                                                                                                                                                                )(cons(xa_r4a_r2(1289699328, 0, 2), __th_25))
                                                                                                                                                                                                        )(cons([sym("lbl"), ".Lr4d_3"], __th_24))
                                                                                                                                                                                                )(cons([sym("b"), ".Lr4d_ok"], __th_23))
                                                                                                                                                                                        )(cons([sym("cbnz"), 4, ".Lr4d_2"], __th_22))
                                                                                                                                                                                )(cons([sym("sub-i"), 4, 4, 16], __th_21))
                                                                                                                                                                        )(cons(xa_r4a_r2(1015088128, 1, 6), __th_20))
                                                                                                                                                                )(cons(xa_r4a_r2(1015088128, 0, 0), __th_19))
                                                                                                                                                        )(cons(xa_r4a_r2(1289715712, 0, 2), __th_18))
                                                                                                                                                )(cons([sym("lbl"), ".Lr4d_2"], __th_17))
                                                                                                                                        )(cons([sym("b"), ".Lr4d_ok"], __th_16))
                                                                                                                                )(cons([sym("cbnz"), 4, ".Lr4d_4"], __th_15))
                                                                                                                        )(cons([sym("sub-i"), 4, 4, 16], __th_14))
                                                                                                                )(cons(xa_r4a_r2(1015088128, 3, 8), __th_13))
                                                                                                        )(cons(xa_r4a_r2(1015088128, 2, 7), __th_12))
                                                                                                )(cons(xa_r4a_r2(1015088128, 1, 6), __th_11))
                                                                                        )(cons(xa_r4a_r2(1015088128, 0, 0), __th_10))
                                                                                )(cons(xa_r4a_r2(1289682944, 0, 2), __th_9))
                                                                        )(cons([sym("lbl"), ".Lr4d_4"], __th_8))
                                                                )(cons([sym("bcond"), "eq", ".Lr4d_3"], __th_7))
                                                        )(cons([sym("cmp-i"), 3, 3], __th_6))
                                                )(cons([sym("bcond"), "eq", ".Lr4d_2"], __th_5))
                                        )(cons([sym("cmp-i"), 3, 2], __th_4))
                                )(cons([sym("add-r"), 8, 7, 1], __th_3))
                        )(cons([sym("add-r"), 7, 6, 1], __th_2))
                )(cons([sym("add-r"), 6, 0, 1], __th_1))
        )([[sym("lbl"), lbl]])
    )

# Emit `rt_r4_interleave_hw(x0=dst, x1=src, x2=sstr, x3=ch, x4=cnt16, x5=mode) -> x0=0`.
# Native ARMv8 NEON `st2`/`st3`/`st4` 16 pixels/iter.
# local
def xa_r4a_interleave_ir(lbl):
    return reverse(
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
                                                                                                                                                                                                                                                                                (lambda __th_34: cons([sym("ret")], __th_34))(cons([sym("str-x"), 31, 28, 224], __th_33))
                                                                                                                                                                                                                                                                        )(cons([sym("movz"), 0, 0, 0], __th_32))
                                                                                                                                                                                                                                                                )(cons([sym("lbl"), ".Lr4i_ok"], __th_31))
                                                                                                                                                                                                                                                        )(cons([sym("cbnz"), 4, ".Lr4i_3"], __th_30))
                                                                                                                                                                                                                                                )(cons([sym("sub-i"), 4, 4, 16], __th_29))
                                                                                                                                                                                                                                        )(cons(xa_r4a_r2(1285505024, 0, 0), __th_28))
                                                                                                                                                                                                                                )(cons(xa_r4a_r2(1019282432, 2, 7), __th_27))
                                                                                                                                                                                                                        )(cons(xa_r4a_r2(1019282432, 1, 6), __th_26))
                                                                                                                                                                                                                )(cons(xa_r4a_r2(1019282432, 0, 1), __th_25))
                                                                                                                                                                                                        )(cons([sym("lbl"), ".Lr4i_3"], __th_24))
                                                                                                                                                                                                )(cons([sym("b"), ".Lr4i_ok"], __th_23))
                                                                                                                                                                                        )(cons([sym("cbnz"), 4, ".Lr4i_2"], __th_22))
                                                                                                                                                                                )(cons([sym("sub-i"), 4, 4, 16], __th_21))
                                                                                                                                                                        )(cons(xa_r4a_r2(1285521408, 0, 0), __th_20))
                                                                                                                                                                )(cons(xa_r4a_r2(1019282432, 1, 6), __th_19))
                                                                                                                                                        )(cons(xa_r4a_r2(1019282432, 0, 1), __th_18))
                                                                                                                                                )(cons([sym("lbl"), ".Lr4i_2"], __th_17))
                                                                                                                                        )(cons([sym("b"), ".Lr4i_ok"], __th_16))
                                                                                                                                )(cons([sym("cbnz"), 4, ".Lr4i_4"], __th_15))
                                                                                                                        )(cons([sym("sub-i"), 4, 4, 16], __th_14))
                                                                                                                )(cons(xa_r4a_r2(1285488640, 0, 0), __th_13))
                                                                                                        )(cons(xa_r4a_r2(1019282432, 3, 8), __th_12))
                                                                                                )(cons(xa_r4a_r2(1019282432, 2, 7), __th_11))
                                                                                        )(cons(xa_r4a_r2(1019282432, 1, 6), __th_10))
                                                                                )(cons(xa_r4a_r2(1019282432, 0, 1), __th_9))
                                                                        )(cons([sym("lbl"), ".Lr4i_4"], __th_8))
                                                                )(cons([sym("bcond"), "eq", ".Lr4i_3"], __th_7))
                                                        )(cons([sym("cmp-i"), 3, 3], __th_6))
                                                )(cons([sym("bcond"), "eq", ".Lr4i_2"], __th_5))
                                        )(cons([sym("cmp-i"), 3, 2], __th_4))
                                )(cons([sym("add-r"), 8, 7, 2], __th_3))
                        )(cons([sym("add-r"), 7, 6, 2], __th_2))
                )(cons([sym("add-r"), 6, 1, 2], __th_1))
        )([[sym("lbl"), lbl]])
    )

# Emit NEON lane-loader for `rt_r4_macc_u8_hw`: loads 16 u8s from `[x9]` with stride `x10` into `v16`.
# local
def xa_r4a_macc_load(acc):
    __th_1 = acc
    __th_2 = cons([sym("cmp-i"), 10, 1], __th_1)
    __th_3 = cons([sym("bcond"), "eq", ".Lr4m_s1"], __th_2)
    __th_4 = cons([sym("add-i"), 11, 10, 4], __th_3)
    __th_5 = cons([sym("cbz"), 11, ".Lr4m_sm4"], __th_4)
    __th_6 = cons([sym("add-i"), 11, 10, 2], __th_5)
    __th_7 = cons([sym("cbz"), 11, ".Lr4m_sm2"], __th_6)
    __th_8 = cons([sym("cmp-i"), 10, 0], __th_7)
    __th_9 = cons([sym("bcond"), "eq", ".Lr4m_s0"], __th_8)
    __th_10 = cons([sym("cmp-i"), 10, 2], __th_9)
    __th_11 = cons([sym("bcond"), "eq", ".Lr4m_s2"], __th_10)
    __th_12 = cons([sym("cmp-i"), 10, 3], __th_11)
    __th_13 = cons([sym("bcond"), "eq", ".Lr4m_s3"], __th_12)
    __th_14 = cons(xa_r4a_r2(1289682944, 16, 9), __th_13)
    __th_15 = cons([sym("b"), ".Lr4m_ld"], __th_14)
    __th_16 = cons([sym("lbl"), ".Lr4m_s1"], __th_15)
    __th_17 = cons(xa_r4a_r2(1019282432, 16, 9), __th_16)
    __th_18 = cons([sym("b"), ".Lr4m_ld"], __th_17)
    __th_19 = cons([sym("lbl"), ".Lr4m_sm4"], __th_18)
    __th_20 = cons(xa_r4a_r2(1019282432, 16, 9), __th_19)
    __th_21 = cons(xa_r4a_r3(1308622848, 16, 16, 7), __th_20)
    __th_22 = cons([sym("b"), ".Lr4m_ld"], __th_21)
    __th_23 = cons([sym("lbl"), ".Lr4m_sm2"], __th_22)
    __th_24 = cons(xa_r4a_r2(4232086528, 16, 9), __th_23)
    __th_25 = cons(xa_r4a_r3(1308637184, 16, 16, 16), __th_24)
    __th_26 = cons([sym("b"), ".Lr4m_ld"], __th_25)
    __th_27 = cons([sym("lbl"), ".Lr4m_s0"], __th_26)
    __th_28 = cons([sym("ldr-b"), 11, 9, 0], __th_27)
    __th_29 = cons(xa_r4a_r2(1308691456, 16, 11), __th_28)
    __th_30 = cons([sym("b"), ".Lr4m_ld"], __th_29)
    __th_31 = cons([sym("lbl"), ".Lr4m_s2"], __th_30)
    __th_32 = cons(xa_r4a_r2(1289715712, 16, 9), __th_31)
    __th_33 = cons([sym("b"), ".Lr4m_ld"], __th_32)
    __th_34 = cons([sym("lbl"), ".Lr4m_s3"], __th_33)
    __th_35 = cons(xa_r4a_r2(1289699328, 16, 9), __th_34)
    return cons([sym("lbl"), ".Lr4m_ld"], __th_35)

# Emit `rt_r4_macc_u8_hw(x0=dst, x1=ptrs, x2=spec, x3=cnt16, x4=mode) -> x0=0`.
# Unified 32-bit NEON `mla.4s` handling all |c_k| <= 65535 and all st_k in {0,1,2,3,4,-2,-4} at 16 B/iter.
# local
def xa_r4a_macc_u8_ir(lbl):
    a0 = xa_be_a64_emit_imm64_onto(
        6,
        1012760212052510728,
        xa_be_a64_emit_imm64_onto(
            5,
            434038829347897344,
            cons([sym("sub-i"), 31, 31, 48], [[sym("lbl"), lbl]])
        )
    )
    a1 = (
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
                                                                                                                                                                                                                                                    cons([sym("ldr-x"), 10, 15, 48], __th_30)
                                                                                                                                                                                                                                            )(cons([sym("add-r"), 15, 2, 13], __th_29))
                                                                                                                                                                                                                                    )(cons([sym("ldr-x"), 9, 14, 0], __th_28))
                                                                                                                                                                                                                            )(cons([sym("add-r"), 14, 17, 13], __th_27))
                                                                                                                                                                                                                    )(cons([sym("ubfm"), 13, 8, 61, 60], __th_26))
                                                                                                                                                                                                            )(cons([sym("lbl"), ".Lr4m_in"], __th_25))
                                                                                                                                                                                                    )(cons([sym("movz"), 8, 0, 0], __th_24))
                                                                                                                                                                                            )(cons([sym("v-mov"), 3, 5], __th_23))
                                                                                                                                                                                    )(cons([sym("v-mov"), 2, 5], __th_22))
                                                                                                                                                                            )(cons([sym("v-mov"), 1, 5], __th_21))
                                                                                                                                                                    )(cons([sym("v-mov"), 0, 5], __th_20))
                                                                                                                                                            )(cons([sym("lbl"), ".Lr4m_out"], __th_19))
                                                                                                                                                    )(cons([sym("ldr-x"), 12, 2, 0], __th_18))
                                                                                                                                            )(cons(xa_r4a_r2(1308888064, 6, 6), __th_17))
                                                                                                                                    )(cons([sym("sub-r"), 6, 31, 6], __th_16))
                                                                                                                            )(cons([sym("ldr-x"), 6, 2, 88], __th_15))
                                                                                                                    )(cons(xa_r4a_r2(1308888064, 5, 5), __th_14))
                                                                                                            )(cons([sym("ldr-x"), 5, 2, 80], __th_13))
                                                                                                    )(cons([sym("str-x"), 5, 31, 24], __th_12))
                                                                                            )(cons([sym("ldr-x"), 5, 1, 24], __th_11))
                                                                                    )(cons([sym("str-x"), 5, 31, 16], __th_10))
                                                                            )(cons([sym("ldr-x"), 5, 1, 16], __th_9))
                                                                    )(cons([sym("str-x"), 5, 31, 8], __th_8))
                                                            )(cons([sym("ldr-x"), 5, 1, 8], __th_7))
                                                    )(cons([sym("str-x"), 5, 31, 0], __th_6))
                                            )(cons([sym("ldr-x"), 5, 1, 0], __th_5))
                                    )(cons([sym("ldr-q"), 7, 31, 32], __th_4))
                            )(cons([sym("str-x"), 6, 31, 40], __th_3))
                    )(cons([sym("str-x"), 5, 31, 32], __th_2))
            )(cons([sym("add-i"), 17, 31, 0], __th_1))
    )(a0)
    a2 = xa_r4a_macc_load(a1)
    return reverse(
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
                                                                                                                                                                                                                                                                        (lambda __th_33: cons([sym("ret")], __th_33))(cons([sym("str-x"), 31, 28, 224], __th_32))
                                                                                                                                                                                                                                                                )(cons([sym("movz"), 0, 0, 0], __th_31))
                                                                                                                                                                                                                                                        )(cons([sym("add-i"), 31, 31, 48], __th_30))
                                                                                                                                                                                                                                                )(cons([sym("cbnz"), 3, ".Lr4m_out"], __th_29))
                                                                                                                                                                                                                                        )(cons([sym("sub-i"), 3, 3, 16], __th_28))
                                                                                                                                                                                                                                )(cons(xa_r4a_r2(1015088128, 0, 0), __th_27))
                                                                                                                                                                                                                        )(cons(xa_r4a_r2(1847666688, 0, 2), __th_26))
                                                                                                                                                                                                                )(cons(xa_r4a_r2(773924864, 0, 0), __th_25))
                                                                                                                                                                                                        )(cons(xa_r4a_r2(1314998272, 2, 3), __th_24))
                                                                                                                                                                                                )(cons(xa_r4a_r2(241256448, 2, 2), __th_23))
                                                                                                                                                                                        )(cons(xa_r4a_r2(1314998272, 0, 1), __th_22))
                                                                                                                                                                                )(cons(xa_r4a_r2(241256448, 0, 0), __th_21))
                                                                                                                                                                        )(cons(xa_r4a_r3(1319126016, 3, 3, 6), __th_20))
                                                                                                                                                                )(cons(xa_r4a_r3(1319126016, 2, 2, 6), __th_19))
                                                                                                                                                        )(cons(xa_r4a_r3(1319126016, 1, 1, 6), __th_18))
                                                                                                                                                )(cons(xa_r4a_r3(1319126016, 0, 0, 6), __th_17))
                                                                                                                                        )(cons([sym("bcond"), "lo", ".Lr4m_in"], __th_16))
                                                                                                                                )(cons([sym("cmp-r"), 8, 12], __th_15))
                                                                                                                        )(cons([sym("add-i"), 8, 8, 1], __th_14))
                                                                                                                )(cons([sym("v-mla"), sym("s4"), 3, 20, 4], __th_13))
                                                                                                        )(cons(xa_r4a_r2(1863361536, 20, 22), __th_12))
                                                                                                )(cons([sym("v-mla"), sym("s4"), 2, 19, 4], __th_11))
                                                                                        )(cons(xa_r4a_r2(789619712, 19, 22), __th_10))
                                                                                )(cons([sym("v-mla"), sym("s4"), 1, 18, 4], __th_9))
                                                                        )(cons(xa_r4a_r2(1863361536, 18, 21), __th_8))
                                                                )(cons([sym("v-mla"), sym("s4"), 0, 17, 4], __th_7))
                                                        )(cons(xa_r4a_r2(789619712, 17, 21), __th_6))
                                                )(cons(xa_r4a_r2(1862837248, 22, 16), __th_5))
                                        )(cons(xa_r4a_r2(789095424, 21, 16), __th_4))
                                )(cons(xa_r4a_r2(1308888064, 4, 11), __th_3))
                        )(cons([sym("ldr-x"), 11, 15, 16], __th_2))
                )(cons([sym("str-x"), 9, 14, 0], __th_1))
        )(a2)
    )

# Emit `rt_r4_resample_h_hw(x0=dst16, x1=src, x2=tidx, x3=tw, x4=toff, x5=params) -> x0=0`.
# NEON ch==4 horizontal resampler with exact 64-bit `smlal`/`smlal2` accumulators + deterministic clamp_i32.
# local
def xa_r4a_resample_h_ir(lbl):
    return reverse(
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
                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                    lambda __th_38:
                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                            lambda __th_39:
                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                    lambda __th_40:
                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                            lambda __th_41:
                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                    lambda __th_42:
                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                            lambda __th_43:
                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                    lambda __th_44:
                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                            lambda __th_45:
                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                    lambda __th_46:
                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                            lambda __th_47:
                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                    lambda __th_48:
                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                            lambda __th_49:
                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                    lambda __th_50:
                                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                                            lambda __th_51:
                                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                                    lambda __th_52:
                                                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                                                            lambda __th_53:
                                                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                                                    lambda __th_54:
                                                                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                                                                            lambda __th_55:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                    lambda __th_56:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                            lambda __th_57:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    lambda __th_58:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            lambda __th_59:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    lambda __th_60:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            lambda __th_61:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    lambda __th_62:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            lambda __th_63:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    lambda __th_64:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            lambda __th_65:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    lambda __th_66:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            lambda __th_67:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    lambda __th_68:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            lambda __th_69:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    lambda __th_70:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            lambda __th_71:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    lambda __th_72:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            lambda __th_73:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    lambda __th_74:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            lambda __th_75:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    lambda __th_76:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            lambda __th_77:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (lambda __th_78: cons([sym("ret")], __th_78))(cons([sym("str-x"), 31, 28, 224], __th_77))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        )(cons([sym("movz"), 0, 0, 0], __th_76))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                )(cons([sym("add-i"), 31, 31, 32], __th_75))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        )(cons([sym("lbl"), ".Lr4rh_ok"], __th_74))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                )(cons([sym("b"), ".Lr4rh_d"], __th_73))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        )(cons([sym("add-i"), 10, 10, 1], __th_72))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                )(cons([sym("bcond"), "lo", ".Lr4rh_c"], __th_71))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        )(cons([sym("cmp-i"), 12, 4], __th_70))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                )(cons([sym("add-i"), 12, 12, 1], __th_69))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        )(cons([sym("str-w"), 15, 14, 0], __th_68))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                )(cons([sym("add-r"), 14, 0, 14], __th_67))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        )(cons([sym("ubfm"), 14, 14, 62, 61], __th_66))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                )(cons([sym("add-r"), 14, 14, 12], __th_65))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        )(cons([sym("ubfm"), 14, 10, 62, 61], __th_64))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                )(cons([sym("lbl"), ".Lr4rh_st"], __th_63))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        )(cons([sym("mov-rr"), 15, 16], __th_62))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                )(cons([sym("bcond"), "le", ".Lr4rh_st"], __th_61))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        )(cons([sym("cmp-r"), 15, 16], __th_60))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                )(cons([sym("movk"), 16, 65535, 0], __th_59))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        )(cons([sym("movz"), 16, 32767, 1], __th_58))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                )(cons([sym("lbl"), ".Lr4rh_hi"], __th_57))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                        )(cons([sym("mov-rr"), 15, 16], __th_56))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                )(cons([sym("bcond"), "ge", ".Lr4rh_hi"], __th_55))
                                                                                                                                                                                                                                                                                                                                                                                                                                                        )(cons([sym("cmp-r"), 15, 16], __th_54))
                                                                                                                                                                                                                                                                                                                                                                                                                                                )(cons([sym("ubfm"), 16, 16, 33, 32], __th_53))
                                                                                                                                                                                                                                                                                                                                                                                                                                        )(cons([sym("movn"), 16, 0, 0], __th_52))
                                                                                                                                                                                                                                                                                                                                                                                                                                )(cons([sym("lbl"), ".Lr4rh_cl"], __th_51))
                                                                                                                                                                                                                                                                                                                                                                                                                        )(cons([sym("udiv"), 15, 15, 9], __th_50))
                                                                                                                                                                                                                                                                                                                                                                                                                )(cons([sym("add-r"), 15, 15, 8], __th_49))
                                                                                                                                                                                                                                                                                                                                                                                                        )(cons([sym("ubfm"), 15, 15, 56, 55], __th_48))
                                                                                                                                                                                                                                                                                                                                                                                                )(cons([sym("lbl"), ".Lr4rh_div"], __th_47))
                                                                                                                                                                                                                                                                                                                                                                                        )(cons([sym("b"), ".Lr4rh_cl"], __th_46))
                                                                                                                                                                                                                                                                                                                                                                                )(cons([sym("asrv"), 15, 15, 9], __th_45))
                                                                                                                                                                                                                                                                                                                                                                        )(cons([sym("add-r"), 15, 15, 8], __th_44))
                                                                                                                                                                                                                                                                                                                                                                )(cons([sym("cbnz"), 7, ".Lr4rh_div"], __th_43))
                                                                                                                                                                                                                                                                                                                                                        )(cons([sym("ldr-x"), 15, 14, 0], __th_42))
                                                                                                                                                                                                                                                                                                                                                )(cons([sym("add-r"), 14, 17, 14], __th_41))
                                                                                                                                                                                                                                                                                                                                        )(cons([sym("ubfm"), 14, 12, 61, 60], __th_40))
                                                                                                                                                                                                                                                                                                                                )(cons([sym("lbl"), ".Lr4rh_c"], __th_39))
                                                                                                                                                                                                                                                                                                                        )(cons([sym("movz"), 12, 0, 0], __th_38))
                                                                                                                                                                                                                                                                                                                )(cons([sym("str-q"), 1, 31, 16], __th_37))
                                                                                                                                                                                                                                                                                                        )(cons([sym("str-q"), 0, 31, 0], __th_36))
                                                                                                                                                                                                                                                                                                )(cons([sym("lbl"), ".Lr4rh_fin"], __th_35))
                                                                                                                                                                                                                                                                                        )(cons([sym("b"), ".Lr4rh_t"], __th_34))
                                                                                                                                                                                                                                                                                )(cons([sym("add-i"), 12, 12, 1], __th_33))
                                                                                                                                                                                                                                                                        )(cons(xa_r4a_r3(1319141376, 1, 2, 3), __th_32))
                                                                                                                                                                                                                                                                )(cons(xa_r4a_r3(245399552, 0, 2, 3), __th_31))
                                                                                                                                                                                                                                                        )(cons(xa_r4a_r2(1308888064, 3, 15), __th_30))
                                                                                                                                                                                                                                                )(cons([sym("ldr-x"), 15, 15, 0], __th_29))
                                                                                                                                                                                                                                        )(cons([sym("add-r"), 15, 3, 14], __th_28))
                                                                                                                                                                                                                                )(cons(xa_r4a_r2(789619712, 2, 2), __th_27))
                                                                                                                                                                                                                        )(cons(xa_r4a_r2(789095424, 2, 2), __th_26))
                                                                                                                                                                                                                )(cons(xa_r4a_r2(3175088128, 2, 15), __th_25))
                                                                                                                                                                                                        )(cons([sym("add-r"), 15, 1, 15], __th_24))
                                                                                                                                                                                                )(cons([sym("ubfm"), 15, 15, 62, 61], __th_23))
                                                                                                                                                                                        )(cons([sym("ldr-x"), 15, 15, 0], __th_22))
                                                                                                                                                                                )(cons([sym("add-r"), 15, 2, 14], __th_21))
                                                                                                                                                                        )(cons([sym("ubfm"), 14, 12, 61, 60], __th_20))
                                                                                                                                                                )(cons([sym("bcond"), "hs", ".Lr4rh_fin"], __th_19))
                                                                                                                                                        )(cons([sym("cmp-r"), 12, 13], __th_18))
                                                                                                                                                )(cons([sym("lbl"), ".Lr4rh_t"], __th_17))
                                                                                                                                        )(cons([sym("v-movi0"), 1], __th_16))
                                                                                                                                )(cons([sym("v-movi0"), 0], __th_15))
                                                                                                                        )(cons([sym("ldr-x"), 13, 11, 8], __th_14))
                                                                                                                )(cons([sym("ldr-x"), 12, 11, 0], __th_13))
                                                                                                        )(cons([sym("add-r"), 11, 4, 11], __th_12))
                                                                                                )(cons([sym("ubfm"), 11, 10, 61, 60], __th_11))
                                                                                        )(cons([sym("bcond"), "hs", ".Lr4rh_ok"], __th_10))
                                                                                )(cons([sym("cmp-r"), 10, 6], __th_9))
                                                                        )(cons([sym("lbl"), ".Lr4rh_d"], __th_8))
                                                                )(cons([sym("movz"), 10, 0, 0], __th_7))
                                                        )(cons([sym("ldr-x"), 9, 5, 32], __th_6))
                                                )(cons([sym("ldr-x"), 8, 5, 24], __th_5))
                                        )(cons([sym("ldr-x"), 7, 5, 16], __th_4))
                                )(cons([sym("ldr-x"), 6, 5, 0], __th_3))
                        )(cons([sym("add-i"), 17, 31, 0], __th_2))
                )(cons([sym("sub-i"), 31, 31, 32], __th_1))
        )([[sym("lbl"), lbl]])
    )

# Emit `rt_r4_resample_v16_hw(x0=dst, x1=hbuf, x2=hstr, x3=tidx, x4=tw, x5=desc) -> x0=0`.
# NEON vertical resampler with exact 64-bit `smlal`/`smlal2` accumulators for all i32 hbuf values.
# local
def xa_r4a_resample_v16_ir(lbl):
    return reverse(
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
                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                    lambda __th_38:
                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                            lambda __th_39:
                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                    lambda __th_40:
                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                            lambda __th_41:
                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                    lambda __th_42:
                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                            lambda __th_43:
                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                    lambda __th_44:
                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                            lambda __th_45:
                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                    lambda __th_46:
                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                            lambda __th_47:
                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                    lambda __th_48:
                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                            lambda __th_49:
                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                    lambda __th_50:
                                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                                            lambda __th_51:
                                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                                    lambda __th_52:
                                                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                                                            lambda __th_53:
                                                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                                                    lambda __th_54:
                                                                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                                                                            lambda __th_55:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                    lambda __th_56:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                            lambda __th_57:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    lambda __th_58:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            lambda __th_59:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    lambda __th_60:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            lambda __th_61:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    lambda __th_62:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            lambda __th_63:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    lambda __th_64:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            lambda __th_65:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    lambda __th_66:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            lambda __th_67:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    lambda __th_68:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            lambda __th_69:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    lambda __th_70:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            lambda __th_71:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    lambda __th_72:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            lambda __th_73:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    lambda __th_74:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        (lambda __th_75: cons([sym("ret")], __th_75))(cons([sym("str-x"), 31, 28, 224], __th_74))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                )(cons([sym("movz"), 0, 0, 0], __th_73))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        )(cons([sym("add-i"), 31, 31, 32], __th_72))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                )(cons([sym("lbl"), ".Lr4rv_ok"], __th_71))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        )(cons([sym("b"), ".Lr4rv_k"], __th_70))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                )(cons([sym("add-i"), 11, 11, 4], __th_69))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        )(cons([sym("bcond"), "lo", ".Lr4rv_c"], __th_68))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                )(cons([sym("cmp-i"), 12, 4], __th_67))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        )(cons([sym("add-i"), 12, 12, 1], __th_66))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                )(cons([sym("str-b"), 15, 14, 0], __th_65))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        )(cons([sym("add-r"), 14, 0, 14], __th_64))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                )(cons([sym("add-r"), 14, 11, 12], __th_63))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        )(cons([sym("lbl"), ".Lr4rv_st"], __th_62))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                )(cons([sym("movz"), 15, 255, 0], __th_61))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        )(cons([sym("bcond"), "le", ".Lr4rv_st"], __th_60))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                )(cons([sym("cmp-i"), 15, 255], __th_59))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        )(cons([sym("lbl"), ".Lr4rv_hi"], __th_58))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                )(cons([sym("movz"), 15, 0, 0], __th_57))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                        )(cons([sym("bcond"), "ge", ".Lr4rv_hi"], __th_56))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                )(cons([sym("cmp-i"), 15, 0], __th_55))
                                                                                                                                                                                                                                                                                                                                                                                                                                                        )(cons([sym("lbl"), ".Lr4rv_cl"], __th_54))
                                                                                                                                                                                                                                                                                                                                                                                                                                                )(cons([sym("udiv"), 15, 15, 10], __th_53))
                                                                                                                                                                                                                                                                                                                                                                                                                                        )(cons([sym("lbl"), ".Lr4rv_dp"], __th_52))
                                                                                                                                                                                                                                                                                                                                                                                                                                )(cons([sym("b"), ".Lr4rv_cl"], __th_51))
                                                                                                                                                                                                                                                                                                                                                                                                                        )(cons([sym("movz"), 15, 0, 0], __th_50))
                                                                                                                                                                                                                                                                                                                                                                                                                )(cons([sym("bcond"), "gt", ".Lr4rv_dp"], __th_49))
                                                                                                                                                                                                                                                                                                                                                                                                        )(cons([sym("cmp-i"), 15, 0], __th_48))
                                                                                                                                                                                                                                                                                                                                                                                                )(cons([sym("lbl"), ".Lr4rv_div"], __th_47))
                                                                                                                                                                                                                                                                                                                                                                                        )(cons([sym("b"), ".Lr4rv_cl"], __th_46))
                                                                                                                                                                                                                                                                                                                                                                                )(cons([sym("asrv"), 15, 15, 10], __th_45))
                                                                                                                                                                                                                                                                                                                                                                        )(cons([sym("cbnz"), 8, ".Lr4rv_div"], __th_44))
                                                                                                                                                                                                                                                                                                                                                                )(cons([sym("add-r"), 15, 15, 9], __th_43))
                                                                                                                                                                                                                                                                                                                                                        )(cons([sym("ldr-x"), 15, 14, 0], __th_42))
                                                                                                                                                                                                                                                                                                                                                )(cons([sym("add-r"), 14, 17, 14], __th_41))
                                                                                                                                                                                                                                                                                                                                        )(cons([sym("ubfm"), 14, 12, 61, 60], __th_40))
                                                                                                                                                                                                                                                                                                                                )(cons([sym("lbl"), ".Lr4rv_c"], __th_39))
                                                                                                                                                                                                                                                                                                                        )(cons([sym("movz"), 12, 0, 0], __th_38))
                                                                                                                                                                                                                                                                                                                )(cons([sym("str-q"), 1, 31, 16], __th_37))
                                                                                                                                                                                                                                                                                                        )(cons([sym("str-q"), 0, 31, 0], __th_36))
                                                                                                                                                                                                                                                                                                )(cons([sym("lbl"), ".Lr4rv_fin"], __th_35))
                                                                                                                                                                                                                                                                                        )(cons([sym("b"), ".Lr4rv_t"], __th_34))
                                                                                                                                                                                                                                                                                )(cons([sym("add-i"), 12, 12, 1], __th_33))
                                                                                                                                                                                                                                                                        )(cons(xa_r4a_r3(1319141376, 1, 2, 3), __th_32))
                                                                                                                                                                                                                                                                )(cons(xa_r4a_r3(245399552, 0, 2, 3), __th_31))
                                                                                                                                                                                                                                                        )(cons(xa_r4a_r2(1308888064, 3, 15), __th_30))
                                                                                                                                                                                                                                                )(cons([sym("ldr-x"), 15, 15, 0], __th_29))
                                                                                                                                                                                                                                        )(cons([sym("add-r"), 15, 4, 14], __th_28))
                                                                                                                                                                                                                                )(cons([sym("ldr-q"), 2, 15, 0], __th_27))
                                                                                                                                                                                                                        )(cons([sym("add-r"), 15, 1, 15], __th_26))
                                                                                                                                                                                                                )(cons([sym("ubfm"), 15, 15, 62, 61], __th_25))
                                                                                                                                                                                                        )(cons([sym("add-r"), 15, 15, 11], __th_24))
                                                                                                                                                                                                )(cons([sym("mul"), 15, 15, 2], __th_23))
                                                                                                                                                                                        )(cons([sym("sub-r"), 15, 15, 7], __th_22))
                                                                                                                                                                                )(cons([sym("ldr-x"), 15, 15, 0], __th_21))
                                                                                                                                                                        )(cons([sym("add-r"), 15, 3, 14], __th_20))
                                                                                                                                                                )(cons([sym("ubfm"), 14, 12, 61, 60], __th_19))
                                                                                                                                                        )(cons([sym("bcond"), "hs", ".Lr4rv_fin"], __th_18))
                                                                                                                                                )(cons([sym("cmp-r"), 12, 13], __th_17))
                                                                                                                                        )(cons([sym("lbl"), ".Lr4rv_t"], __th_16))
                                                                                                                                )(cons([sym("v-movi0"), 1], __th_15))
                                                                                                                        )(cons([sym("v-movi0"), 0], __th_14))
                                                                                                                )(cons([sym("ldr-x"), 13, 5, 24], __th_13))
                                                                                                        )(cons([sym("ldr-x"), 12, 5, 16], __th_12))
                                                                                                )(cons([sym("bcond"), "hs", ".Lr4rv_ok"], __th_11))
                                                                                        )(cons([sym("cmp-r"), 11, 6], __th_10))
                                                                                )(cons([sym("lbl"), ".Lr4rv_k"], __th_9))
                                                                        )(cons([sym("movz"), 11, 0, 0], __th_8))
                                                                )(cons([sym("ldr-x"), 10, 5, 56], __th_7))
                                                        )(cons([sym("ldr-x"), 9, 5, 48], __th_6))
                                                )(cons([sym("ldr-x"), 8, 5, 40], __th_5))
                                        )(cons([sym("ldr-x"), 7, 5, 32], __th_4))
                                )(cons([sym("ldr-x"), 6, 5, 8], __th_3))
                        )(cons([sym("add-i"), 17, 31, 0], __th_2))
                )(cons([sym("sub-i"), 31, 31, 32], __th_1))
        )([[sym("lbl"), lbl]])
    )

# Dispatch R4 hand-assembled AArch64 NEON `a64-media-hw` routines by name (returns nil if not an R4 leaf).
def xa_a64_r4_media_leaf_ir(fname, lbl):
    if al_equal(fname, "rt_r4_byte_op_hw"):
        return xa_r4a_byte_op_ir(lbl)
    elif al_equal(fname, "rt_r4_swizzle4_hw"):
        return xa_r4a_swizzle4_ir(lbl)
    elif al_equal(fname, "rt_r4_deinterleave_hw"):
        return xa_r4a_deinterleave_ir(lbl)
    elif al_equal(fname, "rt_r4_interleave_hw"):
        return xa_r4a_interleave_ir(lbl)
    elif al_equal(fname, "rt_r4_macc_u8_hw"):
        return xa_r4a_macc_u8_ir(lbl)
    elif al_equal(fname, "rt_r4_resample_h_hw"):
        return xa_r4a_resample_h_ir(lbl)
    elif al_equal(fname, "rt_r4_resample_v16_hw"):
        return xa_r4a_resample_v16_ir(lbl)
    else:
        return xa_a64_r5_media_leaf_ir(fname, lbl)

# Swap an ARMv8 relational condition code for operand-reversed `cmp b, a` (`nil` for non-relational `mi`/`pl`/`vs`/`vc`).
def xa_be_a64_swap_rel_cc(cc):
    if (al_equal(cc, "eq") or al_equal(cc, "e")):
        return "eq"
    elif al_equal(cc, "ne"):
        return "ne"
    elif (al_equal(cc, "lt") or al_equal(cc, "l")):
        return "gt"
    elif (al_equal(cc, "gt") or al_equal(cc, "g")):
        return "lt"
    elif al_equal(cc, "le"):
        return "ge"
    elif al_equal(cc, "ge"):
        return "le"
    elif (al_equal(cc, "lo") or al_equal(cc, "cc") or al_equal(cc, "b")):
        return "hi"
    elif (al_equal(cc, "hi") or al_equal(cc, "a")):
        return "lo"
    elif (al_equal(cc, "ls") or al_equal(cc, "be")):
        return "hs"
    elif (al_equal(cc, "hs") or al_equal(cc, "cs") or al_equal(cc, "ae")):
        return "ls"
    else:
        return None

# Fold `(ubfm/sbfm d rn ...) + (cmp-r d other) + <single rel-CC consumer>` -> `(cmp-r-{lsl|lsr|asr} other rn k) + <swapped consumer>`.
def xa_be_a64_pp_fold_shift_cmp_l(ins, i1, tail_2, lbl_m, lin_m, flag_m, call_use_m, single_ret_p, raw_mv_p):
    if ((tail_2 is None) or (flag_m is None) or (not al_eq(head(i1), sym("cmp-r")))):
        return None
    else:
        d = nth(1, ins)
        rn = nth(2, ins)
        sk = xa_be_a64_peep_shift_kind(ins)
        if ((sk is None) or
            (not (d < 31)) or
            (not (rn < 31)) or
            (not al_equal(nth(1, i1), d)) or
            al_equal(nth(2, i1), d) or
            (not (nth(2, i1) < 31))):
            return None
        else:
            other = nth(2, i1)
            i2 = head(tail_2)
            tail2 = tail(tail_2)
            op2 = head(i2)
            cop = (lambda __xar_k: (sym("cmp-r-lsl") if al_equal(__xar_k, sym("lsl")) else (sym("cmp-r-lsr") if al_equal(__xar_k, sym("lsr")) else sym("cmp-r-asr"))))(head(sk))
            ncmp = [cop, other, rn, tail(sk)]
            if al_eq(op2, sym("bcond")):
                scc = xa_be_a64_swap_rel_cc(nth(1, i2))
                tgt = nth(2, i2)
                if ((not (scc is None)) and
                    al_truthy(xa_be_a64_peep_flags_dead_both_p(tail2, tgt, flag_m)) and
                    al_truthy(xa_be_a64_pp_dead_at_lbl_p(d, tgt, lbl_m, lin_m)) and
                    al_truthy(xa_be_a64_pp_dead_after_p(
                        d,
                        tail2,
                        lbl_m,
                        lin_m,
                        call_use_m,
                        single_ret_p,
                        single_ret_p,
                        raw_mv_p,
                        32
                    ))):
                    return cons([ncmp, [sym("bcond"), scc, tgt]], tail2)
                else:
                    return None
            elif al_eq(op2, sym("cset")):
                scc = xa_be_a64_swap_rel_cc(nth(2, i2))
                if ((not (scc is None)) and
                    al_truthy(xa_be_a64_peep_flags_dead_next_p(tail2, flag_m, 16)) and
                    (al_equal(nth(1, i2), d) or
                        al_truthy(xa_be_a64_pp_dead_after_p(
                            d,
                            tail2,
                            lbl_m,
                            lin_m,
                            call_use_m,
                            single_ret_p,
                            single_ret_p,
                            raw_mv_p,
                            32
                        )))):
                    return cons([ncmp, [sym("cset"), nth(1, i2), scc]], tail2)
                else:
                    return None
            elif (al_eq(op2, sym("csel")) or
                al_eq(op2, sym("csinc")) or
                al_eq(op2, sym("csinv")) or
                al_eq(op2, sym("csneg")) or
                al_eq(op2, sym("fcsel-d"))):
                scc = xa_be_a64_swap_rel_cc(nth(4, i2))
                is_fp = al_eq(op2, sym("fcsel-d"))
                reads_d = (al_bool((not al_truthy(is_fp))) and (al_equal(nth(2, i2), d) or al_equal(nth(3, i2), d)))
                if ((not (scc is None)) and
                    (not al_truthy(reads_d)) and
                    al_truthy(xa_be_a64_peep_flags_dead_next_p(tail2, flag_m, 16)) and
                    (((not al_truthy(is_fp)) and al_equal(nth(1, i2), d)) or
                        al_truthy(xa_be_a64_pp_dead_after_p(
                            d,
                            tail2,
                            lbl_m,
                            lin_m,
                            call_use_m,
                            single_ret_p,
                            single_ret_p,
                            raw_mv_p,
                            32
                        )))):
                    return cons([ncmp, [op2, nth(1, i2), nth(2, i2), nth(3, i2), scc]], tail2)
                else:
                    return None
            else:
                return None

# True when `mid` is a pure non-flag, non-store, non-branch op safe to hoist across `(shift/mul d r1 [r2])`.
# local
def xa_be_a64_pp_g1_sink_mid_p(mid, d, r1, r2):
    op = head(mid)
    return (
        (
            lambda ud:
                (
                    None
                    if al_num_eq(ud, 536870911)
                    else (
                        lambda u, df:
                            (
                                al_bool(al_num_eq((u & al_wrap((1 << (d & 63)))), 0)) and
                                (
                                    al_bool(al_num_eq((df & al_wrap((1 << (d & 63)))), 0)) and
                                    (
                                        al_bool(al_num_eq((df & al_wrap((1 << (r1 & 63)))), 0)) and
                                        (al_bool((r2 < 0)) or al_bool(al_num_eq((df & al_wrap((1 << (r2 & 63)))), 0)))
                                    )
                                )
                            )
                    )((ud & 536870911), (ud >> 29))
                )
        )(xa_be_a64_peep_live_ud(mid, 0, 0, None))
        if al_truthy((lambda __xar_k: (True if al_equal(__xar_k, sym("movz")) or al_equal(__xar_k, sym("movn")) or al_equal(__xar_k, sym("mov-rr")) or al_equal(__xar_k, sym("add-i")) or al_equal(__xar_k, sym("sub-i")) or al_equal(__xar_k, sym("add-i12")) or al_equal(__xar_k, sym("sub-i12")) or al_equal(__xar_k, sym("add-r")) or al_equal(__xar_k, sym("sub-r")) or al_equal(__xar_k, sym("and-r")) or al_equal(__xar_k, sym("bic-r")) or al_equal(__xar_k, sym("orr-r")) or al_equal(__xar_k, sym("eor-r")) or al_equal(__xar_k, sym("orn-r")) or al_equal(__xar_k, sym("and-bm")) or al_equal(__xar_k, sym("and-bm0")) or al_equal(__xar_k, sym("orr-bm")) or al_equal(__xar_k, sym("orr-bm0")) or al_equal(__xar_k, sym("eor-bm")) or al_equal(__xar_k, sym("eor-bm0")) or al_equal(__xar_k, sym("ubfm")) or al_equal(__xar_k, sym("sbfm")) or al_equal(__xar_k, sym("neg-r")) or al_equal(__xar_k, sym("mvn-r")) or al_equal(__xar_k, sym("mul")) or al_equal(__xar_k, sym("lslv")) or al_equal(__xar_k, sym("lsrv")) or al_equal(__xar_k, sym("asrv")) or al_equal(__xar_k, sym("ror-i32")) or al_equal(__xar_k, sym("ror-i64")) or al_equal(__xar_k, sym("ldr-x")) or al_equal(__xar_k, sym("ldur-x")) or al_equal(__xar_k, sym("ldr-w")) or al_equal(__xar_k, sym("ldur-w")) or al_equal(__xar_k, sym("ldrsw-x")) or al_equal(__xar_k, sym("ldursw-x")) or al_equal(__xar_k, sym("ldr-h")) or al_equal(__xar_k, sym("ldur-h")) or al_equal(__xar_k, sym("ldrsh-x")) or al_equal(__xar_k, sym("ldursh-x")) or al_equal(__xar_k, sym("ldr-b")) or al_equal(__xar_k, sym("ldur-b")) or al_equal(__xar_k, sym("ldrsb-x")) or al_equal(__xar_k, sym("ldursb-x")) or al_equal(__xar_k, sym("ldr-d")) or al_equal(__xar_k, sym("ldur-d")) or al_equal(__xar_k, sym("ldr-s")) or al_equal(__xar_k, sym("ldur-s")) or al_equal(__xar_k, sym("ldr-q")) or al_equal(__xar_k, sym("ldur-q")) or al_equal(__xar_k, sym("ldr-rx")) or al_equal(__xar_k, sym("ldr-rw")) or al_equal(__xar_k, sym("ldrsw-rx")) or al_equal(__xar_k, sym("ldr-rh")) or al_equal(__xar_k, sym("ldrsh-rx")) or al_equal(__xar_k, sym("ldr-rb")) or al_equal(__xar_k, sym("ldrsb-rx")) else None))(op))
        else None
    )

# Fold `(mul d ma mb)` + `(add-r/sub-r ...)` into 1-insn `(madd/msub ...)` when `d` is overwritten or dead.
def xa_be_a64_pp_fold_mul_one(ins, i1, tail_2, lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p):
    if (not (al_eq(head(ins), sym("mul")) and
        (al_eq(head(i1), sym("add-r")) or al_eq(head(i1), sym("sub-r"))) and
        (nth(1, ins) < 31) and
        (nth(2, ins) < 31) and
        (nth(3, ins) < 31) and
        (nth(1, i1) < 31) and
        (nth(2, i1) < 31) and
        (nth(3, i1) < 31) and
        (al_equal(nth(1, i1), nth(1, ins)) or
            al_truthy(xa_be_a64_pp_dead_after_p(
                nth(1, ins),
                tail_2,
                lbl_m,
                lin_m,
                call_use_m,
                single_ret_p,
                single_ret_p,
                raw_mv_p,
                32
            ))))):
        return None
    else:
        d = nth(1, ins)
        ma = nth(2, ins)
        mb = nth(3, ins)
        dst = nth(1, i1)
        x = nth(2, i1)
        y = nth(3, i1)
        if (al_eq(head(i1), sym("add-r")) and al_num_eq(x, d) and (not al_num_eq(y, d))):
            return cons([sym("madd"), dst, ma, mb, y], tail_2)
        elif (al_eq(head(i1), sym("add-r")) and al_num_eq(y, d) and (not al_num_eq(x, d))):
            return cons([sym("madd"), dst, ma, mb, x], tail_2)
        elif (al_eq(head(i1), sym("sub-r")) and al_num_eq(y, d) and (not al_num_eq(x, d))):
            return cons([sym("msub"), dst, ma, mb, x], tail_2)
        else:
            return None

# Fold `(mov-rr r s)` into register-offset load OR store `(ldr/str-r* rt rn rm sb)` when `r` is overwritten or dead.
def xa_be_a64_pp_fold_mov_memrx(r, s, i1, tail_2, lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p):
    op1 = head(i1)
    if al_truthy((lambda __xar_k: (True if al_equal(__xar_k, sym("ldr-rx")) or al_equal(__xar_k, sym("ldr-rw")) or al_equal(__xar_k, sym("ldrsw-rx")) or al_equal(__xar_k, sym("ldr-rh")) or al_equal(__xar_k, sym("ldrsh-rx")) or al_equal(__xar_k, sym("ldr-rb")) or al_equal(__xar_k, sym("ldrsb-rx")) else None))(op1)):
        rt = nth(1, i1)
        rn = nth(2, i1)
        rm = nth(3, i1)
        sb = nth(4, i1)
        if ((al_num_eq(rn, r) or al_num_eq(rm, r)) and
            (al_num_eq(rt, r) or
                al_truthy(xa_be_a64_pp_dead_after_p(
                    r,
                    tail_2,
                    lbl_m,
                    lin_m,
                    call_use_m,
                    single_ret_p,
                    single_ret_p,
                    raw_mv_p,
                    32
                )))):
            return cons([op1, rt, (s if al_num_eq(rn, r) else rn), (s if al_num_eq(rm, r) else rm), sb], tail_2)
        else:
            return None
    elif al_truthy((lambda __xar_k: (True if al_equal(__xar_k, sym("str-rx")) or al_equal(__xar_k, sym("str-rw")) or al_equal(__xar_k, sym("str-rh")) or al_equal(__xar_k, sym("str-rb")) else None))(op1)):
        rt = nth(1, i1)
        rn = nth(2, i1)
        rm = nth(3, i1)
        sb = nth(4, i1)
        if ((al_num_eq(rt, r) or al_num_eq(rn, r) or al_num_eq(rm, r)) and
            al_truthy(xa_be_a64_pp_dead_after_p(
                r,
                tail_2,
                lbl_m,
                lin_m,
                call_use_m,
                single_ret_p,
                single_ret_p,
                raw_mv_p,
                32
            ))):
            return cons(
                [
                    op1,
                    (s if al_num_eq(rt, r) else rt),
                    (s if al_num_eq(rn, r) else rn),
                    (s if al_num_eq(rm, r) else rm),
                    sb
                ],
                tail_2
            )
        else:
            return None
    else:
        return None

# Single-instruction Wave-2 extensions for `xa-be-a64-pp-ext-rule`: single-bit `and-bm + cbz/cbnz -> tbz/tbnz`,
# all-width `movz 0 + str* -> str* xzr/wzr`, and `movz 0 + cmp-r/eor-bm`.
def xa_be_a64_pp_ext_rule_w2(ins, i1, tail_2, lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p):
    op = head(ins)
    op1 = head(i1)
    if (al_eq(op, sym("and-bm")) and
        al_equal(nth(4, ins), 0) and
        (nth(1, ins) < 31) and
        (nth(2, ins) < 31) and
        (al_eq(op1, sym("cbz")) or al_eq(op1, sym("cbnz"))) and
        al_equal(nth(1, i1), nth(1, ins)) and
        al_truthy(xa_be_a64_pp_dead_at_lbl_p(nth(1, ins), nth(2, i1), lbl_m, lin_m)) and
        al_truthy(xa_be_a64_pp_dead_after_p(
            nth(1, ins),
            tail_2,
            lbl_m,
            lin_m,
            call_use_m,
            single_ret_p,
            single_ret_p,
            raw_mv_p,
            32
        ))):
        bit = (al_wrap((64 - nth(3, ins))) & 63)
        return cons(
            [(sym("tbnz") if al_eq(op1, sym("cbnz")) else sym("tbz")), nth(2, ins), bit, nth(2, i1)],
            tail_2
        )
    elif (al_eq(op, sym("movz")) and
        al_equal(nth(2, ins), 0) and
        al_equal(nth(3, ins), 0) and
        (nth(1, ins) < 29) and
        al_truthy((lambda __xar_k: (True if al_equal(__xar_k, sym("str-x")) or al_equal(__xar_k, sym("stur-x")) or al_equal(__xar_k, sym("str-w")) or al_equal(__xar_k, sym("stur-w")) or al_equal(__xar_k, sym("str-h")) or al_equal(__xar_k, sym("stur-h")) or al_equal(__xar_k, sym("str-b")) or al_equal(__xar_k, sym("stur-b")) else None))(op1)) and
        al_equal(nth(1, i1), nth(1, ins)) and
        (not al_equal(nth(2, i1), nth(1, ins))) and
        al_truthy(xa_be_a64_pp_dead_after_p(
            nth(1, ins),
            tail_2,
            lbl_m,
            lin_m,
            call_use_m,
            single_ret_p,
            single_ret_p,
            raw_mv_p,
            32
        ))):
        return cons([op1, 31, nth(2, i1), nth(3, i1)], tail_2)
    elif (al_eq(op, sym("movz")) and
        al_equal(nth(2, ins), 0) and
        al_equal(nth(3, ins), 0) and
        (nth(1, ins) < 29) and
        al_truthy((lambda __xar_k: (True if al_equal(__xar_k, sym("str-rx")) or al_equal(__xar_k, sym("str-rw")) or al_equal(__xar_k, sym("str-rh")) or al_equal(__xar_k, sym("str-rb")) else None))(op1)) and
        al_equal(nth(1, i1), nth(1, ins)) and
        (not al_equal(nth(2, i1), nth(1, ins))) and
        (not al_equal(nth(3, i1), nth(1, ins))) and
        al_truthy(xa_be_a64_pp_dead_after_p(
            nth(1, ins),
            tail_2,
            lbl_m,
            lin_m,
            call_use_m,
            single_ret_p,
            single_ret_p,
            raw_mv_p,
            32
        ))):
        return cons([op1, 31, nth(2, i1), nth(3, i1), nth(4, i1)], tail_2)
    elif (al_eq(op, sym("movz")) and
        al_equal(nth(2, ins), 0) and
        al_equal(nth(3, ins), 0) and
        (nth(1, ins) < 29) and
        al_eq(op1, sym("cmp-r")) and
        al_equal(nth(2, i1), nth(1, ins)) and
        (not al_equal(nth(1, i1), nth(1, ins))) and
        (nth(1, i1) < 31) and
        al_truthy(xa_be_a64_pp_dead_after_p(
            nth(1, ins),
            tail_2,
            lbl_m,
            lin_m,
            call_use_m,
            single_ret_p,
            single_ret_p,
            raw_mv_p,
            32
        ))):
        return cons([sym("cmp-i"), nth(1, i1), 0], tail_2)
    elif (al_eq(op, sym("movz")) and
        al_equal(nth(2, ins), 0) and
        al_equal(nth(3, ins), 0) and
        (nth(1, ins) < 29) and
        (al_eq(op1, sym("eor-bm")) or al_eq(op1, sym("eor-bm0"))) and
        al_equal(nth(2, i1), nth(1, ins)) and
        (nth(1, i1) < 29) and
        (al_equal(nth(1, i1), nth(1, ins)) or
            al_truthy(xa_be_a64_pp_dead_after_p(
                nth(1, ins),
                tail_2,
                lbl_m,
                lin_m,
                call_use_m,
                single_ret_p,
                single_ret_p,
                raw_mv_p,
                32
            )))):
        return cons(
            [
                (sym("orr-bm") if al_eq(op1, sym("eor-bm")) else sym("orr-bm0")),
                nth(1, i1),
                31,
                nth(3, i1),
                nth(4, i1)
            ],
            tail_2
        )
    else:
        return None

# Fold `(cset c cc); <0..2 flag-preserving ops not touching c>; (add-r dst a b)` (where a or b == c) -> `<ops>; (csinc dst other other (inv cc))`.
# local
def xa_be_a64_pp_fold_cset_add(c, cc, xs, mids, rem, lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p):
    if (xs is None):
        return None
    else:
        i0 = head(xs)
        tail_2 = tail(xs)
        if (al_eq(head(i0), sym("add-r")) and
            (nth(1, i0) < 31) and
            (nth(2, i0) < 31) and
            (nth(3, i0) < 31) and
            (al_num_eq(nth(2, i0), c) or al_num_eq(nth(3, i0), c))):
            dst = nth(1, i0)
            a = nth(2, i0)
            b = nth(3, i0)
            other = (a if (al_num_eq(b, c) and (not al_num_eq(a, c))) else (b if (al_num_eq(a, c) and (not al_num_eq(b, c))) else -1))
            if ((other >= 0) and
                (al_num_eq(dst, c) or
                    al_truthy(xa_be_a64_pp_dead_after_p(
                        c,
                        tail_2,
                        lbl_m,
                        lin_m,
                        call_use_m,
                        single_ret_p,
                        single_ret_p,
                        raw_mv_p,
                        32
                    )))):
                return cons(
                    xa_append_fast(reverse(mids), [[sym("csinc"), dst, other, other, xa_be_a64_invert_cc(cc)]]),
                    tail_2
                )
            else:
                return None
        elif ((rem > 0) and al_truthy(xa_be_a64_pp_g1_sink_mid_p(i0, c, c, -1))):
            return xa_be_a64_pp_fold_cset_add(c, cc, tail_2, cons(i0, mids), al_wrap((rem - 1)), lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p)
        else:
            return None

# Multi-instruction Wave-2 post-peephole fusions: left-operand shifted `cmp`, gap-1 `shift/mul/mov-rr`, and `cset..add -> csinc`.
# Returns `(out-xs . tail)` (strictly shorter than consumed input) or nil.
def xa_be_a64_pp_ext_multi(ins, r1, lbl_m, lin_m, flag_m, call_use_m, single_ret_p, raw_mv_p):
    if (r1 is None):
        return None
    else:
        op = head(ins)
        i1 = head(r1)
        tail_2 = tail(r1)
        if (al_eq(op, sym("cset")) and (nth(1, ins) < 29) and (xa_be_a64_cc_code(nth(2, ins)) < 14)):
            return xa_be_a64_pp_fold_cset_add(nth(1, ins), nth(2, ins), r1, None, 2, lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p)
        elif (al_eq(op, sym("ubfm")) or al_eq(op, sym("sbfm"))):
            cl = xa_be_a64_pp_fold_shift_cmp_l(ins, i1, tail_2, lbl_m, lin_m, flag_m, call_use_m, single_ret_p, raw_mv_p)
            if (not (cl is None)):
                return cl
            elif (pairp(tail_2) and
                (nth(1, ins) < 29) and
                (nth(2, ins) < 29) and
                (not (xa_be_a64_peep_shift_kind(ins) is None)) and
                al_truthy(xa_be_a64_pp_g1_sink_mid_p(i1, nth(1, ins), nth(2, ins), -1))):
                f1 = xa_be_a64_pp_fold_shift_pub(
                    ins,
                    head(tail_2),
                    tail(tail_2),
                    lbl_m,
                    lin_m,
                    call_use_m,
                    single_ret_p,
                    raw_mv_p
                )
                if (not (f1 is None)):
                    return cons([i1, head(f1)], tail(f1))
                else:
                    f2 = xa_be_a64_pp_fold_shift_cmp_l(ins, head(tail_2), tail(tail_2), lbl_m, lin_m, flag_m, call_use_m, single_ret_p, raw_mv_p)
                    if (not (f2 is None)):
                        return cons(cons(i1, head(f2)), tail(f2))
                    else:
                        return None
            else:
                return None
        elif (al_eq(op, sym("mul")) and
            pairp(tail_2) and
            (nth(1, ins) < 29) and
            (nth(2, ins) < 29) and
            (nth(3, ins) < 29) and
            al_truthy(xa_be_a64_pp_g1_sink_mid_p(i1, nth(1, ins), nth(2, ins), nth(3, ins)))):
            fm = xa_be_a64_pp_fold_mul_one(ins, head(tail_2), tail(tail_2), lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p)
            if (not (fm is None)):
                return cons([i1, head(fm)], tail(fm))
            else:
                return None
        elif (al_eq(op, sym("mov-rr")) and
            pairp(tail_2) and
            (nth(1, ins) < 29) and
            (nth(2, ins) < 29) and
            (not al_num_eq(nth(1, ins), nth(2, ins))) and
            al_truthy(xa_be_a64_pp_g1_sink_mid_p(i1, nth(1, ins), nth(2, ins), -1))):
            fm = xa_be_a64_pp_fold_mov_memrx(nth(1, ins), nth(2, ins), head(tail_2), tail(tail_2), lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p)
            if (not (fm is None)):
                return cons([i1, head(fm)], tail(fm))
            else:
                return None
        else:
            return None

# Fast intra-block reverse/duplicate copy cleanup (`mov A, B; mov B, A` -> `mov A, B`, `mov A, A` -> drop).
# local
def xa_be_a64_pp_clean_rev_mov_loop(xs, prev_d, prev_s, acc, chg):
    if (xs is None):
        if al_truthy(chg):
            return reverse(acc)
        else:
            return None
    else:
        ins = head(xs)
        if (al_eq(head(ins), sym("mov-rr")) and (nth(1, ins) < 31) and (nth(2, ins) < 31)):
            d = nth(1, ins)
            s = nth(2, ins)
            if al_num_eq(d, s):
                return xa_be_a64_pp_clean_rev_mov_loop(tail(xs), prev_d, prev_s, acc, True)
            elif ((prev_d >= 0) and
                ((al_num_eq(d, prev_s) and al_num_eq(s, prev_d)) or
                    (al_num_eq(d, prev_d) and al_num_eq(s, prev_s)))):
                return xa_be_a64_pp_clean_rev_mov_loop(tail(xs), prev_d, prev_s, acc, True)
            else:
                return xa_be_a64_pp_clean_rev_mov_loop(tail(xs), d, s, cons(ins, acc), chg)
        else:
            return xa_be_a64_pp_clean_rev_mov_loop(tail(xs), -1, -1, cons(ins, acc), chg)

# Clean trivial redundant/reverse `mov-rr` pairs exposed by frame-reload forwarding (returns `xs` eq-identical if unchanged).
def xa_be_a64_pp_clean_rev_mov(xs):
    r = xa_be_a64_pp_clean_rev_mov_loop(xs, -1, -1, None, None)
    if (r is None):
        return xs
    else:
        return r

# Gap-1 `ldp` load pairing: `(ldr/ldur r0 b o0); mid; (ldr/ldur r2 b o2)` -> `(ldp-off rlo rhi b q); mid`, or nil.
def xa_be_a64_pp_gap1_load(xs, fp_only, safe_min):
    if (not (pairp(xs) and pairp(tail(xs)) and pairp(tail(tail(xs))))):
        return None
    else:
        i0 = nth(0, xs)
        i1 = nth(1, xs)
        i2 = nth(2, xs)
        tail_2 = tail(tail(tail(xs)))
        m0 = xa_be_a64_peep_mem_info(i0)
        m2 = xa_be_a64_peep_mem_info(i2)
        if (not ((not (m0 is None)) and
            (not (m2 is None)) and
            al_eq(nth(0, m0), sym("x")) and
            al_eq(nth(0, m2), sym("x")) and
            al_truthy(nth(1, m0)) and
            al_truthy(nth(1, m2)) and
            al_num_eq(nth(3, m0), nth(3, m2)))):
            return None
        else:
            r0 = nth(2, m0)
            r2 = nth(2, m2)
            b = nth(3, m0)
            o0 = nth(4, m0)
            o2 = nth(4, m2)
            fwd = al_bool(al_num_eq(o2, al_wrap((o0 + 8))))
            rev = (al_bool((not al_truthy(fwd))) and al_bool(al_num_eq(o0, al_wrap((o2 + 8)))))
            lo = (o0 if al_truthy(fwd) else o2)
            ok_al = (al_bool(al_num_eq((lo & 7), 0)) if al_truthy((fwd if al_truthy(fwd) else rev)) else None)
            q = (al_div(lo, 8) if al_truthy(ok_al) else 999)
            mid_ok = (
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
                                                            al_or(
                                                                xa_be_a64_peep_pure_reg_mid_p(i1),
                                                                lambda: (
                                                                    (
                                                                        (
                                                                            (
                                                                                (
                                                                                    al_bool((nth(2, i1) < 29)) and
                                                                                    (al_bool((not al_num_eq(nth(2, i1), 16))) and al_bool((not al_num_eq(nth(2, i1), 17))))
                                                                                )
                                                                                if al_truthy((lambda __xar_k: (True if al_equal(__xar_k, sym("str-x")) or al_equal(__xar_k, sym("stur-x")) or al_equal(__xar_k, sym("str-w")) or al_equal(__xar_k, sym("stur-w")) or al_equal(__xar_k, sym("str-h")) or al_equal(__xar_k, sym("stur-h")) or al_equal(__xar_k, sym("str-b")) or al_equal(__xar_k, sym("stur-b")) else None))(head(i1)))
                                                                                else None
                                                                            )
                                                                            if (lo < -16)
                                                                            else None
                                                                        )
                                                                        if (lo >= safe_min)
                                                                        else None
                                                                    )
                                                                    if al_num_eq(b, 29)
                                                                    else None
                                                                )
                                                            )
                                                            if (not al_num_eq(r2, b))
                                                            else None
                                                        )
                                                        if (not al_num_eq(r0, b))
                                                        else None
                                                    )
                                                    if (not al_num_eq(b, 17))
                                                    else None
                                                )
                                                if (not al_num_eq(b, 16))
                                                else None
                                            )
                                            if (b < 30)
                                            else None
                                        )
                                        if (r2 < 29)
                                        else None
                                    )
                                    if (r0 < 29)
                                    else None
                                )
                                if (not al_num_eq(r0, r2))
                                else None
                            )
                            if ((not al_truthy(fp_only)) or al_num_eq(b, 29))
                            else None
                        )
                        if (q <= 63)
                        else None
                    )
                    if (q >= -64)
                    else None
                )
                if al_truthy(ok_al)
                else None
            )
            if (not al_truthy(mid_ok)):
                return None
            else:
                ud = xa_be_a64_peep_live_ud(i1, 0, 0, None)
                if al_num_eq(ud, 536870911):
                    return None
                else:
                    u = (ud & 536870911)
                    df0 = (ud >> 29)
                    df = (
                        (df0 | al_wrap((1 << (nth(1, i1) & 63))))
                        if (al_eq(head(i1), sym("movk")) and (nth(1, i1) < 29))
                        else df0
                    )
                    if (al_num_eq((u & al_wrap((1 << (r2 & 63)))), 0) and
                        al_num_eq((df & al_wrap((1 << (r2 & 63)))), 0) and
                        al_num_eq((df & al_wrap((1 << (b & 63)))), 0)):
                        rlo = (r0 if al_truthy(fwd) else r2)
                        rhi = (r2 if al_truthy(fwd) else r0)
                        return cons(tail_2, [[sym("ldp-off"), rlo, rhi, b, q], i1])
                    else:
                        return None

# Scan up to `rem` straight-line prologue ops for an overwriting `(stur-x/str-x rNew 29 o1|o2)` after `(stp-off rA rB 29 q)`.
# local
def xa_be_a64_dfp_scan(xs, o1, o2, wmask, seen, rem, prev):
    if ((xs is None) or (rem <= 0)):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        if ((al_eq(op, sym("stur-x")) or al_eq(op, sym("str-x"))) and al_equal(nth(2, ins), 29)):
            rv = nth(1, ins)
            off = nth(3, ins)
            if (not al_num_eq((off & 7), 0)):
                return None
            elif ((al_num_eq(off, o1) or al_num_eq(off, o2)) and
                (seen.get(off) is None) and
                (rv < 29) and
                (not al_num_eq(rv, 16)) and
                (not al_num_eq(rv, 17)) and
                al_num_eq((wmask & al_wrap((1 << (rv & 63)))), 0)):
                return [off, rv, xa_rev_prepend(prev, tail(xs))]
            else:
                return xa_be_a64_dfp_scan(tail(xs), o1, o2, wmask, map_put(seen, off, True), al_wrap((rem - 1)), cons(ins, prev))
        elif (al_eq(op, sym("stp-off")) and al_equal(nth(3, ins), 29)):
            s1 = al_wrap((nth(4, ins) * 8))
            return xa_be_a64_dfp_scan(tail(xs), o1, o2, wmask, map_put(map_put(seen, s1, True), al_wrap((s1 + 8)), True), al_wrap((rem - 1)), cons(ins, prev))
        elif (al_eq(op, sym("mov-rr")) and (nth(1, ins) < 29) and (nth(2, ins) < 31)):
            return xa_be_a64_dfp_scan(tail(xs), o1, o2, (wmask | al_wrap((1 << (nth(1, ins) & 63)))), seen, al_wrap((rem - 1)), cons(ins, prev))
        else:
            return None

# Fold dead prologue `nil`-slot stores strictly within the initial frame setup (after `stp-pre 29 30 31 -2; mov-rr 29 31`,
# stopping permanently at the first call/branch/label so post-call `[A-CSP]` GC-slot nil scrubs are NEVER altered).
# local
def xa_be_a64_dfp_loop(xs, safe_min, mode, acc):
    if (xs is None):
        return reverse(acc)
    elif al_num_eq(mode, 2):
        return xa_rev_prepend(acc, xs)
    else:
        ins = head(xs)
        op = head(ins)
        if al_num_eq(mode, 0):
            if (al_eq(op, sym("stp-pre")) and
                al_equal(nth(1, ins), 29) and
                al_equal(nth(2, ins), 30) and
                al_equal(nth(3, ins), 31) and
                pairp(tail(xs)) and
                al_equal(head(tail(xs)), [sym("mov-rr"), 29, 31])):
                return xa_be_a64_dfp_loop(tail(tail(xs)), safe_min, 1, cons(head(tail(xs)), cons(ins, acc)))
            else:
                return xa_be_a64_dfp_loop(tail(xs), safe_min, 0, cons(ins, acc))
        elif al_truthy((lambda __xar_k: (True if al_equal(__xar_k, sym("bl")) or al_equal(__xar_k, sym("blr")) or al_equal(__xar_k, sym("svc")) or al_equal(__xar_k, sym("lbl")) or al_equal(__xar_k, sym("b")) or al_equal(__xar_k, sym("b-far")) or al_equal(__xar_k, sym("bcond")) or al_equal(__xar_k, sym("bcond-far")) or al_equal(__xar_k, sym("cbz")) or al_equal(__xar_k, sym("cbnz")) or al_equal(__xar_k, sym("tbz")) or al_equal(__xar_k, sym("tbnz")) or al_equal(__xar_k, sym("br")) or al_equal(__xar_k, sym("ret")) or al_equal(__xar_k, sym("brk")) else None))(op)):
            return xa_rev_prepend(acc, xs)
        elif (al_eq(op, sym("stp-off")) and al_equal(nth(3, ins), 29)):
            ra = nth(1, ins)
            rb = nth(2, ins)
            q = nth(4, ins)
            o1 = al_wrap((q * 8))
            o2 = al_wrap((o1 + 8))
            c1 = (al_bool(al_num_eq(ra, 16)) and (al_bool((o1 >= safe_min)) and al_bool((o1 < -16))))
            c2 = (al_bool(al_num_eq(rb, 16)) and (al_bool((o2 >= safe_min)) and al_bool((o2 < -16))))
            if (not (al_truthy(c1) or al_truthy(c2))):
                return xa_be_a64_dfp_loop(tail(xs), safe_min, 1, cons(ins, acc))
            else:
                m = xa_be_a64_dfp_scan(tail(xs), (o1 if al_truthy(c1) else 999999), (o2 if al_truthy(c2) else 999999), 0, {}, 10, None)
                if (m is None):
                    return xa_be_a64_dfp_loop(tail(xs), safe_min, 1, cons(ins, acc))
                else:
                    mo = nth(0, m)
                    rv = nth(1, m)
                    nins = [sym("stp-off"), (rv if al_num_eq(mo, o1) else ra), (rv if al_num_eq(mo, o2) else rb), 29, q]
                    return xa_be_a64_dfp_loop(cons(nins, nth(2, m)), safe_min, 1, acc)
        else:
            return xa_be_a64_dfp_loop(tail(xs), safe_min, 1, cons(ins, acc))

# Run entry-prologue-only dead private frame-slot `nil`-store folding when `safe-min < -16` (preserves all post-call `[A-CSP]` scrubs).
def xa_be_a64_pp_fold_dead_fp_st(xs, safe_min):
    if (safe_min >= -16):
        return xs
    else:
        return xa_be_a64_dfp_loop(xs, safe_min, 0, None)

# Build `lbl -> list-of-jump-indices` map across IR vector `v[0..n)`.
def xa_be_a64_cd_jsrc(v, i, n, m):
    if (i >= n):
        return m
    else:
        tgt = xa_be_a64_lh_jmp_tgt(al_vec_ref(v, i))
        return xa_be_a64_cd_jsrc(v, al_wrap((i + 1)), n, (m if (tgt is None) else map_put(m, tgt, cons(i, (m.get(tgt) if (tgt in m) else None)))))

# True when instruction `ins` is a pure non-call, non-store op allowed inside a cold negative-index adjustment block.
# local
def xa_be_a64_cd_op_ok_p(ins):
    __xar_case_k = head(ins)
    if al_equal(__xar_case_k, sym("add-r")) or al_equal(__xar_case_k, sym("sub-r")) or al_equal(__xar_case_k, sym("add-i")) or al_equal(__xar_case_k, sym("sub-i")) or al_equal(__xar_case_k, sym("cmp-r")) or al_equal(__xar_case_k, sym("cmp-i")) or al_equal(__xar_case_k, sym("cmn-i")) or al_equal(__xar_case_k, sym("mov-rr")) or al_equal(__xar_case_k, sym("ubfm")) or al_equal(__xar_case_k, sym("sbfm")) or al_equal(__xar_case_k, sym("and-bm")) or al_equal(__xar_case_k, sym("and-bm0")) or al_equal(__xar_case_k, sym("orr-bm")) or al_equal(__xar_case_k, sym("orr-bm0")) or al_equal(__xar_case_k, sym("movz")) or al_equal(__xar_case_k, sym("movn")):
        return True
    else:
        return None

# True when instruction `ins` is an unconditional terminator preventing fallthrough into the following label.
# local
def xa_be_a64_cd_uncond_p(ins):
    __xar_case_k = head(ins)
    if al_equal(__xar_case_k, sym("b")) or al_equal(__xar_case_k, sym("b-far")) or al_equal(__xar_case_k, sym("ret")) or al_equal(__xar_case_k, sym("br")) or al_equal(__xar_case_k, sym("brk")):
        return True
    else:
        return None

# Walk backward from `k` (up to `rem` steps) to find the opening `(lbl clbl)` of a pure cold side-block, accumulating `(use . def)`.
# local
def xa_be_a64_cd_scan_back(v, k, rem, u_m, d_m):
    if ((k < 0) or (rem <= 0)):
        return None
    elif al_eq(head(al_vec_ref(v, k)), sym("lbl")):
        if ((k > 0) and al_truthy(xa_be_a64_cd_uncond_p(al_vec_ref(v, al_wrap((k - 1)))))):
            return [head(tail(al_vec_ref(v, k))), u_m, d_m]
        else:
            return None
    elif al_truthy(xa_be_a64_cd_op_ok_p(al_vec_ref(v, k))):
        ud = xa_be_a64_peep_live_ud(al_vec_ref(v, k), 0, 0, None)
        if al_num_eq(ud, 536870911):
            return None
        else:
            return xa_be_a64_cd_scan_back(v, al_wrap((k - 1)), al_wrap((rem - 1)), (u_m | (ud & 536870911)), (d_m | (ud >> 29)))
    else:
        return None

# Verify external jump `j` targeting `ret-pos` in `[in-s..in-e]` is a single-entry pure cold diamond entered strictly
# from `[in-s..src-hi]`. Returns `(list use-m def-m ft-tgt)` or nil.
def xa_be_a64_cold_diam_info(v, j, n, in_s, src_hi, jcnt, jsrc):
    jins = al_vec_ref(v, j)
    jud = xa_be_a64_peep_live_ud(jins, 0, 0, None)
    sb = (
        None
        if al_num_eq(jud, 536870911)
        else xa_be_a64_cd_scan_back(v, al_wrap((j - 1)), 8, (jud & 536870911), (jud >> 29))
    )
    if (sb is None):
        return None
    else:
        clbl = nth(0, sb)
        srcs = (jsrc.get(clbl) if (clbl in jsrc) else None)
        if (not ((clbl in jcnt) and
            al_num_eq(jcnt.get(clbl), 1) and
            pairp(srcs) and
            (tail(srcs) is None) and
            (head(srcs) >= in_s) and
            (head(srcs) <= src_hi))):
            return None
        else:
            jop = head(jins)
            if al_eq(jop, sym("b")):
                return [nth(1, sb), nth(2, sb), None]
            elif ((al_wrap((j + 1)) < n) and al_eq(head(al_vec_ref(v, al_wrap((j + 1)))), sym("b"))):
                return [nth(1, sb), nth(2, sb), head(tail(al_vec_ref(v, al_wrap((j + 1)))))]
            elif ((al_wrap((j + 2)) < n) and
                al_eq(head(al_vec_ref(v, al_wrap((j + 1)))), sym("bl")) and
                al_truthy(xa_be_a64_ab_trap_p(head(tail(al_vec_ref(v, al_wrap((j + 1))))))) and
                al_eq(head(al_vec_ref(v, al_wrap((j + 2)))), sym("brk"))):
                return [nth(1, sb), nth(2, sb), None]
            else:
                return None

# Verify every jump in `js` targeting a label inside `[in-s..in-e]` is either internal or a valid pure cold diamond.
# Returns `(list extra-use extra-def extra-ex-m)` or nil.
def xa_be_a64_cd_check_jumps(v, js, n, in_s, in_e, src_hi, jcnt, jsrc, lbl_m, lin_m, eu, ed, ex):
    if (js is None):
        return [eu, ed, ex]
    else:
        j = head(js)
        if ((j >= in_s) and (j <= in_e)):
            return xa_be_a64_cd_check_jumps(v, tail(js), n, in_s, in_e, src_hi, jcnt, jsrc, lbl_m, lin_m, eu, ed, ex)
        else:
            ci = xa_be_a64_cold_diam_info(v, j, n, in_s, src_hi, jcnt, jsrc)
            if (ci is None):
                return None
            else:
                et = nth(2, ci)
                return xa_be_a64_cd_check_jumps(v, tail(js), n, in_s, in_e, src_hi, jcnt, jsrc, lbl_m, lin_m, (eu | nth(0, ci)), (ed | nth(1, ci)), (ex if (et is None) else (ex | xa_be_a64_lh_live_at(et, lbl_m, lin_m))))

# Verify every label in `llist` inside `[h..be]` receives jumps ONLY from `[h..be]` or valid pure cold diamonds.
def xa_be_a64_lh_check_entries(v, llist, n, h, be, jcnt, jsrc, lbl_m, lin_m, eu, ed, ex):
    if (llist is None):
        return [eu, ed, ex]
    else:
        l = head(llist)
        js = (jsrc.get(l) if (l in jsrc) else None)
        r = xa_be_a64_cd_check_jumps(v, js, n, h, be, be, jcnt, jsrc, lbl_m, lin_m, eu, ed, ex)
        if (r is None):
            return None
        else:
            return xa_be_a64_lh_check_entries(v, tail(llist), n, h, be, jcnt, jsrc, lbl_m, lin_m, nth(0, r), nth(1, r), nth(2, r))

# True when instruction `ins` terminates a call-free segment (allows `lbl` when verified as a cold diamond).
# local
def xa_be_a64_sb_barrier_p(ins):
    __xar_case_k = head(ins)
    if al_equal(__xar_case_k, sym("bl")) or al_equal(__xar_case_k, sym("blr")) or al_equal(__xar_case_k, sym("svc")) or al_equal(__xar_case_k, sym("b")) or al_equal(__xar_case_k, sym("b-far")) or al_equal(__xar_case_k, sym("br")) or al_equal(__xar_case_k, sym("ret")) or al_equal(__xar_case_k, sym("brk")) or al_equal(__xar_case_k, sym("stp-pre")) or al_equal(__xar_case_k, sym("ldp-post")) or al_equal(__xar_case_k, sym("adr-lbl")) or al_equal(__xar_case_k, sym("adr-lbl-add")) or al_equal(__xar_case_k, sym("adr-ldr-x")) or al_equal(__xar_case_k, sym("adr-str-x")):
        return True
    else:
        return None

# Compute OR of all `use|def` GPR masks and non-diamond conditional-branch target live-in masks across `v[i..end]`,
# including cold-diamond `use|def|exit` masks for any verified cold-diamond `(lbl ...)` inside `[i..end]`.
# local
def xa_be_a64_sb_busy(v, i, end, n, seg_s, jcnt, jsrc, lbl_m, lin_m, mask):
    if (i > end):
        return mask
    else:
        ins = al_vec_ref(v, i)
        if al_eq(head(ins), sym("lbl")):
            l = head(tail(ins))
            js = (jsrc.get(l) if (l in jsrc) else None)
            ci = xa_be_a64_cd_check_jumps(v, js, n, seg_s, end, al_wrap((i - 1)), jcnt, jsrc, lbl_m, lin_m, 0, 0, 0)
            if (ci is None):
                return 536870911
            else:
                return xa_be_a64_sb_busy(v, al_wrap((i + 1)), end, n, seg_s, jcnt, jsrc, lbl_m, lin_m, (mask | (nth(0, ci) | (nth(1, ci) | nth(2, ci)))))
        else:
            ud = xa_be_a64_peep_live_ud(ins, 0, 0, None)
            if al_num_eq(ud, 536870911):
                return 536870911
            else:
                u = (ud & 536870911)
                d0 = (ud >> 29)
                d = (
                    (d0 | al_wrap((1 << (nth(1, ins) & 63))))
                    if (al_eq(head(ins), sym("movk")) and (nth(1, ins) < 29))
                    else d0
                )
                tgt = xa_be_a64_lh_jmp_tgt(ins)
                tm = (0 if (tgt is None) else xa_be_a64_lh_live_at(tgt, lbl_m, lin_m))
                return xa_be_a64_sb_busy(v, al_wrap((i + 1)), end, n, seg_s, jcnt, jsrc, lbl_m, lin_m, (mask | (u | (d | tm))))

# True when `base` is never written anywhere in `v[i..end]` or in any cold diamond re-entering `v[i..end]`.
# local
def xa_be_a64_sb_base_inv_p(v, i, end, n, seg_s, jcnt, jsrc, lbl_m, lin_m, base):
    if (i > end):
        return True
    else:
        ins = al_vec_ref(v, i)
        if al_eq(head(ins), sym("lbl")):
            l = head(tail(ins))
            js = (jsrc.get(l) if (l in jsrc) else None)
            ci = xa_be_a64_cd_check_jumps(v, js, n, seg_s, end, al_wrap((i - 1)), jcnt, jsrc, lbl_m, lin_m, 0, 0, 0)
            if ((ci is None) or (not al_num_eq((nth(1, ci) & al_wrap((1 << (base & 63)))), 0))):
                return None
            else:
                return xa_be_a64_sb_base_inv_p(v, al_wrap((i + 1)), end, n, seg_s, jcnt, jsrc, lbl_m, lin_m, base)
        else:
            ud = xa_be_a64_peep_live_ud(ins, 0, 0, None)
            if al_num_eq(ud, 536870911):
                return None
            else:
                d0 = (ud >> 29)
                d = (
                    (d0 | al_wrap((1 << (nth(1, ins) & 63))))
                    if (al_eq(head(ins), sym("movk")) and (nth(1, ins) < 29))
                    else d0
                )
                if (not al_num_eq((d & al_wrap((1 << (base & 63)))), 0)):
                    return None
                else:
                    return xa_be_a64_sb_base_inv_p(v, al_wrap((i + 1)), end, n, seg_s, jcnt, jsrc, lbl_m, lin_m, base)

# Flush active runs matching `def-m` (`def-m < 0` flushes all) into `done` when they have `>= 2` positions.
# local
def xa_be_a64_sb_flush(ks, def_m, active, done):
    if (ks is None):
        return cons(active, done)
    else:
        k = head(ks)
        ent = active.get(k)
        base = head(ent)
        ps = tail(ent)
        hit = (al_bool((def_m < 0)) or al_bool((not al_num_eq((def_m & al_wrap((1 << (base & 63)))), 0))))
        if (not al_truthy(hit)):
            return xa_be_a64_sb_flush(tail(ks), def_m, active, done)
        else:
            done1 = (cons(cons(base, reverse(ps)), done) if (pairp(ps) and pairp(tail(ps))) else done)
            return xa_be_a64_sb_flush(tail(ks), def_m, map_del(active, k), done1)

# Scan segment `v[i..end]` collecting candidate `(op base disp)` runs `(base . asc-pos-list)`, breaking on base writes.
# local
def xa_be_a64_sb_collect(v, i, end, n, lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p, active, done):
    if (i > end):
        return tail(xa_be_a64_sb_flush(map_keys(active), -1, active, done))
    else:
        ins = al_vec_ref(v, i)
        op = head(ins)
        ud = xa_be_a64_peep_live_ud(ins, 0, 0, None)
        d0 = (536870911 if al_num_eq(ud, 536870911) else (ud >> 29))
        d = (
            (d0 | al_wrap((1 << (nth(1, ins) & 63))))
            if ((not al_num_eq(ud, 536870911)) and al_eq(op, sym("movk")) and (nth(1, ins) < 29))
            else d0
        )
        hit = (
            (
                (
                    (
                        (
                            (
                                (
                                    lambda nx:
                                        (
                                            (
                                                (
                                                    (
                                                        al_or(
                                                            (
                                                                al_equal(nth(1, nx), 16)
                                                                if al_truthy((lambda __xar_k: (True if al_equal(__xar_k, sym("ldr-rx")) or al_equal(__xar_k, sym("ldr-rw")) or al_equal(__xar_k, sym("ldrsw-rx")) or al_equal(__xar_k, sym("ldr-rh")) or al_equal(__xar_k, sym("ldrsh-rx")) or al_equal(__xar_k, sym("ldr-rb")) or al_equal(__xar_k, sym("ldrsb-rx")) else None))(head(nx)))
                                                                else None
                                                            ),
                                                            lambda: (
                                                                lambda p2:
                                                                    (
                                                                        lambda e2:
                                                                            xa_be_a64_pp_dead_after_p(
                                                                                16,
                                                                                xa_be_a64_lh_vec_tail(v, p2, e2, None),
                                                                                lbl_m,
                                                                                lin_m,
                                                                                call_use_m,
                                                                                single_ret_p,
                                                                                single_ret_p,
                                                                                raw_mv_p,
                                                                                128
                                                                            )
                                                                    )((al_wrap((p2 + 130)) if (al_wrap((p2 + 130)) < n) else n))
                                                            )(al_wrap((i + 2)))
                                                        )
                                                        if ((not al_truthy(xa_be_a64_lh_regoff_st_p(head(nx)))) or (not al_equal(nth(1, nx), 16)))
                                                        else None
                                                    )
                                                    if (not al_equal(nth(3, nx), 16))
                                                    else None
                                                )
                                                if al_equal(nth(2, nx), 16)
                                                else None
                                            )
                                            if al_truthy(xa_be_a64_lh_regoff_op_p(head(nx)))
                                            else None
                                        )
                                )(al_vec_ref(v, al_wrap((i + 1))))
                                if (i < end)
                                else None
                            )
                            if (not al_num_eq(nth(2, ins), 17))
                            else None
                        )
                        if (not al_num_eq(nth(2, ins), 16))
                        else None
                    )
                    if (nth(2, ins) < 29)
                    else None
                )
                if al_equal(nth(1, ins), 16)
                else None
            )
            if (al_eq(op, sym("add-i")) or al_eq(op, sym("sub-i")))
            else None
        )
        if al_truthy(hit):
            base = nth(2, ins)
            disp = nth(3, ins)
            k = (("+" if al_eq(op, sym("add-i")) else "-") + (str(base) + (":" + str(disp))))
            prev = active.get(k)
            ps1 = cons(i, (None if (prev is None) else tail(prev)))
            nx = al_vec_ref(v, al_wrap((i + 1)))
            nx_ud = xa_be_a64_peep_live_ud(nx, 0, 0, None)
            nx_d = (536870911 if al_num_eq(nx_ud, 536870911) else (nx_ud >> 29))
            a1 = map_put(active, k, cons(base, ps1))
            fl = xa_be_a64_sb_flush(map_keys(a1), nx_d, a1, done)
            return xa_be_a64_sb_collect(v, al_wrap((i + 2)), end, n, lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p, head(fl), tail(fl))
        else:
            fl = (
                cons(active, done)
                if al_num_eq(d, 0)
                else xa_be_a64_sb_flush(map_keys(active), d, active, done)
            )
            return xa_be_a64_sb_collect(v, al_wrap((i + 1)), end, n, lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p, head(fl), tail(fl))

# Find first caller-saved GPR `r in [0..15]` not in `busy-m` and proven dead after non-empty `tail`.
# local
def xa_be_a64_sb_find_free(r, busy_m, tail_2, lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p):
    if ((r >= 16) or (tail_2 is None)):
        return -1
    elif (al_num_eq((busy_m & al_wrap((1 << (r & 63)))), 0) and
        al_truthy(xa_be_a64_pp_dead_after_p(
            r,
            tail_2,
            lbl_m,
            lin_m,
            call_use_m,
            single_ret_p,
            single_ret_p,
            raw_mv_p,
            32
        ))):
        return r
    else:
        return xa_be_a64_sb_find_free(al_wrap((r + 1)), busy_m, tail_2, lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p)

# Last element of a non-empty list `xs`.
# local
def xa_be_a64_sb_last(xs):
    if (tail(xs) is None):
        return head(xs)
    else:
        return xa_be_a64_sb_last(tail(xs))

# Mark all subsequent run indices `ps` into `drop-m` pointing to hoisted reg `xt`.
# local
def xa_be_a64_sb_mark_drops(ps, xt, drop_m):
    if (ps is None):
        return drop_m
    else:
        return xa_be_a64_sb_mark_drops(tail(ps), xt, map_put(drop_m, head(ps), xt))

# Assign free caller-saved GPRs `x0..x15` to collected segment runs, returning `(list first-m drop-m seg-used)`.
# local
def xa_be_a64_sb_assign(runs, v, n, seg_s, jcnt, jsrc, lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p, seg_used, first_m, drop_m):
    if (runs is None):
        return [first_m, drop_m, seg_used]
    else:
        run = head(runs)
        base = head(run)
        ps = tail(run)
        p0 = head(ps)
        pl = xa_be_a64_sb_last(ps)
        if (not al_truthy(xa_be_a64_sb_base_inv_p(v, p0, pl, n, p0, jcnt, jsrc, lbl_m, lin_m, base))):
            return xa_be_a64_sb_assign(tail(runs), v, n, seg_s, jcnt, jsrc, lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p, seg_used, first_m, drop_m)
        else:
            busy = (seg_used | xa_be_a64_sb_busy(v, p0, al_wrap((pl + 1)), n, p0, jcnt, jsrc, lbl_m, lin_m, 0))
            p2 = al_wrap((pl + 2))
            e2 = (al_wrap((p2 + 36)) if (al_wrap((p2 + 36)) < n) else n)
            tail_2 = (xa_be_a64_lh_vec_tail(v, p2, e2, None) if (p2 < n) else None)
            xt = xa_be_a64_sb_find_free(0, busy, tail_2, lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p)
            if (xt < 0):
                return xa_be_a64_sb_assign(tail(runs), v, n, seg_s, jcnt, jsrc, lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p, seg_used, first_m, drop_m)
            else:
                return xa_be_a64_sb_assign(tail(runs), v, n, seg_s, jcnt, jsrc, lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p, (seg_used | al_wrap((1 << (xt & 63)))), map_put(first_m, p0, xt), xa_be_a64_sb_mark_drops(tail(ps), xt, drop_m))

# Find end index of the maximal barrier-free segment starting at `seg-s`, crossing only unreferenced or cold-diamond labels.
# local
def xa_be_a64_sb_seg_end(v, i, seg_s, n, jcnt, jsrc, lbl_m, lin_m):
    if (i >= n):
        return al_wrap((i - 1))
    elif al_truthy(xa_be_a64_sb_barrier_p(al_vec_ref(v, i))):
        return al_wrap((i - 1))
    elif ((i > seg_s) and al_eq(head(al_vec_ref(v, i)), sym("lbl"))):
        l = head(tail(al_vec_ref(v, i)))
        js = (jsrc.get(l) if (l in jsrc) else None)
        if ((js is None) or
            (not (xa_be_a64_cd_check_jumps(v, js, n, seg_s, al_wrap((i - 1)), al_wrap((i - 1)), jcnt, jsrc, lbl_m, lin_m, 0, 0, 0) is None))):
            return xa_be_a64_sb_seg_end(v, al_wrap((i + 1)), seg_s, n, jcnt, jsrc, lbl_m, lin_m)
        else:
            return al_wrap((i - 1))
    else:
        return xa_be_a64_sb_seg_end(v, al_wrap((i + 1)), seg_s, n, jcnt, jsrc, lbl_m, lin_m)

# Walk all call-free segments of `v[0..n)` (crossing verified cold negative-index diamonds) collecting `(first-m . drop-m)`.
# local
def xa_be_a64_sb_walk(v, i, n, jcnt, jsrc, lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p, first_m, drop_m):
    if (i >= n):
        return cons(first_m, drop_m)
    elif al_truthy(xa_be_a64_sb_barrier_p(al_vec_ref(v, i))):
        return xa_be_a64_sb_walk(v, al_wrap((i + 1)), n, jcnt, jsrc, lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p, first_m, drop_m)
    else:
        e = xa_be_a64_sb_seg_end(v, i, i, n, jcnt, jsrc, lbl_m, lin_m)
        if (al_wrap((e - i)) < 3):
            return xa_be_a64_sb_walk(v, al_wrap((e + 1)), n, jcnt, jsrc, lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p, first_m, drop_m)
        else:
            runs = xa_be_a64_sb_collect(v, i, e, n, lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p, {}, None)
            if (runs is None):
                return xa_be_a64_sb_walk(v, al_wrap((e + 1)), n, jcnt, jsrc, lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p, first_m, drop_m)
            else:
                as_ = xa_be_a64_sb_assign(runs, v, n, i, jcnt, jsrc, lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p, 0, first_m, drop_m)
                return xa_be_a64_sb_walk(v, al_wrap((e + 1)), n, jcnt, jsrc, lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p, nth(0, as_), nth(1, as_))

# Emit rewritten IR from `v[0..n)` using `(first-m, drop-m)`.
# local
def xa_be_a64_sb_emit(v, i, n, first_m, drop_m, acc):
    if (i >= n):
        return reverse(acc)
    else:
        ins = al_vec_ref(v, i)
        if ((i in first_m) and (al_wrap((i + 1)) < n)):
            xt = first_m.get(i)
            nx = al_vec_ref(v, al_wrap((i + 1)))
            return xa_be_a64_sb_emit(v, al_wrap((i + 2)), n, first_m, drop_m, cons(
                [head(nx), nth(1, nx), xt, nth(3, nx), nth(4, nx)],
                cons([head(ins), xt, nth(2, ins), nth(3, ins)], acc)
            ))
        elif ((i in drop_m) and (al_wrap((i + 1)) < n)):
            xt = drop_m.get(i)
            nx = al_vec_ref(v, al_wrap((i + 1)))
            return xa_be_a64_sb_emit(v, al_wrap((i + 2)), n, first_m, drop_m, cons([head(nx), nth(1, nx), xt, nth(3, nx), nth(4, nx)], acc))
        else:
            return xa_be_a64_sb_emit(v, al_wrap((i + 1)), n, first_m, drop_m, cons(ins, acc))

# Intra-segment call-free base-offset hoisting across verified cold negative-index diamonds (100% veneer-safe & GC-safe).
def xa_be_a64_pp_hoist_seg_base(ir, lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p):
    v = xa_air_list_to_vec(ir)
    n = al_len(v)
    if (n < 6):
        return ir
    else:
        ix = xa_be_a64_lh_index_pub(v, 0, n, {}, {})
        jsrc = xa_be_a64_cd_jsrc(v, 0, n, {})
        rw = xa_be_a64_sb_walk(v, 0, n, tail(ix), jsrc, lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p, {}, {})
        if al_num_eq(al_len(head(rw)), 0):
            return ir
        else:
            return xa_be_a64_sb_emit(v, 0, n, head(rw), tail(rw), None)

# Selftest helper: run full `xa-be-a64-post-peep-ex` on synthetic IR with `safe-min = -128` and `fp-only = nil`.
# local
def xa_be_a64_w2_pp(ir):
    return xa_be_a64_post_peep_ex(ir, None, True, None, -128, None)

# Wave-2 Track B unit selftest part 1: left-shift cmp, gap-1 mul/mov/cset-add, tbz, zero-store, gap-1 ldp, rev-mov, prologue fold.
# local
def xa_be_a64_wave2_selftest_a():
    sc_ok = xa_be_a64_w2_pp([
        [sym("ubfm"), 3, 1, 60, 59],
        [sym("cmp-r"), 3, 2],
        [sym("bcond"), "lt", 10],
        [sym("movz"), 0, 1, 0],
        [sym("ret")],
        [sym("lbl"), 10],
        [sym("movz"), 0, 2, 0],
        [sym("ret")]
    ])
    sc_mi = xa_be_a64_w2_pp([
        [sym("ubfm"), 3, 1, 60, 59],
        [sym("cmp-r"), 3, 2],
        [sym("bcond"), "mi", 10],
        [sym("movz"), 0, 1, 0],
        [sym("ret")],
        [sym("lbl"), 10],
        [sym("movz"), 0, 2, 0],
        [sym("ret")]
    ])
    sc_lv = xa_be_a64_w2_pp([
        [sym("ubfm"), 3, 1, 60, 59],
        [sym("cmp-r"), 3, 2],
        [sym("bcond"), "lt", 10],
        [sym("movz"), 0, 1, 0],
        [sym("ret")],
        [sym("lbl"), 10],
        [sym("mov-rr"), 0, 3],
        [sym("ret")]
    ])
    sc_cs = xa_be_a64_w2_pp([[sym("ubfm"), 3, 1, 60, 59], [sym("cmp-r"), 3, 2], [sym("csel"), 0, 3, 2, "lt"], [sym("ret")]])
    mg_ok = xa_be_a64_w2_pp([[sym("mul"), 3, 1, 2], [sym("ldr-x"), 6, 7, 8], [sym("sub-r"), 0, 6, 3], [sym("ret")]])
    mg_hz = xa_be_a64_w2_pp([[sym("mul"), 3, 1, 2], [sym("ldr-x"), 1, 7, 8], [sym("sub-r"), 0, 6, 3], [sym("ret")]])
    mv_ok = xa_be_a64_w2_pp([
        [sym("mov-rr"), 3, 4],
        [sym("movz"), 9, 5, 0],
        [sym("str-rx"), 9, 3, 5, 0],
        [sym("movz"), 0, 0, 0],
        [sym("ret")]
    ])
    ca_ok = xa_be_a64_w2_pp([
        [sym("adds-r"), 0, 0, 9],
        [sym("cset"), 9, "cs"],
        [sym("add-r"), 8, 8, 10],
        [sym("add-r"), 8, 8, 9],
        [sym("add-r"), 0, 0, 8],
        [sym("ret")]
    ])
    tb_ok = xa_be_a64_w2_pp([
        [sym("and-bm"), 3, 1, 63, 0],
        [sym("cbz"), 3, 10],
        [sym("movz"), 0, 1, 0],
        [sym("ret")],
        [sym("lbl"), 10],
        [sym("movz"), 0, 2, 0],
        [sym("ret")]
    ])
    tb_lv = xa_be_a64_w2_pp([
        [sym("and-bm"), 3, 1, 63, 0],
        [sym("cbz"), 3, 10],
        [sym("movz"), 0, 1, 0],
        [sym("ret")],
        [sym("lbl"), 10],
        [sym("mov-rr"), 0, 3],
        [sym("ret")]
    ])
    zs_ok = xa_be_a64_w2_pp([[sym("movz"), 3, 0, 0], [sym("str-w"), 3, 1, 4], [sym("movz"), 0, 0, 0], [sym("ret")]])
    zs_hz = xa_be_a64_w2_pp([[sym("movz"), 3, 0, 0], [sym("str-x"), 3, 3, 8], [sym("movz"), 0, 0, 0], [sym("ret")]])
    gl_ok = xa_be_a64_pp_re_pair(
        [[sym("ldr-x"), 1, 3, 0], [sym("movz"), 5, 7, 0], [sym("ldr-x"), 2, 3, 8], [sym("ret")]],
        None,
        -128
    )
    gl_mk = xa_be_a64_pp_re_pair(
        [[sym("ldr-x"), 1, 3, 0], [sym("movk"), 3, 1, 16], [sym("ldr-x"), 2, 3, 8], [sym("ret")]],
        None,
        -128
    )
    gl_eq = xa_be_a64_pp_re_pair(
        [[sym("ldr-x"), 1, 3, 0], [sym("movz"), 5, 7, 0], [sym("ldr-x"), 1, 3, 8], [sym("ret")]],
        None,
        -128
    )
    gl_lr = xa_be_a64_pp_re_pair(
        [[sym("ldr-x"), 1, 30, 0], [sym("add-i"), 30, 30, 8], [sym("ldr-x"), 2, 30, 8], [sym("ret")]],
        None,
        -128
    )
    gs_sp = xa_be_a64_pp_re_pair(
        [[sym("str-x"), 1, 31, 0], [sym("ldur-x"), 2, 29, -32], [sym("str-x"), 2, 31, 8], [sym("ret")]],
        None,
        -128
    )
    rm_ok = xa_be_a64_pp_clean_rev_mov([[sym("mov-rr"), 1, 2], [sym("mov-rr"), 2, 1], [sym("mov-rr"), 3, 3], [sym("ret")]])
    df_ok = xa_be_a64_pp_fold_dead_fp_st([
        [sym("stp-pre"), 29, 30, 31, -2],
        [sym("mov-rr"), 29, 31],
        [sym("stp-off"), 16, 19, 29, -6],
        [sym("stur-x"), 0, 29, -48],
        [sym("ret")]
    ], -128)
    df_ac = xa_be_a64_pp_fold_dead_fp_st([
        [sym("stp-pre"), 29, 30, 31, -2],
        [sym("mov-rr"), 29, 31],
        [sym("bl"), "rt_b_vec_ref"],
        [sym("stp-off"), 16, 2, 29, -4],
        [sym("stur-x"), 3, 29, -32],
        [sym("ret")]
    ], -128)
    df_ua = xa_be_a64_pp_fold_dead_fp_st([
        [sym("stp-pre"), 29, 30, 31, -2],
        [sym("mov-rr"), 29, 31],
        [sym("stp-off"), 16, 19, 29, -6],
        [sym("stur-x"), 5, 29, -44],
        [sym("stur-x"), 0, 29, -48],
        [sym("ret")]
    ], -128)
    fp_sp = xa_be_a64_pp_fwd_fp_reloads(
        [
            [sym("lbl"), "f"],
            [sym("stur-x"), 1, 29, -32],
            [sym("str-x"), 2, 31, 0],
            [sym("ldur-x"), 3, 29, -32],
            [sym("ret")]
        ],
        -128
    )
    fp_sp2 = xa_be_a64_pp_fwd_fp_reloads(
        [
            [sym("lbl"), "f"],
            [sym("stur-x"), 1, 29, -32],
            [sym("stp-off"), 2, 4, 31, 0],
            [sym("ldur-x"), 3, 29, -32],
            [sym("ret")]
        ],
        -128
    )
    fp_ua = xa_be_a64_pp_fwd_fp_reloads(
        [
            [sym("lbl"), "f"],
            [sym("stur-x"), 1, 29, -32],
            [sym("stur-x"), 2, 29, -28],
            [sym("ldur-x"), 3, 29, -32],
            [sym("ret")]
        ],
        -128
    )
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
                                                                                                xa_be_a64_ir_has_exact_op_p(fp_ua, [sym("ldur-x"), 3, 29, -32])
                                                                                                if al_truthy(xa_be_a64_ir_has_exact_op_p(fp_sp2, [sym("ldur-x"), 3, 29, -32]))
                                                                                                else None
                                                                                            )
                                                                                            if al_truthy(xa_be_a64_ir_has_exact_op_p(fp_sp, [sym("ldur-x"), 3, 29, -32]))
                                                                                            else None
                                                                                        )
                                                                                        if al_truthy(xa_be_a64_ir_has_exact_op_p(df_ua, [sym("stp-off"), 16, 19, 29, -6]))
                                                                                        else None
                                                                                    )
                                                                                    if al_truthy(xa_be_a64_ir_has_exact_op_p(df_ac, [sym("stp-off"), 16, 2, 29, -4]))
                                                                                    else None
                                                                                )
                                                                                if al_truthy(xa_be_a64_ir_has_exact_op_p(df_ok, [sym("stp-off"), 0, 19, 29, -6]))
                                                                                else None
                                                                            )
                                                                            if al_equal(rm_ok, [[sym("mov-rr"), 1, 2], [sym("ret")]])
                                                                            else None
                                                                        )
                                                                        if (not al_truthy(xa_be_a64_ir_has_op_p(gs_sp, sym("stp-off"))))
                                                                        else None
                                                                    )
                                                                    if (not al_truthy(xa_be_a64_ir_has_op_p(gl_lr, sym("ldp-off"))))
                                                                    else None
                                                                )
                                                                if (not al_truthy(xa_be_a64_ir_has_op_p(gl_eq, sym("ldp-off"))))
                                                                else None
                                                            )
                                                            if (not al_truthy(xa_be_a64_ir_has_op_p(gl_mk, sym("ldp-off"))))
                                                            else None
                                                        )
                                                        if al_truthy(xa_be_a64_ir_has_exact_op_p(gl_ok, [sym("ldp-off"), 1, 2, 3, 0]))
                                                        else None
                                                    )
                                                    if (not al_truthy(xa_be_a64_ir_has_exact_op_p(zs_hz, [sym("str-x"), 31, 3, 8])))
                                                    else None
                                                )
                                                if al_truthy(xa_be_a64_ir_has_exact_op_p(zs_ok, [sym("str-w"), 31, 1, 4]))
                                                else None
                                            )
                                            if (not al_truthy(xa_be_a64_ir_has_op_p(tb_lv, sym("tbz"))))
                                            else None
                                        )
                                        if al_truthy(xa_be_a64_ir_has_exact_op_p(tb_ok, [sym("tbz"), 1, 1, 10]))
                                        else None
                                    )
                                    if al_truthy(xa_be_a64_ir_has_exact_op_p(ca_ok, [sym("csinc"), 8, 8, 8, "cc"]))
                                    else None
                                )
                                if al_truthy(xa_be_a64_ir_has_exact_op_p(mv_ok, [sym("str-rx"), 9, 4, 5, 0]))
                                else None
                            )
                            if (not al_truthy(xa_be_a64_ir_has_op_p(mg_hz, sym("msub"))))
                            else None
                        )
                        if al_truthy(xa_be_a64_ir_has_op_p(mg_ok, sym("msub")))
                        else None
                    )
                    if (not al_truthy(xa_be_a64_ir_has_op_p(sc_cs, sym("cmp-r-lsl"))))
                    else None
                )
                if (not al_truthy(xa_be_a64_ir_has_op_p(sc_lv, sym("cmp-r-lsl"))))
                else None
            )
            if (not al_truthy(xa_be_a64_ir_has_op_p(sc_mi, sym("cmp-r-lsl"))))
            else None
        )
        if al_truthy(xa_be_a64_ir_has_op_p(sc_ok, sym("cmp-r-lsl")))
        else None
    )

# Wave-2 Track B unit selftest part 2: cold-diamond segment and loop base hoisting (positive + hostile-negative).
# local
def xa_be_a64_wave2_selftest_b():
    sb_ok = xa_be_a64_w2_pp([
        [sym("add-i"), 16, 0, 11],
        [sym("ldr-rx"), 2, 16, 3, 0],
        [sym("cbz"), 2, 20],
        [sym("lbl"), 10],
        [sym("add-i"), 16, 0, 11],
        [sym("ldr-rx"), 4, 16, 5, 0],
        [sym("add-r"), 0, 2, 4],
        [sym("ret")],
        [sym("lbl"), 20],
        [sym("add-r"), 2, 2, 6],
        [sym("cbnz"), 2, 10],
        [sym("b"), 30],
        [sym("lbl"), 30],
        [sym("movz"), 0, 0, 0],
        [sym("ret")]
    ])
    sb_sk = xa_be_a64_w2_pp([
        [sym("cbz"), 1, 10],
        [sym("add-i"), 16, 0, 11],
        [sym("ldr-rx"), 2, 16, 3, 0],
        [sym("lbl"), 10],
        [sym("add-i"), 16, 0, 11],
        [sym("ldr-rx"), 4, 16, 5, 0],
        [sym("add-r"), 0, 2, 4],
        [sym("ret")]
    ])
    sb_wb = xa_be_a64_w2_pp([
        [sym("add-i"), 16, 0, 11],
        [sym("ldr-rx"), 2, 16, 3, 0],
        [sym("cbz"), 2, 20],
        [sym("lbl"), 10],
        [sym("add-i"), 16, 0, 11],
        [sym("ldr-rx"), 4, 16, 5, 0],
        [sym("add-r"), 0, 2, 4],
        [sym("ret")],
        [sym("lbl"), 20],
        [sym("add-i"), 0, 0, 8],
        [sym("b"), 10]
    ])
    sb_fp = xa_be_a64_w2_pp([
        [sym("add-i"), 16, 0, 11],
        [sym("ldr-rd"), 16, 16, 3, 0],
        [sym("add-i"), 16, 0, 11],
        [sym("ldr-rd"), 17, 16, 5, 0],
        [sym("mov-rr"), 0, 16],
        [sym("ret")]
    ])
    lh_cd = xa_be_a64_w2_pp([
        [sym("movz"), 9, 0, 0],
        [sym("lbl"), 1],
        [sym("cmp-r"), 9, 3],
        [sym("bcond"), "cs", 20],
        [sym("lbl"), 11],
        [sym("add-i"), 16, 0, 11],
        [sym("ldr-rx"), 2, 16, 9, 0],
        [sym("add-r"), 4, 4, 2],
        [sym("add-i"), 9, 9, 1],
        [sym("cmp-i"), 9, 100],
        [sym("bcond"), "lt", 1],
        [sym("mov-rr"), 0, 4],
        [sym("ret")],
        [sym("lbl"), 20],
        [sym("add-r"), 9, 9, 3],
        [sym("cmp-r"), 9, 3],
        [sym("bcond"), "lo", 11],
        [sym("bl"), "rt_prim_oob"],
        [sym("brk"), 0]
    ])
    return (
        (
            (
                (
                    al_bool((not al_truthy(xa_be_a64_ir_has_exact_op_p(lh_cd, [sym("add-i"), 16, 0, 11]))))
                    if al_truthy(xa_be_a64_ir_has_exact_op_p(sb_fp, [sym("add-i"), 16, 0, 11]))
                    else None
                )
                if al_truthy(xa_be_a64_ir_has_exact_op_p(sb_wb, [sym("add-i"), 16, 0, 11]))
                else None
            )
            if al_truthy(xa_be_a64_ir_has_exact_op_p(sb_sk, [sym("add-i"), 16, 0, 11]))
            else None
        )
        if (not al_truthy(xa_be_a64_ir_has_exact_op_p(sb_ok, [sym("add-i"), 16, 0, 11])))
        else None
    )

# Run both parts of the Wave-2 Track B AArch64 unit selftest.
def xa_be_a64_wave2_selftest():
    return (xa_be_a64_wave2_selftest_b() if al_truthy(xa_be_a64_wave2_selftest_a()) else None)

# Emit AArch64 VP8 32-bit big-endian bool refill (`rev w0, w0`) into MSB-aligned (x24=val, x26=bits, x23=src_p, x22=s_lim).
# local
def xa_r5a_vp8_refill(minb, leof, lbl, acc):
    __th_1 = acc
    __th_2 = cons([sym("cmp-i"), 26, minb], __th_1)
    __th_3 = cons([sym("bcond"), "ge", lbl], __th_2)
    __th_4 = cons([sym("cmp-r"), 23, 22], __th_3)
    __th_5 = cons([sym("bcond"), "hi", leof], __th_4)
    __th_6 = cons([sym("ldr-w"), 0, 23, 0], __th_5)
    __th_7 = cons([sym("raw-u32"), 1522534400], __th_6)
    __th_8 = cons([sym("movz"), 1, 24, 0], __th_7)
    __th_9 = cons([sym("sub-r"), 1, 1, 26], __th_8)
    __th_10 = cons([sym("lslv"), 0, 0, 1], __th_9)
    __th_11 = cons([sym("orr-r"), 24, 24, 0], __th_10)
    __th_12 = cons([sym("add-i"), 26, 26, 32], __th_11)
    __th_13 = cons([sym("add-i"), 23, 23, 4], __th_12)
    return cons([sym("lbl"), lbl], __th_13)

# Emit single-branch ARMv8 VP8 bool bit decode using 1-cycle `clz w1, w25` (zero stack LUTs!).
# Input: x0=prob (1..255); jumps to lzero on bit=0, falls through on bit=1. Clobbers x0, x1.
# local
def xa_r5a_vp8_bit_j0(lzero, lone, acc):
    __th_1 = acc
    __th_2 = cons([sym("mul"), 0, 0, 25], __th_1)
    __th_3 = cons([sym("ubfm"), 0, 0, 8, 63], __th_2)
    __th_4 = cons([sym("ubfm"), 1, 24, 56, 63], __th_3)
    __th_5 = cons([sym("cmp-r"), 1, 0], __th_4)
    __th_6 = cons([sym("bcond"), "hi", lone], __th_5)
    __th_7 = cons([sym("add-i"), 25, 0, 1], __th_6)
    __th_8 = cons([sym("raw-u32"), 1522537249], __th_7)
    __th_9 = cons([sym("sub-i"), 1, 1, 24], __th_8)
    __th_10 = cons([sym("lslv"), 25, 25, 1], __th_9)
    __th_11 = cons([sym("sub-i"), 25, 25, 1], __th_10)
    __th_12 = cons([sym("lslv"), 24, 24, 1], __th_11)
    __th_13 = cons([sym("sub-r"), 26, 26, 1], __th_12)
    __th_14 = cons([sym("b"), lzero], __th_13)
    __th_15 = cons([sym("lbl"), lone], __th_14)
    __th_16 = cons([sym("sub-r"), 25, 25, 0], __th_15)
    __th_17 = cons([sym("add-i"), 0, 0, 1], __th_16)
    __th_18 = cons([sym("ubfm"), 0, 0, 8, 7], __th_17)
    __th_19 = cons([sym("sub-r"), 24, 24, 0], __th_18)
    __th_20 = cons([sym("raw-u32"), 1522537249], __th_19)
    __th_21 = cons([sym("sub-i"), 1, 1, 24], __th_20)
    __th_22 = cons([sym("lslv"), 25, 25, 1], __th_21)
    __th_23 = cons([sym("sub-i"), 25, 25, 1], __th_22)
    __th_24 = cons([sym("lslv"), 24, 24, 1], __th_23)
    return cons([sym("sub-r"), 26, 26, 1], __th_24)

# Emit AArch64 whole-row VP8 Partition 0 intra-mode bool decoder `.Lr5a_vp8_p0` (`rt_r5_vp8_lpf_hw` bits16..19 == 9).
# Entry: x0=0x90000|(send<<20), x1=v8tab, x2=s_base, x3=p0_off. Writes meta[mb_w*20] into v8tab[1456..], atomic top commit!
def xa_r5a_vp8_p0_row_onto(acc):
    __th_1 = acc
    __th_2 = cons([sym("lbl"), ".Lr5a_vp8_p0"], __th_1)
    __th_3 = cons([sym("sub-i"), 31, 31, 144], __th_2)
    __th_4 = cons([sym("str-x"), 19, 31, 64], __th_3)
    __th_5 = cons([sym("str-x"), 20, 31, 72], __th_4)
    __th_6 = cons([sym("str-x"), 21, 31, 80], __th_5)
    __th_7 = cons([sym("str-x"), 22, 31, 88], __th_6)
    __th_8 = cons([sym("str-x"), 23, 31, 96], __th_7)
    __th_9 = cons([sym("str-x"), 24, 31, 104], __th_8)
    __th_10 = cons([sym("str-x"), 25, 31, 112], __th_9)
    __th_11 = cons([sym("str-x"), 26, 31, 120], __th_10)
    __th_12 = cons([sym("str-x"), 27, 31, 128], __th_11)
    __th_13 = cons([sym("mov-rr"), 19, 1], __th_12)
    __th_14 = cons([sym("add-r"), 20, 1, 3], __th_13)
    __th_15 = cons([sym("str-x"), 2, 31, 0], __th_14)
    __th_16 = cons([sym("ubfm"), 0, 0, 20, 63], __th_15)
    __th_17 = cons([sym("add-r"), 22, 2, 0], __th_16)
    __th_18 = cons([sym("sub-i"), 22, 22, 4], __th_17)
    __th_19 = cons([sym("ldr-x"), 23, 20, 0], __th_18)
    __th_20 = cons([sym("add-r"), 23, 23, 2], __th_19)
    __th_21 = cons([sym("ldr-x"), 24, 20, 8], __th_20)
    __th_22 = cons([sym("ldr-x"), 25, 20, 16], __th_21)
    __th_23 = cons([sym("sub-i"), 25, 25, 1], __th_22)
    __th_24 = cons([sym("ldr-x"), 26, 20, 24], __th_23)
    __th_25 = cons([sym("movn"), 1, 6, 0], __th_24)
    __th_26 = cons([sym("cmp-r"), 26, 1], __th_25)
    __th_27 = cons([sym("bcond"), "ge", ".Lr5ap_shi"], __th_26)
    __th_28 = cons([sym("movz"), 24, 0, 0], __th_27)
    __th_29 = cons([sym("b"), ".Lr5ap_shd"], __th_28)
    __th_30 = cons([sym("lbl"), ".Lr5ap_shi"], __th_29)
    __th_31 = cons([sym("movz"), 1, 56, 0], __th_30)
    __th_32 = cons([sym("sub-r"), 1, 1, 26], __th_31)
    __th_33 = cons([sym("lslv"), 24, 24, 1], __th_32)
    __th_34 = cons([sym("lbl"), ".Lr5ap_shd"], __th_33)
    __th_35 = cons([sym("str-x"), 23, 31, 24], __th_34)
    __th_36 = cons([sym("str-x"), 24, 31, 32], __th_35)
    __th_37 = cons([sym("str-x"), 25, 31, 40], __th_36)
    __th_38 = cons([sym("str-x"), 26, 31, 48], __th_37)
    __th_39 = cons([sym("ldr-x"), 27, 20, 32], __th_38)
    __th_40 = cons([sym("ldr-x"), 0, 20, 40], __th_39)
    __th_41 = cons([sym("str-x"), 0, 31, 8], __th_40)
    __th_42 = cons([sym("str-w"), 31, 31, 60], __th_41)
    __th_43 = cons([sym("str-x"), 31, 31, 16], __th_42)
    __th_44 = cons([sym("add-i"), 21, 19, 1456], __th_43)
    __th_45 = cons([sym("lbl"), ".Lr5ap_mlp"], __th_44)
    __th_46 = cons([sym("ldr-x"), 0, 31, 16], __th_45)
    __th_47 = cons([sym("ldr-x"), 1, 31, 8], __th_46)
    __th_48 = cons([sym("cmp-r"), 0, 1], __th_47)
    __th_49 = cons([sym("bcond"), "hs", ".Lr5ap_ok"], __th_48)
    __th_50 = cons([sym("add-i"), 6, 20, 984], __th_49)
    __th_51 = cons([sym("ldr-rw"), 7, 6, 0, 1], __th_50)
    __th_52 = cons([sym("str-w"), 7, 31, 56], __th_51)
    __th_53 = xa_r5a_vp8_refill(21, ".Lr5ap_eof", ".Lr5ap_rfa", __th_52)
    __th_54 = cons([sym("movz"), 2, 0, 0], __th_53)
    __th_55 = cons([sym("ubfm"), 0, 27, 0, 0], __th_54)
    __th_56 = cons([sym("cbz"), 0, ".Lr5ap_segd"], __th_55)
    __th_57 = cons([sym("ubfm"), 0, 27, 16, 23], __th_56)
    __th_58 = xa_r5a_vp8_bit_j0(".Lr5ap_sega", ".Lr5ap_psg", __th_57)
    __th_59 = cons([sym("ubfm"), 0, 27, 32, 39], __th_58)
    __th_60 = cons([sym("b"), ".Lr5ap_segb"], __th_59)
    __th_61 = cons([sym("lbl"), ".Lr5ap_sega"], __th_60)
    __th_62 = cons([sym("ubfm"), 0, 27, 24, 31], __th_61)
    __th_63 = xa_r5a_vp8_bit_j0(".Lr5ap_sga", ".Lr5ap_psa", __th_62)
    __th_64 = cons([sym("movz"), 2, 1, 0], __th_63)
    __th_65 = cons([sym("b"), ".Lr5ap_segd"], __th_64)
    __th_66 = cons([sym("lbl"), ".Lr5ap_sga"], __th_65)
    __th_67 = cons([sym("movz"), 2, 0, 0], __th_66)
    __th_68 = cons([sym("b"), ".Lr5ap_segd"], __th_67)
    __th_69 = cons([sym("lbl"), ".Lr5ap_segb"], __th_68)
    __th_70 = xa_r5a_vp8_bit_j0(".Lr5ap_sgb", ".Lr5ap_psb", __th_69)
    __th_71 = cons([sym("movz"), 2, 3, 0], __th_70)
    __th_72 = cons([sym("b"), ".Lr5ap_segd"], __th_71)
    __th_73 = cons([sym("lbl"), ".Lr5ap_sgb"], __th_72)
    __th_74 = cons([sym("movz"), 2, 2, 0], __th_73)
    __th_75 = cons([sym("lbl"), ".Lr5ap_segd"], __th_74)
    __th_76 = cons([sym("str-b"), 2, 21, 0], __th_75)
    __th_77 = cons([sym("movz"), 2, 0, 0], __th_76)
    __th_78 = cons([sym("ubfm"), 0, 27, 1, 1], __th_77)
    __th_79 = cons([sym("cbz"), 0, ".Lr5ap_skd"], __th_78)
    __th_80 = cons([sym("ubfm"), 0, 27, 8, 15], __th_79)
    __th_81 = xa_r5a_vp8_bit_j0(".Lr5ap_skz", ".Lr5ap_psk", __th_80)
    __th_82 = cons([sym("movz"), 2, 1, 0], __th_81)
    __th_83 = cons([sym("b"), ".Lr5ap_skd"], __th_82)
    __th_84 = cons([sym("lbl"), ".Lr5ap_skz"], __th_83)
    __th_85 = cons([sym("movz"), 2, 0, 0], __th_84)
    __th_86 = cons([sym("lbl"), ".Lr5ap_skd"], __th_85)
    __th_87 = cons([sym("str-b"), 2, 21, 1], __th_86)
    __th_88 = xa_r5a_vp8_refill(21, ".Lr5ap_eof", ".Lr5ap_rfy", __th_87)
    __th_89 = cons([sym("movz"), 0, 145, 0], __th_88)
    __th_90 = xa_r5a_vp8_bit_j0(".Lr5ap_i4", ".Lr5ap_pym", __th_89)
    __th_91 = cons([sym("str-b"), 31, 21, 2], __th_90)
    __th_92 = cons([sym("movz"), 0, 156, 0], __th_91)
    __th_93 = xa_r5a_vp8_bit_j0(".Lr5ap_yma", ".Lr5ap_pya", __th_92)
    __th_94 = cons([sym("movz"), 0, 128, 0], __th_93)
    __th_95 = cons([sym("b"), ".Lr5ap_ymb"], __th_94)
    __th_96 = cons([sym("lbl"), ".Lr5ap_yma"], __th_95)
    __th_97 = cons([sym("movz"), 0, 163, 0], __th_96)
    __th_98 = xa_r5a_vp8_bit_j0(".Lr5ap_ymz", ".Lr5ap_pyb", __th_97)
    __th_99 = cons([sym("movz"), 2, 2, 0], __th_98)
    __th_100 = cons([sym("b"), ".Lr5ap_ymst"], __th_99)
    __th_101 = cons([sym("lbl"), ".Lr5ap_ymz"], __th_100)
    __th_102 = cons([sym("movz"), 2, 0, 0], __th_101)
    __th_103 = cons([sym("b"), ".Lr5ap_ymst"], __th_102)
    __th_104 = cons([sym("lbl"), ".Lr5ap_ymb"], __th_103)
    __th_105 = xa_r5a_vp8_bit_j0(".Lr5ap_ymc", ".Lr5ap_pyc", __th_104)
    __th_106 = cons([sym("movz"), 2, 1, 0], __th_105)
    __th_107 = cons([sym("b"), ".Lr5ap_ymst"], __th_106)
    __th_108 = cons([sym("lbl"), ".Lr5ap_ymc"], __th_107)
    __th_109 = cons([sym("movz"), 2, 3, 0], __th_108)
    __th_110 = cons([sym("lbl"), ".Lr5ap_ymst"], __th_109)
    __th_111 = cons([sym("str-b"), 2, 21, 4], __th_110)
    __th_112 = cons([sym("orr-r-lsl"), 2, 2, 2, 8], __th_111)
    __th_113 = cons([sym("orr-r-lsl"), 2, 2, 2, 16], __th_112)
    __th_114 = cons([sym("str-w"), 2, 31, 60], __th_113)
    __th_115 = cons([sym("b"), ".Lr5ap_uv"], __th_114)
    __th_116 = cons([sym("lbl"), ".Lr5ap_i4"], __th_115)
    __th_117 = cons([sym("movz"), 0, 1, 0], __th_116)
    __th_118 = cons([sym("str-b"), 0, 21, 2], __th_117)
    __th_119 = cons([sym("movz"), 8, 0, 0], __th_118)
    __th_120 = cons([sym("lbl"), ".Lr5ap_blp"], __th_119)
    __th_121 = cons([sym("cmp-i"), 8, 16], __th_120)
    __th_122 = cons([sym("bcond"), "hs", ".Lr5ap_uv"], __th_121)
    __th_123 = cons([sym("ubfm"), 0, 8, 0, 1], __th_122)
    __th_124 = cons([sym("add-i"), 6, 31, 56], __th_123)
    __th_125 = cons([sym("ldr-rb"), 7, 6, 0, 0], __th_124)
    __th_126 = cons([sym("cbnz"), 0, ".Lr5ap_lmok"], __th_125)
    __th_127 = cons([sym("ubfm"), 1, 8, 2, 3], __th_126)
    __th_128 = cons([sym("add-i"), 6, 31, 60], __th_127)
    __th_129 = cons([sym("ldr-rb"), 9, 6, 1, 0], __th_128)
    __th_130 = cons([sym("lbl"), ".Lr5ap_lmok"], __th_129)
    __th_131 = cons([sym("add-r-lsl"), 0, 7, 7, 2], __th_130)
    __th_132 = cons([sym("add-r"), 0, 0, 0], __th_131)
    __th_133 = cons([sym("add-r"), 0, 0, 9], __th_132)
    __th_134 = cons([sym("add-r-lsl"), 7, 0, 0, 3], __th_133)
    __th_135 = cons([sym("add-r"), 7, 7, 20], __th_134)
    __th_136 = cons([sym("add-i"), 7, 7, 64], __th_135)
    __th_137 = xa_r5a_vp8_refill(8, ".Lr5ap_eof", ".Lr5ap_rf0", __th_136)
    __th_138 = cons([sym("ldr-b"), 0, 7, 0], __th_137)
    __th_139 = xa_r5a_vp8_bit_j0(".Lr5ap_bmdc", ".Lr5ap_pb0", __th_138)
    __th_140 = cons([sym("movz"), 10, 1, 0], __th_139)
    __th_141 = cons([sym("lbl"), ".Lr5ap_tlp"], __th_140)
    __th_142 = xa_r5a_vp8_refill(8, ".Lr5ap_eof", ".Lr5ap_rfb", __th_141)
    __th_143 = cons([sym("ldr-rb"), 0, 7, 10, 0], __th_142)
    __th_144 = xa_r5a_vp8_bit_j0(".Lr5ap_bmz", ".Lr5ap_bmo", __th_143)
    __th_145 = cons([sym("add-i"), 6, 20, 965], __th_144)
    __th_146 = cons([sym("add-r-lsl"), 6, 6, 10, 1], __th_145)
    __th_147 = cons([sym("ldr-b"), 10, 6, 0], __th_146)
    __th_148 = cons([sym("b"), ".Lr5ap_bmg"], __th_147)
    __th_149 = cons([sym("lbl"), ".Lr5ap_bmz"], __th_148)
    __th_150 = cons([sym("add-i"), 6, 20, 964], __th_149)
    __th_151 = cons([sym("add-r-lsl"), 6, 6, 10, 1], __th_150)
    __th_152 = cons([sym("ldr-b"), 10, 6, 0], __th_151)
    __th_153 = cons([sym("lbl"), ".Lr5ap_bmg"], __th_152)
    __th_154 = cons([sym("sbfm"), 10, 10, 0, 7], __th_153)
    __th_155 = cons([sym("cmp-i"), 10, 0], __th_154)
    __th_156 = cons([sym("bcond"), "gt", ".Lr5ap_tlp"], __th_155)
    __th_157 = cons([sym("sub-r"), 9, 31, 10], __th_156)
    __th_158 = cons([sym("b"), ".Lr5ap_bmst"], __th_157)
    __th_159 = cons([sym("lbl"), ".Lr5ap_bmdc"], __th_158)
    __th_160 = cons([sym("movz"), 9, 0, 0], __th_159)
    __th_161 = cons([sym("lbl"), ".Lr5ap_bmst"], __th_160)
    __th_162 = cons([sym("add-i"), 6, 21, 4], __th_161)
    __th_163 = cons([sym("str-rb"), 9, 6, 8, 0], __th_162)
    __th_164 = cons([sym("ubfm"), 0, 8, 0, 1], __th_163)
    __th_165 = cons([sym("add-i"), 6, 31, 56], __th_164)
    __th_166 = cons([sym("str-rb"), 9, 6, 0, 0], __th_165)
    __th_167 = cons([sym("cmp-i"), 0, 3], __th_166)
    __th_168 = cons([sym("bcond"), "ne", ".Lr5ap_bnx"], __th_167)
    __th_169 = cons([sym("ubfm"), 1, 8, 2, 3], __th_168)
    __th_170 = cons([sym("add-i"), 6, 31, 60], __th_169)
    __th_171 = cons([sym("str-rb"), 9, 6, 1, 0], __th_170)
    __th_172 = cons([sym("lbl"), ".Lr5ap_bnx"], __th_171)
    __th_173 = cons([sym("add-i"), 8, 8, 1], __th_172)
    __th_174 = cons([sym("b"), ".Lr5ap_blp"], __th_173)
    __th_175 = cons([sym("lbl"), ".Lr5ap_uv"], __th_174)
    __th_176 = xa_r5a_vp8_refill(21, ".Lr5ap_eof", ".Lr5ap_rfc", __th_175)
    __th_177 = cons([sym("movz"), 0, 142, 0], __th_176)
    __th_178 = xa_r5a_vp8_bit_j0(".Lr5ap_uvz", ".Lr5ap_pua", __th_177)
    __th_179 = cons([sym("movz"), 0, 114, 0], __th_178)
    __th_180 = xa_r5a_vp8_bit_j0(".Lr5ap_uvv", ".Lr5ap_pub", __th_179)
    __th_181 = cons([sym("movz"), 0, 183, 0], __th_180)
    __th_182 = xa_r5a_vp8_bit_j0(".Lr5ap_uvh", ".Lr5ap_puc", __th_181)
    __th_183 = cons([sym("movz"), 2, 1, 0], __th_182)
    __th_184 = cons([sym("b"), ".Lr5ap_uvst"], __th_183)
    __th_185 = cons([sym("lbl"), ".Lr5ap_uvz"], __th_184)
    __th_186 = cons([sym("movz"), 2, 0, 0], __th_185)
    __th_187 = cons([sym("b"), ".Lr5ap_uvst"], __th_186)
    __th_188 = cons([sym("lbl"), ".Lr5ap_uvv"], __th_187)
    __th_189 = cons([sym("movz"), 2, 2, 0], __th_188)
    __th_190 = cons([sym("b"), ".Lr5ap_uvst"], __th_189)
    __th_191 = cons([sym("lbl"), ".Lr5ap_uvh"], __th_190)
    __th_192 = cons([sym("movz"), 2, 3, 0], __th_191)
    __th_193 = cons([sym("lbl"), ".Lr5ap_uvst"], __th_192)
    __th_194 = cons([sym("str-b"), 2, 21, 3], __th_193)
    __th_195 = cons([sym("add-i"), 21, 21, 20], __th_194)
    __th_196 = cons([sym("ldr-x"), 0, 31, 16], __th_195)
    __th_197 = cons([sym("add-i"), 0, 0, 1], __th_196)
    __th_198 = cons([sym("str-x"), 0, 31, 16], __th_197)
    __th_199 = cons([sym("b"), ".Lr5ap_mlp"], __th_198)
    __th_200 = cons([sym("lbl"), ".Lr5ap_eof"], __th_199)
    __th_201 = cons([sym("ldr-x"), 23, 31, 24], __th_200)
    __th_202 = cons([sym("ldr-x"), 24, 31, 32], __th_201)
    __th_203 = cons([sym("ldr-x"), 25, 31, 40], __th_202)
    __th_204 = cons([sym("ldr-x"), 26, 31, 48], __th_203)
    __th_205 = cons([sym("movz"), 7, 2, 0], __th_204)
    __th_206 = cons([sym("b"), ".Lr5ap_fin"], __th_205)
    __th_207 = cons([sym("lbl"), ".Lr5ap_ok"], __th_206)
    __th_208 = cons([sym("movz"), 0, 0, 0], __th_207)
    __th_209 = cons([sym("ldr-x"), 1, 31, 8], __th_208)
    __th_210 = cons([sym("add-i"), 6, 19, 1456], __th_209)
    __th_211 = cons([sym("add-i"), 8, 20, 984], __th_210)
    __th_212 = cons([sym("lbl"), ".Lr5ap_cmtlp"], __th_211)
    __th_213 = cons([sym("cmp-r"), 0, 1], __th_212)
    __th_214 = cons([sym("bcond"), "hs", ".Lr5ap_cmtdn"], __th_213)
    __th_215 = cons([sym("ldr-b"), 2, 6, 2], __th_214)
    __th_216 = cons([sym("cbnz"), 2, ".Lr5ap_cmti"], __th_215)
    __th_217 = cons([sym("ldr-b"), 2, 6, 4], __th_216)
    __th_218 = cons([sym("orr-r-lsl"), 2, 2, 2, 8], __th_217)
    __th_219 = cons([sym("orr-r-lsl"), 2, 2, 2, 16], __th_218)
    __th_220 = cons([sym("b"), ".Lr5ap_cmtst"], __th_219)
    __th_221 = cons([sym("lbl"), ".Lr5ap_cmti"], __th_220)
    __th_222 = cons([sym("ldr-w"), 2, 6, 16], __th_221)
    __th_223 = cons([sym("lbl"), ".Lr5ap_cmtst"], __th_222)
    __th_224 = cons([sym("str-w"), 2, 8, 0], __th_223)
    __th_225 = cons([sym("add-i"), 6, 6, 20], __th_224)
    __th_226 = cons([sym("add-i"), 8, 8, 4], __th_225)
    __th_227 = cons([sym("add-i"), 0, 0, 1], __th_226)
    __th_228 = cons([sym("b"), ".Lr5ap_cmtlp"], __th_227)
    __th_229 = cons([sym("lbl"), ".Lr5ap_cmtdn"], __th_228)
    __th_230 = cons([sym("movz"), 7, 1, 0], __th_229)
    __th_231 = cons([sym("lbl"), ".Lr5ap_fin"], __th_230)
    __th_232 = cons([sym("movn"), 1, 6, 0], __th_231)
    __th_233 = cons([sym("cmp-r"), 26, 1], __th_232)
    __th_234 = cons([sym("bcond"), "ge", ".Lr5ap_sho"], __th_233)
    __th_235 = cons([sym("movz"), 24, 0, 0], __th_234)
    __th_236 = cons([sym("b"), ".Lr5ap_shod"], __th_235)
    __th_237 = cons([sym("lbl"), ".Lr5ap_sho"], __th_236)
    __th_238 = cons([sym("movz"), 1, 56, 0], __th_237)
    __th_239 = cons([sym("sub-r"), 1, 1, 26], __th_238)
    __th_240 = cons([sym("lsrv"), 24, 24, 1], __th_239)
    __th_241 = cons([sym("lbl"), ".Lr5ap_shod"], __th_240)
    __th_242 = cons([sym("ldr-x"), 2, 31, 0], __th_241)
    __th_243 = cons([sym("sub-r"), 23, 23, 2], __th_242)
    __th_244 = cons([sym("add-i"), 25, 25, 1], __th_243)
    __th_245 = cons([sym("str-x"), 23, 20, 0], __th_244)
    __th_246 = cons([sym("str-x"), 24, 20, 8], __th_245)
    __th_247 = cons([sym("str-x"), 25, 20, 16], __th_246)
    __th_248 = cons([sym("str-x"), 26, 20, 24], __th_247)
    __th_249 = cons([sym("str-x"), 7, 20, 56], __th_248)
    __th_250 = cons([sym("ldr-x"), 19, 31, 64], __th_249)
    __th_251 = cons([sym("ldr-x"), 20, 31, 72], __th_250)
    __th_252 = cons([sym("ldr-x"), 21, 31, 80], __th_251)
    __th_253 = cons([sym("ldr-x"), 22, 31, 88], __th_252)
    __th_254 = cons([sym("ldr-x"), 23, 31, 96], __th_253)
    __th_255 = cons([sym("ldr-x"), 24, 31, 104], __th_254)
    __th_256 = cons([sym("ldr-x"), 25, 31, 112], __th_255)
    __th_257 = cons([sym("ldr-x"), 26, 31, 120], __th_256)
    __th_258 = cons([sym("ldr-x"), 27, 31, 128], __th_257)
    __th_259 = cons([sym("add-i"), 31, 31, 144], __th_258)
    __th_260 = cons([sym("movz"), 0, 1, 0], __th_259)
    return cons([sym("b"), ".Lr5l_exit"], __th_260)

# Emit AArch64 whole-plane / sliding-window VP8 NEON LPF `.Lr5a_vp8_lpfp` (`rt_r5_vp8_lpf_hw` bits16..19 == 11).
# Calls `.Lr5l_sub` directly in registers (0 AIR FFI overhead per edge!), supports is_y=0/1 and paired U+V!
# Entry: x0=0xB0000|(is_y<<20)|(mbw<<21)|(rows<<32)|(ft<<43)|(paired<<44), x1=base_p, x2=stride, x3=mp_b.
def xa_r5a_vp8_lpf_plane_onto(acc):
    __th_1 = acc
    __th_2 = cons([sym("lbl"), ".Lr5a_vp8_lpfp"], __th_1)
    __th_3 = cons([sym("sub-i"), 31, 31, 128], __th_2)
    __th_4 = cons([sym("str-x"), 19, 31, 32], __th_3)
    __th_5 = cons([sym("str-x"), 20, 31, 40], __th_4)
    __th_6 = cons([sym("str-x"), 21, 31, 48], __th_5)
    __th_7 = cons([sym("str-x"), 22, 31, 56], __th_6)
    __th_8 = cons([sym("str-x"), 23, 31, 64], __th_7)
    __th_9 = cons([sym("str-x"), 24, 31, 72], __th_8)
    __th_10 = cons([sym("str-x"), 25, 31, 80], __th_9)
    __th_11 = cons([sym("str-x"), 26, 31, 88], __th_10)
    __th_12 = cons([sym("str-x"), 27, 31, 96], __th_11)
    __th_13 = cons([sym("str-x"), 30, 31, 104], __th_12)
    __th_14 = cons([sym("mov-rr"), 19, 1], __th_13)
    __th_15 = cons([sym("mov-rr"), 20, 2], __th_14)
    __th_16 = cons([sym("mov-rr"), 21, 3], __th_15)
    __th_17 = cons([sym("ubfm"), 22, 0, 20, 20], __th_16)
    __th_18 = cons([sym("add-i"), 22, 22, 1], __th_17)
    __th_19 = cons([sym("ubfm"), 22, 22, 61, 60], __th_18)
    __th_20 = cons([sym("ubfm"), 23, 0, 21, 31], __th_19)
    __th_21 = cons([sym("ubfm"), 24, 0, 32, 42], __th_20)
    __th_22 = cons([sym("ubfm"), 25, 0, 43, 43], __th_21)
    __th_23 = cons([sym("ubfm"), 26, 0, 44, 44], __th_22)
    __th_24 = cons([sym("add-i"), 26, 26, 1], __th_23)
    __th_25 = cons([sym("movz"), 27, 0, 0], __th_24)
    __th_26 = cons([sym("lbl"), ".Lr5alp_pl"], __th_25)
    __th_27 = cons([sym("cmp-r"), 27, 26], __th_26)
    __th_28 = cons([sym("bcond"), "hs", ".Lr5alp_dn"], __th_27)
    __th_29 = cons([sym("mul"), 6, 22, 20], __th_28)
    __th_30 = cons([sym("add-r-lsl"), 7, 6, 6, 1], __th_29)
    __th_31 = cons([sym("mul"), 7, 7, 27], __th_30)
    __th_32 = cons([sym("add-r"), 7, 19, 7], __th_31)
    __th_33 = cons([sym("str-x"), 7, 31, 0], __th_32)
    __th_34 = cons([sym("str-x"), 31, 31, 8], __th_33)
    __th_35 = cons([sym("lbl"), ".Lr5alp_ylp"], __th_34)
    __th_36 = cons([sym("ldr-x"), 6, 31, 8], __th_35)
    __th_37 = cons([sym("cmp-r"), 6, 24], __th_36)
    __th_38 = cons([sym("bcond"), "hs", ".Lr5alp_pnx"], __th_37)
    __th_39 = cons([sym("mul"), 7, 22, 20], __th_38)
    __th_40 = cons([sym("mul"), 7, 7, 6], __th_39)
    __th_41 = cons([sym("ldr-x"), 8, 31, 0], __th_40)
    __th_42 = cons([sym("add-r"), 8, 8, 7], __th_41)
    __th_43 = cons([sym("str-x"), 8, 31, 16], __th_42)
    __th_44 = cons([sym("str-x"), 31, 31, 24], __th_43)
    __th_45 = cons([sym("lbl"), ".Lr5alp_xlp"], __th_44)
    __th_46 = cons([sym("ldr-x"), 6, 31, 24], __th_45)
    __th_47 = cons([sym("cmp-r"), 6, 23], __th_46)
    __th_48 = cons([sym("bcond"), "hs", ".Lr5alp_ynx"], __th_47)
    __th_49 = cons([sym("ldr-x"), 7, 31, 8], __th_48)
    __th_50 = cons([sym("mul"), 7, 7, 23], __th_49)
    __th_51 = cons([sym("add-r"), 7, 7, 6], __th_50)
    __th_52 = cons([sym("ubfm"), 7, 7, 62, 61], __th_51)
    __th_53 = cons([sym("add-r"), 7, 21, 7], __th_52)
    __th_54 = cons([sym("ldr-b"), 8, 7, 0], __th_53)
    __th_55 = cons([sym("cbz"), 8, ".Lr5alp_xnx"], __th_54)
    __th_56 = cons([sym("ldr-b"), 9, 7, 1], __th_55)
    __th_57 = cons([sym("ldr-b"), 10, 7, 2], __th_56)
    __th_58 = cons([sym("ldr-b"), 11, 7, 3], __th_57)
    __th_59 = cons([sym("add-r-lsl"), 12, 9, 8, 1], __th_58)
    __th_60 = cons([sym("ubfm"), 13, 12, 48, 47], __th_59)
    __th_61 = cons([sym("orr-r-lsl"), 13, 13, 9, 8], __th_60)
    __th_62 = cons([sym("orr-r"), 13, 13, 10], __th_61)
    __th_63 = cons([sym("add-i"), 12, 12, 4], __th_62)
    __th_64 = cons([sym("ubfm"), 14, 12, 48, 47], __th_63)
    __th_65 = cons([sym("orr-r-lsl"), 14, 14, 9, 8], __th_64)
    __th_66 = cons([sym("orr-r"), 14, 14, 10], __th_65)
    __th_67 = cons([sym("ldr-x"), 15, 31, 16], __th_66)
    __th_68 = cons([sym("mul"), 6, 6, 22], __th_67)
    __th_69 = cons([sym("add-r"), 15, 15, 6], __th_68)
    __th_70 = cons([sym("str-x"), 15, 31, 112], __th_69)
    __th_71 = cons([sym("orr-r-lsl"), 13, 13, 14, 24], __th_70)
    __th_72 = cons([sym("orr-r-lsl"), 13, 13, 11, 48], __th_71)
    __th_73 = cons([sym("str-x"), 13, 31, 120], __th_72)
    __th_74 = cons([sym("ldr-x"), 6, 31, 24], __th_73)
    __th_75 = cons([sym("cbz"), 6, ".Lr5alp_vi"], __th_74)
    __th_76 = cons([sym("ubfm"), 0, 22, 60, 59], __th_75)
    __th_77 = cons([sym("add-i"), 0, 0, 1], __th_76)
    __th_78 = cons([sym("mov-rr"), 1, 15], __th_77)
    __th_79 = cons([sym("mov-rr"), 2, 20], __th_78)
    __th_80 = cons([sym("mov-rr"), 3, 14], __th_79)
    __th_81 = cons([sym("bl"), ".Lr5l_sub"], __th_80)
    __th_82 = cons([sym("lbl"), ".Lr5alp_vi"], __th_81)
    __th_83 = cons([sym("ldr-x"), 13, 31, 120], __th_82)
    __th_84 = cons([sym("ubfm"), 11, 13, 48, 55], __th_83)
    __th_85 = cons([sym("cbnz"), 11, ".Lr5alp_hm"], __th_84)
    __th_86 = cons([sym("ubfm"), 0, 22, 60, 59], __th_85)
    __th_87 = cons([sym("add-i"), 0, 0, 3], __th_86)
    __th_88 = cons([sym("ldr-x"), 1, 31, 112], __th_87)
    __th_89 = cons([sym("add-i"), 1, 1, 4], __th_88)
    __th_90 = cons([sym("mov-rr"), 2, 20], __th_89)
    __th_91 = cons([sym("ubfm"), 3, 13, 0, 23], __th_90)
    __th_92 = cons([sym("bl"), ".Lr5l_sub"], __th_91)
    __th_93 = cons([sym("cmp-i"), 22, 16], __th_92)
    __th_94 = cons([sym("bcond"), "ne", ".Lr5alp_hm"], __th_93)
    __th_95 = cons([sym("ubfm"), 0, 22, 60, 59], __th_94)
    __th_96 = cons([sym("add-i"), 0, 0, 3], __th_95)
    __th_97 = cons([sym("ldr-x"), 1, 31, 112], __th_96)
    __th_98 = cons([sym("add-i"), 1, 1, 8], __th_97)
    __th_99 = cons([sym("mov-rr"), 2, 20], __th_98)
    __th_100 = cons([sym("ldr-x"), 3, 31, 120], __th_99)
    __th_101 = cons([sym("ubfm"), 3, 3, 0, 23], __th_100)
    __th_102 = cons([sym("bl"), ".Lr5l_sub"], __th_101)
    __th_103 = cons([sym("ubfm"), 0, 22, 60, 59], __th_102)
    __th_104 = cons([sym("add-i"), 0, 0, 3], __th_103)
    __th_105 = cons([sym("ldr-x"), 1, 31, 112], __th_104)
    __th_106 = cons([sym("add-i"), 1, 1, 12], __th_105)
    __th_107 = cons([sym("mov-rr"), 2, 20], __th_106)
    __th_108 = cons([sym("ldr-x"), 3, 31, 120], __th_107)
    __th_109 = cons([sym("ubfm"), 3, 3, 0, 23], __th_108)
    __th_110 = cons([sym("bl"), ".Lr5l_sub"], __th_109)
    __th_111 = cons([sym("lbl"), ".Lr5alp_hm"], __th_110)
    __th_112 = cons([sym("ldr-x"), 6, 31, 8], __th_111)
    __th_113 = cons([sym("orr-r"), 6, 6, 25], __th_112)
    __th_114 = cons([sym("cbz"), 6, ".Lr5alp_hi"], __th_113)
    __th_115 = cons([sym("ubfm"), 0, 22, 60, 59], __th_114)
    __th_116 = cons([sym("ldr-x"), 1, 31, 112], __th_115)
    __th_117 = cons([sym("mov-rr"), 2, 20], __th_116)
    __th_118 = cons([sym("ldr-x"), 3, 31, 120], __th_117)
    __th_119 = cons([sym("ubfm"), 3, 3, 24, 47], __th_118)
    __th_120 = cons([sym("bl"), ".Lr5l_sub"], __th_119)
    __th_121 = cons([sym("lbl"), ".Lr5alp_hi"], __th_120)
    __th_122 = cons([sym("ldr-x"), 13, 31, 120], __th_121)
    __th_123 = cons([sym("ubfm"), 11, 13, 48, 55], __th_122)
    __th_124 = cons([sym("cbnz"), 11, ".Lr5alp_xnx"], __th_123)
    __th_125 = cons([sym("ubfm"), 0, 22, 60, 59], __th_124)
    __th_126 = cons([sym("add-i"), 0, 0, 2], __th_125)
    __th_127 = cons([sym("ldr-x"), 1, 31, 112], __th_126)
    __th_128 = cons([sym("add-r-lsl"), 1, 1, 20, 2], __th_127)
    __th_129 = cons([sym("mov-rr"), 2, 20], __th_128)
    __th_130 = cons([sym("ubfm"), 3, 13, 0, 23], __th_129)
    __th_131 = cons([sym("bl"), ".Lr5l_sub"], __th_130)
    __th_132 = cons([sym("cmp-i"), 22, 16], __th_131)
    __th_133 = cons([sym("bcond"), "ne", ".Lr5alp_xnx"], __th_132)
    __th_134 = cons([sym("ubfm"), 0, 22, 60, 59], __th_133)
    __th_135 = cons([sym("add-i"), 0, 0, 2], __th_134)
    __th_136 = cons([sym("ldr-x"), 1, 31, 112], __th_135)
    __th_137 = cons([sym("add-r-lsl"), 1, 1, 20, 3], __th_136)
    __th_138 = cons([sym("mov-rr"), 2, 20], __th_137)
    __th_139 = cons([sym("ldr-x"), 3, 31, 120], __th_138)
    __th_140 = cons([sym("ubfm"), 3, 3, 0, 23], __th_139)
    __th_141 = cons([sym("bl"), ".Lr5l_sub"], __th_140)
    __th_142 = cons([sym("ubfm"), 0, 22, 60, 59], __th_141)
    __th_143 = cons([sym("add-i"), 0, 0, 2], __th_142)
    __th_144 = cons([sym("ldr-x"), 1, 31, 112], __th_143)
    __th_145 = cons([sym("add-r-lsl"), 1, 1, 20, 3], __th_144)
    __th_146 = cons([sym("add-r-lsl"), 1, 1, 20, 2], __th_145)
    __th_147 = cons([sym("mov-rr"), 2, 20], __th_146)
    __th_148 = cons([sym("ldr-x"), 3, 31, 120], __th_147)
    __th_149 = cons([sym("ubfm"), 3, 3, 0, 23], __th_148)
    __th_150 = cons([sym("bl"), ".Lr5l_sub"], __th_149)
    __th_151 = cons([sym("lbl"), ".Lr5alp_xnx"], __th_150)
    __th_152 = cons([sym("ldr-x"), 6, 31, 24], __th_151)
    __th_153 = cons([sym("add-i"), 6, 6, 1], __th_152)
    __th_154 = cons([sym("str-x"), 6, 31, 24], __th_153)
    __th_155 = cons([sym("b"), ".Lr5alp_xlp"], __th_154)
    __th_156 = cons([sym("lbl"), ".Lr5alp_ynx"], __th_155)
    __th_157 = cons([sym("ldr-x"), 6, 31, 8], __th_156)
    __th_158 = cons([sym("add-i"), 6, 6, 1], __th_157)
    __th_159 = cons([sym("str-x"), 6, 31, 8], __th_158)
    __th_160 = cons([sym("b"), ".Lr5alp_ylp"], __th_159)
    __th_161 = cons([sym("lbl"), ".Lr5alp_pnx"], __th_160)
    __th_162 = cons([sym("add-i"), 27, 27, 1], __th_161)
    __th_163 = cons([sym("b"), ".Lr5alp_pl"], __th_162)
    __th_164 = cons([sym("lbl"), ".Lr5alp_dn"], __th_163)
    __th_165 = cons([sym("ldr-x"), 19, 31, 32], __th_164)
    __th_166 = cons([sym("ldr-x"), 20, 31, 40], __th_165)
    __th_167 = cons([sym("ldr-x"), 21, 31, 48], __th_166)
    __th_168 = cons([sym("ldr-x"), 22, 31, 56], __th_167)
    __th_169 = cons([sym("ldr-x"), 23, 31, 64], __th_168)
    __th_170 = cons([sym("ldr-x"), 24, 31, 72], __th_169)
    __th_171 = cons([sym("ldr-x"), 25, 31, 80], __th_170)
    __th_172 = cons([sym("ldr-x"), 26, 31, 88], __th_171)
    __th_173 = cons([sym("ldr-x"), 27, 31, 96], __th_172)
    __th_174 = cons([sym("ldr-x"), 30, 31, 104], __th_173)
    __th_175 = cons([sym("add-i"), 31, 31, 128], __th_174)
    __th_176 = cons([sym("movz"), 0, 1, 0], __th_175)
    return cons([sym("b"), ".Lr5l_exit"], __th_176)

# Emit branchless ARMv8 VP8 bool bit decode returning 0/1 in x2 using 1-cycle `clz w1, w25`. Clobbers x0, x1, x2, x6.
# local
def xa_r5a_vp8_bool_val(pfx, acc):
    lo = (pfx + "_o")
    ld = (pfx + "_d")
    __th_1 = acc
    __th_2 = cons([sym("mul"), 0, 0, 25], __th_1)
    __th_3 = cons([sym("ubfm"), 0, 0, 8, 63], __th_2)
    __th_4 = cons([sym("ubfm"), 1, 24, 56, 63], __th_3)
    __th_5 = cons([sym("cmp-r"), 1, 0], __th_4)
    __th_6 = cons([sym("bcond"), "hi", lo], __th_5)
    __th_7 = cons([sym("add-i"), 25, 0, 1], __th_6)
    __th_8 = cons([sym("movz"), 2, 0, 0], __th_7)
    __th_9 = cons([sym("b"), ld], __th_8)
    __th_10 = cons([sym("lbl"), lo], __th_9)
    __th_11 = cons([sym("sub-r"), 25, 25, 0], __th_10)
    __th_12 = cons([sym("add-i"), 0, 0, 1], __th_11)
    __th_13 = cons([sym("ubfm"), 0, 0, 8, 7], __th_12)
    __th_14 = cons([sym("sub-r"), 24, 24, 0], __th_13)
    __th_15 = cons([sym("movz"), 2, 1, 0], __th_14)
    __th_16 = cons([sym("lbl"), ld], __th_15)
    __th_17 = cons([sym("raw-u32"), 1522537249], __th_16)
    __th_18 = cons([sym("sub-i"), 1, 1, 24], __th_17)
    __th_19 = cons([sym("lslv"), 25, 25, 1], __th_18)
    __th_20 = cons([sym("sub-i"), 25, 25, 1], __th_19)
    __th_21 = cons([sym("lslv"), 24, 24, 1], __th_20)
    return cons([sym("sub-r"), 26, 26, 1], __th_21)

# Emit exact RFC 6386 single-block VP8 token decoder `.Lr5a_vf_dec` (called by branch from Lr5a_vp8_res).
# Inputs: x8=first_k(0/1), x9=ctx*11, x10=probs_base, x20=v8tab, x22=s_lim, x23=src_p, x24=val, x25=rng_m1, x26=bits.
# Stack [sp+120]=cptr, [sp+128]=dq_dc, [sp+136]=dq_ac. Returns eob in x8 via `.Lr5a_vf_bret` (or jumps `.Lr5a_vf_eof`).
# local
def xa_r5a_vp8_dec_blk(acc):
    __th_1 = acc
    __th_2 = cons([sym("lbl"), ".Lr5a_vf_dec"], __th_1)
    __th_3 = xa_r5a_vp8_refill(22, ".Lr5a_vf_eof", ".Lr5a_vd_rff", __th_2)
    __th_4 = cons([sym("add-i"), 7, 20, 1328], __th_3)
    __th_5 = cons([sym("ldr-rb"), 7, 7, 8, 0], __th_4)
    __th_6 = cons([sym("add-r"), 7, 7, 9], __th_5)
    __th_7 = cons([sym("add-r"), 7, 7, 10], __th_6)
    __th_8 = cons([sym("ldr-b"), 0, 7, 0], __th_7)
    __th_9 = xa_r5a_vp8_bit_j0(".Lr5a_vf_bret", ".Lr5a_vd_pzf", __th_8)
    __th_10 = cons([sym("ldr-x"), 1, 31, 120], __th_9)
    __th_11 = cons([sym("str-x"), 31, 1, 0], __th_10)
    __th_12 = cons([sym("str-x"), 31, 1, 8], __th_11)
    __th_13 = cons([sym("str-x"), 31, 1, 16], __th_12)
    __th_14 = cons([sym("str-x"), 31, 1, 24], __th_13)
    __th_15 = cons([sym("b"), ".Lr5a_vd_cbpa"], __th_14)
    __th_16 = cons([sym("lbl"), ".Lr5a_vd_cblp"], __th_15)
    __th_17 = cons([sym("cmp-i"), 8, 16], __th_16)
    __th_18 = cons([sym("bcond"), "hs", ".Lr5a_vf_bret"], __th_17)
    __th_19 = xa_r5a_vp8_refill(22, ".Lr5a_vf_eof", ".Lr5a_vd_rfa", __th_18)
    __th_20 = cons([sym("add-i"), 7, 20, 1328], __th_19)
    __th_21 = cons([sym("ldr-rb"), 7, 7, 8, 0], __th_20)
    __th_22 = cons([sym("add-r"), 7, 7, 9], __th_21)
    __th_23 = cons([sym("add-r"), 7, 7, 10], __th_22)
    __th_24 = cons([sym("ldr-b"), 0, 7, 0], __th_23)
    __th_25 = xa_r5a_vp8_bit_j0(".Lr5a_vf_bret", ".Lr5a_vd_pza", __th_24)
    __th_26 = cons([sym("lbl"), ".Lr5a_vd_cbpa"], __th_25)
    __th_27 = cons([sym("ldr-b"), 0, 7, 1], __th_26)
    __th_28 = xa_r5a_vp8_bit_j0(".Lr5a_vd_cbz", ".Lr5a_vd_pzb", __th_27)
    __th_29 = cons([sym("ldr-b"), 0, 7, 2], __th_28)
    __th_30 = xa_r5a_vp8_bit_j0(".Lr5a_vd_cbone", ".Lr5a_vd_pzc", __th_29)
    __th_31 = cons([sym("movz"), 9, 22, 0], __th_30)
    __th_32 = cons([sym("b"), ".Lr5a_vd_cbgea"], __th_31)
    __th_33 = cons([sym("lbl"), ".Lr5a_vd_cbz"], __th_32)
    __th_34 = cons([sym("add-i"), 8, 8, 1], __th_33)
    __th_35 = cons([sym("cmp-i"), 8, 16], __th_34)
    __th_36 = cons([sym("bcond"), "hs", ".Lr5a_vf_bret"], __th_35)
    __th_37 = xa_r5a_vp8_refill(15, ".Lr5a_vf_eof", ".Lr5a_vd_rfe", __th_36)
    __th_38 = cons([sym("add-i"), 7, 20, 1328], __th_37)
    __th_39 = cons([sym("ldr-rb"), 7, 7, 8, 0], __th_38)
    __th_40 = cons([sym("add-r"), 7, 7, 10], __th_39)
    __th_41 = cons([sym("b"), ".Lr5a_vd_cbpa"], __th_40)
    __th_42 = cons([sym("lbl"), ".Lr5a_vd_cbone"], __th_41)
    __th_43 = cons([sym("movz"), 9, 11, 0], __th_42)
    __th_44 = cons([sym("ldr-x"), 11, 31, 136], __th_43)
    __th_45 = cons([sym("cbnz"), 8, ".Lr5a_vd_rfo"], __th_44)
    __th_46 = cons([sym("ldr-x"), 11, 31, 128], __th_45)
    __th_47 = cons([sym("b"), ".Lr5a_vd_rfo"], __th_46)
    __th_48 = cons([sym("lbl"), ".Lr5a_vd_cbgea"], __th_47)
    __th_49 = xa_r5a_vp8_refill(22, ".Lr5a_vf_eof", ".Lr5a_vd_rfg", __th_48)
    __th_50 = cons([sym("ldr-b"), 0, 7, 3], __th_49)
    __th_51 = xa_r5a_vp8_bit_j0(".Lr5a_vd_cbtfa", ".Lr5a_vd_pda", __th_50)
    __th_52 = cons([sym("b"), ".Lr5a_vd_cbgeb"], __th_51)
    __th_53 = cons([sym("lbl"), ".Lr5a_vd_cbtfa"], __th_52)
    __th_54 = cons([sym("ldr-b"), 0, 7, 4], __th_53)
    __th_55 = xa_r5a_vp8_bit_j0(".Lr5a_vd_cbtw", ".Lr5a_vd_pdb", __th_54)
    __th_56 = cons([sym("ldr-b"), 0, 7, 5], __th_55)
    __th_57 = cons([sym("b"), ".Lr5a_vd_cbtf"], __th_56)
    __th_58 = cons([sym("lbl"), ".Lr5a_vd_cbtw"], __th_57)
    __th_59 = cons([sym("movz"), 11, 2, 0], __th_58)
    __th_60 = cons([sym("b"), ".Lr5a_vd_sign"], __th_59)
    __th_61 = cons([sym("lbl"), ".Lr5a_vd_cbtf"], __th_60)
    __th_62 = xa_r5a_vp8_bit_j0(".Lr5a_vd_cbth", ".Lr5a_vd_pdc", __th_61)
    __th_63 = cons([sym("movz"), 11, 4, 0], __th_62)
    __th_64 = cons([sym("b"), ".Lr5a_vd_sign"], __th_63)
    __th_65 = cons([sym("lbl"), ".Lr5a_vd_cbth"], __th_64)
    __th_66 = cons([sym("movz"), 11, 3, 0], __th_65)
    __th_67 = cons([sym("b"), ".Lr5a_vd_sign"], __th_66)
    __th_68 = cons([sym("lbl"), ".Lr5a_vd_cbgeb"], __th_67)
    __th_69 = xa_r5a_vp8_refill(22, ".Lr5a_vf_eof", ".Lr5a_vd_rfb", __th_68)
    __th_70 = cons([sym("ldr-b"), 0, 7, 6], __th_69)
    __th_71 = xa_r5a_vp8_bit_j0(".Lr5a_vd_cbfx", ".Lr5a_vd_pdd", __th_70)
    __th_72 = cons([sym("b"), ".Lr5a_vd_cbcat"], __th_71)
    __th_73 = cons([sym("lbl"), ".Lr5a_vd_cbfx"], __th_72)
    __th_74 = cons([sym("ldr-b"), 0, 7, 7], __th_73)
    __th_75 = xa_r5a_vp8_bit_j0(".Lr5a_vd_cbfs", ".Lr5a_vd_pde", __th_74)
    __th_76 = cons([sym("b"), ".Lr5a_vd_cbst"], __th_75)
    __th_77 = cons([sym("lbl"), ".Lr5a_vd_cbfs"], __th_76)
    __th_78 = cons([sym("movz"), 0, 159, 0], __th_77)
    __th_79 = xa_r5a_vp8_bit_j0(".Lr5a_vd_cbfv", ".Lr5a_vd_pdf", __th_78)
    __th_80 = cons([sym("movz"), 11, 6, 0], __th_79)
    __th_81 = cons([sym("b"), ".Lr5a_vd_sign"], __th_80)
    __th_82 = cons([sym("lbl"), ".Lr5a_vd_cbfv"], __th_81)
    __th_83 = cons([sym("movz"), 11, 5, 0], __th_82)
    __th_84 = cons([sym("b"), ".Lr5a_vd_sign"], __th_83)
    __th_85 = cons([sym("lbl"), ".Lr5a_vd_cbst"], __th_84)
    __th_86 = xa_r5a_vp8_refill(22, ".Lr5a_vf_eof", ".Lr5a_vd_rfh", __th_85)
    __th_87 = cons([sym("movz"), 0, 165, 0], __th_86)
    __th_88 = xa_r5a_vp8_bool_val(".Lr5a_vd_c2a", __th_87)
    __th_89 = cons([sym("add-r"), 11, 2, 2], __th_88)
    __th_90 = cons([sym("add-i"), 11, 11, 7], __th_89)
    __th_91 = cons([sym("movz"), 0, 145, 0], __th_90)
    __th_92 = xa_r5a_vp8_bool_val(".Lr5a_vd_c2b", __th_91)
    __th_93 = cons([sym("add-r"), 11, 11, 2], __th_92)
    __th_94 = cons([sym("b"), ".Lr5a_vd_sign"], __th_93)
    __th_95 = cons([sym("lbl"), ".Lr5a_vd_cbcat"], __th_94)
    __th_96 = cons([sym("ldr-b"), 0, 7, 8], __th_95)
    __th_97 = xa_r5a_vp8_bool_val(".Lr5a_vd_cca", __th_96)
    __th_98 = cons([sym("mov-rr"), 12, 2], __th_97)
    __th_99 = cons([sym("add-r"), 7, 7, 2], __th_98)
    __th_100 = cons([sym("ldr-b"), 0, 7, 9], __th_99)
    __th_101 = xa_r5a_vp8_bool_val(".Lr5a_vd_ccb", __th_100)
    __th_102 = cons([sym("add-r-lsl"), 12, 2, 12, 1], __th_101)
    __th_103 = cons([sym("cbnz"), 12, ".Lr5a_vd_ctb"], __th_102)
    __th_104 = cons([sym("movz"), 7, 1376, 0], __th_103)
    __th_105 = cons([sym("movz"), 13, 3, 0], __th_104)
    __th_106 = cons([sym("movz"), 14, 11, 0], __th_105)
    __th_107 = cons([sym("b"), ".Lr5a_vd_ctgo"], __th_106)
    __th_108 = cons([sym("lbl"), ".Lr5a_vd_ctb"], __th_107)
    __th_109 = cons([sym("cmp-i"), 12, 1], __th_108)
    __th_110 = cons([sym("bcond"), "ne", ".Lr5a_vd_ctc"], __th_109)
    __th_111 = cons([sym("movz"), 7, 1380, 0], __th_110)
    __th_112 = cons([sym("movz"), 13, 4, 0], __th_111)
    __th_113 = cons([sym("movz"), 14, 19, 0], __th_112)
    __th_114 = cons([sym("b"), ".Lr5a_vd_ctgo"], __th_113)
    __th_115 = cons([sym("lbl"), ".Lr5a_vd_ctc"], __th_114)
    __th_116 = cons([sym("cmp-i"), 12, 2], __th_115)
    __th_117 = cons([sym("bcond"), "ne", ".Lr5a_vd_ctd"], __th_116)
    __th_118 = cons([sym("movz"), 7, 1384, 0], __th_117)
    __th_119 = cons([sym("movz"), 13, 5, 0], __th_118)
    __th_120 = cons([sym("movz"), 14, 35, 0], __th_119)
    __th_121 = cons([sym("b"), ".Lr5a_vd_ctgo"], __th_120)
    __th_122 = cons([sym("lbl"), ".Lr5a_vd_ctd"], __th_121)
    __th_123 = cons([sym("movz"), 7, 1392, 0], __th_122)
    __th_124 = cons([sym("movz"), 13, 11, 0], __th_123)
    __th_125 = cons([sym("movz"), 14, 67, 0], __th_124)
    __th_126 = cons([sym("lbl"), ".Lr5a_vd_ctgo"], __th_125)
    __th_127 = cons([sym("add-r"), 7, 7, 20], __th_126)
    __th_128 = cons([sym("movz"), 11, 0, 0], __th_127)
    __th_129 = cons([sym("lbl"), ".Lr5a_vd_ctlp"], __th_128)
    __th_130 = cons([sym("cbz"), 13, ".Lr5a_vd_ctdn"], __th_129)
    __th_131 = cons([sym("sub-i"), 13, 13, 1], __th_130)
    __th_132 = xa_r5a_vp8_refill(22, ".Lr5a_vf_eof", ".Lr5a_vd_rfc", __th_131)
    __th_133 = cons([sym("ldr-b"), 0, 7, 0], __th_132)
    __th_134 = cons([sym("add-i"), 7, 7, 1], __th_133)
    __th_135 = xa_r5a_vp8_bool_val(".Lr5a_vd_ctb1", __th_134)
    __th_136 = cons([sym("add-r-lsl"), 11, 2, 11, 1], __th_135)
    __th_137 = cons([sym("b"), ".Lr5a_vd_ctlp"], __th_136)
    __th_138 = cons([sym("lbl"), ".Lr5a_vd_ctdn"], __th_137)
    __th_139 = cons([sym("add-r"), 11, 11, 14], __th_138)
    __th_140 = cons([sym("lbl"), ".Lr5a_vd_sign"], __th_139)
    __th_141 = xa_r5a_vp8_refill(22, ".Lr5a_vf_eof", ".Lr5a_vd_rfd", __th_140)
    __th_142 = cons([sym("ldr-x"), 0, 31, 136], __th_141)
    __th_143 = cons([sym("cbnz"), 8, ".Lr5a_vd_dq"], __th_142)
    __th_144 = cons([sym("ldr-x"), 0, 31, 128], __th_143)
    __th_145 = cons([sym("lbl"), ".Lr5a_vd_dq"], __th_144)
    __th_146 = cons([sym("mul"), 11, 11, 0], __th_145)
    __th_147 = cons([sym("lbl"), ".Lr5a_vd_rfo"], __th_146)
    __th_148 = cons([sym("ubfm"), 6, 25, 1, 63], __th_147)
    __th_149 = cons([sym("sub-r"), 0, 25, 6], __th_148)
    __th_150 = cons([sym("sub-i"), 0, 0, 1], __th_149)
    __th_151 = cons([sym("add-i"), 1, 6, 1], __th_150)
    __th_152 = cons([sym("ubfm"), 1, 1, 8, 7], __th_151)
    __th_153 = cons([sym("cmp-r"), 24, 1], __th_152)
    __th_154 = cons([sym("bcond"), "lo", ".Lr5a_vd_sp"], __th_153)
    __th_155 = cons([sym("sub-r"), 24, 24, 1], __th_154)
    __th_156 = cons([sym("mov-rr"), 25, 0], __th_155)
    __th_157 = cons([sym("sub-r"), 11, 31, 11], __th_156)
    __th_158 = cons([sym("b"), ".Lr5a_vd_sn"], __th_157)
    __th_159 = cons([sym("lbl"), ".Lr5a_vd_sp"], __th_158)
    __th_160 = cons([sym("mov-rr"), 25, 6], __th_159)
    __th_161 = cons([sym("lbl"), ".Lr5a_vd_sn"], __th_160)
    __th_162 = cons([sym("add-r"), 25, 25, 25], __th_161)
    __th_163 = cons([sym("add-i"), 25, 25, 1], __th_162)
    __th_164 = cons([sym("add-r"), 24, 24, 24], __th_163)
    __th_165 = cons([sym("sub-i"), 26, 26, 1], __th_164)
    __th_166 = cons([sym("add-i"), 6, 20, 1312], __th_165)
    __th_167 = cons([sym("ldr-rb"), 6, 6, 8, 0], __th_166)
    __th_168 = cons([sym("ldr-x"), 2, 31, 120], __th_167)
    __th_169 = cons([sym("add-r-lsl"), 2, 2, 6, 1], __th_168)
    __th_170 = cons([sym("str-h"), 11, 2, 0], __th_169)
    __th_171 = cons([sym("add-i"), 8, 8, 1], __th_170)
    return cons([sym("b"), ".Lr5a_vd_cblp"], __th_171)

# Emit exact RFC 6386 4x4 VP8 IDCT add `.Lr5a_vi_sub(x0=cptr, x1=dst, x2=stride, x3=eob)`.
# Frameless DC-only fast path (eob <= 1) + exact overflow-free 32-bit RFC 6386 mul1/mul2 full 4x4 IDCT!
# local
def xa_r5a_vp8_idct_one(acc):
    __th_1 = acc
    __th_2 = cons([sym("lbl"), ".Lr5a_vi_sub"], __th_1)
    __th_3 = cons([sym("ldr-h"), 4, 0, 0], __th_2)
    __th_4 = cons([sym("sbfm"), 4, 4, 0, 15], __th_3)
    __th_5 = cons([sym("cmp-i"), 3, 1], __th_4)
    __th_6 = cons([sym("bcond"), "gt", ".Lr5a_vi_full"], __th_5)
    __th_7 = cons([sym("add-i"), 4, 4, 4], __th_6)
    __th_8 = cons([sym("sbfm"), 4, 4, 3, 63], __th_7)
    __th_9 = cons([sym("cbz"), 4, ".Lr5a_vi_zret"], __th_8)
    __th_10 = cons([sym("movz"), 5, 4, 0], __th_9)
    __th_11 = cons([sym("lbl"), ".Lr5a_vi_dcr"], __th_10)
    __th_12 = cons([sym("movz"), 6, 0, 0], __th_11)
    __th_13 = cons([sym("lbl"), ".Lr5a_vi_dcc"], __th_12)
    __th_14 = cons([sym("ldr-rb"), 7, 1, 6, 0], __th_13)
    __th_15 = cons([sym("add-r"), 7, 7, 4], __th_14)
    __th_16 = cons([sym("cmp-i"), 7, 0], __th_15)
    __th_17 = cons([sym("bcond"), "ge", ".Lr5a_vi_d0"], __th_16)
    __th_18 = cons([sym("movz"), 7, 0, 0], __th_17)
    __th_19 = cons([sym("lbl"), ".Lr5a_vi_d0"], __th_18)
    __th_20 = cons([sym("cmp-i"), 7, 255], __th_19)
    __th_21 = cons([sym("bcond"), "le", ".Lr5a_vi_d1"], __th_20)
    __th_22 = cons([sym("movz"), 7, 255, 0], __th_21)
    __th_23 = cons([sym("lbl"), ".Lr5a_vi_d1"], __th_22)
    __th_24 = cons([sym("str-rb"), 7, 1, 6, 0], __th_23)
    __th_25 = cons([sym("add-i"), 6, 6, 1], __th_24)
    __th_26 = cons([sym("cmp-i"), 6, 4], __th_25)
    __th_27 = cons([sym("bcond"), "lo", ".Lr5a_vi_dcc"], __th_26)
    __th_28 = cons([sym("add-r"), 1, 1, 2], __th_27)
    __th_29 = cons([sym("sub-i"), 5, 5, 1], __th_28)
    __th_30 = cons([sym("cbnz"), 5, ".Lr5a_vi_dcr"], __th_29)
    __th_31 = cons([sym("lbl"), ".Lr5a_vi_zret"], __th_30)
    __th_32 = cons([sym("ret")], __th_31)
    __th_33 = cons([sym("lbl"), ".Lr5a_vi_full"], __th_32)
    __th_34 = cons([sym("sub-i"), 31, 31, 64], __th_33)
    __th_35 = cons([sym("movz"), 14, 20091, 0], __th_34)
    __th_36 = cons([sym("movz"), 15, 35468, 0], __th_35)
    __th_37 = cons([sym("movz"), 5, 0, 0], __th_36)
    __th_38 = cons([sym("lbl"), ".Lr5a_vi_v"], __th_37)
    __th_39 = cons([sym("add-r-lsl"), 6, 0, 5, 1], __th_38)
    __th_40 = cons([sym("ldr-h"), 7, 6, 0], __th_39)
    __th_41 = cons([sym("sbfm"), 7, 7, 0, 15], __th_40)
    __th_42 = cons([sym("ldr-h"), 8, 6, 8], __th_41)
    __th_43 = cons([sym("sbfm"), 8, 8, 0, 15], __th_42)
    __th_44 = cons([sym("ldr-h"), 9, 6, 16], __th_43)
    __th_45 = cons([sym("sbfm"), 9, 9, 0, 15], __th_44)
    __th_46 = cons([sym("ldr-h"), 10, 6, 24], __th_45)
    __th_47 = cons([sym("sbfm"), 10, 10, 0, 15], __th_46)
    __th_48 = cons([sym("add-r"), 11, 7, 9], __th_47)
    __th_49 = cons([sym("sub-r"), 12, 7, 9], __th_48)
    __th_50 = cons([sym("mul"), 13, 8, 15], __th_49)
    __th_51 = cons([sym("sbfm"), 13, 13, 16, 63], __th_50)
    __th_52 = cons([sym("mul"), 4, 10, 14], __th_51)
    __th_53 = cons([sym("sbfm"), 4, 4, 16, 63], __th_52)
    __th_54 = cons([sym("add-r"), 4, 4, 10], __th_53)
    __th_55 = cons([sym("sub-r"), 13, 13, 4], __th_54)
    __th_56 = cons([sym("mul"), 7, 8, 14], __th_55)
    __th_57 = cons([sym("sbfm"), 7, 7, 16, 63], __th_56)
    __th_58 = cons([sym("add-r"), 7, 7, 8], __th_57)
    __th_59 = cons([sym("mul"), 4, 10, 15], __th_58)
    __th_60 = cons([sym("sbfm"), 4, 4, 16, 63], __th_59)
    __th_61 = cons([sym("add-r"), 7, 7, 4], __th_60)
    __th_62 = cons([sym("add-i"), 6, 31, 0], __th_61)
    __th_63 = cons([sym("add-r-lsl"), 6, 6, 5, 2], __th_62)
    __th_64 = cons([sym("add-r"), 4, 11, 7], __th_63)
    __th_65 = cons([sym("str-w"), 4, 6, 0], __th_64)
    __th_66 = cons([sym("add-r"), 4, 12, 13], __th_65)
    __th_67 = cons([sym("str-w"), 4, 6, 16], __th_66)
    __th_68 = cons([sym("sub-r"), 4, 12, 13], __th_67)
    __th_69 = cons([sym("str-w"), 4, 6, 32], __th_68)
    __th_70 = cons([sym("sub-r"), 4, 11, 7], __th_69)
    __th_71 = cons([sym("str-w"), 4, 6, 48], __th_70)
    __th_72 = cons([sym("add-i"), 5, 5, 1], __th_71)
    __th_73 = cons([sym("cmp-i"), 5, 4], __th_72)
    __th_74 = cons([sym("bcond"), "lo", ".Lr5a_vi_v"], __th_73)
    __th_75 = cons([sym("movz"), 5, 0, 0], __th_74)
    __th_76 = cons([sym("lbl"), ".Lr5a_vi_h"], __th_75)
    __th_77 = cons([sym("add-i"), 6, 31, 0], __th_76)
    __th_78 = cons([sym("add-r-lsl"), 6, 6, 5, 4], __th_77)
    __th_79 = cons([sym("ldr-w"), 7, 6, 0], __th_78)
    __th_80 = cons([sym("sbfm"), 7, 7, 0, 31], __th_79)
    __th_81 = cons([sym("add-i"), 7, 7, 4], __th_80)
    __th_82 = cons([sym("ldr-w"), 8, 6, 4], __th_81)
    __th_83 = cons([sym("sbfm"), 8, 8, 0, 31], __th_82)
    __th_84 = cons([sym("ldr-w"), 9, 6, 8], __th_83)
    __th_85 = cons([sym("sbfm"), 9, 9, 0, 31], __th_84)
    __th_86 = cons([sym("ldr-w"), 10, 6, 12], __th_85)
    __th_87 = cons([sym("sbfm"), 10, 10, 0, 31], __th_86)
    __th_88 = cons([sym("add-r"), 11, 7, 9], __th_87)
    __th_89 = cons([sym("sub-r"), 12, 7, 9], __th_88)
    __th_90 = cons([sym("mul"), 13, 8, 15], __th_89)
    __th_91 = cons([sym("sbfm"), 13, 13, 16, 63], __th_90)
    __th_92 = cons([sym("mul"), 4, 10, 14], __th_91)
    __th_93 = cons([sym("sbfm"), 4, 4, 16, 63], __th_92)
    __th_94 = cons([sym("add-r"), 4, 4, 10], __th_93)
    __th_95 = cons([sym("sub-r"), 13, 13, 4], __th_94)
    __th_96 = cons([sym("mul"), 7, 8, 14], __th_95)
    __th_97 = cons([sym("sbfm"), 7, 7, 16, 63], __th_96)
    __th_98 = cons([sym("add-r"), 7, 7, 8], __th_97)
    __th_99 = cons([sym("mul"), 4, 10, 15], __th_98)
    __th_100 = cons([sym("sbfm"), 4, 4, 16, 63], __th_99)
    __th_101 = cons([sym("add-r"), 7, 7, 4], __th_100)
    __th_102 = cons([sym("add-r"), 8, 11, 7], __th_101)
    __th_103 = cons([sym("sbfm"), 8, 8, 3, 63], __th_102)
    __th_104 = cons([sym("add-r"), 9, 12, 13], __th_103)
    __th_105 = cons([sym("sbfm"), 9, 9, 3, 63], __th_104)
    __th_106 = cons([sym("sub-r"), 10, 12, 13], __th_105)
    __th_107 = cons([sym("sbfm"), 10, 10, 3, 63], __th_106)
    __th_108 = cons([sym("sub-r"), 11, 11, 7], __th_107)
    __th_109 = cons([sym("sbfm"), 11, 11, 3, 63], __th_108)
    __th_110 = cons([sym("ldr-b"), 4, 1, 0], __th_109)
    __th_111 = cons([sym("add-r"), 4, 4, 8], __th_110)
    __th_112 = cons([sym("cmp-i"), 4, 0], __th_111)
    __th_113 = cons([sym("bcond"), "ge", ".Lr5a_vh0a"], __th_112)
    __th_114 = cons([sym("movz"), 4, 0, 0], __th_113)
    __th_115 = cons([sym("lbl"), ".Lr5a_vh0a"], __th_114)
    __th_116 = cons([sym("cmp-i"), 4, 255], __th_115)
    __th_117 = cons([sym("bcond"), "le", ".Lr5a_vh0b"], __th_116)
    __th_118 = cons([sym("movz"), 4, 255, 0], __th_117)
    __th_119 = cons([sym("lbl"), ".Lr5a_vh0b"], __th_118)
    __th_120 = cons([sym("str-b"), 4, 1, 0], __th_119)
    __th_121 = cons([sym("ldr-b"), 4, 1, 1], __th_120)
    __th_122 = cons([sym("add-r"), 4, 4, 9], __th_121)
    __th_123 = cons([sym("cmp-i"), 4, 0], __th_122)
    __th_124 = cons([sym("bcond"), "ge", ".Lr5a_vh1a"], __th_123)
    __th_125 = cons([sym("movz"), 4, 0, 0], __th_124)
    __th_126 = cons([sym("lbl"), ".Lr5a_vh1a"], __th_125)
    __th_127 = cons([sym("cmp-i"), 4, 255], __th_126)
    __th_128 = cons([sym("bcond"), "le", ".Lr5a_vh1b"], __th_127)
    __th_129 = cons([sym("movz"), 4, 255, 0], __th_128)
    __th_130 = cons([sym("lbl"), ".Lr5a_vh1b"], __th_129)
    __th_131 = cons([sym("str-b"), 4, 1, 1], __th_130)
    __th_132 = cons([sym("ldr-b"), 4, 1, 2], __th_131)
    __th_133 = cons([sym("add-r"), 4, 4, 10], __th_132)
    __th_134 = cons([sym("cmp-i"), 4, 0], __th_133)
    __th_135 = cons([sym("bcond"), "ge", ".Lr5a_vh2a"], __th_134)
    __th_136 = cons([sym("movz"), 4, 0, 0], __th_135)
    __th_137 = cons([sym("lbl"), ".Lr5a_vh2a"], __th_136)
    __th_138 = cons([sym("cmp-i"), 4, 255], __th_137)
    __th_139 = cons([sym("bcond"), "le", ".Lr5a_vh2b"], __th_138)
    __th_140 = cons([sym("movz"), 4, 255, 0], __th_139)
    __th_141 = cons([sym("lbl"), ".Lr5a_vh2b"], __th_140)
    __th_142 = cons([sym("str-b"), 4, 1, 2], __th_141)
    __th_143 = cons([sym("ldr-b"), 4, 1, 3], __th_142)
    __th_144 = cons([sym("add-r"), 4, 4, 11], __th_143)
    __th_145 = cons([sym("cmp-i"), 4, 0], __th_144)
    __th_146 = cons([sym("bcond"), "ge", ".Lr5a_vh3a"], __th_145)
    __th_147 = cons([sym("movz"), 4, 0, 0], __th_146)
    __th_148 = cons([sym("lbl"), ".Lr5a_vh3a"], __th_147)
    __th_149 = cons([sym("cmp-i"), 4, 255], __th_148)
    __th_150 = cons([sym("bcond"), "le", ".Lr5a_vh3b"], __th_149)
    __th_151 = cons([sym("movz"), 4, 255, 0], __th_150)
    __th_152 = cons([sym("lbl"), ".Lr5a_vh3b"], __th_151)
    __th_153 = cons([sym("str-b"), 4, 1, 3], __th_152)
    __th_154 = cons([sym("add-r"), 1, 1, 2], __th_153)
    __th_155 = cons([sym("add-i"), 5, 5, 1], __th_154)
    __th_156 = cons([sym("cmp-i"), 5, 4], __th_155)
    __th_157 = cons([sym("bcond"), "lo", ".Lr5a_vi_h"], __th_156)
    __th_158 = cons([sym("add-i"), 31, 31, 64], __th_157)
    return cons([sym("ret")], __th_158)

# Emit exact RFC 6386 16x16 & 8x8 VP8 intra predictor `.Lr5a_psq(x0=mode, x1=dst, x2=stride, x3=sz, x4=has_top, x5=has_left)`.
# local
def xa_r5a_vp8_pred_sq(acc):
    __th_1 = acc
    __th_2 = cons([sym("lbl"), ".Lr5a_psq"], __th_1)
    __th_3 = cons([sym("cbnz"), 0, ".Lr5a_ps_nv"], __th_2)
    __th_4 = cons([sym("orr-r"), 6, 4, 5], __th_3)
    __th_5 = cons([sym("cbnz"), 6, ".Lr5a_ps_dcs"], __th_4)
    __th_6 = cons([sym("movz"), 0, 128, 0], __th_5)
    __th_7 = cons([sym("b"), ".Lr5a_ps_fill"], __th_6)
    __th_8 = cons([sym("lbl"), ".Lr5a_ps_dcs"], __th_7)
    __th_9 = cons([sym("movz"), 0, 0, 0], __th_8)
    __th_10 = cons([sym("cbz"), 4, ".Lr5a_ps_dcl"], __th_9)
    __th_11 = cons([sym("sub-r"), 6, 1, 2], __th_10)
    __th_12 = cons([sym("movz"), 7, 0, 0], __th_11)
    __th_13 = cons([sym("lbl"), ".Lr5a_ps_dct"], __th_12)
    __th_14 = cons([sym("ldr-rb"), 8, 6, 7, 0], __th_13)
    __th_15 = cons([sym("add-r"), 0, 0, 8], __th_14)
    __th_16 = cons([sym("add-i"), 7, 7, 1], __th_15)
    __th_17 = cons([sym("cmp-r"), 7, 3], __th_16)
    __th_18 = cons([sym("bcond"), "lo", ".Lr5a_ps_dct"], __th_17)
    __th_19 = cons([sym("lbl"), ".Lr5a_ps_dcl"], __th_18)
    __th_20 = cons([sym("cbz"), 5, ".Lr5a_ps_dcd"], __th_19)
    __th_21 = cons([sym("sub-i"), 6, 1, 1], __th_20)
    __th_22 = cons([sym("movz"), 7, 0, 0], __th_21)
    __th_23 = cons([sym("lbl"), ".Lr5a_ps_dclp"], __th_22)
    __th_24 = cons([sym("ldr-b"), 8, 6, 0], __th_23)
    __th_25 = cons([sym("add-r"), 0, 0, 8], __th_24)
    __th_26 = cons([sym("add-r"), 6, 6, 2], __th_25)
    __th_27 = cons([sym("add-i"), 7, 7, 1], __th_26)
    __th_28 = cons([sym("cmp-r"), 7, 3], __th_27)
    __th_29 = cons([sym("bcond"), "lo", ".Lr5a_ps_dclp"], __th_28)
    __th_30 = cons([sym("lbl"), ".Lr5a_ps_dcd"], __th_29)
    __th_31 = cons([sym("and-r"), 6, 4, 5], __th_30)
    __th_32 = cons([sym("cbz"), 6, ".Lr5a_ps_dco"], __th_31)
    __th_33 = cons([sym("add-r"), 0, 0, 3], __th_32)
    __th_34 = cons([sym("movz"), 6, 4, 0], __th_33)
    __th_35 = cons([sym("cmp-i"), 3, 16], __th_34)
    __th_36 = cons([sym("bcond"), "ne", ".Lr5a_ps_sh"], __th_35)
    __th_37 = cons([sym("movz"), 6, 5, 0], __th_36)
    __th_38 = cons([sym("b"), ".Lr5a_ps_sh"], __th_37)
    __th_39 = cons([sym("lbl"), ".Lr5a_ps_dco"], __th_38)
    __th_40 = cons([sym("ubfm"), 7, 3, 1, 63], __th_39)
    __th_41 = cons([sym("add-r"), 0, 0, 7], __th_40)
    __th_42 = cons([sym("movz"), 6, 3, 0], __th_41)
    __th_43 = cons([sym("cmp-i"), 3, 16], __th_42)
    __th_44 = cons([sym("bcond"), "ne", ".Lr5a_ps_sh"], __th_43)
    __th_45 = cons([sym("movz"), 6, 4, 0], __th_44)
    __th_46 = cons([sym("lbl"), ".Lr5a_ps_sh"], __th_45)
    __th_47 = cons([sym("lsrv"), 0, 0, 6], __th_46)
    __th_48 = cons([sym("lbl"), ".Lr5a_ps_fill"], __th_47)
    __th_49 = cons([sym("ubfm"), 0, 0, 0, 7], __th_48)
    __th_50 = cons([sym("orr-r-lsl"), 0, 0, 0, 8], __th_49)
    __th_51 = cons([sym("orr-r-lsl"), 0, 0, 0, 16], __th_50)
    __th_52 = cons([sym("orr-r-lsl"), 0, 0, 0, 32], __th_51)
    __th_53 = cons([sym("mov-rr"), 6, 1], __th_52)
    __th_54 = cons([sym("mov-rr"), 7, 3], __th_53)
    __th_55 = cons([sym("cmp-i"), 3, 16], __th_54)
    __th_56 = cons([sym("bcond"), "ne", ".Lr5a_ps_f8"], __th_55)
    __th_57 = cons([sym("lbl"), ".Lr5a_ps_f16"], __th_56)
    __th_58 = cons([sym("str-x"), 0, 6, 0], __th_57)
    __th_59 = cons([sym("str-x"), 0, 6, 8], __th_58)
    __th_60 = cons([sym("add-r"), 6, 6, 2], __th_59)
    __th_61 = cons([sym("sub-i"), 7, 7, 1], __th_60)
    __th_62 = cons([sym("cbnz"), 7, ".Lr5a_ps_f16"], __th_61)
    __th_63 = cons([sym("ret")], __th_62)
    __th_64 = cons([sym("lbl"), ".Lr5a_ps_f8"], __th_63)
    __th_65 = cons([sym("str-x"), 0, 6, 0], __th_64)
    __th_66 = cons([sym("add-r"), 6, 6, 2], __th_65)
    __th_67 = cons([sym("sub-i"), 7, 7, 1], __th_66)
    __th_68 = cons([sym("cbnz"), 7, ".Lr5a_ps_f8"], __th_67)
    __th_69 = cons([sym("ret")], __th_68)
    __th_70 = cons([sym("lbl"), ".Lr5a_ps_nv"], __th_69)
    __th_71 = cons([sym("cmp-i"), 0, 2], __th_70)
    __th_72 = cons([sym("bcond"), "ne", ".Lr5a_ps_nh"], __th_71)
    __th_73 = cons([sym("cbnz"), 4, ".Lr5a_ps_vt"], __th_72)
    __th_74 = cons([sym("movz"), 0, 127, 0], __th_73)
    __th_75 = cons([sym("b"), ".Lr5a_ps_fill"], __th_74)
    __th_76 = cons([sym("lbl"), ".Lr5a_ps_vt"], __th_75)
    __th_77 = cons([sym("sub-r"), 8, 1, 2], __th_76)
    __th_78 = cons([sym("mov-rr"), 6, 1], __th_77)
    __th_79 = cons([sym("mov-rr"), 7, 3], __th_78)
    __th_80 = cons([sym("cmp-i"), 3, 16], __th_79)
    __th_81 = cons([sym("bcond"), "ne", ".Lr5a_ps_v8"], __th_80)
    __th_82 = cons([sym("ldr-q"), 0, 8, 0], __th_81)
    __th_83 = cons([sym("lbl"), ".Lr5a_ps_v16"], __th_82)
    __th_84 = cons([sym("str-q"), 0, 6, 0], __th_83)
    __th_85 = cons([sym("add-r"), 6, 6, 2], __th_84)
    __th_86 = cons([sym("sub-i"), 7, 7, 1], __th_85)
    __th_87 = cons([sym("cbnz"), 7, ".Lr5a_ps_v16"], __th_86)
    __th_88 = cons([sym("ret")], __th_87)
    __th_89 = cons([sym("lbl"), ".Lr5a_ps_v8"], __th_88)
    __th_90 = cons([sym("ldr-x"), 0, 8, 0], __th_89)
    __th_91 = cons([sym("lbl"), ".Lr5a_ps_v8l"], __th_90)
    __th_92 = cons([sym("str-x"), 0, 6, 0], __th_91)
    __th_93 = cons([sym("add-r"), 6, 6, 2], __th_92)
    __th_94 = cons([sym("sub-i"), 7, 7, 1], __th_93)
    __th_95 = cons([sym("cbnz"), 7, ".Lr5a_ps_v8l"], __th_94)
    __th_96 = cons([sym("ret")], __th_95)
    __th_97 = cons([sym("lbl"), ".Lr5a_ps_nh"], __th_96)
    __th_98 = cons([sym("cmp-i"), 0, 3], __th_97)
    __th_99 = cons([sym("bcond"), "ne", ".Lr5a_ps_tm"], __th_98)
    __th_100 = cons([sym("cbnz"), 5, ".Lr5a_ps_hl"], __th_99)
    __th_101 = cons([sym("movz"), 0, 129, 0], __th_100)
    __th_102 = cons([sym("b"), ".Lr5a_ps_fill"], __th_101)
    __th_103 = cons([sym("lbl"), ".Lr5a_ps_hl"], __th_102)
    __th_104 = cons([sym("mov-rr"), 6, 1], __th_103)
    __th_105 = cons([sym("mov-rr"), 7, 3], __th_104)
    __th_106 = cons([sym("lbl"), ".Lr5a_ps_hlp"], __th_105)
    __th_107 = cons([sym("sub-i"), 8, 6, 1], __th_106)
    __th_108 = cons([sym("ldr-b"), 0, 8, 0], __th_107)
    __th_109 = cons([sym("orr-r-lsl"), 0, 0, 0, 8], __th_108)
    __th_110 = cons([sym("orr-r-lsl"), 0, 0, 0, 16], __th_109)
    __th_111 = cons([sym("orr-r-lsl"), 0, 0, 0, 32], __th_110)
    __th_112 = cons([sym("str-x"), 0, 6, 0], __th_111)
    __th_113 = cons([sym("cmp-i"), 3, 16], __th_112)
    __th_114 = cons([sym("bcond"), "ne", ".Lr5a_ps_hn"], __th_113)
    __th_115 = cons([sym("str-x"), 0, 6, 8], __th_114)
    __th_116 = cons([sym("lbl"), ".Lr5a_ps_hn"], __th_115)
    __th_117 = cons([sym("add-r"), 6, 6, 2], __th_116)
    __th_118 = cons([sym("sub-i"), 7, 7, 1], __th_117)
    __th_119 = cons([sym("cbnz"), 7, ".Lr5a_ps_hlp"], __th_118)
    __th_120 = cons([sym("ret")], __th_119)
    __th_121 = cons([sym("lbl"), ".Lr5a_ps_tm"], __th_120)
    __th_122 = cons([sym("movz"), 9, 127, 0], __th_121)
    __th_123 = cons([sym("cbz"), 4, ".Lr5a_ps_tlok"], __th_122)
    __th_124 = cons([sym("movz"), 9, 129, 0], __th_123)
    __th_125 = cons([sym("cbz"), 5, ".Lr5a_ps_tlok"], __th_124)
    __th_126 = cons([sym("sub-r"), 8, 1, 2], __th_125)
    __th_127 = cons([sym("sub-i"), 8, 8, 1], __th_126)
    __th_128 = cons([sym("ldr-b"), 9, 8, 0], __th_127)
    __th_129 = cons([sym("lbl"), ".Lr5a_ps_tlok"], __th_128)
    __th_130 = cons([sym("sub-r"), 10, 1, 2], __th_129)
    __th_131 = cons([sym("mov-rr"), 6, 1], __th_130)
    __th_132 = cons([sym("movz"), 7, 0, 0], __th_131)
    __th_133 = cons([sym("lbl"), ".Lr5a_ps_tmr"], __th_132)
    __th_134 = cons([sym("movz"), 11, 129, 0], __th_133)
    __th_135 = cons([sym("cbz"), 5, ".Lr5a_ps_tml"], __th_134)
    __th_136 = cons([sym("sub-i"), 8, 6, 1], __th_135)
    __th_137 = cons([sym("ldr-b"), 11, 8, 0], __th_136)
    __th_138 = cons([sym("lbl"), ".Lr5a_ps_tml"], __th_137)
    __th_139 = cons([sym("sub-r"), 11, 11, 9], __th_138)
    __th_140 = cons([sym("movz"), 12, 0, 0], __th_139)
    __th_141 = cons([sym("lbl"), ".Lr5a_ps_tmc"], __th_140)
    __th_142 = cons([sym("movz"), 13, 127, 0], __th_141)
    __th_143 = cons([sym("cbz"), 4, ".Lr5a_ps_tmt"], __th_142)
    __th_144 = cons([sym("ldr-rb"), 13, 10, 12, 0], __th_143)
    __th_145 = cons([sym("lbl"), ".Lr5a_ps_tmt"], __th_144)
    __th_146 = cons([sym("add-r"), 13, 13, 11], __th_145)
    __th_147 = cons([sym("cmp-i"), 13, 0], __th_146)
    __th_148 = cons([sym("bcond"), "ge", ".Lr5a_ps_tc0"], __th_147)
    __th_149 = cons([sym("movz"), 13, 0, 0], __th_148)
    __th_150 = cons([sym("lbl"), ".Lr5a_ps_tc0"], __th_149)
    __th_151 = cons([sym("cmp-i"), 13, 255], __th_150)
    __th_152 = cons([sym("bcond"), "le", ".Lr5a_ps_tc1"], __th_151)
    __th_153 = cons([sym("movz"), 13, 255, 0], __th_152)
    __th_154 = cons([sym("lbl"), ".Lr5a_ps_tc1"], __th_153)
    __th_155 = cons([sym("str-rb"), 13, 6, 12, 0], __th_154)
    __th_156 = cons([sym("add-i"), 12, 12, 1], __th_155)
    __th_157 = cons([sym("cmp-r"), 12, 3], __th_156)
    __th_158 = cons([sym("bcond"), "lo", ".Lr5a_ps_tmc"], __th_157)
    __th_159 = cons([sym("add-r"), 6, 6, 2], __th_158)
    __th_160 = cons([sym("add-i"), 7, 7, 1], __th_159)
    __th_161 = cons([sym("cmp-r"), 7, 3], __th_160)
    __th_162 = cons([sym("bcond"), "lo", ".Lr5a_ps_tmr"], __th_161)
    return cons([sym("ret")], __th_162)

# Helper emitting 1-row 4-byte store of `(r0 | r1<<8 | r2<<16 | r3<<24)` to [x1 + row*x2] for AArch64 4x4 VP8 pred.
# local
def xa_r5a_p4_strow(r0, r1, r2, r3, row, acc):
    a1 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            cons([sym("orr-r-lsl"), 15, 15, r3, 24], __th_3)
                    )(cons([sym("orr-r-lsl"), 15, 15, r2, 16], __th_2))
            )(cons([sym("orr-r-lsl"), 15, r0, r1, 8], __th_1))
    )(acc)
    if al_num_eq(row, 0):
        return cons([sym("str-w"), 15, 1, 0], a1)
    else:
        return cons([sym("str-w"), 15, 1, 0], cons([sym("add-r"), 1, 1, 2], a1))

# Helper computing avg2(b[i], b[j]) -> rd from 13-byte border at [sp+0..12] (clobbers x14, x15).
# local
def xa_r5a_p4_a2(rd, i, j, acc):
    __th_1 = acc
    __th_2 = cons([sym("ldr-b"), rd, 31, i], __th_1)
    __th_3 = cons([sym("ldr-b"), 14, 31, j], __th_2)
    __th_4 = cons([sym("add-r"), rd, rd, 14], __th_3)
    __th_5 = cons([sym("add-i"), rd, rd, 1], __th_4)
    return cons([sym("ubfm"), rd, rd, 1, 63], __th_5)

# Helper computing avg3(b[i], b[j], b[k]) -> rd from 13-byte border at [sp+0..12] (clobbers x14, x15).
# local
def xa_r5a_p4_a3(rd, i, j, k, acc):
    __th_1 = acc
    __th_2 = cons([sym("ldr-b"), rd, 31, i], __th_1)
    __th_3 = cons([sym("ldr-b"), 14, 31, j], __th_2)
    __th_4 = cons([sym("ldr-b"), 15, 31, k], __th_3)
    __th_5 = cons([sym("add-r-lsl"), rd, rd, 14, 1], __th_4)
    __th_6 = cons([sym("add-r"), rd, rd, 15], __th_5)
    __th_7 = cons([sym("add-i"), rd, rd, 2], __th_6)
    return cons([sym("ubfm"), rd, rd, 2, 63], __th_7)

# Emit exact RFC 6386 4x4 VP8 intra predictor `.Lr5a_p4(x0=mode, x1=dst, x2=stride, x3=flags)` part A: border + modes 0..4!
# local
def xa_r5a_vp8_pred4x4_a(acc):
    __th_1 = acc
    __th_2 = cons([sym("lbl"), ".Lr5a_p4"], __th_1)
    __th_3 = cons([sym("sub-i"), 31, 31, 32], __th_2)
    __th_4 = cons([sym("ubfm"), 4, 3, 1, 1], __th_3)
    __th_5 = cons([sym("cbnz"), 4, ".Lr5a_p4_hl"], __th_4)
    __th_6 = cons([sym("movz"), 4, 33153, 0], __th_5)
    __th_7 = cons([sym("orr-r-lsl"), 4, 4, 4, 16], __th_6)
    __th_8 = cons([sym("str-w"), 4, 31, 0], __th_7)
    __th_9 = cons([sym("b"), ".Lr5a_p4_td"], __th_8)
    __th_10 = cons([sym("lbl"), ".Lr5a_p4_hl"], __th_9)
    __th_11 = cons([sym("sub-i"), 5, 1, 1], __th_10)
    __th_12 = cons([sym("ldr-b"), 6, 5, 0], __th_11)
    __th_13 = cons([sym("str-b"), 6, 31, 3], __th_12)
    __th_14 = cons([sym("add-r"), 5, 5, 2], __th_13)
    __th_15 = cons([sym("ldr-b"), 6, 5, 0], __th_14)
    __th_16 = cons([sym("str-b"), 6, 31, 2], __th_15)
    __th_17 = cons([sym("add-r"), 5, 5, 2], __th_16)
    __th_18 = cons([sym("ldr-b"), 6, 5, 0], __th_17)
    __th_19 = cons([sym("str-b"), 6, 31, 1], __th_18)
    __th_20 = cons([sym("add-r"), 5, 5, 2], __th_19)
    __th_21 = cons([sym("ldr-b"), 6, 5, 0], __th_20)
    __th_22 = cons([sym("str-b"), 6, 31, 0], __th_21)
    __th_23 = cons([sym("lbl"), ".Lr5a_p4_td"], __th_22)
    __th_24 = cons([sym("ubfm"), 4, 3, 0, 0], __th_23)
    __th_25 = cons([sym("cbnz"), 4, ".Lr5a_p4_ht"], __th_24)
    __th_26 = cons([sym("movz"), 4, 127, 0], __th_25)
    __th_27 = cons([sym("str-b"), 4, 31, 4], __th_26)
    __th_28 = cons([sym("orr-r-lsl"), 4, 4, 4, 8], __th_27)
    __th_29 = cons([sym("orr-r-lsl"), 4, 4, 4, 16], __th_28)
    __th_30 = cons([sym("stur-w"), 4, 31, 5], __th_29)
    __th_31 = cons([sym("stur-w"), 4, 31, 9], __th_30)
    __th_32 = cons([sym("b"), ".Lr5a_p4_go"], __th_31)
    __th_33 = cons([sym("lbl"), ".Lr5a_p4_ht"], __th_32)
    __th_34 = cons([sym("sub-r"), 5, 1, 2], __th_33)
    __th_35 = cons([sym("ldr-w"), 6, 5, 0], __th_34)
    __th_36 = cons([sym("stur-w"), 6, 31, 5], __th_35)
    __th_37 = cons([sym("movz"), 6, 129, 0], __th_36)
    __th_38 = cons([sym("ubfm"), 4, 3, 1, 1], __th_37)
    __th_39 = cons([sym("cbz"), 4, ".Lr5a_p4_ast"], __th_38)
    __th_40 = cons([sym("sub-i"), 7, 5, 1], __th_39)
    __th_41 = cons([sym("ldr-b"), 6, 7, 0], __th_40)
    __th_42 = cons([sym("lbl"), ".Lr5a_p4_ast"], __th_41)
    __th_43 = cons([sym("str-b"), 6, 31, 4], __th_42)
    __th_44 = cons([sym("ubfm"), 4, 3, 2, 2], __th_43)
    __th_45 = cons([sym("cbnz"), 4, ".Lr5a_p4_tr0"], __th_44)
    __th_46 = cons([sym("ubfm"), 4, 3, 3, 3], __th_45)
    __th_47 = cons([sym("cbnz"), 4, ".Lr5a_p4_tr1"], __th_46)
    __th_48 = cons([sym("movz"), 6, 127, 0], __th_47)
    __th_49 = cons([sym("orr-r-lsl"), 6, 6, 6, 8], __th_48)
    __th_50 = cons([sym("orr-r-lsl"), 6, 6, 6, 16], __th_49)
    __th_51 = cons([sym("stur-w"), 6, 31, 9], __th_50)
    __th_52 = cons([sym("b"), ".Lr5a_p4_go"], __th_51)
    __th_53 = cons([sym("lbl"), ".Lr5a_p4_tr1"], __th_52)
    __th_54 = cons([sym("ubfm"), 6, 3, 5, 6], __th_53)
    __th_55 = cons([sym("ubfm"), 6, 6, 62, 61], __th_54)
    __th_56 = cons([sym("mul"), 6, 6, 2], __th_55)
    __th_57 = cons([sym("sub-r"), 5, 5, 6], __th_56)
    __th_58 = cons([sym("ubfm"), 4, 3, 4, 4], __th_57)
    __th_59 = cons([sym("cbnz"), 4, ".Lr5a_p4_tr0"], __th_58)
    __th_60 = cons([sym("ldr-b"), 6, 5, 3], __th_59)
    __th_61 = cons([sym("orr-r-lsl"), 6, 6, 6, 8], __th_60)
    __th_62 = cons([sym("orr-r-lsl"), 6, 6, 6, 16], __th_61)
    __th_63 = cons([sym("stur-w"), 6, 31, 9], __th_62)
    __th_64 = cons([sym("b"), ".Lr5a_p4_go"], __th_63)
    __th_65 = cons([sym("lbl"), ".Lr5a_p4_tr0"], __th_64)
    __th_66 = cons([sym("ldr-w"), 6, 5, 4], __th_65)
    __th_67 = cons([sym("stur-w"), 6, 31, 9], __th_66)
    __th_68 = cons([sym("lbl"), ".Lr5a_p4_go"], __th_67)
    __th_69 = cons([sym("cbnz"), 0, ".Lr5a_p4_m1"], __th_68)
    __th_70 = cons([sym("ldr-b"), 4, 31, 0], __th_69)
    __th_71 = cons([sym("ldr-b"), 5, 31, 1], __th_70)
    __th_72 = cons([sym("add-r"), 4, 4, 5], __th_71)
    __th_73 = cons([sym("ldr-b"), 5, 31, 2], __th_72)
    __th_74 = cons([sym("add-r"), 4, 4, 5], __th_73)
    __th_75 = cons([sym("ldr-b"), 5, 31, 3], __th_74)
    __th_76 = cons([sym("add-r"), 4, 4, 5], __th_75)
    __th_77 = cons([sym("ldr-b"), 5, 31, 5], __th_76)
    __th_78 = cons([sym("add-r"), 4, 4, 5], __th_77)
    __th_79 = cons([sym("ldr-b"), 5, 31, 6], __th_78)
    __th_80 = cons([sym("add-r"), 4, 4, 5], __th_79)
    __th_81 = cons([sym("ldr-b"), 5, 31, 7], __th_80)
    __th_82 = cons([sym("add-r"), 4, 4, 5], __th_81)
    __th_83 = cons([sym("ldr-b"), 5, 31, 8], __th_82)
    __th_84 = cons([sym("add-r"), 4, 4, 5], __th_83)
    __th_85 = cons([sym("add-i"), 4, 4, 4], __th_84)
    __th_86 = cons([sym("ubfm"), 4, 4, 3, 63], __th_85)
    __th_87 = cons([sym("orr-r-lsl"), 4, 4, 4, 8], __th_86)
    __th_88 = cons([sym("orr-r-lsl"), 4, 4, 4, 16], __th_87)
    __th_89 = cons([sym("str-w"), 4, 1, 0], __th_88)
    __th_90 = cons([sym("add-r"), 1, 1, 2], __th_89)
    __th_91 = cons([sym("str-w"), 4, 1, 0], __th_90)
    __th_92 = cons([sym("add-r"), 1, 1, 2], __th_91)
    __th_93 = cons([sym("str-w"), 4, 1, 0], __th_92)
    __th_94 = cons([sym("add-r"), 1, 1, 2], __th_93)
    __th_95 = cons([sym("str-w"), 4, 1, 0], __th_94)
    __th_96 = cons([sym("b"), ".Lr5a_p4_dn"], __th_95)
    __th_97 = cons([sym("lbl"), ".Lr5a_p4_m1"], __th_96)
    __th_98 = cons([sym("cmp-i"), 0, 1], __th_97)
    __th_99 = cons([sym("bcond"), "ne", ".Lr5a_p4_m2"], __th_98)
    __th_100 = cons([sym("ldr-b"), 4, 31, 4], __th_99)
    __th_101 = cons([sym("movz"), 5, 0, 0], __th_100)
    __th_102 = cons([sym("lbl"), ".Lr5a_p4_tmr"], __th_101)
    __th_103 = cons([sym("movz"), 6, 3, 0], __th_102)
    __th_104 = cons([sym("sub-r"), 6, 6, 5], __th_103)
    __th_105 = cons([sym("add-i"), 7, 31, 0], __th_104)
    __th_106 = cons([sym("ldr-rb"), 6, 7, 6, 0], __th_105)
    __th_107 = cons([sym("sub-r"), 6, 6, 4], __th_106)
    __th_108 = cons([sym("movz"), 8, 0, 0], __th_107)
    __th_109 = cons([sym("lbl"), ".Lr5a_p4_tmc"], __th_108)
    __th_110 = cons([sym("add-i"), 7, 31, 5], __th_109)
    __th_111 = cons([sym("ldr-rb"), 9, 7, 8, 0], __th_110)
    __th_112 = cons([sym("add-r"), 9, 9, 6], __th_111)
    __th_113 = cons([sym("cmp-i"), 9, 0], __th_112)
    __th_114 = cons([sym("bcond"), "ge", ".Lr5a_p4_t0"], __th_113)
    __th_115 = cons([sym("movz"), 9, 0, 0], __th_114)
    __th_116 = cons([sym("lbl"), ".Lr5a_p4_t0"], __th_115)
    __th_117 = cons([sym("cmp-i"), 9, 255], __th_116)
    __th_118 = cons([sym("bcond"), "le", ".Lr5a_p4_t1"], __th_117)
    __th_119 = cons([sym("movz"), 9, 255, 0], __th_118)
    __th_120 = cons([sym("lbl"), ".Lr5a_p4_t1"], __th_119)
    __th_121 = cons([sym("str-rb"), 9, 1, 8, 0], __th_120)
    __th_122 = cons([sym("add-i"), 8, 8, 1], __th_121)
    __th_123 = cons([sym("cmp-i"), 8, 4], __th_122)
    __th_124 = cons([sym("bcond"), "lo", ".Lr5a_p4_tmc"], __th_123)
    __th_125 = cons([sym("add-r"), 1, 1, 2], __th_124)
    __th_126 = cons([sym("add-i"), 5, 5, 1], __th_125)
    __th_127 = cons([sym("cmp-i"), 5, 4], __th_126)
    __th_128 = cons([sym("bcond"), "lo", ".Lr5a_p4_tmr"], __th_127)
    __th_129 = cons([sym("b"), ".Lr5a_p4_dn"], __th_128)
    __th_130 = cons([sym("lbl"), ".Lr5a_p4_m2"], __th_129)
    __th_131 = cons([sym("cmp-i"), 0, 2], __th_130)
    __th_132 = cons([sym("bcond"), "ne", ".Lr5a_p4_m3"], __th_131)
    __th_133 = xa_r5a_p4_a3(4, 4, 5, 6, __th_132)
    __th_134 = xa_r5a_p4_a3(5, 5, 6, 7, __th_133)
    __th_135 = xa_r5a_p4_a3(6, 6, 7, 8, __th_134)
    __th_136 = xa_r5a_p4_a3(7, 7, 8, 9, __th_135)
    __th_137 = cons([sym("orr-r-lsl"), 4, 4, 5, 8], __th_136)
    __th_138 = cons([sym("orr-r-lsl"), 4, 4, 6, 16], __th_137)
    __th_139 = cons([sym("orr-r-lsl"), 4, 4, 7, 24], __th_138)
    __th_140 = cons([sym("str-w"), 4, 1, 0], __th_139)
    __th_141 = cons([sym("add-r"), 1, 1, 2], __th_140)
    __th_142 = cons([sym("str-w"), 4, 1, 0], __th_141)
    __th_143 = cons([sym("add-r"), 1, 1, 2], __th_142)
    __th_144 = cons([sym("str-w"), 4, 1, 0], __th_143)
    __th_145 = cons([sym("add-r"), 1, 1, 2], __th_144)
    __th_146 = cons([sym("str-w"), 4, 1, 0], __th_145)
    __th_147 = cons([sym("b"), ".Lr5a_p4_dn"], __th_146)
    __th_148 = cons([sym("lbl"), ".Lr5a_p4_m3"], __th_147)
    __th_149 = cons([sym("cmp-i"), 0, 3], __th_148)
    __th_150 = cons([sym("bcond"), "ne", ".Lr5a_p4_m4"], __th_149)
    __th_151 = xa_r5a_p4_a3(4, 4, 3, 2, __th_150)
    __th_152 = cons([sym("orr-r-lsl"), 4, 4, 4, 8], __th_151)
    __th_153 = cons([sym("orr-r-lsl"), 4, 4, 4, 16], __th_152)
    __th_154 = cons([sym("str-w"), 4, 1, 0], __th_153)
    __th_155 = xa_r5a_p4_a3(4, 3, 2, 1, __th_154)
    __th_156 = cons([sym("orr-r-lsl"), 4, 4, 4, 8], __th_155)
    __th_157 = cons([sym("orr-r-lsl"), 4, 4, 4, 16], __th_156)
    __th_158 = cons([sym("add-r"), 1, 1, 2], __th_157)
    __th_159 = cons([sym("str-w"), 4, 1, 0], __th_158)
    __th_160 = xa_r5a_p4_a3(4, 2, 1, 0, __th_159)
    __th_161 = cons([sym("orr-r-lsl"), 4, 4, 4, 8], __th_160)
    __th_162 = cons([sym("orr-r-lsl"), 4, 4, 4, 16], __th_161)
    __th_163 = cons([sym("add-r"), 1, 1, 2], __th_162)
    __th_164 = cons([sym("str-w"), 4, 1, 0], __th_163)
    __th_165 = xa_r5a_p4_a3(4, 1, 0, 0, __th_164)
    __th_166 = cons([sym("orr-r-lsl"), 4, 4, 4, 8], __th_165)
    __th_167 = cons([sym("orr-r-lsl"), 4, 4, 4, 16], __th_166)
    __th_168 = cons([sym("add-r"), 1, 1, 2], __th_167)
    __th_169 = cons([sym("str-w"), 4, 1, 0], __th_168)
    __th_170 = cons([sym("b"), ".Lr5a_p4_dn"], __th_169)
    __th_171 = cons([sym("lbl"), ".Lr5a_p4_m4"], __th_170)
    __th_172 = cons([sym("cmp-i"), 0, 4], __th_171)
    __th_173 = cons([sym("bcond"), "ne", ".Lr5a_p4_m5"], __th_172)
    __th_174 = xa_r5a_p4_a3(4, 0, 1, 2, __th_173)
    __th_175 = xa_r5a_p4_a3(5, 1, 2, 3, __th_174)
    __th_176 = xa_r5a_p4_a3(6, 2, 3, 4, __th_175)
    __th_177 = xa_r5a_p4_a3(7, 3, 4, 5, __th_176)
    __th_178 = xa_r5a_p4_a3(8, 4, 5, 6, __th_177)
    __th_179 = xa_r5a_p4_a3(9, 5, 6, 7, __th_178)
    __th_180 = xa_r5a_p4_a3(10, 6, 7, 8, __th_179)
    __th_181 = xa_r5a_p4_strow(7, 8, 9, 10, 0, __th_180)
    __th_182 = xa_r5a_p4_strow(6, 7, 8, 9, 1, __th_181)
    __th_183 = xa_r5a_p4_strow(5, 6, 7, 8, 2, __th_182)
    __th_184 = xa_r5a_p4_strow(4, 5, 6, 7, 3, __th_183)
    return cons([sym("b"), ".Lr5a_p4_dn"], __th_184)

# Emit exact RFC 6386 4x4 VP8 intra predictor `.Lr5a_p4` part B: modes 5..9 (VR, LD, VL, HD, HU) + exit!
# local
def xa_r5a_vp8_pred4x4_b(acc):
    __th_1 = acc
    __th_2 = cons([sym("lbl"), ".Lr5a_p4_m5"], __th_1)
    __th_3 = cons([sym("cmp-i"), 0, 5], __th_2)
    __th_4 = cons([sym("bcond"), "ne", ".Lr5a_p4_m6"], __th_3)
    __th_5 = xa_r5a_p4_a2(4, 4, 5, __th_4)
    __th_6 = xa_r5a_p4_a2(5, 5, 6, __th_5)
    __th_7 = xa_r5a_p4_a2(6, 6, 7, __th_6)
    __th_8 = xa_r5a_p4_a2(7, 7, 8, __th_7)
    __th_9 = xa_r5a_p4_a3(8, 1, 2, 3, __th_8)
    __th_10 = xa_r5a_p4_a3(9, 2, 3, 4, __th_9)
    __th_11 = xa_r5a_p4_a3(10, 3, 4, 5, __th_10)
    __th_12 = xa_r5a_p4_a3(11, 4, 5, 6, __th_11)
    __th_13 = xa_r5a_p4_a3(12, 5, 6, 7, __th_12)
    __th_14 = xa_r5a_p4_a3(13, 6, 7, 8, __th_13)
    __th_15 = xa_r5a_p4_strow(4, 5, 6, 7, 0, __th_14)
    __th_16 = xa_r5a_p4_strow(10, 11, 12, 13, 1, __th_15)
    __th_17 = xa_r5a_p4_strow(9, 4, 5, 6, 2, __th_16)
    __th_18 = xa_r5a_p4_strow(8, 10, 11, 12, 3, __th_17)
    __th_19 = cons([sym("b"), ".Lr5a_p4_dn"], __th_18)
    __th_20 = cons([sym("lbl"), ".Lr5a_p4_m6"], __th_19)
    __th_21 = cons([sym("cmp-i"), 0, 6], __th_20)
    __th_22 = cons([sym("bcond"), "ne", ".Lr5a_p4_m7"], __th_21)
    __th_23 = xa_r5a_p4_a3(4, 5, 6, 7, __th_22)
    __th_24 = xa_r5a_p4_a3(5, 6, 7, 8, __th_23)
    __th_25 = xa_r5a_p4_a3(6, 7, 8, 9, __th_24)
    __th_26 = xa_r5a_p4_a3(7, 8, 9, 10, __th_25)
    __th_27 = xa_r5a_p4_a3(8, 9, 10, 11, __th_26)
    __th_28 = xa_r5a_p4_a3(9, 10, 11, 12, __th_27)
    __th_29 = xa_r5a_p4_a3(10, 11, 12, 12, __th_28)
    __th_30 = xa_r5a_p4_strow(4, 5, 6, 7, 0, __th_29)
    __th_31 = xa_r5a_p4_strow(5, 6, 7, 8, 1, __th_30)
    __th_32 = xa_r5a_p4_strow(6, 7, 8, 9, 2, __th_31)
    __th_33 = xa_r5a_p4_strow(7, 8, 9, 10, 3, __th_32)
    __th_34 = cons([sym("b"), ".Lr5a_p4_dn"], __th_33)
    __th_35 = cons([sym("lbl"), ".Lr5a_p4_m7"], __th_34)
    __th_36 = cons([sym("cmp-i"), 0, 7], __th_35)
    __th_37 = cons([sym("bcond"), "ne", ".Lr5a_p4_m8"], __th_36)
    __th_38 = xa_r5a_p4_a2(4, 5, 6, __th_37)
    __th_39 = xa_r5a_p4_a2(5, 6, 7, __th_38)
    __th_40 = xa_r5a_p4_a2(6, 7, 8, __th_39)
    __th_41 = xa_r5a_p4_a2(7, 8, 9, __th_40)
    __th_42 = xa_r5a_p4_a3(8, 5, 6, 7, __th_41)
    __th_43 = xa_r5a_p4_a3(9, 6, 7, 8, __th_42)
    __th_44 = xa_r5a_p4_a3(10, 7, 8, 9, __th_43)
    __th_45 = xa_r5a_p4_a3(11, 8, 9, 10, __th_44)
    __th_46 = xa_r5a_p4_a3(12, 9, 10, 11, __th_45)
    __th_47 = xa_r5a_p4_a3(13, 10, 11, 12, __th_46)
    __th_48 = xa_r5a_p4_strow(4, 5, 6, 7, 0, __th_47)
    __th_49 = xa_r5a_p4_strow(8, 9, 10, 11, 1, __th_48)
    __th_50 = xa_r5a_p4_strow(5, 6, 7, 12, 2, __th_49)
    __th_51 = xa_r5a_p4_strow(9, 10, 11, 13, 3, __th_50)
    __th_52 = cons([sym("b"), ".Lr5a_p4_dn"], __th_51)
    __th_53 = cons([sym("lbl"), ".Lr5a_p4_m8"], __th_52)
    __th_54 = cons([sym("cmp-i"), 0, 8], __th_53)
    __th_55 = cons([sym("bcond"), "ne", ".Lr5a_p4_m9"], __th_54)
    __th_56 = xa_r5a_p4_a2(4, 3, 4, __th_55)
    __th_57 = xa_r5a_p4_a2(5, 2, 3, __th_56)
    __th_58 = xa_r5a_p4_a2(6, 1, 2, __th_57)
    __th_59 = xa_r5a_p4_a2(7, 0, 1, __th_58)
    __th_60 = xa_r5a_p4_a3(8, 2, 3, 4, __th_59)
    __th_61 = xa_r5a_p4_a3(9, 3, 4, 5, __th_60)
    __th_62 = xa_r5a_p4_a3(10, 4, 5, 6, __th_61)
    __th_63 = xa_r5a_p4_a3(11, 5, 6, 7, __th_62)
    __th_64 = xa_r5a_p4_a3(12, 1, 2, 3, __th_63)
    __th_65 = xa_r5a_p4_a3(13, 0, 1, 2, __th_64)
    __th_66 = xa_r5a_p4_strow(4, 9, 10, 11, 0, __th_65)
    __th_67 = xa_r5a_p4_strow(5, 8, 4, 9, 1, __th_66)
    __th_68 = xa_r5a_p4_strow(6, 12, 5, 8, 2, __th_67)
    __th_69 = xa_r5a_p4_strow(7, 13, 6, 12, 3, __th_68)
    __th_70 = cons([sym("b"), ".Lr5a_p4_dn"], __th_69)
    __th_71 = cons([sym("lbl"), ".Lr5a_p4_m9"], __th_70)
    __th_72 = xa_r5a_p4_a2(4, 3, 2, __th_71)
    __th_73 = xa_r5a_p4_a2(5, 2, 1, __th_72)
    __th_74 = xa_r5a_p4_a2(6, 1, 0, __th_73)
    __th_75 = xa_r5a_p4_a3(7, 3, 2, 1, __th_74)
    __th_76 = xa_r5a_p4_a3(8, 2, 1, 0, __th_75)
    __th_77 = xa_r5a_p4_a3(9, 1, 0, 0, __th_76)
    __th_78 = cons([sym("ldr-b"), 10, 31, 0], __th_77)
    __th_79 = xa_r5a_p4_strow(4, 7, 5, 8, 0, __th_78)
    __th_80 = xa_r5a_p4_strow(5, 8, 6, 9, 1, __th_79)
    __th_81 = xa_r5a_p4_strow(6, 9, 10, 10, 2, __th_80)
    __th_82 = xa_r5a_p4_strow(10, 10, 10, 10, 3, __th_81)
    __th_83 = cons([sym("lbl"), ".Lr5a_p4_dn"], __th_82)
    __th_84 = cons([sym("add-i"), 31, 31, 32], __th_83)
    return cons([sym("ret")], __th_84)

# Emit inline 4x4 WHT for Lr5a_vp8_res: [sp+160..191] -> tmp [sp+1024..1087] -> y2_dc [sp+160..191] + nz check!
# local
def xa_r5a_vp8_wht(acc):
    __th_1 = acc
    __th_2 = cons([sym("movz"), 9, 0, 0], __th_1)
    __th_3 = cons([sym("lbl"), ".Lr5a_vf_wv"], __th_2)
    __th_4 = cons([sym("add-i"), 6, 31, 160], __th_3)
    __th_5 = cons([sym("add-r-lsl"), 6, 6, 9, 1], __th_4)
    __th_6 = cons([sym("ldr-h"), 0, 6, 0], __th_5)
    __th_7 = cons([sym("sbfm"), 0, 0, 0, 15], __th_6)
    __th_8 = cons([sym("ldr-h"), 1, 6, 8], __th_7)
    __th_9 = cons([sym("sbfm"), 1, 1, 0, 15], __th_8)
    __th_10 = cons([sym("ldr-h"), 2, 6, 16], __th_9)
    __th_11 = cons([sym("sbfm"), 2, 2, 0, 15], __th_10)
    __th_12 = cons([sym("ldr-h"), 6, 6, 24], __th_11)
    __th_13 = cons([sym("sbfm"), 6, 6, 0, 15], __th_12)
    __th_14 = cons([sym("add-r"), 7, 0, 6], __th_13)
    __th_15 = cons([sym("sub-r"), 0, 0, 6], __th_14)
    __th_16 = cons([sym("add-r"), 8, 1, 2], __th_15)
    __th_17 = cons([sym("sub-r"), 10, 1, 2], __th_16)
    __th_18 = cons([sym("add-i"), 11, 31, 1024], __th_17)
    __th_19 = cons([sym("add-r-lsl"), 11, 11, 9, 2], __th_18)
    __th_20 = cons([sym("add-r"), 1, 7, 8], __th_19)
    __th_21 = cons([sym("str-w"), 1, 11, 0], __th_20)
    __th_22 = cons([sym("add-r"), 1, 0, 10], __th_21)
    __th_23 = cons([sym("str-w"), 1, 11, 16], __th_22)
    __th_24 = cons([sym("sub-r"), 1, 7, 8], __th_23)
    __th_25 = cons([sym("str-w"), 1, 11, 32], __th_24)
    __th_26 = cons([sym("sub-r"), 1, 0, 10], __th_25)
    __th_27 = cons([sym("str-w"), 1, 11, 48], __th_26)
    __th_28 = cons([sym("add-i"), 9, 9, 1], __th_27)
    __th_29 = cons([sym("cmp-i"), 9, 4], __th_28)
    __th_30 = cons([sym("bcond"), "lo", ".Lr5a_vf_wv"], __th_29)
    __th_31 = cons([sym("movz"), 9, 0, 0], __th_30)
    __th_32 = cons([sym("lbl"), ".Lr5a_vf_wh"], __th_31)
    __th_33 = cons([sym("add-i"), 11, 31, 1024], __th_32)
    __th_34 = cons([sym("add-r-lsl"), 11, 11, 9, 4], __th_33)
    __th_35 = cons([sym("ldr-w"), 0, 11, 0], __th_34)
    __th_36 = cons([sym("sbfm"), 0, 0, 0, 31], __th_35)
    __th_37 = cons([sym("add-i"), 0, 0, 3], __th_36)
    __th_38 = cons([sym("ldr-w"), 1, 11, 4], __th_37)
    __th_39 = cons([sym("sbfm"), 1, 1, 0, 31], __th_38)
    __th_40 = cons([sym("ldr-w"), 2, 11, 8], __th_39)
    __th_41 = cons([sym("sbfm"), 2, 2, 0, 31], __th_40)
    __th_42 = cons([sym("ldr-w"), 6, 11, 12], __th_41)
    __th_43 = cons([sym("sbfm"), 6, 6, 0, 31], __th_42)
    __th_44 = cons([sym("add-r"), 7, 0, 6], __th_43)
    __th_45 = cons([sym("sub-r"), 0, 0, 6], __th_44)
    __th_46 = cons([sym("add-r"), 8, 1, 2], __th_45)
    __th_47 = cons([sym("sub-r"), 10, 1, 2], __th_46)
    __th_48 = cons([sym("add-i"), 11, 31, 160], __th_47)
    __th_49 = cons([sym("add-r-lsl"), 11, 11, 9, 3], __th_48)
    __th_50 = cons([sym("add-r"), 1, 7, 8], __th_49)
    __th_51 = cons([sym("sbfm"), 1, 1, 3, 63], __th_50)
    __th_52 = cons([sym("str-h"), 1, 11, 0], __th_51)
    __th_53 = cons([sym("add-r"), 1, 0, 10], __th_52)
    __th_54 = cons([sym("sbfm"), 1, 1, 3, 63], __th_53)
    __th_55 = cons([sym("str-h"), 1, 11, 2], __th_54)
    __th_56 = cons([sym("sub-r"), 1, 7, 8], __th_55)
    __th_57 = cons([sym("sbfm"), 1, 1, 3, 63], __th_56)
    __th_58 = cons([sym("str-h"), 1, 11, 4], __th_57)
    __th_59 = cons([sym("sub-r"), 1, 0, 10], __th_58)
    __th_60 = cons([sym("sbfm"), 1, 1, 3, 63], __th_59)
    __th_61 = cons([sym("str-h"), 1, 11, 6], __th_60)
    __th_62 = cons([sym("add-i"), 9, 9, 1], __th_61)
    __th_63 = cons([sym("cmp-i"), 9, 4], __th_62)
    __th_64 = cons([sym("bcond"), "lo", ".Lr5a_vf_wh"], __th_63)
    __th_65 = cons([sym("ldr-x"), 0, 31, 160], __th_64)
    __th_66 = cons([sym("ldr-x"), 1, 31, 168], __th_65)
    __th_67 = cons([sym("orr-r"), 0, 0, 1], __th_66)
    __th_68 = cons([sym("ldr-x"), 1, 31, 176], __th_67)
    __th_69 = cons([sym("orr-r"), 0, 0, 1], __th_68)
    __th_70 = cons([sym("ldr-x"), 1, 31, 184], __th_69)
    __th_71 = cons([sym("orr-r"), 0, 0, 1], __th_70)
    __th_72 = cons([sym("cbz"), 0, ".Lr5a_vf_ystart"], __th_71)
    __th_73 = cons([sym("ldr-x"), 1, 31, 104], __th_72)
    __th_74 = cons([sym("movz"), 2, 2, 0], __th_73)
    __th_75 = cons([sym("orr-r"), 1, 1, 2], __th_74)
    return cons([sym("str-x"), 1, 31, 104], __th_75)

# Emit per-MB recon phase `.Lr5a_vf_recon` for Lr5a_vp8_res (Y I16x16 or I4x4 + U + V pred & 4x4 IDCT!).
# local
def xa_r5a_vp8_recon(acc):
    __th_1 = acc
    __th_2 = cons([sym("lbl"), ".Lr5a_vf_recon"], __th_1)
    __th_3 = cons([sym("ldr-x"), 0, 31, 96], __th_2)
    __th_4 = cons([sym("cbnz"), 0, ".Lr5a_vf_rif"], __th_3)
    __th_5 = cons([sym("ldr-b"), 0, 21, 4], __th_4)
    __th_6 = cons([sym("ldr-x"), 1, 31, 64], __th_5)
    __th_7 = cons([sym("ldr-x"), 2, 31, 48], __th_6)
    __th_8 = cons([sym("movz"), 3, 16, 0], __th_7)
    __th_9 = cons([sym("ldr-x"), 4, 31, 32], __th_8)
    __th_10 = cons([sym("ldr-x"), 5, 31, 56], __th_9)
    __th_11 = cons([sym("cmp-i"), 5, 0], __th_10)
    __th_12 = cons([sym("cset"), 5, "ne"], __th_11)
    __th_13 = cons([sym("bl"), ".Lr5a_psq"], __th_12)
    __th_14 = cons([sym("ldr-x"), 0, 31, 104], __th_13)
    __th_15 = cons([sym("ubfm"), 0, 0, 1, 1], __th_14)
    __th_16 = cons([sym("cbz"), 0, ".Lr5a_vf_ruv"], __th_15)
    __th_17 = cons([sym("movz"), 27, 0, 0], __th_16)
    __th_18 = cons([sym("lbl"), ".Lr5a_vf_ryl"], __th_17)
    __th_19 = cons([sym("add-i"), 6, 31, 192], __th_18)
    __th_20 = cons([sym("ldr-rb"), 3, 6, 27, 0], __th_19)
    __th_21 = cons([sym("add-i"), 0, 31, 256], __th_20)
    __th_22 = cons([sym("add-r-lsl"), 0, 0, 27, 5], __th_21)
    __th_23 = cons([sym("ldr-x"), 6, 31, 104], __th_22)
    __th_24 = cons([sym("ubfm"), 6, 6, 0, 0], __th_23)
    __th_25 = cons([sym("cbz"), 6, ".Lr5a_vf_ryny"], __th_24)
    __th_26 = cons([sym("add-i"), 7, 31, 160], __th_25)
    __th_27 = cons([sym("add-r-lsl"), 7, 7, 27, 1], __th_26)
    __th_28 = cons([sym("ldr-h"), 8, 7, 0], __th_27)
    __th_29 = cons([sym("str-h"), 8, 0, 0], __th_28)
    __th_30 = cons([sym("cmp-i"), 3, 1], __th_29)
    __th_31 = cons([sym("bcond"), "gt", ".Lr5a_vf_rygo"], __th_30)
    __th_32 = cons([sym("cbz"), 8, ".Lr5a_vf_ryn"], __th_31)
    __th_33 = cons([sym("b"), ".Lr5a_vf_rygo"], __th_32)
    __th_34 = cons([sym("lbl"), ".Lr5a_vf_ryny"], __th_33)
    __th_35 = cons([sym("cmp-i"), 3, 1], __th_34)
    __th_36 = cons([sym("bcond"), "le", ".Lr5a_vf_ryn"], __th_35)
    __th_37 = cons([sym("str-h"), 31, 0, 0], __th_36)
    __th_38 = cons([sym("lbl"), ".Lr5a_vf_rygo"], __th_37)
    __th_39 = cons([sym("ldr-x"), 2, 31, 48], __th_38)
    __th_40 = cons([sym("ldr-x"), 1, 31, 64], __th_39)
    __th_41 = cons([sym("ubfm"), 6, 27, 2, 3], __th_40)
    __th_42 = cons([sym("ubfm"), 7, 27, 0, 1], __th_41)
    __th_43 = cons([sym("mul"), 6, 6, 2], __th_42)
    __th_44 = cons([sym("add-r-lsl"), 1, 1, 6, 2], __th_43)
    __th_45 = cons([sym("add-r-lsl"), 1, 1, 7, 2], __th_44)
    __th_46 = cons([sym("bl"), ".Lr5a_vi_sub"], __th_45)
    __th_47 = cons([sym("lbl"), ".Lr5a_vf_ryn"], __th_46)
    __th_48 = cons([sym("add-i"), 27, 27, 1], __th_47)
    __th_49 = cons([sym("cmp-i"), 27, 16], __th_48)
    __th_50 = cons([sym("bcond"), "lo", ".Lr5a_vf_ryl"], __th_49)
    __th_51 = cons([sym("b"), ".Lr5a_vf_ruv"], __th_50)
    __th_52 = cons([sym("lbl"), ".Lr5a_vf_rif"], __th_51)
    __th_53 = cons([sym("movz"), 27, 0, 0], __th_52)
    __th_54 = cons([sym("lbl"), ".Lr5a_vf_ril"], __th_53)
    __th_55 = cons([sym("ubfm"), 6, 27, 2, 3], __th_54)
    __th_56 = cons([sym("ubfm"), 7, 27, 0, 1], __th_55)
    __th_57 = cons([sym("ldr-x"), 3, 31, 32], __th_56)
    __th_58 = cons([sym("ubfm"), 8, 3, 61, 60], __th_57)
    __th_59 = cons([sym("orr-r"), 3, 3, 8], __th_58)
    __th_60 = cons([sym("ldr-x"), 8, 31, 56], __th_59)
    __th_61 = cons([sym("cbz"), 8, ".Lr5a_vf_rfl"], __th_60)
    __th_62 = cons([sym("movz"), 9, 2, 0], __th_61)
    __th_63 = cons([sym("orr-r"), 3, 3, 9], __th_62)
    __th_64 = cons([sym("lbl"), ".Lr5a_vf_rfl"], __th_63)
    __th_65 = cons([sym("add-i"), 8, 8, 1], __th_64)
    __th_66 = cons([sym("ldr-x"), 9, 31, 40], __th_65)
    __th_67 = cons([sym("cmp-r"), 8, 9], __th_66)
    __th_68 = cons([sym("bcond"), "hs", ".Lr5a_vf_rfr"], __th_67)
    __th_69 = cons([sym("movz"), 9, 16, 0], __th_68)
    __th_70 = cons([sym("orr-r"), 3, 3, 9], __th_69)
    __th_71 = cons([sym("lbl"), ".Lr5a_vf_rfr"], __th_70)
    __th_72 = cons([sym("orr-r-lsl"), 3, 3, 6, 5], __th_71)
    __th_73 = cons([sym("cbz"), 6, ".Lr5a_vf_rsy"], __th_72)
    __th_74 = cons([sym("movz"), 9, 1, 0], __th_73)
    __th_75 = cons([sym("orr-r"), 3, 3, 9], __th_74)
    __th_76 = cons([sym("lbl"), ".Lr5a_vf_rsy"], __th_75)
    __th_77 = cons([sym("cbz"), 7, ".Lr5a_vf_rsx"], __th_76)
    __th_78 = cons([sym("movz"), 9, 2, 0], __th_77)
    __th_79 = cons([sym("orr-r"), 3, 3, 9], __th_78)
    __th_80 = cons([sym("lbl"), ".Lr5a_vf_rsx"], __th_79)
    __th_81 = cons([sym("cmp-i"), 7, 3], __th_80)
    __th_82 = cons([sym("bcond"), "hs", ".Lr5a_vf_rst"], __th_81)
    __th_83 = cons([sym("movz"), 9, 4, 0], __th_82)
    __th_84 = cons([sym("orr-r"), 3, 3, 9], __th_83)
    __th_85 = cons([sym("lbl"), ".Lr5a_vf_rst"], __th_84)
    __th_86 = cons([sym("add-i"), 8, 21, 4], __th_85)
    __th_87 = cons([sym("ldr-rb"), 0, 8, 27, 0], __th_86)
    __th_88 = cons([sym("ldr-x"), 2, 31, 48], __th_87)
    __th_89 = cons([sym("ldr-x"), 1, 31, 64], __th_88)
    __th_90 = cons([sym("mul"), 8, 6, 2], __th_89)
    __th_91 = cons([sym("add-r-lsl"), 1, 1, 8, 2], __th_90)
    __th_92 = cons([sym("add-r-lsl"), 1, 1, 7, 2], __th_91)
    __th_93 = cons([sym("bl"), ".Lr5a_p4"], __th_92)
    __th_94 = cons([sym("ldr-x"), 8, 31, 104], __th_93)
    __th_95 = cons([sym("ubfm"), 8, 8, 1, 1], __th_94)
    __th_96 = cons([sym("cbz"), 8, ".Lr5a_vf_rin"], __th_95)
    __th_97 = cons([sym("add-i"), 8, 31, 192], __th_96)
    __th_98 = cons([sym("ldr-rb"), 3, 8, 27, 0], __th_97)
    __th_99 = cons([sym("cbz"), 3, ".Lr5a_vf_rin"], __th_98)
    __th_100 = cons([sym("add-i"), 0, 31, 256], __th_99)
    __th_101 = cons([sym("add-r-lsl"), 0, 0, 27, 5], __th_100)
    __th_102 = cons([sym("ldr-x"), 2, 31, 48], __th_101)
    __th_103 = cons([sym("ldr-x"), 1, 31, 64], __th_102)
    __th_104 = cons([sym("ubfm"), 6, 27, 2, 3], __th_103)
    __th_105 = cons([sym("ubfm"), 7, 27, 0, 1], __th_104)
    __th_106 = cons([sym("mul"), 8, 6, 2], __th_105)
    __th_107 = cons([sym("add-r-lsl"), 1, 1, 8, 2], __th_106)
    __th_108 = cons([sym("add-r-lsl"), 1, 1, 7, 2], __th_107)
    __th_109 = cons([sym("bl"), ".Lr5a_vi_sub"], __th_108)
    __th_110 = cons([sym("lbl"), ".Lr5a_vf_rin"], __th_109)
    __th_111 = cons([sym("add-i"), 27, 27, 1], __th_110)
    __th_112 = cons([sym("cmp-i"), 27, 16], __th_111)
    __th_113 = cons([sym("bcond"), "lo", ".Lr5a_vf_ril"], __th_112)
    __th_114 = cons([sym("lbl"), ".Lr5a_vf_ruv"], __th_113)
    __th_115 = cons([sym("ldr-b"), 0, 21, 3], __th_114)
    __th_116 = cons([sym("ldr-x"), 1, 31, 72], __th_115)
    __th_117 = cons([sym("ldr-x"), 2, 31, 48], __th_116)
    __th_118 = cons([sym("ubfm"), 2, 2, 1, 63], __th_117)
    __th_119 = cons([sym("movz"), 3, 8, 0], __th_118)
    __th_120 = cons([sym("ldr-x"), 4, 31, 32], __th_119)
    __th_121 = cons([sym("ldr-x"), 5, 31, 56], __th_120)
    __th_122 = cons([sym("cmp-i"), 5, 0], __th_121)
    __th_123 = cons([sym("cset"), 5, "ne"], __th_122)
    __th_124 = cons([sym("bl"), ".Lr5a_psq"], __th_123)
    __th_125 = cons([sym("ldr-b"), 0, 21, 3], __th_124)
    __th_126 = cons([sym("ldr-x"), 1, 31, 80], __th_125)
    __th_127 = cons([sym("ldr-x"), 2, 31, 48], __th_126)
    __th_128 = cons([sym("ubfm"), 2, 2, 1, 63], __th_127)
    __th_129 = cons([sym("movz"), 3, 8, 0], __th_128)
    __th_130 = cons([sym("ldr-x"), 4, 31, 32], __th_129)
    __th_131 = cons([sym("ldr-x"), 5, 31, 56], __th_130)
    __th_132 = cons([sym("cmp-i"), 5, 0], __th_131)
    __th_133 = cons([sym("cset"), 5, "ne"], __th_132)
    __th_134 = cons([sym("bl"), ".Lr5a_psq"], __th_133)
    __th_135 = cons([sym("ldr-x"), 0, 31, 104], __th_134)
    __th_136 = cons([sym("ubfm"), 0, 0, 1, 1], __th_135)
    __th_137 = cons([sym("cbz"), 0, ".Lr5a_vf_mbdn"], __th_136)
    __th_138 = cons([sym("movz"), 27, 16, 0], __th_137)
    __th_139 = cons([sym("lbl"), ".Lr5a_vf_ruvl"], __th_138)
    __th_140 = cons([sym("add-i"), 6, 31, 192], __th_139)
    __th_141 = cons([sym("ldr-rb"), 3, 6, 27, 0], __th_140)
    __th_142 = cons([sym("cbz"), 3, ".Lr5a_vf_ruvn"], __th_141)
    __th_143 = cons([sym("add-i"), 0, 31, 256], __th_142)
    __th_144 = cons([sym("add-r-lsl"), 0, 0, 27, 5], __th_143)
    __th_145 = cons([sym("ldr-x"), 2, 31, 48], __th_144)
    __th_146 = cons([sym("ubfm"), 2, 2, 1, 63], __th_145)
    __th_147 = cons([sym("ldr-x"), 1, 31, 72], __th_146)
    __th_148 = cons([sym("cmp-i"), 27, 20], __th_147)
    __th_149 = cons([sym("bcond"), "lo", ".Lr5a_vf_ruvp"], __th_148)
    __th_150 = cons([sym("ldr-x"), 1, 31, 80], __th_149)
    __th_151 = cons([sym("lbl"), ".Lr5a_vf_ruvp"], __th_150)
    __th_152 = cons([sym("ubfm"), 6, 27, 1, 1], __th_151)
    __th_153 = cons([sym("ubfm"), 7, 27, 0, 0], __th_152)
    __th_154 = cons([sym("mul"), 6, 6, 2], __th_153)
    __th_155 = cons([sym("add-r-lsl"), 1, 1, 6, 2], __th_154)
    __th_156 = cons([sym("add-r-lsl"), 1, 1, 7, 2], __th_155)
    __th_157 = cons([sym("bl"), ".Lr5a_vi_sub"], __th_156)
    __th_158 = cons([sym("lbl"), ".Lr5a_vf_ruvn"], __th_157)
    __th_159 = cons([sym("add-i"), 27, 27, 1], __th_158)
    __th_160 = cons([sym("cmp-i"), 27, 24], __th_159)
    __th_161 = cons([sym("bcond"), "lo", ".Lr5a_vf_ruvl"], __th_160)
    return cons([sym("b"), ".Lr5a_vf_mbdn"], __th_161)

# Emit AArch64 fused whole-row VP8 decoder `.Lr5a_vp8_res` (`rt_r5_vp8_lpf_hw` bits16..19 == 1, flt=20 mode=0).
# Enables Alien's 3-slot L1/L2-hot streaming VP8 pipeline natively on Android ARM64 & Apple Silicon!
def xa_r5a_vp8_res_onto(acc):
    __th_1 = acc
    __th_2 = cons([sym("lbl"), ".Lr5a_vp8_res"], __th_1)
    __th_3 = cons([sym("sub-i"), 31, 31, 1216], __th_2)
    __th_4 = cons([sym("str-x"), 19, 31, 1136], __th_3)
    __th_5 = cons([sym("str-x"), 20, 31, 1144], __th_4)
    __th_6 = cons([sym("str-x"), 21, 31, 1152], __th_5)
    __th_7 = cons([sym("str-x"), 22, 31, 1160], __th_6)
    __th_8 = cons([sym("str-x"), 23, 31, 1168], __th_7)
    __th_9 = cons([sym("str-x"), 24, 31, 1176], __th_8)
    __th_10 = cons([sym("str-x"), 25, 31, 1184], __th_9)
    __th_11 = cons([sym("str-x"), 26, 31, 1192], __th_10)
    __th_12 = cons([sym("str-x"), 27, 31, 1200], __th_11)
    __th_13 = cons([sym("str-x"), 30, 31, 1208], __th_12)
    __th_14 = cons([sym("mov-rr"), 19, 1], __th_13)
    __th_15 = cons([sym("mov-rr"), 20, 3], __th_14)
    __th_16 = cons([sym("str-x"), 2, 31, 0], __th_15)
    __th_17 = cons([sym("str-x"), 1, 31, 8], __th_16)
    __th_18 = cons([sym("ubfm"), 6, 0, 20, 20], __th_17)
    __th_19 = cons([sym("str-x"), 6, 31, 32], __th_18)
    __th_20 = cons([sym("ubfm"), 7, 0, 21, 31], __th_19)
    __th_21 = cons([sym("str-x"), 7, 31, 40], __th_20)
    __th_22 = cons([sym("ubfm"), 0, 0, 32, 63], __th_21)
    __th_23 = cons([sym("add-r"), 22, 2, 0], __th_22)
    __th_24 = cons([sym("sub-i"), 22, 22, 4], __th_23)
    __th_25 = cons([sym("ubfm"), 8, 7, 60, 59], __th_24)
    __th_26 = cons([sym("str-x"), 8, 31, 48], __th_25)
    __th_27 = cons([sym("add-r-lsl"), 9, 8, 8, 3], __th_26)
    __th_28 = cons([sym("ubfm"), 9, 9, 61, 60], __th_27)
    __th_29 = cons([sym("add-r"), 9, 19, 9], __th_28)
    __th_30 = cons([sym("str-x"), 9, 31, 16], __th_29)
    __th_31 = cons([sym("ubfm"), 10, 7, 63, 62], __th_30)
    __th_32 = cons([sym("add-i"), 10, 10, 103], __th_31)
    __th_33 = cons([sym("ubfm"), 10, 10, 3, 63], __th_32)
    __th_34 = cons([sym("ubfm"), 10, 10, 61, 60], __th_33)
    __th_35 = cons([sym("add-r"), 10, 9, 10], __th_34)
    __th_36 = cons([sym("str-x"), 10, 31, 24], __th_35)
    __th_37 = cons([sym("ldr-x"), 23, 9, 0], __th_36)
    __th_38 = cons([sym("add-r"), 23, 23, 2], __th_37)
    __th_39 = cons([sym("ldr-x"), 24, 9, 8], __th_38)
    __th_40 = cons([sym("ldr-x"), 25, 9, 16], __th_39)
    __th_41 = cons([sym("sub-i"), 25, 25, 1], __th_40)
    __th_42 = cons([sym("ldr-x"), 26, 9, 24], __th_41)
    __th_43 = cons([sym("movn"), 1, 6, 0], __th_42)
    __th_44 = cons([sym("cmp-r"), 26, 1], __th_43)
    __th_45 = cons([sym("bcond"), "ge", ".Lr5a_vf_shi"], __th_44)
    __th_46 = cons([sym("movz"), 24, 0, 0], __th_45)
    __th_47 = cons([sym("b"), ".Lr5a_vf_shd"], __th_46)
    __th_48 = cons([sym("lbl"), ".Lr5a_vf_shi"], __th_47)
    __th_49 = cons([sym("movz"), 1, 56, 0], __th_48)
    __th_50 = cons([sym("sub-r"), 1, 1, 26], __th_49)
    __th_51 = cons([sym("lslv"), 24, 24, 1], __th_50)
    __th_52 = cons([sym("lbl"), ".Lr5a_vf_shd"], __th_51)
    __th_53 = cons([sym("str-x"), 31, 31, 56], __th_52)
    __th_54 = cons([sym("str-x"), 31, 31, 232], __th_53)
    __th_55 = cons([sym("str-x"), 31, 31, 240], __th_54)
    __th_56 = cons([sym("lbl"), ".Lr5a_vf_mlp"], __th_55)
    __th_57 = cons([sym("ldr-x"), 0, 31, 56], __th_56)
    __th_58 = cons([sym("ldr-x"), 1, 31, 40], __th_57)
    __th_59 = cons([sym("cmp-r"), 0, 1], __th_58)
    __th_60 = cons([sym("bcond"), "hs", ".Lr5a_vf_ok"], __th_59)
    __th_61 = cons([sym("str-x"), 23, 31, 1088], __th_60)
    __th_62 = cons([sym("str-x"), 24, 31, 1096], __th_61)
    __th_63 = cons([sym("str-x"), 25, 31, 1104], __th_62)
    __th_64 = cons([sym("str-x"), 26, 31, 1112], __th_63)
    __th_65 = cons([sym("ldr-x"), 6, 31, 232], __th_64)
    __th_66 = cons([sym("str-x"), 6, 31, 1120], __th_65)
    __th_67 = cons([sym("ldr-b"), 6, 31, 240], __th_66)
    __th_68 = cons([sym("str-x"), 6, 31, 1128], __th_67)
    __th_69 = cons([sym("add-r-lsl"), 21, 0, 0, 2], __th_68)
    __th_70 = cons([sym("add-r-lsl"), 21, 20, 21, 2], __th_69)
    __th_71 = cons([sym("add-i"), 21, 21, 1456], __th_70)
    __th_72 = cons([sym("ldr-x"), 7, 31, 48], __th_71)
    __th_73 = cons([sym("ubfm"), 8, 7, 59, 58], __th_72)
    __th_74 = cons([sym("add-r-lsl"), 8, 8, 0, 4], __th_73)
    __th_75 = cons([sym("add-r"), 8, 8, 19], __th_74)
    __th_76 = cons([sym("str-x"), 8, 31, 64], __th_75)
    __th_77 = cons([sym("ubfm"), 8, 7, 58, 57], __th_76)
    __th_78 = cons([sym("ubfm"), 9, 7, 61, 60], __th_77)
    __th_79 = cons([sym("sub-r"), 8, 8, 9], __th_78)
    __th_80 = cons([sym("add-r-lsl"), 8, 8, 0, 3], __th_79)
    __th_81 = cons([sym("add-r"), 8, 8, 19], __th_80)
    __th_82 = cons([sym("str-x"), 8, 31, 72], __th_81)
    __th_83 = cons([sym("ubfm"), 8, 7, 58, 57], __th_82)
    __th_84 = cons([sym("ubfm"), 9, 7, 62, 61], __th_83)
    __th_85 = cons([sym("add-r"), 8, 8, 9], __th_84)
    __th_86 = cons([sym("add-r-lsl"), 8, 8, 0, 3], __th_85)
    __th_87 = cons([sym("add-r"), 8, 8, 19], __th_86)
    __th_88 = cons([sym("str-x"), 8, 31, 80], __th_87)
    __th_89 = cons([sym("ldr-x"), 11, 31, 16], __th_88)
    __th_90 = cons([sym("add-i"), 11, 11, 96], __th_89)
    __th_91 = cons([sym("add-r-lsl"), 11, 11, 0, 1], __th_90)
    __th_92 = cons([sym("ldr-h"), 7, 11, 0], __th_91)
    __th_93 = cons([sym("str-x"), 31, 31, 216], __th_92)
    __th_94 = cons([sym("str-x"), 31, 31, 224], __th_93)
    __th_95 = cons([sym("cbz"), 7, ".Lr5a_vf_ntdn"], __th_94)
    __th_96 = cons([sym("movz"), 1, 0, 0], __th_95)
    __th_97 = cons([sym("movz"), 6, 11, 0], __th_96)
    __th_98 = cons([sym("lbl"), ".Lr5a_vf_ntu"], __th_97)
    __th_99 = cons([sym("ubfm"), 8, 7, 0, 0], __th_98)
    __th_100 = cons([sym("cbz"), 8, ".Lr5a_vf_nt0"], __th_99)
    __th_101 = cons([sym("add-i"), 9, 31, 216], __th_100)
    __th_102 = cons([sym("str-rb"), 6, 9, 1, 0], __th_101)
    __th_103 = cons([sym("lbl"), ".Lr5a_vf_nt0"], __th_102)
    __th_104 = cons([sym("ubfm"), 7, 7, 1, 63], __th_103)
    __th_105 = cons([sym("add-i"), 1, 1, 1], __th_104)
    __th_106 = cons([sym("cbnz"), 7, ".Lr5a_vf_ntu"], __th_105)
    __th_107 = cons([sym("lbl"), ".Lr5a_vf_ntdn"], __th_106)
    __th_108 = cons([sym("ldr-b"), 0, 21, 2], __th_107)
    __th_109 = cons([sym("str-x"), 0, 31, 96], __th_108)
    __th_110 = cons([sym("str-x"), 31, 31, 104], __th_109)
    __th_111 = cons([sym("str-x"), 31, 31, 192], __th_110)
    __th_112 = cons([sym("str-x"), 31, 31, 200], __th_111)
    __th_113 = cons([sym("str-x"), 31, 31, 208], __th_112)
    __th_114 = cons([sym("ldr-b"), 1, 21, 1], __th_113)
    __th_115 = cons([sym("cbz"), 1, ".Lr5a_vf_nosk"], __th_114)
    __th_116 = cons([sym("str-x"), 31, 31, 216], __th_115)
    __th_117 = cons([sym("str-x"), 31, 31, 232], __th_116)
    __th_118 = cons([sym("cbnz"), 0, ".Lr5a_vf_recon"], __th_117)
    __th_119 = cons([sym("str-b"), 31, 31, 224], __th_118)
    __th_120 = cons([sym("str-b"), 31, 31, 240], __th_119)
    __th_121 = cons([sym("b"), ".Lr5a_vf_recon"], __th_120)
    __th_122 = cons([sym("lbl"), ".Lr5a_vf_nosk"], __th_121)
    __th_123 = cons([sym("ldr-b"), 0, 21, 0], __th_122)
    __th_124 = cons([sym("ubfm"), 0, 0, 0, 1], __th_123)
    __th_125 = cons([sym("add-r-lsl"), 1, 0, 0, 1], __th_124)
    __th_126 = cons([sym("ubfm"), 1, 1, 62, 61], __th_125)
    __th_127 = cons([sym("add-r"), 1, 20, 1], __th_126)
    __th_128 = cons([sym("add-i"), 1, 1, 1408], __th_127)
    __th_129 = cons([sym("str-x"), 1, 31, 88], __th_128)
    __th_130 = cons([sym("ldr-x"), 0, 31, 96], __th_129)
    __th_131 = cons([sym("cbnz"), 0, ".Lr5a_vf_ystart"], __th_130)
    __th_132 = cons([sym("movz"), 0, 24, 0], __th_131)
    __th_133 = cons([sym("str-x"), 0, 31, 144], __th_132)
    __th_134 = cons([sym("movz"), 8, 0, 0], __th_133)
    __th_135 = cons([sym("str-x"), 8, 31, 112], __th_134)
    __th_136 = cons([sym("add-i"), 10, 20, 264], __th_135)
    __th_137 = cons([sym("add-i"), 0, 31, 160], __th_136)
    __th_138 = cons([sym("str-x"), 0, 31, 120], __th_137)
    __th_139 = cons([sym("ldr-h"), 0, 1, 4], __th_138)
    __th_140 = cons([sym("str-x"), 0, 31, 128], __th_139)
    __th_141 = cons([sym("ldr-h"), 0, 1, 6], __th_140)
    __th_142 = cons([sym("str-x"), 0, 31, 136], __th_141)
    __th_143 = cons([sym("ldr-b"), 9, 31, 224], __th_142)
    __th_144 = cons([sym("ldr-b"), 2, 31, 240], __th_143)
    __th_145 = cons([sym("add-r"), 9, 9, 2], __th_144)
    __th_146 = cons([sym("b"), ".Lr5a_vf_dec"], __th_145)
    __th_147 = cons([sym("lbl"), ".Lr5a_vf_bret"], __th_146)
    __th_148 = cons([sym("ldr-x"), 0, 31, 144], __th_147)
    __th_149 = cons([sym("cmp-i"), 0, 24], __th_148)
    __th_150 = cons([sym("bcond"), "ne", ".Lr5a_vf_fyuv"], __th_149)
    __th_151 = cons([sym("movz"), 6, 0, 0], __th_150)
    __th_152 = cons([sym("cbz"), 8, ".Lr5a_vf_y20"], __th_151)
    __th_153 = cons([sym("movz"), 6, 11, 0], __th_152)
    __th_154 = cons([sym("lbl"), ".Lr5a_vf_y20"], __th_153)
    __th_155 = cons([sym("str-b"), 6, 31, 224], __th_154)
    __th_156 = cons([sym("str-b"), 6, 31, 240], __th_155)
    __th_157 = cons([sym("cbz"), 8, ".Lr5a_vf_ystart"], __th_156)
    __th_158 = cons([sym("movz"), 0, 1, 0], __th_157)
    __th_159 = cons([sym("str-x"), 0, 31, 104], __th_158)
    __th_160 = xa_r5a_vp8_wht(__th_159)
    __th_161 = cons([sym("lbl"), ".Lr5a_vf_ystart"], __th_160)
    __th_162 = cons([sym("ldr-x"), 6, 31, 88], __th_161)
    __th_163 = cons([sym("ldr-x"), 7, 31, 96], __th_162)
    __th_164 = cons([sym("movz"), 1, 1, 0], __th_163)
    __th_165 = cons([sym("mov-rr"), 10, 20], __th_164)
    __th_166 = cons([sym("cbz"), 7, ".Lr5a_vf_ysa"], __th_165)
    __th_167 = cons([sym("movz"), 1, 0, 0], __th_166)
    __th_168 = cons([sym("add-i"), 10, 20, 792], __th_167)
    __th_169 = cons([sym("lbl"), ".Lr5a_vf_ysa"], __th_168)
    __th_170 = cons([sym("str-x"), 1, 31, 112], __th_169)
    __th_171 = cons([sym("ldr-h"), 1, 6, 0], __th_170)
    __th_172 = cons([sym("str-x"), 1, 31, 128], __th_171)
    __th_173 = cons([sym("ldr-h"), 1, 6, 2], __th_172)
    __th_174 = cons([sym("str-x"), 1, 31, 136], __th_173)
    __th_175 = cons([sym("str-x"), 31, 31, 144], __th_174)
    __th_176 = cons([sym("lbl"), ".Lr5a_vf_blp"], __th_175)
    __th_177 = cons([sym("ldr-x"), 0, 31, 144], __th_176)
    __th_178 = cons([sym("cmp-i"), 0, 24], __th_177)
    __th_179 = cons([sym("bcond"), "hs", ".Lr5a_vf_recon"], __th_178)
    __th_180 = cons([sym("cmp-i"), 0, 16], __th_179)
    __th_181 = cons([sym("bcond"), "ne", ".Lr5a_vf_bctx"], __th_180)
    __th_182 = cons([sym("ldr-x"), 6, 31, 88], __th_181)
    __th_183 = cons([sym("str-x"), 31, 31, 112], __th_182)
    __th_184 = cons([sym("add-i"), 10, 20, 528], __th_183)
    __th_185 = cons([sym("ldr-h"), 1, 6, 8], __th_184)
    __th_186 = cons([sym("str-x"), 1, 31, 128], __th_185)
    __th_187 = cons([sym("ldr-h"), 1, 6, 10], __th_186)
    __th_188 = cons([sym("str-x"), 1, 31, 136], __th_187)
    __th_189 = cons([sym("lbl"), ".Lr5a_vf_bctx"], __th_188)
    __th_190 = cons([sym("add-i"), 6, 31, 256], __th_189)
    __th_191 = cons([sym("add-r-lsl"), 6, 6, 0, 5], __th_190)
    __th_192 = cons([sym("str-x"), 6, 31, 120], __th_191)
    __th_193 = cons([sym("add-i"), 6, 20, 1344], __th_192)
    __th_194 = cons([sym("ldr-rb"), 6, 6, 0, 0], __th_193)
    __th_195 = cons([sym("str-x"), 6, 31, 152], __th_194)
    __th_196 = cons([sym("ubfm"), 1, 6, 0, 3], __th_195)
    __th_197 = cons([sym("add-i"), 7, 31, 216], __th_196)
    __th_198 = cons([sym("ldr-rb"), 9, 7, 1, 0], __th_197)
    __th_199 = cons([sym("ubfm"), 1, 6, 4, 7], __th_198)
    __th_200 = cons([sym("add-i"), 7, 31, 232], __th_199)
    __th_201 = cons([sym("ldr-rb"), 7, 7, 1, 0], __th_200)
    __th_202 = cons([sym("add-r"), 9, 9, 7], __th_201)
    __th_203 = cons([sym("ldr-x"), 8, 31, 112], __th_202)
    __th_204 = cons([sym("b"), ".Lr5a_vf_dec"], __th_203)
    __th_205 = cons([sym("lbl"), ".Lr5a_vf_fyuv"], __th_204)
    __th_206 = cons([sym("add-i"), 6, 31, 192], __th_205)
    __th_207 = cons([sym("str-rb"), 8, 6, 0, 0], __th_206)
    __th_208 = cons([sym("ldr-x"), 7, 31, 112], __th_207)
    __th_209 = cons([sym("movz"), 11, 0, 0], __th_208)
    __th_210 = cons([sym("cmp-r"), 8, 7], __th_209)
    __th_211 = cons([sym("bcond"), "le", ".Lr5a_vf_fn0"], __th_210)
    __th_212 = cons([sym("movz"), 11, 11, 0], __th_211)
    __th_213 = cons([sym("cmp-i"), 8, 1], __th_212)
    __th_214 = cons([sym("bcond"), "gt", ".Lr5a_vf_fshz"], __th_213)
    __th_215 = cons([sym("ldr-x"), 6, 31, 120], __th_214)
    __th_216 = cons([sym("ldr-h"), 6, 6, 0], __th_215)
    __th_217 = cons([sym("cbz"), 6, ".Lr5a_vf_fn0"], __th_216)
    __th_218 = cons([sym("lbl"), ".Lr5a_vf_fshz"], __th_217)
    __th_219 = cons([sym("ldr-x"), 2, 31, 104], __th_218)
    __th_220 = cons([sym("movz"), 6, 2, 0], __th_219)
    __th_221 = cons([sym("orr-r"), 2, 2, 6], __th_220)
    __th_222 = cons([sym("str-x"), 2, 31, 104], __th_221)
    __th_223 = cons([sym("lbl"), ".Lr5a_vf_fn0"], __th_222)
    __th_224 = cons([sym("ldr-x"), 6, 31, 152], __th_223)
    __th_225 = cons([sym("ubfm"), 1, 6, 0, 3], __th_224)
    __th_226 = cons([sym("add-i"), 7, 31, 216], __th_225)
    __th_227 = cons([sym("str-rb"), 11, 7, 1, 0], __th_226)
    __th_228 = cons([sym("ubfm"), 1, 6, 4, 7], __th_227)
    __th_229 = cons([sym("add-i"), 7, 31, 232], __th_228)
    __th_230 = cons([sym("str-rb"), 11, 7, 1, 0], __th_229)
    __th_231 = cons([sym("add-i"), 0, 0, 1], __th_230)
    __th_232 = cons([sym("str-x"), 0, 31, 144], __th_231)
    __th_233 = cons([sym("b"), ".Lr5a_vf_blp"], __th_232)
    __th_234 = cons([sym("lbl"), ".Lr5a_vf_mbdn"], __th_233)
    __th_235 = cons([sym("movz"), 7, 0, 0], __th_234)
    __th_236 = cons([sym("movz"), 1, 0, 0], __th_235)
    __th_237 = cons([sym("add-i"), 6, 31, 216], __th_236)
    __th_238 = cons([sym("lbl"), ".Lr5a_vf_pkt"], __th_237)
    __th_239 = cons([sym("ldr-rb"), 8, 6, 1, 0], __th_238)
    __th_240 = cons([sym("cbz"), 8, ".Lr5a_vf_pkt0"], __th_239)
    __th_241 = cons([sym("movz"), 9, 1, 0], __th_240)
    __th_242 = cons([sym("lslv"), 9, 9, 1], __th_241)
    __th_243 = cons([sym("orr-r"), 7, 7, 9], __th_242)
    __th_244 = cons([sym("lbl"), ".Lr5a_vf_pkt0"], __th_243)
    __th_245 = cons([sym("add-i"), 1, 1, 1], __th_244)
    __th_246 = cons([sym("cmp-i"), 1, 9], __th_245)
    __th_247 = cons([sym("bcond"), "lo", ".Lr5a_vf_pkt"], __th_246)
    __th_248 = cons([sym("ldr-x"), 0, 31, 56], __th_247)
    __th_249 = cons([sym("ldr-x"), 11, 31, 16], __th_248)
    __th_250 = cons([sym("add-i"), 11, 11, 96], __th_249)
    __th_251 = cons([sym("add-r-lsl"), 11, 11, 0, 1], __th_250)
    __th_252 = cons([sym("str-h"), 7, 11, 0], __th_251)
    __th_253 = cons([sym("ldr-b"), 2, 21, 0], __th_252)
    __th_254 = cons([sym("ubfm"), 2, 2, 0, 1], __th_253)
    __th_255 = cons([sym("ldr-x"), 6, 31, 96], __th_254)
    __th_256 = cons([sym("add-r-lsl"), 2, 6, 2, 1], __th_255)
    __th_257 = cons([sym("ldr-x"), 11, 31, 16], __th_256)
    __th_258 = cons([sym("add-i"), 11, 11, 64], __th_257)
    __th_259 = cons([sym("ldr-rw"), 2, 11, 2, 1], __th_258)
    __th_260 = cons([sym("cbnz"), 6, ".Lr5a_vf_lfst"], __th_259)
    __th_261 = cons([sym("ldr-b"), 7, 21, 1], __th_260)
    __th_262 = cons([sym("cbnz"), 7, ".Lr5a_vf_lfsk"], __th_261)
    __th_263 = cons([sym("ldr-x"), 7, 31, 104], __th_262)
    __th_264 = cons([sym("ubfm"), 7, 7, 1, 1], __th_263)
    __th_265 = cons([sym("cbnz"), 7, ".Lr5a_vf_lfst"], __th_264)
    __th_266 = cons([sym("lbl"), ".Lr5a_vf_lfsk"], __th_265)
    __th_267 = cons([sym("movz"), 7, 256, 1], __th_266)
    __th_268 = cons([sym("orr-r"), 2, 2, 7], __th_267)
    __th_269 = cons([sym("lbl"), ".Lr5a_vf_lfst"], __th_268)
    __th_270 = cons([sym("ldr-x"), 11, 31, 24], __th_269)
    __th_271 = cons([sym("str-rw"), 2, 11, 0, 1], __th_270)
    __th_272 = cons([sym("add-i"), 0, 0, 1], __th_271)
    __th_273 = cons([sym("str-x"), 0, 31, 56], __th_272)
    __th_274 = cons([sym("b"), ".Lr5a_vf_mlp"], __th_273)
    __th_275 = cons([sym("lbl"), ".Lr5a_vf_eof"], __th_274)
    __th_276 = cons([sym("ldr-x"), 23, 31, 1088], __th_275)
    __th_277 = cons([sym("ldr-x"), 24, 31, 1096], __th_276)
    __th_278 = cons([sym("ldr-x"), 25, 31, 1104], __th_277)
    __th_279 = cons([sym("ldr-x"), 26, 31, 1112], __th_278)
    __th_280 = cons([sym("ldr-x"), 6, 31, 1120], __th_279)
    __th_281 = cons([sym("str-x"), 6, 31, 232], __th_280)
    __th_282 = cons([sym("ldr-x"), 6, 31, 1128], __th_281)
    __th_283 = cons([sym("str-b"), 6, 31, 240], __th_282)
    __th_284 = cons([sym("movz"), 7, 2, 0], __th_283)
    __th_285 = cons([sym("b"), ".Lr5a_vf_fin"], __th_284)
    __th_286 = cons([sym("lbl"), ".Lr5a_vf_ok"], __th_285)
    __th_287 = cons([sym("movz"), 7, 1, 0], __th_286)
    __th_288 = cons([sym("lbl"), ".Lr5a_vf_fin"], __th_287)
    __th_289 = cons([sym("movn"), 1, 6, 0], __th_288)
    __th_290 = cons([sym("cmp-r"), 26, 1], __th_289)
    __th_291 = cons([sym("bcond"), "ge", ".Lr5a_vf_sho"], __th_290)
    __th_292 = cons([sym("movz"), 24, 0, 0], __th_291)
    __th_293 = cons([sym("b"), ".Lr5a_vf_shod"], __th_292)
    __th_294 = cons([sym("lbl"), ".Lr5a_vf_sho"], __th_293)
    __th_295 = cons([sym("movz"), 1, 56, 0], __th_294)
    __th_296 = cons([sym("sub-r"), 1, 1, 26], __th_295)
    __th_297 = cons([sym("lsrv"), 24, 24, 1], __th_296)
    __th_298 = cons([sym("lbl"), ".Lr5a_vf_shod"], __th_297)
    __th_299 = cons([sym("movz"), 6, 0, 0], __th_298)
    __th_300 = cons([sym("movz"), 1, 0, 0], __th_299)
    __th_301 = cons([sym("add-i"), 8, 31, 232], __th_300)
    __th_302 = cons([sym("lbl"), ".Lr5a_vf_pkl"], __th_301)
    __th_303 = cons([sym("ldr-rb"), 9, 8, 1, 0], __th_302)
    __th_304 = cons([sym("cbz"), 9, ".Lr5a_vf_pkl0"], __th_303)
    __th_305 = cons([sym("movz"), 10, 1, 0], __th_304)
    __th_306 = cons([sym("lslv"), 10, 10, 1], __th_305)
    __th_307 = cons([sym("orr-r"), 6, 6, 10], __th_306)
    __th_308 = cons([sym("lbl"), ".Lr5a_vf_pkl0"], __th_307)
    __th_309 = cons([sym("add-i"), 1, 1, 1], __th_308)
    __th_310 = cons([sym("cmp-i"), 1, 9], __th_309)
    __th_311 = cons([sym("bcond"), "lo", ".Lr5a_vf_pkl"], __th_310)
    __th_312 = cons([sym("ldr-x"), 11, 31, 16], __th_311)
    __th_313 = cons([sym("ldr-x"), 2, 31, 0], __th_312)
    __th_314 = cons([sym("sub-r"), 23, 23, 2], __th_313)
    __th_315 = cons([sym("add-i"), 25, 25, 1], __th_314)
    __th_316 = cons([sym("str-x"), 23, 11, 0], __th_315)
    __th_317 = cons([sym("str-x"), 24, 11, 8], __th_316)
    __th_318 = cons([sym("str-x"), 25, 11, 16], __th_317)
    __th_319 = cons([sym("str-x"), 26, 11, 24], __th_318)
    __th_320 = cons([sym("ldr-x"), 0, 31, 56], __th_319)
    __th_321 = cons([sym("str-x"), 0, 11, 40], __th_320)
    __th_322 = cons([sym("str-x"), 6, 11, 48], __th_321)
    __th_323 = cons([sym("str-x"), 7, 11, 56], __th_322)
    __th_324 = cons([sym("ldr-x"), 19, 31, 1136], __th_323)
    __th_325 = cons([sym("ldr-x"), 20, 31, 1144], __th_324)
    __th_326 = cons([sym("ldr-x"), 21, 31, 1152], __th_325)
    __th_327 = cons([sym("ldr-x"), 22, 31, 1160], __th_326)
    __th_328 = cons([sym("ldr-x"), 23, 31, 1168], __th_327)
    __th_329 = cons([sym("ldr-x"), 24, 31, 1176], __th_328)
    __th_330 = cons([sym("ldr-x"), 25, 31, 1184], __th_329)
    __th_331 = cons([sym("ldr-x"), 26, 31, 1192], __th_330)
    __th_332 = cons([sym("ldr-x"), 27, 31, 1200], __th_331)
    __th_333 = cons([sym("ldr-x"), 30, 31, 1208], __th_332)
    __th_334 = cons([sym("add-i"), 31, 31, 1216], __th_333)
    __th_335 = cons([sym("movz"), 0, 1, 0], __th_334)
    __th_336 = cons([sym("b"), ".Lr5l_exit"], __th_335)
    __th_337 = xa_r5a_vp8_dec_blk(__th_336)
    __th_338 = xa_r5a_vp8_recon(__th_337)
    __th_339 = xa_r5a_vp8_idct_one(__th_338)
    __th_340 = xa_r5a_vp8_pred_sq(__th_339)
    __th_341 = xa_r5a_vp8_pred4x4_a(__th_340)
    return xa_r5a_vp8_pred4x4_b(__th_341)

