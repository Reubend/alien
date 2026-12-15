# [Alien pure view (python) | 19 fns, 0 structs | 0 effectful]
from __future__ import annotations
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
def al_truthy(x): return x is not None and x is not False  # only nil is false (0, "", [] are true)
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

# Shared NEON BT.601 RGB->YCbCr 4-pixel helper (R=v3, G=v4, B=v5 8h -> Y=v28, Cb=v29, Cr=v30 8h).
# Hoisted constants: v20=19595, v21=38470, v22=7471, v23=-27439, v24=32768, v25=8421375, v26=-11059, v27=-21709, v31=-5329.
# local
def xa_r5a_ycc4_half(is_hi, a):
    uop = (1863361536 if al_truthy(is_hi) else 789619712)
    nop = (1314998272 if al_truthy(is_hi) else 241256448)
    __th_1 = a
    __th_2 = cons(xa_r4a_r2(uop, 16, 3), __th_1)
    __th_3 = cons(xa_r4a_r2(uop, 17, 4), __th_2)
    __th_4 = cons(xa_r4a_r2(uop, 18, 5), __th_3)
    __th_5 = cons([sym("v-mov"), 19, 24], __th_4)
    __th_6 = cons(xa_r4a_r3(1319146496, 19, 16, 20), __th_5)
    __th_7 = cons(xa_r4a_r3(1319146496, 19, 17, 21), __th_6)
    __th_8 = cons(xa_r4a_r3(1319146496, 19, 18, 22), __th_7)
    __th_9 = cons(xa_r4a_r2(1328546816, 19, 19), __th_8)
    __th_10 = cons(xa_r4a_r2(nop, 28, 19), __th_9)
    __th_11 = cons([sym("v-mov"), 19, 25], __th_10)
    __th_12 = cons(xa_r4a_r3(1319146496, 19, 16, 26), __th_11)
    __th_13 = cons(xa_r4a_r3(1319146496, 19, 17, 27), __th_12)
    __th_14 = cons(xa_r4a_r3(1319146496, 19, 18, 24), __th_13)
    __th_15 = cons(xa_r4a_r2(1328546816, 19, 19), __th_14)
    __th_16 = cons(xa_r4a_r2(nop, 29, 19), __th_15)
    __th_17 = cons([sym("v-mov"), 19, 25], __th_16)
    __th_18 = cons(xa_r4a_r3(1319146496, 19, 16, 24), __th_17)
    __th_19 = cons(xa_r4a_r3(1319146496, 19, 17, 23), __th_18)
    __th_20 = cons(xa_r4a_r3(1319146496, 19, 18, 31), __th_19)
    __th_21 = cons(xa_r4a_r2(1328546816, 19, 19), __th_20)
    return cons(xa_r4a_r2(nop, 30, 19), __th_21)

# Shared NEON RGB->YCbCr 8-pixel half-step from (v0=R, v1=G, v2=B 16b) -> v6=Y(16b), v7=Cb(16b), [sp+cr-off]=Cr(8b).
# local
def xa_r5a_ycc_row8(is_hi, cr_off, a):
    uop = (1862837248 if al_truthy(is_hi) else 789095424)
    qop = (1847666688 if al_truthy(is_hi) else 773924864)
    __th_1 = xa_r5a_ycc4_half(True, xa_r5a_ycc4_half(None, (
        lambda __th_1:
            (
                lambda __th_2:
                    (lambda __th_3: cons(xa_r4a_r2(uop, 5, 2), __th_3))(cons(xa_r4a_r2(uop, 4, 1), __th_2))
            )(cons(xa_r4a_r2(uop, 3, 0), __th_1))
    )(a)))
    __th_2 = cons(xa_r4a_r2(qop, 6, 28), __th_1)
    __th_3 = cons(xa_r4a_r2(qop, 7, 29), __th_2)
    __th_4 = cons(xa_r4a_r2(773924864, 3, 30), __th_3)
    return cons([sym("str-d"), 3, 31, ((cr_off + 8) if al_truthy(is_hi) else cr_off)], __th_4)

# Hoist BT.601 RGB->YCbCr constants into v20..v27, v31.
# local
def xa_r5a_hoist_rgb_ycc(acc):
    __th_1 = acc
    __th_2 = xa_r5a_dup_s4_full(20, 19595, __th_1)
    __th_3 = xa_r5a_dup_s4_full(21, 38470, __th_2)
    __th_4 = xa_r5a_dup_s4_full(22, 7471, __th_3)
    __th_5 = xa_r5a_dup_s4_full(23, -27439, __th_4)
    __th_6 = xa_r5a_dup_s4_full(24, 32768, __th_5)
    __th_7 = xa_r5a_dup_s4_full(25, 8421375, __th_6)
    __th_8 = xa_r5a_dup_s4_full(26, -11059, __th_7)
    __th_9 = xa_r5a_dup_s4_full(27, -21709, __th_8)
    return xa_r5a_dup_s4_full(31, -5329, __th_9)

# Emit AArch64 NEON single-row color kernels: flt 9 bpp=3/4 (1:1 YCbCr->RGB24/RGBA32),
# flt 10 bpp=3/4 (4:2:0 fancy row YCbCr->RGB24/RGBA32), and flt 11 bpp=11 (RGB24->4:2:0 strip pair).
# Entry: x0=flt, x1=dp, x2=rp, x3=pp, x4=rb, x5=bpp, x15=fbm>>12. Uses only x0..x17, v0..v7, v16..v31!
# local
def xa_r5a_color_row_onto(acc):
    __th_1 = acc
    __th_2 = cons([sym("cmp-i"), 0, 9], __th_1)
    __th_3 = cons([sym("bcond"), "eq", ".Lr5a_c9"], __th_2)
    __th_4 = cons([sym("cmp-i"), 0, 11], __th_3)
    __th_5 = cons([sym("bcond"), "eq", ".Lr5a_c11"], __th_4)
    __th_6 = cons([sym("cmp-i"), 5, 3], __th_5)
    __th_7 = cons([sym("bcond"), "eq", ".Lr5a_c10r"], __th_6)
    __th_8 = cons([sym("cmp-i"), 5, 4], __th_7)
    __th_9 = cons([sym("bcond"), "ne", ".Lr5a_color"], __th_8)
    __th_10 = cons([sym("lbl"), ".Lr5a_c10r"], __th_9)
    __th_11 = cons([sym("add-i"), 8, 4, 1], __th_10)
    __th_12 = cons([sym("ubfm"), 8, 8, 1, 63], __th_11)
    __th_13 = cons([sym("cmp-i"), 8, 10], __th_12)
    __th_14 = cons([sym("bcond"), "lo", ".Lr5a_col_z"], __th_13)
    __th_15 = cons([sym("cmp-i"), 4, 20], __th_14)
    __th_16 = cons([sym("bcond"), "lo", ".Lr5a_col_z"], __th_15)
    __th_17 = cons([sym("sub-i"), 6, 8, 2], __th_16)
    __th_18 = cons([sym("ubfm"), 6, 6, 3, 63], __th_17)
    __th_19 = cons([sym("ubfm"), 6, 6, 60, 59], __th_18)
    __th_20 = cons([sym("sub-i"), 7, 4, 4], __th_19)
    __th_21 = cons([sym("ubfm"), 7, 7, 4, 63], __th_20)
    __th_22 = cons([sym("ubfm"), 7, 7, 60, 59], __th_21)
    __th_23 = cons([sym("cmp-r"), 7, 6], __th_22)
    __th_24 = cons([sym("bcond"), "hs", ".Lr5a_c10m"], __th_23)
    __th_25 = cons([sym("mov-rr"), 6, 7], __th_24)
    __th_26 = cons([sym("lbl"), ".Lr5a_c10m"], __th_25)
    __th_27 = cons([sym("cbz"), 6, ".Lr5a_col_z"], __th_26)
    __th_28 = cons([sym("add-r"), 9, 3, 8], __th_27)
    __th_29 = cons([sym("add-r"), 10, 9, 8], __th_28)
    __th_30 = cons([sym("add-r"), 11, 10, 8], __th_29)
    __th_31 = cons([sym("add-i"), 2, 2, 2], __th_30)
    __th_32 = cons([sym("mov-rr"), 12, 6], __th_31)
    __th_33 = cons([sym("cmp-i"), 5, 3], __th_32)
    __th_34 = cons([sym("bcond"), "eq", ".Lr5a_c10a3"], __th_33)
    __th_35 = cons([sym("add-i"), 1, 1, 8], __th_34)
    __th_36 = cons([sym("b"), ".Lr5a_c10h"], __th_35)
    __th_37 = cons([sym("lbl"), ".Lr5a_c10a3"], __th_36)
    __th_38 = cons([sym("add-i"), 1, 1, 6], __th_37)
    __th_39 = cons([sym("lbl"), ".Lr5a_c10h"], __th_38)
    __th_40 = xa_r5a_dup_s4_full(20, 91881, __th_39)
    __th_41 = xa_r5a_dup_s4_full(21, -22554, __th_40)
    __th_42 = xa_r5a_dup_s4_full(22, -46802, __th_41)
    __th_43 = xa_r5a_dup_s4_full(23, 116130, __th_42)
    __th_44 = xa_r5a_dup_s4_full(24, 32768, __th_43)
    __th_45 = cons([sym("movz"), 14, 128, 0], __th_44)
    __th_46 = cons(xa_r4a_r2(1308756992, 26, 14), __th_45)
    __th_47 = cons([sym("movz"), 14, 8, 0], __th_46)
    __th_48 = cons(xa_r4a_r2(1308756992, 27, 14), __th_47)
    __th_49 = cons([sym("movn"), 13, 0, 0], __th_48)
    __th_50 = cons([sym("movz"), 14, 255, 0], __th_49)
    __th_51 = cons(xa_r4a_r2(1308691456, 19, 14), __th_50)
    __th_52 = cons([sym("lbl"), ".Lr5a_c10lp"], __th_51)
    __th_53 = xa_r5a_fancy_ch(3, 9, 4, 5, True, __th_52)
    __th_54 = xa_r5a_fancy_ch(10, 11, 6, 7, True, __th_53)
    __th_55 = cons(xa_r4a_r2(1019282432, 0, 2), __th_54)
    __th_56 = cons(xa_r4a_r2(1862837248, 1, 0), __th_55)
    __th_57 = cons(xa_r4a_r2(789095424, 0, 0), __th_56)
    __th_58 = xa_r5a_jpeg_ycc8(0, 4, 6, __th_57)
    __th_59 = cons(xa_r4a_r2(773924864, 16, 28), __th_58)
    __th_60 = cons(xa_r4a_r2(773924864, 17, 29), __th_59)
    __th_61 = cons(xa_r4a_r2(773924864, 18, 30), __th_60)
    __th_62 = xa_r5a_jpeg_ycc8(1, 5, 7, __th_61)
    __th_63 = cons(xa_r4a_r2(1847666688, 16, 28), __th_62)
    __th_64 = cons(xa_r4a_r2(1847666688, 17, 29), __th_63)
    __th_65 = cons(xa_r4a_r2(1847666688, 18, 30), __th_64)
    __th_66 = cons([sym("cmp-i"), 5, 4], __th_65)
    __th_67 = cons([sym("bcond"), "eq", ".Lr5a_c10s4"], __th_66)
    __th_68 = cons([sym("raw-u32"), 1285505072], __th_67)
    __th_69 = cons([sym("b"), ".Lr5a_c10nx"], __th_68)
    __th_70 = cons([sym("lbl"), ".Lr5a_c10s4"], __th_69)
    __th_71 = cons([sym("raw-u32"), 1285488688], __th_70)
    __th_72 = cons([sym("lbl"), ".Lr5a_c10nx"], __th_71)
    __th_73 = cons([sym("add-i"), 3, 3, 8], __th_72)
    __th_74 = cons([sym("add-i"), 9, 9, 8], __th_73)
    __th_75 = cons([sym("add-i"), 10, 10, 8], __th_74)
    __th_76 = cons([sym("add-i"), 11, 11, 8], __th_75)
    __th_77 = cons([sym("sub-i"), 12, 12, 16], __th_76)
    __th_78 = cons([sym("cbnz"), 12, ".Lr5a_c10lp"], __th_77)
    __th_79 = cons([sym("mov-rr"), 0, 6], __th_78)
    __th_80 = cons([sym("b"), ".Lr5a_col_r"], __th_79)
    __th_81 = cons([sym("lbl"), ".Lr5a_c9"], __th_80)
    __th_82 = cons([sym("cmp-i"), 5, 3], __th_81)
    __th_83 = cons([sym("bcond"), "eq", ".Lr5a_c9ok"], __th_82)
    __th_84 = cons([sym("cmp-i"), 5, 4], __th_83)
    __th_85 = cons([sym("bcond"), "ne", ".Lr5a_col_z"], __th_84)
    __th_86 = cons([sym("lbl"), ".Lr5a_c9ok"], __th_85)
    __th_87 = cons([sym("ubfm"), 6, 4, 4, 63], __th_86)
    __th_88 = cons([sym("ubfm"), 6, 6, 60, 59], __th_87)
    __th_89 = cons([sym("cbz"), 6, ".Lr5a_col_z"], __th_88)
    __th_90 = cons([sym("add-r"), 9, 3, 4], __th_89)
    __th_91 = cons([sym("mov-rr"), 12, 6], __th_90)
    __th_92 = xa_r5a_dup_s4_full(20, 91881, __th_91)
    __th_93 = xa_r5a_dup_s4_full(21, -22554, __th_92)
    __th_94 = xa_r5a_dup_s4_full(22, -46802, __th_93)
    __th_95 = xa_r5a_dup_s4_full(23, 116130, __th_94)
    __th_96 = xa_r5a_dup_s4_full(24, 32768, __th_95)
    __th_97 = cons([sym("movz"), 14, 128, 0], __th_96)
    __th_98 = cons(xa_r4a_r2(1308756992, 26, 14), __th_97)
    __th_99 = cons([sym("movz"), 14, 255, 0], __th_98)
    __th_100 = cons(xa_r4a_r2(1308691456, 19, 14), __th_99)
    __th_101 = cons([sym("lbl"), ".Lr5a_c9lp"], __th_100)
    __th_102 = cons(xa_r4a_r2(1019282432, 0, 2), __th_101)
    __th_103 = cons(xa_r4a_r2(1862837248, 1, 0), __th_102)
    __th_104 = cons(xa_r4a_r2(789095424, 0, 0), __th_103)
    __th_105 = cons(xa_r4a_r2(1019282432, 4, 3), __th_104)
    __th_106 = cons(xa_r4a_r2(1862837248, 5, 4), __th_105)
    __th_107 = cons(xa_r4a_r2(789095424, 4, 4), __th_106)
    __th_108 = cons([sym("v-sub"), sym("h8"), 4, 4, 26], __th_107)
    __th_109 = cons([sym("v-sub"), sym("h8"), 5, 5, 26], __th_108)
    __th_110 = cons(xa_r4a_r2(1019282432, 6, 9), __th_109)
    __th_111 = cons(xa_r4a_r2(1862837248, 7, 6), __th_110)
    __th_112 = cons(xa_r4a_r2(789095424, 6, 6), __th_111)
    __th_113 = cons([sym("v-sub"), sym("h8"), 6, 6, 26], __th_112)
    __th_114 = cons([sym("v-sub"), sym("h8"), 7, 7, 26], __th_113)
    __th_115 = xa_r5a_jpeg_ycc8(0, 4, 6, __th_114)
    __th_116 = cons(xa_r4a_r2(773924864, 16, 28), __th_115)
    __th_117 = cons(xa_r4a_r2(773924864, 17, 29), __th_116)
    __th_118 = cons(xa_r4a_r2(773924864, 18, 30), __th_117)
    __th_119 = xa_r5a_jpeg_ycc8(1, 5, 7, __th_118)
    __th_120 = cons(xa_r4a_r2(1847666688, 16, 28), __th_119)
    __th_121 = cons(xa_r4a_r2(1847666688, 17, 29), __th_120)
    __th_122 = cons(xa_r4a_r2(1847666688, 18, 30), __th_121)
    __th_123 = cons([sym("cmp-i"), 5, 4], __th_122)
    __th_124 = cons([sym("bcond"), "eq", ".Lr5a_c9s4"], __th_123)
    __th_125 = cons([sym("raw-u32"), 1285505072], __th_124)
    __th_126 = cons([sym("b"), ".Lr5a_c9nx"], __th_125)
    __th_127 = cons([sym("lbl"), ".Lr5a_c9s4"], __th_126)
    __th_128 = cons([sym("raw-u32"), 1285488688], __th_127)
    __th_129 = cons([sym("lbl"), ".Lr5a_c9nx"], __th_128)
    __th_130 = cons([sym("sub-i"), 12, 12, 16], __th_129)
    __th_131 = cons([sym("cbnz"), 12, ".Lr5a_c9lp"], __th_130)
    __th_132 = cons([sym("mov-rr"), 0, 6], __th_131)
    return cons([sym("b"), ".Lr5a_col_r"], __th_132)

