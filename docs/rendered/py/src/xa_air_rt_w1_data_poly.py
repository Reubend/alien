# [Alien pure view (python) | 33 fns, 0 structs | 0 effectful]
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))

# Part 1 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
# `rt_w1d_eq_bytes` .. `rt_w1d_eq_self_kind` (5 routines), verbatim in template order.
# local
def xa_air_rt_w1d_poly_part_01():
    return [
        [
            sym("routine"),
            "rt_w1d_eq_bytes",
            [[sym("b1"), sym("i64")], [sym("b2"), sym("i64")], [sym("n"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("=="), sym("b1"), sym("b2")], [sym("ret"), 1]],
            [
                sym("if"),
                [sym("and"), [sym(">"), sym("n"), 64], [sym("=="), [sym("tc-load"), sym("sandbox")], 2]],
                [sym("tailcall"), "rt_w1d_eq_bytes_sb", sym("b1"), sym("b2"), sym("n")]
            ],
            [sym("tailcall"), "rt_w1d_eq_bytes_raw", sym("b1"), sym("n"), sym("b2"), sym("n")]
        ],
        [
            sym("routine"),
            "rt_w1d_eq_rec_top",
            [[sym("a"), sym("val")], [sym("b"), sym("val")], [sym("rem"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("s0"), sym("i64"), [sym("tc-load"), sym("stack-limit")]], [sym("slim"), sym("i64"), 0]],
                [
                    sym("if"),
                    [sym("!="), sym("s0"), 0],
                    [
                        sym("let"),
                        [
                            [
                                sym("act"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122888]], 0]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("act"), 0],
                            [sym("set!"), sym("slim"), sym("s0")],
                            [
                                sym("let"),
                                [[sym("sb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 40]]],
                                [
                                    sym("set!"),
                                    sym("slim"),
                                    [sym("if"), [sym("!="), sym("sb"), 0], [sym("+"), sym("sb"), 20480], sym("s0")]
                                ]
                            ]
                        ]
                    ]
                ],
                [sym("tailcall"), "rt_w1d_eq_rec", sym("a"), sym("b"), sym("rem"), sym("slim")]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_eq_cross_struct",
            [
                [sym("rs"), sym("val")],
                [sym("bv"), sym("val")],
                [sym("is_i64"), sym("i64")],
                [sym("nrem"), sym("i64")],
                [sym("slim"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("rp_i"), sym("i64"), [sym("-"), [sym("val->i64"), sym("rs")], 5]],
                    [sym("bp_i"), sym("i64"), [sym("-"), [sym("val->i64"), sym("bv")], 5]],
                    [sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rp_i")], 0]],
                    [sym("n"), sym("i64"), [sym("shr"), [sym("-"), [sym("shr"), sym("hdr"), 8], 8], 3]],
                    [sym("bn"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("bp_i")], 8]]
                ],
                [sym("if"), [sym("!="), sym("n"), sym("bn")], [sym("ret"), 0]],
                [sym("if"), [sym("<="), sym("n"), 0], [sym("ret"), 1]],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("<"), sym("nrem"), 0],
                        [sym("and"), [sym("!="), sym("slim"), 0], [sym("u<="), [sym("fp-get")], sym("slim")]]
                    ],
                    [
                        sym("if"),
                        [sym("!="), [sym("and"), sym("nrem"), 1], 0],
                        [sym("ret"), 2],
                        [sym("progn"), [sym("call-void"), "rt_err_depth"], [sym("ret"), 0]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                    [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), sym("n"), 1]]
                ],
                [
                    sym("let*"),
                    [
                        [sym("s0"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("rp_i")], 8]],
                        [sym("v0"), sym("val"), [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("bp_i")], 0, 8, 16]],
                        [
                            sym("r"),
                            sym("i64"),
                            [sym("call"), "rt_w1d_eq_rec", sym("s0"), sym("v0"), sym("nrem"), sym("slim")]
                        ]
                    ],
                    [sym("if"), [sym("!="), sym("r"), 1], [sym("ret"), sym("r")]]
                ],
                [
                    sym("let"),
                    [[sym("i"), sym("i64"), 1]],
                    [
                        sym("while"),
                        [sym("<"), sym("i"), sym("n")],
                        [
                            sym("let*"),
                            [
                                [sym("rp_c"), sym("i64"), [sym("-"), [sym("val->i64"), sym("rs")], 5]],
                                [sym("bp_c"), sym("i64"), [sym("-"), [sym("val->i64"), sym("bv")], 5]],
                                [
                                    sym("vel"),
                                    sym("val"),
                                    [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("bp_c")], sym("i"), 8, 16]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("is_i64"), 0],
                                [
                                    sym("let"),
                                    [
                                        [sym("rw"), sym("i64"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("rp_c")], sym("i"), 8, 8]],
                                        [sym("vw"), sym("i64"), [sym("val->i64"), sym("vel")]]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("=="), [sym("and"), sym("vw"), 7], 0],
                                        [sym("if"), [sym("!="), sym("rw"), [sym("sar"), sym("vw"), 3]], [sym("ret"), 0]],
                                        [
                                            sym("if"),
                                            [sym("=="), [sym("and"), sym("vw"), 7], 6],
                                            [
                                                sym("let*"),
                                                [
                                                    [sym("qp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("vw"), 6]]],
                                                    [sym("sn"), sym("i64"), [sym("load"), sym("i64"), sym("qp"), 8]],
                                                    [sym("nl"), sym("i64"), [sym("load"), sym("i64"), sym("qp"), 16]]
                                                ],
                                                [sym("if"), [sym("u>"), sym("nl"), 2], [sym("ret"), 0]],
                                                [
                                                    sym("let"),
                                                    [
                                                        [
                                                            sym("mg"),
                                                            sym("i64"),
                                                            [
                                                                sym("if"),
                                                                [sym(">"), sym("nl"), 0],
                                                                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("qp"), 24]],
                                                                0
                                                            ]
                                                        ]
                                                    ],
                                                    [
                                                        sym("if"),
                                                        [sym(">"), sym("nl"), 1],
                                                        [
                                                            sym("set!"),
                                                            sym("mg"),
                                                            [
                                                                sym("or"),
                                                                sym("mg"),
                                                                [sym("shl"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("qp"), 28]], 32]
                                                            ]
                                                        ]
                                                    ],
                                                    [
                                                        sym("if"),
                                                        [sym(">="), sym("sn"), 0],
                                                        [
                                                            sym("if"),
                                                            [sym("or"), [sym("<"), sym("mg"), 0], [sym("!="), sym("rw"), sym("mg")]],
                                                            [sym("ret"), 0]
                                                        ],
                                                        [
                                                            sym("if"),
                                                            [
                                                                sym("or"),
                                                                [sym("u>"), sym("mg"), -9223372036854775808],
                                                                [sym("!="), sym("rw"), [sym("-"), 0, sym("mg")]]
                                                            ],
                                                            [sym("ret"), 0]
                                                        ]
                                                    ]
                                                ]
                                            ],
                                            [sym("ret"), 0]
                                        ]
                                    ]
                                ],
                                [
                                    sym("let"),
                                    [
                                        [sym("rf"), sym("f64"), [sym("loadx"), sym("f64"), [sym("i64->ptr"), sym("rp_c")], sym("i"), 8, 8]],
                                        [sym("vw"), sym("i64"), [sym("val->i64"), sym("vel")]]
                                    ],
                                    [sym("if"), [sym("!="), [sym("and"), sym("vw"), 7], 5], [sym("ret"), 0]],
                                    [
                                        sym("let"),
                                        [[sym("vp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("vw"), 5]]]],
                                        [
                                            sym("if"),
                                            [sym("!="), [sym("and"), [sym("load"), sym("i64"), sym("vp"), 0], 248], 216],
                                            [sym("ret"), 0]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("not"), [sym("f=="), sym("rf"), [sym("load"), sym("f64"), sym("vp"), 8]]],
                                            [sym("ret"), 0]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                    ],
                    [sym("ret"), 1]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_eq_ieee_obj",
            [[sym("w"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [
                        sym("sub"),
                        sym("i64"),
                        [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5]], 0], 248]
                    ]
                ],
                [
                    sym("ret"),
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("=="), sym("sub"), 216],
                            [sym("=="), sym("sub"), 56],
                            [sym("=="), sym("sub"), 88],
                            [sym("=="), sym("sub"), 120]
                        ],
                        1,
                        0
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_eq_self_kind",
            [[sym("w"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("tg"), sym("i64"), [sym("and"), sym("w"), 7]]],
                [sym("if"), [sym("=="), sym("tg"), 1], [sym("ret"), 2]],
                [sym("if"), [sym("!="), sym("tg"), 5], [sym("ret"), 0]],
                [
                    sym("let"),
                    [
                        [
                            sym("sub"),
                            sym("i64"),
                            [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5]], 0], 248]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("=="), sym("sub"), 104], [sym("=="), sym("sub"), 168]],
                        [sym("ret"), 2]
                    ],
                    [sym("tailcall"), "rt_w1d_eq_ieee_obj", sym("w")]
                ]
            ]
        ]
    ]

# Part 2 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
# `rt_w1d_key_eq_rem` .. `rt_w1d_has_nan_mmap` (5 routines), verbatim in template order.
# local
def xa_air_rt_w1d_poly_part_02():
    return [
        [
            sym("routine"),
            "rt_w1d_key_eq_rem",
            [
                [sym("a"), sym("val")],
                [sym("b"), sym("val")],
                [sym("rem"), sym("i64")],
                [sym("slim_in"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("wa"), sym("i64"), [sym("val->i64"), sym("a")]],
                    [sym("wb"), sym("i64"), [sym("val->i64"), sym("b")]],
                    [sym("ta"), sym("i64"), [sym("and"), sym("wa"), 7]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("wa"), sym("wb")],
                    [
                        sym("progn"),
                        [sym("if"), [sym("and"), [sym("!="), sym("ta"), 1], [sym("!="), sym("ta"), 5]], [sym("ret"), 1]],
                        [
                            sym("if"),
                            [sym("=="), sym("ta"), 5],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("sub"),
                                        sym("i64"),
                                        [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wa")], -5], 248]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("!="), sym("sub"), 216],
                                        [sym("!="), sym("sub"), 104],
                                        [sym("!="), sym("sub"), 168],
                                        [sym("!="), sym("sub"), 56],
                                        [sym("!="), sym("sub"), 88],
                                        [sym("!="), sym("sub"), 120]
                                    ],
                                    [sym("ret"), 1]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("<"), sym("slim_in"), 0],
                            [sym("tailcall"), "rt_w1d_eq_rec_top", sym("a"), sym("b"), sym("rem")],
                            [sym("tailcall"), "rt_w1d_eq_rec", sym("a"), sym("b"), sym("rem"), sym("slim_in")]
                        ]
                    ]
                ],
                [sym("if"), [sym("!="), sym("ta"), [sym("and"), sym("wb"), 7]], [sym("ret"), 0]],
                [
                    sym("if"),
                    [sym("=="), sym("ta"), 2],
                    [
                        sym("if"),
                        [sym("!="), [sym("tc-load"), sym("sandbox")], 2],
                        [
                            sym("let"),
                            [[sym("la"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wa")], 6]]],
                            [
                                sym("if"),
                                [sym("!="), sym("la"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wb")], 6]],
                                [sym("ret"), 0]
                            ],
                            [
                                sym("if"),
                                [sym("u<="), sym("la"), 16],
                                [
                                    sym("progn"),
                                    [
                                        sym("if"),
                                        [sym(">="), sym("la"), 8],
                                        [
                                            sym("ret"),
                                            [
                                                sym("if"),
                                                [
                                                    sym("and"),
                                                    [
                                                        sym("=="),
                                                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wa")], 14],
                                                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wb")], 14]
                                                    ],
                                                    [
                                                        sym("=="),
                                                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("wa"), sym("la")]], 6],
                                                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("wb"), sym("la")]], 6]
                                                    ]
                                                ],
                                                1,
                                                0
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym(">="), sym("la"), 4],
                                        [
                                            sym("ret"),
                                            [
                                                sym("if"),
                                                [
                                                    sym("and"),
                                                    [
                                                        sym("=="),
                                                        [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("wa")], 14]],
                                                        [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("wb")], 14]]
                                                    ],
                                                    [
                                                        sym("=="),
                                                        [
                                                            sym("zext"),
                                                            sym("i64"),
                                                            [sym("load"), sym("i32"), [sym("i64->ptr"), [sym("+"), sym("wa"), sym("la")]], 10]
                                                        ],
                                                        [
                                                            sym("zext"),
                                                            sym("i64"),
                                                            [sym("load"), sym("i32"), [sym("i64->ptr"), [sym("+"), sym("wb"), sym("la")]], 10]
                                                        ]
                                                    ]
                                                ],
                                                1,
                                                0
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                sym("tailcall"),
                                "rt_w1d_eq_bytes_raw",
                                [sym("+"), sym("wa"), 14],
                                sym("la"),
                                [sym("+"), sym("wb"), 14],
                                sym("la")
                            ]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("!="), sym("ta"), 1],
                        [sym("!="), sym("ta"), 5],
                        [sym("!="), sym("ta"), 6],
                        [sym("!="), sym("ta"), 2]
                    ],
                    [sym("ret"), 0]
                ],
                [
                    sym("if"),
                    [sym("<"), sym("slim_in"), 0],
                    [sym("tailcall"), "rt_w1d_eq_rec_top", sym("a"), sym("b"), sym("rem")],
                    [sym("tailcall"), "rt_w1d_eq_rec", sym("a"), sym("b"), sym("rem"), sym("slim_in")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_key_eq",
            [[sym("a"), sym("val")], [sym("b"), sym("val")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("wa"), sym("i64"), [sym("val->i64"), sym("a")]],
                    [sym("wb"), sym("i64"), [sym("val->i64"), sym("b")]],
                    [sym("ta"), sym("i64"), [sym("and"), sym("wa"), 7]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("wa"), sym("wb")],
                    [
                        sym("progn"),
                        [sym("if"), [sym("and"), [sym("!="), sym("ta"), 1], [sym("!="), sym("ta"), 5]], [sym("ret"), 1]],
                        [
                            sym("if"),
                            [sym("=="), sym("ta"), 5],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("sub"),
                                        sym("i64"),
                                        [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wa")], -5], 248]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("!="), sym("sub"), 216],
                                        [sym("!="), sym("sub"), 104],
                                        [sym("!="), sym("sub"), 168],
                                        [sym("!="), sym("sub"), 56],
                                        [sym("!="), sym("sub"), 88],
                                        [sym("!="), sym("sub"), 120]
                                    ],
                                    [sym("ret"), 1]
                                ]
                            ]
                        ],
                        [sym("tailcall"), "rt_equal_bool", sym("a"), sym("b")]
                    ]
                ],
                [sym("if"), [sym("!="), sym("ta"), [sym("and"), sym("wb"), 7]], [sym("ret"), 0]],
                [
                    sym("if"),
                    [sym("=="), sym("ta"), 2],
                    [
                        sym("if"),
                        [sym("!="), [sym("tc-load"), sym("sandbox")], 2],
                        [
                            sym("let"),
                            [[sym("la"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wa")], 6]]],
                            [
                                sym("if"),
                                [sym("!="), sym("la"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wb")], 6]],
                                [sym("ret"), 0]
                            ],
                            [
                                sym("if"),
                                [sym("u<="), sym("la"), 16],
                                [
                                    sym("progn"),
                                    [
                                        sym("if"),
                                        [sym(">="), sym("la"), 8],
                                        [
                                            sym("ret"),
                                            [
                                                sym("if"),
                                                [
                                                    sym("and"),
                                                    [
                                                        sym("=="),
                                                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wa")], 14],
                                                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wb")], 14]
                                                    ],
                                                    [
                                                        sym("=="),
                                                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("wa"), sym("la")]], 6],
                                                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("wb"), sym("la")]], 6]
                                                    ]
                                                ],
                                                1,
                                                0
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym(">="), sym("la"), 4],
                                        [
                                            sym("ret"),
                                            [
                                                sym("if"),
                                                [
                                                    sym("and"),
                                                    [
                                                        sym("=="),
                                                        [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("wa")], 14]],
                                                        [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("wb")], 14]]
                                                    ],
                                                    [
                                                        sym("=="),
                                                        [
                                                            sym("zext"),
                                                            sym("i64"),
                                                            [sym("load"), sym("i32"), [sym("i64->ptr"), [sym("+"), sym("wa"), sym("la")]], 10]
                                                        ],
                                                        [
                                                            sym("zext"),
                                                            sym("i64"),
                                                            [sym("load"), sym("i32"), [sym("i64->ptr"), [sym("+"), sym("wb"), sym("la")]], 10]
                                                        ]
                                                    ]
                                                ],
                                                1,
                                                0
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                sym("tailcall"),
                                "rt_w1d_eq_bytes_raw",
                                [sym("+"), sym("wa"), 14],
                                sym("la"),
                                [sym("+"), sym("wb"), 14],
                                sym("la")
                            ]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("!="), sym("ta"), 1],
                        [sym("!="), sym("ta"), 5],
                        [sym("!="), sym("ta"), 6],
                        [sym("!="), sym("ta"), 2]
                    ],
                    [sym("ret"), 0]
                ],
                [sym("tailcall"), "rt_equal_bool", sym("a"), sym("b")]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_nan_cand",
            [[sym("w"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("tg"), sym("i64"), [sym("and"), sym("w"), 7]]],
                [sym("if"), [sym("=="), sym("tg"), 1], [sym("ret"), 1]],
                [sym("if"), [sym("!="), sym("tg"), 5], [sym("ret"), 0]],
                [
                    sym("let*"),
                    [
                        [sym("op"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("w"), 5]]],
                        [sym("sub"), sym("i64"), [sym("and"), [sym("load"), sym("i64"), sym("op"), 0], 248]]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("sub"), 216],
                        [
                            sym("let"),
                            [[sym("fv"), sym("f64"), [sym("load"), sym("f64"), sym("op"), 8]]],
                            [sym("ret"), [sym("if"), [sym("f-ord"), sym("fv"), sym("fv")], 0, 2]]
                        ]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("=="), sym("sub"), 56],
                            [sym("=="), sym("sub"), 88],
                            [sym("=="), sym("sub"), 104],
                            [sym("=="), sym("sub"), 120],
                            [sym("=="), sym("sub"), 168],
                            [sym("=="), sym("sub"), 232]
                        ],
                        [sym("ret"), 1]
                    ],
                    [sym("ret"), 0]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_sb_try_charge",
            [[sym("tc"), sym("i64")], [sym("cost"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 320]], 0], 2],
                [
                    sym("let"),
                    [
                        [
                            sym("cur"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 328]], 0]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("<"), sym("cur"), sym("cost")],
                        [
                            sym("progn"),
                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 328]], 0, -1],
                            [sym("ret"), 0]
                        ]
                    ],
                    [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), [sym("+"), sym("tc"), 328]],
                        0,
                        [sym("-"), sym("cur"), sym("cost")]
                    ]
                ]
            ],
            [sym("ret"), 1]
        ],
        [
            sym("routine"),
            "rt_w1d_has_nan_mmap",
            [[sym("tc"), sym("i64")], [sym("nbytes"), sym("i64")], [sym("other_bytes"), sym("i64")]],
            sym("->"),
            [sym("i64"), sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("sb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 320]], 0]]],
                [
                    sym("if"),
                    [sym("=="), sym("sb"), 2],
                    [
                        sym("let*"),
                        [
                            [sym("total"), sym("i64"), [sym("+"), sym("nbytes"), sym("other_bytes")]],
                            [sym("cur_hp"), sym("i64"), [sym("hp-get")]],
                            [
                                sym("sbhp"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 408]], 0]
                            ],
                            [
                                sym("used"),
                                sym("i64"),
                                [sym("if"), [sym("u>"), sym("cur_hp"), sym("sbhp")], [sym("-"), sym("cur_hp"), sym("sbhp")], 0]
                            ],
                            [
                                sym("mlft"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 336]], 0]
                            ]
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("u>"), sym("total"), 67108864],
                                [sym("u>"), sym("used"), sym("mlft")],
                                [sym("u>"), sym("total"), [sym("-"), sym("mlft"), sym("used")]]
                            ],
                            [sym("ret"), 0, 3]
                        ]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("m"), sym("i64"), [sym("sys"), sym("mmap"), 0, sym("nbytes"), 3, 34, -1, 0]]],
                    [
                        sym("if"),
                        [sym("or"), [sym("<="), sym("m"), 0], [sym("u>"), sym("m"), -4096]],
                        [sym("ret"), 0, [sym("if"), [sym("=="), sym("sb"), 2], 3, 4]]
                    ],
                    [sym("ret"), sym("m"), 0]
                ]
            ]
        ]
    ]

# Part 3 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
# `rt_w1d_has_nan_v_grow` .. `rt_w1d_eq_self_fast` (4 routines), verbatim in template order.
# local
def xa_air_rt_w1d_poly_part_03():
    return [
        [
            sym("routine"),
            "rt_w1d_has_nan_v_grow",
            [
                [sym("tc"), sym("i64")],
                [sym("v_ptr"), sym("i64")],
                [sym("v_cap"), sym("i64")],
                [sym("other_bytes"), sym("i64")]
            ],
            sym("->"),
            [sym("i64"), sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("u>="), sym("v_cap"), 67108864],
                [
                    sym("ret"),
                    0,
                    [
                        sym("if"),
                        [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 320]], 0], 2],
                        3,
                        4
                    ]
                ]
            ],
            [
                sym("let*"),
                [
                    [
                        sym("ncap"),
                        sym("i64"),
                        [sym("if"), [sym("=="), sym("v_cap"), 64], 512, [sym("shl"), sym("v_cap"), 1]]
                    ],
                    [sym("nbytes"), sym("i64"), [sym("shl"), sym("ncap"), 3]],
                    [
                        sym("old_b"),
                        sym("i64"),
                        [sym("if"), [sym("=="), sym("v_cap"), 64], 0, [sym("shl"), sym("v_cap"), 3]]
                    ]
                ],
                [
                    sym("let-mv"),
                    [[sym("nv"), sym("i64")], [sym("err"), sym("i64")]],
                    [
                        sym("call"),
                        "rt_w1d_has_nan_mmap",
                        sym("tc"),
                        sym("nbytes"),
                        [sym("+"), sym("other_bytes"), sym("old_b")]
                    ],
                    [sym("if"), [sym("!="), sym("err"), 0], [sym("ret"), 0, sym("err")]],
                    [
                        sym("let"),
                        [[sym("nmask"), sym("i64"), [sym("-"), sym("ncap"), 1]], [sym("ri"), sym("i64"), 0]],
                        [
                            sym("while"),
                            [sym("<"), sym("ri"), sym("v_cap")],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("ek"),
                                        sym("i64"),
                                        [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("v_ptr")], sym("ri"), 8, 0]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), sym("ek"), 0],
                                    [
                                        sym("let*"),
                                        [
                                            [sym("rk"), sym("i64"), [sym("shr"), sym("ek"), 3]],
                                            [
                                                sym("rj"),
                                                sym("i64"),
                                                [
                                                    sym("and"),
                                                    [sym("*"), [sym("xor"), sym("rk"), [sym("shr"), sym("rk"), 30]], -7046029254386353131],
                                                    sym("nmask")
                                                ]
                                            ]
                                        ],
                                        [
                                            sym("while"),
                                            [sym("!="), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("nv")], sym("rj"), 8, 0], 0],
                                            [sym("set!"), sym("rj"), [sym("and"), [sym("+"), sym("rj"), 1], sym("nmask")]]
                                        ],
                                        [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("nv")], sym("rj"), 8, 0, sym("ek")]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("ri"), [sym("+"), sym("ri"), 1]]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("!="), sym("v_cap"), 64],
                        [sym("sys-void"), sym("munmap"), sym("v_ptr"), [sym("shl"), sym("v_cap"), 3]]
                    ],
                    [sym("ret"), sym("nv"), 0]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_has_nan_s_grow",
            [
                [sym("tc"), sym("i64")],
                [sym("s_ptr"), sym("i64")],
                [sym("s_cap"), sym("i64")],
                [sym("s_len"), sym("i64")],
                [sym("other_bytes"), sym("i64")]
            ],
            sym("->"),
            [sym("i64"), sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("u>="), sym("s_cap"), 67108864],
                [
                    sym("ret"),
                    0,
                    [
                        sym("if"),
                        [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 320]], 0], 2],
                        3,
                        4
                    ]
                ]
            ],
            [
                sym("let*"),
                [
                    [
                        sym("ncap"),
                        sym("i64"),
                        [sym("if"), [sym("=="), sym("s_cap"), 64], 512, [sym("shl"), sym("s_cap"), 1]]
                    ],
                    [sym("nbytes"), sym("i64"), [sym("shl"), sym("ncap"), 3]],
                    [
                        sym("old_b"),
                        sym("i64"),
                        [sym("if"), [sym("=="), sym("s_cap"), 64], 0, [sym("shl"), sym("s_cap"), 3]]
                    ]
                ],
                [
                    sym("let-mv"),
                    [[sym("ns"), sym("i64")], [sym("err"), sym("i64")]],
                    [
                        sym("call"),
                        "rt_w1d_has_nan_mmap",
                        sym("tc"),
                        sym("nbytes"),
                        [sym("+"), sym("other_bytes"), sym("old_b")]
                    ],
                    [sym("if"), [sym("!="), sym("err"), 0], [sym("ret"), 0, sym("err")]],
                    [
                        sym("memcpy"),
                        [sym("i64->ptr"), sym("ns")],
                        [sym("i64->ptr"), sym("s_ptr")],
                        [sym("shl"), sym("s_len"), 3]
                    ],
                    [
                        sym("if"),
                        [sym("!="), sym("s_cap"), 64],
                        [sym("sys-void"), sym("munmap"), sym("s_ptr"), [sym("shl"), sym("s_cap"), 3]]
                    ],
                    [sym("ret"), sym("ns"), 0]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_has_nan_eq",
            [[sym("w"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("ret"), [sym("if"), [sym("=="), [sym("call"), "rt_w1d_has_nan", sym("w")], 0], 1, 0]]
        ],
        [
            sym("routine"),
            "rt_w1d_eq_self_fast",
            [[sym("w"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("tailcall"), "rt_w1d_has_nan_eq", sym("w")]
            ],
            [
                sym("let"),
                [[sym("tg"), sym("i64"), [sym("and"), sym("w"), 7]]],
                [
                    sym("if"),
                    [sym("=="), sym("tg"), 5],
                    [
                        sym("let*"),
                        [
                            [sym("op"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("w"), 5]]],
                            [sym("sub"), sym("i64"), [sym("and"), [sym("load"), sym("i64"), sym("op"), 0], 248]]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("sub"), 216],
                            [
                                sym("let"),
                                [[sym("fv"), sym("f64"), [sym("load"), sym("f64"), sym("op"), 8]]],
                                [sym("ret"), [sym("if"), [sym("f-ord"), sym("fv"), sym("fv")], 1, 0]]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("sub"), 104],
                            [
                                sym("let"),
                                [[sym("n"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 8]]],
                                [sym("if"), [sym("=="), sym("n"), 0], [sym("ret"), 1]],
                                [sym("if"), [sym("u>"), sym("n"), 16], [sym("tailcall"), "rt_w1d_has_nan_eq", sym("w")]],
                                [
                                    sym("let"),
                                    [[sym("k"), sym("i64"), 0]],
                                    [
                                        sym("while"),
                                        [sym("<"), sym("k"), sym("n")],
                                        [
                                            sym("let*"),
                                            [
                                                [sym("el"), sym("i64"), [sym("loadx"), sym("i64"), sym("op"), sym("k"), 8, 16]],
                                                [sym("et"), sym("i64"), [sym("and"), sym("el"), 7]]
                                            ],
                                            [sym("if"), [sym("=="), sym("et"), 1], [sym("tailcall"), "rt_w1d_has_nan_eq", sym("w")]],
                                            [
                                                sym("if"),
                                                [sym("=="), sym("et"), 5],
                                                [
                                                    sym("let*"),
                                                    [
                                                        [sym("ep"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("el"), 5]]],
                                                        [sym("esub"), sym("i64"), [sym("and"), [sym("load"), sym("i64"), sym("ep"), 0], 248]]
                                                    ],
                                                    [
                                                        sym("if"),
                                                        [sym("=="), sym("esub"), 216],
                                                        [
                                                            sym("let"),
                                                            [[sym("fv"), sym("f64"), [sym("load"), sym("f64"), sym("ep"), 8]]],
                                                            [sym("if"), [sym("not"), [sym("f-ord"), sym("fv"), sym("fv")]], [sym("ret"), 0]]
                                                        ],
                                                        [
                                                            sym("if"),
                                                            [
                                                                sym("or"),
                                                                [sym("=="), sym("esub"), 56],
                                                                [sym("=="), sym("esub"), 88],
                                                                [sym("=="), sym("esub"), 104],
                                                                [sym("=="), sym("esub"), 120],
                                                                [sym("=="), sym("esub"), 168],
                                                                [sym("=="), sym("esub"), 232]
                                                            ],
                                                            [sym("tailcall"), "rt_w1d_has_nan_eq", sym("w")]
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                                    ],
                                    [sym("ret"), 1]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("sub"), 168],
                            [
                                sym("if"),
                                [sym("=="), [sym("load"), sym("i64"), sym("op"), 8], 0],
                                [sym("ret"), 1],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("r"),
                                            sym("i64"),
                                            [sym("call"), "rt_w1d_hnode_no_nan", [sym("load"), sym("val"), sym("op"), 16]]
                                        ]
                                    ],
                                    [sym("if"), [sym("!="), sym("r"), 2], [sym("ret"), sym("r")]],
                                    [sym("tailcall"), "rt_w1d_has_nan_eq", sym("w")]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("=="), sym("sub"), 56],
                                [sym("=="), sym("sub"), 88],
                                [sym("=="), sym("sub"), 120],
                                [sym("=="), sym("sub"), 232]
                            ],
                            [sym("tailcall"), "rt_w1d_has_nan_eq", sym("w")]
                        ],
                        [sym("ret"), 1]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("cur"), sym("i64"), sym("w")], [sym("rem"), sym("i64"), 16]],
                    [
                        sym("while"),
                        [sym(">"), sym("rem"), 0],
                        [
                            sym("let*"),
                            [
                                [sym("pp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("cur"), 1]]],
                                [sym("hd"), sym("i64"), [sym("load"), sym("i64"), sym("pp"), 8]],
                                [sym("ht"), sym("i64"), [sym("and"), sym("hd"), 7]]
                            ],
                            [sym("if"), [sym("=="), sym("ht"), 1], [sym("tailcall"), "rt_w1d_has_nan_eq", sym("w")]],
                            [
                                sym("if"),
                                [sym("=="), sym("ht"), 5],
                                [
                                    sym("let*"),
                                    [
                                        [sym("hp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("hd"), 5]]],
                                        [sym("hsub"), sym("i64"), [sym("and"), [sym("load"), sym("i64"), sym("hp"), 0], 248]]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("hsub"), 216],
                                        [
                                            sym("let"),
                                            [[sym("fv"), sym("f64"), [sym("load"), sym("f64"), sym("hp"), 8]]],
                                            [sym("if"), [sym("not"), [sym("f-ord"), sym("fv"), sym("fv")]], [sym("ret"), 0]]
                                        ],
                                        [
                                            sym("if"),
                                            [
                                                sym("or"),
                                                [sym("=="), sym("hsub"), 56],
                                                [sym("=="), sym("hsub"), 88],
                                                [sym("=="), sym("hsub"), 104],
                                                [sym("=="), sym("hsub"), 120],
                                                [sym("=="), sym("hsub"), 168],
                                                [sym("=="), sym("hsub"), 232]
                                            ],
                                            [sym("tailcall"), "rt_w1d_has_nan_eq", sym("w")]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                sym("let*"),
                                [
                                    [sym("tl"), sym("i64"), [sym("load"), sym("i64"), sym("pp"), 16]],
                                    [sym("tt"), sym("i64"), [sym("and"), sym("tl"), 7]]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), sym("tt"), 1],
                                    [
                                        sym("progn"),
                                        [sym("set!"), sym("cur"), sym("tl")],
                                        [sym("set!"), sym("rem"), [sym("-"), sym("rem"), 1]]
                                    ],
                                    [
                                        sym("progn"),
                                        [sym("if"), [sym("!="), sym("tt"), 5], [sym("ret"), 1]],
                                        [
                                            sym("let*"),
                                            [
                                                [sym("tp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("tl"), 5]]],
                                                [sym("tsub"), sym("i64"), [sym("and"), [sym("load"), sym("i64"), sym("tp"), 0], 248]]
                                            ],
                                            [
                                                sym("if"),
                                                [sym("=="), sym("tsub"), 216],
                                                [
                                                    sym("let"),
                                                    [[sym("fv"), sym("f64"), [sym("load"), sym("f64"), sym("tp"), 8]]],
                                                    [sym("ret"), [sym("if"), [sym("f-ord"), sym("fv"), sym("fv")], 1, 0]]
                                                ]
                                            ],
                                            [
                                                sym("if"),
                                                [
                                                    sym("or"),
                                                    [sym("=="), sym("tsub"), 56],
                                                    [sym("=="), sym("tsub"), 88],
                                                    [sym("=="), sym("tsub"), 104],
                                                    [sym("=="), sym("tsub"), 120],
                                                    [sym("=="), sym("tsub"), 168],
                                                    [sym("=="), sym("tsub"), 232]
                                                ],
                                                [sym("tailcall"), "rt_w1d_has_nan_eq", sym("w")]
                                            ],
                                            [sym("ret"), 1]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [sym("tailcall"), "rt_w1d_has_nan_eq", sym("w")]
                ]
            ]
        ]
    ]

# Piece 1 of the oversized `rt_w1d_has_nan` routine form: consecutive child forms of one
# nested list, verbatim, spliced back in order by xa-air-rt-w1d-has-nan-form.
# local
def xa_air_rt_w1d_has_nan_piece_1():
    return [
        sym("let*"),
        [
            [sym("v_ptr"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 512]]],
            [sym("s_ptr"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 512]]],
            [sym("v_cap"), sym("i64"), 64],
            [sym("v_len"), sym("i64"), 0],
            [sym("s_cap"), sym("i64"), 64],
            [sym("s_len"), sym("i64"), 0],
            [sym("cur"), sym("i64"), sym("root_w")],
            [sym("res"), sym("i64"), 0],
            [sym("zi"), sym("i64"), 0]
        ],
        [
            sym("impl"),
            [
                sym("x86-64"),
                [
                    sym("let"),
                    [[sym("vz"), [sym("vec"), sym("i8"), 16], [sym("vbcast"), [sym("vec"), sym("i8"), 16], 0]]],
                    [
                        sym("while"),
                        [sym("<"), sym("zi"), 512],
                        [sym("vstore"), [sym("vec"), sym("i8"), 16], [sym("i64->ptr"), sym("v_ptr")], sym("zi"), sym("vz")],
                        [
                            sym("vstore"),
                            [sym("vec"), sym("i8"), 16],
                            [sym("i64->ptr"), sym("v_ptr")],
                            [sym("+"), sym("zi"), 16],
                            sym("vz")
                        ],
                        [sym("set!"), sym("zi"), [sym("+"), sym("zi"), 32]]
                    ]
                ]
            ],
            [
                sym("aarch64"),
                [
                    sym("let"),
                    [[sym("vz"), [sym("vec"), sym("i8"), 16], [sym("vbcast"), [sym("vec"), sym("i8"), 16], 0]]],
                    [
                        sym("while"),
                        [sym("<"), sym("zi"), 512],
                        [sym("vstore"), [sym("vec"), sym("i8"), 16], [sym("i64->ptr"), sym("v_ptr")], sym("zi"), sym("vz")],
                        [
                            sym("vstore"),
                            [sym("vec"), sym("i8"), 16],
                            [sym("i64->ptr"), sym("v_ptr")],
                            [sym("+"), sym("zi"), 16],
                            sym("vz")
                        ],
                        [sym("set!"), sym("zi"), [sym("+"), sym("zi"), 32]]
                    ]
                ]
            ],
            [
                sym("portable"),
                [
                    sym("while"),
                    [sym("<"), sym("zi"), 64],
                    [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("v_ptr")], sym("zi"), 8, 0, 0],
                    [sym("set!"), sym("zi"), [sym("+"), sym("zi"), 1]]
                ]
            ]
        ]
    ]

# Piece 2 of the oversized `rt_w1d_has_nan` routine form: consecutive child forms of one
# nested list, verbatim, spliced back in order by xa-air-rt-w1d-has-nan-form.
# local
def xa_air_rt_w1d_has_nan_piece_2():
    return [
        sym("while"),
        [sym("=="), 1, 1],
        [
            sym("if"),
            [sym("=="), sym("cur"), 0],
            [
                sym("progn"),
                [sym("if"), [sym("=="), sym("s_len"), 0], [sym("break")]],
                [sym("set!"), sym("s_len"), [sym("-"), sym("s_len"), 1]],
                [
                    sym("set!"),
                    sym("cur"),
                    [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("s_ptr")], sym("s_len"), 8, 0]
                ]
            ]
        ],
        [
            sym("if"),
            [sym("!="), sym("is_sb"), 0],
            [
                sym("if"),
                [sym("=="), [sym("call"), "rt_w1d_sb_try_charge", sym("tc"), 1], 0],
                [sym("progn"), [sym("set!"), sym("res"), 2], [sym("break")]]
            ]
        ],
        [
            sym("let*"),
            [
                [sym("mask"), sym("i64"), [sym("-"), sym("v_cap"), 1]],
                [sym("hk"), sym("i64"), [sym("shr"), sym("cur"), 3]],
                [
                    sym("idx"),
                    sym("i64"),
                    [
                        sym("and"),
                        [sym("*"), [sym("xor"), sym("hk"), [sym("shr"), sym("hk"), 30]], -7046029254386353131],
                        sym("mask")
                    ]
                ],
                [sym("seen"), sym("i64"), 0]
            ],
            [
                sym("while"),
                [sym("=="), 1, 1],
                [
                    sym("let"),
                    [
                        [
                            sym("ek"),
                            sym("i64"),
                            [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("v_ptr")], sym("idx"), 8, 0]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("ek"), sym("cur")],
                        [sym("progn"), [sym("set!"), sym("seen"), 1], [sym("break")]]
                    ],
                    [sym("if"), [sym("=="), sym("ek"), 0], [sym("break")]],
                    [sym("set!"), sym("idx"), [sym("and"), [sym("+"), sym("idx"), 1], sym("mask")]]
                ]
            ],
            [
                sym("if"),
                [sym("!="), sym("seen"), 0],
                [sym("progn"), [sym("set!"), sym("cur"), 0], [sym("continue")]]
            ],
            [
                sym("if"),
                [sym(">="), [sym("shl"), sym("v_len"), 1], sym("v_cap")],
                [
                    sym("let"),
                    [
                        [
                            sym("other_b"),
                            sym("i64"),
                            [sym("if"), [sym("=="), sym("s_cap"), 64], 0, [sym("shl"), sym("s_cap"), 3]]
                        ]
                    ],
                    [
                        sym("let-mv"),
                        [[sym("nv"), sym("i64")], [sym("err"), sym("i64")]],
                        [sym("call"), "rt_w1d_has_nan_v_grow", sym("tc"), sym("v_ptr"), sym("v_cap"), sym("other_b")],
                        [
                            sym("if"),
                            [sym("!="), sym("err"), 0],
                            [sym("progn"), [sym("set!"), sym("res"), sym("err")], [sym("break")]]
                        ],
                        [sym("set!"), sym("v_ptr"), sym("nv")],
                        [
                            sym("set!"),
                            sym("v_cap"),
                            [sym("if"), [sym("=="), sym("v_cap"), 64], 512, [sym("shl"), sym("v_cap"), 1]]
                        ],
                        [
                            sym("let"),
                            [[sym("nmask"), sym("i64"), [sym("-"), sym("v_cap"), 1]]],
                            [
                                sym("set!"),
                                sym("idx"),
                                [
                                    sym("and"),
                                    [sym("*"), [sym("xor"), sym("hk"), [sym("shr"), sym("hk"), 30]], -7046029254386353131],
                                    sym("nmask")
                                ]
                            ],
                            [
                                sym("while"),
                                [sym("!="), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("v_ptr")], sym("idx"), 8, 0], 0],
                                [sym("set!"), sym("idx"), [sym("and"), [sym("+"), sym("idx"), 1], sym("nmask")]]
                            ]
                        ]
                    ]
                ]
            ],
            [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("v_ptr")], sym("idx"), 8, 0, sym("cur")],
            [sym("set!"), sym("v_len"), [sym("+"), sym("v_len"), 1]]
        ]
    ]

# Piece 3 of the oversized `rt_w1d_has_nan` routine form: consecutive child forms of one
# nested list, verbatim, spliced back in order by xa-air-rt-w1d-has-nan-form.
# local
def xa_air_rt_w1d_has_nan_piece_3():
    return [
        [
            sym("let"),
            [[sym("tg"), sym("i64"), [sym("and"), sym("cur"), 7]]],
            [
                sym("if"),
                [sym("=="), sym("tg"), 1],
                [
                    sym("let*"),
                    [
                        [sym("op"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("cur"), 1]]],
                        [sym("hd"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 8]],
                        [sym("tl"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 16]],
                        [sym("ht"), sym("i64"), [sym("and"), sym("hd"), 7]]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("=="), sym("ht"), 1], [sym("=="), sym("ht"), 5]],
                        [
                            sym("let"),
                            [
                                [
                                    sym("hc"),
                                    sym("i64"),
                                    [sym("if"), [sym("=="), sym("ht"), 1], 1, [sym("call"), "rt_w1d_nan_cand", sym("hd")]]
                                ]
                            ],
                            [sym("if"), [sym("=="), sym("hc"), 2], [sym("progn"), [sym("set!"), sym("res"), 1], [sym("break")]]],
                            [
                                sym("if"),
                                [sym("=="), sym("hc"), 1],
                                [
                                    sym("progn"),
                                    [
                                        sym("if"),
                                        [sym(">="), sym("s_len"), sym("s_cap")],
                                        [
                                            sym("let"),
                                            [
                                                [
                                                    sym("other_b"),
                                                    sym("i64"),
                                                    [sym("if"), [sym("=="), sym("v_cap"), 64], 0, [sym("shl"), sym("v_cap"), 3]]
                                                ]
                                            ],
                                            [
                                                sym("let-mv"),
                                                [[sym("ns"), sym("i64")], [sym("err"), sym("i64")]],
                                                [
                                                    sym("call"),
                                                    "rt_w1d_has_nan_s_grow",
                                                    sym("tc"),
                                                    sym("s_ptr"),
                                                    sym("s_cap"),
                                                    sym("s_len"),
                                                    sym("other_b")
                                                ],
                                                [
                                                    sym("if"),
                                                    [sym("!="), sym("err"), 0],
                                                    [sym("progn"), [sym("set!"), sym("res"), sym("err")], [sym("break")]]
                                                ],
                                                [sym("set!"), sym("s_ptr"), sym("ns")],
                                                [
                                                    sym("set!"),
                                                    sym("s_cap"),
                                                    [sym("if"), [sym("=="), sym("s_cap"), 64], 512, [sym("shl"), sym("s_cap"), 1]]
                                                ]
                                            ]
                                        ]
                                    ],
                                    [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("s_ptr")], sym("s_len"), 8, 0, sym("hd")],
                                    [sym("set!"), sym("s_len"), [sym("+"), sym("s_len"), 1]]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("let"),
                        [[sym("tt"), sym("i64"), [sym("and"), sym("tl"), 7]]],
                        [
                            sym("if"),
                            [sym("=="), sym("tt"), 1],
                            [sym("progn"), [sym("set!"), sym("cur"), sym("tl")], [sym("continue")]]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("tt"), 5],
                            [
                                sym("let"),
                                [[sym("tc_c"), sym("i64"), [sym("call"), "rt_w1d_nan_cand", sym("tl")]]],
                                [
                                    sym("if"),
                                    [sym("=="), sym("tc_c"), 2],
                                    [sym("progn"), [sym("set!"), sym("res"), 1], [sym("break")]]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), sym("tc_c"), 1],
                                    [sym("progn"), [sym("set!"), sym("cur"), sym("tl")], [sym("continue")]]
                                ]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("cur"), 0],
                    [sym("continue")]
                ]
            ],
            [
                sym("if"),
                [sym("=="), sym("tg"), 5],
                [
                    sym("let*"),
                    [
                        [sym("op"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("cur"), 5]]],
                        [sym("hdr"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 0]],
                        [sym("sub"), sym("i64"), [sym("and"), sym("hdr"), 248]]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("sub"), 216],
                        [
                            sym("let"),
                            [[sym("fv"), sym("f64"), [sym("load"), sym("f64"), sym("op"), 8]]],
                            [
                                sym("if"),
                                [sym("not"), [sym("f-ord"), sym("fv"), sym("fv")]],
                                [sym("progn"), [sym("set!"), sym("res"), 1], [sym("break")]]
                            ],
                            [sym("set!"), sym("cur"), 0],
                            [sym("continue")]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("sub"), 56],
                        [
                            sym("let"),
                            [[sym("n"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 8]]],
                            [
                                sym("if"),
                                [sym("!="), sym("is_sb"), 0],
                                [
                                    sym("if"),
                                    [
                                        sym("=="),
                                        [sym("call"), "rt_w1d_sb_try_charge", sym("tc"), [sym("+"), [sym("shr"), sym("n"), 3], 1]],
                                        0
                                    ],
                                    [sym("progn"), [sym("set!"), sym("res"), 2], [sym("break")]]
                                ]
                            ],
                            [
                                sym("let"),
                                [[sym("k"), sym("i64"), 0]],
                                [
                                    sym("while"),
                                    [sym("<"), sym("k"), sym("n")],
                                    [
                                        sym("let"),
                                        [[sym("fv"), sym("f64"), [sym("loadx"), sym("f64"), sym("op"), sym("k"), 8, 16]]],
                                        [
                                            sym("if"),
                                            [sym("not"), [sym("f-ord"), sym("fv"), sym("fv")]],
                                            [sym("progn"), [sym("set!"), sym("res"), 1], [sym("break")]]
                                        ]
                                    ],
                                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                                ]
                            ],
                            [sym("if"), [sym("!="), sym("res"), 0], [sym("break")]],
                            [sym("set!"), sym("cur"), 0],
                            [sym("continue")]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("sub"), 88],
                        [
                            sym("let"),
                            [[sym("n"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 8]]],
                            [
                                sym("if"),
                                [sym("!="), sym("is_sb"), 0],
                                [
                                    sym("if"),
                                    [
                                        sym("=="),
                                        [sym("call"), "rt_w1d_sb_try_charge", sym("tc"), [sym("+"), [sym("shr"), sym("n"), 3], 1]],
                                        0
                                    ],
                                    [sym("progn"), [sym("set!"), sym("res"), 2], [sym("break")]]
                                ]
                            ],
                            [
                                sym("let"),
                                [[sym("k"), sym("i64"), 0]],
                                [
                                    sym("while"),
                                    [sym("<"), sym("k"), sym("n")],
                                    [
                                        sym("let"),
                                        [[sym("fv"), sym("f64"), [sym("f32->f64"), [sym("loadx"), sym("f32"), sym("op"), sym("k"), 4, 16]]]],
                                        [
                                            sym("if"),
                                            [sym("not"), [sym("f-ord"), sym("fv"), sym("fv")]],
                                            [sym("progn"), [sym("set!"), sym("res"), 1], [sym("break")]]
                                        ]
                                    ],
                                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                                ]
                            ],
                            [sym("if"), [sym("!="), sym("res"), 0], [sym("break")]],
                            [sym("set!"), sym("cur"), 0],
                            [sym("continue")]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("sub"), 120],
                        [
                            sym("let"),
                            [[sym("n"), sym("i64"), [sym("shr"), [sym("-"), [sym("shr"), sym("hdr"), 8], 16], 3]]],
                            [
                                sym("if"),
                                [sym("!="), sym("is_sb"), 0],
                                [
                                    sym("if"),
                                    [
                                        sym("=="),
                                        [sym("call"), "rt_w1d_sb_try_charge", sym("tc"), [sym("+"), [sym("shr"), sym("n"), 3], 1]],
                                        0
                                    ],
                                    [sym("progn"), [sym("set!"), sym("res"), 2], [sym("break")]]
                                ]
                            ],
                            [
                                sym("let*"),
                                [
                                    [sym("s0"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 8]],
                                    [sym("sc"), sym("i64"), [sym("call"), "rt_w1d_nan_cand", sym("s0")]]
                                ],
                                [sym("if"), [sym("=="), sym("sc"), 2], [sym("progn"), [sym("set!"), sym("res"), 1], [sym("break")]]],
                                [
                                    sym("if"),
                                    [sym("=="), sym("sc"), 1],
                                    [
                                        sym("progn"),
                                        [
                                            sym("if"),
                                            [sym(">="), sym("s_len"), sym("s_cap")],
                                            [
                                                sym("let"),
                                                [
                                                    [
                                                        sym("other_b"),
                                                        sym("i64"),
                                                        [sym("if"), [sym("=="), sym("v_cap"), 64], 0, [sym("shl"), sym("v_cap"), 3]]
                                                    ]
                                                ],
                                                [
                                                    sym("let-mv"),
                                                    [[sym("ns"), sym("i64")], [sym("err"), sym("i64")]],
                                                    [
                                                        sym("call"),
                                                        "rt_w1d_has_nan_s_grow",
                                                        sym("tc"),
                                                        sym("s_ptr"),
                                                        sym("s_cap"),
                                                        sym("s_len"),
                                                        sym("other_b")
                                                    ],
                                                    [
                                                        sym("if"),
                                                        [sym("!="), sym("err"), 0],
                                                        [sym("progn"), [sym("set!"), sym("res"), sym("err")], [sym("break")]]
                                                    ],
                                                    [sym("set!"), sym("s_ptr"), sym("ns")],
                                                    [
                                                        sym("set!"),
                                                        sym("s_cap"),
                                                        [sym("if"), [sym("=="), sym("s_cap"), 64], 512, [sym("shl"), sym("s_cap"), 1]]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("s_ptr")], sym("s_len"), 8, 0, sym("s0")],
                                        [sym("set!"), sym("s_len"), [sym("+"), sym("s_len"), 1]]
                                    ]
                                ]
                            ],
                            [
                                sym("let"),
                                [[sym("k"), sym("i64"), 0]],
                                [
                                    sym("while"),
                                    [sym("<"), sym("k"), sym("n")],
                                    [
                                        sym("let"),
                                        [[sym("fv"), sym("f64"), [sym("loadx"), sym("f64"), sym("op"), sym("k"), 8, 16]]],
                                        [
                                            sym("if"),
                                            [sym("not"), [sym("f-ord"), sym("fv"), sym("fv")]],
                                            [sym("progn"), [sym("set!"), sym("res"), 1], [sym("break")]]
                                        ]
                                    ],
                                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                                ]
                            ],
                            [sym("if"), [sym("!="), sym("res"), 0], [sym("break")]],
                            [sym("set!"), sym("cur"), 0],
                            [sym("continue")]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("sub"), 168],
                        [
                            sym("let"),
                            [[sym("cnt"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 8]]],
                            [
                                sym("if"),
                                [sym("<="), sym("cnt"), 0],
                                [sym("progn"), [sym("set!"), sym("cur"), 0], [sym("continue")]]
                            ],
                            [
                                sym("let"),
                                [[sym("rh"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 16]]],
                                [
                                    sym("if"),
                                    [sym("=="), sym("rh"), 7],
                                    [sym("progn"), [sym("set!"), sym("cur"), 0], [sym("continue")]]
                                ],
                                [sym("set!"), sym("cur"), sym("rh")],
                                [sym("continue")]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("=="), sym("sub"), 104], [sym("=="), sym("sub"), 232]],
                        [
                            sym("let"),
                            [
                                [
                                    sym("n"),
                                    sym("i64"),
                                    [
                                        sym("if"),
                                        [sym("=="), sym("sub"), 104],
                                        [sym("load"), sym("i64"), sym("op"), 8],
                                        [sym("shr"), [sym("-"), [sym("shr"), sym("hdr"), 8], 16], 3]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("is_sb"), 0],
                                [
                                    sym("if"),
                                    [sym("=="), [sym("call"), "rt_w1d_sb_try_charge", sym("tc"), [sym("+"), sym("n"), 1]], 0],
                                    [sym("progn"), [sym("set!"), sym("res"), 2], [sym("break")]]
                                ]
                            ],
                            [
                                sym("let"),
                                [[sym("k"), sym("i64"), 0]],
                                [
                                    sym("while"),
                                    [sym("<"), sym("k"), sym("n")],
                                    [
                                        sym("let*"),
                                        [
                                            [sym("el"), sym("i64"), [sym("loadx"), sym("i64"), sym("op"), sym("k"), 8, 16]],
                                            [sym("et"), sym("i64"), [sym("and"), sym("el"), 7]]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("or"), [sym("=="), sym("et"), 1], [sym("=="), sym("et"), 5]],
                                            [
                                                sym("let"),
                                                [
                                                    [
                                                        sym("ec"),
                                                        sym("i64"),
                                                        [sym("if"), [sym("=="), sym("et"), 1], 1, [sym("call"), "rt_w1d_nan_cand", sym("el")]]
                                                    ]
                                                ],
                                                [sym("if"), [sym("=="), sym("ec"), 2], [sym("progn"), [sym("set!"), sym("res"), 1], [sym("break")]]],
                                                [
                                                    sym("if"),
                                                    [sym("=="), sym("ec"), 1],
                                                    [
                                                        sym("progn"),
                                                        [
                                                            sym("if"),
                                                            [sym(">="), sym("s_len"), sym("s_cap")],
                                                            [
                                                                sym("let"),
                                                                [
                                                                    [
                                                                        sym("other_b"),
                                                                        sym("i64"),
                                                                        [sym("if"), [sym("=="), sym("v_cap"), 64], 0, [sym("shl"), sym("v_cap"), 3]]
                                                                    ]
                                                                ],
                                                                [
                                                                    sym("let-mv"),
                                                                    [[sym("ns"), sym("i64")], [sym("err"), sym("i64")]],
                                                                    [
                                                                        sym("call"),
                                                                        "rt_w1d_has_nan_s_grow",
                                                                        sym("tc"),
                                                                        sym("s_ptr"),
                                                                        sym("s_cap"),
                                                                        sym("s_len"),
                                                                        sym("other_b")
                                                                    ],
                                                                    [
                                                                        sym("if"),
                                                                        [sym("!="), sym("err"), 0],
                                                                        [sym("progn"), [sym("set!"), sym("res"), sym("err")], [sym("break")]]
                                                                    ],
                                                                    [sym("set!"), sym("s_ptr"), sym("ns")],
                                                                    [
                                                                        sym("set!"),
                                                                        sym("s_cap"),
                                                                        [sym("if"), [sym("=="), sym("s_cap"), 64], 512, [sym("shl"), sym("s_cap"), 1]]
                                                                    ]
                                                                ]
                                                            ]
                                                        ],
                                                        [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("s_ptr")], sym("s_len"), 8, 0, sym("el")],
                                                        [sym("set!"), sym("s_len"), [sym("+"), sym("s_len"), 1]]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ],
                                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                                ]
                            ],
                            [sym("if"), [sym("!="), sym("res"), 0], [sym("break")]],
                            [sym("set!"), sym("cur"), 0],
                            [sym("continue")]
                        ]
                    ]
                ]
            ],
            [sym("set!"), sym("cur"), 0]
        ]
    ]

# Rebuilds the oversized `rt_w1d_has_nan` routine form from inline quoted heads and same-shard
# pieces so no helper exceeds the function size cap; the result is `equal` to the original.
# local
def xa_air_rt_w1d_has_nan_form():
    return xa_air_rt_w1d_concat(
        [
            [
                sym("routine"),
                "rt_w1d_has_nan",
                [[sym("root_w"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard")]
            ],
            [
                xa_air_rt_w1d_concat(
                    [
                        [
                            sym("let*"),
                            [
                                [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
                                [
                                    sym("slim"),
                                    sym("i64"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 504]], 0]
                                ],
                                [
                                    sym("is_sb"),
                                    sym("i64"),
                                    [
                                        sym("if"),
                                        [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 320]], 0], 2],
                                        1,
                                        0
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("and"), [sym("!="), sym("slim"), 0], [sym("u<="), [sym("fp-get")], sym("slim")]],
                                [sym("progn"), [sym("call-void"), "rt_sb_stack_err"], [sym("ret"), 0]]
                            ]
                        ],
                        [
                            xa_air_rt_w1d_concat(
                                [
                                    xa_air_rt_w1d_has_nan_piece_1(),
                                    [xa_air_rt_w1d_concat([xa_air_rt_w1d_has_nan_piece_2(), xa_air_rt_w1d_has_nan_piece_3()])],
                                    [
                                        [
                                            sym("if"),
                                            [sym("!="), sym("v_cap"), 64],
                                            [sym("sys-void"), sym("munmap"), sym("v_ptr"), [sym("shl"), sym("v_cap"), 3]]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("!="), sym("s_cap"), 64],
                                            [sym("sys-void"), sym("munmap"), sym("s_ptr"), [sym("shl"), sym("s_cap"), 3]]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("=="), sym("res"), 2],
                                            [sym("progn"), [sym("call-void"), "rt_sandbox_fuel_err"], [sym("ret"), 0]]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("=="), sym("res"), 3],
                                            [sym("progn"), [sym("call-void"), "rt_sandbox_mem_err"], [sym("ret"), 0]]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("=="), sym("res"), 4],
                                            [sym("progn"), [sym("call-void"), "rt_gc_oom"], [sym("ret"), 0]]
                                        ],
                                        [sym("ret"), sym("res")]
                                    ]
                                ]
                            )
                        ]
                    ]
                )
            ]
        ]
    )

# Piece 1 of the oversized `rt_w1d_eq_rec` routine form: consecutive child forms of one
# nested list, verbatim, spliced back in order by xa-air-rt-w1d-eq-rec-form.
# local
def xa_air_rt_w1d_eq_rec_piece_1():
    return [
        sym("while"),
        [sym("=="), 1, 1],
        [
            sym("if"),
            [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
            [sym("call-void"), "rt_w1d_sb_charge", 1]
        ],
        [
            sym("if"),
            [
                sym("and"),
                [sym("=="), sym("ta"), 1],
                [
                    sym("or"),
                    [sym("<"), sym("rem"), 2],
                    [sym("and"), [sym("!="), sym("slim"), 0], [sym("u<="), [sym("fp-get")], sym("slim")]]
                ]
            ],
            [
                sym("if"),
                [sym("!="), [sym("and"), sym("rem"), 1], 0],
                [sym("ret"), 2],
                [sym("progn"), [sym("call-void"), "rt_err_depth"], [sym("ret"), 0]]
            ]
        ],
        [
            sym("if"),
            [sym("=="), sym("ta"), 1],
            [
                sym("let*"),
                [
                    [sym("pa_i"), sym("i64"), [sym("-"), sym("wa"), 1]],
                    [sym("pb_i"), sym("i64"), [sym("-"), sym("wb"), 1]],
                    [sym("ha"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("pa_i")], 8]],
                    [sym("hb"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("pb_i")], 8]],
                    [sym("haw"), sym("i64"), [sym("val->i64"), sym("ha")]],
                    [sym("hbw"), sym("i64"), [sym("val->i64"), sym("hb")]],
                    [sym("ht"), sym("i64"), [sym("and"), sym("haw"), 7]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("haw"), sym("hbw")],
                    [
                        sym("if"),
                        [sym("or"), [sym("=="), sym("ht"), 1], [sym("=="), sym("ht"), 5]],
                        [
                            sym("let"),
                            [
                                [
                                    sym("r"),
                                    sym("i64"),
                                    [
                                        sym("if"),
                                        [sym("!="), [sym("tc-load"), sym("sandbox")], 2],
                                        [sym("call"), "rt_w1d_eq_self_fast", sym("haw")],
                                        [sym("call"), "rt_w1d_eq_rec", sym("ha"), sym("hb"), sym("nrem"), sym("slim")]
                                    ]
                                ]
                            ],
                            [sym("if"), [sym("!="), sym("r"), 1], [sym("ret"), sym("r")]]
                        ]
                    ],
                    [
                        sym("progn"),
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("!="), sym("ht"), [sym("and"), sym("hbw"), 7]],
                                [sym("=="), sym("ht"), 0],
                                [sym("=="), sym("ht"), 3],
                                [sym("=="), sym("ht"), 4],
                                [sym("=="), sym("ht"), 7]
                            ],
                            [sym("ret"), 0]
                        ],
                        [
                            sym("if"),
                            [sym("and"), [sym("=="), sym("ht"), 2], [sym("!="), [sym("tc-load"), sym("sandbox")], 2]],
                            [
                                sym("let"),
                                [[sym("la"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("haw")], 6]]],
                                [
                                    sym("if"),
                                    [sym("!="), sym("la"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("hbw")], 6]],
                                    [sym("ret"), 0]
                                ],
                                [
                                    sym("if"),
                                    [
                                        sym("=="),
                                        [
                                            sym("call"),
                                            "rt_w1d_eq_bytes_raw",
                                            [sym("+"), sym("haw"), 14],
                                            sym("la"),
                                            [sym("+"), sym("hbw"), 14],
                                            sym("la")
                                        ],
                                        0
                                    ],
                                    [sym("ret"), 0]
                                ]
                            ],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("r"),
                                        sym("i64"),
                                        [sym("call"), "rt_w1d_eq_rec", sym("ha"), sym("hb"), sym("nrem"), sym("slim")]
                                    ]
                                ],
                                [sym("if"), [sym("!="), sym("r"), 1], [sym("ret"), sym("r")]]
                            ]
                        ]
                    ]
                ],
                [
                    sym("set!"),
                    sym("ca"),
                    [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("ca")], 1]], 16]
                ],
                [
                    sym("set!"),
                    sym("cb"),
                    [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cb")], 1]], 16]
                ],
                [sym("set!"), sym("wa"), [sym("val->i64"), sym("ca")]],
                [sym("set!"), sym("wb"), [sym("val->i64"), sym("cb")]],
                [sym("set!"), sym("ta"), [sym("and"), sym("wa"), 7]],
                [
                    sym("if"),
                    [sym("=="), sym("wa"), sym("wb")],
                    [
                        sym("progn"),
                        [sym("if"), [sym("and"), [sym("!="), sym("ta"), 1], [sym("!="), sym("ta"), 5]], [sym("ret"), 1]],
                        [
                            sym("if"),
                            [sym("!="), [sym("tc-load"), sym("sandbox")], 2],
                            [sym("tailcall"), "rt_w1d_eq_self_fast", sym("wa")]
                        ],
                        [
                            sym("let"),
                            [[sym("sk"), sym("i64"), [sym("call"), "rt_w1d_eq_self_kind", sym("wa")]]],
                            [sym("if"), [sym("=="), sym("sk"), 0], [sym("ret"), 1]],
                            [
                                sym("if"),
                                [sym("=="), sym("sk"), 2],
                                [sym("ret"), [sym("if"), [sym("=="), [sym("call"), "rt_w1d_has_nan", sym("wa")], 0], 1, 0]]
                            ]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("!="), sym("ta"), [sym("and"), sym("wb"), 7]], [sym("=="), sym("ta"), 0]],
                    [sym("ret"), 0]
                ],
                [sym("continue")]
            ]
        ]
    ]

# Piece 2 of the oversized `rt_w1d_eq_rec` routine form: consecutive child forms of one
# nested list, verbatim, spliced back in order by xa-air-rt-w1d-eq-rec-form.
# local
def xa_air_rt_w1d_eq_rec_piece_2():
    return [
        sym("let*"),
        [
            [sym("pa_i"), sym("i64"), [sym("-"), sym("wa"), 5]],
            [sym("pb_i"), sym("i64"), [sym("-"), sym("wb"), 5]],
            [sym("hdra"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pa_i")], 0]],
            [sym("hdrb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pb_i")], 0]],
            [sym("suba"), sym("i64"), [sym("and"), sym("hdra"), 248]],
            [sym("subb"), sym("i64"), [sym("and"), sym("hdrb"), 248]]
        ],
        [
            sym("if"),
            [sym("!="), sym("suba"), sym("subb")],
            [
                sym("progn"),
                [
                    sym("if"),
                    [sym("and"), [sym("=="), sym("suba"), 152], [sym("=="), sym("subb"), 104]],
                    [sym("tailcall"), "rt_w1d_eq_cross_struct", sym("ca"), sym("cb"), 1, sym("nrem"), sym("slim")]
                ],
                [
                    sym("if"),
                    [sym("and"), [sym("=="), sym("suba"), 104], [sym("=="), sym("subb"), 152]],
                    [sym("tailcall"), "rt_w1d_eq_cross_struct", sym("cb"), sym("ca"), 1, sym("nrem"), sym("slim")]
                ],
                [
                    sym("if"),
                    [sym("and"), [sym("=="), sym("suba"), 120], [sym("=="), sym("subb"), 104]],
                    [sym("tailcall"), "rt_w1d_eq_cross_struct", sym("ca"), sym("cb"), 0, sym("nrem"), sym("slim")]
                ],
                [
                    sym("if"),
                    [sym("and"), [sym("=="), sym("suba"), 104], [sym("=="), sym("subb"), 120]],
                    [sym("tailcall"), "rt_w1d_eq_cross_struct", sym("cb"), sym("ca"), 0, sym("nrem"), sym("slim")]
                ],
                [sym("ret"), 0]
            ]
        ],
        [
            sym("if"),
            [sym("=="), sym("suba"), 72],
            [
                sym("ret"),
                [
                    sym("if"),
                    [
                        sym("=="),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pa_i")], 8],
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pb_i")], 8]
                    ],
                    1,
                    0
                ]
            ]
        ],
        [
            sym("if"),
            [sym("=="), sym("suba"), 216],
            [
                sym("ret"),
                [
                    sym("if"),
                    [
                        sym("f=="),
                        [sym("load"), sym("f64"), [sym("i64->ptr"), sym("pa_i")], 8],
                        [sym("load"), sym("f64"), [sym("i64->ptr"), sym("pb_i")], 8]
                    ],
                    1,
                    0
                ]
            ]
        ],
        [
            sym("if"),
            [sym("=="), sym("suba"), 200],
            [
                sym("let"),
                [
                    [sym("la"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pa_i")], 24]],
                    [sym("lb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pb_i")], 24]]
                ],
                [sym("if"), [sym("!="), sym("la"), sym("lb")], [sym("ret"), 0]],
                [
                    sym("let*"),
                    [
                        [sym("bsa"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("pa_i")], 8]],
                        [sym("bsb"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("pb_i")], 8]],
                        [
                            sym("oa"),
                            sym("i64"),
                            [
                                sym("+"),
                                [sym("+"), [sym("-"), [sym("val->i64"), sym("bsa")], 2], 16],
                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pa_i")], 16]
                            ]
                        ],
                        [
                            sym("ob"),
                            sym("i64"),
                            [
                                sym("+"),
                                [sym("+"), [sym("-"), [sym("val->i64"), sym("bsb")], 2], 16],
                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pb_i")], 16]
                            ]
                        ]
                    ],
                    [sym("tailcall"), "rt_w1d_eq_bytes", sym("oa"), sym("ob"), sym("la")]
                ]
            ]
        ],
        [
            sym("if"),
            [sym("=="), sym("suba"), 168],
            [
                sym("let"),
                [
                    [sym("ca_cnt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pa_i")], 8]],
                    [sym("cb_cnt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pb_i")], 8]]
                ],
                [sym("if"), [sym("!="), sym("ca_cnt"), sym("cb_cnt")], [sym("ret"), 0]],
                [sym("if"), [sym("=="), sym("ca_cnt"), 0], [sym("ret"), 1]],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("<"), sym("rem"), 2],
                        [sym("and"), [sym("!="), sym("slim"), 0], [sym("u<="), [sym("fp-get")], sym("slim")]]
                    ],
                    [
                        sym("if"),
                        [sym("!="), [sym("and"), sym("rem"), 1], 0],
                        [sym("ret"), 2],
                        [sym("progn"), [sym("call-void"), "rt_err_depth"], [sym("ret"), 0]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                    [
                        sym("tailcall"),
                        "rt_w1d_hnode_eq_sb",
                        [sym("load"), sym("val"), [sym("i64->ptr"), sym("pa_i")], 16],
                        [sym("load"), sym("val"), [sym("i64->ptr"), sym("pb_i")], 16],
                        sym("nrem"),
                        sym("slim")
                    ]
                ],
                [
                    sym("tailcall"),
                    "rt_w1d_hnode_eq",
                    [sym("load"), sym("val"), [sym("i64->ptr"), sym("pa_i")], 16],
                    [sym("load"), sym("val"), [sym("i64->ptr"), sym("pb_i")], 16],
                    sym("nrem"),
                    sym("slim")
                ]
            ]
        ],
        [
            sym("if"),
            [sym("=="), sym("suba"), 104],
            [
                sym("let"),
                [
                    [sym("la"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pa_i")], 8]],
                    [sym("lb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pb_i")], 8]]
                ],
                [sym("if"), [sym("!="), sym("la"), sym("lb")], [sym("ret"), 0]],
                [sym("if"), [sym("=="), sym("la"), 0], [sym("ret"), 1]],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("<"), sym("rem"), 2],
                        [sym("and"), [sym("!="), sym("slim"), 0], [sym("u<="), [sym("fp-get")], sym("slim")]]
                    ],
                    [
                        sym("if"),
                        [sym("!="), [sym("and"), sym("rem"), 1], 0],
                        [sym("ret"), 2],
                        [sym("progn"), [sym("call-void"), "rt_err_depth"], [sym("ret"), 0]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                    [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), sym("la"), 1]]
                ],
                [
                    sym("let"),
                    [[sym("k"), sym("i64"), 0]],
                    [
                        sym("while"),
                        [sym("<"), sym("k"), sym("la")],
                        [
                            sym("let*"),
                            [
                                [
                                    sym("ea"),
                                    sym("val"),
                                    [
                                        sym("loadx"),
                                        sym("val"),
                                        [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("ca")], 5]],
                                        sym("k"),
                                        8,
                                        16
                                    ]
                                ],
                                [
                                    sym("eb"),
                                    sym("val"),
                                    [
                                        sym("loadx"),
                                        sym("val"),
                                        [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cb")], 5]],
                                        sym("k"),
                                        8,
                                        16
                                    ]
                                ],
                                [sym("eaw"), sym("i64"), [sym("val->i64"), sym("ea")]],
                                [sym("ebw"), sym("i64"), [sym("val->i64"), sym("eb")]],
                                [sym("et"), sym("i64"), [sym("and"), sym("eaw"), 7]]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("eaw"), sym("ebw")],
                                [
                                    sym("if"),
                                    [sym("or"), [sym("=="), sym("et"), 1], [sym("=="), sym("et"), 5]],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("r"),
                                                sym("i64"),
                                                [
                                                    sym("if"),
                                                    [sym("!="), [sym("tc-load"), sym("sandbox")], 2],
                                                    [sym("call"), "rt_w1d_eq_self_fast", sym("eaw")],
                                                    [sym("call"), "rt_w1d_eq_rec", sym("ea"), sym("eb"), sym("nrem"), sym("slim")]
                                                ]
                                            ]
                                        ],
                                        [sym("if"), [sym("!="), sym("r"), 1], [sym("ret"), sym("r")]]
                                    ]
                                ],
                                [
                                    sym("progn"),
                                    [
                                        sym("if"),
                                        [
                                            sym("or"),
                                            [sym("!="), sym("et"), [sym("and"), sym("ebw"), 7]],
                                            [sym("=="), sym("et"), 0],
                                            [sym("=="), sym("et"), 3],
                                            [sym("=="), sym("et"), 4],
                                            [sym("=="), sym("et"), 7]
                                        ],
                                        [sym("ret"), 0]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("and"), [sym("=="), sym("et"), 2], [sym("!="), [sym("tc-load"), sym("sandbox")], 2]],
                                        [
                                            sym("let"),
                                            [[sym("la"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("eaw")], 6]]],
                                            [
                                                sym("if"),
                                                [sym("!="), sym("la"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ebw")], 6]],
                                                [sym("ret"), 0]
                                            ],
                                            [
                                                sym("if"),
                                                [
                                                    sym("=="),
                                                    [
                                                        sym("call"),
                                                        "rt_w1d_eq_bytes_raw",
                                                        [sym("+"), sym("eaw"), 14],
                                                        sym("la"),
                                                        [sym("+"), sym("ebw"), 14],
                                                        sym("la")
                                                    ],
                                                    0
                                                ],
                                                [sym("ret"), 0]
                                            ]
                                        ],
                                        [
                                            sym("let"),
                                            [
                                                [
                                                    sym("r"),
                                                    sym("i64"),
                                                    [sym("call"), "rt_w1d_eq_rec", sym("ea"), sym("eb"), sym("nrem"), sym("slim")]
                                                ]
                                            ],
                                            [sym("if"), [sym("!="), sym("r"), 1], [sym("ret"), sym("r")]]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                    ],
                    [sym("ret"), 1]
                ]
            ]
        ],
        [
            sym("if"),
            [sym("=="), sym("suba"), 136],
            [
                sym("let"),
                [
                    [sym("la"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pa_i")], 8]],
                    [sym("lb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pb_i")], 8]]
                ],
                [sym("if"), [sym("!="), sym("la"), sym("lb")], [sym("ret"), 0]],
                [
                    sym("tailcall"),
                    "rt_w1d_eq_bytes",
                    [sym("+"), sym("pa_i"), 16],
                    [sym("+"), sym("pb_i"), 16],
                    [sym("shl"), sym("la"), 3]
                ]
            ]
        ],
        [
            sym("if"),
            [sym("=="), sym("suba"), 56],
            [
                sym("let"),
                [
                    [sym("la"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pa_i")], 8]],
                    [sym("lb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pb_i")], 8]]
                ],
                [sym("if"), [sym("!="), sym("la"), sym("lb")], [sym("ret"), 0]],
                [
                    sym("if"),
                    [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                    [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), sym("la"), 1]]
                ],
                [
                    sym("let"),
                    [[sym("k"), sym("i64"), 0]],
                    [
                        sym("while"),
                        [sym("<"), sym("k"), sym("la")],
                        [
                            sym("if"),
                            [
                                sym("not"),
                                [
                                    sym("f=="),
                                    [sym("loadx"), sym("f64"), [sym("i64->ptr"), sym("pa_i")], sym("k"), 8, 16],
                                    [sym("loadx"), sym("f64"), [sym("i64->ptr"), sym("pb_i")], sym("k"), 8, 16]
                                ]
                            ],
                            [sym("ret"), 0]
                        ],
                        [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                    ],
                    [sym("ret"), 1]
                ]
            ]
        ],
        [
            sym("if"),
            [sym("=="), sym("suba"), 88],
            [
                sym("let"),
                [
                    [sym("la"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pa_i")], 8]],
                    [sym("lb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pb_i")], 8]]
                ],
                [sym("if"), [sym("!="), sym("la"), sym("lb")], [sym("ret"), 0]],
                [
                    sym("if"),
                    [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                    [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), sym("la"), 1]]
                ],
                [
                    sym("let"),
                    [[sym("k"), sym("i64"), 0]],
                    [
                        sym("while"),
                        [sym("<"), sym("k"), sym("la")],
                        [
                            sym("if"),
                            [
                                sym("not"),
                                [
                                    sym("f=="),
                                    [sym("f32->f64"), [sym("loadx"), sym("f32"), [sym("i64->ptr"), sym("pa_i")], sym("k"), 4, 16]],
                                    [sym("f32->f64"), [sym("loadx"), sym("f32"), [sym("i64->ptr"), sym("pb_i")], sym("k"), 4, 16]]
                                ]
                            ],
                            [sym("ret"), 0]
                        ],
                        [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                    ],
                    [sym("ret"), 1]
                ]
            ]
        ],
        [
            sym("if"),
            [sym("=="), sym("suba"), 184],
            [
                sym("let"),
                [
                    [sym("la"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pa_i")], 8]],
                    [sym("lb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pb_i")], 8]]
                ],
                [sym("if"), [sym("!="), sym("la"), sym("lb")], [sym("ret"), 0]],
                [
                    sym("tailcall"),
                    "rt_w1d_eq_bytes",
                    [sym("+"), [sym("-"), sym("wa"), 5], 16],
                    [sym("+"), [sym("-"), sym("wb"), 5], 16],
                    [sym("*"), sym("la"), 4]
                ]
            ]
        ],
        [
            sym("if"),
            [sym("=="), sym("suba"), 248],
            [
                sym("let"),
                [
                    [sym("la"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pa_i")], 8]],
                    [sym("lb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pb_i")], 8]]
                ],
                [sym("if"), [sym("!="), sym("la"), sym("lb")], [sym("ret"), 0]],
                [
                    sym("tailcall"),
                    "rt_w1d_eq_bytes",
                    [sym("+"), [sym("-"), sym("wa"), 5], 16],
                    [sym("+"), [sym("-"), sym("wb"), 5], 16],
                    sym("la")
                ]
            ]
        ]
    ]

# Piece 3 of the oversized `rt_w1d_eq_rec` routine form: consecutive child forms of one
# nested list, verbatim, spliced back in order by xa-air-rt-w1d-eq-rec-form.
# local
def xa_air_rt_w1d_eq_rec_piece_3():
    return [
        [
            sym("if"),
            [sym("or"), [sym("=="), sym("suba"), 120], [sym("=="), sym("suba"), 152]],
            [
                sym("progn"),
                [sym("if"), [sym("!="), sym("hdra"), sym("hdrb")], [sym("ret"), 0]],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("!="), sym("wa"), sym("wb")],
                        [
                            sym("or"),
                            [sym("<"), sym("rem"), 2],
                            [sym("and"), [sym("!="), sym("slim"), 0], [sym("u<="), [sym("fp-get")], sym("slim")]]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("!="), [sym("and"), sym("rem"), 1], 0],
                        [sym("ret"), 2],
                        [sym("progn"), [sym("call-void"), "rt_err_depth"], [sym("ret"), 0]]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("n"), sym("i64"), [sym("shr"), [sym("-"), [sym("shr"), sym("hdra"), 8], 16], 3]]],
                    [
                        sym("if"),
                        [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                        [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), sym("n"), 1]]
                    ],
                    [
                        sym("let"),
                        [
                            [
                                sym("s0a"),
                                sym("val"),
                                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("ca")], 5]], 8]
                            ],
                            [
                                sym("s0b"),
                                sym("val"),
                                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cb")], 5]], 8]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("val->i64"), sym("s0a")], [sym("val->i64"), sym("s0b")]],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("r"),
                                        sym("i64"),
                                        [sym("call"), "rt_w1d_eq_rec", sym("s0a"), sym("s0b"), sym("nrem"), sym("slim")]
                                    ]
                                ],
                                [sym("if"), [sym("!="), sym("r"), 1], [sym("ret"), sym("r")]]
                            ]
                        ]
                    ],
                    [
                        sym("let"),
                        [[sym("k"), sym("i64"), 0]],
                        [
                            sym("while"),
                            [sym("<"), sym("k"), sym("n")],
                            [
                                sym("let"),
                                [
                                    [sym("pa_c"), sym("i64"), [sym("-"), [sym("val->i64"), sym("ca")], 5]],
                                    [sym("pb_c"), sym("i64"), [sym("-"), [sym("val->i64"), sym("cb")], 5]]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), sym("suba"), 120],
                                    [
                                        sym("if"),
                                        [
                                            sym("not"),
                                            [
                                                sym("f=="),
                                                [sym("loadx"), sym("f64"), [sym("i64->ptr"), sym("pa_c")], sym("k"), 8, 16],
                                                [sym("loadx"), sym("f64"), [sym("i64->ptr"), sym("pb_c")], sym("k"), 8, 16]
                                            ]
                                        ],
                                        [sym("ret"), 0]
                                    ],
                                    [
                                        sym("if"),
                                        [
                                            sym("!="),
                                            [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("pa_c")], sym("k"), 8, 16],
                                            [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("pb_c")], sym("k"), 8, 16]
                                        ],
                                        [sym("ret"), 0]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                        ],
                        [sym("ret"), 1]
                    ]
                ]
            ]
        ]
    ]

# Piece 4 of the oversized `rt_w1d_eq_rec` routine form: consecutive child forms of one
# nested list, verbatim, spliced back in order by xa-air-rt-w1d-eq-rec-form.
# local
def xa_air_rt_w1d_eq_rec_piece_4():
    return [
        [
            sym("if"),
            [sym("=="), sym("ta"), 2],
            [
                sym("let*"),
                [
                    [sym("oa"), sym("i64"), [sym("-"), sym("wa"), 2]],
                    [sym("ob"), sym("i64"), [sym("-"), sym("wb"), 2]],
                    [sym("la"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("oa")], 8]],
                    [sym("lb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ob")], 8]]
                ],
                [sym("if"), [sym("!="), sym("la"), sym("lb")], [sym("ret"), 0]],
                [
                    sym("if"),
                    [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                    [
                        sym("tailcall"),
                        "rt_w1d_eq_bytes",
                        [sym("+"), sym("oa"), 16],
                        [sym("+"), sym("ob"), 16],
                        sym("la")
                    ],
                    [
                        sym("tailcall"),
                        "rt_w1d_eq_bytes_raw",
                        [sym("+"), sym("oa"), 16],
                        sym("la"),
                        [sym("+"), sym("ob"), 16],
                        sym("lb")
                    ]
                ]
            ]
        ],
        [
            sym("if"),
            [sym("=="), sym("ta"), 6],
            [
                sym("let*"),
                [
                    [sym("pa_i"), sym("i64"), [sym("-"), sym("wa"), 6]],
                    [sym("pb_i"), sym("i64"), [sym("-"), sym("wb"), 6]],
                    [sym("sa"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pa_i")], 8]],
                    [sym("sb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pb_i")], 8]],
                    [sym("na"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pa_i")], 16]],
                    [sym("nb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pb_i")], 16]]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("!="), sym("sa"), sym("sb")], [sym("!="), sym("na"), sym("nb")]],
                    [sym("ret"), 0]
                ],
                [
                    sym("if"),
                    [sym(">"), sym("na"), 8],
                    [
                        sym("if"),
                        [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                        [sym("call-void"), "rt_w1d_sb_charge", [sym("shr"), sym("na"), 3]]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("k"), sym("i64"), 0]],
                    [
                        sym("while"),
                        [sym("<"), sym("k"), sym("na")],
                        [
                            sym("if"),
                            [
                                sym("!="),
                                [
                                    sym("zext"),
                                    sym("i64"),
                                    [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("pa_i")], sym("k"), 4, 24]
                                ],
                                [
                                    sym("zext"),
                                    sym("i64"),
                                    [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("pb_i")], sym("k"), 4, 24]
                                ]
                            ],
                            [sym("ret"), 0]
                        ],
                        [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                    ],
                    [sym("ret"), 1]
                ]
            ]
        ],
        [sym("ret"), 0]
    ]

# Rebuilds the oversized `rt_w1d_eq_rec` routine form from inline quoted heads and same-shard
# pieces so no helper exceeds the function size cap; the result is `equal` to the original.
# local
def xa_air_rt_w1d_eq_rec_form():
    return xa_air_rt_w1d_concat(
        [
            [
                sym("routine"),
                "rt_w1d_eq_rec",
                [
                    [sym("a"), sym("val")],
                    [sym("b"), sym("val")],
                    [sym("rem"), sym("i64")],
                    [sym("slim"), sym("i64")]
                ],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard")]
            ],
            [
                xa_air_rt_w1d_concat(
                    [
                        [
                            sym("let*"),
                            [
                                [sym("wa0"), sym("i64"), [sym("val->i64"), sym("a")]],
                                [sym("wb0"), sym("i64"), [sym("val->i64"), sym("b")]],
                                [sym("ta0"), sym("i64"), [sym("and"), sym("wa0"), 7]]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("wa0"), sym("wb0")],
                                [
                                    sym("progn"),
                                    [sym("if"), [sym("and"), [sym("!="), sym("ta0"), 1], [sym("!="), sym("ta0"), 5]], [sym("ret"), 1]],
                                    [
                                        sym("if"),
                                        [sym("!="), [sym("tc-load"), sym("sandbox")], 2],
                                        [sym("tailcall"), "rt_w1d_eq_self_fast", sym("wa0")]
                                    ],
                                    [
                                        sym("let"),
                                        [[sym("sk"), sym("i64"), [sym("call"), "rt_w1d_eq_self_kind", sym("wa0")]]],
                                        [sym("if"), [sym("=="), sym("sk"), 0], [sym("ret"), 1]],
                                        [
                                            sym("if"),
                                            [sym("=="), sym("sk"), 2],
                                            [sym("ret"), [sym("if"), [sym("=="), [sym("call"), "rt_w1d_has_nan", sym("wa0")], 0], 1, 0]]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("or"), [sym("!="), sym("ta0"), [sym("and"), sym("wb0"), 7]], [sym("=="), sym("ta0"), 0]],
                                [sym("ret"), 0]
                            ]
                        ],
                        [
                            xa_air_rt_w1d_concat(
                                [
                                    [
                                        sym("let"),
                                        [
                                            [sym("ca"), sym("val"), sym("a")],
                                            [sym("cb"), sym("val"), sym("b")],
                                            [sym("wa"), sym("i64"), sym("wa0")],
                                            [sym("wb"), sym("i64"), sym("wb0")],
                                            [sym("ta"), sym("i64"), sym("ta0")],
                                            [sym("nrem"), sym("i64"), [sym("-"), sym("rem"), 2]]
                                        ]
                                    ],
                                    [
                                        xa_air_rt_w1d_concat(
                                            [
                                                xa_air_rt_w1d_eq_rec_piece_1(),
                                                [
                                                    xa_air_rt_w1d_concat(
                                                        [
                                                            [sym("if"), [sym("=="), sym("ta"), 5]],
                                                            [xa_air_rt_w1d_concat([xa_air_rt_w1d_eq_rec_piece_2(), xa_air_rt_w1d_eq_rec_piece_3()])]
                                                        ]
                                                    )
                                                ],
                                                xa_air_rt_w1d_eq_rec_piece_4()
                                            ]
                                        )
                                    ],
                                    [[sym("ret"), 0]]
                                ]
                            )
                        ]
                    ]
                )
            ]
        ]
    )

# Part 4 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
# `rt_w1d_equal_slow` .. `rt_b_put` (6 routines), verbatim in template order.
# local
def xa_air_rt_w1d_poly_part_04():
    return [
        [
            sym("routine"),
            "rt_w1d_equal_slow",
            [[sym("a"), sym("val")], [sym("b"), sym("val")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("s0"), sym("i64"), [sym("tc-load"), sym("stack-limit")]], [sym("slim"), sym("i64"), 0]],
                [
                    sym("if"),
                    [sym("!="), sym("s0"), 0],
                    [
                        sym("let"),
                        [
                            [
                                sym("act"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122888]], 0]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("act"), 0],
                            [sym("set!"), sym("slim"), sym("s0")],
                            [
                                sym("let"),
                                [[sym("sb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 40]]],
                                [
                                    sym("set!"),
                                    sym("slim"),
                                    [sym("if"), [sym("!="), sym("sb"), 0], [sym("+"), sym("sb"), 20480], sym("s0")]
                                ]
                            ]
                        ]
                    ]
                ],
                [sym("tailcall"), "rt_w1d_eq_rec", sym("a"), sym("b"), 1024, sym("slim")]
            ]
        ],
        [
            sym("routine"),
            "rt_equal_bool",
            [[sym("a"), sym("val")], [sym("b"), sym("val")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("wa"), sym("i64"), [sym("val->i64"), sym("a")]],
                    [sym("wb"), sym("i64"), [sym("val->i64"), sym("b")]],
                    [sym("ta"), sym("i64"), [sym("and"), sym("wa"), 7]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("wa"), sym("wb")],
                    [
                        sym("progn"),
                        [sym("if"), [sym("and"), [sym("!="), sym("ta"), 1], [sym("!="), sym("ta"), 5]], [sym("ret"), 1]],
                        [
                            sym("if"),
                            [sym("!="), [sym("tc-load"), sym("sandbox")], 2],
                            [sym("tailcall"), "rt_w1d_eq_self_fast", sym("wa")]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("ta"), 5],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("sub"),
                                        sym("i64"),
                                        [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wa")], -5], 248]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("!="), sym("sub"), 216],
                                        [sym("!="), sym("sub"), 104],
                                        [sym("!="), sym("sub"), 168],
                                        [sym("!="), sym("sub"), 56],
                                        [sym("!="), sym("sub"), 88],
                                        [sym("!="), sym("sub"), 120]
                                    ],
                                    [sym("ret"), 1]
                                ]
                            ]
                        ],
                        [sym("tailcall"), "rt_w1d_equal_slow", sym("a"), sym("b")]
                    ]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("!="), sym("ta"), [sym("and"), sym("wb"), 7]], [sym("=="), sym("ta"), 0]],
                    [sym("ret"), 0]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("ta"), 2],
                    [
                        sym("if"),
                        [sym("!="), [sym("tc-load"), sym("sandbox")], 2],
                        [
                            sym("let"),
                            [[sym("la"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wa")], 6]]],
                            [
                                sym("if"),
                                [sym("!="), sym("la"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wb")], 6]],
                                [sym("ret"), 0]
                            ],
                            [
                                sym("if"),
                                [sym("u<="), sym("la"), 16],
                                [
                                    sym("progn"),
                                    [
                                        sym("if"),
                                        [sym(">="), sym("la"), 8],
                                        [
                                            sym("ret"),
                                            [
                                                sym("if"),
                                                [
                                                    sym("=="),
                                                    [
                                                        sym("or"),
                                                        [
                                                            sym("xor"),
                                                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wa")], 14],
                                                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wb")], 14]
                                                        ],
                                                        [
                                                            sym("xor"),
                                                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("wa"), sym("la")]], 6],
                                                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("wb"), sym("la")]], 6]
                                                        ]
                                                    ],
                                                    0
                                                ],
                                                1,
                                                0
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym(">="), sym("la"), 4],
                                        [
                                            sym("ret"),
                                            [
                                                sym("if"),
                                                [
                                                    sym("=="),
                                                    [
                                                        sym("or"),
                                                        [
                                                            sym("xor"),
                                                            [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("wa")], 14]],
                                                            [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("wb")], 14]]
                                                        ],
                                                        [
                                                            sym("xor"),
                                                            [
                                                                sym("zext"),
                                                                sym("i64"),
                                                                [sym("load"), sym("i32"), [sym("i64->ptr"), [sym("+"), sym("wa"), sym("la")]], 10]
                                                            ],
                                                            [
                                                                sym("zext"),
                                                                sym("i64"),
                                                                [sym("load"), sym("i32"), [sym("i64->ptr"), [sym("+"), sym("wb"), sym("la")]], 10]
                                                            ]
                                                        ]
                                                    ],
                                                    0
                                                ],
                                                1,
                                                0
                                            ]
                                        ]
                                    ],
                                    [sym("if"), [sym("=="), sym("la"), 0], [sym("ret"), 1]],
                                    [
                                        sym("if"),
                                        [
                                            sym("!="),
                                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("wa")], 14]],
                                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("wb")], 14]]
                                        ],
                                        [sym("ret"), 0]
                                    ],
                                    [
                                        sym("if"),
                                        [
                                            sym("!="),
                                            [
                                                sym("zext"),
                                                sym("i64"),
                                                [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("wa"), sym("la")]], 13]
                                            ],
                                            [
                                                sym("zext"),
                                                sym("i64"),
                                                [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("wb"), sym("la")]], 13]
                                            ]
                                        ],
                                        [sym("ret"), 0]
                                    ],
                                    [
                                        sym("if"),
                                        [
                                            sym("and"),
                                            [sym("=="), sym("la"), 3],
                                            [
                                                sym("!="),
                                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("wa")], 15]],
                                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("wb")], 15]]
                                            ]
                                        ],
                                        [sym("ret"), 0]
                                    ],
                                    [sym("ret"), 1]
                                ]
                            ],
                            [
                                sym("tailcall"),
                                "rt_w1d_eq_bytes_raw",
                                [sym("+"), sym("wa"), 14],
                                sym("la"),
                                [sym("+"), sym("wb"), 14],
                                sym("la")
                            ]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("=="), sym("ta"), 3], [sym("=="), sym("ta"), 4], [sym("=="), sym("ta"), 7]],
                    [sym("ret"), 0]
                ],
                [sym("tailcall"), "rt_w1d_equal_slow", sym("a"), sym("b")]
            ]
        ],
        [
            sym("routine"),
            "rt_b_len",
            [[sym("v"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("w"), sym("i64"), [sym("val->i64"), sym("v")]],
                    [sym("tg"), sym("i64"), [sym("and"), sym("w"), 7]]
                ],
                [sym("if"), [sym("=="), sym("w"), 7], [sym("ret"), [sym("i64->val"), 0]]],
                [sym("if"), [sym("=="), sym("tg"), 2], [sym("tailcall"), "rt_b_string_length", sym("v")]],
                [sym("if"), [sym("=="), sym("tg"), 1], [sym("tailcall"), "rt_b_length", sym("v")]],
                [
                    sym("if"),
                    [sym("=="), sym("tg"), 5],
                    [
                        sym("let*"),
                        [
                            [sym("vp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("w"), 5]]],
                            [sym("hdr"), sym("i64"), [sym("load"), sym("i64"), sym("vp"), 0]],
                            [sym("sub"), sym("i64"), [sym("and"), sym("hdr"), 248]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("=="), sym("sub"), 104],
                                [sym("=="), sym("sub"), 168],
                                [sym("=="), sym("sub"), 136],
                                [sym("=="), sym("sub"), 56],
                                [sym("=="), sym("sub"), 88],
                                [sym("=="), sym("sub"), 184],
                                [sym("=="), sym("sub"), 248]
                            ],
                            [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("load"), sym("i64"), sym("vp"), 8], 3]]]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("sub"), 200],
                            [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("load"), sym("i64"), sym("vp"), 24], 3]]]
                        ],
                        [
                            sym("if"),
                            [sym("or"), [sym("=="), sym("sub"), 120], [sym("=="), sym("sub"), 152]],
                            [sym("ret"), [sym("fix-word"), [sym("-"), [sym("shr"), sym("hdr"), 8], 8]]]
                        ]
                    ]
                ],
                [sym("tailcall"), "rt_w1d_err_len_type_val", sym("v")]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_raws_at",
            [[sym("col"), sym("val")], [sym("idx"), sym("val")], [sym("is_i64"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [
                sym("let*"),
                [
                    [
                        sym("hdr"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("col")], 5]], 0]
                    ],
                    [sym("n"), sym("i64"), [sym("shr"), [sym("-"), [sym("shr"), sym("hdr"), 8], 8], 3]],
                    [sym("i"), sym("i64"), [sym("call"), "rt_w1d_idx_bounds", sym("idx"), sym("n")]],
                    [sym("oc"), sym("i64"), [sym("-"), [sym("val->i64"), sym("col")], 5]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("i"), 0],
                    [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("oc")], 8]]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("is_i64"), 0],
                    [
                        sym("tailcall"),
                        "rt_w1d_i64_to_val",
                        [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("oc")], sym("i"), 8, 8]
                    ],
                    [
                        sym("tailcall"),
                        "rt_f64_box",
                        [sym("loadx"), sym("f64"), [sym("i64->ptr"), sym("oc")], sym("i"), 8, 8]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_at",
            [[sym("col"), sym("val")], [sym("idx"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("w"), sym("i64"), [sym("val->i64"), sym("col")]],
                    [sym("tg"), sym("i64"), [sym("and"), sym("w"), 7]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("tg"), 2],
                    [sym("tailcall"), "rt_b_char_code_at", sym("col"), sym("idx")]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("=="), sym("tg"), 1], [sym("=="), sym("w"), 7]],
                    [sym("tailcall"), "rt_b_nth", sym("idx"), sym("col")]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("tg"), 5],
                    [
                        sym("let"),
                        [
                            [
                                sym("sub"),
                                sym("i64"),
                                [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5]], 0], 248]
                            ]
                        ],
                        [sym("if"), [sym("=="), sym("sub"), 104], [sym("tailcall"), "rt_b_vec_ref", sym("col"), sym("idx")]],
                        [
                            sym("if"),
                            [sym("=="), sym("sub"), 120],
                            [sym("tailcall"), "rt_w1d_raws_at", sym("col"), sym("idx"), 0]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("sub"), 152],
                            [sym("tailcall"), "rt_w1d_raws_at", sym("col"), sym("idx"), 1]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("sub"), 200],
                            [sym("tailcall"), "rt_b_slice_ref", sym("col"), sym("idx")]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("sub"), 136],
                            [sym("tailcall"), "rt_b_i64_vec_ref", sym("col"), sym("idx")]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("sub"), 56],
                            [sym("tailcall"), "rt_b_f64_vec_ref", sym("col"), sym("idx")]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("sub"), 88],
                            [sym("tailcall"), "rt_b_f32_vec_ref", sym("col"), sym("idx")]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("sub"), 184],
                            [sym("tailcall"), "rt_b_i32_vec_ref", sym("col"), sym("idx")]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("sub"), 248],
                            [sym("tailcall"), "rt_b_u8_vec_ref", sym("col"), sym("idx")]
                        ]
                    ]
                ],
                [sym("tailcall"), "rt_w1d_err_expects_val", [sym("data"), "rt_d_ef_at"], sym("w")]
            ]
        ],
        [
            sym("routine"),
            "rt_b_put",
            [[sym("col"), sym("val")], [sym("k"), sym("val")], [sym("v"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("w"), sym("i64"), [sym("val->i64"), sym("col")]],
                    [sym("tg"), sym("i64"), [sym("and"), sym("w"), 7]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("tg"), 5],
                    [
                        sym("let"),
                        [
                            [
                                sym("sub"),
                                sym("i64"),
                                [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5]], 0], 248]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("sub"), 168],
                            [sym("tailcall"), "rt_w1d_map_put_unchecked", sym("col"), sym("k"), sym("v")]
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("=="), sym("sub"), 104],
                                [sym("=="), sym("sub"), 120],
                                [sym("=="), sym("sub"), 152]
                            ],
                            [sym("tailcall"), "rt_b_vec_set", sym("col"), sym("k"), sym("v")]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("sub"), 136],
                            [sym("tailcall"), "rt_b_i64_vec_set", sym("col"), sym("k"), sym("v")]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("sub"), 56],
                            [sym("tailcall"), "rt_b_f64_vec_set", sym("col"), sym("k"), sym("v")]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("sub"), 88],
                            [sym("tailcall"), "rt_b_f32_vec_set", sym("col"), sym("k"), sym("v")]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("sub"), 184],
                            [sym("tailcall"), "rt_b_i32_vec_set", sym("col"), sym("k"), sym("v")]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("sub"), 248],
                            [sym("tailcall"), "rt_b_u8_vec_set", sym("col"), sym("k"), sym("v")]
                        ]
                    ]
                ],
                [sym("tailcall"), "rt_w1d_err_expects_val", [sym("data"), "rt_d_ef_put"], sym("w")]
            ]
        ]
    ]

# Part 5 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
# `rt_b_vec_ref` .. `rt_w1d_substring_clamp` (9 routines), verbatim in template order.
# local
def xa_air_rt_w1d_poly_part_05():
    return [
        [
            sym("routine"),
            "rt_b_vec_ref",
            [[sym("v"), sym("val")], [sym("idx"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("wv"), sym("i64"), [sym("val->i64"), sym("v")]],
                    [sym("wi"), sym("i64"), [sym("val->i64"), sym("idx")]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("wv"), 7], 5],
                    [sym("tailcall"), "rt_w1d_err_expects_val", [sym("data"), "rt_d_ef_vref"], sym("wv")]
                ],
                [
                    sym("let"),
                    [
                        [
                            sym("sub"),
                            sym("i64"),
                            [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wv")], -5], 248]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("sub"), 104],
                        [
                            sym("progn"),
                            [sym("if"), [sym("!="), [sym("and"), sym("wi"), 7], 0], [sym("tailcall"), "rt_prim_oob_val"]],
                            [
                                sym("let"),
                                [
                                    [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wv")], 3]],
                                    [sym("i"), sym("i64"), [sym("sar"), sym("wi"), 3]]
                                ],
                                [
                                    sym("if"),
                                    [sym("u>="), sym("i"), sym("n")],
                                    [
                                        sym("progn"),
                                        [sym("if"), [sym("<"), sym("i"), 0], [sym("set!"), sym("i"), [sym("+"), sym("i"), sym("n")]]],
                                        [sym("if"), [sym("u>="), sym("i"), sym("n")], [sym("tailcall"), "rt_prim_oob_val"]]
                                    ]
                                ],
                                [sym("ret"), [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("wv")], sym("i"), 8, 11]]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("sub"), 120],
                        [sym("tailcall"), "rt_vec_ref_raw", sym("v"), sym("idx"), 0]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("sub"), 152],
                        [sym("tailcall"), "rt_vec_ref_raw", sym("v"), sym("idx"), 1]
                    ],
                    [sym("tailcall"), "rt_w1d_err_expects_val", [sym("data"), "rt_d_ef_vref"], sym("wv")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_vec_len",
            [[sym("v"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("w"), sym("i64"), [sym("val->i64"), sym("v")]]],
                [sym("if"), [sym("!="), [sym("and"), sym("w"), 7], 5], [sym("tailcall"), "rt_prim_oob_val"]],
                [
                    sym("let*"),
                    [
                        [sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], -5]],
                        [sym("sub"), sym("i64"), [sym("and"), sym("hdr"), 248]]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("sub"), 104],
                        [
                            sym("ret"),
                            [sym("fix-word"), [sym("shl"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 3], 3]]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("=="), sym("sub"), 120], [sym("=="), sym("sub"), 152]],
                        [sym("ret"), [sym("fix-word"), [sym("-"), [sym("shr"), sym("hdr"), 8], 8]]]
                    ],
                    [sym("tailcall"), "rt_prim_oob_val"]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_char_code_at",
            [[sym("s"), sym("val")], [sym("idx"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]],
                    [sym("wi"), sym("i64"), [sym("val->i64"), sym("idx")]]
                ],
                [sym("if"), [sym("!="), [sym("and"), sym("ws"), 7], 2], [sym("tailcall"), "rt_w1d_err_not_str_val"]],
                [sym("if"), [sym("!="), [sym("and"), sym("wi"), 7], 0], [sym("tailcall"), "rt_w1d_err_not_num_val"]],
                [
                    sym("let"),
                    [
                        [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], 6]],
                        [sym("i"), sym("i64"), [sym("sar"), sym("wi"), 3]]
                    ],
                    [
                        sym("if"),
                        [sym("u>="), sym("i"), sym("slen")],
                        [
                            sym("progn"),
                            [sym("if"), [sym("<"), sym("i"), 0], [sym("set!"), sym("i"), [sym("+"), sym("i"), sym("slen")]]],
                            [sym("if"), [sym("u>="), sym("i"), sym("slen")], [sym("tailcall"), "rt_prim_oob_val"]]
                        ]
                    ],
                    [
                        sym("ret"),
                        [
                            sym("fix-word"),
                            [
                                sym("shl"),
                                [
                                    sym("zext"),
                                    sym("i64"),
                                    [sym("load"), sym("i8"), [sym("i64->ptr"), sym("ws")], [sym("+"), 14, sym("i")]]
                                ],
                                3
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_string_ref",
            [[sym("s"), sym("val")], [sym("idx"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]],
                    [sym("wi"), sym("i64"), [sym("val->i64"), sym("idx")]]
                ],
                [sym("if"), [sym("!="), [sym("and"), sym("ws"), 7], 2], [sym("tailcall"), "rt_w1d_err_not_str_val"]],
                [sym("if"), [sym("!="), [sym("and"), sym("wi"), 7], 0], [sym("tailcall"), "rt_w1d_err_not_num_val"]],
                [
                    sym("let"),
                    [
                        [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], 6]],
                        [sym("i"), sym("i64"), [sym("sar"), sym("wi"), 3]]
                    ],
                    [
                        sym("if"),
                        [sym("u>="), sym("i"), sym("slen")],
                        [
                            sym("progn"),
                            [sym("if"), [sym("<"), sym("i"), 0], [sym("set!"), sym("i"), [sym("+"), sym("i"), sym("slen")]]],
                            [sym("if"), [sym("u>="), sym("i"), sym("slen")], [sym("tailcall"), "rt_prim_oob_val"]]
                        ]
                    ],
                    [
                        sym("let"),
                        [
                            [
                                sym("b"),
                                sym("i64"),
                                [
                                    sym("zext"),
                                    sym("i64"),
                                    [sym("load"), sym("i8"), [sym("i64->ptr"), sym("ws")], [sym("+"), 14, sym("i")]]
                                ]
                            ],
                            [sym("tbl"), sym("i64"), [sym("val->i64"), [sym("data"), "rt_d_byte_strs"]]]
                        ],
                        [sym("ret"), [sym("i64->val"), [sym("or"), [sym("+"), sym("tbl"), [sym("*"), sym("b"), 24]], 2]]]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_str_copy_finish",
            [[sym("cur"), sym("i64")], [sym("src"), sym("i64")], [sym("n"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("u>="), sym("n"), 64],
                [
                    sym("impl"),
                    [
                        sym("x86-64"),
                        [sym("call-void"), "rt_w1f_u8_copy_avx", [sym("+"), sym("cur"), 16], sym("src"), sym("n")]
                    ],
                    [
                        sym("aarch64"),
                        [sym("call-void"), "rt_w1f_u8_copy_avx", [sym("+"), sym("cur"), 16], sym("src"), sym("n")]
                    ],
                    [
                        sym("portable"),
                        [
                            sym("memcpy"),
                            [sym("i64->ptr"), [sym("+"), sym("cur"), 16]],
                            [sym("i64->ptr"), sym("src")],
                            sym("n")
                        ]
                    ]
                ],
                [
                    sym("memcpy"),
                    [sym("i64->ptr"), [sym("+"), sym("cur"), 16]],
                    [sym("i64->ptr"), sym("src")],
                    sym("n")
                ]
            ],
            [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 2]]]
        ],
        [
            sym("routine"),
            "rt_w1d_substring_slow",
            [[sym("s"), sym("val")], [sym("si"), sym("i64")], [sym("sub_len"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [
                sym("let*"),
                [
                    [sym("out"), sym("val"), [sym("call"), "rt_str_alloc_any", sym("sub_len")]],
                    [sym("oo"), sym("i64"), [sym("-"), [sym("val->i64"), sym("out")], 2]],
                    [sym("os"), sym("i64"), [sym("-"), [sym("val->i64"), sym("s")], 2]]
                ],
                [
                    sym("if"),
                    [sym("u>="), sym("sub_len"), 64],
                    [
                        sym("impl"),
                        [
                            sym("x86-64"),
                            [
                                sym("call-void"),
                                "rt_w1f_u8_copy_avx",
                                [sym("+"), sym("oo"), 16],
                                [sym("+"), [sym("+"), sym("os"), 16], sym("si")],
                                sym("sub_len")
                            ]
                        ],
                        [
                            sym("aarch64"),
                            [
                                sym("call-void"),
                                "rt_w1f_u8_copy_avx",
                                [sym("+"), sym("oo"), 16],
                                [sym("+"), [sym("+"), sym("os"), 16], sym("si")],
                                sym("sub_len")
                            ]
                        ],
                        [
                            sym("portable"),
                            [
                                sym("memcpy"),
                                [sym("i64->ptr"), [sym("+"), sym("oo"), 16]],
                                [sym("i64->ptr"), [sym("+"), [sym("+"), sym("os"), 16], sym("si")]],
                                sym("sub_len")
                            ]
                        ]
                    ],
                    [
                        sym("memcpy"),
                        [sym("i64->ptr"), [sym("+"), sym("oo"), 16]],
                        [sym("i64->ptr"), [sym("+"), [sym("+"), sym("os"), 16], sym("si")]],
                        sym("sub_len")
                    ]
                ],
                [sym("ret"), sym("out")]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_substring_sb",
            [[sym("s"), sym("val")], [sym("start"), sym("val")], [sym("end"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("let*"),
                [
                    [sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]],
                    [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], 6]],
                    [sym("si"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("start")], 3]],
                    [sym("ei"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("end")], 3]]
                ],
                [
                    sym("if"),
                    [sym("<"), sym("si"), 0],
                    [
                        sym("progn"),
                        [sym("set!"), sym("si"), [sym("+"), sym("si"), sym("slen")]],
                        [sym("if"), [sym("<"), sym("si"), 0], [sym("set!"), sym("si"), 0]]
                    ]
                ],
                [sym("if"), [sym(">"), sym("si"), sym("slen")], [sym("set!"), sym("si"), sym("slen")]],
                [
                    sym("if"),
                    [sym("<"), sym("ei"), 0],
                    [
                        sym("progn"),
                        [sym("set!"), sym("ei"), [sym("+"), sym("ei"), sym("slen")]],
                        [sym("if"), [sym("<"), sym("ei"), 0], [sym("set!"), sym("ei"), 0]]
                    ]
                ],
                [sym("if"), [sym(">"), sym("ei"), sym("slen")], [sym("set!"), sym("ei"), sym("slen")]],
                [
                    sym("let"),
                    [[sym("sub_len"), sym("i64"), [sym("-"), sym("ei"), sym("si")]]],
                    [
                        sym("if"),
                        [sym("<="), sym("sub_len"), 0],
                        [sym("progn"), [sym("call-void"), "rt_w1d_sb_charge", 1], [sym("ret"), [sym("data"), "rt_d_empty"]]]
                    ],
                    [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1, [sym("shr"), sym("sub_len"), 6]]],
                    [
                        sym("if"),
                        [sym("=="), sym("sub_len"), 1],
                        [
                            sym("let"),
                            [
                                [
                                    sym("b"),
                                    sym("i64"),
                                    [
                                        sym("zext"),
                                        sym("i64"),
                                        [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("val->i64"), sym("s")]], [sym("+"), 14, sym("si")]]
                                    ]
                                ],
                                [sym("tbl"), sym("i64"), [sym("val->i64"), [sym("data"), "rt_d_byte_strs"]]]
                            ],
                            [sym("ret"), [sym("i64->val"), [sym("or"), [sym("+"), sym("tbl"), [sym("*"), sym("b"), 24]], 2]]]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("and"), [sym("=="), sym("si"), 0], [sym("=="), sym("sub_len"), sym("slen")]],
                        [sym("ret"), sym("s")]
                    ],
                    [sym("tailcall"), "rt_w1d_substring_slow", sym("s"), sym("si"), sym("sub_len")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_str_copy_med",
            [[sym("cur"), sym("i64")], [sym("src"), sym("i64")], [sym("len"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("dp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("cur"), 16]]],
                    [sym("sp"), sym("ptr"), [sym("i64->ptr"), sym("src")]]
                ],
                [
                    sym("vstore"),
                    [sym("vec"), sym("i8"), 16],
                    sym("dp"),
                    0,
                    [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), 0]
                ],
                [
                    sym("vstore"),
                    [sym("vec"), sym("i8"), 16],
                    sym("dp"),
                    16,
                    [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), 16]
                ],
                [
                    sym("vstore"),
                    [sym("vec"), sym("i8"), 16],
                    sym("dp"),
                    [sym("-"), sym("len"), 32],
                    [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), [sym("-"), sym("len"), 32]]
                ],
                [
                    sym("vstore"),
                    [sym("vec"), sym("i8"), 16],
                    sym("dp"),
                    [sym("-"), sym("len"), 16],
                    [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), [sym("-"), sym("len"), 16]]
                ],
                [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 2]]]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_substring_clamp",
            [
                [sym("ws"), sym("i64")],
                [sym("si_in"), sym("i64")],
                [sym("ei_in"), sym("i64")],
                [sym("slen"), sym("i64")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("si"), sym("i64"), sym("si_in")], [sym("ei"), sym("i64"), sym("ei_in")]],
                [
                    sym("if"),
                    [sym("<"), sym("si"), 0],
                    [
                        sym("progn"),
                        [sym("set!"), sym("si"), [sym("+"), sym("si"), sym("slen")]],
                        [sym("if"), [sym("<"), sym("si"), 0], [sym("set!"), sym("si"), 0]]
                    ]
                ],
                [sym("if"), [sym(">"), sym("si"), sym("slen")], [sym("set!"), sym("si"), sym("slen")]],
                [
                    sym("if"),
                    [sym("<"), sym("ei"), 0],
                    [
                        sym("progn"),
                        [sym("set!"), sym("ei"), [sym("+"), sym("ei"), sym("slen")]],
                        [sym("if"), [sym("<"), sym("ei"), 0], [sym("set!"), sym("ei"), 0]]
                    ]
                ],
                [sym("if"), [sym(">"), sym("ei"), sym("slen")], [sym("set!"), sym("ei"), sym("slen")]],
                [
                    sym("let"),
                    [[sym("sub_len"), sym("i64"), [sym("-"), sym("ei"), sym("si")]]],
                    [sym("if"), [sym("<="), sym("sub_len"), 0], [sym("ret"), [sym("data"), "rt_d_empty"]]],
                    [
                        sym("if"),
                        [sym("=="), sym("sub_len"), 1],
                        [
                            sym("let"),
                            [
                                [
                                    sym("b"),
                                    sym("i64"),
                                    [
                                        sym("zext"),
                                        sym("i64"),
                                        [sym("load"), sym("i8"), [sym("i64->ptr"), sym("ws")], [sym("+"), 14, sym("si")]]
                                    ]
                                ],
                                [sym("tbl"), sym("i64"), [sym("val->i64"), [sym("data"), "rt_d_byte_strs"]]]
                            ],
                            [sym("ret"), [sym("i64->val"), [sym("or"), [sym("+"), sym("tbl"), [sym("*"), sym("b"), 24]], 2]]]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("and"), [sym("=="), sym("si"), 0], [sym("=="), sym("sub_len"), sym("slen")]],
                        [sym("ret"), [sym("i64->val"), sym("ws")]]
                    ],
                    [sym("tailcall"), "rt_w1d_substring_alloc", sym("ws"), sym("si"), sym("sub_len")]
                ]
            ]
        ]
    ]

# Part 6 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
# `rt_w1d_substring_alloc` .. `rt_w1d_str_append2_copy_long` (5 routines), verbatim in template order.
# local
def xa_air_rt_w1d_poly_part_06():
    return [
        [
            sym("routine"),
            "rt_w1d_substring_alloc",
            [[sym("ws"), sym("i64")], [sym("si"), sym("i64")], [sym("sub_len"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("totb"), sym("i64"), [sym("and"), [sym("+"), sym("sub_len"), 24], -8]],
                    [sym("cur"), sym("i64"), [sym("hp-get")]],
                    [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), sym("totb")]]
                ],
                [
                    sym("if"),
                    [sym("u>"), sym("nxt"), [sym("hl-get")]],
                    [sym("tailcall"), "rt_w1d_substring_slow", [sym("i64->val"), sym("ws")], sym("si"), sym("sub_len")]
                ],
                [sym("hp-set"), sym("nxt")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("nxt")], -8, 0],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("cur")],
                    0,
                    [sym("or"), [sym("shl"), sym("totb"), 8], 16]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8, sym("sub_len")],
                [
                    sym("let"),
                    [[sym("w"), sym("i64"), [sym("+"), sym("ws"), sym("si")]]],
                    [
                        sym("if"),
                        [sym("u<="), sym("sub_len"), 16],
                        [
                            sym("if"),
                            [sym("u>="), sym("sub_len"), 8],
                            [
                                sym("progn"),
                                [
                                    sym("store"),
                                    sym("i64"),
                                    [sym("i64->ptr"), sym("cur")],
                                    16,
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 14]
                                ],
                                [
                                    sym("store"),
                                    sym("i64"),
                                    [sym("i64->ptr"), [sym("+"), sym("cur"), sym("sub_len")]],
                                    8,
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("w"), sym("sub_len")]], 6]
                                ],
                                [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 2]]]
                            ],
                            [
                                sym("if"),
                                [sym("u>="), sym("sub_len"), 4],
                                [
                                    sym("progn"),
                                    [
                                        sym("store"),
                                        sym("i32"),
                                        [sym("i64->ptr"), sym("cur")],
                                        16,
                                        [sym("load"), sym("i32"), [sym("i64->ptr"), sym("w")], 14]
                                    ],
                                    [
                                        sym("store"),
                                        sym("i32"),
                                        [sym("i64->ptr"), [sym("+"), sym("cur"), sym("sub_len")]],
                                        12,
                                        [sym("load"), sym("i32"), [sym("i64->ptr"), [sym("+"), sym("w"), sym("sub_len")]], 10]
                                    ],
                                    [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 2]]]
                                ],
                                [
                                    sym("progn"),
                                    [
                                        sym("store"),
                                        sym("i16"),
                                        [sym("i64->ptr"), sym("cur")],
                                        16,
                                        [sym("load"), sym("i16"), [sym("i64->ptr"), sym("w")], 14]
                                    ],
                                    [
                                        sym("store"),
                                        sym("i16"),
                                        [sym("i64->ptr"), [sym("+"), sym("cur"), sym("sub_len")]],
                                        14,
                                        [sym("load"), sym("i16"), [sym("i64->ptr"), [sym("+"), sym("w"), sym("sub_len")]], 12]
                                    ],
                                    [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 2]]]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("u<="), sym("sub_len"), 32],
                        [
                            sym("progn"),
                            [
                                sym("vstore"),
                                [sym("vec"), sym("i8"), 16],
                                [sym("i64->ptr"), sym("cur")],
                                16,
                                [sym("vload"), [sym("vec"), sym("i8"), 16], [sym("i64->ptr"), sym("w")], 14]
                            ],
                            [
                                sym("vstore"),
                                [sym("vec"), sym("i8"), 16],
                                [sym("i64->ptr"), [sym("+"), sym("cur"), sym("sub_len")]],
                                0,
                                [
                                    sym("vload"),
                                    [sym("vec"), sym("i8"), 16],
                                    [sym("i64->ptr"), [sym("+"), sym("w"), sym("sub_len")]],
                                    -2
                                ]
                            ],
                            [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 2]]]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("u>"), sym("sub_len"), 64],
                        [sym("tailcall"), "rt_w1d_str_copy_finish", sym("cur"), [sym("+"), sym("w"), 14], sym("sub_len")],
                        [sym("tailcall"), "rt_w1d_str_copy_med", sym("cur"), [sym("+"), sym("w"), 14], sym("sub_len")]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_substring",
            [[sym("s"), sym("val")], [sym("start"), sym("val")], [sym("end"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]],
                    [sym("w1"), sym("i64"), [sym("val->i64"), sym("start")]],
                    [sym("w2"), sym("i64"), [sym("val->i64"), sym("end")]]
                ],
                [
                    sym("if"),
                    [
                        sym("!="),
                        [sym("and"), [sym("or"), [sym("xor"), sym("ws"), 2], [sym("or"), sym("w1"), sym("w2")]], 7],
                        0
                    ],
                    [
                        sym("if"),
                        [sym("!="), [sym("and"), sym("ws"), 7], 2],
                        [sym("tailcall"), "rt_w1d_err_not_str_val"],
                        [sym("tailcall"), "rt_w1d_err_not_num_val"]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                    [
                        sym("tailcall"),
                        "rt_w1d_substring_sb",
                        [sym("i64->val"), sym("ws")],
                        [sym("i64->val"), sym("w1")],
                        [sym("i64->val"), sym("w2")]
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], 6]],
                        [sym("si"), sym("i64"), [sym("sar"), sym("w1"), 3]],
                        [sym("ei"), sym("i64"), [sym("sar"), sym("w2"), 3]]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("u>"), sym("si"), sym("slen")], [sym("u>"), sym("ei"), sym("slen")]],
                        [sym("tailcall"), "rt_w1d_substring_clamp", sym("ws"), sym("si"), sym("ei"), sym("slen")]
                    ],
                    [
                        sym("let"),
                        [[sym("sub_len"), sym("i64"), [sym("-"), sym("ei"), sym("si")]]],
                        [sym("if"), [sym("<="), sym("sub_len"), 0], [sym("ret"), [sym("data"), "rt_d_empty"]]],
                        [
                            sym("if"),
                            [sym("=="), sym("sub_len"), 1],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("b"),
                                        sym("i64"),
                                        [
                                            sym("zext"),
                                            sym("i64"),
                                            [sym("load"), sym("i8"), [sym("i64->ptr"), sym("ws")], [sym("+"), 14, sym("si")]]
                                        ]
                                    ],
                                    [sym("tbl"), sym("i64"), [sym("val->i64"), [sym("data"), "rt_d_byte_strs"]]]
                                ],
                                [sym("ret"), [sym("i64->val"), [sym("or"), [sym("+"), sym("tbl"), [sym("*"), sym("b"), 24]], 2]]]
                            ]
                        ],
                        [sym("if"), [sym("=="), sym("sub_len"), sym("slen")], [sym("ret"), [sym("i64->val"), sym("ws")]]],
                        [
                            sym("if"),
                            [sym("u>"), sym("sub_len"), 32],
                            [sym("tailcall"), "rt_w1d_substring_alloc", sym("ws"), sym("si"), sym("sub_len")]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("totb"), sym("i64"), [sym("and"), [sym("+"), sym("sub_len"), 24], -8]],
                                [sym("cur"), sym("i64"), [sym("hp-get")]],
                                [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), sym("totb")]]
                            ],
                            [
                                sym("if"),
                                [sym("u>"), sym("nxt"), [sym("hl-get")]],
                                [sym("tailcall"), "rt_w1d_substring_slow", [sym("i64->val"), sym("ws")], sym("si"), sym("sub_len")]
                            ],
                            [sym("hp-set"), sym("nxt")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("nxt")], -8, 0],
                            [
                                sym("store"),
                                sym("i64"),
                                [sym("i64->ptr"), sym("cur")],
                                0,
                                [sym("or"), [sym("shl"), sym("totb"), 8], 16]
                            ],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8, sym("sub_len")],
                            [
                                sym("let"),
                                [[sym("w"), sym("i64"), [sym("+"), sym("ws"), sym("si")]]],
                                [
                                    sym("if"),
                                    [sym("u<="), sym("sub_len"), 16],
                                    [
                                        sym("if"),
                                        [sym("u>="), sym("sub_len"), 8],
                                        [
                                            sym("progn"),
                                            [
                                                sym("store"),
                                                sym("i64"),
                                                [sym("i64->ptr"), sym("cur")],
                                                16,
                                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 14]
                                            ],
                                            [
                                                sym("store"),
                                                sym("i64"),
                                                [sym("i64->ptr"), [sym("+"), sym("cur"), sym("sub_len")]],
                                                8,
                                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("w"), sym("sub_len")]], 6]
                                            ],
                                            [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 2]]]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("u>="), sym("sub_len"), 4],
                                            [
                                                sym("progn"),
                                                [
                                                    sym("store"),
                                                    sym("i32"),
                                                    [sym("i64->ptr"), sym("cur")],
                                                    16,
                                                    [sym("load"), sym("i32"), [sym("i64->ptr"), sym("w")], 14]
                                                ],
                                                [
                                                    sym("store"),
                                                    sym("i32"),
                                                    [sym("i64->ptr"), [sym("+"), sym("cur"), sym("sub_len")]],
                                                    12,
                                                    [sym("load"), sym("i32"), [sym("i64->ptr"), [sym("+"), sym("w"), sym("sub_len")]], 10]
                                                ],
                                                [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 2]]]
                                            ],
                                            [
                                                sym("progn"),
                                                [
                                                    sym("store"),
                                                    sym("i16"),
                                                    [sym("i64->ptr"), sym("cur")],
                                                    16,
                                                    [sym("load"), sym("i16"), [sym("i64->ptr"), sym("w")], 14]
                                                ],
                                                [
                                                    sym("store"),
                                                    sym("i16"),
                                                    [sym("i64->ptr"), [sym("+"), sym("cur"), sym("sub_len")]],
                                                    14,
                                                    [sym("load"), sym("i16"), [sym("i64->ptr"), [sym("+"), sym("w"), sym("sub_len")]], 12]
                                                ],
                                                [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 2]]]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    sym("vstore"),
                                    [sym("vec"), sym("i8"), 16],
                                    [sym("i64->ptr"), sym("cur")],
                                    16,
                                    [sym("vload"), [sym("vec"), sym("i8"), 16], [sym("i64->ptr"), sym("w")], 14]
                                ],
                                [
                                    sym("vstore"),
                                    [sym("vec"), sym("i8"), 16],
                                    [sym("i64->ptr"), [sym("+"), sym("cur"), sym("sub_len")]],
                                    0,
                                    [
                                        sym("vload"),
                                        [sym("vec"), sym("i8"), 16],
                                        [sym("i64->ptr"), [sym("+"), sym("w"), sym("sub_len")]],
                                        -2
                                    ]
                                ],
                                [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 2]]]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_str_append2_slow",
            [[sym("a"), sym("val")], [sym("b"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("let*"),
                [
                    [
                        sym("la"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("a")]], 6]
                    ],
                    [
                        sym("lb"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("b")]], 6]
                    ],
                    [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", [sym("+"), sym("la"), sym("lb")]]],
                    [sym("oo"), sym("i64"), [sym("-"), [sym("val->i64"), sym("out")], 2]],
                    [sym("oa"), sym("i64"), [sym("-"), [sym("val->i64"), sym("a")], 2]],
                    [sym("ob"), sym("i64"), [sym("-"), [sym("val->i64"), sym("b")], 2]]
                ],
                [
                    sym("memcpy"),
                    [sym("i64->ptr"), [sym("+"), sym("oo"), 16]],
                    [sym("i64->ptr"), [sym("+"), sym("oa"), 16]],
                    sym("la")
                ],
                [
                    sym("memcpy"),
                    [sym("i64->ptr"), [sym("+"), [sym("+"), sym("oo"), 16], sym("la")]],
                    [sym("i64->ptr"), [sym("+"), sym("ob"), 16]],
                    sym("lb")
                ],
                [sym("ret"), sym("out")]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_str_append2_sb",
            [[sym("a"), sym("val")], [sym("b"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [
                    [
                        sym("la"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("a")]], 6]
                    ],
                    [
                        sym("lb"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("b")]], 6]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("la"), 0],
                    [sym("progn"), [sym("call-void"), "rt_w1d_sb_charge", 1], [sym("ret"), sym("b")]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("lb"), 0],
                    [sym("progn"), [sym("call-void"), "rt_w1d_sb_charge", 1], [sym("ret"), sym("a")]]
                ],
                [
                    sym("call-void"),
                    "rt_w1d_sb_charge",
                    [sym("+"), 1, [sym("shr"), [sym("+"), sym("la"), sym("lb")], 6]]
                ],
                [sym("tailcall"), "rt_w1d_str_append2_slow", sym("a"), sym("b")]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_str_append2_copy_long",
            [
                [sym("cur"), sym("i64")],
                [sym("wa"), sym("i64")],
                [sym("wb"), sym("i64")],
                [sym("la"), sym("i64")],
                [sym("lb"), sym("i64")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("memcpy"),
                [sym("i64->ptr"), [sym("+"), sym("cur"), 16]],
                [sym("i64->ptr"), [sym("+"), sym("wa"), 14]],
                sym("la")
            ],
            [
                sym("memcpy"),
                [sym("i64->ptr"), [sym("+"), [sym("+"), sym("cur"), 16], sym("la")]],
                [sym("i64->ptr"), [sym("+"), sym("wb"), 14]],
                sym("lb")
            ],
            [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 2]]]
        ]
    ]

# Part 7 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
# `rt_w1d_str_append2_fill` .. `rt_w1d_str_append_fill` (4 routines), verbatim in template order.
# local
def xa_air_rt_w1d_poly_part_07():
    return [
        [
            sym("routine"),
            "rt_w1d_str_append2_fill",
            [
                [sym("cur"), sym("i64")],
                [sym("wa"), sym("i64")],
                [sym("wb"), sym("i64")],
                [sym("la"), sym("i64")],
                [sym("lb"), sym("i64")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("da"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("cur"), 16]]],
                    [sym("sa"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("wa"), 14]]]
                ],
                [
                    sym("if"),
                    [sym(">="), sym("la"), 8],
                    [
                        sym("if"),
                        [sym("<="), sym("la"), 16],
                        [
                            sym("progn"),
                            [sym("store"), sym("i64"), sym("da"), 0, [sym("load"), sym("i64"), sym("sa"), 0]],
                            [
                                sym("store"),
                                sym("i64"),
                                sym("da"),
                                [sym("-"), sym("la"), 8],
                                [sym("load"), sym("i64"), sym("sa"), [sym("-"), sym("la"), 8]]
                            ]
                        ],
                        [
                            sym("progn"),
                            [sym("store"), sym("i64"), sym("da"), 0, [sym("load"), sym("i64"), sym("sa"), 0]],
                            [sym("store"), sym("i64"), sym("da"), 8, [sym("load"), sym("i64"), sym("sa"), 8]],
                            [
                                sym("store"),
                                sym("i64"),
                                sym("da"),
                                [sym("-"), sym("la"), 16],
                                [sym("load"), sym("i64"), sym("sa"), [sym("-"), sym("la"), 16]]
                            ],
                            [
                                sym("store"),
                                sym("i64"),
                                sym("da"),
                                [sym("-"), sym("la"), 8],
                                [sym("load"), sym("i64"), sym("sa"), [sym("-"), sym("la"), 8]]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym(">="), sym("la"), 4],
                        [
                            sym("progn"),
                            [sym("store"), sym("i32"), sym("da"), 0, [sym("load"), sym("i32"), sym("sa"), 0]],
                            [
                                sym("store"),
                                sym("i32"),
                                sym("da"),
                                [sym("-"), sym("la"), 4],
                                [sym("load"), sym("i32"), sym("sa"), [sym("-"), sym("la"), 4]]
                            ]
                        ],
                        [
                            sym("progn"),
                            [sym("store"), sym("i8"), sym("da"), 0, [sym("load"), sym("i8"), sym("sa"), 0]],
                            [
                                sym("if"),
                                [sym(">"), sym("la"), 1],
                                [sym("store"), sym("i8"), sym("da"), 1, [sym("load"), sym("i8"), sym("sa"), 1]]
                            ],
                            [
                                sym("if"),
                                [sym(">"), sym("la"), 2],
                                [sym("store"), sym("i8"), sym("da"), 2, [sym("load"), sym("i8"), sym("sa"), 2]]
                            ]
                        ]
                    ]
                ]
            ],
            [
                sym("let"),
                [
                    [sym("db"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("+"), sym("cur"), 16], sym("la")]]],
                    [sym("sb"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("wb"), 14]]]
                ],
                [
                    sym("if"),
                    [sym(">="), sym("lb"), 8],
                    [
                        sym("if"),
                        [sym("<="), sym("lb"), 16],
                        [
                            sym("progn"),
                            [sym("store"), sym("i64"), sym("db"), 0, [sym("load"), sym("i64"), sym("sb"), 0]],
                            [
                                sym("store"),
                                sym("i64"),
                                sym("db"),
                                [sym("-"), sym("lb"), 8],
                                [sym("load"), sym("i64"), sym("sb"), [sym("-"), sym("lb"), 8]]
                            ]
                        ],
                        [
                            sym("progn"),
                            [sym("store"), sym("i64"), sym("db"), 0, [sym("load"), sym("i64"), sym("sb"), 0]],
                            [sym("store"), sym("i64"), sym("db"), 8, [sym("load"), sym("i64"), sym("sb"), 8]],
                            [
                                sym("store"),
                                sym("i64"),
                                sym("db"),
                                [sym("-"), sym("lb"), 16],
                                [sym("load"), sym("i64"), sym("sb"), [sym("-"), sym("lb"), 16]]
                            ],
                            [
                                sym("store"),
                                sym("i64"),
                                sym("db"),
                                [sym("-"), sym("lb"), 8],
                                [sym("load"), sym("i64"), sym("sb"), [sym("-"), sym("lb"), 8]]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym(">="), sym("lb"), 4],
                        [
                            sym("progn"),
                            [sym("store"), sym("i32"), sym("db"), 0, [sym("load"), sym("i32"), sym("sb"), 0]],
                            [
                                sym("store"),
                                sym("i32"),
                                sym("db"),
                                [sym("-"), sym("lb"), 4],
                                [sym("load"), sym("i32"), sym("sb"), [sym("-"), sym("lb"), 4]]
                            ]
                        ],
                        [
                            sym("progn"),
                            [sym("store"), sym("i8"), sym("db"), 0, [sym("load"), sym("i8"), sym("sb"), 0]],
                            [
                                sym("if"),
                                [sym(">"), sym("lb"), 1],
                                [sym("store"), sym("i8"), sym("db"), 1, [sym("load"), sym("i8"), sym("sb"), 1]]
                            ],
                            [
                                sym("if"),
                                [sym(">"), sym("lb"), 2],
                                [sym("store"), sym("i8"), sym("db"), 2, [sym("load"), sym("i8"), sym("sb"), 2]]
                            ]
                        ]
                    ]
                ]
            ],
            [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 2]]]
        ],
        [
            sym("routine"),
            "rt_str_append2",
            [[sym("a"), sym("val")], [sym("b"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("wa"), sym("i64"), [sym("val->i64"), sym("a")]],
                    [sym("wb"), sym("i64"), [sym("val->i64"), sym("b")]]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("!="), [sym("and"), sym("wa"), 7], 2], [sym("!="), [sym("and"), sym("wb"), 7], 2]],
                    [sym("tailcall"), "rt_w1d_err_not_str_val"]
                ],
                [
                    sym("if"),
                    [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                    [
                        sym("tailcall"),
                        "rt_w1d_str_append2_sb",
                        [sym("i64->val"), sym("wa")],
                        [sym("i64->val"), sym("wb")]
                    ]
                ],
                [
                    sym("let"),
                    [
                        [sym("la"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wa")], 6]],
                        [sym("lb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wb")], 6]]
                    ],
                    [sym("if"), [sym("=="), sym("la"), 0], [sym("ret"), [sym("i64->val"), sym("wb")]]],
                    [sym("if"), [sym("=="), sym("lb"), 0], [sym("ret"), [sym("i64->val"), sym("wa")]]],
                    [
                        sym("if"),
                        [sym("or"), [sym("u>"), sym("la"), 67108864], [sym("u>"), sym("lb"), 67108864]],
                        [sym("tailcall"), "rt_err_str_big_val"]
                    ],
                    [
                        sym("let"),
                        [[sym("tot"), sym("i64"), [sym("+"), sym("la"), sym("lb")]]],
                        [sym("if"), [sym("u>"), sym("tot"), 67108864], [sym("tailcall"), "rt_err_str_big_val"]],
                        [
                            sym("let*"),
                            [
                                [sym("totb"), sym("i64"), [sym("and"), [sym("+"), sym("tot"), 24], -8]],
                                [sym("cur"), sym("i64"), [sym("hp-get")]],
                                [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), sym("totb")]]
                            ],
                            [
                                sym("if"),
                                [sym("or"), [sym("u<"), sym("nxt"), sym("cur")], [sym("u>"), sym("nxt"), [sym("hl-get")]]],
                                [
                                    sym("tailcall"),
                                    "rt_w1d_str_append2_slow",
                                    [sym("i64->val"), sym("wa")],
                                    [sym("i64->val"), sym("wb")]
                                ]
                            ],
                            [sym("hp-set"), sym("nxt")],
                            [
                                sym("let"),
                                [[sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("cur")]]],
                                [sym("store"), sym("i64"), sym("pp"), 0, [sym("or"), [sym("shl"), sym("totb"), 8], 16]],
                                [sym("store"), sym("i64"), sym("pp"), 8, sym("tot")],
                                [sym("store"), sym("i8"), sym("pp"), [sym("+"), 16, sym("tot")], [sym("trunc"), sym("i8"), 0]]
                            ],
                            [
                                sym("let"),
                                [[sym("lb2"), sym("i64"), [sym("-"), sym("tot"), sym("la")]]],
                                [
                                    sym("if"),
                                    [sym("or"), [sym("u>"), sym("la"), 32], [sym("u>"), sym("lb2"), 32]],
                                    [
                                        sym("tailcall"),
                                        "rt_w1d_str_append2_copy_long",
                                        sym("cur"),
                                        sym("wa"),
                                        sym("wb"),
                                        sym("la"),
                                        sym("lb2")
                                    ]
                                ],
                                [
                                    sym("tailcall"),
                                    "rt_w1d_str_append2_fill",
                                    sym("cur"),
                                    sym("wa"),
                                    sym("wb"),
                                    sym("la"),
                                    sym("lb2")
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_str_append_copy_long",
            [[sym("cur"), sym("i64")], [sym("argc"), sym("i64")], [sym("argv"), sym("ptr")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("dst"), sym("i64"), [sym("+"), sym("cur"), 16]], [sym("j"), sym("i64"), 0]],
                [
                    sym("while"),
                    [sym("<"), sym("j"), sym("argc")],
                    [
                        sym("let*"),
                        [
                            [sym("ws"), sym("i64"), [sym("val->i64"), [sym("loadx"), sym("val"), sym("argv"), sym("j"), 8, 0]]],
                            [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], 6]]
                        ],
                        [
                            sym("if"),
                            [sym(">"), sym("slen"), 0],
                            [
                                sym("progn"),
                                [
                                    sym("memcpy"),
                                    [sym("i64->ptr"), sym("dst")],
                                    [sym("i64->ptr"), [sym("+"), sym("ws"), 14]],
                                    sym("slen")
                                ],
                                [sym("set!"), sym("dst"), [sym("+"), sym("dst"), sym("slen")]]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]
                ],
                [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 2]]]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_str_append_fill",
            [[sym("cur"), sym("i64")], [sym("argc"), sym("i64")], [sym("argv"), sym("ptr")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("dst"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("cur"), 16]]], [sym("j"), sym("i64"), 0]],
                [
                    sym("while"),
                    [sym("<"), sym("j"), sym("argc")],
                    [
                        sym("let*"),
                        [
                            [sym("ws"), sym("i64"), [sym("val->i64"), [sym("loadx"), sym("val"), sym("argv"), sym("j"), 8, 0]]],
                            [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], 6]]
                        ],
                        [
                            sym("if"),
                            [sym(">"), sym("slen"), 0],
                            [
                                sym("let"),
                                [[sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("ws"), 14]]]],
                                [
                                    sym("if"),
                                    [sym(">="), sym("slen"), 8],
                                    [
                                        sym("if"),
                                        [sym("<="), sym("slen"), 16],
                                        [
                                            sym("let"),
                                            [[sym("o8"), sym("i64"), [sym("-"), sym("slen"), 8]]],
                                            [sym("store"), sym("i64"), sym("dst"), 0, [sym("load"), sym("i64"), sym("sp"), 0]],
                                            [sym("store"), sym("i64"), sym("dst"), sym("o8"), [sym("load"), sym("i64"), sym("sp"), sym("o8")]]
                                        ],
                                        [
                                            sym("let"),
                                            [
                                                [sym("o8"), sym("i64"), [sym("-"), sym("slen"), 8]],
                                                [sym("o16"), sym("i64"), [sym("-"), sym("slen"), 16]]
                                            ],
                                            [sym("store"), sym("i64"), sym("dst"), 0, [sym("load"), sym("i64"), sym("sp"), 0]],
                                            [sym("store"), sym("i64"), sym("dst"), 8, [sym("load"), sym("i64"), sym("sp"), 8]],
                                            [sym("store"), sym("i64"), sym("dst"), sym("o16"), [sym("load"), sym("i64"), sym("sp"), sym("o16")]],
                                            [sym("store"), sym("i64"), sym("dst"), sym("o8"), [sym("load"), sym("i64"), sym("sp"), sym("o8")]]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym(">="), sym("slen"), 4],
                                        [
                                            sym("let"),
                                            [[sym("o4"), sym("i64"), [sym("-"), sym("slen"), 4]]],
                                            [sym("store"), sym("i32"), sym("dst"), 0, [sym("load"), sym("i32"), sym("sp"), 0]],
                                            [sym("store"), sym("i32"), sym("dst"), sym("o4"), [sym("load"), sym("i32"), sym("sp"), sym("o4")]]
                                        ],
                                        [
                                            sym("progn"),
                                            [sym("store"), sym("i8"), sym("dst"), 0, [sym("load"), sym("i8"), sym("sp"), 0]],
                                            [
                                                sym("if"),
                                                [sym(">"), sym("slen"), 1],
                                                [sym("store"), sym("i8"), sym("dst"), 1, [sym("load"), sym("i8"), sym("sp"), 1]]
                                            ],
                                            [
                                                sym("if"),
                                                [sym(">"), sym("slen"), 2],
                                                [sym("store"), sym("i8"), sym("dst"), 2, [sym("load"), sym("i8"), sym("sp"), 2]]
                                            ]
                                        ]
                                    ]
                                ],
                                [sym("set!"), sym("dst"), [sym("ptr+"), sym("dst"), sym("slen")]]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]
                ],
                [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 2]]]
            ]
        ]
    ]

# Part 8 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
# `rt_b_string_append` .. `rt_w1d_join_copy_long` (4 routines), verbatim in template order.
# local
def xa_air_rt_w1d_poly_part_08():
    return [
        [
            sym("routine"),
            "rt_b_string_append",
            [[sym("argc"), sym("i64")], [sym("argv"), sym("ptr")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("tailcall"), "rt_variadic_string_append", [None], sym("argc"), [sym("ptr->i64"), sym("argv")]]
            ],
            [sym("if"), [sym("<="), sym("argc"), 0], [sym("ret"), [sym("data"), "rt_d_empty"]]],
            [
                sym("if"),
                [sym("=="), sym("argc"), 1],
                [
                    sym("let*"),
                    [
                        [sym("s"), sym("val"), [sym("load"), sym("val"), sym("argv"), 0]],
                        [sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]]
                    ],
                    [sym("if"), [sym("!="), [sym("and"), sym("ws"), 7], 2], [sym("tailcall"), "rt_w1d_err_not_str_val"]],
                    [sym("ret"), sym("s")]
                ]
            ],
            [
                sym("let"),
                [[sym("tot"), sym("i64"), 0], [sym("big"), sym("i64"), 0], [sym("i"), sym("i64"), 0]],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("argc")],
                    [
                        sym("let"),
                        [[sym("ws"), sym("i64"), [sym("val->i64"), [sym("loadx"), sym("val"), sym("argv"), sym("i"), 8, 0]]]],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("ws"), 7], 2],
                            [
                                sym("if"),
                                [sym(">"), sym("argc"), 1030],
                                [sym("tailcall"), "rt_w1d_err_expects_val", [sym("data"), "rt_d_efs_sapp"], sym("ws")],
                                [sym("tailcall"), "rt_w1d_err_not_str_val"]
                            ]
                        ],
                        [
                            sym("let"),
                            [[sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], 6]]],
                            [sym("if"), [sym("u>"), sym("slen"), 67108864], [sym("tailcall"), "rt_err_str_big_val"]],
                            [sym("if"), [sym("u>"), sym("slen"), 32], [sym("set!"), sym("big"), 1]],
                            [sym("set!"), sym("tot"), [sym("+"), sym("tot"), sym("slen")]],
                            [sym("if"), [sym("u>"), sym("tot"), 67108864], [sym("tailcall"), "rt_err_str_big_val"]]
                        ]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ],
                [sym("if"), [sym("=="), sym("tot"), 0], [sym("ret"), [sym("data"), "rt_d_empty"]]],
                [
                    sym("let*"),
                    [
                        [sym("totb"), sym("i64"), [sym("and"), [sym("+"), sym("tot"), 24], -8]],
                        [sym("cur"), sym("i64"), [sym("hp-get")]],
                        [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), sym("totb")]]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("u<"), sym("nxt"), sym("cur")], [sym("u>"), sym("nxt"), [sym("hl-get")]]],
                        [sym("tailcall"), "rt_variadic_string_append", [None], sym("argc"), [sym("ptr->i64"), sym("argv")]]
                    ],
                    [sym("hp-set"), sym("nxt")],
                    [
                        sym("let"),
                        [[sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("cur")]]],
                        [sym("store"), sym("i64"), sym("pp"), 0, [sym("or"), [sym("shl"), sym("totb"), 8], 16]],
                        [sym("store"), sym("i64"), sym("pp"), 8, sym("tot")],
                        [sym("store"), sym("i8"), sym("pp"), [sym("+"), 16, sym("tot")], [sym("trunc"), sym("i8"), 0]]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("!="), sym("big"), 0], [sym("u>"), sym("tot"), 256]],
                        [sym("tailcall"), "rt_w1d_str_append_copy_long", sym("cur"), sym("argc"), sym("argv")]
                    ],
                    [sym("tailcall"), "rt_w1d_str_append_fill", sym("cur"), sym("argc"), sym("argv")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_string_join_slow",
            [[sym("lst"), sym("val")], [sym("sep"), sym("val")], [sym("tot"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [
                sym("let*"),
                [
                    [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", sym("tot")]],
                    [sym("dst"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 2], 16]],
                    [sym("c2"), sym("val"), sym("lst")],
                    [
                        sym("seplen"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("sep")]], 6]
                    ],
                    [sym("fst"), sym("i64"), 1]
                ],
                [
                    sym("while"),
                    [sym("=="), [sym("and"), [sym("val->i64"), sym("c2")], 7], 1],
                    [
                        sym("if"),
                        [sym("and"), [sym("=="), sym("fst"), 0], [sym(">"), sym("seplen"), 0]],
                        [
                            sym("progn"),
                            [
                                sym("memcpy"),
                                [sym("i64->ptr"), sym("dst")],
                                [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("sep")], 14]],
                                sym("seplen")
                            ],
                            [sym("set!"), sym("dst"), [sym("+"), sym("dst"), sym("seplen")]]
                        ]
                    ],
                    [sym("set!"), sym("fst"), 0],
                    [
                        sym("let*"),
                        [
                            [sym("cp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("c2")], 1]]],
                            [sym("el"), sym("val"), [sym("load"), sym("val"), sym("cp"), 8]],
                            [sym("tl"), sym("val"), [sym("load"), sym("val"), sym("cp"), 16]],
                            [sym("we"), sym("i64"), [sym("val->i64"), sym("el")]],
                            [sym("elen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("we")], 6]]
                        ],
                        [
                            sym("if"),
                            [sym(">"), sym("elen"), 0],
                            [
                                sym("progn"),
                                [
                                    sym("memcpy"),
                                    [sym("i64->ptr"), sym("dst")],
                                    [sym("i64->ptr"), [sym("+"), sym("we"), 14]],
                                    sym("elen")
                                ],
                                [sym("set!"), sym("dst"), [sym("+"), sym("dst"), sym("elen")]]
                            ]
                        ],
                        [sym("set!"), sym("c2"), sym("tl")]
                    ]
                ],
                [sym("ret"), sym("out")]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_string_join_sb",
            [[sym("lst"), sym("val")], [sym("sep"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("call-void"), "rt_w1d_sb_charge", 1],
            [
                sym("let"),
                [[sym("cur"), sym("val"), sym("lst")], [sym("cnt"), sym("i64"), 0], [sym("sum"), sym("i64"), 0]],
                [
                    sym("while"),
                    [sym("=="), [sym("and"), [sym("val->i64"), sym("cur")], 7], 1],
                    [sym("call-void"), "rt_w1d_sb_charge", 1],
                    [
                        sym("let*"),
                        [
                            [sym("cp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1]]],
                            [sym("el"), sym("val"), [sym("load"), sym("val"), sym("cp"), 8]],
                            [sym("we"), sym("i64"), [sym("val->i64"), sym("el")]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("we"), 7], 2],
                            [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
                        ],
                        [
                            sym("let"),
                            [[sym("elen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("we")], 6]]],
                            [sym("set!"), sym("sum"), [sym("+"), sym("sum"), sym("elen")]],
                            [sym("set!"), sym("cnt"), [sym("+"), sym("cnt"), 1]],
                            [sym("set!"), sym("cur"), [sym("load"), sym("val"), sym("cp"), 16]]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("val->i64"), sym("cur")], 7],
                    [sym("progn"), [sym("call-void"), "rt_err_pair"], [sym("ret"), [None]]]
                ],
                [sym("if"), [sym("=="), sym("cnt"), 0], [sym("ret"), [sym("data"), "rt_d_empty"]]],
                [
                    sym("if"),
                    [sym("=="), sym("cnt"), 1],
                    [
                        sym("ret"),
                        [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("lst")], 1]], 8]
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [
                            sym("seplen"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("sep")]], 6]
                        ],
                        [
                            sym("tot"),
                            sym("i64"),
                            [sym("+"), sym("sum"), [sym("*"), [sym("-"), sym("cnt"), 1], sym("seplen")]]
                        ]
                    ],
                    [sym("if"), [sym("=="), sym("tot"), 0], [sym("ret"), [sym("data"), "rt_d_empty"]]],
                    [
                        sym("call-void"),
                        "rt_w1d_sb_charge",
                        [sym("shr"), [sym("if"), [sym("u>"), sym("tot"), 67108864], 67108864, sym("tot")], 6]
                    ],
                    [sym("tailcall"), "rt_w1d_string_join_slow", sym("lst"), sym("sep"), sym("tot")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_join_copy_long",
            [
                [sym("cur"), sym("i64")],
                [sym("lst"), sym("val")],
                [sym("sep"), sym("val")],
                [sym("seplen"), sym("i64")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("dst"), sym("i64"), [sym("+"), sym("cur"), 16]],
                    [sym("c2"), sym("i64"), [sym("val->i64"), sym("lst")]],
                    [sym("fst"), sym("i64"), 1]
                ],
                [
                    sym("while"),
                    [sym("=="), [sym("and"), sym("c2"), 7], 1],
                    [
                        sym("if"),
                        [sym("and"), [sym("=="), sym("fst"), 0], [sym(">"), sym("seplen"), 0]],
                        [
                            sym("progn"),
                            [
                                sym("memcpy"),
                                [sym("i64->ptr"), sym("dst")],
                                [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("sep")], 14]],
                                sym("seplen")
                            ],
                            [sym("set!"), sym("dst"), [sym("+"), sym("dst"), sym("seplen")]]
                        ]
                    ],
                    [sym("set!"), sym("fst"), 0],
                    [
                        sym("let*"),
                        [
                            [
                                sym("we"),
                                sym("i64"),
                                [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("c2")], 7]]
                            ],
                            [sym("elen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("we")], 6]]
                        ],
                        [
                            sym("if"),
                            [sym(">"), sym("elen"), 0],
                            [
                                sym("progn"),
                                [
                                    sym("memcpy"),
                                    [sym("i64->ptr"), sym("dst")],
                                    [sym("i64->ptr"), [sym("+"), sym("we"), 14]],
                                    sym("elen")
                                ],
                                [sym("set!"), sym("dst"), [sym("+"), sym("dst"), sym("elen")]]
                            ]
                        ],
                        [
                            sym("set!"),
                            sym("c2"),
                            [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("c2")], 15]]
                        ]
                    ]
                ],
                [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 2]]]
            ]
        ]
    ]

# Part 9 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
# `rt_w1d_join_fill_nosep` .. `rt_w1d_join_nosep` (2 routines), verbatim in template order.
# local
def xa_air_rt_w1d_poly_part_09():
    return [
        [
            sym("routine"),
            "rt_w1d_join_fill_nosep",
            [[sym("cur"), sym("i64")], [sym("lw"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("dst"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("cur"), 16]]],
                    [sym("c2"), sym("i64"), sym("lw")]
                ],
                [
                    sym("while"),
                    [sym("!="), sym("c2"), 7],
                    [
                        sym("let*"),
                        [
                            [
                                sym("we"),
                                sym("i64"),
                                [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("c2")], 7]]
                            ],
                            [sym("elen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("we")], 6]]
                        ],
                        [
                            sym("if"),
                            [sym(">"), sym("elen"), 0],
                            [
                                sym("let"),
                                [[sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("we"), 14]]]],
                                [
                                    sym("if"),
                                    [sym(">="), sym("elen"), 8],
                                    [
                                        sym("if"),
                                        [sym("<="), sym("elen"), 16],
                                        [
                                            sym("let"),
                                            [[sym("o8"), sym("i64"), [sym("-"), sym("elen"), 8]]],
                                            [sym("store"), sym("i64"), sym("dst"), 0, [sym("load"), sym("i64"), sym("sp"), 0]],
                                            [sym("store"), sym("i64"), sym("dst"), sym("o8"), [sym("load"), sym("i64"), sym("sp"), sym("o8")]]
                                        ],
                                        [
                                            sym("let"),
                                            [
                                                [sym("o8"), sym("i64"), [sym("-"), sym("elen"), 8]],
                                                [sym("o16"), sym("i64"), [sym("-"), sym("elen"), 16]]
                                            ],
                                            [sym("store"), sym("i64"), sym("dst"), 0, [sym("load"), sym("i64"), sym("sp"), 0]],
                                            [sym("store"), sym("i64"), sym("dst"), 8, [sym("load"), sym("i64"), sym("sp"), 8]],
                                            [sym("store"), sym("i64"), sym("dst"), sym("o16"), [sym("load"), sym("i64"), sym("sp"), sym("o16")]],
                                            [sym("store"), sym("i64"), sym("dst"), sym("o8"), [sym("load"), sym("i64"), sym("sp"), sym("o8")]]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym(">="), sym("elen"), 4],
                                        [
                                            sym("let"),
                                            [[sym("o4"), sym("i64"), [sym("-"), sym("elen"), 4]]],
                                            [sym("store"), sym("i32"), sym("dst"), 0, [sym("load"), sym("i32"), sym("sp"), 0]],
                                            [sym("store"), sym("i32"), sym("dst"), sym("o4"), [sym("load"), sym("i32"), sym("sp"), sym("o4")]]
                                        ],
                                        [
                                            sym("progn"),
                                            [sym("store"), sym("i8"), sym("dst"), 0, [sym("load"), sym("i8"), sym("sp"), 0]],
                                            [
                                                sym("if"),
                                                [sym(">"), sym("elen"), 1],
                                                [sym("store"), sym("i8"), sym("dst"), 1, [sym("load"), sym("i8"), sym("sp"), 1]]
                                            ],
                                            [
                                                sym("if"),
                                                [sym(">"), sym("elen"), 2],
                                                [sym("store"), sym("i8"), sym("dst"), 2, [sym("load"), sym("i8"), sym("sp"), 2]]
                                            ]
                                        ]
                                    ]
                                ],
                                [sym("set!"), sym("dst"), [sym("ptr+"), sym("dst"), sym("elen")]]
                            ]
                        ]
                    ],
                    [
                        sym("set!"),
                        sym("c2"),
                        [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("c2")], 15]]
                    ]
                ],
                [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 2]]]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_join_nosep",
            [[sym("lst"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("lw"), sym("i64"), [sym("val->i64"), sym("lst")]]],
                [sym("if"), [sym("=="), sym("lw"), 7], [sym("ret"), [sym("data"), "rt_d_empty"]]],
                [sym("if"), [sym("!="), [sym("and"), sym("lw"), 7], 1], [sym("tailcall"), "rt_err_pair_val"]],
                [
                    sym("let"),
                    [
                        [
                            sym("tl0"),
                            sym("i64"),
                            [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("lw")], 15]]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("tl0"), 7],
                        [
                            sym("let"),
                            [[sym("el0"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("lw")], 7]]],
                            [
                                sym("if"),
                                [sym("!="), [sym("and"), [sym("val->i64"), sym("el0")], 7], 2],
                                [sym("tailcall"), "rt_w1d_err_not_str_val"]
                            ],
                            [sym("ret"), sym("el0")]
                        ]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("c"), sym("i64"), sym("lw")], [sym("tot"), sym("i64"), 0], [sym("big"), sym("i64"), 0]],
                    [
                        sym("while"),
                        [sym("=="), [sym("and"), sym("c"), 7], 1],
                        [
                            sym("let"),
                            [
                                [
                                    sym("we"),
                                    sym("i64"),
                                    [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("c")], 7]]
                                ]
                            ],
                            [sym("if"), [sym("!="), [sym("and"), sym("we"), 7], 2], [sym("tailcall"), "rt_w1d_err_not_str_val"]],
                            [
                                sym("let"),
                                [[sym("elen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("we")], 6]]],
                                [sym("if"), [sym("u>"), sym("elen"), 67108864], [sym("tailcall"), "rt_err_str_big_val"]],
                                [sym("if"), [sym("u>"), sym("elen"), 32], [sym("set!"), sym("big"), 1]],
                                [sym("set!"), sym("tot"), [sym("+"), sym("tot"), sym("elen")]],
                                [sym("if"), [sym("u>"), sym("tot"), 67108864], [sym("tailcall"), "rt_err_str_big_val"]]
                            ]
                        ],
                        [
                            sym("set!"),
                            sym("c"),
                            [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("c")], 15]]
                        ]
                    ],
                    [sym("if"), [sym("!="), sym("c"), 7], [sym("tailcall"), "rt_err_pair_val"]],
                    [sym("if"), [sym("=="), sym("tot"), 0], [sym("ret"), [sym("data"), "rt_d_empty"]]],
                    [
                        sym("let*"),
                        [
                            [sym("totb"), sym("i64"), [sym("and"), [sym("+"), sym("tot"), 24], -8]],
                            [sym("cur"), sym("i64"), [sym("hp-get")]],
                            [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), sym("totb")]]
                        ],
                        [
                            sym("if"),
                            [sym("or"), [sym("u<"), sym("nxt"), sym("cur")], [sym("u>"), sym("nxt"), [sym("hl-get")]]],
                            [
                                sym("tailcall"),
                                "rt_w1d_string_join_slow",
                                [sym("i64->val"), sym("lw")],
                                [sym("data"), "rt_d_empty"],
                                sym("tot")
                            ]
                        ],
                        [sym("hp-set"), sym("nxt")],
                        [
                            sym("let"),
                            [[sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("cur")]]],
                            [sym("store"), sym("i64"), sym("pp"), 0, [sym("or"), [sym("shl"), sym("totb"), 8], 16]],
                            [sym("store"), sym("i64"), sym("pp"), 8, sym("tot")],
                            [sym("store"), sym("i8"), sym("pp"), [sym("+"), 16, sym("tot")], [sym("trunc"), sym("i8"), 0]]
                        ],
                        [
                            sym("if"),
                            [sym("or"), [sym("!="), sym("big"), 0], [sym("u>"), sym("tot"), 1024]],
                            [
                                sym("tailcall"),
                                "rt_w1d_join_copy_long",
                                sym("cur"),
                                [sym("i64->val"), sym("lw")],
                                [sym("data"), "rt_d_empty"],
                                0
                            ]
                        ],
                        [sym("tailcall"), "rt_w1d_join_fill_nosep", sym("cur"), sym("lw")]
                    ]
                ]
            ]
        ]
    ]

# Part 10 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
# `rt_w1d_join_fill_sep1` .. `rt_w1d_join_sep1` (2 routines), verbatim in template order.
# local
def xa_air_rt_w1d_poly_part_10():
    return [
        [
            sym("routine"),
            "rt_w1d_join_fill_sep1",
            [[sym("cur"), sym("i64")], [sym("lw"), sym("i64")], [sym("sepb"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("dst"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("cur"), 16]]],
                    [
                        sym("w0"),
                        sym("i64"),
                        [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("lw")], 7]]
                    ],
                    [sym("e0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w0")], 6]],
                    [
                        sym("c2"),
                        sym("i64"),
                        [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("lw")], 15]]
                    ]
                ],
                [
                    sym("if"),
                    [sym(">"), sym("e0"), 0],
                    [
                        sym("let"),
                        [[sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("w0"), 14]]]],
                        [
                            sym("if"),
                            [sym(">="), sym("e0"), 8],
                            [
                                sym("if"),
                                [sym("<="), sym("e0"), 16],
                                [
                                    sym("let"),
                                    [[sym("o8"), sym("i64"), [sym("-"), sym("e0"), 8]]],
                                    [sym("store"), sym("i64"), sym("dst"), 0, [sym("load"), sym("i64"), sym("sp"), 0]],
                                    [sym("store"), sym("i64"), sym("dst"), sym("o8"), [sym("load"), sym("i64"), sym("sp"), sym("o8")]]
                                ],
                                [
                                    sym("let"),
                                    [
                                        [sym("o8"), sym("i64"), [sym("-"), sym("e0"), 8]],
                                        [sym("o16"), sym("i64"), [sym("-"), sym("e0"), 16]]
                                    ],
                                    [sym("store"), sym("i64"), sym("dst"), 0, [sym("load"), sym("i64"), sym("sp"), 0]],
                                    [sym("store"), sym("i64"), sym("dst"), 8, [sym("load"), sym("i64"), sym("sp"), 8]],
                                    [sym("store"), sym("i64"), sym("dst"), sym("o16"), [sym("load"), sym("i64"), sym("sp"), sym("o16")]],
                                    [sym("store"), sym("i64"), sym("dst"), sym("o8"), [sym("load"), sym("i64"), sym("sp"), sym("o8")]]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym(">="), sym("e0"), 4],
                                [
                                    sym("let"),
                                    [[sym("o4"), sym("i64"), [sym("-"), sym("e0"), 4]]],
                                    [sym("store"), sym("i32"), sym("dst"), 0, [sym("load"), sym("i32"), sym("sp"), 0]],
                                    [sym("store"), sym("i32"), sym("dst"), sym("o4"), [sym("load"), sym("i32"), sym("sp"), sym("o4")]]
                                ],
                                [
                                    sym("progn"),
                                    [sym("store"), sym("i8"), sym("dst"), 0, [sym("load"), sym("i8"), sym("sp"), 0]],
                                    [
                                        sym("if"),
                                        [sym(">"), sym("e0"), 1],
                                        [sym("store"), sym("i8"), sym("dst"), 1, [sym("load"), sym("i8"), sym("sp"), 1]]
                                    ],
                                    [
                                        sym("if"),
                                        [sym(">"), sym("e0"), 2],
                                        [sym("store"), sym("i8"), sym("dst"), 2, [sym("load"), sym("i8"), sym("sp"), 2]]
                                    ]
                                ]
                            ]
                        ],
                        [sym("set!"), sym("dst"), [sym("ptr+"), sym("dst"), sym("e0")]]
                    ]
                ],
                [
                    sym("while"),
                    [sym("!="), sym("c2"), 7],
                    [sym("store"), sym("i8"), sym("dst"), 0, [sym("trunc"), sym("i8"), sym("sepb")]],
                    [sym("set!"), sym("dst"), [sym("ptr+"), sym("dst"), 1]],
                    [
                        sym("let*"),
                        [
                            [
                                sym("we"),
                                sym("i64"),
                                [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("c2")], 7]]
                            ],
                            [sym("elen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("we")], 6]]
                        ],
                        [
                            sym("if"),
                            [sym(">"), sym("elen"), 0],
                            [
                                sym("let"),
                                [[sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("we"), 14]]]],
                                [
                                    sym("if"),
                                    [sym(">="), sym("elen"), 8],
                                    [
                                        sym("if"),
                                        [sym("<="), sym("elen"), 16],
                                        [
                                            sym("let"),
                                            [[sym("o8"), sym("i64"), [sym("-"), sym("elen"), 8]]],
                                            [sym("store"), sym("i64"), sym("dst"), 0, [sym("load"), sym("i64"), sym("sp"), 0]],
                                            [sym("store"), sym("i64"), sym("dst"), sym("o8"), [sym("load"), sym("i64"), sym("sp"), sym("o8")]]
                                        ],
                                        [
                                            sym("let"),
                                            [
                                                [sym("o8"), sym("i64"), [sym("-"), sym("elen"), 8]],
                                                [sym("o16"), sym("i64"), [sym("-"), sym("elen"), 16]]
                                            ],
                                            [sym("store"), sym("i64"), sym("dst"), 0, [sym("load"), sym("i64"), sym("sp"), 0]],
                                            [sym("store"), sym("i64"), sym("dst"), 8, [sym("load"), sym("i64"), sym("sp"), 8]],
                                            [sym("store"), sym("i64"), sym("dst"), sym("o16"), [sym("load"), sym("i64"), sym("sp"), sym("o16")]],
                                            [sym("store"), sym("i64"), sym("dst"), sym("o8"), [sym("load"), sym("i64"), sym("sp"), sym("o8")]]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym(">="), sym("elen"), 4],
                                        [
                                            sym("let"),
                                            [[sym("o4"), sym("i64"), [sym("-"), sym("elen"), 4]]],
                                            [sym("store"), sym("i32"), sym("dst"), 0, [sym("load"), sym("i32"), sym("sp"), 0]],
                                            [sym("store"), sym("i32"), sym("dst"), sym("o4"), [sym("load"), sym("i32"), sym("sp"), sym("o4")]]
                                        ],
                                        [
                                            sym("progn"),
                                            [sym("store"), sym("i8"), sym("dst"), 0, [sym("load"), sym("i8"), sym("sp"), 0]],
                                            [
                                                sym("if"),
                                                [sym(">"), sym("elen"), 1],
                                                [sym("store"), sym("i8"), sym("dst"), 1, [sym("load"), sym("i8"), sym("sp"), 1]]
                                            ],
                                            [
                                                sym("if"),
                                                [sym(">"), sym("elen"), 2],
                                                [sym("store"), sym("i8"), sym("dst"), 2, [sym("load"), sym("i8"), sym("sp"), 2]]
                                            ]
                                        ]
                                    ]
                                ],
                                [sym("set!"), sym("dst"), [sym("ptr+"), sym("dst"), sym("elen")]]
                            ]
                        ]
                    ],
                    [
                        sym("set!"),
                        sym("c2"),
                        [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("c2")], 15]]
                    ]
                ],
                [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 2]]]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_join_sep1",
            [[sym("lst"), sym("val")], [sym("sepb"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("lw"), sym("i64"), [sym("val->i64"), sym("lst")]]],
                [sym("if"), [sym("=="), sym("lw"), 7], [sym("ret"), [sym("data"), "rt_d_empty"]]],
                [sym("if"), [sym("!="), [sym("and"), sym("lw"), 7], 1], [sym("tailcall"), "rt_err_pair_val"]],
                [
                    sym("let"),
                    [
                        [
                            sym("tl0"),
                            sym("i64"),
                            [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("lw")], 15]]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("tl0"), 7],
                        [
                            sym("let"),
                            [[sym("el0"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("lw")], 7]]],
                            [
                                sym("if"),
                                [sym("!="), [sym("and"), [sym("val->i64"), sym("el0")], 7], 2],
                                [sym("tailcall"), "rt_w1d_err_not_str_val"]
                            ],
                            [sym("ret"), sym("el0")]
                        ]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("c"), sym("i64"), sym("lw")], [sym("tot"), sym("i64"), -1], [sym("big"), sym("i64"), 0]],
                    [
                        sym("while"),
                        [sym("=="), [sym("and"), sym("c"), 7], 1],
                        [
                            sym("let"),
                            [
                                [
                                    sym("we"),
                                    sym("i64"),
                                    [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("c")], 7]]
                                ]
                            ],
                            [sym("if"), [sym("!="), [sym("and"), sym("we"), 7], 2], [sym("tailcall"), "rt_w1d_err_not_str_val"]],
                            [
                                sym("let"),
                                [[sym("elen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("we")], 6]]],
                                [sym("if"), [sym("u>"), sym("elen"), 67108864], [sym("tailcall"), "rt_err_str_big_val"]],
                                [sym("if"), [sym("u>"), sym("elen"), 32], [sym("set!"), sym("big"), 1]],
                                [sym("set!"), sym("tot"), [sym("+"), [sym("+"), sym("tot"), sym("elen")], 1]],
                                [sym("if"), [sym("u>"), sym("tot"), 67108864], [sym("tailcall"), "rt_err_str_big_val"]]
                            ]
                        ],
                        [
                            sym("set!"),
                            sym("c"),
                            [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("c")], 15]]
                        ]
                    ],
                    [sym("if"), [sym("!="), sym("c"), 7], [sym("tailcall"), "rt_err_pair_val"]],
                    [
                        sym("let*"),
                        [
                            [sym("totb"), sym("i64"), [sym("and"), [sym("+"), sym("tot"), 24], -8]],
                            [sym("cur"), sym("i64"), [sym("hp-get")]],
                            [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), sym("totb")]]
                        ],
                        [
                            sym("if"),
                            [sym("or"), [sym("u<"), sym("nxt"), sym("cur")], [sym("u>"), sym("nxt"), [sym("hl-get")]]],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("sep1"),
                                        sym("val"),
                                        [
                                            sym("i64->val"),
                                            [
                                                sym("or"),
                                                [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_byte_strs"]], [sym("*"), sym("sepb"), 24]],
                                                2
                                            ]
                                        ]
                                    ]
                                ],
                                [sym("tailcall"), "rt_w1d_string_join_slow", [sym("i64->val"), sym("lw")], sym("sep1"), sym("tot")]
                            ]
                        ],
                        [sym("hp-set"), sym("nxt")],
                        [
                            sym("let"),
                            [[sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("cur")]]],
                            [sym("store"), sym("i64"), sym("pp"), 0, [sym("or"), [sym("shl"), sym("totb"), 8], 16]],
                            [sym("store"), sym("i64"), sym("pp"), 8, sym("tot")],
                            [sym("store"), sym("i8"), sym("pp"), [sym("+"), 16, sym("tot")], [sym("trunc"), sym("i8"), 0]]
                        ],
                        [
                            sym("if"),
                            [sym("or"), [sym("!="), sym("big"), 0], [sym("u>"), sym("tot"), 1024]],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("sep1"),
                                        sym("val"),
                                        [
                                            sym("i64->val"),
                                            [
                                                sym("or"),
                                                [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_byte_strs"]], [sym("*"), sym("sepb"), 24]],
                                                2
                                            ]
                                        ]
                                    ]
                                ],
                                [sym("tailcall"), "rt_w1d_join_copy_long", sym("cur"), [sym("i64->val"), sym("lw")], sym("sep1"), 1]
                            ]
                        ],
                        [sym("tailcall"), "rt_w1d_join_fill_sep1", sym("cur"), sym("lw"), sym("sepb")]
                    ]
                ]
            ]
        ]
    ]

# Part 11 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
# `rt_w1d_join_fill_sepN` .. `rt_b_string_join` (3 routines), verbatim in template order.
# local
def xa_air_rt_w1d_poly_part_11():
    return [
        [
            sym("routine"),
            "rt_w1d_join_fill_sepN",
            [
                [sym("cur"), sym("i64")],
                [sym("lw"), sym("i64")],
                [sym("wsep"), sym("i64")],
                [sym("seplen"), sym("i64")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("dst"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("cur"), 16]]],
                    [
                        sym("w0"),
                        sym("i64"),
                        [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("lw")], 7]]
                    ],
                    [sym("e0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w0")], 6]],
                    [
                        sym("c2"),
                        sym("i64"),
                        [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("lw")], 15]]
                    ]
                ],
                [
                    sym("if"),
                    [sym(">"), sym("e0"), 0],
                    [
                        sym("let"),
                        [[sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("w0"), 14]]]],
                        [
                            sym("if"),
                            [sym(">="), sym("e0"), 8],
                            [
                                sym("if"),
                                [sym("<="), sym("e0"), 16],
                                [
                                    sym("let"),
                                    [[sym("o8"), sym("i64"), [sym("-"), sym("e0"), 8]]],
                                    [sym("store"), sym("i64"), sym("dst"), 0, [sym("load"), sym("i64"), sym("sp"), 0]],
                                    [sym("store"), sym("i64"), sym("dst"), sym("o8"), [sym("load"), sym("i64"), sym("sp"), sym("o8")]]
                                ],
                                [
                                    sym("let"),
                                    [
                                        [sym("o8"), sym("i64"), [sym("-"), sym("e0"), 8]],
                                        [sym("o16"), sym("i64"), [sym("-"), sym("e0"), 16]]
                                    ],
                                    [sym("store"), sym("i64"), sym("dst"), 0, [sym("load"), sym("i64"), sym("sp"), 0]],
                                    [sym("store"), sym("i64"), sym("dst"), 8, [sym("load"), sym("i64"), sym("sp"), 8]],
                                    [sym("store"), sym("i64"), sym("dst"), sym("o16"), [sym("load"), sym("i64"), sym("sp"), sym("o16")]],
                                    [sym("store"), sym("i64"), sym("dst"), sym("o8"), [sym("load"), sym("i64"), sym("sp"), sym("o8")]]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym(">="), sym("e0"), 4],
                                [
                                    sym("let"),
                                    [[sym("o4"), sym("i64"), [sym("-"), sym("e0"), 4]]],
                                    [sym("store"), sym("i32"), sym("dst"), 0, [sym("load"), sym("i32"), sym("sp"), 0]],
                                    [sym("store"), sym("i32"), sym("dst"), sym("o4"), [sym("load"), sym("i32"), sym("sp"), sym("o4")]]
                                ],
                                [
                                    sym("progn"),
                                    [sym("store"), sym("i8"), sym("dst"), 0, [sym("load"), sym("i8"), sym("sp"), 0]],
                                    [
                                        sym("if"),
                                        [sym(">"), sym("e0"), 1],
                                        [sym("store"), sym("i8"), sym("dst"), 1, [sym("load"), sym("i8"), sym("sp"), 1]]
                                    ],
                                    [
                                        sym("if"),
                                        [sym(">"), sym("e0"), 2],
                                        [sym("store"), sym("i8"), sym("dst"), 2, [sym("load"), sym("i8"), sym("sp"), 2]]
                                    ]
                                ]
                            ]
                        ],
                        [sym("set!"), sym("dst"), [sym("ptr+"), sym("dst"), sym("e0")]]
                    ]
                ],
                [
                    sym("while"),
                    [sym("!="), sym("c2"), 7],
                    [
                        sym("let"),
                        [[sym("ssp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("wsep"), 14]]]],
                        [
                            sym("if"),
                            [sym(">="), sym("seplen"), 8],
                            [
                                sym("let"),
                                [[sym("so8"), sym("i64"), [sym("-"), sym("seplen"), 8]]],
                                [sym("store"), sym("i64"), sym("dst"), 0, [sym("load"), sym("i64"), sym("ssp"), 0]],
                                [
                                    sym("store"),
                                    sym("i64"),
                                    sym("dst"),
                                    sym("so8"),
                                    [sym("load"), sym("i64"), sym("ssp"), sym("so8")]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym(">="), sym("seplen"), 4],
                                [
                                    sym("let"),
                                    [[sym("so4"), sym("i64"), [sym("-"), sym("seplen"), 4]]],
                                    [sym("store"), sym("i32"), sym("dst"), 0, [sym("load"), sym("i32"), sym("ssp"), 0]],
                                    [
                                        sym("store"),
                                        sym("i32"),
                                        sym("dst"),
                                        sym("so4"),
                                        [sym("load"), sym("i32"), sym("ssp"), sym("so4")]
                                    ]
                                ],
                                [
                                    sym("progn"),
                                    [sym("store"), sym("i8"), sym("dst"), 0, [sym("load"), sym("i8"), sym("ssp"), 0]],
                                    [sym("store"), sym("i8"), sym("dst"), 1, [sym("load"), sym("i8"), sym("ssp"), 1]],
                                    [
                                        sym("if"),
                                        [sym(">"), sym("seplen"), 2],
                                        [sym("store"), sym("i8"), sym("dst"), 2, [sym("load"), sym("i8"), sym("ssp"), 2]]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("dst"), [sym("ptr+"), sym("dst"), sym("seplen")]],
                    [
                        sym("let*"),
                        [
                            [
                                sym("we"),
                                sym("i64"),
                                [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("c2")], 7]]
                            ],
                            [sym("elen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("we")], 6]]
                        ],
                        [
                            sym("if"),
                            [sym(">"), sym("elen"), 0],
                            [
                                sym("let"),
                                [[sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("we"), 14]]]],
                                [
                                    sym("if"),
                                    [sym(">="), sym("elen"), 8],
                                    [
                                        sym("if"),
                                        [sym("<="), sym("elen"), 16],
                                        [
                                            sym("let"),
                                            [[sym("o8"), sym("i64"), [sym("-"), sym("elen"), 8]]],
                                            [sym("store"), sym("i64"), sym("dst"), 0, [sym("load"), sym("i64"), sym("sp"), 0]],
                                            [sym("store"), sym("i64"), sym("dst"), sym("o8"), [sym("load"), sym("i64"), sym("sp"), sym("o8")]]
                                        ],
                                        [
                                            sym("let"),
                                            [
                                                [sym("o8"), sym("i64"), [sym("-"), sym("elen"), 8]],
                                                [sym("o16"), sym("i64"), [sym("-"), sym("elen"), 16]]
                                            ],
                                            [sym("store"), sym("i64"), sym("dst"), 0, [sym("load"), sym("i64"), sym("sp"), 0]],
                                            [sym("store"), sym("i64"), sym("dst"), 8, [sym("load"), sym("i64"), sym("sp"), 8]],
                                            [sym("store"), sym("i64"), sym("dst"), sym("o16"), [sym("load"), sym("i64"), sym("sp"), sym("o16")]],
                                            [sym("store"), sym("i64"), sym("dst"), sym("o8"), [sym("load"), sym("i64"), sym("sp"), sym("o8")]]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym(">="), sym("elen"), 4],
                                        [
                                            sym("let"),
                                            [[sym("o4"), sym("i64"), [sym("-"), sym("elen"), 4]]],
                                            [sym("store"), sym("i32"), sym("dst"), 0, [sym("load"), sym("i32"), sym("sp"), 0]],
                                            [sym("store"), sym("i32"), sym("dst"), sym("o4"), [sym("load"), sym("i32"), sym("sp"), sym("o4")]]
                                        ],
                                        [
                                            sym("progn"),
                                            [sym("store"), sym("i8"), sym("dst"), 0, [sym("load"), sym("i8"), sym("sp"), 0]],
                                            [
                                                sym("if"),
                                                [sym(">"), sym("elen"), 1],
                                                [sym("store"), sym("i8"), sym("dst"), 1, [sym("load"), sym("i8"), sym("sp"), 1]]
                                            ],
                                            [
                                                sym("if"),
                                                [sym(">"), sym("elen"), 2],
                                                [sym("store"), sym("i8"), sym("dst"), 2, [sym("load"), sym("i8"), sym("sp"), 2]]
                                            ]
                                        ]
                                    ]
                                ],
                                [sym("set!"), sym("dst"), [sym("ptr+"), sym("dst"), sym("elen")]]
                            ]
                        ]
                    ],
                    [
                        sym("set!"),
                        sym("c2"),
                        [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("c2")], 15]]
                    ]
                ],
                [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 2]]]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_join_sepN",
            [[sym("lst"), sym("val")], [sym("sep"), sym("val")], [sym("seplen"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("lw"), sym("i64"), [sym("val->i64"), sym("lst")]],
                    [sym("wsep"), sym("i64"), [sym("val->i64"), sym("sep")]]
                ],
                [sym("if"), [sym("=="), sym("lw"), 7], [sym("ret"), [sym("data"), "rt_d_empty"]]],
                [sym("if"), [sym("!="), [sym("and"), sym("lw"), 7], 1], [sym("tailcall"), "rt_err_pair_val"]],
                [
                    sym("let"),
                    [
                        [
                            sym("tl0"),
                            sym("i64"),
                            [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("lw")], 15]]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("tl0"), 7],
                        [
                            sym("let"),
                            [[sym("el0"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("lw")], 7]]],
                            [
                                sym("if"),
                                [sym("!="), [sym("and"), [sym("val->i64"), sym("el0")], 7], 2],
                                [sym("tailcall"), "rt_w1d_err_not_str_val"]
                            ],
                            [sym("ret"), sym("el0")]
                        ]
                    ]
                ],
                [sym("if"), [sym("u>"), sym("seplen"), 67108864], [sym("tailcall"), "rt_err_str_big_val"]],
                [
                    sym("let"),
                    [
                        [sym("c"), sym("i64"), sym("lw")],
                        [sym("tot"), sym("i64"), [sym("-"), 0, sym("seplen")]],
                        [sym("big"), sym("i64"), 0]
                    ],
                    [
                        sym("while"),
                        [sym("=="), [sym("and"), sym("c"), 7], 1],
                        [
                            sym("let"),
                            [
                                [
                                    sym("we"),
                                    sym("i64"),
                                    [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("c")], 7]]
                                ]
                            ],
                            [sym("if"), [sym("!="), [sym("and"), sym("we"), 7], 2], [sym("tailcall"), "rt_w1d_err_not_str_val"]],
                            [
                                sym("let"),
                                [[sym("elen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("we")], 6]]],
                                [sym("if"), [sym("u>"), sym("elen"), 67108864], [sym("tailcall"), "rt_err_str_big_val"]],
                                [sym("if"), [sym("u>"), sym("elen"), 32], [sym("set!"), sym("big"), 1]],
                                [sym("set!"), sym("tot"), [sym("+"), [sym("+"), sym("tot"), sym("elen")], sym("seplen")]],
                                [sym("if"), [sym(">"), sym("tot"), 67108864], [sym("tailcall"), "rt_err_str_big_val"]]
                            ]
                        ],
                        [
                            sym("set!"),
                            sym("c"),
                            [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("c")], 15]]
                        ]
                    ],
                    [sym("if"), [sym("!="), sym("c"), 7], [sym("tailcall"), "rt_err_pair_val"]],
                    [
                        sym("let*"),
                        [
                            [sym("totb"), sym("i64"), [sym("and"), [sym("+"), sym("tot"), 24], -8]],
                            [sym("cur"), sym("i64"), [sym("hp-get")]],
                            [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), sym("totb")]]
                        ],
                        [
                            sym("if"),
                            [sym("or"), [sym("u<"), sym("nxt"), sym("cur")], [sym("u>"), sym("nxt"), [sym("hl-get")]]],
                            [
                                sym("tailcall"),
                                "rt_w1d_string_join_slow",
                                [sym("i64->val"), sym("lw")],
                                [sym("i64->val"), sym("wsep")],
                                sym("tot")
                            ]
                        ],
                        [sym("hp-set"), sym("nxt")],
                        [
                            sym("let"),
                            [[sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("cur")]]],
                            [sym("store"), sym("i64"), sym("pp"), 0, [sym("or"), [sym("shl"), sym("totb"), 8], 16]],
                            [sym("store"), sym("i64"), sym("pp"), 8, sym("tot")],
                            [sym("store"), sym("i8"), sym("pp"), [sym("+"), 16, sym("tot")], [sym("trunc"), sym("i8"), 0]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("!="), sym("big"), 0],
                                [sym("u>"), sym("tot"), 1024],
                                [sym("u>"), sym("seplen"), 16]
                            ],
                            [
                                sym("tailcall"),
                                "rt_w1d_join_copy_long",
                                sym("cur"),
                                [sym("i64->val"), sym("lw")],
                                [sym("i64->val"), sym("wsep")],
                                sym("seplen")
                            ]
                        ],
                        [sym("tailcall"), "rt_w1d_join_fill_sepN", sym("cur"), sym("lw"), sym("wsep"), sym("seplen")]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_string_join",
            [[sym("lst"), sym("val")], [sym("sep"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("wsep"), sym("i64"), [sym("val->i64"), sym("sep")]]],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("wsep"), 7], 2],
                    [sym("tailcall"), "rt_w1d_err_not_str_val"]
                ],
                [
                    sym("if"),
                    [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                    [sym("tailcall"), "rt_w1d_string_join_sb", sym("lst"), sym("sep")]
                ],
                [
                    sym("let"),
                    [[sym("seplen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wsep")], 6]]],
                    [sym("if"), [sym("=="), sym("seplen"), 0], [sym("tailcall"), "rt_w1d_join_nosep", sym("lst")]],
                    [
                        sym("if"),
                        [sym("=="), sym("seplen"), 1],
                        [
                            sym("tailcall"),
                            "rt_w1d_join_sep1",
                            sym("lst"),
                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("wsep")], 14]]
                        ]
                    ],
                    [sym("tailcall"), "rt_w1d_join_sepN", sym("lst"), sym("sep"), sym("seplen")]
                ]
            ]
        ]
    ]

# Part 12 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
# `rt_w1d_vec_set_slow` .. `rt_w1d_nth_sb` (5 routines), verbatim in template order.
# local
def xa_air_rt_w1d_poly_part_12():
    return [
        [
            sym("routine"),
            "rt_w1d_vec_set_slow",
            [[sym("v"), sym("val")], [sym("i"), sym("i64")], [sym("val_v"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("let*"),
                [
                    [
                        sym("n"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("v")], 5]], 8]
                    ],
                    [sym("totb"), sym("i64"), [sym("+"), 16, [sym("shl"), sym("n"), 3]]],
                    [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
                    [sym("ov"), sym("i64"), [sym("-"), [sym("val->i64"), sym("v")], 5]]
                ],
                [sym("memcpy"), [sym("i64->ptr"), sym("p")], [sym("i64->ptr"), sym("ov")], sym("totb")],
                [sym("storex"), sym("val"), [sym("i64->ptr"), sym("p")], sym("i"), 8, 16, sym("val_v")],
                [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5]]]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_vec_set_long",
            [
                [sym("cur"), sym("i64")],
                [sym("ov"), sym("i64")],
                [sym("totb"), sym("i64")],
                [sym("i"), sym("i64")],
                [sym("val_v"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [sym("memcpy"), [sym("i64->ptr"), sym("cur")], [sym("i64->ptr"), sym("ov")], sym("totb")],
            [sym("storex"), sym("val"), [sym("i64->ptr"), sym("cur")], sym("i"), 8, 16, sym("val_v")],
            [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 5]]]
        ],
        [
            sym("routine"),
            "rt_b_vec_set",
            [[sym("v"), sym("val")], [sym("idx"), sym("val")], [sym("val_v"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("wv"), sym("i64"), [sym("val->i64"), sym("v")]],
                    [sym("wi"), sym("i64"), [sym("val->i64"), sym("idx")]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("wv"), 7], 5],
                    [sym("tailcall"), "rt_w1d_err_expects_val", [sym("data"), "rt_d_ef_vset"], sym("wv")]
                ],
                [
                    sym("let*"),
                    [
                        [sym("ov"), sym("i64"), [sym("-"), sym("wv"), 5]],
                        [
                            sym("sub"),
                            sym("i64"),
                            [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ov")], 0], 248]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("=="), sym("sub"), 120], [sym("=="), sym("sub"), 152]],
                        [sym("tailcall"), "rt_vec_set_raw", sym("v"), sym("idx"), sym("val_v"), sym("sub")]
                    ],
                    [
                        sym("if"),
                        [sym("!="), sym("sub"), 104],
                        [sym("tailcall"), "rt_w1d_err_expects_val", [sym("data"), "rt_d_ef_vset"], sym("wv")]
                    ],
                    [sym("if"), [sym("!="), [sym("and"), sym("wi"), 7], 0], [sym("tailcall"), "rt_prim_oob_val"]],
                    [
                        sym("let*"),
                        [
                            [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ov")], 8]],
                            [sym("i"), sym("i64"), [sym("sar"), sym("wi"), 3]]
                        ],
                        [sym("if"), [sym("<"), sym("i"), 0], [sym("set!"), sym("i"), [sym("+"), sym("i"), sym("n")]]],
                        [sym("if"), [sym("u>="), sym("i"), sym("n")], [sym("tailcall"), "rt_prim_oob_val"]],
                        [
                            sym("let"),
                            [[sym("totb"), sym("i64"), [sym("+"), 16, [sym("shl"), sym("n"), 3]]]],
                            [
                                sym("if"),
                                [sym("u>"), [sym("+"), [sym("hp-get")], sym("totb")], [sym("hl-get")]],
                                [sym("tailcall"), "rt_w1d_vec_set_slow", sym("v"), sym("i"), sym("val_v")]
                            ],
                            [
                                sym("let"),
                                [[sym("cur"), sym("i64"), [sym("hp-get")]]],
                                [sym("hp-set"), [sym("+"), sym("cur"), sym("totb")]],
                                [
                                    sym("if"),
                                    [sym("u>"), sym("totb"), 64],
                                    [
                                        sym("tailcall"),
                                        "rt_w1d_vec_set_long",
                                        sym("cur"),
                                        [sym("-"), [sym("val->i64"), sym("v")], 5],
                                        sym("totb"),
                                        sym("i"),
                                        sym("val_v")
                                    ]
                                ],
                                [
                                    sym("let"),
                                    [
                                        [sym("dp"), sym("ptr"), [sym("i64->ptr"), sym("cur")]],
                                        [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("v")], 5]]]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("u<="), sym("totb"), 32],
                                        [
                                            sym("progn"),
                                            [
                                                sym("vstore"),
                                                [sym("vec"), sym("i8"), 16],
                                                sym("dp"),
                                                0,
                                                [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), 0]
                                            ],
                                            [
                                                sym("vstore"),
                                                [sym("vec"), sym("i8"), 16],
                                                sym("dp"),
                                                [sym("-"), sym("totb"), 16],
                                                [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), [sym("-"), sym("totb"), 16]]
                                            ]
                                        ],
                                        [
                                            sym("progn"),
                                            [
                                                sym("vstore"),
                                                [sym("vec"), sym("i8"), 16],
                                                sym("dp"),
                                                0,
                                                [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), 0]
                                            ],
                                            [
                                                sym("vstore"),
                                                [sym("vec"), sym("i8"), 16],
                                                sym("dp"),
                                                16,
                                                [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), 16]
                                            ],
                                            [
                                                sym("vstore"),
                                                [sym("vec"), sym("i8"), 16],
                                                sym("dp"),
                                                [sym("-"), sym("totb"), 32],
                                                [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), [sym("-"), sym("totb"), 32]]
                                            ],
                                            [
                                                sym("vstore"),
                                                [sym("vec"), sym("i8"), 16],
                                                sym("dp"),
                                                [sym("-"), sym("totb"), 16],
                                                [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), [sym("-"), sym("totb"), 16]]
                                            ]
                                        ]
                                    ]
                                ],
                                [sym("storex"), sym("val"), [sym("i64->ptr"), sym("cur")], sym("i"), 8, 16, sym("val_v")],
                                [sym("ret"), [sym("i64->val"), [sym("+"), sym("cur"), 5]]]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_append",
            [[sym("argc"), sym("i64")], [sym("argv"), sym("ptr")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("<="), sym("argc"), 0], [sym("ret"), [None]]],
            [sym("if"), [sym("=="), sym("argc"), 1], [sym("ret"), [sym("load"), sym("val"), sym("argv"), 0]]],
            [
                sym("if"),
                [sym("and"), [sym("=="), sym("argc"), 2], [sym("!="), [sym("tc-load"), sym("sandbox")], 2]],
                [
                    sym("let*"),
                    [
                        [sym("a"), sym("val"), [sym("load"), sym("val"), sym("argv"), 0]],
                        [sym("b"), sym("val"), [sym("load"), sym("val"), sym("argv"), 8]],
                        [sym("c0"), sym("i64"), [sym("val->i64"), sym("a")]]
                    ],
                    [sym("if"), [sym("!="), [sym("and"), sym("c0"), 7], 1], [sym("ret"), sym("b")]],
                    [
                        sym("let"),
                        [[sym("n"), sym("i64"), 0]],
                        [
                            sym("while"),
                            [sym("and"), [sym("=="), [sym("and"), sym("c0"), 7], 1], [sym("<="), sym("n"), 33554432]],
                            [sym("set!"), sym("n"), [sym("+"), sym("n"), 1]],
                            [
                                sym("set!"),
                                sym("c0"),
                                [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("c0"), 1]], 16]]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("<="), sym("n"), 33554432],
                            [
                                sym("let*"),
                                [
                                    [sym("totb"), sym("i64"), [sym("*"), sym("n"), 24]],
                                    [sym("hp0"), sym("i64"), [sym("hp-get")]],
                                    [sym("hlim"), sym("i64"), [sym("hl-get")]],
                                    [sym("nxt"), sym("i64"), [sym("+"), sym("hp0"), sym("totb")]]
                                ],
                                [
                                    sym("if"),
                                    [sym("and"), [sym("u>="), sym("nxt"), sym("hp0")], [sym("u<="), sym("nxt"), sym("hlim")]],
                                    [
                                        sym("progn"),
                                        [sym("hp-set"), sym("nxt")],
                                        [
                                            sym("let"),
                                            [[sym("wp"), sym("i64"), sym("hp0")], [sym("c1"), sym("i64"), [sym("val->i64"), sym("a")]]],
                                            [
                                                sym("while"),
                                                [sym("u<"), sym("wp"), sym("nxt")],
                                                [
                                                    sym("let*"),
                                                    [
                                                        [sym("cp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("c1"), 1]]],
                                                        [sym("hd"), sym("val"), [sym("load"), sym("val"), sym("cp"), 8]],
                                                        [sym("tl"), sym("i64"), [sym("val->i64"), [sym("load"), sym("val"), sym("cp"), 16]]],
                                                        [sym("wpp"), sym("ptr"), [sym("i64->ptr"), sym("wp")]],
                                                        [sym("nwp"), sym("i64"), [sym("+"), sym("wp"), 24]]
                                                    ],
                                                    [sym("store"), sym("i64"), sym("wpp"), 0, 6152],
                                                    [sym("store"), sym("val"), sym("wpp"), 8, sym("hd")],
                                                    [sym("store"), sym("val"), sym("wpp"), 16, [sym("i64->val"), [sym("or"), sym("nwp"), 1]]],
                                                    [sym("set!"), sym("wp"), sym("nwp")],
                                                    [sym("set!"), sym("c1"), sym("tl")]
                                                ]
                                            ],
                                            [sym("store"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("wp"), 24]], 16, sym("b")],
                                            [sym("ret"), [sym("i64->val"), [sym("or"), sym("hp0"), 1]]]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            [sym("tailcall"), "rt_variadic_append", [None], sym("argc"), [sym("ptr->i64"), sym("argv")]]
        ],
        [
            sym("routine"),
            "rt_w1d_nth_sb",
            [[sym("i"), sym("i64")], [sym("lst"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("cur"), sym("i64"), [sym("val->i64"), sym("lst")]], [sym("rem"), sym("i64"), sym("i")]],
                [
                    sym("while"),
                    [sym("and"), [sym(">"), sym("rem"), 0], [sym("=="), [sym("and"), sym("cur"), 7], 1]],
                    [sym("if"), [sym("=="), [sym("and"), sym("rem"), 63], 0], [sym("call-void"), "rt_sb_charge", 1]],
                    [
                        sym("set!"),
                        sym("cur"),
                        [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("cur"), 1]], 16]]
                    ],
                    [sym("set!"), sym("rem"), [sym("-"), sym("rem"), 1]]
                ],
                [
                    sym("if"),
                    [sym("=="), [sym("and"), sym("cur"), 7], 1],
                    [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("cur"), 1]], 8]],
                    [sym("ret"), [None]]
                ]
            ]
        ]
    ]

# Part 13 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
# `rt_b_nth` .. `rt_b_length` (3 routines), verbatim in template order.
# local
def xa_air_rt_w1d_poly_part_13():
    return [
        [
            sym("routine"),
            "rt_b_nth",
            [[sym("idx"), sym("val")], [sym("lst"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("wi"), sym("i64"), [sym("val->i64"), sym("idx")]],
                    [sym("cur"), sym("i64"), [sym("val->i64"), sym("lst")]]
                ],
                [sym("if"), [sym("!="), [sym("and"), sym("wi"), 7], 0], [sym("tailcall"), "rt_w1d_err_not_num_val"]],
                [
                    sym("if"),
                    [sym("u>="), sym("wi"), 512],
                    [
                        sym("if"),
                        [sym("<"), sym("wi"), 0],
                        [sym("ret"), [None]],
                        [
                            sym("if"),
                            [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                            [sym("tailcall"), "rt_w1d_nth_sb", [sym("sar"), sym("wi"), 3], sym("lst")]
                        ]
                    ]
                ],
                [sym("if"), [sym("!="), [sym("and"), [sym("-"), sym("cur"), 1], 7], 0], [sym("ret"), [None]]],
                [
                    sym("if"),
                    [sym("=="), sym("wi"), 0],
                    [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cur")], 7]]
                ],
                [
                    sym("set!"),
                    sym("cur"),
                    [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cur")], 15]]
                ],
                [sym("if"), [sym("!="), [sym("and"), [sym("-"), sym("cur"), 1], 7], 0], [sym("ret"), [None]]],
                [
                    sym("if"),
                    [sym("=="), sym("wi"), 8],
                    [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cur")], 7]]
                ],
                [
                    sym("set!"),
                    sym("cur"),
                    [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cur")], 15]]
                ],
                [sym("if"), [sym("!="), [sym("and"), [sym("-"), sym("cur"), 1], 7], 0], [sym("ret"), [None]]],
                [
                    sym("if"),
                    [sym("=="), sym("wi"), 16],
                    [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cur")], 7]]
                ],
                [
                    sym("set!"),
                    sym("cur"),
                    [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cur")], 15]]
                ],
                [sym("if"), [sym("!="), [sym("and"), [sym("-"), sym("cur"), 1], 7], 0], [sym("ret"), [None]]],
                [
                    sym("if"),
                    [sym("=="), sym("wi"), 24],
                    [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cur")], 7]]
                ],
                [
                    sym("let"),
                    [[sym("i"), sym("i64"), [sym("-"), [sym("sar"), sym("wi"), 3], 3]]],
                    [
                        sym("while"),
                        [sym("and"), [sym(">="), sym("i"), 4], [sym("=="), [sym("and"), [sym("-"), sym("cur"), 1], 7], 0]],
                        [
                            sym("set!"),
                            sym("cur"),
                            [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cur")], 15]]
                        ],
                        [sym("if"), [sym("!="), [sym("and"), [sym("-"), sym("cur"), 1], 7], 0], [sym("ret"), [None]]],
                        [
                            sym("set!"),
                            sym("cur"),
                            [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cur")], 15]]
                        ],
                        [sym("if"), [sym("!="), [sym("and"), [sym("-"), sym("cur"), 1], 7], 0], [sym("ret"), [None]]],
                        [
                            sym("set!"),
                            sym("cur"),
                            [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cur")], 15]]
                        ],
                        [sym("if"), [sym("!="), [sym("and"), [sym("-"), sym("cur"), 1], 7], 0], [sym("ret"), [None]]],
                        [
                            sym("set!"),
                            sym("cur"),
                            [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cur")], 15]]
                        ],
                        [sym("set!"), sym("i"), [sym("-"), sym("i"), 4]]
                    ],
                    [
                        sym("while"),
                        [sym("and"), [sym(">"), sym("i"), 0], [sym("=="), [sym("and"), [sym("-"), sym("cur"), 1], 7], 0]],
                        [
                            sym("set!"),
                            sym("cur"),
                            [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cur")], 15]]
                        ],
                        [sym("set!"), sym("i"), [sym("-"), sym("i"), 1]]
                    ],
                    [
                        sym("if"),
                        [sym("=="), [sym("and"), [sym("-"), sym("cur"), 1], 7], 0],
                        [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cur")], 7]],
                        [sym("ret"), [None]]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_length_sb",
            [[sym("v"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("cur"), sym("i64"), [sym("val->i64"), sym("v")]], [sym("cnt"), sym("i64"), 0]],
                [
                    sym("while"),
                    [sym("=="), [sym("and"), sym("cur"), 7], 1],
                    [sym("set!"), sym("cnt"), [sym("+"), sym("cnt"), 1]],
                    [sym("if"), [sym("=="), [sym("and"), sym("cnt"), 63], 0], [sym("call-void"), "rt_sb_charge", 1]],
                    [
                        sym("set!"),
                        sym("cur"),
                        [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("cur"), 1]], 16]]
                    ]
                ],
                [sym("ret"), [sym("fix-word"), [sym("shl"), sym("cnt"), 3]]]
            ]
        ],
        [
            sym("routine"),
            "rt_b_length",
            [[sym("v"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("w"), sym("i64"), [sym("val->i64"), sym("v")]],
                    [sym("tg"), sym("i64"), [sym("and"), sym("w"), 7]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("tg"), 2],
                    [
                        sym("ret"),
                        [
                            sym("fix-word"),
                            [sym("shl"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 2]], 8], 3]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("tg"), 5],
                    [
                        sym("let*"),
                        [
                            [sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5]], 0]],
                            [sym("sub"), sym("i64"), [sym("and"), sym("hdr"), 248]]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("sub"), 104],
                            [
                                sym("ret"),
                                [
                                    sym("fix-word"),
                                    [sym("shl"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5]], 8], 3]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("or"), [sym("=="), sym("sub"), 120], [sym("=="), sym("sub"), 152]],
                            [sym("ret"), [sym("fix-word"), [sym("-"), [sym("shr"), sym("hdr"), 8], 8]]]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                    [sym("tailcall"), "rt_w1d_length_sb", sym("v")]
                ],
                [
                    sym("let"),
                    [[sym("cur"), sym("i64"), sym("w")], [sym("cnt"), sym("i64"), 0]],
                    [
                        sym("while"),
                        [sym("=="), [sym("and"), [sym("-"), sym("cur"), 1], 7], 0],
                        [
                            sym("set!"),
                            sym("cur"),
                            [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cur")], 15]]
                        ],
                        [sym("set!"), sym("cnt"), [sym("+"), sym("cnt"), 1]],
                        [sym("if"), [sym("!="), [sym("and"), [sym("-"), sym("cur"), 1], 7], 0], [sym("break")]],
                        [
                            sym("set!"),
                            sym("cur"),
                            [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cur")], 15]]
                        ],
                        [sym("set!"), sym("cnt"), [sym("+"), sym("cnt"), 1]],
                        [sym("if"), [sym("!="), [sym("and"), [sym("-"), sym("cur"), 1], 7], 0], [sym("break")]],
                        [
                            sym("set!"),
                            sym("cur"),
                            [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cur")], 15]]
                        ],
                        [sym("set!"), sym("cnt"), [sym("+"), sym("cnt"), 1]],
                        [sym("if"), [sym("!="), [sym("and"), [sym("-"), sym("cur"), 1], 7], 0], [sym("break")]],
                        [
                            sym("set!"),
                            sym("cur"),
                            [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cur")], 15]]
                        ],
                        [sym("set!"), sym("cnt"), [sym("+"), sym("cnt"), 1]]
                    ],
                    [sym("ret"), [sym("fix-word"), [sym("shl"), sym("cnt"), 3]]]
                ]
            ]
        ]
    ]

# Part 14 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
# `rt_b_reverse`, verbatim in template order.
# local
def xa_air_rt_w1d_poly_part_14():
    return [
        [
            sym("routine"),
            "rt_b_reverse",
            [[sym("lst"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("tailcall"), "rt_reverse_onto", sym("lst"), [None]]
            ],
            [
                sym("let"),
                [[sym("c1"), sym("i64"), [sym("val->i64"), sym("lst")]]],
                [sym("if"), [sym("!="), [sym("and"), [sym("-"), sym("c1"), 1], 7], 0], [sym("ret"), [None]]],
                [
                    sym("let"),
                    [
                        [
                            sym("t1"),
                            sym("i64"),
                            [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("c1")], 15]]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("!="), [sym("and"), [sym("-"), sym("t1"), 1], 7], 0],
                        [
                            sym("let*"),
                            [[sym("hp0"), sym("i64"), [sym("hp-get")]], [sym("nxt"), sym("i64"), [sym("+"), sym("hp0"), 24]]],
                            [
                                sym("if"),
                                [sym("u>"), sym("nxt"), [sym("hl-get")]],
                                [sym("tailcall"), "rt_reverse_onto", sym("lst"), [None]]
                            ],
                            [sym("hp-set"), sym("nxt")],
                            [
                                sym("let"),
                                [[sym("wpp"), sym("ptr"), [sym("i64->ptr"), sym("hp0")]]],
                                [sym("store"), sym("i64"), sym("wpp"), 0, 6152],
                                [
                                    sym("store"),
                                    sym("val"),
                                    sym("wpp"),
                                    8,
                                    [sym("load"), sym("val"), [sym("i64->ptr"), sym("c1")], 7]
                                ],
                                [sym("store"), sym("i64"), sym("wpp"), 16, 7],
                                [sym("ret"), [sym("i64->val"), [sym("+"), sym("hp0"), 1]]]
                            ]
                        ]
                    ],
                    [
                        sym("let"),
                        [
                            [
                                sym("t2"),
                                sym("i64"),
                                [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("t1")], 15]]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), [sym("-"), sym("t2"), 1], 7], 0],
                            [
                                sym("let*"),
                                [[sym("hp0"), sym("i64"), [sym("hp-get")]], [sym("nxt"), sym("i64"), [sym("+"), sym("hp0"), 48]]],
                                [
                                    sym("if"),
                                    [sym("u>"), sym("nxt"), [sym("hl-get")]],
                                    [sym("tailcall"), "rt_reverse_onto", sym("lst"), [None]]
                                ],
                                [sym("hp-set"), sym("nxt")],
                                [
                                    sym("let"),
                                    [[sym("wpp"), sym("ptr"), [sym("i64->ptr"), sym("hp0")]]],
                                    [sym("store"), sym("i64"), sym("wpp"), 0, 6152],
                                    [
                                        sym("store"),
                                        sym("val"),
                                        sym("wpp"),
                                        8,
                                        [sym("load"), sym("val"), [sym("i64->ptr"), sym("c1")], 7]
                                    ],
                                    [sym("store"), sym("i64"), sym("wpp"), 16, 7],
                                    [sym("store"), sym("i64"), sym("wpp"), 24, 6152],
                                    [
                                        sym("store"),
                                        sym("val"),
                                        sym("wpp"),
                                        32,
                                        [sym("load"), sym("val"), [sym("i64->ptr"), sym("t1")], 7]
                                    ],
                                    [sym("store"), sym("i64"), sym("wpp"), 40, [sym("+"), sym("hp0"), 1]],
                                    [sym("ret"), [sym("i64->val"), [sym("+"), sym("hp0"), 25]]]
                                ]
                            ]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("hp0"), sym("i64"), [sym("hp-get")]],
                                [sym("lim"), sym("i64"), [sym("hl-get")]],
                                [sym("wp"), sym("i64"), [sym("+"), sym("hp0"), 48]]
                            ],
                            [
                                sym("if"),
                                [sym("u>"), sym("wp"), sym("lim")],
                                [sym("tailcall"), "rt_reverse_onto", sym("lst"), [None]]
                            ],
                            [
                                sym("let"),
                                [[sym("wpp"), sym("ptr"), [sym("i64->ptr"), sym("hp0")]], [sym("hdr"), sym("i64"), 6152]],
                                [sym("store"), sym("i64"), sym("wpp"), 0, sym("hdr")],
                                [
                                    sym("store"),
                                    sym("val"),
                                    sym("wpp"),
                                    8,
                                    [sym("load"), sym("val"), [sym("i64->ptr"), sym("c1")], 7]
                                ],
                                [sym("store"), sym("i64"), sym("wpp"), 16, 7],
                                [sym("store"), sym("i64"), sym("wpp"), 24, sym("hdr")],
                                [
                                    sym("store"),
                                    sym("val"),
                                    sym("wpp"),
                                    32,
                                    [sym("load"), sym("val"), [sym("i64->ptr"), sym("t1")], 7]
                                ],
                                [sym("store"), sym("i64"), sym("wpp"), 40, [sym("+"), sym("hp0"), 1]],
                                [
                                    sym("let"),
                                    [[sym("c"), sym("i64"), sym("t2")]],
                                    [
                                        sym("while"),
                                        [sym("u<="), [sym("+"), sym("wp"), 96], sym("lim")],
                                        [
                                            sym("let*"),
                                            [
                                                [sym("w"), sym("ptr"), [sym("i64->ptr"), sym("wp")]],
                                                [
                                                    sym("cn1"),
                                                    sym("i64"),
                                                    [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("c")], 15]]
                                                ],
                                                [sym("v0"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("c")], 7]]
                                            ],
                                            [sym("store"), sym("i64"), sym("w"), 0, sym("hdr")],
                                            [sym("store"), sym("val"), sym("w"), 8, sym("v0")],
                                            [sym("store"), sym("i64"), sym("w"), 16, [sym("-"), sym("wp"), 23]],
                                            [
                                                sym("if"),
                                                [sym("!="), [sym("and"), [sym("-"), sym("cn1"), 1], 7], 0],
                                                [
                                                    sym("progn"),
                                                    [sym("hp-set"), [sym("+"), sym("wp"), 24]],
                                                    [sym("ret"), [sym("i64->val"), [sym("+"), sym("wp"), 1]]]
                                                ]
                                            ],
                                            [
                                                sym("let"),
                                                [
                                                    [
                                                        sym("cn2"),
                                                        sym("i64"),
                                                        [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cn1")], 15]]
                                                    ],
                                                    [sym("v1"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cn1")], 7]]
                                                ],
                                                [sym("store"), sym("i64"), sym("w"), 24, sym("hdr")],
                                                [sym("store"), sym("val"), sym("w"), 32, sym("v1")],
                                                [sym("store"), sym("i64"), sym("w"), 40, [sym("+"), sym("wp"), 1]],
                                                [
                                                    sym("if"),
                                                    [sym("!="), [sym("and"), [sym("-"), sym("cn2"), 1], 7], 0],
                                                    [
                                                        sym("progn"),
                                                        [sym("hp-set"), [sym("+"), sym("wp"), 48]],
                                                        [sym("ret"), [sym("i64->val"), [sym("+"), sym("wp"), 25]]]
                                                    ]
                                                ],
                                                [
                                                    sym("let"),
                                                    [
                                                        [
                                                            sym("cn3"),
                                                            sym("i64"),
                                                            [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cn2")], 15]]
                                                        ],
                                                        [sym("v2"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cn2")], 7]]
                                                    ],
                                                    [sym("store"), sym("i64"), sym("w"), 48, sym("hdr")],
                                                    [sym("store"), sym("val"), sym("w"), 56, sym("v2")],
                                                    [sym("store"), sym("i64"), sym("w"), 64, [sym("+"), sym("wp"), 25]],
                                                    [
                                                        sym("if"),
                                                        [sym("!="), [sym("and"), [sym("-"), sym("cn3"), 1], 7], 0],
                                                        [
                                                            sym("progn"),
                                                            [sym("hp-set"), [sym("+"), sym("wp"), 72]],
                                                            [sym("ret"), [sym("i64->val"), [sym("+"), sym("wp"), 49]]]
                                                        ]
                                                    ],
                                                    [
                                                        sym("let"),
                                                        [
                                                            [
                                                                sym("cn4"),
                                                                sym("i64"),
                                                                [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cn3")], 15]]
                                                            ],
                                                            [sym("v3"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cn3")], 7]]
                                                        ],
                                                        [sym("store"), sym("i64"), sym("w"), 72, sym("hdr")],
                                                        [sym("store"), sym("val"), sym("w"), 80, sym("v3")],
                                                        [sym("store"), sym("i64"), sym("w"), 88, [sym("+"), sym("wp"), 49]],
                                                        [sym("set!"), sym("wp"), [sym("+"), sym("wp"), 96]],
                                                        [sym("set!"), sym("c"), sym("cn4")],
                                                        [
                                                            sym("if"),
                                                            [sym("!="), [sym("and"), [sym("-"), sym("c"), 1], 7], 0],
                                                            [
                                                                sym("progn"),
                                                                [sym("hp-set"), sym("wp")],
                                                                [sym("ret"), [sym("i64->val"), [sym("-"), sym("wp"), 23]]]
                                                            ]
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("while"),
                                        [sym("=="), 1, 1],
                                        [
                                            sym("let"),
                                            [[sym("nxt1"), sym("i64"), [sym("+"), sym("wp"), 24]]],
                                            [
                                                sym("if"),
                                                [sym("u>"), sym("nxt1"), sym("lim")],
                                                [
                                                    sym("progn"),
                                                    [sym("hp-set"), sym("wp")],
                                                    [
                                                        sym("tailcall"),
                                                        "rt_reverse_onto",
                                                        [sym("i64->val"), sym("c")],
                                                        [sym("i64->val"), [sym("-"), sym("wp"), 23]]
                                                    ]
                                                ]
                                            ],
                                            [
                                                sym("let*"),
                                                [
                                                    [sym("w"), sym("ptr"), [sym("i64->ptr"), sym("wp")]],
                                                    [
                                                        sym("cn"),
                                                        sym("i64"),
                                                        [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("c")], 15]]
                                                    ],
                                                    [sym("v"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("c")], 7]]
                                                ],
                                                [sym("store"), sym("i64"), sym("w"), 0, sym("hdr")],
                                                [sym("store"), sym("val"), sym("w"), 8, sym("v")],
                                                [sym("store"), sym("i64"), sym("w"), 16, [sym("-"), sym("wp"), 23]],
                                                [sym("set!"), sym("wp"), sym("nxt1")],
                                                [sym("set!"), sym("c"), sym("cn")],
                                                [
                                                    sym("if"),
                                                    [sym("!="), [sym("and"), [sym("-"), sym("c"), 1], 7], 0],
                                                    [
                                                        sym("progn"),
                                                        [sym("hp-set"), sym("wp")],
                                                        [sym("ret"), [sym("i64->val"), [sym("-"), sym("wp"), 23]]]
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
    ]

# Part 15 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
# `rt_w1d_big_to_str` .. `rt_w1d_quote_bytes` (2 routines), verbatim in template order.
# local
def xa_air_rt_w1d_poly_part_15():
    return [
        [
            sym("routine"),
            "rt_w1d_big_to_str",
            [[sym("x"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [
                    [
                        sym("nl"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("x")], 6]], 16]
                    ]
                ],
                [sym("if"), [sym("<="), sym("nl"), 0], [sym("ret"), [sym("data"), "rt_d_empty"]]],
                [
                    sym("let*"),
                    [
                        [sym("max_dig"), sym("i64"), [sym("+"), [sym("*"), sym("nl"), 10], 2]],
                        [
                            sym("wstr"),
                            sym("val"),
                            [
                                sym("if"),
                                [sym(">"), sym("nl"), 256],
                                [sym("call"), "rt_str_alloc", [sym("shl"), sym("nl"), 2]],
                                [None]
                            ]
                        ],
                        [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", sym("max_dig")]],
                        [
                            sym("sbuf"),
                            sym("i64"),
                            [sym("if"), [sym("<="), sym("nl"), 256], [sym("ptr->i64"), [sym("alloca"), 1024]], 0]
                        ],
                        [
                            sym("wbuf_i"),
                            sym("i64"),
                            [
                                sym("if"),
                                [sym("<="), sym("nl"), 256],
                                sym("sbuf"),
                                [sym("+"), [sym("-"), [sym("val->i64"), sym("wstr")], 2], 16]
                            ]
                        ],
                        [sym("src_i"), sym("i64"), [sym("-"), [sym("val->i64"), sym("x")], 6]],
                        [sym("sign2"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("src_i")], 8]],
                        [sym("wp"), sym("i64"), sym("max_dig")],
                        [sym("rem_nl"), sym("i64"), sym("nl")],
                        [sym("i"), sym("i64"), 0]
                    ],
                    [
                        sym("while"),
                        [sym("<"), sym("i"), sym("rem_nl")],
                        [
                            sym("storex"),
                            sym("i32"),
                            [sym("i64->ptr"), sym("wbuf_i")],
                            sym("i"),
                            4,
                            0,
                            [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("src_i")], sym("i"), 4, 24]
                        ],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                    ],
                    [
                        sym("while"),
                        [sym(">"), sym("rem_nl"), 0],
                        [
                            sym("if"),
                            [sym(">"), sym("rem_nl"), 64],
                            [
                                sym("if"),
                                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                                [sym("call-void"), "rt_w1d_sb_charge", [sym("shr"), sym("rem_nl"), 5]]
                            ]
                        ],
                        [
                            sym("let"),
                            [[sym("rem"), sym("i64"), 0], [sym("k"), sym("i64"), [sym("-"), sym("rem_nl"), 1]]],
                            [
                                sym("while"),
                                [sym(">="), sym("k"), 0],
                                [
                                    sym("let*"),
                                    [
                                        [
                                            sym("cur"),
                                            sym("i64"),
                                            [
                                                sym("or"),
                                                [sym("shl"), sym("rem"), 32],
                                                [
                                                    sym("zext"),
                                                    sym("i64"),
                                                    [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("wbuf_i")], sym("k"), 4, 0]
                                                ]
                                            ]
                                        ],
                                        [sym("q"), sym("i64"), [sym("udiv"), sym("cur"), 10]]
                                    ],
                                    [sym("set!"), sym("rem"), [sym("urem"), sym("cur"), 10]],
                                    [
                                        sym("storex"),
                                        sym("i32"),
                                        [sym("i64->ptr"), sym("wbuf_i")],
                                        sym("k"),
                                        4,
                                        0,
                                        [sym("trunc"), sym("i32"), sym("q")]
                                    ]
                                ],
                                [sym("set!"), sym("k"), [sym("-"), sym("k"), 1]]
                            ],
                            [
                                sym("while"),
                                [
                                    sym("and"),
                                    [sym(">"), sym("rem_nl"), 0],
                                    [
                                        sym("=="),
                                        [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("wbuf_i")], [sym("-"), sym("rem_nl"), 1], 4, 0],
                                        0
                                    ]
                                ],
                                [sym("set!"), sym("rem_nl"), [sym("-"), sym("rem_nl"), 1]]
                            ],
                            [sym("set!"), sym("wp"), [sym("-"), sym("wp"), 1]],
                            [
                                sym("store"),
                                sym("i8"),
                                [sym("i64->ptr"), [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 2], 16]],
                                sym("wp"),
                                [sym("trunc"), sym("i8"), [sym("+"), sym("rem"), 48]]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("<"), sym("sign2"), 0],
                        [
                            sym("progn"),
                            [sym("set!"), sym("wp"), [sym("-"), sym("wp"), 1]],
                            [
                                sym("store"),
                                sym("i8"),
                                [sym("i64->ptr"), [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 2], 16]],
                                sym("wp"),
                                [sym("trunc"), sym("i8"), 45]
                            ]
                        ]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("dlen"), sym("i64"), [sym("-"), sym("max_dig"), sym("wp")]],
                            [sym("res"), sym("val"), [sym("call"), "rt_str_alloc", sym("dlen")]],
                            [sym("ro"), sym("i64"), [sym("-"), [sym("val->i64"), sym("res")], 2]],
                            [sym("oo"), sym("i64"), [sym("-"), [sym("val->i64"), sym("out")], 2]]
                        ],
                        [
                            sym("memcpy"),
                            [sym("i64->ptr"), [sym("+"), sym("ro"), 16]],
                            [sym("i64->ptr"), [sym("+"), [sym("+"), sym("oo"), 16], sym("wp")]],
                            sym("dlen")
                        ],
                        [sym("ret"), sym("res")]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_quote_bytes",
            [[sym("s_or_sl"), sym("val")], [sym("is_slice"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [
                sym("let*"),
                [
                    [
                        sym("slen"),
                        sym("i64"),
                        [
                            sym("if"),
                            [sym("=="), sym("is_slice"), 0],
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("s_or_sl")], 2]], 8],
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("s_or_sl")], 5]], 24]
                        ]
                    ],
                    [sym("extra"), sym("i64"), 2],
                    [sym("src0"), sym("i64"), 0]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("is_slice"), 0],
                    [sym("set!"), sym("src0"), [sym("+"), [sym("-"), [sym("val->i64"), sym("s_or_sl")], 2], 16]],
                    [
                        sym("let*"),
                        [
                            [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("s_or_sl")], 5]]],
                            [sym("bs"), sym("val"), [sym("load"), sym("val"), sym("sp"), 8]]
                        ],
                        [
                            sym("set!"),
                            sym("src0"),
                            [
                                sym("+"),
                                [sym("-"), [sym("val->i64"), sym("bs")], 2],
                                [sym("+"), 16, [sym("load"), sym("i64"), sym("sp"), 16]]
                            ]
                        ]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("p0"), sym("ptr"), [sym("i64->ptr"), sym("src0")]], [sym("i"), sym("i64"), 0]],
                    [
                        sym("while"),
                        [sym("<"), sym("i"), sym("slen")],
                        [
                            sym("let"),
                            [[sym("c"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p0"), sym("i")]]]],
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [sym("=="), sym("c"), 34],
                                    [sym("=="), sym("c"), 92],
                                    [sym("=="), sym("c"), 10],
                                    [sym("=="), sym("c"), 9],
                                    [sym("=="), sym("c"), 13]
                                ],
                                [sym("set!"), sym("extra"), [sym("+"), sym("extra"), 1]]
                            ],
                            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                        ]
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", [sym("+"), sym("slen"), sym("extra")]]],
                        [sym("oo"), sym("i64"), [sym("-"), [sym("val->i64"), sym("out")], 2]],
                        [sym("src1"), sym("i64"), 0]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("is_slice"), 0],
                        [sym("set!"), sym("src1"), [sym("+"), [sym("-"), [sym("val->i64"), sym("s_or_sl")], 2], 16]],
                        [
                            sym("let*"),
                            [
                                [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("s_or_sl")], 5]]],
                                [sym("bs"), sym("val"), [sym("load"), sym("val"), sym("sp"), 8]]
                            ],
                            [
                                sym("set!"),
                                sym("src1"),
                                [
                                    sym("+"),
                                    [sym("-"), [sym("val->i64"), sym("bs")], 2],
                                    [sym("+"), 16, [sym("load"), sym("i64"), sym("sp"), 16]]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("let"),
                        [
                            [sym("p1"), sym("ptr"), [sym("i64->ptr"), sym("src1")]],
                            [sym("op"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("oo"), 16]]],
                            [sym("wp"), sym("i64"), 1],
                            [sym("j"), sym("i64"), 0]
                        ],
                        [sym("store"), sym("i8"), sym("op"), 0, [sym("trunc"), sym("i8"), 34]],
                        [
                            sym("while"),
                            [sym("<"), sym("j"), sym("slen")],
                            [
                                sym("let"),
                                [[sym("c"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p1"), sym("j")]]]],
                                [
                                    sym("if"),
                                    [sym("or"), [sym("=="), sym("c"), 34], [sym("=="), sym("c"), 92]],
                                    [
                                        sym("progn"),
                                        [sym("store"), sym("i8"), sym("op"), sym("wp"), [sym("trunc"), sym("i8"), 92]],
                                        [sym("store"), sym("i8"), sym("op"), [sym("+"), sym("wp"), 1], [sym("trunc"), sym("i8"), sym("c")]],
                                        [sym("set!"), sym("wp"), [sym("+"), sym("wp"), 2]]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("c"), 10],
                                        [
                                            sym("progn"),
                                            [sym("store"), sym("i8"), sym("op"), sym("wp"), [sym("trunc"), sym("i8"), 92]],
                                            [sym("store"), sym("i8"), sym("op"), [sym("+"), sym("wp"), 1], [sym("trunc"), sym("i8"), 110]],
                                            [sym("set!"), sym("wp"), [sym("+"), sym("wp"), 2]]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("=="), sym("c"), 9],
                                            [
                                                sym("progn"),
                                                [sym("store"), sym("i8"), sym("op"), sym("wp"), [sym("trunc"), sym("i8"), 92]],
                                                [sym("store"), sym("i8"), sym("op"), [sym("+"), sym("wp"), 1], [sym("trunc"), sym("i8"), 116]],
                                                [sym("set!"), sym("wp"), [sym("+"), sym("wp"), 2]]
                                            ],
                                            [
                                                sym("if"),
                                                [sym("=="), sym("c"), 13],
                                                [
                                                    sym("progn"),
                                                    [sym("store"), sym("i8"), sym("op"), sym("wp"), [sym("trunc"), sym("i8"), 92]],
                                                    [sym("store"), sym("i8"), sym("op"), [sym("+"), sym("wp"), 1], [sym("trunc"), sym("i8"), 114]],
                                                    [sym("set!"), sym("wp"), [sym("+"), sym("wp"), 2]]
                                                ],
                                                [
                                                    sym("progn"),
                                                    [sym("store"), sym("i8"), sym("op"), sym("wp"), [sym("trunc"), sym("i8"), sym("c")]],
                                                    [sym("set!"), sym("wp"), [sym("+"), sym("wp"), 1]]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]
                        ],
                        [sym("store"), sym("i8"), sym("op"), sym("wp"), [sym("trunc"), sym("i8"), 34]],
                        [sym("ret"), sym("out")]
                    ]
                ]
            ]
        ]
    ]

# Part 16 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
# `rt_w1d_fmt_sym` .. `rt_w1d_join_rev_chunks` (3 routines), verbatim in template order.
# local
def xa_air_rt_w1d_poly_part_16():
    return [
        [
            sym("routine"),
            "rt_w1d_fmt_sym",
            [[sym("sym"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("let*"),
                [
                    [sym("sn"), sym("val"), [sym("call"), "rt_b_symbol_to_string", sym("sym")]],
                    [sym("os"), sym("i64"), [sym("-"), [sym("val->i64"), sym("sn")], 2]],
                    [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("os")], 8]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("slen"), 0],
                    [
                        sym("ret"),
                        [sym("call"), "rt_str_append2", [sym("data"), "rt_d_fmt_bar"], [sym("data"), "rt_d_fmt_bar"]]
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [sym("sp_i"), sym("i64"), [sym("+"), sym("os"), 16]],
                        [sym("lut_i"), sym("i64"), [sym("val->i64"), [sym("data"), "rt_d_lut_delim"]]],
                        [sym("needs_bar"), sym("i64"), 0],
                        [sym("esc_extra"), sym("i64"), 0],
                        [
                            sym("c0"),
                            sym("i64"),
                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("sp_i")], 0]]
                        ],
                        [sym("i"), sym("i64"), 0]
                    ],
                    [sym("if"), [sym("=="), sym("c0"), 35], [sym("set!"), sym("needs_bar"), 1]],
                    [
                        sym("if"),
                        [sym("and"), [sym("=="), sym("slen"), 1], [sym("=="), sym("c0"), 46]],
                        [sym("set!"), sym("needs_bar"), 1]
                    ],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("=="), sym("slen"), 3],
                            [sym("=="), sym("c0"), 110],
                            [
                                sym("=="),
                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("sp_i")], 1]],
                                105
                            ],
                            [
                                sym("=="),
                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("sp_i")], 2]],
                                108
                            ]
                        ],
                        [sym("set!"), sym("needs_bar"), 1]
                    ],
                    [
                        sym("while"),
                        [sym("<"), sym("i"), sym("slen")],
                        [
                            sym("let"),
                            [
                                [
                                    sym("c"),
                                    sym("i64"),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("sp_i")], sym("i")]]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("or"), [sym("=="), sym("c"), 124], [sym("=="), sym("c"), 92]],
                                [
                                    sym("progn"),
                                    [sym("set!"), sym("needs_bar"), 1],
                                    [sym("set!"), sym("esc_extra"), [sym("+"), sym("esc_extra"), 1]]
                                ],
                                [
                                    sym("if"),
                                    [
                                        sym("or"),
                                        [
                                            sym("!="),
                                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("lut_i")], sym("c")]],
                                            0
                                        ],
                                        [sym("and"), [sym(">="), sym("c"), 65], [sym("<="), sym("c"), 90]]
                                    ],
                                    [sym("set!"), sym("needs_bar"), 1]
                                ]
                            ]
                        ],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("needs_bar"), 0],
                        [
                            sym("let"),
                            [
                                [
                                    sym("k0"),
                                    sym("i64"),
                                    [sym("if"), [sym("and"), [sym("=="), sym("c0"), 45], [sym(">"), sym("slen"), 1]], 1, 0]
                                ]
                            ],
                            [
                                sym("while"),
                                [sym("<"), sym("k0"), sym("slen")],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("dk"),
                                            sym("i64"),
                                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("sp_i")], sym("k0")]]
                                        ]
                                    ],
                                    [sym("if"), [sym("or"), [sym("<"), sym("dk"), 48], [sym(">"), sym("dk"), 57]], [sym("break")]]
                                ],
                                [sym("set!"), sym("k0"), [sym("+"), sym("k0"), 1]]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("k0"), sym("slen")],
                                [sym("set!"), sym("needs_bar"), 1],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("p1"),
                                            sym("i64"),
                                            [sym("if"), [sym("or"), [sym("=="), sym("c0"), 45], [sym("=="), sym("c0"), 43]], 1, 0]
                                        ],
                                        [sym("e1"), sym("i64"), 0]
                                    ],
                                    [sym("set!"), sym("e1"), sym("p1")],
                                    [
                                        sym("while"),
                                        [sym("<"), sym("e1"), sym("slen")],
                                        [
                                            sym("let"),
                                            [
                                                [
                                                    sym("d1"),
                                                    sym("i64"),
                                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("sp_i")], sym("e1")]]
                                                ]
                                            ],
                                            [sym("if"), [sym("or"), [sym("<"), sym("d1"), 48], [sym(">"), sym("d1"), 57]], [sym("break")]]
                                        ],
                                        [sym("set!"), sym("e1"), [sym("+"), sym("e1"), 1]]
                                    ],
                                    [
                                        sym("if"),
                                        [sym(">"), sym("e1"), sym("p1")],
                                        [
                                            sym("let"),
                                            [
                                                [sym("e2"), sym("i64"), sym("e1")],
                                                [sym("has_dot"), sym("i64"), 0],
                                                [sym("bad_dot"), sym("i64"), 0]
                                            ],
                                            [
                                                sym("if"),
                                                [
                                                    sym("and"),
                                                    [sym("<"), sym("e1"), sym("slen")],
                                                    [
                                                        sym("=="),
                                                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("sp_i")], sym("e1")]],
                                                        46
                                                    ]
                                                ],
                                                [
                                                    sym("progn"),
                                                    [sym("set!"), sym("e2"), [sym("+"), sym("e1"), 1]],
                                                    [
                                                        sym("while"),
                                                        [sym("<"), sym("e2"), sym("slen")],
                                                        [
                                                            sym("let"),
                                                            [
                                                                [
                                                                    sym("d2"),
                                                                    sym("i64"),
                                                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("sp_i")], sym("e2")]]
                                                                ]
                                                            ],
                                                            [sym("if"), [sym("or"), [sym("<"), sym("d2"), 48], [sym(">"), sym("d2"), 57]], [sym("break")]]
                                                        ],
                                                        [sym("set!"), sym("e2"), [sym("+"), sym("e2"), 1]]
                                                    ],
                                                    [
                                                        sym("if"),
                                                        [sym("=="), sym("e2"), [sym("+"), sym("e1"), 1]],
                                                        [sym("set!"), sym("bad_dot"), 1],
                                                        [sym("set!"), sym("has_dot"), 1]
                                                    ]
                                                ]
                                            ],
                                            [
                                                sym("if"),
                                                [sym("=="), sym("bad_dot"), 0],
                                                [
                                                    sym("let"),
                                                    [[sym("e3"), sym("i64"), sym("e2")], [sym("has_exp"), sym("i64"), 0]],
                                                    [
                                                        sym("if"),
                                                        [sym("<"), sym("e2"), sym("slen")],
                                                        [
                                                            sym("let"),
                                                            [
                                                                [
                                                                    sym("ce"),
                                                                    sym("i64"),
                                                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("sp_i")], sym("e2")]]
                                                                ]
                                                            ],
                                                            [
                                                                sym("if"),
                                                                [sym("or"), [sym("=="), sym("ce"), 101], [sym("=="), sym("ce"), 69]],
                                                                [
                                                                    sym("let"),
                                                                    [[sym("j"), sym("i64"), [sym("+"), sym("e2"), 1]]],
                                                                    [
                                                                        sym("if"),
                                                                        [sym("<"), sym("j"), sym("slen")],
                                                                        [
                                                                            sym("let"),
                                                                            [
                                                                                [
                                                                                    sym("cs"),
                                                                                    sym("i64"),
                                                                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("sp_i")], sym("j")]]
                                                                                ]
                                                                            ],
                                                                            [
                                                                                sym("if"),
                                                                                [sym("or"), [sym("=="), sym("cs"), 45], [sym("=="), sym("cs"), 43]],
                                                                                [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]
                                                                            ]
                                                                        ]
                                                                    ],
                                                                    [sym("set!"), sym("e3"), sym("j")],
                                                                    [
                                                                        sym("while"),
                                                                        [sym("<"), sym("e3"), sym("slen")],
                                                                        [
                                                                            sym("let"),
                                                                            [
                                                                                [
                                                                                    sym("d3"),
                                                                                    sym("i64"),
                                                                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("sp_i")], sym("e3")]]
                                                                                ]
                                                                            ],
                                                                            [sym("if"), [sym("or"), [sym("<"), sym("d3"), 48], [sym(">"), sym("d3"), 57]], [sym("break")]]
                                                                        ],
                                                                        [sym("set!"), sym("e3"), [sym("+"), sym("e3"), 1]]
                                                                    ],
                                                                    [
                                                                        sym("if"),
                                                                        [sym(">"), sym("e3"), sym("j")],
                                                                        [sym("set!"), sym("has_exp"), 1],
                                                                        [sym("set!"), sym("e3"), -1]
                                                                    ]
                                                                ]
                                                            ]
                                                        ]
                                                    ],
                                                    [
                                                        sym("if"),
                                                        [
                                                            sym("and"),
                                                            [sym("=="), sym("e3"), sym("slen")],
                                                            [sym("or"), [sym("!="), sym("has_dot"), 0], [sym("!="), sym("has_exp"), 0]]
                                                        ],
                                                        [sym("set!"), sym("needs_bar"), 1]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [sym("if"), [sym("=="), sym("needs_bar"), 0], [sym("ret"), sym("sn")]],
                    [
                        sym("let*"),
                        [
                            [
                                sym("out"),
                                sym("val"),
                                [sym("call"), "rt_str_alloc", [sym("+"), [sym("+"), sym("slen"), sym("esc_extra")], 2]]
                            ],
                            [sym("sp2"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("sn")], 2], 16]],
                            [sym("op2"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 2], 16]],
                            [sym("wp"), sym("i64"), 1],
                            [sym("j"), sym("i64"), 0]
                        ],
                        [sym("store"), sym("i8"), [sym("i64->ptr"), sym("op2")], 0, [sym("trunc"), sym("i8"), 124]],
                        [
                            sym("while"),
                            [sym("<"), sym("j"), sym("slen")],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("c"),
                                        sym("i64"),
                                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("sp2")], sym("j")]]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("or"), [sym("=="), sym("c"), 124], [sym("=="), sym("c"), 92]],
                                    [
                                        sym("progn"),
                                        [sym("store"), sym("i8"), [sym("i64->ptr"), sym("op2")], sym("wp"), [sym("trunc"), sym("i8"), 92]],
                                        [
                                            sym("store"),
                                            sym("i8"),
                                            [sym("i64->ptr"), sym("op2")],
                                            [sym("+"), sym("wp"), 1],
                                            [sym("trunc"), sym("i8"), sym("c")]
                                        ],
                                        [sym("set!"), sym("wp"), [sym("+"), sym("wp"), 2]]
                                    ],
                                    [
                                        sym("progn"),
                                        [
                                            sym("store"),
                                            sym("i8"),
                                            [sym("i64->ptr"), sym("op2")],
                                            sym("wp"),
                                            [sym("trunc"), sym("i8"), sym("c")]
                                        ],
                                        [sym("set!"), sym("wp"), [sym("+"), sym("wp"), 1]]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]
                        ],
                        [sym("store"), sym("i8"), [sym("i64->ptr"), sym("op2")], sym("wp"), [sym("trunc"), sym("i8"), 124]],
                        [sym("ret"), sym("out")]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_fmt_tag_len",
            [[sym("pfx"), sym("val")], [sym("n"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [
                sym("let*"),
                [
                    [sym("ns"), sym("val"), [sym("call"), "rt_w1d_u64_to_str", sym("n")]],
                    [sym("s1"), sym("val"), [sym("call"), "rt_str_append2", sym("pfx"), sym("ns")]]
                ],
                [sym("tailcall"), "rt_str_append2", sym("s1"), [sym("data"), "rt_d_fmt_gt"]]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_join_rev_chunks",
            [[sym("rchunks"), sym("val")], [sym("tot_len"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("if"), [sym("<="), sym("tot_len"), 0], [sym("ret"), [sym("data"), "rt_d_empty"]]],
            [
                sym("let*"),
                [
                    [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", sym("tot_len")]],
                    [sym("oo"), sym("i64"), [sym("-"), [sym("val->i64"), sym("out")], 2]],
                    [sym("pos"), sym("i64"), sym("tot_len")],
                    [sym("cur"), sym("val"), sym("rchunks")]
                ],
                [
                    sym("while"),
                    [sym("=="), [sym("and"), [sym("val->i64"), sym("cur")], 7], 1],
                    [
                        sym("let*"),
                        [
                            [sym("cp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1]]],
                            [sym("s"), sym("val"), [sym("load"), sym("val"), sym("cp"), 8]],
                            [sym("tl"), sym("val"), [sym("load"), sym("val"), sym("cp"), 16]],
                            [sym("os"), sym("i64"), [sym("-"), [sym("val->i64"), sym("s")], 2]],
                            [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("os")], 8]]
                        ],
                        [
                            sym("if"),
                            [sym(">"), sym("slen"), 0],
                            [
                                sym("progn"),
                                [sym("set!"), sym("pos"), [sym("-"), sym("pos"), sym("slen")]],
                                [
                                    sym("memcpy"),
                                    [sym("i64->ptr"), [sym("+"), [sym("+"), sym("oo"), 16], sym("pos")]],
                                    [sym("i64->ptr"), [sym("+"), sym("os"), 16]],
                                    sym("slen")
                                ]
                            ]
                        ],
                        [sym("set!"), sym("cur"), sym("tl")]
                    ]
                ],
                [sym("ret"), sym("out")]
            ]
        ]
    ]

# Part 17 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
# `rt_w1d_fmt_list`, verbatim in template order.
# local
def xa_air_rt_w1d_poly_part_17():
    return [
        [
            sym("routine"),
            "rt_w1d_fmt_list",
            [[sym("x"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("let*"),
                [
                    [
                        sym("stk"),
                        sym("val"),
                        [sym("call"), "rt_b_cons", [sym("call"), "rt_b_cons", [sym("fix-word"), 8], sym("x")], [None]]
                    ],
                    [sym("out"), sym("val"), [None]],
                    [sym("tot"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("=="), [sym("and"), [sym("val->i64"), sym("stk")], 7], 1],
                    [
                        sym("let*"),
                        [
                            [
                                sym("ent"),
                                sym("val"),
                                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("stk")], 1]], 8]
                            ],
                            [
                                sym("rest"),
                                sym("val"),
                                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("stk")], 1]], 16]
                            ],
                            [
                                sym("tag"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("ent")], 1]], 8]
                            ],
                            [
                                sym("item"),
                                sym("val"),
                                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("ent")], 1]], 16]
                            ]
                        ],
                        [sym("set!"), sym("stk"), sym("rest")],
                        [
                            sym("if"),
                            [sym("=="), sym("tag"), 0],
                            [
                                sym("progn"),
                                [sym("set!"), sym("out"), [sym("call"), "rt_b_cons", sym("item"), sym("out")]],
                                [
                                    sym("set!"),
                                    sym("tot"),
                                    [
                                        sym("+"),
                                        sym("tot"),
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("item")], 2]], 8]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("!="), [sym("and"), [sym("val->i64"), sym("item")], 7], 1],
                                [
                                    sym("let"),
                                    [[sym("s"), sym("val"), [sym("call"), "rt_w1d_fmt_inner", sym("item")]]],
                                    [sym("set!"), sym("out"), [sym("call"), "rt_b_cons", sym("s"), sym("out")]],
                                    [
                                        sym("set!"),
                                        sym("tot"),
                                        [
                                            sym("+"),
                                            sym("tot"),
                                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("s")], 2]], 8]
                                        ]
                                    ]
                                ],
                                [
                                    sym("let*"),
                                    [
                                        [
                                            sym("hd"),
                                            sym("val"),
                                            [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("item")], 1]], 8]
                                        ],
                                        [
                                            sym("tl"),
                                            sym("val"),
                                            [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("item")], 1]], 16]
                                        ],
                                        [sym("isq"), sym("i64"), 0]
                                    ],
                                    [
                                        sym("if"),
                                        [
                                            sym("and"),
                                            [sym("=="), [sym("and"), [sym("val->i64"), sym("hd")], 7], 3],
                                            [sym("=="), [sym("and"), [sym("val->i64"), sym("tl")], 7], 1],
                                            [
                                                sym("=="),
                                                [
                                                    sym("val->i64"),
                                                    [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("tl")], 1]], 16]
                                                ],
                                                7
                                            ]
                                        ],
                                        [
                                            sym("let*"),
                                            [
                                                [
                                                    sym("sn"),
                                                    sym("val"),
                                                    [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hd")], 3]], 8]
                                                ],
                                                [sym("sn_i"), sym("i64"), [sym("-"), [sym("val->i64"), sym("sn")], 2]]
                                            ],
                                            [
                                                sym("if"),
                                                [
                                                    sym("and"),
                                                    [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sn_i")], 8], 5],
                                                    [
                                                        sym("=="),
                                                        [
                                                            sym("zext"),
                                                            sym("i64"),
                                                            [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("sn_i"), 16]], 0]
                                                        ],
                                                        113
                                                    ],
                                                    [
                                                        sym("=="),
                                                        [
                                                            sym("zext"),
                                                            sym("i64"),
                                                            [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("sn_i"), 16]], 1]
                                                        ],
                                                        117
                                                    ],
                                                    [
                                                        sym("=="),
                                                        [
                                                            sym("zext"),
                                                            sym("i64"),
                                                            [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("sn_i"), 16]], 2]
                                                        ],
                                                        111
                                                    ],
                                                    [
                                                        sym("=="),
                                                        [
                                                            sym("zext"),
                                                            sym("i64"),
                                                            [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("sn_i"), 16]], 3]
                                                        ],
                                                        116
                                                    ],
                                                    [
                                                        sym("=="),
                                                        [
                                                            sym("zext"),
                                                            sym("i64"),
                                                            [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("sn_i"), 16]], 4]
                                                        ],
                                                        101
                                                    ]
                                                ],
                                                [sym("set!"), sym("isq"), 1]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("isq"), 1],
                                        [
                                            sym("progn"),
                                            [sym("set!"), sym("out"), [sym("call"), "rt_b_cons", [sym("data"), "rt_d_fmt_squote"], sym("out")]],
                                            [sym("set!"), sym("tot"), [sym("+"), sym("tot"), 1]],
                                            [
                                                sym("set!"),
                                                sym("stk"),
                                                [
                                                    sym("call"),
                                                    "rt_b_cons",
                                                    [
                                                        sym("call"),
                                                        "rt_b_cons",
                                                        [sym("fix-word"), 8],
                                                        [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("tl")], 1]], 8]
                                                    ],
                                                    sym("stk")
                                                ]
                                            ]
                                        ],
                                        [
                                            sym("let"),
                                            [
                                                [sym("rl"), sym("val"), [None]],
                                                [sym("cur"), sym("val"), sym("item")],
                                                [sym("fst"), sym("i64"), 1]
                                            ],
                                            [sym("set!"), sym("out"), [sym("call"), "rt_b_cons", [sym("data"), "rt_d_lparen"], sym("out")]],
                                            [sym("set!"), sym("tot"), [sym("+"), sym("tot"), 1]],
                                            [
                                                sym("while"),
                                                [sym("=="), [sym("and"), [sym("val->i64"), sym("cur")], 7], 1],
                                                [
                                                    sym("let"),
                                                    [
                                                        [
                                                            sym("el"),
                                                            sym("val"),
                                                            [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1]], 8]
                                                        ]
                                                    ],
                                                    [sym("set!"), sym("rl"), [sym("call"), "rt_b_cons", sym("el"), sym("rl")]],
                                                    [
                                                        sym("set!"),
                                                        sym("cur"),
                                                        [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1]], 16]
                                                    ]
                                                ]
                                            ],
                                            [
                                                sym("set!"),
                                                sym("stk"),
                                                [
                                                    sym("call"),
                                                    "rt_b_cons",
                                                    [sym("call"), "rt_b_cons", [sym("fix-word"), 0], [sym("data"), "rt_d_rparen"]],
                                                    sym("stk")
                                                ]
                                            ],
                                            [
                                                sym("if"),
                                                [sym("!="), [sym("val->i64"), sym("cur")], 7],
                                                [
                                                    sym("progn"),
                                                    [
                                                        sym("set!"),
                                                        sym("stk"),
                                                        [sym("call"), "rt_b_cons", [sym("call"), "rt_b_cons", [sym("fix-word"), 8], sym("cur")], sym("stk")]
                                                    ],
                                                    [
                                                        sym("set!"),
                                                        sym("stk"),
                                                        [
                                                            sym("call"),
                                                            "rt_b_cons",
                                                            [sym("call"), "rt_b_cons", [sym("fix-word"), 0], [sym("data"), "rt_d_dot"]],
                                                            sym("stk")
                                                        ]
                                                    ]
                                                ]
                                            ],
                                            [
                                                sym("while"),
                                                [sym("=="), [sym("and"), [sym("val->i64"), sym("rl")], 7], 1],
                                                [
                                                    sym("if"),
                                                    [sym("=="), sym("fst"), 0],
                                                    [
                                                        sym("set!"),
                                                        sym("stk"),
                                                        [
                                                            sym("call"),
                                                            "rt_b_cons",
                                                            [sym("call"), "rt_b_cons", [sym("fix-word"), 0], [sym("data"), "rt_d_sp"]],
                                                            sym("stk")
                                                        ]
                                                    ]
                                                ],
                                                [
                                                    sym("set!"),
                                                    sym("stk"),
                                                    [
                                                        sym("call"),
                                                        "rt_b_cons",
                                                        [
                                                            sym("call"),
                                                            "rt_b_cons",
                                                            [sym("fix-word"), 8],
                                                            [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("rl")], 1]], 8]
                                                        ],
                                                        sym("stk")
                                                    ]
                                                ],
                                                [sym("set!"), sym("fst"), 0],
                                                [
                                                    sym("set!"),
                                                    sym("rl"),
                                                    [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("rl")], 1]], 16]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                [sym("tailcall"), "rt_w1d_join_rev_chunks", sym("out"), sym("tot")]
            ]
        ]
    ]

# Part 18 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
# `rt_w1d_fmt_inner` .. `rt_b_sym` (4 routines), verbatim in template order.
# local
def xa_air_rt_w1d_poly_part_18():
    return [
        [
            sym("routine"),
            "rt_w1d_fmt_inner",
            [[sym("x"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("let*"),
                [
                    [sym("w"), sym("i64"), [sym("val->i64"), sym("x")]],
                    [sym("tg"), sym("i64"), [sym("and"), sym("w"), 7]]
                ],
                [sym("if"), [sym("=="), sym("w"), 7], [sym("ret"), [sym("data"), "rt_d_nil"]]],
                [
                    sym("if"),
                    [sym("=="), sym("w"), [sym("val->i64"), [sym("true")]]],
                    [sym("ret"), [sym("data"), "rt_d_t"]]
                ],
                [sym("if"), [sym("=="), sym("tg"), 0], [sym("tailcall"), "rt_b_number_to_string", sym("x")]],
                [sym("if"), [sym("=="), sym("tg"), 6], [sym("tailcall"), "rt_b_number_to_string", sym("x")]],
                [sym("if"), [sym("=="), sym("tg"), 2], [sym("tailcall"), "rt_w1d_quote_bytes", sym("x"), 0]],
                [sym("if"), [sym("=="), sym("tg"), 3], [sym("tailcall"), "rt_w1d_fmt_sym", sym("x")]],
                [sym("if"), [sym("=="), sym("tg"), 4], [sym("ret"), [sym("data"), "rt_d_clo_str"]]],
                [sym("if"), [sym("=="), sym("tg"), 1], [sym("tailcall"), "rt_w1d_fmt_list", sym("x")]],
                [
                    sym("if"),
                    [sym("=="), sym("tg"), 5],
                    [
                        sym("let*"),
                        [
                            [sym("op_i"), sym("i64"), [sym("-"), sym("w"), 5]],
                            [sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("op_i")], 0]],
                            [sym("sub"), sym("i64"), [sym("and"), sym("hdr"), 248]]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("sub"), 216],
                            [sym("ret"), [sym("call-rt"), "rt_b_f64_to_str", sym("x")]]
                        ],
                        [sym("if"), [sym("=="), sym("sub"), 200], [sym("tailcall"), "rt_w1d_quote_bytes", sym("x"), 1]],
                        [
                            sym("if"),
                            [sym("=="), sym("sub"), 168],
                            [
                                sym("tailcall"),
                                "rt_w1d_fmt_tag_len",
                                [sym("data"), "rt_d_fmt_map_pfx"],
                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("op_i")], 8]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("sub"), 136],
                            [
                                sym("tailcall"),
                                "rt_w1d_fmt_tag_len",
                                [sym("data"), "rt_d_fmt_i64v_pfx"],
                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("op_i")], 8]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("sub"), 56],
                            [
                                sym("tailcall"),
                                "rt_w1d_fmt_tag_len",
                                [sym("data"), "rt_d_fmt_f64v_pfx"],
                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("op_i")], 8]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("sub"), 88],
                            [
                                sym("tailcall"),
                                "rt_w1d_fmt_tag_len",
                                [sym("data"), "rt_d_fmt_f32v_pfx"],
                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("op_i")], 8]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("sub"), 184],
                            [
                                sym("tailcall"),
                                "rt_w1d_fmt_tag_len",
                                [sym("data"), "rt_d_fmt_i32v_pfx"],
                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("op_i")], 8]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("sub"), 248],
                            [
                                sym("tailcall"),
                                "rt_w1d_fmt_tag_len",
                                [sym("data"), "rt_d_fmt_u8v_pfx"],
                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("op_i")], 8]
                            ]
                        ],
                        [sym("if"), [sym("=="), sym("sub"), 176], [sym("ret"), [sym("data"), "rt_d_fmt_fut"]]],
                        [
                            sym("if"),
                            [sym("=="), sym("sub"), 64],
                            [
                                sym("tailcall"),
                                "rt_w1d_fmt_tag_len",
                                [sym("data"), "rt_d_fmt_eb_pfx"],
                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("op_i")], 24]
                            ]
                        ],
                        [sym("if"), [sym("=="), sym("sub"), 96], [sym("ret"), [sym("data"), "rt_d_fmt_mb"]]],
                        [
                            sym("if"),
                            [sym("=="), sym("sub"), 72],
                            [
                                sym("let*"),
                                [
                                    [sym("pv"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("op_i")], 8]],
                                    [sym("ns"), sym("val"), [sym("call"), "rt_w1d_u64_to_str", [sym("shr"), sym("pv"), 32]]],
                                    [sym("ls"), sym("val"), [sym("call"), "rt_w1d_u64_to_str", [sym("and"), sym("pv"), 4294967295]]],
                                    [
                                        sym("s1"),
                                        sym("val"),
                                        [sym("call"), "rt_str_append2", [sym("data"), "rt_d_fmt_pid_pfx"], sym("ns")]
                                    ],
                                    [sym("s2"), sym("val"), [sym("call"), "rt_str_append2", sym("s1"), [sym("data"), "rt_d_fmt_dotch"]]],
                                    [sym("s3"), sym("val"), [sym("call"), "rt_str_append2", sym("s2"), sym("ls")]]
                                ],
                                [sym("tailcall"), "rt_str_append2", sym("s3"), [sym("data"), "rt_d_fmt_gt"]]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("sub"), 104],
                            [
                                sym("let"),
                                [
                                    [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("op_i")], 8]],
                                    [sym("rchunks"), sym("val"), [sym("call"), "rt_b_cons", [sym("data"), "rt_d_vec_open"], [None]]],
                                    [sym("tot"), sym("i64"), 2],
                                    [sym("i"), sym("i64"), 0]
                                ],
                                [
                                    sym("while"),
                                    [sym("<"), sym("i"), sym("n")],
                                    [
                                        sym("if"),
                                        [sym(">"), sym("i"), 0],
                                        [
                                            sym("progn"),
                                            [sym("set!"), sym("rchunks"), [sym("call"), "rt_b_cons", [sym("data"), "rt_d_sp"], sym("rchunks")]],
                                            [sym("set!"), sym("tot"), [sym("+"), sym("tot"), 1]]
                                        ]
                                    ],
                                    [
                                        sym("let*"),
                                        [
                                            [
                                                sym("el"),
                                                sym("val"),
                                                [
                                                    sym("loadx"),
                                                    sym("val"),
                                                    [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("x")], 5]],
                                                    sym("i"),
                                                    8,
                                                    16
                                                ]
                                            ],
                                            [sym("es"), sym("val"), [sym("call"), "rt_b_format_sexp", sym("el")]]
                                        ],
                                        [sym("set!"), sym("rchunks"), [sym("call"), "rt_b_cons", sym("es"), sym("rchunks")]],
                                        [
                                            sym("set!"),
                                            sym("tot"),
                                            [
                                                sym("+"),
                                                sym("tot"),
                                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("es")], 2]], 8]
                                            ]
                                        ],
                                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                                    ]
                                ],
                                [
                                    sym("set!"),
                                    sym("rchunks"),
                                    [sym("call"), "rt_b_cons", [sym("data"), "rt_d_rparen"], sym("rchunks")]
                                ],
                                [sym("tailcall"), "rt_w1d_join_rev_chunks", sym("rchunks"), [sym("+"), sym("tot"), 1]]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("or"), [sym("=="), sym("sub"), 120], [sym("=="), sym("sub"), 152]],
                            [
                                sym("let"),
                                [
                                    [sym("n"), sym("i64"), [sym("shr"), [sym("-"), [sym("shr"), sym("hdr"), 8], 8], 3]],
                                    [sym("rchunks"), sym("val"), [sym("call"), "rt_b_cons", [sym("data"), "rt_d_vec_open"], [None]]],
                                    [sym("tot"), sym("i64"), 2],
                                    [sym("i"), sym("i64"), 0]
                                ],
                                [
                                    sym("while"),
                                    [sym("<"), sym("i"), sym("n")],
                                    [
                                        sym("if"),
                                        [sym(">"), sym("i"), 0],
                                        [
                                            sym("progn"),
                                            [sym("set!"), sym("rchunks"), [sym("call"), "rt_b_cons", [sym("data"), "rt_d_sp"], sym("rchunks")]],
                                            [sym("set!"), sym("tot"), [sym("+"), sym("tot"), 1]]
                                        ]
                                    ],
                                    [
                                        sym("let*"),
                                        [
                                            [sym("oc"), sym("i64"), [sym("-"), [sym("val->i64"), sym("x")], 5]],
                                            [
                                                sym("el"),
                                                sym("val"),
                                                [
                                                    sym("if"),
                                                    [sym("=="), sym("i"), 0],
                                                    [sym("load"), sym("val"), [sym("i64->ptr"), sym("oc")], 8],
                                                    [
                                                        sym("if"),
                                                        [sym("=="), sym("sub"), 120],
                                                        [
                                                            sym("call"),
                                                            "rt_f64_box",
                                                            [sym("loadx"), sym("f64"), [sym("i64->ptr"), sym("oc")], sym("i"), 8, 8]
                                                        ],
                                                        [
                                                            sym("call"),
                                                            "rt_w1d_i64_to_val",
                                                            [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("oc")], sym("i"), 8, 8]
                                                        ]
                                                    ]
                                                ]
                                            ],
                                            [sym("es"), sym("val"), [sym("call"), "rt_b_format_sexp", sym("el")]]
                                        ],
                                        [sym("set!"), sym("rchunks"), [sym("call"), "rt_b_cons", sym("es"), sym("rchunks")]],
                                        [
                                            sym("set!"),
                                            sym("tot"),
                                            [
                                                sym("+"),
                                                sym("tot"),
                                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("es")], 2]], 8]
                                            ]
                                        ],
                                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                                    ]
                                ],
                                [
                                    sym("set!"),
                                    sym("rchunks"),
                                    [sym("call"), "rt_b_cons", [sym("data"), "rt_d_rparen"], sym("rchunks")]
                                ],
                                [sym("tailcall"), "rt_w1d_join_rev_chunks", sym("rchunks"), [sym("+"), sym("tot"), 1]]
                            ]
                        ]
                    ]
                ],
                [sym("ret"), [sym("data"), "rt_d_obj_str"]]
            ]
        ],
        [
            sym("routine"),
            "rt_b_format_sexp",
            [[sym("x"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("if"),
                [sym("=="), [sym("and"), [sym("val->i64"), sym("x")], 7], 1],
                [sym("tailcall"), "rt_w1d_fmt_list", sym("x")]
            ],
            [sym("tailcall"), "rt_w1d_fmt_inner", sym("x")]
        ],
        [
            sym("routine"),
            "rt_b_str",
            [[sym("x"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("w"), sym("i64"), [sym("val->i64"), sym("x")]],
                    [sym("tg"), sym("i64"), [sym("and"), sym("w"), 7]]
                ],
                [sym("if"), [sym("=="), sym("tg"), 2], [sym("ret"), sym("x")]],
                [sym("if"), [sym("=="), sym("tg"), 0], [sym("tailcall"), "rt_b_number_to_string", sym("x")]],
                [sym("if"), [sym("=="), sym("tg"), 6], [sym("tailcall"), "rt_b_number_to_string", sym("x")]],
                [
                    sym("if"),
                    [sym("or"), [sym("=="), sym("tg"), 3], [sym("=="), sym("w"), 7]],
                    [sym("tailcall"), "rt_b_symbol_to_string", sym("x")]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("tg"), 5],
                    [
                        sym("let"),
                        [
                            [
                                sym("sub"),
                                sym("i64"),
                                [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5]], 0], 248]
                            ]
                        ],
                        [sym("if"), [sym("=="), sym("sub"), 200], [sym("tailcall"), "rt_b_slice_to_string", sym("x")]],
                        [sym("if"), [sym("=="), sym("sub"), 216], [sym("tailcall"), "rt_b_f64_to_str", sym("x")]]
                    ]
                ],
                [sym("tailcall"), "rt_b_format_sexp", sym("x")]
            ]
        ],
        [
            sym("routine"),
            "rt_b_sym",
            [[sym("x"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("tg"), sym("i64"), [sym("and"), [sym("val->i64"), sym("x")], 7]]],
                [sym("if"), [sym("=="), sym("tg"), 3], [sym("ret"), sym("x")]],
                [sym("if"), [sym("=="), sym("tg"), 2], [sym("tailcall"), "rt_b_string_to_symbol", sym("x")]],
                [
                    sym("if"),
                    [sym("=="), sym("tg"), 5],
                    [
                        sym("let"),
                        [
                            [
                                sym("sub"),
                                sym("i64"),
                                [
                                    sym("and"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("x")], 5]], 0],
                                    248
                                ]
                            ]
                        ],
                        [sym("if"), [sym("=="), sym("sub"), 200], [sym("tailcall"), "rt_b_slice_to_symbol", sym("x")]]
                    ]
                ],
                [
                    sym("tailcall"),
                    "rt_w1d_err_expects_val",
                    [sym("data"), "rt_d_ef_sym"],
                    [sym("val->i64"), sym("x")]
                ]
            ]
        ]
    ]

# Part 19 of the Group G polymorphic routine bundle: frameless strbuf copy/clear/to-str and sandboxed byte-eq helpers.
# local
def xa_air_rt_w1d_poly_part_19():
    return [
        [
            sym("routine"),
            "rt_w1d_eq_bytes_sb",
            [[sym("b1"), sym("i64")], [sym("b2"), sym("i64")], [sym("n"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("call-void"), "rt_w1d_sb_charge", [sym("shr"), sym("n"), 6]],
            [sym("tailcall"), "rt_w1d_eq_bytes_raw", sym("b1"), sym("n"), sym("b2"), sym("n")]
        ],
        [
            sym("routine"),
            "rt_w1d_strbuf_copy_long",
            [
                [sym("sb"), sym("val")],
                [sym("src_i"), sym("i64")],
                [sym("dst_i"), sym("i64")],
                [sym("count"), sym("i64")],
                [sym("new_n"), sym("i64")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("dp"), sym("ptr"), [sym("i64->ptr"), sym("dst_i")]],
                    [sym("sp"), sym("ptr"), [sym("i64->ptr"), sym("src_i")]]
                ],
                [
                    sym("if"),
                    [sym("u>="), sym("count"), 2048],
                    [
                        sym("impl"),
                        [sym("x86-64"), [sym("call-void"), "rt_w1f_u8_copy_avx", sym("dst_i"), sym("src_i"), sym("count")]],
                        [sym("aarch64"), [sym("call-void"), "rt_w1f_u8_copy_avx", sym("dst_i"), sym("src_i"), sym("count")]],
                        [sym("portable"), [sym("memcpy"), sym("dp"), sym("sp"), sym("count")]]
                    ],
                    [
                        sym("let"),
                        [[sym("off"), sym("i64"), 0], [sym("lim"), sym("i64"), [sym("-"), sym("count"), 32]]],
                        [
                            sym("while"),
                            [sym("u<"), sym("off"), sym("lim")],
                            [
                                sym("vstore"),
                                [sym("vec"), sym("i8"), 16],
                                sym("dp"),
                                sym("off"),
                                [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), sym("off")]
                            ],
                            [
                                sym("vstore"),
                                [sym("vec"), sym("i8"), 16],
                                sym("dp"),
                                [sym("+"), sym("off"), 16],
                                [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), [sym("+"), sym("off"), 16]]
                            ],
                            [sym("set!"), sym("off"), [sym("+"), sym("off"), 32]]
                        ],
                        [
                            sym("vstore"),
                            [sym("vec"), sym("i8"), 16],
                            sym("dp"),
                            sym("lim"),
                            [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), sym("lim")]
                        ],
                        [
                            sym("vstore"),
                            [sym("vec"), sym("i8"), 16],
                            sym("dp"),
                            [sym("-"), sym("count"), 16],
                            [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), [sym("-"), sym("count"), 16]]
                        ]
                    ]
                ]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("sb")]], 3, sym("new_n")],
            [sym("ret"), sym("sb")]
        ],
        [
            sym("routine"),
            "rt_w1d_strbuf_to_str_slow",
            [[sym("sb"), sym("val")], [sym("n"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1, [sym("shr"), sym("n"), 6]]]
            ],
            [sym("if"), [sym("=="), sym("n"), 0], [sym("ret"), [sym("data"), "rt_d_empty"]]],
            [
                sym("let*"),
                [
                    [sym("out"), sym("val"), [sym("call"), "rt_str_alloc_any", sym("n")]],
                    [sym("dst"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("out")], 14]]],
                    [sym("src"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("sb")], 19]]]
                ],
                [
                    sym("if"),
                    [sym("u>="), sym("n"), 512],
                    [sym("memcpy"), sym("dst"), sym("src"), sym("n")],
                    [
                        sym("if"),
                        [sym("u>"), sym("n"), 32],
                        [
                            sym("let"),
                            [[sym("off"), sym("i64"), 0], [sym("lim"), sym("i64"), [sym("-"), sym("n"), 32]]],
                            [
                                sym("while"),
                                [sym("u<"), sym("off"), sym("lim")],
                                [
                                    sym("vstore"),
                                    [sym("vec"), sym("i8"), 16],
                                    sym("dst"),
                                    sym("off"),
                                    [sym("vload"), [sym("vec"), sym("i8"), 16], sym("src"), sym("off")]
                                ],
                                [
                                    sym("vstore"),
                                    [sym("vec"), sym("i8"), 16],
                                    sym("dst"),
                                    [sym("+"), sym("off"), 16],
                                    [sym("vload"), [sym("vec"), sym("i8"), 16], sym("src"), [sym("+"), sym("off"), 16]]
                                ],
                                [sym("set!"), sym("off"), [sym("+"), sym("off"), 32]]
                            ],
                            [
                                sym("vstore"),
                                [sym("vec"), sym("i8"), 16],
                                sym("dst"),
                                sym("lim"),
                                [sym("vload"), [sym("vec"), sym("i8"), 16], sym("src"), sym("lim")]
                            ],
                            [
                                sym("vstore"),
                                [sym("vec"), sym("i8"), 16],
                                sym("dst"),
                                [sym("-"), sym("n"), 16],
                                [sym("vload"), [sym("vec"), sym("i8"), 16], sym("src"), [sym("-"), sym("n"), 16]]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym(">="), sym("n"), 16],
                            [
                                sym("progn"),
                                [
                                    sym("vstore"),
                                    [sym("vec"), sym("i8"), 16],
                                    sym("dst"),
                                    0,
                                    [sym("vload"), [sym("vec"), sym("i8"), 16], sym("src"), 0]
                                ],
                                [
                                    sym("vstore"),
                                    [sym("vec"), sym("i8"), 16],
                                    sym("dst"),
                                    [sym("-"), sym("n"), 16],
                                    [sym("vload"), [sym("vec"), sym("i8"), 16], sym("src"), [sym("-"), sym("n"), 16]]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym(">="), sym("n"), 8],
                                [
                                    sym("progn"),
                                    [sym("store"), sym("i64"), sym("dst"), 0, [sym("load"), sym("i64"), sym("src"), 0]],
                                    [
                                        sym("store"),
                                        sym("i64"),
                                        sym("dst"),
                                        [sym("-"), sym("n"), 8],
                                        [sym("load"), sym("i64"), sym("src"), [sym("-"), sym("n"), 8]]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym(">="), sym("n"), 4],
                                    [
                                        sym("progn"),
                                        [sym("store"), sym("i32"), sym("dst"), 0, [sym("load"), sym("i32"), sym("src"), 0]],
                                        [
                                            sym("store"),
                                            sym("i32"),
                                            sym("dst"),
                                            [sym("-"), sym("n"), 4],
                                            [sym("load"), sym("i32"), sym("src"), [sym("-"), sym("n"), 4]]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym(">="), sym("n"), 2],
                                        [
                                            sym("progn"),
                                            [sym("store"), sym("i16"), sym("dst"), 0, [sym("load"), sym("i16"), sym("src"), 0]],
                                            [
                                                sym("store"),
                                                sym("i8"),
                                                sym("dst"),
                                                [sym("-"), sym("n"), 1],
                                                [sym("load"), sym("i8"), sym("src"), [sym("-"), sym("n"), 1]]
                                            ]
                                        ],
                                        [sym("store"), sym("i8"), sym("dst"), 0, [sym("load"), sym("i8"), sym("src"), 0]]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                [sym("ret"), sym("out")]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_str_fill_long",
            [[sym("dst"), sym("i64")], [sym("src_i"), sym("i64")], [sym("n"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("dp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("dst"), 16]]],
                    [sym("sp"), sym("ptr"), [sym("i64->ptr"), sym("src_i")]]
                ],
                [
                    sym("if"),
                    [sym("u>="), sym("n"), 512],
                    [sym("memcpy"), sym("dp"), sym("sp"), sym("n")],
                    [
                        sym("let"),
                        [[sym("off"), sym("i64"), 0], [sym("lim"), sym("i64"), [sym("-"), sym("n"), 32]]],
                        [
                            sym("while"),
                            [sym("u<"), sym("off"), sym("lim")],
                            [
                                sym("vstore"),
                                [sym("vec"), sym("i8"), 16],
                                sym("dp"),
                                sym("off"),
                                [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), sym("off")]
                            ],
                            [
                                sym("vstore"),
                                [sym("vec"), sym("i8"), 16],
                                sym("dp"),
                                [sym("+"), sym("off"), 16],
                                [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), [sym("+"), sym("off"), 16]]
                            ],
                            [sym("set!"), sym("off"), [sym("+"), sym("off"), 32]]
                        ],
                        [
                            sym("vstore"),
                            [sym("vec"), sym("i8"), 16],
                            sym("dp"),
                            sym("lim"),
                            [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), sym("lim")]
                        ],
                        [
                            sym("vstore"),
                            [sym("vec"), sym("i8"), 16],
                            sym("dp"),
                            [sym("-"), sym("n"), 16],
                            [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), [sym("-"), sym("n"), 16]]
                        ]
                    ]
                ]
            ],
            [sym("ret"), [sym("i64->val"), [sym("or"), sym("dst"), 2]]]
        ],
        [
            sym("routine"),
            "rt_w1d_strbuf_clear_slow",
            [[sym("sb"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("!="), [sym("call"), "rt_w1d_strbuf_writable", sym("sb")], 0],
                [
                    sym("progn"),
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("sb")]], 3, 0],
                    [sym("ret"), sym("sb")]
                ]
            ],
            [sym("tailcall"), "rt_b_strbuf_clear", sym("sb")]
        ]
    ]

# Part 20 of the Group G polymorphic routine bundle: bounded byte scan (`rt_w1d_bounded_scan`, `rt_b_bytes_find_byte_in`)
# and `rt_w1d_sfind_tail8` (placed here so data_bytes and data_str stay under the 3000 LOC shard cap).
# local
def xa_air_rt_w1d_poly_part_20():
    return [
        [
            sym("routine"),
            "rt_w1d_bounded_scan",
            [
                [sym("s"), sym("val")],
                [sym("start"), sym("val")],
                [sym("end"), sym("val")],
                [sym("mode"), sym("i64")],
                [sym("target"), sym("i64")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]],
                    [sym("a"), sym("i64"), [sym("val->i64"), sym("start")]],
                    [sym("b"), sym("i64"), [sym("val->i64"), sym("end")]]
                ],
                [sym("if"), [sym("!="), [sym("and"), sym("ws"), 7], 2], [sym("tailcall"), "rt_w1d_err_not_str_val"]],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), [sym("or"), sym("a"), sym("b")], 7], 0],
                    [sym("tailcall"), "rt_prim_oob_val"]
                ],
                [
                    sym("let*"),
                    [
                        [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], 6]],
                        [sym("lo"), sym("i64"), [sym("sar"), sym("a"), 3]],
                        [sym("hi"), sym("i64"), [sym("sar"), sym("b"), 3]]
                    ],
                    [sym("if"), [sym("<"), sym("hi"), 0], [sym("set!"), sym("hi"), 0]],
                    [sym("if"), [sym(">"), sym("hi"), sym("n")], [sym("set!"), sym("hi"), sym("n")]],
                    [sym("if"), [sym("<"), sym("lo"), 0], [sym("set!"), sym("lo"), 0]],
                    [sym("if"), [sym(">"), sym("lo"), sym("hi")], [sym("set!"), sym("lo"), sym("hi")]],
                    [
                        sym("if"),
                        [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                        [
                            sym("call-void"),
                            "rt_w1d_sb_charge",
                            [sym("+"), 1, [sym("shr"), [sym("-"), sym("hi"), sym("lo")], 6]]
                        ]
                    ],
                    [
                        sym("let"),
                        [[sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("ws"), 14]]]],
                        [
                            sym("if"),
                            [sym("=="), sym("mode"), 0],
                            [sym("tailcall"), "rt_w1d_find_byte_words", sym("sp"), sym("lo"), sym("hi"), sym("target")]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("mode"), 1],
                            [sym("tailcall"), "rt_w1d_json_special", [sym("+"), sym("ws"), 14], sym("lo"), sym("hi")]
                        ],
                        [sym("tailcall"), "rt_w1d_skip_ws_rest", [sym("+"), sym("ws"), 14], sym("lo"), sym("hi")]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_bytes_find_byte_in",
            [
                [sym("s"), sym("val")],
                [sym("start"), sym("val")],
                [sym("end"), sym("val")],
                [sym("ch"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]],
                    [sym("a"), sym("i64"), [sym("val->i64"), sym("start")]],
                    [sym("b"), sym("i64"), [sym("val->i64"), sym("end")]],
                    [sym("wch"), sym("i64"), [sym("val->i64"), sym("ch")]]
                ],
                [
                    sym("if"),
                    [
                        sym("!="),
                        [
                            sym("and"),
                            [sym("or"), [sym("or"), [sym("xor"), sym("ws"), 2], sym("a")], [sym("or"), sym("b"), sym("wch")]],
                            7
                        ],
                        0
                    ],
                    [
                        sym("progn"),
                        [sym("if"), [sym("!="), [sym("and"), sym("wch"), 7], 0], [sym("tailcall"), "rt_prim_oob_val"]],
                        [sym("if"), [sym("!="), [sym("and"), sym("ws"), 7], 2], [sym("tailcall"), "rt_w1d_err_not_str_val"]],
                        [sym("tailcall"), "rt_prim_oob_val"]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("target"), sym("i64"), [sym("and"), [sym("sar"), sym("wch"), 3], 255]]],
                    [
                        sym("if"),
                        [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                        [sym("tailcall"), "rt_w1d_bounded_scan", sym("s"), sym("start"), sym("end"), 0, sym("target")]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], 6]],
                            [sym("lo"), sym("i64"), [sym("sar"), sym("a"), 3]],
                            [sym("hi"), sym("i64"), [sym("sar"), sym("b"), 3]]
                        ],
                        [
                            sym("if"),
                            [sym("or"), [sym("u>"), sym("hi"), sym("n")], [sym("u>"), sym("lo"), sym("hi")]],
                            [
                                sym("progn"),
                                [sym("if"), [sym("<"), sym("hi"), 0], [sym("set!"), sym("hi"), 0]],
                                [sym("if"), [sym(">"), sym("hi"), sym("n")], [sym("set!"), sym("hi"), sym("n")]],
                                [sym("if"), [sym("<"), sym("lo"), 0], [sym("set!"), sym("lo"), 0]],
                                [sym("if"), [sym(">"), sym("lo"), sym("hi")], [sym("set!"), sym("lo"), sym("hi")]]
                            ]
                        ],
                        [sym("if"), [sym("=="), sym("lo"), sym("hi")], [sym("ret"), [sym("i64->val"), -8]]],
                        [
                            sym("let"),
                            [[sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("ws"), 14]]]],
                            [
                                sym("impl"),
                                [
                                    sym("x86-64"),
                                    [
                                        sym("if"),
                                        [sym(">="), sym("n"), 16],
                                        [
                                            sym("let"),
                                            [
                                                [
                                                    sym("vt"),
                                                    [sym("vec"), sym("i8"), 16],
                                                    [sym("vbcast"), [sym("vec"), sym("i8"), 16], sym("target")]
                                                ]
                                            ],
                                            [
                                                sym("if"),
                                                [
                                                    sym("and"),
                                                    [sym(">="), [sym("-"), sym("hi"), sym("lo")], 64],
                                                    [
                                                        sym("!="),
                                                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0],
                                                        0
                                                    ]
                                                ],
                                                [sym("tailcall"), "rt_w1d_find_byte_words", sym("sp"), sym("lo"), sym("hi"), sym("target")]
                                            ],
                                            [
                                                sym("if"),
                                                [sym("<="), [sym("+"), sym("lo"), 16], sym("hi")],
                                                [
                                                    sym("let"),
                                                    [
                                                        [
                                                            sym("m0"),
                                                            sym("i64"),
                                                            [
                                                                sym("vmask"),
                                                                [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), sym("lo")], sym("vt")]
                                                            ]
                                                        ]
                                                    ],
                                                    [
                                                        sym("if"),
                                                        [sym("!="), sym("m0"), 0],
                                                        [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("lo"), [sym("ctz"), sym("m0")]], 3]]]
                                                    ],
                                                    [
                                                        sym("let"),
                                                        [
                                                            [sym("p"), sym("i64"), [sym("+"), sym("lo"), 16]],
                                                            [sym("cap"), sym("i64"), [sym("+"), sym("lo"), 272]]
                                                        ],
                                                        [sym("if"), [sym(">"), sym("cap"), sym("hi")], [sym("set!"), sym("cap"), sym("hi")]],
                                                        [
                                                            sym("while"),
                                                            [sym("<="), [sym("+"), sym("p"), 32], sym("cap")],
                                                            [
                                                                sym("let"),
                                                                [
                                                                    [
                                                                        sym("v0"),
                                                                        [sym("vec"), sym("i8"), 16],
                                                                        [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), sym("p")], sym("vt")]
                                                                    ],
                                                                    [
                                                                        sym("v1"),
                                                                        [sym("vec"), sym("i8"), 16],
                                                                        [
                                                                            sym("veq"),
                                                                            [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), [sym("+"), sym("p"), 16]],
                                                                            sym("vt")
                                                                        ]
                                                                    ]
                                                                ],
                                                                [
                                                                    sym("if"),
                                                                    [sym("!="), [sym("vmask"), [sym("vor"), sym("v0"), sym("v1")]], 0],
                                                                    [
                                                                        sym("let"),
                                                                        [[sym("ma"), sym("i64"), [sym("vmask"), sym("v0")]]],
                                                                        [
                                                                            sym("if"),
                                                                            [sym("!="), sym("ma"), 0],
                                                                            [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("p"), [sym("ctz"), sym("ma")]], 3]]],
                                                                            [
                                                                                sym("ret"),
                                                                                [
                                                                                    sym("fix-word"),
                                                                                    [sym("shl"), [sym("+"), [sym("+"), sym("p"), 16], [sym("ctz"), [sym("vmask"), sym("v1")]]], 3]
                                                                                ]
                                                                            ]
                                                                        ]
                                                                    ]
                                                                ]
                                                            ],
                                                            [sym("set!"), sym("p"), [sym("+"), sym("p"), 32]]
                                                        ],
                                                        [
                                                            sym("if"),
                                                            [sym("<="), [sym("+"), sym("p"), 16], sym("cap")],
                                                            [
                                                                sym("let"),
                                                                [
                                                                    [
                                                                        sym("m1"),
                                                                        sym("i64"),
                                                                        [
                                                                            sym("vmask"),
                                                                            [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), sym("p")], sym("vt")]
                                                                        ]
                                                                    ]
                                                                ],
                                                                [
                                                                    sym("if"),
                                                                    [sym("!="), sym("m1"), 0],
                                                                    [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("p"), [sym("ctz"), sym("m1")]], 3]]]
                                                                ],
                                                                [sym("set!"), sym("p"), [sym("+"), sym("p"), 16]]
                                                            ]
                                                        ],
                                                        [sym("if"), [sym("=="), sym("p"), sym("hi")], [sym("ret"), [sym("i64->val"), -8]]],
                                                        [
                                                            sym("if"),
                                                            [sym("<"), [sym("-"), sym("hi"), sym("p")], 16],
                                                            [
                                                                sym("let*"),
                                                                [
                                                                    [
                                                                        sym("base"),
                                                                        sym("i64"),
                                                                        [sym("select"), [sym("<="), [sym("+"), sym("p"), 16], sym("n")], sym("p"), [sym("-"), sym("n"), 16]]
                                                                    ],
                                                                    [
                                                                        sym("mt"),
                                                                        sym("i64"),
                                                                        [
                                                                            sym("shr"),
                                                                            [
                                                                                sym("vmask"),
                                                                                [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), sym("base")], sym("vt")]
                                                                            ],
                                                                            [sym("-"), sym("p"), sym("base")]
                                                                        ]
                                                                    ]
                                                                ],
                                                                [
                                                                    sym("if"),
                                                                    [sym("!="), sym("mt"), 0],
                                                                    [
                                                                        sym("let"),
                                                                        [[sym("idx"), sym("i64"), [sym("+"), sym("p"), [sym("ctz"), sym("mt")]]]],
                                                                        [
                                                                            sym("if"),
                                                                            [sym("<"), sym("idx"), sym("hi")],
                                                                            [sym("ret"), [sym("fix-word"), [sym("shl"), sym("idx"), 3]]]
                                                                        ]
                                                                    ]
                                                                ],
                                                                [sym("ret"), [sym("i64->val"), -8]]
                                                            ]
                                                        ],
                                                        [sym("tailcall"), "rt_w1d_find_byte_words", sym("sp"), sym("p"), sym("hi"), sym("target")]
                                                    ]
                                                ]
                                            ],
                                            [
                                                sym("let*"),
                                                [
                                                    [
                                                        sym("base"),
                                                        sym("i64"),
                                                        [
                                                            sym("select"),
                                                            [sym("<="), [sym("+"), sym("lo"), 16], sym("n")],
                                                            sym("lo"),
                                                            [sym("-"), sym("n"), 16]
                                                        ]
                                                    ],
                                                    [
                                                        sym("mt"),
                                                        sym("i64"),
                                                        [
                                                            sym("shr"),
                                                            [
                                                                sym("vmask"),
                                                                [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), sym("base")], sym("vt")]
                                                            ],
                                                            [sym("-"), sym("lo"), sym("base")]
                                                        ]
                                                    ]
                                                ],
                                                [
                                                    sym("if"),
                                                    [sym("!="), sym("mt"), 0],
                                                    [
                                                        sym("let"),
                                                        [[sym("idx"), sym("i64"), [sym("+"), sym("lo"), [sym("ctz"), sym("mt")]]]],
                                                        [
                                                            sym("if"),
                                                            [sym("<"), sym("idx"), sym("hi")],
                                                            [sym("ret"), [sym("fix-word"), [sym("shl"), sym("idx"), 3]]]
                                                        ]
                                                    ]
                                                ],
                                                [sym("ret"), [sym("i64->val"), -8]]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    sym("portable"),
                                    [
                                        sym("if"),
                                        [sym(">="), [sym("-"), sym("hi"), sym("lo")], 16],
                                        [sym("tailcall"), "rt_w1d_find_byte_words", sym("sp"), sym("lo"), sym("hi"), sym("target")]
                                    ]
                                ]
                            ],
                            [
                                sym("while"),
                                [sym("<"), sym("lo"), sym("hi")],
                                [
                                    sym("if"),
                                    [
                                        sym("=="),
                                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("lo")]],
                                        sym("target")
                                    ],
                                    [sym("ret"), [sym("fix-word"), [sym("shl"), sym("lo"), 3]]]
                                ],
                                [sym("set!"), sym("lo"), [sym("+"), sym("lo"), 1]]
                            ],
                            [sym("ret"), [sym("i64->val"), -8]]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_sfind_tail8",
            [
                [sym("hp"), sym("ptr")],
                [sym("np"), sym("ptr")],
                [sym("si"), sym("i64")],
                [sym("lim"), sym("i64")],
                [sym("nlen"), sym("i64")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("ones"), sym("i64"), 72340172838076673],
                    [sym("highs"), sym("i64"), -9187201950435737472],
                    [
                        sym("pat0"),
                        sym("i64"),
                        [sym("*"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("np"), 0]], sym("ones")]
                    ],
                    [sym("x0"), sym("i64"), [sym("xor"), [sym("load"), sym("i64"), sym("hp"), sym("si")], sym("pat0")]],
                    [
                        sym("hz0"),
                        sym("i64"),
                        [
                            sym("and"),
                            [sym("and"), [sym("-"), sym("x0"), sym("ones")], [sym("xor"), sym("x0"), -1]],
                            sym("highs")
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("hz0"), 0],
                    [
                        sym("tailcall"),
                        "rt_w1d_sfind_tail",
                        sym("hp"),
                        sym("np"),
                        [sym("+"), sym("si"), [sym("shr"), [sym("ctz"), sym("hz0")], 3]],
                        sym("lim"),
                        sym("nlen")
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [sym("last8"), sym("i64"), [sym("-"), sym("lim"), 7]],
                        [
                            sym("y0"),
                            sym("i64"),
                            [sym("xor"), [sym("load"), sym("i64"), sym("hp"), sym("last8")], sym("pat0")]
                        ],
                        [
                            sym("hy0"),
                            sym("i64"),
                            [
                                sym("and"),
                                [sym("and"), [sym("-"), sym("y0"), sym("ones")], [sym("xor"), sym("y0"), -1]],
                                sym("highs")
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("!="), sym("hy0"), 0],
                        [
                            sym("let"),
                            [
                                [sym("cand"), sym("i64"), [sym("+"), sym("last8"), [sym("shr"), [sym("ctz"), sym("hy0")], 3]]],
                                [sym("lo"), sym("i64"), [sym("+"), sym("si"), 8]]
                            ],
                            [
                                sym("tailcall"),
                                "rt_w1d_sfind_tail",
                                sym("hp"),
                                sym("np"),
                                [sym("select"), [sym("<"), sym("cand"), sym("lo")], sym("lo"), sym("cand")],
                                sym("lim"),
                                sym("nlen")
                            ]
                        ]
                    ],
                    [sym("ret"), [sym("i64->val"), -8]]
                ]
            ]
        ]
    ]

# Returns Wave 1 Data upgraded polymorphic routines (equal, len, at, put, format-sexp, str, sym)
# that override M4a core stubs to handle maps, slices, packed vectors, and BigInts.
def xa_air_rt_w1d_poly_routines():
    return xa_air_rt_w1d_concat(
        [
            xa_air_rt_w1d_poly_part_01(),
            xa_air_rt_w1d_poly_part_02(),
            xa_air_rt_w1d_poly_part_03(),
            [xa_air_rt_w1d_has_nan_form()],
            [xa_air_rt_w1d_eq_rec_form()],
            xa_air_rt_w1d_poly_part_04(),
            xa_air_rt_w1d_poly_part_05(),
            xa_air_rt_w1d_poly_part_06(),
            xa_air_rt_w1d_poly_part_07(),
            xa_air_rt_w1d_poly_part_08(),
            xa_air_rt_w1d_poly_part_09(),
            xa_air_rt_w1d_poly_part_10(),
            xa_air_rt_w1d_poly_part_11(),
            xa_air_rt_w1d_poly_part_12(),
            xa_air_rt_w1d_poly_part_13(),
            xa_air_rt_w1d_poly_part_14(),
            xa_air_rt_w1d_poly_part_15(),
            xa_air_rt_w1d_poly_part_16(),
            xa_air_rt_w1d_poly_part_17(),
            xa_air_rt_w1d_poly_part_18(),
            xa_air_rt_w1d_poly_part_19(),
            xa_air_rt_w1d_poly_part_20()
        ]
    )

# The beam result sort kernels shared by f64-beam-sort and the pool walk of f32-beam-search.
def xa_air_rt_w1d_beam_sort():
    return [
        [
            sym("routine"),
            "rt_w1d_pairs_order",
            [[sym("h"), sym("i64")], [sym("n"), sym("i64")], [sym("wh"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("pe"), sym("i64"), [sym("+"), sym("h"), [sym("shl"), sym("n"), 4]]],
                    [sym("p"), sym("i64"), [sym("+"), sym("h"), 16]],
                    [sym("q"), sym("i64"), sym("h")]
                ],
                [
                    sym("while"),
                    [
                        sym("and"),
                        [sym("<"), sym("p"), sym("pe")],
                        [
                            sym("f<"),
                            [sym("load"), sym("f64"), [sym("i64->ptr"), sym("p")], 0],
                            [sym("load"), sym("f64"), [sym("i64->ptr"), sym("p")], -16]
                        ]
                    ],
                    [sym("set!"), sym("p"), [sym("+"), sym("p"), 16]]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym(">="), sym("p"), sym("pe")], [sym("=="), sym("wh"), 0]],
                    [sym("ret"), [sym("select"), [sym(">="), sym("p"), sym("pe")], 2, 0]]
                ],
                [sym("set!"), sym("p"), [sym("+"), sym("h"), 16]],
                [
                    sym("while"),
                    [
                        sym("and"),
                        [sym("<"), sym("p"), sym("pe")],
                        [
                            sym("f<"),
                            [sym("load"), sym("f64"), [sym("i64->ptr"), sym("p")], 0],
                            [sym("load"), sym("f64"), [sym("i64->ptr"), sym("q")], 0]
                        ],
                        [
                            sym("or"),
                            [sym(">="), [sym("+"), sym("p"), 16], sym("pe")],
                            [
                                sym("f<"),
                                [sym("load"), sym("f64"), [sym("i64->ptr"), sym("p")], 16],
                                [sym("load"), sym("f64"), [sym("i64->ptr"), sym("q")], 0]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("p"), [sym("+"), sym("p"), 32]],
                    [sym("set!"), sym("q"), [sym("+"), sym("q"), 16]]
                ],
                [sym("ret"), [sym("select"), [sym(">="), sym("p"), sym("pe")], 1, 0]]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_pairs_select",
            [[sym("h"), sym("i64")], [sym("n"), sym("i64")], [sym("m"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("pe"), sym("i64"), [sym("+"), sym("h"), [sym("shl"), sym("n"), 4]]],
                    [
                        sym("pm"),
                        sym("i64"),
                        [
                            sym("+"),
                            sym("h"),
                            [sym("shl"), [sym("-"), [sym("select"), [sym("<"), sym("m"), sym("n")], sym("m"), sym("n")], 1], 4]
                        ]
                    ],
                    [sym("pt"), sym("i64"), [sym("+"), sym("h"), 16]]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("pt"), sym("pe")],
                    [
                        sym("let"),
                        [[sym("key"), sym("f64"), [sym("load"), sym("f64"), [sym("i64->ptr"), sym("pt")], 0]]],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("<="), sym("pt"), sym("pm")],
                                [sym("f<"), sym("key"), [sym("load"), sym("f64"), [sym("i64->ptr"), sym("pm")], 0]]
                            ],
                            [
                                sym("let"),
                                [
                                    [sym("pay"), sym("f64"), [sym("load"), sym("f64"), [sym("i64->ptr"), sym("pt")], 8]],
                                    [sym("pj"), sym("i64"), [sym("select"), [sym("<="), sym("pt"), sym("pm")], sym("pt"), sym("pm")]]
                                ],
                                [
                                    sym("if"),
                                    [sym(">"), sym("pt"), sym("pm")],
                                    [
                                        sym("progn"),
                                        [
                                            sym("store"),
                                            sym("f64"),
                                            [sym("i64->ptr"), sym("pt")],
                                            0,
                                            [sym("load"), sym("f64"), [sym("i64->ptr"), sym("pm")], 0]
                                        ],
                                        [
                                            sym("store"),
                                            sym("f64"),
                                            [sym("i64->ptr"), sym("pt")],
                                            8,
                                            [sym("load"), sym("f64"), [sym("i64->ptr"), sym("pm")], 8]
                                        ]
                                    ]
                                ],
                                [
                                    sym("while"),
                                    [
                                        sym("and"),
                                        [sym(">"), sym("pj"), sym("h")],
                                        [sym("f<"), sym("key"), [sym("load"), sym("f64"), [sym("i64->ptr"), sym("pj")], -16]]
                                    ],
                                    [
                                        sym("store"),
                                        sym("f64"),
                                        [sym("i64->ptr"), sym("pj")],
                                        0,
                                        [sym("load"), sym("f64"), [sym("i64->ptr"), sym("pj")], -16]
                                    ],
                                    [
                                        sym("store"),
                                        sym("f64"),
                                        [sym("i64->ptr"), sym("pj")],
                                        8,
                                        [sym("load"), sym("f64"), [sym("i64->ptr"), sym("pj")], -8]
                                    ],
                                    [sym("set!"), sym("pj"), [sym("-"), sym("pj"), 16]]
                                ],
                                [sym("store"), sym("f64"), [sym("i64->ptr"), sym("pj")], 0, sym("key")],
                                [sym("store"), sym("f64"), [sym("i64->ptr"), sym("pj")], 8, sym("pay")],
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym(">"), sym("pj"), sym("h")],
                                        [sym("not"), [sym("f<"), [sym("load"), sym("f64"), [sym("i64->ptr"), sym("pj")], -16], sym("key")]]
                                    ],
                                    [sym("ret"), 0]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("not"), [sym("f<"), [sym("load"), sym("f64"), [sym("i64->ptr"), sym("pm")], 0], sym("key")]],
                                [sym("ret"), 0]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("pt"), [sym("+"), sym("pt"), 16]]
                ],
                [sym("ret"), 1]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_beam_sort_run",
            [[sym("ws"), sym("i64")], [sym("b"), sym("i64")], [sym("m"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("ws"), 11]]],
                    [sym("k"), sym("i64"), [sym("f64->i64"), [sym("loadx"), sym("f64"), sym("sp"), sym("b"), 8, 0]]],
                    [sym("rn0"), sym("i64"), [sym("f64->i64"), [sym("loadx"), sym("f64"), sym("sp"), sym("b"), 8, 24]]],
                    [
                        sym("rn"),
                        sym("i64"),
                        [
                            sym("select"),
                            [sym("and"), [sym(">="), sym("rn0"), 0], [sym("<="), sym("rn0"), sym("k")]],
                            sym("rn0"),
                            sym("k")
                        ]
                    ],
                    [
                        sym("rb"),
                        sym("i64"),
                        [sym("+"), [sym("+"), sym("ws"), 11], [sym("shl"), [sym("+"), sym("b"), 4], 3]]
                    ],
                    [
                        sym("sel"),
                        sym("i64"),
                        [
                            sym("select"),
                            [sym("and"), [sym(">"), sym("m"), 0], [sym("<="), [sym("shl"), sym("m"), 2], sym("k")]],
                            1,
                            0
                        ]
                    ],
                    [
                        sym("o"),
                        sym("i64"),
                        [sym("call"), "rt_w1d_pairs_order", sym("rb"), sym("rn"), [sym("-"), 1, sym("sel")]]
                    ],
                    [sym("j"), sym("i64"), [sym("-"), [sym("shr"), sym("rn"), 1], 1]]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("=="), sym("o"), 2], [sym("!="), sym("sel"), 0]],
                    [sym("call-void"), "rt_w1d_pairs_reverse", sym("rb"), sym("rn")]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("=="), sym("o"), 2],
                        [
                            sym("and"),
                            [sym("!="), sym("sel"), 0],
                            [sym("!="), [sym("call"), "rt_w1d_pairs_select", sym("rb"), sym("rn"), sym("m")], 0]
                        ]
                    ],
                    [sym("ret")]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("o"), 0],
                    [
                        sym("while"),
                        [sym(">="), sym("j"), 0],
                        [
                            sym("call-void"),
                            "rt_w1d_heap_down_max",
                            sym("rb"),
                            sym("rn"),
                            sym("j"),
                            [sym("loadx"), sym("f64"), [sym("i64->ptr"), sym("rb")], sym("j"), 16, 0],
                            [sym("loadx"), sym("f64"), [sym("i64->ptr"), sym("rb")], sym("j"), 16, 8],
                            0
                        ],
                        [sym("set!"), sym("j"), [sym("-"), sym("j"), 1]]
                    ]
                ],
                [
                    sym("if"),
                    [sym(">"), sym("rn"), 1],
                    [
                        sym("call-void"),
                        "rt_w1d_heap_down_max",
                        sym("rb"),
                        sym("rn"),
                        0,
                        [sym("load"), sym("f64"), [sym("i64->ptr"), sym("rb")], 0],
                        [sym("load"), sym("f64"), [sym("i64->ptr"), sym("rb")], 8],
                        [sym("-"), sym("rn"), 1]
                    ]
                ],
                [sym("ret")]
            ]
        ]
    ]

# Public beam builtins: copying rt_b_* forms and in-place rt_fbip_* forms (unique s in mutable memory).
def xa_air_rt_w1d_beam_pub():
    return [
        [
            sym("routine"),
            "rt_b_f64_beam_reset",
            [
                [sym("s"), sym("val")],
                [sym("beam_v"), sym("val")],
                [sym("k_v"), sym("val")],
                [sym("a_v"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [
                sym("if"),
                [
                    sym("=="),
                    [sym("call"), "rt_w1d_beam_reset_chk", sym("s"), sym("beam_v"), sym("k_v"), sym("a_v")],
                    0
                ],
                [sym("ret"), [None]]
            ],
            [
                sym("let"),
                [[sym("c"), sym("val"), [sym("call"), "rt_w1d_f64v_copy", sym("s")]]],
                [
                    sym("call-void"),
                    "rt_w1d_beam_reset_run",
                    [sym("val->i64"), sym("c")],
                    [sym("sar"), [sym("val->i64"), sym("beam_v")], 3],
                    [sym("sar"), [sym("val->i64"), sym("k_v")], 3],
                    [sym("sar"), [sym("val->i64"), sym("a_v")], 3]
                ],
                [sym("ret"), sym("c")]
            ]
        ],
        [
            sym("routine"),
            "rt_fbip_f64_beam_reset",
            [
                [sym("s"), sym("val")],
                [sym("beam_v"), sym("val")],
                [sym("k_v"), sym("val")],
                [sym("a_v"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [
                sym("if"),
                [sym("=="), [sym("call"), "rt_w1d_f64v_inplace", sym("s")], 0],
                [sym("tailcall"), "rt_b_f64_beam_reset", sym("s"), sym("beam_v"), sym("k_v"), sym("a_v")]
            ],
            [
                sym("if"),
                [
                    sym("=="),
                    [sym("call"), "rt_w1d_beam_reset_chk", sym("s"), sym("beam_v"), sym("k_v"), sym("a_v")],
                    0
                ],
                [sym("ret"), [None]]
            ],
            [
                sym("call-void"),
                "rt_w1d_beam_reset_run",
                [sym("val->i64"), sym("s")],
                [sym("sar"), [sym("val->i64"), sym("beam_v")], 3],
                [sym("sar"), [sym("val->i64"), sym("k_v")], 3],
                [sym("sar"), [sym("val->i64"), sym("a_v")], 3]
            ],
            [sym("ret"), sym("s")]
        ],
        [
            sym("routine"),
            "rt_b_f64_beam_merge",
            [
                [sym("s"), sym("val")],
                [sym("ko_v"), sym("val")],
                [sym("ids"), sym("val")],
                [sym("io_v"), sym("val")],
                [sym("cnt_v"), sym("val")],
                [sym("beam_v"), sym("val")],
                [sym("skip"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [
                sym("if"),
                [
                    sym("=="),
                    [
                        sym("call"),
                        "rt_w1d_beam_merge_chk",
                        sym("s"),
                        sym("ko_v"),
                        sym("ids"),
                        sym("io_v"),
                        sym("cnt_v"),
                        sym("beam_v"),
                        sym("skip")
                    ],
                    0
                ],
                [sym("ret"), [None]]
            ],
            [
                sym("let"),
                [[sym("c"), sym("val"), [sym("call"), "rt_w1d_f64v_copy", sym("s")]]],
                [
                    sym("call-void"),
                    "rt_w1d_beam_merge_run",
                    [sym("val->i64"), sym("c")],
                    [sym("sar"), [sym("val->i64"), sym("ko_v")], 3],
                    [sym("val->i64"), sym("ids")],
                    [sym("sar"), [sym("val->i64"), sym("io_v")], 3],
                    [sym("sar"), [sym("val->i64"), sym("cnt_v")], 3],
                    [sym("sar"), [sym("val->i64"), sym("beam_v")], 3],
                    [sym("val->i64"), sym("skip")]
                ],
                [sym("ret"), sym("c")]
            ]
        ],
        [
            sym("routine"),
            "rt_fbip_f64_beam_merge",
            [
                [sym("s"), sym("val")],
                [sym("ko_v"), sym("val")],
                [sym("ids"), sym("val")],
                [sym("io_v"), sym("val")],
                [sym("cnt_v"), sym("val")],
                [sym("beam_v"), sym("val")],
                [sym("skip"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [
                sym("if"),
                [sym("=="), [sym("call"), "rt_w1d_f64v_inplace", sym("s")], 0],
                [
                    sym("tailcall"),
                    "rt_b_f64_beam_merge",
                    sym("s"),
                    sym("ko_v"),
                    sym("ids"),
                    sym("io_v"),
                    sym("cnt_v"),
                    sym("beam_v"),
                    sym("skip")
                ]
            ],
            [
                sym("if"),
                [
                    sym("=="),
                    [
                        sym("call"),
                        "rt_w1d_beam_merge_chk",
                        sym("s"),
                        sym("ko_v"),
                        sym("ids"),
                        sym("io_v"),
                        sym("cnt_v"),
                        sym("beam_v"),
                        sym("skip")
                    ],
                    0
                ],
                [sym("ret"), [None]]
            ],
            [
                sym("call-void"),
                "rt_w1d_beam_merge_run",
                [sym("val->i64"), sym("s")],
                [sym("sar"), [sym("val->i64"), sym("ko_v")], 3],
                [sym("val->i64"), sym("ids")],
                [sym("sar"), [sym("val->i64"), sym("io_v")], 3],
                [sym("sar"), [sym("val->i64"), sym("cnt_v")], 3],
                [sym("sar"), [sym("val->i64"), sym("beam_v")], 3],
                [sym("val->i64"), sym("skip")]
            ],
            [sym("ret"), sym("s")]
        ],
        [
            sym("routine"),
            "rt_b_f64_beam_pop",
            [[sym("s"), sym("val")], [sym("beam_v"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("if"),
                [sym("=="), [sym("call"), "rt_w1d_beam_chk", sym("s"), sym("beam_v")], 0],
                [sym("ret"), [None]]
            ],
            [
                sym("let"),
                [[sym("c"), sym("val"), [sym("call"), "rt_w1d_f64v_copy", sym("s")]]],
                [
                    sym("call-void"),
                    "rt_w1d_beam_pop_run",
                    [sym("val->i64"), sym("c")],
                    [sym("sar"), [sym("val->i64"), sym("beam_v")], 3]
                ],
                [sym("ret"), sym("c")]
            ]
        ],
        [
            sym("routine"),
            "rt_fbip_f64_beam_pop",
            [[sym("s"), sym("val")], [sym("beam_v"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("if"),
                [sym("=="), [sym("call"), "rt_w1d_f64v_inplace", sym("s")], 0],
                [sym("tailcall"), "rt_b_f64_beam_pop", sym("s"), sym("beam_v")]
            ],
            [
                sym("if"),
                [sym("=="), [sym("call"), "rt_w1d_beam_chk", sym("s"), sym("beam_v")], 0],
                [sym("ret"), [None]]
            ],
            [
                sym("call-void"),
                "rt_w1d_beam_pop_run",
                [sym("val->i64"), sym("s")],
                [sym("sar"), [sym("val->i64"), sym("beam_v")], 3]
            ],
            [sym("ret"), sym("s")]
        ],
        [
            sym("routine"),
            "rt_b_f64_beam_sort",
            [[sym("s"), sym("val")], [sym("beam_v"), sym("val")], [sym("m_v"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("if"),
                [sym("=="), [sym("call"), "rt_w1d_beam_chk", sym("s"), sym("beam_v")], 0],
                [sym("ret"), [None]]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("and"), [sym("val->i64"), sym("m_v")], 7], 0],
                    [sym("<"), [sym("val->i64"), sym("m_v")], 0]
                ],
                [sym("tailcall"), "rt_prim_oob_val"]
            ],
            [
                sym("let"),
                [[sym("c"), sym("val"), [sym("call"), "rt_w1d_f64v_copy", sym("s")]]],
                [
                    sym("call-void"),
                    "rt_w1d_beam_sort_run",
                    [sym("val->i64"), sym("c")],
                    [sym("sar"), [sym("val->i64"), sym("beam_v")], 3],
                    [sym("sar"), [sym("val->i64"), sym("m_v")], 3]
                ],
                [sym("ret"), sym("c")]
            ]
        ],
        [
            sym("routine"),
            "rt_fbip_f64_beam_sort",
            [[sym("s"), sym("val")], [sym("beam_v"), sym("val")], [sym("m_v"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("if"),
                [sym("=="), [sym("call"), "rt_w1d_f64v_inplace", sym("s")], 0],
                [sym("tailcall"), "rt_b_f64_beam_sort", sym("s"), sym("beam_v"), sym("m_v")]
            ],
            [
                sym("if"),
                [sym("=="), [sym("call"), "rt_w1d_beam_chk", sym("s"), sym("beam_v")], 0],
                [sym("ret"), [None]]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("and"), [sym("val->i64"), sym("m_v")], 7], 0],
                    [sym("<"), [sym("val->i64"), sym("m_v")], 0]
                ],
                [sym("tailcall"), "rt_prim_oob_val"]
            ],
            [
                sym("call-void"),
                "rt_w1d_beam_sort_run",
                [sym("val->i64"), sym("s")],
                [sym("sar"), [sym("val->i64"), sym("beam_v")], 3],
                [sym("sar"), [sym("val->i64"), sym("m_v")], 3]
            ],
            [sym("ret"), sym("s")]
        ]
    ]

# One best-first expansion step over a beam block (visited filter + score + merge + pop) and its builtin forms.
def xa_air_rt_w1d_beam_step():
    return [
        [
            sym("routine"),
            "rt_w1d_beam_step_chk",
            [
                [sym("s"), sym("val")],
                [sym("b_v"), sym("val")],
                [sym("q"), sym("val")],
                [sym("fl"), sym("val")],
                [sym("rs_v"), sym("val")],
                [sym("v"), sym("val")],
                [sym("off_v"), sym("val")],
                [sym("cnt_v"), sym("val")],
                [sym("skip"), sym("val")],
                [sym("sl_v"), sym("val")]
            ],
            sym("->"),
            [sym("i64")],
            [
                sym("if"),
                [sym("=="), [sym("call"), "rt_w1d_beam_chk", sym("s"), sym("b_v")], 0],
                [sym("ret"), -1]
            ],
            [
                sym("let"),
                [
                    [sym("wq"), sym("i64"), [sym("val->i64"), sym("q")]],
                    [sym("wf"), sym("i64"), [sym("val->i64"), sym("fl")]],
                    [sym("wv"), sym("i64"), [sym("val->i64"), sym("v")]],
                    [sym("wk"), sym("i64"), [sym("val->i64"), sym("skip")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("wq"), 7], 5],
                        [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wq")], -5], 248], 88]
                    ],
                    [sym("progn"), [sym("call-void"), "rt_err_not_f32v", sym("wq")], [sym("ret"), -1]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("wf"), 7], 5],
                        [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wf")], -5], 248], 88]
                    ],
                    [sym("progn"), [sym("call-void"), "rt_err_not_f32v", sym("wf")], [sym("ret"), -1]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("wv"), 7], 5],
                        [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wv")], -5], 248], 184]
                    ],
                    [sym("progn"), [sym("call-void"), "rt_err_not_i32v", sym("wv")], [sym("ret"), -1]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("wk"), 7], 5],
                        [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wk")], -5], 248], 248]
                    ],
                    [sym("progn"), [sym("call-void"), "rt_err_not_u8v", sym("wk")], [sym("ret"), -1]]
                ],
                [
                    sym("if"),
                    [
                        sym("!="),
                        [
                            sym("and"),
                            [
                                sym("or"),
                                [sym("val->i64"), sym("rs_v")],
                                [
                                    sym("or"),
                                    [sym("val->i64"), sym("off_v")],
                                    [sym("or"), [sym("val->i64"), sym("cnt_v")], [sym("val->i64"), sym("sl_v")]]
                                ]
                            ],
                            7
                        ],
                        0
                    ],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), -1]]
                ],
                [
                    sym("let*"),
                    [
                        [sym("b"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("b_v")], 3]],
                        [sym("rs"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("rs_v")], 3]],
                        [sym("off"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("off_v")], 3]],
                        [sym("cnt"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("cnt_v")], 3]],
                        [sym("sl"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("sl_v")], 3]],
                        [
                            sym("ns"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("s")]], 3]
                        ],
                        [sym("nf"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wf")], 3]],
                        [sym("nv"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wv")], 3]],
                        [sym("nk"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wk")], 3]],
                        [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("s")], 11]]],
                        [sym("bk"), sym("i64"), [sym("f64->i64"), [sym("loadx"), sym("f64"), sym("sp"), sym("b"), 8, 0]]],
                        [sym("ba"), sym("i64"), [sym("f64->i64"), [sym("loadx"), sym("f64"), sym("sp"), sym("b"), 8, 16]]],
                        [
                            sym("bend"),
                            sym("i64"),
                            [sym("+"), [sym("+"), sym("b"), 4], [sym("shl"), [sym("+"), sym("bk"), sym("ba")], 1]]
                        ]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("<"), sym("b"), 1],
                            [sym("<"), sym("rs"), 1],
                            [sym(">"), sym("rs"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wq")], 3]],
                            [sym(">"), sym("rs"), sym("nf")],
                            [sym("<"), sym("off"), 0],
                            [sym("<"), sym("cnt"), 0],
                            [sym(">"), sym("cnt"), 512],
                            [sym(">"), sym("off"), sym("nv")],
                            [sym(">"), [sym("+"), sym("off"), sym("cnt")], sym("nv")],
                            [sym("<="), sym("sl"), sym("bend")],
                            [sym(">"), sym("sl"), sym("ns")]
                        ],
                        [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), -1]]
                    ],
                    [
                        sym("if"),
                        [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                        [
                            sym("call-void"),
                            "rt_w1d_sb_charge",
                            [sym("+"), 1, [sym("*"), sym("cnt"), [sym("+"), sym("rs"), 1]]]
                        ]
                    ],
                    [
                        sym("let"),
                        [
                            [sym("ip"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("v")], 11]]],
                            [sym("nrow"), sym("i64"), [sym("udiv"), sym("nf"), sym("rs")]],
                            [sym("i"), sym("i64"), 0]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("i"), sym("cnt")],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("x"),
                                        sym("i64"),
                                        [
                                            sym("sext"),
                                            sym("i64"),
                                            [sym("loadx"), sym("i32"), sym("ip"), [sym("+"), sym("off"), sym("i")], 4, 0]
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [
                                        sym("or"),
                                        [sym("<"), sym("x"), 0],
                                        [sym(">="), sym("x"), sym("nrow")],
                                        [sym(">="), sym("x"), [sym("shl"), [sym("-"), sym("ns"), sym("sl")], 1]],
                                        [sym("and"), [sym(">"), sym("nk"), 0], [sym(">="), sym("x"), sym("nk")]]
                                    ],
                                    [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), -1]]
                                ]
                            ],
                            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                        ],
                        [sym("ret"), 1]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_beam_step_run",
            [
                [sym("ws"), sym("i64")],
                [sym("b"), sym("i64")],
                [sym("wq"), sym("i64")],
                [sym("wf"), sym("i64")],
                [sym("rs"), sym("i64")],
                [sym("wv"), sym("i64")],
                [sym("off"), sym("i64")],
                [sym("cnt"), sym("i64")],
                [sym("wk"), sym("i64")],
                [sym("sl"), sym("i64")]
            ],
            sym("->"),
            None,
            [
                sym("let*"),
                [
                    [sym("buf"), sym("ptr"), [sym("alloca"), 4096]],
                    [sym("ids"), sym("ptr"), [sym("alloca"), 2048]],
                    [
                        sym("vp"),
                        sym("ptr"),
                        [sym("i64->ptr"), [sym("+"), [sym("+"), sym("wv"), 11], [sym("shl"), sym("off"), 2]]]
                    ],
                    [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("ws"), 11]]],
                    [
                        sym("st"),
                        sym("ptr"),
                        [sym("i64->ptr"), [sym("+"), [sym("+"), sym("ws"), 11], [sym("shl"), sym("sl"), 3]]]
                    ],
                    [
                        sym("gen"),
                        sym("i64"),
                        [sym("f64->i64"), [sym("loadx"), sym("f64"), sym("sp"), [sym("-"), sym("sl"), 1], 8, 0]]
                    ],
                    [sym("g32"), sym("i32"), [sym("trunc"), sym("i32"), sym("gen")]],
                    [sym("w"), sym("i64"), 0],
                    [sym("i"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("cnt")],
                    [
                        sym("let*"),
                        [
                            [
                                sym("x"),
                                sym("i64"),
                                [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("vp"), sym("i"), 4, 0]]
                            ],
                            [
                                sym("nw"),
                                sym("i64"),
                                [
                                    sym("select"),
                                    [
                                        sym("!="),
                                        [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("st"), sym("x"), 4, 0]],
                                        [sym("sext"), sym("i64"), sym("g32")]
                                    ],
                                    1,
                                    0
                                ]
                            ]
                        ],
                        [sym("storex"), sym("i32"), sym("st"), sym("x"), 4, 0, sym("g32")],
                        [sym("storex"), sym("i32"), sym("ids"), sym("w"), 4, 0, [sym("trunc"), sym("i32"), sym("x")]],
                        [sym("set!"), sym("w"), [sym("+"), sym("w"), sym("nw")]]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ],
                [
                    sym("if"),
                    [sym(">"), sym("w"), 0],
                    [
                        sym("progn"),
                        [
                            sym("call-void"),
                            "rt_w1d_f32_dots",
                            [sym("+"), sym("wq"), 11],
                            [sym("+"), sym("wf"), 11],
                            sym("rs"),
                            sym("rs"),
                            [sym("ptr->i64"), sym("ids")],
                            0,
                            sym("w"),
                            [sym("ptr->i64"), sym("buf")]
                        ],
                        [
                            sym("call-void"),
                            "rt_w1d_beam_merge_core",
                            sym("ws"),
                            [sym("ptr->i64"), sym("buf")],
                            [sym("ptr->i64"), sym("ids")],
                            0,
                            sym("w"),
                            sym("b"),
                            sym("wk")
                        ]
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [sym("k"), sym("i64"), [sym("f64->i64"), [sym("loadx"), sym("f64"), sym("sp"), sym("b"), 8, 0]]],
                        [sym("cn"), sym("i64"), [sym("f64->i64"), [sym("loadx"), sym("f64"), sym("sp"), sym("b"), 8, 8]]],
                        [sym("rn"), sym("i64"), [sym("f64->i64"), [sym("loadx"), sym("f64"), sym("sp"), sym("b"), 8, 24]]],
                        [
                            sym("rp"),
                            sym("ptr"),
                            [sym("i64->ptr"), [sym("+"), [sym("+"), sym("ws"), 11], [sym("shl"), [sym("+"), sym("b"), 4], 3]]]
                        ],
                        [
                            sym("cp"),
                            sym("ptr"),
                            [
                                sym("i64->ptr"),
                                [
                                    sym("+"),
                                    [sym("+"), sym("ws"), 11],
                                    [sym("shl"), [sym("+"), [sym("+"), sym("b"), 4], [sym("shl"), sym("k"), 1]], 3]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("<="), sym("cn"), 0],
                            [
                                sym("and"),
                                [sym(">="), sym("rn"), sym("k")],
                                [sym(">"), sym("k"), 0],
                                [sym("f>"), [sym("load"), sym("f64"), sym("cp"), 0], [sym("load"), sym("f64"), sym("rp"), 0]]
                            ]
                        ],
                        [sym("storex"), sym("f64"), sym("sp"), [sym("-"), sym("b"), 1], 8, 0, [sym("f"), -1.0]],
                        [
                            sym("progn"),
                            [
                                sym("storex"),
                                sym("f64"),
                                sym("sp"),
                                [sym("-"), sym("b"), 1],
                                8,
                                0,
                                [sym("load"), sym("f64"), sym("cp"), 8]
                            ],
                            [sym("call-void"), "rt_w1d_beam_pop_run", sym("ws"), sym("b")]
                        ]
                    ]
                ],
                [sym("ret")]
            ]
        ],
        [
            sym("routine"),
            "rt_b_f32_beam_step",
            [
                [sym("s"), sym("val")],
                [sym("b_v"), sym("val")],
                [sym("q"), sym("val")],
                [sym("fl"), sym("val")],
                [sym("rs_v"), sym("val")],
                [sym("v"), sym("val")],
                [sym("off_v"), sym("val")],
                [sym("cnt_v"), sym("val")],
                [sym("skip"), sym("val")],
                [sym("sl_v"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [
                    [
                        sym("lim"),
                        sym("i64"),
                        [
                            sym("call"),
                            "rt_w1d_beam_step_chk",
                            sym("s"),
                            sym("b_v"),
                            sym("q"),
                            sym("fl"),
                            sym("rs_v"),
                            sym("v"),
                            sym("off_v"),
                            sym("cnt_v"),
                            sym("skip"),
                            sym("sl_v")
                        ]
                    ]
                ],
                [sym("if"), [sym("<"), sym("lim"), 0], [sym("ret"), [None]]],
                [
                    sym("let"),
                    [[sym("c"), sym("val"), [sym("call"), "rt_w1d_f64v_copy", sym("s")]]],
                    [
                        sym("call-void"),
                        "rt_w1d_beam_step_run",
                        [sym("val->i64"), sym("c")],
                        [sym("sar"), [sym("val->i64"), sym("b_v")], 3],
                        [sym("val->i64"), sym("q")],
                        [sym("val->i64"), sym("fl")],
                        [sym("sar"), [sym("val->i64"), sym("rs_v")], 3],
                        [sym("val->i64"), sym("v")],
                        [sym("sar"), [sym("val->i64"), sym("off_v")], 3],
                        [sym("sar"), [sym("val->i64"), sym("cnt_v")], 3],
                        [sym("val->i64"), sym("skip")],
                        [sym("sar"), [sym("val->i64"), sym("sl_v")], 3]
                    ],
                    [sym("ret"), sym("c")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_fbip_f32_beam_step",
            [
                [sym("s"), sym("val")],
                [sym("b_v"), sym("val")],
                [sym("q"), sym("val")],
                [sym("fl"), sym("val")],
                [sym("rs_v"), sym("val")],
                [sym("v"), sym("val")],
                [sym("off_v"), sym("val")],
                [sym("cnt_v"), sym("val")],
                [sym("skip"), sym("val")],
                [sym("sl_v"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [
                sym("if"),
                [sym("=="), [sym("call"), "rt_w1d_f64v_inplace", sym("s")], 0],
                [
                    sym("tailcall"),
                    "rt_b_f32_beam_step",
                    sym("s"),
                    sym("b_v"),
                    sym("q"),
                    sym("fl"),
                    sym("rs_v"),
                    sym("v"),
                    sym("off_v"),
                    sym("cnt_v"),
                    sym("skip"),
                    sym("sl_v")
                ]
            ],
            [
                sym("let"),
                [
                    [
                        sym("lim"),
                        sym("i64"),
                        [
                            sym("call"),
                            "rt_w1d_beam_step_chk",
                            sym("s"),
                            sym("b_v"),
                            sym("q"),
                            sym("fl"),
                            sym("rs_v"),
                            sym("v"),
                            sym("off_v"),
                            sym("cnt_v"),
                            sym("skip"),
                            sym("sl_v")
                        ]
                    ]
                ],
                [sym("if"), [sym("<"), sym("lim"), 0], [sym("ret"), [None]]],
                [
                    sym("call-void"),
                    "rt_w1d_beam_step_run",
                    [sym("val->i64"), sym("s")],
                    [sym("sar"), [sym("val->i64"), sym("b_v")], 3],
                    [sym("val->i64"), sym("q")],
                    [sym("val->i64"), sym("fl")],
                    [sym("sar"), [sym("val->i64"), sym("rs_v")], 3],
                    [sym("val->i64"), sym("v")],
                    [sym("sar"), [sym("val->i64"), sym("off_v")], 3],
                    [sym("sar"), [sym("val->i64"), sym("cnt_v")], 3],
                    [sym("val->i64"), sym("skip")],
                    [sym("sar"), [sym("val->i64"), sym("sl_v")], 3]
                ],
                [sym("ret"), sym("s")]
            ]
        ]
    ]

