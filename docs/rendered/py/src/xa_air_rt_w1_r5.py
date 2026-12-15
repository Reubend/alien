# [Alien pure view (python) | 60 fns, 0 structs | 0 effectful]
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
def al_truthy(x): return x is not None and x is not False  # only nil is false (0, "", [] are true)
def al_num_eq(a, b): return type(a) is type(b) and type(a) in (int, float) and a == b  # =: strict numeric equality (bool != int, int != float)
def al_div(a, b):  # integers: floored division; floats: IEEE 754 division; mixing int and float is an error
    if type(a) is int and type(b) is int: return a // b
    if type(a) is float and type(b) is float:
        if b == 0.0:
            if a == 0.0 or a != a: return float("nan")
            return float("-inf") if ((a < 0.0) != (str(b) == "-0.0")) else float("inf")
        return a / b
    raise TypeError("Cannot mix integer and float operands")
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Map natural 8x8 index (0..63) to JPEG zigzag index (0..63) for the read-only FDCT table.
# local
def xa_air_rt_w1r5_n2z_one(nat):
    r = (nat >> 3)
    c = (nat & 7)
    s = al_wrap((r + c))
    if (s <= 7):
        tri = (al_wrap((s * al_wrap((s + 1)))) >> 1)
        if al_num_eq((s & 1), 0):
            return al_wrap((tri + c))
        else:
            return al_wrap((tri + r))
    else:
        s2 = al_wrap((14 - s))
        tri = al_wrap((64 - (al_wrap((al_wrap((s2 + 1)) * al_wrap((s2 + 2)))) >> 1)))
        if al_num_eq((s & 1), 0):
            return al_wrap((tri + al_wrap((c - al_wrap((s - 7))))))
        else:
            return al_wrap((tri + al_wrap((r - al_wrap((s - 7))))))

# Append 64-byte nat->zz table onto reversed accumulator acc (occupies bytes 1024..1087 of rt_d_w1r5_qrecip).
# local
def xa_air_rt_w1r5_n2z_loop(i, acc):
    if (i >= 64):
        return reverse(acc)
    else:
        return xa_air_rt_w1r5_n2z_loop(al_wrap((i + 1)), cons(xa_air_rt_w1r5_n2z_one(i), acc))

# Build 256-entry LE u32 table of exact 24-bit reciprocals ((1 << 24) + q - 1) / q for q=1..255 (entry 0 = 0),
# followed by 64-byte nat->zz lookup table at byte offset 1024.
# local
def xa_air_rt_w1r5_qrecip_loop(q, acc):
    if (q >= 256):
        return xa_air_rt_w1r5_n2z_loop(0, acc)
    else:
        r = (0 if al_num_eq(q, 0) else al_div(al_wrap((16777215 + q)), q))
        return xa_air_rt_w1r5_qrecip_loop(al_wrap((q + 1)), xa_macho_push_u32(r, acc))

# Returns the 1088-byte read-only FDCT table (1024B 24-bit reciprocals + 64B nat->zz at offset 1024).
def xa_air_rt_w1r5_qrecip_bytes():
    return xa_air_rt_w1r5_qrecip_loop(0, None)

# Clone an i64-vec (charging sandbox copy fuel when sb == 2) keeping dst GC-rooted across rt_alloc.
# local
def xa_air_rt_w1r5_clone_i64v_routine():
    return [
        sym("routine"),
        "rt_w1f_clone_i64v",
        [[sym("dst"), sym("val")], [sym("dlen"), sym("i64")], [sym("sb"), sym("i64")]],
        sym("->"),
        [sym("val")],
        [
            sym("let"),
            [[sym("total"), sym("i64"), [sym("and"), [sym("+"), [sym("shl"), sym("dlen"), 3], 23], -8]]],
            [
                sym("if"),
                [sym("=="), sym("sb"), 2],
                [sym("call-void"), "rt_w1d_sb_charge", [sym("shr"), sym("total"), 6]]
            ],
            [
                sym("let*"),
                [
                    [sym("obj"), sym("i64"), [sym("call"), "rt_alloc", sym("total")]],
                    [sym("dsrc"), sym("i64"), [sym("-"), [sym("val->i64"), sym("dst")], 5]]
                ],
                [
                    sym("memcpy"),
                    [sym("i64->ptr"), [sym("+"), sym("obj"), 8]],
                    [sym("i64->ptr"), [sym("+"), sym("dsrc"), 8]],
                    [sym("-"), sym("total"), 8]
                ],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("obj")],
                    0,
                    [sym("or"), [sym("shl"), sym("total"), 8], 136]
                ],
                [sym("ret"), [sym("i64->val"), [sym("or"), sym("obj"), 5]]]
            ]
        ]
    ]

# Hardware leaf stubs for all 5 R5 codec builtins (return 0 when not overridden by target SIMD leaf).
# local
def xa_air_rt_w1r5_hw_stubs():
    return [
        [
            sym("routine"),
            "rt_r5_png_unfilter_hw",
            [
                [sym("fbm"), sym("i64")],
                [sym("dp"), sym("i64")],
                [sym("rp"), sym("i64")],
                [sym("pp"), sym("i64")],
                [sym("rb"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("noinline"), sym("x64-hw-leaf"), sym("a64-media-hw")],
            [sym("ret"), 0]
        ],
        [
            sym("routine"),
            "rt_r5_media_ext_hw",
            [
                [sym("fbm"), sym("i64")],
                [sym("dp"), sym("i64")],
                [sym("rp"), sym("i64")],
                [sym("pp"), sym("i64")],
                [sym("rb"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("noinline"), sym("a64-media-hw")],
            [sym("ret"), 0]
        ],
        [
            sym("routine"),
            "rt_r5_inflate_hw",
            [
                [sym("fbm"), sym("i64")],
                [sym("dp"), sym("i64")],
                [sym("rp"), sym("i64")],
                [sym("pp"), sym("i64")],
                [sym("rb"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("noinline"), sym("a64-media-hw")],
            [sym("ret"), 0]
        ],
        [
            sym("routine"),
            "rt_r5_color_hw",
            [
                [sym("fbm"), sym("i64")],
                [sym("dp"), sym("i64")],
                [sym("rp"), sym("i64")],
                [sym("pp"), sym("i64")],
                [sym("rb"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("noinline"), sym("a64-media-hw")],
            [sym("ret"), 0]
        ],
        [
            sym("routine"),
            "rt_r5_jdec_hw",
            [
                [sym("fbm"), sym("i64")],
                [sym("dp"), sym("i64")],
                [sym("rp"), sym("i64")],
                [sym("pp"), sym("i64")],
                [sym("rb"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("noinline"), sym("a64-media-hw")],
            [sym("ret"), 0]
        ],
        [
            sym("routine"),
            "rt_r5_jenc_hw",
            [
                [sym("fbm"), sym("i64")],
                [sym("dp"), sym("i64")],
                [sym("rp"), sym("i64")],
                [sym("pp"), sym("i64")],
                [sym("rb"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("noinline"), sym("a64-media-hw")],
            [sym("ret"), 0]
        ],
        [
            sym("routine"),
            "rt_r5_vp8l_xform_hw",
            [
                [sym("opm"), sym("i64")],
                [sym("dp"), sym("i64")],
                [sym("pp"), sym("i64")],
                [sym("px"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("noinline"), sym("x64-hw-leaf"), sym("a64-media-hw")],
            [sym("ret"), 0]
        ],
        [
            sym("routine"),
            "rt_r5_idct8x8_hw",
            [
                [sym("dp"), sym("i64")],
                [sym("stride4"), sym("i64")],
                [sym("cp"), sym("i64")],
                [sym("mode"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("noinline"), sym("x64-hw-leaf"), sym("a64-media-hw")],
            [sym("ret"), 0]
        ],
        [
            sym("routine"),
            "rt_r5_fdct8x8_hw",
            [
                [sym("wsp"), sym("i64")],
                [sym("coff"), sym("i64")],
                [sym("sp"), sym("i64")],
                [sym("stride"), sym("i64")],
                [sym("qp"), sym("i64")],
                [sym("rtab"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("noinline"), sym("x64-hw-leaf"), sym("a64-media-hw")],
            [sym("ret"), 0]
        ],
        [
            sym("routine"),
            "rt_r5_vp8_lpf_hw",
            [
                [sym("mcm"), sym("i64")],
                [sym("dp"), sym("i64")],
                [sym("stride"), sym("i64")],
                [sym("blh"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("noinline"), sym("x64-hw-leaf"), sym("a64-media-hw")],
            [sym("ret"), 0]
        ]
    ]

# Portable exact scalar PNG row unfilter starting at byte index `start` (filter 0/1/5/6 never touch pp).
# local
def xa_air_rt_w1r5_png_sw_routine():
    return [
        sym("routine"),
        "rt_w1r5_png_unfilter_sw",
        [
            [sym("flt"), sym("i64")],
            [sym("bpp"), sym("i64")],
            [sym("dp"), sym("i64")],
            [sym("rp"), sym("i64")],
            [sym("pp"), sym("i64")],
            [sym("rb"), sym("i64")],
            [sym("start"), sym("i64")]
        ],
        sym("->"),
        None,
        [sym("attrs"), sym("noguard")],
        [
            sym("let"),
            [[sym("i"), sym("i64"), sym("start")]],
            [
                sym("while"),
                [sym("<"), sym("i"), sym("rb")],
                [
                    sym("let*"),
                    [
                        [
                            sym("x"),
                            sym("i64"),
                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("rp")], sym("i")]]
                        ],
                        [sym("r"), sym("i64"), sym("x")]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("=="), sym("flt"), 1], [sym("=="), sym("flt"), 6]],
                        [
                            sym("if"),
                            [sym(">="), sym("i"), sym("bpp")],
                            [
                                sym("set!"),
                                sym("r"),
                                [
                                    sym("+"),
                                    sym("x"),
                                    [
                                        sym("zext"),
                                        sym("i64"),
                                        [sym("load"), sym("i8"), [sym("i64->ptr"), sym("dp")], [sym("-"), sym("i"), sym("bpp")]]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("flt"), 2],
                            [
                                sym("set!"),
                                sym("r"),
                                [
                                    sym("+"),
                                    sym("x"),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("pp")], sym("i")]]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("flt"), 3],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("lf"),
                                            sym("i64"),
                                            [
                                                sym("if"),
                                                [sym(">="), sym("i"), sym("bpp")],
                                                [
                                                    sym("zext"),
                                                    sym("i64"),
                                                    [sym("load"), sym("i8"), [sym("i64->ptr"), sym("dp")], [sym("-"), sym("i"), sym("bpp")]]
                                                ],
                                                0
                                            ]
                                        ],
                                        [
                                            sym("up"),
                                            sym("i64"),
                                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("pp")], sym("i")]]
                                        ]
                                    ],
                                    [sym("set!"), sym("r"), [sym("+"), sym("x"), [sym("shr"), [sym("+"), sym("lf"), sym("up")], 1]]]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), sym("flt"), 5],
                                    [
                                        sym("if"),
                                        [sym(">="), sym("i"), sym("bpp")],
                                        [
                                            sym("set!"),
                                            sym("r"),
                                            [
                                                sym("+"),
                                                sym("x"),
                                                [
                                                    sym("shr"),
                                                    [
                                                        sym("zext"),
                                                        sym("i64"),
                                                        [sym("load"), sym("i8"), [sym("i64->ptr"), sym("dp")], [sym("-"), sym("i"), sym("bpp")]]
                                                    ],
                                                    1
                                                ]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("flt"), 4],
                                        [
                                            sym("let*"),
                                            [
                                                [
                                                    sym("lf"),
                                                    sym("i64"),
                                                    [
                                                        sym("if"),
                                                        [sym(">="), sym("i"), sym("bpp")],
                                                        [
                                                            sym("zext"),
                                                            sym("i64"),
                                                            [sym("load"), sym("i8"), [sym("i64->ptr"), sym("dp")], [sym("-"), sym("i"), sym("bpp")]]
                                                        ],
                                                        0
                                                    ]
                                                ],
                                                [
                                                    sym("up"),
                                                    sym("i64"),
                                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("pp")], sym("i")]]
                                                ],
                                                [
                                                    sym("ul"),
                                                    sym("i64"),
                                                    [
                                                        sym("if"),
                                                        [sym(">="), sym("i"), sym("bpp")],
                                                        [
                                                            sym("zext"),
                                                            sym("i64"),
                                                            [sym("load"), sym("i8"), [sym("i64->ptr"), sym("pp")], [sym("-"), sym("i"), sym("bpp")]]
                                                        ],
                                                        0
                                                    ]
                                                ],
                                                [sym("p"), sym("i64"), [sym("-"), [sym("+"), sym("lf"), sym("up")], sym("ul")]],
                                                [sym("da"), sym("i64"), [sym("-"), sym("p"), sym("lf")]],
                                                [sym("pa"), sym("i64"), [sym("if"), [sym("<"), sym("da"), 0], [sym("-"), 0, sym("da")], sym("da")]],
                                                [sym("db"), sym("i64"), [sym("-"), sym("p"), sym("up")]],
                                                [sym("pb"), sym("i64"), [sym("if"), [sym("<"), sym("db"), 0], [sym("-"), 0, sym("db")], sym("db")]],
                                                [sym("dc"), sym("i64"), [sym("-"), sym("p"), sym("ul")]],
                                                [sym("pc"), sym("i64"), [sym("if"), [sym("<"), sym("dc"), 0], [sym("-"), 0, sym("dc")], sym("dc")]],
                                                [
                                                    sym("pr"),
                                                    sym("i64"),
                                                    [
                                                        sym("if"),
                                                        [sym("and"), [sym("<="), sym("pa"), sym("pb")], [sym("<="), sym("pa"), sym("pc")]],
                                                        sym("lf"),
                                                        [sym("if"), [sym("<="), sym("pb"), sym("pc")], sym("up"), sym("ul")]
                                                    ]
                                                ]
                                            ],
                                            [sym("set!"), sym("r"), [sym("+"), sym("x"), sym("pr")]]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("store"),
                        sym("i8"),
                        [sym("i64->ptr"), sym("dp")],
                        sym("i"),
                        [sym("trunc"), sym("i8"), sym("r")]
                    ]
                ],
                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
            ]
        ]
    ]

# Portable fallback for extended media ops flt 7..8 (pal8 RGB/RGBA LUT expand) and flt 12 (i32-vec -> u8-vec pack).
# Returns 0 on success or -1 if flt 7 encountered a negative (out-of-range) LUT entry.
# local
def xa_air_rt_w1r5_media_ext_sw_routine():
    return [
        sym("routine"),
        "rt_w1r5_media_ext_sw",
        [
            [sym("flt"), sym("i64")],
            [sym("bpp"), sym("i64")],
            [sym("dp"), sym("i64")],
            [sym("rp"), sym("i64")],
            [sym("pp"), sym("i64")],
            [sym("rb"), sym("i64")]
        ],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [
            sym("let"),
            [[sym("i"), sym("i64"), 0], [sym("bad"), sym("i64"), 0]],
            [
                sym("if"),
                [sym("=="), sym("flt"), 7],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("rb")],
                    [
                        sym("let*"),
                        [
                            [
                                sym("idx"),
                                sym("i64"),
                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("rp")], sym("i")]]
                            ],
                            [
                                sym("v"),
                                sym("i64"),
                                [
                                    sym("sext"),
                                    sym("i64"),
                                    [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pp")], [sym("shl"), sym("idx"), 2]]
                                ]
                            ],
                            [sym("o"), sym("i64"), [sym("*"), sym("i"), 3]]
                        ],
                        [sym("set!"), sym("bad"), [sym("or"), sym("bad"), sym("v")]],
                        [
                            sym("store"),
                            sym("i8"),
                            [sym("i64->ptr"), sym("dp")],
                            sym("o"),
                            [sym("trunc"), sym("i8"), sym("v")]
                        ],
                        [
                            sym("store"),
                            sym("i8"),
                            [sym("i64->ptr"), sym("dp")],
                            [sym("+"), sym("o"), 1],
                            [sym("trunc"), sym("i8"), [sym("shr"), sym("v"), 8]]
                        ],
                        [
                            sym("store"),
                            sym("i8"),
                            [sym("i64->ptr"), sym("dp")],
                            [sym("+"), sym("o"), 2],
                            [sym("trunc"), sym("i8"), [sym("shr"), sym("v"), 16]]
                        ],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("flt"), 8],
                    [
                        sym("while"),
                        [sym("<"), sym("i"), sym("rb")],
                        [
                            sym("let*"),
                            [
                                [
                                    sym("idx"),
                                    sym("i64"),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("rp")], sym("i")]]
                                ],
                                [
                                    sym("v"),
                                    sym("i32"),
                                    [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pp")], [sym("shl"), sym("idx"), 2]]
                                ]
                            ],
                            [sym("store"), sym("i32"), [sym("i64->ptr"), sym("dp")], [sym("shl"), sym("i"), 2], sym("v")],
                            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("flt"), 12],
                        [
                            sym("if"),
                            [sym("or"), [sym("=="), sym("bpp"), 0], [sym("=="), sym("bpp"), 3]],
                            [
                                sym("progn"),
                                [
                                    sym("memcpy"),
                                    [sym("i64->ptr"), sym("dp")],
                                    [sym("i64->ptr"), sym("rp")],
                                    [sym("shl"), sym("rb"), 2]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), sym("bpp"), 3],
                                    [
                                        sym("let"),
                                        [[sym("j"), sym("i64"), 2047]],
                                        [
                                            sym("while"),
                                            [sym(">="), sym("j"), 0],
                                            [
                                                sym("let"),
                                                [
                                                    [
                                                        sym("e0"),
                                                        sym("i64"),
                                                        [
                                                            sym("zext"),
                                                            sym("i64"),
                                                            [sym("load"), sym("i32"), [sym("i64->ptr"), sym("dp")], [sym("shl"), sym("j"), 2]]
                                                        ]
                                                    ]
                                                ],
                                                [
                                                    sym("if"),
                                                    [sym("and"), [sym(">="), sym("e0"), 16777216], [sym("<"), sym("e0"), 33554432]],
                                                    [
                                                        sym("let"),
                                                        [[sym("l0"), sym("i64"), [sym("and"), sym("e0"), 15]]],
                                                        [
                                                            sym("if"),
                                                            [sym("<="), sym("l0"), 10],
                                                            [
                                                                sym("let"),
                                                                [
                                                                    [
                                                                        sym("e1"),
                                                                        sym("i64"),
                                                                        [
                                                                            sym("zext"),
                                                                            sym("i64"),
                                                                            [
                                                                                sym("load"),
                                                                                sym("i32"),
                                                                                [sym("i64->ptr"), sym("dp")],
                                                                                [sym("shl"), [sym("shr"), sym("j"), sym("l0")], 2]
                                                                            ]
                                                                        ]
                                                                    ]
                                                                ],
                                                                [
                                                                    sym("if"),
                                                                    [sym("and"), [sym(">="), sym("e1"), 16777216], [sym("<"), sym("e1"), 33554432]],
                                                                    [
                                                                        sym("let"),
                                                                        [[sym("tot"), sym("i64"), [sym("+"), sym("l0"), [sym("and"), sym("e1"), 15]]]],
                                                                        [
                                                                            sym("if"),
                                                                            [sym("<="), sym("tot"), 11],
                                                                            [
                                                                                sym("let"),
                                                                                [
                                                                                    [
                                                                                        sym("v"),
                                                                                        sym("i64"),
                                                                                        [
                                                                                            sym("or"),
                                                                                            33554432,
                                                                                            [
                                                                                                sym("or"),
                                                                                                [sym("shl"), [sym("and"), sym("e1"), 65280], 8],
                                                                                                [sym("or"), [sym("and"), sym("e0"), 65280], sym("tot")]
                                                                                            ]
                                                                                        ]
                                                                                    ]
                                                                                ],
                                                                                [
                                                                                    sym("store"),
                                                                                    sym("i32"),
                                                                                    [sym("i64->ptr"), sym("dp")],
                                                                                    [sym("shl"), sym("j"), 2],
                                                                                    [sym("trunc"), sym("i32"), sym("v")]
                                                                                ]
                                                                            ]
                                                                        ]
                                                                    ]
                                                                ]
                                                            ]
                                                        ]
                                                    ]
                                                ]
                                            ],
                                            [sym("set!"), sym("j"), [sym("-"), sym("j"), 1]]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                sym("while"),
                                [sym("<"), sym("i"), sym("rb")],
                                [
                                    sym("let*"),
                                    [
                                        [
                                            sym("w"),
                                            sym("i64"),
                                            [
                                                sym("zext"),
                                                sym("i64"),
                                                [sym("load"), sym("i32"), [sym("i64->ptr"), sym("rp")], [sym("shl"), sym("i"), 2]]
                                            ]
                                        ],
                                        [sym("b0"), sym("i64"), [sym("and"), sym("w"), 255]],
                                        [sym("g0"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), 8], 255]],
                                        [sym("r0"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), 16], 255]],
                                        [sym("a0"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), 24], 255]],
                                        [
                                            sym("b1"),
                                            sym("i64"),
                                            [
                                                sym("if"),
                                                [sym("=="), sym("bpp"), 2],
                                                [sym("and"), [sym("+"), sym("b0"), sym("g0")], 255],
                                                sym("b0")
                                            ]
                                        ],
                                        [
                                            sym("r1"),
                                            sym("i64"),
                                            [
                                                sym("if"),
                                                [sym("=="), sym("bpp"), 2],
                                                [sym("and"), [sym("+"), sym("r0"), sym("g0")], 255],
                                                sym("r0")
                                            ]
                                        ],
                                        [
                                            sym("px"),
                                            sym("i64"),
                                            [
                                                sym("or"),
                                                sym("r1"),
                                                [
                                                    sym("or"),
                                                    [sym("shl"), sym("g0"), 8],
                                                    [sym("or"), [sym("shl"), sym("b1"), 16], [sym("shl"), sym("a0"), 24]]
                                                ]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("store"),
                                        sym("i32"),
                                        [sym("i64->ptr"), sym("dp")],
                                        [sym("shl"), sym("i"), 2],
                                        [sym("trunc"), sym("i32"), sym("px")]
                                    ],
                                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            [sym("ret"), [sym("if"), [sym("<"), sym("bad"), 0], -1, 0]]
        ]
    ]

# Checked extended media-pack dispatcher (flt 7=pal8 RGB24, 8=pal8 RGBA32, 12=i32-vec->u8-vec copy/swizzle/green).
# Multi-row ft==0 pal8 RGB24 expander (flt=7 bpp=11): expands nrows rows in ONE call (replaces 630 Alien calls!).
# local
def xa_air_rt_w1r5_pal8_rows_routine():
    return [
        sym("routine"),
        "rt_w1r5_pal8_rows",
        [
            [sym("dst"), sym("val")],
            [sym("doff"), sym("i64")],
            [sym("raw"), sym("val")],
            [sym("roff"), sym("i64")],
            [sym("prev"), sym("val")],
            [sym("nrows"), sym("i64")],
            [sym("rb"), sym("i64")],
            [sym("affine"), sym("i64")]
        ],
        sym("->"),
        [sym("val")],
        [
            sym("let"),
            [
                [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]],
                [sym("rw"), sym("i64"), [sym("val->i64"), sym("raw")]],
                [sym("pw"), sym("i64"), [sym("val->i64"), sym("prev")]]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("and"), sym("rw"), 7], 5],
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], -5], 248], 248]
                ],
                [sym("tailcall"), "rt_err_type_val"]
            ],
            [
                sym("let*"),
                [
                    [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3]],
                    [sym("rlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 3]],
                    [sym("plen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw")], 3]],
                    [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]],
                    [sym("rstep"), sym("i64"), [sym("+"), sym("rb"), 1]],
                    [sym("dstep"), sym("i64"), [sym("*"), sym("rb"), 3]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("<"), sym("rb"), 1],
                        [sym("u>"), sym("rb"), 65536],
                        [sym("<"), sym("nrows"), 0],
                        [sym("u>"), sym("nrows"), 65536],
                        [sym("<"), sym("plen"), 1024],
                        [sym("u>"), sym("doff"), sym("dlen")],
                        [sym("u>"), [sym("*"), sym("nrows"), sym("dstep")], [sym("-"), sym("dlen"), sym("doff")]],
                        [sym("u>"), sym("roff"), sym("rlen")],
                        [sym("u>"), [sym("*"), sym("nrows"), sym("rstep")], [sym("-"), sym("rlen"), sym("roff")]]
                    ],
                    [sym("tailcall"), "rt_prim_oob_val"]
                ],
                [sym("if"), [sym("=="), sym("nrows"), 0], [sym("ret"), sym("dst")]],
                [
                    sym("if"),
                    [sym("=="), sym("sb"), 2],
                    [
                        sym("call-void"),
                        "rt_w1d_sb_charge",
                        [sym("+"), 1, [sym("shr"), [sym("*"), sym("nrows"), sym("rb")], 4]]
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [
                            sym("in_p"),
                            sym("i64"),
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("!="), sym("affine"), 0],
                                    [sym("!="), sym("sb"), 2],
                                    [sym("!="), sym("dw"), sym("rw")],
                                    [sym("!="), sym("dw"), sym("pw")],
                                    [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), sym("dw"), 5]], 1]
                                ],
                                1,
                                0
                            ]
                        ],
                        [
                            sym("out"),
                            sym("val"),
                            [
                                sym("if"),
                                [sym("!="), sym("in_p"), 0],
                                sym("dst"),
                                [sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
                            ]
                        ],
                        [sym("dp"), sym("i64"), [sym("+"), [sym("+"), [sym("val->i64"), sym("out")], 11], sym("doff")]],
                        [sym("rp"), sym("i64"), [sym("+"), [sym("+"), [sym("val->i64"), sym("raw")], 11], sym("roff")]],
                        [sym("pp"), sym("i64"), [sym("+"), [sym("val->i64"), sym("prev")], 11]],
                        [sym("use_hw"), sym("i64"), 0],
                        [sym("r"), sym("i64"), 0],
                        [sym("ok"), sym("i64"), 1]
                    ],
                    [
                        sym("impl"),
                        [sym("wasm32"), [sym("progn")]],
                        [sym("windows"), [sym("progn")]],
                        [
                            sym("aarch64"),
                            [
                                sym("if"),
                                [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 4], 0],
                                [sym("set!"), sym("use_hw"), 1]
                            ]
                        ],
                        [
                            sym("portable"),
                            [
                                sym("if"),
                                [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 12], 0],
                                [sym("set!"), sym("use_hw"), 1]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("and"), [sym("=="), sym("use_hw"), 1], [sym("<="), sym("nrows"), 65535]],
                        [
                            sym("let"),
                            [[sym("hd"), sym("i64"), 0]],
                            [
                                sym("impl"),
                                [sym("wasm32"), [sym("progn")]],
                                [sym("windows"), [sym("progn")]],
                                [
                                    sym("aarch64"),
                                    [
                                        sym("set!"),
                                        sym("hd"),
                                        [
                                            sym("call"),
                                            "rt_r5_media_ext_hw",
                                            [sym("or"), 55, [sym("shl"), sym("nrows"), 12]],
                                            sym("dp"),
                                            sym("rp"),
                                            sym("pp"),
                                            sym("rb")
                                        ]
                                    ]
                                ],
                                [
                                    sym("portable"),
                                    [
                                        sym("set!"),
                                        sym("hd"),
                                        [
                                            sym("call"),
                                            "rt_r5_png_unfilter_hw",
                                            [sym("or"), 55, [sym("shl"), sym("nrows"), 12]],
                                            sym("dp"),
                                            sym("rp"),
                                            sym("pp"),
                                            sym("rb")
                                        ]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("hd"), sym("rb")],
                                [sym("ret"), sym("out")],
                                [sym("ret"), [sym("call"), "rt_b_u8_vec_make", [sym("i64->val"), 0], [sym("i64->val"), 0]]]
                            ]
                        ]
                    ],
                    [
                        sym("while"),
                        [sym("and"), [sym("<"), sym("r"), sym("nrows")], [sym("=="), sym("ok"), 1]],
                        [
                            sym("if"),
                            [sym("!="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("rp")], 0]], 0],
                            [sym("set!"), sym("ok"), 0],
                            [
                                sym("if"),
                                [
                                    sym("<"),
                                    [
                                        sym("call"),
                                        "rt_w1r5_media_ext_sw",
                                        7,
                                        3,
                                        sym("dp"),
                                        [sym("+"), sym("rp"), 1],
                                        sym("pp"),
                                        sym("rb")
                                    ],
                                    0
                                ],
                                [sym("set!"), sym("ok"), 0]
                            ]
                        ],
                        [sym("set!"), sym("dp"), [sym("+"), sym("dp"), sym("dstep")]],
                        [sym("set!"), sym("rp"), [sym("+"), sym("rp"), sym("rstep")]],
                        [sym("set!"), sym("r"), [sym("+"), sym("r"), 1]]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("ok"), 0],
                        [sym("ret"), [sym("call"), "rt_b_u8_vec_make", [sym("i64->val"), 0], [sym("i64->val"), 0]]],
                        [sym("ret"), sym("out")]
                    ]
                ]
            ]
        ]
    ]

# Direct checked entrypoint for flt=7 bpp=11 multi-row pal8 expansion (tree-shakes independent of media_row).
# local
def xa_air_rt_w1r5_pal8_rows_ext_routine():
    return [
        sym("routine"),
        "rt_w1r5_pal8_rows_ext",
        [
            [sym("flt_v"), sym("val")],
            [sym("bpp_v"), sym("val")],
            [sym("dst"), sym("val")],
            [sym("doff_v"), sym("val")],
            [sym("raw"), sym("val")],
            [sym("roff_v"), sym("val")],
            [sym("prev"), sym("val")],
            [sym("poff_v"), sym("val")],
            [sym("rb_v"), sym("val")],
            [sym("affine"), sym("i64")]
        ],
        sym("->"),
        [sym("val")],
        [
            sym("let"),
            [
                [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]],
                [sym("pw"), sym("i64"), [sym("val->i64"), sym("prev")]]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("and"), sym("dw"), 7], 5],
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], -5], 248], 248]
                ],
                [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("and"), sym("pw"), 7], 5],
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw")], -5], 248], 248]
                ],
                [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("pw")]
            ],
            [
                sym("if"),
                [
                    sym("!="),
                    [sym("and"), [sym("or"), [sym("val->i64"), sym("flt_v")], [sym("val->i64"), sym("bpp_v")]], 7],
                    0
                ],
                [sym("tailcall"), "rt_w1d_err_not_num_val"]
            ],
            [
                sym("if"),
                [
                    sym("!="),
                    [
                        sym("and"),
                        [
                            sym("or"),
                            [sym("val->i64"), sym("doff_v")],
                            [
                                sym("or"),
                                [sym("val->i64"), sym("roff_v")],
                                [sym("or"), [sym("val->i64"), sym("poff_v")], [sym("val->i64"), sym("rb_v")]]
                            ]
                        ],
                        7
                    ],
                    0
                ],
                [sym("tailcall"), "rt_prim_oob_val"]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("sar"), [sym("val->i64"), sym("flt_v")], 3], 7],
                    [sym("!="), [sym("sar"), [sym("val->i64"), sym("bpp_v")], 3], 11]
                ],
                [sym("tailcall"), "rt_prim_oob_val"]
            ],
            [
                sym("tailcall"),
                "rt_w1r5_pal8_rows",
                sym("dst"),
                [sym("sar"), [sym("val->i64"), sym("doff_v")], 3],
                sym("raw"),
                [sym("sar"), [sym("val->i64"), sym("roff_v")], 3],
                sym("prev"),
                [sym("sar"), [sym("val->i64"), sym("poff_v")], 3],
                [sym("sar"), [sym("val->i64"), sym("rb_v")], 3],
                sym("affine")
            ]
        ]
    ]

# Direct checked alpha-splice entrypoint for flt=12 bpp=4 (tree-shakes free of rt_r5_media_ext_hw on WebP-only builds).
# local
def xa_air_rt_w1r5_alpha_splice_ext_routine():
    return [
        sym("routine"),
        "rt_w1r5_alpha_splice_ext",
        [
            [sym("flt_v"), sym("val")],
            [sym("bpp_v"), sym("val")],
            [sym("dst"), sym("val")],
            [sym("doff_v"), sym("val")],
            [sym("raw"), sym("val")],
            [sym("roff_v"), sym("val")],
            [sym("prev"), sym("val")],
            [sym("poff_v"), sym("val")],
            [sym("rb_v"), sym("val")],
            [sym("affine"), sym("i64")]
        ],
        sym("->"),
        [sym("val")],
        [
            sym("let"),
            [
                [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]],
                [sym("rw"), sym("i64"), [sym("val->i64"), sym("raw")]],
                [sym("pw"), sym("i64"), [sym("val->i64"), sym("prev")]]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("and"), sym("dw"), 7], 5],
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], -5], 248], 248]
                ],
                [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("and"), sym("pw"), 7], 5],
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw")], -5], 248], 248]
                ],
                [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("pw")]
            ],
            [
                sym("if"),
                [
                    sym("!="),
                    [sym("and"), [sym("or"), [sym("val->i64"), sym("flt_v")], [sym("val->i64"), sym("bpp_v")]], 7],
                    0
                ],
                [sym("tailcall"), "rt_w1d_err_not_num_val"]
            ],
            [
                sym("if"),
                [
                    sym("!="),
                    [
                        sym("and"),
                        [
                            sym("or"),
                            [sym("val->i64"), sym("doff_v")],
                            [
                                sym("or"),
                                [sym("val->i64"), sym("roff_v")],
                                [sym("or"), [sym("val->i64"), sym("poff_v")], [sym("val->i64"), sym("rb_v")]]
                            ]
                        ],
                        7
                    ],
                    0
                ],
                [sym("tailcall"), "rt_prim_oob_val"]
            ],
            [
                sym("let*"),
                [
                    [sym("flt"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("flt_v")], 3]],
                    [sym("bpp"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("bpp_v")], 3]],
                    [sym("doff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("doff_v")], 3]],
                    [sym("roff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("roff_v")], 3]],
                    [sym("rb"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("rb_v")], 3]],
                    [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3]],
                    [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), sym("flt"), 12],
                        [sym("!="), sym("bpp"), 4],
                        [sym("u>"), sym("doff"), sym("dlen")],
                        [sym("<"), sym("rb"), 0]
                    ],
                    [sym("tailcall"), "rt_prim_oob_val"]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("rw"), 7], 5],
                        [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], -5], 248], 248]
                    ],
                    [sym("tailcall"), "rt_err_type_val"]
                ],
                [
                    sym("let"),
                    [[sym("rlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 3]]],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("u>"), sym("roff"), sym("rlen")],
                            [sym("u>"), sym("rb"), [sym("-"), sym("rlen"), sym("roff")]],
                            [sym("u>"), sym("rb"), [sym("shr"), [sym("-"), sym("dlen"), sym("doff")], 2]]
                        ],
                        [sym("tailcall"), "rt_prim_oob_val"]
                    ],
                    [sym("if"), [sym("=="), sym("rb"), 0], [sym("ret"), sym("dst")]],
                    [
                        sym("if"),
                        [sym("=="), sym("sb"), 2],
                        [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1, [sym("shr"), sym("rb"), 4]]]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("dbytes"), sym("i64"), [sym("shl"), sym("rb"), 2]],
                            [
                                sym("r_ov"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("=="), sym("dw"), sym("rw")],
                                        [
                                            sym("or"),
                                            [
                                                sym("and"),
                                                [sym("u<"), sym("roff"), sym("doff")],
                                                [sym("u<"), [sym("-"), sym("doff"), sym("roff")], sym("rb")]
                                            ],
                                            [
                                                sym("and"),
                                                [sym("u<="), sym("doff"), sym("roff")],
                                                [sym("u<"), [sym("-"), sym("roff"), sym("doff")], sym("dbytes")]
                                            ]
                                        ]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            [
                                sym("in_p"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("!="), sym("affine"), 0],
                                        [sym("!="), sym("sb"), 2],
                                        [sym("=="), sym("r_ov"), 0],
                                        [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), sym("dw"), 5]], 1]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            [
                                sym("out"),
                                sym("val"),
                                [
                                    sym("if"),
                                    [sym("!="), sym("in_p"), 0],
                                    sym("dst"),
                                    [sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
                                ]
                            ],
                            [sym("dp"), sym("i64"), [sym("+"), [sym("+"), [sym("val->i64"), sym("out")], 11], sym("doff")]],
                            [sym("rp"), sym("i64"), [sym("+"), [sym("+"), [sym("val->i64"), sym("raw")], 11], sym("roff")]],
                            [sym("i"), sym("i64"), 0]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("i"), sym("rb")],
                            [
                                sym("store"),
                                sym("i8"),
                                [sym("i64->ptr"), sym("dp")],
                                [sym("+"), [sym("shl"), sym("i"), 2], 3],
                                [sym("load"), sym("i8"), [sym("i64->ptr"), sym("rp")], sym("i")]
                            ],
                            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                        ],
                        [sym("ret"), sym("out")]
                    ]
                ]
            ]
        ]
    ]

# Contract for flt 7: LUT entries are 32-bit LE RGB24 with bit 31 = 1 (negative s32) as OOB sentinel; on any OOB
# entry both HW and SW return an empty 0-byte u8-vec sentinel (pure callers check len==0 without requiring !try).
# Single-row media-pack core (flt 7/8/12, excluding flt=7 bpp=11 pal8_rows so JPEG/WebP drop pal8_rows).
# local
def xa_air_rt_w1r5_media_row_ext_routine():
    return [
        sym("routine"),
        "rt_w1r5_media_row_ext",
        [
            [sym("flt_v"), sym("val")],
            [sym("bpp_v"), sym("val")],
            [sym("dst"), sym("val")],
            [sym("doff_v"), sym("val")],
            [sym("raw"), sym("val")],
            [sym("roff_v"), sym("val")],
            [sym("prev"), sym("val")],
            [sym("poff_v"), sym("val")],
            [sym("rb_v"), sym("val")],
            [sym("affine"), sym("i64")]
        ],
        sym("->"),
        [sym("val")],
        [
            sym("if"),
            [
                sym("and"),
                [sym("=="), [sym("val->i64"), sym("flt_v")], 96],
                [sym("=="), [sym("val->i64"), sym("bpp_v")], 32]
            ],
            [
                sym("tailcall"),
                "rt_w1r5_alpha_splice_ext",
                sym("flt_v"),
                sym("bpp_v"),
                sym("dst"),
                sym("doff_v"),
                sym("raw"),
                sym("roff_v"),
                sym("prev"),
                sym("poff_v"),
                sym("rb_v"),
                sym("affine")
            ]
        ],
        [
            sym("let"),
            [
                [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]],
                [sym("rw"), sym("i64"), [sym("val->i64"), sym("raw")]],
                [sym("pw"), sym("i64"), [sym("val->i64"), sym("prev")]]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("and"), sym("dw"), 7], 5],
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], -5], 248], 248]
                ],
                [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("and"), sym("pw"), 7], 5],
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw")], -5], 248], 248]
                ],
                [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("pw")]
            ],
            [
                sym("if"),
                [
                    sym("!="),
                    [sym("and"), [sym("or"), [sym("val->i64"), sym("flt_v")], [sym("val->i64"), sym("bpp_v")]], 7],
                    0
                ],
                [sym("tailcall"), "rt_w1d_err_not_num_val"]
            ],
            [
                sym("if"),
                [
                    sym("!="),
                    [
                        sym("and"),
                        [
                            sym("or"),
                            [sym("val->i64"), sym("doff_v")],
                            [
                                sym("or"),
                                [sym("val->i64"), sym("roff_v")],
                                [sym("or"), [sym("val->i64"), sym("poff_v")], [sym("val->i64"), sym("rb_v")]]
                            ]
                        ],
                        7
                    ],
                    0
                ],
                [sym("tailcall"), "rt_prim_oob_val"]
            ],
            [
                sym("let*"),
                [
                    [sym("flt"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("flt_v")], 3]],
                    [sym("bpp"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("bpp_v")], 3]],
                    [sym("doff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("doff_v")], 3]],
                    [sym("roff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("roff_v")], 3]],
                    [sym("poff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("poff_v")], 3]],
                    [sym("rb"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("rb_v")], 3]],
                    [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3]],
                    [sym("plen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw")], 3]],
                    [sym("rtg"), sym("i64"), [sym("and"), sym("rw"), 7]],
                    [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("and"), [sym("!="), sym("flt"), 7], [sym("!="), sym("flt"), 8], [sym("!="), sym("flt"), 12]],
                        [sym("u>"), sym("doff"), sym("dlen")],
                        [sym("<"), sym("rb"), 0]
                    ],
                    [sym("tailcall"), "rt_prim_oob_val"]
                ],
                [
                    sym("let"),
                    [
                        [sym("rlen"), sym("i64"), 0],
                        [sym("rbase"), sym("i64"), 11],
                        [sym("rsh"), sym("i64"), 0],
                        [sym("dbpp"), sym("i64"), 4],
                        [sym("use_p"), sym("i64"), 0]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("flt"), 12],
                        [
                            sym("progn"),
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [sym("!="), sym("rtg"), 5],
                                    [
                                        sym("and"),
                                        [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], -5], 248], 184],
                                        [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], -5], 248], 248]
                                    ]
                                ],
                                [sym("tailcall"), "rt_err_type_val"]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [sym("u>"), sym("bpp"), 3],
                                    [sym("and"), [sym("=="), sym("bpp"), 3], [sym("<"), sym("rb"), 2048]]
                                ],
                                [sym("tailcall"), "rt_prim_oob_val"]
                            ],
                            [
                                sym("if"),
                                [sym("=="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], -5], 248], 248],
                                [
                                    sym("set!"),
                                    sym("rlen"),
                                    [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 3], 2]
                                ],
                                [sym("set!"), sym("rlen"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 3]]
                            ],
                            [sym("set!"), sym("rsh"), 2],
                            [sym("set!"), sym("dbpp"), 4]
                        ],
                        [
                            sym("progn"),
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("!="), sym("rtg"), 2],
                                    [
                                        sym("or"),
                                        [sym("!="), sym("rtg"), 5],
                                        [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], -5], 248], 248]
                                    ]
                                ],
                                [sym("tailcall"), "rt_err_type_val"]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [sym("and"), [sym("=="), sym("flt"), 7], [sym("!="), sym("bpp"), 3]],
                                    [sym("and"), [sym("=="), sym("flt"), 8], [sym("!="), sym("bpp"), 4]]
                                ],
                                [sym("tailcall"), "rt_prim_oob_val"]
                            ],
                            [
                                sym("set!"),
                                sym("rlen"),
                                [
                                    sym("if"),
                                    [sym("=="), sym("rtg"), 2],
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 6],
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 3]
                                ]
                            ],
                            [sym("set!"), sym("rbase"), [sym("if"), [sym("=="), sym("rtg"), 2], 14, 11]],
                            [sym("set!"), sym("dbpp"), sym("bpp")],
                            [sym("set!"), sym("use_p"), 1]
                        ]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("u>"), sym("roff"), sym("rlen")],
                            [sym("u>"), sym("rb"), [sym("-"), sym("rlen"), sym("roff")]],
                            [sym("u>"), sym("rb"), [sym("udiv"), [sym("-"), sym("dlen"), sym("doff")], sym("dbpp")]],
                            [
                                sym("and"),
                                [sym("!="), sym("use_p"), 0],
                                [
                                    sym("or"),
                                    [sym("u>"), sym("poff"), sym("plen")],
                                    [sym("<"), [sym("-"), sym("plen"), sym("poff")], 1024]
                                ]
                            ]
                        ],
                        [sym("tailcall"), "rt_prim_oob_val"]
                    ],
                    [sym("if"), [sym("=="), sym("rb"), 0], [sym("ret"), sym("dst")]],
                    [
                        sym("if"),
                        [sym("=="), sym("sb"), 2],
                        [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1, [sym("shr"), sym("rb"), 4]]]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("dbytes"), sym("i64"), [sym("*"), sym("rb"), sym("dbpp")]],
                            [sym("rboff"), sym("i64"), [sym("shl"), sym("roff"), sym("rsh")]],
                            [sym("rbytes"), sym("i64"), [sym("shl"), sym("rb"), sym("rsh")]],
                            [
                                sym("p_ov"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("!="), sym("use_p"), 0],
                                        [sym("=="), sym("dw"), sym("pw")],
                                        [
                                            sym("or"),
                                            [
                                                sym("and"),
                                                [sym("u<"), sym("poff"), sym("doff")],
                                                [sym("u<"), [sym("-"), sym("doff"), sym("poff")], 1024]
                                            ],
                                            [
                                                sym("and"),
                                                [sym("u<="), sym("doff"), sym("poff")],
                                                [sym("u<"), [sym("-"), sym("poff"), sym("doff")], sym("dbytes")]
                                            ]
                                        ]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            [
                                sym("r_ov"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("=="), sym("rtg"), 5],
                                        [sym("=="), sym("dw"), sym("rw")],
                                        [
                                            sym("or"),
                                            [
                                                sym("and"),
                                                [sym("u<"), sym("rboff"), sym("doff")],
                                                [sym("u<"), [sym("-"), sym("doff"), sym("rboff")], sym("rbytes")]
                                            ],
                                            [
                                                sym("and"),
                                                [sym("u<="), sym("doff"), sym("rboff")],
                                                [sym("u<"), [sym("-"), sym("rboff"), sym("doff")], sym("dbytes")]
                                            ]
                                        ]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            [
                                sym("in_p"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("!="), sym("affine"), 0],
                                        [sym("!="), sym("sb"), 2],
                                        [sym("=="), sym("p_ov"), 0],
                                        [sym("=="), sym("r_ov"), 0],
                                        [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), sym("dw"), 5]], 1]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            [
                                sym("out"),
                                sym("val"),
                                [
                                    sym("if"),
                                    [sym("!="), sym("in_p"), 0],
                                    sym("dst"),
                                    [sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
                                ]
                            ],
                            [sym("dp"), sym("i64"), [sym("+"), [sym("+"), [sym("val->i64"), sym("out")], 11], sym("doff")]],
                            [
                                sym("rp"),
                                sym("i64"),
                                [
                                    sym("+"),
                                    [sym("+"), [sym("val->i64"), sym("raw")], sym("rbase")],
                                    [sym("shl"), sym("roff"), sym("rsh")]
                                ]
                            ],
                            [sym("pp"), sym("i64"), [sym("+"), [sym("+"), [sym("val->i64"), sym("prev")], 11], sym("poff")]],
                            [sym("done"), sym("i64"), 0]
                        ],
                        [
                            sym("impl"),
                            [sym("wasm32"), [sym("progn")]],
                            [sym("windows"), [sym("progn")]],
                            [
                                sym("aarch64"),
                                [
                                    sym("if"),
                                    [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 4], 0],
                                    [
                                        sym("let*"),
                                        [
                                            [sym("fbm"), sym("i64"), [sym("or"), sym("flt"), [sym("shl"), sym("bpp"), 4]]],
                                            [
                                                sym("hd"),
                                                sym("i64"),
                                                [sym("call"), "rt_r5_media_ext_hw", sym("fbm"), sym("dp"), sym("rp"), sym("pp"), sym("rb")]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("<"), sym("hd"), 0],
                                            [sym("tailcall"), "rt_b_u8_vec_make", [sym("i64->val"), 0], [sym("i64->val"), 0]]
                                        ],
                                        [sym("if"), [sym(">"), sym("hd"), 0], [sym("set!"), sym("done"), sym("hd")]]
                                    ]
                                ]
                            ],
                            [
                                sym("portable"),
                                [
                                    sym("let"),
                                    [[sym("fl"), sym("i64"), [sym("call"), "rt_w1f_media_hw_flags"]]],
                                    [
                                        sym("if"),
                                        [sym("!="), [sym("and"), sym("fl"), 12], 0],
                                        [
                                            sym("let*"),
                                            [
                                                [sym("hm"), sym("i64"), [sym("if"), [sym("!="), [sym("and"), sym("fl"), 4], 0], 2, 1]],
                                                [
                                                    sym("fbm"),
                                                    sym("i64"),
                                                    [sym("or"), sym("flt"), [sym("or"), [sym("shl"), sym("bpp"), 4], [sym("shl"), sym("hm"), 8]]]
                                                ],
                                                [
                                                    sym("hd"),
                                                    sym("i64"),
                                                    [sym("call"), "rt_r5_png_unfilter_hw", sym("fbm"), sym("dp"), sym("rp"), sym("pp"), sym("rb")]
                                                ]
                                            ],
                                            [
                                                sym("if"),
                                                [sym("<"), sym("hd"), 0],
                                                [sym("tailcall"), "rt_b_u8_vec_make", [sym("i64->val"), 0], [sym("i64->val"), 0]]
                                            ],
                                            [sym("if"), [sym(">"), sym("hd"), 0], [sym("set!"), sym("done"), sym("hd")]]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("done"), 0],
                            [
                                sym("if"),
                                [
                                    sym("<"),
                                    [
                                        sym("call"),
                                        "rt_w1r5_media_ext_sw",
                                        sym("flt"),
                                        sym("bpp"),
                                        sym("dp"),
                                        sym("rp"),
                                        sym("pp"),
                                        sym("rb")
                                    ],
                                    0
                                ],
                                [sym("tailcall"), "rt_b_u8_vec_make", [sym("i64->val"), 0], [sym("i64->val"), 0]]
                            ]
                        ],
                        [sym("ret"), sym("out")]
                    ]
                ]
            ]
        ]
    ]

# General media-ext dispatcher (routes flt=7 bpp=11 to pal8_rows_ext, else media_row_ext).
# local
def xa_air_rt_w1r5_media_ext_routine():
    return [
        sym("routine"),
        "rt_w1r5_media_ext",
        [
            [sym("flt_v"), sym("val")],
            [sym("bpp_v"), sym("val")],
            [sym("dst"), sym("val")],
            [sym("doff_v"), sym("val")],
            [sym("raw"), sym("val")],
            [sym("roff_v"), sym("val")],
            [sym("prev"), sym("val")],
            [sym("poff_v"), sym("val")],
            [sym("rb_v"), sym("val")],
            [sym("affine"), sym("i64")]
        ],
        sym("->"),
        [sym("val")],
        [sym("attrs"), sym("noguard")],
        [
            sym("if"),
            [
                sym("and"),
                [sym("=="), [sym("val->i64"), sym("flt_v")], 56],
                [sym("=="), [sym("val->i64"), sym("bpp_v")], 88]
            ],
            [
                sym("tailcall"),
                "rt_w1r5_pal8_rows_ext",
                sym("flt_v"),
                sym("bpp_v"),
                sym("dst"),
                sym("doff_v"),
                sym("raw"),
                sym("roff_v"),
                sym("prev"),
                sym("poff_v"),
                sym("rb_v"),
                sym("affine")
            ]
        ],
        [
            sym("tailcall"),
            "rt_w1r5_media_row_ext",
            sym("flt_v"),
            sym("bpp_v"),
            sym("dst"),
            sym("doff_v"),
            sym("raw"),
            sym("roff_v"),
            sym("prev"),
            sym("poff_v"),
            sym("rb_v"),
            sym("affine")
        ]
    ]

# Portable exact scalar YCbCr<->RGB/RGBA fallback for flt 9 (4:4:4 IJG/VP8), flt 10 (4:2:0 fancy h2v2 IJG),
# and flt 11 (RGB24 pair -> Y0, Y1, h2v2 Cb, h2v2 Cr). Runs on [x0..x1) so AVX2 handles interior and SW handles edges.
# local
def xa_air_rt_w1r5_color_sw_routine():
    return [
        sym("routine"),
        "rt_w1r5_color_sw",
        [
            [sym("flt"), sym("i64")],
            [sym("bpp"), sym("i64")],
            [sym("dp"), sym("i64")],
            [sym("rp"), sym("i64")],
            [sym("pp"), sym("i64")],
            [sym("rb"), sym("i64")],
            [sym("x0"), sym("i64")],
            [sym("x1"), sym("i64")]
        ],
        sym("->"),
        None,
        [sym("attrs"), sym("noguard")],
        [
            sym("let"),
            [[sym("x"), sym("i64"), sym("x0")]],
            [
                sym("if"),
                [sym("=="), sym("flt"), 9],
                [
                    sym("while"),
                    [sym("<"), sym("x"), sym("x1")],
                    [
                        sym("let*"),
                        [
                            [
                                sym("y"),
                                sym("i64"),
                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("rp")], sym("x")]]
                            ],
                            [
                                sym("u"),
                                sym("i64"),
                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("pp")], sym("x")]]
                            ],
                            [
                                sym("v"),
                                sym("i64"),
                                [
                                    sym("zext"),
                                    sym("i64"),
                                    [sym("load"), sym("i8"), [sym("i64->ptr"), sym("pp")], [sym("+"), sym("rb"), sym("x")]]
                                ]
                            ],
                            [sym("r"), sym("i64"), 0],
                            [sym("g"), sym("i64"), 0],
                            [sym("b"), sym("i64"), 0]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("bpp"), 5],
                            [
                                sym("let"),
                                [[sym("ym"), sym("i64"), [sym("shr"), [sym("*"), 19077, sym("y")], 8]]],
                                [
                                    sym("set!"),
                                    sym("r"),
                                    [
                                        sym("call"),
                                        "rt_w1r5_clamp255",
                                        [
                                            sym("sar"),
                                            [sym("-"), [sym("+"), sym("ym"), [sym("shr"), [sym("*"), 26149, sym("v")], 8]], 14234],
                                            6
                                        ]
                                    ]
                                ],
                                [
                                    sym("set!"),
                                    sym("g"),
                                    [
                                        sym("call"),
                                        "rt_w1r5_clamp255",
                                        [
                                            sym("sar"),
                                            [
                                                sym("+"),
                                                [
                                                    sym("-"),
                                                    [sym("-"), sym("ym"), [sym("shr"), [sym("*"), 6419, sym("u")], 8]],
                                                    [sym("shr"), [sym("*"), 13320, sym("v")], 8]
                                                ],
                                                8708
                                            ],
                                            6
                                        ]
                                    ]
                                ],
                                [
                                    sym("set!"),
                                    sym("b"),
                                    [
                                        sym("call"),
                                        "rt_w1r5_clamp255",
                                        [
                                            sym("sar"),
                                            [sym("-"), [sym("+"), sym("ym"), [sym("shr"), [sym("*"), 33050, sym("u")], 8]], 17685],
                                            6
                                        ]
                                    ]
                                ]
                            ],
                            [
                                sym("let"),
                                [
                                    [sym("du"), sym("i64"), [sym("-"), sym("u"), 128]],
                                    [sym("dv"), sym("i64"), [sym("-"), sym("v"), 128]]
                                ],
                                [
                                    sym("set!"),
                                    sym("r"),
                                    [
                                        sym("call"),
                                        "rt_w1r5_clamp255",
                                        [sym("+"), sym("y"), [sym("sar"), [sym("+"), [sym("*"), 91881, sym("dv")], 32768], 16]]
                                    ]
                                ],
                                [
                                    sym("set!"),
                                    sym("g"),
                                    [
                                        sym("call"),
                                        "rt_w1r5_clamp255",
                                        [
                                            sym("+"),
                                            sym("y"),
                                            [
                                                sym("sar"),
                                                [sym("+"), [sym("+"), [sym("*"), -22554, sym("du")], [sym("*"), -46802, sym("dv")]], 32768],
                                                16
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    sym("set!"),
                                    sym("b"),
                                    [
                                        sym("call"),
                                        "rt_w1r5_clamp255",
                                        [sym("+"), sym("y"), [sym("sar"), [sym("+"), [sym("*"), 116130, sym("du")], 32768], 16]]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("bpp"), 3],
                            [
                                sym("let"),
                                [[sym("o"), sym("i64"), [sym("*"), sym("x"), 3]]],
                                [
                                    sym("store"),
                                    sym("i8"),
                                    [sym("i64->ptr"), sym("dp")],
                                    sym("o"),
                                    [sym("trunc"), sym("i8"), sym("r")]
                                ],
                                [
                                    sym("store"),
                                    sym("i8"),
                                    [sym("i64->ptr"), sym("dp")],
                                    [sym("+"), sym("o"), 1],
                                    [sym("trunc"), sym("i8"), sym("g")]
                                ],
                                [
                                    sym("store"),
                                    sym("i8"),
                                    [sym("i64->ptr"), sym("dp")],
                                    [sym("+"), sym("o"), 2],
                                    [sym("trunc"), sym("i8"), sym("b")]
                                ]
                            ],
                            [
                                sym("store"),
                                sym("i32"),
                                [sym("i64->ptr"), sym("dp")],
                                [sym("shl"), sym("x"), 2],
                                [
                                    sym("trunc"),
                                    sym("i32"),
                                    [
                                        sym("or"),
                                        sym("r"),
                                        [sym("or"), [sym("shl"), sym("g"), 8], [sym("or"), [sym("shl"), sym("b"), 16], -16777216]]
                                    ]
                                ]
                            ]
                        ],
                        [sym("set!"), sym("x"), [sym("+"), sym("x"), 1]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("flt"), 10],
                    [
                        sym("let"),
                        [[sym("cw"), sym("i64"), [sym("shr"), [sym("+"), sym("rb"), 1], 1]]],
                        [
                            sym("while"),
                            [sym("<"), sym("x"), sym("x1")],
                            [
                                sym("let*"),
                                [
                                    [
                                        sym("y"),
                                        sym("i64"),
                                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("rp")], sym("x")]]
                                    ],
                                    [sym("cx"), sym("i64"), [sym("shr"), sym("x"), 1]],
                                    [sym("odd"), sym("i64"), [sym("and"), sym("x"), 1]],
                                    [
                                        sym("nx"),
                                        sym("i64"),
                                        [
                                            sym("if"),
                                            [sym("=="), sym("odd"), 0],
                                            [sym("if"), [sym(">"), sym("cx"), 0], [sym("-"), sym("cx"), 1], 0],
                                            [sym("if"), [sym("<"), [sym("+"), sym("cx"), 1], sym("cw")], [sym("+"), sym("cx"), 1], sym("cx")]
                                        ]
                                    ],
                                    [
                                        sym("cb0"),
                                        sym("i64"),
                                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("pp")], sym("cx")]]
                                    ],
                                    [
                                        sym("cb1"),
                                        sym("i64"),
                                        [
                                            sym("zext"),
                                            sym("i64"),
                                            [sym("load"), sym("i8"), [sym("i64->ptr"), sym("pp")], [sym("+"), sym("cw"), sym("cx")]]
                                        ]
                                    ],
                                    [
                                        sym("cbn0"),
                                        sym("i64"),
                                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("pp")], sym("nx")]]
                                    ],
                                    [
                                        sym("cbn1"),
                                        sym("i64"),
                                        [
                                            sym("zext"),
                                            sym("i64"),
                                            [sym("load"), sym("i8"), [sym("i64->ptr"), sym("pp")], [sym("+"), sym("cw"), sym("nx")]]
                                        ]
                                    ],
                                    [
                                        sym("bias"),
                                        sym("i64"),
                                        [sym("if"), [sym("=="), sym("bpp"), 5], 8, [sym("if"), [sym("=="), sym("odd"), 0], 8, 7]]
                                    ],
                                    [
                                        sym("u"),
                                        sym("i64"),
                                        [
                                            sym("shr"),
                                            [
                                                sym("+"),
                                                [
                                                    sym("+"),
                                                    [sym("*"), 3, [sym("+"), [sym("*"), 3, sym("cb0")], sym("cb1")]],
                                                    [sym("+"), [sym("*"), 3, sym("cbn0")], sym("cbn1")]
                                                ],
                                                sym("bias")
                                            ],
                                            4
                                        ]
                                    ],
                                    [
                                        sym("cr0"),
                                        sym("i64"),
                                        [
                                            sym("zext"),
                                            sym("i64"),
                                            [
                                                sym("load"),
                                                sym("i8"),
                                                [sym("i64->ptr"), sym("pp")],
                                                [sym("+"), [sym("shl"), sym("cw"), 1], sym("cx")]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("cr1"),
                                        sym("i64"),
                                        [
                                            sym("zext"),
                                            sym("i64"),
                                            [
                                                sym("load"),
                                                sym("i8"),
                                                [sym("i64->ptr"), sym("pp")],
                                                [sym("+"), [sym("*"), 3, sym("cw")], sym("cx")]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("crn0"),
                                        sym("i64"),
                                        [
                                            sym("zext"),
                                            sym("i64"),
                                            [
                                                sym("load"),
                                                sym("i8"),
                                                [sym("i64->ptr"), sym("pp")],
                                                [sym("+"), [sym("shl"), sym("cw"), 1], sym("nx")]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("crn1"),
                                        sym("i64"),
                                        [
                                            sym("zext"),
                                            sym("i64"),
                                            [
                                                sym("load"),
                                                sym("i8"),
                                                [sym("i64->ptr"), sym("pp")],
                                                [sym("+"), [sym("*"), 3, sym("cw")], sym("nx")]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("v"),
                                        sym("i64"),
                                        [
                                            sym("shr"),
                                            [
                                                sym("+"),
                                                [
                                                    sym("+"),
                                                    [sym("*"), 3, [sym("+"), [sym("*"), 3, sym("cr0")], sym("cr1")]],
                                                    [sym("+"), [sym("*"), 3, sym("crn0")], sym("crn1")]
                                                ],
                                                sym("bias")
                                            ],
                                            4
                                        ]
                                    ],
                                    [sym("du"), sym("i64"), [sym("-"), sym("u"), 128]],
                                    [sym("dv"), sym("i64"), [sym("-"), sym("v"), 128]],
                                    [sym("r"), sym("i64"), 0],
                                    [sym("g"), sym("i64"), 0],
                                    [sym("b"), sym("i64"), 0]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), sym("bpp"), 5],
                                    [
                                        sym("let"),
                                        [[sym("y0"), sym("i64"), [sym("shr"), [sym("*"), sym("y"), 19077], 8]]],
                                        [
                                            sym("set!"),
                                            sym("r"),
                                            [
                                                sym("call"),
                                                "rt_w1r5_clamp255",
                                                [
                                                    sym("sar"),
                                                    [sym("+"), [sym("+"), sym("y0"), [sym("shr"), [sym("*"), sym("v"), 26149], 8]], -14234],
                                                    6
                                                ]
                                            ]
                                        ],
                                        [
                                            sym("set!"),
                                            sym("g"),
                                            [
                                                sym("call"),
                                                "rt_w1r5_clamp255",
                                                [
                                                    sym("sar"),
                                                    [
                                                        sym("+"),
                                                        [
                                                            sym("-"),
                                                            [sym("-"), sym("y0"), [sym("shr"), [sym("*"), sym("u"), 6419], 8]],
                                                            [sym("shr"), [sym("*"), sym("v"), 13320], 8]
                                                        ],
                                                        8708
                                                    ],
                                                    6
                                                ]
                                            ]
                                        ],
                                        [
                                            sym("set!"),
                                            sym("b"),
                                            [
                                                sym("call"),
                                                "rt_w1r5_clamp255",
                                                [
                                                    sym("sar"),
                                                    [sym("+"), [sym("+"), sym("y0"), [sym("shr"), [sym("*"), sym("u"), 33050], 8]], -17685],
                                                    6
                                                ]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("progn"),
                                        [
                                            sym("set!"),
                                            sym("r"),
                                            [
                                                sym("call"),
                                                "rt_w1r5_clamp255",
                                                [sym("+"), sym("y"), [sym("sar"), [sym("+"), [sym("*"), 91881, sym("dv")], 32768], 16]]
                                            ]
                                        ],
                                        [
                                            sym("set!"),
                                            sym("g"),
                                            [
                                                sym("call"),
                                                "rt_w1r5_clamp255",
                                                [
                                                    sym("+"),
                                                    sym("y"),
                                                    [
                                                        sym("sar"),
                                                        [sym("+"), [sym("+"), [sym("*"), -22554, sym("du")], [sym("*"), -46802, sym("dv")]], 32768],
                                                        16
                                                    ]
                                                ]
                                            ]
                                        ],
                                        [
                                            sym("set!"),
                                            sym("b"),
                                            [
                                                sym("call"),
                                                "rt_w1r5_clamp255",
                                                [sym("+"), sym("y"), [sym("sar"), [sym("+"), [sym("*"), 116130, sym("du")], 32768], 16]]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), sym("bpp"), 3],
                                    [
                                        sym("let"),
                                        [[sym("o"), sym("i64"), [sym("*"), sym("x"), 3]]],
                                        [
                                            sym("store"),
                                            sym("i8"),
                                            [sym("i64->ptr"), sym("dp")],
                                            sym("o"),
                                            [sym("trunc"), sym("i8"), sym("r")]
                                        ],
                                        [
                                            sym("store"),
                                            sym("i8"),
                                            [sym("i64->ptr"), sym("dp")],
                                            [sym("+"), sym("o"), 1],
                                            [sym("trunc"), sym("i8"), sym("g")]
                                        ],
                                        [
                                            sym("store"),
                                            sym("i8"),
                                            [sym("i64->ptr"), sym("dp")],
                                            [sym("+"), sym("o"), 2],
                                            [sym("trunc"), sym("i8"), sym("b")]
                                        ]
                                    ],
                                    [
                                        sym("store"),
                                        sym("i32"),
                                        [sym("i64->ptr"), sym("dp")],
                                        [sym("shl"), sym("x"), 2],
                                        [
                                            sym("trunc"),
                                            sym("i32"),
                                            [
                                                sym("or"),
                                                sym("r"),
                                                [sym("or"), [sym("shl"), sym("g"), 8], [sym("or"), [sym("shl"), sym("b"), 16], -16777216]]
                                            ]
                                        ]
                                    ]
                                ],
                                [sym("set!"), sym("x"), [sym("+"), sym("x"), 1]]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("flt"), 11],
                        [
                            sym("let*"),
                            [
                                [sym("w2"), sym("i64"), [sym("shr"), sym("rb"), 1]],
                                [sym("cx"), sym("i64"), [sym("shr"), sym("x0"), 1]]
                            ],
                            [
                                sym("while"),
                                [sym("<"), sym("cx"), sym("w2")],
                                [
                                    sym("let*"),
                                    [
                                        [sym("px"), sym("i64"), [sym("shl"), sym("cx"), 1]],
                                        [sym("p0"), sym("i64"), [sym("*"), sym("px"), 3]],
                                        [
                                            sym("r00"),
                                            sym("i64"),
                                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("rp")], sym("p0")]]
                                        ],
                                        [
                                            sym("g00"),
                                            sym("i64"),
                                            [
                                                sym("zext"),
                                                sym("i64"),
                                                [sym("load"), sym("i8"), [sym("i64->ptr"), sym("rp")], [sym("+"), sym("p0"), 1]]
                                            ]
                                        ],
                                        [
                                            sym("b00"),
                                            sym("i64"),
                                            [
                                                sym("zext"),
                                                sym("i64"),
                                                [sym("load"), sym("i8"), [sym("i64->ptr"), sym("rp")], [sym("+"), sym("p0"), 2]]
                                            ]
                                        ],
                                        [
                                            sym("r01"),
                                            sym("i64"),
                                            [
                                                sym("zext"),
                                                sym("i64"),
                                                [sym("load"), sym("i8"), [sym("i64->ptr"), sym("rp")], [sym("+"), sym("p0"), 3]]
                                            ]
                                        ],
                                        [
                                            sym("g01"),
                                            sym("i64"),
                                            [
                                                sym("zext"),
                                                sym("i64"),
                                                [sym("load"), sym("i8"), [sym("i64->ptr"), sym("rp")], [sym("+"), sym("p0"), 4]]
                                            ]
                                        ],
                                        [
                                            sym("b01"),
                                            sym("i64"),
                                            [
                                                sym("zext"),
                                                sym("i64"),
                                                [sym("load"), sym("i8"), [sym("i64->ptr"), sym("rp")], [sym("+"), sym("p0"), 5]]
                                            ]
                                        ],
                                        [
                                            sym("r10"),
                                            sym("i64"),
                                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("pp")], sym("p0")]]
                                        ],
                                        [
                                            sym("g10"),
                                            sym("i64"),
                                            [
                                                sym("zext"),
                                                sym("i64"),
                                                [sym("load"), sym("i8"), [sym("i64->ptr"), sym("pp")], [sym("+"), sym("p0"), 1]]
                                            ]
                                        ],
                                        [
                                            sym("b10"),
                                            sym("i64"),
                                            [
                                                sym("zext"),
                                                sym("i64"),
                                                [sym("load"), sym("i8"), [sym("i64->ptr"), sym("pp")], [sym("+"), sym("p0"), 2]]
                                            ]
                                        ],
                                        [
                                            sym("r11"),
                                            sym("i64"),
                                            [
                                                sym("zext"),
                                                sym("i64"),
                                                [sym("load"), sym("i8"), [sym("i64->ptr"), sym("pp")], [sym("+"), sym("p0"), 3]]
                                            ]
                                        ],
                                        [
                                            sym("g11"),
                                            sym("i64"),
                                            [
                                                sym("zext"),
                                                sym("i64"),
                                                [sym("load"), sym("i8"), [sym("i64->ptr"), sym("pp")], [sym("+"), sym("p0"), 4]]
                                            ]
                                        ],
                                        [
                                            sym("b11"),
                                            sym("i64"),
                                            [
                                                sym("zext"),
                                                sym("i64"),
                                                [sym("load"), sym("i8"), [sym("i64->ptr"), sym("pp")], [sym("+"), sym("p0"), 5]]
                                            ]
                                        ],
                                        [
                                            sym("cb00"),
                                            sym("i64"),
                                            [
                                                sym("shr"),
                                                [
                                                    sym("+"),
                                                    [
                                                        sym("+"),
                                                        [sym("+"), [sym("*"), -11059, sym("r00")], [sym("*"), -21709, sym("g00")]],
                                                        [sym("shl"), sym("b00"), 15]
                                                    ],
                                                    8421375
                                                ],
                                                16
                                            ]
                                        ],
                                        [
                                            sym("cb01"),
                                            sym("i64"),
                                            [
                                                sym("shr"),
                                                [
                                                    sym("+"),
                                                    [
                                                        sym("+"),
                                                        [sym("+"), [sym("*"), -11059, sym("r01")], [sym("*"), -21709, sym("g01")]],
                                                        [sym("shl"), sym("b01"), 15]
                                                    ],
                                                    8421375
                                                ],
                                                16
                                            ]
                                        ],
                                        [
                                            sym("cb10"),
                                            sym("i64"),
                                            [
                                                sym("shr"),
                                                [
                                                    sym("+"),
                                                    [
                                                        sym("+"),
                                                        [sym("+"), [sym("*"), -11059, sym("r10")], [sym("*"), -21709, sym("g10")]],
                                                        [sym("shl"), sym("b10"), 15]
                                                    ],
                                                    8421375
                                                ],
                                                16
                                            ]
                                        ],
                                        [
                                            sym("cb11"),
                                            sym("i64"),
                                            [
                                                sym("shr"),
                                                [
                                                    sym("+"),
                                                    [
                                                        sym("+"),
                                                        [sym("+"), [sym("*"), -11059, sym("r11")], [sym("*"), -21709, sym("g11")]],
                                                        [sym("shl"), sym("b11"), 15]
                                                    ],
                                                    8421375
                                                ],
                                                16
                                            ]
                                        ],
                                        [
                                            sym("cr00"),
                                            sym("i64"),
                                            [
                                                sym("shr"),
                                                [
                                                    sym("+"),
                                                    [
                                                        sym("+"),
                                                        [sym("+"), [sym("shl"), sym("r00"), 15], [sym("*"), -27439, sym("g00")]],
                                                        [sym("*"), -5329, sym("b00")]
                                                    ],
                                                    8421375
                                                ],
                                                16
                                            ]
                                        ],
                                        [
                                            sym("cr01"),
                                            sym("i64"),
                                            [
                                                sym("shr"),
                                                [
                                                    sym("+"),
                                                    [
                                                        sym("+"),
                                                        [sym("+"), [sym("shl"), sym("r01"), 15], [sym("*"), -27439, sym("g01")]],
                                                        [sym("*"), -5329, sym("b01")]
                                                    ],
                                                    8421375
                                                ],
                                                16
                                            ]
                                        ],
                                        [
                                            sym("cr10"),
                                            sym("i64"),
                                            [
                                                sym("shr"),
                                                [
                                                    sym("+"),
                                                    [
                                                        sym("+"),
                                                        [sym("+"), [sym("shl"), sym("r10"), 15], [sym("*"), -27439, sym("g10")]],
                                                        [sym("*"), -5329, sym("b10")]
                                                    ],
                                                    8421375
                                                ],
                                                16
                                            ]
                                        ],
                                        [
                                            sym("cr11"),
                                            sym("i64"),
                                            [
                                                sym("shr"),
                                                [
                                                    sym("+"),
                                                    [
                                                        sym("+"),
                                                        [sym("+"), [sym("shl"), sym("r11"), 15], [sym("*"), -27439, sym("g11")]],
                                                        [sym("*"), -5329, sym("b11")]
                                                    ],
                                                    8421375
                                                ],
                                                16
                                            ]
                                        ],
                                        [sym("bias"), sym("i64"), [sym("+"), 1, [sym("and"), sym("cx"), 1]]]
                                    ],
                                    [
                                        sym("store"),
                                        sym("i8"),
                                        [sym("i64->ptr"), sym("dp")],
                                        sym("px"),
                                        [
                                            sym("trunc"),
                                            sym("i8"),
                                            [
                                                sym("shr"),
                                                [
                                                    sym("+"),
                                                    [
                                                        sym("+"),
                                                        [sym("+"), [sym("*"), 19595, sym("r00")], [sym("*"), 38470, sym("g00")]],
                                                        [sym("*"), 7471, sym("b00")]
                                                    ],
                                                    32768
                                                ],
                                                16
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("store"),
                                        sym("i8"),
                                        [sym("i64->ptr"), sym("dp")],
                                        [sym("+"), sym("px"), 1],
                                        [
                                            sym("trunc"),
                                            sym("i8"),
                                            [
                                                sym("shr"),
                                                [
                                                    sym("+"),
                                                    [
                                                        sym("+"),
                                                        [sym("+"), [sym("*"), 19595, sym("r01")], [sym("*"), 38470, sym("g01")]],
                                                        [sym("*"), 7471, sym("b01")]
                                                    ],
                                                    32768
                                                ],
                                                16
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("store"),
                                        sym("i8"),
                                        [sym("i64->ptr"), sym("dp")],
                                        [sym("+"), sym("rb"), sym("px")],
                                        [
                                            sym("trunc"),
                                            sym("i8"),
                                            [
                                                sym("shr"),
                                                [
                                                    sym("+"),
                                                    [
                                                        sym("+"),
                                                        [sym("+"), [sym("*"), 19595, sym("r10")], [sym("*"), 38470, sym("g10")]],
                                                        [sym("*"), 7471, sym("b10")]
                                                    ],
                                                    32768
                                                ],
                                                16
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("store"),
                                        sym("i8"),
                                        [sym("i64->ptr"), sym("dp")],
                                        [sym("+"), [sym("+"), sym("rb"), sym("px")], 1],
                                        [
                                            sym("trunc"),
                                            sym("i8"),
                                            [
                                                sym("shr"),
                                                [
                                                    sym("+"),
                                                    [
                                                        sym("+"),
                                                        [sym("+"), [sym("*"), 19595, sym("r11")], [sym("*"), 38470, sym("g11")]],
                                                        [sym("*"), 7471, sym("b11")]
                                                    ],
                                                    32768
                                                ],
                                                16
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("store"),
                                        sym("i8"),
                                        [sym("i64->ptr"), sym("dp")],
                                        [sym("+"), [sym("shl"), sym("rb"), 1], sym("cx")],
                                        [
                                            sym("trunc"),
                                            sym("i8"),
                                            [
                                                sym("shr"),
                                                [
                                                    sym("+"),
                                                    [sym("+"), [sym("+"), sym("cb00"), sym("cb01")], [sym("+"), sym("cb10"), sym("cb11")]],
                                                    sym("bias")
                                                ],
                                                2
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("store"),
                                        sym("i8"),
                                        [sym("i64->ptr"), sym("dp")],
                                        [sym("+"), [sym("+"), [sym("shl"), sym("rb"), 1], sym("w2")], sym("cx")],
                                        [
                                            sym("trunc"),
                                            sym("i8"),
                                            [
                                                sym("shr"),
                                                [
                                                    sym("+"),
                                                    [sym("+"), [sym("+"), sym("cr00"), sym("cr01")], [sym("+"), sym("cr10"), sym("cr11")]],
                                                    sym("bias")
                                                ],
                                                2
                                            ]
                                        ]
                                    ],
                                    [sym("set!"), sym("cx"), [sym("+"), sym("cx"), 1]]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("=="), [sym("and"), sym("rb"), 1], 1],
                                [
                                    sym("let*"),
                                    [
                                        [sym("lx"), sym("i64"), [sym("-"), sym("rb"), 1]],
                                        [sym("p0"), sym("i64"), [sym("*"), sym("lx"), 3]],
                                        [
                                            sym("r0"),
                                            sym("i64"),
                                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("rp")], sym("p0")]]
                                        ],
                                        [
                                            sym("g0"),
                                            sym("i64"),
                                            [
                                                sym("zext"),
                                                sym("i64"),
                                                [sym("load"), sym("i8"), [sym("i64->ptr"), sym("rp")], [sym("+"), sym("p0"), 1]]
                                            ]
                                        ],
                                        [
                                            sym("b0"),
                                            sym("i64"),
                                            [
                                                sym("zext"),
                                                sym("i64"),
                                                [sym("load"), sym("i8"), [sym("i64->ptr"), sym("rp")], [sym("+"), sym("p0"), 2]]
                                            ]
                                        ],
                                        [
                                            sym("r1"),
                                            sym("i64"),
                                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("pp")], sym("p0")]]
                                        ],
                                        [
                                            sym("g1"),
                                            sym("i64"),
                                            [
                                                sym("zext"),
                                                sym("i64"),
                                                [sym("load"), sym("i8"), [sym("i64->ptr"), sym("pp")], [sym("+"), sym("p0"), 1]]
                                            ]
                                        ],
                                        [
                                            sym("b1"),
                                            sym("i64"),
                                            [
                                                sym("zext"),
                                                sym("i64"),
                                                [sym("load"), sym("i8"), [sym("i64->ptr"), sym("pp")], [sym("+"), sym("p0"), 2]]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("store"),
                                        sym("i8"),
                                        [sym("i64->ptr"), sym("dp")],
                                        sym("lx"),
                                        [
                                            sym("trunc"),
                                            sym("i8"),
                                            [
                                                sym("shr"),
                                                [
                                                    sym("+"),
                                                    [
                                                        sym("+"),
                                                        [sym("+"), [sym("*"), 19595, sym("r0")], [sym("*"), 38470, sym("g0")]],
                                                        [sym("*"), 7471, sym("b0")]
                                                    ],
                                                    32768
                                                ],
                                                16
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("store"),
                                        sym("i8"),
                                        [sym("i64->ptr"), sym("dp")],
                                        [sym("+"), sym("rb"), sym("lx")],
                                        [
                                            sym("trunc"),
                                            sym("i8"),
                                            [
                                                sym("shr"),
                                                [
                                                    sym("+"),
                                                    [
                                                        sym("+"),
                                                        [sym("+"), [sym("*"), 19595, sym("r1")], [sym("*"), 38470, sym("g1")]],
                                                        [sym("*"), 7471, sym("b1")]
                                                    ],
                                                    32768
                                                ],
                                                16
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Portable 4:2:0 fancy RGB24 fallback for direct-strip pointers (cb0, cb1, cr0, cr1) over x in [x0 .. x1).
# local
def xa_air_rt_w1r5_color420_dir_sw_routine():
    return [
        sym("routine"),
        "rt_w1r5_color420_dir_sw",
        [
            [sym("dp"), sym("i64")],
            [sym("yp"), sym("i64")],
            [sym("cb0p"), sym("i64")],
            [sym("cb1p"), sym("i64")],
            [sym("cr0p"), sym("i64")],
            [sym("cr1p"), sym("i64")],
            [sym("rb"), sym("i64")],
            [sym("x0"), sym("i64")],
            [sym("x1"), sym("i64")]
        ],
        sym("->"),
        None,
        [
            sym("let"),
            [
                [sym("cw"), sym("i64"), [sym("shr"), [sym("+"), sym("rb"), 1], 1]],
                [sym("x"), sym("i64"), sym("x0")]
            ],
            [
                sym("while"),
                [sym("<"), sym("x"), sym("x1")],
                [
                    sym("let*"),
                    [
                        [
                            sym("y"),
                            sym("i64"),
                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("yp")], sym("x")]]
                        ],
                        [sym("cx"), sym("i64"), [sym("shr"), sym("x"), 1]],
                        [
                            sym("nx"),
                            sym("i64"),
                            [
                                sym("if"),
                                [sym("=="), [sym("and"), sym("x"), 1], 0],
                                [sym("if"), [sym(">"), sym("cx"), 0], [sym("-"), sym("cx"), 1], 0],
                                [
                                    sym("if"),
                                    [sym("<"), [sym("+"), sym("cx"), 1], sym("cw")],
                                    [sym("+"), sym("cx"), 1],
                                    [sym("-"), sym("cw"), 1]
                                ]
                            ]
                        ],
                        [sym("bias"), sym("i64"), [sym("if"), [sym("=="), [sym("and"), sym("x"), 1], 0], 8, 7]],
                        [
                            sym("cb_c"),
                            sym("i64"),
                            [
                                sym("+"),
                                [
                                    sym("*"),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("cb0p")], sym("cx")]],
                                    3
                                ],
                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("cb1p")], sym("cx")]]
                            ]
                        ],
                        [
                            sym("cb_n"),
                            sym("i64"),
                            [
                                sym("+"),
                                [
                                    sym("*"),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("cb0p")], sym("nx")]],
                                    3
                                ],
                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("cb1p")], sym("nx")]]
                            ]
                        ],
                        [
                            sym("cb"),
                            sym("i64"),
                            [
                                sym("-"),
                                [sym("shr"), [sym("+"), [sym("+"), [sym("*"), sym("cb_c"), 3], sym("cb_n")], sym("bias")], 4],
                                128
                            ]
                        ],
                        [
                            sym("cr_c"),
                            sym("i64"),
                            [
                                sym("+"),
                                [
                                    sym("*"),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("cr0p")], sym("cx")]],
                                    3
                                ],
                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("cr1p")], sym("cx")]]
                            ]
                        ],
                        [
                            sym("cr_n"),
                            sym("i64"),
                            [
                                sym("+"),
                                [
                                    sym("*"),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("cr0p")], sym("nx")]],
                                    3
                                ],
                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("cr1p")], sym("nx")]]
                            ]
                        ],
                        [
                            sym("cr"),
                            sym("i64"),
                            [
                                sym("-"),
                                [sym("shr"), [sym("+"), [sym("+"), [sym("*"), sym("cr_c"), 3], sym("cr_n")], sym("bias")], 4],
                                128
                            ]
                        ],
                        [
                            sym("r"),
                            sym("i64"),
                            [
                                sym("call"),
                                "rt_w1r5_clamp255",
                                [sym("+"), sym("y"), [sym("sar"), [sym("+"), [sym("*"), 91881, sym("cr")], 32768], 16]]
                            ]
                        ],
                        [
                            sym("g"),
                            sym("i64"),
                            [
                                sym("call"),
                                "rt_w1r5_clamp255",
                                [
                                    sym("+"),
                                    sym("y"),
                                    [
                                        sym("sar"),
                                        [sym("+"), [sym("+"), [sym("*"), -22554, sym("cb")], [sym("*"), -46802, sym("cr")]], 32768],
                                        16
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("b"),
                            sym("i64"),
                            [
                                sym("call"),
                                "rt_w1r5_clamp255",
                                [sym("+"), sym("y"), [sym("sar"), [sym("+"), [sym("*"), 116130, sym("cb")], 32768], 16]]
                            ]
                        ],
                        [sym("do"), sym("i64"), [sym("*"), sym("x"), 3]]
                    ],
                    [
                        sym("store"),
                        sym("i8"),
                        [sym("i64->ptr"), sym("dp")],
                        sym("do"),
                        [sym("trunc"), sym("i8"), sym("r")]
                    ],
                    [
                        sym("store"),
                        sym("i8"),
                        [sym("i64->ptr"), sym("dp")],
                        [sym("+"), sym("do"), 1],
                        [sym("trunc"), sym("i8"), sym("g")]
                    ],
                    [
                        sym("store"),
                        sym("i8"),
                        [sym("i64->ptr"), sym("dp")],
                        [sym("+"), sym("do"), 2],
                        [sym("trunc"), sym("i8"), sym("b")]
                    ],
                    [sym("set!"), sym("x"), [sym("+"), sym("x"), 1]]
                ]
            ]
        ],
        [sym("ret")]
    ]

# Portable SW helper for direct-strip VP8 fancy/nearest YUV420->RGBA8 (edge pixels x=0..1 and x=d2+2..rb-1, or full row on SW).
# local
def xa_air_rt_w1r5_vp8_fancy_dir_sw_routine():
    return [
        sym("routine"),
        "rt_w1r5_vp8_fancy_dir_sw",
        [
            [sym("dp"), sym("i64")],
            [sym("yp"), sym("i64")],
            [sym("u0p"), sym("i64")],
            [sym("u1p"), sym("i64")],
            [sym("v0p"), sym("i64")],
            [sym("v1p"), sym("i64")],
            [sym("rb"), sym("i64")],
            [sym("x0"), sym("i64")],
            [sym("x1"), sym("i64")],
            [sym("nf"), sym("i64")]
        ],
        sym("->"),
        None,
        [sym("attrs"), sym("noguard")],
        [
            sym("let"),
            [
                [sym("cw"), sym("i64"), [sym("shr"), [sym("+"), sym("rb"), 1], 1]],
                [sym("x"), sym("i64"), sym("x0")]
            ],
            [
                sym("while"),
                [sym("<"), sym("x"), sym("x1")],
                [
                    sym("let*"),
                    [
                        [
                            sym("y"),
                            sym("i64"),
                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("yp")], sym("x")]]
                        ],
                        [sym("cx"), sym("i64"), [sym("shr"), sym("x"), 1]],
                        [
                            sym("u0"),
                            sym("i64"),
                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("u0p")], sym("cx")]]
                        ],
                        [
                            sym("v0"),
                            sym("i64"),
                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("v0p")], sym("cx")]]
                        ],
                        [sym("u"), sym("i64"), sym("u0")],
                        [sym("v"), sym("i64"), sym("v0")]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("nf"), 0],
                        [
                            sym("let*"),
                            [
                                [sym("odd"), sym("i64"), [sym("and"), sym("x"), 1]],
                                [
                                    sym("nx"),
                                    sym("i64"),
                                    [
                                        sym("if"),
                                        [sym("=="), sym("odd"), 0],
                                        [sym("if"), [sym(">"), sym("cx"), 0], [sym("-"), sym("cx"), 1], 0],
                                        [sym("if"), [sym("<"), [sym("+"), sym("cx"), 1], sym("cw")], [sym("+"), sym("cx"), 1], sym("cx")]
                                    ]
                                ],
                                [
                                    sym("u1"),
                                    sym("i64"),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("u1p")], sym("cx")]]
                                ],
                                [
                                    sym("un0"),
                                    sym("i64"),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("u0p")], sym("nx")]]
                                ],
                                [
                                    sym("un1"),
                                    sym("i64"),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("u1p")], sym("nx")]]
                                ],
                                [
                                    sym("v1"),
                                    sym("i64"),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("v1p")], sym("cx")]]
                                ],
                                [
                                    sym("vn0"),
                                    sym("i64"),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("v0p")], sym("nx")]]
                                ],
                                [
                                    sym("vn1"),
                                    sym("i64"),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("v1p")], sym("nx")]]
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("u"),
                                [
                                    sym("shr"),
                                    [
                                        sym("+"),
                                        [
                                            sym("+"),
                                            [sym("*"), 3, [sym("+"), [sym("*"), 3, sym("u0")], sym("u1")]],
                                            [sym("+"), [sym("*"), 3, sym("un0")], sym("un1")]
                                        ],
                                        8
                                    ],
                                    4
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("v"),
                                [
                                    sym("shr"),
                                    [
                                        sym("+"),
                                        [
                                            sym("+"),
                                            [sym("*"), 3, [sym("+"), [sym("*"), 3, sym("v0")], sym("v1")]],
                                            [sym("+"), [sym("*"), 3, sym("vn0")], sym("vn1")]
                                        ],
                                        8
                                    ],
                                    4
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("ym"), sym("i64"), [sym("shr"), [sym("*"), sym("y"), 19077], 8]],
                            [
                                sym("r"),
                                sym("i64"),
                                [
                                    sym("call"),
                                    "rt_w1r5_clamp255",
                                    [
                                        sym("sar"),
                                        [sym("+"), [sym("+"), sym("ym"), [sym("shr"), [sym("*"), sym("v"), 26149], 8]], -14234],
                                        6
                                    ]
                                ]
                            ],
                            [
                                sym("g"),
                                sym("i64"),
                                [
                                    sym("call"),
                                    "rt_w1r5_clamp255",
                                    [
                                        sym("sar"),
                                        [
                                            sym("+"),
                                            [
                                                sym("-"),
                                                [sym("-"), sym("ym"), [sym("shr"), [sym("*"), sym("u"), 6419], 8]],
                                                [sym("shr"), [sym("*"), sym("v"), 13320], 8]
                                            ],
                                            8708
                                        ],
                                        6
                                    ]
                                ]
                            ],
                            [
                                sym("b"),
                                sym("i64"),
                                [
                                    sym("call"),
                                    "rt_w1r5_clamp255",
                                    [
                                        sym("sar"),
                                        [sym("+"), [sym("+"), sym("ym"), [sym("shr"), [sym("*"), sym("u"), 33050], 8]], -17685],
                                        6
                                    ]
                                ]
                            ],
                            [sym("do"), sym("i64"), [sym("shl"), sym("x"), 2]]
                        ],
                        [
                            sym("store"),
                            sym("i8"),
                            [sym("i64->ptr"), sym("dp")],
                            sym("do"),
                            [sym("trunc"), sym("i8"), sym("r")]
                        ],
                        [
                            sym("store"),
                            sym("i8"),
                            [sym("i64->ptr"), sym("dp")],
                            [sym("+"), sym("do"), 1],
                            [sym("trunc"), sym("i8"), sym("g")]
                        ],
                        [
                            sym("store"),
                            sym("i8"),
                            [sym("i64->ptr"), sym("dp")],
                            [sym("+"), sym("do"), 2],
                            [sym("trunc"), sym("i8"), sym("b")]
                        ],
                        [
                            sym("store"),
                            sym("i8"),
                            [sym("i64->ptr"), sym("dp")],
                            [sym("+"), sym("do"), 3],
                            [sym("trunc"), sym("i8"), 255]
                        ]
                    ],
                    [sym("set!"), sym("x"), [sym("+"), sym("x"), 1]]
                ]
            ]
        ],
        [sym("ret")]
    ]

# Direct 16-row VP8 fancy/nearest YUV420->RGBA8 strip helper (flt=10 bpp=15): 68 calls vs 5,400 calls/frame!
# roff = (y_st << 24) | (no_fancy << 18) | (has_top << 17) | (has_next << 16) | (rend << 8) | slot_idx; prev = 20*uv_st; poff = uv_st.
# local
def xa_air_rt_w1r5_vp8_fancy_strip_routine():
    return [
        sym("routine"),
        "rt_w1r5_vp8_fancy_strip",
        [
            [sym("dst"), sym("val")],
            [sym("doff"), sym("i64")],
            [sym("raw"), sym("val")],
            [sym("roff"), sym("i64")],
            [sym("prev"), sym("val")],
            [sym("poff"), sym("i64")],
            [sym("rb"), sym("i64")],
            [sym("affine"), sym("i64")]
        ],
        sym("->"),
        [sym("val")],
        [
            sym("let*"),
            [
                [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]],
                [sym("rw"), sym("i64"), [sym("val->i64"), sym("raw")]],
                [sym("pw"), sym("i64"), [sym("val->i64"), sym("prev")]],
                [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3]],
                [sym("rlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 3]],
                [sym("plen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw")], 3]],
                [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]],
                [sym("slot"), sym("i64"), [sym("and"), sym("roff"), 255]],
                [sym("rend"), sym("i64"), [sym("and"), [sym("shr"), sym("roff"), 8], 255]],
                [sym("hnext"), sym("i64"), [sym("and"), [sym("shr"), sym("roff"), 16], 1]],
                [sym("htop"), sym("i64"), [sym("and"), [sym("shr"), sym("roff"), 17], 1]],
                [sym("nf"), sym("i64"), [sym("and"), [sym("shr"), sym("roff"), 18], 1]],
                [sym("yst"), sym("i64"), [sym("shr"), sym("roff"), 24]],
                [sym("uvst"), sym("i64"), sym("poff")]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("<"), sym("rb"), 1],
                    [sym(">"), sym("rb"), 16384],
                    [sym("<"), sym("yst"), sym("rb")],
                    [sym(">"), sym("yst"), 32768],
                    [sym("<"), sym("uvst"), [sym("shr"), [sym("+"), sym("rb"), 1], 1]],
                    [sym(">"), sym("uvst"), 16384],
                    [sym("<"), sym("slot"), 0],
                    [sym(">"), sym("slot"), 1],
                    [sym("<"), sym("rend"), 1],
                    [sym(">"), sym("rend"), 16],
                    [sym("u>"), sym("doff"), sym("dlen")],
                    [
                        sym("u>"),
                        [sym("*"), sym("rend"), [sym("shl"), sym("rb"), 2]],
                        [sym("-"), sym("dlen"), sym("doff")]
                    ],
                    [
                        sym("u>"),
                        [sym("*"), [sym("+"), [sym("shl"), sym("slot"), 4], sym("rend")], sym("yst")],
                        sym("rlen")
                    ],
                    [sym("u>"), [sym("*"), 20, sym("uvst")], sym("plen")]
                ],
                [sym("tailcall"), "rt_prim_oob_val"]
            ],
            [
                sym("if"),
                [sym("=="), sym("sb"), 2],
                [
                    sym("call-void"),
                    "rt_w1d_sb_charge",
                    [sym("+"), 1, [sym("shr"), [sym("*"), sym("rend"), sym("rb")], 4]]
                ]
            ],
            [
                sym("let*"),
                [
                    [
                        sym("in_p"),
                        sym("i64"),
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("!="), sym("affine"), 0],
                                [sym("!="), sym("sb"), 2],
                                [sym("!="), sym("dw"), sym("rw")],
                                [sym("!="), sym("dw"), sym("pw")],
                                [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), sym("dw"), 5]], 1]
                            ],
                            1,
                            0
                        ]
                    ],
                    [
                        sym("out"),
                        sym("val"),
                        [
                            sym("if"),
                            [sym("!="), sym("in_p"), 0],
                            sym("dst"),
                            [sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
                        ]
                    ],
                    [sym("dp_b"), sym("i64"), [sym("+"), [sym("+"), [sym("val->i64"), sym("out")], 11], sym("doff")]],
                    [
                        sym("yp_b"),
                        sym("i64"),
                        [
                            sym("+"),
                            [sym("+"), [sym("val->i64"), sym("raw")], 11],
                            [sym("*"), [sym("shl"), sym("slot"), 4], sym("yst")]
                        ]
                    ],
                    [sym("uv_b"), sym("i64"), [sym("+"), [sym("val->i64"), sym("prev")], 11]],
                    [sym("v_off"), sym("i64"), [sym("*"), 10, sym("uvst")]],
                    [sym("use_avx"), sym("i64"), 0],
                    [sym("r"), sym("i64"), 0]
                ],
                [
                    sym("impl"),
                    [sym("wasm32"), [sym("progn")]],
                    [sym("windows"), [sym("progn")]],
                    [
                        sym("aarch64"),
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 4], 0],
                            [sym("set!"), sym("use_avx"), 1]
                        ]
                    ],
                    [
                        sym("portable"),
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 4], 0],
                            [sym("set!"), sym("use_avx"), 1]
                        ]
                    ]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("r"), sym("rend")],
                    [
                        sym("let*"),
                        [
                            [sym("dp_r"), sym("i64"), [sym("+"), sym("dp_b"), [sym("*"), sym("r"), [sym("shl"), sym("rb"), 2]]]],
                            [sym("yp_r"), sym("i64"), [sym("+"), sym("yp_b"), [sym("*"), sym("r"), sym("yst")]]],
                            [sym("cy"), sym("i64"), [sym("shr"), sym("r"), 1]],
                            [sym("u0p"), sym("i64"), [sym("+"), sym("uv_b"), [sym("*"), [sym("+"), 1, sym("cy")], sym("uvst")]]],
                            [
                                sym("dmode"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym("!="), sym("nf"), 0],
                                    3,
                                    [
                                        sym("if"),
                                        [sym("=="), [sym("and"), sym("r"), 1], 0],
                                        [sym("if"), [sym("or"), [sym(">"), sym("r"), 0], [sym("!="), sym("htop"), 0]], 2, 0],
                                        [
                                            sym("if"),
                                            [sym("or"), [sym("<"), [sym("+"), sym("r"), 1], sym("rend")], [sym("!="), sym("hnext"), 0]],
                                            1,
                                            0
                                        ]
                                    ]
                                ]
                            ],
                            [
                                sym("u1p"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym("=="), sym("dmode"), 1],
                                    [sym("+"), sym("u0p"), sym("uvst")],
                                    [sym("if"), [sym("=="), sym("dmode"), 2], [sym("-"), sym("u0p"), sym("uvst")], sym("u0p")]
                                ]
                            ],
                            [sym("v0p"), sym("i64"), [sym("+"), sym("u0p"), sym("v_off")]],
                            [sym("v1p"), sym("i64"), [sym("+"), sym("u1p"), sym("v_off")]],
                            [sym("done"), sym("i64"), 0]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("use_avx"), 1],
                            [
                                sym("impl"),
                                [sym("wasm32"), [sym("progn")]],
                                [sym("windows"), [sym("progn")]],
                                [
                                    sym("aarch64"),
                                    [
                                        sym("let*"),
                                        [
                                            [
                                                sym("fbm"),
                                                sym("i64"),
                                                [
                                                    sym("or"),
                                                    10,
                                                    [
                                                        sym("or"),
                                                        [sym("shl"), 15, 4],
                                                        [sym("or"), 512, [sym("or"), [sym("shl"), sym("dmode"), 12], [sym("shl"), sym("uvst"), 16]]]
                                                    ]
                                                ]
                                            ],
                                            [
                                                sym("hd"),
                                                sym("i64"),
                                                [sym("call"), "rt_r5_color_hw", sym("fbm"), sym("dp_r"), sym("yp_r"), sym("u0p"), sym("rb")]
                                            ]
                                        ],
                                        [sym("if"), [sym(">"), sym("hd"), 0], [sym("set!"), sym("done"), sym("hd")]]
                                    ]
                                ],
                                [
                                    sym("portable"),
                                    [
                                        sym("let*"),
                                        [
                                            [
                                                sym("fbm"),
                                                sym("i64"),
                                                [
                                                    sym("or"),
                                                    10,
                                                    [
                                                        sym("or"),
                                                        [sym("shl"), 15, 4],
                                                        [sym("or"), 512, [sym("or"), [sym("shl"), sym("dmode"), 12], [sym("shl"), sym("uvst"), 16]]]
                                                    ]
                                                ]
                                            ],
                                            [
                                                sym("hd"),
                                                sym("i64"),
                                                [sym("call"), "rt_r5_png_unfilter_hw", sym("fbm"), sym("dp_r"), sym("yp_r"), sym("u0p"), sym("rb")]
                                            ]
                                        ],
                                        [sym("if"), [sym(">"), sym("hd"), 0], [sym("set!"), sym("done"), sym("hd")]]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym(">"), sym("done"), 0],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("d2"),
                                        sym("i64"),
                                        [
                                            sym("if"),
                                            [sym(">"), [sym("+"), sym("done"), 2], sym("rb")],
                                            [sym("-"), sym("rb"), 2],
                                            sym("done")
                                        ]
                                    ]
                                ],
                                [
                                    sym("call-void"),
                                    "rt_w1r5_vp8_fancy_dir_sw",
                                    sym("dp_r"),
                                    sym("yp_r"),
                                    sym("u0p"),
                                    sym("u1p"),
                                    sym("v0p"),
                                    sym("v1p"),
                                    sym("rb"),
                                    0,
                                    2,
                                    sym("nf")
                                ],
                                [
                                    sym("if"),
                                    [sym("<"), [sym("+"), sym("d2"), 2], sym("rb")],
                                    [
                                        sym("call-void"),
                                        "rt_w1r5_vp8_fancy_dir_sw",
                                        sym("dp_r"),
                                        sym("yp_r"),
                                        sym("u0p"),
                                        sym("u1p"),
                                        sym("v0p"),
                                        sym("v1p"),
                                        sym("rb"),
                                        [sym("+"), sym("d2"), 2],
                                        sym("rb"),
                                        sym("nf")
                                    ]
                                ]
                            ],
                            [
                                sym("call-void"),
                                "rt_w1r5_vp8_fancy_dir_sw",
                                sym("dp_r"),
                                sym("yp_r"),
                                sym("u0p"),
                                sym("u1p"),
                                sym("v0p"),
                                sym("v1p"),
                                sym("rb"),
                                0,
                                sym("rb"),
                                sym("nf")
                            ]
                        ]
                    ],
                    [sym("set!"), sym("r"), [sym("+"), sym("r"), 1]]
                ],
                [sym("ret"), sym("out")]
            ]
        ]
    ]

# Direct 16-row 4:2:0 strip YCbCr->RGB24 helper (flt=10 bpp=11): ZERO pack-420-cpack copy!
# local
def xa_air_rt_w1r5_color_strip420_routine():
    return [
        sym("routine"),
        "rt_w1r5_color_strip420",
        [
            [sym("dst"), sym("val")],
            [sym("doff"), sym("i64")],
            [sym("raw"), sym("val")],
            [sym("roff"), sym("i64")],
            [sym("prev"), sym("val")],
            [sym("poff"), sym("i64")],
            [sym("rb"), sym("i64")],
            [sym("affine"), sym("i64")]
        ],
        sym("->"),
        [sym("val")],
        [
            sym("let*"),
            [
                [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]],
                [sym("rw"), sym("i64"), [sym("val->i64"), sym("raw")]],
                [sym("pw"), sym("i64"), [sym("val->i64"), sym("prev")]],
                [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3]],
                [sym("rlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 3]],
                [sym("plen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw")], 3]],
                [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]],
                [sym("r0"), sym("i64"), [sym("and"), sym("roff"), 255]],
                [sym("r1"), sym("i64"), [sym("and"), [sym("shr"), sym("roff"), 8], 255]],
                [sym("hprev"), sym("i64"), [sym("and"), [sym("shr"), sym("roff"), 16], 1]],
                [sym("pw_s"), sym("i64"), [sym("shr"), sym("roff"), 24]],
                [sym("cw_s"), sym("i64"), sym("poff")],
                [sym("nr"), sym("i64"), [sym("-"), sym("r1"), sym("r0")]]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("<"), sym("rb"), 1],
                    [sym(">"), sym("rb"), 65536],
                    [sym("<"), sym("pw_s"), sym("rb")],
                    [sym(">"), sym("pw_s"), 65536],
                    [sym("<"), sym("cw_s"), [sym("shr"), [sym("+"), sym("rb"), 1], 1]],
                    [sym(">"), sym("cw_s"), 32768],
                    [sym("<"), sym("r0"), 0],
                    [sym(">"), sym("r1"), 16],
                    [sym("<"), sym("nr"), 0],
                    [sym("u>"), sym("doff"), sym("dlen")],
                    [sym("u>"), [sym("*"), sym("nr"), [sym("*"), sym("rb"), 3]], [sym("-"), sym("dlen"), sym("doff")]],
                    [sym("u>"), [sym("+"), [sym("shl"), sym("pw_s"), 4], [sym("shl"), sym("cw_s"), 4]], sym("rlen")],
                    [
                        sym("and"),
                        [sym("!="), sym("hprev"), 0],
                        [sym("u>"), [sym("+"), sym("pw_s"), [sym("shl"), sym("cw_s"), 1]], sym("plen")]
                    ]
                ],
                [sym("tailcall"), "rt_prim_oob_val"]
            ],
            [sym("if"), [sym("=="), sym("nr"), 0], [sym("ret"), sym("dst")]],
            [
                sym("if"),
                [sym("=="), sym("sb"), 2],
                [
                    sym("call-void"),
                    "rt_w1d_sb_charge",
                    [sym("+"), 1, [sym("shr"), [sym("*"), sym("nr"), sym("rb")], 4]]
                ]
            ],
            [
                sym("let*"),
                [
                    [
                        sym("in_p"),
                        sym("i64"),
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("!="), sym("affine"), 0],
                                [sym("!="), sym("sb"), 2],
                                [sym("!="), sym("dw"), sym("rw")],
                                [sym("!="), sym("dw"), sym("pw")],
                                [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), sym("dw"), 5]], 1]
                            ],
                            1,
                            0
                        ]
                    ],
                    [
                        sym("out"),
                        sym("val"),
                        [
                            sym("if"),
                            [sym("!="), sym("in_p"), 0],
                            sym("dst"),
                            [sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
                        ]
                    ],
                    [sym("dp_b"), sym("i64"), [sym("+"), [sym("+"), [sym("val->i64"), sym("out")], 11], sym("doff")]],
                    [sym("rp_b"), sym("i64"), [sym("+"), [sym("val->i64"), sym("raw")], 11]],
                    [sym("cb_b"), sym("i64"), [sym("+"), sym("rp_b"), [sym("shl"), sym("pw_s"), 4]]],
                    [sym("cr_b"), sym("i64"), [sym("+"), sym("cb_b"), [sym("shl"), sym("cw_s"), 3]]],
                    [sym("pp_b"), sym("i64"), [sym("+"), [sym("val->i64"), sym("prev")], 11]],
                    [sym("use_avx"), sym("i64"), 0],
                    [sym("r"), sym("i64"), sym("r0")]
                ],
                [
                    sym("impl"),
                    [sym("wasm32"), [sym("progn")]],
                    [sym("windows"), [sym("progn")]],
                    [
                        sym("aarch64"),
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 4], 0],
                            [sym("set!"), sym("use_avx"), 1]
                        ]
                    ],
                    [
                        sym("portable"),
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 4], 0],
                            [sym("set!"), sym("use_avx"), 1]
                        ]
                    ]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("r"), sym("r1")],
                    [
                        sym("let*"),
                        [
                            [
                                sym("dp_r"),
                                sym("i64"),
                                [sym("+"), sym("dp_b"), [sym("*"), [sym("-"), sym("r"), sym("r0")], [sym("*"), sym("rb"), 3]]]
                            ],
                            [sym("yp_r"), sym("i64"), [sym("+"), sym("rp_b"), [sym("*"), sym("r"), sym("pw_s")]]],
                            [sym("cy"), sym("i64"), [sym("shr"), sym("r"), 1]],
                            [sym("cb0p"), sym("i64"), [sym("+"), sym("cb_b"), [sym("*"), sym("cy"), sym("cw_s")]]],
                            [sym("cr0p"), sym("i64"), [sym("+"), sym("cr_b"), [sym("*"), sym("cy"), sym("cw_s")]]],
                            [
                                sym("is_r0p"),
                                sym("i64"),
                                [sym("if"), [sym("and"), [sym("=="), sym("r"), 0], [sym("!="), sym("hprev"), 0]], 1, 0]
                            ],
                            [
                                sym("dmode"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym("!="), sym("is_r0p"), 0],
                                    3,
                                    [
                                        sym("if"),
                                        [sym("=="), [sym("and"), sym("r"), 1], 0],
                                        [sym("if"), [sym(">"), sym("r"), 0], 2, 0],
                                        [sym("if"), [sym("<"), [sym("+"), sym("r"), 1], sym("r1")], 1, 0]
                                    ]
                                ]
                            ],
                            [
                                sym("cb1p"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym("=="), sym("is_r0p"), 1],
                                    [sym("+"), sym("pp_b"), sym("pw_s")],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("dmode"), 1],
                                        [sym("+"), sym("cb0p"), sym("cw_s")],
                                        [sym("if"), [sym("=="), sym("dmode"), 2], [sym("-"), sym("cb0p"), sym("cw_s")], sym("cb0p")]
                                    ]
                                ]
                            ],
                            [
                                sym("cr1p"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym("=="), sym("is_r0p"), 1],
                                    [sym("+"), [sym("+"), sym("pp_b"), sym("pw_s")], sym("cw_s")],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("dmode"), 1],
                                        [sym("+"), sym("cr0p"), sym("cw_s")],
                                        [sym("if"), [sym("=="), sym("dmode"), 2], [sym("-"), sym("cr0p"), sym("cw_s")], sym("cr0p")]
                                    ]
                                ]
                            ],
                            [sym("done"), sym("i64"), 0]
                        ],
                        [
                            sym("if"),
                            [sym("and"), [sym("=="), sym("use_avx"), 1], [sym("<"), sym("dmode"), 3]],
                            [
                                sym("impl"),
                                [sym("wasm32"), [sym("progn")]],
                                [sym("windows"), [sym("progn")]],
                                [
                                    sym("aarch64"),
                                    [
                                        sym("let*"),
                                        [
                                            [
                                                sym("fbm"),
                                                sym("i64"),
                                                [
                                                    sym("or"),
                                                    10,
                                                    [
                                                        sym("or"),
                                                        [sym("shl"), 11, 4],
                                                        [sym("or"), 512, [sym("or"), [sym("shl"), sym("dmode"), 12], [sym("shl"), sym("cw_s"), 16]]]
                                                    ]
                                                ]
                                            ],
                                            [
                                                sym("hd"),
                                                sym("i64"),
                                                [sym("call"), "rt_r5_color_hw", sym("fbm"), sym("dp_r"), sym("yp_r"), sym("cb0p"), sym("rb")]
                                            ]
                                        ],
                                        [sym("if"), [sym(">"), sym("hd"), 0], [sym("set!"), sym("done"), sym("hd")]]
                                    ]
                                ],
                                [
                                    sym("portable"),
                                    [
                                        sym("let*"),
                                        [
                                            [
                                                sym("fbm"),
                                                sym("i64"),
                                                [
                                                    sym("or"),
                                                    10,
                                                    [
                                                        sym("or"),
                                                        [sym("shl"), 11, 4],
                                                        [sym("or"), 512, [sym("or"), [sym("shl"), sym("dmode"), 12], [sym("shl"), sym("cw_s"), 16]]]
                                                    ]
                                                ]
                                            ],
                                            [
                                                sym("hd"),
                                                sym("i64"),
                                                [sym("call"), "rt_r5_png_unfilter_hw", sym("fbm"), sym("dp_r"), sym("yp_r"), sym("cb0p"), sym("rb")]
                                            ]
                                        ],
                                        [sym("if"), [sym(">"), sym("hd"), 0], [sym("set!"), sym("done"), sym("hd")]]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym(">"), sym("done"), 0],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("d2"),
                                        sym("i64"),
                                        [
                                            sym("if"),
                                            [sym(">"), [sym("+"), sym("done"), 2], sym("rb")],
                                            [sym("-"), sym("rb"), 2],
                                            sym("done")
                                        ]
                                    ]
                                ],
                                [
                                    sym("call-void"),
                                    "rt_w1r5_color420_dir_sw",
                                    sym("dp_r"),
                                    sym("yp_r"),
                                    sym("cb0p"),
                                    sym("cb1p"),
                                    sym("cr0p"),
                                    sym("cr1p"),
                                    sym("rb"),
                                    0,
                                    2
                                ],
                                [
                                    sym("if"),
                                    [sym("<"), [sym("+"), sym("d2"), 2], sym("rb")],
                                    [
                                        sym("call-void"),
                                        "rt_w1r5_color420_dir_sw",
                                        sym("dp_r"),
                                        sym("yp_r"),
                                        sym("cb0p"),
                                        sym("cb1p"),
                                        sym("cr0p"),
                                        sym("cr1p"),
                                        sym("rb"),
                                        [sym("+"), sym("d2"), 2],
                                        sym("rb")
                                    ]
                                ]
                            ],
                            [
                                sym("call-void"),
                                "rt_w1r5_color420_dir_sw",
                                sym("dp_r"),
                                sym("yp_r"),
                                sym("cb0p"),
                                sym("cb1p"),
                                sym("cr0p"),
                                sym("cr1p"),
                                sym("rb"),
                                0,
                                sym("rb")
                            ]
                        ]
                    ],
                    [sym("set!"), sym("r"), [sym("+"), sym("r"), 1]]
                ],
                [sym("ret"), sym("out")]
            ]
        ]
    ]

# Direct 16-row RGB24->Y420 strip helper (flt=11 bpp=11): ZERO temp alloc, ZERO u8-vec-copy!
# local
def xa_air_rt_w1r5_color_strip_rgb420_routine():
    return [
        sym("routine"),
        "rt_w1r5_color_strip_rgb420",
        [
            [sym("dst"), sym("val")],
            [sym("pw_s"), sym("i64")],
            [sym("raw"), sym("val")],
            [sym("roff"), sym("i64")],
            [sym("row_b"), sym("i64")],
            [sym("rb"), sym("i64")],
            [sym("affine"), sym("i64")]
        ],
        sym("->"),
        [sym("val")],
        [
            sym("let*"),
            [
                [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]],
                [sym("rw"), sym("i64"), [sym("val->i64"), sym("raw")]],
                [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3]],
                [sym("rlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 3]],
                [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("<"), sym("rb"), 8],
                    [sym(">"), sym("rb"), 65536],
                    [sym("!="), [sym("and"), sym("rb"), 7], 0],
                    [sym("!="), sym("pw_s"), sym("rb")],
                    [sym("<"), sym("row_b"), [sym("*"), sym("rb"), 3]],
                    [sym(">"), sym("row_b"), 262144],
                    [sym("u>"), [sym("*"), sym("pw_s"), 24], sym("dlen")],
                    [sym("u>"), sym("roff"), sym("rlen")],
                    [sym("u>"), [sym("*"), 16, sym("row_b")], [sym("-"), sym("rlen"), sym("roff")]]
                ],
                [sym("tailcall"), "rt_prim_oob_val"]
            ],
            [
                sym("if"),
                [sym("=="), sym("sb"), 2],
                [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1, [sym("shr"), [sym("*"), 16, sym("rb")], 4]]]
            ],
            [
                sym("let*"),
                [
                    [
                        sym("in_p"),
                        sym("i64"),
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("!="), sym("affine"), 0],
                                [sym("!="), sym("sb"), 2],
                                [sym("!="), sym("dw"), sym("rw")],
                                [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), sym("dw"), 5]], 1]
                            ],
                            1,
                            0
                        ]
                    ],
                    [
                        sym("out"),
                        sym("val"),
                        [
                            sym("if"),
                            [sym("!="), sym("in_p"), 0],
                            sym("dst"),
                            [sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
                        ]
                    ],
                    [sym("dp_b"), sym("i64"), [sym("+"), [sym("val->i64"), sym("out")], 11]],
                    [sym("rp_b"), sym("i64"), [sym("+"), [sym("+"), [sym("val->i64"), sym("raw")], 11], sym("roff")]],
                    [sym("cw_s"), sym("i64"), [sym("shr"), sym("pw_s"), 1]],
                    [sym("use_avx"), sym("i64"), 0],
                    [sym("cr"), sym("i64"), 0]
                ],
                [
                    sym("impl"),
                    [sym("wasm32"), [sym("progn")]],
                    [sym("windows"), [sym("progn")]],
                    [sym("aarch64"), [sym("progn")]],
                    [
                        sym("portable"),
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 4], 0],
                            [sym("set!"), sym("use_avx"), 1]
                        ]
                    ]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("cr"), 8],
                    [
                        sym("let*"),
                        [
                            [
                                sym("y0p"),
                                sym("i64"),
                                [sym("+"), sym("dp_b"), [sym("*"), [sym("shl"), sym("cr"), 1], sym("pw_s")]]
                            ],
                            [
                                sym("s0p"),
                                sym("i64"),
                                [sym("+"), sym("rp_b"), [sym("*"), [sym("shl"), sym("cr"), 1], sym("row_b")]]
                            ],
                            [sym("s1p"), sym("i64"), [sym("+"), sym("s0p"), sym("row_b")]],
                            [sym("done"), sym("i64"), 0]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("use_avx"), 1],
                            [
                                sym("impl"),
                                [sym("wasm32"), [sym("progn")]],
                                [sym("windows"), [sym("progn")]],
                                [sym("aarch64"), [sym("progn")]],
                                [
                                    sym("portable"),
                                    [
                                        sym("let*"),
                                        [
                                            [
                                                sym("fbm"),
                                                sym("i64"),
                                                [
                                                    sym("or"),
                                                    11,
                                                    [
                                                        sym("or"),
                                                        [sym("shl"), 11, 4],
                                                        [sym("or"), 512, [sym("or"), [sym("shl"), sym("cr"), 12], [sym("shl"), sym("pw_s"), 16]]]
                                                    ]
                                                ]
                                            ],
                                            [
                                                sym("hd"),
                                                sym("i64"),
                                                [sym("call"), "rt_r5_png_unfilter_hw", sym("fbm"), sym("y0p"), sym("s0p"), sym("s1p"), sym("rb")]
                                            ]
                                        ],
                                        [sym("if"), [sym(">"), sym("hd"), 0], [sym("set!"), sym("done"), sym("hd")]]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("<"), sym("done"), sym("rb")],
                            [
                                sym("let*"),
                                [
                                    [sym("y1p"), sym("i64"), [sym("+"), sym("y0p"), sym("pw_s")]],
                                    [
                                        sym("cbp"),
                                        sym("i64"),
                                        [
                                            sym("+"),
                                            [sym("+"), sym("dp_b"), [sym("shl"), sym("pw_s"), 4]],
                                            [sym("*"), sym("cr"), sym("cw_s")]
                                        ]
                                    ],
                                    [sym("crp"), sym("i64"), [sym("+"), sym("cbp"), [sym("shl"), sym("pw_s"), 2]]],
                                    [sym("x"), sym("i64"), sym("done")]
                                ],
                                [
                                    sym("while"),
                                    [sym("<"), sym("x"), sym("rb")],
                                    [
                                        sym("let*"),
                                        [
                                            [sym("so0"), sym("i64"), [sym("*"), sym("x"), 3]],
                                            [sym("so1"), sym("i64"), [sym("+"), sym("so0"), 3]],
                                            [
                                                sym("r00"),
                                                sym("i64"),
                                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("s0p")], sym("so0")]]
                                            ],
                                            [
                                                sym("g00"),
                                                sym("i64"),
                                                [
                                                    sym("zext"),
                                                    sym("i64"),
                                                    [sym("load"), sym("i8"), [sym("i64->ptr"), sym("s0p")], [sym("+"), sym("so0"), 1]]
                                                ]
                                            ],
                                            [
                                                sym("b00"),
                                                sym("i64"),
                                                [
                                                    sym("zext"),
                                                    sym("i64"),
                                                    [sym("load"), sym("i8"), [sym("i64->ptr"), sym("s0p")], [sym("+"), sym("so0"), 2]]
                                                ]
                                            ],
                                            [
                                                sym("r01"),
                                                sym("i64"),
                                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("s0p")], sym("so1")]]
                                            ],
                                            [
                                                sym("g01"),
                                                sym("i64"),
                                                [
                                                    sym("zext"),
                                                    sym("i64"),
                                                    [sym("load"), sym("i8"), [sym("i64->ptr"), sym("s0p")], [sym("+"), sym("so1"), 1]]
                                                ]
                                            ],
                                            [
                                                sym("b01"),
                                                sym("i64"),
                                                [
                                                    sym("zext"),
                                                    sym("i64"),
                                                    [sym("load"), sym("i8"), [sym("i64->ptr"), sym("s0p")], [sym("+"), sym("so1"), 2]]
                                                ]
                                            ],
                                            [
                                                sym("r10"),
                                                sym("i64"),
                                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("s1p")], sym("so0")]]
                                            ],
                                            [
                                                sym("g10"),
                                                sym("i64"),
                                                [
                                                    sym("zext"),
                                                    sym("i64"),
                                                    [sym("load"), sym("i8"), [sym("i64->ptr"), sym("s1p")], [sym("+"), sym("so0"), 1]]
                                                ]
                                            ],
                                            [
                                                sym("b10"),
                                                sym("i64"),
                                                [
                                                    sym("zext"),
                                                    sym("i64"),
                                                    [sym("load"), sym("i8"), [sym("i64->ptr"), sym("s1p")], [sym("+"), sym("so0"), 2]]
                                                ]
                                            ],
                                            [
                                                sym("r11"),
                                                sym("i64"),
                                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("s1p")], sym("so1")]]
                                            ],
                                            [
                                                sym("g11"),
                                                sym("i64"),
                                                [
                                                    sym("zext"),
                                                    sym("i64"),
                                                    [sym("load"), sym("i8"), [sym("i64->ptr"), sym("s1p")], [sym("+"), sym("so1"), 1]]
                                                ]
                                            ],
                                            [
                                                sym("b11"),
                                                sym("i64"),
                                                [
                                                    sym("zext"),
                                                    sym("i64"),
                                                    [sym("load"), sym("i8"), [sym("i64->ptr"), sym("s1p")], [sym("+"), sym("so1"), 2]]
                                                ]
                                            ],
                                            [
                                                sym("cb00"),
                                                sym("i64"),
                                                [
                                                    sym("shr"),
                                                    [
                                                        sym("+"),
                                                        [
                                                            sym("+"),
                                                            [sym("+"), [sym("*"), -11059, sym("r00")], [sym("*"), -21709, sym("g00")]],
                                                            [sym("shl"), sym("b00"), 15]
                                                        ],
                                                        8421375
                                                    ],
                                                    16
                                                ]
                                            ],
                                            [
                                                sym("cb01"),
                                                sym("i64"),
                                                [
                                                    sym("shr"),
                                                    [
                                                        sym("+"),
                                                        [
                                                            sym("+"),
                                                            [sym("+"), [sym("*"), -11059, sym("r01")], [sym("*"), -21709, sym("g01")]],
                                                            [sym("shl"), sym("b01"), 15]
                                                        ],
                                                        8421375
                                                    ],
                                                    16
                                                ]
                                            ],
                                            [
                                                sym("cb10"),
                                                sym("i64"),
                                                [
                                                    sym("shr"),
                                                    [
                                                        sym("+"),
                                                        [
                                                            sym("+"),
                                                            [sym("+"), [sym("*"), -11059, sym("r10")], [sym("*"), -21709, sym("g10")]],
                                                            [sym("shl"), sym("b10"), 15]
                                                        ],
                                                        8421375
                                                    ],
                                                    16
                                                ]
                                            ],
                                            [
                                                sym("cb11"),
                                                sym("i64"),
                                                [
                                                    sym("shr"),
                                                    [
                                                        sym("+"),
                                                        [
                                                            sym("+"),
                                                            [sym("+"), [sym("*"), -11059, sym("r11")], [sym("*"), -21709, sym("g11")]],
                                                            [sym("shl"), sym("b11"), 15]
                                                        ],
                                                        8421375
                                                    ],
                                                    16
                                                ]
                                            ],
                                            [
                                                sym("cr00"),
                                                sym("i64"),
                                                [
                                                    sym("shr"),
                                                    [
                                                        sym("+"),
                                                        [
                                                            sym("+"),
                                                            [sym("+"), [sym("shl"), sym("r00"), 15], [sym("*"), -27439, sym("g00")]],
                                                            [sym("*"), -5329, sym("b00")]
                                                        ],
                                                        8421375
                                                    ],
                                                    16
                                                ]
                                            ],
                                            [
                                                sym("cr01"),
                                                sym("i64"),
                                                [
                                                    sym("shr"),
                                                    [
                                                        sym("+"),
                                                        [
                                                            sym("+"),
                                                            [sym("+"), [sym("shl"), sym("r01"), 15], [sym("*"), -27439, sym("g01")]],
                                                            [sym("*"), -5329, sym("b01")]
                                                        ],
                                                        8421375
                                                    ],
                                                    16
                                                ]
                                            ],
                                            [
                                                sym("cr10"),
                                                sym("i64"),
                                                [
                                                    sym("shr"),
                                                    [
                                                        sym("+"),
                                                        [
                                                            sym("+"),
                                                            [sym("+"), [sym("shl"), sym("r10"), 15], [sym("*"), -27439, sym("g10")]],
                                                            [sym("*"), -5329, sym("b10")]
                                                        ],
                                                        8421375
                                                    ],
                                                    16
                                                ]
                                            ],
                                            [
                                                sym("cr11"),
                                                sym("i64"),
                                                [
                                                    sym("shr"),
                                                    [
                                                        sym("+"),
                                                        [
                                                            sym("+"),
                                                            [sym("+"), [sym("shl"), sym("r11"), 15], [sym("*"), -27439, sym("g11")]],
                                                            [sym("*"), -5329, sym("b11")]
                                                        ],
                                                        8421375
                                                    ],
                                                    16
                                                ]
                                            ],
                                            [sym("cx"), sym("i64"), [sym("shr"), sym("x"), 1]],
                                            [sym("bias"), sym("i64"), [sym("+"), 1, [sym("and"), sym("cx"), 1]]]
                                        ],
                                        [
                                            sym("store"),
                                            sym("i8"),
                                            [sym("i64->ptr"), sym("y0p")],
                                            sym("x"),
                                            [
                                                sym("trunc"),
                                                sym("i8"),
                                                [
                                                    sym("shr"),
                                                    [
                                                        sym("+"),
                                                        [
                                                            sym("+"),
                                                            [sym("+"), [sym("*"), 19595, sym("r00")], [sym("*"), 38470, sym("g00")]],
                                                            [sym("*"), 7471, sym("b00")]
                                                        ],
                                                        32768
                                                    ],
                                                    16
                                                ]
                                            ]
                                        ],
                                        [
                                            sym("store"),
                                            sym("i8"),
                                            [sym("i64->ptr"), sym("y0p")],
                                            [sym("+"), sym("x"), 1],
                                            [
                                                sym("trunc"),
                                                sym("i8"),
                                                [
                                                    sym("shr"),
                                                    [
                                                        sym("+"),
                                                        [
                                                            sym("+"),
                                                            [sym("+"), [sym("*"), 19595, sym("r01")], [sym("*"), 38470, sym("g01")]],
                                                            [sym("*"), 7471, sym("b01")]
                                                        ],
                                                        32768
                                                    ],
                                                    16
                                                ]
                                            ]
                                        ],
                                        [
                                            sym("store"),
                                            sym("i8"),
                                            [sym("i64->ptr"), sym("y1p")],
                                            sym("x"),
                                            [
                                                sym("trunc"),
                                                sym("i8"),
                                                [
                                                    sym("shr"),
                                                    [
                                                        sym("+"),
                                                        [
                                                            sym("+"),
                                                            [sym("+"), [sym("*"), 19595, sym("r10")], [sym("*"), 38470, sym("g10")]],
                                                            [sym("*"), 7471, sym("b10")]
                                                        ],
                                                        32768
                                                    ],
                                                    16
                                                ]
                                            ]
                                        ],
                                        [
                                            sym("store"),
                                            sym("i8"),
                                            [sym("i64->ptr"), sym("y1p")],
                                            [sym("+"), sym("x"), 1],
                                            [
                                                sym("trunc"),
                                                sym("i8"),
                                                [
                                                    sym("shr"),
                                                    [
                                                        sym("+"),
                                                        [
                                                            sym("+"),
                                                            [sym("+"), [sym("*"), 19595, sym("r11")], [sym("*"), 38470, sym("g11")]],
                                                            [sym("*"), 7471, sym("b11")]
                                                        ],
                                                        32768
                                                    ],
                                                    16
                                                ]
                                            ]
                                        ],
                                        [
                                            sym("store"),
                                            sym("i8"),
                                            [sym("i64->ptr"), sym("cbp")],
                                            sym("cx"),
                                            [
                                                sym("trunc"),
                                                sym("i8"),
                                                [
                                                    sym("shr"),
                                                    [
                                                        sym("+"),
                                                        [sym("+"), [sym("+"), [sym("+"), sym("cb00"), sym("cb01")], sym("cb10")], sym("cb11")],
                                                        sym("bias")
                                                    ],
                                                    2
                                                ]
                                            ]
                                        ],
                                        [
                                            sym("store"),
                                            sym("i8"),
                                            [sym("i64->ptr"), sym("crp")],
                                            sym("cx"),
                                            [
                                                sym("trunc"),
                                                sym("i8"),
                                                [
                                                    sym("shr"),
                                                    [
                                                        sym("+"),
                                                        [sym("+"), [sym("+"), [sym("+"), sym("cr00"), sym("cr01")], sym("cr10")], sym("cr11")],
                                                        sym("bias")
                                                    ],
                                                    2
                                                ]
                                            ]
                                        ],
                                        [sym("set!"), sym("x"), [sym("+"), sym("x"), 2]]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("cr"), [sym("+"), sym("cr"), 1]]
                ],
                [sym("ret"), sym("out")]
            ]
        ]
    ]

# Direct checked strip color entrypoints (each tree-shakes independently per codec).
# local
def xa_air_rt_w1r5_color_strip_ext_routine(rname, target, want_flt, want_bpp, pass_prev_p):
    return [sym("routine"), rname, [[sym("flt_v"), sym("val")], [sym("bpp_v"), sym("val")], [sym("dst"), sym("val")], [sym("doff_v"), sym("val")], [sym("raw"), sym("val")], [sym("roff_v"), sym("val")], [sym("prev"), sym("val")], [sym("poff_v"), sym("val")], [sym("rb_v"), sym("val")], [sym("affine"), sym("i64")]], sym("->"), [sym("val")], [sym("let"), [[sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]], [sym("rw"), sym("i64"), [sym("val->i64"), sym("raw")]], [sym("pw"), sym("i64"), [sym("val->i64"), sym("prev")]]], [sym("if"), [sym("or"), [sym("!="), [sym("and"), sym("dw"), 7], 5], [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], -5], 248], 248]], [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]], [sym("if"), [sym("or"), [sym("!="), [sym("and"), sym("rw"), 7], 5], [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], -5], 248], 248]], [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("rw")]], [sym("if"), [sym("or"), [sym("!="), [sym("and"), sym("pw"), 7], 5], [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw")], -5], 248], 248]], [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("pw")]], [sym("if"), [sym("!="), [sym("and"), [sym("or"), [sym("val->i64"), sym("flt_v")], [sym("val->i64"), sym("bpp_v")]], 7], 0], [sym("tailcall"), "rt_w1d_err_not_num_val"]], [sym("if"), [sym("!="), [sym("and"), [sym("or"), [sym("val->i64"), sym("doff_v")], [sym("or"), [sym("val->i64"), sym("roff_v")], [sym("or"), [sym("val->i64"), sym("poff_v")], [sym("val->i64"), sym("rb_v")]]]], 7], 0], [sym("tailcall"), "rt_prim_oob_val"]], [sym("if"), [sym("or"), [sym("!="), [sym("sar"), [sym("val->i64"), sym("flt_v")], 3], want_flt], [sym("!="), [sym("sar"), [sym("val->i64"), sym("bpp_v")], 3], want_bpp]], [sym("tailcall"), "rt_prim_oob_val"]], (
        [sym("tailcall"), target, sym("dst"), [sym("sar"), [sym("val->i64"), sym("doff_v")], 3], sym("raw"), [sym("sar"), [sym("val->i64"), sym("roff_v")], 3], sym("prev"), [sym("sar"), [sym("val->i64"), sym("poff_v")], 3], [sym("sar"), [sym("val->i64"), sym("rb_v")], 3], sym("affine")]
        if al_truthy(pass_prev_p)
        else [sym("tailcall"), target, sym("dst"), [sym("sar"), [sym("val->i64"), sym("doff_v")], 3], sym("raw"), [sym("sar"), [sym("val->i64"), sym("roff_v")], 3], [sym("sar"), [sym("val->i64"), sym("poff_v")], 3], [sym("sar"), [sym("val->i64"), sym("rb_v")], 3], sym("affine")]
    )]]

# Checked row-only extended color kernel (flt 9/10/11, bpp 3/4/5; zero references to strip420/vp8_fancy/rgb420).
# local
def xa_air_rt_w1r5_color_row_ext_routine():
    return [
        sym("routine"),
        "rt_w1r5_color_row_ext",
        [
            [sym("flt_v"), sym("val")],
            [sym("bpp_v"), sym("val")],
            [sym("dst"), sym("val")],
            [sym("doff_v"), sym("val")],
            [sym("raw"), sym("val")],
            [sym("roff_v"), sym("val")],
            [sym("prev"), sym("val")],
            [sym("poff_v"), sym("val")],
            [sym("rb_v"), sym("val")],
            [sym("affine"), sym("i64")]
        ],
        sym("->"),
        [sym("val")],
        [
            sym("let"),
            [
                [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]],
                [sym("rw"), sym("i64"), [sym("val->i64"), sym("raw")]],
                [sym("pw"), sym("i64"), [sym("val->i64"), sym("prev")]]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("and"), sym("dw"), 7], 5],
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], -5], 248], 248]
                ],
                [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("and"), sym("rw"), 7], 5],
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], -5], 248], 248]
                ],
                [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("rw")]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("and"), sym("pw"), 7], 5],
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw")], -5], 248], 248]
                ],
                [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("pw")]
            ],
            [
                sym("if"),
                [
                    sym("!="),
                    [sym("and"), [sym("or"), [sym("val->i64"), sym("flt_v")], [sym("val->i64"), sym("bpp_v")]], 7],
                    0
                ],
                [sym("tailcall"), "rt_w1d_err_not_num_val"]
            ],
            [
                sym("if"),
                [
                    sym("!="),
                    [
                        sym("and"),
                        [
                            sym("or"),
                            [sym("val->i64"), sym("doff_v")],
                            [
                                sym("or"),
                                [sym("val->i64"), sym("roff_v")],
                                [sym("or"), [sym("val->i64"), sym("poff_v")], [sym("val->i64"), sym("rb_v")]]
                            ]
                        ],
                        7
                    ],
                    0
                ],
                [sym("tailcall"), "rt_prim_oob_val"]
            ],
            [
                sym("let*"),
                [
                    [sym("flt"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("flt_v")], 3]],
                    [sym("bpp"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("bpp_v")], 3]],
                    [sym("doff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("doff_v")], 3]],
                    [sym("roff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("roff_v")], 3]],
                    [sym("poff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("poff_v")], 3]],
                    [sym("rb"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("rb_v")], 3]],
                    [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3]],
                    [sym("rlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 3]],
                    [sym("plen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw")], 3]],
                    [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("<"), sym("rb"), 0],
                        [sym("u>"), sym("doff"), sym("dlen")],
                        [sym("u>"), sym("roff"), sym("rlen")],
                        [sym("u>"), sym("poff"), sym("plen")]
                    ],
                    [sym("tailcall"), "rt_prim_oob_val"]
                ],
                [
                    sym("let"),
                    [[sym("dreq"), sym("i64"), 0], [sym("rreq"), sym("i64"), 0], [sym("preq"), sym("i64"), 0]],
                    [
                        sym("if"),
                        [sym("=="), sym("flt"), 9],
                        [
                            sym("progn"),
                            [
                                sym("if"),
                                [sym("and"), [sym("!="), sym("bpp"), 3], [sym("!="), sym("bpp"), 4], [sym("!="), sym("bpp"), 5]],
                                [sym("tailcall"), "rt_prim_oob_val"]
                            ],
                            [
                                sym("let"),
                                [[sym("db"), sym("i64"), [sym("if"), [sym("=="), sym("bpp"), 3], 3, 4]]],
                                [
                                    sym("if"),
                                    [
                                        sym("or"),
                                        [sym("u>"), sym("rb"), [sym("udiv"), [sym("-"), sym("dlen"), sym("doff")], sym("db")]],
                                        [sym("u>"), sym("rb"), [sym("-"), sym("rlen"), sym("roff")]],
                                        [sym("u>"), sym("rb"), [sym("shr"), [sym("-"), sym("plen"), sym("poff")], 1]]
                                    ],
                                    [sym("tailcall"), "rt_prim_oob_val"]
                                ],
                                [sym("set!"), sym("dreq"), [sym("*"), sym("rb"), sym("db")]],
                                [sym("set!"), sym("rreq"), sym("rb")],
                                [sym("set!"), sym("preq"), [sym("shl"), sym("rb"), 1]]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("flt"), 10],
                            [
                                sym("progn"),
                                [
                                    sym("if"),
                                    [sym("and"), [sym("!="), sym("bpp"), 3], [sym("!="), sym("bpp"), 4], [sym("!="), sym("bpp"), 5]],
                                    [sym("tailcall"), "rt_prim_oob_val"]
                                ],
                                [
                                    sym("let"),
                                    [
                                        [sym("cw"), sym("i64"), [sym("shr"), [sym("+"), sym("rb"), 1], 1]],
                                        [sym("db"), sym("i64"), [sym("if"), [sym("=="), sym("bpp"), 3], 3, 4]]
                                    ],
                                    [
                                        sym("if"),
                                        [
                                            sym("or"),
                                            [sym("u>"), sym("rb"), [sym("udiv"), [sym("-"), sym("dlen"), sym("doff")], sym("db")]],
                                            [sym("u>"), sym("rb"), [sym("-"), sym("rlen"), sym("roff")]],
                                            [sym("u>"), sym("cw"), [sym("shr"), [sym("-"), sym("plen"), sym("poff")], 2]]
                                        ],
                                        [sym("tailcall"), "rt_prim_oob_val"]
                                    ],
                                    [sym("set!"), sym("dreq"), [sym("*"), sym("rb"), sym("db")]],
                                    [sym("set!"), sym("rreq"), sym("rb")],
                                    [sym("set!"), sym("preq"), [sym("shl"), sym("cw"), 2]]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("flt"), 11],
                                [
                                    sym("progn"),
                                    [sym("if"), [sym("!="), sym("bpp"), 3], [sym("tailcall"), "rt_prim_oob_val"]],
                                    [
                                        sym("let"),
                                        [[sym("w2"), sym("i64"), [sym("shr"), sym("rb"), 1]]],
                                        [
                                            sym("if"),
                                            [
                                                sym("or"),
                                                [sym("u>"), sym("rb"), [sym("udiv"), [sym("-"), sym("rlen"), sym("roff")], 3]],
                                                [sym("u>"), sym("rb"), [sym("udiv"), [sym("-"), sym("plen"), sym("poff")], 3]],
                                                [
                                                    sym("u>"),
                                                    [sym("+"), [sym("shl"), sym("rb"), 1], [sym("shl"), sym("w2"), 1]],
                                                    [sym("-"), sym("dlen"), sym("doff")]
                                                ]
                                            ],
                                            [sym("tailcall"), "rt_prim_oob_val"]
                                        ],
                                        [sym("set!"), sym("dreq"), [sym("+"), [sym("shl"), sym("rb"), 1], [sym("shl"), sym("w2"), 1]]],
                                        [sym("set!"), sym("rreq"), [sym("*"), sym("rb"), 3]],
                                        [sym("set!"), sym("preq"), [sym("*"), sym("rb"), 3]]
                                    ]
                                ],
                                [sym("tailcall"), "rt_prim_oob_val"]
                            ]
                        ]
                    ],
                    [sym("if"), [sym("=="), sym("rb"), 0], [sym("ret"), sym("dst")]],
                    [
                        sym("if"),
                        [sym("=="), sym("sb"), 2],
                        [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1, [sym("shr"), sym("rb"), 4]]]
                    ],
                    [
                        sym("let*"),
                        [
                            [
                                sym("r_ov"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("=="), sym("dw"), sym("rw")],
                                        [
                                            sym("or"),
                                            [
                                                sym("and"),
                                                [sym("u<"), sym("roff"), sym("doff")],
                                                [sym("u<"), [sym("-"), sym("doff"), sym("roff")], sym("rreq")]
                                            ],
                                            [
                                                sym("and"),
                                                [sym("u<="), sym("doff"), sym("roff")],
                                                [sym("u<"), [sym("-"), sym("roff"), sym("doff")], sym("dreq")]
                                            ]
                                        ]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            [
                                sym("p_ov"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("=="), sym("dw"), sym("pw")],
                                        [
                                            sym("or"),
                                            [
                                                sym("and"),
                                                [sym("u<"), sym("poff"), sym("doff")],
                                                [sym("u<"), [sym("-"), sym("doff"), sym("poff")], sym("preq")]
                                            ],
                                            [
                                                sym("and"),
                                                [sym("u<="), sym("doff"), sym("poff")],
                                                [sym("u<"), [sym("-"), sym("poff"), sym("doff")], sym("dreq")]
                                            ]
                                        ]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            [
                                sym("in_p"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("!="), sym("affine"), 0],
                                        [sym("!="), sym("sb"), 2],
                                        [sym("=="), sym("r_ov"), 0],
                                        [sym("=="), sym("p_ov"), 0],
                                        [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), sym("dw"), 5]], 1]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            [
                                sym("out"),
                                sym("val"),
                                [
                                    sym("if"),
                                    [sym("!="), sym("in_p"), 0],
                                    sym("dst"),
                                    [sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
                                ]
                            ],
                            [sym("dp"), sym("i64"), [sym("+"), [sym("+"), [sym("val->i64"), sym("out")], 11], sym("doff")]],
                            [sym("rp"), sym("i64"), [sym("+"), [sym("+"), [sym("val->i64"), sym("raw")], 11], sym("roff")]],
                            [sym("pp"), sym("i64"), [sym("+"), [sym("+"), [sym("val->i64"), sym("prev")], 11], sym("poff")]],
                            [sym("done"), sym("i64"), 0]
                        ],
                        [
                            sym("impl"),
                            [sym("wasm32"), [sym("progn")]],
                            [sym("windows"), [sym("progn")]],
                            [sym("aarch64"), [sym("progn")]],
                            [
                                sym("portable"),
                                [
                                    sym("let"),
                                    [[sym("fl"), sym("i64"), [sym("call"), "rt_w1f_media_hw_flags"]]],
                                    [
                                        sym("if"),
                                        [sym("!="), [sym("and"), sym("fl"), 4], 0],
                                        [
                                            sym("let*"),
                                            [
                                                [sym("fbm"), sym("i64"), [sym("or"), sym("flt"), [sym("or"), [sym("shl"), sym("bpp"), 4], 512]]],
                                                [
                                                    sym("hd"),
                                                    sym("i64"),
                                                    [sym("call"), "rt_r5_png_unfilter_hw", sym("fbm"), sym("dp"), sym("rp"), sym("pp"), sym("rb")]
                                                ]
                                            ],
                                            [sym("if"), [sym(">"), sym("hd"), 0], [sym("set!"), sym("done"), sym("hd")]]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("and"), [sym("=="), sym("flt"), 10], [sym(">"), sym("done"), 0]],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("d2"),
                                        sym("i64"),
                                        [
                                            sym("if"),
                                            [sym(">"), [sym("+"), sym("done"), 2], sym("rb")],
                                            [sym("-"), sym("rb"), 2],
                                            sym("done")
                                        ]
                                    ]
                                ],
                                [
                                    sym("call-void"),
                                    "rt_w1r5_color_sw",
                                    sym("flt"),
                                    sym("bpp"),
                                    sym("dp"),
                                    sym("rp"),
                                    sym("pp"),
                                    sym("rb"),
                                    0,
                                    2
                                ],
                                [
                                    sym("if"),
                                    [sym("<"), [sym("+"), sym("d2"), 2], sym("rb")],
                                    [
                                        sym("call-void"),
                                        "rt_w1r5_color_sw",
                                        sym("flt"),
                                        sym("bpp"),
                                        sym("dp"),
                                        sym("rp"),
                                        sym("pp"),
                                        sym("rb"),
                                        [sym("+"), sym("d2"), 2],
                                        sym("rb")
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("<"), sym("done"), sym("rb")],
                                [
                                    sym("call-void"),
                                    "rt_w1r5_color_sw",
                                    sym("flt"),
                                    sym("bpp"),
                                    sym("dp"),
                                    sym("rp"),
                                    sym("pp"),
                                    sym("rb"),
                                    sym("done"),
                                    sym("rb")
                                ]
                            ]
                        ],
                        [sym("ret"), sym("out")]
                    ]
                ]
            ]
        ]
    ]

# General color dispatcher (routes strip modes to their specialized *_ext routines, else color_row_ext).
# local
def xa_air_rt_w1r5_color_ext_routine():
    return [
        sym("routine"),
        "rt_w1r5_color_ext",
        [
            [sym("flt_v"), sym("val")],
            [sym("bpp_v"), sym("val")],
            [sym("dst"), sym("val")],
            [sym("doff_v"), sym("val")],
            [sym("raw"), sym("val")],
            [sym("roff_v"), sym("val")],
            [sym("prev"), sym("val")],
            [sym("poff_v"), sym("val")],
            [sym("rb_v"), sym("val")],
            [sym("affine"), sym("i64")]
        ],
        sym("->"),
        [sym("val")],
        [sym("attrs"), sym("noguard")],
        [
            sym("if"),
            [
                sym("and"),
                [sym("=="), [sym("val->i64"), sym("flt_v")], 80],
                [sym("=="), [sym("val->i64"), sym("bpp_v")], 88]
            ],
            [
                sym("tailcall"),
                "rt_w1r5_color_strip420_ext",
                sym("flt_v"),
                sym("bpp_v"),
                sym("dst"),
                sym("doff_v"),
                sym("raw"),
                sym("roff_v"),
                sym("prev"),
                sym("poff_v"),
                sym("rb_v"),
                sym("affine")
            ]
        ],
        [
            sym("if"),
            [
                sym("and"),
                [sym("=="), [sym("val->i64"), sym("flt_v")], 80],
                [sym("=="), [sym("val->i64"), sym("bpp_v")], 120]
            ],
            [
                sym("tailcall"),
                "rt_w1r5_vp8_fancy_strip_ext",
                sym("flt_v"),
                sym("bpp_v"),
                sym("dst"),
                sym("doff_v"),
                sym("raw"),
                sym("roff_v"),
                sym("prev"),
                sym("poff_v"),
                sym("rb_v"),
                sym("affine")
            ]
        ],
        [
            sym("if"),
            [
                sym("and"),
                [sym("=="), [sym("val->i64"), sym("flt_v")], 88],
                [sym("=="), [sym("val->i64"), sym("bpp_v")], 88]
            ],
            [
                sym("tailcall"),
                "rt_w1r5_color_strip_rgb420_ext",
                sym("flt_v"),
                sym("bpp_v"),
                sym("dst"),
                sym("doff_v"),
                sym("raw"),
                sym("roff_v"),
                sym("prev"),
                sym("poff_v"),
                sym("rb_v"),
                sym("affine")
            ]
        ],
        [
            sym("tailcall"),
            "rt_w1r5_color_row_ext",
            sym("flt_v"),
            sym("bpp_v"),
            sym("dst"),
            sym("doff_v"),
            sym("raw"),
            sym("roff_v"),
            sym("prev"),
            sym("poff_v"),
            sym("rb_v"),
            sym("affine")
        ]
    ]

# Checked DEFLATE fast-inflate entrypoint (flt 13): validates bounds/aliasing, clamps lim_bits/olen_lim, and calls HW.
# State layout at dst[out_cap..out_cap+40): five i64 words [bp, olen, lim_bits, olen_lim, ran_hw].
# local
def xa_air_rt_w1r5_inflate_ext_routine():
    return [
        sym("routine"),
        "rt_w1r5_inflate_ext",
        [
            [sym("flt_v"), sym("val")],
            [sym("bpp_v"), sym("val")],
            [sym("dst"), sym("val")],
            [sym("doff_v"), sym("val")],
            [sym("raw"), sym("val")],
            [sym("roff_v"), sym("val")],
            [sym("prev"), sym("val")],
            [sym("poff_v"), sym("val")],
            [sym("rb_v"), sym("val")],
            [sym("affine"), sym("i64")]
        ],
        sym("->"),
        [sym("val")],
        [
            sym("let"),
            [
                [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]],
                [sym("rw"), sym("i64"), [sym("val->i64"), sym("raw")]],
                [sym("pw"), sym("i64"), [sym("val->i64"), sym("prev")]]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("and"), sym("dw"), 7], 5],
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], -5], 248], 248]
                ],
                [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("and"), sym("pw"), 7], 5],
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw")], -5], 248], 248]
                ],
                [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("pw")]
            ],
            [
                sym("let"),
                [[sym("rtg"), sym("i64"), [sym("and"), sym("rw"), 7]]],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("!="), sym("rtg"), 2],
                        [
                            sym("or"),
                            [sym("!="), sym("rtg"), 5],
                            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], -5], 248], 248]
                        ]
                    ],
                    [sym("tailcall"), "rt_err_type_val"]
                ],
                [
                    sym("if"),
                    [
                        sym("!="),
                        [sym("and"), [sym("or"), [sym("val->i64"), sym("flt_v")], [sym("val->i64"), sym("bpp_v")]], 7],
                        0
                    ],
                    [sym("tailcall"), "rt_w1d_err_not_num_val"]
                ],
                [
                    sym("if"),
                    [
                        sym("!="),
                        [
                            sym("and"),
                            [
                                sym("or"),
                                [sym("val->i64"), sym("doff_v")],
                                [
                                    sym("or"),
                                    [sym("val->i64"), sym("roff_v")],
                                    [sym("or"), [sym("val->i64"), sym("poff_v")], [sym("val->i64"), sym("rb_v")]]
                                ]
                            ],
                            7
                        ],
                        0
                    ],
                    [sym("tailcall"), "rt_prim_oob_val"]
                ],
                [
                    sym("let*"),
                    [
                        [sym("bpp"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("bpp_v")], 3]],
                        [sym("ocap"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("doff_v")], 3]],
                        [sym("send"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("roff_v")], 3]],
                        [sym("poff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("poff_v")], 3]],
                        [sym("rb"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("rb_v")], 3]],
                        [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3]],
                        [sym("plen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw")], 3]],
                        [
                            sym("rlen"),
                            sym("i64"),
                            [
                                sym("if"),
                                [sym("=="), sym("rtg"), 2],
                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 6],
                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 3]
                            ]
                        ],
                        [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("!="), sym("bpp"), 0],
                            [sym("!="), sym("rb"), 0],
                            [sym("u>"), sym("ocap"), sym("dlen")],
                            [sym("u<"), [sym("-"), sym("dlen"), sym("ocap")], 40],
                            [sym("u>"), sym("send"), sym("rlen")],
                            [sym("u>"), sym("poff"), sym("plen")],
                            [sym("u<"), [sym("-"), sym("plen"), sym("poff")], 16384]
                        ],
                        [sym("tailcall"), "rt_prim_oob_val"]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("sb"), 2],
                        [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1, [sym("shr"), sym("ocap"), 5]]]
                    ],
                    [
                        sym("let*"),
                        [
                            [
                                sym("in_p"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("!="), sym("affine"), 0],
                                        [sym("!="), sym("sb"), 2],
                                        [sym("!="), sym("dw"), sym("pw")],
                                        [sym("or"), [sym("!="), sym("rtg"), 5], [sym("!="), sym("dw"), sym("rw")]],
                                        [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), sym("dw"), 5]], 1]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            [
                                sym("out"),
                                sym("val"),
                                [
                                    sym("if"),
                                    [sym("!="), sym("in_p"), 0],
                                    sym("dst"),
                                    [sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
                                ]
                            ],
                            [sym("dp"), sym("i64"), [sym("+"), [sym("val->i64"), sym("out")], 11]],
                            [
                                sym("rp"),
                                sym("i64"),
                                [sym("+"), [sym("val->i64"), sym("raw")], [sym("if"), [sym("=="), sym("rtg"), 2], 14, 11]]
                            ],
                            [sym("pp"), sym("i64"), [sym("+"), [sym("+"), [sym("val->i64"), sym("prev")], 11], sym("poff")]]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("ocap"), 32], 0],
                        [
                            sym("if"),
                            [sym("and"), [sym(">="), sym("send"), 8], [sym(">="), sym("ocap"), 288]],
                            [
                                sym("let*"),
                                [
                                    [sym("bp"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dp")], sym("ocap")]],
                                    [
                                        sym("olen"),
                                        sym("i64"),
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("ocap"), 8]]
                                    ],
                                    [
                                        sym("lb0"),
                                        sym("i64"),
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("ocap"), 16]]
                                    ],
                                    [
                                        sym("ol0"),
                                        sym("i64"),
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("ocap"), 24]]
                                    ],
                                    [sym("mlb"), sym("i64"), [sym("shl"), [sym("-"), sym("send"), 8], 3]],
                                    [sym("mol"), sym("i64"), [sym("-"), sym("ocap"), 288]],
                                    [sym("lb"), sym("i64"), [sym("if"), [sym(">"), sym("lb0"), sym("mlb")], sym("mlb"), sym("lb0")]],
                                    [sym("ol"), sym("i64"), [sym("if"), [sym(">"), sym("ol0"), sym("mol")], sym("mol"), sym("ol0")]]
                                ],
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym(">="), sym("bp"), 0],
                                        [sym(">="), sym("olen"), 0],
                                        [sym(">="), sym("lb"), 0],
                                        [sym(">="), sym("ol"), 0],
                                        [sym("<="), sym("bp"), sym("lb")],
                                        [sym("<="), sym("olen"), sym("ol")]
                                    ],
                                    [
                                        sym("impl"),
                                        [sym("wasm32"), [sym("progn")]],
                                        [sym("windows"), [sym("progn")]],
                                        [
                                            sym("aarch64"),
                                            [
                                                sym("if"),
                                                [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 4], 0],
                                                [
                                                    sym("progn"),
                                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("ocap"), 16], sym("lb")],
                                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("ocap"), 24], sym("ol")],
                                                    [
                                                        sym("let"),
                                                        [
                                                            [
                                                                sym("hd"),
                                                                sym("i64"),
                                                                [sym("call"), "rt_r5_inflate_hw", 13, sym("dp"), sym("rp"), sym("pp"), sym("ocap")]
                                                            ]
                                                        ],
                                                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("ocap"), 32], sym("hd")]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        [
                                            sym("portable"),
                                            [
                                                sym("let"),
                                                [[sym("fl"), sym("i64"), [sym("call"), "rt_w1f_media_hw_flags"]]],
                                                [
                                                    sym("if"),
                                                    [sym("!="), [sym("and"), sym("fl"), 12], 0],
                                                    [
                                                        sym("progn"),
                                                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("ocap"), 16], sym("lb")],
                                                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("ocap"), 24], sym("ol")],
                                                        [
                                                            sym("let"),
                                                            [
                                                                [
                                                                    sym("hd"),
                                                                    sym("i64"),
                                                                    [sym("call"), "rt_r5_png_unfilter_hw", 13, sym("dp"), sym("rp"), sym("pp"), sym("ocap")]
                                                                ]
                                                            ],
                                                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("ocap"), 32], sym("hd")]
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [sym("ret"), sym("out")]
                    ]
                ]
            ]
        ]
    ]

# Checked JPEG SWAR token bitstream emitter entrypoint (flt 14): emits toks[soff..soff+n) via 4 KiB htab into out.
# Writes emitted token count to out[56..59] (0 when HW unavailable or buffer needs growth); preserves all invariants.
# local
def xa_air_rt_w1r5_jpeg_emit_ext_routine():
    return [
        sym("routine"),
        "rt_w1r5_jpeg_emit_ext",
        [
            [sym("flt_v"), sym("val")],
            [sym("bpp_v"), sym("val")],
            [sym("dst"), sym("val")],
            [sym("doff_v"), sym("val")],
            [sym("raw"), sym("val")],
            [sym("roff_v"), sym("val")],
            [sym("prev"), sym("val")],
            [sym("poff_v"), sym("val")],
            [sym("rb_v"), sym("val")],
            [sym("affine"), sym("i64")]
        ],
        sym("->"),
        [sym("val")],
        [
            sym("let"),
            [
                [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]],
                [sym("rw"), sym("i64"), [sym("val->i64"), sym("raw")]],
                [sym("pw"), sym("i64"), [sym("val->i64"), sym("prev")]]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("and"), sym("dw"), 7], 5],
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], -5], 248], 248]
                ],
                [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("and"), sym("pw"), 7], 5],
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw")], -5], 248], 248]
                ],
                [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("pw")]
            ],
            [
                sym("let"),
                [[sym("rtg"), sym("i64"), [sym("and"), sym("rw"), 7]]],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), sym("rtg"), 5],
                        [
                            sym("and"),
                            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], -5], 248], 184],
                            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], -5], 248], 248]
                        ]
                    ],
                    [sym("tailcall"), "rt_err_type_val"]
                ],
                [
                    sym("if"),
                    [
                        sym("!="),
                        [sym("and"), [sym("or"), [sym("val->i64"), sym("flt_v")], [sym("val->i64"), sym("bpp_v")]], 7],
                        0
                    ],
                    [sym("tailcall"), "rt_w1d_err_not_num_val"]
                ],
                [
                    sym("if"),
                    [
                        sym("!="),
                        [
                            sym("and"),
                            [
                                sym("or"),
                                [sym("val->i64"), sym("doff_v")],
                                [
                                    sym("or"),
                                    [sym("val->i64"), sym("roff_v")],
                                    [sym("or"), [sym("val->i64"), sym("poff_v")], [sym("val->i64"), sym("rb_v")]]
                                ]
                            ],
                            7
                        ],
                        0
                    ],
                    [sym("tailcall"), "rt_prim_oob_val"]
                ],
                [
                    sym("let*"),
                    [
                        [sym("bpp"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("bpp_v")], 3]],
                        [sym("doff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("doff_v")], 3]],
                        [sym("roff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("roff_v")], 3]],
                        [sym("poff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("poff_v")], 3]],
                        [sym("cnt"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("rb_v")], 3]],
                        [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3]],
                        [
                            sym("rlen"),
                            sym("i64"),
                            [
                                sym("if"),
                                [sym("=="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], -5], 248], 248],
                                [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 3], 2],
                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 3]
                            ]
                        ],
                        [sym("plen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw")], 3]],
                        [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("!="), sym("bpp"), 0],
                            [sym("!="), sym("doff"), 0],
                            [sym("<"), sym("dlen"), 64],
                            [sym("<"), sym("cnt"), 0],
                            [sym("u>"), sym("roff"), sym("rlen")],
                            [sym("u>"), sym("cnt"), [sym("-"), sym("rlen"), sym("roff")]],
                            [sym("u>"), sym("poff"), sym("plen")],
                            [sym("u<"), [sym("-"), sym("plen"), sym("poff")], 4096]
                        ],
                        [sym("tailcall"), "rt_prim_oob_val"]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("sb"), 2],
                        [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1, [sym("shr"), sym("cnt"), 4]]]
                    ],
                    [
                        sym("let*"),
                        [
                            [
                                sym("in_p"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("!="), sym("affine"), 0],
                                        [sym("!="), sym("sb"), 2],
                                        [sym("!="), sym("dw"), sym("pw")],
                                        [sym("!="), sym("dw"), sym("rw")],
                                        [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), sym("dw"), 5]], 1]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            [
                                sym("out"),
                                sym("val"),
                                [
                                    sym("if"),
                                    [sym("!="), sym("in_p"), 0],
                                    sym("dst"),
                                    [sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
                                ]
                            ],
                            [sym("dp"), sym("i64"), [sym("+"), [sym("val->i64"), sym("out")], 11]],
                            [
                                sym("rp"),
                                sym("i64"),
                                [sym("+"), [sym("+"), [sym("val->i64"), sym("raw")], 11], [sym("shl"), sym("roff"), 2]]
                            ],
                            [sym("pp"), sym("i64"), [sym("+"), [sym("+"), [sym("val->i64"), sym("prev")], 11], sym("poff")]],
                            [
                                sym("pos"),
                                sym("i64"),
                                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("dp")], 0]]
                            ],
                            [
                                sym("cap"),
                                sym("i64"),
                                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("dp")], 4]]
                            ],
                            [
                                sym("bc"),
                                sym("i64"),
                                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("dp")], 20]]
                            ],
                            [
                                sym("err"),
                                sym("i64"),
                                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("dp")], 24]]
                            ]
                        ],
                        [sym("store"), sym("i32"), [sym("i64->ptr"), sym("dp")], 56, [sym("trunc"), sym("i32"), 0]],
                        [
                            sym("let"),
                            [[sym("hok"), sym("i64"), 1], [sym("hi"), sym("i64"), 0]],
                            [
                                sym("while"),
                                [sym("<"), sym("hi"), 1024],
                                [
                                    sym("if"),
                                    [
                                        sym("u>"),
                                        [
                                            sym("shr"),
                                            [
                                                sym("zext"),
                                                sym("i64"),
                                                [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pp")], [sym("shl"), sym("hi"), 2]]
                                            ],
                                            16
                                        ],
                                        16
                                    ],
                                    [sym("set!"), sym("hok"), 0]
                                ],
                                [sym("set!"), sym("hi"), [sym("+"), sym("hi"), 1]]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("=="), sym("hok"), 1],
                                    [sym(">"), sym("cnt"), 0],
                                    [sym("=="), sym("err"), 0],
                                    [sym("<="), sym("cap"), sym("dlen")],
                                    [sym(">="), sym("pos"), 64],
                                    [sym("<="), sym("pos"), sym("cap")],
                                    [sym(">="), [sym("-"), sym("cap"), sym("pos")], 16],
                                    [sym("<="), sym("bc"), 31]
                                ],
                                [
                                    sym("impl"),
                                    [sym("wasm32"), [sym("progn")]],
                                    [sym("windows"), [sym("progn")]],
                                    [sym("aarch64"), [sym("progn")]],
                                    [
                                        sym("portable"),
                                        [
                                            sym("let"),
                                            [[sym("fl"), sym("i64"), [sym("call"), "rt_w1f_media_hw_flags"]]],
                                            [
                                                sym("if"),
                                                [sym("!="), [sym("and"), sym("fl"), 12], 0],
                                                [sym("call-void"), "rt_r5_png_unfilter_hw", 14, sym("dp"), sym("rp"), sym("pp"), sym("cnt")]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [sym("ret"), sym("out")]
                    ]
                ]
            ]
        ]
    ]

# Checked fused 1-pass MCU-row AVX2 FDCT + Quant + Direct Huffman encoder entrypoint (flt 15).
# mode (bpp): 0=Gray8 (n 8x8 blocks), 1=Y420 (n MCUs = 6*n blocks). Validates all quant/zz tables once per row.
# local
def xa_air_rt_w1r5_jpeg_enc_row_ext_routine():
    return [
        sym("routine"),
        "rt_w1r5_jpeg_enc_row_ext",
        [
            [sym("flt_v"), sym("val")],
            [sym("bpp_v"), sym("val")],
            [sym("dst"), sym("val")],
            [sym("doff_v"), sym("val")],
            [sym("raw"), sym("val")],
            [sym("roff_v"), sym("val")],
            [sym("prev"), sym("val")],
            [sym("poff_v"), sym("val")],
            [sym("rb_v"), sym("val")],
            [sym("affine"), sym("i64")]
        ],
        sym("->"),
        [sym("val")],
        [
            sym("let"),
            [
                [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]],
                [sym("rw"), sym("i64"), [sym("val->i64"), sym("raw")]],
                [sym("pw_v"), sym("i64"), [sym("val->i64"), sym("prev")]]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("and"), sym("dw"), 7], 5],
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], -5], 248], 248]
                ],
                [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
            ],
            [
                sym("let*"),
                [
                    [sym("rtag"), sym("i64"), [sym("and"), sym("rw"), 7]],
                    [
                        sym("rstr"),
                        sym("i64"),
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("=="), sym("rtag"), 2],
                                [sym("=="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], -2], 248], 16]
                            ],
                            1,
                            0
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("=="), sym("rstr"), 0],
                        [
                            sym("or"),
                            [sym("!="), sym("rtag"), 5],
                            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], -5], 248], 248]
                        ]
                    ],
                    [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("rw")]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("pw_v"), 7], 5],
                        [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw_v")], -5], 248], 248]
                    ],
                    [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("pw_v")]
                ],
                [
                    sym("if"),
                    [
                        sym("!="),
                        [sym("and"), [sym("or"), [sym("val->i64"), sym("flt_v")], [sym("val->i64"), sym("bpp_v")]], 7],
                        0
                    ],
                    [sym("tailcall"), "rt_w1d_err_not_num_val"]
                ],
                [
                    sym("if"),
                    [
                        sym("!="),
                        [
                            sym("and"),
                            [
                                sym("or"),
                                [sym("val->i64"), sym("doff_v")],
                                [
                                    sym("or"),
                                    [sym("val->i64"), sym("roff_v")],
                                    [sym("or"), [sym("val->i64"), sym("poff_v")], [sym("val->i64"), sym("rb_v")]]
                                ]
                            ],
                            7
                        ],
                        0
                    ],
                    [sym("tailcall"), "rt_prim_oob_val"]
                ],
                [
                    sym("let*"),
                    [
                        [sym("mode"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("bpp_v")], 3]],
                        [sym("stride"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("doff_v")], 3]],
                        [sym("roff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("roff_v")], 3]],
                        [sym("poff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("poff_v")], 3]],
                        [sym("nmcu"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("rb_v")], 3]],
                        [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3]],
                        [
                            sym("rlen"),
                            sym("i64"),
                            [
                                sym("if"),
                                [sym("!="), sym("rstr"), 0],
                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 6],
                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 3]
                            ]
                        ],
                        [sym("plen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw_v")], 3]],
                        [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [
                                sym("and"),
                                [sym("!="), sym("mode"), 0],
                                [sym("!="), sym("mode"), 1],
                                [sym("!="), sym("mode"), 4],
                                [sym("!="), sym("mode"), 5],
                                [sym("!="), sym("mode"), 11],
                                [sym("!="), sym("mode"), 15]
                            ],
                            [sym("<"), sym("dlen"), 64],
                            [sym("<"), sym("nmcu"), 0],
                            [sym("<"), sym("stride"), 8],
                            [sym(">"), sym("stride"), 1048576],
                            [sym("<"), sym("roff"), 0],
                            [sym("u>"), sym("roff"), sym("rlen")],
                            [sym("<"), sym("poff"), 0],
                            [sym(">"), sym("poff"), 4096],
                            [sym("and"), [sym(">"), sym("poff"), 0], [sym("!="), sym("mode"), 0], [sym("!="), sym("mode"), 11]],
                            [sym("<"), sym("plen"), 6144]
                        ],
                        [sym("tailcall"), "rt_prim_oob_val"]
                    ],
                    [
                        sym("let"),
                        [[sym("nrows"), sym("i64"), [sym("if"), [sym(">"), sym("poff"), 0], sym("poff"), 1]]],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("mode"), 8], 0],
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [sym("u>"), sym("nmcu"), [sym("udiv"), sym("stride"), 48]],
                                    [
                                        sym("<"),
                                        [sym("-"), sym("rlen"), sym("roff")],
                                        [sym("*"), sym("nrows"), [sym("shl"), sym("stride"), 4]]
                                    ]
                                ],
                                [sym("tailcall"), "rt_prim_oob_val"]
                            ],
                            [
                                sym("if"),
                                [sym("=="), [sym("and"), sym("mode"), 1], 0],
                                [
                                    sym("if"),
                                    [
                                        sym("or"),
                                        [sym("u>"), sym("nmcu"), [sym("shr"), sym("stride"), 3]],
                                        [
                                            sym("<"),
                                            [sym("-"), sym("rlen"), sym("roff")],
                                            [sym("*"), sym("nrows"), [sym("shl"), sym("stride"), 3]]
                                        ]
                                    ],
                                    [sym("tailcall"), "rt_prim_oob_val"]
                                ],
                                [
                                    sym("if"),
                                    [
                                        sym("or"),
                                        [sym("!="), [sym("and"), sym("stride"), 1], 0],
                                        [sym("u>"), sym("nmcu"), [sym("shr"), sym("stride"), 4]],
                                        [sym("<"), [sym("-"), sym("rlen"), sym("roff")], [sym("*"), sym("stride"), 24]]
                                    ],
                                    [sym("tailcall"), "rt_prim_oob_val"]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("sb"), 2],
                            [
                                sym("call-void"),
                                "rt_w1d_sb_charge",
                                [
                                    sym("+"),
                                    1,
                                    [
                                        sym("*"),
                                        sym("nrows"),
                                        [sym("*"), sym("nmcu"), [sym("if"), [sym("!="), [sym("and"), sym("mode"), 1], 0], 12, 2]]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("let*"),
                            [
                                [
                                    sym("in_p"),
                                    sym("i64"),
                                    [
                                        sym("if"),
                                        [
                                            sym("and"),
                                            [sym("!="), sym("affine"), 0],
                                            [sym("!="), sym("sb"), 2],
                                            [sym("!="), sym("dw"), sym("rw")],
                                            [sym("!="), sym("dw"), sym("pw_v")],
                                            [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), sym("dw"), 5]], 1]
                                        ],
                                        1,
                                        0
                                    ]
                                ],
                                [
                                    sym("out"),
                                    sym("val"),
                                    [
                                        sym("if"),
                                        [sym("!="), sym("in_p"), 0],
                                        sym("dst"),
                                        [sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
                                    ]
                                ],
                                [sym("dp"), sym("i64"), [sym("+"), [sym("val->i64"), sym("out")], 11]],
                                [
                                    sym("rp"),
                                    sym("i64"),
                                    [
                                        sym("+"),
                                        [sym("+"), [sym("val->i64"), sym("raw")], [sym("if"), [sym("!="), sym("rstr"), 0], 14, 11]],
                                        sym("roff")
                                    ]
                                ],
                                [sym("pp"), sym("i64"), [sym("+"), [sym("val->i64"), sym("prev")], 11]],
                                [
                                    sym("pos"),
                                    sym("i64"),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("dp")], 0]]
                                ],
                                [
                                    sym("cap"),
                                    sym("i64"),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("dp")], 4]]
                                ],
                                [
                                    sym("bc"),
                                    sym("i64"),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("dp")], 20]]
                                ],
                                [
                                    sym("err"),
                                    sym("i64"),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("dp")], 24]]
                                ],
                                [sym("is_opt"), sym("i64"), [sym("if"), [sym("!="), [sym("and"), sym("mode"), 4], 0], 1, 0]],
                                [sym("min_pos"), sym("i64"), [sym("if"), [sym("!="), sym("is_opt"), 0], 4160, 64]],
                                [sym("min_rsv"), sym("i64"), [sym("if"), [sym("!="), sym("is_opt"), 0], 1600, 3072]],
                                [
                                    sym("row_step"),
                                    sym("i64"),
                                    [
                                        sym("if"),
                                        [sym("!="), [sym("and"), sym("mode"), 8], 0],
                                        [sym("shl"), sym("stride"), 4],
                                        [sym("shl"), sym("stride"), 3]
                                    ]
                                ],
                                [sym("ok"), sym("i64"), 1],
                                [sym("k"), sym("i64"), 0]
                            ],
                            [sym("store"), sym("i32"), [sym("i64->ptr"), sym("dp")], 56, [sym("trunc"), sym("i32"), 0]],
                            [sym("store"), sym("i32"), [sym("i64->ptr"), sym("dp")], 60, [sym("trunc"), sym("i32"), 0]],
                            [
                                sym("while"),
                                [sym("<"), sym("k"), 64],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("zz"),
                                            sym("i64"),
                                            [
                                                sym("zext"),
                                                sym("i64"),
                                                [sym("load"), sym("i8"), [sym("i64->ptr"), sym("pp")], [sym("+"), 1536, sym("k")]]
                                            ]
                                        ],
                                        [
                                            sym("nz"),
                                            sym("i64"),
                                            [
                                                sym("zext"),
                                                sym("i64"),
                                                [sym("load"), sym("i8"), [sym("i64->ptr"), sym("pp")], [sym("+"), 1600, sym("k")]]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("or"), [sym(">"), sym("zz"), 63], [sym(">"), sym("nz"), 63]],
                                        [sym("set!"), sym("ok"), 0]
                                    ]
                                ],
                                [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("is_opt"), 0],
                                [
                                    sym("if"),
                                    [sym("<"), sym("plen"), 18432],
                                    [sym("set!"), sym("ok"), 0],
                                    [
                                        sym("progn"),
                                        [sym("set!"), sym("k"), 0],
                                        [
                                            sym("while"),
                                            [sym("<"), sym("k"), 1024],
                                            [
                                                sym("if"),
                                                [
                                                    sym("u>"),
                                                    [
                                                        sym("shr"),
                                                        [
                                                            sym("zext"),
                                                            sym("i64"),
                                                            [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pp")], [sym("+"), 2048, [sym("shl"), sym("k"), 2]]]
                                                        ],
                                                        16
                                                    ],
                                                    16
                                                ],
                                                [sym("set!"), sym("ok"), 0]
                                            ],
                                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                                        ],
                                        [sym("set!"), sym("k"), 0],
                                        [
                                            sym("while"),
                                            [sym("<"), sym("k"), 2048],
                                            [
                                                sym("if"),
                                                [
                                                    sym("u>"),
                                                    [
                                                        sym("shr"),
                                                        [
                                                            sym("zext"),
                                                            sym("i64"),
                                                            [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pp")], [sym("+"), 6144, [sym("shl"), sym("k"), 2]]]
                                                        ],
                                                        16
                                                    ],
                                                    10
                                                ],
                                                [sym("set!"), sym("ok"), 0]
                                            ],
                                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                                        ],
                                        [sym("set!"), sym("k"), 0],
                                        [
                                            sym("while"),
                                            [sym("<"), sym("k"), 512],
                                            [
                                                sym("if"),
                                                [
                                                    sym("u>"),
                                                    [
                                                        sym("zext"),
                                                        sym("i64"),
                                                        [
                                                            sym("load"),
                                                            sym("i32"),
                                                            [sym("i64->ptr"), sym("pp")],
                                                            [sym("+"), 14340, [sym("shl"), sym("k"), 3]]
                                                        ]
                                                    ],
                                                    26
                                                ],
                                                [sym("set!"), sym("ok"), 0]
                                            ],
                                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                                        ],
                                        [sym("set!"), sym("k"), 0],
                                        [
                                            sym("while"),
                                            [sym("<"), sym("k"), 32],
                                            [
                                                sym("if"),
                                                [
                                                    sym("u>"),
                                                    [
                                                        sym("zext"),
                                                        sym("i64"),
                                                        [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pp")], [sym("+"), 1796, [sym("shl"), sym("k"), 3]]]
                                                    ],
                                                    27
                                                ],
                                                [sym("set!"), sym("ok"), 0]
                                            ],
                                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("=="), sym("ok"), 1],
                                    [sym(">"), sym("nmcu"), 0],
                                    [sym("=="), sym("err"), 0],
                                    [sym("<="), sym("cap"), sym("dlen")],
                                    [sym(">="), sym("pos"), sym("min_pos")],
                                    [sym("<="), sym("pos"), sym("cap")],
                                    [sym(">="), [sym("-"), sym("cap"), sym("pos")], sym("min_rsv")],
                                    [sym("<="), sym("bc"), 31]
                                ],
                                [
                                    sym("impl"),
                                    [sym("wasm32"), [sym("progn")]],
                                    [sym("windows"), [sym("progn")]],
                                    [
                                        sym("aarch64"),
                                        [
                                            sym("if"),
                                            [
                                                sym("and"),
                                                [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 4], 0],
                                                [sym("or"), [sym("=="), sym("mode"), 0], [sym("=="), sym("mode"), 1], [sym("=="), sym("mode"), 11]]
                                            ],
                                            [
                                                sym("let"),
                                                [
                                                    [
                                                        sym("fbm"),
                                                        sym("i64"),
                                                        [sym("or"), 15, [sym("or"), [sym("shl"), sym("mode"), 4], [sym("shl"), sym("stride"), 16]]]
                                                    ],
                                                    [sym("ry"), sym("i64"), 0]
                                                ],
                                                [
                                                    sym("while"),
                                                    [sym("<"), sym("ry"), sym("nrows")],
                                                    [sym("store"), sym("i32"), [sym("i64->ptr"), sym("dp")], 56, [sym("trunc"), sym("i32"), 0]],
                                                    [
                                                        sym("let"),
                                                        [
                                                            [
                                                                sym("cp"),
                                                                sym("i64"),
                                                                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("dp")], 0]]
                                                            ],
                                                            [
                                                                sym("ce"),
                                                                sym("i64"),
                                                                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("dp")], 24]]
                                                            ]
                                                        ],
                                                        [
                                                            sym("if"),
                                                            [
                                                                sym("or"),
                                                                [sym("!="), sym("ce"), 0],
                                                                [sym("<"), [sym("-"), sym("cap"), sym("cp")], sym("min_rsv")]
                                                            ],
                                                            [sym("break")]
                                                        ]
                                                    ],
                                                    [
                                                        sym("call-void"),
                                                        "rt_r5_jenc_hw",
                                                        sym("fbm"),
                                                        sym("dp"),
                                                        [sym("+"), sym("rp"), [sym("*"), sym("ry"), sym("row_step")]],
                                                        sym("pp"),
                                                        sym("nmcu")
                                                    ],
                                                    [
                                                        sym("if"),
                                                        [
                                                            sym("or"),
                                                            [
                                                                sym("!="),
                                                                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("dp")], 24]],
                                                                0
                                                            ],
                                                            [
                                                                sym("<"),
                                                                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("dp")], 56]],
                                                                sym("nmcu")
                                                            ]
                                                        ],
                                                        [sym("break")]
                                                    ],
                                                    [sym("set!"), sym("ry"), [sym("+"), sym("ry"), 1]]
                                                ],
                                                [sym("store"), sym("i32"), [sym("i64->ptr"), sym("dp")], 60, [sym("trunc"), sym("i32"), sym("ry")]]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("portable"),
                                        [
                                            sym("let"),
                                            [[sym("fl"), sym("i64"), [sym("call"), "rt_w1f_media_hw_flags"]]],
                                            [
                                                sym("if"),
                                                [sym("!="), [sym("and"), sym("fl"), 4], 0],
                                                [
                                                    sym("let"),
                                                    [
                                                        [
                                                            sym("fbm"),
                                                            sym("i64"),
                                                            [sym("or"), 15, [sym("or"), [sym("shl"), sym("mode"), 4], [sym("shl"), sym("stride"), 16]]]
                                                        ],
                                                        [sym("ry"), sym("i64"), 0]
                                                    ],
                                                    [
                                                        sym("while"),
                                                        [sym("<"), sym("ry"), sym("nrows")],
                                                        [sym("store"), sym("i32"), [sym("i64->ptr"), sym("dp")], 56, [sym("trunc"), sym("i32"), 0]],
                                                        [
                                                            sym("let"),
                                                            [
                                                                [
                                                                    sym("cp"),
                                                                    sym("i64"),
                                                                    [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("dp")], 0]]
                                                                ],
                                                                [
                                                                    sym("ce"),
                                                                    sym("i64"),
                                                                    [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("dp")], 24]]
                                                                ]
                                                            ],
                                                            [
                                                                sym("if"),
                                                                [
                                                                    sym("or"),
                                                                    [sym("!="), sym("ce"), 0],
                                                                    [sym("<"), [sym("-"), sym("cap"), sym("cp")], sym("min_rsv")]
                                                                ],
                                                                [sym("break")]
                                                            ]
                                                        ],
                                                        [
                                                            sym("call-void"),
                                                            "rt_r5_png_unfilter_hw",
                                                            sym("fbm"),
                                                            sym("dp"),
                                                            [sym("+"), sym("rp"), [sym("*"), sym("ry"), sym("row_step")]],
                                                            sym("pp"),
                                                            sym("nmcu")
                                                        ],
                                                        [
                                                            sym("if"),
                                                            [
                                                                sym("or"),
                                                                [
                                                                    sym("!="),
                                                                    [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("dp")], 24]],
                                                                    0
                                                                ],
                                                                [
                                                                    sym("<"),
                                                                    [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("dp")], 56]],
                                                                    sym("nmcu")
                                                                ]
                                                            ],
                                                            [sym("break")]
                                                        ],
                                                        [sym("set!"), sym("ry"), [sym("+"), sym("ry"), 1]]
                                                    ],
                                                    [sym("store"), sym("i32"), [sym("i64->ptr"), sym("dp")], 60, [sym("trunc"), sym("i32"), sym("ry")]]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("ret"), sym("out")]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Checked fused Baseline 4:2:0 JPEG Huffman + pure-VEX AVX2 IDCT MCU-row decoder (flt 16).
# Writes Y(16*pw) | Cb(8*cw) | Cr(8*cw) directly into dst[doff..] and updates 64B state at dst[poff..poff+64).
# Rolls back cleanly to exact MCU boundary on markers, EOF, invalid codes, or |c|>1023 so Alien fallback is bit-exact.
# local
def xa_air_rt_w1r5_jpeg_dec_ext_routine():
    return [
        sym("routine"),
        "rt_w1r5_jpeg_dec_ext",
        [
            [sym("flt_v"), sym("val")],
            [sym("bpp_v"), sym("val")],
            [sym("dst"), sym("val")],
            [sym("doff_v"), sym("val")],
            [sym("raw"), sym("val")],
            [sym("roff_v"), sym("val")],
            [sym("prev"), sym("val")],
            [sym("poff_v"), sym("val")],
            [sym("rb_v"), sym("val")],
            [sym("affine"), sym("i64")]
        ],
        sym("->"),
        [sym("val")],
        [
            sym("let"),
            [
                [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]],
                [sym("rw"), sym("i64"), [sym("val->i64"), sym("raw")]],
                [sym("pw_v"), sym("i64"), [sym("val->i64"), sym("prev")]]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("and"), sym("dw"), 7], 5],
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], -5], 248], 248]
                ],
                [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("and"), sym("pw_v"), 7], 5],
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw_v")], -5], 248], 248]
                ],
                [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("pw_v")]
            ],
            [
                sym("let"),
                [[sym("rtg"), sym("i64"), [sym("and"), sym("rw"), 7]]],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("!="), sym("rtg"), 2],
                        [
                            sym("or"),
                            [sym("!="), sym("rtg"), 5],
                            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], -5], 248], 248]
                        ]
                    ],
                    [sym("tailcall"), "rt_err_type_val"]
                ],
                [
                    sym("if"),
                    [
                        sym("!="),
                        [sym("and"), [sym("or"), [sym("val->i64"), sym("flt_v")], [sym("val->i64"), sym("bpp_v")]], 7],
                        0
                    ],
                    [sym("tailcall"), "rt_w1d_err_not_num_val"]
                ],
                [
                    sym("if"),
                    [
                        sym("!="),
                        [
                            sym("and"),
                            [
                                sym("or"),
                                [sym("val->i64"), sym("doff_v")],
                                [
                                    sym("or"),
                                    [sym("val->i64"), sym("roff_v")],
                                    [sym("or"), [sym("val->i64"), sym("poff_v")], [sym("val->i64"), sym("rb_v")]]
                                ]
                            ],
                            7
                        ],
                        0
                    ],
                    [sym("tailcall"), "rt_prim_oob_val"]
                ],
                [
                    sym("let*"),
                    [
                        [sym("mode"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("bpp_v")], 3]],
                        [sym("pw"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("doff_v")], 3]],
                        [sym("send"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("roff_v")], 3]],
                        [sym("st_off"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("poff_v")], 3]],
                        [sym("nmcu"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("rb_v")], 3]],
                        [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3]],
                        [sym("plen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw_v")], 3]],
                        [
                            sym("rlen"),
                            sym("i64"),
                            [
                                sym("if"),
                                [sym("=="), sym("rtg"), 2],
                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 6],
                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 3]
                            ]
                        ],
                        [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]
                    ],
                    [sym("if"), [sym("u>"), sym("mode"), 3], [sym("tailcall"), "rt_prim_oob_val"]],
                    [
                        sym("let*"),
                        [
                            [sym("sh"), sym("i64"), [sym("-"), 4, sym("mode")]],
                            [sym("ms"), sym("i64"), [sym("shl"), 1, sym("sh")]],
                            [
                                sym("min_st"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym("=="), sym("mode"), 0],
                                    [sym("*"), sym("pw"), 24],
                                    [sym("*"), sym("pw"), [sym("*"), 3, sym("ms")]]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("<"), sym("pw"), sym("ms")],
                                [sym(">"), sym("pw"), 1048576],
                                [sym("!="), [sym("and"), sym("pw"), [sym("-"), sym("ms"), 1]], 0],
                                [sym("<"), sym("nmcu"), 0],
                                [sym("u>"), sym("nmcu"), [sym("shr"), sym("pw"), sym("sh")]],
                                [sym("u>"), sym("send"), sym("rlen")],
                                [sym("u>"), sym("st_off"), sym("dlen")],
                                [sym("u<"), [sym("-"), sym("dlen"), sym("st_off")], 64],
                                [sym("<"), sym("st_off"), sym("min_st")],
                                [sym("<"), sym("plen"), 19456]
                            ],
                            [sym("tailcall"), "rt_prim_oob_val"]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("sb"), 2],
                        [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1, [sym("*"), sym("nmcu"), 12]]]
                    ],
                    [
                        sym("let*"),
                        [
                            [
                                sym("in_p"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("!="), sym("affine"), 0],
                                        [sym("!="), sym("sb"), 2],
                                        [sym("!="), sym("dw"), sym("pw_v")],
                                        [sym("or"), [sym("!="), sym("rtg"), 5], [sym("!="), sym("dw"), sym("rw")]],
                                        [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), sym("dw"), 5]], 1]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            [
                                sym("out"),
                                sym("val"),
                                [
                                    sym("if"),
                                    [sym("!="), sym("in_p"), 0],
                                    sym("dst"),
                                    [sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
                                ]
                            ],
                            [sym("dp"), sym("i64"), [sym("+"), [sym("val->i64"), sym("out")], 11]],
                            [
                                sym("rp"),
                                sym("i64"),
                                [sym("+"), [sym("val->i64"), sym("raw")], [sym("if"), [sym("=="), sym("rtg"), 2], 14, 11]]
                            ],
                            [sym("pp"), sym("i64"), [sym("+"), [sym("val->i64"), sym("prev")], 11]],
                            [sym("pos"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dp")], sym("st_off")]],
                            [
                                sym("bc"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("st_off"), 16]]
                            ],
                            [sym("ok"), sym("i64"), 1],
                            [sym("k"), sym("i64"), 0]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("st_off"), 48], 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("st_off"), 56], 0],
                        [
                            sym("while"),
                            [sym("<"), sym("k"), 128],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("bo"),
                                        sym("i64"),
                                        [
                                            sym("and"),
                                            [
                                                sym("zext"),
                                                sym("i64"),
                                                [
                                                    sym("load"),
                                                    sym("i32"),
                                                    [sym("i64->ptr"), sym("pp")],
                                                    [sym("+"), 16384, [sym("shl"), sym("k"), 2]]
                                                ]
                                            ],
                                            65535
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("or"), [sym(">"), sym("bo"), 126], [sym("!="), [sym("and"), sym("bo"), 1], 0]],
                                    [sym("set!"), sym("ok"), 0]
                                ]
                            ],
                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("=="), sym("ok"), 1],
                                [sym(">"), sym("nmcu"), 0],
                                [sym(">="), sym("pos"), 0],
                                [sym("<="), sym("pos"), sym("send")],
                                [sym(">="), sym("bc"), 0],
                                [sym("<="), sym("bc"), 63]
                            ],
                            [
                                sym("impl"),
                                [sym("wasm32"), [sym("progn")]],
                                [sym("windows"), [sym("progn")]],
                                [
                                    sym("aarch64"),
                                    [
                                        sym("if"),
                                        [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 4], 0],
                                        [
                                            sym("progn"),
                                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("st_off"), 56], sym("send")],
                                            [
                                                sym("let"),
                                                [
                                                    [
                                                        sym("fbm"),
                                                        sym("i64"),
                                                        [
                                                            sym("or"),
                                                            15,
                                                            [
                                                                sym("or"),
                                                                32,
                                                                [
                                                                    sym("or"),
                                                                    [sym("shl"), sym("mode"), 12],
                                                                    [sym("or"), [sym("shl"), sym("pw"), 16], [sym("shl"), sym("nmcu"), 40]]
                                                                ]
                                                            ]
                                                        ]
                                                    ]
                                                ],
                                                [sym("call-void"), "rt_r5_jdec_hw", sym("fbm"), sym("dp"), sym("rp"), sym("pp"), sym("st_off")]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    sym("portable"),
                                    [
                                        sym("let"),
                                        [[sym("fl"), sym("i64"), [sym("call"), "rt_w1f_media_hw_flags"]]],
                                        [
                                            sym("if"),
                                            [sym("!="), [sym("and"), sym("fl"), 4], 0],
                                            [
                                                sym("progn"),
                                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("st_off"), 56], sym("send")],
                                                [
                                                    sym("let"),
                                                    [
                                                        [
                                                            sym("fbm"),
                                                            sym("i64"),
                                                            [
                                                                sym("or"),
                                                                15,
                                                                [
                                                                    sym("or"),
                                                                    32,
                                                                    [
                                                                        sym("or"),
                                                                        [sym("shl"), sym("mode"), 12],
                                                                        [sym("or"), [sym("shl"), sym("pw"), 16], [sym("shl"), sym("nmcu"), 40]]
                                                                    ]
                                                                ]
                                                            ]
                                                        ]
                                                    ],
                                                    [
                                                        sym("call-void"),
                                                        "rt_r5_png_unfilter_hw",
                                                        sym("fbm"),
                                                        sym("dp"),
                                                        sym("rp"),
                                                        sym("pp"),
                                                        sym("st_off")
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [sym("ret"), sym("out")]
                    ]
                ]
            ]
        ]
    ]

# Checked R5 VP8L whole-image zero-copy pixel-stream decoder entrypoint (flt=17):
# dst=pix_u8 (!u8-vec, pixels|cc|80B state at doff), raw=s (str), roff=send, prev=all_vtabs (u8-vec), poff=vtabs_off.
# local
def xa_air_rt_w1r5_vp8l_dec_ext_routine():
    return [
        sym("routine"),
        "rt_w1r5_vp8l_dec_ext",
        [
            [sym("flt_v"), sym("val")],
            [sym("bpp_v"), sym("val")],
            [sym("dst"), sym("val")],
            [sym("doff_v"), sym("val")],
            [sym("raw"), sym("val")],
            [sym("roff_v"), sym("val")],
            [sym("prev"), sym("val")],
            [sym("poff_v"), sym("val")],
            [sym("rb_v"), sym("val")],
            [sym("affine"), sym("i64")]
        ],
        sym("->"),
        [sym("val")],
        [
            sym("let"),
            [
                [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]],
                [sym("rw"), sym("i64"), [sym("val->i64"), sym("raw")]],
                [sym("pw"), sym("i64"), [sym("val->i64"), sym("prev")]]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("and"), sym("dw"), 7], 5],
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], -5], 248], 248]
                ],
                [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("and"), sym("pw"), 7], 5],
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw")], -5], 248], 248]
                ],
                [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("pw")]
            ],
            [sym("if"), [sym("!="), [sym("and"), sym("rw"), 7], 2], [sym("tailcall"), "rt_err_type_val"]],
            [
                sym("if"),
                [
                    sym("!="),
                    [
                        sym("and"),
                        [
                            sym("or"),
                            [sym("val->i64"), sym("bpp_v")],
                            [
                                sym("or"),
                                [sym("val->i64"), sym("doff_v")],
                                [sym("or"), [sym("val->i64"), sym("roff_v")], [sym("val->i64"), sym("poff_v")]]
                            ]
                        ],
                        7
                    ],
                    0
                ],
                [sym("tailcall"), "rt_prim_oob_val"]
            ],
            [
                sym("let*"),
                [
                    [sym("st_off"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("doff_v")], 3]],
                    [sym("send"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("roff_v")], 3]],
                    [sym("vtabs_off"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("poff_v")], 3]],
                    [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3]],
                    [sym("rlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 6]],
                    [sym("plen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw")], 3]],
                    [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("<"), sym("dlen"), 80],
                        [sym("u>"), sym("st_off"), [sym("-"), sym("dlen"), 80]],
                        [sym("<"), sym("send"), 16],
                        [sym("u>"), sym("send"), sym("rlen")],
                        [sym("u>"), sym("send"), 134217728],
                        [sym("<"), sym("plen"), 128],
                        [sym("u>"), sym("vtabs_off"), sym("plen")]
                    ],
                    [sym("tailcall"), "rt_prim_oob_val"]
                ],
                [sym("if"), [sym("=="), sym("sb"), 2], [sym("call-void"), "rt_w1d_sb_charge", 32]],
                [
                    sym("let*"),
                    [
                        [
                            sym("in_p"),
                            sym("i64"),
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("!="), sym("affine"), 0],
                                    [sym("!="), sym("sb"), 2],
                                    [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), sym("dw"), 5]], 1]
                                ],
                                1,
                                0
                            ]
                        ],
                        [
                            sym("out"),
                            sym("val"),
                            [
                                sym("if"),
                                [sym("!="), sym("in_p"), 0],
                                sym("dst"),
                                [sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
                            ]
                        ],
                        [sym("dp"), sym("i64"), [sym("+"), [sym("val->i64"), sym("out")], 11]],
                        [sym("rp"), sym("i64"), [sym("+"), [sym("val->i64"), sym("raw")], 14]],
                        [sym("pp"), sym("i64"), [sym("+"), [sym("val->i64"), sym("prev")], 11]],
                        [sym("p0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dp")], sym("st_off")]],
                        [
                            sym("i0"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("st_off"), 8]]
                        ],
                        [
                            sym("x0"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("st_off"), 16]]
                        ],
                        [
                            sym("y0"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("st_off"), 24]]
                        ],
                        [
                            sym("n0"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("st_off"), 32]]
                        ],
                        [
                            sym("cb0"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("st_off"), 40]]
                        ],
                        [
                            sym("w0"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("st_off"), 48]]
                        ],
                        [
                            sym("sh0"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("st_off"), 56]]
                        ],
                        [
                            sym("str0"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("st_off"), 64]]
                        ],
                        [
                            sym("cnt"),
                            sym("i64"),
                            [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pp")], 120]]
                        ],
                        [
                            sym("moff"),
                            sym("i64"),
                            [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pp")], 124]]
                        ],
                        [sym("cc_sz"), sym("i64"), [sym("if"), [sym(">"), sym("cb0"), 0], [sym("shl"), 1, sym("cb0")], 0]]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("st_off"), 72], 0],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("<"), sym("cnt"), 1],
                            [sym("u>"), sym("cnt"), 512],
                            [sym("u>"), sym("cb0"), 11],
                            [sym("u>"), sym("n0"), 16777216],
                            [sym("<"), sym("w0"), 1],
                            [sym("u>"), sym("w0"), 16384],
                            [
                                sym("and"),
                                [sym("!="), sym("sh0"), 0],
                                [sym("or"), [sym("<"), sym("sh0"), 2], [sym("u>"), sym("sh0"), 9]]
                            ],
                            [sym("u>"), [sym("+"), sym("n0"), sym("cc_sz")], [sym("shr"), sym("st_off"), 2]],
                            [sym("u>"), sym("i0"), sym("n0")],
                            [sym("u>="), sym("x0"), sym("w0")],
                            [sym("<"), sym("y0"), 0],
                            [sym("u>"), sym("y0"), [sym("udiv"), sym("n0"), sym("w0")]],
                            [sym("!="), [sym("+"), [sym("*"), sym("y0"), sym("w0")], sym("x0")], sym("i0")],
                            [sym("<"), sym("p0"), 0],
                            [sym("u>"), sym("p0"), [sym("shl"), [sym("-"), sym("send"), 16], 3]],
                            [sym("!="), sym("moff"), [sym("+"), 128, [sym("shl"), sym("cnt"), 3]]],
                            [sym("u>"), sym("moff"), sym("vtabs_off")],
                            [sym("u>"), [sym("*"), sym("cnt"), 20480], [sym("-"), sym("plen"), sym("vtabs_off")]]
                        ],
                        [sym("ret"), sym("out")]
                    ],
                    [
                        sym("if"),
                        [sym("!="), sym("sh0"), 0],
                        [
                            sym("let*"),
                            [
                                [sym("h0"), sym("i64"), [sym("udiv"), sym("n0"), sym("w0")]],
                                [
                                    sym("ew"),
                                    sym("i64"),
                                    [sym("shr"), [sym("+"), sym("w0"), [sym("-"), [sym("shl"), 1, sym("sh0")], 1]], sym("sh0")]
                                ],
                                [
                                    sym("eh"),
                                    sym("i64"),
                                    [sym("shr"), [sym("+"), sym("h0"), [sym("-"), [sym("shl"), 1, sym("sh0")], 1]], sym("sh0")]
                                ]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [sym("!="), sym("str0"), sym("ew")],
                                    [sym("!="), [sym("*"), sym("h0"), sym("w0")], sym("n0")],
                                    [
                                        sym("u>"),
                                        [sym("shl"), [sym("*"), sym("ew"), sym("eh")], 2],
                                        [sym("-"), sym("vtabs_off"), sym("moff")]
                                    ]
                                ],
                                [sym("ret"), sym("out")]
                            ]
                        ]
                    ],
                    [
                        sym("impl"),
                        [sym("wasm32"), [sym("progn")]],
                        [sym("windows"), [sym("progn")]],
                        [sym("aarch64"), [sym("progn")]],
                        [
                            sym("portable"),
                            [
                                sym("let"),
                                [[sym("fl"), sym("i64"), [sym("call"), "rt_w1f_media_hw_flags"]]],
                                [
                                    sym("if"),
                                    [sym("!="), [sym("and"), sym("fl"), 12], 0],
                                    [
                                        sym("let*"),
                                        [
                                            [sym("sec_off"), sym("i64"), [sym("+"), sym("vtabs_off"), [sym("*"), sym("cnt"), 20480]]],
                                            [sym("sec_len"), sym("i64"), [sym("shr"), [sym("-"), sym("plen"), sym("sec_off")], 2]]
                                        ],
                                        [
                                            sym("store"),
                                            sym("i64"),
                                            [sym("i64->ptr"), sym("dp")],
                                            [sym("+"), sym("st_off"), 72],
                                            [sym("or"), sym("vtabs_off"), [sym("shl"), sym("sec_len"), 32]]
                                        ],
                                        [
                                            sym("let"),
                                            [[sym("fbm"), sym("i64"), [sym("or"), 15, [sym("or"), 48, [sym("shl"), sym("send"), 8]]]]],
                                            [
                                                sym("call-void"),
                                                "rt_r5_png_unfilter_hw",
                                                sym("fbm"),
                                                sym("dp"),
                                                sym("rp"),
                                                sym("pp"),
                                                sym("st_off")
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [sym("ret"), sym("out")]
                ]
            ]
        ]
    ]

# Checked in-place VP8L inverse transform on !u8-vec (flt=18, bpp=op 0..14): reuses rt_r5_vp8l_xform_hw directly.
# dst=!u8-vec (4B/px), doff=px_off, prev=u8-vec or i32-vec (4B/px), poff=px_off, rb=px_count.
# local
def xa_air_rt_w1r5_vp8l_xform_u8_routine():
    return [
        sym("routine"),
        "rt_w1r5_vp8l_xform_u8_ext",
        [
            [sym("flt_v"), sym("val")],
            [sym("bpp_v"), sym("val")],
            [sym("dst"), sym("val")],
            [sym("doff_v"), sym("val")],
            [sym("raw"), sym("val")],
            [sym("roff_v"), sym("val")],
            [sym("prev"), sym("val")],
            [sym("poff_v"), sym("val")],
            [sym("rb_v"), sym("val")],
            [sym("affine"), sym("i64")]
        ],
        sym("->"),
        [sym("val")],
        [
            sym("let"),
            [
                [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]],
                [sym("rw"), sym("i64"), [sym("val->i64"), sym("raw")]]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("and"), sym("dw"), 7], 5],
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], -5], 248], 248]
                ],
                [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
            ],
            [
                sym("let"),
                [[sym("rtg"), sym("i64"), [sym("and"), sym("rw"), 7]]],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), sym("rtg"), 5],
                        [
                            sym("and"),
                            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], -5], 248], 184],
                            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], -5], 248], 248]
                        ]
                    ],
                    [sym("tailcall"), "rt_err_type_val"]
                ],
                [
                    sym("if"),
                    [
                        sym("!="),
                        [
                            sym("and"),
                            [
                                sym("or"),
                                [sym("val->i64"), sym("bpp_v")],
                                [
                                    sym("or"),
                                    [sym("val->i64"), sym("doff_v")],
                                    [sym("or"), [sym("val->i64"), sym("roff_v")], [sym("val->i64"), sym("rb_v")]]
                                ]
                            ],
                            7
                        ],
                        0
                    ],
                    [sym("tailcall"), "rt_prim_oob_val"]
                ],
                [
                    sym("let*"),
                    [
                        [sym("op"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("bpp_v")], 3]],
                        [sym("doff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("doff_v")], 3]],
                        [sym("poff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("roff_v")], 3]],
                        [sym("px"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("rb_v")], 3]],
                        [
                            sym("dlen"),
                            sym("i64"),
                            [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3], 2]
                        ],
                        [
                            sym("plen"),
                            sym("i64"),
                            [
                                sym("if"),
                                [sym("=="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], -5], 248], 248],
                                [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 3], 2],
                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 3]
                            ]
                        ],
                        [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("u>"), sym("op"), 14],
                            [sym("u>"), sym("doff"), sym("dlen")],
                            [sym("u>"), sym("px"), [sym("-"), sym("dlen"), sym("doff")]],
                            [sym("u>"), sym("poff"), sym("plen")]
                        ],
                        [sym("tailcall"), "rt_prim_oob_val"]
                    ],
                    [sym("if"), [sym("=="), sym("px"), 0], [sym("ret"), sym("dst")]],
                    [
                        sym("let"),
                        [
                            [
                                sym("rd_l"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [
                                        sym("or"),
                                        [sym("=="), sym("op"), 1],
                                        [sym("=="), sym("op"), 5],
                                        [sym("=="), sym("op"), 6],
                                        [sym("=="), sym("op"), 7],
                                        [sym("=="), sym("op"), 10],
                                        [sym("=="), sym("op"), 11],
                                        [sym("=="), sym("op"), 12],
                                        [sym("=="), sym("op"), 13]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            [sym("pspan"), sym("i64"), 0]
                        ],
                        [
                            sym("if"),
                            [sym("and"), [sym("!="), sym("rd_l"), 0], [sym("<"), sym("doff"), 1]],
                            [sym("tailcall"), "rt_prim_oob_val"]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("op"), 14],
                            [
                                sym("progn"),
                                [sym("if"), [sym("u>="), sym("poff"), sym("plen")], [sym("tailcall"), "rt_prim_oob_val"]],
                                [sym("set!"), sym("pspan"), 1]
                            ],
                            [
                                sym("if"),
                                [sym("or"), [sym("=="), sym("op"), 4], [sym("=="), sym("op"), 6]],
                                [
                                    sym("progn"),
                                    [
                                        sym("if"),
                                        [sym("u>"), sym("px"), [sym("-"), sym("plen"), sym("poff")]],
                                        [sym("tailcall"), "rt_prim_oob_val"]
                                    ],
                                    [sym("set!"), sym("pspan"), sym("px")]
                                ],
                                [
                                    sym("if"),
                                    [
                                        sym("or"),
                                        [sym("=="), sym("op"), 2],
                                        [sym("=="), sym("op"), 7],
                                        [sym("=="), sym("op"), 8],
                                        [sym("=="), sym("op"), 11],
                                        [sym("=="), sym("op"), 12],
                                        [sym("=="), sym("op"), 13]
                                    ],
                                    [
                                        sym("progn"),
                                        [
                                            sym("if"),
                                            [
                                                sym("or"),
                                                [sym("u>="), sym("poff"), sym("plen")],
                                                [sym("u>"), sym("px"), [sym("-"), [sym("-"), sym("plen"), sym("poff")], 1]]
                                            ],
                                            [sym("tailcall"), "rt_prim_oob_val"]
                                        ],
                                        [sym("set!"), sym("pspan"), [sym("+"), sym("px"), 1]]
                                    ],
                                    [
                                        sym("if"),
                                        [
                                            sym("or"),
                                            [sym("=="), sym("op"), 3],
                                            [sym("=="), sym("op"), 5],
                                            [sym("=="), sym("op"), 9],
                                            [sym("=="), sym("op"), 10]
                                        ],
                                        [
                                            sym("progn"),
                                            [
                                                sym("if"),
                                                [
                                                    sym("or"),
                                                    [sym("<"), sym("plen"), 2],
                                                    [sym("u>"), sym("poff"), [sym("-"), sym("plen"), 2]],
                                                    [sym("u>"), sym("px"), [sym("-"), [sym("-"), sym("plen"), 2], sym("poff")]]
                                                ],
                                                [sym("tailcall"), "rt_prim_oob_val"]
                                            ],
                                            [sym("set!"), sym("pspan"), [sym("+"), sym("px"), 2]]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("sb"), 2],
                            [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1, [sym("shr"), sym("px"), 4]]]
                        ],
                        [
                            sym("let*"),
                            [
                                [
                                    sym("p_ov"),
                                    sym("i64"),
                                    [
                                        sym("if"),
                                        [
                                            sym("and"),
                                            [sym(">"), sym("pspan"), 0],
                                            [sym("=="), sym("dw"), sym("rw")],
                                            [
                                                sym("or"),
                                                [
                                                    sym("and"),
                                                    [sym("u<"), sym("poff"), sym("doff")],
                                                    [sym("u<"), [sym("-"), sym("doff"), sym("poff")], sym("pspan")]
                                                ],
                                                [
                                                    sym("and"),
                                                    [sym("u<="), sym("doff"), sym("poff")],
                                                    [sym("u<"), [sym("-"), sym("poff"), sym("doff")], sym("px")]
                                                ]
                                            ]
                                        ],
                                        1,
                                        0
                                    ]
                                ],
                                [
                                    sym("in_p"),
                                    sym("i64"),
                                    [
                                        sym("if"),
                                        [
                                            sym("and"),
                                            [sym("!="), sym("affine"), 0],
                                            [sym("!="), sym("sb"), 2],
                                            [sym("=="), sym("p_ov"), 0],
                                            [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), sym("dw"), 5]], 1]
                                        ],
                                        1,
                                        0
                                    ]
                                ],
                                [
                                    sym("out"),
                                    sym("val"),
                                    [
                                        sym("if"),
                                        [sym("!="), sym("in_p"), 0],
                                        sym("dst"),
                                        [
                                            sym("call"),
                                            "rt_w1f_clone_u8v",
                                            sym("dst"),
                                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3],
                                            sym("sb")
                                        ]
                                    ]
                                ],
                                [
                                    sym("dp"),
                                    sym("i64"),
                                    [sym("+"), [sym("+"), [sym("val->i64"), sym("out")], 11], [sym("shl"), sym("doff"), 2]]
                                ],
                                [
                                    sym("pp"),
                                    sym("i64"),
                                    [sym("+"), [sym("+"), [sym("val->i64"), sym("raw")], 11], [sym("shl"), sym("poff"), 2]]
                                ],
                                [sym("done"), sym("i64"), 0]
                            ],
                            [
                                sym("impl"),
                                [sym("wasm32"), [sym("progn")]],
                                [sym("windows"), [sym("progn")]],
                                [
                                    sym("aarch64"),
                                    [
                                        sym("if"),
                                        [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 4], 0],
                                        [
                                            sym("let"),
                                            [
                                                [
                                                    sym("hd"),
                                                    sym("i64"),
                                                    [sym("call"), "rt_r5_vp8l_xform_hw", [sym("or"), sym("op"), 256], sym("dp"), sym("pp"), sym("px")]
                                                ]
                                            ],
                                            [sym("if"), [sym(">"), sym("hd"), 0], [sym("set!"), sym("done"), sym("hd")]]
                                        ]
                                    ]
                                ],
                                [
                                    sym("portable"),
                                    [
                                        sym("let"),
                                        [[sym("fl"), sym("i64"), [sym("call"), "rt_w1f_media_hw_flags"]]],
                                        [
                                            sym("if"),
                                            [sym("!="), [sym("and"), sym("fl"), 12], 0],
                                            [
                                                sym("let*"),
                                                [
                                                    [sym("hm"), sym("i64"), [sym("if"), [sym("!="), [sym("and"), sym("fl"), 4], 0], 2, 1]],
                                                    [
                                                        sym("hd"),
                                                        sym("i64"),
                                                        [
                                                            sym("call"),
                                                            "rt_r5_vp8l_xform_hw",
                                                            [sym("or"), sym("op"), [sym("shl"), sym("hm"), 8]],
                                                            sym("dp"),
                                                            sym("pp"),
                                                            sym("px")
                                                        ]
                                                    ]
                                                ],
                                                [sym("if"), [sym(">"), sym("hd"), 0], [sym("set!"), sym("done"), sym("hd")]]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("<"), sym("done"), sym("px")],
                                [
                                    sym("call-void"),
                                    "rt_w1r5_vp8l_xform_sw",
                                    sym("op"),
                                    [sym("+"), sym("dp"), [sym("shl"), sym("done"), 2]],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("op"), 14],
                                        sym("pp"),
                                        [sym("+"), sym("pp"), [sym("shl"), sym("done"), 2]]
                                    ],
                                    [sym("-"), sym("px"), sym("done")]
                                ]
                            ],
                            [sym("ret"), sym("out")]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Progressive 4:2:0 interleaved DC First/Refine helper (flt 19 mode 3).
# local
def xa_air_rt_w1r5_jpeg_prog_dc_routine():
    return [
        sym("routine"),
        "rt_w1r5_jpeg_prog_dc",
        [
            [sym("dst"), sym("val")],
            [sym("doff"), sym("i64")],
            [sym("raw"), sym("val")],
            [sym("roff"), sym("i64")],
            [sym("prev"), sym("val")],
            [sym("poff"), sym("i64")],
            [sym("affine"), sym("i64")]
        ],
        sym("->"),
        [sym("val")],
        [
            sym("let"),
            [
                [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]],
                [sym("rw"), sym("i64"), [sym("val->i64"), sym("raw")]],
                [sym("pw"), sym("i64"), [sym("val->i64"), sym("prev")]]
            ],
            [sym("if"), [sym("!="), [sym("and"), sym("rw"), 7], 2], [sym("tailcall"), "rt_err_type_val"]],
            [
                sym("let"),
                [
                    [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3]],
                    [sym("rlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 6]],
                    [sym("plen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw")], 3]],
                    [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("<"), sym("dlen"), 64],
                        [sym("u>"), sym("doff"), [sym("-"), sym("dlen"), 64]],
                        [sym("<"), sym("roff"), 0],
                        [sym("u>"), sym("roff"), sym("rlen")],
                        [sym("u>"), sym("roff"), 134217728],
                        [sym("!="), sym("poff"), 0],
                        [sym("<"), sym("plen"), 9216]
                    ],
                    [sym("tailcall"), "rt_prim_oob_val"]
                ],
                [sym("if"), [sym("=="), sym("sb"), 2], [sym("call-void"), "rt_w1d_sb_charge", 64]],
                [
                    sym("let*"),
                    [
                        [
                            sym("in_p"),
                            sym("i64"),
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("!="), sym("affine"), 0],
                                    [sym("!="), sym("sb"), 2],
                                    [sym("!="), sym("dw"), sym("pw")],
                                    [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), sym("dw"), 5]], 1]
                                ],
                                1,
                                0
                            ]
                        ],
                        [
                            sym("out"),
                            sym("val"),
                            [
                                sym("if"),
                                [sym("!="), sym("in_p"), 0],
                                sym("dst"),
                                [sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
                            ]
                        ],
                        [sym("dp"), sym("i64"), [sym("+"), [sym("val->i64"), sym("out")], 11]],
                        [sym("rp"), sym("i64"), [sym("+"), [sym("val->i64"), sym("raw")], 14]],
                        [sym("pp"), sym("i64"), [sym("+"), [sym("val->i64"), sym("prev")], 11]],
                        [sym("pos0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dp")], sym("doff")]],
                        [
                            sym("al0"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("doff"), 16]]
                        ],
                        [
                            sym("gm"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("doff"), 24]]
                        ],
                        [sym("mc"), sym("i64"), [sym("and"), sym("gm"), 65535]],
                        [sym("mr"), sym("i64"), [sym("and"), [sym("shr"), sym("gm"), 16], 65535]],
                        [sym("bw0"), sym("i64"), [sym("and"), [sym("shr"), sym("gm"), 32], 65535]],
                        [sym("bw1"), sym("i64"), [sym("and"), [sym("shr"), sym("gm"), 48], 65535]],
                        [
                            sym("off1"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("doff"), 32]]
                        ],
                        [
                            sym("off2"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("doff"), 40]]
                        ],
                        [sym("ny_b"), sym("i64"), [sym("shl"), [sym("*"), [sym("*"), sym("mr"), 2], sym("bw0")], 1]],
                        [sym("nc_b"), sym("i64"), [sym("shl"), [sym("*"), sym("mr"), sym("bw1")], 1]]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("doff"), 56], 0],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym(">="), sym("pos0"), 0],
                            [sym("<="), sym("pos0"), sym("roff")],
                            [sym(">="), sym("al0"), 0],
                            [sym("<="), sym("al0"), 13],
                            [sym(">="), sym("mc"), 1],
                            [sym(">="), sym("mr"), 1],
                            [sym(">="), sym("bw0"), [sym("shl"), sym("mc"), 1]],
                            [sym(">="), sym("bw1"), sym("mc")],
                            [sym("u<="), sym("ny_b"), sym("off1")],
                            [sym("u<="), sym("off1"), sym("off2")],
                            [sym("u<="), sym("nc_b"), [sym("-"), sym("off2"), sym("off1")]],
                            [sym("u<="), sym("off2"), sym("doff")],
                            [sym("u<="), sym("nc_b"), [sym("-"), sym("doff"), sym("off2")]]
                        ],
                        [
                            sym("impl"),
                            [sym("wasm32"), [sym("progn")]],
                            [sym("windows"), [sym("progn")]],
                            [sym("aarch64"), [sym("progn")]],
                            [
                                sym("portable"),
                                [
                                    sym("let"),
                                    [[sym("fl"), sym("i64"), [sym("call"), "rt_w1f_media_hw_flags"]]],
                                    [
                                        sym("if"),
                                        [sym("!="), [sym("and"), sym("fl"), 12], 0],
                                        [
                                            sym("progn"),
                                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("doff"), 56], sym("roff")],
                                            [
                                                sym("let"),
                                                [[sym("fbm"), sym("i64"), [sym("or"), 15, [sym("shl"), 9, 4]]]],
                                                [
                                                    sym("call-void"),
                                                    "rt_r5_png_unfilter_hw",
                                                    sym("fbm"),
                                                    sym("dp"),
                                                    sym("rp"),
                                                    sym("pp"),
                                                    sym("doff")
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [sym("ret"), sym("out")]
                ]
            ]
        ]
    ]

# Progressive DC scatter helper (flt 19 mode 4): scatters s16[rb] from raw[roff..] into dst[0,128,...].
# local
def xa_air_rt_w1r5_jpeg_prog_dc_sc_routine():
    return [
        sym("routine"),
        "rt_w1r5_jpeg_prog_dc_sc",
        [
            [sym("dst"), sym("val")],
            [sym("doff"), sym("i64")],
            [sym("raw"), sym("val")],
            [sym("roff"), sym("i64")],
            [sym("poff"), sym("i64")],
            [sym("rb"), sym("i64")],
            [sym("affine"), sym("i64")]
        ],
        sym("->"),
        [sym("val")],
        [
            sym("let"),
            [
                [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]],
                [sym("rw"), sym("i64"), [sym("val->i64"), sym("raw")]]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("and"), sym("rw"), 7], 5],
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], -5], 248], 248]
                ],
                [sym("tailcall"), "rt_err_type_val"]
            ],
            [
                sym("let"),
                [
                    [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3]],
                    [sym("rlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 3]],
                    [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), sym("doff"), 0],
                        [sym("<"), sym("rb"), 0],
                        [sym("u>"), sym("rb"), 1048576],
                        [sym("u>"), sym("roff"), sym("rlen")],
                        [sym("u>"), [sym("shl"), sym("rb"), 1], [sym("-"), sym("rlen"), sym("roff")]],
                        [sym("u>"), [sym("shl"), sym("rb"), 7], sym("dlen")]
                    ],
                    [sym("tailcall"), "rt_prim_oob_val"]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("sb"), 2],
                    [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1, [sym("shr"), sym("rb"), 6]]]
                ],
                [
                    sym("let*"),
                    [
                        [
                            sym("in_p"),
                            sym("i64"),
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("!="), sym("affine"), 0],
                                    [sym("!="), sym("sb"), 2],
                                    [sym("!="), sym("dw"), sym("rw")],
                                    [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), sym("dw"), 5]], 1]
                                ],
                                1,
                                0
                            ]
                        ],
                        [
                            sym("out"),
                            sym("val"),
                            [
                                sym("if"),
                                [sym("!="), sym("in_p"), 0],
                                sym("dst"),
                                [sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
                            ]
                        ],
                        [sym("dp"), sym("i64"), [sym("+"), [sym("val->i64"), sym("out")], 11]],
                        [sym("rp"), sym("i64"), [sym("+"), [sym("+"), [sym("val->i64"), sym("raw")], 11], sym("roff")]],
                        [sym("k"), sym("i64"), 0]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("poff"), 0],
                        [
                            sym("while"),
                            [sym("<"), sym("k"), sym("rb")],
                            [
                                sym("store"),
                                sym("i16"),
                                [sym("i64->ptr"), sym("dp")],
                                [sym("shl"), sym("k"), 7],
                                [sym("load"), sym("i16"), [sym("i64->ptr"), sym("rp")], [sym("shl"), sym("k"), 1]]
                            ],
                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("k"), sym("rb")],
                            [
                                sym("let*"),
                                [
                                    [sym("o"), sym("i64"), [sym("shl"), sym("k"), 7]],
                                    [
                                        sym("cur"),
                                        sym("i64"),
                                        [sym("zext"), sym("i64"), [sym("load"), sym("i16"), [sym("i64->ptr"), sym("dp")], sym("o")]]
                                    ],
                                    [
                                        sym("add"),
                                        sym("i64"),
                                        [
                                            sym("zext"),
                                            sym("i64"),
                                            [sym("load"), sym("i16"), [sym("i64->ptr"), sym("rp")], [sym("shl"), sym("k"), 1]]
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), sym("add"), 0],
                                    [
                                        sym("store"),
                                        sym("i16"),
                                        [sym("i64->ptr"), sym("dp")],
                                        sym("o"),
                                        [sym("trunc"), sym("i16"), [sym("or"), sym("cur"), sym("add")]]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                        ]
                    ],
                    [sym("ret"), sym("out")]
                ]
            ]
        ]
    ]

# Progressive s16 dequant range checker helper (flt 19 mode 5): verifies -1024 <= c*q <= 1023 on all non-DC-only blocks in AVX2!
# local
def xa_air_rt_w1r5_jpeg_prog_safe_routine():
    return [
        sym("routine"),
        "rt_w1r5_jpeg_prog_safe",
        [
            [sym("dst"), sym("val")],
            [sym("raw"), sym("val")],
            [sym("prev"), sym("val")],
            [sym("nblks"), sym("i64")],
            [sym("affine"), sym("i64")]
        ],
        sym("->"),
        [sym("val")],
        [
            sym("let"),
            [
                [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]],
                [sym("rw"), sym("i64"), [sym("val->i64"), sym("raw")]],
                [sym("pw"), sym("i64"), [sym("val->i64"), sym("prev")]]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("and"), sym("rw"), 7], 5],
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], -5], 248], 248]
                ],
                [sym("tailcall"), "rt_err_type_val"]
            ],
            [
                sym("let"),
                [
                    [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3]],
                    [sym("rlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 3]],
                    [sym("plen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw")], 3]],
                    [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("<"), sym("dlen"), 8],
                        [sym("<"), sym("plen"), 128],
                        [sym("<"), sym("nblks"), 0],
                        [sym("u>"), sym("nblks"), 1048576],
                        [sym("u>"), [sym("shl"), sym("nblks"), 7], sym("rlen")]
                    ],
                    [sym("tailcall"), "rt_prim_oob_val"]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("sb"), 2],
                    [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1, [sym("shr"), sym("nblks"), 5]]]
                ],
                [
                    sym("let*"),
                    [
                        [
                            sym("in_p"),
                            sym("i64"),
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("!="), sym("affine"), 0],
                                    [sym("!="), sym("sb"), 2],
                                    [sym("!="), sym("dw"), sym("rw")],
                                    [sym("!="), sym("dw"), sym("pw")],
                                    [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), sym("dw"), 5]], 1]
                                ],
                                1,
                                0
                            ]
                        ],
                        [
                            sym("out"),
                            sym("val"),
                            [
                                sym("if"),
                                [sym("!="), sym("in_p"), 0],
                                sym("dst"),
                                [sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
                            ]
                        ],
                        [sym("dp"), sym("i64"), [sym("+"), [sym("val->i64"), sym("out")], 11]],
                        [sym("rp"), sym("i64"), [sym("+"), [sym("val->i64"), sym("raw")], 11]],
                        [sym("pp"), sym("i64"), [sym("+"), [sym("val->i64"), sym("prev")], 11]]
                    ],
                    [sym("store"), sym("i8"), [sym("i64->ptr"), sym("dp")], 0, [sym("trunc"), sym("i8"), 0]],
                    [
                        sym("impl"),
                        [sym("wasm32"), [sym("progn")]],
                        [sym("windows"), [sym("progn")]],
                        [sym("aarch64"), [sym("progn")]],
                        [
                            sym("portable"),
                            [
                                sym("let"),
                                [[sym("fl"), sym("i64"), [sym("call"), "rt_w1f_media_hw_flags"]]],
                                [
                                    sym("if"),
                                    [sym("!="), [sym("and"), sym("fl"), 4], 0],
                                    [
                                        sym("call-void"),
                                        "rt_r5_png_unfilter_hw",
                                        [sym("or"), 15, [sym("shl"), 10, 4]],
                                        sym("dp"),
                                        sym("rp"),
                                        sym("pp"),
                                        sym("nblks")
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [sym("ret"), sym("out")]
                ]
            ]
        ]
    ]

# Checked R5 Progressive JPEG AC First (mode 0), AC Refine (mode 1), Strip IDCT (mode 2), DC (mode 3/4), SafeChk (mode 5) (flt 19).
# local
def xa_air_rt_w1r5_jpeg_prog_ext_routine():
    return [
        sym("routine"),
        "rt_w1r5_jpeg_prog_ext",
        [
            [sym("flt_v"), sym("val")],
            [sym("bpp_v"), sym("val")],
            [sym("dst"), sym("val")],
            [sym("doff_v"), sym("val")],
            [sym("raw"), sym("val")],
            [sym("roff_v"), sym("val")],
            [sym("prev"), sym("val")],
            [sym("poff_v"), sym("val")],
            [sym("rb_v"), sym("val")],
            [sym("affine"), sym("i64")]
        ],
        sym("->"),
        [sym("val")],
        [
            sym("let"),
            [
                [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]],
                [sym("rw"), sym("i64"), [sym("val->i64"), sym("raw")]],
                [sym("pw"), sym("i64"), [sym("val->i64"), sym("prev")]]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("and"), sym("dw"), 7], 5],
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], -5], 248], 248]
                ],
                [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("and"), sym("pw"), 7], 5],
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw")], -5], 248], 248]
                ],
                [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("pw")]
            ],
            [
                sym("if"),
                [
                    sym("!="),
                    [
                        sym("and"),
                        [
                            sym("or"),
                            [sym("val->i64"), sym("bpp_v")],
                            [
                                sym("or"),
                                [sym("val->i64"), sym("doff_v")],
                                [
                                    sym("or"),
                                    [sym("val->i64"), sym("roff_v")],
                                    [sym("or"), [sym("val->i64"), sym("poff_v")], [sym("val->i64"), sym("rb_v")]]
                                ]
                            ]
                        ],
                        7
                    ],
                    0
                ],
                [sym("tailcall"), "rt_prim_oob_val"]
            ],
            [
                sym("let*"),
                [
                    [sym("mode"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("bpp_v")], 3]],
                    [sym("doff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("doff_v")], 3]],
                    [sym("roff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("roff_v")], 3]],
                    [sym("poff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("poff_v")], 3]],
                    [sym("rb"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("rb_v")], 3]],
                    [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3]],
                    [sym("plen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw")], 3]],
                    [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]
                ],
                [sym("if"), [sym("u>"), sym("mode"), 5], [sym("tailcall"), "rt_prim_oob_val"]],
                [
                    sym("if"),
                    [sym("=="), sym("mode"), 5],
                    [
                        sym("tailcall"),
                        "rt_w1r5_jpeg_prog_safe",
                        sym("dst"),
                        sym("raw"),
                        sym("prev"),
                        sym("rb"),
                        sym("affine")
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("mode"), 3],
                    [
                        sym("tailcall"),
                        "rt_w1r5_jpeg_prog_dc",
                        sym("dst"),
                        sym("doff"),
                        sym("raw"),
                        sym("roff"),
                        sym("prev"),
                        sym("poff"),
                        sym("affine")
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("mode"), 4],
                    [
                        sym("tailcall"),
                        "rt_w1r5_jpeg_prog_dc_sc",
                        sym("dst"),
                        sym("doff"),
                        sym("raw"),
                        sym("roff"),
                        sym("poff"),
                        sym("rb"),
                        sym("affine")
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("mode"), 2],
                    [
                        sym("let"),
                        [[sym("rtg"), sym("i64"), [sym("and"), sym("rw"), 7]]],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("!="), sym("rtg"), 5],
                                [
                                    sym("and"),
                                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], -5], 248], 248],
                                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], -5], 248], 184]
                                ]
                            ],
                            [sym("tailcall"), "rt_err_type_val"]
                        ],
                        [
                            sym("let*"),
                            [
                                [
                                    sym("rbytes"),
                                    sym("i64"),
                                    [
                                        sym("if"),
                                        [sym("=="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], -5], 248], 248],
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 3],
                                        [sym("shl"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 3], 2]
                                    ]
                                ],
                                [sym("bw"), sym("i64"), sym("doff")],
                                [sym("by0"), sym("i64"), sym("roff")],
                                [sym("nrows"), sym("i64"), sym("rb")],
                                [sym("dst_off"), sym("i64"), sym("poff")]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [sym("<"), sym("bw"), 1],
                                    [sym("u>"), sym("bw"), 4096],
                                    [sym("<"), sym("nrows"), 1],
                                    [sym("u>"), sym("nrows"), 4096],
                                    [sym("<"), sym("by0"), 0],
                                    [sym("u>"), sym("by0"), 65536],
                                    [sym("<"), sym("plen"), 192],
                                    [sym("<"), sym("dst_off"), 0],
                                    [sym("u>"), sym("dst_off"), sym("dlen")],
                                    [
                                        sym("u>"),
                                        [sym("*"), [sym("*"), sym("bw"), sym("nrows")], 64],
                                        [sym("-"), sym("dlen"), sym("dst_off")]
                                    ],
                                    [
                                        sym("u>"),
                                        [sym("*"), [sym("*"), [sym("+"), sym("by0"), sym("nrows")], sym("bw")], 128],
                                        sym("rbytes")
                                    ]
                                ],
                                [sym("tailcall"), "rt_prim_oob_val"]
                            ],
                            [
                                sym("let"),
                                [[sym("k"), sym("i64"), 0], [sym("ok"), sym("i64"), 1]],
                                [
                                    sym("while"),
                                    [sym("<"), sym("k"), 64],
                                    [
                                        sym("if"),
                                        [
                                            sym("u>"),
                                            [
                                                sym("zext"),
                                                sym("i64"),
                                                [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("pw"), 11]], [sym("+"), 128, sym("k")]]
                                            ],
                                            63
                                        ],
                                        [sym("set!"), sym("ok"), 0]
                                    ],
                                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                                ],
                                [sym("if"), [sym("=="), sym("ok"), 0], [sym("tailcall"), "rt_prim_oob_val"]]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("sb"), 2],
                                [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1, [sym("*"), sym("bw"), sym("nrows")]]]
                            ],
                            [
                                sym("let*"),
                                [
                                    [
                                        sym("in_p"),
                                        sym("i64"),
                                        [
                                            sym("if"),
                                            [
                                                sym("and"),
                                                [sym("!="), sym("affine"), 0],
                                                [sym("!="), sym("sb"), 2],
                                                [sym("!="), sym("dw"), sym("rw")],
                                                [sym("!="), sym("dw"), sym("pw")],
                                                [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), sym("dw"), 5]], 1]
                                            ],
                                            1,
                                            0
                                        ]
                                    ],
                                    [
                                        sym("out"),
                                        sym("val"),
                                        [
                                            sym("if"),
                                            [sym("!="), sym("in_p"), 0],
                                            sym("dst"),
                                            [sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
                                        ]
                                    ],
                                    [sym("dp"), sym("i64"), [sym("+"), [sym("+"), [sym("val->i64"), sym("out")], 11], sym("dst_off")]],
                                    [
                                        sym("rp"),
                                        sym("i64"),
                                        [
                                            sym("+"),
                                            [sym("+"), [sym("val->i64"), sym("raw")], 11],
                                            [sym("shl"), [sym("*"), sym("by0"), sym("bw")], 7]
                                        ]
                                    ],
                                    [sym("pp"), sym("i64"), [sym("+"), [sym("val->i64"), sym("prev")], 11]]
                                ],
                                [
                                    sym("impl"),
                                    [sym("wasm32"), [sym("progn")]],
                                    [sym("windows"), [sym("progn")]],
                                    [sym("aarch64"), [sym("progn")]],
                                    [
                                        sym("portable"),
                                        [
                                            sym("let"),
                                            [[sym("fl"), sym("i64"), [sym("call"), "rt_w1f_media_hw_flags"]]],
                                            [
                                                sym("if"),
                                                [sym("!="), [sym("and"), sym("fl"), 4], 0],
                                                [
                                                    sym("let"),
                                                    [[sym("fbm"), sym("i64"), [sym("or"), 15, [sym("or"), 128, [sym("shl"), sym("bw"), 8]]]]],
                                                    [
                                                        sym("call-void"),
                                                        "rt_r5_png_unfilter_hw",
                                                        sym("fbm"),
                                                        sym("dp"),
                                                        sym("rp"),
                                                        sym("pp"),
                                                        sym("nrows")
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                [sym("ret"), sym("out")]
                            ]
                        ]
                    ],
                    [
                        sym("progn"),
                        [sym("if"), [sym("!="), [sym("and"), sym("rw"), 7], 2], [sym("tailcall"), "rt_err_type_val"]],
                        [
                            sym("let"),
                            [
                                [sym("rlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 6]],
                                [sym("st_off"), sym("i64"), sym("doff")],
                                [sym("send"), sym("i64"), sym("roff")]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [sym("<"), sym("dlen"), 64],
                                    [sym("u>"), sym("st_off"), [sym("-"), sym("dlen"), 64]],
                                    [sym("<"), sym("send"), 0],
                                    [sym("u>"), sym("send"), sym("rlen")],
                                    [sym("u>"), sym("send"), 134217728],
                                    [sym("!="), sym("poff"), 0],
                                    [sym("<"), sym("plen"), 4608]
                                ],
                                [sym("tailcall"), "rt_prim_oob_val"]
                            ],
                            [sym("if"), [sym("=="), sym("sb"), 2], [sym("call-void"), "rt_w1d_sb_charge", 32]],
                            [
                                sym("let*"),
                                [
                                    [
                                        sym("in_p"),
                                        sym("i64"),
                                        [
                                            sym("if"),
                                            [
                                                sym("and"),
                                                [sym("!="), sym("affine"), 0],
                                                [sym("!="), sym("sb"), 2],
                                                [sym("!="), sym("dw"), sym("pw")],
                                                [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), sym("dw"), 5]], 1]
                                            ],
                                            1,
                                            0
                                        ]
                                    ],
                                    [
                                        sym("out"),
                                        sym("val"),
                                        [
                                            sym("if"),
                                            [sym("!="), sym("in_p"), 0],
                                            sym("dst"),
                                            [sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
                                        ]
                                    ],
                                    [sym("dp"), sym("i64"), [sym("+"), [sym("val->i64"), sym("out")], 11]],
                                    [sym("rp"), sym("i64"), [sym("+"), [sym("val->i64"), sym("raw")], 14]],
                                    [sym("pp"), sym("i64"), [sym("+"), [sym("val->i64"), sym("prev")], 11]],
                                    [sym("pos0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dp")], sym("st_off")]],
                                    [
                                        sym("bc0"),
                                        sym("i64"),
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("st_off"), 16]]
                                    ],
                                    [
                                        sym("blk0"),
                                        sym("i64"),
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("st_off"), 24]]
                                    ],
                                    [
                                        sym("nblks"),
                                        sym("i64"),
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("st_off"), 32]]
                                    ],
                                    [
                                        sym("eb0"),
                                        sym("i64"),
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("st_off"), 40]]
                                    ],
                                    [
                                        sym("prm"),
                                        sym("i64"),
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("st_off"), 48]]
                                    ],
                                    [sym("ss"), sym("i64"), [sym("and"), sym("prm"), 63]],
                                    [sym("se"), sym("i64"), [sym("and"), [sym("shr"), sym("prm"), 8], 63]],
                                    [sym("al"), sym("i64"), [sym("and"), [sym("shr"), sym("prm"), 16], 15]],
                                    [sym("bw"), sym("i64"), [sym("and"), [sym("shr"), sym("prm"), 24], 65535]],
                                    [sym("cbw"), sym("i64"), [sym("and"), [sym("shr"), sym("prm"), 40], 65535]]
                                ],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("st_off"), 56], 0],
                                [
                                    sym("if"),
                                    [
                                        sym("or"),
                                        [sym("<"), sym("pos0"), 0],
                                        [sym("u>"), sym("pos0"), sym("send")],
                                        [sym("u>"), sym("bc0"), 63],
                                        [sym("<"), sym("nblks"), 1],
                                        [sym("u>"), sym("nblks"), 16777216],
                                        [sym("<"), sym("blk0"), 0],
                                        [sym("u>"), sym("blk0"), sym("nblks")],
                                        [sym("<"), sym("eb0"), 0],
                                        [sym("<"), sym("ss"), 1],
                                        [sym(">"), sym("ss"), sym("se")],
                                        [sym(">"), sym("se"), 63],
                                        [sym(">"), sym("al"), 13],
                                        [sym("<"), sym("bw"), 1],
                                        [sym("<"), sym("cbw"), 1],
                                        [sym(">"), sym("cbw"), sym("bw")]
                                    ],
                                    [sym("ret"), sym("out")]
                                ],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("cbh"),
                                            sym("i64"),
                                            [sym("udiv"), [sym("+"), sym("nblks"), [sym("-"), sym("cbw"), 1]], sym("cbw")]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("u>"), [sym("*"), sym("cbh"), sym("bw")], [sym("shr"), sym("st_off"), 7]],
                                        [sym("ret"), sym("out")]
                                    ]
                                ],
                                [
                                    sym("impl"),
                                    [sym("wasm32"), [sym("progn")]],
                                    [sym("windows"), [sym("progn")]],
                                    [sym("aarch64"), [sym("progn")]],
                                    [
                                        sym("portable"),
                                        [
                                            sym("let"),
                                            [[sym("fl"), sym("i64"), [sym("call"), "rt_w1f_media_hw_flags"]]],
                                            [
                                                sym("if"),
                                                [sym("!="), [sym("and"), sym("fl"), 12], 0],
                                                [
                                                    sym("let"),
                                                    [
                                                        [
                                                            sym("fbm"),
                                                            sym("i64"),
                                                            [
                                                                sym("or"),
                                                                15,
                                                                [sym("or"), [sym("shl"), [sym("+"), 6, sym("mode")], 4], [sym("shl"), sym("send"), 8]]
                                                            ]
                                                        ]
                                                    ],
                                                    [
                                                        sym("call-void"),
                                                        "rt_r5_png_unfilter_hw",
                                                        sym("fbm"),
                                                        sym("dp"),
                                                        sym("rp"),
                                                        sym("pp"),
                                                        sym("st_off")
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                [sym("ret"), sym("out")]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Whole-plane (rb==0) or single-row sliding-window (rb==1 no-top, rb==2 has-top at slot 1) normal VP8 loop filter (flt=20 mode=7).
# local
def xa_air_rt_w1r5_vp8_lpf_plane_routine():
    return [
        sym("routine"),
        "rt_w1r5_vp8_lpf_plane",
        [
            [sym("dst"), sym("val")],
            [sym("is_y"), sym("i64")],
            [sym("raw"), sym("val")],
            [sym("mbw"), sym("i64")],
            [sym("mbh"), sym("i64")],
            [sym("rb"), sym("i64")],
            [sym("affine"), sym("i64")]
        ],
        sym("->"),
        [sym("val")],
        [
            sym("let"),
            [
                [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]],
                [sym("rw"), sym("i64"), [sym("val->i64"), sym("raw")]]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("and"), sym("rw"), 7], 5],
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], -5], 248], 248]
                ],
                [sym("tailcall"), "rt_err_type_val"]
            ],
            [
                sym("let*"),
                [
                    [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3]],
                    [sym("rlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 3]],
                    [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]],
                    [sym("paired"), sym("i64"), [sym("if"), [sym(">="), sym("is_y"), 2], 1, 0]],
                    [sym("uv_in_yuv"), sym("i64"), [sym("if"), [sym("=="), sym("is_y"), 3], 1, 0]],
                    [sym("sz"), sym("i64"), [sym("if"), [sym("=="), sym("is_y"), 1], 16, 8]],
                    [sym("st"), sym("i64"), [sym("*"), sym("mbw"), sym("sz")]],
                    [sym("s4"), sym("i64"), [sym("shl"), sym("st"), 2]],
                    [sym("sl_mode"), sym("i64"), [sym("if"), [sym("!="), sym("rb"), 0], 1, 0]],
                    [sym("rows"), sym("i64"), [sym("if"), [sym("!="), sym("sl_mode"), 0], 1, sym("mbh")]],
                    [
                        sym("base_off"),
                        sym("i64"),
                        [sym("if"), [sym("!="), sym("uv_in_yuv"), 0], [sym("*"), 96, sym("st")], 0]
                    ],
                    [
                        sym("need_rows"),
                        sym("i64"),
                        [
                            sym("if"),
                            [sym("!="), sym("paired"), 0],
                            6,
                            [sym("if"), [sym("!="), sym("sl_mode"), 0], 2, sym("mbh")]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("u>"), sym("rb"), 2],
                        [sym("u>"), sym("is_y"), 3],
                        [sym("and"), [sym("!="), sym("paired"), 0], [sym("=="), sym("sl_mode"), 0]],
                        [sym("<"), sym("mbw"), 1],
                        [sym("u>"), sym("mbw"), 1024],
                        [sym("<"), sym("rows"), 1],
                        [sym("u>"), sym("rows"), 1024],
                        [sym("u>"), [sym("shl"), [sym("*"), sym("mbw"), sym("rows")], 2], sym("rlen")],
                        [
                            sym("u>"),
                            [sym("+"), sym("base_off"), [sym("*"), [sym("*"), sym("need_rows"), sym("sz")], sym("st")]],
                            sym("dlen")
                        ]
                    ],
                    [sym("tailcall"), "rt_prim_oob_val"]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("sb"), 2],
                    [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1, [sym("*"), sym("mbw"), sym("rows")]]]
                ],
                [
                    sym("let*"),
                    [
                        [
                            sym("in_p"),
                            sym("i64"),
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("!="), sym("affine"), 0],
                                    [sym("!="), sym("sb"), 2],
                                    [sym("!="), sym("dw"), sym("rw")],
                                    [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), sym("dw"), 5]], 1]
                                ],
                                1,
                                0
                            ]
                        ],
                        [
                            sym("out"),
                            sym("val"),
                            [
                                sym("if"),
                                [sym("!="), sym("in_p"), 0],
                                sym("dst"),
                                [sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
                            ]
                        ],
                        [
                            sym("dp_b"),
                            sym("i64"),
                            [sym("+"), [sym("+"), [sym("val->i64"), sym("out")], 11], sym("base_off")]
                        ],
                        [sym("mp_b"), sym("i64"), [sym("+"), [sym("val->i64"), sym("raw")], 11]],
                        [sym("use_hw"), sym("i64"), 0],
                        [sym("pl_i"), sym("i64"), 0],
                        [sym("n_pl"), sym("i64"), [sym("if"), [sym("!="), sym("paired"), 0], 2, 1]]
                    ],
                    [
                        sym("impl"),
                        [
                            sym("wasm32"),
                            [
                                sym("if"),
                                [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 1], 0],
                                [sym("set!"), sym("use_hw"), 1]
                            ]
                        ],
                        [sym("windows"), [sym("progn")]],
                        [
                            sym("aarch64"),
                            [
                                sym("if"),
                                [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 4], 0],
                                [sym("set!"), sym("use_hw"), 1]
                            ]
                        ],
                        [
                            sym("portable"),
                            [
                                sym("let"),
                                [[sym("fl"), sym("i64"), [sym("call"), "rt_w1f_media_hw_flags"]]],
                                [
                                    sym("if"),
                                    [sym("!="), [sym("and"), sym("fl"), 4], 0],
                                    [sym("set!"), sym("use_hw"), 2],
                                    [sym("if"), [sym("!="), [sym("and"), sym("fl"), 8], 0], [sym("set!"), sym("use_hw"), 1]]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("!="), sym("use_hw"), 0],
                        [
                            sym("impl"),
                            [sym("wasm32"), [sym("progn")]],
                            [sym("windows"), [sym("progn")]],
                            [
                                sym("aarch64"),
                                [
                                    sym("let*"),
                                    [
                                        [sym("ft"), sym("i64"), [sym("if"), [sym("=="), sym("rb"), 2], 1, 0]],
                                        [
                                            sym("base_p"),
                                            sym("i64"),
                                            [
                                                sym("if"),
                                                [sym("!="), sym("sl_mode"), 0],
                                                [sym("+"), sym("dp_b"), [sym("*"), sym("sz"), sym("st")]],
                                                sym("dp_b")
                                            ]
                                        ],
                                        [
                                            sym("cmd"),
                                            sym("i64"),
                                            [
                                                sym("or"),
                                                720896,
                                                [
                                                    sym("or"),
                                                    [sym("shl"), [sym("if"), [sym("=="), sym("is_y"), 1], 1, 0], 20],
                                                    [
                                                        sym("or"),
                                                        [sym("shl"), sym("mbw"), 21],
                                                        [
                                                            sym("or"),
                                                            [sym("shl"), sym("rows"), 32],
                                                            [sym("or"), [sym("shl"), sym("ft"), 43], [sym("shl"), sym("paired"), 44]]
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ],
                                    [sym("call-void"), "rt_r5_vp8_lpf_hw", sym("cmd"), sym("base_p"), sym("st"), sym("mp_b")],
                                    [sym("ret"), sym("out")]
                                ]
                            ],
                            [
                                sym("portable"),
                                [
                                    sym("let*"),
                                    [
                                        [sym("ft"), sym("i64"), [sym("if"), [sym("=="), sym("rb"), 2], 1, 0]],
                                        [
                                            sym("base_p"),
                                            sym("i64"),
                                            [
                                                sym("if"),
                                                [sym("!="), sym("sl_mode"), 0],
                                                [sym("+"), sym("dp_b"), [sym("*"), sym("sz"), sym("st")]],
                                                sym("dp_b")
                                            ]
                                        ],
                                        [
                                            sym("cmd"),
                                            sym("i64"),
                                            [
                                                sym("or"),
                                                720896,
                                                [
                                                    sym("or"),
                                                    [sym("shl"), [sym("if"), [sym("=="), sym("is_y"), 1], 1, 0], 20],
                                                    [
                                                        sym("or"),
                                                        [sym("shl"), sym("mbw"), 21],
                                                        [
                                                            sym("or"),
                                                            [sym("shl"), sym("rows"), 32],
                                                            [sym("or"), [sym("shl"), sym("ft"), 43], [sym("shl"), sym("paired"), 44]]
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ],
                                    [sym("call-void"), "rt_r5_vp8_lpf_hw", sym("cmd"), sym("base_p"), sym("st"), sym("mp_b")],
                                    [sym("ret"), sym("out")]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("while"),
                        [sym("<"), sym("pl_i"), sym("n_pl")],
                        [
                            sym("let"),
                            [
                                [sym("mby"), sym("i64"), 0],
                                [
                                    sym("pl_off"),
                                    sym("i64"),
                                    [sym("*"), [sym("*"), [sym("*"), sym("pl_i"), 3], sym("sz")], sym("st")]
                                ]
                            ],
                            [
                                sym("while"),
                                [sym("<"), sym("mby"), sym("rows")],
                                [
                                    sym("let"),
                                    [
                                        [sym("mbx"), sym("i64"), 0],
                                        [
                                            sym("row_p"),
                                            sym("i64"),
                                            [
                                                sym("+"),
                                                [sym("+"), sym("dp_b"), sym("pl_off")],
                                                [
                                                    sym("*"),
                                                    [sym("*"), [sym("if"), [sym("!="), sym("sl_mode"), 0], 1, sym("mby")], sym("sz")],
                                                    sym("st")
                                                ]
                                            ]
                                        ],
                                        [
                                            sym("do_top"),
                                            sym("i64"),
                                            [
                                                sym("if"),
                                                [sym("!="), sym("sl_mode"), 0],
                                                [sym("if"), [sym("=="), sym("rb"), 2], 1, 0],
                                                [sym("if"), [sym(">"), sym("mby"), 0], 1, 0]
                                            ]
                                        ],
                                        [sym("hm"), sym("i64"), [sym("shl"), sym("use_hw"), 12]],
                                        [sym("sc"), sym("i64"), [sym("shl"), sym("sz"), 4]]
                                    ],
                                    [
                                        sym("while"),
                                        [sym("<"), sym("mbx"), sym("mbw")],
                                        [
                                            sym("let*"),
                                            [
                                                [sym("mi"), sym("i64"), [sym("shl"), [sym("+"), [sym("*"), sym("mby"), sym("mbw")], sym("mbx")], 2]],
                                                [
                                                    sym("lvl"),
                                                    sym("i64"),
                                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("mp_b")], sym("mi")]]
                                                ]
                                            ],
                                            [
                                                sym("if"),
                                                [sym("!="), sym("lvl"), 0],
                                                [
                                                    sym("let*"),
                                                    [
                                                        [
                                                            sym("il"),
                                                            sym("i64"),
                                                            [
                                                                sym("zext"),
                                                                sym("i64"),
                                                                [sym("load"), sym("i8"), [sym("i64->ptr"), sym("mp_b")], [sym("+"), sym("mi"), 1]]
                                                            ]
                                                        ],
                                                        [
                                                            sym("hev"),
                                                            sym("i64"),
                                                            [
                                                                sym("zext"),
                                                                sym("i64"),
                                                                [sym("load"), sym("i8"), [sym("i64->ptr"), sym("mp_b")], [sym("+"), sym("mi"), 2]]
                                                            ]
                                                        ],
                                                        [
                                                            sym("sk"),
                                                            sym("i64"),
                                                            [
                                                                sym("zext"),
                                                                sym("i64"),
                                                                [sym("load"), sym("i8"), [sym("i64->ptr"), sym("mp_b")], [sym("+"), sym("mi"), 3]]
                                                            ]
                                                        ],
                                                        [sym("blim"), sym("i64"), [sym("+"), [sym("shl"), sym("lvl"), 1], sym("il")]],
                                                        [
                                                            sym("mb_blh"),
                                                            sym("i64"),
                                                            [
                                                                sym("or"),
                                                                [sym("shl"), [sym("+"), sym("blim"), 4], 16],
                                                                [sym("or"), [sym("shl"), sym("il"), 8], sym("hev")]
                                                            ]
                                                        ],
                                                        [
                                                            sym("in_blh"),
                                                            sym("i64"),
                                                            [sym("or"), [sym("shl"), sym("blim"), 16], [sym("or"), [sym("shl"), sym("il"), 8], sym("hev")]]
                                                        ],
                                                        [sym("p"), sym("i64"), [sym("+"), sym("row_p"), [sym("*"), sym("mbx"), sym("sz")]]]
                                                    ],
                                                    [
                                                        sym("if"),
                                                        [sym("!="), sym("use_hw"), 0],
                                                        [
                                                            sym("progn"),
                                                            [
                                                                sym("if"),
                                                                [sym(">"), sym("mbx"), 0],
                                                                [
                                                                    sym("call-void"),
                                                                    "rt_r5_vp8_lpf_hw",
                                                                    [sym("or"), sym("hm"), [sym("or"), 1, sym("sc")]],
                                                                    sym("p"),
                                                                    sym("st"),
                                                                    sym("mb_blh")
                                                                ]
                                                            ],
                                                            [
                                                                sym("if"),
                                                                [sym("=="), sym("sk"), 0],
                                                                [
                                                                    sym("progn"),
                                                                    [
                                                                        sym("call-void"),
                                                                        "rt_r5_vp8_lpf_hw",
                                                                        [sym("or"), sym("hm"), [sym("or"), 3, sym("sc")]],
                                                                        [sym("+"), sym("p"), 4],
                                                                        sym("st"),
                                                                        sym("in_blh")
                                                                    ],
                                                                    [
                                                                        sym("if"),
                                                                        [sym("=="), sym("sz"), 16],
                                                                        [
                                                                            sym("progn"),
                                                                            [
                                                                                sym("call-void"),
                                                                                "rt_r5_vp8_lpf_hw",
                                                                                [sym("or"), sym("hm"), [sym("or"), 3, sym("sc")]],
                                                                                [sym("+"), sym("p"), 8],
                                                                                sym("st"),
                                                                                sym("in_blh")
                                                                            ],
                                                                            [
                                                                                sym("call-void"),
                                                                                "rt_r5_vp8_lpf_hw",
                                                                                [sym("or"), sym("hm"), [sym("or"), 3, sym("sc")]],
                                                                                [sym("+"), sym("p"), 12],
                                                                                sym("st"),
                                                                                sym("in_blh")
                                                                            ]
                                                                        ]
                                                                    ]
                                                                ]
                                                            ],
                                                            [
                                                                sym("if"),
                                                                [sym("!="), sym("do_top"), 0],
                                                                [
                                                                    sym("call-void"),
                                                                    "rt_r5_vp8_lpf_hw",
                                                                    [sym("or"), sym("hm"), [sym("or"), 0, sym("sc")]],
                                                                    sym("p"),
                                                                    sym("st"),
                                                                    sym("mb_blh")
                                                                ]
                                                            ],
                                                            [
                                                                sym("if"),
                                                                [sym("=="), sym("sk"), 0],
                                                                [
                                                                    sym("progn"),
                                                                    [
                                                                        sym("call-void"),
                                                                        "rt_r5_vp8_lpf_hw",
                                                                        [sym("or"), sym("hm"), [sym("or"), 2, sym("sc")]],
                                                                        [sym("+"), sym("p"), sym("s4")],
                                                                        sym("st"),
                                                                        sym("in_blh")
                                                                    ],
                                                                    [
                                                                        sym("if"),
                                                                        [sym("=="), sym("sz"), 16],
                                                                        [
                                                                            sym("progn"),
                                                                            [
                                                                                sym("call-void"),
                                                                                "rt_r5_vp8_lpf_hw",
                                                                                [sym("or"), sym("hm"), [sym("or"), 2, sym("sc")]],
                                                                                [sym("+"), sym("p"), [sym("shl"), sym("s4"), 1]],
                                                                                sym("st"),
                                                                                sym("in_blh")
                                                                            ],
                                                                            [
                                                                                sym("call-void"),
                                                                                "rt_r5_vp8_lpf_hw",
                                                                                [sym("or"), sym("hm"), [sym("or"), 2, sym("sc")]],
                                                                                [sym("+"), sym("p"), [sym("*"), 3, sym("s4")]],
                                                                                sym("st"),
                                                                                sym("in_blh")
                                                                            ]
                                                                        ]
                                                                    ]
                                                                ]
                                                            ]
                                                        ],
                                                        [
                                                            sym("progn"),
                                                            [
                                                                sym("if"),
                                                                [sym(">"), sym("mbx"), 0],
                                                                [sym("call-void"), "rt_w1r5_vp8_lpf_sw", 1, sym("p"), sym("st"), sym("sz"), sym("mb_blh")]
                                                            ],
                                                            [
                                                                sym("if"),
                                                                [sym("=="), sym("sk"), 0],
                                                                [
                                                                    sym("progn"),
                                                                    [
                                                                        sym("call-void"),
                                                                        "rt_w1r5_vp8_lpf_sw",
                                                                        3,
                                                                        [sym("+"), sym("p"), 4],
                                                                        sym("st"),
                                                                        sym("sz"),
                                                                        sym("in_blh")
                                                                    ],
                                                                    [
                                                                        sym("if"),
                                                                        [sym("=="), sym("sz"), 16],
                                                                        [
                                                                            sym("progn"),
                                                                            [sym("call-void"), "rt_w1r5_vp8_lpf_sw", 3, [sym("+"), sym("p"), 8], sym("st"), 16, sym("in_blh")],
                                                                            [sym("call-void"), "rt_w1r5_vp8_lpf_sw", 3, [sym("+"), sym("p"), 12], sym("st"), 16, sym("in_blh")]
                                                                        ]
                                                                    ]
                                                                ]
                                                            ],
                                                            [
                                                                sym("if"),
                                                                [sym("!="), sym("do_top"), 0],
                                                                [sym("call-void"), "rt_w1r5_vp8_lpf_sw", 0, sym("p"), sym("st"), sym("sz"), sym("mb_blh")]
                                                            ],
                                                            [
                                                                sym("if"),
                                                                [sym("=="), sym("sk"), 0],
                                                                [
                                                                    sym("progn"),
                                                                    [
                                                                        sym("call-void"),
                                                                        "rt_w1r5_vp8_lpf_sw",
                                                                        2,
                                                                        [sym("+"), sym("p"), sym("s4")],
                                                                        sym("st"),
                                                                        sym("sz"),
                                                                        sym("in_blh")
                                                                    ],
                                                                    [
                                                                        sym("if"),
                                                                        [sym("=="), sym("sz"), 16],
                                                                        [
                                                                            sym("progn"),
                                                                            [
                                                                                sym("call-void"),
                                                                                "rt_w1r5_vp8_lpf_sw",
                                                                                2,
                                                                                [sym("+"), sym("p"), [sym("shl"), sym("s4"), 1]],
                                                                                sym("st"),
                                                                                16,
                                                                                sym("in_blh")
                                                                            ],
                                                                            [
                                                                                sym("call-void"),
                                                                                "rt_w1r5_vp8_lpf_sw",
                                                                                2,
                                                                                [sym("+"), sym("p"), [sym("*"), 3, sym("s4")]],
                                                                                sym("st"),
                                                                                16,
                                                                                sym("in_blh")
                                                                            ]
                                                                        ]
                                                                    ]
                                                                ]
                                                            ]
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        [sym("set!"), sym("mbx"), [sym("+"), sym("mbx"), 1]]
                                    ]
                                ],
                                [sym("set!"), sym("mby"), [sym("+"), sym("mby"), 1]]
                            ]
                        ],
                        [sym("set!"), sym("pl_i"), [sym("+"), sym("pl_i"), 1]]
                    ],
                    [sym("ret"), sym("out")]
                ]
            ]
        ]
    ]

# Whole-row VP8 Partition 0 intra-mode bool-decoder helper (flt=20 mode=8): writes meta[mb_w*20] directly into v8tab[1456..]!
# local
def xa_air_rt_w1r5_vp8_p0_row_routine():
    return [
        sym("routine"),
        "rt_w1r5_vp8_p0_row",
        [
            [sym("dst"), sym("val")],
            [sym("p0_off"), sym("i64")],
            [sym("raw"), sym("val")],
            [sym("send"), sym("i64")],
            [sym("affine"), sym("i64")]
        ],
        sym("->"),
        [sym("val")],
        [
            sym("let"),
            [
                [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]],
                [sym("rw"), sym("i64"), [sym("val->i64"), sym("raw")]]
            ],
            [sym("if"), [sym("!="), [sym("and"), sym("rw"), 7], 2], [sym("tailcall"), "rt_err_type_val"]],
            [
                sym("let"),
                [
                    [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3]],
                    [sym("rlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 6]],
                    [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("<"), sym("dlen"), 2440],
                        [sym("<"), sym("p0_off"), 1456],
                        [sym("u>"), sym("p0_off"), [sym("-"), sym("dlen"), 984]],
                        [sym("<"), sym("send"), 0],
                        [sym("u>"), sym("send"), sym("rlen")],
                        [sym("u>"), sym("send"), 134217728]
                    ],
                    [sym("tailcall"), "rt_prim_oob_val"]
                ],
                [sym("if"), [sym("=="), sym("sb"), 2], [sym("call-void"), "rt_w1d_sb_charge", 64]],
                [
                    sym("let*"),
                    [
                        [
                            sym("in_p"),
                            sym("i64"),
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("!="), sym("affine"), 0],
                                    [sym("!="), sym("sb"), 2],
                                    [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), sym("dw"), 5]], 1]
                                ],
                                1,
                                0
                            ]
                        ],
                        [
                            sym("out"),
                            sym("val"),
                            [
                                sym("if"),
                                [sym("!="), sym("in_p"), 0],
                                sym("dst"),
                                [sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
                            ]
                        ],
                        [sym("dp"), sym("i64"), [sym("+"), [sym("val->i64"), sym("out")], 11]],
                        [sym("rp"), sym("i64"), [sym("+"), [sym("val->i64"), sym("raw")], 14]],
                        [sym("pos0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dp")], sym("p0_off")]],
                        [
                            sym("rng0"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("p0_off"), 16]]
                        ],
                        [
                            sym("bits0"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("p0_off"), 24]]
                        ],
                        [
                            sym("mbw"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("p0_off"), 40]]
                        ],
                        [sym("ok"), sym("i64"), 1],
                        [sym("k"), sym("i64"), 0]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("p0_off"), 56], 0],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("<"), sym("pos0"), 0],
                            [sym("u>"), sym("pos0"), sym("send")],
                            [sym("<"), sym("rng0"), 128],
                            [sym("u>"), sym("rng0"), 256],
                            [sym("<"), sym("bits0"), -8],
                            [sym(">"), sym("bits0"), 52],
                            [sym("<"), sym("mbw"), 1],
                            [sym("u>"), sym("mbw"), 1024],
                            [sym("u>"), [sym("+"), 1456, [sym("*"), sym("mbw"), 20]], sym("p0_off")],
                            [sym("u>"), [sym("+"), [sym("+"), sym("p0_off"), 984], [sym("shl"), sym("mbw"), 2]], sym("dlen")]
                        ],
                        [sym("set!"), sym("ok"), 0]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("ok"), 1],
                        [
                            sym("progn"),
                            [
                                sym("while"),
                                [sym("<"), sym("k"), 18],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("tv"),
                                            sym("i64"),
                                            [
                                                sym("sext"),
                                                sym("i64"),
                                                [
                                                    sym("load"),
                                                    sym("i8"),
                                                    [sym("i64->ptr"), sym("dp")],
                                                    [sym("+"), [sym("+"), sym("p0_off"), 964], sym("k")]
                                                ]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("or"), [sym("<"), sym("tv"), -9], [sym(">"), sym("tv"), 8]],
                                        [sym("set!"), sym("ok"), 0]
                                    ]
                                ],
                                [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                            ],
                            [sym("set!"), sym("k"), 0],
                            [
                                sym("let"),
                                [[sym("nt"), sym("i64"), [sym("shl"), sym("mbw"), 2]]],
                                [
                                    sym("while"),
                                    [sym("<"), sym("k"), sym("nt")],
                                    [
                                        sym("if"),
                                        [
                                            sym("u>"),
                                            [
                                                sym("zext"),
                                                sym("i64"),
                                                [
                                                    sym("load"),
                                                    sym("i8"),
                                                    [sym("i64->ptr"), sym("dp")],
                                                    [sym("+"), [sym("+"), sym("p0_off"), 984], sym("k")]
                                                ]
                                            ],
                                            9
                                        ],
                                        [sym("set!"), sym("ok"), 0]
                                    ],
                                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("ok"), 1],
                        [
                            sym("impl"),
                            [sym("wasm32"), [sym("progn")]],
                            [sym("windows"), [sym("progn")]],
                            [
                                sym("aarch64"),
                                [
                                    sym("if"),
                                    [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 4], 0],
                                    [
                                        sym("let"),
                                        [[sym("fbm"), sym("i64"), [sym("or"), 589824, [sym("shl"), sym("send"), 20]]]],
                                        [sym("call-void"), "rt_r5_vp8_lpf_hw", sym("fbm"), sym("dp"), sym("rp"), sym("p0_off")]
                                    ]
                                ]
                            ],
                            [
                                sym("portable"),
                                [
                                    sym("let"),
                                    [[sym("fl"), sym("i64"), [sym("call"), "rt_w1f_media_hw_flags"]]],
                                    [
                                        sym("if"),
                                        [sym("!="), [sym("and"), sym("fl"), 12], 0],
                                        [
                                            sym("let"),
                                            [[sym("fbm"), sym("i64"), [sym("or"), 589824, [sym("shl"), sym("send"), 20]]]],
                                            [sym("call-void"), "rt_r5_vp8_lpf_hw", sym("fbm"), sym("dp"), sym("rp"), sym("p0_off")]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [sym("ret"), sym("out")]
                ]
            ]
        ]
    ]

# Checked R5 VP8 Lossy Macroblock Token Bool-Decoder (mode 0) + 4x4 IDCT Add (mode 1/2/3) + Row/Plane (mode 4..8) (flt 20).
# local
def xa_air_rt_w1r5_vp8_ext_routine():
    return [
        sym("routine"),
        "rt_w1r5_vp8_ext",
        [
            [sym("flt_v"), sym("val")],
            [sym("bpp_v"), sym("val")],
            [sym("dst"), sym("val")],
            [sym("doff_v"), sym("val")],
            [sym("raw"), sym("val")],
            [sym("roff_v"), sym("val")],
            [sym("prev"), sym("val")],
            [sym("poff_v"), sym("val")],
            [sym("rb_v"), sym("val")],
            [sym("affine"), sym("i64")]
        ],
        sym("->"),
        [sym("val")],
        [
            sym("let"),
            [
                [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]],
                [sym("rw"), sym("i64"), [sym("val->i64"), sym("raw")]],
                [sym("pw"), sym("i64"), [sym("val->i64"), sym("prev")]]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("and"), sym("dw"), 7], 5],
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], -5], 248], 248]
                ],
                [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("and"), sym("pw"), 7], 5],
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw")], -5], 248], 248]
                ],
                [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("pw")]
            ],
            [
                sym("if"),
                [
                    sym("!="),
                    [
                        sym("and"),
                        [
                            sym("or"),
                            [sym("val->i64"), sym("bpp_v")],
                            [
                                sym("or"),
                                [sym("val->i64"), sym("doff_v")],
                                [
                                    sym("or"),
                                    [sym("val->i64"), sym("roff_v")],
                                    [sym("or"), [sym("val->i64"), sym("poff_v")], [sym("val->i64"), sym("rb_v")]]
                                ]
                            ]
                        ],
                        7
                    ],
                    0
                ],
                [sym("tailcall"), "rt_prim_oob_val"]
            ],
            [
                sym("let*"),
                [
                    [sym("mode"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("bpp_v")], 3]],
                    [sym("doff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("doff_v")], 3]],
                    [sym("roff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("roff_v")], 3]],
                    [sym("poff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("poff_v")], 3]],
                    [sym("rb"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("rb_v")], 3]],
                    [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3]],
                    [sym("plen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw")], 3]],
                    [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]
                ],
                [sym("if"), [sym("u>"), sym("mode"), 8], [sym("tailcall"), "rt_prim_oob_val"]],
                [
                    sym("if"),
                    [sym("=="), sym("mode"), 8],
                    [
                        sym("tailcall"),
                        "rt_w1r5_vp8_p0_row",
                        sym("dst"),
                        sym("doff"),
                        sym("raw"),
                        sym("roff"),
                        sym("affine")
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("mode"), 7],
                    [
                        sym("tailcall"),
                        "rt_w1r5_vp8_lpf_plane",
                        sym("dst"),
                        sym("doff"),
                        sym("raw"),
                        sym("roff"),
                        sym("poff"),
                        sym("rb"),
                        sym("affine")
                    ]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("=="), sym("mode"), 5], [sym("=="), sym("mode"), 6]],
                    [
                        sym("progn"),
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("!="), [sym("and"), sym("rw"), 7], 5],
                                [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], -5], 248], 248]
                            ],
                            [sym("tailcall"), "rt_err_type_val"]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("rlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 3]],
                                [sym("kind"), sym("i64"), [sym("and"), sym("poff"), 3]],
                                [sym("ht"), sym("i64"), [sym("and"), [sym("shr"), sym("poff"), 2], 1]],
                                [sym("mbw"), sym("i64"), [sym("shr"), sym("poff"), 4]],
                                [sym("dn"), sym("i64"), sym("rb")],
                                [sym("stride"), sym("i64"), sym("roff")],
                                [sym("pxh"), sym("i64"), [sym("if"), [sym("=="), sym("kind"), 0], 16, 8]],
                                [sym("mbb"), sym("i64"), [sym("and"), [sym("+"), 71, [sym("shl"), sym("mbw"), 1]], -8]]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [sym(">"), sym("kind"), 2],
                                    [sym("<"), sym("mbw"), 1],
                                    [sym("u>"), sym("mbw"), 1024],
                                    [sym("<"), sym("dn"), 0],
                                    [sym("u>"), sym("dn"), sym("mbw")],
                                    [sym("<"), sym("stride"), [sym("*"), sym("mbw"), sym("pxh")]],
                                    [sym("u>"), sym("stride"), 32767],
                                    [sym("u>"), sym("doff"), sym("dlen")],
                                    [sym("and"), [sym("!="), sym("ht"), 0], [sym("u<"), sym("doff"), sym("stride")]],
                                    [
                                        sym("u>"),
                                        [sym("+"), [sym("*"), [sym("-"), sym("pxh"), 1], sym("stride")], [sym("*"), sym("mbw"), sym("pxh")]],
                                        [sym("-"), sym("dlen"), sym("doff")]
                                    ],
                                    [sym("u>"), [sym("+"), 1456, [sym("*"), sym("mbw"), 20]], sym("plen")],
                                    [sym("u>"), [sym("+"), sym("mbb"), [sym("*"), sym("dn"), 896]], sym("rlen")]
                                ],
                                [sym("tailcall"), "rt_prim_oob_val"]
                            ],
                            [sym("if"), [sym("=="), sym("dn"), 0], [sym("ret"), sym("dst")]],
                            [
                                sym("if"),
                                [sym("=="), sym("sb"), 2],
                                [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1, [sym("*"), sym("dn"), 4]]]
                            ],
                            [
                                sym("let*"),
                                [
                                    [
                                        sym("in_p"),
                                        sym("i64"),
                                        [
                                            sym("if"),
                                            [
                                                sym("and"),
                                                [sym("!="), sym("affine"), 0],
                                                [sym("!="), sym("sb"), 2],
                                                [sym("!="), sym("dw"), sym("rw")],
                                                [sym("!="), sym("dw"), sym("pw")],
                                                [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), sym("dw"), 5]], 1]
                                            ],
                                            1,
                                            0
                                        ]
                                    ],
                                    [
                                        sym("out"),
                                        sym("val"),
                                        [
                                            sym("if"),
                                            [sym("!="), sym("in_p"), 0],
                                            sym("dst"),
                                            [sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
                                        ]
                                    ],
                                    [sym("dp"), sym("i64"), [sym("+"), [sym("+"), [sym("val->i64"), sym("out")], 11], sym("doff")]],
                                    [sym("rp"), sym("i64"), [sym("+"), [sym("val->i64"), sym("raw")], 11]],
                                    [sym("pp"), sym("i64"), [sym("+"), [sym("val->i64"), sym("prev")], 11]]
                                ],
                                [
                                    sym("impl"),
                                    [sym("wasm32"), [sym("progn")]],
                                    [sym("windows"), [sym("progn")]],
                                    [sym("aarch64"), [sym("progn")]],
                                    [
                                        sym("portable"),
                                        [
                                            sym("let"),
                                            [[sym("fl"), sym("i64"), [sym("call"), "rt_w1f_media_hw_flags"]]],
                                            [
                                                sym("if"),
                                                [sym("!="), [sym("and"), sym("fl"), 12], 0],
                                                [
                                                    sym("let"),
                                                    [
                                                        [
                                                            sym("arg"),
                                                            sym("i64"),
                                                            [
                                                                sym("or"),
                                                                sym("kind"),
                                                                [
                                                                    sym("or"),
                                                                    [sym("shl"), sym("ht"), 2],
                                                                    [
                                                                        sym("or"),
                                                                        [sym("shl"), sym("mbw"), 4],
                                                                        [sym("or"), [sym("shl"), sym("dn"), 16], [sym("shl"), sym("stride"), 28]]
                                                                    ]
                                                                ]
                                                            ]
                                                        ]
                                                    ],
                                                    [
                                                        sym("call-void"),
                                                        "rt_r5_vp8_lpf_hw",
                                                        [sym("or"), 458752, [sym("shl"), sym("arg"), 19]],
                                                        sym("dp"),
                                                        sym("rp"),
                                                        sym("pp")
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                [sym("ret"), sym("out")]
                            ]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("=="), sym("mode"), 0], [sym("=="), sym("mode"), 4]],
                    [
                        sym("progn"),
                        [sym("if"), [sym("!="), [sym("and"), sym("rw"), 7], 2], [sym("tailcall"), "rt_err_type_val"]],
                        [
                            sym("let*"),
                            [
                                [sym("rlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 6]],
                                [sym("mbw0"), sym("i64"), [sym("if"), [sym("=="), sym("mode"), 0], sym("rb"), 1]],
                                [
                                    sym("st_off"),
                                    sym("i64"),
                                    [sym("if"), [sym("=="), sym("mode"), 0], [sym("*"), 1152, sym("mbw0")], 0]
                                ],
                                [
                                    sym("lf_off"),
                                    sym("i64"),
                                    [
                                        sym("if"),
                                        [sym("=="), sym("mode"), 0],
                                        [
                                            sym("+"),
                                            [sym("+"), sym("st_off"), 96],
                                            [sym("and"), [sym("+"), [sym("shl"), sym("mbw0"), 1], 7], -8]
                                        ],
                                        0
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [sym("!="), sym("poff"), 0],
                                    [sym("<"), sym("roff"), 0],
                                    [sym("u>"), sym("roff"), sym("rlen")],
                                    [sym("u>"), sym("roff"), 134217728],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("mode"), 0],
                                        [
                                            sym("or"),
                                            [sym("u>"), sym("doff"), 1],
                                            [sym("<"), sym("mbw0"), 1],
                                            [sym("u>"), sym("mbw0"), 1024],
                                            [sym("u>"), [sym("+"), sym("lf_off"), [sym("shl"), sym("mbw0"), 2]], sym("dlen")],
                                            [sym("u>"), [sym("+"), 1456, [sym("*"), sym("mbw0"), 20]], sym("plen")]
                                        ],
                                        [sym("or"), [sym("!="), sym("doff"), 0], [sym("<"), sym("dlen"), 64], [sym("<"), sym("plen"), 1456]]
                                    ]
                                ],
                                [sym("tailcall"), "rt_prim_oob_val"]
                            ],
                            [sym("if"), [sym("=="), sym("sb"), 2], [sym("call-void"), "rt_w1d_sb_charge", 128]],
                            [
                                sym("let*"),
                                [
                                    [
                                        sym("in_p"),
                                        sym("i64"),
                                        [
                                            sym("if"),
                                            [
                                                sym("and"),
                                                [sym("!="), sym("affine"), 0],
                                                [sym("!="), sym("sb"), 2],
                                                [sym("!="), sym("dw"), sym("pw")],
                                                [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), sym("dw"), 5]], 1]
                                            ],
                                            1,
                                            0
                                        ]
                                    ],
                                    [
                                        sym("out"),
                                        sym("val"),
                                        [
                                            sym("if"),
                                            [sym("!="), sym("in_p"), 0],
                                            sym("dst"),
                                            [sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
                                        ]
                                    ],
                                    [sym("dp"), sym("i64"), [sym("+"), [sym("val->i64"), sym("out")], 11]],
                                    [sym("sp"), sym("i64"), [sym("+"), sym("dp"), sym("st_off")]],
                                    [sym("rp"), sym("i64"), [sym("+"), [sym("val->i64"), sym("raw")], 14]],
                                    [sym("pp"), sym("i64"), [sym("+"), [sym("val->i64"), sym("prev")], 11]],
                                    [sym("pos0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 0]],
                                    [sym("rng0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 16]],
                                    [sym("bits0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 24]]
                                ],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sp")], 56, 0],
                                [
                                    sym("let"),
                                    [[sym("ok"), sym("i64"), 1], [sym("k"), sym("i64"), 0]],
                                    [
                                        sym("if"),
                                        [
                                            sym("or"),
                                            [sym("<"), sym("pos0"), 0],
                                            [sym("u>"), sym("pos0"), sym("roff")],
                                            [sym("<"), sym("rng0"), 128],
                                            [sym("u>"), sym("rng0"), 256],
                                            [sym("<"), sym("bits0"), -8],
                                            [sym(">"), sym("bits0"), 52]
                                        ],
                                        [sym("set!"), sym("ok"), 0]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("mode"), 4],
                                        [
                                            sym("let*"),
                                            [
                                                [sym("mbw"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dp")], 32]],
                                                [sym("mbb"), sym("i64"), [sym("and"), [sym("+"), 71, [sym("shl"), sym("mbw"), 1]], -8]]
                                            ],
                                            [
                                                sym("if"),
                                                [
                                                    sym("or"),
                                                    [sym("<"), sym("mbw"), 1],
                                                    [sym("u>"), sym("mbw"), 1024],
                                                    [sym("u>"), [sym("+"), 1456, [sym("*"), sym("mbw"), 20]], sym("plen")],
                                                    [sym("u>"), [sym("+"), sym("mbb"), [sym("*"), sym("mbw"), 896]], sym("dlen")]
                                                ],
                                                [sym("set!"), sym("ok"), 0]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("while"),
                                        [sym("<"), sym("k"), 16],
                                        [
                                            sym("if"),
                                            [
                                                sym("or"),
                                                [
                                                    sym("u>"),
                                                    [
                                                        sym("zext"),
                                                        sym("i64"),
                                                        [sym("load"), sym("i8"), [sym("i64->ptr"), sym("pp")], [sym("+"), 1312, sym("k")]]
                                                    ],
                                                    15
                                                ],
                                                [
                                                    sym("u>"),
                                                    [
                                                        sym("zext"),
                                                        sym("i64"),
                                                        [sym("load"), sym("i8"), [sym("i64->ptr"), sym("pp")], [sym("+"), 1328, sym("k")]]
                                                    ],
                                                    231
                                                ]
                                            ],
                                            [sym("set!"), sym("ok"), 0]
                                        ],
                                        [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                                    ],
                                    [sym("set!"), sym("k"), 0],
                                    [
                                        sym("while"),
                                        [sym("<"), sym("k"), 25],
                                        [
                                            sym("let"),
                                            [
                                                [
                                                    sym("nzb"),
                                                    sym("i64"),
                                                    [
                                                        sym("zext"),
                                                        sym("i64"),
                                                        [sym("load"), sym("i8"), [sym("i64->ptr"), sym("pp")], [sym("+"), 1344, sym("k")]]
                                                    ]
                                                ]
                                            ],
                                            [
                                                sym("if"),
                                                [
                                                    sym("or"),
                                                    [sym("u>"), [sym("and"), sym("nzb"), 15], 8],
                                                    [sym("u>"), [sym("shr"), sym("nzb"), 4], 8]
                                                ],
                                                [sym("set!"), sym("ok"), 0]
                                            ]
                                        ],
                                        [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("ok"), 1],
                                        [
                                            sym("impl"),
                                            [sym("wasm32"), [sym("progn")]],
                                            [sym("windows"), [sym("progn")]],
                                            [
                                                sym("aarch64"),
                                                [
                                                    sym("if"),
                                                    [
                                                        sym("and"),
                                                        [sym("=="), sym("mode"), 0],
                                                        [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 4], 0]
                                                    ],
                                                    [
                                                        sym("let"),
                                                        [
                                                            [
                                                                sym("fbm"),
                                                                sym("i64"),
                                                                [
                                                                    sym("or"),
                                                                    65536,
                                                                    [
                                                                        sym("or"),
                                                                        [sym("shl"), sym("doff"), 20],
                                                                        [sym("or"), [sym("shl"), sym("mbw0"), 21], [sym("shl"), sym("roff"), 32]]
                                                                    ]
                                                                ]
                                                            ]
                                                        ],
                                                        [sym("call-void"), "rt_r5_vp8_lpf_hw", sym("fbm"), sym("dp"), sym("rp"), sym("pp")]
                                                    ]
                                                ]
                                            ],
                                            [
                                                sym("portable"),
                                                [
                                                    sym("let"),
                                                    [[sym("fl"), sym("i64"), [sym("call"), "rt_w1f_media_hw_flags"]]],
                                                    [
                                                        sym("if"),
                                                        [sym("!="), [sym("and"), sym("fl"), 12], 0],
                                                        [
                                                            sym("let"),
                                                            [
                                                                [
                                                                    sym("fbm"),
                                                                    sym("i64"),
                                                                    [
                                                                        sym("if"),
                                                                        [sym("=="), sym("mode"), 4],
                                                                        [sym("or"), 327680, [sym("shl"), sym("roff"), 19]],
                                                                        [
                                                                            sym("or"),
                                                                            65536,
                                                                            [
                                                                                sym("or"),
                                                                                [sym("shl"), sym("doff"), 20],
                                                                                [sym("or"), [sym("shl"), sym("mbw0"), 21], [sym("shl"), sym("roff"), 32]]
                                                                            ]
                                                                        ]
                                                                    ]
                                                                ]
                                                            ],
                                                            [sym("call-void"), "rt_r5_vp8_lpf_hw", sym("fbm"), sym("dp"), sym("rp"), sym("pp")]
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                [sym("ret"), sym("out")]
                            ]
                        ]
                    ],
                    [
                        sym("progn"),
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("!="), [sym("and"), sym("rw"), 7], 5],
                                [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], -5], 248], 248]
                            ],
                            [sym("tailcall"), "rt_err_type_val"]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("rlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 3]],
                                [sym("stride"), sym("i64"), sym("roff")],
                                [
                                    sym("hpx"),
                                    sym("i64"),
                                    [sym("if"), [sym("=="), sym("mode"), 1], 16, [sym("if"), [sym("=="), sym("mode"), 2], 8, 4]]
                                ],
                                [sym("wpx"), sym("i64"), sym("hpx")]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [sym("<"), sym("rlen"), 896],
                                    [sym("u>"), sym("poff"), [sym("-"), sym("rlen"), 896]],
                                    [sym("<"), sym("stride"), sym("wpx")],
                                    [sym("u>"), sym("stride"), 65536],
                                    [sym("u>"), sym("doff"), sym("dlen")],
                                    [
                                        sym("u>"),
                                        [sym("+"), [sym("*"), [sym("-"), sym("hpx"), 1], sym("stride")], sym("wpx")],
                                        [sym("-"), sym("dlen"), sym("doff")]
                                    ],
                                    [
                                        sym("and"),
                                        [sym("=="), sym("mode"), 2],
                                        [sym("and"), [sym("!="), sym("rb"), 16], [sym("!="), sym("rb"), 20]]
                                    ],
                                    [sym("and"), [sym("=="), sym("mode"), 3], [sym("u>"), sym("rb"), 23]]
                                ],
                                [sym("tailcall"), "rt_prim_oob_val"]
                            ],
                            [sym("if"), [sym("=="), sym("sb"), 2], [sym("call-void"), "rt_w1d_sb_charge", 16]],
                            [
                                sym("let*"),
                                [
                                    [
                                        sym("in_p"),
                                        sym("i64"),
                                        [
                                            sym("if"),
                                            [
                                                sym("and"),
                                                [sym("!="), sym("affine"), 0],
                                                [sym("!="), sym("sb"), 2],
                                                [sym("!="), sym("dw"), sym("rw")],
                                                [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), sym("dw"), 5]], 1]
                                            ],
                                            1,
                                            0
                                        ]
                                    ],
                                    [
                                        sym("out"),
                                        sym("val"),
                                        [
                                            sym("if"),
                                            [sym("!="), sym("in_p"), 0],
                                            sym("dst"),
                                            [sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
                                        ]
                                    ],
                                    [sym("dp"), sym("i64"), [sym("+"), [sym("+"), [sym("val->i64"), sym("out")], 11], sym("doff")]],
                                    [sym("rp"), sym("i64"), [sym("+"), [sym("+"), [sym("val->i64"), sym("raw")], 11], sym("poff")]]
                                ],
                                [
                                    sym("impl"),
                                    [sym("wasm32"), [sym("progn")]],
                                    [sym("windows"), [sym("progn")]],
                                    [sym("aarch64"), [sym("progn")]],
                                    [
                                        sym("portable"),
                                        [
                                            sym("let"),
                                            [[sym("fl"), sym("i64"), [sym("call"), "rt_w1f_media_hw_flags"]]],
                                            [
                                                sym("if"),
                                                [sym("!="), [sym("and"), sym("fl"), 12], 0],
                                                [
                                                    sym("let"),
                                                    [
                                                        [
                                                            sym("fbm"),
                                                            sym("i64"),
                                                            [
                                                                sym("or"),
                                                                196608,
                                                                [
                                                                    sym("or"),
                                                                    [sym("shl"), sym("mode"), 20],
                                                                    [sym("shl"), [sym("if"), [sym("=="), sym("mode"), 1], 0, sym("rb")], 23]
                                                                ]
                                                            ]
                                                        ]
                                                    ],
                                                    [sym("call-void"), "rt_r5_vp8_lpf_hw", sym("fbm"), sym("dp"), sym("rp"), sym("stride")]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                [sym("ret"), sym("out")]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Checked PNG row unfilter core (flt 0..6 ONLY; zero references to JPEG/WebP/color/inflate extensions).
# local
def xa_air_rt_w1r5_png_core_routine():
    return [
        sym("routine"),
        "rt_w1r5_png_core",
        [
            [sym("flt_v"), sym("val")],
            [sym("bpp_v"), sym("val")],
            [sym("dst"), sym("val")],
            [sym("doff_v"), sym("val")],
            [sym("raw"), sym("val")],
            [sym("roff_v"), sym("val")],
            [sym("prev"), sym("val")],
            [sym("poff_v"), sym("val")],
            [sym("rb_v"), sym("val")],
            [sym("affine"), sym("i64")]
        ],
        sym("->"),
        [sym("val")],
        [
            sym("let"),
            [
                [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]],
                [sym("rw"), sym("i64"), [sym("val->i64"), sym("raw")]],
                [sym("pw"), sym("i64"), [sym("val->i64"), sym("prev")]]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("and"), sym("dw"), 7], 5],
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], -5], 248], 248]
                ],
                [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("and"), sym("pw"), 7], 5],
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw")], -5], 248], 248]
                ],
                [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("pw")]
            ],
            [
                sym("let"),
                [[sym("rtg"), sym("i64"), [sym("and"), sym("rw"), 7]]],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("!="), sym("rtg"), 2],
                        [
                            sym("or"),
                            [sym("!="), sym("rtg"), 5],
                            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], -5], 248], 248]
                        ]
                    ],
                    [sym("tailcall"), "rt_err_type_val"]
                ],
                [
                    sym("if"),
                    [
                        sym("!="),
                        [sym("and"), [sym("or"), [sym("val->i64"), sym("flt_v")], [sym("val->i64"), sym("bpp_v")]], 7],
                        0
                    ],
                    [sym("tailcall"), "rt_w1d_err_not_num_val"]
                ],
                [
                    sym("if"),
                    [
                        sym("!="),
                        [
                            sym("and"),
                            [
                                sym("or"),
                                [sym("val->i64"), sym("doff_v")],
                                [
                                    sym("or"),
                                    [sym("val->i64"), sym("roff_v")],
                                    [sym("or"), [sym("val->i64"), sym("poff_v")], [sym("val->i64"), sym("rb_v")]]
                                ]
                            ],
                            7
                        ],
                        0
                    ],
                    [sym("tailcall"), "rt_prim_oob_val"]
                ],
                [
                    sym("let*"),
                    [
                        [sym("flt"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("flt_v")], 3]],
                        [sym("bpp"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("bpp_v")], 3]],
                        [sym("doff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("doff_v")], 3]],
                        [sym("roff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("roff_v")], 3]],
                        [sym("poff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("poff_v")], 3]],
                        [sym("rb"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("rb_v")], 3]],
                        [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3]],
                        [sym("plen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw")], 3]],
                        [
                            sym("rlen"),
                            sym("i64"),
                            [
                                sym("if"),
                                [sym("=="), sym("rtg"), 2],
                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 6],
                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 3]
                            ]
                        ],
                        [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]],
                        [
                            sym("bpp_ok"),
                            sym("i64"),
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [sym("=="), sym("bpp"), 1],
                                    [sym("=="), sym("bpp"), 2],
                                    [sym("=="), sym("bpp"), 3],
                                    [sym("=="), sym("bpp"), 4],
                                    [sym("=="), sym("bpp"), 6],
                                    [sym("=="), sym("bpp"), 8]
                                ],
                                1,
                                0
                            ]
                        ],
                        [
                            sym("uprev"),
                            sym("i64"),
                            [sym("if"), [sym("and"), [sym(">="), sym("flt"), 2], [sym("<="), sym("flt"), 4]], 1, 0]
                        ]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("u>"), sym("flt"), 6],
                            [sym("=="), sym("bpp_ok"), 0],
                            [sym("u>"), sym("doff"), sym("dlen")],
                            [sym("u>"), sym("rb"), [sym("-"), sym("dlen"), sym("doff")]],
                            [sym("u>"), sym("roff"), sym("rlen")],
                            [sym("u>"), sym("rb"), [sym("-"), sym("rlen"), sym("roff")]],
                            [sym("u>"), sym("poff"), sym("plen")],
                            [
                                sym("and"),
                                [sym("!="), sym("uprev"), 0],
                                [sym("u>"), sym("rb"), [sym("-"), sym("plen"), sym("poff")]]
                            ]
                        ],
                        [sym("tailcall"), "rt_prim_oob_val"]
                    ],
                    [sym("if"), [sym("=="), sym("rb"), 0], [sym("ret"), sym("dst")]],
                    [
                        sym("if"),
                        [sym("=="), sym("sb"), 2],
                        [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1, [sym("shr"), sym("rb"), 5]]]
                    ],
                    [
                        sym("let*"),
                        [
                            [
                                sym("p_ov"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("!="), sym("uprev"), 0],
                                        [sym("=="), sym("dw"), sym("pw")],
                                        [
                                            sym("or"),
                                            [
                                                sym("and"),
                                                [sym("u<"), sym("poff"), sym("doff")],
                                                [sym("u<"), [sym("-"), sym("doff"), sym("poff")], sym("rb")]
                                            ],
                                            [
                                                sym("and"),
                                                [sym("u<="), sym("doff"), sym("poff")],
                                                [sym("u<"), [sym("-"), sym("poff"), sym("doff")], sym("rb")]
                                            ]
                                        ]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            [
                                sym("r_bwd"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("=="), sym("rtg"), 5],
                                        [sym("=="), sym("dw"), sym("rw")],
                                        [sym("u<"), sym("roff"), sym("doff")],
                                        [sym("u<"), [sym("-"), sym("doff"), sym("roff")], sym("rb")]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            [
                                sym("in_p"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("!="), sym("affine"), 0],
                                        [sym("!="), sym("sb"), 2],
                                        [sym("=="), sym("p_ov"), 0],
                                        [sym("=="), sym("r_bwd"), 0],
                                        [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), sym("dw"), 5]], 1]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            [
                                sym("out"),
                                sym("val"),
                                [
                                    sym("if"),
                                    [sym("!="), sym("in_p"), 0],
                                    sym("dst"),
                                    [sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
                                ]
                            ],
                            [sym("dp"), sym("i64"), [sym("+"), [sym("+"), [sym("val->i64"), sym("out")], 11], sym("doff")]],
                            [
                                sym("rp"),
                                sym("i64"),
                                [
                                    sym("+"),
                                    [sym("+"), [sym("val->i64"), sym("raw")], [sym("if"), [sym("=="), sym("rtg"), 2], 14, 11]],
                                    sym("roff")
                                ]
                            ],
                            [sym("pp"), sym("i64"), [sym("+"), [sym("+"), [sym("val->i64"), sym("prev")], 11], sym("poff")]],
                            [sym("done"), sym("i64"), 0]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("flt"), 0],
                            [
                                sym("if"),
                                [sym("=="), sym("dp"), sym("rp")],
                                [sym("set!"), sym("done"), sym("rb")],
                                [
                                    sym("if"),
                                    [
                                        sym("or"),
                                        [sym("!="), [sym("val->i64"), sym("out")], [sym("val->i64"), sym("raw")]],
                                        [sym("u<="), [sym("+"), sym("doff"), sym("rb")], sym("roff")],
                                        [sym("u<="), [sym("+"), sym("roff"), sym("rb")], sym("doff")]
                                    ],
                                    [
                                        sym("progn"),
                                        [sym("memcpy"), [sym("i64->ptr"), sym("dp")], [sym("i64->ptr"), sym("rp")], sym("rb")],
                                        [sym("set!"), sym("done"), sym("rb")]
                                    ]
                                ]
                            ],
                            [
                                sym("let*"),
                                [
                                    [
                                        sym("disj"),
                                        sym("i64"),
                                        [
                                            sym("if"),
                                            [
                                                sym("or"),
                                                [sym("=="), sym("rtg"), 2],
                                                [sym("!="), [sym("val->i64"), sym("out")], [sym("val->i64"), sym("raw")]],
                                                [sym("u<="), [sym("+"), sym("doff"), sym("rb")], sym("roff")],
                                                [sym("u<="), [sym("+"), sym("roff"), sym("rb")], sym("doff")]
                                            ],
                                            4096,
                                            0
                                        ]
                                    ],
                                    [
                                        sym("fb"),
                                        sym("i64"),
                                        [sym("or"), sym("flt"), [sym("or"), [sym("shl"), sym("bpp"), 4], sym("disj")]]
                                    ]
                                ],
                                [
                                    sym("impl"),
                                    [
                                        sym("wasm32"),
                                        [
                                            sym("if"),
                                            [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 1], 0],
                                            [
                                                sym("let"),
                                                [
                                                    [
                                                        sym("hd"),
                                                        sym("i64"),
                                                        [
                                                            sym("call"),
                                                            "rt_r5_png_unfilter_hw",
                                                            [sym("or"), sym("fb"), 256],
                                                            sym("dp"),
                                                            sym("rp"),
                                                            sym("pp"),
                                                            sym("rb")
                                                        ]
                                                    ]
                                                ],
                                                [sym("if"), [sym(">"), sym("hd"), 0], [sym("set!"), sym("done"), sym("hd")]]
                                            ]
                                        ]
                                    ],
                                    [sym("windows"), [sym("progn")]],
                                    [
                                        sym("aarch64"),
                                        [
                                            sym("if"),
                                            [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 4], 0],
                                            [
                                                sym("let"),
                                                [
                                                    [
                                                        sym("hd"),
                                                        sym("i64"),
                                                        [
                                                            sym("call"),
                                                            "rt_r5_png_unfilter_hw",
                                                            [sym("or"), sym("fb"), 256],
                                                            sym("dp"),
                                                            sym("rp"),
                                                            sym("pp"),
                                                            sym("rb")
                                                        ]
                                                    ]
                                                ],
                                                [sym("if"), [sym(">"), sym("hd"), 0], [sym("set!"), sym("done"), sym("hd")]]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("portable"),
                                        [
                                            sym("let"),
                                            [[sym("fl"), sym("i64"), [sym("call"), "rt_w1f_media_hw_flags"]]],
                                            [
                                                sym("if"),
                                                [sym("!="), [sym("and"), sym("fl"), 12], 0],
                                                [
                                                    sym("let*"),
                                                    [
                                                        [sym("hm"), sym("i64"), [sym("if"), [sym("!="), [sym("and"), sym("fl"), 4], 0], 2, 1]],
                                                        [
                                                            sym("hd"),
                                                            sym("i64"),
                                                            [
                                                                sym("call"),
                                                                "rt_r5_png_unfilter_hw",
                                                                [sym("or"), sym("fb"), [sym("shl"), sym("hm"), 8]],
                                                                sym("dp"),
                                                                sym("rp"),
                                                                sym("pp"),
                                                                sym("rb")
                                                            ]
                                                        ]
                                                    ],
                                                    [sym("if"), [sym(">"), sym("hd"), 0], [sym("set!"), sym("done"), sym("hd")]]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("<"), sym("done"), sym("rb")],
                            [
                                sym("call-void"),
                                "rt_w1r5_png_unfilter_sw",
                                sym("flt"),
                                sym("bpp"),
                                sym("dp"),
                                sym("rp"),
                                sym("pp"),
                                sym("rb"),
                                sym("done")
                            ]
                        ],
                        [sym("ret"), sym("out")]
                    ]
                ]
            ]
        ]
    ]

# General fallback R5 dispatcher (used only when flt is unknown at compile time or via `apply`).
# local
def xa_air_rt_w1r5_png_routine():
    return [
        sym("routine"),
        "rt_w1r5_png_unfilter",
        [
            [sym("flt_v"), sym("val")],
            [sym("bpp_v"), sym("val")],
            [sym("dst"), sym("val")],
            [sym("doff_v"), sym("val")],
            [sym("raw"), sym("val")],
            [sym("roff_v"), sym("val")],
            [sym("prev"), sym("val")],
            [sym("poff_v"), sym("val")],
            [sym("rb_v"), sym("val")],
            [sym("affine"), sym("i64")]
        ],
        sym("->"),
        [sym("val")],
        [sym("attrs"), sym("noguard")],
        [
            sym("if"),
            [
                sym("and"),
                [sym("=="), [sym("and"), [sym("val->i64"), sym("flt_v")], 7], 0],
                [sym("u>"), [sym("sar"), [sym("val->i64"), sym("flt_v")], 3], 6]
            ],
            [
                sym("let"),
                [[sym("f0"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("flt_v")], 3]]],
                [
                    sym("if"),
                    [sym("=="), sym("f0"), 13],
                    [
                        sym("tailcall"),
                        "rt_w1r5_inflate_ext",
                        sym("flt_v"),
                        sym("bpp_v"),
                        sym("dst"),
                        sym("doff_v"),
                        sym("raw"),
                        sym("roff_v"),
                        sym("prev"),
                        sym("poff_v"),
                        sym("rb_v"),
                        sym("affine")
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("f0"), 14],
                        [
                            sym("tailcall"),
                            "rt_w1r5_jpeg_emit_ext",
                            sym("flt_v"),
                            sym("bpp_v"),
                            sym("dst"),
                            sym("doff_v"),
                            sym("raw"),
                            sym("roff_v"),
                            sym("prev"),
                            sym("poff_v"),
                            sym("rb_v"),
                            sym("affine")
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("f0"), 15],
                            [
                                sym("tailcall"),
                                "rt_w1r5_jpeg_enc_row_ext",
                                sym("flt_v"),
                                sym("bpp_v"),
                                sym("dst"),
                                sym("doff_v"),
                                sym("raw"),
                                sym("roff_v"),
                                sym("prev"),
                                sym("poff_v"),
                                sym("rb_v"),
                                sym("affine")
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("f0"), 16],
                                [
                                    sym("tailcall"),
                                    "rt_w1r5_jpeg_dec_ext",
                                    sym("flt_v"),
                                    sym("bpp_v"),
                                    sym("dst"),
                                    sym("doff_v"),
                                    sym("raw"),
                                    sym("roff_v"),
                                    sym("prev"),
                                    sym("poff_v"),
                                    sym("rb_v"),
                                    sym("affine")
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), sym("f0"), 17],
                                    [
                                        sym("tailcall"),
                                        "rt_w1r5_vp8l_dec_ext",
                                        sym("flt_v"),
                                        sym("bpp_v"),
                                        sym("dst"),
                                        sym("doff_v"),
                                        sym("raw"),
                                        sym("roff_v"),
                                        sym("prev"),
                                        sym("poff_v"),
                                        sym("rb_v"),
                                        sym("affine")
                                    ],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("f0"), 18],
                                        [
                                            sym("tailcall"),
                                            "rt_w1r5_vp8l_xform_u8_ext",
                                            sym("flt_v"),
                                            sym("bpp_v"),
                                            sym("dst"),
                                            sym("doff_v"),
                                            sym("raw"),
                                            sym("roff_v"),
                                            sym("prev"),
                                            sym("poff_v"),
                                            sym("rb_v"),
                                            sym("affine")
                                        ],
                                        [
                                            sym("if"),
                                            [sym("=="), sym("f0"), 19],
                                            [
                                                sym("tailcall"),
                                                "rt_w1r5_jpeg_prog_ext",
                                                sym("flt_v"),
                                                sym("bpp_v"),
                                                sym("dst"),
                                                sym("doff_v"),
                                                sym("raw"),
                                                sym("roff_v"),
                                                sym("prev"),
                                                sym("poff_v"),
                                                sym("rb_v"),
                                                sym("affine")
                                            ],
                                            [
                                                sym("if"),
                                                [sym("=="), sym("f0"), 20],
                                                [
                                                    sym("tailcall"),
                                                    "rt_w1r5_vp8_ext",
                                                    sym("flt_v"),
                                                    sym("bpp_v"),
                                                    sym("dst"),
                                                    sym("doff_v"),
                                                    sym("raw"),
                                                    sym("roff_v"),
                                                    sym("prev"),
                                                    sym("poff_v"),
                                                    sym("rb_v"),
                                                    sym("affine")
                                                ],
                                                [
                                                    sym("if"),
                                                    [sym("and"), [sym(">="), sym("f0"), 9], [sym("<="), sym("f0"), 11]],
                                                    [
                                                        sym("tailcall"),
                                                        "rt_w1r5_color_ext",
                                                        sym("flt_v"),
                                                        sym("bpp_v"),
                                                        sym("dst"),
                                                        sym("doff_v"),
                                                        sym("raw"),
                                                        sym("roff_v"),
                                                        sym("prev"),
                                                        sym("poff_v"),
                                                        sym("rb_v"),
                                                        sym("affine")
                                                    ],
                                                    [
                                                        sym("tailcall"),
                                                        "rt_w1r5_media_ext",
                                                        sym("flt_v"),
                                                        sym("bpp_v"),
                                                        sym("dst"),
                                                        sym("doff_v"),
                                                        sym("raw"),
                                                        sym("roff_v"),
                                                        sym("prev"),
                                                        sym("poff_v"),
                                                        sym("rb_v"),
                                                        sym("affine")
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("tailcall"),
            "rt_w1r5_png_core",
            sym("flt_v"),
            sym("bpp_v"),
            sym("dst"),
            sym("doff_v"),
            sym("raw"),
            sym("roff_v"),
            sym("prev"),
            sym("poff_v"),
            sym("rb_v"),
            sym("affine")
        ]
    ]

# Portable helper: byte-wise floor average of two packed u32 ARGB words.
# local
def xa_air_rt_w1r5_vp8l_avg2_routine():
    return [
        sym("routine"),
        "rt_w1r5_vp8l_avg2",
        [[sym("a"), sym("i64")], [sym("b"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [
            sym("ret"),
            [
                sym("+"),
                [sym("and"), sym("a"), sym("b")],
                [sym("and"), [sym("shr"), [sym("xor"), sym("a"), sym("b")], 1], 2139062143]
            ]
        ]
    ]

# Portable helper: byte-wise modular add of two packed u32 ARGB words.
# local
def xa_air_rt_w1r5_vp8l_add_routine():
    return [
        sym("routine"),
        "rt_w1r5_vp8l_add",
        [[sym("a"), sym("i64")], [sym("b"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [
            sym("ret"),
            [
                sym("and"),
                [
                    sym("xor"),
                    [sym("+"), [sym("and"), sym("a"), 2139062143], [sym("and"), sym("b"), 2139062143]],
                    [sym("and"), [sym("xor"), sym("a"), sym("b")], 2155905152]
                ],
                4294967295
            ]
        ]
    ]

# Portable helper: sum of absolute channel differences between two packed u32 ARGB words.
# local
def xa_air_rt_w1r5_vp8l_sad_routine():
    return [
        sym("routine"),
        "rt_w1r5_vp8l_sad",
        [[sym("a"), sym("i64")], [sym("b"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [
            sym("let*"),
            [
                [sym("d0"), sym("i64"), [sym("-"), [sym("and"), sym("a"), 255], [sym("and"), sym("b"), 255]]],
                [
                    sym("d1"),
                    sym("i64"),
                    [
                        sym("-"),
                        [sym("and"), [sym("shr"), sym("a"), 8], 255],
                        [sym("and"), [sym("shr"), sym("b"), 8], 255]
                    ]
                ],
                [
                    sym("d2"),
                    sym("i64"),
                    [
                        sym("-"),
                        [sym("and"), [sym("shr"), sym("a"), 16], 255],
                        [sym("and"), [sym("shr"), sym("b"), 16], 255]
                    ]
                ],
                [
                    sym("d3"),
                    sym("i64"),
                    [
                        sym("-"),
                        [sym("and"), [sym("shr"), sym("a"), 24], 255],
                        [sym("and"), [sym("shr"), sym("b"), 24], 255]
                    ]
                ],
                [sym("s0"), sym("i64"), [sym("if"), [sym("<"), sym("d0"), 0], [sym("-"), 0, sym("d0")], sym("d0")]],
                [sym("s1"), sym("i64"), [sym("if"), [sym("<"), sym("d1"), 0], [sym("-"), 0, sym("d1")], sym("d1")]],
                [sym("s2"), sym("i64"), [sym("if"), [sym("<"), sym("d2"), 0], [sym("-"), 0, sym("d2")], sym("d2")]],
                [sym("s3"), sym("i64"), [sym("if"), [sym("<"), sym("d3"), 0], [sym("-"), 0, sym("d3")], sym("d3")]]
            ],
            [sym("ret"), [sym("+"), [sym("+"), sym("s0"), sym("s1")], [sym("+"), sym("s2"), sym("s3")]]]
        ]
    ]

# Portable helper: ClampAddSubtractFull (mode 12) or ClampAddSubtractHalf (mode 13) per channel.
# local
def xa_air_rt_w1r5_vp8l_clamp_routine():
    return [
        sym("routine"),
        "rt_w1r5_vp8l_clamp",
        [
            [sym("mode"), sym("i64")],
            [sym("l"), sym("i64")],
            [sym("tp"), sym("i64")],
            [sym("tl"), sym("i64")]
        ],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [
            sym("let"),
            [[sym("out"), sym("i64"), 0], [sym("sh"), sym("i64"), 0]],
            [
                sym("while"),
                [sym("<"), sym("sh"), 32],
                [
                    sym("let*"),
                    [
                        [sym("lc"), sym("i64"), [sym("and"), [sym("shr"), sym("l"), sym("sh")], 255]],
                        [sym("tc"), sym("i64"), [sym("and"), [sym("shr"), sym("tp"), sym("sh")], 255]],
                        [sym("tlc"), sym("i64"), [sym("and"), [sym("shr"), sym("tl"), sym("sh")], 255]],
                        [sym("v"), sym("i64"), 0]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("mode"), 12],
                        [sym("set!"), sym("v"), [sym("-"), [sym("+"), sym("lc"), sym("tc")], sym("tlc")]],
                        [
                            sym("let*"),
                            [
                                [sym("av"), sym("i64"), [sym("shr"), [sym("+"), sym("lc"), sym("tc")], 1]],
                                [sym("df"), sym("i64"), [sym("-"), sym("av"), sym("tlc")]],
                                [
                                    sym("tr"),
                                    sym("i64"),
                                    [
                                        sym("if"),
                                        [sym("<"), sym("df"), 0],
                                        [sym("-"), 0, [sym("shr"), [sym("-"), 0, sym("df")], 1]],
                                        [sym("shr"), sym("df"), 1]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("v"), [sym("+"), sym("av"), sym("tr")]]
                        ]
                    ],
                    [sym("if"), [sym("<"), sym("v"), 0], [sym("set!"), sym("v"), 0]],
                    [sym("if"), [sym(">"), sym("v"), 255], [sym("set!"), sym("v"), 255]],
                    [sym("set!"), sym("out"), [sym("or"), sym("out"), [sym("shl"), sym("v"), sym("sh")]]]
                ],
                [sym("set!"), sym("sh"), [sym("+"), sym("sh"), 8]]
            ],
            [sym("ret"), sym("out")]
        ]
    ]

# Portable exact scalar VP8L inverse transform (op 0..14) on live LE 0xAARRGGBB i32-vec payload.
# local
def xa_air_rt_w1r5_vp8l_sw_routine():
    return [
        sym("routine"),
        "rt_w1r5_vp8l_xform_sw",
        [[sym("op"), sym("i64")], [sym("dp"), sym("i64")], [sym("pp"), sym("i64")], [sym("px"), sym("i64")]],
        sym("->"),
        None,
        [sym("attrs"), sym("noguard")],
        [
            sym("let"),
            [[sym("i"), sym("i64"), 0]],
            [
                sym("if"),
                [sym("=="), sym("op"), 0],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("px")],
                    [
                        sym("let*"),
                        [
                            [sym("off"), sym("i64"), [sym("shl"), sym("i"), 2]],
                            [
                                sym("w"),
                                sym("i64"),
                                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("dp")], sym("off")]]
                            ],
                            [sym("g"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), 8], 255]],
                            [sym("b"), sym("i64"), [sym("and"), [sym("+"), [sym("and"), sym("w"), 255], sym("g")], 255]],
                            [
                                sym("r"),
                                sym("i64"),
                                [sym("and"), [sym("+"), [sym("and"), [sym("shr"), sym("w"), 16], 255], sym("g")], 255]
                            ],
                            [
                                sym("nw"),
                                sym("i64"),
                                [sym("or"), [sym("and"), sym("w"), 4278255360], [sym("or"), sym("b"), [sym("shl"), sym("r"), 16]]]
                            ]
                        ],
                        [
                            sym("store"),
                            sym("i32"),
                            [sym("i64->ptr"), sym("dp")],
                            sym("off"),
                            [sym("trunc"), sym("i32"), sym("nw")]
                        ]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("op"), 14],
                    [
                        sym("let*"),
                        [
                            [
                                sym("k"),
                                sym("i64"),
                                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pp")], 0]]
                            ],
                            [sym("g2r"), sym("i64"), [sym("sar"), [sym("shl"), [sym("and"), sym("k"), 255], 56], 56]],
                            [
                                sym("g2b"),
                                sym("i64"),
                                [sym("sar"), [sym("shl"), [sym("and"), [sym("shr"), sym("k"), 8], 255], 56], 56]
                            ],
                            [
                                sym("r2b"),
                                sym("i64"),
                                [sym("sar"), [sym("shl"), [sym("and"), [sym("shr"), sym("k"), 16], 255], 56], 56]
                            ]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("i"), sym("px")],
                            [
                                sym("let*"),
                                [
                                    [sym("off"), sym("i64"), [sym("shl"), sym("i"), 2]],
                                    [
                                        sym("w"),
                                        sym("i64"),
                                        [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("dp")], sym("off")]]
                                    ],
                                    [
                                        sym("gs"),
                                        sym("i64"),
                                        [sym("sar"), [sym("shl"), [sym("and"), [sym("shr"), sym("w"), 8], 255], 56], 56]
                                    ],
                                    [
                                        sym("r"),
                                        sym("i64"),
                                        [
                                            sym("and"),
                                            [
                                                sym("+"),
                                                [sym("and"), [sym("shr"), sym("w"), 16], 255],
                                                [sym("sar"), [sym("*"), sym("g2r"), sym("gs")], 5]
                                            ],
                                            255
                                        ]
                                    ],
                                    [sym("rs"), sym("i64"), [sym("sar"), [sym("shl"), sym("r"), 56], 56]],
                                    [
                                        sym("b"),
                                        sym("i64"),
                                        [
                                            sym("and"),
                                            [
                                                sym("+"),
                                                [sym("and"), sym("w"), 255],
                                                [
                                                    sym("+"),
                                                    [sym("sar"), [sym("*"), sym("g2b"), sym("gs")], 5],
                                                    [sym("sar"), [sym("*"), sym("r2b"), sym("rs")], 5]
                                                ]
                                            ],
                                            255
                                        ]
                                    ],
                                    [
                                        sym("nw"),
                                        sym("i64"),
                                        [sym("or"), [sym("and"), sym("w"), 4278255360], [sym("or"), sym("b"), [sym("shl"), sym("r"), 16]]]
                                    ]
                                ],
                                [
                                    sym("store"),
                                    sym("i32"),
                                    [sym("i64->ptr"), sym("dp")],
                                    sym("off"),
                                    [sym("trunc"), sym("i32"), sym("nw")]
                                ]
                            ],
                            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                        ]
                    ],
                    [
                        sym("while"),
                        [sym("<"), sym("i"), sym("px")],
                        [
                            sym("let*"),
                            [
                                [sym("off"), sym("i64"), [sym("shl"), sym("i"), 2]],
                                [
                                    sym("res"),
                                    sym("i64"),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("dp")], sym("off")]]
                                ],
                                [sym("p"), sym("i64"), 0]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("op"), 1],
                                [
                                    sym("set!"),
                                    sym("p"),
                                    [
                                        sym("zext"),
                                        sym("i64"),
                                        [sym("load"), sym("i32"), [sym("i64->ptr"), sym("dp")], [sym("-"), sym("off"), 4]]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), sym("op"), 2],
                                    [
                                        sym("set!"),
                                        sym("p"),
                                        [
                                            sym("zext"),
                                            sym("i64"),
                                            [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pp")], [sym("+"), sym("off"), 4]]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("op"), 3],
                                        [
                                            sym("set!"),
                                            sym("p"),
                                            [
                                                sym("zext"),
                                                sym("i64"),
                                                [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pp")], [sym("+"), sym("off"), 8]]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("=="), sym("op"), 4],
                                            [
                                                sym("set!"),
                                                sym("p"),
                                                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pp")], sym("off")]]
                                            ],
                                            [
                                                sym("if"),
                                                [sym("=="), sym("op"), 5],
                                                [
                                                    sym("let"),
                                                    [
                                                        [
                                                            sym("l"),
                                                            sym("i64"),
                                                            [
                                                                sym("zext"),
                                                                sym("i64"),
                                                                [sym("load"), sym("i32"), [sym("i64->ptr"), sym("dp")], [sym("-"), sym("off"), 4]]
                                                            ]
                                                        ],
                                                        [
                                                            sym("tp"),
                                                            sym("i64"),
                                                            [
                                                                sym("zext"),
                                                                sym("i64"),
                                                                [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pp")], [sym("+"), sym("off"), 4]]
                                                            ]
                                                        ],
                                                        [
                                                            sym("tr"),
                                                            sym("i64"),
                                                            [
                                                                sym("zext"),
                                                                sym("i64"),
                                                                [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pp")], [sym("+"), sym("off"), 8]]
                                                            ]
                                                        ]
                                                    ],
                                                    [
                                                        sym("set!"),
                                                        sym("p"),
                                                        [
                                                            sym("call"),
                                                            "rt_w1r5_vp8l_avg2",
                                                            [sym("call"), "rt_w1r5_vp8l_avg2", sym("l"), sym("tr")],
                                                            sym("tp")
                                                        ]
                                                    ]
                                                ],
                                                [
                                                    sym("if"),
                                                    [sym("=="), sym("op"), 6],
                                                    [
                                                        sym("set!"),
                                                        sym("p"),
                                                        [
                                                            sym("call"),
                                                            "rt_w1r5_vp8l_avg2",
                                                            [
                                                                sym("zext"),
                                                                sym("i64"),
                                                                [sym("load"), sym("i32"), [sym("i64->ptr"), sym("dp")], [sym("-"), sym("off"), 4]]
                                                            ],
                                                            [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pp")], sym("off")]]
                                                        ]
                                                    ],
                                                    [
                                                        sym("if"),
                                                        [sym("=="), sym("op"), 7],
                                                        [
                                                            sym("set!"),
                                                            sym("p"),
                                                            [
                                                                sym("call"),
                                                                "rt_w1r5_vp8l_avg2",
                                                                [
                                                                    sym("zext"),
                                                                    sym("i64"),
                                                                    [sym("load"), sym("i32"), [sym("i64->ptr"), sym("dp")], [sym("-"), sym("off"), 4]]
                                                                ],
                                                                [
                                                                    sym("zext"),
                                                                    sym("i64"),
                                                                    [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pp")], [sym("+"), sym("off"), 4]]
                                                                ]
                                                            ]
                                                        ],
                                                        [
                                                            sym("if"),
                                                            [sym("=="), sym("op"), 8],
                                                            [
                                                                sym("set!"),
                                                                sym("p"),
                                                                [
                                                                    sym("call"),
                                                                    "rt_w1r5_vp8l_avg2",
                                                                    [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pp")], sym("off")]],
                                                                    [
                                                                        sym("zext"),
                                                                        sym("i64"),
                                                                        [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pp")], [sym("+"), sym("off"), 4]]
                                                                    ]
                                                                ]
                                                            ],
                                                            [
                                                                sym("if"),
                                                                [sym("=="), sym("op"), 9],
                                                                [
                                                                    sym("set!"),
                                                                    sym("p"),
                                                                    [
                                                                        sym("call"),
                                                                        "rt_w1r5_vp8l_avg2",
                                                                        [
                                                                            sym("zext"),
                                                                            sym("i64"),
                                                                            [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pp")], [sym("+"), sym("off"), 4]]
                                                                        ],
                                                                        [
                                                                            sym("zext"),
                                                                            sym("i64"),
                                                                            [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pp")], [sym("+"), sym("off"), 8]]
                                                                        ]
                                                                    ]
                                                                ],
                                                                [
                                                                    sym("if"),
                                                                    [sym("=="), sym("op"), 10],
                                                                    [
                                                                        sym("let"),
                                                                        [
                                                                            [
                                                                                sym("a1"),
                                                                                sym("i64"),
                                                                                [
                                                                                    sym("call"),
                                                                                    "rt_w1r5_vp8l_avg2",
                                                                                    [
                                                                                        sym("zext"),
                                                                                        sym("i64"),
                                                                                        [sym("load"), sym("i32"), [sym("i64->ptr"), sym("dp")], [sym("-"), sym("off"), 4]]
                                                                                    ],
                                                                                    [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pp")], sym("off")]]
                                                                                ]
                                                                            ],
                                                                            [
                                                                                sym("a2"),
                                                                                sym("i64"),
                                                                                [
                                                                                    sym("call"),
                                                                                    "rt_w1r5_vp8l_avg2",
                                                                                    [
                                                                                        sym("zext"),
                                                                                        sym("i64"),
                                                                                        [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pp")], [sym("+"), sym("off"), 4]]
                                                                                    ],
                                                                                    [
                                                                                        sym("zext"),
                                                                                        sym("i64"),
                                                                                        [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pp")], [sym("+"), sym("off"), 8]]
                                                                                    ]
                                                                                ]
                                                                            ]
                                                                        ],
                                                                        [sym("set!"), sym("p"), [sym("call"), "rt_w1r5_vp8l_avg2", sym("a1"), sym("a2")]]
                                                                    ],
                                                                    [
                                                                        sym("if"),
                                                                        [sym("=="), sym("op"), 11],
                                                                        [
                                                                            sym("let*"),
                                                                            [
                                                                                [
                                                                                    sym("l"),
                                                                                    sym("i64"),
                                                                                    [
                                                                                        sym("zext"),
                                                                                        sym("i64"),
                                                                                        [sym("load"), sym("i32"), [sym("i64->ptr"), sym("dp")], [sym("-"), sym("off"), 4]]
                                                                                    ]
                                                                                ],
                                                                                [
                                                                                    sym("tl"),
                                                                                    sym("i64"),
                                                                                    [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pp")], sym("off")]]
                                                                                ],
                                                                                [
                                                                                    sym("tp"),
                                                                                    sym("i64"),
                                                                                    [
                                                                                        sym("zext"),
                                                                                        sym("i64"),
                                                                                        [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pp")], [sym("+"), sym("off"), 4]]
                                                                                    ]
                                                                                ],
                                                                                [sym("pl"), sym("i64"), [sym("call"), "rt_w1r5_vp8l_sad", sym("tp"), sym("tl")]],
                                                                                [sym("pt"), sym("i64"), [sym("call"), "rt_w1r5_vp8l_sad", sym("l"), sym("tl")]]
                                                                            ],
                                                                            [sym("set!"), sym("p"), [sym("if"), [sym("<"), sym("pl"), sym("pt")], sym("l"), sym("tp")]]
                                                                        ],
                                                                        [
                                                                            sym("let"),
                                                                            [
                                                                                [
                                                                                    sym("l"),
                                                                                    sym("i64"),
                                                                                    [
                                                                                        sym("zext"),
                                                                                        sym("i64"),
                                                                                        [sym("load"), sym("i32"), [sym("i64->ptr"), sym("dp")], [sym("-"), sym("off"), 4]]
                                                                                    ]
                                                                                ],
                                                                                [
                                                                                    sym("tl"),
                                                                                    sym("i64"),
                                                                                    [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pp")], sym("off")]]
                                                                                ],
                                                                                [
                                                                                    sym("tp"),
                                                                                    sym("i64"),
                                                                                    [
                                                                                        sym("zext"),
                                                                                        sym("i64"),
                                                                                        [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pp")], [sym("+"), sym("off"), 4]]
                                                                                    ]
                                                                                ]
                                                                            ],
                                                                            [
                                                                                sym("set!"),
                                                                                sym("p"),
                                                                                [sym("call"), "rt_w1r5_vp8l_clamp", sym("op"), sym("l"), sym("tp"), sym("tl")]
                                                                            ]
                                                                        ]
                                                                    ]
                                                                ]
                                                            ]
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                sym("store"),
                                sym("i32"),
                                [sym("i64->ptr"), sym("dp")],
                                sym("off"),
                                [sym("trunc"), sym("i32"), [sym("call"), "rt_w1r5_vp8l_add", sym("res"), sym("p")]]
                            ]
                        ],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                    ]
                ]
            ]
        ]
    ]

# Checked VP8L inverse transform entrypoint: validates tags, wrap-free bounds, aliasing, fuel, and dispatches HW.
# local
def xa_air_rt_w1r5_vp8l_routine():
    return [
        sym("routine"),
        "rt_w1r5_vp8l_xform",
        [
            [sym("op_v"), sym("val")],
            [sym("dst"), sym("val")],
            [sym("doff_v"), sym("val")],
            [sym("prev"), sym("val")],
            [sym("poff_v"), sym("val")],
            [sym("px_v"), sym("val")],
            [sym("affine"), sym("i64")]
        ],
        sym("->"),
        [sym("val")],
        [
            sym("let"),
            [
                [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]],
                [sym("pw"), sym("i64"), [sym("val->i64"), sym("prev")]]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("and"), sym("dw"), 7], 5],
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], -5], 248], 184]
                ],
                [sym("tailcall"), "rt_w1d_err_not_i32v_val", sym("dw")]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("and"), sym("pw"), 7], 5],
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw")], -5], 248], 184]
                ],
                [sym("tailcall"), "rt_w1d_err_not_i32v_val", sym("pw")]
            ],
            [
                sym("if"),
                [sym("!="), [sym("and"), [sym("val->i64"), sym("op_v")], 7], 0],
                [sym("tailcall"), "rt_w1d_err_not_num_val"]
            ],
            [
                sym("if"),
                [
                    sym("!="),
                    [
                        sym("and"),
                        [
                            sym("or"),
                            [sym("val->i64"), sym("doff_v")],
                            [sym("or"), [sym("val->i64"), sym("poff_v")], [sym("val->i64"), sym("px_v")]]
                        ],
                        7
                    ],
                    0
                ],
                [sym("tailcall"), "rt_prim_oob_val"]
            ],
            [
                sym("let*"),
                [
                    [sym("op"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("op_v")], 3]],
                    [sym("doff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("doff_v")], 3]],
                    [sym("poff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("poff_v")], 3]],
                    [sym("px"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("px_v")], 3]],
                    [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3]],
                    [sym("plen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw")], 3]],
                    [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("u>"), sym("op"), 14],
                        [sym("u>"), sym("doff"), sym("dlen")],
                        [sym("u>"), sym("px"), [sym("-"), sym("dlen"), sym("doff")]],
                        [sym("u>"), sym("poff"), sym("plen")]
                    ],
                    [sym("tailcall"), "rt_prim_oob_val"]
                ],
                [sym("if"), [sym("=="), sym("px"), 0], [sym("ret"), sym("dst")]],
                [
                    sym("let"),
                    [
                        [
                            sym("rd_l"),
                            sym("i64"),
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [sym("=="), sym("op"), 1],
                                    [sym("=="), sym("op"), 5],
                                    [sym("=="), sym("op"), 6],
                                    [sym("=="), sym("op"), 7],
                                    [sym("=="), sym("op"), 10],
                                    [sym("=="), sym("op"), 11],
                                    [sym("=="), sym("op"), 12],
                                    [sym("=="), sym("op"), 13]
                                ],
                                1,
                                0
                            ]
                        ],
                        [sym("pspan"), sym("i64"), 0]
                    ],
                    [
                        sym("if"),
                        [sym("and"), [sym("!="), sym("rd_l"), 0], [sym("<"), sym("doff"), 1]],
                        [sym("tailcall"), "rt_prim_oob_val"]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("op"), 14],
                        [
                            sym("progn"),
                            [sym("if"), [sym("u>="), sym("poff"), sym("plen")], [sym("tailcall"), "rt_prim_oob_val"]],
                            [sym("set!"), sym("pspan"), 1]
                        ],
                        [
                            sym("if"),
                            [sym("or"), [sym("=="), sym("op"), 4], [sym("=="), sym("op"), 6]],
                            [
                                sym("progn"),
                                [
                                    sym("if"),
                                    [sym("u>"), sym("px"), [sym("-"), sym("plen"), sym("poff")]],
                                    [sym("tailcall"), "rt_prim_oob_val"]
                                ],
                                [sym("set!"), sym("pspan"), sym("px")]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [sym("=="), sym("op"), 2],
                                    [sym("=="), sym("op"), 7],
                                    [sym("=="), sym("op"), 8],
                                    [sym("=="), sym("op"), 11],
                                    [sym("=="), sym("op"), 12],
                                    [sym("=="), sym("op"), 13]
                                ],
                                [
                                    sym("progn"),
                                    [
                                        sym("if"),
                                        [
                                            sym("or"),
                                            [sym("u>="), sym("poff"), sym("plen")],
                                            [sym("u>"), sym("px"), [sym("-"), [sym("-"), sym("plen"), sym("poff")], 1]]
                                        ],
                                        [sym("tailcall"), "rt_prim_oob_val"]
                                    ],
                                    [sym("set!"), sym("pspan"), [sym("+"), sym("px"), 1]]
                                ],
                                [
                                    sym("if"),
                                    [
                                        sym("or"),
                                        [sym("=="), sym("op"), 3],
                                        [sym("=="), sym("op"), 5],
                                        [sym("=="), sym("op"), 9],
                                        [sym("=="), sym("op"), 10]
                                    ],
                                    [
                                        sym("progn"),
                                        [
                                            sym("if"),
                                            [
                                                sym("or"),
                                                [sym("<"), sym("plen"), 2],
                                                [sym("u>"), sym("poff"), [sym("-"), sym("plen"), 2]],
                                                [sym("u>"), sym("px"), [sym("-"), [sym("-"), sym("plen"), 2], sym("poff")]]
                                            ],
                                            [sym("tailcall"), "rt_prim_oob_val"]
                                        ],
                                        [sym("set!"), sym("pspan"), [sym("+"), sym("px"), 2]]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("sb"), 2],
                        [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1, [sym("shr"), sym("px"), 4]]]
                    ],
                    [
                        sym("let*"),
                        [
                            [
                                sym("p_ov"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym(">"), sym("pspan"), 0],
                                        [sym("=="), sym("dw"), sym("pw")],
                                        [
                                            sym("or"),
                                            [
                                                sym("and"),
                                                [sym("u<"), sym("poff"), sym("doff")],
                                                [sym("u<"), [sym("-"), sym("doff"), sym("poff")], sym("pspan")]
                                            ],
                                            [
                                                sym("and"),
                                                [sym("u<="), sym("doff"), sym("poff")],
                                                [sym("u<"), [sym("-"), sym("poff"), sym("doff")], sym("px")]
                                            ]
                                        ]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            [
                                sym("in_p"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("!="), sym("affine"), 0],
                                        [sym("!="), sym("sb"), 2],
                                        [sym("=="), sym("p_ov"), 0],
                                        [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), sym("dw"), 5]], 1]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            [
                                sym("out"),
                                sym("val"),
                                [
                                    sym("if"),
                                    [sym("!="), sym("in_p"), 0],
                                    sym("dst"),
                                    [sym("call"), "rt_w1f_clone_i32v", sym("dst"), sym("dlen"), sym("sb")]
                                ]
                            ],
                            [
                                sym("dp"),
                                sym("i64"),
                                [sym("+"), [sym("+"), [sym("val->i64"), sym("out")], 11], [sym("shl"), sym("doff"), 2]]
                            ],
                            [
                                sym("pp"),
                                sym("i64"),
                                [sym("+"), [sym("+"), [sym("val->i64"), sym("prev")], 11], [sym("shl"), sym("poff"), 2]]
                            ],
                            [sym("done"), sym("i64"), 0]
                        ],
                        [
                            sym("impl"),
                            [
                                sym("wasm32"),
                                [
                                    sym("if"),
                                    [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 1], 0],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("hd"),
                                                sym("i64"),
                                                [sym("call"), "rt_r5_vp8l_xform_hw", [sym("or"), sym("op"), 256], sym("dp"), sym("pp"), sym("px")]
                                            ]
                                        ],
                                        [sym("if"), [sym(">"), sym("hd"), 0], [sym("set!"), sym("done"), sym("hd")]]
                                    ]
                                ]
                            ],
                            [sym("windows"), [sym("progn")]],
                            [
                                sym("aarch64"),
                                [
                                    sym("if"),
                                    [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 4], 0],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("hd"),
                                                sym("i64"),
                                                [sym("call"), "rt_r5_vp8l_xform_hw", [sym("or"), sym("op"), 256], sym("dp"), sym("pp"), sym("px")]
                                            ]
                                        ],
                                        [sym("if"), [sym(">"), sym("hd"), 0], [sym("set!"), sym("done"), sym("hd")]]
                                    ]
                                ]
                            ],
                            [
                                sym("portable"),
                                [
                                    sym("let"),
                                    [[sym("fl"), sym("i64"), [sym("call"), "rt_w1f_media_hw_flags"]]],
                                    [
                                        sym("if"),
                                        [sym("!="), [sym("and"), sym("fl"), 12], 0],
                                        [
                                            sym("let*"),
                                            [
                                                [sym("hm"), sym("i64"), [sym("if"), [sym("!="), [sym("and"), sym("fl"), 4], 0], 2, 1]],
                                                [
                                                    sym("hd"),
                                                    sym("i64"),
                                                    [
                                                        sym("call"),
                                                        "rt_r5_vp8l_xform_hw",
                                                        [sym("or"), sym("op"), [sym("shl"), sym("hm"), 8]],
                                                        sym("dp"),
                                                        sym("pp"),
                                                        sym("px")
                                                    ]
                                                ]
                                            ],
                                            [sym("if"), [sym(">"), sym("hd"), 0], [sym("set!"), sym("done"), sym("hd")]]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("<"), sym("done"), sym("px")],
                            [
                                sym("call-void"),
                                "rt_w1r5_vp8l_xform_sw",
                                sym("op"),
                                [sym("+"), sym("dp"), [sym("shl"), sym("done"), 2]],
                                [
                                    sym("if"),
                                    [sym("=="), sym("op"), 14],
                                    sym("pp"),
                                    [sym("+"), sym("pp"), [sym("shl"), sym("done"), 2]]
                                ],
                                [sym("-"), sym("px"), sym("done")]
                            ]
                        ],
                        [sym("ret"), sym("out")]
                    ]
                ]
            ]
        ]
    ]

# Helper: clamp a signed i64 sample to [0, 255].
# local
def xa_air_rt_w1r5_clamp255_routine():
    return [
        sym("routine"),
        "rt_w1r5_clamp255",
        [[sym("v"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [sym("if"), [sym("<"), sym("v"), 0], [sym("ret"), 0]],
        [sym("if"), [sym(">"), sym("v"), 255], [sym("ret"), 255]],
        [sym("ret"), sym("v")]
    ]

# Exact 64-bit scalar Loeffler 8x8 IDCT (Pass 1 cols into stack scratch, Pass 2 rows into packed i32 dst).
# local
def xa_air_rt_w1r5_idct_sw_routine():
    return [
        sym("routine"),
        "rt_w1r5_idct8x8_sw",
        [[sym("dp"), sym("i64")], [sym("stride4"), sym("i64")], [sym("cp"), sym("i64")]],
        sym("->"),
        None,
        [sym("attrs"), sym("noguard")],
        [
            sym("let"),
            [
                [sym("ws"), sym("ptr"), [sym("alloca"), 512]],
                [sym("c"), sym("i64"), 0],
                [sym("r"), sym("i64"), 0]
            ],
            [
                sym("while"),
                [sym("<"), sym("c"), 8],
                [
                    sym("let*"),
                    [
                        [sym("b"), sym("i64"), [sym("shl"), sym("c"), 3]],
                        [sym("d0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cp")], sym("b")]],
                        [
                            sym("d1"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cp")], [sym("+"), sym("b"), 64]]
                        ],
                        [
                            sym("d2"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cp")], [sym("+"), sym("b"), 128]]
                        ],
                        [
                            sym("d3"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cp")], [sym("+"), sym("b"), 192]]
                        ],
                        [
                            sym("d4"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cp")], [sym("+"), sym("b"), 256]]
                        ],
                        [
                            sym("d5"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cp")], [sym("+"), sym("b"), 320]]
                        ],
                        [
                            sym("d6"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cp")], [sym("+"), sym("b"), 384]]
                        ],
                        [
                            sym("d7"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cp")], [sym("+"), sym("b"), 448]]
                        ]
                    ],
                    [
                        sym("if"),
                        [
                            sym("=="),
                            [
                                sym("or"),
                                [sym("or"), [sym("or"), sym("d1"), sym("d2")], [sym("or"), sym("d3"), sym("d4")]],
                                [sym("or"), [sym("or"), sym("d5"), sym("d6")], sym("d7")]
                            ],
                            0
                        ],
                        [
                            sym("let"),
                            [[sym("dc"), sym("i64"), [sym("shl"), sym("d0"), 2]]],
                            [sym("store"), sym("i64"), sym("ws"), sym("b"), sym("dc")],
                            [sym("store"), sym("i64"), sym("ws"), [sym("+"), sym("b"), 64], sym("dc")],
                            [sym("store"), sym("i64"), sym("ws"), [sym("+"), sym("b"), 128], sym("dc")],
                            [sym("store"), sym("i64"), sym("ws"), [sym("+"), sym("b"), 192], sym("dc")],
                            [sym("store"), sym("i64"), sym("ws"), [sym("+"), sym("b"), 256], sym("dc")],
                            [sym("store"), sym("i64"), sym("ws"), [sym("+"), sym("b"), 320], sym("dc")],
                            [sym("store"), sym("i64"), sym("ws"), [sym("+"), sym("b"), 384], sym("dc")],
                            [sym("store"), sym("i64"), sym("ws"), [sym("+"), sym("b"), 448], sym("dc")]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("z1"), sym("i64"), [sym("*"), [sym("+"), sym("d2"), sym("d6")], 4433]],
                                [sym("tmp2"), sym("i64"), [sym("+"), sym("z1"), [sym("*"), sym("d6"), -15137]]],
                                [sym("tmp3"), sym("i64"), [sym("+"), sym("z1"), [sym("*"), sym("d2"), 6270]]],
                                [sym("tmp0"), sym("i64"), [sym("shl"), [sym("+"), sym("d0"), sym("d4")], 13]],
                                [sym("tmp1"), sym("i64"), [sym("shl"), [sym("-"), sym("d0"), sym("d4")], 13]],
                                [sym("t10"), sym("i64"), [sym("+"), sym("tmp0"), sym("tmp3")]],
                                [sym("t13"), sym("i64"), [sym("-"), sym("tmp0"), sym("tmp3")]],
                                [sym("t11"), sym("i64"), [sym("+"), sym("tmp1"), sym("tmp2")]],
                                [sym("t12"), sym("i64"), [sym("-"), sym("tmp1"), sym("tmp2")]],
                                [sym("oz1"), sym("i64"), [sym("+"), sym("d7"), sym("d1")]],
                                [sym("oz2"), sym("i64"), [sym("+"), sym("d5"), sym("d3")]],
                                [sym("oz3"), sym("i64"), [sym("+"), sym("d7"), sym("d3")]],
                                [sym("oz4"), sym("i64"), [sym("+"), sym("d5"), sym("d1")]],
                                [sym("oz5"), sym("i64"), [sym("*"), [sym("+"), sym("oz3"), sym("oz4")], 9633]],
                                [sym("mz1"), sym("i64"), [sym("*"), sym("oz1"), -7373]],
                                [sym("mz2"), sym("i64"), [sym("*"), sym("oz2"), -20995]],
                                [sym("mz3"), sym("i64"), [sym("+"), [sym("*"), sym("oz3"), -16069], sym("oz5")]],
                                [sym("mz4"), sym("i64"), [sym("+"), [sym("*"), sym("oz4"), -3196], sym("oz5")]],
                                [sym("s0"), sym("i64"), [sym("+"), [sym("*"), sym("d7"), 2446], [sym("+"), sym("mz1"), sym("mz3")]]],
                                [
                                    sym("s1"),
                                    sym("i64"),
                                    [sym("+"), [sym("*"), sym("d5"), 16819], [sym("+"), sym("mz2"), sym("mz4")]]
                                ],
                                [
                                    sym("s2"),
                                    sym("i64"),
                                    [sym("+"), [sym("*"), sym("d3"), 25172], [sym("+"), sym("mz2"), sym("mz3")]]
                                ],
                                [
                                    sym("s3"),
                                    sym("i64"),
                                    [sym("+"), [sym("*"), sym("d1"), 12299], [sym("+"), sym("mz1"), sym("mz4")]]
                                ]
                            ],
                            [
                                sym("store"),
                                sym("i64"),
                                sym("ws"),
                                sym("b"),
                                [sym("sar"), [sym("+"), [sym("+"), sym("t10"), sym("s3")], 1024], 11]
                            ],
                            [
                                sym("store"),
                                sym("i64"),
                                sym("ws"),
                                [sym("+"), sym("b"), 64],
                                [sym("sar"), [sym("+"), [sym("+"), sym("t11"), sym("s2")], 1024], 11]
                            ],
                            [
                                sym("store"),
                                sym("i64"),
                                sym("ws"),
                                [sym("+"), sym("b"), 128],
                                [sym("sar"), [sym("+"), [sym("+"), sym("t12"), sym("s1")], 1024], 11]
                            ],
                            [
                                sym("store"),
                                sym("i64"),
                                sym("ws"),
                                [sym("+"), sym("b"), 192],
                                [sym("sar"), [sym("+"), [sym("+"), sym("t13"), sym("s0")], 1024], 11]
                            ],
                            [
                                sym("store"),
                                sym("i64"),
                                sym("ws"),
                                [sym("+"), sym("b"), 256],
                                [sym("sar"), [sym("+"), [sym("-"), sym("t13"), sym("s0")], 1024], 11]
                            ],
                            [
                                sym("store"),
                                sym("i64"),
                                sym("ws"),
                                [sym("+"), sym("b"), 320],
                                [sym("sar"), [sym("+"), [sym("-"), sym("t12"), sym("s1")], 1024], 11]
                            ],
                            [
                                sym("store"),
                                sym("i64"),
                                sym("ws"),
                                [sym("+"), sym("b"), 384],
                                [sym("sar"), [sym("+"), [sym("-"), sym("t11"), sym("s2")], 1024], 11]
                            ],
                            [
                                sym("store"),
                                sym("i64"),
                                sym("ws"),
                                [sym("+"), sym("b"), 448],
                                [sym("sar"), [sym("+"), [sym("-"), sym("t10"), sym("s3")], 1024], 11]
                            ]
                        ]
                    ]
                ],
                [sym("set!"), sym("c"), [sym("+"), sym("c"), 1]]
            ],
            [
                sym("while"),
                [sym("<"), sym("r"), 8],
                [
                    sym("let*"),
                    [
                        [sym("rb"), sym("i64"), [sym("shl"), sym("r"), 6]],
                        [sym("doff"), sym("i64"), [sym("shl"), [sym("*"), sym("r"), sym("stride4")], 2]],
                        [sym("w0"), sym("i64"), [sym("load"), sym("i64"), sym("ws"), sym("rb")]],
                        [sym("w1"), sym("i64"), [sym("load"), sym("i64"), sym("ws"), [sym("+"), sym("rb"), 8]]],
                        [sym("w2"), sym("i64"), [sym("load"), sym("i64"), sym("ws"), [sym("+"), sym("rb"), 16]]],
                        [sym("w3"), sym("i64"), [sym("load"), sym("i64"), sym("ws"), [sym("+"), sym("rb"), 24]]],
                        [sym("w4"), sym("i64"), [sym("load"), sym("i64"), sym("ws"), [sym("+"), sym("rb"), 32]]],
                        [sym("w5"), sym("i64"), [sym("load"), sym("i64"), sym("ws"), [sym("+"), sym("rb"), 40]]],
                        [sym("w6"), sym("i64"), [sym("load"), sym("i64"), sym("ws"), [sym("+"), sym("rb"), 48]]],
                        [sym("w7"), sym("i64"), [sym("load"), sym("i64"), sym("ws"), [sym("+"), sym("rb"), 56]]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("=="),
                            [
                                sym("or"),
                                [sym("or"), [sym("or"), sym("w1"), sym("w2")], [sym("or"), sym("w3"), sym("w4")]],
                                [sym("or"), [sym("or"), sym("w5"), sym("w6")], sym("w7")]
                            ],
                            0
                        ],
                        [
                            sym("let*"),
                            [
                                [
                                    sym("v"),
                                    sym("i64"),
                                    [sym("call"), "rt_w1r5_clamp255", [sym("+"), 128, [sym("sar"), [sym("+"), sym("w0"), 16], 5]]]
                                ],
                                [
                                    sym("pw"),
                                    sym("i64"),
                                    [
                                        sym("or"),
                                        sym("v"),
                                        [
                                            sym("or"),
                                            [sym("shl"), sym("v"), 8],
                                            [sym("or"), [sym("shl"), sym("v"), 16], [sym("shl"), sym("v"), 24]]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                sym("store"),
                                sym("i32"),
                                [sym("i64->ptr"), sym("dp")],
                                sym("doff"),
                                [sym("trunc"), sym("i32"), sym("pw")]
                            ],
                            [
                                sym("store"),
                                sym("i32"),
                                [sym("i64->ptr"), sym("dp")],
                                [sym("+"), sym("doff"), 4],
                                [sym("trunc"), sym("i32"), sym("pw")]
                            ]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("z1"), sym("i64"), [sym("*"), [sym("+"), sym("w2"), sym("w6")], 4433]],
                                [sym("tmp2"), sym("i64"), [sym("+"), sym("z1"), [sym("*"), sym("w6"), -15137]]],
                                [sym("tmp3"), sym("i64"), [sym("+"), sym("z1"), [sym("*"), sym("w2"), 6270]]],
                                [sym("tmp0"), sym("i64"), [sym("shl"), [sym("+"), sym("w0"), sym("w4")], 13]],
                                [sym("tmp1"), sym("i64"), [sym("shl"), [sym("-"), sym("w0"), sym("w4")], 13]],
                                [sym("t10"), sym("i64"), [sym("+"), sym("tmp0"), sym("tmp3")]],
                                [sym("t13"), sym("i64"), [sym("-"), sym("tmp0"), sym("tmp3")]],
                                [sym("t11"), sym("i64"), [sym("+"), sym("tmp1"), sym("tmp2")]],
                                [sym("t12"), sym("i64"), [sym("-"), sym("tmp1"), sym("tmp2")]],
                                [sym("oz1"), sym("i64"), [sym("+"), sym("w7"), sym("w1")]],
                                [sym("oz2"), sym("i64"), [sym("+"), sym("w5"), sym("w3")]],
                                [sym("oz3"), sym("i64"), [sym("+"), sym("w7"), sym("w3")]],
                                [sym("oz4"), sym("i64"), [sym("+"), sym("w5"), sym("w1")]],
                                [sym("oz5"), sym("i64"), [sym("*"), [sym("+"), sym("oz3"), sym("oz4")], 9633]],
                                [sym("mz1"), sym("i64"), [sym("*"), sym("oz1"), -7373]],
                                [sym("mz2"), sym("i64"), [sym("*"), sym("oz2"), -20995]],
                                [sym("mz3"), sym("i64"), [sym("+"), [sym("*"), sym("oz3"), -16069], sym("oz5")]],
                                [sym("mz4"), sym("i64"), [sym("+"), [sym("*"), sym("oz4"), -3196], sym("oz5")]],
                                [sym("s0"), sym("i64"), [sym("+"), [sym("*"), sym("w7"), 2446], [sym("+"), sym("mz1"), sym("mz3")]]],
                                [
                                    sym("s1"),
                                    sym("i64"),
                                    [sym("+"), [sym("*"), sym("w5"), 16819], [sym("+"), sym("mz2"), sym("mz4")]]
                                ],
                                [
                                    sym("s2"),
                                    sym("i64"),
                                    [sym("+"), [sym("*"), sym("w3"), 25172], [sym("+"), sym("mz2"), sym("mz3")]]
                                ],
                                [
                                    sym("s3"),
                                    sym("i64"),
                                    [sym("+"), [sym("*"), sym("w1"), 12299], [sym("+"), sym("mz1"), sym("mz4")]]
                                ],
                                [
                                    sym("p0"),
                                    sym("i64"),
                                    [
                                        sym("call"),
                                        "rt_w1r5_clamp255",
                                        [sym("+"), 128, [sym("sar"), [sym("+"), [sym("+"), sym("t10"), sym("s3")], 131072], 18]]
                                    ]
                                ],
                                [
                                    sym("p1"),
                                    sym("i64"),
                                    [
                                        sym("call"),
                                        "rt_w1r5_clamp255",
                                        [sym("+"), 128, [sym("sar"), [sym("+"), [sym("+"), sym("t11"), sym("s2")], 131072], 18]]
                                    ]
                                ],
                                [
                                    sym("p2"),
                                    sym("i64"),
                                    [
                                        sym("call"),
                                        "rt_w1r5_clamp255",
                                        [sym("+"), 128, [sym("sar"), [sym("+"), [sym("+"), sym("t12"), sym("s1")], 131072], 18]]
                                    ]
                                ],
                                [
                                    sym("p3"),
                                    sym("i64"),
                                    [
                                        sym("call"),
                                        "rt_w1r5_clamp255",
                                        [sym("+"), 128, [sym("sar"), [sym("+"), [sym("+"), sym("t13"), sym("s0")], 131072], 18]]
                                    ]
                                ],
                                [
                                    sym("p4"),
                                    sym("i64"),
                                    [
                                        sym("call"),
                                        "rt_w1r5_clamp255",
                                        [sym("+"), 128, [sym("sar"), [sym("+"), [sym("-"), sym("t13"), sym("s0")], 131072], 18]]
                                    ]
                                ],
                                [
                                    sym("p5"),
                                    sym("i64"),
                                    [
                                        sym("call"),
                                        "rt_w1r5_clamp255",
                                        [sym("+"), 128, [sym("sar"), [sym("+"), [sym("-"), sym("t12"), sym("s1")], 131072], 18]]
                                    ]
                                ],
                                [
                                    sym("p6"),
                                    sym("i64"),
                                    [
                                        sym("call"),
                                        "rt_w1r5_clamp255",
                                        [sym("+"), 128, [sym("sar"), [sym("+"), [sym("-"), sym("t11"), sym("s2")], 131072], 18]]
                                    ]
                                ],
                                [
                                    sym("p7"),
                                    sym("i64"),
                                    [
                                        sym("call"),
                                        "rt_w1r5_clamp255",
                                        [sym("+"), 128, [sym("sar"), [sym("+"), [sym("-"), sym("t10"), sym("s3")], 131072], 18]]
                                    ]
                                ],
                                [
                                    sym("pw0"),
                                    sym("i64"),
                                    [
                                        sym("or"),
                                        sym("p0"),
                                        [
                                            sym("or"),
                                            [sym("shl"), sym("p1"), 8],
                                            [sym("or"), [sym("shl"), sym("p2"), 16], [sym("shl"), sym("p3"), 24]]
                                        ]
                                    ]
                                ],
                                [
                                    sym("pw1"),
                                    sym("i64"),
                                    [
                                        sym("or"),
                                        sym("p4"),
                                        [
                                            sym("or"),
                                            [sym("shl"), sym("p5"), 8],
                                            [sym("or"), [sym("shl"), sym("p6"), 16], [sym("shl"), sym("p7"), 24]]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                sym("store"),
                                sym("i32"),
                                [sym("i64->ptr"), sym("dp")],
                                sym("doff"),
                                [sym("trunc"), sym("i32"), sym("pw0")]
                            ],
                            [
                                sym("store"),
                                sym("i32"),
                                [sym("i64->ptr"), sym("dp")],
                                [sym("+"), sym("doff"), 4],
                                [sym("trunc"), sym("i32"), sym("pw1")]
                            ]
                        ]
                    ]
                ],
                [sym("set!"), sym("r"), [sym("+"), sym("r"), 1]]
            ]
        ]
    ]

# Checked JPEG 8x8 IDCT entrypoint: validates tags (i64-vec=136), bounds, [-2147483647,2147483647] domain, fuel.
# local
def xa_air_rt_w1r5_idct_routine():
    return [
        sym("routine"),
        "rt_w1r5_idct8x8",
        [
            [sym("dst"), sym("val")],
            [sym("doff_v"), sym("val")],
            [sym("stride4_v"), sym("val")],
            [sym("coeffs"), sym("val")],
            [sym("coff_v"), sym("val")],
            [sym("affine"), sym("i64")]
        ],
        sym("->"),
        [sym("val")],
        [
            sym("let"),
            [
                [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]],
                [sym("cw"), sym("i64"), [sym("val->i64"), sym("coeffs")]]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("and"), sym("dw"), 7], 5],
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], -5], 248], 184]
                ],
                [sym("tailcall"), "rt_w1d_err_not_i32v_val", sym("dw")]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("and"), sym("cw"), 7], 5],
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cw")], -5], 248], 136]
                ],
                [sym("tailcall"), "rt_w1d_err_not_i64v_val", sym("cw")]
            ],
            [
                sym("if"),
                [
                    sym("!="),
                    [
                        sym("and"),
                        [
                            sym("or"),
                            [sym("val->i64"), sym("doff_v")],
                            [sym("or"), [sym("val->i64"), sym("stride4_v")], [sym("val->i64"), sym("coff_v")]]
                        ],
                        7
                    ],
                    0
                ],
                [sym("tailcall"), "rt_prim_oob_val"]
            ],
            [
                sym("let*"),
                [
                    [sym("doff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("doff_v")], 3]],
                    [sym("stride4"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("stride4_v")], 3]],
                    [sym("coff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("coff_v")], 3]],
                    [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3]],
                    [sym("clen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cw")], 3]],
                    [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("u>"), sym("doff"), sym("dlen")],
                        [sym("<"), [sym("-"), sym("dlen"), sym("doff")], 2],
                        [sym("<"), sym("stride4"), 2],
                        [sym("u>"), sym("stride4"), [sym("udiv"), [sym("-"), [sym("-"), sym("dlen"), sym("doff")], 2], 7]],
                        [sym("u>"), sym("coff"), sym("clen")],
                        [sym("<"), [sym("-"), sym("clen"), sym("coff")], 64]
                    ],
                    [sym("tailcall"), "rt_prim_oob_val"]
                ],
                [sym("if"), [sym("=="), sym("sb"), 2], [sym("call-void"), "rt_w1d_sb_charge", 8]],
                [
                    sym("let*"),
                    [
                        [
                            sym("in_p"),
                            sym("i64"),
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("!="), sym("affine"), 0],
                                    [sym("!="), sym("sb"), 2],
                                    [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), sym("dw"), 5]], 1]
                                ],
                                1,
                                0
                            ]
                        ],
                        [
                            sym("out"),
                            sym("val"),
                            [
                                sym("if"),
                                [sym("!="), sym("in_p"), 0],
                                sym("dst"),
                                [sym("call"), "rt_w1f_clone_i32v", sym("dst"), sym("dlen"), sym("sb")]
                            ]
                        ],
                        [
                            sym("dp"),
                            sym("i64"),
                            [sym("+"), [sym("+"), [sym("val->i64"), sym("out")], 11], [sym("shl"), sym("doff"), 2]]
                        ],
                        [
                            sym("cp"),
                            sym("i64"),
                            [sym("+"), [sym("+"), [sym("val->i64"), sym("coeffs")], 11], [sym("shl"), sym("coff"), 3]]
                        ],
                        [sym("done"), sym("i64"), 0]
                    ],
                    [
                        sym("impl"),
                        [
                            sym("wasm32"),
                            [
                                sym("if"),
                                [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 1], 0],
                                [
                                    sym("let"),
                                    [[sym("hd"), sym("i64"), [sym("call"), "rt_r5_idct8x8_hw", sym("dp"), sym("stride4"), sym("cp"), 1]]],
                                    [sym("if"), [sym(">"), sym("hd"), 0], [sym("set!"), sym("done"), sym("hd")]]
                                ]
                            ]
                        ],
                        [sym("windows"), [sym("progn")]],
                        [
                            sym("aarch64"),
                            [
                                sym("if"),
                                [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 4], 0],
                                [
                                    sym("let"),
                                    [[sym("hd"), sym("i64"), [sym("call"), "rt_r5_idct8x8_hw", sym("dp"), sym("stride4"), sym("cp"), 1]]],
                                    [sym("if"), [sym(">"), sym("hd"), 0], [sym("set!"), sym("done"), sym("hd")]]
                                ]
                            ]
                        ],
                        [
                            sym("portable"),
                            [
                                sym("let"),
                                [[sym("fl"), sym("i64"), [sym("call"), "rt_w1f_media_hw_flags"]]],
                                [
                                    sym("if"),
                                    [sym("!="), [sym("and"), sym("fl"), 12], 0],
                                    [
                                        sym("let*"),
                                        [
                                            [sym("hm"), sym("i64"), [sym("if"), [sym("!="), [sym("and"), sym("fl"), 4], 0], 2, 1]],
                                            [
                                                sym("hd"),
                                                sym("i64"),
                                                [sym("call"), "rt_r5_idct8x8_hw", sym("dp"), sym("stride4"), sym("cp"), sym("hm")]
                                            ]
                                        ],
                                        [sym("if"), [sym(">"), sym("hd"), 0], [sym("set!"), sym("done"), sym("hd")]]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("done"), 0],
                        [
                            sym("let"),
                            [[sym("k"), sym("i64"), 0]],
                            [
                                sym("while"),
                                [sym("<"), sym("k"), 64],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("cv"),
                                            sym("i64"),
                                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cp")], [sym("shl"), sym("k"), 3]]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("or"), [sym("<"), sym("cv"), -2147483647], [sym(">"), sym("cv"), 2147483647]],
                                        [sym("tailcall"), "rt_prim_oob_val"]
                                    ]
                                ],
                                [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                            ],
                            [sym("call-void"), "rt_w1r5_idct8x8_sw", sym("dp"), sym("stride4"), sym("cp")]
                        ]
                    ],
                    [sym("ret"), sym("out")]
                ]
            ]
        ]
    ]

# Helper: quantize one Pass-2 FDCT value v with raw quantizer q in 1..255 using exact 24-bit reciprocal table.
# local
def xa_air_rt_w1r5_quant1_routine():
    return [
        sym("routine"),
        "rt_w1r5_quant1",
        [[sym("v"), sym("i64")], [sym("q"), sym("i64")], [sym("rtab"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [
            sym("let*"),
            [
                [sym("h"), sym("i64"), [sym("shl"), sym("q"), 2]],
                [
                    sym("rec"),
                    sym("i64"),
                    [
                        sym("zext"),
                        sym("i64"),
                        [sym("load"), sym("i32"), [sym("i64->ptr"), sym("rtab")], [sym("shl"), sym("q"), 2]]
                    ]
                ]
            ],
            [
                sym("if"),
                [sym(">="), sym("v"), 0],
                [
                    sym("ret"),
                    [sym("shr"), [sym("*"), [sym("shr"), [sym("+"), sym("v"), sym("h")], 3], sym("rec")], 24]
                ],
                [
                    sym("ret"),
                    [
                        sym("-"),
                        0,
                        [
                            sym("shr"),
                            [sym("*"), [sym("shr"), [sym("+"), [sym("-"), 0, sym("v")], sym("h")], 3], sym("rec")],
                            24
                        ]
                    ]
                ]
            ]
        ]
    ]

# Helper: map natural index (0..63) to JPEG zigzag index (0..63).
# local
def xa_air_rt_w1r5_nat_to_zz_routine():
    return [
        sym("routine"),
        "rt_w1r5_nat_to_zz",
        [[sym("nat"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [
            sym("let"),
            [
                [sym("r"), sym("i64"), [sym("shr"), sym("nat"), 3]],
                [sym("c"), sym("i64"), [sym("and"), sym("nat"), 7]],
                [sym("s"), sym("i64"), [sym("+"), [sym("shr"), sym("nat"), 3], [sym("and"), sym("nat"), 7]]]
            ],
            [
                sym("if"),
                [sym("<="), sym("s"), 7],
                [
                    sym("let"),
                    [[sym("tri"), sym("i64"), [sym("shr"), [sym("*"), sym("s"), [sym("+"), sym("s"), 1]], 1]]],
                    [
                        sym("ret"),
                        [
                            sym("if"),
                            [sym("=="), [sym("and"), sym("s"), 1], 0],
                            [sym("+"), sym("tri"), sym("c")],
                            [sym("+"), sym("tri"), sym("r")]
                        ]
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [sym("s2"), sym("i64"), [sym("-"), 14, sym("s")]],
                        [
                            sym("tri"),
                            sym("i64"),
                            [sym("-"), 64, [sym("shr"), [sym("*"), [sym("+"), sym("s2"), 1], [sym("+"), sym("s2"), 2]], 1]]
                        ]
                    ],
                    [
                        sym("ret"),
                        [
                            sym("if"),
                            [sym("=="), [sym("and"), sym("s"), 1], 0],
                            [sym("+"), sym("tri"), [sym("-"), sym("c"), [sym("-"), sym("s"), 7]]],
                            [sym("+"), sym("tri"), [sym("-"), sym("r"), [sym("-"), sym("s"), 7]]]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Portable exact scalar JPEG 8x8 FDCT + quantization + zigzag store using private stack scratch.
# local
def xa_air_rt_w1r5_fdct_sw_routine():
    return [
        sym("routine"),
        "rt_w1r5_fdct8x8_sw",
        [
            [sym("wsp"), sym("i64")],
            [sym("coff"), sym("i64")],
            [sym("sp"), sym("i64")],
            [sym("stride"), sym("i64")],
            [sym("qp"), sym("i64")]
        ],
        sym("->"),
        None,
        [sym("attrs"), sym("noguard")],
        [
            sym("let"),
            [
                [sym("scr"), sym("ptr"), [sym("alloca"), 512]],
                [sym("r"), sym("i64"), 0],
                [sym("c"), sym("i64"), 0]
            ],
            [
                sym("while"),
                [sym("<"), sym("r"), 8],
                [
                    sym("let*"),
                    [
                        [sym("rp"), sym("i64"), [sym("+"), sym("sp"), [sym("*"), sym("r"), sym("stride")]]],
                        [
                            sym("d0"),
                            sym("i64"),
                            [
                                sym("-"),
                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("rp")], 0]],
                                128
                            ]
                        ],
                        [
                            sym("d1"),
                            sym("i64"),
                            [
                                sym("-"),
                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("rp")], 1]],
                                128
                            ]
                        ],
                        [
                            sym("d2"),
                            sym("i64"),
                            [
                                sym("-"),
                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("rp")], 2]],
                                128
                            ]
                        ],
                        [
                            sym("d3"),
                            sym("i64"),
                            [
                                sym("-"),
                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("rp")], 3]],
                                128
                            ]
                        ],
                        [
                            sym("d4"),
                            sym("i64"),
                            [
                                sym("-"),
                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("rp")], 4]],
                                128
                            ]
                        ],
                        [
                            sym("d5"),
                            sym("i64"),
                            [
                                sym("-"),
                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("rp")], 5]],
                                128
                            ]
                        ],
                        [
                            sym("d6"),
                            sym("i64"),
                            [
                                sym("-"),
                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("rp")], 6]],
                                128
                            ]
                        ],
                        [
                            sym("d7"),
                            sym("i64"),
                            [
                                sym("-"),
                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("rp")], 7]],
                                128
                            ]
                        ],
                        [sym("t0"), sym("i64"), [sym("+"), sym("d0"), sym("d7")]],
                        [sym("t7"), sym("i64"), [sym("-"), sym("d0"), sym("d7")]],
                        [sym("t1"), sym("i64"), [sym("+"), sym("d1"), sym("d6")]],
                        [sym("t6"), sym("i64"), [sym("-"), sym("d1"), sym("d6")]],
                        [sym("t2"), sym("i64"), [sym("+"), sym("d2"), sym("d5")]],
                        [sym("t5"), sym("i64"), [sym("-"), sym("d2"), sym("d5")]],
                        [sym("t3"), sym("i64"), [sym("+"), sym("d3"), sym("d4")]],
                        [sym("t4"), sym("i64"), [sym("-"), sym("d3"), sym("d4")]],
                        [sym("t10"), sym("i64"), [sym("+"), sym("t0"), sym("t3")]],
                        [sym("t13"), sym("i64"), [sym("-"), sym("t0"), sym("t3")]],
                        [sym("t11"), sym("i64"), [sym("+"), sym("t1"), sym("t2")]],
                        [sym("t12"), sym("i64"), [sym("-"), sym("t1"), sym("t2")]],
                        [sym("ez1"), sym("i64"), [sym("*"), [sym("+"), sym("t12"), sym("t13")], 4433]],
                        [sym("oz1"), sym("i64"), [sym("+"), sym("t4"), sym("t7")]],
                        [sym("oz2"), sym("i64"), [sym("+"), sym("t5"), sym("t6")]],
                        [sym("oz3"), sym("i64"), [sym("+"), sym("t4"), sym("t6")]],
                        [sym("oz4"), sym("i64"), [sym("+"), sym("t5"), sym("t7")]],
                        [sym("oz5"), sym("i64"), [sym("*"), [sym("+"), sym("oz3"), sym("oz4")], 9633]],
                        [sym("mz1"), sym("i64"), [sym("*"), sym("oz1"), -7373]],
                        [sym("mz2"), sym("i64"), [sym("*"), sym("oz2"), -20995]],
                        [sym("mz3"), sym("i64"), [sym("+"), [sym("*"), sym("oz3"), -16069], sym("oz5")]],
                        [sym("mz4"), sym("i64"), [sym("+"), [sym("*"), sym("oz4"), -3196], sym("oz5")]],
                        [sym("rb"), sym("i64"), [sym("shl"), sym("r"), 6]]
                    ],
                    [
                        sym("store"),
                        sym("i64"),
                        sym("scr"),
                        sym("rb"),
                        [sym("shl"), [sym("+"), sym("t10"), sym("t11")], 2]
                    ],
                    [
                        sym("store"),
                        sym("i64"),
                        sym("scr"),
                        [sym("+"), sym("rb"), 32],
                        [sym("shl"), [sym("-"), sym("t10"), sym("t11")], 2]
                    ],
                    [
                        sym("store"),
                        sym("i64"),
                        sym("scr"),
                        [sym("+"), sym("rb"), 16],
                        [sym("sar"), [sym("+"), [sym("+"), sym("ez1"), [sym("*"), sym("t13"), 6270]], 1024], 11]
                    ],
                    [
                        sym("store"),
                        sym("i64"),
                        sym("scr"),
                        [sym("+"), sym("rb"), 48],
                        [sym("sar"), [sym("+"), [sym("+"), sym("ez1"), [sym("*"), sym("t12"), -15137]], 1024], 11]
                    ],
                    [
                        sym("store"),
                        sym("i64"),
                        sym("scr"),
                        [sym("+"), sym("rb"), 56],
                        [
                            sym("sar"),
                            [sym("+"), [sym("+"), [sym("*"), sym("t4"), 2446], [sym("+"), sym("mz1"), sym("mz3")]], 1024],
                            11
                        ]
                    ],
                    [
                        sym("store"),
                        sym("i64"),
                        sym("scr"),
                        [sym("+"), sym("rb"), 40],
                        [
                            sym("sar"),
                            [sym("+"), [sym("+"), [sym("*"), sym("t5"), 16819], [sym("+"), sym("mz2"), sym("mz4")]], 1024],
                            11
                        ]
                    ],
                    [
                        sym("store"),
                        sym("i64"),
                        sym("scr"),
                        [sym("+"), sym("rb"), 24],
                        [
                            sym("sar"),
                            [sym("+"), [sym("+"), [sym("*"), sym("t6"), 25172], [sym("+"), sym("mz2"), sym("mz3")]], 1024],
                            11
                        ]
                    ],
                    [
                        sym("store"),
                        sym("i64"),
                        sym("scr"),
                        [sym("+"), sym("rb"), 8],
                        [
                            sym("sar"),
                            [sym("+"), [sym("+"), [sym("*"), sym("t7"), 12299], [sym("+"), sym("mz1"), sym("mz4")]], 1024],
                            11
                        ]
                    ]
                ],
                [sym("set!"), sym("r"), [sym("+"), sym("r"), 1]]
            ],
            [
                sym("let"),
                [
                    [sym("lnz"), sym("i64"), 0],
                    [sym("outp"), sym("i64"), [sym("+"), sym("wsp"), [sym("shl"), sym("coff"), 3]]]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("c"), 8],
                    [
                        sym("let*"),
                        [
                            [sym("cb"), sym("i64"), [sym("shl"), sym("c"), 3]],
                            [sym("d0"), sym("i64"), [sym("load"), sym("i64"), sym("scr"), sym("cb")]],
                            [sym("d1"), sym("i64"), [sym("load"), sym("i64"), sym("scr"), [sym("+"), sym("cb"), 64]]],
                            [sym("d2"), sym("i64"), [sym("load"), sym("i64"), sym("scr"), [sym("+"), sym("cb"), 128]]],
                            [sym("d3"), sym("i64"), [sym("load"), sym("i64"), sym("scr"), [sym("+"), sym("cb"), 192]]],
                            [sym("d4"), sym("i64"), [sym("load"), sym("i64"), sym("scr"), [sym("+"), sym("cb"), 256]]],
                            [sym("d5"), sym("i64"), [sym("load"), sym("i64"), sym("scr"), [sym("+"), sym("cb"), 320]]],
                            [sym("d6"), sym("i64"), [sym("load"), sym("i64"), sym("scr"), [sym("+"), sym("cb"), 384]]],
                            [sym("d7"), sym("i64"), [sym("load"), sym("i64"), sym("scr"), [sym("+"), sym("cb"), 448]]],
                            [sym("t0"), sym("i64"), [sym("+"), sym("d0"), sym("d7")]],
                            [sym("t7"), sym("i64"), [sym("-"), sym("d0"), sym("d7")]],
                            [sym("t1"), sym("i64"), [sym("+"), sym("d1"), sym("d6")]],
                            [sym("t6"), sym("i64"), [sym("-"), sym("d1"), sym("d6")]],
                            [sym("t2"), sym("i64"), [sym("+"), sym("d2"), sym("d5")]],
                            [sym("t5"), sym("i64"), [sym("-"), sym("d2"), sym("d5")]],
                            [sym("t3"), sym("i64"), [sym("+"), sym("d3"), sym("d4")]],
                            [sym("t4"), sym("i64"), [sym("-"), sym("d3"), sym("d4")]],
                            [sym("t10"), sym("i64"), [sym("+"), sym("t0"), sym("t3")]],
                            [sym("t13"), sym("i64"), [sym("-"), sym("t0"), sym("t3")]],
                            [sym("t11"), sym("i64"), [sym("+"), sym("t1"), sym("t2")]],
                            [sym("t12"), sym("i64"), [sym("-"), sym("t1"), sym("t2")]],
                            [sym("ez1"), sym("i64"), [sym("*"), [sym("+"), sym("t12"), sym("t13")], 4433]],
                            [sym("oz1"), sym("i64"), [sym("+"), sym("t4"), sym("t7")]],
                            [sym("oz2"), sym("i64"), [sym("+"), sym("t5"), sym("t6")]],
                            [sym("oz3"), sym("i64"), [sym("+"), sym("t4"), sym("t6")]],
                            [sym("oz4"), sym("i64"), [sym("+"), sym("t5"), sym("t7")]],
                            [sym("oz5"), sym("i64"), [sym("*"), [sym("+"), sym("oz3"), sym("oz4")], 9633]],
                            [sym("mz1"), sym("i64"), [sym("*"), sym("oz1"), -7373]],
                            [sym("mz2"), sym("i64"), [sym("*"), sym("oz2"), -20995]],
                            [sym("mz3"), sym("i64"), [sym("+"), [sym("*"), sym("oz3"), -16069], sym("oz5")]],
                            [sym("mz4"), sym("i64"), [sym("+"), [sym("*"), sym("oz4"), -3196], sym("oz5")]],
                            [sym("y0"), sym("i64"), [sym("sar"), [sym("+"), [sym("+"), sym("t10"), sym("t11")], 2], 2]],
                            [sym("y4"), sym("i64"), [sym("sar"), [sym("+"), [sym("-"), sym("t10"), sym("t11")], 2], 2]],
                            [
                                sym("y2"),
                                sym("i64"),
                                [sym("sar"), [sym("+"), [sym("+"), sym("ez1"), [sym("*"), sym("t13"), 6270]], 16384], 15]
                            ],
                            [
                                sym("y6"),
                                sym("i64"),
                                [sym("sar"), [sym("+"), [sym("+"), sym("ez1"), [sym("*"), sym("t12"), -15137]], 16384], 15]
                            ],
                            [
                                sym("y7"),
                                sym("i64"),
                                [
                                    sym("sar"),
                                    [sym("+"), [sym("+"), [sym("*"), sym("t4"), 2446], [sym("+"), sym("mz1"), sym("mz3")]], 16384],
                                    15
                                ]
                            ],
                            [
                                sym("y5"),
                                sym("i64"),
                                [
                                    sym("sar"),
                                    [sym("+"), [sym("+"), [sym("*"), sym("t5"), 16819], [sym("+"), sym("mz2"), sym("mz4")]], 16384],
                                    15
                                ]
                            ],
                            [
                                sym("y3"),
                                sym("i64"),
                                [
                                    sym("sar"),
                                    [sym("+"), [sym("+"), [sym("*"), sym("t6"), 25172], [sym("+"), sym("mz2"), sym("mz3")]], 16384],
                                    15
                                ]
                            ],
                            [
                                sym("y1"),
                                sym("i64"),
                                [
                                    sym("sar"),
                                    [sym("+"), [sym("+"), [sym("*"), sym("t7"), 12299], [sym("+"), sym("mz1"), sym("mz4")]], 16384],
                                    15
                                ]
                            ]
                        ],
                        [sym("store"), sym("i64"), sym("scr"), sym("cb"), sym("y0")],
                        [sym("store"), sym("i64"), sym("scr"), [sym("+"), sym("cb"), 64], sym("y1")],
                        [sym("store"), sym("i64"), sym("scr"), [sym("+"), sym("cb"), 128], sym("y2")],
                        [sym("store"), sym("i64"), sym("scr"), [sym("+"), sym("cb"), 192], sym("y3")],
                        [sym("store"), sym("i64"), sym("scr"), [sym("+"), sym("cb"), 256], sym("y4")],
                        [sym("store"), sym("i64"), sym("scr"), [sym("+"), sym("cb"), 320], sym("y5")],
                        [sym("store"), sym("i64"), sym("scr"), [sym("+"), sym("cb"), 384], sym("y6")],
                        [sym("store"), sym("i64"), sym("scr"), [sym("+"), sym("cb"), 448], sym("y7")]
                    ],
                    [sym("set!"), sym("c"), [sym("+"), sym("c"), 1]]
                ],
                [
                    sym("let"),
                    [
                        [sym("nat"), sym("i64"), 0],
                        [sym("rtab"), sym("i64"), [sym("val->i64"), [sym("data"), "rt_d_w1r5_qrecip"]]]
                    ],
                    [
                        sym("while"),
                        [sym("<"), sym("nat"), 64],
                        [
                            sym("let*"),
                            [
                                [sym("v"), sym("i64"), [sym("load"), sym("i64"), sym("scr"), [sym("shl"), sym("nat"), 3]]],
                                [
                                    sym("q"),
                                    sym("i64"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("qp")], [sym("shl"), sym("nat"), 3]]
                                ],
                                [sym("qv"), sym("i64"), [sym("call"), "rt_w1r5_quant1", sym("v"), sym("q"), sym("rtab")]],
                                [sym("zz"), sym("i64"), [sym("call"), "rt_w1r5_nat_to_zz", sym("nat")]]
                            ],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("outp")], [sym("shl"), sym("zz"), 3], sym("qv")],
                            [
                                sym("if"),
                                [sym("and"), [sym("!="), sym("qv"), 0], [sym(">"), sym("zz"), sym("lnz")]],
                                [sym("set!"), sym("lnz"), sym("zz")]
                            ]
                        ],
                        [sym("set!"), sym("nat"), [sym("+"), sym("nat"), 1]]
                    ]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("wsp")], 0, sym("lnz")]
            ]
        ]
    ]

# Portable scalar range validation for 64-entry JPEG quantization table (1 <= q[0..63] <= 255).
# local
def xa_air_rt_w1r5_fdct_chkq_sw_routine():
    return [
        sym("routine"),
        "rt_w1r5_fdct_chkq_sw",
        [[sym("qp0"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [
            sym("let"),
            [[sym("k"), sym("i64"), 0], [sym("qacc"), sym("i64"), 0]],
            [
                sym("while"),
                [sym("<"), sym("k"), 512],
                [
                    sym("let*"),
                    [
                        [sym("q0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("qp0")], sym("k")]],
                        [
                            sym("q1"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("qp0")], [sym("+"), sym("k"), 8]]
                        ],
                        [
                            sym("q2"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("qp0")], [sym("+"), sym("k"), 16]]
                        ],
                        [
                            sym("q3"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("qp0")], [sym("+"), sym("k"), 24]]
                        ],
                        [sym("m0"), sym("i64"), [sym("or"), [sym("-"), sym("q0"), 1], [sym("-"), 255, sym("q0")]]],
                        [sym("m1"), sym("i64"), [sym("or"), [sym("-"), sym("q1"), 1], [sym("-"), 255, sym("q1")]]],
                        [sym("m2"), sym("i64"), [sym("or"), [sym("-"), sym("q2"), 1], [sym("-"), 255, sym("q2")]]],
                        [sym("m3"), sym("i64"), [sym("or"), [sym("-"), sym("q3"), 1], [sym("-"), 255, sym("q3")]]]
                    ],
                    [
                        sym("set!"),
                        sym("qacc"),
                        [
                            sym("or"),
                            sym("qacc"),
                            [sym("or"), [sym("or"), sym("m0"), sym("m1")], [sym("or"), sym("m2"), sym("m3")]]
                        ]
                    ]
                ],
                [sym("set!"), sym("k"), [sym("+"), sym("k"), 32]]
            ],
            [sym("ret"), [sym("if"), [sym("<"), sym("qacc"), 0], -1, 0]]
        ]
    ]

# Checked JPEG 8x8 FDCT entrypoint: validates tags (i64-vec=136), bounds, q in 1..255, aliasing, fuel.
# local
def xa_air_rt_w1r5_fdct_routine():
    return [
        sym("routine"),
        "rt_w1r5_fdct8x8",
        [
            [sym("ws"), sym("val")],
            [sym("coff_v"), sym("val")],
            [sym("src"), sym("val")],
            [sym("soff_v"), sym("val")],
            [sym("stride_v"), sym("val")],
            [sym("quant"), sym("val")],
            [sym("qoff_v"), sym("val")],
            [sym("affine"), sym("i64")]
        ],
        sym("->"),
        [sym("val")],
        [
            sym("let"),
            [
                [sym("ww"), sym("i64"), [sym("val->i64"), sym("ws")]],
                [sym("sw"), sym("i64"), [sym("val->i64"), sym("src")]],
                [sym("qw"), sym("i64"), [sym("val->i64"), sym("quant")]]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("and"), sym("ww"), 7], 5],
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ww")], -5], 248], 136]
                ],
                [sym("tailcall"), "rt_w1d_err_not_i64v_val", sym("ww")]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("and"), sym("sw"), 7], 5],
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sw")], -5], 248], 248]
                ],
                [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("sw")]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("and"), sym("qw"), 7], 5],
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("qw")], -5], 248], 136]
                ],
                [sym("tailcall"), "rt_w1d_err_not_i64v_val", sym("qw")]
            ],
            [
                sym("if"),
                [
                    sym("!="),
                    [
                        sym("and"),
                        [
                            sym("or"),
                            [sym("val->i64"), sym("coff_v")],
                            [
                                sym("or"),
                                [sym("val->i64"), sym("soff_v")],
                                [sym("or"), [sym("val->i64"), sym("stride_v")], [sym("val->i64"), sym("qoff_v")]]
                            ]
                        ],
                        7
                    ],
                    0
                ],
                [sym("tailcall"), "rt_prim_oob_val"]
            ],
            [
                sym("let*"),
                [
                    [sym("coff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("coff_v")], 3]],
                    [sym("soff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("soff_v")], 3]],
                    [sym("stride"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("stride_v")], 3]],
                    [sym("qoff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("qoff_v")], 3]],
                    [sym("wlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ww")], 3]],
                    [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sw")], 3]],
                    [sym("qlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("qw")], 3]],
                    [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("<"), sym("wlen"), 1],
                        [sym("<"), sym("coff"), 1],
                        [sym("u>"), sym("coff"), sym("wlen")],
                        [sym("<"), [sym("-"), sym("wlen"), sym("coff")], 64],
                        [sym("u>"), sym("soff"), sym("slen")],
                        [sym("<"), [sym("-"), sym("slen"), sym("soff")], 8],
                        [sym("<"), sym("stride"), 8],
                        [sym("u>"), sym("stride"), [sym("udiv"), [sym("-"), [sym("-"), sym("slen"), sym("soff")], 8], 7]],
                        [sym("u>"), sym("qoff"), sym("qlen")],
                        [sym("<"), [sym("-"), sym("qlen"), sym("qoff")], 64]
                    ],
                    [sym("tailcall"), "rt_prim_oob_val"]
                ],
                [sym("if"), [sym("=="), sym("sb"), 2], [sym("call-void"), "rt_w1d_sb_charge", 8]],
                [
                    sym("let*"),
                    [[sym("fl0"), sym("i64"), [sym("call"), "rt_w1f_media_hw_flags"]], [sym("avx_q"), sym("i64"), 0]],
                    [
                        sym("impl"),
                        [sym("wasm32"), [sym("progn")]],
                        [sym("windows"), [sym("progn")]],
                        [sym("aarch64"), [sym("progn")]],
                        [
                            sym("portable"),
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("!="), [sym("and"), sym("fl0"), 4], 0],
                                    [sym(">="), sym("coff"), 0],
                                    [sym("<"), sym("coff"), 4294967296]
                                ],
                                [sym("set!"), sym("avx_q"), 1]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("=="), sym("avx_q"), 0],
                            [
                                sym("<"),
                                [
                                    sym("call"),
                                    "rt_w1r5_fdct_chkq_sw",
                                    [sym("+"), [sym("+"), sym("qw"), 11], [sym("shl"), sym("qoff"), 3]]
                                ],
                                0
                            ]
                        ],
                        [sym("tailcall"), "rt_prim_oob_val"]
                    ],
                    [
                        sym("let*"),
                        [
                            [
                                sym("q_ov"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("=="), sym("ww"), sym("qw")],
                                        [
                                            sym("or"),
                                            [sym("=="), sym("qoff"), 0],
                                            [
                                                sym("and"),
                                                [sym("u<"), sym("qoff"), sym("coff")],
                                                [sym("u<"), [sym("-"), sym("coff"), sym("qoff")], 64]
                                            ],
                                            [
                                                sym("and"),
                                                [sym("u<="), sym("coff"), sym("qoff")],
                                                [sym("u<"), [sym("-"), sym("qoff"), sym("coff")], 64]
                                            ]
                                        ]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            [
                                sym("in_p"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("!="), sym("affine"), 0],
                                        [sym("!="), sym("sb"), 2],
                                        [sym("=="), sym("q_ov"), 0],
                                        [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), sym("ww"), 5]], 1]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            [
                                sym("out"),
                                sym("val"),
                                [
                                    sym("if"),
                                    [sym("!="), sym("in_p"), 0],
                                    sym("ws"),
                                    [sym("call"), "rt_w1f_clone_i64v", sym("ws"), sym("wlen"), sym("sb")]
                                ]
                            ],
                            [sym("wsp"), sym("i64"), [sym("+"), [sym("val->i64"), sym("out")], 11]],
                            [sym("sp"), sym("i64"), [sym("+"), [sym("+"), [sym("val->i64"), sym("src")], 11], sym("soff")]],
                            [
                                sym("qp"),
                                sym("i64"),
                                [sym("+"), [sym("+"), [sym("val->i64"), sym("quant")], 11], [sym("shl"), sym("qoff"), 3]]
                            ],
                            [sym("rtab"), sym("i64"), [sym("val->i64"), [sym("data"), "rt_d_w1r5_qrecip"]]],
                            [sym("done"), sym("i64"), 0]
                        ],
                        [
                            sym("impl"),
                            [
                                sym("wasm32"),
                                [
                                    sym("if"),
                                    [sym("!="), [sym("and"), sym("fl0"), 1], 0],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("hd"),
                                                sym("i64"),
                                                [
                                                    sym("call"),
                                                    "rt_r5_fdct8x8_hw",
                                                    sym("wsp"),
                                                    sym("coff"),
                                                    sym("sp"),
                                                    sym("stride"),
                                                    sym("qp"),
                                                    sym("rtab")
                                                ]
                                            ]
                                        ],
                                        [sym("if"), [sym(">"), sym("hd"), 0], [sym("set!"), sym("done"), sym("hd")]]
                                    ]
                                ]
                            ],
                            [sym("windows"), [sym("progn")]],
                            [
                                sym("aarch64"),
                                [
                                    sym("if"),
                                    [sym("!="), [sym("and"), sym("fl0"), 4], 0],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("hd"),
                                                sym("i64"),
                                                [
                                                    sym("call"),
                                                    "rt_r5_fdct8x8_hw",
                                                    sym("wsp"),
                                                    sym("coff"),
                                                    sym("sp"),
                                                    sym("stride"),
                                                    sym("qp"),
                                                    sym("rtab")
                                                ]
                                            ]
                                        ],
                                        [sym("if"), [sym(">"), sym("hd"), 0], [sym("set!"), sym("done"), sym("hd")]]
                                    ]
                                ]
                            ],
                            [
                                sym("portable"),
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("!="), [sym("and"), sym("fl0"), 12], 0],
                                        [sym(">="), sym("coff"), 0],
                                        [sym("<"), sym("coff"), 4294967296]
                                    ],
                                    [
                                        sym("let*"),
                                        [
                                            [
                                                sym("coff_m"),
                                                sym("i64"),
                                                [
                                                    sym("if"),
                                                    [sym("!="), [sym("and"), sym("fl0"), 4], 0],
                                                    [sym("or"), sym("coff"), 4294967296],
                                                    sym("coff")
                                                ]
                                            ],
                                            [
                                                sym("hd"),
                                                sym("i64"),
                                                [
                                                    sym("call"),
                                                    "rt_r5_fdct8x8_hw",
                                                    sym("wsp"),
                                                    sym("coff_m"),
                                                    sym("sp"),
                                                    sym("stride"),
                                                    sym("qp"),
                                                    sym("rtab")
                                                ]
                                            ]
                                        ],
                                        [sym("if"), [sym("<"), sym("hd"), 0], [sym("tailcall"), "rt_prim_oob_val"]],
                                        [sym("if"), [sym(">"), sym("hd"), 0], [sym("set!"), sym("done"), sym("hd")]]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("done"), 0],
                            [
                                sym("progn"),
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("!="), sym("avx_q"), 0],
                                        [sym("<"), [sym("call"), "rt_w1r5_fdct_chkq_sw", sym("qp")], 0]
                                    ],
                                    [sym("tailcall"), "rt_prim_oob_val"]
                                ],
                                [
                                    sym("call-void"),
                                    "rt_w1r5_fdct8x8_sw",
                                    sym("wsp"),
                                    sym("coff"),
                                    sym("sp"),
                                    sym("stride"),
                                    sym("qp")
                                ]
                            ]
                        ],
                        [sym("ret"), sym("out")]
                    ]
                ]
            ]
        ]
    ]

# Helper: clamp signed i64 to [-128, 127].
# local
def xa_air_rt_w1r5_clamp_s8_routine():
    return [
        sym("routine"),
        "rt_w1r5_clamp_s8",
        [[sym("v"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [sym("if"), [sym("<"), sym("v"), -128], [sym("ret"), -128]],
        [sym("if"), [sym(">"), sym("v"), 127], [sym("ret"), 127]],
        [sym("ret"), sym("v")]
    ]

# Helper: absolute difference |a - b|.
# local
def xa_air_rt_w1r5_adiff_routine():
    return [
        sym("routine"),
        "rt_w1r5_adiff",
        [[sym("a"), sym("i64")], [sym("b"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [
            sym("ret"),
            [
                sym("if"),
                [sym(">="), sym("a"), sym("b")],
                [sym("-"), sym("a"), sym("b")],
                [sym("-"), sym("b"), sym("a")]
            ]
        ]
    ]

# Helper: filter one 8-tap VP8 normal edge line at base `p` with tap step `step` (writes ONLY modified taps).
# local
def xa_air_rt_w1r5_vp8_lpf_line_routine():
    return [
        sym("routine"),
        "rt_w1r5_vp8_lpf_line",
        [
            [sym("is_mb"), sym("i64")],
            [sym("p"), sym("i64")],
            [sym("step"), sym("i64")],
            [sym("thresh2"), sym("i64")],
            [sym("lim"), sym("i64")],
            [sym("hev"), sym("i64")]
        ],
        sym("->"),
        None,
        [sym("attrs"), sym("noguard")],
        [
            sym("let*"),
            [
                [sym("s2"), sym("i64"), [sym("+"), sym("step"), sym("step")]],
                [sym("s3"), sym("i64"), [sym("+"), sym("s2"), sym("step")]],
                [sym("s4"), sym("i64"), [sym("+"), sym("s2"), sym("s2")]],
                [
                    sym("p0"),
                    sym("i64"),
                    [
                        sym("zext"),
                        sym("i64"),
                        [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("-"), sym("p"), sym("step")]], 0]
                    ]
                ],
                [
                    sym("q0"),
                    sym("i64"),
                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p")], 0]]
                ],
                [
                    sym("p1"),
                    sym("i64"),
                    [
                        sym("zext"),
                        sym("i64"),
                        [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("-"), sym("p"), sym("s2")]], 0]
                    ]
                ],
                [
                    sym("q1"),
                    sym("i64"),
                    [
                        sym("zext"),
                        sym("i64"),
                        [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("p"), sym("step")]], 0]
                    ]
                ],
                [
                    sym("p2"),
                    sym("i64"),
                    [
                        sym("zext"),
                        sym("i64"),
                        [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("-"), sym("p"), sym("s3")]], 0]
                    ]
                ],
                [
                    sym("q2"),
                    sym("i64"),
                    [
                        sym("zext"),
                        sym("i64"),
                        [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("p"), sym("s2")]], 0]
                    ]
                ],
                [
                    sym("p3"),
                    sym("i64"),
                    [
                        sym("zext"),
                        sym("i64"),
                        [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("-"), sym("p"), sym("s4")]], 0]
                    ]
                ],
                [
                    sym("q3"),
                    sym("i64"),
                    [
                        sym("zext"),
                        sym("i64"),
                        [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("p"), sym("s3")]], 0]
                    ]
                ],
                [sym("dq0"), sym("i64"), [sym("-"), sym("q0"), sym("p0")]],
                [sym("dp1"), sym("i64"), [sym("-"), sym("p1"), sym("q1")]],
                [sym("adq0"), sym("i64"), [sym("call"), "rt_w1r5_adiff", sym("q0"), sym("p0")]],
                [sym("adp1"), sym("i64"), [sym("call"), "rt_w1r5_adiff", sym("p1"), sym("q1")]]
            ],
            [
                sym("if"),
                [sym(">"), [sym("+"), [sym("shl"), sym("adq0"), 2], sym("adp1")], sym("thresh2")],
                [sym("ret")]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym(">"), [sym("call"), "rt_w1r5_adiff", sym("p1"), sym("p0")], sym("lim")],
                    [sym(">"), [sym("call"), "rt_w1r5_adiff", sym("q1"), sym("q0")], sym("lim")],
                    [sym(">"), [sym("call"), "rt_w1r5_adiff", sym("p2"), sym("p1")], sym("lim")],
                    [sym(">"), [sym("call"), "rt_w1r5_adiff", sym("q2"), sym("q1")], sym("lim")],
                    [sym(">"), [sym("call"), "rt_w1r5_adiff", sym("p3"), sym("p2")], sym("lim")],
                    [sym(">"), [sym("call"), "rt_w1r5_adiff", sym("q3"), sym("q2")], sym("lim")]
                ],
                [sym("ret")]
            ],
            [
                sym("let"),
                [
                    [
                        sym("is_hev"),
                        sym("i64"),
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym(">"), [sym("call"), "rt_w1r5_adiff", sym("p1"), sym("p0")], sym("hev")],
                                [sym(">"), [sym("call"), "rt_w1r5_adiff", sym("q1"), sym("q0")], sym("hev")]
                            ],
                            1,
                            0
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("is_hev"), 0],
                    [
                        sym("let*"),
                        [
                            [
                                sym("a"),
                                sym("i64"),
                                [
                                    sym("call"),
                                    "rt_w1r5_clamp_s8",
                                    [sym("+"), [sym("*"), 3, sym("dq0")], [sym("call"), "rt_w1r5_clamp_s8", sym("dp1")]]
                                ]
                            ],
                            [sym("a1"), sym("i64"), [sym("sar"), [sym("call"), "rt_w1r5_clamp_s8", [sym("+"), sym("a"), 4]], 3]],
                            [sym("a2"), sym("i64"), [sym("sar"), [sym("call"), "rt_w1r5_clamp_s8", [sym("+"), sym("a"), 3]], 3]]
                        ],
                        [
                            sym("store"),
                            sym("i8"),
                            [sym("i64->ptr"), [sym("-"), sym("p"), sym("step")]],
                            0,
                            [sym("trunc"), sym("i8"), [sym("call"), "rt_w1r5_clamp255", [sym("+"), sym("p0"), sym("a2")]]]
                        ],
                        [
                            sym("store"),
                            sym("i8"),
                            [sym("i64->ptr"), sym("p")],
                            0,
                            [sym("trunc"), sym("i8"), [sym("call"), "rt_w1r5_clamp255", [sym("-"), sym("q0"), sym("a1")]]]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("!="), sym("is_mb"), 0],
                        [
                            sym("let*"),
                            [
                                [
                                    sym("a"),
                                    sym("i64"),
                                    [
                                        sym("call"),
                                        "rt_w1r5_clamp_s8",
                                        [sym("+"), [sym("*"), 3, sym("dq0")], [sym("call"), "rt_w1r5_clamp_s8", sym("dp1")]]
                                    ]
                                ],
                                [sym("a1"), sym("i64"), [sym("sar"), [sym("+"), [sym("*"), 27, sym("a")], 63], 7]],
                                [sym("a2"), sym("i64"), [sym("sar"), [sym("+"), [sym("*"), 18, sym("a")], 63], 7]],
                                [sym("a3"), sym("i64"), [sym("sar"), [sym("+"), [sym("*"), 9, sym("a")], 63], 7]]
                            ],
                            [
                                sym("store"),
                                sym("i8"),
                                [sym("i64->ptr"), [sym("-"), sym("p"), sym("s3")]],
                                0,
                                [sym("trunc"), sym("i8"), [sym("call"), "rt_w1r5_clamp255", [sym("+"), sym("p2"), sym("a3")]]]
                            ],
                            [
                                sym("store"),
                                sym("i8"),
                                [sym("i64->ptr"), [sym("-"), sym("p"), sym("s2")]],
                                0,
                                [sym("trunc"), sym("i8"), [sym("call"), "rt_w1r5_clamp255", [sym("+"), sym("p1"), sym("a2")]]]
                            ],
                            [
                                sym("store"),
                                sym("i8"),
                                [sym("i64->ptr"), [sym("-"), sym("p"), sym("step")]],
                                0,
                                [sym("trunc"), sym("i8"), [sym("call"), "rt_w1r5_clamp255", [sym("+"), sym("p0"), sym("a1")]]]
                            ],
                            [
                                sym("store"),
                                sym("i8"),
                                [sym("i64->ptr"), sym("p")],
                                0,
                                [sym("trunc"), sym("i8"), [sym("call"), "rt_w1r5_clamp255", [sym("-"), sym("q0"), sym("a1")]]]
                            ],
                            [
                                sym("store"),
                                sym("i8"),
                                [sym("i64->ptr"), [sym("+"), sym("p"), sym("step")]],
                                0,
                                [sym("trunc"), sym("i8"), [sym("call"), "rt_w1r5_clamp255", [sym("-"), sym("q1"), sym("a2")]]]
                            ],
                            [
                                sym("store"),
                                sym("i8"),
                                [sym("i64->ptr"), [sym("+"), sym("p"), sym("s2")]],
                                0,
                                [sym("trunc"), sym("i8"), [sym("call"), "rt_w1r5_clamp255", [sym("-"), sym("q2"), sym("a3")]]]
                            ]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("fw"), sym("i64"), [sym("call"), "rt_w1r5_clamp_s8", [sym("*"), 3, sym("dq0")]]],
                                [
                                    sym("a1"),
                                    sym("i64"),
                                    [sym("sar"), [sym("call"), "rt_w1r5_clamp_s8", [sym("+"), sym("fw"), 4]], 3]
                                ],
                                [
                                    sym("a2"),
                                    sym("i64"),
                                    [sym("sar"), [sym("call"), "rt_w1r5_clamp_s8", [sym("+"), sym("fw"), 3]], 3]
                                ],
                                [sym("a3"), sym("i64"), [sym("sar"), [sym("+"), sym("a1"), 1], 1]]
                            ],
                            [
                                sym("store"),
                                sym("i8"),
                                [sym("i64->ptr"), [sym("-"), sym("p"), sym("s2")]],
                                0,
                                [sym("trunc"), sym("i8"), [sym("call"), "rt_w1r5_clamp255", [sym("+"), sym("p1"), sym("a3")]]]
                            ],
                            [
                                sym("store"),
                                sym("i8"),
                                [sym("i64->ptr"), [sym("-"), sym("p"), sym("step")]],
                                0,
                                [sym("trunc"), sym("i8"), [sym("call"), "rt_w1r5_clamp255", [sym("+"), sym("p0"), sym("a2")]]]
                            ],
                            [
                                sym("store"),
                                sym("i8"),
                                [sym("i64->ptr"), sym("p")],
                                0,
                                [sym("trunc"), sym("i8"), [sym("call"), "rt_w1r5_clamp255", [sym("-"), sym("q0"), sym("a1")]]]
                            ],
                            [
                                sym("store"),
                                sym("i8"),
                                [sym("i64->ptr"), [sym("+"), sym("p"), sym("step")]],
                                0,
                                [sym("trunc"), sym("i8"), [sym("call"), "rt_w1r5_clamp255", [sym("-"), sym("q1"), sym("a3")]]]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Portable exact scalar VP8 normal loop filter across `count` (8 or 16) lines.
# local
def xa_air_rt_w1r5_vp8_lpf_sw_routine():
    return [
        sym("routine"),
        "rt_w1r5_vp8_lpf_sw",
        [
            [sym("mode"), sym("i64")],
            [sym("dp"), sym("i64")],
            [sym("stride"), sym("i64")],
            [sym("cnt"), sym("i64")],
            [sym("blh"), sym("i64")]
        ],
        sym("->"),
        None,
        [sym("attrs"), sym("noguard")],
        [
            sym("let*"),
            [
                [sym("is_mb"), sym("i64"), [sym("if"), [sym("<"), sym("mode"), 2], 1, 0]],
                [sym("is_v"), sym("i64"), [sym("and"), sym("mode"), 1]],
                [sym("tap_step"), sym("i64"), [sym("if"), [sym("!="), sym("is_v"), 0], 1, sym("stride")]],
                [sym("line_step"), sym("i64"), [sym("if"), [sym("!="), sym("is_v"), 0], sym("stride"), 1]],
                [sym("blim"), sym("i64"), [sym("and"), [sym("shr"), sym("blh"), 16], 255]],
                [sym("thresh2"), sym("i64"), [sym("+"), [sym("shl"), sym("blim"), 1], 1]],
                [sym("lim"), sym("i64"), [sym("and"), [sym("shr"), sym("blh"), 8], 255]],
                [sym("hev"), sym("i64"), [sym("and"), sym("blh"), 255]],
                [sym("i"), sym("i64"), 0]
            ],
            [
                sym("while"),
                [sym("<"), sym("i"), sym("cnt")],
                [
                    sym("call-void"),
                    "rt_w1r5_vp8_lpf_line",
                    sym("is_mb"),
                    [sym("+"), sym("dp"), [sym("*"), sym("i"), sym("line_step")]],
                    sym("tap_step"),
                    sym("thresh2"),
                    sym("lim"),
                    sym("hev")
                ],
                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
            ]
        ]
    ]

# Checked VP8 normal loop filter entrypoint: validates tags, H/V row-local column bounds, fuel, and dispatches HW.
# local
def xa_air_rt_w1r5_vp8_lpf_routine():
    return [
        sym("routine"),
        "rt_w1r5_vp8_lpf",
        [
            [sym("mode_v"), sym("val")],
            [sym("dst"), sym("val")],
            [sym("doff_v"), sym("val")],
            [sym("stride_v"), sym("val")],
            [sym("cnt_v"), sym("val")],
            [sym("blh_v"), sym("val")],
            [sym("affine"), sym("i64")]
        ],
        sym("->"),
        [sym("val")],
        [
            sym("let"),
            [[sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]]],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("and"), sym("dw"), 7], 5],
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], -5], 248], 248]
                ],
                [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
            ],
            [
                sym("if"),
                [sym("!="), [sym("and"), [sym("val->i64"), sym("mode_v")], 7], 0],
                [sym("tailcall"), "rt_w1d_err_not_num_val"]
            ],
            [
                sym("if"),
                [
                    sym("!="),
                    [
                        sym("and"),
                        [
                            sym("or"),
                            [sym("val->i64"), sym("doff_v")],
                            [
                                sym("or"),
                                [sym("val->i64"), sym("stride_v")],
                                [sym("or"), [sym("val->i64"), sym("cnt_v")], [sym("val->i64"), sym("blh_v")]]
                            ]
                        ],
                        7
                    ],
                    0
                ],
                [sym("tailcall"), "rt_prim_oob_val"]
            ],
            [
                sym("let*"),
                [
                    [sym("mode"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("mode_v")], 3]],
                    [sym("doff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("doff_v")], 3]],
                    [sym("stride"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("stride_v")], 3]],
                    [sym("cnt"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("cnt_v")], 3]],
                    [sym("blh"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("blh_v")], 3]],
                    [sym("blim"), sym("i64"), [sym("and"), [sym("shr"), sym("blh"), 16], 255]],
                    [sym("lim"), sym("i64"), [sym("and"), [sym("shr"), sym("blh"), 8], 255]],
                    [sym("hev"), sym("i64"), [sym("and"), sym("blh"), 255]],
                    [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3]],
                    [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("u>"), sym("mode"), 3],
                        [sym("and"), [sym("!="), sym("cnt"), 8], [sym("!="), sym("cnt"), 16]],
                        [sym("u>"), sym("blim"), 193],
                        [sym("u>"), sym("lim"), 63],
                        [sym("u>"), sym("hev"), 2],
                        [
                            sym("!="),
                            sym("blh"),
                            [sym("or"), [sym("shl"), sym("blim"), 16], [sym("or"), [sym("shl"), sym("lim"), 8], sym("hev")]]
                        ],
                        [sym("u>"), sym("doff"), sym("dlen")]
                    ],
                    [sym("tailcall"), "rt_prim_oob_val"]
                ],
                [
                    sym("if"),
                    [sym("=="), [sym("and"), sym("mode"), 1], 0],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("<"), sym("stride"), sym("cnt")],
                            [sym("u>"), sym("stride"), [sym("shr"), sym("dlen"), 2]],
                            [sym("u<"), sym("doff"), [sym("shl"), sym("stride"), 2]],
                            [sym("<"), [sym("-"), sym("dlen"), sym("doff")], sym("cnt")],
                            [
                                sym("u>"),
                                [sym("*"), 3, sym("stride")],
                                [sym("-"), [sym("-"), sym("dlen"), sym("doff")], sym("cnt")]
                            ],
                            [sym("u>"), [sym("urem"), sym("doff"), sym("stride")], [sym("-"), sym("stride"), sym("cnt")]]
                        ],
                        [sym("tailcall"), "rt_prim_oob_val"]
                    ],
                    [
                        sym("progn"),
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("<"), sym("dlen"), 8],
                                [sym("<"), sym("stride"), 8],
                                [sym("u>"), sym("stride"), [sym("udiv"), [sym("-"), sym("dlen"), 4], [sym("-"), sym("cnt"), 1]]],
                                [sym("<"), sym("doff"), 4],
                                [sym("<"), [sym("-"), sym("dlen"), sym("doff")], 4],
                                [
                                    sym("u>"),
                                    [sym("*"), [sym("-"), sym("cnt"), 1], sym("stride")],
                                    [sym("-"), [sym("-"), sym("dlen"), sym("doff")], 4]
                                ]
                            ],
                            [sym("tailcall"), "rt_prim_oob_val"]
                        ],
                        [
                            sym("let"),
                            [[sym("col"), sym("i64"), [sym("urem"), sym("doff"), sym("stride")]]],
                            [
                                sym("if"),
                                [sym("or"), [sym("<"), sym("col"), 4], [sym("u>"), sym("col"), [sym("-"), sym("stride"), 4]]],
                                [sym("tailcall"), "rt_prim_oob_val"]
                            ]
                        ]
                    ]
                ],
                [sym("if"), [sym("=="), sym("sb"), 2], [sym("call-void"), "rt_w1d_sb_charge", 4]],
                [
                    sym("let*"),
                    [
                        [
                            sym("in_p"),
                            sym("i64"),
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("!="), sym("affine"), 0],
                                    [sym("!="), sym("sb"), 2],
                                    [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), sym("dw"), 5]], 1]
                                ],
                                1,
                                0
                            ]
                        ],
                        [
                            sym("out"),
                            sym("val"),
                            [
                                sym("if"),
                                [sym("!="), sym("in_p"), 0],
                                sym("dst"),
                                [sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
                            ]
                        ],
                        [sym("dp"), sym("i64"), [sym("+"), [sym("+"), [sym("val->i64"), sym("out")], 11], sym("doff")]],
                        [sym("done"), sym("i64"), 0],
                        [sym("mc"), sym("i64"), [sym("or"), sym("mode"), [sym("shl"), sym("cnt"), 4]]]
                    ],
                    [
                        sym("impl"),
                        [
                            sym("wasm32"),
                            [
                                sym("if"),
                                [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 1], 0],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("hd"),
                                            sym("i64"),
                                            [
                                                sym("call"),
                                                "rt_r5_vp8_lpf_hw",
                                                [sym("or"), sym("mc"), 4096],
                                                sym("dp"),
                                                sym("stride"),
                                                sym("blh")
                                            ]
                                        ]
                                    ],
                                    [sym("if"), [sym(">"), sym("hd"), 0], [sym("set!"), sym("done"), sym("hd")]]
                                ]
                            ]
                        ],
                        [sym("windows"), [sym("progn")]],
                        [
                            sym("aarch64"),
                            [
                                sym("if"),
                                [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 4], 0],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("hd"),
                                            sym("i64"),
                                            [
                                                sym("call"),
                                                "rt_r5_vp8_lpf_hw",
                                                [sym("or"), sym("mc"), 4096],
                                                sym("dp"),
                                                sym("stride"),
                                                sym("blh")
                                            ]
                                        ]
                                    ],
                                    [sym("if"), [sym(">"), sym("hd"), 0], [sym("set!"), sym("done"), sym("hd")]]
                                ]
                            ]
                        ],
                        [
                            sym("portable"),
                            [
                                sym("let"),
                                [[sym("fl"), sym("i64"), [sym("call"), "rt_w1f_media_hw_flags"]]],
                                [
                                    sym("if"),
                                    [sym("!="), [sym("and"), sym("fl"), 12], 0],
                                    [
                                        sym("let*"),
                                        [
                                            [sym("hm"), sym("i64"), [sym("if"), [sym("!="), [sym("and"), sym("fl"), 4], 0], 2, 1]],
                                            [
                                                sym("hd"),
                                                sym("i64"),
                                                [
                                                    sym("call"),
                                                    "rt_r5_vp8_lpf_hw",
                                                    [sym("or"), sym("mc"), [sym("shl"), sym("hm"), 12]],
                                                    sym("dp"),
                                                    sym("stride"),
                                                    sym("blh")
                                                ]
                                            ]
                                        ],
                                        [sym("if"), [sym(">"), sym("hd"), 0], [sym("set!"), sym("done"), sym("hd")]]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("done"), 0],
                        [
                            sym("call-void"),
                            "rt_w1r5_vp8_lpf_sw",
                            sym("mode"),
                            sym("dp"),
                            sym("stride"),
                            sym("cnt"),
                            sym("blh")
                        ]
                    ],
                    [sym("ret"), sym("out")]
                ]
            ]
        ]
    ]

# Build one shared/affine pair of 9-arg R5 codec entrypoints tailcalling `target` with affine 0 or 1.
# local
def xa_air_rt_w1r5_mk_pair(sfx, target):
    return [
        [sym("routine"), ("rt_b_r5_" + sfx), [[sym("flt"), sym("val")], [sym("bpp"), sym("val")], [sym("dst"), sym("val")], [sym("doff"), sym("val")], [sym("raw"), sym("val")], [sym("roff"), sym("val")], [sym("prev"), sym("val")], [sym("poff"), sym("val")], [sym("rb"), sym("val")]], sym("->"), [sym("val")], [sym("attrs"), sym("noguard")], [sym("tailcall"), target, sym("flt"), sym("bpp"), sym("dst"), sym("doff"), sym("raw"), sym("roff"), sym("prev"), sym("poff"), sym("rb"), 0]],
        [sym("routine"), ("rt_fbip_r5_" + sfx), [[sym("flt"), sym("val")], [sym("bpp"), sym("val")], [sym("dst"), sym("val")], [sym("doff"), sym("val")], [sym("raw"), sym("val")], [sym("roff"), sym("val")], [sym("prev"), sym("val")], [sym("poff"), sym("val")], [sym("rb"), sym("val")]], sym("->"), [sym("val")], [sym("attrs"), sym("noguard")], [sym("tailcall"), target, sym("flt"), sym("bpp"), sym("dst"), sym("doff"), sym("raw"), sym("roff"), sym("prev"), sym("poff"), sym("rb"), 1]]
    ]

# Build all per-codec specialized R5 entrypoints for automatic dead-code tree-shaking.
# local
def xa_air_rt_w1r5_split_entries(specs, acc):
    if (specs is None):
        return acc
    else:
        return xa_air_rt_w1r5_split_entries(tail(specs), append(xa_air_rt_w1r5_mk_pair(head(head(specs)), tail(head(specs))), acc))

# Shared and affine FBIP entrypoints for all 5 R5 codec builtins plus per-codec tree-shaken entrypoints.
# local
def xa_air_rt_w1r5_entries():
    return append(
        xa_air_rt_w1r5_split_entries([
            cons("png_core", "rt_w1r5_png_core"),
            cons("pal8_rows", "rt_w1r5_pal8_rows_ext"),
            cons("alpha_splice", "rt_w1r5_alpha_splice_ext"),
            cons("media_row", "rt_w1r5_media_row_ext"),
            cons("media_ext", "rt_w1r5_media_ext"),
            cons("color_row", "rt_w1r5_color_row_ext"),
            cons("color_strip420", "rt_w1r5_color_strip420_ext"),
            cons("vp8_fancy_strip", "rt_w1r5_vp8_fancy_strip_ext"),
            cons("color_strip_rgb420", "rt_w1r5_color_strip_rgb420_ext"),
            cons("color_ext", "rt_w1r5_color_ext"),
            cons("inflate_ext", "rt_w1r5_inflate_ext"),
            cons("jpeg_emit_ext", "rt_w1r5_jpeg_emit_ext"),
            cons("jpeg_enc_row_ext", "rt_w1r5_jpeg_enc_row_ext"),
            cons("jpeg_dec_ext", "rt_w1r5_jpeg_dec_ext"),
            cons("vp8l_dec_ext", "rt_w1r5_vp8l_dec_ext"),
            cons("vp8l_xform_u8_ext", "rt_w1r5_vp8l_xform_u8_ext"),
            cons("jpeg_prog_ext", "rt_w1r5_jpeg_prog_ext"),
            cons("vp8_ext", "rt_w1r5_vp8_ext")
        ], None),
        [
            [
                sym("routine"),
                "rt_b_u8_vec_png_unfilter_row",
                [
                    [sym("flt"), sym("val")],
                    [sym("bpp"), sym("val")],
                    [sym("dst"), sym("val")],
                    [sym("doff"), sym("val")],
                    [sym("raw"), sym("val")],
                    [sym("roff"), sym("val")],
                    [sym("prev"), sym("val")],
                    [sym("poff"), sym("val")],
                    [sym("rb"), sym("val")]
                ],
                sym("->"),
                [sym("val")],
                [sym("attrs"), sym("noguard")],
                [
                    sym("tailcall"),
                    "rt_w1r5_png_unfilter",
                    sym("flt"),
                    sym("bpp"),
                    sym("dst"),
                    sym("doff"),
                    sym("raw"),
                    sym("roff"),
                    sym("prev"),
                    sym("poff"),
                    sym("rb"),
                    0
                ]
            ],
            [
                sym("routine"),
                "rt_fbip_u8_vec_png_unfilter_row",
                [
                    [sym("flt"), sym("val")],
                    [sym("bpp"), sym("val")],
                    [sym("dst"), sym("val")],
                    [sym("doff"), sym("val")],
                    [sym("raw"), sym("val")],
                    [sym("roff"), sym("val")],
                    [sym("prev"), sym("val")],
                    [sym("poff"), sym("val")],
                    [sym("rb"), sym("val")]
                ],
                sym("->"),
                [sym("val")],
                [sym("attrs"), sym("noguard")],
                [
                    sym("tailcall"),
                    "rt_w1r5_png_unfilter",
                    sym("flt"),
                    sym("bpp"),
                    sym("dst"),
                    sym("doff"),
                    sym("raw"),
                    sym("roff"),
                    sym("prev"),
                    sym("poff"),
                    sym("rb"),
                    1
                ]
            ],
            [
                sym("routine"),
                "rt_b_i32_vec_vp8l_xform",
                [
                    [sym("op"), sym("val")],
                    [sym("dst"), sym("val")],
                    [sym("doff"), sym("val")],
                    [sym("prev"), sym("val")],
                    [sym("poff"), sym("val")],
                    [sym("px"), sym("val")]
                ],
                sym("->"),
                [sym("val")],
                [sym("attrs"), sym("noguard")],
                [
                    sym("tailcall"),
                    "rt_w1r5_vp8l_xform",
                    sym("op"),
                    sym("dst"),
                    sym("doff"),
                    sym("prev"),
                    sym("poff"),
                    sym("px"),
                    0
                ]
            ],
            [
                sym("routine"),
                "rt_fbip_i32_vec_vp8l_xform",
                [
                    [sym("op"), sym("val")],
                    [sym("dst"), sym("val")],
                    [sym("doff"), sym("val")],
                    [sym("prev"), sym("val")],
                    [sym("poff"), sym("val")],
                    [sym("px"), sym("val")]
                ],
                sym("->"),
                [sym("val")],
                [sym("attrs"), sym("noguard")],
                [
                    sym("tailcall"),
                    "rt_w1r5_vp8l_xform",
                    sym("op"),
                    sym("dst"),
                    sym("doff"),
                    sym("prev"),
                    sym("poff"),
                    sym("px"),
                    1
                ]
            ],
            [
                sym("routine"),
                "rt_b_i32_vec_jpeg_idct8x8",
                [
                    [sym("dst"), sym("val")],
                    [sym("doff"), sym("val")],
                    [sym("stride4"), sym("val")],
                    [sym("coeffs"), sym("val")],
                    [sym("coff"), sym("val")]
                ],
                sym("->"),
                [sym("val")],
                [sym("attrs"), sym("noguard")],
                [
                    sym("tailcall"),
                    "rt_w1r5_idct8x8",
                    sym("dst"),
                    sym("doff"),
                    sym("stride4"),
                    sym("coeffs"),
                    sym("coff"),
                    0
                ]
            ],
            [
                sym("routine"),
                "rt_fbip_i32_vec_jpeg_idct8x8",
                [
                    [sym("dst"), sym("val")],
                    [sym("doff"), sym("val")],
                    [sym("stride4"), sym("val")],
                    [sym("coeffs"), sym("val")],
                    [sym("coff"), sym("val")]
                ],
                sym("->"),
                [sym("val")],
                [sym("attrs"), sym("noguard")],
                [
                    sym("tailcall"),
                    "rt_w1r5_idct8x8",
                    sym("dst"),
                    sym("doff"),
                    sym("stride4"),
                    sym("coeffs"),
                    sym("coff"),
                    1
                ]
            ],
            [
                sym("routine"),
                "rt_b_i64_vec_jpeg_fdct8x8",
                [
                    [sym("ws"), sym("val")],
                    [sym("coff"), sym("val")],
                    [sym("src"), sym("val")],
                    [sym("soff"), sym("val")],
                    [sym("stride"), sym("val")],
                    [sym("quant"), sym("val")],
                    [sym("qoff"), sym("val")]
                ],
                sym("->"),
                [sym("val")],
                [sym("attrs"), sym("noguard")],
                [
                    sym("tailcall"),
                    "rt_w1r5_fdct8x8",
                    sym("ws"),
                    sym("coff"),
                    sym("src"),
                    sym("soff"),
                    sym("stride"),
                    sym("quant"),
                    sym("qoff"),
                    0
                ]
            ],
            [
                sym("routine"),
                "rt_fbip_i64_vec_jpeg_fdct8x8",
                [
                    [sym("ws"), sym("val")],
                    [sym("coff"), sym("val")],
                    [sym("src"), sym("val")],
                    [sym("soff"), sym("val")],
                    [sym("stride"), sym("val")],
                    [sym("quant"), sym("val")],
                    [sym("qoff"), sym("val")]
                ],
                sym("->"),
                [sym("val")],
                [sym("attrs"), sym("noguard")],
                [
                    sym("tailcall"),
                    "rt_w1r5_fdct8x8",
                    sym("ws"),
                    sym("coff"),
                    sym("src"),
                    sym("soff"),
                    sym("stride"),
                    sym("quant"),
                    sym("qoff"),
                    1
                ]
            ],
            [
                sym("routine"),
                "rt_b_u8_vec_vp8_lpf",
                [
                    [sym("mode"), sym("val")],
                    [sym("dst"), sym("val")],
                    [sym("doff"), sym("val")],
                    [sym("stride"), sym("val")],
                    [sym("cnt"), sym("val")],
                    [sym("blh"), sym("val")]
                ],
                sym("->"),
                [sym("val")],
                [sym("attrs"), sym("noguard")],
                [
                    sym("tailcall"),
                    "rt_w1r5_vp8_lpf",
                    sym("mode"),
                    sym("dst"),
                    sym("doff"),
                    sym("stride"),
                    sym("cnt"),
                    sym("blh"),
                    0
                ]
            ],
            [
                sym("routine"),
                "rt_fbip_u8_vec_vp8_lpf",
                [
                    [sym("mode"), sym("val")],
                    [sym("dst"), sym("val")],
                    [sym("doff"), sym("val")],
                    [sym("stride"), sym("val")],
                    [sym("cnt"), sym("val")],
                    [sym("blh"), sym("val")]
                ],
                sym("->"),
                [sym("val")],
                [sym("attrs"), sym("noguard")],
                [
                    sym("tailcall"),
                    "rt_w1r5_vp8_lpf",
                    sym("mode"),
                    sym("dst"),
                    sym("doff"),
                    sym("stride"),
                    sym("cnt"),
                    sym("blh"),
                    1
                ]
            ]
        ]
    )

# Assemble all Wave 13 R5 runtime routines into one flat list appended to xa-air-rt-w1f-routines.
def xa_air_rt_w1r5_routines():
    return append(
        [xa_air_rt_w1r5_clone_i64v_routine()],
        append(
            xa_air_rt_w1r5_hw_stubs(),
            append(
                [
                    xa_air_rt_w1r5_png_sw_routine(),
                    xa_air_rt_w1r5_media_ext_sw_routine(),
                    xa_air_rt_w1r5_pal8_rows_routine(),
                    xa_air_rt_w1r5_pal8_rows_ext_routine(),
                    xa_air_rt_w1r5_alpha_splice_ext_routine(),
                    xa_air_rt_w1r5_media_row_ext_routine(),
                    xa_air_rt_w1r5_media_ext_routine(),
                    xa_air_rt_w1r5_color_sw_routine(),
                    xa_air_rt_w1r5_color420_dir_sw_routine(),
                    xa_air_rt_w1r5_color_strip420_routine(),
                    xa_air_rt_w1r5_vp8_fancy_dir_sw_routine(),
                    xa_air_rt_w1r5_vp8_fancy_strip_routine(),
                    xa_air_rt_w1r5_color_strip_rgb420_routine(),
                    xa_air_rt_w1r5_color_strip_ext_routine("rt_w1r5_color_strip420_ext", "rt_w1r5_color_strip420", 10, 11, True),
                    xa_air_rt_w1r5_color_strip_ext_routine("rt_w1r5_vp8_fancy_strip_ext", "rt_w1r5_vp8_fancy_strip", 10, 15, True),
                    xa_air_rt_w1r5_color_strip_ext_routine("rt_w1r5_color_strip_rgb420_ext", "rt_w1r5_color_strip_rgb420", 11, 11, None),
                    xa_air_rt_w1r5_color_row_ext_routine(),
                    xa_air_rt_w1r5_color_ext_routine(),
                    xa_air_rt_w1r5_inflate_ext_routine(),
                    xa_air_rt_w1r5_jpeg_emit_ext_routine(),
                    xa_air_rt_w1r5_jpeg_enc_row_ext_routine(),
                    xa_air_rt_w1r5_jpeg_dec_ext_routine(),
                    xa_air_rt_w1r5_vp8l_dec_ext_routine(),
                    xa_air_rt_w1r5_vp8l_xform_u8_routine(),
                    xa_air_rt_w1r5_jpeg_prog_dc_routine(),
                    xa_air_rt_w1r5_jpeg_prog_dc_sc_routine(),
                    xa_air_rt_w1r5_jpeg_prog_safe_routine(),
                    xa_air_rt_w1r5_jpeg_prog_ext_routine(),
                    xa_air_rt_w1r5_vp8_lpf_plane_routine(),
                    xa_air_rt_w1r5_vp8_p0_row_routine(),
                    xa_air_rt_w1r5_vp8_ext_routine(),
                    xa_air_rt_w1r5_png_core_routine(),
                    xa_air_rt_w1r5_png_routine(),
                    xa_air_rt_w1r5_vp8l_avg2_routine(),
                    xa_air_rt_w1r5_vp8l_add_routine(),
                    xa_air_rt_w1r5_vp8l_sad_routine(),
                    xa_air_rt_w1r5_vp8l_clamp_routine(),
                    xa_air_rt_w1r5_vp8l_sw_routine(),
                    xa_air_rt_w1r5_vp8l_routine(),
                    xa_air_rt_w1r5_clamp255_routine(),
                    xa_air_rt_w1r5_idct_sw_routine(),
                    xa_air_rt_w1r5_idct_routine(),
                    xa_air_rt_w1r5_quant1_routine(),
                    xa_air_rt_w1r5_nat_to_zz_routine(),
                    xa_air_rt_w1r5_fdct_sw_routine(),
                    xa_air_rt_w1r5_fdct_chkq_sw_routine(),
                    xa_air_rt_w1r5_fdct_routine(),
                    xa_air_rt_w1r5_clamp_s8_routine(),
                    xa_air_rt_w1r5_adiff_routine(),
                    xa_air_rt_w1r5_vp8_lpf_line_routine(),
                    xa_air_rt_w1r5_vp8_lpf_sw_routine(),
                    xa_air_rt_w1r5_vp8_lpf_routine()
                ],
                xa_air_rt_w1r5_entries()
            )
        )
    )