# Emit AArch64 NEON `flt 11 bpp=11` RGB24 -> 4:2:0 YCbCr strip pair (16px/iter, exact +1/+2 chroma bias).
# Entry: x1=y0p, x2=s0p, x3=s1p, x4=rb, x5=bpp, x15=fbm>>12 (bits 0..3=cr, bits 4..27=pw_s).
# local
def xa_r5a_color_rgb420_onto(acc):
    __th_1 = acc
    __th_2 = cons([sym("lbl"), ".Lr5a_c11"], __th_1)
    __th_3 = cons([sym("cmp-i"), 5, 11], __th_2)
    __th_4 = cons([sym("bcond"), "ne", ".Lr5a_col_z"], __th_3)
    __th_5 = cons([sym("ubfm"), 17, 4, 4, 63], __th_4)
    __th_6 = cons([sym("ubfm"), 17, 17, 60, 59], __th_5)
    __th_7 = cons([sym("cbz"), 17, ".Lr5a_col_z"], __th_6)
    __th_8 = cons([sym("sub-i"), 31, 31, 64], __th_7)
    __th_9 = cons([sym("ubfm"), 7, 15, 0, 3], __th_8)
    __th_10 = cons([sym("ubfm"), 8, 15, 4, 27], __th_9)
    __th_11 = cons([sym("add-r"), 9, 1, 8], __th_10)
    __th_12 = cons([sym("mul"), 10, 7, 8], __th_11)
    __th_13 = cons([sym("sub-r"), 10, 1, 10], __th_12)
    __th_14 = cons([sym("mul"), 11, 7, 8], __th_13)
    __th_15 = cons([sym("sub-r"), 10, 10, 11], __th_14)
    __th_16 = cons([sym("add-r-lsl"), 10, 10, 8, 4], __th_15)
    __th_17 = cons([sym("ubfm"), 11, 8, 1, 63], __th_16)
    __th_18 = cons([sym("mul"), 11, 7, 11], __th_17)
    __th_19 = cons([sym("add-r"), 10, 10, 11], __th_18)
    __th_20 = cons([sym("add-r-lsl"), 11, 10, 8, 2], __th_19)
    __th_21 = xa_r5a_hoist_rgb_ycc(__th_20)
    __th_22 = cons([sym("mov-rr"), 12, 17], __th_21)
    __th_23 = cons([sym("lbl"), ".Lr5a_c11lp"], __th_22)
    __th_24 = cons([sym("mov-rr"), 6, 2], __th_23)
    __th_25 = cons([sym("raw-u32"), 1279279296], __th_24)
    __th_26 = xa_r5a_ycc_row8(None, 16, __th_25)
    __th_27 = xa_r5a_ycc_row8(True, 16, __th_26)
    __th_28 = cons([sym("str-q"), 6, 1, 0], __th_27)
    __th_29 = cons([sym("str-q"), 7, 31, 0], __th_28)
    __th_30 = cons([sym("mov-rr"), 6, 3], __th_29)
    __th_31 = cons([sym("raw-u32"), 1279279296], __th_30)
    __th_32 = xa_r5a_ycc_row8(None, 48, __th_31)
    __th_33 = xa_r5a_ycc_row8(True, 48, __th_32)
    __th_34 = cons([sym("str-q"), 6, 9, 0], __th_33)
    __th_35 = cons([sym("str-q"), 7, 31, 32], __th_34)
    __th_36 = cons([sym("movz"), 13, 0, 0], __th_35)
    __th_37 = cons([sym("lbl"), ".Lr5a_c11c"], __th_36)
    __th_38 = cons([sym("add-i"), 14, 31, 0], __th_37)
    __th_39 = cons([sym("add-r-lsl"), 14, 14, 13, 1], __th_38)
    __th_40 = cons([sym("ldr-b"), 0, 14, 0], __th_39)
    __th_41 = cons([sym("ldr-b"), 15, 14, 1], __th_40)
    __th_42 = cons([sym("add-r"), 0, 0, 15], __th_41)
    __th_43 = cons([sym("ldr-b"), 15, 14, 32], __th_42)
    __th_44 = cons([sym("add-r"), 0, 0, 15], __th_43)
    __th_45 = cons([sym("ldr-b"), 15, 14, 33], __th_44)
    __th_46 = cons([sym("add-r"), 0, 0, 15], __th_45)
    __th_47 = cons([sym("ubfm"), 15, 13, 0, 0], __th_46)
    __th_48 = cons([sym("add-i"), 15, 15, 1], __th_47)
    __th_49 = cons([sym("add-r"), 0, 0, 15], __th_48)
    __th_50 = cons([sym("ubfm"), 0, 0, 2, 63], __th_49)
    __th_51 = cons([sym("str-rb"), 0, 10, 13, 0], __th_50)
    __th_52 = cons([sym("ldr-b"), 0, 14, 16], __th_51)
    __th_53 = cons([sym("ldr-b"), 15, 14, 17], __th_52)
    __th_54 = cons([sym("add-r"), 0, 0, 15], __th_53)
    __th_55 = cons([sym("ldr-b"), 15, 14, 48], __th_54)
    __th_56 = cons([sym("add-r"), 0, 0, 15], __th_55)
    __th_57 = cons([sym("ldr-b"), 15, 14, 49], __th_56)
    __th_58 = cons([sym("add-r"), 0, 0, 15], __th_57)
    __th_59 = cons([sym("ubfm"), 15, 13, 0, 0], __th_58)
    __th_60 = cons([sym("add-i"), 15, 15, 1], __th_59)
    __th_61 = cons([sym("add-r"), 0, 0, 15], __th_60)
    __th_62 = cons([sym("ubfm"), 0, 0, 2, 63], __th_61)
    __th_63 = cons([sym("str-rb"), 0, 11, 13, 0], __th_62)
    __th_64 = cons([sym("add-i"), 13, 13, 1], __th_63)
    __th_65 = cons([sym("cmp-i"), 13, 8], __th_64)
    __th_66 = cons([sym("bcond"), "lo", ".Lr5a_c11c"], __th_65)
    __th_67 = cons([sym("add-i"), 1, 1, 16], __th_66)
    __th_68 = cons([sym("add-i"), 9, 9, 16], __th_67)
    __th_69 = cons([sym("add-i"), 2, 2, 48], __th_68)
    __th_70 = cons([sym("add-i"), 3, 3, 48], __th_69)
    __th_71 = cons([sym("add-i"), 10, 10, 8], __th_70)
    __th_72 = cons([sym("add-i"), 11, 11, 8], __th_71)
    __th_73 = cons([sym("sub-i"), 12, 12, 16], __th_72)
    __th_74 = cons([sym("cbnz"), 12, ".Lr5a_c11lp"], __th_73)
    __th_75 = cons([sym("add-i"), 31, 31, 64], __th_74)
    __th_76 = cons([sym("mov-rr"), 0, 17], __th_75)
    return cons([sym("b"), ".Lr5a_col_r"], __th_76)

# Helper: emit AArch64 block address & table setup for flt=16 modes 0..3 (4:2:0 1/1..1/8), 4 (4:4:4), 5 (4:2:2), 6 (Gray).
# local
def xa_r5a_jdec_blk_addr(acc):
    __th_1 = acc
    __th_2 = cons([sym("lbl"), ".Lr5a_jdb_lp"], __th_1)
    __th_3 = cons([sym("ldr-x"), 1, 31, 512], __th_2)
    __th_4 = cons([sym("ldr-x"), 7, 31, 616], __th_3)
    __th_5 = cons([sym("ldr-x"), 9, 31, 744], __th_4)
    __th_6 = cons([sym("cmp-i"), 9, 4], __th_5)
    __th_7 = cons([sym("bcond"), "hs", ".Lr5a_jdb_ext"], __th_6)
    __th_8 = cons([sym("cmp-i"), 7, 4], __th_7)
    __th_9 = cons([sym("bcond"), "hs", ".Lr5a_jdb_c"], __th_8)
    __th_10 = cons([sym("movz"), 10, 4, 0], __th_9)
    __th_11 = cons([sym("sub-r"), 10, 10, 9], __th_10)
    __th_12 = cons([sym("lslv"), 0, 26, 10], __th_11)
    __th_13 = cons([sym("add-r"), 6, 19, 0], __th_12)
    __th_14 = cons([sym("sub-i"), 10, 10, 1], __th_13)
    __th_15 = cons([sym("movz"), 2, 1, 0], __th_14)
    __th_16 = cons([sym("lslv"), 2, 2, 10], __th_15)
    __th_17 = cons([sym("str-x"), 2, 31, 752], __th_16)
    __th_18 = cons([sym("ubfm"), 2, 7, 0, 0], __th_17)
    __th_19 = cons([sym("lslv"), 2, 2, 10], __th_18)
    __th_20 = cons([sym("add-r"), 6, 6, 2], __th_19)
    __th_21 = cons([sym("cmp-i"), 7, 2], __th_20)
    __th_22 = cons([sym("bcond"), "lo", ".Lr5a_jdb_y0"], __th_21)
    __th_23 = cons([sym("lslv"), 2, 1, 10], __th_22)
    __th_24 = cons([sym("add-r"), 6, 6, 2], __th_23)
    __th_25 = cons([sym("lbl"), ".Lr5a_jdb_y0"], __th_24)
    __th_26 = cons([sym("str-x"), 6, 31, 632], __th_25)
    __th_27 = cons([sym("str-x"), 1, 31, 640], __th_26)
    __th_28 = cons([sym("movz"), 2, 0, 0], __th_27)
    __th_29 = cons([sym("str-x"), 2, 31, 624], __th_28)
    __th_30 = cons([sym("add-i12"), 2, 21, 4], __th_29)
    __th_31 = cons([sym("str-x"), 2, 31, 648], __th_30)
    __th_32 = cons([sym("str-x"), 21, 31, 656], __th_31)
    __th_33 = cons([sym("add-i12"), 2, 21, 4], __th_32)
    __th_34 = cons([sym("add-i"), 2, 2, 512], __th_33)
    __th_35 = cons([sym("str-x"), 2, 31, 664], __th_34)
    __th_36 = cons([sym("b"), ".Lr5a_jdb_go"], __th_35)
    __th_37 = cons([sym("lbl"), ".Lr5a_jdb_ext"], __th_36)
    __th_38 = cons([sym("movz"), 2, 8, 0], __th_37)
    __th_39 = cons([sym("str-x"), 2, 31, 752], __th_38)
    __th_40 = cons([sym("cmp-i"), 9, 5], __th_39)
    __th_41 = cons([sym("bcond"), "eq", ".Lr5a_jdb_m5"], __th_40)
    __th_42 = cons([sym("add-r-lsl"), 6, 19, 26, 3], __th_41)
    __th_43 = cons([sym("cbz"), 7, ".Lr5a_jdb_y0"], __th_42)
    __th_44 = cons([sym("add-r-lsl"), 6, 6, 1, 3], __th_43)
    __th_45 = cons([sym("cmp-i"), 7, 1], __th_44)
    __th_46 = cons([sym("bcond"), "eq", ".Lr5a_jdb_m41"], __th_45)
    __th_47 = cons([sym("add-r"), 6, 6, 1], __th_46)
    __th_48 = cons([sym("lbl"), ".Lr5a_jdb_m41"], __th_47)
    __th_49 = cons([sym("add-r"), 1, 1, 1], __th_48)
    __th_50 = cons([sym("add-i"), 7, 7, 3], __th_49)
    __th_51 = cons([sym("b"), ".Lr5a_jdb_c2"], __th_50)
    __th_52 = cons([sym("lbl"), ".Lr5a_jdb_m5"], __th_51)
    __th_53 = cons([sym("cmp-i"), 7, 2], __th_52)
    __th_54 = cons([sym("bcond"), "hs", ".Lr5a_jdb_m5c"], __th_53)
    __th_55 = cons([sym("add-r-lsl"), 6, 19, 26, 4], __th_54)
    __th_56 = cons([sym("add-r-lsl"), 6, 6, 7, 3], __th_55)
    __th_57 = cons([sym("b"), ".Lr5a_jdb_y0"], __th_56)
    __th_58 = cons([sym("lbl"), ".Lr5a_jdb_m5c"], __th_57)
    __th_59 = cons([sym("add-r-lsl"), 6, 19, 26, 3], __th_58)
    __th_60 = cons([sym("add-r-lsl"), 6, 6, 1, 3], __th_59)
    __th_61 = cons([sym("cmp-i"), 7, 2], __th_60)
    __th_62 = cons([sym("bcond"), "eq", ".Lr5a_jdb_m51"], __th_61)
    __th_63 = cons([sym("add-r-lsl"), 6, 6, 1, 2], __th_62)
    __th_64 = cons([sym("lbl"), ".Lr5a_jdb_m51"], __th_63)
    __th_65 = cons([sym("ubfm"), 1, 1, 1, 63], __th_64)
    __th_66 = cons([sym("add-i"), 7, 7, 2], __th_65)
    __th_67 = cons([sym("b"), ".Lr5a_jdb_c2"], __th_66)
    __th_68 = cons([sym("lbl"), ".Lr5a_jdb_c"], __th_67)
    __th_69 = cons([sym("cbnz"), 9, ".Lr5a_jdb_cs"], __th_68)
    __th_70 = cons([sym("add-r-lsl"), 6, 19, 26, 3], __th_69)
    __th_71 = cons([sym("add-r-lsl"), 6, 6, 1, 4], __th_70)
    __th_72 = cons([sym("cmp-i"), 7, 4], __th_71)
    __th_73 = cons([sym("bcond"), "eq", ".Lr5a_jdb_cb"], __th_72)
    __th_74 = cons([sym("add-r-lsl"), 6, 6, 1, 2], __th_73)
    __th_75 = cons([sym("lbl"), ".Lr5a_jdb_cb"], __th_74)
    __th_76 = cons([sym("ubfm"), 1, 1, 1, 63], __th_75)
    __th_77 = cons([sym("movz"), 2, 8, 0], __th_76)
    __th_78 = cons([sym("str-x"), 2, 31, 752], __th_77)
    __th_79 = cons([sym("b"), ".Lr5a_jdb_c2"], __th_78)
    __th_80 = cons([sym("lbl"), ".Lr5a_jdb_cs"], __th_79)
    __th_81 = cons([sym("movz"), 10, 4, 0], __th_80)
    __th_82 = cons([sym("sub-r"), 10, 10, 9], __th_81)
    __th_83 = cons([sym("lslv"), 0, 26, 10], __th_82)
    __th_84 = cons([sym("add-r"), 6, 19, 0], __th_83)
    __th_85 = cons([sym("lslv"), 2, 1, 10], __th_84)
    __th_86 = cons([sym("add-r"), 6, 6, 2], __th_85)
    __th_87 = cons([sym("cmp-i"), 7, 4], __th_86)
    __th_88 = cons([sym("bcond"), "eq", ".Lr5a_jdb_cs1"], __th_87)
    __th_89 = cons([sym("add-r"), 6, 6, 1], __th_88)
    __th_90 = cons([sym("lbl"), ".Lr5a_jdb_cs1"], __th_89)
    __th_91 = cons([sym("movz"), 2, 1, 0], __th_90)
    __th_92 = cons([sym("lslv"), 2, 2, 10], __th_91)
    __th_93 = cons([sym("str-x"), 2, 31, 752], __th_92)
    __th_94 = cons([sym("add-r"), 1, 1, 1], __th_93)
    __th_95 = cons([sym("lbl"), ".Lr5a_jdb_c2"], __th_94)
    __th_96 = cons([sym("str-x"), 6, 31, 632], __th_95)
    __th_97 = cons([sym("str-x"), 1, 31, 640], __th_96)
    __th_98 = cons([sym("sub-i"), 7, 7, 3], __th_97)
    __th_99 = cons([sym("str-x"), 7, 31, 624], __th_98)
    __th_100 = cons([sym("add-i12"), 2, 21, 4], __th_99)
    __th_101 = cons([sym("add-i"), 2, 2, 256], __th_100)
    __th_102 = cons([sym("str-x"), 2, 31, 648], __th_101)
    __th_103 = cons([sym("add-i12"), 2, 21, 2], __th_102)
    __th_104 = cons([sym("str-x"), 2, 31, 656], __th_103)
    __th_105 = cons([sym("add-i12"), 2, 21, 4], __th_104)
    __th_106 = cons([sym("add-i"), 2, 2, 1536], __th_105)
    __th_107 = cons([sym("str-x"), 2, 31, 664], __th_106)
    return cons([sym("lbl"), ".Lr5a_jdb_go"], __th_107)

# In-register 4x4 s32 NEON transpose: (va,vb,vc,vd) -> transposed in place using scratch (t0,t1,t2,t3).
# local
def xa_r5a_trn4x4(acc, a, b, c, d, t0, t1, t2, t3):
    __th_1 = acc
    __th_2 = cons(xa_r4a_r3(1317021696, t0, a, b), __th_1)
    __th_3 = cons(xa_r4a_r3(1317038080, t1, a, b), __th_2)
    __th_4 = cons(xa_r4a_r3(1317021696, t2, c, d), __th_3)
    __th_5 = cons(xa_r4a_r3(1317038080, t3, c, d), __th_4)
    __th_6 = cons(xa_r4a_r3(1321216000, a, t0, t2), __th_5)
    __th_7 = cons(xa_r4a_r3(1321216000, b, t1, t3), __th_6)
    __th_8 = cons(xa_r4a_r3(1321232384, c, t0, t2), __th_7)
    return cons(xa_r4a_r3(1321232384, d, t1, t3), __th_8)

# Load 4x4 s32 quadrant from [sp+src+0,32,64,96], transpose via NEON trn1/trn2, store to [sp+dst+0,32,64,96].
# local
def xa_r5a_trn_quad(acc, src, dst):
    __th_1 = xa_r5a_trn4x4((
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    cons([sym("ldr-q"), 3, 31, (src + 96)], __th_4)
                            )(cons([sym("ldr-q"), 2, 31, (src + 64)], __th_3))
                    )(cons([sym("ldr-q"), 1, 31, (src + 32)], __th_2))
            )(cons([sym("ldr-q"), 0, 31, src], __th_1))
    )(acc), 0, 1, 2, 3, 4, 5, 6, 7)
    __th_2 = cons([sym("str-q"), 0, 31, dst], __th_1)
    __th_3 = cons([sym("str-q"), 1, 31, (dst + 32)], __th_2)
    __th_4 = cons([sym("str-q"), 2, 31, (dst + 64)], __th_3)
    return cons([sym("str-q"), 3, 31, (dst + 96)], __th_4)

# Emit NEON 4-row clamp-and-store for 8x8 IDCT (rows from [sp+off] cols 0..3 & [sp+off+128] cols 4..7 -> [x0], stride x1).
# local
def xa_r5a_idct_st8_half(acc, off):
    a0 = xa_r5a_trn4x4((
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    cons([sym("ldr-q"), 3, 31, (off + 96)], __th_4)
                            )(cons([sym("ldr-q"), 2, 31, (off + 64)], __th_3))
                    )(cons([sym("ldr-q"), 1, 31, (off + 32)], __th_2))
            )(cons([sym("ldr-q"), 0, 31, off], __th_1))
    )(acc), 0, 1, 2, 3, 4, 5, 6, 7)
    a1 = xa_r5a_trn4x4((
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    cons([sym("ldr-q"), 19, 31, (off + 224)], __th_4)
                            )(cons([sym("ldr-q"), 18, 31, (off + 192)], __th_3))
                    )(cons([sym("ldr-q"), 17, 31, (off + 160)], __th_2))
            )(cons([sym("ldr-q"), 16, 31, (off + 128)], __th_1))
    )(a0), 16, 17, 18, 19, 4, 5, 6, 7)
    row = (lambda a, lo, hi: (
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
                                                    (lambda __th_7: cons([sym("add-r"), 0, 0, 1], __th_7))(cons([sym("str-d"), 20, 0, 0], __th_6))
                                            )(cons(xa_r4a_r2(773924864, 20, 20), __th_5))
                                    )(cons(xa_r4a_r2(1314998272, 20, hi), __th_4))
                            )(cons(xa_r4a_r2(241256448, 20, lo), __th_3))
                    )(cons([sym("v-add"), sym("s4"), hi, hi, 27], __th_2))
            )(cons([sym("v-add"), sym("s4"), lo, lo, 27], __th_1))
    )(a))
    return row(row(row(row(a1, 0, 16), 1, 17), 2, 18), 3, 19)

# Emit NEON 4x4 IDCT clamp-and-store ([sp+0,32,64,96] -> [x0], stride x1, 4x str-s).
# local
def xa_r5a_idct_st4(acc):
    b0 = xa_r5a_trn4x4((
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    cons([sym("ldr-q"), 3, 31, 96], __th_4)
                            )(cons([sym("ldr-q"), 2, 31, 64], __th_3))
                    )(cons([sym("ldr-q"), 1, 31, 32], __th_2))
            )(cons([sym("ldr-q"), 0, 31, 0], __th_1))
    )(acc), 0, 1, 2, 3, 4, 5, 6, 7)
    r4 = (lambda a, vr: (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            cons([sym("add-r"), 0, 0, 1], __th_5)
                                    )(cons([sym("raw-u32"), 3170893844], __th_4))
                            )(cons(xa_r4a_r2(773924864, 20, 20), __th_3))
                    )(cons(xa_r4a_r2(241256448, 20, vr), __th_2))
            )(cons([sym("v-add"), sym("s4"), vr, vr, 27], __th_1))
    )(a))
    return r4(r4(r4(r4(b0, 0), 1), 2), 3)

# Emit NEON 8x8 u8 block load - 128 + transpose into [sp+256..511] (replaces 64-iter scalar load loop in flt 15!).
# local
def xa_r5a_jenc_ld8x8_neon(acc):
    half = (lambda a, dst0, dst4: (
        lambda a0:
            (
                lambda a1:
                    (
                        lambda a2:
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
                                                                                            cons([sym("str-q"), 19, 31, (dst4 + 96)], __th_8)
                                                                                    )(cons([sym("str-q"), 18, 31, (dst4 + 64)], __th_7))
                                                                            )(cons([sym("str-q"), 17, 31, (dst4 + 32)], __th_6))
                                                                    )(cons([sym("str-q"), 16, 31, dst4], __th_5))
                                                            )(cons([sym("str-q"), 3, 31, (dst0 + 96)], __th_4))
                                                    )(cons([sym("str-q"), 2, 31, (dst0 + 64)], __th_3))
                                            )(cons([sym("str-q"), 1, 31, (dst0 + 32)], __th_2))
                                    )(cons([sym("str-q"), 0, 31, dst0], __th_1))
                            )(a2)
                    )(xa_r5a_trn4x4(a1, 16, 17, 18, 19, 4, 5, 6, 7))
            )(xa_r5a_trn4x4(a0, 0, 1, 2, 3, 4, 5, 6, 7))
    )((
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
                                                                                                                                                                                                        cons(xa_r4a_r2(252748800, 3, 3), __th_24)
                                                                                                                                                                                                )(cons(xa_r4a_r2(252748800, 2, 2), __th_23))
                                                                                                                                                                                        )(cons(xa_r4a_r2(252748800, 1, 1), __th_22))
                                                                                                                                                                                )(cons(xa_r4a_r2(252748800, 0, 0), __th_21))
                                                                                                                                                                        )(cons(xa_r4a_r2(1326490624, 19, 3), __th_20))
                                                                                                                                                                )(cons(xa_r4a_r2(1326490624, 18, 2), __th_19))
                                                                                                                                                        )(cons(xa_r4a_r2(1326490624, 17, 1), __th_18))
                                                                                                                                                )(cons(xa_r4a_r2(1326490624, 16, 0), __th_17))
                                                                                                                                        )(cons([sym("v-sub"), sym("h8"), 3, 3, 26], __th_16))
                                                                                                                                )(cons([sym("v-sub"), sym("h8"), 2, 2, 26], __th_15))
                                                                                                                        )(cons([sym("v-sub"), sym("h8"), 1, 1, 26], __th_14))
                                                                                                                )(cons([sym("v-sub"), sym("h8"), 0, 0, 26], __th_13))
                                                                                                        )(cons(xa_r4a_r2(789095424, 3, 3), __th_12))
                                                                                                )(cons(xa_r4a_r2(789095424, 2, 2), __th_11))
                                                                                        )(cons(xa_r4a_r2(789095424, 1, 1), __th_10))
                                                                                )(cons(xa_r4a_r2(789095424, 0, 0), __th_9))
                                                                        )(cons([sym("add-r"), 6, 6, 8], __th_8))
                                                                )(cons([sym("ldr-d"), 3, 6, 0], __th_7))
                                                        )(cons([sym("add-r"), 6, 6, 8], __th_6))
                                                )(cons([sym("ldr-d"), 2, 6, 0], __th_5))
                                        )(cons([sym("add-r"), 6, 6, 8], __th_4))
                                )(cons([sym("ldr-d"), 1, 6, 0], __th_3))
                        )(cons([sym("add-r"), 6, 6, 8], __th_2))
                )(cons([sym("ldr-d"), 0, 6, 0], __th_1))
        )(a)))
    return half(half((
        lambda __th_1:
            (
                lambda __th_2:
                    cons(xa_r4a_r2(1308756992, 26, 10), __th_2)
            )(cons([sym("movz"), 10, 128, 0], __th_1))
    )(acc), 256, 384), 272, 400)

# Emit AArch64 NEON `flt 16` Baseline JPEG MCU-row decoder (modes 0..3=4:2:0 1/1..1/8, 4=4:4:4, 5=4:2:2, 6=Gray).
# local
def xa_r5a_jdec_row_onto(acc):
    a0 = xa_r5a_jdec_blk_addr((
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
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            cons([sym("str-x"), 0, 31, 616], __th_59)
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    )(cons([sym("movz"), 0, 0, 0], __th_58))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                            )(cons([sym("str-x"), 0, 31, 584], __th_57))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                    )(cons([sym("ldr-x"), 0, 31, 608], __th_56))
                                                                                                                                                                                                                                                                                                                                                                                                                                                            )(cons([sym("str-x"), 0, 31, 576], __th_55))
                                                                                                                                                                                                                                                                                                                                                                                                                                                    )(cons([sym("ldr-x"), 0, 31, 600], __th_54))
                                                                                                                                                                                                                                                                                                                                                                                                                                            )(cons([sym("str-x"), 0, 31, 568], __th_53))
                                                                                                                                                                                                                                                                                                                                                                                                                                    )(cons([sym("ldr-x"), 0, 31, 592], __th_52))
                                                                                                                                                                                                                                                                                                                                                                                                                            )(cons([sym("str-x"), 25, 31, 560], __th_51))
                                                                                                                                                                                                                                                                                                                                                                                                                    )(cons([sym("str-x"), 24, 31, 552], __th_50))
                                                                                                                                                                                                                                                                                                                                                                                                            )(cons([sym("str-x"), 22, 31, 544], __th_49))
                                                                                                                                                                                                                                                                                                                                                                                                    )(cons([sym("bcond"), "hs", ".Lr5a_jd_ok"], __th_48))
                                                                                                                                                                                                                                                                                                                                                                                            )(cons([sym("cmp-r"), 26, 1], __th_47))
                                                                                                                                                                                                                                                                                                                                                                                    )(cons([sym("ldr-x"), 1, 31, 520], __th_46))
                                                                                                                                                                                                                                                                                                                                                                            )(cons([sym("lbl"), ".Lr5a_jdm_lp"], __th_45))
                                                                                                                                                                                                                                                                                                                                                                    )(cons([sym("movz"), 26, 0, 0], __th_44))
                                                                                                                                                                                                                                                                                                                                                            )(cons([sym("sub-i"), 23, 0, 4], __th_43))
                                                                                                                                                                                                                                                                                                                                                    )(cons([sym("str-x"), 0, 31, 536], __th_42))
                                                                                                                                                                                                                                                                                                                                            )(cons([sym("add-r"), 0, 20, 0], __th_41))
                                                                                                                                                                                                                                                                                                                                    )(cons([sym("ldr-x"), 0, 8, 56], __th_40))
                                                                                                                                                                                                                                                                                                                            )(cons([sym("str-x"), 0, 31, 608], __th_39))
                                                                                                                                                                                                                                                                                                                    )(cons([sym("ldr-x"), 0, 8, 40], __th_38))
                                                                                                                                                                                                                                                                                                            )(cons([sym("str-x"), 0, 31, 600], __th_37))
                                                                                                                                                                                                                                                                                                    )(cons([sym("ldr-x"), 0, 8, 32], __th_36))
                                                                                                                                                                                                                                                                                            )(cons([sym("str-x"), 0, 31, 592], __th_35))
                                                                                                                                                                                                                                                                                    )(cons([sym("ldr-x"), 0, 8, 24], __th_34))
                                                                                                                                                                                                                                                                            )(cons([sym("lbl"), ".Lr5a_jdi_dn"], __th_33))
                                                                                                                                                                                                                                                                    )(cons([sym("lslv"), 24, 24, 1], __th_32))
                                                                                                                                                                                                                                                            )(cons([sym("sub-r"), 1, 1, 25], __th_31))
                                                                                                                                                                                                                                                    )(cons([sym("movz"), 1, 64, 0], __th_30))
                                                                                                                                                                                                                                            )(cons([sym("lbl"), ".Lr5a_jdi_sh"], __th_29))
                                                                                                                                                                                                                                    )(cons([sym("b"), ".Lr5a_jdi_dn"], __th_28))
                                                                                                                                                                                                                            )(cons([sym("movz"), 24, 0, 0], __th_27))
                                                                                                                                                                                                                    )(cons([sym("cbnz"), 25, ".Lr5a_jdi_sh"], __th_26))
                                                                                                                                                                                                            )(cons([sym("ldr-x"), 25, 8, 16], __th_25))
                                                                                                                                                                                                    )(cons([sym("ldr-x"), 24, 8, 8], __th_24))
                                                                                                                                                                                            )(cons([sym("add-r"), 22, 20, 22], __th_23))
                                                                                                                                                                                    )(cons([sym("ldr-x"), 22, 8, 0], __th_22))
                                                                                                                                                                            )(cons([sym("str-x"), 8, 31, 528], __th_21))
                                                                                                                                                                    )(cons([sym("add-r"), 8, 19, 4], __th_20))
                                                                                                                                                            )(cons([sym("str-x"), 0, 31, 520], __th_19))
                                                                                                                                                    )(cons([sym("ubfm"), 0, 15, 28, 51], __th_18))
                                                                                                                                            )(cons([sym("str-x"), 0, 31, 512], __th_17))
                                                                                                                                    )(cons([sym("ubfm"), 0, 15, 4, 27], __th_16))
                                                                                                                            )(cons([sym("str-x"), 0, 31, 744], __th_15))
                                                                                                                    )(cons([sym("ubfm"), 0, 15, 0, 3], __th_14))
                                                                                                            )(cons([sym("mov-rr"), 21, 3], __th_13))
                                                                                                    )(cons([sym("mov-rr"), 20, 2], __th_12))
                                                                                            )(cons([sym("mov-rr"), 19, 1], __th_11))
                                                                                    )(cons([sym("str-x"), 26, 31, 736], __th_10))
                                                                            )(cons([sym("str-x"), 25, 31, 728], __th_9))
                                                                    )(cons([sym("str-x"), 24, 31, 720], __th_8))
                                                            )(cons([sym("str-x"), 23, 31, 712], __th_7))
                                                    )(cons([sym("str-x"), 22, 31, 704], __th_6))
                                            )(cons([sym("str-x"), 21, 31, 696], __th_5))
                                    )(cons([sym("str-x"), 20, 31, 688], __th_4))
                            )(cons([sym("str-x"), 19, 31, 680], __th_3))
                    )(cons([sym("sub-i"), 31, 31, 768], __th_2))
            )(cons([sym("lbl"), ".Lr5a_jdec_row"], __th_1))
    )(acc))
    a1 = xa_r5a_jdec_huff(a0)
    a2 = (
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
                                                                                                                                                                                                                                                                                                                                                                                                                                                                            cons([sym("bcond"), "eq", ".Lr5a_jdi_2"], __th_57)
                                                                                                                                                                                                                                                                                                                                                                                                                                                                    )(cons([sym("cmp-i"), 7, 2], __th_56))
                                                                                                                                                                                                                                                                                                                                                                                                                                                            )(cons([sym("bcond"), "eq", ".Lr5a_jdi_4"], __th_55))
                                                                                                                                                                                                                                                                                                                                                                                                                                                    )(cons([sym("cmp-i"), 7, 4], __th_54))
                                                                                                                                                                                                                                                                                                                                                                                                                                            )(cons([sym("ldr-x"), 7, 31, 752], __th_53))
                                                                                                                                                                                                                                                                                                                                                                                                                                    )(cons([sym("bcond"), "hi", ".Lr5a_jd_rb"], __th_52))
                                                                                                                                                                                                                                                                                                                                                                                                                            )(cons([sym("cmp-i"), 11, 2047], __th_51))
                                                                                                                                                                                                                                                                                                                                                                                                                    )(cons([sym("add-i"), 11, 0, 1024], __th_50))
                                                                                                                                                                                                                                                                                                                                                                                                            )(cons([sym("ldr-x"), 0, 31, 672], __th_49))
                                                                                                                                                                                                                                                                                                                                                                                                    )(cons([sym("lbl"), ".Lr5a_jdi_fl"], __th_48))
                                                                                                                                                                                                                                                                                                                                                                                            )(cons([sym("b"), ".Lr5a_jdb_nx"], __th_47))
                                                                                                                                                                                                                                                                                                                                                                                    )(cons([sym("cbnz"), 7, ".Lr5a_jdc_st"], __th_46))
                                                                                                                                                                                                                                                                                                                                                                            )(cons([sym("sub-i"), 7, 7, 1], __th_45))
                                                                                                                                                                                                                                                                                                                                                                    )(cons([sym("add-r"), 6, 6, 1], __th_44))
                                                                                                                                                                                                                                                                                                                                                            )(cons([sym("str-d"), 0, 6, 0], __th_43))
                                                                                                                                                                                                                                                                                                                                                    )(cons([sym("lbl"), ".Lr5a_jdc_st"], __th_42))
                                                                                                                                                                                                                                                                                                                                            )(cons([sym("b"), ".Lr5a_jdb_nx"], __th_41))
                                                                                                                                                                                                                                                                                                                                    )(cons([sym("str-w"), 0, 6, 0], __th_40))
                                                                                                                                                                                                                                                                                                                            )(cons([sym("add-r"), 6, 6, 1], __th_39))
                                                                                                                                                                                                                                                                                                                    )(cons([sym("str-w"), 0, 6, 0], __th_38))
                                                                                                                                                                                                                                                                                                            )(cons([sym("add-r"), 6, 6, 1], __th_37))
                                                                                                                                                                                                                                                                                                    )(cons([sym("str-w"), 0, 6, 0], __th_36))
                                                                                                                                                                                                                                                                                            )(cons([sym("add-r"), 6, 6, 1], __th_35))
                                                                                                                                                                                                                                                                                    )(cons([sym("str-w"), 0, 6, 0], __th_34))
                                                                                                                                                                                                                                                                            )(cons([sym("orr-r-lsl"), 0, 0, 0, 16], __th_33))
                                                                                                                                                                                                                                                                    )(cons([sym("lbl"), ".Lr5a_jdc_s4"], __th_32))
                                                                                                                                                                                                                                                            )(cons([sym("b"), ".Lr5a_jdb_nx"], __th_31))
                                                                                                                                                                                                                                                    )(cons([sym("str-h"), 0, 6, 0], __th_30))
                                                                                                                                                                                                                                            )(cons([sym("add-r"), 6, 6, 1], __th_29))
                                                                                                                                                                                                                                    )(cons([sym("str-h"), 0, 6, 0], __th_28))
                                                                                                                                                                                                                            )(cons([sym("bcond"), "ne", ".Lr5a_jdc_s4"], __th_27))
                                                                                                                                                                                                                    )(cons([sym("cmp-i"), 7, 2], __th_26))
                                                                                                                                                                                                            )(cons([sym("orr-r-lsl"), 0, 0, 0, 8], __th_25))
                                                                                                                                                                                                    )(cons([sym("bcond"), "eq", ".Lr5a_jdc_st"], __th_24))
                                                                                                                                                                                            )(cons([sym("cmp-i"), 7, 8], __th_23))
                                                                                                                                                                                    )(cons([sym("lbl"), ".Lr5a_jdc_s2"], __th_22))
                                                                                                                                                                            )(cons([sym("b"), ".Lr5a_jdb_nx"], __th_21))
                                                                                                                                                                    )(cons([sym("str-b"), 0, 6, 0], __th_20))
                                                                                                                                                            )(cons([sym("bcond"), "ne", ".Lr5a_jdc_s2"], __th_19))
                                                                                                                                                    )(cons([sym("cmp-i"), 7, 1], __th_18))
                                                                                                                                            )(cons([sym("ldr-x"), 7, 31, 752], __th_17))
                                                                                                                                    )(cons([sym("ldr-x"), 1, 31, 640], __th_16))
                                                                                                                            )(cons([sym("ldr-x"), 6, 31, 632], __th_15))
                                                                                                                    )(cons(xa_r4a_r2(1308691456, 0, 0), __th_14))
                                                                                                            )(cons([sym("lbl"), ".Lr5a_jdc_hi"], __th_13))
                                                                                                    )(cons([sym("movz"), 0, 255, 0], __th_12))
                                                                                            )(cons([sym("bcond"), "le", ".Lr5a_jdc_hi"], __th_11))
                                                                                    )(cons([sym("cmp-i"), 0, 255], __th_10))
                                                                            )(cons([sym("lbl"), ".Lr5a_jdc_lo"], __th_9))
                                                                    )(cons([sym("movz"), 0, 0, 0], __th_8))
                                                            )(cons([sym("bcond"), "ge", ".Lr5a_jdc_lo"], __th_7))
                                                    )(cons([sym("cmp-i"), 0, 0], __th_6))
                                            )(cons([sym("add-i"), 0, 0, 128], __th_5))
                                    )(cons([sym("sbfm"), 0, 0, 3, 63], __th_4))
                            )(cons([sym("add-i"), 0, 0, 4], __th_3))
                    )(cons([sym("ldr-x"), 0, 31, 672], __th_2))
            )(cons([sym("cbnz"), 17, ".Lr5a_jdi_fl"], __th_1))
    )(a1)
    a3 = xa_r5a_idct2_pass_onto(
        (
            lambda __th_1:
                (
                    lambda __th_2:
                        cons([sym("lbl"), ".Lr5a_jdi_2"], __th_2)
                )(cons([sym("b"), ".Lr5a_jitr0"], __th_1))
        )(xa_r5a_idct4_pass_onto(
                (
                    lambda __th_1:
                        (
                            lambda __th_2:
                                cons([sym("lbl"), ".Lr5a_jdi_4"], __th_2)
                        )(cons([sym("b"), ".Lr5a_jitr0"], __th_1))
                )(xa_r5a_idct_pass_onto(a2, ".Lr5a_jip1", 256, 0, 1024, 11)),
                ".Lr5a_j4p1",
                32,
                2048,
                12
            )),
        ".Lr5a_j2p1",
        32,
        4096,
        13
    )
    a4 = xa_r5a_trn_quad(xa_r5a_trn_quad((
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    cons([sym("bcond"), "eq", ".Lr5a_jdi_2b"], __th_4)
                            )(cons([sym("cmp-i"), 14, 2], __th_3))
                    )(cons([sym("bcond"), "eq", ".Lr5a_jdi_4b"], __th_2))
            )(cons([sym("cmp-i"), 14, 4], __th_1))
    )(xa_r5a_trn_quad(xa_r5a_trn_quad((
            lambda __th_1:
                (
                    lambda __th_2:
                        cons([sym("ldr-x"), 14, 31, 752], __th_2)
                )(cons([sym("lbl"), ".Lr5a_jitr0"], __th_1))
        )(a3), 0, 256), 16, 384)), 128, 272), 144, 400)
    a5 = xa_r5a_idct2_pass_onto(
        (
            lambda __th_1:
                (
                    lambda __th_2:
                        cons([sym("lbl"), ".Lr5a_jdi_2b"], __th_2)
                )(cons([sym("b"), ".Lr5a_jist0"], __th_1))
        )(xa_r5a_idct4_pass_onto(
                (
                    lambda __th_1:
                        (
                            lambda __th_2:
                                cons([sym("lbl"), ".Lr5a_jdi_4b"], __th_2)
                        )(cons([sym("b"), ".Lr5a_jist0"], __th_1))
                )(xa_r5a_idct_pass_onto(a4, ".Lr5a_jip2", 256, 0, 131072, 18)),
                ".Lr5a_j4p2",
                16,
                262144,
                19
            )),
        ".Lr5a_j2p2",
        16,
        524288,
        20
    )
    __th_1 = (
        lambda __th_1:
            (
                lambda __th_2:
                    cons([sym("lbl"), ".Lr5a_jist4"], __th_2)
            )(cons([sym("b"), ".Lr5a_jdb_nx"], __th_1))
    )(xa_r5a_idct_st8_half(xa_r5a_idct_st8_half((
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
                                                                                cons([sym("bcond"), "eq", ".Lr5a_jist2"], __th_9)
                                                                        )(cons([sym("cmp-i"), 14, 2], __th_8))
                                                                )(cons([sym("bcond"), "eq", ".Lr5a_jist4"], __th_7))
                                                        )(cons([sym("cmp-i"), 14, 4], __th_6))
                                                )(cons([sym("ldr-x"), 14, 31, 752], __th_5))
                                        )(cons([sym("ldr-x"), 1, 31, 640], __th_4))
                                )(cons([sym("ldr-x"), 0, 31, 632], __th_3))
                        )(xa_r5a_dup_s4(27, 128, __th_2))
                )(cons([sym("lbl"), ".Lr5a_jist0"], __th_1))
        )(a5), 0), 16))
    __th_2 = xa_r5a_idct_st4(__th_1)
    __th_3 = cons([sym("b"), ".Lr5a_jdb_nx"], __th_2)
    __th_4 = cons([sym("lbl"), ".Lr5a_jist2"], __th_3)
    __th_5 = cons([sym("ldr-q"), 0, 31, 0], __th_4)
    __th_6 = cons([sym("ldr-q"), 1, 31, 32], __th_5)
    __th_7 = cons(xa_r4a_r3(1317021696, 2, 0, 1), __th_6)
    __th_8 = cons(xa_r4a_r3(1317038080, 3, 0, 1), __th_7)
    __th_9 = cons([sym("v-add"), sym("s4"), 2, 2, 27], __th_8)
    __th_10 = cons([sym("v-add"), sym("s4"), 3, 3, 27], __th_9)
    __th_11 = cons(xa_r4a_r2(241256448, 20, 2), __th_10)
    __th_12 = cons(xa_r4a_r2(1314998272, 20, 3), __th_11)
    __th_13 = cons(xa_r4a_r2(773924864, 20, 20), __th_12)
    __th_14 = cons([sym("str-d"), 20, 31, 0], __th_13)
    __th_15 = cons([sym("ldr-h"), 10, 31, 0], __th_14)
    __th_16 = cons([sym("str-h"), 10, 0, 0], __th_15)
    __th_17 = cons([sym("add-r"), 0, 0, 1], __th_16)
    __th_18 = cons([sym("ldr-h"), 10, 31, 4], __th_17)
    __th_19 = cons([sym("str-h"), 10, 0, 0], __th_18)
    __th_20 = cons([sym("lbl"), ".Lr5a_jdb_nx"], __th_19)
    __th_21 = cons([sym("ldr-x"), 9, 31, 744], __th_20)
    __th_22 = cons([sym("movz"), 0, 6, 0], __th_21)
    __th_23 = cons([sym("cmp-i"), 9, 4], __th_22)
    __th_24 = cons([sym("bcond"), "lo", ".Lr5a_jdb_n2"], __th_23)
    __th_25 = cons([sym("movz"), 0, 3, 0], __th_24)
    __th_26 = cons([sym("cmp-i"), 9, 5], __th_25)
    __th_27 = cons([sym("bcond"), "ne", ".Lr5a_jdb_n1"], __th_26)
    __th_28 = cons([sym("movz"), 0, 4, 0], __th_27)
    __th_29 = cons([sym("b"), ".Lr5a_jdb_n2"], __th_28)
    __th_30 = cons([sym("lbl"), ".Lr5a_jdb_n1"], __th_29)
    __th_31 = cons([sym("cmp-i"), 9, 6], __th_30)
    __th_32 = cons([sym("bcond"), "ne", ".Lr5a_jdb_n2"], __th_31)
    __th_33 = cons([sym("movz"), 0, 1, 0], __th_32)
    __th_34 = cons([sym("lbl"), ".Lr5a_jdb_n2"], __th_33)
    __th_35 = cons([sym("ldr-x"), 7, 31, 616], __th_34)
    __th_36 = cons([sym("add-i"), 7, 7, 1], __th_35)
    __th_37 = cons([sym("str-x"), 7, 31, 616], __th_36)
    __th_38 = cons([sym("cmp-r"), 7, 0], __th_37)
    __th_39 = cons([sym("bcond"), "lo", ".Lr5a_jdb_lp"], __th_38)
    __th_40 = cons([sym("add-i"), 26, 26, 1], __th_39)
    __th_41 = cons([sym("b"), ".Lr5a_jdm_lp"], __th_40)
    __th_42 = cons([sym("lbl"), ".Lr5a_jd_rb"], __th_41)
    __th_43 = cons([sym("ldr-x"), 22, 31, 544], __th_42)
    __th_44 = cons([sym("ldr-x"), 24, 31, 552], __th_43)
    __th_45 = cons([sym("ldr-x"), 25, 31, 560], __th_44)
    __th_46 = cons([sym("ldr-x"), 0, 31, 568], __th_45)
    __th_47 = cons([sym("str-x"), 0, 31, 592], __th_46)
    __th_48 = cons([sym("ldr-x"), 0, 31, 576], __th_47)
    __th_49 = cons([sym("str-x"), 0, 31, 600], __th_48)
    __th_50 = cons([sym("ldr-x"), 0, 31, 584], __th_49)
    __th_51 = cons([sym("str-x"), 0, 31, 608], __th_50)
    __th_52 = cons([sym("movz"), 7, 1, 0], __th_51)
    __th_53 = cons([sym("b"), ".Lr5a_jd_fn"], __th_52)
    __th_54 = cons([sym("lbl"), ".Lr5a_jd_ok"], __th_53)
    __th_55 = cons([sym("movz"), 7, 0, 0], __th_54)
    __th_56 = cons([sym("lbl"), ".Lr5a_jd_fn"], __th_55)
    __th_57 = cons([sym("cbnz"), 25, ".Lr5a_jdo_sh"], __th_56)
    __th_58 = cons([sym("movz"), 24, 0, 0], __th_57)
    __th_59 = cons([sym("b"), ".Lr5a_jdo_dn"], __th_58)
    __th_60 = cons([sym("lbl"), ".Lr5a_jdo_sh"], __th_59)
    __th_61 = cons([sym("movz"), 1, 64, 0], __th_60)
    __th_62 = cons([sym("sub-r"), 1, 1, 25], __th_61)
    __th_63 = cons([sym("lsrv"), 24, 24, 1], __th_62)
    __th_64 = cons([sym("lbl"), ".Lr5a_jdo_dn"], __th_63)
    __th_65 = cons([sym("ldr-x"), 8, 31, 528], __th_64)
    __th_66 = cons([sym("sub-r"), 22, 22, 20], __th_65)
    __th_67 = cons([sym("str-x"), 22, 8, 0], __th_66)
    __th_68 = cons([sym("str-x"), 24, 8, 8], __th_67)
    __th_69 = cons([sym("str-x"), 25, 8, 16], __th_68)
    __th_70 = cons([sym("ldr-x"), 0, 31, 592], __th_69)
    __th_71 = cons([sym("str-x"), 0, 8, 24], __th_70)
    __th_72 = cons([sym("ldr-x"), 0, 31, 600], __th_71)
    __th_73 = cons([sym("str-x"), 0, 8, 32], __th_72)
    __th_74 = cons([sym("ldr-x"), 0, 31, 608], __th_73)
    __th_75 = cons([sym("str-x"), 0, 8, 40], __th_74)
    __th_76 = cons([sym("str-x"), 26, 8, 48], __th_75)
    __th_77 = cons([sym("str-x"), 7, 8, 56], __th_76)
    __th_78 = cons([sym("ldr-x"), 19, 31, 680], __th_77)
    __th_79 = cons([sym("ldr-x"), 20, 31, 688], __th_78)
    __th_80 = cons([sym("ldr-x"), 21, 31, 696], __th_79)
    __th_81 = cons([sym("ldr-x"), 22, 31, 704], __th_80)
    __th_82 = cons([sym("ldr-x"), 23, 31, 712], __th_81)
    __th_83 = cons([sym("ldr-x"), 24, 31, 720], __th_82)
    __th_84 = cons([sym("ldr-x"), 25, 31, 728], __th_83)
    __th_85 = cons([sym("ldr-x"), 26, 31, 736], __th_84)
    __th_86 = cons([sym("add-i"), 31, 31, 768], __th_85)
    __th_87 = cons([sym("movz"), 0, 1, 0], __th_86)
    return cons([sym("b"), ".Lr5a_jd_r"], __th_87)

# Emit inline NEON 16x16 RGB24 -> 384B L1 stack [sp+640..1023] (Y[256]|Cb[64]|Cr[64]) for flt 15 mode=11.
# local
def xa_r5a_jenc_rgb16(acc):
    __th_1 = acc
    __th_2 = xa_r5a_hoist_rgb_ycc(__th_1)
    __th_3 = cons([sym("add-r-lsl"), 6, 26, 26, 1], __th_2)
    __th_4 = cons([sym("add-r-lsl"), 6, 20, 6, 4], __th_3)
    __th_5 = cons([sym("ldr-x"), 8, 31, 1032], __th_4)
    __th_6 = cons([sym("add-i"), 9, 31, 640], __th_5)
    __th_7 = cons([sym("add-i"), 10, 31, 896], __th_6)
    __th_8 = cons([sym("add-i"), 11, 31, 960], __th_7)
    __th_9 = cons([sym("movz"), 12, 8, 0], __th_8)
    __th_10 = cons([sym("lbl"), ".Lr5a_r16lp"], __th_9)
    __th_11 = cons([sym("raw-u32"), 1279279296], __th_10)
    __th_12 = xa_r5a_ycc_row8(None, 16, __th_11)
    __th_13 = xa_r5a_ycc_row8(True, 16, __th_12)
    __th_14 = cons([sym("str-q"), 6, 9, 0], __th_13)
    __th_15 = cons([sym("str-q"), 7, 31, 0], __th_14)
    __th_16 = cons([sym("add-r"), 6, 6, 8], __th_15)
    __th_17 = cons([sym("raw-u32"), 1279279296], __th_16)
    __th_18 = xa_r5a_ycc_row8(None, 48, __th_17)
    __th_19 = xa_r5a_ycc_row8(True, 48, __th_18)
    __th_20 = cons([sym("str-q"), 6, 9, 16], __th_19)
    __th_21 = cons([sym("str-q"), 7, 31, 32], __th_20)
    __th_22 = cons([sym("add-r"), 6, 6, 8], __th_21)
    __th_23 = cons([sym("add-i"), 9, 9, 32], __th_22)
    __th_24 = cons([sym("movz"), 13, 0, 0], __th_23)
    __th_25 = cons([sym("lbl"), ".Lr5a_r16c"], __th_24)
    __th_26 = cons([sym("add-i"), 14, 31, 0], __th_25)
    __th_27 = cons([sym("add-r-lsl"), 14, 14, 13, 1], __th_26)
    __th_28 = cons([sym("ldr-b"), 0, 14, 0], __th_27)
    __th_29 = cons([sym("ldr-b"), 1, 14, 1], __th_28)
    __th_30 = cons([sym("add-r"), 0, 0, 1], __th_29)
    __th_31 = cons([sym("ldr-b"), 1, 14, 32], __th_30)
    __th_32 = cons([sym("add-r"), 0, 0, 1], __th_31)
    __th_33 = cons([sym("ldr-b"), 1, 14, 33], __th_32)
    __th_34 = cons([sym("add-r"), 0, 0, 1], __th_33)
    __th_35 = cons([sym("ubfm"), 1, 13, 0, 0], __th_34)
    __th_36 = cons([sym("add-i"), 1, 1, 1], __th_35)
    __th_37 = cons([sym("add-r"), 0, 0, 1], __th_36)
    __th_38 = cons([sym("ubfm"), 0, 0, 2, 63], __th_37)
    __th_39 = cons([sym("str-rb"), 0, 10, 13, 0], __th_38)
    __th_40 = cons([sym("ldr-b"), 0, 14, 16], __th_39)
    __th_41 = cons([sym("ldr-b"), 1, 14, 17], __th_40)
    __th_42 = cons([sym("add-r"), 0, 0, 1], __th_41)
    __th_43 = cons([sym("ldr-b"), 1, 14, 48], __th_42)
    __th_44 = cons([sym("add-r"), 0, 0, 1], __th_43)
    __th_45 = cons([sym("ldr-b"), 1, 14, 49], __th_44)
    __th_46 = cons([sym("add-r"), 0, 0, 1], __th_45)
    __th_47 = cons([sym("ubfm"), 1, 13, 0, 0], __th_46)
    __th_48 = cons([sym("add-i"), 1, 1, 1], __th_47)
    __th_49 = cons([sym("add-r"), 0, 0, 1], __th_48)
    __th_50 = cons([sym("ubfm"), 0, 0, 2, 63], __th_49)
    __th_51 = cons([sym("str-rb"), 0, 11, 13, 0], __th_50)
    __th_52 = cons([sym("add-i"), 13, 13, 1], __th_51)
    __th_53 = cons([sym("cmp-i"), 13, 8], __th_52)
    __th_54 = cons([sym("bcond"), "lo", ".Lr5a_r16c"], __th_53)
    __th_55 = cons([sym("add-i"), 10, 10, 8], __th_54)
    __th_56 = cons([sym("add-i"), 11, 11, 8], __th_55)
    __th_57 = cons([sym("sub-i"), 12, 12, 1], __th_56)
    __th_58 = cons([sym("cbnz"), 12, ".Lr5a_r16lp"], __th_57)
    return cons([sym("b"), ".Lr5a_je_nrgb"], __th_58)

# Emit inline NEON 8x8 RGB24 -> 192B L1 stack [sp+640..831] (Y[64]|Cb[64]|Cr[64]) for flt 15 mode=13 (exact 24B/row ld3!).
# local
def xa_r5a_jenc_rgb8(acc):
    __th_1 = acc
    __th_2 = cons([sym("lbl"), ".Lr5a_je_rgb8"], __th_1)
    __th_3 = xa_r5a_hoist_rgb_ycc(__th_2)
    __th_4 = cons([sym("add-r-lsl"), 6, 26, 26, 1], __th_3)
    __th_5 = cons([sym("add-r-lsl"), 6, 20, 6, 3], __th_4)
    __th_6 = cons([sym("ldr-x"), 8, 31, 1032], __th_5)
    __th_7 = cons([sym("add-i"), 9, 31, 640], __th_6)
    __th_8 = cons([sym("add-i"), 10, 31, 704], __th_7)
    __th_9 = cons([sym("add-i"), 11, 31, 768], __th_8)
    __th_10 = cons([sym("movz"), 12, 8, 0], __th_9)
    __th_11 = cons([sym("lbl"), ".Lr5a_r8lp"], __th_10)
    __th_12 = cons([sym("raw-u32"), 205537472], __th_11)
    __th_13 = cons(xa_r4a_r2(789095424, 3, 0), __th_12)
    __th_14 = cons(xa_r4a_r2(789095424, 4, 1), __th_13)
    __th_15 = cons(xa_r4a_r2(789095424, 5, 2), __th_14)
    __th_16 = xa_r5a_ycc4_half(None, __th_15)
    __th_17 = xa_r5a_ycc4_half(True, __th_16)
    __th_18 = cons(xa_r4a_r2(773924864, 6, 28), __th_17)
    __th_19 = cons([sym("str-d"), 6, 9, 0], __th_18)
    __th_20 = cons(xa_r4a_r2(773924864, 7, 29), __th_19)
    __th_21 = cons([sym("str-d"), 7, 10, 0], __th_20)
    __th_22 = cons(xa_r4a_r2(773924864, 3, 30), __th_21)
    __th_23 = cons([sym("str-d"), 3, 11, 0], __th_22)
    __th_24 = cons([sym("add-r"), 6, 6, 8], __th_23)
    __th_25 = cons([sym("add-i"), 9, 9, 8], __th_24)
    __th_26 = cons([sym("add-i"), 10, 10, 8], __th_25)
    __th_27 = cons([sym("add-i"), 11, 11, 8], __th_26)
    __th_28 = cons([sym("sub-i"), 12, 12, 1], __th_27)
    __th_29 = cons([sym("cbnz"), 12, ".Lr5a_r8lp"], __th_28)
    return cons([sym("b"), ".Lr5a_je_nrgb"], __th_29)

# Emit AArch64 NEON `flt 15 mode=0/1/11/12/13` fused JPEG fast encoder (Gray8, Y420, RGB24->Y420, Y444, RGB24->Y444).
# local
def xa_r5a_jenc_row_onto(acc):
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
                                                                                                                                                                                                                                                                                                                                                                                    cons([sym("bcond"), "ne", ".Lr5a_je_nrgb"], __th_46)
                                                                                                                                                                                                                                                                                                                                                                            )(cons([sym("cmp-i"), 0, 11], __th_45))
                                                                                                                                                                                                                                                                                                                                                                    )(cons([sym("bcond"), "eq", ".Lr5a_je_rgb8"], __th_44))
                                                                                                                                                                                                                                                                                                                                                            )(cons([sym("cmp-i"), 0, 13], __th_43))
                                                                                                                                                                                                                                                                                                                                                    )(cons([sym("ldr-x"), 0, 31, 1024], __th_42))
                                                                                                                                                                                                                                                                                                                                            )(cons([sym("bcond"), "hi", ".Lr5a_je_dn"], __th_41))
                                                                                                                                                                                                                                                                                                                                    )(cons([sym("cmp-r"), 22, 23], __th_40))
                                                                                                                                                                                                                                                                                                                            )(cons([sym("bcond"), "hs", ".Lr5a_je_dn"], __th_39))
                                                                                                                                                                                                                                                                                                                    )(cons([sym("cmp-r"), 26, 0], __th_38))
                                                                                                                                                                                                                                                                                                            )(cons([sym("ldr-x"), 0, 31, 1040], __th_37))
                                                                                                                                                                                                                                                                                                    )(cons([sym("lbl"), ".Lr5a_jem_lp"], __th_36))
                                                                                                                                                                                                                                                                                            )(cons([sym("movz"), 26, 0, 0], __th_35))
                                                                                                                                                                                                                                                                                    )(cons([sym("str-x"), 0, 31, 1088], __th_34))
                                                                                                                                                                                                                                                                            )(cons([sym("sub-i"), 0, 0, 2048], __th_33))
                                                                                                                                                                                                                                                                    )(cons([sym("ldr-w"), 0, 19, 36], __th_32))
                                                                                                                                                                                                                                                            )(cons([sym("str-x"), 0, 31, 1080], __th_31))
                                                                                                                                                                                                                                                    )(cons([sym("sub-i"), 0, 0, 2048], __th_30))
                                                                                                                                                                                                                                            )(cons([sym("ldr-w"), 0, 19, 32], __th_29))
                                                                                                                                                                                                                                    )(cons([sym("str-x"), 0, 31, 1072], __th_28))
                                                                                                                                                                                                                            )(cons([sym("sub-i"), 0, 0, 2048], __th_27))
                                                                                                                                                                                                                    )(cons([sym("ldr-w"), 0, 19, 28], __th_26))
                                                                                                                                                                                                            )(cons([sym("ldr-w"), 25, 19, 20], __th_25))
                                                                                                                                                                                                    )(cons([sym("ldur-x"), 24, 19, 12], __th_24))
                                                                                                                                                                                            )(cons([sym("sub-i"), 23, 23, 3072], __th_23))
                                                                                                                                                                                    )(cons([sym("add-r"), 23, 19, 23], __th_22))
                                                                                                                                                                            )(cons([sym("ldr-w"), 23, 19, 4], __th_21))
                                                                                                                                                                    )(cons([sym("add-r"), 22, 19, 22], __th_20))
                                                                                                                                                            )(cons([sym("ldr-w"), 22, 19, 0], __th_19))
                                                                                                                                                    )(cons([sym("str-x"), 4, 31, 1040], __th_18))
                                                                                                                                            )(cons([sym("str-x"), 0, 31, 1032], __th_17))
                                                                                                                                    )(cons([sym("ubfm"), 0, 15, 4, 27], __th_16))
                                                                                                                            )(cons([sym("str-x"), 5, 31, 1024], __th_15))
                                                                                                                    )(cons([sym("mov-rr"), 21, 3], __th_14))
                                                                                                            )(cons([sym("mov-rr"), 20, 2], __th_13))
                                                                                                    )(cons([sym("mov-rr"), 19, 1], __th_12))
                                                                                            )(cons([sym("str-x"), 27, 31, 1184], __th_11))
                                                                                    )(cons([sym("str-x"), 26, 31, 1176], __th_10))
                                                                            )(cons([sym("str-x"), 25, 31, 1168], __th_9))
                                                                    )(cons([sym("str-x"), 24, 31, 1160], __th_8))
                                                            )(cons([sym("str-x"), 23, 31, 1152], __th_7))
                                                    )(cons([sym("str-x"), 22, 31, 1144], __th_6))
                                            )(cons([sym("str-x"), 21, 31, 1136], __th_5))
                                    )(cons([sym("str-x"), 20, 31, 1128], __th_4))
                            )(cons([sym("str-x"), 19, 31, 1120], __th_3))
                    )(cons([sym("sub-i"), 31, 31, 1216], __th_2))
            )(cons([sym("lbl"), ".Lr5a_jenc_row"], __th_1))
    )(acc)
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
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                lambda __th_78:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        lambda __th_79:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                lambda __th_80:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        lambda __th_81:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                lambda __th_82:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        lambda __th_83:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                lambda __th_84:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    (lambda __th_85: xa_r5a_jenc_ld8x8_neon(__th_85))(cons([sym("lbl"), ".Lr5a_jeb_ld"], __th_84))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            )(cons([sym("str-x"), 0, 31, 1064], __th_83))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    )(cons([sym("sub-i"), 0, 7, 3], __th_82))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            )(cons([sym("movz"), 8, 8, 0], __th_81))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    )(cons([sym("lbl"), ".Lr5a_jeb_r16cb"], __th_80))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            )(cons([sym("add-i"), 6, 6, 64], __th_79))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    )(cons([sym("bcond"), "eq", ".Lr5a_jeb_r16cb"], __th_78))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            )(cons([sym("cmp-i"), 7, 4], __th_77))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    )(cons([sym("add-i"), 6, 31, 896], __th_76))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            )(cons([sym("lbl"), ".Lr5a_jeb_r16c"], __th_75))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    )(cons([sym("b"), ".Lr5a_jeb_ld"], __th_74))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            )(cons([sym("str-x"), 0, 31, 1064], __th_73))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    )(cons([sym("movz"), 0, 0, 0], __th_72))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            )(cons([sym("movz"), 8, 16, 0], __th_71))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    )(cons([sym("lbl"), ".Lr5a_jeb_r16y"], __th_70))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            )(cons([sym("add-i"), 6, 6, 128], __th_69))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    )(cons([sym("bcond"), "lo", ".Lr5a_jeb_r16y"], __th_68))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            )(cons([sym("cmp-i"), 7, 2], __th_67))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    )(cons([sym("add-r-lsl"), 6, 6, 0, 3], __th_66))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            )(cons([sym("ubfm"), 0, 7, 0, 0], __th_65))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    )(cons([sym("add-i"), 6, 31, 640], __th_64))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            )(cons([sym("bcond"), "hs", ".Lr5a_jeb_r16c"], __th_63))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    )(cons([sym("cmp-i"), 7, 4], __th_62))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            )(cons([sym("lbl"), ".Lr5a_jeb_r16"], __th_61))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    )(cons([sym("b"), ".Lr5a_jeb_ld"], __th_60))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            )(cons([sym("str-x"), 7, 31, 1064], __th_59))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    )(cons([sym("movz"), 8, 8, 0], __th_58))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                            )(cons([sym("add-r-lsl"), 6, 6, 7, 6], __th_57))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                    )(cons([sym("add-i"), 6, 31, 640], __th_56))
                                                                                                                                                                                                                                                                                                                                                                                                                                                            )(cons([sym("lbl"), ".Lr5a_jeb_r8"], __th_55))
                                                                                                                                                                                                                                                                                                                                                                                                                                                    )(cons([sym("b"), ".Lr5a_jeb_ld"], __th_54))
                                                                                                                                                                                                                                                                                                                                                                                                                                            )(cons([sym("str-x"), 7, 31, 1064], __th_53))
                                                                                                                                                                                                                                                                                                                                                                                                                                    )(cons([sym("lbl"), ".Lr5a_jeb_s2g"], __th_52))
                                                                                                                                                                                                                                                                                                                                                                                                                            )(cons([sym("add-r-lsl"), 6, 6, 8, 3], __th_51))
                                                                                                                                                                                                                                                                                                                                                                                                                    )(cons([sym("bcond"), "eq", ".Lr5a_jeb_s2g"], __th_50))
                                                                                                                                                                                                                                                                                                                                                                                                            )(cons([sym("cmp-i"), 7, 1], __th_49))
                                                                                                                                                                                                                                                                                                                                                                                                    )(cons([sym("add-r-lsl"), 6, 6, 8, 3], __th_48))
                                                                                                                                                                                                                                                                                                                                                                                            )(cons([sym("cbz"), 7, ".Lr5a_jeb_s2g"], __th_47))
                                                                                                                                                                                                                                                                                                                                                                                    )(cons([sym("add-r-lsl"), 6, 20, 26, 3], __th_46))
                                                                                                                                                                                                                                                                                                                                                                            )(cons([sym("ldr-x"), 8, 31, 1032], __th_45))
                                                                                                                                                                                                                                                                                                                                                                    )(cons([sym("lbl"), ".Lr5a_jeb_s2"], __th_44))
                                                                                                                                                                                                                                                                                                                                                            )(cons([sym("b"), ".Lr5a_jeb_ld"], __th_43))
                                                                                                                                                                                                                                                                                                                                                    )(cons([sym("str-x"), 0, 31, 1064], __th_42))
                                                                                                                                                                                                                                                                                                                                            )(cons([sym("sub-i"), 0, 7, 3], __th_41))
                                                                                                                                                                                                                                                                                                                                    )(cons([sym("ubfm"), 8, 8, 1, 63], __th_40))
                                                                                                                                                                                                                                                                                                                            )(cons([sym("lbl"), ".Lr5a_jeb_s1cb"], __th_39))
                                                                                                                                                                                                                                                                                                                    )(cons([sym("add-r-lsl"), 6, 6, 8, 2], __th_38))
                                                                                                                                                                                                                                                                                                            )(cons([sym("bcond"), "eq", ".Lr5a_jeb_s1cb"], __th_37))
                                                                                                                                                                                                                                                                                                    )(cons([sym("cmp-i"), 7, 4], __th_36))
                                                                                                                                                                                                                                                                                            )(cons([sym("add-r-lsl"), 6, 6, 8, 4], __th_35))
                                                                                                                                                                                                                                                                                    )(cons([sym("add-r-lsl"), 6, 20, 26, 3], __th_34))
                                                                                                                                                                                                                                                                            )(cons([sym("lbl"), ".Lr5a_jeb_s1c"], __th_33))
                                                                                                                                                                                                                                                                    )(cons([sym("b"), ".Lr5a_jeb_ld"], __th_32))
                                                                                                                                                                                                                                                            )(cons([sym("str-x"), 0, 31, 1064], __th_31))
                                                                                                                                                                                                                                                    )(cons([sym("movz"), 0, 0, 0], __th_30))
                                                                                                                                                                                                                                            )(cons([sym("lbl"), ".Lr5a_jeb_s1y"], __th_29))
                                                                                                                                                                                                                                    )(cons([sym("add-r-lsl"), 6, 6, 8, 3], __th_28))
                                                                                                                                                                                                                            )(cons([sym("bcond"), "lo", ".Lr5a_jeb_s1y"], __th_27))
                                                                                                                                                                                                                    )(cons([sym("cmp-i"), 7, 2], __th_26))
                                                                                                                                                                                                            )(cons([sym("add-r-lsl"), 6, 6, 0, 3], __th_25))
                                                                                                                                                                                                    )(cons([sym("ubfm"), 0, 7, 0, 0], __th_24))
                                                                                                                                                                                            )(cons([sym("add-r-lsl"), 6, 20, 26, 4], __th_23))
                                                                                                                                                                                    )(cons([sym("bcond"), "hs", ".Lr5a_jeb_s1c"], __th_22))
                                                                                                                                                                            )(cons([sym("cmp-i"), 7, 4], __th_21))
                                                                                                                                                                    )(cons([sym("ldr-x"), 8, 31, 1032], __th_20))
                                                                                                                                                            )(cons([sym("bcond"), "eq", ".Lr5a_jeb_r16"], __th_19))
                                                                                                                                                    )(cons([sym("cmp-i"), 5, 11], __th_18))
                                                                                                                                            )(cons([sym("bcond"), "eq", ".Lr5a_jeb_r8"], __th_17))
                                                                                                                                    )(cons([sym("cmp-i"), 5, 13], __th_16))
                                                                                                                            )(cons([sym("bcond"), "eq", ".Lr5a_jeb_s2"], __th_15))
                                                                                                                    )(cons([sym("cmp-i"), 5, 12], __th_14))
                                                                                                            )(cons([sym("lbl"), ".Lr5a_jeb_y4"], __th_13))
                                                                                                    )(cons([sym("b"), ".Lr5a_jeb_ld"], __th_12))
                                                                                            )(cons([sym("str-x"), 0, 31, 1064], __th_11))
                                                                                    )(cons([sym("movz"), 0, 0, 0], __th_10))
                                                                            )(cons([sym("ldr-x"), 8, 31, 1032], __th_9))
                                                                    )(cons([sym("add-r-lsl"), 6, 20, 26, 3], __th_8))
                                                            )(cons([sym("cbnz"), 5, ".Lr5a_jeb_y4"], __th_7))
                                                    )(cons([sym("ldr-x"), 7, 31, 1056], __th_6))
                                            )(cons([sym("ldr-x"), 5, 31, 1024], __th_5))
                                    )(cons([sym("lbl"), ".Lr5a_jeb_lp"], __th_4))
                            )(cons([sym("str-x"), 0, 31, 1056], __th_3))
                    )(cons([sym("movz"), 0, 0, 0], __th_2))
            )(cons([sym("lbl"), ".Lr5a_je_nrgb"], __th_1))
    )(xa_r5a_jenc_rgb8(xa_r5a_jenc_rgb16(a0)))
    a2 = xa_r5a_fdct_pass_onto(a1, ".Lr5a_jfp1", 256, 0, None)
    a3 = xa_r5a_trn_quad(xa_r5a_trn_quad(xa_r5a_trn_quad(xa_r5a_trn_quad(a2, 0, 256), 16, 384), 128, 272), 144, 400)
    a4 = xa_r5a_fdct_pass_onto(a3, ".Lr5a_jfp2", 256, 0, True)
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
                                                                                                                                                                                                                                                                                                                                                                    cons([sym("bcond"), "lo", ".Lr5a_jeq_lp"], __th_44)
                                                                                                                                                                                                                                                                                                                                                            )(cons([sym("cmp-i"), 6, 64], __th_43))
                                                                                                                                                                                                                                                                                                                                                    )(cons([sym("add-i"), 6, 6, 1], __th_42))
                                                                                                                                                                                                                                                                                                                                            )(cons([sym("lbl"), ".Lr5a_jeq_nx"], __th_41))
                                                                                                                                                                                                                                                                                                                                    )(cons([sym("orr-r"), 27, 27, 15], __th_40))
                                                                                                                                                                                                                                                                                                                            )(cons([sym("lslv"), 15, 15, 14], __th_39))
                                                                                                                                                                                                                                                                                                                    )(cons([sym("movz"), 15, 1, 0], __th_38))
                                                                                                                                                                                                                                                                                                            )(cons([sym("str-h"), 0, 11, 0], __th_37))
                                                                                                                                                                                                                                                                                                    )(cons([sym("add-r-lsl"), 11, 11, 14, 1], __th_36))
                                                                                                                                                                                                                                                                                            )(cons([sym("add-i"), 11, 31, 512], __th_35))
                                                                                                                                                                                                                                                                                    )(cons([sym("ldr-rb"), 14, 11, 6, 0], __th_34))
                                                                                                                                                                                                                                                                            )(cons([sym("add-i"), 11, 21, 1600], __th_33))
                                                                                                                                                                                                                                                                    )(cons([sym("lbl"), ".Lr5a_jeq_st"], __th_32))
                                                                                                                                                                                                                                                            )(cons([sym("sub-r"), 0, 31, 0], __th_31))
                                                                                                                                                                                                                                                    )(cons([sym("cbz"), 12, ".Lr5a_jeq_st"], __th_30))
                                                                                                                                                                                                                                            )(cons([sym("cbz"), 0, ".Lr5a_jeq_nx"], __th_29))
                                                                                                                                                                                                                                    )(cons([sym("ubfm"), 0, 0, 16, 63], __th_28))
                                                                                                                                                                                                                            )(cons([sym("mul"), 0, 0, 13], __th_27))
                                                                                                                                                                                                                    )(cons([sym("ubfm"), 0, 0, 16, 63], __th_26))
                                                                                                                                                                                                            )(cons([sym("mul"), 0, 0, 2], __th_25))
                                                                                                                                                                                                    )(cons([sym("ubfm"), 0, 0, 1, 63], __th_24))
                                                                                                                                                                                            )(cons([sym("add-r"), 0, 0, 1], __th_23))
                                                                                                                                                                                    )(cons([sym("ldr-h"), 13, 11, 256], __th_22))
                                                                                                                                                                            )(cons([sym("ldr-h"), 2, 11, 128], __th_21))
                                                                                                                                                                    )(cons([sym("ldr-h"), 1, 11, 0], __th_20))
                                                                                                                                                            )(cons([sym("add-r-lsl"), 11, 10, 6, 1], __th_19))
                                                                                                                                                    )(cons([sym("lbl"), ".Lr5a_jeq_p"], __th_18))
                                                                                                                                            )(cons([sym("movz"), 12, 1, 0], __th_17))
                                                                                                                                    )(cons([sym("sub-r"), 0, 31, 0], __th_16))
                                                                                                                            )(cons([sym("bcond"), "ge", ".Lr5a_jeq_p"], __th_15))
                                                                                                                    )(cons([sym("cmp-i"), 0, 0], __th_14))
                                                                                                            )(cons([sym("movz"), 12, 0, 0], __th_13))
                                                                                                    )(cons([sym("sbfm"), 0, 0, 0, 31], __th_12))
                                                                                            )(cons([sym("ldr-w"), 0, 11, 0], __th_11))
                                                                                    )(cons([sym("add-r-lsl"), 11, 11, 6, 2], __th_10))
                                                                            )(cons([sym("add-i"), 11, 31, 0], __th_9))
                                                                    )(cons([sym("lbl"), ".Lr5a_jeq_lp"], __th_8))
                                                            )(cons([sym("movz"), 6, 0, 0], __th_7))
                                                    )(cons([sym("movz"), 27, 0, 0], __th_6))
                                            )(cons([sym("lbl"), ".Lr5a_jeq_y"], __th_5))
                                    )(cons([sym("add-i"), 10, 10, 384], __th_4))
                            )(cons([sym("cbz"), 0, ".Lr5a_jeq_y"], __th_3))
                    )(cons([sym("mov-rr"), 10, 21], __th_2))
            )(cons([sym("ldr-x"), 0, 31, 1064], __th_1))
    )(a4)
    __th_2 = xa_r5a_jenc_huff(__th_1)
    return xa_r5a_jenc_row_epilogue(__th_2)

# Top-level AArch64 NEON color leaf (`rt_r5_color_hw`: flt 9/10/11 row & strip color kernels).
# local
def xa_r5a_color_ir(lbl):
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
                                                                                        (lambda __th_11: cons([sym("ret")], __th_11))(cons([sym("str-x"), 31, 28, 224], __th_10))
                                                                                )(cons([sym("lbl"), ".Lr5a_col_r"], __th_9))
                                                                        )(cons([sym("movz"), 0, 0, 0], __th_8))
                                                                )(cons([sym("lbl"), ".Lr5a_col_z"], __th_7))
                                                        )(xa_r5a_color_onto(__th_6))
                                                )(xa_r5a_color_rgb420_onto(__th_5))
                                        )(xa_r5a_color_row_onto(__th_4))
                                )(cons([sym("ubfm"), 0, 0, 0, 3], __th_3))
                        )(cons([sym("ubfm"), 5, 0, 4, 7], __th_2))
                )(cons([sym("ubfm"), 15, 0, 12, 63], __th_1))
        )([[sym("lbl"), lbl]])
    )

# Top-level AArch64 NEON baseline/scaled JPEG decoder leaf (`rt_r5_jdec_hw`: flt 16 modes 0..6).
# local
def xa_r5a_jdec_ir(lbl):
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
                                                                                        (lambda __th_11: cons([sym("ret")], __th_11))(cons([sym("str-x"), 31, 28, 224], __th_10))
                                                                                )(cons([sym("lbl"), ".Lr5a_jd_r"], __th_9))
                                                                        )(cons([sym("movz"), 0, 0, 0], __th_8))
                                                                )(cons([sym("lbl"), ".Lr5a_jd_z"], __th_7))
                                                        )(xa_r5a_jdec_row_onto(__th_6))
                                                )(cons([sym("bcond"), "ne", ".Lr5a_jd_z"], __th_5))
                                        )(cons([sym("cmp-i"), 5, 2], __th_4))
                                )(cons([sym("ubfm"), 0, 0, 0, 3], __th_3))
                        )(cons([sym("ubfm"), 5, 0, 4, 7], __th_2))
                )(cons([sym("ubfm"), 15, 0, 12, 63], __th_1))
        )([[sym("lbl"), lbl]])
    )

# Top-level AArch64 NEON fused JPEG encoder leaf (`rt_r5_jenc_hw`: flt 15 modes 0/1/11/12/13).
# local
def xa_r5a_jenc_ir(lbl):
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
                                                                                                                                                        (lambda __th_19: cons([sym("ret")], __th_19))(cons([sym("str-x"), 31, 28, 224], __th_18))
                                                                                                                                                )(cons([sym("lbl"), ".Lr5a_je_r"], __th_17))
                                                                                                                                        )(cons([sym("movz"), 0, 0, 0], __th_16))
                                                                                                                                )(cons([sym("lbl"), ".Lr5a_je_z"], __th_15))
                                                                                                                        )(xa_r5a_jenc_row_onto(__th_14))
                                                                                                                )(cons([sym("bcond"), "ne", ".Lr5a_je_z"], __th_13))
                                                                                                        )(cons([sym("cmp-i"), 5, 11], __th_12))
                                                                                                )(cons([sym("bcond"), "eq", ".Lr5a_jenc_row"], __th_11))
                                                                                        )(cons([sym("cmp-i"), 5, 13], __th_10))
                                                                                )(cons([sym("bcond"), "eq", ".Lr5a_jenc_row"], __th_9))
                                                                        )(cons([sym("cmp-i"), 5, 12], __th_8))
                                                                )(cons([sym("bcond"), "eq", ".Lr5a_jenc_row"], __th_7))
                                                        )(cons([sym("cmp-i"), 5, 1], __th_6))
                                                )(cons([sym("bcond"), "eq", ".Lr5a_jenc_row"], __th_5))
                                        )(cons([sym("cmp-i"), 5, 0], __th_4))
                                )(cons([sym("ubfm"), 0, 0, 0, 3], __th_3))
                        )(cons([sym("ubfm"), 5, 0, 4, 7], __th_2))
                )(cons([sym("ubfm"), 15, 0, 12, 63], __th_1))
        )([[sym("lbl"), lbl]])
    )

# Dispatch R5 hand-assembled AArch64 NEON `a64-media-hw` routines by name (returns nil if not an R5 leaf).
def xa_a64_r5_media_leaf_ir(fname, lbl):
    if al_equal(fname, "rt_r5_png_unfilter_hw"):
        return xa_r5a_png_unfilter_ir(lbl)
    elif al_equal(fname, "rt_r5_media_ext_hw"):
        return xa_r5a_media_ext_ir(lbl)
    elif al_equal(fname, "rt_r5_inflate_hw"):
        return xa_r5a_inflate_ir(lbl)
    elif al_equal(fname, "rt_r5_color_hw"):
        return xa_r5a_color_ir(lbl)
    elif al_equal(fname, "rt_r5_jdec_hw"):
        return xa_r5a_jdec_ir(lbl)
    elif al_equal(fname, "rt_r5_jenc_hw"):
        return xa_r5a_jenc_ir(lbl)
    elif al_equal(fname, "rt_r5_vp8l_xform_hw"):
        return xa_r5a_vp8l_xform_ir(lbl)
    elif al_equal(fname, "rt_r5_idct8x8_hw"):
        return xa_r5a_idct8x8_ir(lbl)
    elif al_equal(fname, "rt_r5_fdct8x8_hw"):
        return xa_r5a_fdct8x8_ir(lbl)
    elif al_equal(fname, "rt_r5_vp8_lpf_hw"):
        return xa_r5a_vp8_lpf_ir(lbl)
    else:
        return None

